#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define PLAINTEXT_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x500)
#define AAD_ACC_ADDR_BASE                 (0xf88000000 + 65536 - 0x400)
#define ENCRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x300)
#define DECRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x200)
#define MAC_DATA_ACC_ADDR_BASE            (0xf88000000 + 65536 - 0x100)

#define AAD_SIZE  19
#define P_SIZE    20
#define P_LEN     CRYP_LEN_INTEGER(P_SIZE, 16)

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

void memory_init(uint8_t *plaintext, uint32_t len, uint8_t *aad, uint32_t aadLen)
{
    for (int i = 0; i < len; i++) {
        REG8(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE + i)) = plaintext[i];  
    }
    for (int i = 0; i < aadLen; i++) {
        REG8(CAL_ADDR(AAD_ACC_ADDR_BASE + i)) = aad[i];  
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
    uint8_t InitVector[16] = {0x5c, 0xf6, 0x38, 0x88, 0xe6, 0xaa, 0x85, 0xad, 0xc8, 0xfb, 0x92, 0xa5, 0x00, 0x00, 0x00, 0x01};
    uint8_t SM4_key[16] = {0xe6, 0xab, 0x1d, 0xf7, 0xef, 0x2a, 0x05, 0x72, 0x0c, 0x33, 0xf6, 0x79, 0x24, 0xba, 0x31, 0xf4};
    uint8_t ExpectedCypherText[P_SIZE] = {0x13, 0xdd, 0x0f, 0x49, 0x70, 0xf0, 0x5c, 0x32, 0x5f, 0x28, 0x50, 0xdc, 0x27, 0x8b, 0xde, 0xbf, 0xe9, 0xcb, 0x5e, 0xd4};
    uint8_t ExpectedTAG[16] = {0x40, 0x49, 0x26, 0xa3, 0xe1, 0x5c, 0xc4, 0x4b, 0x53, 0x49, 0xa0, 0x01, 0xe9, 0xf9, 0x49, 0x25};
    uint8_t PlainText[P_SIZE] = {0xfe, 0x74, 0xf7, 0xbd, 0xd7, 0xee, 0x4d, 0xc0, 0x11, 0xfe, 0x2c, 0x4d, 0xd5, 0x54, 0xcd, 0x8c, 0x8e, 0x6e, 0xdd, 0x66};
    uint8_t HeaderMessage[AAD_SIZE] = {0x77, 0xe2, 0x62, 0x0f, 0xe0, 0xf3, 0x2d, 0x6c, 0x9e, 0xc7, 0x27, 0xb0, 0x3f, 0x3b, 0x63, 0xdb, 0x3e, 0x54, 0x76};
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

    memory_init(PlainText, P_SIZE, HeaderMessage, AAD_SIZE);

    state = cryp_sm4_gcm(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, (uint32_t*)(InitVector), (uint32_t*)(SM4_key), (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), P_SIZE, (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), AAD_SIZE, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)));
    if (state == SUCCESS) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), ExpectedCypherText, P_SIZE) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), ExpectedTAG, 16);
    } else {
        simulation_fail();
        while (1);
    }
    if (state == ERROR) {
        simulation_fail();
        while (1);
    }

    state = cryp_sm4_gcm(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, (uint32_t*)(InitVector), (uint32_t*)(SM4_key), (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), P_SIZE, (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), AAD_SIZE, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)));
    if (state == SUCCESS) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), PlainText, P_SIZE) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), ExpectedTAG, 16);
    } else {
        simulation_fail();
        while (1);
    }
    if (state == ERROR) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1);
}
