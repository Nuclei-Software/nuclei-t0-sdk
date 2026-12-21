#include "fcn.h"
#include <stdlib.h>
#include <string.h>

uint32_t* acryp_ram = (uint32_t*) ACRYP0_RAM_BASE;   /*!< point to SRAM base address used by internal logic during computation */

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
static ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint8_t length)
{
    uint8_t srcTemp, dstTemp;
    while (length--) {
        srcTemp = *src++;
        dstTemp = *dst++;
        if(srcTemp != dstTemp) {
            return ERROR;          
        }
    }
    return SUCCESS;
}

static void uint_endian_switch( uint32_t *x, uint16_t len )
{
    uint32_t temp = 0;
    for (uint16_t i = 0; i < len; i += 4) {
        temp = x[i/4];
        x[i/4] = ((temp >> 24 & 0xFF)) | ((temp << 8) & 0xFF0000) | ((temp >> 8) & 0xFF00) | ((temp << 24) & 0xFF000000);
    }
}

static void bignum_to_byte( uint32_t *X, size_t len, uint8_t *buf)
{
    for ( int i = 0; i < len; i++ ) {
        buf[i * 4 + 0] = X[len - 1 - i] >> 24;
        buf[i * 4 + 1] = X[len - 1 - i] >> 16;
        buf[i * 4 + 2] = X[len - 1 - i] >> 8;
        buf[i * 4 + 3] = X[len - 1 - i] >> 0;
    }      
}

static uint8_t rsa_n_valid_check(uint8_t *n, uint32_t len)
{
    if ((n[len - 1] & 0x01) != 0x01) {
    #ifndef CFG_SIMULATION
        printf("bad n value!\r\n");
    #endif
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (n[i] != 0) {
            return 1;
        }       
    }
#ifndef CFG_SIMULATION
    printf("bad n value 0!\r\n");   
#endif
    return 0;
}

/**
 * Generate and apply the MGF1 operation (from PKCS#1 v2.1) to a buffer.
 *
 * \param dst       buffer to mask
 * \param dlen      length of destination buffer
 * \param src       source of the mask generation
 * \param slen      length of the source buffer
 * \param hash_algo hash digest algorithm
 */
static void mgf_mask( uint8_t *dst, size_t dlen, uint8_t *src, size_t slen)
{
    uint8_t mask[48] = {0};
    uint8_t *p;
    uint8_t hash_in[52] = {0};
    uint8_t i, use_len;
    int ret = 0;

    memcpy((uint8_t *)hash_in, (uint8_t *)src, slen);
    /* Generate and apply dbMask */
    p = dst;
    HASH_HandleTypeDef hashHandle = {0};
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    while( dlen > 0 )
    {
        use_len = slen;
        if( dlen < slen )
            use_len = dlen;
        if (slen == 32) {
            hash_sha256(&hashHandle, hash_in, slen + 4, (uint32_t*)(mask));
            uint_endian_switch((uint32_t*)(mask), 32);
        } else {
            hash_sha384(&hashHandle, hash_in, slen + 4, (uint32_t*)(mask));
            uint_endian_switch((uint32_t*)(mask), 48);
        }  
        
        for( i = 0; i < use_len; ++i )
            *p++ ^= mask[i];

        hash_in[slen + 3]++;
        dlen -= use_len;
    }
}

static uint8_t rsa_em_check(uint8_t *em, uint16_t sign_len, uint8_t *h_msg, uint8_t h_len)
{
    uint16_t msb, siglen, observed_salt_len;
    uint8_t *p, *hash_start;
    uint8_t result[48] = {0};
    siglen = sign_len;
    if (em[siglen - 1] != 0xbc) {
    #ifndef CFG_SIMULATION
        printf("not equal to 0xbc!\r\n");
    #endif
        return ERROR;
    }  
    p = em;
    /* Note: EMSA-PSS verification is over the length of N - 1 bits */
    msb = siglen * 8 - 1;
    if (em[0] >> (8 - siglen * 8 + msb)) {
    #ifndef CFG_SIMULATION
        printf("em[0] high position is not 1!\r\n");
    #endif
        return ERROR;
    }

    /* Compensate for boundary condition when applying mask */
    if ( msb % 8 == 0 ) {
        p++;
        siglen -= 1;
    }
    if( siglen < h_len + 2 ) {
    #ifndef CFG_SIMULATION
        printf("signature length is short!\r\n");
    #endif
        return ERROR;
    }
    hash_start = p + siglen - h_len - 1;
    mgf_mask( p, siglen - h_len - 1, hash_start, h_len );
    em[0] &= 0xFF >> ( siglen * 8 - msb );
    while( p < hash_start - 1 && *p == 0 ) p++;
    if ( *p++ != 0x01 ) {
    #ifndef CFG_SIMULATION
        printf("DB has not 0x01!\r\n");
    #endif
        return ERROR;
    }
    observed_salt_len = hash_start - p;
    if(observed_salt_len != (size_t) h_len) {
    #ifndef CFG_SIMULATION
        printf("salt length error!\r\n");
    #endif
        return ERROR;
    }
    /* Generate H = Hash( M' ) */
    uint8_t m[72] = {0};
    memcpy((uint8_t *)(m + 8), (uint8_t *)h_msg, h_len);
    memcpy((uint8_t *)(m + 8 + h_len), (uint8_t *)p, observed_salt_len);
    HASH_HandleTypeDef hashHandle = {0};
    hashHandle.reg = HASH0;
    hashHandle.AppendingMode = HASH_APPENDIND_DATA_INT_QUERY;
    if (h_len == 32) {
        hash_sha256(&hashHandle, m, h_len + 8 + observed_salt_len, (uint32_t*)(result));
    } else {
        hash_sha384(&hashHandle, m, h_len + 8 + observed_salt_len, (uint32_t*)(result));
    }
    uint_endian_switch((uint32_t*)(result), h_len);
    if (SUCCESS == MemoryCompare(hash_start, result, h_len)) {
        return SUCCESS;
    }
    return ERROR;
}

/*  s ^ e mod n
 *
 */
static void rsa_vp1(uint8_t *ret, uint32_t *n, uint32_t e, uint32_t *s, uint32_t sign_len)
{
    memset((uint8_t *)&acryp_ram[0], 0, RSA_MEXP_LEN * 5 * 4);
    /* s ^ e mod n */
    for (int i = 0; i < sign_len; i++) {
        acryp_ram[RSA_MEXP_N_ADDR + i] = __REV(n[sign_len - 1 - i]);
    }
    acryp_ram[RSA_MEXP_RR_ADDR + 2 * sign_len + 2] = 1;
    /* ACRYP op montmult */
    acryp_montmult_background_init_addr(ACRYP0, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, RSA_MEXP_N_ADDR, RSA_MEXP_RR_ADDR, sign_len, (sign_len + 1) * 2 + 1);

    for (int i = 0; i < sign_len; i++) {
        acryp_ram[RSA_MEXP_M_ADDR + i] = __REV(s[sign_len - 1 - i]);
    }
    acryp_ram[RSA_MEXP_M_ADDR + sign_len] = 0;
    acryp_ram[RSA_MEXP_E_ADDR] = e;
    /* ACRYP op mexp */
    acryp_op_mexp_func_addr(ACRYP0, RSA_MEXP_E_ADDR, 1, RSA_MEXP_M_ADDR, RSA_MEXP_RES_ADDR);
    bignum_to_byte(&acryp_ram[RSA_MEXP_RES_ADDR], sign_len, ret);
}

uint8_t rsa_verify(uint8_t *signature, uint8_t *n, uint8_t *h_msg, uint32_t hash_len)
{   
    uint16_t sign_len;

    if (hash_len == 32) {
        sign_len = 256;
    } else if (hash_len == 48) {
        sign_len = 512;
    } else {
        return ERROR;
    }
    if (0 == rsa_n_valid_check(n, sign_len)) {
        return ERROR;
    }
    uint8_t *em;
    em = (uint8_t*)malloc(sign_len*sizeof(uint8_t) );
    rsa_vp1(em, (uint32_t*)(n), 0x10001, (uint32_t*)(signature), sign_len/4);

    if (SUCCESS != rsa_em_check(em, sign_len, h_msg, hash_len)) {
        free(em);
        return ERROR;
    }
    free(em);
    return SUCCESS;
}