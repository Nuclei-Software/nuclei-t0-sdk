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
    uint8_t Plaintext[AES_TEXT_SIZE] =  { 0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
                                          0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
                                          0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c,
                                          0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
                                          0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11,
                                          0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
                                          0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17,
                                          0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10 };
    uint8_t Ciphertext_128key[AES_TEXT_SIZE] =  { 0x3B, 0x3F, 0xD9, 0x2E, 0xB7, 0x2D, 0xAD, 0x20, 0x33, 0x34, 0x49, 0xF8, 0xE8, 0x3C, 0xFB, 0x4A,
                                                  0x01, 0x0C, 0x04, 0x19, 0x99, 0xE0, 0x3F, 0x36, 0x44, 0x86, 0x24, 0x48, 0x3E, 0x58, 0x2D, 0x0E,
                                                  0xA6, 0x22, 0x93, 0xCF, 0xA6, 0xDF, 0x74, 0x53, 0x5C, 0x35, 0x41, 0x81, 0x16, 0x87, 0x74, 0xDF,
                                                  0x2D, 0x55, 0xA5, 0x47, 0x06, 0x27, 0x3C, 0x50, 0xD7, 0xB4, 0xF8, 0xA8, 0xCD, 0xDC, 0x6E, 0xD7};
    uint8_t Ciphertext_192key[AES_TEXT_SIZE] =  { 0xCD, 0xC8, 0x0D, 0x6F, 0xDD, 0xF1, 0x8C, 0xAB, 0x34, 0xC2, 0x59, 0x09, 0xC9, 0x9A, 0x41, 0x74,
                                                  0x37, 0xD8, 0xA6, 0x39, 0x17, 0x1F, 0xDC, 0xCA, 0x63, 0xEB, 0xD1, 0x7C, 0xE2, 0xD7, 0x32, 0x1A,
                                                  0x79, 0xA0, 0xC9, 0x6B, 0x53, 0xC7, 0xEE, 0xEC, 0xD9, 0xED, 0x71, 0x57, 0xC4, 0x44, 0xFC, 0x7A,
                                                  0x84, 0x5C, 0x37, 0xB2, 0xF5, 0x11, 0x69, 0x7B, 0x0E, 0x89, 0xD5, 0xED, 0x60, 0xC4, 0xD4, 0x9E};
    uint8_t Ciphertext_256key[AES_TEXT_SIZE] =  { 0xDC, 0x7E, 0x84, 0xBF, 0xDA, 0x79, 0x16, 0x4B, 0x7E, 0xCD, 0x84, 0x86, 0x98, 0x5D, 0x38, 0x60,
                                                  0xD5, 0x77, 0x78, 0x8B, 0x8D, 0x8A, 0x85, 0x74, 0x55, 0x13, 0xA5, 0xD5, 0x0F, 0x82, 0x1F, 0x30,
                                                  0xFF, 0xE9, 0x6D, 0x5C, 0xF5, 0x4B, 0x23, 0x8D, 0xCC, 0x8D, 0x67, 0x83, 0xA8, 0x7F, 0x3B, 0xEA,
                                                  0xE9, 0xAF, 0x54, 0x63, 0x44, 0xCB, 0x9C, 0xA4, 0xD1, 0xE5, 0x53, 0xFF, 0xC0, 0x6B, 0xC7, 0x3E};
    /* initialization vector */
    uint8_t IV_1[16] = { 0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
                         0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f};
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
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_BufferSize = Ilength;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Width = PA2M_MDWIDTH_32BIT;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_Mode = PA2M_MODE_NORMAL;
    CRYP_DMAInit.CRYP_UDMA_PAM2M.UDMA_PER_SEL = UDMA_SEL_CRYP0_TX_DMA;
    cryp_hdl.CRYP_DMAInit = &CRYP_DMAInit;
    Ilength = AES_TEXT_SIZE;

    memory_init(Plaintext, AES_TEXT_SIZE);
    
    /****************************************/
    /*            AES 128 keysize          **/
    /****************************************/
    /* Encrypt */
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, (uint32_t*)(IV_1), AES128key, 128,  (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("128bits, Encrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ciphertext_128key, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("128bits, Encrypt data dismatch\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt */
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, (uint32_t*)(IV_1), AES128key, 128, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("128bits, Decrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), Plaintext, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("128bits, Decrypt data dismatch\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /****************************************/
    /*            AES 192 keysize          **/
    /****************************************/
    /* Encrypt */
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, (uint32_t*)(IV_1), AES192key, 192,  (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("192bits, Encrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ciphertext_192key, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("192bits, Encrypt data dismatch\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt */
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, (uint32_t*)(IV_1), AES192key, 192, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("192bits, Decrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), Plaintext, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("192bits, Decrypt data dismatch\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /****************************************/
    /*            AES 256 keysize          **/
    /****************************************/
    /* Encrypt the plaintext message*/
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_ENCRYPT, (uint32_t*)(IV_1), AES256key, 256, (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("256bits, Encrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Ciphertext_256key, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("256bits, Encrypt data dismatch\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt */
    state = cryp_aes_ctr(&cryp_hdl, CRYP_RF_CR_ALGODIR_DECRYPT, (uint32_t*)(IV_1), AES256key, 256, (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), AES_TEXT_SIZE, (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)));
    if (state != 0) {
    #ifndef CFG_SIMULATION
        printf("256bits, Decrypt Fail: %d\r\n", state);
    #endif
        simulation_fail();
        while (1) {}
    }
    state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), Plaintext, AES_TEXT_SIZE);
    if (state == ERROR) {
    #ifndef CFG_SIMULATION
        printf("256bits, Decrypt data dismatch\r\n");
    #endif
        simulation_fail();
    } else {
        simulation_pass();
    }
    
    while (1) {}
}
