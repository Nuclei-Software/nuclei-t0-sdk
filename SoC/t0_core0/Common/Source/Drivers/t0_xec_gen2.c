/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "t0_xec_gen2.h"

static unsigned int crc_table[256] = {0};    /*<! used for hash table CRC calculation */

/**
  * @brief  Set the value for MAC Configure related registers. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  macconf pointer to a ETH_MACConfigTypeDef structure that contains
  *         the configuration of the MAC. 
  */
static void set_mac_config(XEC_HandleTypeDef *heth, ETH_MACConfigTypeDef *macconf)
{
    uint32_t macregval = 0;
    macregval = (
                    macconf->TXEN |
                    macconf->RXEN |
                    macconf->TXFC |
                    macconf->RXFC |
                    macconf->MAC_LP_EN |
                    macconf->FULL_DUPLEX |
                    macconf->CRCE |
                    macconf->FLCHK |
                    macconf->PROM_MODE |
                    macconf->SPEED |
                    macconf->MII_MODE |
                    macconf->RX_CHKSUM_EN |
                    macconf->RX_HASH_EN |
                    macconf->MULTI_ALL |
                    macconf->BROAD_EN |
                    macconf->SYS_CLK_IS_125 |
                    macconf->SYS_CLK_IS_25 |
                    macconf->RMII_MODE |
                    macconf->MAGIC_FRAME_EN |
                    macconf->PRLEN
                    );
    
    heth->reg->CTRL_REG = macregval;
}

/**
  * @brief  Set the value for DMA Configure related registers. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  dmaconf pointer to a ETH_DMAConfigTypeDef structure that contains
  *         the configuration of the MAC DMA. 
  */
static void set_dma_config(XEC_HandleTypeDef *heth, ETH_DMAConfigTypeDef *dmaconf)
{
    uint32_t dmaregval = 0;

    dmaregval = dmaconf->NUM_TPD_BURST_PREF;
    heth->reg->DMA_BURST_CTRL_1 = dmaregval;

    dmaregval = dmaconf->NUM_RFD_BURST_PREF | dmaconf->CUT_THRU_EN;
    heth->reg->DMA_BURST_CTRL_2 = dmaregval;

    dmaregval = dmaconf->DMAW_BURST | dmaconf->DMAR_BURST;
    heth->reg->DMA_BURST_REG = dmaregval;

    dmaregval = dmaconf->WATCHDOG_TIMER;
    heth->reg->WATCHDOG_REG = dmaregval;
}

/**
  * @brief  Set the DMA configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  dmaconf pointer to a ETH_DMAConfigTypeDef structure that contains
  *         the configuration of the MAC DMA. 
  */
void eth_set_dma_config(XEC_HandleTypeDef *heth, ETH_DMAConfigTypeDef *dmaconf)
{
    set_dma_config(heth, dmaconf);
}

/**
  * @brief  Set the MAC configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  macconf pointer to a ETH_MACConfigTypeDef structure that contains
  *         the configuration of the MAC. 
  */
void eth_set_mac_config(XEC_HandleTypeDef *heth, ETH_MACConfigTypeDef *macconf)
{
    set_mac_config(heth, macconf);
}

/**
  * @brief  MAC & DMA Configure
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_macdma_config(XEC_HandleTypeDef *heth)
{
    ETH_MACConfigTypeDef macDefaultConf = {0};

    macDefaultConf.TXEN = MAC_CTRL_REG_TXEN;                       /* MAC transmit enable */
    macDefaultConf.RXEN = MAC_CTRL_REG_RXEN;                       /* MAC receive enable */
    macDefaultConf.TXFC = MAC_CTRL_REG_TXFC;                       /* MAC transmit flow control enable */
    macDefaultConf.RXFC = MAC_CTRL_REG_RXFC;                       /* MAC receive flow control enable */
    macDefaultConf.MAC_LP_EN = heth->Init.LoopbackMode;            /* MAC internal Loop back enable */  
    macDefaultConf.FULL_DUPLEX = MAC_CTRL_REG_FULL_DUPLEX_FULL_DUPLEX;    /* Full-duplex mode */
    macDefaultConf.CRCE = MAC_CTRL_REG_CRCE_ENABLE;                       /* Enable MAC to attach CRC for th Tx packet */
    macDefaultConf.FLCHK = MAC_CTRL_REG_FLCHK_DISABLE;                    /* Length check disable */                 
    macDefaultConf.PRLEN = MAC_CTRL_REG_PRLEN(7);                  /* preamble length */
    macDefaultConf.PROM_MODE = MAC_CTRL_REG_PROM_MODE_ENABLE;      /* promiscuous mode enable */
    macDefaultConf.SPEED = heth->Init.Speed;                       /* MAC speed */
    macDefaultConf.MII_MODE = heth->Init.PhyInterface;             /* MAC-PHY interface */
    
    macDefaultConf.RX_CHKSUM_EN = MAC_CTRL_REG_RX_CHKSUM_EN_ENABLE;       /* RX checksum enable */
    macDefaultConf.RX_HASH_EN = MAC_CTRL_REG_RX_HASH_EN_FALSE;            /* hash table unused */
    macDefaultConf.MULTI_ALL = MAC_CTRL_REG_MULTI_ALL_TRUE;               /* All multi-case destination address is legal */
    macDefaultConf.BROAD_EN = MAC_CTRL_REG_BROAD_EN_TRUE;                 /* upload all broadcase fram without error to system */
    macDefaultConf.SYS_CLK_IS_125 = MAC_CTRL_REG_SYS_CLK_IS_125_TRUE;
    macDefaultConf.SYS_CLK_IS_25 = MAC_CTRL_REG_SYS_CLK_IS_25_FALSE;       /* system clk is 25MHz */
    macDefaultConf.RMII_MODE = MAC_CTRL_REG_RMII_MODE_RMII_MASTER_MODE;   /* RMII master mode */
    macDefaultConf.MAGIC_FRAME_EN = MAC_CTRL_REG_MAGIC_FRAME_EN_DISABLE;  /* Magic fram detect disable */

    set_mac_config(heth, &macDefaultConf);
}

/**
  * @brief  Transmit Packet Property Configure
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  TPDConfig pointer to a XEC_TPDConfigTypeDef structure that contains
  *         the configuration information for Tx Packet
  */
void eth_dma_tx_packet_property_config(XEC_HandleTypeDef *heth, XEC_TPDConfigTypeDef *TPDConfig)
{
    TPD_TypeDef *DMATxDscrTab = 0;
    uint32_t temp = 0;

    DMATxDscrTab = (TPD_TypeDef*) &(heth->TPDescList[heth->TxDesc_Index]);
    temp = TPD_BUFFER_LEN_VAL(TPDConfig->BUF_LEN) | TPD_VLAN_TAG_VAL(TPDConfig->VLAN_TAG);
    DMATxDscrTab->cfg0 = temp;

    temp = TPD_L4_HEAD_OFFSET_VAL(TPDConfig->L4_HEAD_OFFSET) | 
           TPD_IP_CHKSUM_OFFLOAD_VAL(TPDConfig->IP_CHKSUM_OFFLOAD) |
           TPD_TCP_CHKSUM_OFFLOAD_VAL(TPDConfig->TCP_CHKSUM_OFFLOAD) |
           TPD_UDP_CHKSUM_OFFLOAD_VAL(TPDConfig->UDP_CHKSUM_OFFLOAD) |
           TPD_SVTAG_VAL(TPDConfig->SVTAG) |
           TPD_CVTAG_VAL(TPDConfig->CVTAG) |
           TPD_INST_VALN_TAG_VAL(TPDConfig->INST_VALN_TAG) |
           TPD_IPV4_VAL(TPDConfig->IPV4) |
           TPD_ETH_II_VAL(TPDConfig->ETH_II) |
           TPD_PKT_ID_VAL(TPDConfig->PKT_ID) |
           TPD_TX_TIMESTAMP_VAL(TPDConfig->TX_TIMESTAMP) |
           TPD_LAST_VAL(TPDConfig->LAST);
    DMATxDscrTab->cfg1 = temp;     
}

/**
  * @brief  Configure the transmit packet buffer address.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  lo_addr low 32-bit buffer start address for the transmit packet
  * @param  hi_addr high 32-bit buffer start address for the transmit packet
  */
void eth_dma_tx_packet_addr_config(XEC_HandleTypeDef *heth, uint32_t lo_addr, uint32_t hi_addr)
{
    TPD_TypeDef *DMATxDscrTab = 0;

    DMATxDscrTab = (TPD_TypeDef*) &(heth->TPDescList[heth->TxDesc_Index]);

    DMATxDscrTab->buf_addr_lo = lo_addr;
    DMATxDscrTab->buf_addr_hi = hi_addr;
}

/**
  * @brief  Transmit Packet Description Ring Init
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_dma_tx_desc_list_init(XEC_HandleTypeDef *heth)
{
    TPD_TypeDef *DMATxDscrTab = 0;

    DMATxDscrTab = heth->TPDescList;
    for (uint32_t i = 0 ; i < heth->TxBuffCnt; i++) {
        DMATxDscrTab[i].buf_addr_lo = CAL_ADDR_LO(&(heth->tx_buff[i*XEC_TX_BUF_SIZE]));
        #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        DMATxDscrTab[i].buf_addr_hi = CAL_ADDR_HI((&(heth->tx_buff[i*XEC_TX_BUF_SIZE])));
        #endif
        DMATxDscrTab[i].cfg0 = heth->TxBuffCnt;
        DMATxDscrTab[i].cfg1 |= 1 << 31 |    
                                1 << 14 ;    
    }
    heth->reg->DESCRIPTOR_CTRL_REG_7 = CAL_ADDR_LO(DMATxDscrTab);      
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    heth->reg->DESCRIPTOR_CTRL_REG_6 = CAL_ADDR_HI(DMATxDscrTab);
    #endif
    heth->reg->DESCRIPTOR_CTRL_REG_5 &= ~BITS(16, 31);
    heth->reg->DESCRIPTOR_CTRL_REG_5 |= (heth->TxBuffCnt) << 16;  
}

/**
  * @brief  Receive Free & Return Description Ring Init
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_dma_rx_desc_list_init(XEC_HandleTypeDef *heth)
{
    RFD_TypeDef *DMARFDscrTab = heth->RFDescList;
    RRD_TypeDef *DMARRDscrTab = heth->RRDescList;
    for (uint32_t i = 0; i < heth->RxBuffCnt; i++) {
        DMARFDscrTab[i].buf_addr_lo = CAL_ADDR_LO(&(heth->rx_buff[i * XEC_RX_BUF_SIZE]));
        #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        DMARFDscrTab[i].buf_addr_hi = CAL_ADDR_HI((&(heth->rx_buff[i * XEC_RX_BUF_SIZE])));
        #endif
    }
    heth->reg->DESCRIPTOR_CTRL_REG_2 = CAL_ADDR_LO(DMARFDscrTab);      
    heth->reg->DESCRIPTOR_CTRL_REG_3 = CAL_ADDR_LO(DMARRDscrTab);      
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    heth->reg->DESCRIPTOR_CTRL_REG_1 = CAL_ADDR_HI((DMARFDscrTab));
    #endif
    
    heth->reg->DESCRIPTOR_CTRL_REG_4 &= ~BITS(0,27);
    heth->reg->DESCRIPTOR_CTRL_REG_4 |= heth->RxBuffCnt | (XEC_RX_BUF_SIZE << 16);    
    
    heth->reg->MAILBOX_REG_1 = heth->RxDesc_Index;          

}

/**
  * @brief  Set the value for MAC CMB reg. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  cmb pointer to a CMB_Typdef structure that contains
  *         the configuration of the CMB. 
  */
void set_cmb_config(XEC_HandleTypeDef *heth, CMB_Typdef *cmb)
{
    uint32_t tmpval = 0;

    heth->reg->CMB_BASE_ADDR_LO = cmb->addr_lo;
    heth->reg->CMB_BASE_ADDR_HI = cmb->addr_hi;
    tmpval = cmb->CMB_THRESHOLD |
             cmb->CMB_TIMER |
             cmb->CMB_EN;
    heth->reg->CMB_CTR_REG = tmpval;    
}

/**
  * @brief  Return the number of specified type package or its bytes. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module
  * @param  type select which register about package number or package byte number
  *     only one parameter can be selected which is shown as below:
  *     @arg MAC_RX_OK_PACKAGE_NUM: The number of good packet received and forwarded to the host memory
  *     @arg MAC_RX_BROADCAST_PACKAGE_NUM: The number of good broadcast packet received and forwarded to the host memory
  *     @arg MAC_RX_MULTICAST_PACKAGE_NUM: The number of good multicast packet(exclude pause frame) received and forwarded to the host memory
  *     @arg MAC_RX_PAUSE_PACKAGE_NUM: The number of pause packet received
  *     @arg MAC_RX_LLDP_PACKAGE_NUM: The number of LLDP packet received
  *     @arg MAC_RX_BAD_FCS_PACKAGE_NUM: The number of packets with bad FCS
  *     @arg MAC_RX_LEN_ERROR_PACKAGE_NUM: The number of packets with mismatch of length field and actual size
  *     @arg MAC_RX_PACKAGE_BYTES_CNT: The number of bytes of good packet received
  *     @arg MAC_RX_LESS_64BYTES_PACKAGE_NUM: The number of packets received that are less than 64 byte and with good FCS
  *     @arg MAC_RX_LESS_64BYTES_BAD_FCS_PACKAGE_NUM: The number of packets received that are less than 64 byte and with bad FCS
  *     @arg MAC_RX_64BYTES_PACKAGE_NUM: The number of good and bad packets received that are 64 byte long 
  *     @arg MAC_RX_65TO127BYTES_PACKAGE_NUM: The number of good and bad packets received that are between 65 and 127-byte long
  *     @arg MAC_RX_128TO255BYTES_PACKAGE_NUM: The number of good and bad packets received that are between 128 and 255-byte long
  *     @arg MAC_RX_256TO511BYTES_PACKAGE_NUM: The number of good and bad packets received that are between 256 and 511-byte long
  *     @arg MAC_RX_512TO1023BYTES_PACKAGE_NUM: The number of good and bad packets received that are between 512 and 1023-byte long
  *     @arg MAC_RX_1024TO1518BYTES_PACKAGE_NUM: The number of good and bad packets received that are between 1024 and 1518-byte long
  *     @arg MAC_RX_1519TOMAXBYTES_PACKAGE_NUM: The number of good and bad packets received that are between 1519 and MTU
  *     @arg MAC_RX_OVERSIZE_PACKAGE_NUM: The number of good and bad packets received that are more than MTU size
  *     @arg MAC_RX_FIFO_OVERFLOW_PACKAGE_NUM: The number of frame dropped due to occurrence of RX FIFO overflow
  *     @arg MAC_RX_NIBBLE_ERR_PACKAGE_NUM: The number of nibble error packets
  *     @arg MAC_RX_BROADCAST_PACKAGE_BYTES_CNT: The byte count of broadcast packet received and forwarded to the host memory
  *     @arg MAC_RX_MULTICAST_PACKAGE_BYTES_CNT: The byte count of multicast packet (exclude pause frame) received and forwarded to the host memory
  *     @arg MAC_RX_ADDR_ERR_PACKAGE_NUM: The number of packets with error destination address
  *     @arg MAC_TX_OK_PACKAGE_NUM: The number of good packet transmitted by software driver
  *     @arg MAC_TX_BROADCAST_PACKAGE_NUM: The number of good broadcast packet transmitted
  *     @arg MAC_TX_MULTICAST_PACKAGE_NUM: The number of good multicast packet transmitted (exclude pause frame)
  *     @arg MAC_TX_PAUSE_PACKAGE_NUM: The number of pause packet transmitted
  *     @arg MAC_TX_DEFERRED_PACKAGE_NUM: The number of packets transmitted that is deferred
  *     @arg MAC_TX_PACKAGE_BYTES_CNT: The number of bytes of data transmitted
  *     @arg MAC_TX_64BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are 64 byte long
  *     @arg MAC_TX_65TO127BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 65 and 127-byte long
  *     @arg MAC_TX_128TO255BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 128 and 255-byte long
  *     @arg MAC_TX_256TO511BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 256 and 511-byte long
  *     @arg MAC_TX_512TO1023BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 512 and 1023-byte long
  *     @arg MAC_TX_1024TO1518BYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 1024 and 1518-byte long
  *     @arg MAC_TX_1519TOMAXBYTES_PACKAGE_NUM: The number of good and bad packets transmitted that are between 1519 and MTU
  *     @arg MAC_TX_SINGLE_COLLISION_PACKAGE_NUM: The number of packets subsequently transmitted successfully with a single collision
  *     @arg MAC_TX_MULTI_COLLISION_PACKAGE_NUM: The number of packets subsequently transmitted successfully with multiple collisions
  *     @arg MAC_TX_LATE_COLLISION_PACKAGE_NUM: The number of packets transmitted with late collisions
  *     @arg MAC_TX_ABORT_PACKAGE_NUM: The number of transmit packets aborted due to excessive collisions
  *     @arg MAC_TX_FIFO_UNDERRUN_PACKAGE_NUM: The number of transmit packets aborted due to transmit FIFO underrun
  *     @arg MAC_TX_LEN_ERROR_PACKAGE_NUM: The number of transmit packets with length field does not match the actual frame size
  *     @arg MAC_TX_OVERSIZE_PACKAGE_NUM: The number of transmit packets which size larger than MTU
  *     @arg MAC_TX_BROADCAST_PACKAGE_BYTES_CNT: The byte count of broadcast packet transmitted
  *     @arg MAC_TX_MULTICAST_PACKAGE_BYTES_CNT: The byte count of multicast packet (exclude pause frame) transmitted
  *
  * @return the number of specified type package or its bytes
  */
uint32_t xec_get_package_number(XEC_HandleTypeDef *heth, uint8_t type)
{
    uint32_t tmpval = 0;
    tmpval = REG32(((uintptr_t)heth->reg + MAC_RX_OK_OFFSET + (0x04 * (type))));
    
    return tmpval;
}

/**
  * @brief  Set the rx & tx delay line when working in RGMII mode. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  rx_delay rx delay line 
  * @param  tx_delay tx delay line 
  */
void xec_delay_sel(XEC_HandleTypeDef *heth, uint32_t rx_delay, uint32_t tx_delay)
{
    uint32_t tmpval = 0;
    tmpval = MAC_DELAY_SEL_TXC_DELAY_SEL(tx_delay) | MAC_DELAY_SEL_RXC_DELAY_SEL(rx_delay);
    heth->reg->DELAY_SEL = tmpval;
}

/**
  * @brief  back-off control on collision when work in half-duplex mode. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  num rx delay line 
  * @param  status ENABLE or DISABLE 
  */
void xec_half_duplex_ctrl(XEC_HandleTypeDef *heth, uint32_t num, ControlStatus status)
{
    if (DISABLE == status) {
        heth->reg->HALF_CTRL_REG &= ~MAC_HALF_CTRL_REG_BACKOFF_EN_ENABLE;
    } else {
        heth->reg->HALF_CTRL_REG = (MAC_HALF_CTRL_REG_BACKOFF_EN_ENABLE | MAC_HALF_CTRL_REG_RETRY_NUM(num));
    }  
}

/**
  * @brief  back to back Tx & Rx packet gap configuration
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  tx_ipg Minimum back to back Tx packet gap 
  * @param  rx_ipg Minimum requirement for the back to back Rx franes gap  
  */
void xec_set_packet_gap(XEC_HandleTypeDef *heth, uint32_t tx_ipg, uint32_t rx_ipg)
{
    uint32_t tmpval = 0;
    tmpval = MAC_IPG_REG_TX_IPG(tx_ipg) | MAC_IPG_REG_RX_IPG(rx_ipg);
    heth->reg->IPG_REG = tmpval;
}

/**
  * @brief  configure the SVLAN ID
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  id support 88a8, 9100, 9200, 9300, ...  
  */
void xec_set_svlan_id(XEC_HandleTypeDef *heth, uint16_t id)
{
    heth->reg->SVLAN = id;
}

/**
  * @brief  CMB configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  */
void eth_cmb_config(XEC_HandleTypeDef *heth)
{
    CMB_Typdef cmb = {0};

    cmb.CMB_THRESHOLD = MAC_CMB_CTR_REG_CMB_THRESHOLD(0);  
    cmb.CMB_TIMER = MAC_CMB_CTR_REG_CMB_TIMER(0x400);      
    cmb.CMB_EN = 0;
    cmb.addr_lo = 0x0;
    cmb.addr_hi = 0x0;
    set_cmb_config(heth, &cmb);
}

/**
  * @brief  Set the CMB configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module  
  */
void eth_set_cmb(XEC_HandleTypeDef *heth)
{
    set_cmb_config(heth, heth->cmb);
}

/**
  * @brief  Initiate ETH 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module  
  */
void eth_init(XEC_HandleTypeDef *heth)
{
    /* MDIO Configure */
    /* MAC, DMA Ring Configure */
    eth_macdma_config(heth);
  
    /*------------------ Mask all int ----------------------*/
    xec_mac_it_mask(heth, BITS(0, 5) | BITS(7, 12));      
    xec_mac_set_unicast_addr(heth);
    
    heth->reg->SRAM_CTRL_REG_6 = 0x1;  
    heth->reg->SRAM_CTRL_REG_6 = 0x0;
        
    heth->reg->MAILBOX_REG_1 = 1;      
}

/**
  * @brief  Sends an Ethernet frame.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  FrameLength Amount of data to be sent
  */
void xec_tx_packet(XEC_HandleTypeDef *heth, uint32_t FrameLength)
{
    
    uint16_t TPD_CONS_IDX = 0;
    uint16_t TPD_PROD_IDX = 0;
    uint32_t MAILBOX = 0;

    while (1) {
        MAILBOX = heth->reg->MAILBOX_REG_2 ;
        TPD_CONS_IDX = (MAILBOX >> 16) & 0xFFFF;
        TPD_PROD_IDX = MAILBOX & 0xFFFF;
        if (TPD_PROD_IDX < heth->TxBuffCnt -1) {
            if ((TPD_PROD_IDX + 1) != TPD_CONS_IDX)
                break;
        } else {
            if (0x0 != TPD_CONS_IDX)
                break;
        }
        
    }
    if (TPD_PROD_IDX < heth->TxBuffCnt -1) {
        heth->reg->MAILBOX_REG_2 = TPD_PROD_IDX + 1;
        heth->TxDesc_Index = TPD_PROD_IDX + 1;
    } else {
        heth->reg->MAILBOX_REG_2 = 0;
        heth->TxDesc_Index = 0;
    }
}

/**
  * @brief  get the buffer start address for the transmit packet.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @return the buffer start address
  */
uint8_t * xec_get_current_tx_buffer(XEC_HandleTypeDef *heth)
{
    return (uint8_t *)(uintptr_t)CAL_ADDR((uintptr_t)(heth->tx_buff + heth->TxDesc_Index * XEC_TX_BUF_SIZE));
}

/**
  * @brief  Check whether a complete Ethernet frame has been received.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  frame pointer to a FrameTypeDef structure that contains the received frame
  *
  * @return 1 the last segment of a frame is ready
  * @return 0 no complete frame is ready
  */
uint32_t xec_check_received_frame(XEC_HandleTypeDef *heth, FrameTypeDef* frame)
{
    RRD_TypeDef *DMARxDescToSet = (RRD_TypeDef*) &(heth->RRDescList[heth->RxDesc_Index]);

    (void)frame;

    if ((DMARxDescToSet->status1 & BIT(31)) != 0) {
        return 1;
    }

    return 0;
}

/**
  * @brief  receive Ethernet frame.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  *
  * @return Frame status struct
  */
FrameTypeDef xec_rx_packet(XEC_HandleTypeDef *heth)
{
    uint32_t rx_status0 = 0, rx_status1 = 0;
    uint32_t RRD_PROD_IDX = 0, MAILBOX = 0, RRD_CONS_IDX = 0;
    FrameTypeDef frame = {0};
    RRD_TypeDef  *DMARxDescToSet =(RRD_TypeDef*) &(heth->RRDescList[heth->RxDesc_Index]);

    rx_status0 = DMARxDescToSet->status0;
    rx_status1 = DMARxDescToSet->status1;
    
    /* clear to 0 after read out the RRD */
    DMARxDescToSet->status1 &= ~BIT(31);
    frame.length = (((rx_status1 & BITS(16,29)) >> 16) & BITS(0, 14)) - 4;
    frame.buffer = (uint8_t *)(uintptr_t)CAL_ADDR((uintptr_t)(heth->rx_buff + heth->RxDesc_Index * XEC_RX_BUF_SIZE));
    frame.descriptor = DMARxDescToSet;
    
    while (1) {
        MAILBOX = heth->reg->MAILBOX_REG_1 ;
        RRD_CONS_IDX = (MAILBOX >> 15) & 0xFFF;
        RRD_PROD_IDX = MAILBOX & 0xFFF;
        
        if (RRD_PROD_IDX < heth->RxBuffCnt -1) {
            if ((RRD_PROD_IDX + 1) != RRD_CONS_IDX)
                break;
        } else {
            if (0x0 != RRD_CONS_IDX)
                break;
        }
    }

    if (RRD_PROD_IDX < heth->RxBuffCnt -1) {
        heth->reg->MAILBOX_REG_1 = RRD_PROD_IDX +1;
    } else {
        heth->reg->MAILBOX_REG_1 = 0;
    }

    heth->RxDesc_Index = RRD_PROD_IDX;

    return frame;
}

/**
  * @brief  swap the bit value in byte.
  *
  * @param  data the value to be reversed
  *
  * @return reversed value
  */
static uint8_t reverse8(uint8_t data) 
{
    uint8_t i;
    uint8_t temp = 0;

    for (i = 0; i < 8; i++)	    				
        temp |= ((data >> i) & 0x01) << (7 - i);
    return temp;
}

/**
  * @brief  swap the bit value in word.
  *
  * @param  data the value to be reversed
  *
  * @return reversed value
  */
static uint32_t reverse32(uint32_t data) 
{
    uint8_t i;
    uint32_t temp = 0;

    for (i = 0; i < 32; i++)					
        temp |= ((data >> i) & 0x01) << (31 - i);
    return temp;
}

/**
  * @brief  CRC32 calculation for hash table.
  *
  * @param  addr point to the buffer
  * @param  num buffer length
  *
  * @return CRC32 result
  */
static uint32_t crc32(uint8_t* addr, int num) 
{
    uint8_t data;
    uint32_t crc = 0xffffffff;					
    int i;

    for (; num > 0; num--) {
        data = *addr++;
        data = reverse8(data);					
        crc = crc ^ (data << 24);				
        for (i = 0; i < 8; i++) {				
            if (crc & 0x80000000)				
                crc = (crc << 1) ^ 0x04c11db7;
            else {
                crc <<= 1;						
            }
        }
    }
    crc = reverse32(crc);						
    crc = crc ^ 0xffffffff;	                	
    return crc;                                 
}

/**
  * @brief  LPI configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  lpi pointer to a XEC_LPIInitTypeDef structure that contains
  *         the configuration of the LPI. 
  */
void xec_mac_lpi_config(XEC_HandleTypeDef *heth, XEC_LPIInitTypeDef *lpi)
{
    uint32_t tmpval = 0;
    tmpval = lpi->LPI_ENTER_CNT |
             lpi->LPI_WT |
             lpi->LPI_EN;
    heth->reg->LPI_REG = tmpval;
}

/**
  * @brief  soft reset SRAM pointer when the SRAM configure is changed.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_soft_reset_sram(XEC_HandleTypeDef *heth)
{
    heth->reg->SRAM_CTRL_REG_6 = 0x1;  
    heth->reg->SRAM_CTRL_REG_6 = 0x0;    
}

/**
  * @brief  set unicast station address.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_set_unicast_addr(XEC_HandleTypeDef *heth)
{
    heth->reg->STAD_LO_REG = ((heth->Init.MACAddr[3]<< 24) | (heth->Init.MACAddr[2] << 16) | (heth->Init.MACAddr[1] << 8) | heth->Init.MACAddr[0]);
    heth->reg->STAD_HI_REG = ((heth->Init.MACAddr[5] << 8) | heth->Init.MACAddr[4]);
}

/**
  * @brief  Delay assert the rx_pkt_it.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  dly_cnt delay cycle counter, the cycle is 2us
  */
void xec_rx_pkt_it_delay_assert(XEC_HandleTypeDef *heth, uint16_t dly_cnt)
{
    heth->reg->INTR_TIMER2_REG &= ~MAC_INTR_TIMER2_REG_INTR_MOD_RX_TIMER_MASK;
    heth->reg->INTR_TIMER2_REG |= MAC_INTR_TIMER2_REG_INTR_MOD_RX_TIMER(dly_cnt);
}

/**
  * @brief  Delay assert the tx_pkt_it.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  dly_cnt delay cycle counter, the cycle is 2us
  */
void xec_tx_pkt_it_delay_assert(XEC_HandleTypeDef *heth, uint16_t dly_cnt)
{
    heth->reg->INTR_TIMER2_REG &= ~MAC_INTR_TIMER2_REG_INTR_MOD_TX_TIMER_MASK;
    heth->reg->INTR_TIMER2_REG |= MAC_INTR_TIMER2_REG_INTR_MOD_TX_TIMER(dly_cnt);
}

/**
  * @brief  hash table set for MAC address filter .
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  mac_addr point to the MAC address buffer
  */
void eth_mac_addr_fileter(XEC_HandleTypeDef *heth, uint8_t * mac_addr)
{
    uint32_t crc32_val = crc32(mac_addr, 6);
    
    uint8_t mac_addr_filter = (crc32_val & 0x3f);
    
    if (mac_addr_filter > 31) {
        heth->reg->RX_HASH_TABLE2_REG = BIT((mac_addr_filter - 32));
    } else {
        heth->reg->RX_HASH_TABLE1_REG = BIT(mac_addr_filter);
    }
}

/**
  * @brief mask XEC interrupt
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  it_mask which interrupt or combination
  *     only one parameter can be selected which is shown as below:
  *     @arg MAC_INT_STA_REG_RXF_OF_INT: RX FIFO full interrupt
  *     @arg MAC_INT_STA_REG_RFD_UR_INT: RFD ring is empty interrupt
  *     @arg MAC_INT_STA_REG_TXF_UR_INT: TXF underrun interrupt
  *     @arg MAC_INT_STA_REG_DMAR_TO_INT: DMA Read operation timeout interrupt
  *     @arg MAC_INT_STA_REG_DMAW_TO_INT: DMA Write operation timeout interrupt
  *     @arg MAC_INT_STA_REG_TX_PKT_INT: one packet is transmitted to PHY interrupt
  *     @arg MAC_INT_STA_REG_RX_PKT_INT: one packet received, and upload to the host memory interrupt
  *     @arg MAC_INT_STA_REG_DMAW_BUS_ERR_INT: DMAW bus error interrupt
  *     @arg MAC_INT_STA_REG_DMAR_BUS_ERR_INT: DMAR bus error interrupt
  *     @arg MAC_INT_STA_REG_CMB_INT: CMB DMAW is done interrupt
  *     @arg MAC_INT_STA_REG_MAGIC_FRAME_INT: magic frame is detected interrupt
  */
void xec_mac_it_mask(XEC_HandleTypeDef *heth, uint32_t it_mask)
{
    heth->reg->INT_MSK_REG |= it_mask;
}

/**
  * @brief enable XEC interrupt
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  it which interrupt or combination
  *     only one parameter can be selected which is shown as below:
  *     @arg MAC_INT_STA_REG_RXF_OF_INT: RX FIFO full interrupt
  *     @arg MAC_INT_STA_REG_RFD_UR_INT: RFD ring is empty interrupt
  *     @arg MAC_INT_STA_REG_TXF_UR_INT: TXF underrun interrupt
  *     @arg MAC_INT_STA_REG_DMAR_TO_INT: DMA Read operation timeout interrupt
  *     @arg MAC_INT_STA_REG_DMAW_TO_INT: DMA Write operation timeout interrupt
  *     @arg MAC_INT_STA_REG_TX_PKT_INT: one packet is transmitted to PHY interrupt
  *     @arg MAC_INT_STA_REG_RX_PKT_INT: one packet received, and upload to the host memory interrupt
  *     @arg MAC_INT_STA_REG_DMAW_BUS_ERR_INT: DMAW bus error interrupt
  *     @arg MAC_INT_STA_REG_DMAR_BUS_ERR_INT: DMAR bus error interrupt
  *     @arg MAC_INT_STA_REG_CMB_INT: CMB DMAW is done interrupt
  *     @arg MAC_INT_STA_REG_MAGIC_FRAME_INT: magic frame is detected interrupt
  */
void xec_mac_it_enable(XEC_HandleTypeDef *heth, uint32_t it)
{
    heth->reg->INT_MSK_REG &= ~it ;
}

/**
  * @brief get XEC interrupt flag status 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  XEC_IT which interrupt status
  *     only one parameter can be selected which is shown as below:
  *     @arg MAC_INT_STA_REG_RXF_OF_INT: RX FIFO full interrupt
  *     @arg MAC_INT_STA_REG_RFD_UR_INT: RFD ring is empty interrupt
  *     @arg MAC_INT_STA_REG_TXF_UR_INT: TXF underrun interrupt
  *     @arg MAC_INT_STA_REG_DMAR_TO_INT: DMA Read operation timeout interrupt
  *     @arg MAC_INT_STA_REG_DMAW_TO_INT: DMA Write operation timeout interrupt
  *     @arg MAC_INT_STA_REG_TX_PKT_INT: one packet is transmitted to PHY interrupt
  *     @arg MAC_INT_STA_REG_RX_PKT_INT: one packet received, and upload to the host memory interrupt
  *     @arg MAC_INT_STA_REG_DMAW_BUS_ERR_INT: DMAW bus error interrupt
  *     @arg MAC_INT_STA_REG_DMAR_BUS_ERR_INT: DMAR bus error interrupt
  *     @arg MAC_INT_STA_REG_CMB_INT: CMB DMAW is done interrupt
  *     @arg MAC_INT_STA_REG_MAGIC_FRAME_INT: magic frame is detected interrupt
  *
  * @retval SET the specified interrupt is triggerd
  * @retval RESET the specified interrupt is bot triggerd
  */
FlagStatus xec_mac_get_it_status(XEC_HandleTypeDef *heth, uint32_t XEC_IT)
{
    if (heth->reg->INT_STA_REG & XEC_IT) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief clear XEC interrupt flag status 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  XEC_IT which interrupt status
  *     only one parameter can be selected which is shown as below:
  *     @arg MAC_INT_STA_REG_RXF_OF_INT: RX FIFO full interrupt
  *     @arg MAC_INT_STA_REG_RFD_UR_INT: RFD ring is empty interrupt
  *     @arg MAC_INT_STA_REG_TXF_UR_INT: TXF underrun interrupt
  *     @arg MAC_INT_STA_REG_DMAR_TO_INT: DMA Read operation timeout interrupt
  *     @arg MAC_INT_STA_REG_DMAW_TO_INT: DMA Write operation timeout interrupt
  *     @arg MAC_INT_STA_REG_TX_PKT_INT: one packet is transmitted to PHY interrupt
  *     @arg MAC_INT_STA_REG_RX_PKT_INT: one packet received, and upload to the host memory interrupt
  *     @arg MAC_INT_STA_REG_DMAW_BUS_ERR_INT: DMAW bus error interrupt
  *     @arg MAC_INT_STA_REG_DMAR_BUS_ERR_INT: DMAR bus error interrupt
  *     @arg MAC_INT_STA_REG_CMB_INT: CMB DMAW is done interrupt
  *     @arg MAC_INT_STA_REG_MAGIC_FRAME_INT: magic frame is detected interrupt
  */
void xec_mac_clear_it_status(XEC_HandleTypeDef *heth, uint32_t XEC_IT)
{
    heth->reg->INT_STA_REG = XEC_IT;
}

/**
  * @brief  Soft reset mac logic.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_soft_reset(XEC_HandleTypeDef *heth)
{
    heth->reg->SOFT_RESET |= 0x1;    
}

/**
  * @brief get the MDIO busy status
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  *
  * @retval SET MDOI is in busy status
  * @retval RESET MDOI is in free
  */
FlagStatus xec_mdio_busy_status(XEC_HandleTypeDef *heth)
{
    if (heth->reg->MDIO_STATUS_REG & MAC_MDIO_STATUS_REG_MDIO_BUSY) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief Initial MDIO
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  mdio pointer to a XEC_MdioPhyInitTypeDef structure that contains
  *         the configuration information for XEC MDIO module
  */
void xec_mdio_init(XEC_HandleTypeDef *heth, XEC_MdioPhyInitTypeDef * mdio)
{
    uint32_t temp, temp1;

    temp = heth->reg->MDIO_CTRL_REG_1;
    temp1 = heth->reg->MDIO_CTRL_REG_2;
    if (mdio->MdioMode == MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE45) {
        temp &= ~(MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_MASK | MAC_MDIO_CTRL_REG_1_MDIO_MODE);
        temp1 &= ~(MAC_MDIO_CTRL_REG_2_PRTAD_MASK | MAC_MDIO_CTRL_REG_2_DEVAD_MASK);
        temp |= (mdio->MdioClkSel | mdio->MdioMode);
        temp1 |= (MAC_MDIO_CTRL_REG_2_PRTAD(mdio->PortAddr) | MAC_MDIO_CTRL_REG_2_DEVAD(mdio->DevAddr));
    } else {
        temp &= ~(MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_MASK | MAC_MDIO_CTRL_REG_1_MDIO_MODE);
        temp1 &= ~MAC_MDIO_CTRL_REG_2_PHY_ADDR_MASK;
        temp |= (mdio->MdioClkSel | mdio->MdioMode);
        temp1 |= MAC_MDIO_CTRL_REG_2_PHY_ADDR(mdio->PhyAddr);
    }
    heth->reg->MDIO_CTRL_REG_1 = temp;
    heth->reg->MDIO_CTRL_REG_2 = temp1;
}

/**
  * @brief  writes to the PHY register
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  reg_addr PHY register address
  * @param  data writed to PHY register address
  * @param  mode mdio mode select, 
  *     @arg MAC_MDIO_MODE_CLAUSE45: clause 45 mode
  *     @arg MAC_MDIO_MODE_CLAUSE22: clause 22 mode
  *
  * @retval SUCCESS Operation done
  * @retval ERROR Operation failed
  */
ErrStatus xec_phy_write(XEC_HandleTypeDef *heth, uint32_t reg_addr, uint16_t data, uint32_t mode)
{
    uint32_t temp, temp1;
    uint32_t timeout = 0;

    temp = heth->reg->MDIO_CTRL_REG_1;
    temp1 = heth->reg->MDIO_CTRL_REG_2;

    /* set phy reg & data */
    if (mode == MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE45) {
        temp1 &= ~MAC_MDIO_CTRL_REG_2_EX_REG_ADDR_MASK;
        temp1 |= MAC_MDIO_CTRL_REG_2_EX_REG_ADDR(reg_addr);
        heth->reg->MDIO_CTRL_REG_2 = temp1;
    } else {
        temp &= ~MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR_MASK;
        temp |= MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR(reg_addr);
    }
    temp &= ~(MAC_MDIO_CTRL_REG_1_MDIO_DATA_MASK | MAC_MDIO_CTRL_REG_1_MDIO_RD_WR);
    temp |= (MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_WRITE | MAC_MDIO_CTRL_REG_1_MDIO_DATA(data));
    heth->reg->MDIO_CTRL_REG_1 = temp;

    /* start the MDIO operation */
    heth->reg->MDIO_CTRL_REG_1 |= MAC_MDIO_CTRL_REG_1_MDIO_START;

    /* wait until completely*/
    while((SET == xec_mdio_busy_status(heth)) && (++timeout < MDIO_RW_TIMEOUT_VAL)) {}
    if (SET == xec_mdio_busy_status(heth)) {
        return ERROR;
    } else {
        return SUCCESS;
    }
}

/**
  * @brief  reads from the PHY register
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  reg_addr PHY register address
  * @param  mode mdio mode select, 
  *     @arg MAC_MDIO_MODE_CLAUSE45: clause 45 mode
  *     @arg MAC_MDIO_MODE_CLAUSE22: clause 22 mode
  *
  * @return the data readed from PHY register
  */
uint16_t xec_phy_read(XEC_HandleTypeDef *heth, uint32_t reg_addr, uint32_t mode)
{
    uint32_t temp, temp1;

    temp = heth->reg->MDIO_CTRL_REG_1;
    temp1 = heth->reg->MDIO_CTRL_REG_2;

    /* set phy reg */
    if (mode == MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE45) {
        temp1 &= ~MAC_MDIO_CTRL_REG_2_EX_REG_ADDR_MASK;
        temp1 |= MAC_MDIO_CTRL_REG_2_EX_REG_ADDR(reg_addr);
        heth->reg->MDIO_CTRL_REG_2 = temp1;
    } else {
        temp &= ~MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR_MASK;
        temp |= MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR(reg_addr);
    }
    /* read reg */
    temp &= ~MAC_MDIO_CTRL_REG_1_MDIO_RD_WR;
    temp |= MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_READ;
    heth->reg->MDIO_CTRL_REG_1 = temp;

    /* start the MDIO operation */
    heth->reg->MDIO_CTRL_REG_1 |= MAC_MDIO_CTRL_REG_1_MDIO_START;

    /* wait until completely */
    while(SET == xec_mdio_busy_status(heth)) {}

    return (heth->reg->MDIO_STATUS_REG & MAC_MDIO_STATUS_REG_MDIO_READOUT_DATA);
}

/**
  * @brief  MDIO continue read, only for clause 45 mode
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  start_addr start address used for address-auto-incement to continue read
  * @param  buffer pointer to the buffer for storing the readout data
  * @param  Length the length of continue register
  *  
  * @retval SUCCESS Operation done
  * @retval ERROR Operation failed
  */
ErrStatus xec_phy_post_read(XEC_HandleTypeDef *heth,  uint32_t start_addr, uint16_t* buffer, uint32_t Length)
{  
    uint32_t temp, temp1;

    temp = heth->reg->MDIO_CTRL_REG_1;
    temp1 = heth->reg->MDIO_CTRL_REG_2;

    temp1 &= ~MAC_MDIO_CTRL_REG_2_EX_REG_ADDR_MASK;
    temp1 |= MAC_MDIO_CTRL_REG_2_EX_REG_ADDR(start_addr);
    heth->reg->MDIO_CTRL_REG_2 = temp1;

    /* read reg enable */
    temp &= ~MAC_MDIO_CTRL_REG_1_MDIO_RD_WR;
    temp |= MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_READ;
    heth->reg->MDIO_CTRL_REG_1 = temp;
    
    /* start the MDIO operation */
    heth->reg->MDIO_CTRL_REG_1 |= MAC_MDIO_CTRL_REG_1_MDIO_START;
    /* wait until completely */
    while(SET == xec_mdio_busy_status(heth)) {}

    /* dummp read */
    *(uint16_t*)(buffer) = (uint16_t)(heth->reg->MDIO_STATUS_REG & MAC_MDIO_STATUS_REG_MDIO_READOUT_DATA);

    /* continue read enable */
    heth->reg->MDIO_CTRL_REG_1 |= MAC_MDIO_CTRL_REG_1_MDIO_POST_RD_INC;
    for (int i = 0; i < Length; i++) {
        /* set 1 to initiate the MDIO operation */
        heth->reg->MDIO_CTRL_REG_1 |= MAC_MDIO_CTRL_REG_1_MDIO_START;
        /* wait until completely */
        while(SET == xec_mdio_busy_status(heth)) {}

        *(uint16_t*)(buffer++) = (uint16_t)(heth->reg->MDIO_STATUS_REG & MAC_MDIO_STATUS_REG_MDIO_READOUT_DATA);
    }

    return SUCCESS;
}
