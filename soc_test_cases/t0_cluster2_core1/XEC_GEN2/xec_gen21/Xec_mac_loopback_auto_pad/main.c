#include "nuclei_sdk_hal.h"
#include <string.h>

#define XEC_RXBUFNB 4
#define XEC_TXBUFNB 4

#define XEC_MTU         1536                  /*!< Basical 802.3 1500 Frame */
#define XEC_RX_BUF_SIZE XEC_MTU
#define XEC_TX_BUF_SIZE XEC_MTU
#define BUFFER_UDP_LEN  152

uint8_t Tx_Buff[XEC_TXBUFNB][XEC_TX_BUF_SIZE]
    __attribute__ ((aligned (16))) = {0};     /* Ethernet Transmit Buffer */

TPD_TypeDef  DMA_TPD_DscrTab[XEC_TXBUFNB]
    __attribute__ ((aligned (16)));           /* Ethernet TPD Descriptor */

uint8_t Rx_Buff[XEC_RXBUFNB][XEC_RX_BUF_SIZE]
    __attribute__ ((aligned (16))) = {0};     /* Ethernet Receiver Buffer */

RFD_TypeDef  DMA_RFD_DscrTab[XEC_RXBUFNB]
    __attribute__ ((aligned (16))) = {0};     /* Ethernet RFD Descriptor */

RRD_TypeDef  DMA_RRD_DscrTab[XEC_RXBUFNB]
    __attribute__ ((aligned (16))) = {0};     /* Ethernet RRD Descriptor */

uint8_t buffer_udp[BUFFER_UDP_LEN] = {

0x01, 0x00, 0x5e ,0x00, 0x00, 0xc9, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x08, 0x00, 0x45, 0x00,
0x00, 0x58, 0x12, 0x34, 0x40, 0x00, 0xff, 0x11, 0xe0, 0xb5, 0xc0, 0xa8, 0xc8, 0x02, 0xff, 0xff,
0xff, 0xff, 0x1f, 0x90, 0x1f, 0x90, 0x00, 0x44, 0x8d, 0xe2, 0x20, 0x4e, 0x75, 0x63, 0x6c, 0x65,
0x69, 0x20, 0x45, 0x74, 0x68, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x20, 0x43, 0x6f, 0x6e, 0x74, 0x72,
0x6f, 0x6c, 0x6c, 0x65, 0x72, 0x20, 0x0d, 0x0a, 0x54, 0x72, 0x61, 0x6e, 0x73, 0x6d, 0x69, 0x74,
0x20, 0x53, 0x6d, 0x6f, 0x6b, 0x65, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x32, 0x30, 0x32, 0x31,
0x30, 0x33, 0x32, 0x33, 0x0d, 0x0a
};

XEC_HandleTypeDef xec_hdl = {0};
FrameTypeDef frame = {0};
volatile uint32_t status = 0;

   

void XEC_GEN21_IRQHandler(void)
{
    uint8_t *buffer = 0;
    uint32_t length = 0;

    /* one packet received */
    if (SET == xec_mac_get_it_status(&xec_hdl, MAC_INT_STA_REG_RX_PKT_INT)) {
        
        frame = xec_rx_packet(&xec_hdl);  
        length = frame.length;
        buffer = frame.buffer;
        
        xec_mac_clear_it_status(&xec_hdl, MAC_INT_STA_REG_RX_PKT_INT);
        status = 1;
    }
}

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

uint8_t mac_addr[6] = {0x12,0x34,0x56,0x78,0x55,0xaa};
void main(void)
{
    #ifdef MISC_HAS_XEC_GEN21_HAS_CLK
    xec_gen21_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_XEC_GEN21_RST
    xec_gen21_set_rst(DISABLE);
    xec_gen21_set_rst(ENABLE);
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
#ifndef CFG_SIMULATION
    #ifdef MISC_HAS_XEC_SYS_CLK_DIV
    xec_sys_clk_div(0);
    #endif
#endif
    board_xec_init();
    XEC_TPDConfigTypeDef tpd_packet_para = {0};
    int32_t retVal = 0;
    uint8_t *buffer = 0;

    xec_hdl.reg = XEC_GEN21;
    xec_hdl.TPDescList = DMA_TPD_DscrTab;
    xec_hdl.RRDescList = DMA_RRD_DscrTab;
    xec_hdl.RFDescList = DMA_RFD_DscrTab;
    xec_hdl.tx_buff = (uint8_t*)(Tx_Buff);
    xec_hdl.rx_buff = (uint8_t*)(Rx_Buff);
    xec_hdl.TxBuffCnt = XEC_TXBUFNB;
    xec_hdl.RxBuffCnt = XEC_RXBUFNB;
    xec_hdl.TxDesc_Index = 0;
    xec_hdl.RxDesc_Index = 0;
    xec_hdl.Init.MACAddr = mac_addr;
    xec_hdl.Init.LoopbackMode = MAC_CTRL_REG_LP_EN_ENABLE;
    xec_hdl.Init.Speed = MAC_CTRL_REG_SPEED_100M;
    xec_hdl.Init.PhyInterface = MAC_CTRL_REG_MII_MODE_MII;

    /*------------------ DMA Tx Descriptors Configuration ----------------------*/
    eth_dma_tx_desc_list_init(&xec_hdl);
    /*------------------ DMA Rx Descriptors Configuration ----------------------*/
    eth_dma_rx_desc_list_init(&xec_hdl);
    eth_init(&xec_hdl);

    __HAL_MAC_CONTROL_DISABLE(&xec_hdl, MAC_CTRL_REG_RX_CHKSUM_EN); 

    xec_rx_pkt_it_delay_assert(&xec_hdl, 0);    

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt UDMA_IRQn */
    retVal = ECLIC_Register_IRQ(XEC_GEN21_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                ECLIC_LEVEL_TRIGGER, 1, 0,
                                XEC_GEN21_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1) {}
    }

    /* the length of packet is less than 64 byte, hardware will automatically pad 0 */
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer_udp), 48);
    tpd_packet_para.BUF_LEN = 48;
    tpd_packet_para.IPV4 = 1;
    tpd_packet_para.LAST = 1;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, 48);
    while (status == 0);
    status = 0;
    if ((((frame.descriptor->status1 & RRD_PKT_SIZE) >> RRD_PKT_SIZE_OFS) != 64) /* auto pad to 64 bytes length */
     || (xec_get_package_number(&xec_hdl, MAC_RX_64BYTES_PACKAGE_NUM) != 0x01)     /* receive one packet that is 64 bytes */
     || (((frame.descriptor->status0 & BITS(28, 31)) >> 28) != 0x03)             /* ipv4 and udp */
     || (!(frame.descriptor->status0 & BIT(23)))) {                              /* multicast address */
        simulation_fail();
        while (1) {}    
    }
    if (!MemoryCompare(frame.buffer, buffer, 48)) {
        simulation_fail();
        while (1) {}
    }

    simulation_pass();

    while(1){};
}
