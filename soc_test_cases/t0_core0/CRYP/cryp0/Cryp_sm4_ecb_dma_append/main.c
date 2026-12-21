#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define PLAINTEXT_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x60)
#define ENCRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x40)
#define DECRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x20)

#define PLAINTEXT_SIZE 16

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void memory_init(uint8_t *buf, uint32_t len)
{
    int i = 0;
    for (; i<len; i++) {
        REG8(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE + i)) = buf[i];  
    }
}

void main(void)
{
    #ifdef MISC_HAS_CRYP0_HAS_CLK
    cryp0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_CRYP0_RST
    cryp0_set_rst(DISABLE);
    cryp0_set_rst(ENABLE);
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
    CRYP_HandleTypeDef cryp_hdl = {0};
    CRYP_DMAInitTypeDef  CRYP_DMAInit = {0};
    uint32_t Ilength;
    uint32_t state = 0; 
    uint8_t SM4_128key[16] = {0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,
                              0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c}; /* key size 128 bits */
    uint8_t SM4_128key_Prepared[16] = {0};
    uint8_t PlainText[PLAINTEXT_SIZE] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
                                         0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f};
    uint8_t ExpectedCypherText[PLAINTEXT_SIZE] = {0x3a, 0xb0, 0xbc, 0x90, 0x36, 0x5d, 0x76, 0x11, 
                                                  0x2a, 0x8e, 0xf8, 0x25, 0xaf, 0x0d, 0xc7, 0xa7}; /* Standard data */
    
    Ilength = PLAINTEXT_SIZE;
    cryp_hdl.reg = CRYP0;
    cryp_hdl.key_slt.key_src = CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY;
    cryp_hdl.AppendingMode = CRYP_APPENDIND_DATA_DMA;
    cryp_hdl.PaddingMode = CRYP_NO_PADDING_MODE;
    udma_pa2m_struct_init(&CRYP_DMAInit.CRYP_UDMA_PAM2M);
    CRYP_DMAInit.CRYP_TX_DMA_CH = CRYP0_TX_DMA_DMA_CH;
    CRYP_DMAInit.CRYP_RX_DMA_CH = CRYP0_RX_DMA_DMA_CH;
    CRYP_DMAInit.CRYP_TX_DMA_IRQ = CRYP0_TX_DMA_DMA_IRQ;
    CRYP_DMAInit.CRYP_RX_DMA_IRQ = CRYP0_RX_DMA_DMA_IRQ;
    CRYP_DMAInit.pa2m_tx_per_sel = UDMA_SEL_CRYP0_TX_DMA; 
    CRYP_DMAInit.pa2m_rx_per_sel = UDMA_SEL_CRYP0_RX_DMA;    
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(&(cryp_hdl.reg->DIN));
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Width = PA2M_MDWIDTH_32BIT;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Mode = PA2M_MODE_NORMAL;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_PER_SEL = UDMA_SEL_CRYP0_TX_DMA;
    cryp_hdl.CRYP_DMAInit = &CRYP_DMAInit;
    
    memory_init(PlainText, PLAINTEXT_SIZE);

    state = cryp_sm4_ecb(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, SM4_128key, (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), Ilength, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("Encrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), ExpectedCypherText, PLAINTEXT_SIZE);
    if (state == ERROR) {
        simulation_fail();
        while (1) {}
    }

    cryp_key_prepare(&cryp_hdl, CRYP_RF_CR_ALGO_SM4, SM4_128key, 128, SM4_128key_Prepared);
    state = cryp_sm4_ecb(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, SM4_128key_Prepared, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ilength, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("Decrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare(PlainText, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), PLAINTEXT_SIZE);
    if (state == ERROR) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}
}
