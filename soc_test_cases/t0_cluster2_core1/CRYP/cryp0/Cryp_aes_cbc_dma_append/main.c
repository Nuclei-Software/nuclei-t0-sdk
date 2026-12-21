#include "nuclei_sdk_hal.h"

/* DMA mode, the address must be aligned */
#define PLAINTEXT_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x300)
#define ENCRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x200)
#define DECRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x100)

#define AES_TEXT_SIZE    64 /* 16 x 4, 4 blocks*/

uint8_t AES128key[16] = {0x2b,0x7e,0x15,0x16,0x28,0xae,0xd2,0xa6,
                         0xab,0xf7,0x15,0x88,0x09,0xcf,0x4f,0x3c}; /* key size 128 bits */

uint8_t AES192key[24] = {0x8e,0x73,0xb0,0xf7,0xda,0x0e,0x64,0x52,
                         0xc8,0x10,0xf3,0x2b,0x80,0x90,0x79,0xe5,
                         0x62,0xf8,0xea,0xd2,0x52,0x2c,0x6b,0x7b}; /* key size 192 bits */

uint8_t AES256key[32] = {0x60,0x3d,0xeb,0x10,0x15,0xca,0x71,0xbe,
                         0x2b,0x73,0xae,0xf0,0x85,0x7d,0x77,0x81,
                         0x1f,0x35,0x2c,0x07,0x3b,0x61,0x08,0xd7,
                         0x2d,0x98,0x10,0xa3,0x09,0x14,0xdf,0xf4}; /* key size 256 bits */

uint8_t PlainText[AES_TEXT_SIZE] =  { 0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
                                        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
                                        0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c,
                                        0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
                                        0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11,
                                        0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
                                        0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17,
                                        0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10 };

void memory_init()
{
    int i = 0;
    for (; i<AES_TEXT_SIZE; i++) {
        REG8(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE + i)) = PlainText[i];  
    }
}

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
    uint32_t Ilength = 0;
    /* AES CBC & ECB mode used in decryption*/
    uint8_t AES128key_Prepared[16] = {0};
    uint8_t AES192key_Prepared[24] = {0};
    uint8_t AES256key_Prepared[32] = {0};
    uint8_t Ciphertext_128key[AES_TEXT_SIZE] =  { 0x76, 0x49, 0xAB, 0xAC, 0x81, 0x19, 0xB2, 0x46, 0xCE, 0xE9, 0x8E, 0x9B, 0x12, 0xE9, 0x19, 0x7D, 
                                                  0x50, 0x86, 0xCB, 0x9B, 0x50, 0x72, 0x19, 0xEE, 0x95, 0xDB, 0x11, 0x3A, 0x91, 0x76, 0x78, 0xB2, 
                                                  0x73, 0xBE, 0xD6, 0xB8, 0xE3, 0xC1, 0x74, 0x3B, 0x71, 0x16, 0xE6, 0x9E, 0x22, 0x22, 0x95, 0x16,
                                                  0x3F, 0xF1, 0xCA, 0xA1, 0x68, 0x1F, 0xAC, 0x09, 0x12, 0x0E, 0xCA, 0x30, 0x75, 0x86, 0xE1, 0xA7};
    uint8_t Ciphertext_192key[AES_TEXT_SIZE] =  { 0x4F, 0x02, 0x1D, 0xB2, 0x43, 0xBC, 0x63, 0x3D, 0x71, 0x78, 0x18, 0x3A, 0x9F, 0xA0, 0x71, 0xE8,
                                                  0xB4, 0xD9, 0xAD, 0xA9, 0xAD, 0x7D, 0xED, 0xF4, 0xE5, 0xE7, 0x38, 0x76, 0x3F, 0x69, 0x14, 0x5A,
                                                  0x57, 0x1B, 0x24, 0x20, 0x12, 0xFB, 0x7A, 0xE0, 0x7F, 0xA9, 0xBA, 0xAC, 0x3D, 0xF1, 0x02, 0xE0,
                                                  0x08, 0xB0, 0xE2, 0x79, 0x88, 0x59, 0x88, 0x81, 0xD9, 0x20, 0xA9, 0xE6, 0x4F, 0x56, 0x15, 0xCD};
    uint8_t Ciphertext_256key[AES_TEXT_SIZE] =  { 0xF5, 0x8C, 0x4C, 0x04, 0xD6, 0xE5, 0xF1, 0xBA, 0x77, 0x9E, 0xAB, 0xFB, 0x5F, 0x7B, 0xFB, 0xD6,
                                                  0x9C, 0xFC, 0x4E, 0x96, 0x7E, 0xDB, 0x80, 0x8D, 0x67, 0x9F, 0x77, 0x7B, 0xC6, 0x70, 0x2C, 0x7D,
                                                  0x39, 0xF2, 0x33, 0x69, 0xA9, 0xD9, 0xBA, 0xCF, 0xA5, 0x30, 0xE2, 0x63, 0x04, 0x23, 0x14, 0x61,
                                                  0xB2, 0xEB, 0x05, 0xE2, 0xC3, 0x9B, 0xE9, 0xFC, 0xDA, 0x6C, 0x19, 0x07, 0x8C, 0x6A, 0x9D, 0x1B};
    /* initialization vector */
    uint8_t IV_1[16] = { 0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
                         0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f};
    uint8_t state = 0;

    memory_init();

    Ilength = AES_TEXT_SIZE;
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
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(PlainText);
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_BufferSize = Ilength;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Width = PA2M_MDWIDTH_32BIT;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Mode = PA2M_MODE_NORMAL;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_PER_SEL = UDMA_SEL_CRYP0_TX_DMA;
    cryp_hdl.CRYP_DMAInit = &CRYP_DMAInit; 
    /****************************************/
    /*            AES 128 keysize          **/
    /****************************************/
    /* Encryption */ 
    state = cryp_aes_cbc(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, (uint32_t*)(IV_1), AES128key, 128, (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), Ilength, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));

    if (state != 0) {
        printf("128bits, Encrypt Fail: %d\r\n", state);
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ciphertext_128key, AES_TEXT_SIZE);
    if (state == ERROR) {
        printf("128bits, Encrypt data dismatch\r\n");
        simulation_fail();
        while (1) {}
    }

    /* Decryption */
    cryp_key_prepare(&cryp_hdl, CRYP_RF_CR_ALGO_AES, AES128key, 128, AES128key_Prepared);
    state = cryp_aes_cbc(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, (uint32_t*)(IV_1), AES128key_Prepared, 128, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ilength, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    
    if (state != 0) {
        printf("128bits, Decrypt Fail: %d\r\n", state);
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), PlainText, AES_TEXT_SIZE);

    if (state == ERROR) {
        printf("128bits, Decrypt data dismatch\r\n");
        simulation_fail();
    } else {
        simulation_pass();
    }
    
    while (1) {}
}
