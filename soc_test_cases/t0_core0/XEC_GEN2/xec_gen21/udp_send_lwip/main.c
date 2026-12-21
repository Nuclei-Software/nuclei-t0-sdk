#include <stdio.h>
#include <string.h>
#include "nuclei_sdk_hal.h"
#include "lwip/init.h"
#include "lwip/tcpip.h"
#include "netif/etharp.h"
// #include "lwip/timers.h"
#include "ethernetif.h"
#include "lwip/ip4_frag.h"
#include "lwip/tcpip.h"
#include "udp_demo.h"
#include "main.h"


#define XEC_GEN21_GMII 1
#define XEC_GEN21_SPEED 2   //0:10M 1:100M  2:1000M
#define XEC_GEN21_LPBK 0
#ifdef XEC0_BASE
#define XEC_GEN20   XEC0_BASE
#define XEC_GEN20_BASE XEC0_BASE
#endif

XEC_HandleTypeDef xec_hdl;
XEC_MdioPhyInitTypeDef  xec_mdio_cfg;
//NOCACHE_RAM_SECTION
NOCACHE_RAM_SECTION uint8_t Tx_Buff[XEC_TXBUFNB][XEC_TX_BUF_SIZE]
__attribute__ ((aligned (16))) = {0}; /* Ethernet Transmit Buffer */

NOCACHE_RAM_SECTION TPD_TypeDef  DMATxDscrTab[XEC_TXBUFNB]
__attribute__ ((aligned (16))); /* Ethernet Tx Descriptor */

NOCACHE_RAM_SECTION uint8_t Rx_Buff[XEC_RXBUFNB][XEC_RX_BUF_SIZE]
__attribute__ ((aligned (16))) = {0}; /* Ethernet Receive Buffer */

NOCACHE_RAM_SECTION RFD_TypeDef  DMA_RFD_DscrTab[XEC_RXBUFNB]
__attribute__ ((aligned (16))) = {0}; /* Ethernet RFD Descriptor */

NOCACHE_RAM_SECTION RRD_TypeDef  DMA_RRD_DscrTab[XEC_RXBUFNB]
__attribute__ ((aligned (16))) = {0}; /* Ethernet RFD Descriptor */
extern err_t ethernetif_input( void *argument );
extern int8_t ethernetif_init(struct netif *netif);
extern void lwip_init(void);

__lwip_dev lwipdev;
uint32_t lwip_localtime = 0;
struct netif lwip_netif;

ip4_addr_t ipaddr;
ip4_addr_t netmask;
ip4_addr_t gw;
uint8_t IP_ADDRESS[4];
uint8_t NETMASK_ADDRESS[4];
uint8_t GATEWAY_ADDRESS[4];
uint8_t MyMac[6]={0x00, 0x2b, 0x20, 0x21, 0x03, 0x26};

#define mtimer_irq_handler     eclic_mtip_handler
#define TIMER_TICKS     (SOC_TIMER_FREQ / 10)

void mtimer_irq_handler(void)
{
    SysTick_Reload(TIMER_TICKS);
    lwip_localtime += 10; //advance by 10 ms
}


FrameTypeDef frame;
volatile uint32_t status = 0;
void XEC_GEN21_IRQHandler(void)
{
    /* one packet received */
    if (SET == xec_mac_get_it_status(&xec_hdl, MAC_INT_STA_REG_RX_PKT_INT)) {
        xec_mac_clear_it_status(&xec_hdl, MAC_INT_STA_REG_RX_PKT_INT);
    }
    if (SET == xec_mac_get_it_status(&xec_hdl, MAC_INT_STA_REG_RFD_UR_INT)) {
        xec_mac_clear_it_status(&xec_hdl, MAC_INT_STA_REG_RFD_UR_INT);
    }
}


void lwip_comm_default_ip_set(__lwip_dev *lwipx)
{
	uint32_t sn0;
	//sn0=*(uint32_t*)(0x1FFF7A10);//get the first 24 bits of the STM32 unique ID as the last three MAC bytes
	//default remote IP: 192.168.1.100
	lwipx->remoteip[0]=192;
	lwipx->remoteip[1]=168;
	lwipx->remoteip[2]=200;
	lwipx->remoteip[3]=5;
	//default local IP: 192.168.200.10
	lwipx->ip[0]=192;
	lwipx->ip[1]=168;
	lwipx->ip[2]=200;
	lwipx->ip[3]=10;
	//default netmask: 255.255.255.0
	lwipx->netmask[0]=255;
	lwipx->netmask[1]=255;
	lwipx->netmask[2]=255;
	lwipx->netmask[3]=0;
	//default gateway: 192.168.200.1
	lwipx->gateway[0]=192;
	lwipx->gateway[1]=168;
	lwipx->gateway[2]=200;
	lwipx->gateway[3]=1;
	lwipx->dhcpstatus=0;//DHCP disabled
}

void timer_config(void)
{

    SysTick_Config(TIMER_TICKS);
    ECLIC_Register_IRQ(SysTimer_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0,
                    mtimer_irq_handler); /* register system timer interrupt */
}

void lwip_init_task(void)
{

    struct ip4_addr ipaddr_t;
    struct ip4_addr netmask_t;
    struct ip4_addr gw_t;
    lwip_init();
    lwip_comm_default_ip_set(&lwipdev);	//set default IP and related parameters
    IP4_ADDR(&ipaddr_t,lwipdev.ip[0],lwipdev.ip[1],lwipdev.ip[2],lwipdev.ip[3]);
    IP4_ADDR(&netmask_t,lwipdev.netmask[0],lwipdev.netmask[1] ,lwipdev.netmask[2],lwipdev.netmask[3]);
    IP4_ADDR(&gw_t,lwipdev.gateway[0],lwipdev.gateway[1],lwipdev.gateway[2],lwipdev.gateway[3]);
    netif_add(&lwip_netif,&ipaddr_t,&netmask_t,&gw_t,NULL,&ethernetif_init,&ethernet_input);//add a network interface to the netif list
    netif_set_default(&lwip_netif);
    netif_set_up(&lwip_netif);
}

void xec_gen21_init(void)
{
    uint32_t phy_reg;
#ifdef MISC_HAS_XEC_GEN21_HAS_CLK
    xec_gen21_clk_en(ENABLE);
#endif
    #ifdef MISC_HAS_XEC_GEN21_RST
    xec_gen21_set_rst(DISABLE);
    xec_gen21_set_rst(ENABLE);
    #endif


    xec_sys_clk_s_mux_sel(XEC_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK);
    xec_rmii_clk_s_mux_sel(XEC_RMII_CLK_S_MUX_SEL_CORE1_PLL_CLK);
#if(XEC_GEN21_SPEED == 0)
    xec_gen2_sys_clk_div(199);
#elif(XEC_GEN21_SPEED == 1)
    xec_gen2_sys_clk_div(19);
#else
    xec_gen2_sys_clk_div(3);
    ptp_ref_clk_div(3);
#endif
    rmii_clk_ref_div(9);

    xec_hdl.reg = (XEC_GEN2_TypeDef *)XEC_GEN21;
    xec_hdl.TPDescList = DMATxDscrTab;
    xec_hdl.RRDescList = DMA_RRD_DscrTab;
    xec_hdl.RFDescList = DMA_RFD_DscrTab;
    xec_hdl.tx_buff = ADDR8P(Tx_Buff);
    xec_hdl.rx_buff = ADDR8P(Rx_Buff);
    xec_hdl.TxBuffCnt = XEC_TXBUFNB;
    xec_hdl.RxBuffCnt = XEC_RXBUFNB;
    xec_hdl.TxDesc_Index = 0;
    xec_hdl.RxDesc_Index = 0;
    xec_hdl.Init.MACAddr = MyMac;

#if (XEC_GEN21_LPBK == 0)
    xec_hdl.Init.LoopbackMode = MAC_CTRL_REG_LP_EN_DISABLE;
#else
    xec_hdl.Init.LoopbackMode = MAC_CTRL_REG_LP_EN_ENABLE;
#endif
#if (XEC_GEN21_SPEED == 0)
    xec_hdl.Init.Speed = MAC_CTRL_REG_SPEED_10M;
#elif (XEC_GEN21_SPEED == 1)
    xec_hdl.Init.Speed = MAC_CTRL_REG_SPEED_100M;
#else
    xec_hdl.Init.Speed = MAC_CTRL_REG_SPEED_1000M;
#endif

#if (XEC_GEN21_GMII)
    xec_hdl.Init.PhyInterface = MAC_CTRL_REG_MII_MODE_GMII;
#else
    xec_hdl.Init.PhyInterface = MAC_CTRL_REG_MII_MODE_RGMII;
#endif

    /* DMA Tx/Rx descriptors configuration */
    eth_dma_tx_desc_list_init(&xec_hdl);
    eth_dma_rx_desc_list_init(&xec_hdl);
    eth_init(&xec_hdl);
    __HAL_MAC_CONTROL_DISABLE(&xec_hdl, MAC_CTRL_REG_RX_CHKSUM_EN);
    /* Enable TX IPv4/TCP/ICMP/UDP checksum offload */
    __HAL_MAC_CONTROL_ENABLE(&xec_hdl,
        MAC_CTRL_REG_TX_PARSER_EN | MAC_CTRL_REG_TX_IP_SUM_EN |
        MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN | MAC_CTRL_REG_TX_UDP_SUM_EN);
    xec_rx_pkt_it_delay_assert(&xec_hdl, 0);

    /* PTP/PPS and RGMII/RMII/MII timing configuration */
    REG32(XEC_GEN21_BASE + 0x8a8) |= BIT(0);    /* PTP_EN */
    REG32(XEC_GEN21_BASE + 0x8ac) |= BIT(3);    /* pps_out mode */
    REG32(XEC_GEN21_BASE + 0x8b0) |= BIT(31);   /* pps_in sync */
    REG32(XEC_GEN21_BASE + 0xC) |= BIT(12);     /* RGMII rx_neg_sel */
    REG32(XEC_GEN21_BASE + 0x64) |= BIT(7);     /* RGMII rx_neg_sel0 */
    REG32(XEC_GEN21_BASE + 0x4) |= BIT(17);     /* RGMII rx_neg_sel */
    REG32(XEC_GEN21_BASE + 0x4) |= BIT(19);     /* rmii_tx_neg_sel */
    REG32(XEC_GEN21_BASE + 0x4) |= BIT(21);     /* mii_rx_neg_sel */

    /* MDIO/PHY init */
    xec_mdio_cfg.MdioClkSel = MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV16;
    xec_mdio_cfg.MdioMode = MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22;
    /* PHY address, only 22 mode used */
    xec_mdio_cfg.PhyAddr = 0x00;
    xec_mdio_init(&xec_hdl, &xec_mdio_cfg);
    /* PHY reset */
    xec_phy_write(&xec_hdl, 0x0, BIT(15), 0);
    do {
        phy_reg = xec_phy_read(&xec_hdl, 0x0, 0);
    } while (phy_reg & BIT(15));

    /* Set PHY work mode: GMII 100M/1000M FD */
    phy_reg = xec_phy_read(&xec_hdl, 0x0, 0);
    phy_reg &= ~(BIT(14) | BIT(13) | BIT(12) | BIT(10) | BIT(6) | BIT(11) | BIT(8));
    phy_reg |= BIT(8);
#if (XEC_GEN21_SPEED == 1)
    phy_reg |= BIT(13);
#elif (XEC_GEN21_SPEED == 2)
    phy_reg |= BIT(6);
    phy_reg |= BIT(12);
#endif

    xec_phy_write(&xec_hdl, 0x0, phy_reg, 0);
    phy_reg = xec_phy_read(&xec_hdl, 0x0, 0);

    /* Poll PHY link status */
    printf("wait phy link ...\r\n");
    do {
        phy_reg = xec_phy_read(&xec_hdl, 0x1, 0);
    } while (!(phy_reg & BIT(2)));
    printf("phy link ok ...\r\n");
    eth_mac_addr_fileter(&xec_hdl, MyMac);
}

void main(void)
{
    printf("xec config start\r\n");

    /* Mark the non-cacheable memory region for USB DMA buffers */
    board_init_pmp();

#ifndef CFG_SIMULATION
    #ifdef MISC_HAS_XEC_SYS_CLK_DIV
    xec_sys_clk_div(0);
    #endif
#endif
    __enable_irq();
	ECLIC_Register_IRQ(XEC_GEN21_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                 ECLIC_LEVEL_TRIGGER, 2, 1,
                                 XEC_GEN21_IRQHandler);

    xec_gen21_init();
    lwip_init_task();

    timer_config();



    while(1)
    {
        udp_demo_test();
    }

    return ;

}
