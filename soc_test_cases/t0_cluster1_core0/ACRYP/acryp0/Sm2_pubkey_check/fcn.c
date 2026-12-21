#include "fcn.h"
#include <string.h>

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

uint32_t* acryp_ram = (uint32_t*) ACRYP0_RAM_BASE;   /*!< point to SRAM base address used by internal logic during computation */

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

static void sm2_cal_priPA(uint32_t *num_big, uint32_t *point_x, uint32_t *point_y, uint32_t *new_point_x, uint32_t *new_point_y)
{
    
    for (int i = 0; i < 8; i++) {
        acryp_ram[SM2_ECC_GX_ADDR + i] = point_x[i];
        acryp_ram[SM2_ECC_GY_ADDR + i] = point_y[i];
        acryp_ram[SM2_ECC_KEY_ADDR + i] = __REV(num_big[7 - i]);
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

void sm2_pubkey_get(uint8_t *pub, uint8_t *pri)
{   
    sm2_base_para_init();
    /* [k]G */
    uint32_t temp_x[9] = {0};
    uint32_t temp_y[9] = {0};
    sm2_cal_priPA(ADDR32P(pri), ADDR32P(sm2_gx), ADDR32P(sm2_gy), temp_x, temp_y);
    for (int i = 0; i < 8; i++) {
        ADDR32P(pub)[i] = __REV(temp_x[7 - i]);
        ADDR32P(pub + 32)[i] = __REV(temp_y[7 - i]);
    }
}
