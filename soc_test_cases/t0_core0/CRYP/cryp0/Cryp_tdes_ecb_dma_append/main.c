#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define PLAINTEXT_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x30)
#define ENCRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x20)
#define DECRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x10)

/* Exported macro ------------------------------------------------------------*/
#define PLAIN_TEXT_SIZE              8
/* Private define ------------------------------------------------------------*/
/* key : 192 bits  */
uint8_t TDESkey[24] = {0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF,  /* key 1 */
                       0xFE,0xDC,0xBA,0x98,0x76,0x54,0x32,0x10,  /* key 2 */
                       0x89,0xAB,0xCD,0xEF,0x01,0x23,0x45,0x67}; /* key 3 */
uint8_t Plaintext[PLAIN_TEXT_SIZE] = {0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38}; /* Plaintext */

/* initialization vector */
uint8_t IV_1[8] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07};
uint8_t ExpectedCypherText[PLAIN_TEXT_SIZE] = {0x50, 0x08, 0x77, 0xCB, 0x7B, 0x95, 0xBC, 0x0C}; /* Standard data */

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

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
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

    memory_init(Plaintext, PLAIN_TEXT_SIZE);
    /* Encrypt the plaintext message */
    state = cryp_tdes_ecb(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, TDESkey, 192, (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), PLAIN_TEXT_SIZE, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("Encrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), ExpectedCypherText, PLAIN_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("Encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    
    /* Decrypt the plaintext message */
    state = cryp_tdes_ecb(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, TDESkey, 192, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), PLAIN_TEXT_SIZE, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("Decrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare(Plaintext, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), PLAIN_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("Decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}   
}
