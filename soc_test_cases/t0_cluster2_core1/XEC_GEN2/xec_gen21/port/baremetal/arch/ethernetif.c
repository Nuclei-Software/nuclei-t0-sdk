
#include "main.h"
#include "lwip/opt.h"
#include "lwip/mem.h"
#include "lwip/memp.h"
#include "lwip/timeouts.h"
#include "netif/ethernet.h"
#include "netif/etharp.h"
#include "lwip/ethip6.h"
#include "ethernetif.h"
#include <string.h>
#include "nuclei_sdk_hal.h"

/* Network interface name */
#define IFNAME0 'n'
#define IFNAME1 'c'

extern XEC_HandleTypeDef xec_hdl;
extern struct netif lwip_netif;
struct ethernetif {
	struct eth_addr *ethaddr;
};


static void arp_timer(void *arg);

/*******************************************************************************
                        LL Driver Interface ( LwIP stack --> XEC)
*******************************************************************************/
/**
 * In this function, the hardware should be initialized.
 * Called from ethernetif_init().
 *
 * @param netif the already initialized lwip network interface structure
 *        for this ethernetif
 */
static void low_level_init(struct netif *netif)
{
    netif->flags = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_LINK_UP;

#if LWIP_ARP || LWIP_ETHERNET

    /* set MAC hardware address length */
    netif->hwaddr_len = ETH_HWADDR_LEN;

    netif->hwaddr[0] = MyMac[0];
    netif->hwaddr[1] = MyMac[1];
    netif->hwaddr[2] = MyMac[2];
    netif->hwaddr[3] = MyMac[3];
    netif->hwaddr[4] = MyMac[4];
    netif->hwaddr[5] = MyMac[5];

    /* maximum transfer unit */
    netif->mtu = NETIF_MTU;

    /* Accept broadcast address and ARP traffic */
    /* don't set NETIF_FLAG_ETHARP if this device is not an ethernet one */
#if LWIP_ARP
    netif->flags |= NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP | NETIF_FLAG_IGMP;
#else
    netif->flags |= NETIF_FLAG_BROADCAST;
#endif /* LWIP_ARP */

#endif /* LWIP_ARP || LWIP_ETHERNET */
}

/**
 * This function should do the actual transmission of the packet. The packet is
 * contained in the pbuf that is passed to the function. This pbuf
 * might be chained.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @param p the MAC packet to send (e.g. IP packet including MAC addresses and type)
 * @return ERR_OK if the packet could be sent
 *         an err_t value if the packet couldn't be sent
 *
 * @note Returning ERR_MEM here if a DMA queue of your MAC is full can lead to
 *       strange results. You might consider waiting for space in the DMA queue
 *       to become availale since the stack doesn't retry to send a packet
 *       dropped because of memory failure (except for the TCP timers).
 */

static err_t low_level_output(struct netif *netif, struct pbuf *p)
{

    err_t errval;
    struct pbuf *q;
    uint8_t *buffer;
    XEC_TPDConfigTypeDef tpd_packet_para = {0,};
    int templen = 0;
  /* Check if the descriptor is owned by the ETHERNET DMA (when set) or CPU (when reset) */

	buffer = xec_get_current_tx_buffer(&xec_hdl);
	for(q=p;q!=NULL;q=q->next)
	{
		memcpy(buffer + templen, q->payload, q->len);
		templen=templen+q->len;
	}
    tpd_packet_para.BUF_LEN = templen;
    tpd_packet_para.IPV4 = (templen >= 14 && buffer[12] == 0x08 && buffer[13] == 0x00) ? 1 : 0;
    tpd_packet_para.LAST = 1;

#if defined(LWIP_PTP) && LWIP_PTP
    tpd_packet_para.PKT_ID = xec_hdl.tx_pkt_id;
    tpd_packet_para.TX_TIMESTAMP =1;
#endif

    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
	xec_tx_packet(&xec_hdl,templen);
#if defined(LWIP_PTP) && LWIP_PTP
    xec_gen2_ptp_ts_t timestamp;
    xec_get_txframe_time(&xec_hdl,&timestamp);
    p->time_sec  = timestamp.sec;
    p->time_nsec = timestamp.nsec;
#endif
    errval = ERR_OK;
    return errval;
}

/**
 * Should allocate a pbuf and transfer the bytes of the incoming
 * packet from the interface into the pbuf.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return a pbuf filled with the received packet (including MAC header)
 *         NULL on memory error
   */
static struct pbuf * low_level_input(struct netif *netif)
{
    struct pbuf *p = NULL;
    uint16_t len = 0;
    uint8_t *buffer;
    FrameTypeDef frame={0};

    /* Check and get a received frame */
    #if defined(__ENABLE_ENET_RECEIVE_INTERRUPT) && __ENABLE_ENET_RECEIVE_INTERRUPT || defined(NO_SYS) && !NO_SYS
        frame = enet_get_received_frame_interrupt(&desc.rx_desc_list_cur, &desc.rx_frame_info, ENET_RX_BUFF_COUNT);
    #else
        if (xec_check_received_frame(&xec_hdl, &frame) == 1) {
            frame = xec_rx_packet(&xec_hdl);
        }
    #endif

    if(frame.buffer==NULL){
        return NULL;
    }
	len=frame.length;
	buffer=(uint8_t *)frame.buffer;

    /* Obtain the size of the packet and put it into the "len" variable. */
    if (len > 0)
    {
        /* We allocate a pbuf chain of pbufs from the Lwip buffer pool */
        p = pbuf_alloc(PBUF_RAW, len, PBUF_POOL);
        if (p != NULL)
        {
            if (pbuf_take(p, buffer, len) != ERR_OK) {
                pbuf_free(p);
                p = NULL;
            }
        }
        #if defined(LWIP_PTP) && LWIP_PTP
        if (p != NULL) {
            /* Get the received timestamp */
            xec_gen2_ptp_ts_t timestamp;
            xec_get_rxframe_time(&xec_hdl, &timestamp);
            p->time_sec  = timestamp.sec;
            p->time_nsec = timestamp.nsec;
        }
        #endif
    }
    return p;
}


/**
 * This function should be called when a packet is ready to be read
 * from the interface. It uses the function low_level_input() that
 * should handle the actual reception of bytes from the network
 * interface. Then the type of the received packet is determined and
 * the appropriate input function is called.
 *
 * @param netif the lwip network interface structure for this ethernetif
 */
err_t ethernetif_input(void *pParams)
{
	struct netif *netif;
	struct pbuf *p = NULL;
	netif = (struct netif*) pParams;
	err_t err;

	p=low_level_input(netif);
	if(p==NULL) return ERR_MEM;
	err=netif->input(p, netif);
	if(err!=ERR_OK)
	{
		LWIP_DEBUGF(NETIF_DEBUG,("ethernetif_input: IP input error\n"));
		pbuf_free(p);
		p = NULL;
	}

	return err;

}

/**
 * Drain all received frames from the XEC RX ring and pass them to lwIP.
 * This must be called from the main loop, not from interrupt context.
 */
void ethernetif_poll(void)
{
	FrameTypeDef frame = {0};

	while (xec_check_received_frame(&xec_hdl, &frame) == 1) {
		ethernetif_input(&lwip_netif);
	}
}

#if !LWIP_ARP
/**
 * This function has to be completed by user in case of ARP OFF.
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return ERR_OK if ...
 */
static err_t low_level_output_arp_off(struct netif *netif, struct pbuf *q, const ip4_addr_t *ipaddr)
{
    err_t errval;
    errval = ERR_OK;
    return errval;
}
#endif /* LWIP_ARP */

/**
 * Should be called at the beginning of the program to set up the
 * network interface. It calls the function low_level_init() to do the
 * actual setup of the hardware.
 *
 * This function should be passed as a parameter to netif_add().
 *
 * @param netif the lwip network interface structure for this ethernetif
 * @return ERR_OK if the loopif is initialized
 *         ERR_MEM if private data couldn't be allocated
 *         any other err_t on error
 */
err_t ethernetif_init(struct netif *netif)
{
 	struct ethernetif *ethernetif;

	ethernetif = mem_malloc(sizeof(struct ethernetif));

	if (ethernetif == NULL) {
		return ERR_MEM;
	}

    LWIP_ASSERT("netif != NULL", (netif != NULL));
#if LWIP_NETIF_HOSTNAME
  /* Initialize interface hostname */
    netif->hostname = "lwip";
#endif /* LWIP_NETIF_HOSTNAME */
    netif->state = ethernetif;
    netif->name[0] = IFNAME0;
    netif->name[1] = IFNAME1;
    /* We directly use etharp_output() here to save a function call.
   * You can instead declare your own function an call etharp_output()
   * from it if you have to do some checks before sending (e.g. if link
   * is available...) */

#if LWIP_IPV4
#if LWIP_ARP || LWIP_ETHERNET
#if LWIP_ARP
    netif->output = etharp_output;
#else
  /* The user should write ist own code in low_level_output_arp_off function */
    netif->output = low_level_output_arp_off;
#endif /* LWIP_ARP */
#endif /* LWIP_ARP || LWIP_ETHERNET */
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
    netif->output_ip6 = ethip6_output;
#endif /* LWIP_IPV6 */

    netif->linkoutput = low_level_output;

  /* initialize the hardware */
    low_level_init(netif);
    ethernetif->ethaddr = (struct eth_addr *) &(netif->hwaddr[0]);

    return ERR_OK;
}

static void arp_timer(void *arg)
{
    etharp_tmr();
    sys_timeout(ARP_TMR_INTERVAL, arp_timer, NULL);
}

/**
* @brief  Returns the current time in milliseconds
*         when LWIP_TIMERS == 1 and NO_SYS == 1
* @param  None
* @retval Time
*/

/**
* @brief  Returns the current time in milliseconds
*         when LWIP_TIMERS == 1 and NO_SYS == 1
* @param  None
* @retval Time
*/

#if LWIP_NETIF_LINK_CALLBACK

#endif /* LWIP_NETIF_LINK_CALLBACK */
