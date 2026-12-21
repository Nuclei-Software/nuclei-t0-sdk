#include <stdlib.h>
#include <string.h>
#include "sm2_cryp.h"

const uint32_t sm2_p[8] = {0xFFFFFFFF, 0xFFFFFFFF, 0, 0xFFFFFFFF, 
                           0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFE};

const uint32_t sm2_a[8] = {0xFFFFFFFC, 0xFFFFFFFF, 0, 0xFFFFFFFF, 
                           0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFE};

const uint32_t sm2_b[8] = {0x4D940E93, 0xDDBCBD41, 0x15AB8F92, 0xF39789F5, 
                           0xCF6509A7, 0x4D5A9E4B, 0x9D9F5E34, 0x28E9FA9E};

const uint32_t sm2_gx[8] = {0x334C74C7, 0x715A4589, 0xF2660BE1, 0x8FE30BBF, 
                            0x6A39C994, 0x5F990446, 0x1F198119, 0x32C4AE2C};

const uint32_t sm2_gy[8] = {0x2139F0A0, 0x02DF32E5, 0xC62A4740, 0xD0A9877C, 
                            0x6B692153, 0x59BDCEE3, 0xF4F6779C, 0xBC3736A2};

uint32_t* acryp_ram = (uint32_t*) ACRYP0_RAM_BASE;   /*!< point to SRAM base address used by internal logic during computation */

static void acryp_ecc_base_curve_para_init(uint32_t *p, uint32_t *a, uint32_t *b, uint16_t words_len)
{
    uint16_t n_addr = 40;
    uint16_t a_addr = n_addr + words_len + 1;
    uint16_t b_addr = a_addr + words_len + 1;
    uint16_t n_m2_addr = b_addr + words_len + 1;
    uint16_t rr_addr = n_m2_addr + words_len + 1;

    for (int i = 0; i < words_len; i++) {
        acryp_ram[n_addr + i] = p[i];
        acryp_ram[a_addr + i] = a[i];
        acryp_ram[b_addr + i] = b[i];
        acryp_ram[n_m2_addr + i] = p[i];
        acryp_ram[rr_addr + i * 2] = 0;
        acryp_ram[rr_addr + i * 2 + 1] = 0;
    }
    acryp_ram[n_addr + words_len] = 0;
    acryp_ram[a_addr + words_len] = 0;
    acryp_ram[b_addr + words_len] = 0;
    acryp_ram[n_m2_addr + words_len] = 0;
    acryp_ram[n_m2_addr] = acryp_ram[n_m2_addr] - 2;
    acryp_ram[rr_addr + words_len * 2] = 0;
    acryp_ram[rr_addr + words_len * 2 + 1] = 0;
    acryp_ram[rr_addr + words_len * 2 + 2] = 1;
    acryp_ram[rr_addr + words_len * 2 + 3] = 0;

    acryp_ecc_sw_background_init_addr(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, n_addr, rr_addr, a_addr, b_addr, n_m2_addr, words_len);
}

static void acryp_bn_mul_xyz(uint32_t *num_big, uint8_t key_rev, uint32_t *point_x, uint32_t *point_y, uint8_t p_rev, uint8_t *point_xy)
{
    uint32_t gx_addr = 0;
    uint32_t gy_addr = gx_addr + 9;
    uint32_t gz_addr = gy_addr + 9;
    uint32_t key_addr = gz_addr + 9;
    
    for (int i = 0; i < 8; i++) {
        if (p_rev) {
            acryp_ram[gx_addr + i] = __REV(point_x[7 - i]);
            acryp_ram[gy_addr + i] = __REV(point_y[7 - i]);                 
        } else {
            acryp_ram[gx_addr + i] = point_x[i];
            acryp_ram[gy_addr + i] = point_y[i];
        } 
        acryp_ram[gz_addr + i] = 0;
        
        if (key_rev == 1) {
            acryp_ram[key_addr + i] = __REV(num_big[7 - i]);
        } else if (key_rev == 2) {
            acryp_ram[key_addr + i] = num_big[7 - i];
        } else {
            acryp_ram[key_addr + i] = num_big[i];
        }
              
    }
    acryp_ram[gx_addr + 8] = 0;
    acryp_ram[gy_addr + 8] = 0;
    acryp_ram[gz_addr + 8] = 0;
    acryp_ram[gz_addr] = 1;
    acryp_ram[key_addr + 8] = 0;

    /* OP_KMUL */
    acryp_op_kmul_func_addr(ACRYP0, gx_addr, gy_addr, gz_addr, key_addr, 8, ACRYP_RF_CTRLOPT_PTC_C_AFF);
    
    int j = 0;
    for (int i = 7; i >= 0; i--) {
        point_xy[j++] = acryp_ram[gx_addr + i] >> 24;
        point_xy[j++] = acryp_ram[gx_addr + i] >> 16;
        point_xy[j++] = acryp_ram[gx_addr + i] >> 8;
        point_xy[j++] = acryp_ram[gx_addr + i] >> 0;
    }
    for (int i = 7; i >= 0; i--) {
        point_xy[j++] = acryp_ram[gy_addr + i] >> 24;
        point_xy[j++] = acryp_ram[gy_addr + i] >> 16;
        point_xy[j++] = acryp_ram[gy_addr + i] >> 8;
        point_xy[j++] = acryp_ram[gy_addr + i] >> 0;
    }
    
}

static void sm3_kdf(HASH_HandleTypeDef* hHash, uint8_t *xy, uint32_t msg_len, uint32_t *hash_res)
{
    uint32_t rcnt = msg_len % 32 ? msg_len/32 + 1 : msg_len/32;
    uint8_t count[4] = {0};
    uint8_t tempBuf[HASH_SM3_BLOCK_SIZE] = {0};

    count[3] = 1;
    for (uint32_t i = 0; i < rcnt; i++) {
        hash_operation_init(hHash, tempBuf);
        hash_hash_update(hHash, HASH_RF_CTRL_ALGO_SM3, xy, 64, HASH_SM3_BLOCK_SIZE);
        hash_hash_update(hHash, HASH_RF_CTRL_ALGO_SM3, count, 4, HASH_SM3_BLOCK_SIZE);
        hash_hash_finish(hHash, HASH_RF_CTRL_ALGO_SM3, ADDR32P(&hash_res[i * 8]), HASH_SM3_BLOCK_SIZE, HASH_SM3_DIGEST_WORD_SIZE, 1);
        for( int k = 4; k > 0;  k-- )
            if( ++count[k - 1] != 0 ) {
                break;
            }
    }
}

/**
  * \brief Encryption based on SM2: C1 + C3 + C2
  *
  * \param hHash: pointer to a HASH_HandleTypeDef structure for SM3 hash calculation
  * \param pub: point to public key buffer
  * \param msg_in: point to plaintext buffer
  * \param msg_len: the length of plaintext in bytes
  * \param cipher_out: point to ciphertext buffer, must have enough space, greater than or equal to msg_len + 96
  */
void sm2_encrypt(HASH_HandleTypeDef* hHash, uint8_t *pub, uint8_t *msg_in, uint32_t msg_len, uint8_t *cipher_out)
{
    uint32_t rand_k[8] = {0};
    uint8_t tempBuf[HASH_SM3_BLOCK_SIZE] = {0};
    srand(__get_rv_cycle()  | __get_rv_instret() | __RV_CSR_READ(CSR_MCYCLE));
    for (int i = 0; i < 8; i++) {
        rand_k[i] = rand();
    }
    /* C3 */
    uint8_t kG_xy[64] = {0};
    uint8_t kP_xy[64] = {0};
    acryp_ecc_base_curve_para_init(ADDR32P(sm2_p), ADDR32P(sm2_a), ADDR32P(sm2_b), 8);
    acryp_bn_mul_xyz(rand_k, 0, ADDR32P(&pub[0]), ADDR32P(&pub[32]), 1, kP_xy);

    hash_operation_init(hHash, tempBuf);
    hash_hash_update(hHash, HASH_RF_CTRL_ALGO_SM3, kP_xy, 32, HASH_SM3_BLOCK_SIZE);
    hash_hash_update(hHash, HASH_RF_CTRL_ALGO_SM3, msg_in, msg_len, HASH_SM3_BLOCK_SIZE);
    hash_hash_update(hHash, HASH_RF_CTRL_ALGO_SM3, ADDR8P(&kP_xy[32]), 32, HASH_SM3_BLOCK_SIZE);
    hash_hash_finish(hHash, HASH_RF_CTRL_ALGO_SM3, ADDR32P(&cipher_out[64]), HASH_SM3_BLOCK_SIZE, HASH_SM3_DIGEST_WORD_SIZE, 1);

    /* C1 */
    acryp_bn_mul_xyz(rand_k, 0, ADDR32P(sm2_gx), ADDR32P(sm2_gy), 0, cipher_out);

    /* C2 */
    uint32_t *hash_msg;
    hash_msg = (uint32_t*)malloc((msg_len % 32 ? (msg_len/32 + 1) * 8 : msg_len/4)*sizeof(uint32_t) );

    sm3_kdf(hHash, kP_xy, msg_len, hash_msg);

    for (int i = 0; i < msg_len; i++) {
        cipher_out[96 + i] = msg_in[i] ^ ADDR8P(hash_msg)[i];
    }
    free(hash_msg);
}

/**
  * \brief Decryption based on SM2: C1 + C3 + C2
  *
  * \param hHash: pointer to a HASH_HandleTypeDef structure for SM3 hash calculation
  * \param pri: point to private key buffer
  * \param cipher_in: point to ciphertext buffer
  * \param cipher_len: the length of ciphertext in bytes
  * \param plaint_out: point to plaintext buffer, must have enough space, greater than or equal to cipher_len - 96
  */
void sm2_decrypt(HASH_HandleTypeDef* hHash, uint8_t *pri, uint8_t *cipher_in, uint32_t cipher_len, uint8_t *plaint_out)
{
    uint8_t kP_xy[64] = {0};
    acryp_ecc_base_curve_para_init(ADDR32P(sm2_p), ADDR32P(sm2_a), ADDR32P(sm2_b), 8);
    acryp_bn_mul_xyz(ADDR32P(pri), 1, ADDR32P(&cipher_in[0]), ADDR32P(&cipher_in[32]), 1, kP_xy);

    uint32_t *hash_msg;
    hash_msg = (uint32_t*)malloc(((cipher_len - 96) % 32 ? ((cipher_len - 96)/32 + 1) * 8 : (cipher_len - 96)/4)*sizeof(uint32_t) );
    
    sm3_kdf(hHash, kP_xy, (cipher_len - 96), hash_msg);

    for (int i = 0; i < cipher_len - 96; i++) {
        plaint_out[i] = cipher_in[96 + i] ^ ADDR8P(hash_msg)[i];
    }
}
