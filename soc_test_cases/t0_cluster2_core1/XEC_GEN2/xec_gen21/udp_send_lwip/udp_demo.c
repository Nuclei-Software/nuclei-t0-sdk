#include "udp_demo.h"
#include "stdio.h"
#include "string.h"
// #include "p0.h"
#include "lwip/timeouts.h"
#include "ethernetif.h"
//UDP receive data buffer
uint8_t udp_demo_recvbuf[UDP_DEMO_RX_BUFSIZE];	//UDP receive data buffer
//UDP send data payload
const uint8_t *tcp_demo_sendbuf="Nuclei XEC UDP demo send data\r\n";
extern __lwip_dev lwipdev;

uint8_t udp_demo_flag;

#define UDP_DEMO_PORT 8089
//UDP test
void udp_demo_test(void)
{
 	err_t err;
	struct udp_pcb *udppcb;  	//define a UDP server control block
	struct ip4_addr rmtipaddr;  	//remote IP address

	uint8_t *tbuf;
 	uint8_t key;
	uint8_t res=0;

	udppcb=udp_new();
	if(udppcb)//created successfully
	{
		IP4_ADDR(&rmtipaddr,lwipdev.remoteip[0],lwipdev.remoteip[1],lwipdev.remoteip[2],lwipdev.remoteip[3]);
		err=udp_connect(udppcb,&rmtipaddr,UDP_DEMO_PORT);//connect UDP client to the server with the specified IP address and port
		if(err==ERR_OK)
		{
			err=udp_bind(udppcb,IP_ADDR_ANY,UDP_DEMO_PORT);//bind local IP address and port
			if(err==ERR_OK)	//bind complete
			{
				udp_recv(udppcb,udp_demo_recv,NULL);//register receive callback
				udp_demo_flag |= 1<<5;			//mark as connected
				printf("udp_demo_test:connect ok\r\n");

			}else res=1;
		}else res=1;
	}else res=1;
    // delay_1ms(100);
    udp_demo_senddata(udppcb);

	while(res==0)
	{

		if(udp_demo_flag&1<<6)//received data?
		{

			udp_demo_flag&=~(1<<6);//mark data as processed
		}
		ethernetif_poll();
		// lwip_periodic_handle();
        sys_check_timeouts();

	}
	udp_demo_connection_close(udppcb);

}

//UDP callback function
// void (*)(void *, struct udp_pcb *, struct pbuf *, struct ip4_addr *, u16_t)
// void (*)(void *, struct udp_pcb *, struct pbuf *, struct ip4_addr *, short unsigned int)
// void (*)(void *, struct udp_pcb *, struct pbuf *, struct ip4_addr *, short unsigned int)
//  void (*udp_recv_fn)(void *arg, struct udp_pcb *pcb, struct pbuf *p,
//     const ip_addr_t *addr, u16_t port);
// void (*udp_recv_fn)(void *arg, struct udp_pcb *pcb, struct pbuf *p,const ip_addr_t *addr, u16_t port)
void udp_demo_recv (void *arg, struct udp_pcb *upcb, struct pbuf *p,const ip_addr_t *addr,short unsigned int port)
{

	uint32_t data_len = 0;
	struct pbuf *q;
	if(p!=NULL)	//received non-null data
	{
		memset(udp_demo_recvbuf,0,UDP_DEMO_RX_BUFSIZE);  //clear receive buffer
		for(q=p;q!=NULL;q=q->next)  //traverse the pbuf chain
		{
			//check whether remaining pbuf data exceeds the free space in the receive buffer;
			//copy only the remaining space if it does, otherwise copy all data
			if(q->len > (UDP_DEMO_RX_BUFSIZE-data_len)) memcpy(udp_demo_recvbuf+data_len,q->payload,(UDP_DEMO_RX_BUFSIZE-data_len));//copy data
			else memcpy(udp_demo_recvbuf+data_len,q->payload,q->len);
			data_len += q->len;
			if(data_len > UDP_DEMO_RX_BUFSIZE) break; //exceeds receive buffer size, stop copying
		}
		upcb->remote_ip=*addr; 				//record remote host IP address
		upcb->remote_port=port;  			//record remote host port
		lwipdev.remoteip[0]=upcb->remote_ip.addr&0xff; 		//IADDR4
		lwipdev.remoteip[1]=(upcb->remote_ip.addr>>8)&0xff; //IADDR3
		lwipdev.remoteip[2]=(upcb->remote_ip.addr>>16)&0xff;//IADDR2
		lwipdev.remoteip[3]=(upcb->remote_ip.addr>>24)&0xff;//IADDR1
		udp_demo_flag|=1<<6;	//mark data as received
        if (data_len > UDP_DEMO_RX_BUFSIZE) {
            data_len = UDP_DEMO_RX_BUFSIZE;
        }
        //udp_demo_senddata(upcb);
        udp_demo_senddata_echo(upcb,data_len);
		pbuf_free(p);//free memory
	}else
	{
		udp_disconnect(upcb);
		udp_demo_flag &= ~(1<<5);	//mark as disconnected
	}
}

//UDP server sends data
void udp_demo_senddata_echo(struct udp_pcb *upcb,uint32_t len)
{
	struct pbuf *ptr;
	ptr=pbuf_alloc(PBUF_TRANSPORT,len,PBUF_POOL); //allocate memory
	if(ptr)
	{
		pbuf_take(ptr,(char*)udp_demo_recvbuf,len); //copy data into the pbuf structure
		udp_send(upcb,ptr);	//send UDP data
		pbuf_free(ptr);//free memory
	}
}

//UDP server sends data
void udp_demo_senddata(struct udp_pcb *upcb)
{
	struct pbuf *ptr;
	ptr=pbuf_alloc(PBUF_TRANSPORT,strlen((char*)tcp_demo_sendbuf),PBUF_POOL); //allocate memory
	if(ptr)
	{
		pbuf_take(ptr,(char*)tcp_demo_sendbuf,strlen((char*)tcp_demo_sendbuf)); //copy data into the pbuf structure
		udp_send(upcb,ptr);	//send UDP data
		pbuf_free(ptr);//free memory
	}
}
//close UDP connection
void udp_demo_connection_close(struct udp_pcb *upcb)
{
	udp_disconnect(upcb);
	udp_remove(upcb);			//disconnect UDP connection
	udp_demo_flag &= ~(1<<5);	//mark as disconnected
}

























