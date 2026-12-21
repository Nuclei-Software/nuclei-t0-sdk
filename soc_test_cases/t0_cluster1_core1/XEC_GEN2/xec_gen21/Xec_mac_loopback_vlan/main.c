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

uint8_t buffer_svlan[BUFFER_UDP_LEN] = {

0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x88, 0xa8, 0x45, 0x00,
0x00, 0x58, 0x12, 0x34, 0x40, 0x00, 0xff, 0x11, 0xe0, 0xb5, 0xc0, 0xa8, 0xc8, 0x02, 0xff, 0xff,
0xff, 0xff, 0x1f, 0x90, 0x1f, 0x90, 0x00, 0x44, 0x8d, 0xe2, 0x20, 0x4e, 0x75, 0x63, 0x6c, 0x65,
0x69, 0x20, 0x45, 0x74, 0x68, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x20, 0x43, 0x6f, 0x6e, 0x74, 0x72,
0x6f, 0x6c, 0x6c, 0x65, 0x72, 0x20, 0x0d, 0x0a, 0x54, 0x72, 0x61, 0x6e, 0x73, 0x6d, 0x69, 0x74,
0x20, 0x53, 0x6d, 0x6f, 0x6b, 0x65, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x32, 0x30, 0x32, 0x31,
0x30, 0x33, 0x32, 0x33, 0x0d, 0x0a
};

uint8_t buffer1_no_vlan[BUFFER_UDP_LEN] = {

0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x81, 0x00, 0x45, 0x00,
0x00, 0x58, 0x12, 0x34, 0x40, 0x00, 0xff, 0x11, 0xe0, 0xb5, 0xc0, 0xa8, 0xc8, 0x02, 0xff, 0xff,
0xff, 0xff, 0x1f, 0x90, 0x1f, 0x90, 0x00, 0x44, 0x8d, 0xe2, 0x20, 0x4e, 0x75, 0x63, 0x6c, 0x65,
0x69, 0x20, 0x45, 0x74, 0x68, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x20, 0x43, 0x6f, 0x6e, 0x74, 0x72,
0x6f, 0x6c, 0x6c, 0x65, 0x72, 0x20, 0x0d, 0x0a, 0x54, 0x72, 0x61, 0x6e, 0x73, 0x6d, 0x69, 0x74,
0x20, 0x53, 0x6d, 0x6f, 0x6b, 0x65, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x32, 0x30, 0x32, 0x31,
0x30, 0x33, 0x32, 0x33, 0x0d, 0x0a
};

uint8_t buffer2_cvlan[BUFFER_UDP_LEN] = {

0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x81, 0x00, 0x45, 0x00,
0x00, 0x58, 0x12, 0x34, 0x40, 0x00, 0xff, 0x11, 0xe0, 0xb5, 0xc0, 0xa8, 0xc8, 0x02, 0xff, 0xff,
0xff, 0xff, 0x1f, 0x90, 0x1f, 0x90, 0x00, 0x44, 0x8d, 0xe2, 0x20, 0x4e, 0x75, 0x63, 0x6c, 0x65,
0x69, 0x20, 0x45, 0x74, 0x68, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x20, 0x43, 0x6f, 0x6e, 0x74, 0x72,
0x6f, 0x6c, 0x6c, 0x65, 0x72, 0x20, 0x0d, 0x0a, 0x54, 0x72, 0x61, 0x6e, 0x73, 0x6d, 0x69, 0x74,
0x20, 0x53, 0x6d, 0x6f, 0x6b, 0x65, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x32, 0x30, 0x32, 0x31,
0x30, 0x33, 0x32, 0x33, 0x0d, 0x0a
};

uint8_t buffer3_scvlan[BUFFER_UDP_LEN] = {

0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x88, 0xa8, 0x45, 0x00,
0x81, 0x00, 0x12, 0x34, 0x40, 0x00, 0xff, 0x11, 0xe0, 0xb5, 0xc0, 0xa8, 0xc8, 0x02, 0xff, 0xff,
0xff, 0xff, 0x1f, 0x90, 0x1f, 0x90, 0x00, 0x44, 0x8d, 0xe2, 0x20, 0x4e, 0x75, 0x63, 0x6c, 0x65,
0x69, 0x20, 0x45, 0x74, 0x68, 0x65, 0x72, 0x6e, 0x65, 0x74, 0x20, 0x43, 0x6f, 0x6e, 0x74, 0x72,
0x6f, 0x6c, 0x6c, 0x65, 0x72, 0x20, 0x0d, 0x0a, 0x54, 0x72, 0x61, 0x6e, 0x73, 0x6d, 0x69, 0x74,
0x20, 0x53, 0x6d, 0x6f, 0x6b, 0x65, 0x20, 0x54, 0x65, 0x73, 0x74, 0x20, 0x32, 0x30, 0x32, 0x31,
0x30, 0x33, 0x32, 0x33, 0x0d, 0x0a
};

uint8_t buffer4_svlan[BUFFER_UDP_LEN] = {

0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x00, 0x2b, 0x20, 0x21, 0x03, 0x23, 0x88, 0xa8, 0x45, 0x00,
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
    uint16_t rx_vlan = 0;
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

    /* insert CVLAN for packet without CVLAN */
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer1_no_vlan), BUFFER_UDP_LEN);
    tpd_packet_para.BUF_LEN = BUFFER_UDP_LEN;
    tpd_packet_para.VLAN_TAG = 0x0521;
    tpd_packet_para.INST_VALN_TAG = 1;
    tpd_packet_para.LAST = 1;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, BUFFER_UDP_LEN);
    while (status == 0);
    status = 0;
    rx_vlan = frame.descriptor->status1 & 0xffff;
    if ((rx_vlan != 0x0521)  /* vlan tag value check */
     || ((frame.descriptor->status0 & RRD_CVLAN_DET) != RRD_CVLAN_DET)) { /* cvlan tag check */
        printf("rx_vlan: %x\r\n", rx_vlan);
        simulation_fail();
        while (1) {}   
    }
    buffer = frame.buffer;
    for (uint32_t i = 0; i < BUFFER_UDP_LEN; i++) {
        /* except the inserted cvlan value (2 byte) */ 
        if (i < 14) {    
            if (buffer[i] != buffer1_no_vlan[i]) {
                printf("%d, frame.buffer: %x, buffer1_no_vlan: %x\r\n", i, buffer[i], buffer1_no_vlan[i]);
                
                simulation_fail();
                while (1) {}
            }   
        } else if (i > 15) {
            if (buffer[i] != buffer1_no_vlan[i - 4]) {
                printf("%d, frame.buffer: %x, buffer1_no_vlan: %x\r\n", i, buffer[i], buffer1_no_vlan[i - 4]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 14) {
            if (buffer[i] != 0x05) {
                printf("%d, frame.buffer: %x\r\n", 14, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 15) {
            if (buffer[i] != 0x21) {
                printf("%d, frame.buffer: %x\r\n", 15, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        }
    }

    /* packet already has CVLAN */
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer2_cvlan), BUFFER_UDP_LEN);
    tpd_packet_para.CVTAG = 1;
    tpd_packet_para.SVTAG = 0;
    tpd_packet_para.INST_VALN_TAG = 0;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, BUFFER_UDP_LEN);
    while (status == 0);
    status = 0;
    rx_vlan = frame.descriptor->status1 & 0xffff;
    if ((rx_vlan != 0x4500)  /* vlan tag value check */
     || ((frame.descriptor->status0 & RRD_CVLAN_DET) != RRD_CVLAN_DET)) { /* cvlan tag check */
        simulation_fail();   
    }
    buffer = frame.buffer;
    for (uint32_t i = 0; i < BUFFER_UDP_LEN; i++) {
        if (buffer[i] != buffer2_cvlan[i]) {
            printf("%d, frame.buffer: %x, buffer2_cvlan: %x\r\n", i, buffer[i], buffer2_cvlan[i]);
            simulation_fail();
            while (1) {}
        }
    }

    /* packet already has CVLAN, but hardware remove VLAN for the Rx packets */
    __HAL_MAC_CONTROL_ENABLE(&xec_hdl, MAC_CTRL_REG_VLAN_STRIP);
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer2_cvlan), BUFFER_UDP_LEN);
    tpd_packet_para.CVTAG = 1;
    tpd_packet_para.SVTAG = 0;
    tpd_packet_para.INST_VALN_TAG = 0;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, BUFFER_UDP_LEN);
    while (status == 0);
    status = 0;
    rx_vlan = frame.descriptor->status1 & 0xffff;
    if ((rx_vlan != 0x4500)  /* vlan tag value check */
     || ((frame.descriptor->status0 & RRD_CVLAN_DET) != RRD_CVLAN_DET)) { /* cvlan tag check */
        simulation_fail(); 
        while (1) {}  
    }
    buffer = frame.buffer;
    for (uint32_t i = 0; i < BUFFER_UDP_LEN; i++) {
        /* except the removed cvlan (4 byte) */
        if (i < 12) {
            if (buffer[i] != buffer2_cvlan[i]) {
                printf("%d, frame.buffer: %x, buffer2_cvlan: %x\r\n", i, buffer[i], buffer2_cvlan[i]);
                simulation_fail();
                while (1) {}
            }    
        } else if (i > 15) {
            if (buffer[i - 4] != buffer2_cvlan[i]) {
                printf("%d, frame.buffer: %x, buffer2_cvlan: %x\r\n", i, buffer[i - 4], buffer2_cvlan[i]);
                simulation_fail();
                while (1) {}
            }
        }
    }

    /* packet already has CVLAN & SVLAN */
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    __HAL_MAC_CONTROL_DISABLE(&xec_hdl, MAC_CTRL_REG_VLAN_STRIP);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer3_scvlan), BUFFER_UDP_LEN);
    tpd_packet_para.CVTAG = 1;
    tpd_packet_para.SVTAG = 1;
    tpd_packet_para.INST_VALN_TAG = 0;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, BUFFER_UDP_LEN);
    while (status == 0);
    status = 0;
    rx_vlan = frame.descriptor->status1 & 0xffff;
    if ((rx_vlan != 0x1234)  /* vlan tag value check */
     || ((frame.descriptor->status0 & RRD_CVLAN_DET) != RRD_CVLAN_DET)    /* cvlan tag check */
     || ((frame.descriptor->status1 & RRD_SVLAN_DET) != RRD_SVLAN_DET)) { /* TPID 88a8 svlan tag check */
        printf("rx_vlan: %x\r\n", rx_vlan);
        simulation_fail();
        while (1) {}   
    }
    buffer = frame.buffer;
    for (uint32_t i = 0; i < BUFFER_UDP_LEN; i++) {
        if (buffer[i] != buffer3_scvlan[i]) {
            printf("%d, frame.buffer: %x, buffer3_scvlan: %x\r\n", i, buffer[i], buffer3_scvlan[i]);
            delay_1ms(1);
            
        }
    }

    /* packet already has SVLAN and insert CVLAN */
    buffer = xec_get_current_tx_buffer(&xec_hdl);
    memcpy((uint8_t*)(buffer), (uint8_t*)(buffer4_svlan), BUFFER_UDP_LEN);
    tpd_packet_para.CVTAG = 0;
    tpd_packet_para.SVTAG = 1;
    tpd_packet_para.VLAN_TAG = 0x0314;
    tpd_packet_para.INST_VALN_TAG = 1;
    eth_dma_tx_packet_property_config(&xec_hdl, &tpd_packet_para);
    xec_tx_packet(&xec_hdl, BUFFER_UDP_LEN);
    while (status == 0);
    status = 0;
    rx_vlan = frame.descriptor->status1 & 0xffff;
    if ((rx_vlan != 0x0314)  /* vlan tag value check */
     || ((frame.descriptor->status0 & RRD_CVLAN_DET) != RRD_CVLAN_DET)    
     || ((frame.descriptor->status1 & RRD_SVLAN_DET) != RRD_SVLAN_DET)) { 
        printf("rx_vlan: %x\r\n", rx_vlan);
        simulation_fail();
        while (1) {}   
    }
    buffer = frame.buffer;
    for (uint32_t i = 0; i < BUFFER_UDP_LEN + 4; i++) {
        /* except the inserted vlan(4 byte) */ 
        if (i < 16) {    
            if (buffer[i] != buffer4_svlan[i]) {
                printf("%d, frame.buffer: %x, buffer4_svlan: %x\r\n", i, buffer[i], buffer4_svlan[i]);
                
                simulation_fail();
                while (1) {}
            }   
        } else if (i > 19) {
            if (buffer[i] != buffer4_svlan[i - 4]) {
                printf("%d, frame.buffer: %x, buffer4_svlan: %x\r\n", i, buffer[i], buffer4_svlan[i - 4]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 16) {
            if (buffer[i] != 0x81) {
                printf("%d, frame.buffer: %x\r\n", 16, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 17) {
            if (buffer[i] != 0x00) {
                printf("%d, frame.buffer: %x\r\n", 17, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 18) {
            if (buffer[i] != 0x03) {
                printf("%d, frame.buffer: %x\r\n", 18, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        } else if (i == 19) {
            if (buffer[i] != 0x14) {
                printf("%d, frame.buffer: %x\r\n", 19, buffer[i]);
                
                simulation_fail();
                while (1) {}
            }
        }
    }

    simulation_pass();

    while(1){};
}
