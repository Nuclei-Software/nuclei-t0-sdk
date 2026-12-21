#ifndef __UDP_DEMO_H
#define __UDP_DEMO_H

#include "lwip/pbuf.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include "lwip/timeouts.h"

typedef struct
{
	uint8_t mac[6];      //MAC address
	uint8_t remoteip[4];	//remote host IP address
	uint8_t ip[4];       //local IP address
	uint8_t netmask[4]; 	//subnet mask
	uint8_t gateway[4]; 	//default gateway IP address
	uint8_t dhcpstatus;	//DHCP status
}__lwip_dev;

#define UDP_DEMO_RX_BUFSIZE		2000	//maximum UDP receive data length
#define UDP_DEMO_PORT			8089	//UDP connection port


void udp_demo_test(void);
void udp_demo_recv (void *arg, struct udp_pcb *upcb, struct pbuf *p,const ip_addr_t *addr,short unsigned int port);
void udp_demo_senddata(struct udp_pcb *upcb);

void udp_demo_connection_close(struct udp_pcb *upcb);
void udp_demo_senddata_echo(struct udp_pcb *upcb,uint32_t len);

#endif
