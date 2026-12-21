#ifndef _MAIN_H
#define _MAIN_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "nuclei_sdk_hal.h"
extern uint8_t MyMac[];
extern XEC_HandleTypeDef xec_hdl;
#define XEC_RXBUFNB 4
#define XEC_TXBUFNB 4

#define XEC_MTU         1536 /*!< Basical 802.3 1500 Frame */
#define XEC_RX_BUF_SIZE XEC_MTU
#define XEC_TX_BUF_SIZE XEC_MTU
#ifdef __cplusplus
}
#endif
#endif
