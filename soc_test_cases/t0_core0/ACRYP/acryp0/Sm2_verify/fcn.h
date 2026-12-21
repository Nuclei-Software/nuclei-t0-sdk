#ifndef _FCN_H_
#define _FCN_H_

#include "nuclei_sdk_hal.h"

#ifdef DEBUG
#define debug(argc,argv...) ({printf(argc,##argv);})
#else
#define debug(argc,argv...)
#endif

#define SM2_N_LEN_SPACE (10)
#define SM2_N_LEN       (8)
#define SM2_RR_LEN        ((SM2_N_LEN + 1) * 2 + 1)

#define SM2_MMAC_OP1_ADDR   (0)
#define SM2_MMAC_OP2_ADDR   (10) 
#define SM2_MMAC_OP3_ADDR   (20) 
#define SM2_MMAC_RES_ADDR   (30)

#define SM2_ECC_N_ADDR      (0)
#define SM2_ECC_RR_ADDR     (10)
#define SM2_ECC_A_ADDR      (30)
#define SM2_ECC_B_ADDR      (40)
#define SM2_ECC_N_M2_ADDR   (50)
#define SM2_ECC_GX_ADDR     (60)
#define SM2_ECC_GY_ADDR     (70)
#define SM2_ECC_GZ_ADDR     (80)
#define SM2_ECC_KEY_ADDR    (90)
#define SM2_ECC_QX_ADDR     (100)
#define SM2_ECC_QY_ADDR     (110)

uint8_t sm2_verify(uint8_t *signature, uint8_t *pub, uint8_t *message, uint32_t len);
#endif
