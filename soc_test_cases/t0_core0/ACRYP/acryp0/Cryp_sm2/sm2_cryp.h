#ifndef _SM2_CRYP_H_
#define _SM2_CRYP_H_
#include "nuclei_sdk_hal.h"

void sm2_decrypt(HASH_HandleTypeDef* hHash, uint8_t *pri, uint8_t *cipher_in, uint32_t cipher_len, uint8_t *plaint_out);
void sm2_encrypt(HASH_HandleTypeDef* hHash, uint8_t *pub, uint8_t *msg_in, uint32_t msg_len, uint8_t *cipher_out);

#endif