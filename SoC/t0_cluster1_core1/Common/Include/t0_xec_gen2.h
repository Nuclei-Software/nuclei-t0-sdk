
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

#ifndef _T0_XEC_GEN2_H_
#define _T0_XEC_GEN2_H_
/*!
 * \file     t0_xec_gen2.h
 * @brief    This file contains all the functions prototypes for the XEC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif
#include "t0.h"

/* Exported types ------------------------------------------------------------*/
#ifndef ETH_TX_DESC_CNT
 #define ETH_TX_DESC_CNT         4     /*!< The depth of TPD */
#endif
	 
#ifndef ETH_RX_DESC_CNT
 #define ETH_RX_DESC_CNT         4     /*!< The depth of RRD&RFD */ 
#endif

/** 
  * @brief  RFD structure definition
  */
typedef struct{
    uint32_t buf_addr_lo;    /*!< The low 32-bit address of the receive buffer in host memory */    
    uint32_t buf_addr_hi;    /*!< The high 32-bit address of the receive buffer in host memory */
} RFD_TypeDef;

/** 
  * @brief  RRD about status structure definition
  */
typedef struct{
    uint32_t status0;        /*!< The low 32-bit status about the received packet's summary information */
    uint32_t status1;        /*!< The high 32-bit status about the received packet's summary information */   
} RRD_TypeDef;

/** 
  * @brief  TPD structure definition
  */
typedef struct{
    uint32_t cfg0;           /*!< The low 32-bit status about the transmit packet's information */
    uint32_t cfg1;           /*!< The high 32-bit status about the transmit packet's information */    
    uint32_t buf_addr_lo;    /*!< The low 32-bit buffer start Address for the transmit packet */
    uint32_t buf_addr_hi;    /*!< The high 32-bit buffer start Address for the transmit packet */
} TPD_TypeDef;

/** 
  * @brief  Received packet's information structure definition
  */
typedef struct {
    uint32_t length;         /*!< Received packet's length */
    uint8_t *buffer;         /*!< the start address of received packet buffer */
    RRD_TypeDef *descriptor;    /*!< RRD structure */
} FrameTypeDef;

/** 
  * @brief  DMA Receive Descriptors Wrapper structure definition
  */
typedef struct
{
  uint32_t RxDesc[ETH_RX_DESC_CNT];     /*!< Rx DMA descriptors addresses. */
  
  uint32_t CurRxDesc;                   /*!< Current Rx descriptor, ready for next reception. */
  
  uint32_t FirstAppDesc;                /*!< First descriptor of last received packet. */
  
  uint32_t AppDescNbr;                  /*!< Number of descriptors of last received packet. */
 
  uint32_t AppContextDesc;              /*!< If 1 a context descriptor is present in last received packet.
                                             If 0 no context descriptor is present in last received packet. */
  
  uint32_t ItMode;                      /*!< If 1, DMA will generate the Rx complete interrupt.
                                             If 0, DMA will not generate the Rx complete interrupt. */ 
} ETH_RxDescListTypeDef;

/** 
  * @brief  DMA Transmit Descriptors Wrapper structure definition
  */
typedef struct
{
  uint32_t  TxDesc[ETH_TX_DESC_CNT];     /*!< Tx DMA descriptors addresses */
  
  uint32_t  CurTxDesc;                   /*!< Current Tx descriptor index for packet transmission */
  
} ETH_TxDescListTypeDef;

/** 
  * @brief  ETH Init Structure definition  
  */
typedef struct
{
   
  uint8_t                     *MACAddr;                  /*!< MAC Address of used Hardware: must be pointer on an array of 6 bytes */
  	
  TPD_TypeDef          *TxDesc;                   /*!< Provides the address of the first DMA Tx descriptor in the list */
  
  RRD_TypeDef          *RxDesc;                   /*!< Provides the address of the first DMA Rx descriptor in the list */
  
  uint32_t LoopbackMode;                          /*!< MAC internal loop function enable or diable */
  uint32_t Speed;                                 /*!< MAC speed selection */
  uint32_t PhyInterface;                          /*!< MAC-PHY interface selection */
} ETH_InitTypeDef;

/** 
  * @brief  MAC control register structure definition
  */
typedef struct {
    uint32_t TXEN;                             /*!< MAC Transmit Enable */
    uint32_t RXEN;                             /*!< MAC Receive Enable */
    uint32_t TXFC;                             /*!< Transmit Flow Control Enable */
    uint32_t RXFC;                             /*!< Receive Flow Control Enable */
    uint32_t MAC_LP_EN;                        /*!< MAC Intrenal Loop Back Enable */                       
    uint32_t FULL_DUPLEX;                      /*!< MAC Full Duplex Working Mode Enable */
    uint32_t CRCE;                             /*!< TX CRC Enable */
    uint32_t FLCHK;                            /*!< Length Check Enable */
    uint32_t PRLEN;                            /*!< Preamble Length set, it's 0x07 by standard */
    uint32_t VLAN_STRIP;                       /*!< Whether to remove VLAN Tag automatically for the RX packets */
    uint32_t PROM_MODE;                        /*!< Promiscuous mode Enable */
    uint32_t TX_IP_SUM_EN;                     /*!< Hardware to offload the IP checksum when TX_PARSER_EN is enabled */
    uint32_t TX_TCP_ICMP_SUM_EN;               /*!< Hardware to offload the TCP and ICMP checksum when TX_PARSER_EN is enabled */
    uint32_t TX_UDP_SUM_EN;                    /*!< Hardware to offload the UDP checksum when TX_PARSER_EN is enabled */
    uint32_t SPEED;                            /*!< MAC speed selection */
    uint32_t MII_MODE;                         /*!< MAC-PHY interface selection */
    uint32_t TX_PARSER_EN;                     /*!< Whether to do TX packet parser */
    uint32_t RX_CHKSUM_EN;                     /*!< RX checksum Enable */
    uint32_t MULTI_ALL;                        /*!< Allow all the multicast address packet to be upload to the system if no error */
    uint32_t RX_HASH_EN;                       /*!< The multi-cast destination address which hit hash table is legal */
    uint32_t BROAD_EN;                         /*!< Upload all broadcast frame without error to system */
    uint32_t DEBUG_MODE;                       /*!< Upload all received fram to system */
    uint32_t SYS_CLK_IS_125;                   /*!< Indicae whether sys_clk is 125M */
    uint32_t SYS_CLK_IS_25;                    /*!< Indicae whether sys_clk is 25M */
    uint32_t RMII_MODE;                        /*!< Select the RMII working mode is master or slave mode */
    uint32_t MAGIC_FRAME_EN;                   /*!< Magic frame detect function enable */

    uint32_t TX_IPG;                           /*!< Minimum back to back Tx packet gap configuration */ 
    uint32_t RX_IPG;                           /*!< Minimum back to back Rx frames gap configuration */ 

    uint32_t RETRY_NUM;                        /*!< Maximum retry number configuration when collision happens */ 
    uint32_t BACKOFF_EN;                       /*!< Back-off Enable, will have a back off wait on collision */

    uint32_t MTU;                              /*!< Maximum frame size configuration */
} ETH_MACConfigTypeDef;

/** 
  * @brief  MAC DMA configure structure definition
  */
typedef struct {
    uint32_t NUM_TPD_BURST_PREF;               /*!< Number of TPD element to prefetch in a DMA request, Maximum configure value is 5 */
    uint32_t NUM_RFD_BURST_PREF;               /*!< Number of RFD element to prefetch in a DMA request, Maximum configure value is 8 */
    uint32_t CUT_THRU_EN;                      /*!< allow allow to update the packet before the EOP when it exceed 1536 byte or it exceed the rx_buffer_size */
    uint32_t DMAW_BURST;                       /*!< Maximum burst length for dmaw */
    uint32_t DMAR_BURST;                       /*!< Maximum burst length for dmar */
    uint32_t WATCHDOG_TIMER;                   /*!< DMA watchdog timer */
} ETH_DMAConfigTypeDef;

/** 
  * @brief  CMB configure structure definition
  */
typedef struct {
    uint32_t CMB_THRESHOLD;        /*!< Sets threshold, when the used TPD exceed the threshold, trigger CMB request */
    uint32_t CMB_TIMER;            /*!< Sets count-down timer to trigger CMB request */
    uint32_t CMB_EN;               /*!< CMB enable */
    uint32_t addr_lo;              /*!< The base address of the CMB */
    uint32_t addr_hi;              /*!< The base address of the CMB */
} CMB_Typdef;

/** 
  * @brief  LPI configure structure definition
  */
typedef struct {
    uint32_t LPI_ENTER_CNT;          /*!< the idle times to wait before enter into LPI mode, one step means 2us */
    uint32_t LPI_WT;                 /*!< wait times before eixt from LPI mode, one step means 2us */
    uint32_t LPI_EN;                 /*!< Enable the 802.3AZ(LPI) function */
} XEC_LPIInitTypeDef;

/** 
  * @brief  TPD information configure structure definition
  */
typedef struct {
    uint32_t BUF_LEN;                /*!< Number of bytes need to be fetched from the BUFFER_ADDR */
    uint32_t VLAN_TAG;               /*!< VLAN Tag to be inserted if the INS_VLAN_TAG is set */
    uint32_t L4_HEAD_OFFSET;         /*!< TCP HEader or UDP Header Offset to the 1st byte of the packet */
    uint32_t IP_CHKSUM_OFFLOAD;      /*!< set 1 to let XEC offloaf IPv4 Checksum */
    uint32_t TCP_CHKSUM_OFFLOAD;     /*!< set 1 to let XEC offloaf TCP Checksum */
    uint32_t UDP_CHKSUM_OFFLOAD;     /*!< set 1 to let XEC offloaf UDP Checksum */
    uint32_t SVTAG;                  /*!< set 1 means this packet has already contain a SVLAN tag */
    uint32_t CVTAG;                  /*!< set 1 means this packet has already contain a CVLAN tag */
    uint32_t INST_VALN_TAG;          /*!< set 1 to let hardware insert CVLAN on the Tx packet */
    uint32_t IPV4;                   /*!< set 1 means this is a IPV4 packet */
    uint32_t ETH_II;                 /*!< set 1 means this is a Ethernet_II packet */
    uint32_t PKT_ID;                 /*!< when TX_TIMESTAMP is 1, this 3 bits means the current 1588 event8 packet's packet id */
    uint32_t TX_TIMESTAMP;           /*!< set 1 to let XEC to record the timestamp for the transmit 1588 event packet */
    uint32_t LAST;                   /*!< set 1 means this is the last segment of a TX packet */

} XEC_TPDConfigTypeDef;

/**
  * @brief  XEC handle Structure definition
  */
typedef struct {
    XEC_GEN2_TypeDef       *reg;     /*!< Register base address       */
    ETH_InitTypeDef        Init;     /*!< Ethernet Init Configuration */
    TPD_TypeDef     *TPDescList;         /*!< Tx descriptor to Get        */
    RFD_TypeDef     *RFDescList;         /*!< Rx descriptor to Set        */
    RRD_TypeDef     *RRDescList ;        /*!< RR descriptor to Set        */
    CMB_Typdef      *cmb;            /*!< CMB Configuration */         
    uint8_t *tx_buff;                /*!< The start address of Tx buffer */
    uint32_t TxBuffCnt;              /*!< The depth of Tx descriptor */
    uint8_t *rx_buff;                /*!< The start address of Rx buffer */
    uint32_t RxBuffCnt;              /*!< The depth of Rx descriptor */
    uint32_t TxDesc_Index;           /*!< Current index of Tx descriptor */
    uint32_t RxDesc_Index;           /*!< Current index of Rx descriptor */
} XEC_HandleTypeDef;

/**
  * @brief  MDIO configure structure definition
  */
typedef struct {
    uint32_t              MdioClkSel;          /*!< Sets the MDIO frequency divided by sysclk, not exceed 2.5M */
    uint32_t              MdioMode;            /*!< Sets the MDIO mode */
    uint32_t              DevAddr;             /*!< Sets the MDIO device address */
    uint32_t              PortAddr;            /*!< Sets the MDIO port address */
    uint32_t              PhyAddr;             /*!< Sets the MDIO PHY address */
} XEC_MdioPhyInitTypeDef;

#define TPD_BUFFER_LEN_VAL(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))    /*!< TPD ring: BUFFER_LEN Bits Value */
#define TPD_VLAN_TAG_VAL(regval)             (BITS(16,31) & ((uint32_t)(regval) << 16))  /*!< TPD ring: VLAN_TAG Bits Value */
#define TPD_L4_HEAD_OFFSET_VAL(regval)       (BITS(0,7) & ((uint32_t)(regval) << 0))     /*!< TPD ring: L4_HEAD_OFFSET Bits Value */
#define TPD_IP_CHKSUM_OFFLOAD_VAL(regval)    (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TPD ring: IP_CHKSUM_OFFLOAD Bit Value */
#define TPD_TCP_CHKSUM_OFFLOAD_VAL(regval)   (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TPD ring: TCP_CHKSUM_OFFLOAD Bit Value */
#define TPD_UDP_CHKSUM_OFFLOAD_VAL(regval)   (BIT(10) & ((uint32_t)(regval) << 10))      /*!< TPD ring: UDP_CHKSUM_OFFLOAD Bit Value */
#define TPD_SVTAG_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))      /*!< TPD ring: SVTAG Bit Value */
#define TPD_CVTAG_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))      /*!< TPD ring: CVTAG Bit Value */
#define TPD_INST_VALN_TAG_VAL(regval)        (BIT(13) & ((uint32_t)(regval) << 13))      /*!< TPD ring: INST_VALN_TAG Bit Value */
#define TPD_IPV4_VAL(regval)                 (BIT(14) & ((uint32_t)(regval) << 14))      /*!< TPD ring: IPV4 Bit Value */
#define TPD_ETH_II_VAL(regval)               (BIT(15) & ((uint32_t)(regval) << 15))      /*!< TPD ring: ETH_II Bit Value */
#define TPD_PKT_ID_VAL(regval)               (BITS(16,18) & ((uint32_t)(regval) << 16))  /*!< TPD ring: PKT_ID Bits Value */
#define TPD_TX_TIMESTAMP_VAL(regval)         (BIT(30) & ((uint32_t)(regval) << 30))      /*!< TPD ring: TX_TIMESTAMP Bit Value */
#define TPD_LAST_VAL(regval)                 (BIT(31) & ((uint32_t)(regval) << 31))      /*!< TPD ring: LAST Bit Value */

#define RRD_CVLAN_DET                        BIT(20)                                     /*!< RRD ring: CVLAN_DET Bit Offset */
#define RRD_SVLAN_DET                        BIT(30)                                     /*!< RRD ring: SVLAN_DET Bit Offset */
#define RRD_MAC_LAYER_ERR_VAL(regval)        (BITS(24,25) & ((uint32_t)(regval) << 24))  /*!< RRD ring: MAC_LAYER_ERR_FLAG Bits Value */
#define RRD_CRC_ERROR                        RRD_MAC_LAYER_ERR_VAL(3)                    /*!< CRC error */
#define RRD_NIBBLE_ERROR                     RRD_MAC_LAYER_ERR_VAL(2)                    /*!< Nibble error */
#define RRD_RX_ER_ERROR                      RRD_MAC_LAYER_ERR_VAL(1)                    /*!< RX_ER error */
#define RRD_PKT_SIZE_OFS                     16UL                                        /*!< RRD ring: PKT_SIZE Bits Offset */
#define RRD_PKT_SIZE                         BITS(16,29)                                 /*!< RRD ring: PKT_SIZE Bits Mask */

#define XEC_MTU         1536               /*!< Basical 802.3 1536 Frame */
#define XEC_RX_BUF_SIZE XEC_MTU            /*!< Rx buffer maximum size */
#define XEC_TX_BUF_SIZE XEC_MTU            /*!< Tx buffer maximum size */

#define VLAN_TAG_OFS                      16UL                       /*!< TPD ring: VLAN_TAG Bits Offset */                                      
#define VLAN_TAG_MASK                        BITS(16,31)             /*!< TPD ring: VLAN_TAG Bits Mask */  
#define L4_HEAD_OFFSET_OFS                   0x0UL                   /*!< TPD ring: L4_HEAD_OFFSET Bit Offset */
#define L4_HEAD_OFFSET_MASK                  BITS(0,7)               /*!< TPD ring: L4_HEAD_OFFSET Bit Mask */
#define IP_CHKSUM_OFFLOAD_OFS                   0x8UL                /*!< TPD ring: IP_CHKSUM_OFFLOAD Bit Offset */
#define IP_CHKSUM_OFFLOAD_MASK                  BIT(8)               /*!< TPD ring: IP_CHKSUM_OFFLOAD Bit Mask */
#define TCP_CHKSUM_OFFLOAD_OFS                9UL                    /*!< TPD ring: TCP_CHKSUM_OFFLOAD Bit Offset */
#define TCP_CHKSUM_OFFLOAD_MASK               BIT(9)                 /*!< TPD ring: TCP_CHKSUM_OFFLOAD Bit Mask */
#define UDP_CHKSUM_OFFLOAD_OFS                  10UL                 /*!< TPD ring: UDP_CHKSUM_OFFLOAD Bit Offset */
#define UDP_CHKSUM_OFFLOAD_MASK                 BIT(10)              /*!< TPD ring: UDP_CHKSUM_OFFLOAD Bit Mask */
#define SVTAG_OFS                             11UL                   /*!< TPD ring: SVTAG Bit Offset */
#define SVTAG_MASK                            BIT(11)                /*!< TPD ring: SVTAG Bit Mask */
#define CVTAG_OFS             12UL                                   /*!< TPD ring: CVTAG Bit Offset */
#define CVTAG_MASK            BIT(12)                                /*!< TPD ring: CVTAG Bit Mask */
#define INST_VLAN_TAG         BIT(13)                                /*!< Let hardware to insert CVLAN on the Tx packet */
#define MDIO_RW_TIMEOUT_VAL                         0xFFFF           /*!< MDIO read & write timeout cycles */ 

#define MAC_RX_OK_PACKAGE_NUM                          0x00          /*!< The number of good packet received and forwarded to the host memory */    
#define MAC_RX_BROADCAST_PACKAGE_NUM                   0x01          /*!< The number of good broadcast packet received and forwarded to the host memory */ 
#define MAC_RX_MULTICAST_PACKAGE_NUM                   0x02          /*!< The number of good multicast packet(exclude pause frame) received and forwarded to the host memory */ 
#define MAC_RX_PAUSE_PACKAGE_NUM                       0x03          /*!< The number of pause packet received */ 
#define MAC_RX_LLDP_PACKAGE_NUM                        0x04          /*!< The number of LLDP packet received */ 
#define MAC_RX_BAD_FCS_PACKAGE_NUM                     0x05          /*!< The number of packets with bad FCS */
#define MAC_RX_LEN_ERROR_PACKAGE_NUM                   0x06          /*!< The number of packets with mismatch of length field and actual size */
#define MAC_RX_PACKAGE_BYTES_CNT                       0x07          /*!< The number of bytes of good packet received */
#define MAC_RX_LESS_64BYTES_PACKAGE_NUM                0x08          /*!< The number of packets received that are less than 64 byte and with good FCS */
#define MAC_RX_LESS_64BYTES_BAD_FCS_PACKAGE_NUM        0x09          /*!< The number of packets received that are less than 64 byte and with bad FCS */
#define MAC_RX_64BYTES_PACKAGE_NUM                     0x0a          /*!< The number of good and bad packets received that are 64 byte long */
#define MAC_RX_65TO127BYTES_PACKAGE_NUM                0x0b          /*!< The number of good and bad packets received that are between 65 and 127-byte long */
#define MAC_RX_128TO255BYTES_PACKAGE_NUM               0x0c          /*!< The number of good and bad packets received that are between 128 and 255-byte long */
#define MAC_RX_256TO511BYTES_PACKAGE_NUM               0x0d          /*!< The number of good and bad packets received that are between 256 and 511-byte long */
#define MAC_RX_512TO1023BYTES_PACKAGE_NUM              0x0e          /*!< The number of good and bad packets received that are between 512 and 1023-byte long */
#define MAC_RX_1024TO1518BYTES_PACKAGE_NUM             0x0f          /*!< The number of good and bad packets received that are between 1024 and 1518-byte long */
#define MAC_RX_1519TOMAXBYTES_PACKAGE_NUM              0x10          /*!< The number of good and bad packets received that are between 1519 and MTU */
#define MAC_RX_OVERSIZE_PACKAGE_NUM                    0x11          /*!< The number of good and bad packets received that are more than MTU size */
#define MAC_RX_FIFO_OVERFLOW_PACKAGE_NUM               0x12          /*!< The number of frame dropped due to occurrence of RX FIFO overflow */
#define MAC_RX_NIBBLE_ERR_PACKAGE_NUM                  0x13          /*!< The number of nibble error packets */
#define MAC_RX_BROADCAST_PACKAGE_BYTES_CNT             0x14          /*!< The byte count of broadcast packet received and forwarded to the host memory */
#define MAC_RX_MULTICAST_PACKAGE_BYTES_CNT             0x15          /*!< The byte count of multicast packet (exclude pause frame) received and forwarded to the host memory */
#define MAC_RX_ADDR_ERR_PACKAGE_NUM                    0x16          /*!< The number of packets with error destination address */
#define MAC_TX_OK_PACKAGE_NUM                          0x17          /*!< The number of good packet transmitted by software driver */
#define MAC_TX_BROADCAST_PACKAGE_NUM                   0x18          /*!< The number of good broadcast packet transmitted */
#define MAC_TX_MULTICAST_PACKAGE_NUM                   0x19          /*!< The number of good multicast packet transmitted (exclude pause frame) */
#define MAC_TX_PAUSE_PACKAGE_NUM                       0x1a          /*!< The number of pause packet transmitted */
#define MAC_TX_DEFERRED_PACKAGE_NUM                    0x1b          /*!< The number of packets transmitted that is deferred */
#define MAC_TX_PACKAGE_BYTES_CNT                       0x1c          /*!< The number of bytes of data transmitted */
#define MAC_TX_64BYTES_PACKAGE_NUM                     0x1d          /*!< The number of good and bad packets transmitted that are 64 byte long */
#define MAC_TX_65TO127BYTES_PACKAGE_NUM                0x1e          /*!< The number of good and bad packets transmitted that are between 65 and 127-byte long */
#define MAC_TX_128TO255BYTES_PACKAGE_NUM               0x1f          /*!< The number of good and bad packets transmitted that are between 128 and 255-byte long */
#define MAC_TX_256TO511BYTES_PACKAGE_NUM               0x20          /*!< The number of good and bad packets transmitted that are between 256 and 511-byte long */
#define MAC_TX_512TO1023BYTES_PACKAGE_NUM              0x21          /*!< The number of good and bad packets transmitted that are between 512 and 1023-byte long */
#define MAC_TX_1024TO1518BYTES_PACKAGE_NUM             0x22          /*!< The number of good and bad packets transmitted that are between 1024 and 1518-byte long */
#define MAC_TX_1519TOMAXBYTES_PACKAGE_NUM              0x23          /*!< The number of good and bad packets transmitted that are between 1519 and MTU */
#define MAC_TX_SINGLE_COLLISION_PACKAGE_NUM            0x24          /*!< The number of packets subsequently transmitted successfully with a single collision */
#define MAC_TX_MULTI_COLLISION_PACKAGE_NUM             0x25          /*!< The number of packets subsequently transmitted successfully with multiple collisions */
#define MAC_TX_LATE_COLLISION_PACKAGE_NUM              0x26          /*!< The number of packets transmitted with late collisions */
#define MAC_TX_ABORT_PACKAGE_NUM                       0x27          /*!< The number of transmit packets aborted due to excessive collisions */
#define MAC_TX_FIFO_UNDERRUN_PACKAGE_NUM               0x28          /*!< The number of transmit packets aborted due to transmit FIFO underrun */
#define MAC_TX_LEN_ERROR_PACKAGE_NUM                   0x29          /*!< The number of transmit packets with length field does not match the actual frame size */
#define MAC_TX_OVERSIZE_PACKAGE_NUM                    0x2a          /*!< The number of transmit packets which size larger than MTU */
#define MAC_TX_BROADCAST_PACKAGE_BYTES_CNT             0x2b          /*!< The byte count of broadcast packet transmitted */
#define MAC_TX_MULTICAST_PACKAGE_BYTES_CNT             0x2c          /*!< The byte count of multicast packet (exclude pause frame) transmitted */

#define MAX_SOURCE_ADDRESS_FILTER_MAX_NUM              (0)    /*!< Maximum filter of source address */
#define MAX_DES_ADDRESS_FILTER_MAX_NUM                 (0)    /*!< Maximum filter of destination address */
#define MAC_SOURCE_ADDRESS_FILTER_WHITE_SEL            0                               /*!< source address filter is white list */
#define MAC_SOURCE_ADDRESS_FILTER_BLACK_SEL            1                               /*!< source address filter is black list */

#define MAC_CTRL_REG_OFFSET                                           0x0 /*!< MAC basic and fundamental control  */
#define MAC_IPG_REG_OFFSET                                            0x4 /*!< IPG control */
#define MAC_HALF_CTRL_REG_OFFSET                                      0x8 /*!< Half-duplex control */
#define MAC_MTU_REG_OFFSET                                            0xc /*!< MTU control */
#define MAC_STAD_LO_REG_OFFSET                                        0x10 /*!< STAD  */
#define MAC_STAD_HI_REG_OFFSET                                        0x14 /*!< STAD  */
#define MAC_LPI_REG_OFFSET                                            0x18 /*!< 802.3 az control and status */
#define MAC_RX_HASH_TABLE1_REG_OFFSET                                 0x1c /*!< Rx hash table */
#define MAC_RX_HASH_TABLE2_REG_OFFSET                                 0x20 /*!< Rx hash table */
#define MAC_SRAM_CTRL_REG_1_OFFSET                                    0x24 /*!< SRAM RFD location */
#define MAC_SRAM_CTRL_REG_2_OFFSET                                    0x28 /*!< SRAM Tx ctrl word location */
#define MAC_SRAM_CTRL_REG_3_OFFSET                                    0x2c /*!< The head and tail address of RX FIFO */
#define MAC_SRAM_CTRL_REG_4_OFFSET                                    0x30 /*!< SRAM TXD location */
#define MAC_SRAM_CTRL_REG_5_OFFSET                                    0x34 /*!< SRAM RX and TX FIFO depth */
#define MAC_SRAM_CTRL_REG_6_OFFSET                                    0x38 /*!< Load PTR */
#define MAC_DESCRIPTOR_CTRL_REG_1_OFFSET                              0x3c /*!< RFD RRD base address high */
#define MAC_DESCRIPTOR_CTRL_REG_2_OFFSET                              0x40 /*!< RFD base address low */
#define MAC_DESCRIPTOR_CTRL_REG_3_OFFSET                              0x44 /*!< RRD base address low */
#define MAC_DESCRIPTOR_CTRL_REG_4_OFFSET                              0x48 /*!< RFD description  */
#define MAC_DESCRIPTOR_CTRL_REG_5_OFFSET                              0x4c /*!< RRD and TPD ring size */
#define MAC_DESCRIPTOR_CTRL_REG_6_OFFSET                              0x50 /*!< TPD base address high */
#define MAC_DESCRIPTOR_CTRL_REG_7_OFFSET                              0x54 /*!< TPD base address low */
#define MAC_CMB_BASE_ADDR_HI_OFFSET                                   0x58 /*!< CMB base address high */
#define MAC_CMB_BASE_ADDR_LO_OFFSET                                   0x5c /*!< CMB base address low */
#define MAC_DMA_BURST_CTRL_1_OFFSET                                   0x60 /*!< TPD burst control */
#define MAC_DMA_BURST_CTRL_2_OFFSET                                   0x64 /*!< RFD burst and cut-thru control */
#define MAC_FC_WATERMARK_REG_OFFSET                                   0x68 /*!< flow control watermark control */
#define MAC_CMB_CTR_REG_OFFSET                                        0x6c /*!< CMB control */
#define MAC_MAILBOX_REG_1_OFFSET                                      0x70 /*!< RFD index */
#define MAC_MAILBOX_REG_2_OFFSET                                      0x74 /*!< TPD index */
#define MAC_INT_STA_REG_OFFSET                                        0x78 /*!< Interrupt status  */
#define MAC_INT_MSK_REG_OFFSET                                        0x7c /*!< Interrupt mask  */
#define MAC_INTR_TIMER2_REG_OFFSET                                    0x80 /*!< moderator timer */
#define MAC_RX_OK_OFFSET                                              0x84 /*!< good packet received */
#define MAC_RX_BCAST_OFFSET                                           0x88 /*!< good broadcast packet received */
#define MAC_RX_MCAST_OFFSET                                           0x8c /*!< good multicast packet received */
#define MAC_RX_PAUSE_OFFSET                                           0x90 /*!< The number of Pause packet received. */
#define MAC_RX_LLDP_OFFSET                                            0x94 /*!< The number of LLDP packet received. */
#define MAC_RX_FCS_ERR_OFFSET                                         0x98 /*!< The number of packets with bad FCS. */
#define MAC_RX_LEN_ERR_OFFSET                                         0x9c /*!< The number of packets with mismatch of length field (46~1500) and actual size. */
#define MAC_RX_BYTE_CNT_OFFSET                                        0xa0 /*!< The number of bytes of good packet received.  */
#define MAC_RX_RUNT_OFFSET                                            0xa4 /*!< The number of packets received that are less than 64 byte and with good FCS. */
#define MAC_RX_FRAGMENT_OFFSET                                        0xa8 /*!< The number of packets received that are less than 64 byte and with bad FCS. */
#define MAC_RX_SIZE_64_OFFSET                                         0xac /*!< The number of good and bad packets received that are 64 byte long. */
#define MAC_RX_SIZE_65TO127_OFFSET                                    0xb0 /*!< The number of good and bad packets received that are between 65 and 127-byte long. */
#define MAC_RX_SIZE_128TO255_OFFSET                                   0xb4 /*!< The number of good and bad packets received that are between 128 and 255-byte long. */
#define MAC_RX_SIZE_256TO511_OFFSET                                   0xb8 /*!< The number of good and bad packets received that are between 256 and 511-byte long. */
#define MAC_RX_SIZE_512TO1023_OFFSET                                  0xbc /*!< The number of good and bad packets received that are between 512 and 1023-byte long. */
#define MAC_RX_SIZE_1024TO1518_OFFSET                                 0xc0 /*!< The number of good and bad packets received that are between 1024 and 1518-byte long. */
#define MAC_RX_SIZE_1519TOMAX_OFFSET                                  0xc4 /*!< The number of good and bad packets received that are between 1519-byte and MTU. */
#define MAC_RX_OVERSIZE_OFFSET                                        0xc8 /*!< The number of good and bad packets received that are more than MTU size. */
#define MAC_RX_OVERFLOW_OFFSET                                        0xcc /*!< The number of frame dropped due to occurrence of RX FIFO overflow. */
#define MAC_RX_NIBBLE_ERR_OFFSET                                      0xd0 /*!< nibble error packets. */
#define MAC_RX_BCAST_BYTE_CNT_OFFSET                                  0xd4 /*!< The byte count of broadcast packet received. The packet should no MAC layer error. */
#define MAC_RX_MCAST_BYTE_CNT_OFFSET                                  0xd8 /*!< The byte count of multicast packet received. The packet should no MAC layer error. */
#define MAC_RX_ADDR_ERR_OFFSET                                        0xdc /*!< The number of packets with error destination address or source address. */
#define MAC_TX_OK_OFFSET                                              0xe0 /*!< The number of good packet transmitted. */
#define MAC_TX_BCAST_OFFSET                                           0xe4 /*!< The number of good broadcast packet transmitted. */
#define MAC_TX_MCAST_OFFSET                                           0xe8 /*!< The number of good multicast packet transmitted (exclude pause frame).  */
#define MAC_TX_PAUSE_OFFSET                                           0xec /*!< The number of Pause packet transmitted. */
#define MAC_TX_DEFFER_OFFSET                                          0xf0 /*!< The number of packets transmitted that is deferred. */
#define MAC_TX_BYTE_CNT_OFFSET                                        0xf4 /*!< The number of bytes of data transmitted.  */
#define MAC_TX_SIZE_64B_OFFSET                                        0xf8 /*!< The number of good and bad packets transmitted that are 64 byte long. */
#define MAC_TX_SIZE_65TO127_OFFSET                                    0xfc /*!< The number of good and bad packets transmitted that are between 65 and 127-byte long. */
#define MAC_TX_SIZE_128TO255_OFFSET                                   0x100 /*!< The number of good and bad packets transmitted that are between 128 and 255-byte long. */
#define MAC_TX_SIZE_256TO511_OFFSET                                   0x104 /*!< The number of good and bad packets transmitted that are between 256 and 511-byte long. */
#define MAC_TX_SIZE_512TO1023_OFFSET                                  0x108 /*!< The number of good and bad packets transmitted that are between 512 and 1023-byte long. */
#define MAC_TX_SIZE_1024TO1518_OFFSET                                 0x10c /*!< The number of good and bad packets transmitted that are between 1024 and 1518-byte long. */
#define MAC_TX_SIZE_1519TOMAX_OFFSET                                  0x110 /*!< The number of good and bad packets transmitted that are between 1519-byte and MTU. */
#define MAC_TX_SINGLE_COL_OFFSET                                      0x114 /*!< The number of packets subsequently transmitted successfully with a single collision. */
#define MAC_TX_MULT_COL_OFFSET                                        0x118 /*!< The number of packets subsequently transmitted successfully with multiple collisions. */
#define MAC_TX_LATE_COL_OFFSET                                        0x11c /*!< The number of packets transmitted with late collisions. */
#define MAC_TX_ABORT_COL_OFFSET                                       0x120 /*!< The number of transmit packets aborted due to excessive collisions. */
#define MAC_TX_UNDERRUN_OFFSET                                        0x124 /*!< The number of transmit packets aborted due to transmit FIFO underrun */
#define MAC_TX_LENGTH_ERR_OFFSET                                      0x128 /*!< The number of transmit packets with length field (46~1500) does NOT match the actual frame size. */
#define MAC_TX_TRUNC_OFFSET                                           0x12c /*!< The number of transmit packets which size larger than MTU. */
#define MAC_TX_BCAST_BYTE_CNT_OFFSET                                  0x130 /*!< The byte count of broadcast packet transmitted. */
#define MAC_TX_MCAST_BYTE_CNT_OFFSET                                  0x134 /*!< The byte count of multicast packet(exclude pause frame) transmitted. */
#define MAC_MDIO_CTRL_REG_1_OFFSET                                    0x138 /*!< MDIO control register. */
#define MAC_MDIO_CTRL_REG_2_OFFSET                                    0x13c /*!< MDIO clause 45 control register */
#define MAC_MDIO_STATUS_REG_OFFSET                                    0x140 /*!< MDIO read out data and  busy */
#define MAC_DMA_BURST_REG_OFFSET                                      0x144 /*!< Burst lenth for dmaw and dmar */
#define MAC_WATCHDOG_REG_OFFSET                                       0x148 /*!< DMA watchdog timer */
#define MAC_LOW_POWER_CTRL_OFFSET                                     0x14c /*!< Low power control */
#define MAC_XEC_STATUS_OFFSET                                         0x150 /*!< XEC status */
#define MAC_DELAY_SEL_OFFSET                                          0x154 /*!< Delay line select */
#define MAC_SVLAN_OFFSET                                              0x158 /*!< support SVLAN id */
#define MAC_DBG_TEST_REG_OFFSET                                       0x15c /*!< Debug control register */
#define MAC_DBG_REG_CTRL_OFFSET                                       0x160 /*!< to select the internal debug register */
#define MAC_DEBUG_OFFSET                                              0x164 /*!< MAC internal debug status  */
#define MAC_RXQ_DEBUG_OFFSET                                          0x168 /*!< RXQ internal debug status */
#define MAC_TXQ_DEBUG_OFFSET                                          0x16c /*!< TXQ internal debug status */
#define MAC_DMA_DEBUG_OFFSET                                          0x170 /*!< DMA internal debug status */
#define MAC_IP_VERSION_OFFSET                                         0x174 /*!< IP version of XEC */
#define MAC_SOFT_RESET_OFFSET                                         0x178 /*!< N/A */
#define MAC_PAD_CTRL_OFFSET                                           0x388 /*!< N/A */

 /* ===== MAC CTRL_REG Register definition ===== */
#define MAC_CTRL_REG_TXEN                         BIT(0)                                      /*!< Mac transmit enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_TXEN_OFS                     0U                                          /*!< MAC CTRL REG: TXEN Bit Offset */
#define MAC_CTRL_REG_TXEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC CTRL REG: TXEN Bit Value */  
#define MAC_CTRL_REG_TXEN_DISABLE                      0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_TXEN_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg txen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txen bit.
  * @retval 1 This is a valid txen bit.
  */
#define IS_MAC_CTRL_REG_TXEN(regval)                   (\
                                             ((regval) == MAC_CTRL_REG_TXEN_DISABLE             ) || \
                                             ((regval) == MAC_CTRL_REG_TXEN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_RXEN                         BIT(1)                                      /*!< MAC Receive Enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_RXEN_OFS                     1U                                          /*!< MAC CTRL REG: RXEN Bit Offset */
#define MAC_CTRL_REG_RXEN_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAC CTRL REG: RXEN Bit Value */  
#define MAC_CTRL_REG_RXEN_DISABLE                      0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_RXEN_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg rxen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxen bit.
  * @retval 1 This is a valid rxen bit.
  */
#define IS_MAC_CTRL_REG_RXEN(regval)                   (\
                                             ((regval) == MAC_CTRL_REG_RXEN_DISABLE             ) || \
                                             ((regval) == MAC_CTRL_REG_RXEN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_TXFC                         BIT(2)                                      /*!< Transmit Flow Control Enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_TXFC_OFS                     2U                                          /*!< MAC CTRL REG: TXFC Bit Offset */
#define MAC_CTRL_REG_TXFC_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< MAC CTRL REG: TXFC Bit Value */  
#define MAC_CTRL_REG_TXFC_DISABLE                      0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_TXFC_ENABLE                       BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg txfc bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txfc bit.
  * @retval 1 This is a valid txfc bit.
  */
#define IS_MAC_CTRL_REG_TXFC(regval)                   (\
                                             ((regval) == MAC_CTRL_REG_TXFC_DISABLE             ) || \
                                             ((regval) == MAC_CTRL_REG_TXFC_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_RXFC                         BIT(3)                                      /*!< Receive Flow Control Enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_RXFC_OFS                     3U                                          /*!< MAC CTRL REG: RXFC Bit Offset */
#define MAC_CTRL_REG_RXFC_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< MAC CTRL REG: RXFC Bit Value */  
#define MAC_CTRL_REG_RXFC_DISABLE                      0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_RXFC_ENABLE                       BIT(3)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg rxfc bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxfc bit.
  * @retval 1 This is a valid rxfc bit.
  */
#define IS_MAC_CTRL_REG_RXFC(regval)                   (\
                                             ((regval) == MAC_CTRL_REG_RXFC_DISABLE             ) || \
                                             ((regval) == MAC_CTRL_REG_RXFC_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_LP_EN                        BIT(4)                                      /*!< MAC internal Loop back - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_LP_EN_OFS                    4U                                          /*!< MAC CTRL REG: LP_EN Bit Offset */
#define MAC_CTRL_REG_LP_EN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< MAC CTRL REG: LP_EN Bit Value */  
#define MAC_CTRL_REG_LP_EN_DISABLE                     0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_LP_EN_ENABLE                      BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg lp_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid lp_en bit.
  * @retval 1 This is a valid lp_en bit.
  */
#define IS_MAC_CTRL_REG_LP_EN(regval)                  (\
                                            ((regval) == MAC_CTRL_REG_LP_EN_DISABLE             ) || \
                                            ((regval) == MAC_CTRL_REG_LP_EN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_FULL_DUPLEX                  BIT(5)                                      /*!< MAC FULL_HALF Working Mode - 1'b0: Half-duplex: Half-duplex mode - 1'b1: Full-duplex: Full-duplex mode */
#define MAC_CTRL_REG_FULL_DUPLEX_OFS              5U                                          /*!< MAC CTRL REG: FULL_DUPLEX Bit Offset */
#define MAC_CTRL_REG_FULL_DUPLEX_VAL(regval)          (BIT(5) & ((uint32_t)(regval) << 5))        /*!< MAC CTRL REG: FULL_DUPLEX Bit Value */  
#define MAC_CTRL_REG_FULL_DUPLEX_HALF_DUPLEX             0x0UL                                            /*!< HALF_DUPLEX */
#define MAC_CTRL_REG_FULL_DUPLEX_FULL_DUPLEX             BIT(5)                                                   /*!< FULL_DUPLEX */

/**
  * @brief Check the MAC ctrl_reg full_duplex bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid full_duplex bit.
  * @retval 1 This is a valid full_duplex bit.
  */
#define IS_MAC_CTRL_REG_FULL_DUPLEX(regval)            (\
                                      ((regval) == MAC_CTRL_REG_FULL_DUPLEX_HALF_DUPLEX         ) || \
                                      ((regval) == MAC_CTRL_REG_FULL_DUPLEX_FULL_DUPLEX         )  \
                                                 )

#define MAC_CTRL_REG_CRCE                         BIT(6)                                      /*!< TX CRC Enable - 1'b0: Disable: MAC will not attach CRC for the Tx packet. - 1'b1: Enable: Instruct MAC to attach CRC for the Tx packet.   Note: the MAC will always enable the pad function if the packet less than 64 byte. */
#define MAC_CTRL_REG_CRCE_OFS                     6U                                          /*!< MAC CTRL REG: CRCE Bit Offset */
#define MAC_CTRL_REG_CRCE_VAL(regval)                 (BIT(6) & ((uint32_t)(regval) << 6))        /*!< MAC CTRL REG: CRCE Bit Value */  
#define MAC_CTRL_REG_CRCE_DISABLE                      0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_CRCE_ENABLE                       BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg crce bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid crce bit.
  * @retval 1 This is a valid crce bit.
  */
#define IS_MAC_CTRL_REG_CRCE(regval)                   (\
                                             ((regval) == MAC_CTRL_REG_CRCE_DISABLE             ) || \
                                             ((regval) == MAC_CTRL_REG_CRCE_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_FLCHK                        BIT(7)                                      /*!< Length check enable  - 1'b0: Disable: MAC will not check if the length field matches the real packet length for the Rx packet. - 1'b1: Enable: MAC will check if the length field matches the real packet length for the Rx packet. */
#define MAC_CTRL_REG_FLCHK_OFS                    7U                                          /*!< MAC CTRL REG: FLCHK Bit Offset */
#define MAC_CTRL_REG_FLCHK_VAL(regval)                (BIT(7) & ((uint32_t)(regval) << 7))        /*!< MAC CTRL REG: FLCHK Bit Value */  
#define MAC_CTRL_REG_FLCHK_DISABLE                     0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_FLCHK_ENABLE                      BIT(7)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg flchk bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid flchk bit.
  * @retval 1 This is a valid flchk bit.
  */
#define IS_MAC_CTRL_REG_FLCHK(regval)                  (\
                                            ((regval) == MAC_CTRL_REG_FLCHK_DISABLE             ) || \
                                            ((regval) == MAC_CTRL_REG_FLCHK_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_PRLEN_MASK                   BITS(8,11)                                   /*!< MAC CTRL REG: PRLEN Bit Mask */  
#define MAC_CTRL_REG_PRLEN_OFS                    8U                                          /*!< MAC CTRL REG: PRLEN Bit Offset */
#define MAC_CTRL_REG_PRLEN(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< MAC CTRL REG: PRLEN Bit Value */  
#define MAC_CTRL_REG_VLAN_STRIP                   BIT(13)                                      /*!< Whether to remove VLAN Tag automatically for the Rx packets - 1'b0: False: False - 1'b1: True: True */
#define MAC_CTRL_REG_VLAN_STRIP_OFS               13U                                          /*!< MAC CTRL REG: VLAN_STRIP Bit Offset */
#define MAC_CTRL_REG_VLAN_STRIP_VAL(regval)           (BIT(13) & ((uint32_t)(regval) << 13))        /*!< MAC CTRL REG: VLAN_STRIP Bit Value */  
#define MAC_CTRL_REG_VLAN_STRIP_FALSE                  0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_VLAN_STRIP_TRUE                   BIT(13)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg vlan_strip bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid vlan_strip bit.
  * @retval 1 This is a valid vlan_strip bit.
  */
#define IS_MAC_CTRL_REG_VLAN_STRIP(regval)             (\
                                       ((regval) == MAC_CTRL_REG_VLAN_STRIP_FALSE               ) || \
                                       ((regval) == MAC_CTRL_REG_VLAN_STRIP_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_PROM_MODE                    BIT(14)                                      /*!< Promiscuous mode enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_PROM_MODE_OFS                14U                                          /*!< MAC CTRL REG: PROM_MODE Bit Offset */
#define MAC_CTRL_REG_PROM_MODE_VAL(regval)            (BIT(14) & ((uint32_t)(regval) << 14))        /*!< MAC CTRL REG: PROM_MODE Bit Value */  
#define MAC_CTRL_REG_PROM_MODE_DISABLE                 0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_PROM_MODE_ENABLE                  BIT(14)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg prom_mode bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid prom_mode bit.
  * @retval 1 This is a valid prom_mode bit.
  */
#define IS_MAC_CTRL_REG_PROM_MODE(regval)              (\
                                        ((regval) == MAC_CTRL_REG_PROM_MODE_DISABLE             ) || \
                                        ((regval) == MAC_CTRL_REG_PROM_MODE_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_TX_IP_SUM_EN                 BIT(15)                                      /*!< Hardware to offload the IP checksum when TX_PARSER_EN is enabled - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_TX_IP_SUM_EN_OFS             15U                                          /*!< MAC CTRL REG: TX_IP_SUM_EN Bit Offset */
#define MAC_CTRL_REG_TX_IP_SUM_EN_VAL(regval)         (BIT(15) & ((uint32_t)(regval) << 15))        /*!< MAC CTRL REG: TX_IP_SUM_EN Bit Value */  
#define MAC_CTRL_REG_TX_IP_SUM_EN_DISABLE              0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_TX_IP_SUM_EN_ENABLE               BIT(15)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg tx_ip_sum_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_ip_sum_en bit.
  * @retval 1 This is a valid tx_ip_sum_en bit.
  */
#define IS_MAC_CTRL_REG_TX_IP_SUM_EN(regval)           (\
                                     ((regval) == MAC_CTRL_REG_TX_IP_SUM_EN_DISABLE             ) || \
                                     ((regval) == MAC_CTRL_REG_TX_IP_SUM_EN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN           BIT(16)                                      /*!< Hardware to offload the TCP and ICMP checksum when TX_PARSER_EN is enabled  - 1'b0: Disable: Disable  - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_OFS       16U                                          /*!< MAC CTRL REG: TX_TCP_ICMP_SUM_EN Bit Offset */
#define MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_VAL(regval)   (BIT(16) & ((uint32_t)(regval) << 16))        /*!< MAC CTRL REG: TX_TCP_ICMP_SUM_EN Bit Value */  
#define MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_DISABLE             0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_ENABLE             BIT(16)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg tx_tcp_icmp_sum_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_tcp_icmp_sum_en bit.
  * @retval 1 This is a valid tx_tcp_icmp_sum_en bit.
  */
#define IS_MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN(regval)     (\
                               ((regval) == MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_DISABLE             ) || \
                               ((regval) == MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_TX_UDP_SUM_EN                BIT(17)                                      /*!< Hardware to offload the UDP checksum when TX_PARSER_EN is enabled  - 1'b0: Disable: Disable  - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_TX_UDP_SUM_EN_OFS            17U                                          /*!< MAC CTRL REG: TX_UDP_SUM_EN Bit Offset */
#define MAC_CTRL_REG_TX_UDP_SUM_EN_VAL(regval)        (BIT(17) & ((uint32_t)(regval) << 17))        /*!< MAC CTRL REG: TX_UDP_SUM_EN Bit Value */  
#define MAC_CTRL_REG_TX_UDP_SUM_EN_DISABLE             0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_TX_UDP_SUM_EN_ENABLE              BIT(17)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg tx_udp_sum_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_udp_sum_en bit.
  * @retval 1 This is a valid tx_udp_sum_en bit.
  */
#define IS_MAC_CTRL_REG_TX_UDP_SUM_EN(regval)          (\
                                    ((regval) == MAC_CTRL_REG_TX_UDP_SUM_EN_DISABLE             ) || \
                                    ((regval) == MAC_CTRL_REG_TX_UDP_SUM_EN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_SPEED_MASK                   BITS(18,19)                                   /*!< MAC CTRL REG: SPEED Bit Mask */  
#define MAC_CTRL_REG_SPEED_OFS                    18U                                          /*!< MAC CTRL REG: SPEED Bit Offset */
#define MAC_CTRL_REG_SPEED(regval)                (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< MAC CTRL REG: SPEED Bit Value */  
#define MAC_CTRL_REG_SPEED_1000M                       MAC_CTRL_REG_SPEED(2)                                              /*!< 1000M */
#define MAC_CTRL_REG_SPEED_100M                        MAC_CTRL_REG_SPEED(1)                                              /*!< 100M */
#define MAC_CTRL_REG_SPEED_10M                         MAC_CTRL_REG_SPEED(0)                                              /*!< 10M */

/**
  * @brief Check the MAC ctrl_reg speed bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid speed bits.
  * @retval 1 This is a valid speed bits.
  */
#define IS_MAC_CTRL_REG_SPEED(regval)                  (\
                                            ((regval) == MAC_CTRL_REG_SPEED_1000M               ) || \
                                            ((regval) == MAC_CTRL_REG_SPEED_100M                ) || \
                                            ((regval) == MAC_CTRL_REG_SPEED_10M                 )  \
                                                 )

#define MAC_CTRL_REG_MII_MODE_MASK                BITS(20,21)                                   /*!< MAC CTRL REG: MII_MODE Bit Mask */  
#define MAC_CTRL_REG_MII_MODE_OFS                 20U                                          /*!< MAC CTRL REG: MII_MODE Bit Offset */
#define MAC_CTRL_REG_MII_MODE(regval)             (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< MAC CTRL REG: MII_MODE Bit Value */  
#define MAC_CTRL_REG_MII_MODE_GMII                     MAC_CTRL_REG_MII_MODE(0)                                              /*!< GMII */
#define MAC_CTRL_REG_MII_MODE_RGMII                    MAC_CTRL_REG_MII_MODE(1)                                              /*!< RGMII */
#define MAC_CTRL_REG_MII_MODE_MII                      MAC_CTRL_REG_MII_MODE(2)                                              /*!< MII */
#define MAC_CTRL_REG_MII_MODE_RMII                     MAC_CTRL_REG_MII_MODE(3)                                              /*!< RMII */

/**
  * @brief Check the MAC ctrl_reg mii_mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mii_mode bits.
  * @retval 1 This is a valid mii_mode bits.
  */
#define IS_MAC_CTRL_REG_MII_MODE(regval)               (\
                                         ((regval) == MAC_CTRL_REG_MII_MODE_GMII                ) || \
                                         ((regval) == MAC_CTRL_REG_MII_MODE_RGMII               ) || \
                                         ((regval) == MAC_CTRL_REG_MII_MODE_MII                 ) || \
                                         ((regval) == MAC_CTRL_REG_MII_MODE_RMII                )  \
                                                 )

#define MAC_CTRL_REG_TX_PARSER_EN                 BIT(22)                                      /*!< Whether to do TX packet parser - 1'b0: False: False - 1'b1: True: True                                                                  */
#define MAC_CTRL_REG_TX_PARSER_EN_OFS             22U                                          /*!< MAC CTRL REG: TX_PARSER_EN Bit Offset */
#define MAC_CTRL_REG_TX_PARSER_EN_VAL(regval)         (BIT(22) & ((uint32_t)(regval) << 22))        /*!< MAC CTRL REG: TX_PARSER_EN Bit Value */  
#define MAC_CTRL_REG_TX_PARSER_EN_FALSE                0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_TX_PARSER_EN_TRUE                 BIT(22)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg tx_parser_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_parser_en bit.
  * @retval 1 This is a valid tx_parser_en bit.
  */
#define IS_MAC_CTRL_REG_TX_PARSER_EN(regval)           (\
                                     ((regval) == MAC_CTRL_REG_TX_PARSER_EN_FALSE               ) || \
                                     ((regval) == MAC_CTRL_REG_TX_PARSER_EN_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_RX_CHKSUM_EN                 BIT(23)                                      /*!< RX checksum enable - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_RX_CHKSUM_EN_OFS             23U                                          /*!< MAC CTRL REG: RX_CHKSUM_EN Bit Offset */
#define MAC_CTRL_REG_RX_CHKSUM_EN_VAL(regval)         (BIT(23) & ((uint32_t)(regval) << 23))        /*!< MAC CTRL REG: RX_CHKSUM_EN Bit Value */  
#define MAC_CTRL_REG_RX_CHKSUM_EN_DISABLE              0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_RX_CHKSUM_EN_ENABLE               BIT(23)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg rx_chksum_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rx_chksum_en bit.
  * @retval 1 This is a valid rx_chksum_en bit.
  */
#define IS_MAC_CTRL_REG_RX_CHKSUM_EN(regval)           (\
                                     ((regval) == MAC_CTRL_REG_RX_CHKSUM_EN_DISABLE             ) || \
                                     ((regval) == MAC_CTRL_REG_RX_CHKSUM_EN_ENABLE              )  \
                                                 )

#define MAC_CTRL_REG_MULTI_ALL                    BIT(24)                                      /*!< All multi-cast destination address is legal. - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_MULTI_ALL_OFS                24U                                          /*!< MAC CTRL REG: MULTI_ALL Bit Offset */
#define MAC_CTRL_REG_MULTI_ALL_VAL(regval)            (BIT(24) & ((uint32_t)(regval) << 24))        /*!< MAC CTRL REG: MULTI_ALL Bit Value */  
#define MAC_CTRL_REG_MULTI_ALL_FALSE                   0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_MULTI_ALL_TRUE                    BIT(24)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg multi_all bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid multi_all bit.
  * @retval 1 This is a valid multi_all bit.
  */
#define IS_MAC_CTRL_REG_MULTI_ALL(regval)              (\
                                        ((regval) == MAC_CTRL_REG_MULTI_ALL_FALSE               ) || \
                                        ((regval) == MAC_CTRL_REG_MULTI_ALL_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_RX_HASH_EN                   BIT(25)                                      /*!< The multi-cast destination address which hit hash table is legel - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_RX_HASH_EN_OFS               25U                                          /*!< MAC CTRL REG: RX_HASH_EN Bit Offset */
#define MAC_CTRL_REG_RX_HASH_EN_VAL(regval)           (BIT(25) & ((uint32_t)(regval) << 25))        /*!< MAC CTRL REG: RX_HASH_EN Bit Value */  
#define MAC_CTRL_REG_RX_HASH_EN_FALSE                  0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_RX_HASH_EN_TRUE                   BIT(25)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg rx_hash_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rx_hash_en bit.
  * @retval 1 This is a valid rx_hash_en bit.
  */
#define IS_MAC_CTRL_REG_RX_HASH_EN(regval)             (\
                                       ((regval) == MAC_CTRL_REG_RX_HASH_EN_FALSE               ) || \
                                       ((regval) == MAC_CTRL_REG_RX_HASH_EN_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_BROAD_EN                     BIT(26)                                      /*!< Upload all broadcast frame without error to system - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_BROAD_EN_OFS                 26U                                          /*!< MAC CTRL REG: BROAD_EN Bit Offset */
#define MAC_CTRL_REG_BROAD_EN_VAL(regval)             (BIT(26) & ((uint32_t)(regval) << 26))        /*!< MAC CTRL REG: BROAD_EN Bit Value */  
#define MAC_CTRL_REG_BROAD_EN_FALSE                    0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_BROAD_EN_TRUE                     BIT(26)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg broad_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid broad_en bit.
  * @retval 1 This is a valid broad_en bit.
  */
#define IS_MAC_CTRL_REG_BROAD_EN(regval)               (\
                                         ((regval) == MAC_CTRL_REG_BROAD_EN_FALSE               ) || \
                                         ((regval) == MAC_CTRL_REG_BROAD_EN_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_DEBUG_MODE                   BIT(27)                                      /*!< Upload all received frame to system - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_DEBUG_MODE_OFS               27U                                          /*!< MAC CTRL REG: DEBUG_MODE Bit Offset */
#define MAC_CTRL_REG_DEBUG_MODE_VAL(regval)           (BIT(27) & ((uint32_t)(regval) << 27))        /*!< MAC CTRL REG: DEBUG_MODE Bit Value */  
#define MAC_CTRL_REG_DEBUG_MODE_FALSE                  0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_DEBUG_MODE_TRUE                   BIT(27)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg debug_mode bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid debug_mode bit.
  * @retval 1 This is a valid debug_mode bit.
  */
#define IS_MAC_CTRL_REG_DEBUG_MODE(regval)             (\
                                       ((regval) == MAC_CTRL_REG_DEBUG_MODE_FALSE               ) || \
                                       ((regval) == MAC_CTRL_REG_DEBUG_MODE_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_SYS_CLK_IS_125               BIT(28)                                      /*!< Indicate whether sys_clk is 125m - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_SYS_CLK_IS_125_OFS           28U                                          /*!< MAC CTRL REG: SYS_CLK_IS_125 Bit Offset */
#define MAC_CTRL_REG_SYS_CLK_IS_125_VAL(regval)       (BIT(28) & ((uint32_t)(regval) << 28))        /*!< MAC CTRL REG: SYS_CLK_IS_125 Bit Value */  
#define MAC_CTRL_REG_SYS_CLK_IS_125_FALSE              0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_SYS_CLK_IS_125_TRUE               BIT(28)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg sys_clk_is_125 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sys_clk_is_125 bit.
  * @retval 1 This is a valid sys_clk_is_125 bit.
  */
#define IS_MAC_CTRL_REG_SYS_CLK_IS_125(regval)         (\
                                   ((regval) == MAC_CTRL_REG_SYS_CLK_IS_125_FALSE               ) || \
                                   ((regval) == MAC_CTRL_REG_SYS_CLK_IS_125_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_SYS_CLK_IS_25                BIT(29)                                      /*!< Indicate whether sys_clk is 25m - 1'b0: False: False - 1'b1: True: True  */
#define MAC_CTRL_REG_SYS_CLK_IS_25_OFS            29U                                          /*!< MAC CTRL REG: SYS_CLK_IS_25 Bit Offset */
#define MAC_CTRL_REG_SYS_CLK_IS_25_VAL(regval)        (BIT(29) & ((uint32_t)(regval) << 29))        /*!< MAC CTRL REG: SYS_CLK_IS_25 Bit Value */  
#define MAC_CTRL_REG_SYS_CLK_IS_25_FALSE               0x0UL                                            /*!< FALSE */
#define MAC_CTRL_REG_SYS_CLK_IS_25_TRUE                BIT(29)                                                  /*!< TRUE */

/**
  * @brief Check the MAC ctrl_reg sys_clk_is_25 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sys_clk_is_25 bit.
  * @retval 1 This is a valid sys_clk_is_25 bit.
  */
#define IS_MAC_CTRL_REG_SYS_CLK_IS_25(regval)          (\
                                    ((regval) == MAC_CTRL_REG_SYS_CLK_IS_25_FALSE               ) || \
                                    ((regval) == MAC_CTRL_REG_SYS_CLK_IS_25_TRUE                )  \
                                                 )

#define MAC_CTRL_REG_RMII_MODE                    BIT(30)                                      /*!< Select the RMII working mode - 1'b0: RMII-slave-mode: RMII slave mode: PHY will provide rmii_clk_ref to MAC by gmii_rxc pad.  - 1'b1: RMII-master-mode: RMII master mode: Mac will provide rmii_clk_ref to PHY by gmii_txc pad. Note: this bit make sense only when in RMII mode */
#define MAC_CTRL_REG_RMII_MODE_OFS                30U                                          /*!< MAC CTRL REG: RMII_MODE Bit Offset */
#define MAC_CTRL_REG_RMII_MODE_VAL(regval)            (BIT(30) & ((uint32_t)(regval) << 30))        /*!< MAC CTRL REG: RMII_MODE Bit Value */  
#define MAC_CTRL_REG_RMII_MODE_RMII_SLAVE_MODE             0x0UL                                            /*!< RMII_SLAVE_MODE */
#define MAC_CTRL_REG_RMII_MODE_RMII_MASTER_MODE             BIT(30)                                                  /*!< RMII_MASTER_MODE */

/**
  * @brief Check the MAC ctrl_reg rmii_mode bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rmii_mode bit.
  * @retval 1 This is a valid rmii_mode bit.
  */
#define IS_MAC_CTRL_REG_RMII_MODE(regval)              (\
                                        ((regval) == MAC_CTRL_REG_RMII_MODE_RMII_SLAVE_MODE     ) || \
                                        ((regval) == MAC_CTRL_REG_RMII_MODE_RMII_MASTER_MODE    )  \
                                                 )

#define MAC_CTRL_REG_MAGIC_FRAME_EN               BIT(31)                                      /*!< Magic frame detect function - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_CTRL_REG_MAGIC_FRAME_EN_OFS           31U                                          /*!< MAC CTRL REG: MAGIC_FRAME_EN Bit Offset */
#define MAC_CTRL_REG_MAGIC_FRAME_EN_VAL(regval)       (BIT(31) & ((uint32_t)(regval) << 31))        /*!< MAC CTRL REG: MAGIC_FRAME_EN Bit Value */  
#define MAC_CTRL_REG_MAGIC_FRAME_EN_DISABLE             0x0UL                                            /*!< DISABLE */
#define MAC_CTRL_REG_MAGIC_FRAME_EN_ENABLE             BIT(31)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC ctrl_reg magic_frame_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid magic_frame_en bit.
  * @retval 1 This is a valid magic_frame_en bit.
  */
#define IS_MAC_CTRL_REG_MAGIC_FRAME_EN(regval)         (\
                                   ((regval) == MAC_CTRL_REG_MAGIC_FRAME_EN_DISABLE             ) || \
                                   ((regval) == MAC_CTRL_REG_MAGIC_FRAME_EN_ENABLE              )  \
                                                 )

 /* ===== MAC IPG_REG Register definition ===== */
#define MAC_IPG_REG_TX_IPG_MASK                  BITS(0,6)                                   /*!< MAC IPG REG: TX_IPG Bit Mask */  
#define MAC_IPG_REG_TX_IPG_OFS                   0U                                          /*!< MAC IPG REG: TX_IPG Bit Offset */
#define MAC_IPG_REG_TX_IPG(regval)               (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< MAC IPG REG: TX_IPG Bit Value */  
#define MAC_IPG_REG_RX_IPG_MASK                  BITS(8,15)                                   /*!< MAC IPG REG: RX_IPG Bit Mask */  
#define MAC_IPG_REG_RX_IPG_OFS                   8U                                          /*!< MAC IPG REG: RX_IPG Bit Offset */
#define MAC_IPG_REG_RX_IPG(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< MAC IPG REG: RX_IPG Bit Value */  
#define MAC_IPG_REG_RGMII_100M_RX_NEG_SEL         BIT(17)                                      /*!< Sample the rx data in the positive or negative edge for rgmii_100m mode - 1'b0:delayed: use the delayed rxclk to sample the rxdata in the XMII interface - 1'b1:negedge: use the negedge of rxclk to sample the rxdata in the XMII interface */
#define MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_OFS     17U                                          /*!< MAC IPG REG: RGMII_100M_RX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_VAL(regval) (BIT(17) & ((uint32_t)(regval) << 17))        /*!< MAC IPG REG: RGMII_100M_RX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_DELAYED             0x0UL                                             /*!< DELAYED */
#define MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_NEGEDGE             BIT(17)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg rgmii_100m_rx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rgmii_100m_rx_neg_sel bit.
  * @retval 1 This is a valid rgmii_100m_rx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_RGMII_100M_RX_NEG_SEL(regval)   (\
                             ((regval) == MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_DELAYED             ) || \
                             ((regval) == MAC_IPG_REG_RGMII_100M_RX_NEG_SEL_NEGEDGE             )  \
                                                 )

#define MAC_IPG_REG_RGMII_100M_TX_NEG_SEL         BIT(18)                                      /*!< Output the tx data in the positive or negative edge for rgmii_100m mode - 1'b0:delayed: output the txdata in the posedge of the txclk in the XMII interface - 1'b1:negedge: output the txdata in the negedge of the txclk in the XMII interface */
#define MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_OFS     18U                                          /*!< MAC IPG REG: RGMII_100M_TX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_VAL(regval) (BIT(18) & ((uint32_t)(regval) << 18))        /*!< MAC IPG REG: RGMII_100M_TX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_DELAYED             0x0UL                                             /*!< DELAYED */
#define MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_NEGEDGE             BIT(18)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg rgmii_100m_tx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rgmii_100m_tx_neg_sel bit.
  * @retval 1 This is a valid rgmii_100m_tx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_RGMII_100M_TX_NEG_SEL(regval)   (\
                             ((regval) == MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_DELAYED             ) || \
                             ((regval) == MAC_IPG_REG_RGMII_100M_TX_NEG_SEL_NEGEDGE             )  \
                                                 )

#define MAC_IPG_REG_RMII_RX_NEG_SEL              BIT(19)                                      /*!< Sample the rx data in the positive or negative edge for rmii mode - 1'b0:posedge: use the posedge of rxclk to sample the rxdata in the XMII interface for RMII master mode;    use the negedge of rxclk to sample the rxdata in the XMII interface for RMII slave mode; - 1'b1:negedge: use the negedge of rxclk to sample the rxdata in the XMII interface for RMII master mode;   use the posedge of rxclk to sample the rxdata in the XMII interface for RMII slave mode; */
#define MAC_IPG_REG_RMII_RX_NEG_SEL_OFS          19U                                          /*!< MAC IPG REG: RMII_RX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_RMII_RX_NEG_SEL_VAL(regval)      (BIT(19) & ((uint32_t)(regval) << 19))        /*!< MAC IPG REG: RMII_RX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_RMII_RX_NEG_SEL_POSEDGE             0x0UL                                             /*!< POSEDGE */
#define MAC_IPG_REG_RMII_RX_NEG_SEL_NEGEDGE             BIT(19)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg rmii_rx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rmii_rx_neg_sel bit.
  * @retval 1 This is a valid rmii_rx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_RMII_RX_NEG_SEL(regval)        (\
                                  ((regval) == MAC_IPG_REG_RMII_RX_NEG_SEL_POSEDGE             ) || \
                                  ((regval) == MAC_IPG_REG_RMII_RX_NEG_SEL_NEGEDGE             )  \
                                                 )

#define MAC_IPG_REG_RMII_TX_NEG_SEL              BIT(20)                                      /*!< Output the tx data in the positive or negative edge for rmii mode - 1'b0:posedge: output the txdata in the posedge of the txclk in the XMII interface for RMII master mode;   output the txdata in the negedge of the txclk in the XMII interface for RMII slave mode; - 1'b1:negedge: output the txdata in the negedge of the txclk in the XMII interface for RMII master mode;   output the txdata in the posedge of the txclk in the XMII interface for RMII slave mdoe; */
#define MAC_IPG_REG_RMII_TX_NEG_SEL_OFS          20U                                          /*!< MAC IPG REG: RMII_TX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_RMII_TX_NEG_SEL_VAL(regval)      (BIT(20) & ((uint32_t)(regval) << 20))        /*!< MAC IPG REG: RMII_TX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_RMII_TX_NEG_SEL_POSEDGE             0x0UL                                             /*!< POSEDGE */
#define MAC_IPG_REG_RMII_TX_NEG_SEL_NEGEDGE             BIT(20)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg rmii_tx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rmii_tx_neg_sel bit.
  * @retval 1 This is a valid rmii_tx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_RMII_TX_NEG_SEL(regval)        (\
                                  ((regval) == MAC_IPG_REG_RMII_TX_NEG_SEL_POSEDGE             ) || \
                                  ((regval) == MAC_IPG_REG_RMII_TX_NEG_SEL_NEGEDGE             )  \
                                                 )

#define MAC_IPG_REG_MII_RX_NEG_SEL               BIT(21)                                      /*!< Sample the rx data in the positive or negative edge for mii/gmii mode - 1'b0:posedge: use the posedge of rxclk to sample the rxdata in the XMII interface - 1'b1:negedge: use the negedge of rxclk to sample the rxdata in the XMII interfacc */
#define MAC_IPG_REG_MII_RX_NEG_SEL_OFS           21U                                          /*!< MAC IPG REG: MII_RX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_MII_RX_NEG_SEL_VAL(regval)       (BIT(21) & ((uint32_t)(regval) << 21))        /*!< MAC IPG REG: MII_RX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_MII_RX_NEG_SEL_POSEDGE             0x0UL                                             /*!< POSEDGE */
#define MAC_IPG_REG_MII_RX_NEG_SEL_NEGEDGE             BIT(21)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg mii_rx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mii_rx_neg_sel bit.
  * @retval 1 This is a valid mii_rx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_MII_RX_NEG_SEL(regval)         (\
                                   ((regval) == MAC_IPG_REG_MII_RX_NEG_SEL_POSEDGE             ) || \
                                   ((regval) == MAC_IPG_REG_MII_RX_NEG_SEL_NEGEDGE             )  \
                                                 )

#define MAC_IPG_REG_MII_TX_NEG_SEL               BIT(22)                                      /*!< Output the tx data in the positive or negative edge for mii/gmii mode - 1'b0:posedge: output the txdata in the posedge of the txclk in the XMII interface - 1'b1:negedge: output the txdata in the negedge of the txclk in the XMII interface */
#define MAC_IPG_REG_MII_TX_NEG_SEL_OFS           22U                                          /*!< MAC IPG REG: MII_TX_NEG_SEL Bit Offset */
#define MAC_IPG_REG_MII_TX_NEG_SEL_VAL(regval)       (BIT(22) & ((uint32_t)(regval) << 22))        /*!< MAC IPG REG: MII_TX_NEG_SEL Bit Value */  
#define MAC_IPG_REG_MII_TX_NEG_SEL_POSEDGE             0x0UL                                             /*!< POSEDGE */
#define MAC_IPG_REG_MII_TX_NEG_SEL_NEGEDGE             BIT(22)                                                  /*!< NEGEDGE */

/**
  * @brief Check the MAC ipg_reg mii_tx_neg_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mii_tx_neg_sel bit.
  * @retval 1 This is a valid mii_tx_neg_sel bit.
  */
#define IS_MAC_IPG_REG_MII_TX_NEG_SEL(regval)         (\
                                   ((regval) == MAC_IPG_REG_MII_TX_NEG_SEL_POSEDGE             ) || \
                                   ((regval) == MAC_IPG_REG_MII_TX_NEG_SEL_NEGEDGE             )  \
                                                 )

 /* ===== MAC HALF_CTRL_REG Register definition ===== */
#define MAC_HALF_CTRL_REG_RETRY_NUM_MASK               BITS(0,3)                                   /*!< MAC HALF CTRL REG: RETRY_NUM Bit Mask */  
#define MAC_HALF_CTRL_REG_RETRY_NUM_OFS                0U                                          /*!< MAC HALF CTRL REG: RETRY_NUM Bit Offset */
#define MAC_HALF_CTRL_REG_RETRY_NUM(regval)            (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC HALF CTRL REG: RETRY_NUM Bit Value */  
#define MAC_HALF_CTRL_REG_BACKOFF_EN                   BIT(4)                                      /*!< Back-off enable - 1'b0: Disable: No back-off on collision - 1'b1: Enable: will have a back off wait on collision   */
#define MAC_HALF_CTRL_REG_BACKOFF_EN_OFS               4U                                          /*!< MAC HALF CTRL REG: BACKOFF_EN Bit Offset */
#define MAC_HALF_CTRL_REG_BACKOFF_EN_VAL(regval)           (BIT(4) & ((uint32_t)(regval) << 4))        /*!< MAC HALF CTRL REG: BACKOFF_EN Bit Value */  
#define MAC_HALF_CTRL_REG_BACKOFF_EN_DISABLE                0x0UL                                       /*!< DISABLE */
#define MAC_HALF_CTRL_REG_BACKOFF_EN_ENABLE                 BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC half_ctrl_reg backoff_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid backoff_en bit.
  * @retval 1 This is a valid backoff_en bit.
  */
#define IS_MAC_HALF_CTRL_REG_BACKOFF_EN(regval)             (\
                                       ((regval) == MAC_HALF_CTRL_REG_BACKOFF_EN_DISABLE             ) || \
                                       ((regval) == MAC_HALF_CTRL_REG_BACKOFF_EN_ENABLE              )  \
                                                 )

 /* ===== MAC MTU_REG Register definition ===== */
#define MAC_MTU_REG_MTU_MASK                     BITS(0,15)                                   /*!< MAC MTU REG: MTU Bit Mask */  
#define MAC_MTU_REG_MTU_OFS                      0U                                          /*!< MAC MTU REG: MTU Bit Offset */
#define MAC_MTU_REG_MTU(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC MTU REG: MTU Bit Value */  
 
 /* ===== MAC STAD_LO_REG Register definition ===== */
#define MAC_STAD_LO_REG_STAD_LO_MASK                 BITS(0,31)                                   /*!< MAC STAD LO REG: STAD_LO Bit Mask */  
#define MAC_STAD_LO_REG_STAD_LO_OFS                  0U                                          /*!< MAC STAD LO REG: STAD_LO Bit Offset */
#define MAC_STAD_LO_REG_STAD_LO(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC STAD LO REG: STAD_LO Bit Value */  
 
 /* ===== MAC STAD_HI_REG Register definition ===== */
#define MAC_STAD_HI_REG_STAD_HI_MASK                 BITS(0,15)                                   /*!< MAC STAD HI REG: STAD_HI Bit Mask */  
#define MAC_STAD_HI_REG_STAD_HI_OFS                  0U                                          /*!< MAC STAD HI REG: STAD_HI Bit Offset */
#define MAC_STAD_HI_REG_STAD_HI(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC STAD HI REG: STAD_HI Bit Value */  
 
 /* ===== MAC LPI_REG Register definition ===== */
#define MAC_LPI_REG_LPI_ENTER_CNT_MASK           BITS(0,15)                                   /*!< MAC LPI REG: LPI_ENTER_CNT Bit Mask */  
#define MAC_LPI_REG_LPI_ENTER_CNT_OFS            0U                                          /*!< MAC LPI REG: LPI_ENTER_CNT Bit Offset */
#define MAC_LPI_REG_LPI_ENTER_CNT(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC LPI REG: LPI_ENTER_CNT Bit Value */  
#define MAC_LPI_REG_LPI_WT_MASK                  BITS(16,23)                                   /*!< MAC LPI REG: LPI_WT Bit Mask */  
#define MAC_LPI_REG_LPI_WT_OFS                   16U                                          /*!< MAC LPI REG: LPI_WT Bit Offset */
#define MAC_LPI_REG_LPI_WT(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< MAC LPI REG: LPI_WT Bit Value */  
#define MAC_LPI_REG_RX_IN_LPI                    BIT(24)                                      /*!< RX is in LPI state - 1'b0: False: False - 1'b1: True: True */
#define MAC_LPI_REG_RX_IN_LPI_FALSE                   ((uint32_t)(0) << 24)                                               /*!< FALSE */
#define MAC_LPI_REG_RX_IN_LPI_TRUE                    ((uint32_t)(1) << 24)                                               /*!< TRUE */

/**
  * @brief Check the MAC lpi_reg rx_in_lpi bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rx_in_lpi bit.
  * @retval 1 This is a valid rx_in_lpi bit.
  */
#define IS_MAC_LPI_REG_RX_IN_LPI(regval)              (\
                                        ((regval) == MAC_LPI_REG_RX_IN_LPI_FALSE               ) || \
                                        ((regval) == MAC_LPI_REG_RX_IN_LPI_TRUE                )  \
                                                 )

#define MAC_LPI_REG_TX_IN_LPI                    BIT(25)                                      /*!< TX is in LPI state - 1'b0: False: False - 1'b1: True: True */
#define MAC_LPI_REG_TX_IN_LPI_FALSE                   ((uint32_t)(0) << 25)                                               /*!< FALSE */
#define MAC_LPI_REG_TX_IN_LPI_TRUE                    ((uint32_t)(1) << 25)                                               /*!< TRUE */

/**
  * @brief Check the MAC lpi_reg tx_in_lpi bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_in_lpi bit.
  * @retval 1 This is a valid tx_in_lpi bit.
  */
#define IS_MAC_LPI_REG_TX_IN_LPI(regval)              (\
                                        ((regval) == MAC_LPI_REG_TX_IN_LPI_FALSE               ) || \
                                        ((regval) == MAC_LPI_REG_TX_IN_LPI_TRUE                )  \
                                                 )

#define MAC_LPI_REG_LPI_EN                       BIT(31)                                      /*!< Enable the 802.3AZ function - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_LPI_REG_LPI_EN_OFS                   31U                                          /*!< MAC LPI REG: LPI_EN Bit Offset */
#define MAC_LPI_REG_LPI_EN_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< MAC LPI REG: LPI_EN Bit Value */  
#define MAC_LPI_REG_LPI_EN_DISABLE                    0x0UL                                             /*!< DISABLE */
#define MAC_LPI_REG_LPI_EN_ENABLE                     BIT(31)                                                  /*!< ENABLE */

/**
  * @brief Check the MAC lpi_reg lpi_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid lpi_en bit.
  * @retval 1 This is a valid lpi_en bit.
  */
#define IS_MAC_LPI_REG_LPI_EN(regval)                 (\
                                           ((regval) == MAC_LPI_REG_LPI_EN_DISABLE             ) || \
                                           ((regval) == MAC_LPI_REG_LPI_EN_ENABLE              )  \
                                                 )

 /* ===== MAC RX_HASH_TABLE1_REG Register definition ===== */
#define MAC_RX_HASH_TABLE1_REG_RX_HASH_TABLE_LO_MASK        BITS(0,31)                                   /*!< MAC RX HASH TABLE1 REG: RX_HASH_TABLE_LO Bit Mask */  
#define MAC_RX_HASH_TABLE1_REG_RX_HASH_TABLE_LO_OFS         0U                                          /*!< MAC RX HASH TABLE1 REG: RX_HASH_TABLE_LO Bit Offset */
#define MAC_RX_HASH_TABLE1_REG_RX_HASH_TABLE_LO(regval)     (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC RX HASH TABLE1 REG: RX_HASH_TABLE_LO Bit Value */  
 
 /* ===== MAC RX_HASH_TABLE2_REG Register definition ===== */
#define MAC_RX_HASH_TABLE2_REG_RX_HASH_TABLE_HI_MASK        BITS(0,31)                                   /*!< MAC RX HASH TABLE2 REG: RX_HASH_TABLE_HI Bit Mask */  
#define MAC_RX_HASH_TABLE2_REG_RX_HASH_TABLE_HI_OFS         0U                                          /*!< MAC RX HASH TABLE2 REG: RX_HASH_TABLE_HI Bit Offset */
#define MAC_RX_HASH_TABLE2_REG_RX_HASH_TABLE_HI(regval)     (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC RX HASH TABLE2 REG: RX_HASH_TABLE_HI Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_1 Register definition ===== */
#define MAC_SRAM_CTRL_REG_1_RFD_HEAD_ADDR_MASK           BITS(0,10)                                   /*!< MAC SRAM CTRL REG 1: RFD_HEAD_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_1_RFD_HEAD_ADDR_OFS            0U                                          /*!< MAC SRAM CTRL REG 1: RFD_HEAD_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_1_RFD_HEAD_ADDR(regval)        (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 1: RFD_HEAD_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_1_RFD_TAIL_ADDR_MASK           BITS(12,22)                                   /*!< MAC SRAM CTRL REG 1: RFD_TAIL_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_1_RFD_TAIL_ADDR_OFS            12U                                          /*!< MAC SRAM CTRL REG 1: RFD_TAIL_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_1_RFD_TAIL_ADDR(regval)        (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< MAC SRAM CTRL REG 1: RFD_TAIL_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_1_XEC_RFD_LEN_MASK             BITS(24,31)                                   /*!< MAC SRAM CTRL REG 1: XEC_RFD_LEN Bit Mask */  
#define MAC_SRAM_CTRL_REG_1_XEC_RFD_LEN_OFS              24U                                          /*!< MAC SRAM CTRL REG 1: XEC_RFD_LEN Bit Offset */
#define MAC_SRAM_CTRL_REG_1_XEC_RFD_LEN(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< MAC SRAM CTRL REG 1: XEC_RFD_LEN Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_2 Register definition ===== */
#define MAC_SRAM_CTRL_REG_2_TRD_HEAD_ADDR_MASK           BITS(0,10)                                   /*!< MAC SRAM CTRL REG 2: TRD_HEAD_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_2_TRD_HEAD_ADDR_OFS            0U                                          /*!< MAC SRAM CTRL REG 2: TRD_HEAD_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_2_TRD_HEAD_ADDR(regval)        (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 2: TRD_HEAD_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_2_TRD_TAIL_ADDR_MASK           BITS(12,22)                                   /*!< MAC SRAM CTRL REG 2: TRD_TAIL_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_2_TRD_TAIL_ADDR_OFS            12U                                          /*!< MAC SRAM CTRL REG 2: TRD_TAIL_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_2_TRD_TAIL_ADDR(regval)        (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< MAC SRAM CTRL REG 2: TRD_TAIL_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_2_XEC_TRD_LEN_MASK             BITS(24,31)                                   /*!< MAC SRAM CTRL REG 2: XEC_TRD_LEN Bit Mask */  
#define MAC_SRAM_CTRL_REG_2_XEC_TRD_LEN_OFS              24U                                          /*!< MAC SRAM CTRL REG 2: XEC_TRD_LEN Bit Offset */
#define MAC_SRAM_CTRL_REG_2_XEC_TRD_LEN(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< MAC SRAM CTRL REG 2: XEC_TRD_LEN Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_3 Register definition ===== */
#define MAC_SRAM_CTRL_REG_3_RXF_HEAD_ADDR_MASK           BITS(0,10)                                   /*!< MAC SRAM CTRL REG 3: RXF_HEAD_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_3_RXF_HEAD_ADDR_OFS            0U                                          /*!< MAC SRAM CTRL REG 3: RXF_HEAD_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_3_RXF_HEAD_ADDR(regval)        (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 3: RXF_HEAD_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_3_RXF_TAIL_ADDR_MASK           BITS(12,22)                                   /*!< MAC SRAM CTRL REG 3: RXF_TAIL_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_3_RXF_TAIL_ADDR_OFS            12U                                          /*!< MAC SRAM CTRL REG 3: RXF_TAIL_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_3_RXF_TAIL_ADDR(regval)        (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< MAC SRAM CTRL REG 3: RXF_TAIL_ADDR Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_4 Register definition ===== */
#define MAC_SRAM_CTRL_REG_4_TXF_HEAD_ADDR_MASK           BITS(0,10)                                   /*!< MAC SRAM CTRL REG 4: TXF_HEAD_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_4_TXF_HEAD_ADDR_OFS            0U                                          /*!< MAC SRAM CTRL REG 4: TXF_HEAD_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_4_TXF_HEAD_ADDR(regval)        (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 4: TXF_HEAD_ADDR Bit Value */  
#define MAC_SRAM_CTRL_REG_4_TXF_TAIL_ADDR_MASK           BITS(12,22)                                   /*!< MAC SRAM CTRL REG 4: TXF_TAIL_ADDR Bit Mask */  
#define MAC_SRAM_CTRL_REG_4_TXF_TAIL_ADDR_OFS            12U                                          /*!< MAC SRAM CTRL REG 4: TXF_TAIL_ADDR Bit Offset */
#define MAC_SRAM_CTRL_REG_4_TXF_TAIL_ADDR(regval)        (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< MAC SRAM CTRL REG 4: TXF_TAIL_ADDR Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_5 Register definition ===== */
#define MAC_SRAM_CTRL_REG_5_XEC_RXF_LEN_MASK             BITS(0,10)                                   /*!< MAC SRAM CTRL REG 5: XEC_RXF_LEN Bit Mask */  
#define MAC_SRAM_CTRL_REG_5_XEC_RXF_LEN_OFS              0U                                          /*!< MAC SRAM CTRL REG 5: XEC_RXF_LEN Bit Offset */
#define MAC_SRAM_CTRL_REG_5_XEC_RXF_LEN(regval)          (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 5: XEC_RXF_LEN Bit Value */  
#define MAC_SRAM_CTRL_REG_5_XEC_TXF_LEN_MASK             BITS(12,22)                                   /*!< MAC SRAM CTRL REG 5: XEC_TXF_LEN Bit Mask */  
#define MAC_SRAM_CTRL_REG_5_XEC_TXF_LEN_OFS              12U                                          /*!< MAC SRAM CTRL REG 5: XEC_TXF_LEN Bit Offset */
#define MAC_SRAM_CTRL_REG_5_XEC_TXF_LEN(regval)          (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< MAC SRAM CTRL REG 5: XEC_TXF_LEN Bit Value */  
 
 /* ===== MAC SRAM_CTRL_REG_6 Register definition ===== */
#define MAC_SRAM_CTRL_REG_6_LOAD_PTR                     BIT(0)                                      /*!< Software sets this bit to reset the SRAM pointer when the SRAM configure is changed, it will be clear to 0 automatically next cycle. */
#define MAC_SRAM_CTRL_REG_6_LOAD_PTR_OFS                 0U                                          /*!< MAC SRAM CTRL REG 6: LOAD_PTR Bit Offset */
#define MAC_SRAM_CTRL_REG_6_LOAD_PTR_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC SRAM CTRL REG 6: LOAD_PTR Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_1 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_1_RFD_RRD_BASE_ADDR_HI_MASK    BITS(0,3)                                   /*!< MAC DESCRIPTOR CTRL REG 1: RFD_RRD_BASE_ADDR_HI Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_1_RFD_RRD_BASE_ADDR_HI_OFS     0U                                          /*!< MAC DESCRIPTOR CTRL REG 1: RFD_RRD_BASE_ADDR_HI Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_1_RFD_RRD_BASE_ADDR_HI(regval) (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC DESCRIPTOR CTRL REG 1: RFD_RRD_BASE_ADDR_HI Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_2 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_2_RFD_BASE_ADDR_LO_0TO2         BITS(0,2)                
#define MAC_DESCRIPTOR_CTRL_REG_2_RFD_BASE_ADDR_LO_3TO31_MASK    BITS(3,31)                                   /*!< MAC DESCRIPTOR CTRL REG 2: RFD_BASE_ADDR_LO_3TO31 Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_2_RFD_BASE_ADDR_LO_3TO31_OFS     3U                                          /*!< MAC DESCRIPTOR CTRL REG 2: RFD_BASE_ADDR_LO_3TO31 Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_2_RFD_BASE_ADDR_LO_3TO31(regval) (BITS(3,31) & ((uint32_t)(regval) << 3))        /*!< MAC DESCRIPTOR CTRL REG 2: RFD_BASE_ADDR_LO_3TO31 Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_3 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_3_RRD_BASE_ADDR_LO_0TO2         BITS(0,2)                
#define MAC_DESCRIPTOR_CTRL_REG_3_RRD_BASE_ADDR_LO_3TO31_MASK    BITS(3,31)                                   /*!< MAC DESCRIPTOR CTRL REG 3: RRD_BASE_ADDR_LO_3TO31 Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_3_RRD_BASE_ADDR_LO_3TO31_OFS     3U                                          /*!< MAC DESCRIPTOR CTRL REG 3: RRD_BASE_ADDR_LO_3TO31 Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_3_RRD_BASE_ADDR_LO_3TO31(regval) (BITS(3,31) & ((uint32_t)(regval) << 3))        /*!< MAC DESCRIPTOR CTRL REG 3: RRD_BASE_ADDR_LO_3TO31 Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_4 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_4_RFD_RRD_RING_SIZE_MASK       BITS(0,11)                                   /*!< MAC DESCRIPTOR CTRL REG 4: RFD_RRD_RING_SIZE Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_4_RFD_RRD_RING_SIZE_OFS        0U                                          /*!< MAC DESCRIPTOR CTRL REG 4: RFD_RRD_RING_SIZE Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_4_RFD_RRD_RING_SIZE(regval)    (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< MAC DESCRIPTOR CTRL REG 4: RFD_RRD_RING_SIZE Bit Value */  
#define MAC_DESCRIPTOR_CTRL_REG_4_RX_BUFFER_SIZE_0TO2          BITS(16,18)                
#define MAC_DESCRIPTOR_CTRL_REG_4_RX_BUFFER_SIZE_3TO11_MASK    BITS(19,27)                                   /*!< MAC DESCRIPTOR CTRL REG 4: RX_BUFFER_SIZE_3TO11 Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_4_RX_BUFFER_SIZE_3TO11_OFS     19U                                          /*!< MAC DESCRIPTOR CTRL REG 4: RX_BUFFER_SIZE_3TO11 Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_4_RX_BUFFER_SIZE_3TO11(regval) (BITS(19,27) & ((uint32_t)(regval) << 19))        /*!< MAC DESCRIPTOR CTRL REG 4: RX_BUFFER_SIZE_3TO11 Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_5 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_5_TPD_RING_SIZE_MASK           BITS(16,31)                                   /*!< MAC DESCRIPTOR CTRL REG 5: TPD_RING_SIZE Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_5_TPD_RING_SIZE_OFS            16U                                          /*!< MAC DESCRIPTOR CTRL REG 5: TPD_RING_SIZE Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_5_TPD_RING_SIZE(regval)        (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< MAC DESCRIPTOR CTRL REG 5: TPD_RING_SIZE Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_6 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_6_TPD_BASE_ADDR_HI_MASK        BITS(0,3)                                   /*!< MAC DESCRIPTOR CTRL REG 6: TPD_BASE_ADDR_HI Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_6_TPD_BASE_ADDR_HI_OFS         0U                                          /*!< MAC DESCRIPTOR CTRL REG 6: TPD_BASE_ADDR_HI Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_6_TPD_BASE_ADDR_HI(regval)     (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC DESCRIPTOR CTRL REG 6: TPD_BASE_ADDR_HI Bit Value */  
 
 /* ===== MAC DESCRIPTOR_CTRL_REG_7 Register definition ===== */
#define MAC_DESCRIPTOR_CTRL_REG_7_TPD_BASE_ADDR_LO_0TO3         BITS(0,3)                
#define MAC_DESCRIPTOR_CTRL_REG_7_TPD_BASE_ADDR_LO_4TO31_MASK    BITS(4,31)                                   /*!< MAC DESCRIPTOR CTRL REG 7: TPD_BASE_ADDR_LO_4TO31 Bit Mask */  
#define MAC_DESCRIPTOR_CTRL_REG_7_TPD_BASE_ADDR_LO_4TO31_OFS     4U                                          /*!< MAC DESCRIPTOR CTRL REG 7: TPD_BASE_ADDR_LO_4TO31 Bit Offset */
#define MAC_DESCRIPTOR_CTRL_REG_7_TPD_BASE_ADDR_LO_4TO31(regval) (BITS(4,31) & ((uint32_t)(regval) << 4))        /*!< MAC DESCRIPTOR CTRL REG 7: TPD_BASE_ADDR_LO_4TO31 Bit Value */  
 
 /* ===== MAC CMB_BASE_ADDR_HI Register definition ===== */
#define MAC_CMB_BASE_ADDR_HI_CMB_BASE_ADDR_HI_MASK        BITS(0,3)                                   /*!< MAC CMB BASE ADDR HI: CMB_BASE_ADDR_HI Bit Mask */  
#define MAC_CMB_BASE_ADDR_HI_CMB_BASE_ADDR_HI_OFS         0U                                          /*!< MAC CMB BASE ADDR HI: CMB_BASE_ADDR_HI Bit Offset */
#define MAC_CMB_BASE_ADDR_HI_CMB_BASE_ADDR_HI(regval)     (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC CMB BASE ADDR HI: CMB_BASE_ADDR_HI Bit Value */  
 
 /* ===== MAC CMB_BASE_ADDR_LO Register definition ===== */
#define MAC_CMB_BASE_ADDR_LO_0                            BIT(0)                                      /*!< The base address of the CMB, low 32 bit,bit[0] */
#define MAC_CMB_BASE_ADDR_LO_1TO31_MASK                   BITS(1,31)                                   /*!< MAC CMB BASE ADDR LO: 1TO31 Bit Mask */  
#define MAC_CMB_BASE_ADDR_LO_1TO31_OFS                    1U                                          /*!< MAC CMB BASE ADDR LO: 1TO31 Bit Offset */
#define MAC_CMB_BASE_ADDR_LO_1TO31(regval)                (BITS(1,31) & ((uint32_t)(regval) << 1))        /*!< MAC CMB BASE ADDR LO: 1TO31 Bit Value */  
 
 /* ===== MAC DMA_BURST_CTRL_1 Register definition ===== */
#define MAC_DMA_BURST_CTRL_1_NUM_TPD_BURST_PREF_MASK      BITS(0,2)                                   /*!< MAC DMA BURST CTRL 1: NUM_TPD_BURST_PREF Bit Mask */  
#define MAC_DMA_BURST_CTRL_1_NUM_TPD_BURST_PREF_OFS       0U                                          /*!< MAC DMA BURST CTRL 1: NUM_TPD_BURST_PREF Bit Offset */
#define MAC_DMA_BURST_CTRL_1_NUM_TPD_BURST_PREF(regval)   (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< MAC DMA BURST CTRL 1: NUM_TPD_BURST_PREF Bit Value */  
 
 /* ===== MAC DMA_BURST_CTRL_2 Register definition ===== */
#define MAC_DMA_BURST_CTRL_2_NUM_RFD_BURST_PREF_MASK      BITS(0,3)                                   /*!< MAC DMA BURST CTRL 2: NUM_RFD_BURST_PREF Bit Mask */  
#define MAC_DMA_BURST_CTRL_2_NUM_RFD_BURST_PREF_OFS       0U                                          /*!< MAC DMA BURST CTRL 2: NUM_RFD_BURST_PREF Bit Offset */
#define MAC_DMA_BURST_CTRL_2_NUM_RFD_BURST_PREF(regval)   (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC DMA BURST CTRL 2: NUM_RFD_BURST_PREF Bit Value */  
#define MAC_DMA_BURST_CTRL_2_CUT_THRU_EN                  BIT(7)                                      /*!< Allow to update the packet before the end of packet - 1'b0: Disable: the packet will be stored in the SRAM until the EOP.  - 1'b1: Enable: allow to update the packet before the EOP when it exceed 1536 byte or it exceed the rx_buffer_size Note: if support jumbo packet, this bit must be set to 1                                                                            */
#define MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_OFS              7U                                          /*!< MAC DMA BURST CTRL 2: CUT_THRU_EN Bit Offset */
#define MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_VAL(regval)          (BIT(7) & ((uint32_t)(regval) << 7))        /*!< MAC DMA BURST CTRL 2: CUT_THRU_EN Bit Value */  
#define MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_DISABLE               0x0UL                                    /*!< DISABLE */
#define MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_ENABLE                BIT(7)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC dma_burst_ctrl_2 cut_thru_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cut_thru_en bit.
  * @retval 1 This is a valid cut_thru_en bit.
  */
#define IS_MAC_DMA_BURST_CTRL_2_CUT_THRU_EN(regval)            (\
                                      ((regval) == MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_DISABLE             ) || \
                                      ((regval) == MAC_DMA_BURST_CTRL_2_CUT_THRU_EN_ENABLE              )  \
                                                 )

 /* ===== MAC FC_WATERMARK_REG Register definition ===== */
#define MAC_FC_WATERMARK_REG_FC_UOF_WATERMARK_MASK        BITS(0,10)                                   /*!< MAC FC WATERMARK REG: FC_UOF_WATERMARK Bit Mask */  
#define MAC_FC_WATERMARK_REG_FC_UOF_WATERMARK_OFS         0U                                          /*!< MAC FC WATERMARK REG: FC_UOF_WATERMARK Bit Offset */
#define MAC_FC_WATERMARK_REG_FC_UOF_WATERMARK(regval)     (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< MAC FC WATERMARK REG: FC_UOF_WATERMARK Bit Value */  
#define MAC_FC_WATERMARK_REG_FC_DOF_WATERMARK_MASK        BITS(16,26)                                   /*!< MAC FC WATERMARK REG: FC_DOF_WATERMARK Bit Mask */  
#define MAC_FC_WATERMARK_REG_FC_DOF_WATERMARK_OFS         16U                                          /*!< MAC FC WATERMARK REG: FC_DOF_WATERMARK Bit Offset */
#define MAC_FC_WATERMARK_REG_FC_DOF_WATERMARK(regval)     (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< MAC FC WATERMARK REG: FC_DOF_WATERMARK Bit Value */  
 
 /* ===== MAC CMB_CTR_REG Register definition ===== */
#define MAC_CMB_CTR_REG_CMB_THRESHOLD_MASK           BITS(0,15)                                   /*!< MAC CMB CTR REG: CMB_THRESHOLD Bit Mask */  
#define MAC_CMB_CTR_REG_CMB_THRESHOLD_OFS            0U                                          /*!< MAC CMB CTR REG: CMB_THRESHOLD Bit Offset */
#define MAC_CMB_CTR_REG_CMB_THRESHOLD(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC CMB CTR REG: CMB_THRESHOLD Bit Value */  
#define MAC_CMB_CTR_REG_CMB_TIMER_MASK               BITS(16,30)                                   /*!< MAC CMB CTR REG: CMB_TIMER Bit Mask */  
#define MAC_CMB_CTR_REG_CMB_TIMER_OFS                16U                                          /*!< MAC CMB CTR REG: CMB_TIMER Bit Offset */
#define MAC_CMB_CTR_REG_CMB_TIMER(regval)            (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< MAC CMB CTR REG: CMB_TIMER Bit Value */  
#define MAC_CMB_CTR_REG_CMB_EN                       BIT(31)                                      /*!< Enable or disable the CMB function - 1'b1: Enable: Enable  - 1'b0: Disable: Disable */
#define MAC_CMB_CTR_REG_CMB_EN_OFS                   31U                                          /*!< MAC CMB CTR REG: CMB_EN Bit Offset */
#define MAC_CMB_CTR_REG_CMB_EN_VAL(regval)               (BIT(31) & ((uint32_t)(regval) << 31))        /*!< MAC CMB CTR REG: CMB_EN Bit Value */  
#define MAC_CMB_CTR_REG_CMB_EN_ENABLE                     BIT(31)                                                  /*!< ENABLE */
#define MAC_CMB_CTR_REG_CMB_EN_DISABLE                    0x0UL                                         /*!< DISABLE */

/**
  * @brief Check the MAC cmb_ctr_reg cmb_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cmb_en bit.
  * @retval 1 This is a valid cmb_en bit.
  */
#define IS_MAC_CMB_CTR_REG_CMB_EN(regval)                 (\
                                           ((regval) == MAC_CMB_CTR_REG_CMB_EN_ENABLE              ) || \
                                           ((regval) == MAC_CMB_CTR_REG_CMB_EN_DISABLE             )  \
                                                 )

 /* ===== MAC MAILBOX_REG_1 Register definition ===== */
#define MAC_MAILBOX_REG_1_RFD_PROD_IDX_MASK            BITS(0,11)                                   /*!< MAC MAILBOX REG 1: RFD_PROD_IDX Bit Mask */  
#define MAC_MAILBOX_REG_1_RFD_PROD_IDX_OFS             0U                                          /*!< MAC MAILBOX REG 1: RFD_PROD_IDX Bit Offset */
#define MAC_MAILBOX_REG_1_RFD_PROD_IDX(regval)         (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< MAC MAILBOX REG 1: RFD_PROD_IDX Bit Value */  
#define MAC_MAILBOX_REG_1_RFD_CONS_IDX                 BITS(15,26)                
 
 /* ===== MAC MAILBOX_REG_2 Register definition ===== */
#define MAC_MAILBOX_REG_2_TPD_PROD_IDX_MASK            BITS(0,15)                                   /*!< MAC MAILBOX REG 2: TPD_PROD_IDX Bit Mask */  
#define MAC_MAILBOX_REG_2_TPD_PROD_IDX_OFS             0U                                          /*!< MAC MAILBOX REG 2: TPD_PROD_IDX Bit Offset */
#define MAC_MAILBOX_REG_2_TPD_PROD_IDX(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC MAILBOX REG 2: TPD_PROD_IDX Bit Value */  
#define MAC_MAILBOX_REG_2_TPD_CONS_IDX                 BITS(16,31)                
 
 /* ===== MAC INT_STA_REG Register definition ===== */
#define MAC_INT_STA_REG_RXF_OF_INT                   BIT(0)                                      /*!< RX FIFO full interrupt, write 1 to clear */
#define MAC_INT_STA_REG_RXF_OF_INT_OFS               0U                                          /*!< MAC INT STA REG: RXF_OF_INT Bit Offset */
#define MAC_INT_STA_REG_RXF_OF_INT_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC INT STA REG: RXF_OF_INT Bit Value */  
#define MAC_INT_STA_REG_RFD_UR_INT                   BIT(1)                                      /*!< RFD ring is empty,write a 1 to clear  */
#define MAC_INT_STA_REG_RFD_UR_INT_OFS               1U                                          /*!< MAC INT STA REG: RFD_UR_INT Bit Offset */
#define MAC_INT_STA_REG_RFD_UR_INT_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAC INT STA REG: RFD_UR_INT Bit Value */  
#define MAC_INT_STA_REG_TXF_UR_INT                   BIT(2)                                      /*!< TXF underrun interrupt,write 1 to clear */
#define MAC_INT_STA_REG_TXF_UR_INT_OFS               2U                                          /*!< MAC INT STA REG: TXF_UR_INT Bit Offset */
#define MAC_INT_STA_REG_TXF_UR_INT_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< MAC INT STA REG: TXF_UR_INT Bit Value */  
#define MAC_INT_STA_REG_DMAR_TO_INT                  BIT(3)                                      /*!< DMAR operation timeout interrupt, write 1 to clear */
#define MAC_INT_STA_REG_DMAR_TO_INT_OFS              3U                                          /*!< MAC INT STA REG: DMAR_TO_INT Bit Offset */
#define MAC_INT_STA_REG_DMAR_TO_INT_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< MAC INT STA REG: DMAR_TO_INT Bit Value */  
#define MAC_INT_STA_REG_DMAW_TO_INT                  BIT(4)                                      /*!< DMAW operation timeout interrupt, write 1 to clear */
#define MAC_INT_STA_REG_DMAW_TO_INT_OFS              4U                                          /*!< MAC INT STA REG: DMAW_TO_INT Bit Offset */
#define MAC_INT_STA_REG_DMAW_TO_INT_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< MAC INT STA REG: DMAW_TO_INT Bit Value */  
#define MAC_INT_STA_REG_TX_PKT_INT                   BIT(5)                                      /*!< One packet is transmitted to PHY,write 1 to clear */
#define MAC_INT_STA_REG_TX_PKT_INT_OFS               5U                                          /*!< MAC INT STA REG: TX_PKT_INT Bit Offset */
#define MAC_INT_STA_REG_TX_PKT_INT_VAL(regval)           (BIT(5) & ((uint32_t)(regval) << 5))        /*!< MAC INT STA REG: TX_PKT_INT Bit Value */  
#define MAC_INT_STA_REG_RX_PKT_INT                   BIT(6)                                      /*!< One packet received, and upload to the host memory. Write 1 to clear */
#define MAC_INT_STA_REG_RX_PKT_INT_OFS               6U                                          /*!< MAC INT STA REG: RX_PKT_INT Bit Offset */
#define MAC_INT_STA_REG_RX_PKT_INT_VAL(regval)           (BIT(6) & ((uint32_t)(regval) << 6))        /*!< MAC INT STA REG: RX_PKT_INT Bit Value */  
#define MAC_INT_STA_REG_DMAW_BUS_ERR_INT             BIT(7)                                      /*!< DMAW bus error interrupt, write 1 to clear */
#define MAC_INT_STA_REG_DMAW_BUS_ERR_INT_OFS         7U                                          /*!< MAC INT STA REG: DMAW_BUS_ERR_INT Bit Offset */
#define MAC_INT_STA_REG_DMAW_BUS_ERR_INT_VAL(regval)     (BIT(7) & ((uint32_t)(regval) << 7))        /*!< MAC INT STA REG: DMAW_BUS_ERR_INT Bit Value */  
#define MAC_INT_STA_REG_DMAR_BUS_ERR_INT             BIT(8)                                      /*!< DMAR bus error interrupt, write 1 to clear */
#define MAC_INT_STA_REG_DMAR_BUS_ERR_INT_OFS         8U                                          /*!< MAC INT STA REG: DMAR_BUS_ERR_INT Bit Offset */
#define MAC_INT_STA_REG_DMAR_BUS_ERR_INT_VAL(regval)     (BIT(8) & ((uint32_t)(regval) << 8))        /*!< MAC INT STA REG: DMAR_BUS_ERR_INT Bit Value */  
#define MAC_INT_STA_REG_CMB_INT                      BIT(9)                                      /*!< CMB DMAW is done, write 1 to clear */
#define MAC_INT_STA_REG_CMB_INT_OFS                  9U                                          /*!< MAC INT STA REG: CMB_INT Bit Offset */
#define MAC_INT_STA_REG_CMB_INT_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< MAC INT STA REG: CMB_INT Bit Value */  
#define MAC_INT_STA_REG_MAGIC_FRAME_INT              BIT(10)                                      /*!< magic frame is detected, write 1 to clear */
#define MAC_INT_STA_REG_MAGIC_FRAME_INT_OFS          10U                                          /*!< MAC INT STA REG: MAGIC_FRAME_INT Bit Offset */
#define MAC_INT_STA_REG_MAGIC_FRAME_INT_VAL(regval)      (BIT(10) & ((uint32_t)(regval) << 10))        /*!< MAC INT STA REG: MAGIC_FRAME_INT Bit Value */  
#define MAC_INT_STA_REG_RX_PTP_EVENT_INT             BIT(11)                                      /*!< receive a PTP event packet and upload to the host memory, write 1 to clear */
#define MAC_INT_STA_REG_RX_PTP_EVENT_INT_OFS         11U                                          /*!< MAC INT STA REG: RX_PTP_EVENT_INT Bit Offset */
#define MAC_INT_STA_REG_RX_PTP_EVENT_INT_VAL(regval)     (BIT(11) & ((uint32_t)(regval) << 11))        /*!< MAC INT STA REG: RX_PTP_EVENT_INT Bit Value */  
#define MAC_INT_STA_REG_TX_PTP_EVENT_INT             BIT(12)                                      /*!< send out a PTP event packet to PHY, write 1 to clear */
#define MAC_INT_STA_REG_TX_PTP_EVENT_INT_OFS         12U                                          /*!< MAC INT STA REG: TX_PTP_EVENT_INT Bit Offset */
#define MAC_INT_STA_REG_TX_PTP_EVENT_INT_VAL(regval)     (BIT(12) & ((uint32_t)(regval) << 12))        /*!< MAC INT STA REG: TX_PTP_EVENT_INT Bit Value */  
 
 /* ===== MAC INT_MSK_REG Register definition ===== */
#define MAC_INT_MSK_REG_INT_MASK_MASK                BITS(0,12)                                   /*!< MAC INT MSK REG: INT_MASK Bit Mask */  
#define MAC_INT_MSK_REG_INT_MASK_OFS                 0U                                          /*!< MAC INT MSK REG: INT_MASK Bit Offset */
#define MAC_INT_MSK_REG_INT_MASK(regval)             (BITS(0,12) & ((uint32_t)(regval) << 0))        /*!< MAC INT MSK REG: INT_MASK Bit Value */  
#define MAC_INT_MSK_REG_DIS_INT                      BIT(31)                                      /*!< Disable Interrupt - 1'b0: Enable: Allow Interrupt  - 1'b1: Disable: Disable Interrupt */
#define MAC_INT_MSK_REG_DIS_INT_OFS                  31U                                          /*!< MAC INT MSK REG: DIS_INT Bit Offset */
#define MAC_INT_MSK_REG_DIS_INT_VAL(regval)              (BIT(31) & ((uint32_t)(regval) << 31))        /*!< MAC INT MSK REG: DIS_INT Bit Value */  
#define MAC_INT_MSK_REG_DIS_INT_ENABLE                    0x0UL                                         /*!< ENABLE */
#define MAC_INT_MSK_REG_DIS_INT_DISABLE                   BIT(31)                                                  /*!< DISABLE */

/**
  * @brief Check the MAC int_msk_reg dis_int bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dis_int bit.
  * @retval 1 This is a valid dis_int bit.
  */
#define IS_MAC_INT_MSK_REG_DIS_INT(regval)                (\
                                          ((regval) == MAC_INT_MSK_REG_DIS_INT_ENABLE              ) || \
                                          ((regval) == MAC_INT_MSK_REG_DIS_INT_DISABLE             )  \
                                                 )

 /* ===== MAC INTR_TIMER2_REG Register definition ===== */
#define MAC_INTR_TIMER2_REG_INTR_MOD_RX_TIMER_MASK       BITS(0,15)                                   /*!< MAC INTR TIMER2 REG: INTR_MOD_RX_TIMER Bit Mask */  
#define MAC_INTR_TIMER2_REG_INTR_MOD_RX_TIMER_OFS        0U                                          /*!< MAC INTR TIMER2 REG: INTR_MOD_RX_TIMER Bit Offset */
#define MAC_INTR_TIMER2_REG_INTR_MOD_RX_TIMER(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC INTR TIMER2 REG: INTR_MOD_RX_TIMER Bit Value */  
#define MAC_INTR_TIMER2_REG_INTR_MOD_TX_TIMER_MASK       BITS(16,31)                                   /*!< MAC INTR TIMER2 REG: INTR_MOD_TX_TIMER Bit Mask */  
#define MAC_INTR_TIMER2_REG_INTR_MOD_TX_TIMER_OFS        16U                                          /*!< MAC INTR TIMER2 REG: INTR_MOD_TX_TIMER Bit Offset */
#define MAC_INTR_TIMER2_REG_INTR_MOD_TX_TIMER(regval)    (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< MAC INTR TIMER2 REG: INTR_MOD_TX_TIMER Bit Value */  
 
 /* ===== MAC RX_OK Register definition ===== */
#define MAC_RX_OK_RX_OK_MASK                   BITS(0,23)                                   /*!< MAC RX OK: RX_OK Bit Mask */  
#define MAC_RX_OK_RX_OK_OFS                    0U                                          /*!< MAC RX OK: RX_OK Bit Offset */
#define MAC_RX_OK_RX_OK(regval)                (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX OK: RX_OK Bit Value */  
 
 /* ===== MAC RX_BCAST Register definition ===== */
#define MAC_RX_BCAST_RX_BCAST_MASK                BITS(0,23)                                   /*!< MAC RX BCAST: RX_BCAST Bit Mask */  
#define MAC_RX_BCAST_RX_BCAST_OFS                 0U                                          /*!< MAC RX BCAST: RX_BCAST Bit Offset */
#define MAC_RX_BCAST_RX_BCAST(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX BCAST: RX_BCAST Bit Value */  
 
 /* ===== MAC RX_MCAST Register definition ===== */
#define MAC_RX_MCAST_RX_MCAST_MASK                BITS(0,23)                                   /*!< MAC RX MCAST: RX_MCAST Bit Mask */  
#define MAC_RX_MCAST_RX_MCAST_OFS                 0U                                          /*!< MAC RX MCAST: RX_MCAST Bit Offset */
#define MAC_RX_MCAST_RX_MCAST(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX MCAST: RX_MCAST Bit Value */  
 
 /* ===== MAC RX_PAUSE Register definition ===== */
#define MAC_RX_PAUSE_RX_PAUSE_MASK                BITS(0,23)                                   /*!< MAC RX PAUSE: RX_PAUSE Bit Mask */  
#define MAC_RX_PAUSE_RX_PAUSE_OFS                 0U                                          /*!< MAC RX PAUSE: RX_PAUSE Bit Offset */
#define MAC_RX_PAUSE_RX_PAUSE(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX PAUSE: RX_PAUSE Bit Value */  
 
 /* ===== MAC RX_LLDP Register definition ===== */
#define MAC_RX_LLDP_RX_LLDP_MASK                 BITS(0,23)                                   /*!< MAC RX LLDP: RX_LLDP Bit Mask */  
#define MAC_RX_LLDP_RX_LLDP_OFS                  0U                                          /*!< MAC RX LLDP: RX_LLDP Bit Offset */
#define MAC_RX_LLDP_RX_LLDP(regval)              (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX LLDP: RX_LLDP Bit Value */  
 
 /* ===== MAC RX_FCS_ERR Register definition ===== */
#define MAC_RX_FCS_ERR_RX_FCS_ERR_MASK              BITS(0,23)                                   /*!< MAC RX FCS ERR: RX_FCS_ERR Bit Mask */  
#define MAC_RX_FCS_ERR_RX_FCS_ERR_OFS               0U                                          /*!< MAC RX FCS ERR: RX_FCS_ERR Bit Offset */
#define MAC_RX_FCS_ERR_RX_FCS_ERR(regval)           (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX FCS ERR: RX_FCS_ERR Bit Value */  
 
 /* ===== MAC RX_LEN_ERR Register definition ===== */
#define MAC_RX_LEN_ERR_RX_LEN_ERR_MASK              BITS(0,23)                                   /*!< MAC RX LEN ERR: RX_LEN_ERR Bit Mask */  
#define MAC_RX_LEN_ERR_RX_LEN_ERR_OFS               0U                                          /*!< MAC RX LEN ERR: RX_LEN_ERR Bit Offset */
#define MAC_RX_LEN_ERR_RX_LEN_ERR(regval)           (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX LEN ERR: RX_LEN_ERR Bit Value */  
 
 /* ===== MAC RX_BYTE_CNT Register definition ===== */
#define MAC_RX_BYTE_CNT_RX_BYTE_CNT_MASK             BITS(0,31)                                   /*!< MAC RX BYTE CNT: RX_BYTE_CNT Bit Mask */  
#define MAC_RX_BYTE_CNT_RX_BYTE_CNT_OFS              0U                                          /*!< MAC RX BYTE CNT: RX_BYTE_CNT Bit Offset */
#define MAC_RX_BYTE_CNT_RX_BYTE_CNT(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC RX BYTE CNT: RX_BYTE_CNT Bit Value */  
 
 /* ===== MAC RX_RUNT Register definition ===== */
#define MAC_RX_RUNT_RX_RUNT_MASK                 BITS(0,23)                                   /*!< MAC RX RUNT: RX_RUNT Bit Mask */  
#define MAC_RX_RUNT_RX_RUNT_OFS                  0U                                          /*!< MAC RX RUNT: RX_RUNT Bit Offset */
#define MAC_RX_RUNT_RX_RUNT(regval)              (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX RUNT: RX_RUNT Bit Value */  
 
 /* ===== MAC RX_FRAGMENT Register definition ===== */
#define MAC_RX_FRAGMENT_RX_FRAGMENT_MASK             BITS(0,23)                                   /*!< MAC RX FRAGMENT: RX_FRAGMENT Bit Mask */  
#define MAC_RX_FRAGMENT_RX_FRAGMENT_OFS              0U                                          /*!< MAC RX FRAGMENT: RX_FRAGMENT Bit Offset */
#define MAC_RX_FRAGMENT_RX_FRAGMENT(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX FRAGMENT: RX_FRAGMENT Bit Value */  
 
 /* ===== MAC RX_SIZE_64 Register definition ===== */
#define MAC_RX_SIZE_64_RX_SIZE_64B_MASK             BITS(0,23)                                   /*!< MAC RX SIZE 64: RX_SIZE_64B Bit Mask */  
#define MAC_RX_SIZE_64_RX_SIZE_64B_OFS              0U                                          /*!< MAC RX SIZE 64: RX_SIZE_64B Bit Offset */
#define MAC_RX_SIZE_64_RX_SIZE_64B(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 64: RX_SIZE_64B Bit Value */  
 
 /* ===== MAC RX_SIZE_65TO127 Register definition ===== */
#define MAC_RX_SIZE_65TO127_RX_SIZE_65TO127B_MASK        BITS(0,23)                                   /*!< MAC RX SIZE 65TO127: RX_SIZE_65TO127B Bit Mask */  
#define MAC_RX_SIZE_65TO127_RX_SIZE_65TO127B_OFS         0U                                          /*!< MAC RX SIZE 65TO127: RX_SIZE_65TO127B Bit Offset */
#define MAC_RX_SIZE_65TO127_RX_SIZE_65TO127B(regval)     (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 65TO127: RX_SIZE_65TO127B Bit Value */  
 
 /* ===== MAC RX_SIZE_128TO255 Register definition ===== */
#define MAC_RX_SIZE_128TO255_RX_SIZE_128TO255B_MASK       BITS(0,23)                                   /*!< MAC RX SIZE 128TO255: RX_SIZE_128TO255B Bit Mask */  
#define MAC_RX_SIZE_128TO255_RX_SIZE_128TO255B_OFS        0U                                          /*!< MAC RX SIZE 128TO255: RX_SIZE_128TO255B Bit Offset */
#define MAC_RX_SIZE_128TO255_RX_SIZE_128TO255B(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 128TO255: RX_SIZE_128TO255B Bit Value */  
 
 /* ===== MAC RX_SIZE_256TO511 Register definition ===== */
#define MAC_RX_SIZE_256TO511_RX_SIZE_256TO511B_MASK       BITS(0,23)                                   /*!< MAC RX SIZE 256TO511: RX_SIZE_256TO511B Bit Mask */  
#define MAC_RX_SIZE_256TO511_RX_SIZE_256TO511B_OFS        0U                                          /*!< MAC RX SIZE 256TO511: RX_SIZE_256TO511B Bit Offset */
#define MAC_RX_SIZE_256TO511_RX_SIZE_256TO511B(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 256TO511: RX_SIZE_256TO511B Bit Value */  
 
 /* ===== MAC RX_SIZE_512TO1023 Register definition ===== */
#define MAC_RX_SIZE_512TO1023_RX_SIZE_512TO1023B_MASK      BITS(0,23)                                   /*!< MAC RX SIZE 512TO1023: RX_SIZE_512TO1023B Bit Mask */  
#define MAC_RX_SIZE_512TO1023_RX_SIZE_512TO1023B_OFS       0U                                          /*!< MAC RX SIZE 512TO1023: RX_SIZE_512TO1023B Bit Offset */
#define MAC_RX_SIZE_512TO1023_RX_SIZE_512TO1023B(regval)   (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 512TO1023: RX_SIZE_512TO1023B Bit Value */  
 
 /* ===== MAC RX_SIZE_1024TO1518 Register definition ===== */
#define MAC_RX_SIZE_1024TO1518_RX_SIZE_1024TO1518B_MASK     BITS(0,23)                                   /*!< MAC RX SIZE 1024TO1518: RX_SIZE_1024TO1518B Bit Mask */  
#define MAC_RX_SIZE_1024TO1518_RX_SIZE_1024TO1518B_OFS      0U                                          /*!< MAC RX SIZE 1024TO1518: RX_SIZE_1024TO1518B Bit Offset */
#define MAC_RX_SIZE_1024TO1518_RX_SIZE_1024TO1518B(regval)  (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 1024TO1518: RX_SIZE_1024TO1518B Bit Value */  
 
 /* ===== MAC RX_SIZE_1519TOMAX Register definition ===== */
#define MAC_RX_SIZE_1519TOMAX_RX_SIZE_1519TOMAX_MASK       BITS(0,23)                                   /*!< MAC RX SIZE 1519TOMAX: RX_SIZE_1519TOMAX Bit Mask */  
#define MAC_RX_SIZE_1519TOMAX_RX_SIZE_1519TOMAX_OFS        0U                                          /*!< MAC RX SIZE 1519TOMAX: RX_SIZE_1519TOMAX Bit Offset */
#define MAC_RX_SIZE_1519TOMAX_RX_SIZE_1519TOMAX(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX SIZE 1519TOMAX: RX_SIZE_1519TOMAX Bit Value */  
 
 /* ===== MAC RX_OVERSIZE Register definition ===== */
#define MAC_RX_OVERSIZE_RX_OVERSIZE_MASK             BITS(0,23)                                   /*!< MAC RX OVERSIZE: RX_OVERSIZE Bit Mask */  
#define MAC_RX_OVERSIZE_RX_OVERSIZE_OFS              0U                                          /*!< MAC RX OVERSIZE: RX_OVERSIZE Bit Offset */
#define MAC_RX_OVERSIZE_RX_OVERSIZE(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX OVERSIZE: RX_OVERSIZE Bit Value */  
 
 /* ===== MAC RX_OVERFLOW Register definition ===== */
#define MAC_RX_OVERFLOW_RX_OVERFLOW_MASK             BITS(0,15)                                   /*!< MAC RX OVERFLOW: RX_OVERFLOW Bit Mask */  
#define MAC_RX_OVERFLOW_RX_OVERFLOW_OFS              0U                                          /*!< MAC RX OVERFLOW: RX_OVERFLOW Bit Offset */
#define MAC_RX_OVERFLOW_RX_OVERFLOW(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC RX OVERFLOW: RX_OVERFLOW Bit Value */  
 
 /* ===== MAC RX_NIBBLE_ERR Register definition ===== */
#define MAC_RX_NIBBLE_ERR_RX_NIBBLE_ERR_MASK           BITS(0,23)                                   /*!< MAC RX NIBBLE ERR: RX_NIBBLE_ERR Bit Mask */  
#define MAC_RX_NIBBLE_ERR_RX_NIBBLE_ERR_OFS            0U                                          /*!< MAC RX NIBBLE ERR: RX_NIBBLE_ERR Bit Offset */
#define MAC_RX_NIBBLE_ERR_RX_NIBBLE_ERR(regval)        (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX NIBBLE ERR: RX_NIBBLE_ERR Bit Value */  
 
 /* ===== MAC RX_BCAST_BYTE_CNT Register definition ===== */
#define MAC_RX_BCAST_BYTE_CNT_RX_BCAST_BYTE_CNT_MASK       BITS(0,31)                                   /*!< MAC RX BCAST BYTE CNT: RX_BCAST_BYTE_CNT Bit Mask */  
#define MAC_RX_BCAST_BYTE_CNT_RX_BCAST_BYTE_CNT_OFS        0U                                          /*!< MAC RX BCAST BYTE CNT: RX_BCAST_BYTE_CNT Bit Offset */
#define MAC_RX_BCAST_BYTE_CNT_RX_BCAST_BYTE_CNT(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC RX BCAST BYTE CNT: RX_BCAST_BYTE_CNT Bit Value */  
 
 /* ===== MAC RX_MCAST_BYTE_CNT Register definition ===== */
#define MAC_RX_MCAST_BYTE_CNT_RX_MCAST_BYTE_CNT_MASK       BITS(0,31)                                   /*!< MAC RX MCAST BYTE CNT: RX_MCAST_BYTE_CNT Bit Mask */  
#define MAC_RX_MCAST_BYTE_CNT_RX_MCAST_BYTE_CNT_OFS        0U                                          /*!< MAC RX MCAST BYTE CNT: RX_MCAST_BYTE_CNT Bit Offset */
#define MAC_RX_MCAST_BYTE_CNT_RX_MCAST_BYTE_CNT(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC RX MCAST BYTE CNT: RX_MCAST_BYTE_CNT Bit Value */  
 
 /* ===== MAC RX_ADDR_ERR Register definition ===== */
#define MAC_RX_ADDR_ERR_RX_ADDR_ERR_MASK             BITS(0,23)                                   /*!< MAC RX ADDR ERR: RX_ADDR_ERR Bit Mask */  
#define MAC_RX_ADDR_ERR_RX_ADDR_ERR_OFS              0U                                          /*!< MAC RX ADDR ERR: RX_ADDR_ERR Bit Offset */
#define MAC_RX_ADDR_ERR_RX_ADDR_ERR(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC RX ADDR ERR: RX_ADDR_ERR Bit Value */  
 
 /* ===== MAC TX_OK Register definition ===== */
#define MAC_TX_OK_TX_OK_MASK                   BITS(0,23)                                   /*!< MAC TX OK: TX_OK Bit Mask */  
#define MAC_TX_OK_TX_OK_OFS                    0U                                          /*!< MAC TX OK: TX_OK Bit Offset */
#define MAC_TX_OK_TX_OK(regval)                (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX OK: TX_OK Bit Value */  
 
 /* ===== MAC TX_BCAST Register definition ===== */
#define MAC_TX_BCAST_TX_BCAST_MASK                BITS(0,23)                                   /*!< MAC TX BCAST: TX_BCAST Bit Mask */  
#define MAC_TX_BCAST_TX_BCAST_OFS                 0U                                          /*!< MAC TX BCAST: TX_BCAST Bit Offset */
#define MAC_TX_BCAST_TX_BCAST(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX BCAST: TX_BCAST Bit Value */  
 
 /* ===== MAC TX_MCAST Register definition ===== */
#define MAC_TX_MCAST_TX_MCAST_MASK                BITS(0,23)                                   /*!< MAC TX MCAST: TX_MCAST Bit Mask */  
#define MAC_TX_MCAST_TX_MCAST_OFS                 0U                                          /*!< MAC TX MCAST: TX_MCAST Bit Offset */
#define MAC_TX_MCAST_TX_MCAST(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX MCAST: TX_MCAST Bit Value */  
 
 /* ===== MAC TX_PAUSE Register definition ===== */
#define MAC_TX_PAUSE_TX_PAUSE_MASK                BITS(0,23)                                   /*!< MAC TX PAUSE: TX_PAUSE Bit Mask */  
#define MAC_TX_PAUSE_TX_PAUSE_OFS                 0U                                          /*!< MAC TX PAUSE: TX_PAUSE Bit Offset */
#define MAC_TX_PAUSE_TX_PAUSE(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX PAUSE: TX_PAUSE Bit Value */  
 
 /* ===== MAC TX_DEFFER Register definition ===== */
#define MAC_TX_DEFFER_TX_DEFER_MASK                BITS(0,23)                                   /*!< MAC TX DEFFER: TX_DEFER Bit Mask */  
#define MAC_TX_DEFFER_TX_DEFER_OFS                 0U                                          /*!< MAC TX DEFFER: TX_DEFER Bit Offset */
#define MAC_TX_DEFFER_TX_DEFER(regval)             (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX DEFFER: TX_DEFER Bit Value */  
 
 /* ===== MAC TX_BYTE_CNT Register definition ===== */
#define MAC_TX_BYTE_CNT_TX_BYTE_CNT_MASK             BITS(0,31)                                   /*!< MAC TX BYTE CNT: TX_BYTE_CNT Bit Mask */  
#define MAC_TX_BYTE_CNT_TX_BYTE_CNT_OFS              0U                                          /*!< MAC TX BYTE CNT: TX_BYTE_CNT Bit Offset */
#define MAC_TX_BYTE_CNT_TX_BYTE_CNT(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC TX BYTE CNT: TX_BYTE_CNT Bit Value */  
 
 /* ===== MAC TX_SIZE_64B Register definition ===== */
#define MAC_TX_SIZE_64B_TX_SIZE_64B_MASK             BITS(0,23)                                   /*!< MAC TX SIZE 64B: TX_SIZE_64B Bit Mask */  
#define MAC_TX_SIZE_64B_TX_SIZE_64B_OFS              0U                                          /*!< MAC TX SIZE 64B: TX_SIZE_64B Bit Offset */
#define MAC_TX_SIZE_64B_TX_SIZE_64B(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 64B: TX_SIZE_64B Bit Value */  
 
 /* ===== MAC TX_SIZE_65TO127 Register definition ===== */
#define MAC_TX_SIZE_65TO127_TX_SIZE_65TO127B_MASK        BITS(0,23)                                   /*!< MAC TX SIZE 65TO127: TX_SIZE_65TO127B Bit Mask */  
#define MAC_TX_SIZE_65TO127_TX_SIZE_65TO127B_OFS         0U                                          /*!< MAC TX SIZE 65TO127: TX_SIZE_65TO127B Bit Offset */
#define MAC_TX_SIZE_65TO127_TX_SIZE_65TO127B(regval)     (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 65TO127: TX_SIZE_65TO127B Bit Value */  
 
 /* ===== MAC TX_SIZE_128TO255 Register definition ===== */
#define MAC_TX_SIZE_128TO255_TX_SIZE_128TO255B_MASK       BITS(0,23)                                   /*!< MAC TX SIZE 128TO255: TX_SIZE_128TO255B Bit Mask */  
#define MAC_TX_SIZE_128TO255_TX_SIZE_128TO255B_OFS        0U                                          /*!< MAC TX SIZE 128TO255: TX_SIZE_128TO255B Bit Offset */
#define MAC_TX_SIZE_128TO255_TX_SIZE_128TO255B(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 128TO255: TX_SIZE_128TO255B Bit Value */  
 
 /* ===== MAC TX_SIZE_256TO511 Register definition ===== */
#define MAC_TX_SIZE_256TO511_TX_SIZE_256TO511B_MASK       BITS(0,23)                                   /*!< MAC TX SIZE 256TO511: TX_SIZE_256TO511B Bit Mask */  
#define MAC_TX_SIZE_256TO511_TX_SIZE_256TO511B_OFS        0U                                          /*!< MAC TX SIZE 256TO511: TX_SIZE_256TO511B Bit Offset */
#define MAC_TX_SIZE_256TO511_TX_SIZE_256TO511B(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 256TO511: TX_SIZE_256TO511B Bit Value */  
 
 /* ===== MAC TX_SIZE_512TO1023 Register definition ===== */
#define MAC_TX_SIZE_512TO1023_TX_SIZE_512TO1023B_MASK      BITS(0,23)                                   /*!< MAC TX SIZE 512TO1023: TX_SIZE_512TO1023B Bit Mask */  
#define MAC_TX_SIZE_512TO1023_TX_SIZE_512TO1023B_OFS       0U                                          /*!< MAC TX SIZE 512TO1023: TX_SIZE_512TO1023B Bit Offset */
#define MAC_TX_SIZE_512TO1023_TX_SIZE_512TO1023B(regval)   (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 512TO1023: TX_SIZE_512TO1023B Bit Value */  
 
 /* ===== MAC TX_SIZE_1024TO1518 Register definition ===== */
#define MAC_TX_SIZE_1024TO1518_TX_SIZE_1024TO1518B_MASK     BITS(0,23)                                   /*!< MAC TX SIZE 1024TO1518: TX_SIZE_1024TO1518B Bit Mask */  
#define MAC_TX_SIZE_1024TO1518_TX_SIZE_1024TO1518B_OFS      0U                                          /*!< MAC TX SIZE 1024TO1518: TX_SIZE_1024TO1518B Bit Offset */
#define MAC_TX_SIZE_1024TO1518_TX_SIZE_1024TO1518B(regval)  (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 1024TO1518: TX_SIZE_1024TO1518B Bit Value */  
 
 /* ===== MAC TX_SIZE_1519TOMAX Register definition ===== */
#define MAC_TX_SIZE_1519TOMAX_TX_SIZE_1519TOMAX_MASK       BITS(0,23)                                   /*!< MAC TX SIZE 1519TOMAX: TX_SIZE_1519TOMAX Bit Mask */  
#define MAC_TX_SIZE_1519TOMAX_TX_SIZE_1519TOMAX_OFS        0U                                          /*!< MAC TX SIZE 1519TOMAX: TX_SIZE_1519TOMAX Bit Offset */
#define MAC_TX_SIZE_1519TOMAX_TX_SIZE_1519TOMAX(regval)    (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SIZE 1519TOMAX: TX_SIZE_1519TOMAX Bit Value */  
 
 /* ===== MAC TX_SINGLE_COL Register definition ===== */
#define MAC_TX_SINGLE_COL_TX_SINGLE_COL_MASK           BITS(0,23)                                   /*!< MAC TX SINGLE COL: TX_SINGLE_COL Bit Mask */  
#define MAC_TX_SINGLE_COL_TX_SINGLE_COL_OFS            0U                                          /*!< MAC TX SINGLE COL: TX_SINGLE_COL Bit Offset */
#define MAC_TX_SINGLE_COL_TX_SINGLE_COL(regval)        (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX SINGLE COL: TX_SINGLE_COL Bit Value */  
 
 /* ===== MAC TX_MULT_COL Register definition ===== */
#define MAC_TX_MULT_COL_TX_MULT_COL_MASK             BITS(0,23)                                   /*!< MAC TX MULT COL: TX_MULT_COL Bit Mask */  
#define MAC_TX_MULT_COL_TX_MULT_COL_OFS              0U                                          /*!< MAC TX MULT COL: TX_MULT_COL Bit Offset */
#define MAC_TX_MULT_COL_TX_MULT_COL(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX MULT COL: TX_MULT_COL Bit Value */  
 
 /* ===== MAC TX_LATE_COL Register definition ===== */
#define MAC_TX_LATE_COL_TX_LATE_COL_MASK             BITS(0,23)                                   /*!< MAC TX LATE COL: TX_LATE_COL Bit Mask */  
#define MAC_TX_LATE_COL_TX_LATE_COL_OFS              0U                                          /*!< MAC TX LATE COL: TX_LATE_COL Bit Offset */
#define MAC_TX_LATE_COL_TX_LATE_COL(regval)          (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX LATE COL: TX_LATE_COL Bit Value */  
 
 /* ===== MAC TX_ABORT_COL Register definition ===== */
#define MAC_TX_ABORT_COL_TX_ABORT_COL_MASK            BITS(0,23)                                   /*!< MAC TX ABORT COL: TX_ABORT_COL Bit Mask */  
#define MAC_TX_ABORT_COL_TX_ABORT_COL_OFS             0U                                          /*!< MAC TX ABORT COL: TX_ABORT_COL Bit Offset */
#define MAC_TX_ABORT_COL_TX_ABORT_COL(regval)         (BITS(0,23) & ((uint32_t)(regval) << 0))        /*!< MAC TX ABORT COL: TX_ABORT_COL Bit Value */  
 
 /* ===== MAC TX_UNDERRUN Register definition ===== */
#define MAC_TX_UNDERRUN_TX_UNDERRUN_MASK             BITS(0,15)                                   /*!< MAC TX UNDERRUN: TX_UNDERRUN Bit Mask */  
#define MAC_TX_UNDERRUN_TX_UNDERRUN_OFS              0U                                          /*!< MAC TX UNDERRUN: TX_UNDERRUN Bit Offset */
#define MAC_TX_UNDERRUN_TX_UNDERRUN(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC TX UNDERRUN: TX_UNDERRUN Bit Value */  
 
 /* ===== MAC TX_LENGTH_ERR Register definition ===== */
#define MAC_TX_LENGTH_ERR_TX_LENGTH_ERR_MASK           BITS(0,15)                                   /*!< MAC TX LENGTH ERR: TX_LENGTH_ERR Bit Mask */  
#define MAC_TX_LENGTH_ERR_TX_LENGTH_ERR_OFS            0U                                          /*!< MAC TX LENGTH ERR: TX_LENGTH_ERR Bit Offset */
#define MAC_TX_LENGTH_ERR_TX_LENGTH_ERR(regval)        (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC TX LENGTH ERR: TX_LENGTH_ERR Bit Value */  
 
 /* ===== MAC TX_TRUNC Register definition ===== */
#define MAC_TX_TRUNC_TX_TRUNC_MASK                BITS(0,15)                                   /*!< MAC TX TRUNC: TX_TRUNC Bit Mask */  
#define MAC_TX_TRUNC_TX_TRUNC_OFS                 0U                                          /*!< MAC TX TRUNC: TX_TRUNC Bit Offset */
#define MAC_TX_TRUNC_TX_TRUNC(regval)             (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC TX TRUNC: TX_TRUNC Bit Value */  
 
 /* ===== MAC TX_BCAST_BYTE_CNT Register definition ===== */
#define MAC_TX_BCAST_BYTE_CNT_TX_BCAST_BYTE_CNT_MASK       BITS(0,31)                                   /*!< MAC TX BCAST BYTE CNT: TX_BCAST_BYTE_CNT Bit Mask */  
#define MAC_TX_BCAST_BYTE_CNT_TX_BCAST_BYTE_CNT_OFS        0U                                          /*!< MAC TX BCAST BYTE CNT: TX_BCAST_BYTE_CNT Bit Offset */
#define MAC_TX_BCAST_BYTE_CNT_TX_BCAST_BYTE_CNT(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC TX BCAST BYTE CNT: TX_BCAST_BYTE_CNT Bit Value */  
 
 /* ===== MAC TX_MCAST_BYTE_CNT Register definition ===== */
#define MAC_TX_MCAST_BYTE_CNT_TX_MCAST_BYTE_CNT_MASK       BITS(0,31)                                   /*!< MAC TX MCAST BYTE CNT: TX_MCAST_BYTE_CNT Bit Mask */  
#define MAC_TX_MCAST_BYTE_CNT_TX_MCAST_BYTE_CNT_OFS        0U                                          /*!< MAC TX MCAST BYTE CNT: TX_MCAST_BYTE_CNT Bit Offset */
#define MAC_TX_MCAST_BYTE_CNT_TX_MCAST_BYTE_CNT(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC TX MCAST BYTE CNT: TX_MCAST_BYTE_CNT Bit Value */  
 
 /* ===== MAC MDIO_CTRL_REG_1 Register definition ===== */
#define MAC_MDIO_CTRL_REG_1_MDIO_DATA_MASK               BITS(0,15)                                   /*!< MAC MDIO CTRL REG 1: MDIO_DATA Bit Mask */  
#define MAC_MDIO_CTRL_REG_1_MDIO_DATA_OFS                0U                                          /*!< MAC MDIO CTRL REG 1: MDIO_DATA Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_DATA(regval)            (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC MDIO CTRL REG 1: MDIO_DATA Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR_MASK           BITS(16,20)                                   /*!< MAC MDIO CTRL REG 1: MDIO_REG_ADDR Bit Mask */  
#define MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR_OFS            16U                                          /*!< MAC MDIO CTRL REG 1: MDIO_REG_ADDR Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_REG_ADDR(regval)        (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< MAC MDIO CTRL REG 1: MDIO_REG_ADDR Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_RD_WR                   BIT(21)                                      /*!< Select write/read mode of MDIO  - 1'b0: MDIO_Write: MDIO_Write - 1'b1: MDIO_Read: MDIO_Read  */
#define MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_OFS               21U                                          /*!< MAC MDIO CTRL REG 1: MDIO_RD_WR Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_VAL(regval)           (BIT(21) & ((uint32_t)(regval) << 21))        /*!< MAC MDIO CTRL REG 1: MDIO_RD_WR Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_WRITE             0x0UL                                     /*!< MDIO_WRITE */
#define MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_READ              BIT(21)                                                  /*!< MDIO_READ */

/**
  * @brief Check the MAC mdio_ctrl_reg_1 mdio_rd_wr bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mdio_rd_wr bit.
  * @retval 1 This is a valid mdio_rd_wr bit.
  */
#define IS_MAC_MDIO_CTRL_REG_1_MDIO_RD_WR(regval)             (\
                                       ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_WRITE          ) || \
                                       ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_RD_WR_MDIO_READ           )  \
                                                 )

#define MAC_MDIO_CTRL_REG_1_MDIO_START                   BIT(23)                                      /*!< Write 1 to initiate the MDIO operation. And this bit is self cleared after one cycle. */
#define MAC_MDIO_CTRL_REG_1_MDIO_START_OFS               23U                                          /*!< MAC MDIO CTRL REG 1: MDIO_START Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_START_VAL(regval)           (BIT(23) & ((uint32_t)(regval) << 23))        /*!< MAC MDIO CTRL REG 1: MDIO_START Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_MASK            BITS(24,26)                                   /*!< MAC MDIO CTRL REG 1: MDIO_CLK_SEL Bit Mask */  
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_OFS             24U                                          /*!< MAC MDIO CTRL REG 1: MDIO_CLK_SEL Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(regval)         (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< MAC MDIO CTRL REG 1: MDIO_CLK_SEL Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV2             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(0)                                       /*!< SYSCLK_DIV2 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV4             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(1)                                       /*!< SYSCLK_DIV4 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV8             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(2)                                       /*!< SYSCLK_DIV8 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV16             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(3)                                       /*!< SYSCLK_DIV16 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV32             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(4)                                       /*!< SYSCLK_DIV32 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV64             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(5)                                       /*!< SYSCLK_DIV64 */
#define MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV128             MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(6)                                       /*!< SYSCLK_DIV128 */

/**
  * @brief Check the MAC mdio_ctrl_reg_1 mdio_clk_sel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mdio_clk_sel bits.
  * @retval 1 This is a valid mdio_clk_sel bits.
  */
#define IS_MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL(regval)           (\
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV2         ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV4         ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV8         ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV16        ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV32        ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV64        ) || \
                                     ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV128       )  \
                                                 )

#define MAC_MDIO_CTRL_REG_1_MDIO_MODE                    BIT(28)                                      /*!< MDIO mode: - 1'b0: clause22: clause22 mode - 1'b1: clause45: clause45 mode */
#define MAC_MDIO_CTRL_REG_1_MDIO_MODE_OFS                28U                                          /*!< MAC MDIO CTRL REG 1: MDIO_MODE Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_MODE_VAL(regval)            (BIT(28) & ((uint32_t)(regval) << 28))        /*!< MAC MDIO CTRL REG 1: MDIO_MODE Bit Value */  
#define MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22                0x0UL                                     /*!< CLAUSE22 */
#define MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE45                BIT(28)                                                  /*!< CLAUSE45 */

/**
  * @brief Check the MAC mdio_ctrl_reg_1 mdio_mode bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mdio_mode bit.
  * @retval 1 This is a valid mdio_mode bit.
  */
#define IS_MAC_MDIO_CTRL_REG_1_MDIO_MODE(regval)              (\
                                        ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22            ) || \
                                        ((regval) == MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE45            )  \
                                                 )

#define MAC_MDIO_CTRL_REG_1_MDIO_POST_RD_INC             BIT(29)                                      /*!< Post read incremental transaction request */
#define MAC_MDIO_CTRL_REG_1_MDIO_POST_RD_INC_OFS         29U                                          /*!< MAC MDIO CTRL REG 1: MDIO_POST_RD_INC Bit Offset */
#define MAC_MDIO_CTRL_REG_1_MDIO_POST_RD_INC_VAL(regval)     (BIT(29) & ((uint32_t)(regval) << 29))        /*!< MAC MDIO CTRL REG 1: MDIO_POST_RD_INC Bit Value */  
 
 /* ===== MAC MDIO_CTRL_REG_2 Register definition ===== */
#define MAC_MDIO_CTRL_REG_2_EX_REG_ADDR_MASK             BITS(0,15)                                   /*!< MAC MDIO CTRL REG 2: EX_REG_ADDR Bit Mask */  
#define MAC_MDIO_CTRL_REG_2_EX_REG_ADDR_OFS              0U                                          /*!< MAC MDIO CTRL REG 2: EX_REG_ADDR Bit Offset */
#define MAC_MDIO_CTRL_REG_2_EX_REG_ADDR(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC MDIO CTRL REG 2: EX_REG_ADDR Bit Value */  
#define MAC_MDIO_CTRL_REG_2_DEVAD_MASK                   BITS(16,20)                                   /*!< MAC MDIO CTRL REG 2: DEVAD Bit Mask */  
#define MAC_MDIO_CTRL_REG_2_DEVAD_OFS                    16U                                          /*!< MAC MDIO CTRL REG 2: DEVAD Bit Offset */
#define MAC_MDIO_CTRL_REG_2_DEVAD(regval)                (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< MAC MDIO CTRL REG 2: DEVAD Bit Value */  
#define MAC_MDIO_CTRL_REG_2_PRTAD_MASK                   BITS(21,25)                                   /*!< MAC MDIO CTRL REG 2: PRTAD Bit Mask */  
#define MAC_MDIO_CTRL_REG_2_PRTAD_OFS                    21U                                          /*!< MAC MDIO CTRL REG 2: PRTAD Bit Offset */
#define MAC_MDIO_CTRL_REG_2_PRTAD(regval)                (BITS(21,25) & ((uint32_t)(regval) << 21))        /*!< MAC MDIO CTRL REG 2: PRTAD Bit Value */  
#define MAC_MDIO_CTRL_REG_2_PHY_ADDR_MASK                BITS(26,30)                                   /*!< MAC MDIO CTRL REG 2: PHY_ADDR Bit Mask */  
#define MAC_MDIO_CTRL_REG_2_PHY_ADDR_OFS                 26U                                          /*!< MAC MDIO CTRL REG 2: PHY_ADDR Bit Offset */
#define MAC_MDIO_CTRL_REG_2_PHY_ADDR(regval)             (BITS(26,30) & ((uint32_t)(regval) << 26))        /*!< MAC MDIO CTRL REG 2: PHY_ADDR Bit Value */  
 
 /* ===== MAC MDIO_STATUS_REG Register definition ===== */
#define MAC_MDIO_STATUS_REG_MDIO_READOUT_DATA            BITS(0,15)                
#define MAC_MDIO_STATUS_REG_MDIO_BUSY                    BIT(16)                                      /*!< MDIO transaction is on going, the MDIO is busy */
 
 /* ===== MAC DMA_BURST_REG Register definition ===== */
#define MAC_DMA_BURST_REG_DMAW_BURST_MASK              BITS(0,3)                                   /*!< MAC DMA BURST REG: DMAW_BURST Bit Mask */  
#define MAC_DMA_BURST_REG_DMAW_BURST_OFS               0U                                          /*!< MAC DMA BURST REG: DMAW_BURST Bit Offset */
#define MAC_DMA_BURST_REG_DMAW_BURST(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC DMA BURST REG: DMAW_BURST Bit Value */  
#define MAC_DMA_BURST_REG_DMAR_BURST_MASK              BITS(16,19)                                   /*!< MAC DMA BURST REG: DMAR_BURST Bit Mask */  
#define MAC_DMA_BURST_REG_DMAR_BURST_OFS               16U                                          /*!< MAC DMA BURST REG: DMAR_BURST Bit Offset */
#define MAC_DMA_BURST_REG_DMAR_BURST(regval)           (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< MAC DMA BURST REG: DMAR_BURST Bit Value */  
 
 /* ===== MAC WATCHDOG_REG Register definition ===== */
#define MAC_WATCHDOG_REG_WATCHDOG_TIMER_MASK          BITS(0,31)                                   /*!< MAC WATCHDOG REG: WATCHDOG_TIMER Bit Mask */  
#define MAC_WATCHDOG_REG_WATCHDOG_TIMER_OFS           0U                                          /*!< MAC WATCHDOG REG: WATCHDOG_TIMER Bit Offset */
#define MAC_WATCHDOG_REG_WATCHDOG_TIMER(regval)       (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< MAC WATCHDOG REG: WATCHDOG_TIMER Bit Value */  
 
 /* ===== MAC LOW_POWER_CTRL Register definition ===== */
#define MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN         BIT(0)                                      /*!< To enable the dynamic clock gating function - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_OFS     0U                                          /*!< MAC LOW POWER CTRL: SYSCLK_DYNAMIC_GATE_EN Bit Offset */
#define MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC LOW POWER CTRL: SYSCLK_DYNAMIC_GATE_EN Bit Value */  
#define MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_DISABLE             0x0UL                                      /*!< DISABLE */
#define MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_ENABLE             BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC low_power_ctrl sysclk_dynamic_gate_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sysclk_dynamic_gate_en bit.
  * @retval 1 This is a valid sysclk_dynamic_gate_en bit.
  */
#define IS_MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN(regval)   (\
                             ((regval) == MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_DISABLE             ) || \
                             ((regval) == MAC_LOW_POWER_CTRL_SYSCLK_DYNAMIC_GATE_EN_ENABLE              )  \
                                                 )

 /* ===== MAC XEC_STATUS Register definition ===== */
#define MAC_XEC_STATUS_XEC_IDLE                     BIT(0)                                      /*!< xec is in function idle state - 1'b0: False: False - 1'b1: True: True */
#define MAC_XEC_STATUS_XEC_IDLE_FALSE                    ((uint32_t)(0) << 0)                                            /*!< FALSE */
#define MAC_XEC_STATUS_XEC_IDLE_TRUE                     ((uint32_t)(1) << 0)                                            /*!< TRUE */

/**
  * @brief Check the MAC xec_status xec_idle bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid xec_idle bit.
  * @retval 1 This is a valid xec_idle bit.
  */
#define IS_MAC_XEC_STATUS_XEC_IDLE(regval)               (\
                                         ((regval) == MAC_XEC_STATUS_XEC_IDLE_FALSE               ) || \
                                         ((regval) == MAC_XEC_STATUS_XEC_IDLE_TRUE                )  \
                                                 )

 /* ===== MAC DELAY_SEL Register definition ===== */
#define MAC_DELAY_SEL_RXC_DELAY_SEL_MASK           BITS(0,5)                                   /*!< MAC DELAY SEL: RXC_DELAY_SEL Bit Mask */  
#define MAC_DELAY_SEL_RXC_DELAY_SEL_OFS            0U                                          /*!< MAC DELAY SEL: RXC_DELAY_SEL Bit Offset */
#define MAC_DELAY_SEL_RXC_DELAY_SEL(regval)        (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< MAC DELAY SEL: RXC_DELAY_SEL Bit Value */  
#define MAC_DELAY_SEL_TXC_DELAY_SEL_MASK           BITS(16,21)                                   /*!< MAC DELAY SEL: TXC_DELAY_SEL Bit Mask */  
#define MAC_DELAY_SEL_TXC_DELAY_SEL_OFS            16U                                          /*!< MAC DELAY SEL: TXC_DELAY_SEL Bit Offset */
#define MAC_DELAY_SEL_TXC_DELAY_SEL(regval)        (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< MAC DELAY SEL: TXC_DELAY_SEL Bit Value */  
 
 /* ===== MAC SVLAN Register definition ===== */
#define MAC_SVLAN_ID_MASK                      BITS(0,15)                                   /*!< MAC SVLAN: ID Bit Mask */  
#define MAC_SVLAN_ID_OFS                       0U                                          /*!< MAC SVLAN: ID Bit Offset */
#define MAC_SVLAN_ID(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< MAC SVLAN: ID Bit Value */  
 
 /* ===== MAC DBG_TEST_REG Register definition ===== */
#define MAC_DBG_TEST_REG_TPAUSE                       BIT(0)                                      /*!< transmit test pause frame - 1'b0: False: False - 1'b1: True: True */
#define MAC_DBG_TEST_REG_TPAUSE_OFS                   0U                                          /*!< MAC DBG TEST REG: TPAUSE Bit Offset */
#define MAC_DBG_TEST_REG_TPAUSE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC DBG TEST REG: TPAUSE Bit Value */  
#define MAC_DBG_TEST_REG_TPAUSE_FALSE                      0x0UL                                        /*!< FALSE */
#define MAC_DBG_TEST_REG_TPAUSE_TRUE                       BIT(0)                                                   /*!< TRUE */

/**
  * @brief Check the MAC dbg_test_reg tpause bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tpause bit.
  * @retval 1 This is a valid tpause bit.
  */
#define IS_MAC_DBG_TEST_REG_TPAUSE(regval)                 (\
                                           ((regval) == MAC_DBG_TEST_REG_TPAUSE_FALSE               ) || \
                                           ((regval) == MAC_DBG_TEST_REG_TPAUSE_TRUE                )  \
                                                 )

#define MAC_DBG_TEST_REG_RX_HUGEN                     BIT(1)                                      /*!< Receive frame greater than MTU size - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_DBG_TEST_REG_RX_HUGEN_OFS                 1U                                          /*!< MAC DBG TEST REG: RX_HUGEN Bit Offset */
#define MAC_DBG_TEST_REG_RX_HUGEN_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAC DBG TEST REG: RX_HUGEN Bit Value */  
#define MAC_DBG_TEST_REG_RX_HUGEN_DISABLE                  0x0UL                                        /*!< DISABLE */
#define MAC_DBG_TEST_REG_RX_HUGEN_ENABLE                   BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC dbg_test_reg rx_hugen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rx_hugen bit.
  * @retval 1 This is a valid rx_hugen bit.
  */
#define IS_MAC_DBG_TEST_REG_RX_HUGEN(regval)               (\
                                         ((regval) == MAC_DBG_TEST_REG_RX_HUGEN_DISABLE             ) || \
                                         ((regval) == MAC_DBG_TEST_REG_RX_HUGEN_ENABLE              )  \
                                                 )

#define MAC_DBG_TEST_REG_TX_HUGEN                     BIT(2)                                      /*!< Transmit frame greater than MTU size - 1'b0: Disable: Disable - 1'b1: Enable: Enable */
#define MAC_DBG_TEST_REG_TX_HUGEN_OFS                 2U                                          /*!< MAC DBG TEST REG: TX_HUGEN Bit Offset */
#define MAC_DBG_TEST_REG_TX_HUGEN_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< MAC DBG TEST REG: TX_HUGEN Bit Value */  
#define MAC_DBG_TEST_REG_TX_HUGEN_DISABLE                  0x0UL                                        /*!< DISABLE */
#define MAC_DBG_TEST_REG_TX_HUGEN_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the MAC dbg_test_reg tx_hugen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tx_hugen bit.
  * @retval 1 This is a valid tx_hugen bit.
  */
#define IS_MAC_DBG_TEST_REG_TX_HUGEN(regval)               (\
                                         ((regval) == MAC_DBG_TEST_REG_TX_HUGEN_DISABLE             ) || \
                                         ((regval) == MAC_DBG_TEST_REG_TX_HUGEN_ENABLE              )  \
                                                 )

#define MAC_DBG_TEST_REG_BACKP_PAT                    BIT(3)                                      /*!< Backpressure pattern - 1'b0:Send-55-55: only send out 55 55 - 1'b1:Send-55-d5: send out 55 d5 */
#define MAC_DBG_TEST_REG_BACKP_PAT_OFS                3U                                          /*!< MAC DBG TEST REG: BACKP_PAT Bit Offset */
#define MAC_DBG_TEST_REG_BACKP_PAT_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< MAC DBG TEST REG: BACKP_PAT Bit Value */  
#define MAC_DBG_TEST_REG_BACKP_PAT_SEND_55_55              0x0UL                                        /*!< SEND_55_55 */
#define MAC_DBG_TEST_REG_BACKP_PAT_SEND_55_D5              BIT(3)                                                   /*!< SEND_55_D5 */

/**
  * @brief Check the MAC dbg_test_reg backp_pat bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid backp_pat bit.
  * @retval 1 This is a valid backp_pat bit.
  */
#define IS_MAC_DBG_TEST_REG_BACKP_PAT(regval)              (\
                                        ((regval) == MAC_DBG_TEST_REG_BACKP_PAT_SEND_55_55          ) || \
                                        ((regval) == MAC_DBG_TEST_REG_BACKP_PAT_SEND_55_D5          )  \
                                                 )

 /* ===== MAC DBG_REG_CTRL Register definition ===== */
#define MAC_DBG_REG_CTRL_DBG_REG_ADDR_MASK            BITS(0,3)                                   /*!< MAC DBG REG CTRL: DBG_REG_ADDR Bit Mask */  
#define MAC_DBG_REG_CTRL_DBG_REG_ADDR_OFS             0U                                          /*!< MAC DBG REG CTRL: DBG_REG_ADDR Bit Offset */
#define MAC_DBG_REG_CTRL_DBG_REG_ADDR(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< MAC DBG REG CTRL: DBG_REG_ADDR Bit Value */  
 
 /* ===== MAC DEBUG Register definition ===== */
#define MAC_DEBUG_DBG                          BITS(0,31)                
 
 /* ===== MAC RXQ_DEBUG Register definition ===== */
#define MAC_RXQ_DEBUG_RXQ_DBG                      BITS(0,31)                
 
 /* ===== MAC TXQ_DEBUG Register definition ===== */
#define MAC_TXQ_DEBUG_TXQ_DBG                      BITS(0,31)                
 
 /* ===== MAC DMA_DEBUG Register definition ===== */
#define MAC_DMA_DEBUG_DMA_DBG                      BITS(0,31)                
 
 /* ===== MAC IP_VERSION Register definition ===== */
#define MAC_IP_VERSION_VERSION_NUM                  BITS(0,31)                
 
 /* ===== MAC SOFT_RESET Register definition ===== */
#define MAC_SOFT_RESET_SOFT_RST                     BIT(0)                                      /*!< software write 1 to reset the mac logic, this bit will be clear to 0 automatically by hardware itself. */
#define MAC_SOFT_RESET_SOFT_RST_OFS                 0U                                          /*!< MAC SOFT RESET: SOFT_RST Bit Offset */
#define MAC_SOFT_RESET_SOFT_RST_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC SOFT RESET: SOFT_RST Bit Value */  
#define MAC_SOFT_RESET_RST_N_MAC                    BIT(1)                                      /*!< software write 0 to reset the MAC RX and TX path, and softeare write 1 to release MAC RX nad TX path. */
#define MAC_SOFT_RESET_RST_N_MAC_OFS                1U                                          /*!< MAC SOFT RESET: RST_N_MAC Bit Offset */
#define MAC_SOFT_RESET_RST_N_MAC_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAC SOFT RESET: RST_N_MAC Bit Value */  
 
 /* ===== MAC PAD_CTRL Register definition ===== */
#define MAC_PAD_CTRL_HS_PU                        BIT(0)                                      /*!< For high speed pad,logic high to enable pull up resistor  */
#define MAC_PAD_CTRL_HS_PU_OFS                    0U                                          /*!< MAC PAD CTRL: HS_PU Bit Offset */
#define MAC_PAD_CTRL_HS_PU_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< MAC PAD CTRL: HS_PU Bit Value */  
#define MAC_PAD_CTRL_HS_PD                        BIT(1)                                      /*!< For high speed pad,logic high to enable pull down resistor  */
#define MAC_PAD_CTRL_HS_PD_OFS                    1U                                          /*!< MAC PAD CTRL: HS_PD Bit Offset */
#define MAC_PAD_CTRL_HS_PD_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< MAC PAD CTRL: HS_PD Bit Value */  
#define MAC_PAD_CTRL_HS_DS_MASK                   BITS(2,5)                                   /*!< MAC PAD CTRL: HS_DS Bit Mask */  
#define MAC_PAD_CTRL_HS_DS_OFS                    2U                                          /*!< MAC PAD CTRL: HS_DS Bit Offset */
#define MAC_PAD_CTRL_HS_DS(regval)                (BITS(2,5) & ((uint32_t)(regval) << 2))        /*!< MAC PAD CTRL: HS_DS Bit Value */  
#define MAC_PAD_CTRL_HS_ST                        BIT(6)                                      /*!< For high speed pad,logic high to enable schmitt trigger for  */
#define MAC_PAD_CTRL_HS_ST_OFS                    6U                                          /*!< MAC PAD CTRL: HS_ST Bit Offset */
#define MAC_PAD_CTRL_HS_ST_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6))        /*!< MAC PAD CTRL: HS_ST Bit Value */  
#define MAC_PAD_CTRL_HS_SPW                       BIT(7)                                      /*!< For high speed pad,power mode select, high is for 3.3V, low is for 1.8V */
#define MAC_PAD_CTRL_HS_SPW_OFS                   7U                                          /*!< MAC PAD CTRL: HS_SPW Bit Offset */
#define MAC_PAD_CTRL_HS_SPW_VAL(regval)               (BIT(7) & ((uint32_t)(regval) << 7))        /*!< MAC PAD CTRL: HS_SPW Bit Value */  
#define MAC_PAD_CTRL_LS_PU                        BIT(16)                                      /*!< For low speed pad,logic high to enable pull up resistor  */
#define MAC_PAD_CTRL_LS_PU_OFS                    16U                                          /*!< MAC PAD CTRL: LS_PU Bit Offset */
#define MAC_PAD_CTRL_LS_PU_VAL(regval)                (BIT(16) & ((uint32_t)(regval) << 16))        /*!< MAC PAD CTRL: LS_PU Bit Value */  
#define MAC_PAD_CTRL_LS_PD                        BIT(17)                                      /*!< For low speed pad,logic high to enable pull down resistor  */
#define MAC_PAD_CTRL_LS_PD_OFS                    17U                                          /*!< MAC PAD CTRL: LS_PD Bit Offset */
#define MAC_PAD_CTRL_LS_PD_VAL(regval)                (BIT(17) & ((uint32_t)(regval) << 17))        /*!< MAC PAD CTRL: LS_PD Bit Value */  
#define MAC_PAD_CTRL_LS_DS_MASK                   BITS(18,21)                                   /*!< MAC PAD CTRL: LS_DS Bit Mask */  
#define MAC_PAD_CTRL_LS_DS_OFS                    18U                                          /*!< MAC PAD CTRL: LS_DS Bit Offset */
#define MAC_PAD_CTRL_LS_DS(regval)                (BITS(18,21) & ((uint32_t)(regval) << 18))        /*!< MAC PAD CTRL: LS_DS Bit Value */  
#define MAC_PAD_CTRL_LS_ST                        BIT(22)                                      /*!< For low speed pad,logic high to enable schmitt trigger for  */
#define MAC_PAD_CTRL_LS_ST_OFS                    22U                                          /*!< MAC PAD CTRL: LS_ST Bit Offset */
#define MAC_PAD_CTRL_LS_ST_VAL(regval)                (BIT(22) & ((uint32_t)(regval) << 22))        /*!< MAC PAD CTRL: LS_ST Bit Value */  
#define MAC_PAD_CTRL_LS_SPW                       BIT(23)                                      /*!< For low speed pad,power mode select, high is for 3.3V, low is for 1.8V */
#define MAC_PAD_CTRL_LS_SPW_OFS                   23U                                          /*!< MAC PAD CTRL: LS_SPW Bit Offset */
#define MAC_PAD_CTRL_LS_SPW_VAL(regval)               (BIT(23) & ((uint32_t)(regval) << 23))        /*!< MAC PAD CTRL: LS_SPW Bit Value */  

#define REG_1588_RX_PTP_TS_0_S_OFFSET                                      0x800 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_0_NS_OFFSET                                     0x804 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_0_S_OFFSET                                      0x808 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_0_NS_OFFSET                                     0x80c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_1_S_OFFSET                                      0x810 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_1_NS_OFFSET                                     0x814 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_1_S_OFFSET                                      0x818 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_1_NS_OFFSET                                     0x81c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_2_S_OFFSET                                      0x820 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_2_NS_OFFSET                                     0x824 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_2_S_OFFSET                                      0x828 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_2_NS_OFFSET                                     0x82c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_3_S_OFFSET                                      0x830 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_3_NS_OFFSET                                     0x834 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_3_S_OFFSET                                      0x838 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_3_NS_OFFSET                                     0x83c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_4_S_OFFSET                                      0x840 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_4_NS_OFFSET                                     0x844 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_4_S_OFFSET                                      0x848 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_4_NS_OFFSET                                     0x84c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_5_S_OFFSET                                      0x850 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_5_NS_OFFSET                                     0x854 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_5_S_OFFSET                                      0x858 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_5_NS_OFFSET                                     0x85c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_6_S_OFFSET                                      0x860 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_6_NS_OFFSET                                     0x864 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_6_S_OFFSET                                      0x868 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_6_NS_OFFSET                                     0x86c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_RX_PTP_TS_7_S_OFFSET                                      0x870 /*!< The rx 1588 event packet’s timestamp in second domain, the low 32 bit of the second ( 1 bit means 1s) */
        
#define REG_1588_RX_PTP_TS_7_NS_OFFSET                                     0x874 /*!< The rx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_7_S_OFFSET                                      0x878 /*!< The tx 1588 event packet’s timestamp in second domain, the low 32 bit of the second (1 bit mans 1s) */
        
#define REG_1588_TX_PTP_TS_7_NS_OFFSET                                     0x87c /*!< The tx 1588 event packet’s timestamp in ns domain ( 1 bit means 1ns) */
        
#define REG_1588_TX_PTP_TS_UPDT_OFFSET                                     0x880 /*!< TX_PTP_TS update status handshake */
        
#define REG_1588_RTC_SH_OFFSET                                             0x884 /*!< The RTC second domain for the high 32 bit */
        
#define REG_1588_RTC_SL_OFFSET                                             0x888 /*!< The RTC second domain for the low 32 bit */
        
#define REG_1588_RTC_NS_OFFSET                                             0x88c /*!< The RTC ns domain  */
        
#define REG_1588_RTC_INC_OFFSET                                            0x890 /*!< RTC_INC_DELTA */
        
#define REG_1588_RTC_OFFSET_SH_OFFSET                                      0x894 /*!< The offset adjust for the second domain */
        
#define REG_1588_RTC_OFFSET_SL_OFFSET                                      0x898 /*!< The offset adjust for the second low 32 bit domain 1bit=1s */
        
#define REG_1588_RTC_OFFSET_NS_OFFSET                                      0x89c /*!< The offset adjust for the ns domain 1bit=1ns */
        
#define REG_1588_RTC_CTRL_OFFSET                                           0x8a0 /*!< RTC control register */
        
#define REG_1588_PTP_EN_OFFSET                                             0x8a8 /*!< PTP function enable register */
        
#define REG_1588_PPS_OUT_OFFSET                                            0x8ac /*!< PPS_OUT control register */

 /* ===== REG 1588 RX_PTP_TS_0_S Register definition ===== */
#define REG_1588_RX_PTP_TS_0_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_0_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_0_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_0_S Register definition ===== */
#define REG_1588_TX_PTP_TS_0_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_0_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_0_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_1_S Register definition ===== */
#define REG_1588_RX_PTP_TS_1_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_1_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_1_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_1_S Register definition ===== */
#define REG_1588_TX_PTP_TS_1_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_1_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_1_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_2_S Register definition ===== */
#define REG_1588_RX_PTP_TS_2_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_2_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_2_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_2_S Register definition ===== */
#define REG_1588_TX_PTP_TS_2_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_2_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_2_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_3_S Register definition ===== */
#define REG_1588_RX_PTP_TS_3_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_3_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_3_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_3_S Register definition ===== */
#define REG_1588_TX_PTP_TS_3_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_3_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_3_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_4_S Register definition ===== */
#define REG_1588_RX_PTP_TS_4_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_4_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_4_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_4_S Register definition ===== */
#define REG_1588_TX_PTP_TS_4_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_4_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_4_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_5_S Register definition ===== */
#define REG_1588_RX_PTP_TS_5_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_5_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_5_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_5_S Register definition ===== */
#define REG_1588_TX_PTP_TS_5_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_5_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_5_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_6_S Register definition ===== */
#define REG_1588_RX_PTP_TS_6_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_6_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_6_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_6_S Register definition ===== */
#define REG_1588_TX_PTP_TS_6_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_6_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_6_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_7_S Register definition ===== */
#define REG_1588_RX_PTP_TS_7_S_RX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 RX_PTP_TS_7_NS Register definition ===== */
#define REG_1588_RX_PTP_TS_7_NS_RX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_7_S Register definition ===== */
#define REG_1588_TX_PTP_TS_7_S_TX_PTP_TS_SECOND             BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_7_NS Register definition ===== */
#define REG_1588_TX_PTP_TS_7_NS_TX_PTP_TS_NS                 BITS(0,31)                
 
 /* ===== REG 1588 TX_PTP_TS_UPDT Register definition ===== */
#define REG_1588_TX_PTP_TS_UPDT_TX_PTP_TS_UPDT_MASK          BITS(0,7)                                   /*!< REG 1588 TX PTP TS UPDT: TX_PTP_TS_UPDT Bit Mask */  
#define REG_1588_TX_PTP_TS_UPDT_TX_PTP_TS_UPDT_OFS           0U                                          /*!< REG 1588 TX PTP TS UPDT: TX_PTP_TS_UPDT Bit Offset */
#define REG_1588_TX_PTP_TS_UPDT_TX_PTP_TS_UPDT(regval)       (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< REG 1588 TX PTP TS UPDT: TX_PTP_TS_UPDT Bit Value */  
 
 /* ===== REG 1588 RTC_SH Register definition ===== */
#define REG_1588_RTC_SH_RTC_SEND_HI                  BITS(0,15)                
 
 /* ===== REG 1588 RTC_SL Register definition ===== */
#define REG_1588_RTC_SL_RTC_SEND_LO                  BITS(0,31)                
 
 /* ===== REG 1588 RTC_NS Register definition ===== */
#define REG_1588_RTC_NS_RTC_NS                       BITS(0,31)                
 
 /* ===== REG 1588 RTC_INC Register definition ===== */
#define REG_1588_RTC_INC_DELTA_MASK                   BITS(0,25)                                   /*!< REG 1588 RTC INC: DELTA Bit Mask */  
#define REG_1588_RTC_INC_DELTA_OFS                    0U                                          /*!< REG 1588 RTC INC: DELTA Bit Offset */
#define REG_1588_RTC_INC_DELTA(regval)                (BITS(0,25) & ((uint32_t)(regval) << 0))        /*!< REG 1588 RTC INC: DELTA Bit Value */  
 
 /* ===== REG 1588 RTC_OFFSET_SH Register definition ===== */
#define REG_1588_RTC_OFFSET_SH_RTC_OFFSET_SECOND_HI_MASK    BITS(0,16)                                   /*!< REG 1588 RTC OFFSET SH: RTC_OFFSET_SECOND_HI Bit Mask */  
#define REG_1588_RTC_OFFSET_SH_RTC_OFFSET_SECOND_HI_OFS     0U                                          /*!< REG 1588 RTC OFFSET SH: RTC_OFFSET_SECOND_HI Bit Offset */
#define REG_1588_RTC_OFFSET_SH_RTC_OFFSET_SECOND_HI(regval) (BITS(0,16) & ((uint32_t)(regval) << 0))        /*!< REG 1588 RTC OFFSET SH: RTC_OFFSET_SECOND_HI Bit Value */  
 
 /* ===== REG 1588 RTC_OFFSET_SL Register definition ===== */
#define REG_1588_RTC_OFFSET_SL_RTC_OFFSET_SECOND_LOW_MASK    BITS(0,31)                                   /*!< REG 1588 RTC OFFSET SL: RTC_OFFSET_SECOND_LOW Bit Mask */  
#define REG_1588_RTC_OFFSET_SL_RTC_OFFSET_SECOND_LOW_OFS     0U                                          /*!< REG 1588 RTC OFFSET SL: RTC_OFFSET_SECOND_LOW Bit Offset */
#define REG_1588_RTC_OFFSET_SL_RTC_OFFSET_SECOND_LOW(regval) (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< REG 1588 RTC OFFSET SL: RTC_OFFSET_SECOND_LOW Bit Value */  
 
 /* ===== REG 1588 RTC_OFFSET_NS Register definition ===== */
#define REG_1588_RTC_OFFSET_NS_RTC_OFFSET_NS_MASK           BITS(0,31)                                   /*!< REG 1588 RTC OFFSET NS: RTC_OFFSET_NS Bit Mask */  
#define REG_1588_RTC_OFFSET_NS_RTC_OFFSET_NS_OFS            0U                                          /*!< REG 1588 RTC OFFSET NS: RTC_OFFSET_NS Bit Offset */
#define REG_1588_RTC_OFFSET_NS_RTC_OFFSET_NS(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< REG 1588 RTC OFFSET NS: RTC_OFFSET_NS Bit Value */  
 
 /* ===== REG 1588 RTC_CTRL Register definition ===== */
#define REG_1588_RTC_CTRL_RTC_OFFSET_LOAD              BIT(0)                                      /*!< Write 1 to load the offset cancel,Hw will clear it to 0 automatically */
#define REG_1588_RTC_CTRL_RTC_OFFSET_LOAD_OFS          0U                                          /*!< REG 1588 RTC CTRL: RTC_OFFSET_LOAD Bit Offset */
#define REG_1588_RTC_CTRL_RTC_OFFSET_LOAD_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< REG 1588 RTC CTRL: RTC_OFFSET_LOAD Bit Value */  
#define REG_1588_RTC_CTRL_RTC_RESET                    BIT(1)                                      /*!< Write 1 to reset the RTC to all 0,Hw will clear it to 0 automatically */
#define REG_1588_RTC_CTRL_RTC_RESET_OFS                1U                                          /*!< REG 1588 RTC CTRL: RTC_RESET Bit Offset */
#define REG_1588_RTC_CTRL_RTC_RESET_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< REG 1588 RTC CTRL: RTC_RESET Bit Value */  
#define REG_1588_RTC_CTRL_RTC_PRELOAD                  BIT(2)                                      /*!< Write 1 to preload the value in the RTC_OFFSET reg to the RTC when initialization */
#define REG_1588_RTC_CTRL_RTC_PRELOAD_OFS              2U                                          /*!< REG 1588 RTC CTRL: RTC_PRELOAD Bit Offset */
#define REG_1588_RTC_CTRL_RTC_PRELOAD_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< REG 1588 RTC CTRL: RTC_PRELOAD Bit Value */  
 
 /* ===== REG 1588 PTP_EN Register definition ===== */
#define REG_1588_PTP_EN_PTP_EN                       BIT(0)                                      /*!< To enable the PTP function - 1'b0: disable: Disable - 1'b1: enable: Enable */
#define REG_1588_PTP_EN_PTP_EN_OFS                   0U                                          /*!< REG 1588 PTP EN: PTP_EN Bit Offset */
#define REG_1588_PTP_EN_PTP_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< REG 1588 PTP EN: PTP_EN Bit Value */  
#define REG_1588_PTP_EN_PTP_EN_DISABLE                    0x0UL                                              /*!< DISABLE */
#define REG_1588_PTP_EN_PTP_EN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the REG_1588 ptp_en ptp_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ptp_en bit.
  * @retval 1 This is a valid ptp_en bit.
  */
#define IS_REG_1588_PTP_EN_PTP_EN(regval)                 (\
                                           ((regval) == REG_1588_PTP_EN_PTP_EN_DISABLE             ) || \
                                           ((regval) == REG_1588_PTP_EN_PTP_EN_ENABLE              )  \
                                                 )

 /* ===== REG 1588 PPS_OUT Register definition ===== */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_MASK    BITS(0,2)                                   /*!< REG 1588 PPS OUT: PPS_IN_OUT_PULSE_CTRL Bit Mask */  
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_OFS     0U                                          /*!< REG 1588 PPS OUT: PPS_IN_OUT_PULSE_CTRL Bit Offset */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(regval) (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< REG 1588 PPS OUT: PPS_IN_OUT_PULSE_CTRL Bit Value */  
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_P5S_L_P5S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(0)                                               /*!< H_P5S_L_P5S */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_1S_L_1S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(1)                                               /*!< H_1S_L_1S */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_2S_L_2S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(2)                                               /*!< H_2S_L_2S */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_4S_L_4S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(3)                                               /*!< H_4S_L_4S */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_8S_L_8S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(4)                                               /*!< H_8S_L_8S */
#define REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_16S_L_16S             REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(5)                                               /*!< H_16S_L_16S */

/**
  * @brief Check the REG_1588 pps_out pps_in_out_pulse_ctrl bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid pps_in_out_pulse_ctrl bits.
  * @retval 1 This is a valid pps_in_out_pulse_ctrl bits.
  */
#define IS_REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL(regval)   (\
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_P5S_L_P5S         ) || \
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_1S_L_1S           ) || \
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_2S_L_2S           ) || \
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_4S_L_4S           ) || \
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_8S_L_8S           ) || \
                             ((regval) == REG_1588_PPS_OUT_PPS_IN_OUT_PULSE_CTRL_H_16S_L_16S         )  \
                                                 )

#define REG_1588_PPS_OUT_MODE_MASK                    BITS(3,4)                                   /*!< REG 1588 PPS OUT: MODE Bit Mask */  
#define REG_1588_PPS_OUT_MODE_OFS                     3U                                          /*!< REG 1588 PPS OUT: MODE Bit Offset */
#define REG_1588_PPS_OUT_MODE(regval)                 (BITS(3,4) & ((uint32_t)(regval) << 3))        /*!< REG 1588 PPS OUT: MODE Bit Value */  
#define REG_1588_PPS_OUT_MODE_OUTPUT_LOW                   REG_1588_PPS_OUT_MODE(0)                                               /*!< OUTPUT_LOW */
#define REG_1588_PPS_OUT_MODE_OUTPUT_HIGH                  REG_1588_PPS_OUT_MODE(1)                                               /*!< OUTPUT_HIGH */
#define REG_1588_PPS_OUT_MODE_OUTPUT_SQUARE_WAVE             REG_1588_PPS_OUT_MODE(2)                                               /*!< OUTPUT_SQUARE_WAVE */

/**
  * @brief Check the REG_1588 pps_out mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_REG_1588_PPS_OUT_MODE(regval)                   (\
                                             ((regval) == REG_1588_PPS_OUT_MODE_OUTPUT_LOW          ) || \
                                             ((regval) == REG_1588_PPS_OUT_MODE_OUTPUT_HIGH         ) || \
                                             ((regval) == REG_1588_PPS_OUT_MODE_OUTPUT_SQUARE_WAVE  )  \
                                                 )

/**
  * @brief  Enables MAC Function.
  * @param  HANDLE XEC handle
  * @param FUNCTION specifies the MAC function to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *     @arg MAC_CTRL_REG_TXEN:  MAC transmit function
  *     @arg MAC_CTRL_REG_RXEN: MAC receive function
  *     @arg MAC_CTRL_REG_TXFC: Transmit flow control function
  *     @arg MAC_CTRL_REG_RXFC: Receive flow control function
  *     @arg MAC_CTRL_REG_LP_EN: MAC internal loop function
  *     @arg MAC_CTRL_REG_CRCE: Instruc MAC to attach CRC for the Tx packet function
  *     @arg MAC_CTRL_REG_FULL_DUPLEX: Full-duplex mode
  *     @arg MAC_CTRL_REG_FLCHK: Length check function
  *     @arg MAC_CTRL_REG_VLAN_STRIP: remove VLAN Tag automatically function
  *     @arg MAC_CTRL_REG_PROM_MODE: Promiscuous mode Function
  *     @arg MAC_CTRL_REG_TX_IP_SUM_EN:  Hardware to offload the IP checksum Function
  *     @arg MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN: Hardware to offload the TCP and ICMP checksum Function
  *     @arg MAC_CTRL_REG_TX_UDP_SUM_EN: Hardware to offload the UDP checksum Function
  *     @arg MAC_CTRL_REG_TX_PARSER_EN: Whether to do TX packet parser Function
  *     @arg MAC_CTRL_REG_RX_CHKSUM_EN: RX checksum Function
  *     @arg MAC_CTRL_REG_MULTI_ALL:  All multi-cast destination address is legal Function
  *     @arg MAC_CTRL_REG_RX_HASH_EN: The multi-cast destination address which hit hash table is legel Function
  *     @arg MAC_CTRL_REG_BROAD_EN: Upload all broadcast frame without error to system Function
  *     @arg MAC_CTRL_REG_DEBUG_MODE: Upload all received frame to system for debug Function
  *     @arg MAC_CTRL_REG_MAGIC_FRAME_EN: Magic frame detect Function
  */
#define __HAL_MAC_CONTROL_ENABLE(HANDLE, FUNCTION) ((HANDLE)->reg->CTRL_REG |= (FUNCTION))

/**
  * @brief Disable MAC Function.
  * @param  HANDLE XEC handle
  * @param FUNCTION specifies the MAC function to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *     @arg MAC_CTRL_REG_TXEN:  MAC transmit function
  *     @arg MAC_CTRL_REG_RXEN: MAC receive function
  *     @arg MAC_CTRL_REG_TXFC: Transmit flow control function
  *     @arg MAC_CTRL_REG_RXFC: Receive flow control function
  *     @arg MAC_CTRL_REG_LP_EN: MAC internal loop function
  *     @arg MAC_CTRL_REG_CRCE: Instruc MAC to attach CRC for the Tx packet function
  *     @arg MAC_CTRL_REG_FULL_DUPLEX: Full-duplex mode
  *     @arg MAC_CTRL_REG_FLCHK: Length check function
  *     @arg MAC_CTRL_REG_VLAN_STRIP: remove VLAN Tag automatically function
  *     @arg MAC_CTRL_REG_PROM_MODE: Promiscuous mode Function
  *     @arg MAC_CTRL_REG_TX_IP_SUM_EN:  Hardware to offload the IP checksum Function
  *     @arg MAC_CTRL_REG_TX_TCP_ICMP_SUM_EN: Hardware to offload the TCP and ICMP checksum Function
  *     @arg MAC_CTRL_REG_TX_UDP_SUM_EN: Hardware to offload the UDP checksum Function
  *     @arg MAC_CTRL_REG_TX_PARSER_EN: Whether to do TX packet parser Function
  *     @arg MAC_CTRL_REG_RX_CHKSUM_EN: RX checksum Function
  *     @arg MAC_CTRL_REG_MULTI_ALL:  All multi-cast destination address is legal Function
  *     @arg MAC_CTRL_REG_RX_HASH_EN: The multi-cast destination address which hit hash table is legel Function
  *     @arg MAC_CTRL_REG_BROAD_EN: Upload all broadcast frame without error to system Function
  *     @arg MAC_CTRL_REG_DEBUG_MODE: Upload all received frame to system for debug Function
  *     @arg MAC_CTRL_REG_SYS_CLK_IS_125_TRUE:  Indicate sys_clk is 125MHz
  *     @arg MAC_CTRL_REG_SYS_CLK_IS_25_TRUE:  Indicate sys_clk is 25MHz
  *     @arg MAC_CTRL_REG_RMII_MODE_RMII_MASTER_MODE:  Indicate RMII working in master mode
  *     @arg MAC_CTRL_REG_MAGIC_FRAME_EN: Magic frame detect Function
  */
#define __HAL_MAC_CONTROL_DISABLE(HANDLE, FUNCTION) ((HANDLE)->reg->CTRL_REG &= ~(FUNCTION))

/**
  * @brief  Set the MAC configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  macconf pointer to a ETH_MACConfigTypeDef structure that contains
  *         the configuration of the MAC. 
  */
void eth_set_mac_config(XEC_HandleTypeDef *heth,  ETH_MACConfigTypeDef *macconf);

/**
  * @brief  Set the DMA configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  dmaconf pointer to a ETH_DMAConfigTypeDef structure that contains
  *         the configuration of the MAC DMA. 
  */
void eth_set_dma_config(XEC_HandleTypeDef *heth, ETH_DMAConfigTypeDef *dmaconf);

/**
  * @brief  MAC & DMA Configure
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_macdma_config(XEC_HandleTypeDef  *heth); 

/**
  * @brief  Transmit Packet Description Ring Init
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_dma_tx_desc_list_init(XEC_HandleTypeDef *heth); 

/**
  * @brief  Receive Free & Return Description Ring Init
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void eth_dma_rx_desc_list_init(XEC_HandleTypeDef *heth);

/**
  * @brief  Transmit Packet Property Configure
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  TPDConfig pointer to a XEC_TPDConfigTypeDef structure that contains
  *         the configuration information for Tx Packet
  */
void eth_dma_tx_packet_property_config(XEC_HandleTypeDef *heth, XEC_TPDConfigTypeDef *TPDConfig);

/**
  * @brief  Configure the transmit packet buffer address.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  lo_addr low 32-bit buffer start address for the transmit packet
  * @param  hi_addr high 32-bit buffer start address for the transmit packet
  */
void eth_dma_tx_packet_addr_config(XEC_HandleTypeDef *heth, uint32_t lo_addr, uint32_t hi_addr);

/**
  * @brief  CMB configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  */
void eth_cmb_config(XEC_HandleTypeDef *heth);

/**
  * @brief  Set the CMB configuration. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module  
  */
void eth_set_cmb(XEC_HandleTypeDef *heth);

/**
  * @brief  Set the value for MAC CMB reg. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  cmb pointer to a CMB_Typdef structure that contains
  *         the configuration of the CMB. 
  */
void set_cmb_config(XEC_HandleTypeDef *heth, CMB_Typdef *cmb);

/**
  * @brief  Initiate ETH 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module  
  */
void eth_init(XEC_HandleTypeDef *heth);

/**
  * @brief  Sends an Ethernet frame.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  FrameLength Amount of data to be sent
  */
void xec_tx_packet(XEC_HandleTypeDef *heth, uint32_t FrameLength);

/**
  * @brief  get the buffer start address for the transmit packet.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @return the buffer start address
  */
uint8_t * xec_get_current_tx_buffer(XEC_HandleTypeDef *heth);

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
uint32_t xec_check_received_frame(XEC_HandleTypeDef *heth, FrameTypeDef* frame);

/**
  * @brief  receive Ethernet frame.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  *
  * @return Frame status struct
  */
FrameTypeDef xec_rx_packet(XEC_HandleTypeDef *heth);

/**
  * @brief  hash table set for MAC address filter .
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  mac_addr point to the MAC address buffer
  */
void eth_mac_addr_fileter(XEC_HandleTypeDef *heth, uint8_t * mac_addr);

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
void xec_mac_it_mask(XEC_HandleTypeDef *heth, uint32_t it_mask);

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
void xec_mac_it_enable(XEC_HandleTypeDef *heth, uint32_t it);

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
FlagStatus xec_mac_get_it_status(XEC_HandleTypeDef *heth, uint32_t XEC_IT);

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
void xec_mac_clear_it_status(XEC_HandleTypeDef *heth, uint32_t XEC_IT);

/**
  * @brief  set unicast station address.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_set_unicast_addr(XEC_HandleTypeDef *heth);

/**
  * @brief  soft reset SRAM pointer when the SRAM configure is changed.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_soft_reset_sram(XEC_HandleTypeDef *heth);

/**
  * @brief  Set the rx & tx delay line when working in RGMII mode. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  rx_delay rx delay line 
  * @param  tx_delay tx delay line 
  */
void xec_delay_sel(XEC_HandleTypeDef *heth, uint32_t rx_delay, uint32_t tx_delay);

/**
  * @brief  back-off control on collision when work in half-duplex mode. 
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  num rx delay line 
  * @param  status ENABLE or DISABLE 
  */
void xec_half_duplex_ctrl(XEC_HandleTypeDef *heth, uint32_t num, ControlStatus status);

/**
  * @brief  back to back Tx & Rx packet gap configuration
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  tx_ipg Minimum back to back Tx packet gap 
  * @param  rx_ipg Minimum requirement for the back to back Rx franes gap  
  */
void xec_set_packet_gap(XEC_HandleTypeDef *heth, uint32_t tx_ipg, uint32_t rx_ipg);

/**
  * @brief  configure the SVLAN ID
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for ETHERNET module 
  * @param  id support 88a8, 9100, 9200, 9300, ...  
  */
void xec_set_svlan_id(XEC_HandleTypeDef *heth, uint16_t id);

/**
  * @brief  Delay assert the rx_pkt_it.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  dly_cnt delay cycle counter, the cycle is 2us
  */
void xec_rx_pkt_it_delay_assert(XEC_HandleTypeDef *heth, uint16_t dly_cnt);

/**
  * @brief  Delay assert the tx_pkt_it.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  dly_cnt delay cycle counter, the cycle is 2us
  */
void xec_tx_pkt_it_delay_assert(XEC_HandleTypeDef *heth, uint16_t dly_cnt);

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
uint32_t xec_get_package_number(XEC_HandleTypeDef *heth, uint8_t type);

/**
  * @brief  Soft reset mac logic.
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  */
void xec_mac_soft_reset(XEC_HandleTypeDef *heth);

/* MDIO Interface Operation*/
/**
  * @brief get the MDIO busy status
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  *
  * @retval SET MDOI is in busy status
  * @retval RESET MDOI is in free
  */
FlagStatus xec_mdio_busy_status(XEC_HandleTypeDef *heth);

/**
  * @brief Initial MDIO
  *
  * @param  heth pointer to a XEC_HandleTypeDef structure that contains
  *         the configuration information for XEC module
  * @param  mdio pointer to a XEC_MdioPhyInitTypeDef structure that contains
  *         the configuration information for XEC MDIO module
  */
void xec_mdio_init(XEC_HandleTypeDef *heth, XEC_MdioPhyInitTypeDef * mdio);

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
ErrStatus xec_phy_write(XEC_HandleTypeDef *heth, uint32_t reg_addr, uint16_t data, uint32_t mode);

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
uint16_t xec_phy_read(XEC_HandleTypeDef *heth, uint32_t reg_addr, uint32_t mode);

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
ErrStatus xec_phy_post_read(XEC_HandleTypeDef *heth,  uint32_t start_addr, uint16_t* buffer, uint32_t Length);

#ifdef __cplusplus
}
#endif

#endif
/* _t0_XEC_H */
