#include "sm2_cryp.h"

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
    #ifdef MISC_HAS_ACRYP0_HAS_CLK
    acryp0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ACRYP0_RST
    acryp0_set_rst(DISABLE);
    acryp0_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_HASH0_HAS_CLK
    hash0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_HASH0_RST
    hash0_set_rst(DISABLE);
    hash0_set_rst(ENABLE);
    #endif

    // #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    // MFlushInvalDCache();
    // #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    HASH_HandleTypeDef hashHandle = {0};
    HASH_DigestContextTypedef MsgContext = {0};
    uint8_t pubKey[64] = {0x9f, 0x3a, 0xc0, 0xc8, 0xa1, 0x7d, 0x28, 0x62,
                          0xbf, 0x16, 0x68, 0x6c, 0xbc, 0xa3, 0xc8, 0x4e,
                          0x42, 0xb4, 0x3b, 0x28, 0xb6, 0x65, 0x5a, 0xeb,
                          0x7a, 0xb4, 0x63, 0xf2, 0xbe, 0x91, 0x68, 0x62,
                          0x05, 0x63, 0x56, 0x8d, 0xf6, 0xb3, 0xed, 0x99,
                          0xf2, 0x9b, 0x48, 0x0e, 0xd7, 0x1a, 0x99, 0xb1,
                          0x23, 0x66, 0xc3, 0x5a, 0x6e, 0x04, 0xfb, 0xcc,
                          0x9e, 0x2b, 0x18, 0x30, 0x48, 0xc2, 0x31, 0x8d};
    uint8_t priKey[32] = {0xf0, 0x77, 0xbf, 0xd3, 0x57, 0xe4, 0x99, 0x46,
                          0x36, 0x01, 0x4c, 0xc5, 0xa6, 0x7a, 0x53, 0x3f,
                          0xb5, 0x95, 0xfc, 0x64, 0xce, 0x10, 0xc7, 0x54,
                          0x1b, 0xd0, 0x35, 0xd6, 0xb8, 0xca, 0xbe, 0xb9};
    uint8_t msg[35] = {0xdd, 0xaf, 0x35, 0xa1, 0x93, 0x61, 0x7a, 0xba,
                       0xcc, 0x41, 0x73, 0x49, 0xae, 0x20, 0x41, 0x31,
                       0x12, 0xe6, 0xfa, 0x4e, 0x89, 0xa9, 0x7e, 0xa2,
                       0x0a, 0x9e, 0xee, 0xe6, 0x4b, 0x55, 0xd3, 0x9a, 0x11, 0x12, 0x13};
    uint8_t ciphertext[96 + 35] = {0};  /* 96 + msg byte length */
    uint8_t plaintext[35] = {0};        /* msg byte length */

    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    hashHandle.MsgDigestContext = &MsgContext;

    sm2_encrypt(&hashHandle, pubKey, msg, sizeof(msg), ciphertext);
    sm2_decrypt(&hashHandle, priKey, ciphertext, 96 + sizeof(msg), plaintext);

    if (ERROR == MemoryCompare(msg, plaintext, sizeof(msg))) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    // #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    // EnableDCache();
    // #endif
    while (1) {}
}
