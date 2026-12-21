#include "fcn.h"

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
    uint8_t srcTemp, dstTemp;
    while (length--) {
        srcTemp = *src++;
        dstTemp = *dst++;
        if(srcTemp != dstTemp) {
            printf("src: %x, dst: %x \r\n", srcTemp, dstTemp);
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
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    uint8_t pub_key_ref[64] = {0x94, 0x9B, 0x91, 0xAA, 0xB9, 0x74, 0x4B, 0x93, 
                      0xA7, 0x1E, 0x56, 0x01, 0x23, 0xCC, 0xE3, 0x12,
                      0x49, 0x49, 0xC9, 0xD5, 0x09, 0xB8, 0xAF, 0xDA,
                      0xB8, 0xCC, 0x0D, 0x84, 0xC7, 0x3B, 0x06, 0x85,
                      0xD8, 0x9B, 0xFA, 0x9C, 0x72, 0xF7, 0xC8, 0x1E,
                      0xB5, 0x7A, 0x87, 0x1F, 0xE6, 0x03, 0x3B, 0x77,
                      0xDB, 0x8B, 0xD3, 0xFD, 0x0B, 0x5C, 0x9B, 0x2B,
                      0xD4, 0x3D, 0x48, 0xED, 0xA2, 0x3D, 0xDF, 0xBE };
    uint8_t pri_key[32] = {0x68, 0x23, 0x4a, 0x85, 0xab, 0xe5, 0xef, 0x8f, 
0xf1, 0x8d, 0x82, 0xef, 0xc4, 0xe7, 0xf5, 0xed, 
0x39, 0x9b, 0xf9, 0x50, 0x3c, 0xd6, 0x1c, 0x72, 
0xb7, 0x1, 0x9, 0x55, 0x64, 0x3b, 0xec, 0xf4 };
    uint8_t pub_key[64] = {0};
    uint8_t state = SUCCESS;

    sm2_pubkey_get(pub_key, pri_key);
    state = MemoryCompare(pub_key_ref, pub_key, 64);
    if (state != SUCCESS) {
        simulation_fail();
    } else {
        simulation_pass();
    }
    while (1) {}
}
