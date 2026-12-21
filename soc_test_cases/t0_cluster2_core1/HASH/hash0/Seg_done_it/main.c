#include <string.h>
#include "nuclei_sdk_hal.h"

void HASH0_IRQHandler(void)
{
    if (HASH_GetITStatus(HASH0, HASH_RF_INT_STA_SEGINT) != RESET) {
        HASH_ClearITPendingBit(HASH0, HASH_RF_INT_CLR_SEGINTC);
        simulation_pass();
        while(1){}
    }
}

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
    uint32_t cur_message_len, next_message_len; 
    uint32_t H512[16] = {0}; 
    uint32_t h512_rel[16] = {0xd0a62cba, 0xda4f38ad, 0x8e0184a5, 0xbabe7f42, 0x59368452, 0xcbf2db37, 0x4c6ec350, 0x560f7fc8,
                             0xc634066c, 0x4d9a7ed9, 0xe6e85903, 0x6c10978e, 0x09b3fbd6, 0x90984136, 0x5512f63a, 0xcb0c35ff};
    int32_t retVal = 0;
    uint8_t *cur_message = "nuclei-technology_12345678_guangzhou-wuhan-shanghai-beijing-nansha-xian-we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
    uint8_t *next_message = "we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
    ErrStatus ret = 0;
    /* Global interrupt enable*/
    __enable_irq();
    /* register interrupt HASH0_IRQn */
    retVal = ECLIC_Register_IRQ(HASH0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                                  ECLIC_LEVEL_TRIGGER, 1, 0,
                                                  HASH0_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1) {}
    }
    HASH_ITConfig(HASH0, HASH_RF_INT_ENB_SEGIE, ENABLE);
    
    cur_message_len = strlen(cur_message);
    next_message_len = strlen(next_message);
    total_len = cur_message_len + next_message_len;
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    /* first segment */
    ret = HASH_MultiSegment(&hashHandle, HASH_RF_CTRL_ALGO_SHA_512, cur_message, cur_message_len, total_len, 0, H512);

    /* last segment */
    ret = HASH_MultiSegment(&hashHandle, HASH_RF_CTRL_ALGO_SHA_512, next_message, next_message_len, total_len, 0xFFFFFFFF, H512);

    for (int i = 0; i < 16; i++) {
        if (H512[i] != h512_rel[i]) {
            printf("H512 result[%d]: %x, H512 real[%d]: %x \r\n", i, H512[i], i, h512_rel[i]);
            simulation_fail();
            while (1) {}
        } 
    }

    simulation_fail();
    while (1) {}
}
