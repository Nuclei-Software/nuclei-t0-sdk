#ifndef _FCN_H_
#define _FCN_H_

#include "nuclei_sdk_hal.h"

#ifdef DEBUG
#define debug(argc,argv...) ({printf(argc,##argv);})
#else
#define debug(argc,argv...)
#endif

#define RSA_MEXP_LEN            (129)
#define RSA_MEXP_N_ADDR         (0)
#define RSA_MEXP_RR_ADDR        (RSA_MEXP_N_ADDR + RSA_MEXP_LEN)
#define RSA_MEXP_M_ADDR         (RSA_MEXP_RR_ADDR + RSA_MEXP_LEN)
#define RSA_MEXP_E_ADDR         (RSA_MEXP_M_ADDR + RSA_MEXP_LEN)
#define RSA_MEXP_RES_ADDR       (RSA_MEXP_E_ADDR + RSA_MEXP_LEN)

uint8_t rsa_verify(uint8_t *signature, uint8_t *n, uint8_t *h_msg, uint32_t hash_len);
#endif
