#include "nuclei_sdk_hal.h"

#define PLAINTEXT_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x120)
#define AAD_ACC_ADDR_BASE                 (0xf88000000 + 65536 - 0xf0)
#define HBUFFER_ACC_ADDR_BASE             (0xf88000000 + 65536 - 0xc0)
#define ENCRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x90)
#define DECRYPT_DATA_ACC_ADDR_BASE        (0xf88000000 + 65536 - 0x60)
#define MAC_DATA_ACC_ADDR_BASE            (0xf88000000 + 65536 - 0x30)

/* The nonce size can be 7, 8, 9, 10, 11, 12 or 13 */
#define NONCE_SIZE7           7
#define NONCE_SIZE10          10
#define NONCE_SIZE13          13
#define NONCE_SIZE8           8
#define NONCE_SIZE9           9
#define NONCE_SIZE11          11
#define NONCE_SIZE12          12
/* The size of the header called also associated data length */
#define AAD_SIZE19           19
#define AAD_SIZE16           16
#define AAD_SIZE12           12
/* The size of the plain text in bytes. */
#define PLAINTEXT1_SIZE16     16
#define PLAINTEXT2_SIZE19     19
#define PLAINTEXT3_SIZE12     12
/* The MAC(Mac) size can be 4, 6, 8, 10, 12, 14 or 16 */
#define MAC_SIZE4             4
#define MAC_SIZE8             8
#define MAC_SIZE12            12
#define MAC_SIZE6             6
#define MAC_SIZE10            10
#define MAC_SIZE14            14
#define MAC_SIZE16            16

#define AES_BLOCK_SIZE        16
#define PLAINTEXT1_LENGTH     CRYP_LEN_INTEGER(PLAINTEXT1_SIZE16, AES_BLOCK_SIZE)
#define PLAINTEXT2_LENGTH     CRYP_LEN_INTEGER(PLAINTEXT2_SIZE19, AES_BLOCK_SIZE)
#define PLAINTEXT3_LENGTH     CRYP_LEN_INTEGER(PLAINTEXT3_SIZE12, AES_BLOCK_SIZE)

uint8_t AES128key[16] = {
0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f
};
uint8_t AES192key[24] = {
0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57
};
uint8_t AES256key[32] = {
0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
};
uint8_t NONCE[NONCE_SIZE13] = {
0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 
0x18, 0x19, 0x1a, 0x1b, 0x1c
};

uint8_t AAD[AAD_SIZE19] = {
0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
0x10, 0x11, 0x12
};
uint8_t P[PLAINTEXT2_SIZE19] = {
0x20, 0x27, 0x22, 0x23, 0x2a, 0x25, 0x26, 0x27,
0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
0x30, 0x31, 0x32
};

/* Golden data */
/* Nonce 7bytes, AAD 19bytes, MAC 4bytes, Plaintext 16bytes. 128bits key */
uint8_t Cypher_N7_A19_MAC4_P16_128Key[PLAINTEXT1_LENGTH] = {
0x71, 0x64, 0x01, 0x5b, 0xce, 0x51, 0x95, 0x1e, 
0x59, 0x18, 0xae, 0xaf, 0x3c, 0x11, 0xf3, 0xd4
};
uint8_t Mac_N7_A19_MAC4_P16_128Key[MAC_SIZE4] = {
0xf8, 0x56, 0x01, 0x80
};

/* Nonce 10bytes, AAD 16bytes, MAC 8bytes, Plaintext 16bytes. 128bits key */
uint8_t Cypher_N10_A16_MAC8_P16_128Key[PLAINTEXT1_LENGTH] = {
0x36, 0xa5, 0x2f, 0xbd, 0x72, 0x2c, 0xe0, 0x49, 
0x52, 0xac, 0xb0, 0x4d, 0x94, 0xed, 0x12, 0xbd
};
uint8_t Mac_N10_A16_MAC8_P16_128Key[MAC_SIZE8] = {
0xc1, 0x15, 0x97, 0x3c, 0xa7, 0x4f, 0x8a, 0xe7
};

/* Nonce 13bytes, AAD 12bytes, MAC 12bytes, Plaintext 16bytes. 128bits key */
uint8_t Cypher_N13_A12_MAC12_P16_128Key[PLAINTEXT1_LENGTH] = {
0x69, 0x97, 0x5d, 0xad, 0x10, 0x84, 0xc6, 0x37, 
0x6a, 0x68, 0xc2, 0x96, 0x7e, 0x4d, 0xab, 0x61
};
uint8_t Mac_N13_A12_MAC12_P16_128Key[MAC_SIZE12] = {
0x94, 0x17, 0xf4, 0xb6, 0x28, 0x01, 0xcd, 0x11, 
0x29, 0x99, 0x81, 0x37
};

/* Nonce 8bytes, AAD 19bytes, MAC 6bytes, Plaintext 19bytes. 192bits key */
uint8_t Cypher_N8_A19_MAC6_P19_192Key[PLAINTEXT2_LENGTH] = {
0x22, 0x34, 0xb6, 0xe0, 0x9c, 0x41, 0x48, 0xae, 
0x72, 0x39, 0xbc, 0xbd, 0x1a, 0x0f, 0x7e, 0xcb, 
0x34, 0xbd, 0x1b
};
uint8_t Mac_N8_A19_MAC6_P19_192Key[MAC_SIZE6] = {
0xdd, 0x36, 0x07, 0xf4, 0xb1, 0x0d
};

/* Nonce 9bytes, AAD 16bytes, MAC 10bytes, Plaintext 19bytes. 192bits key */
uint8_t Cypher_N9_A16_MAC10_P19_192Key[PLAINTEXT2_LENGTH] = {
0x01, 0xed, 0x57, 0xe9, 0x9c, 0xe6, 0x45, 0xd1, 
0x2c, 0x2b, 0xfc, 0xd8, 0x5a, 0xb9, 0x55, 0xa0, 
0xd6, 0x1e, 0xea
};
uint8_t Mac_N9_A16_MAC10_P19_192Key[MAC_SIZE10] = {
0x75, 0x91, 0xde, 0x77, 0x41, 0xee, 0x12, 0x5c, 
0xb6, 0x46
};

/* Nonce 11bytes, AAD 12bytes, MAC 14bytes, Plaintext 19bytes. 192bits key */
uint8_t Cypher_N11_A12_MAC14_P19_192Key[PLAINTEXT2_LENGTH] = {
0x22, 0x49, 0xc6, 0xe6, 0x33, 0xf4, 0xe6, 0x66, 
0xfe, 0x85, 0xeb, 0xa9, 0xac, 0xf8, 0x3a, 0xf7, 
0x13, 0x91, 0xc7
};
uint8_t Mac_N11_A12_MAC14_P19_192Key[MAC_SIZE14] = {
0x80, 0xf6, 0xa4, 0x9d, 0x0c, 0xf4, 0x2b, 0x32, 
0x47, 0xbe, 0x56, 0x51, 0xd3, 0xf4
};

/* Nonce 12bytes, AAD 12bytes, MAC 16bytes, Plaintext 12bytes. 256bits key */
uint8_t Cypher_N12_A12_MAC16_P12_256Key[PLAINTEXT2_LENGTH] = {
0x04, 0xfe, 0x83, 0xae, 0xbd, 0xbd, 0x07, 0x30, 
0xea, 0xf5, 0x0b, 0xb6
};
uint8_t Mac_N12_A12_MAC16_P12_256Key[MAC_SIZE16] = {
0x3d, 0x68, 0xb1, 0x68, 0x64, 0xd7, 0x46, 0x95, 
0xe7, 0x33, 0x09, 0x44, 0x09, 0x53, 0x56, 0x93
};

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

    memory_init(P, PLAINTEXT2_SIZE19, AAD, AAD_SIZE19);
    /* Encrypt the plaintext message:  Nonce 7bytes, AAD 19bytes, MAC 4bytes, Plaintext 16bytes, 128bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE7, 
                         AES128key, 
                         128, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT1_SIZE16, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE19, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE4);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N7_A19_MAC4_P16_128Key, PLAINTEXT1_SIZE16) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N7_A19_MAC4_P16_128Key, MAC_SIZE4);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N7_A19_MAC4_P16_128Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N7_A19_MAC4_P16_128Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt the cyphertext message: Nonce 7bytes, AAD 19bytes, MAC 4bytes, Plaintext 16bytes, 128bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE7, 
                         AES128key, 
                         128, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT1_SIZE16, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE19, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)),  
                         MAC_SIZE4);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT1_SIZE16) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N7_A19_MAC4_P16_128Key, MAC_SIZE4);
    } else {
    #ifndef CFG_SIMULATION
        printf("N7_A19_MAC4_P16_128Key, decrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N7_A19_MAC4_P16_128Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Encrypt the plaintext message:  Nonce 10bytes, AAD 16bytes, MAC 8bytes, Plaintext 16bytes, 128bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE10, 
                         AES128key, 
                         128, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT1_SIZE16, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE16, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)),
                         MAC_SIZE8);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N10_A16_MAC8_P16_128Key, PLAINTEXT1_SIZE16) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N10_A16_MAC8_P16_128Key, MAC_SIZE8);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N10_A16_MAC8_P16_128Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N10_A16_MAC8_P16_128Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    /* Decrypt the cyphertext message: Nonce 10bytes, AAD 16bytes, MAC 8bytes, Plaintext 16bytes, 128bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE10, 
                         AES128key, 
                         128, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT1_SIZE16, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE16, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE8);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT1_SIZE16) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N10_A16_MAC8_P16_128Key, MAC_SIZE8);
    } else {
    #ifndef CFG_SIMULATION
        printf("N10_A16_MAC8_P16_128Key, decrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N10_A16_MAC8_P16_128Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Encrypt the plaintext message:  Nonce 8bytes, AAD 19bytes, MAC 6bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE8, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)),
                         AAD_SIZE19, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE6);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N8_A19_MAC6_P19_192Key, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N8_A19_MAC6_P19_192Key, MAC_SIZE6);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N8_A19_MAC6_P19_192Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N8_A19_MAC6_P19_192Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt the cyphertext message: Nonce 8bytes, AAD 19bytes, MAC 6bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE8, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE19, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE6);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N8_A19_MAC6_P19_192Key, MAC_SIZE6);
    } else {
    #ifndef CFG_SIMULATION
        printf("N8_A19_MAC6_P19_192Key, decrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N8_A19_MAC6_P19_192Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Encrypt the plaintext message:  Nonce 9bytes, AAD 16bytes, MAC 10bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE9, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE16, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE10);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N9_A16_MAC10_P19_192Key, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N9_A16_MAC10_P19_192Key, MAC_SIZE10);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N9_A16_MAC10_P19_192Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N9_A16_MAC10_P19_192Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt the cyphertext message: Nonce 9bytes, AAD 16bytes, MAC 10bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE9, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE16, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE10);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N9_A16_MAC10_P19_192Key, MAC_SIZE10);
    } else {
    #ifndef CFG_SIMULATION
        printf("N9_A16_MAC10_P19_192Key, derypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N9_A16_MAC10_P19_192Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Encrypt the plaintext message:  Nonce 11bytes, AAD 12bytes, MAC 14bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE11, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE12, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE14);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N11_A12_MAC14_P19_192Key, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N11_A12_MAC14_P19_192Key, MAC_SIZE14);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N11_A12_MAC14_P19_192Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N11_A12_MAC14_P19_192Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt the cyphertext message: Nonce 11bytes, AAD 12bytes, MAC 14bytes, Plaintext 19bytes, 192bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE11, 
                         AES192key, 
                         192, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT2_SIZE19, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE12, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE14);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT2_SIZE19) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N11_A12_MAC14_P19_192Key, MAC_SIZE14);
    } else {
    #ifndef CFG_SIMULATION
        printf("N11_A12_MAC14_P19_192Key, decrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N11_A12_MAC14_P19_192Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Encrypt the plaintext message:  Nonce 12bytes, AAD 12bytes, MAC 16bytes, Plaintext 12bytes, 256bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_ENCRYPT, 
                         NONCE, 
                         NONCE_SIZE12, 
                         AES256key, 
                         256, 
                         (uint8_t*)(CAL_ADDR(PLAINTEXT_ACC_ADDR_BASE)), 
                         PLAINTEXT3_SIZE12, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)), 
                         AAD_SIZE12, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE16);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), Cypher_N12_A12_MAC16_P12_256Key, PLAINTEXT3_SIZE12) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N12_A12_MAC16_P12_256Key, MAC_SIZE16);    
    } else {
    #ifndef CFG_SIMULATION
        printf("N12_A12_MAC16_P12_256Key, encrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N12_A12_MAC16_P12_256Key, encrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    /* Decrypt the cyphertext message: Nonce 12bytes, AAD 12bytes, MAC 16bytes, Plaintext 12bytes, 256bits key */
    state = cryp_aes_ccm(&cryp_hdl, 
                         CRYP_RF_CR_ALGODIR_DECRYPT, 
                         NONCE, 
                         NONCE_SIZE12, 
                         AES256key, 
                         256, 
                         (uint8_t*)(CAL_ADDR(ENCRYPT_DATA_ACC_ADDR_BASE)), 
                         PLAINTEXT3_SIZE12, 
                         (uint8_t*)(CAL_ADDR(AAD_ACC_ADDR_BASE)),
                         AAD_SIZE12, 
                         (uint8_t*)(CAL_ADDR(HBUFFER_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), 
                         (uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), 
                         MAC_SIZE16);
    if (SUCCESS == state) {
        state = MemoryCompare((uint8_t*)(CAL_ADDR(DECRYPT_DATA_ACC_ADDR_BASE)), P, PLAINTEXT3_SIZE12) && MemoryCompare((uint8_t*)(CAL_ADDR(MAC_DATA_ACC_ADDR_BASE)), Mac_N12_A12_MAC16_P12_256Key, MAC_SIZE16);
    } else {
    #ifndef CFG_SIMULATION
        printf("N12_A12_MAC16_P12_256Key, decrypt fail!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }
    if (ERROR == state) {
    #ifndef CFG_SIMULATION
        printf("N12_A12_MAC16_P12_256Key, decrypt data dismatch!\r\n");
    #endif
        simulation_fail();
        while (1) {}
    }

    simulation_pass();
    while (1) {}
}
