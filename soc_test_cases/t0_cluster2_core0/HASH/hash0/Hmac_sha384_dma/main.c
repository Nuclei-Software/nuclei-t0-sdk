#include <string.h>
#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define KEY_BLOCKS_ACC_ADDR_BASE          (0xf88000000 + 65536 - 0x400)
#define INPUT_MSG_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x300)
#define KEY_ACC_ADDR_BASE                 (0xf88000000 + 65536 - 0x200)
#define OUTPUT_DIGEST_ACC_ADDR_BASE       (0xf88000000 + 65536 - 0x100)

void memory_init(uint8_t *buf, uint32_t len, uint8_t *key, uint32_t key_len)
{
    int i = 0;
    for (; i < len; i++) {
        REG8(CAL_ADDR(INPUT_MSG_ACC_ADDR_BASE + i)) = buf[i];  
    }
    for (i = 0; i < key_len; i++) {
        REG8(CAL_ADDR(KEY_ACC_ADDR_BASE + i)) = key[i];  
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
    #ifdef MISC_HAS_HSM_UDMA_HAS_CLK
    hsm_udma_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_HSM_UDMA_HAS_CLK
    hsm_udma_set_rst(DISABLE);
    hsm_udma_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    
    HASH_HandleTypeDef hashHandle = {0};
    HASH_DMAInitTypeDef  HASH_DMAInit = {0};
    uint32_t H384[12] = {0};
    uint32_t h384_rel_short_key[12] = {0x4c393247, 0xb377f1c8, 0xa734878f, 0x69f12810, 0x6be7c0e6, 0xfe2ee706, 0x129a770b, 0x32b087b1,
                                       0xe9f1ef51, 0x492fb84c, 0x010d8849, 0x7f6b7c9d};
    uint32_t h384_rel_long_key[12]  = {0x7b764d21, 0x90e29ab0, 0x7dc9faf0, 0x3b61aa40, 0x8ebfc718, 0xc46818b3, 0x259082aa, 0x3cbf49ef, 
                                       0xc39793e5, 0x1666b44a, 0xd3581bdc, 0xb3f0a281};
    uint32_t Src_len;
    uint32_t Key_len;
    uint8_t *Srcdata = "nuclei-technology_12345678_guangzhou-wuhan-shanghai-beijing-we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
    uint8_t *ShortKeydata = "nuclei-technology_12345678";
    uint8_t *LongKeydata = "nuclei-technology_0123456789_guangzhou-wuhan-shanghai-beijing-nansha-xian-we_are_riscv-team_we_work_together_run_to_out_goal_oyea!_we";
    ErrStatus ret = 0;

    Src_len = strlen(Srcdata);
    Key_len = strlen(ShortKeydata);
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_DMA;
    udma_pa2m_struct_init(&HASH_DMAInit.HASH_UDMA_PAM2M);
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(&hashHandle.reg->FIFO);
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Srcdata);
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_BufferSize = HASH_LEN_INTEGER(Src_len, 4);
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_Width = PA2M_MDWIDTH_32BIT;
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_Mode = PA2M_MODE_NORMAL;
    HASH_DMAInit.HASH_UDMA_PAM2M.UDMA_PER_SEL = UDMA_SEL_HASH0_TX_DMA;
    HASH_DMAInit.HASH_TX_DMA_CH = HASH0_TX_DMA_DMA_CH;
    HASH_DMAInit.HASH_TX_DMA_IRQ = HASH0_TX_DMA_DMA_IRQ;
    hashHandle.HASH_DMA_Init = &HASH_DMAInit;
    /* short key */
    memory_init(Srcdata, Src_len, ShortKeydata, Key_len);
    if (ERROR == hmac_hash_key(&hashHandle, HASH_RF_CTRL_ALGO_SHA384, (uint8_t*)(CAL_ADDR(KEY_ACC_ADDR_BASE)), Key_len, HASH_SHA384_BLOCK_SIZE, HASH_SHA384_DIGEST_WORD_SIZE, (uint8_t*)(CAL_ADDR(KEY_BLOCKS_ACC_ADDR_BASE)))) {
        simulation_fail();
        while (1) {}
    }
    ret = hmac_sha384(&hashHandle, (uint8_t*)(CAL_ADDR(KEY_BLOCKS_ACC_ADDR_BASE)), HASH_SHA384_BLOCK_SIZE, (uint8_t*)(CAL_ADDR(INPUT_MSG_ACC_ADDR_BASE)), Src_len, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE))));

    if (ret == ERROR) {
        simulation_fail();
        while (1) {}
    }
 
    for (int i = 0; i < 12; i++) {
        if (h384_rel_short_key[i] != ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]) {
            printf("short key H384[%d]: %x\r\n", i, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]);
            simulation_fail();
            while (1) {}
        } 
    }

    Key_len = strlen(LongKeydata);
    /* long key */
    memory_init(Srcdata, 0, LongKeydata, Key_len);
    if (ERROR == hmac_hash_key(&hashHandle, HASH_RF_CTRL_ALGO_SHA384, (uint8_t*)(CAL_ADDR(KEY_ACC_ADDR_BASE)), Key_len, HASH_SHA384_BLOCK_SIZE, HASH_SHA384_DIGEST_WORD_SIZE, (uint8_t*)(CAL_ADDR(KEY_BLOCKS_ACC_ADDR_BASE)))) {
        simulation_fail();
        while (1) {}
    }
    ret = hmac_sha384(&hashHandle, (uint8_t*)(CAL_ADDR(KEY_BLOCKS_ACC_ADDR_BASE)), HASH_SHA384_BLOCK_SIZE, (uint8_t*)(CAL_ADDR(INPUT_MSG_ACC_ADDR_BASE)), Src_len, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE))));

    if(ret == -1) {
        printf("HMAC_SHA384 TIMEOUT\r\n");
        simulation_fail();
        while (1) {}
    }
 
    for (int i = 0; i < 12; i++) {
        if (h384_rel_long_key[i] != ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]) {
            printf("long key H384[%d]: %x\r\n", i, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]);
            simulation_fail();
            while (1) {}
        } 
    }   
    
    simulation_pass();
    while (1) {}
}
