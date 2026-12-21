#include <string.h>
#include "nuclei_sdk_hal.h"

#define FULL_SEGMENT_NUMS        6

void main(void)
{  
    #ifdef MISC_HAS_HASH0_HAS_CLK
    hash0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_HASH0_RST
    hash0_set_rst(DISABLE);
    hash0_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    
    HASH_HandleTypeDef hashHandle = {0};
    uint64_t total_len;
    uint32_t full_message_len, last_message_len; 
    uint32_t H512[16] = {0}; 
    uint32_t h512_rel[16]={0xf7cacee0, 0x08505fbe, 0x58453da9, 0x9145991d, 0x3ea5c9b6, 0x8997919c, 0xd1f8bf0b, 0x3c9902e5, 
                           0x792cebfe, 0xd715fdca, 0x3fcce4f6, 0x1c6a94ca, 0xa3c61180, 0x4a4f6077, 0x7251292d, 0x0c8a619d};
    uint8_t *full_message = "nuclei-technology_12345678_guangzhou-wuhan-shanghai-beijing-nansha-xian-we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
    uint8_t *last_message = "we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
    ErrStatus ret = 0;
    
    full_message_len = strlen(full_message);
    last_message_len = strlen(last_message);
    total_len = (uint64_t)full_message_len * FULL_SEGMENT_NUMS + last_message_len;
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    /* full segment */
    for (int i = 0; i < FULL_SEGMENT_NUMS; i++) {
        ret = hash_multi_segment(&hashHandle, HASH_RF_CTRL_ALGO_SHA_512, full_message, full_message_len, total_len, i, H512);
        if (ret == ERROR) {
            simulation_fail();
            while (1) {}
        }
    }

    /* last segment */
    ret = hash_multi_segment(&hashHandle, HASH_RF_CTRL_ALGO_SHA_512, last_message, last_message_len, total_len, 0xFFFFFFFF, H512);
    if (ret == ERROR) {
        simulation_fail();
        while (1) {}
    }

    for (int i = 0; i < 16; i++) {
        if (H512[i] != h512_rel[i]) {
            printf("H512 result[%d]: %x, H512 real[%d]: %x \r\n", i, H512[i], i, h512_rel[i]);
            simulation_fail();
            while (1) {}
        } 
    }

    simulation_pass();
    while (1) {}
}
