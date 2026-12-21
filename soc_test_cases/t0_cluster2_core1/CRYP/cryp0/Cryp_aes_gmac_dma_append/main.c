#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define AAD_ACC_ADDR_BASE                 (0xf88000000 + 65536 - 0x200)
#define MAC_DATA_ACC_ADDR_BASE            (0xf88000000 + 65536 - 0x100)

#define ADD1_LENGTH        19
#define ADD2_LENGTH        32
#define ADD3_LENGTH        39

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
        REG8(CAL_ADDR(AAD_ACC_ADDR_BASE + i)) = buf[i];  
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
    uint8_t state = 0;
    /* IV: valid is first 96bits, the last word must set to 0x01 */
    uint8_t InitVector[16] = {0x6, 0x27, 0x5, 0x21, 0x95, 0xa1, 0x40, 0xd3, 0x90, 0x22, 0xb7, 0x92, 0x00, 0x00, 0x00, 0x01};
    uint8_t AES128key[16] = {0xfa, 0x8, 0x4a, 0x2c, 0x27, 0x50, 0xa2, 0xee, 0x8c, 0xa6, 0xe9, 0x8e, 0xa5, 0x8, 0xd5, 0x80};
    uint8_t AES192key[24] = {0x27, 0x50, 0xa2, 0xee, 0x8c, 0xa6, 0xe9, 0x8e, 0xfa, 0x8, 0x4a, 0x2c, 0x27, 0x50, 0xa2, 0xee, 0x8c, 0xa6, 0xe9, 0x8e, 0xa5, 0x8, 0xd5, 0x80};
    uint8_t AES256key[32] = {0x50, 0xa2, 0xee, 0x8c, 0x27, 0x50, 0x27, 0x50, 0xa2, 0xee, 0xa2, 0xee, 0x8c, 0xa6, 0xe9, 0x8e, 0xfa, 0x8, 0x4a, 0x2c, 0x27, 0x50, 0xa2, 0xee, 0x8c, 0xa6, 0xe9, 0x8e, 0xa5, 0x8, 0xd5, 0x80};
    uint8_t ExpectedTAG_128Key[16] = {0x5e, 0xc0, 0xb0, 0x2f, 0xf9, 0x1a, 0xbd, 0xea, 0x56, 0xe1, 0x7a, 0x54, 0xbe, 0xfa, 0x74, 0xd5};
    uint8_t ExpectedTAG_192Key[16] = {0xf6, 0x60, 0x5b, 0x75, 0x59, 0x5e, 0x90, 0xd8, 0x86, 0xed, 0x75, 0x39, 0x62, 0xc6, 0xd8, 0xb2};
    uint8_t ExpectedTAG_256Key[16] = {0xcf, 0xc2, 0x47, 0x79, 0xb5, 0x4f, 0x2f, 0x25, 0x7e, 0x75, 0x91, 0xa, 0x3b, 0x77, 0x63, 0x9b};
    uint8_t AuthentaicatedData_128Key[ADD1_LENGTH] = {0x1f, 0x6a, 0x3, 0x98, 0x88, 0x1c, 0xe1, 0x1, 0x14, 0x18, 0x2f, 0x77, 0x5a, 0x75, 0x2, 0xa0, 0x75, 0xf2, 0xc5};
    uint8_t AuthentaicatedData_192Key[ADD2_LENGTH] = {0x14, 0x18, 0x2, 0xa0, 0x75, 0x98, 0x88, 0x1c, 0xe1, 0x1, 0x14, 0x18, 0x2f, 0x1f, 0x6a, 0x3, 0x98, 0x88, 0x1c, 0xe1, 0x1, 0x14, 0x18, 0x2f, 0x77, 0x5a, 0x75, 0x2, 0xa0, 0x75, 0xf2, 0xc5};
    uint8_t AuthentaicatedData_256Key[ADD3_LENGTH] = {0x18, 0x2f, 0x75, 0x98, 0x88, 0x1f, 0x14, 0x88, 0x18, 0x2, 0xa0, 0x75, 0x98, 0x88, 0x1c, 0xe1, 0x1, 0x14, 0x18, 0x2f, 0x1f, 0x6a, 0x3, 0x98, 0x88, 0x1c, 0xe1, 0x1, 0x14, 0x18, 0x2f, 0x77, 0x5a, 0x75, 0x2, 0xa0, 0x75, 0xf2, 0xc5};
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

    /****************************************/
    /*               AES 128                */
    /****************************************/
    memory_init(AuthentaicatedData_128Key, ADD1_LENGTH);
    state = cryp_aes_gmac(&cryp_hdl, 
                          CRYP_RF_CR_ALGODIR_ENCRYPT, 
                          (uint32_t*)(InitVector), 
                          (uint32_t*)(AES128key), 
                          128, 
                          (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                          ADD1_LENGTH, 
                          (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)));
    if (state == SUCCESS) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), ExpectedTAG_128Key, 16);
    } else {
    #ifndef CFG_SIMULATION
        printf("Authentaicate fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /****************************************/
    /*               AES 192                */
    /****************************************/
    memory_init(AuthentaicatedData_192Key, ADD2_LENGTH);
    state = cryp_aes_gmac(&cryp_hdl, 
                          CRYP_RF_CR_ALGODIR_ENCRYPT, 
                          (uint32_t*)(InitVector), 
                          (uint32_t*)(AES192key), 
                          192, 
                          (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                          ADD2_LENGTH, 
                          (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)));
    if (state == SUCCESS) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), ExpectedTAG_192Key, 16);
    } else {
    #ifndef CFG_SIMULATION
        printf("Authentaicate fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /****************************************/
    /*               AES 256                */
    /****************************************/
    memory_init(AuthentaicatedData_256Key, ADD3_LENGTH);
    state = cryp_aes_gmac(&cryp_hdl, 
                          CRYP_RF_CR_ALGODIR_ENCRYPT, 
                          (uint32_t*)(InitVector), 
                          (uint32_t*)(AES256key), 
                          256, 
                          (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                          ADD3_LENGTH, 
                          (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)));
    if (state == SUCCESS) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), ExpectedTAG_256Key, 16);
    } else {
    #ifndef CFG_SIMULATION
        printf("Authentaicate fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    } else {
        simulation_pass();
    }

    while (1) {}
}
