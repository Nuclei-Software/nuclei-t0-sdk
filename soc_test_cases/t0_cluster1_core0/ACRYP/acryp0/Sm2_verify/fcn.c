#include "fcn.h"
#include <string.h>
#include <stdlib.h>

const uint32_t sm2_rr[SM2_RR_LEN] = {0, 0, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, 0, 0, 0,
                                   0, 0, 1};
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

const uint32_t sm2_n[8] = {0x39D54123, 0x53BBF409, 0x21C6052B, 0x7203DF6B, 
                           0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFE};

const uint8_t sm2_df_id[16] = {0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 
                               0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38};

uint32_t* acryp_ram = (uint32_t*) ACRYP0_RAM_BASE;   /*!< point to SRAM base address used by internal logic during computation */

static void memory_clear_zero(uint8_t *buf, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        buf[i] = 0;
    }
}

static void sm2_cal_za(uint32_t *za, uint16_t user_id_bits, const uint8_t *user_id, uint8_t *pub)
{
    
    int cnt = 0;
    uint32_t id_len = user_id_bits / 8;
    uint8_t *za_bf_hash;
    za_bf_hash = (uint8_t*)malloc((194 + id_len)*sizeof(uint8_t) );
    
    za_bf_hash[cnt++] = user_id_bits >> 8;
    za_bf_hash[cnt++] = user_id_bits;
    for (uint32_t i = 0; i < id_len; i++) {
        za_bf_hash[cnt++] = user_id[i];
    }

    for (int i = 31; i > 0; i -= 4) {
        za_bf_hash[cnt++] = sm2_a[i/4] >> 24;
        za_bf_hash[cnt++] = sm2_a[i/4] >> 16;
        za_bf_hash[cnt++] = sm2_a[i/4] >> 8;
        za_bf_hash[cnt++] = sm2_a[i/4] >> 0;
    }
    
    for (int i = 31; i > 0; i -= 4) {
        za_bf_hash[cnt++] = sm2_b[i/4] >> 24;
        za_bf_hash[cnt++] = sm2_b[i/4] >> 16;
        za_bf_hash[cnt++] = sm2_b[i/4] >> 8;
        za_bf_hash[cnt++] = sm2_b[i/4] >> 0;
    }
    
    for (int i = 31; i > 0; i -= 4) {
        za_bf_hash[cnt++] = sm2_gx[i/4] >> 24;
        za_bf_hash[cnt++] = sm2_gx[i/4] >> 16;
        za_bf_hash[cnt++] = sm2_gx[i/4] >> 8;
        za_bf_hash[cnt++] = sm2_gx[i/4] >> 0;
    }
    
    for (int i = 31; i > 0; i -= 4) {
        za_bf_hash[cnt++] = sm2_gy[i/4] >> 24;
        za_bf_hash[cnt++] = sm2_gy[i/4] >> 16;
        za_bf_hash[cnt++] = sm2_gy[i/4] >> 8;
        za_bf_hash[cnt++] = sm2_gy[i/4] >> 0;
    }
    
    for (int i = 0; i < 64; i++) {
        za_bf_hash[cnt++] = pub[i];
    }

    HASH_HandleTypeDef hashHandle = {0};
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    
    hash_sm3(&hashHandle, za_bf_hash, 194 + id_len, za);
    free(za_bf_hash);
}

static void sm2_cal_e(uint32_t *e, uint32_t *za, uint8_t *message, uint32_t len)
{
    
    int cnt = 0;
    uint8_t e_bf_hash[32 + len];
    for (int i = 0; i < 8; i++) {
        e_bf_hash[cnt++] = za[i] >> 24;
        e_bf_hash[cnt++] = za[i] >> 16;
        e_bf_hash[cnt++] = za[i] >> 8;
        e_bf_hash[cnt++] = za[i];
    }
    for (int i = 0; i < len; i++) {
        e_bf_hash[cnt++] = message[i];
    }

    HASH_HandleTypeDef hashHandle = {0};
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    
    hash_sm3(&hashHandle, e_bf_hash, 32 + len, (uint32_t *)e);
}

static uint8_t sm2_signature_check(uint32_t *sig)
{
    /* r or s */
    
    uint8_t zero_cnt = 0;
    for (int i = 0; i < 8; i++) {
        if (sig[i] == 0) {
            zero_cnt++;
        }
        if (zero_cnt == 8) {
            debug("zero\r\n");
            return 0;
        }
        acryp_ram[SM2_MMAC_OP1_ADDR + i] = __REV(sig[7 - i]);
        acryp_ram[SM2_MMAC_OP2_ADDR + i] = sm2_n[i];       
    }
    acryp_ram[SM2_MMAC_OP1_ADDR + 8] = 0;  
    acryp_ram[SM2_MMAC_OP2_ADDR + 8] = 0;

    /* MMAC coefficient init & configure */
    mac_coefficient_t mac_coe;
    mac_coe.diven = 0;            
    mac_coe.c0 = 1;               
    mac_coe.c1 = 1;               
    mac_coe.c2 = 1;               
    mac_coe.mmac_op0 = 0;  
    mac_coe.mmac_op1 = 0;         
    mac_coe.two_terms = 1;        
    acryp_background_config_opmmac(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, 8);
    /* Start operaion */
    acryp_op_mmac_func(ACRYP0, &mac_coe, SM2_MMAC_OP1_ADDR, SM2_MMAC_OP2_ADDR, 0, SM2_MMAC_RES_ADDR); 

    if (acryp_ram[SM2_MMAC_RES_ADDR + 8] == 0) {
        debug("equal to or greater than n!\r\n");
        return 0;
    }    
    return 1;
}

static uint8_t sm2_cal_t(uint32_t *t, uint32_t *signature)
{
    /* r + s */
    
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_MMAC_OP1_ADDR + i] = __REV(signature[7 - i]);
        acryp_ram[SM2_MMAC_OP2_ADDR + i] = __REV(signature[15 - i]);
    }
    acryp_ram[SM2_MMAC_OP1_ADDR + 8] = 0;  
    acryp_ram[SM2_MMAC_OP2_ADDR + 8] = 0;

    /* MMAC coefficient init & configure */
    mac_coefficient_t mac_coe = {0};
    mac_coe.diven = 0;            
    mac_coe.c0 = 1;               
    mac_coe.c1 = 1;               
    mac_coe.c2 = 1;               
    mac_coe.mmac_op0 = 1;         
    mac_coe.mmac_op1 = 0;         
    mac_coe.two_terms = 1;        
    acryp_background_config_opmmac(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, 8);
    /* Start operaion */
    acryp_op_mmac_func(ACRYP0, &mac_coe, SM2_MMAC_OP1_ADDR, SM2_MMAC_OP2_ADDR, 0, SM2_MMAC_RES_ADDR); 

    /* (r + s) mod n */
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_MMAC_OP3_ADDR + i] = sm2_n[i];
    }  
    acryp_ram[SM2_MMAC_OP3_ADDR + 8] = 0;
    /* Configure & start operaion */
    acryp_background_config_opmod(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, 8, 8);
    acryp_op_mod_func(ACRYP0, SM2_MMAC_RES_ADDR, SM2_MMAC_OP3_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU);
    uint8_t zero_cnt = 0;
    for (uint16_t i = 0; i < 8; i++) {      
        t[i] = acryp_ram[SM2_MMAC_RES_ADDR + i];
        if (t[i] == 0) {
            zero_cnt++;
        }
    } 
    if (zero_cnt != 8) {
        return 1;
    } else {
        debug("t = 0!\r\n");
        return 0;
    }
}

static void sm2_base_para_init(void)
{
    
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_ECC_N_ADDR + i] = sm2_p[i];
        acryp_ram[SM2_ECC_A_ADDR + i] = sm2_a[i];
        acryp_ram[SM2_ECC_B_ADDR + i] = sm2_b[i];
        acryp_ram[SM2_ECC_N_M2_ADDR + i] = sm2_p[i];
    }
    acryp_ram[SM2_ECC_N_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_A_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_B_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_N_M2_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_N_M2_ADDR] = acryp_ram[SM2_ECC_N_M2_ADDR] - 2;
    for (int i = 0; i < SM2_RR_LEN; i++) {
        acryp_ram[SM2_ECC_RR_ADDR + i] = sm2_rr[i];
    }
    acryp_ram[SM2_ECC_RR_ADDR + SM2_RR_LEN] = 0;

    acryp_ecc_sw_background_init_addr(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, SM2_ECC_N_ADDR, SM2_ECC_RR_ADDR, SM2_ECC_A_ADDR, SM2_ECC_B_ADDR, SM2_ECC_N_M2_ADDR, SM2_N_LEN);
}

void sm2_cal_sG(uint32_t *num_big, uint32_t *point_x, uint32_t *point_y, uint32_t *new_point_x, uint32_t *new_point_y, uint32_t *new_point_z)
{
    
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_ECC_GX_ADDR + i] = point_x[i];
        acryp_ram[SM2_ECC_GY_ADDR + i] = point_y[i];
        acryp_ram[SM2_ECC_GZ_ADDR + i] = 0;
        acryp_ram[SM2_ECC_KEY_ADDR + i] = __REV(num_big[7 - i]);        
    }
    acryp_ram[SM2_ECC_GX_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_GY_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_GZ_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_GZ_ADDR] = 1;
    acryp_ram[SM2_ECC_KEY_ADDR + 8] = 0;

    /* OP_KMUL */
    acryp_op_kmul_func_addr(ACRYP0, SM2_ECC_GX_ADDR, SM2_ECC_GY_ADDR, SM2_ECC_GZ_ADDR, SM2_ECC_KEY_ADDR, 8, ACRYP_RF_CTRLOPT_PTC_C_PRJ);
    uint16_t var_size = ACRYP0->VARSIZE;
    for (uint16_t i = 0; i < 9; i++) {
        new_point_x[i] = acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 11 * var_size + i];
        new_point_y[i] = acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 12 * var_size + i];
        new_point_z[i] = acryp_ram[ACRYP_INNER_AVLAIABLE_RAM_SIZE - 13 * var_size + i];
    }
}

static void sm2_cal_tPA(uint32_t *num_big, uint32_t *point_x, uint32_t *point_y, uint32_t *new_point_x, uint32_t *new_point_y)
{
    
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_ECC_GX_ADDR + i] = __REV(point_x[7 - i]);
        acryp_ram[SM2_ECC_GY_ADDR + i] = __REV(point_y[7 - i]);
        acryp_ram[SM2_ECC_KEY_ADDR + i] = num_big[i];
    }
    acryp_ram[SM2_ECC_GX_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_GY_ADDR + 8] = 0;
    acryp_ram[SM2_ECC_KEY_ADDR + 8] = 0;

    /* OP_KMUL */
    acryp_op_kmul_func_addr(ACRYP0, SM2_ECC_GX_ADDR, SM2_ECC_GY_ADDR, SM2_ECC_GZ_ADDR, SM2_ECC_KEY_ADDR, 8, ACRYP_RF_CTRLOPT_PTC_C_AFF);
    for (uint16_t i = 0; i < 9; i++) {      
        new_point_x[i] = acryp_ram[SM2_ECC_GX_ADDR + i];
        new_point_y[i] = acryp_ram[SM2_ECC_GY_ADDR + i];
    }
}

static void sm2_point_add(uint32_t *p1_x, uint32_t *p1_y, uint32_t *p1_z, uint32_t *p2_x, uint32_t *p2_y, uint32_t p_len)
{
    for (int i = 0; i < p_len; i++) {
        acryp_ram[SM2_ECC_GX_ADDR + i] = p1_x[i];
        acryp_ram[SM2_ECC_GY_ADDR + i] = p1_y[i];
        acryp_ram[SM2_ECC_GZ_ADDR + i] = p1_z[i];
        acryp_ram[SM2_ECC_QX_ADDR + i] = p2_x[i];
        acryp_ram[SM2_ECC_QY_ADDR + i] = p2_y[i];
    }

    /*transfer Gx/GY/GZ/QX/QY to montmult form*/
    acryp_op_montmult_func( ACRYP0, SM2_ECC_QX_ADDR, SM2_ECC_RR_ADDR, SM2_ECC_QX_ADDR, ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT);
    acryp_op_montmult_func( ACRYP0, SM2_ECC_QY_ADDR, SM2_ECC_RR_ADDR, SM2_ECC_QY_ADDR, ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT);

    /*POINT_ADD*/
    acryp_op_point_add_func_addr(ACRYP0, SM2_ECC_GX_ADDR, SM2_ECC_GY_ADDR, SM2_ECC_GZ_ADDR, SM2_ECC_QX_ADDR, SM2_ECC_QY_ADDR, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP);

    /*OP_PTC-transfer to Affine coordinates and exit montmult*/
    acryp_op_ptc_func(ACRYP0, SM2_ECC_GX_ADDR, SM2_ECC_GY_ADDR, SM2_ECC_GZ_ADDR);

    acryp_background_config_opmod(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, 8, 8);
    acryp_op_mod_func( ACRYP0, SM2_ECC_GX_ADDR, SM2_ECC_N_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);
    
    for (int i = 0; i < 8; i++) {
        p1_x[i] = acryp_ram[SM2_ECC_GX_ADDR + i];
    }
} 

static void sm2_cal_r(uint32_t *x, uint32_t *y, uint32_t len)
{
    for (int i = 0; i < len; i++) {
        acryp_ram[SM2_MMAC_OP1_ADDR + i] = x[len - 1 - i];
        acryp_ram[SM2_MMAC_OP2_ADDR + i] = y[i];
    } 
    acryp_ram[SM2_MMAC_OP1_ADDR + len] = 0;
    acryp_ram[SM2_MMAC_OP2_ADDR + len] = 0;

    /* MMAC coefficient init & configure */
    mac_coefficient_t mac_coe = {0};
    mac_coe.diven = 0;            
    mac_coe.c0 = 1;               
    mac_coe.c1 = 1;               
    mac_coe.c2 = 1;               
    mac_coe.mmac_op0 = 1;         
    mac_coe.mmac_op1 = 0;         
    mac_coe.two_terms = 1;        
    acryp_background_config_opmmac(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, len);
    /* Start operaion */
    acryp_op_mmac_func(ACRYP0, &mac_coe, SM2_MMAC_OP1_ADDR, SM2_MMAC_OP2_ADDR, 0, SM2_MMAC_RES_ADDR); 

    /* mod n */
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_MMAC_OP3_ADDR + i] = sm2_n[i];
    }
    acryp_ram[SM2_MMAC_OP3_ADDR + 8] = 0;
    /* Configure & start operaion */
    acryp_background_config_opmod(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, 8, 8);
    acryp_op_mod_func(ACRYP0, SM2_MMAC_RES_ADDR, SM2_MMAC_OP3_ADDR, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU);
    for (uint16_t i = 0; i < 8; i++) {      
        x[i] = acryp_ram[SM2_MMAC_RES_ADDR + i];
    } 
}

uint8_t sm2_verify(uint8_t *signature, uint8_t *pub, uint8_t *message, uint32_t len)
{
    
    if (!sm2_signature_check((uint32_t*)(signature))) {
        return ERROR;
    }
    if (!sm2_signature_check((uint32_t*)(&signature[32]))) {
        return ERROR;
    }
    
    /* caculate ZA */
    uint32_t temp_e[8] = {0};
    sm2_cal_za(temp_e, 16 * 8, sm2_df_id, (uint8_t*)(pub));

    /* caculate e */
    sm2_cal_e(temp_e, temp_e, (uint8_t*)(message), len);

    /* t = (r + s) mod n */
    uint32_t temp_t[8] = {0};
    if (!sm2_cal_t(temp_t, (uint32_t*)(signature))) {
        return ERROR;
    }

    /* [s]G */
    uint32_t temp_x1[9] = {0};
    uint32_t temp_y1[9] = {0};
    uint32_t temp_z1[9] = {0};
    sm2_base_para_init();
    sm2_cal_sG((uint32_t*)(&signature[32]), (uint32_t*)(sm2_gx), (uint32_t*)(sm2_gy), temp_x1, temp_y1, temp_z1);

    /* [t]PA */
    uint32_t temp_x2[9] = {0};
    uint32_t temp_y2[9] = {0};
    sm2_cal_tPA((uint32_t*)(temp_t), (uint32_t*)(&pub[0]), (uint32_t*)(&pub[32]), temp_x2, temp_y2);

    /* [t]PA + [s]G */
    sm2_point_add(temp_x1, temp_y1, temp_z1, temp_x2, temp_y2, 9);

    /* R = (e + x) mod n */
    sm2_cal_r(temp_e, temp_x1, 8);

    for (int i = 0; i < 8; i ++) {
        if (__REV(((uint32_t*)(signature))[7 - i]) != temp_e[i]) {
            return ERROR;
        }
    }
    return SUCCESS;
}
