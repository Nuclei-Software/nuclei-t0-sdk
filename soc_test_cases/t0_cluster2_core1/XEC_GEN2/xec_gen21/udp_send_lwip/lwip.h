#ifndef _MAIN_H
#define _MAIN_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "p0.h"
#include "ns_sdk_hal.h"

#define XEC_RXBUFNB 4
#define XEC_TXBUFNB 4

#define XEC_MTU         1536 /*!< Basical 802.3 1500 Frame */
#define XEC_RX_BUF_SIZE XEC_MTU
#define XEC_TX_BUF_SIZE XEC_MTU


/* USER CODE BEGIN 0 */
#define DEST_IP_ADDR0               192
#define DEST_IP_ADDR1               168
#define DEST_IP_ADDR2               200
#define DEST_IP_ADDR3               100

#define DEST_PORT                  5001

#define UDP_SERVER_PORT            5002   /* define the UDP local connection port */
#define UDP_CLIENT_PORT            5002   /* define the UDP remote connection port */

#define LOCAL_PORT                 5001

/*NETMASK*/
#define NETMASK_ADDR0               255
#define NETMASK_ADDR1               255
#define NETMASK_ADDR2               255
#define NETMASK_ADDR3                 0

/*Gateway Address*/
#define GW_ADDR0                    192
#define GW_ADDR1                    168
#define GW_ADDR2                    200
#define GW_ADDR3                      1

extern uint8_t MyMac[];
#ifdef __cplusplus
}
#endif
#endif
