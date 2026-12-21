#include <string.h>
#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define INPUT_MSG_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x200)
#define OUTPUT_DIGEST_ACC_ADDR_BASE       (0xf88000000 + 65536 - 0x100)

volatile uint32_t Src_len;
volatile uint8_t *Srcdata = "nuclei-technology_12345678_guangzhou-wuhan-shanghai-beijing-we_are_riscv-team_we_work_together_run_to_out_goal_oyea!";
void memory_init()
{
    int i = 0;
    for (; i < Src_len; i++) {
        REG8(CAL_ADDR(INPUT_MSG_ACC_ADDR_BASE + i)) = Srcdata[i];  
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
    uint32_t H256[8] = {0}; 
    uint32_t H256_ref[8] = {0x5a1c3809, 0x79dd9b0b, 0x5a147b74, 0x54a6d516, 0xfa0b19ed, 0x6102a32d, 0xeaed8469, 0xa7d82049}; 
    ErrStatus ret = 0;

    Src_len = strlen((const char*)Srcdata);
    memory_init();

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

    ret = hash_sha256(&hashHandle, (uint8_t*)(CAL_ADDR(INPUT_MSG_ACC_ADDR_BASE)), Src_len, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE))));

    if(ret == ERROR) {
        printf("hash_sha256 TIMEOUT\r\n");
        simulation_fail();
        while (1) {}
    }
    for (int i = 0; i < 8; i++) {
        if (H256_ref[i] != ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]) {
            printf("H256[%d]: %x\r\n", i, ((uint32_t*)(CAL_ADDR(OUTPUT_DIGEST_ACC_ADDR_BASE)))[i]);
            simulation_fail();
            while (1) {}
        }
    }  
    
    simulation_pass();
    while (1) {}
}
