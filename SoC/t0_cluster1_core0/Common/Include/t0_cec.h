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

#ifndef _T0_CEC_H_
#define _T0_CEC_H_
/*!
 * @file     t0_cec.h
 * @brief    This file contains all the functions prototypes for the cec firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/* CEC_Initiator_Position   CEC Initiator logical address position in message header */
#define CEC_INITIATOR_LSB_POS           ((uint32_t) 4U)

/* CEC_Tolerance CEC Receiver Tolerance */
#define CEC_STANDARD_TOLERANCE             ((uint32_t)0x00000000U)
#define CEC_EXTENDED_TOLERANCE             ((uint32_t)CEC_RF_CEC_CFGR_RXTOL_EXTENDED_TOLERANCE)

/* CEC_BRERxStop CEC Reception Stop on Error */
#define CEC_NO_RX_STOP_ON_BRE             ((uint32_t)0x00000000U)
#define CEC_RX_STOP_ON_BRE                ((uint32_t)CEC_RF_CEC_CFGR_BRESTP_ENABLE)

/* CEC_BREErrorBitGen  CEC Error Bit Generation if Bit Rise Error reported */
#define CEC_BRE_ERRORBIT_NO_GENERATION     ((uint32_t)0x00000000U)
#define CEC_BRE_ERRORBIT_GENERATION        ((uint32_t)CEC_RF_CEC_CFGR_BREGEN_ENABLE)

/* CEC_LBPEErrorBitGen  CEC Error Bit Generation if Long Bit Period Error reported */
#define CEC_LBPE_ERRORBIT_NO_GENERATION     ((uint32_t)0x00000000U)
#define CEC_LBPE_ERRORBIT_GENERATION        ((uint32_t)CEC_RF_CEC_CFGR_LBPEGEN_ENABLE)

/* CEC_BroadCastMsgErrorBitGen  CEC Error Bit Generation on Broadcast message */
#define CEC_BROADCASTERROR_ERRORBIT_GENERATION     ((uint32_t)0x00000000U)
#define CEC_BROADCASTERROR_NO_ERRORBIT_GENERATION  ((uint32_t)CEC_RF_CEC_CFGR_BRDNOGEN_ERROR_BIT)

/* CEC_SFT_Option     CEC Signal Free Time start option */
#define CEC_SFT_START_ON_TXSOM           ((uint32_t)0x00000000U)
#define CEC_SFT_START_ON_TX_RX_END       ((uint32_t)CEC_RF_CEC_CFGR_SFTOP_ENABLE)

/* CEC_Listening_Mode    CEC Listening mode option */
#define CEC_REDUCED_LISTENING_MODE          ((uint32_t)0x00000000U)
#define CEC_FULL_LISTENING_MODE             ((uint32_t)CEC_RF_CEC_CFGR_LSTN_ENABLE)

/* CEC_OAR_Position   CEC Device Own Address position in CEC CFGR register */
#define CEC_CFGR_OAR_LSB_POS            ((uint32_t) 16U)

/* CEC_Initiator_Position   CEC Initiator logical address position in message header */
#define CEC_INITIATOR_LSB_POS           ((uint32_t) 4U)

/* CEC_Signal_Free_Time  CEC Signal Free Time setting parameter */
#define CEC_DEFAULT_SFT                    ((uint32_t)0x00000000U)
#define CEC_0_5_BITPERIOD_SFT              ((uint32_t)0x00000001U)
#define CEC_1_5_BITPERIOD_SFT              ((uint32_t)0x00000002U)
#define CEC_2_5_BITPERIOD_SFT              ((uint32_t)0x00000003U)
#define CEC_3_5_BITPERIOD_SFT              ((uint32_t)0x00000004U)
#define CEC_4_5_BITPERIOD_SFT              ((uint32_t)0x00000005U)
#define CEC_5_5_BITPERIOD_SFT              ((uint32_t)0x00000006U)
#define CEC_6_5_BITPERIOD_SFT              ((uint32_t)0x00000007U)

/* CEC_OWN_ADDRESS   CEC Own Address */
#define CEC_OWN_ADDRESS_NONE           ((uint16_t) 0x0000U)   /* Reset value */
#define CEC_OWN_ADDRESS_0              ((uint16_t) 0x0001U)   /* Logical Address 0 */
#define CEC_OWN_ADDRESS_1              ((uint16_t) 0x0002U)   /* Logical Address 1 */
#define CEC_OWN_ADDRESS_2              ((uint16_t) 0x0004U)   /* Logical Address 2 */
#define CEC_OWN_ADDRESS_3              ((uint16_t) 0x0008U)   /* Logical Address 3 */
#define CEC_OWN_ADDRESS_4              ((uint16_t) 0x0010U)   /* Logical Address 4 */
#define CEC_OWN_ADDRESS_5              ((uint16_t) 0x0020U)   /* Logical Address 5 */
#define CEC_OWN_ADDRESS_6              ((uint16_t) 0x0040U)   /* Logical Address 6 */
#define CEC_OWN_ADDRESS_7              ((uint16_t) 0x0080U)   /* Logical Address 7 */
#define CEC_OWN_ADDRESS_8              ((uint16_t) 0x0100U)   /* Logical Address 9 */
#define CEC_OWN_ADDRESS_9              ((uint16_t) 0x0200U)   /* Logical Address 10 */
#define CEC_OWN_ADDRESS_10             ((uint16_t) 0x0400U)   /* Logical Address 11 */
#define CEC_OWN_ADDRESS_11             ((uint16_t) 0x0800U)   /* Logical Address 12 */
#define CEC_OWN_ADDRESS_12             ((uint16_t) 0x1000U)   /* Logical Address 13 */
#define CEC_OWN_ADDRESS_13             ((uint16_t) 0x2000U)   /* Logical Address 14 */
#define CEC_OWN_ADDRESS_14             ((uint16_t) 0x4000U)   /* Logical Address 15 */

/* CEC_Interrupts_Definitions  CEC Interrupts definition */
#define CEC_IT_TXACKE                   CEC_RF_CEC_IER_TXACKIE
#define CEC_IT_TXERR                    CEC_RF_CEC_IER_TXERRIE
#define CEC_IT_TXUDR                    CEC_RF_CEC_IER_TXUDRIE
#define CEC_IT_TXEND                    CEC_RF_CEC_IER_TXENDIE
#define CEC_IT_TXBR                     CEC_RF_CEC_IER_TXBRIE
#define CEC_IT_ARBLST                   CEC_RF_CEC_IER_ARBLSTIE
#define CEC_IT_RXACKE                   CEC_RF_CEC_IER_RXACKIE
#define CEC_IT_LBPE                     CEC_RF_CEC_IER_LBPEIE
#define CEC_IT_SBPE                     CEC_RF_CEC_IER_SBPEIE
#define CEC_IT_BRE                      CEC_RF_CEC_IER_BREIE
#define CEC_IT_RXOVR                    CEC_RF_CEC_IER_RXOVRIE
#define CEC_IT_RXEND                    CEC_RF_CEC_IER_RXENDIE
#define CEC_IT_RXBR                     CEC_RF_CEC_IER_RXBRIE

/* CEC_IER_ALL_RX CEC all RX errors interrupts enabling flag */
#define CEC_IER_RX_ALL_ERR              ((uint32_t)CEC_RF_CEC_IER_RXACKIE|CEC_RF_CEC_IER_LBPEIE|CEC_RF_CEC_IER_SBPEIE|CEC_RF_CEC_IER_BREIE|CEC_RF_CEC_IER_RXOVRIE)

/* CEC_IER_ALL_TX CEC all TX errors interrupts enabling flag */

#define CEC_IER_TX_ALL_ERR              ((uint32_t)CEC_RF_CEC_IER_TXACKIE|CEC_RF_CEC_IER_TXERRIE|CEC_RF_CEC_IER_TXUDRIE|CEC_RF_CEC_IER_ARBLSTIE)

/**
  * @brief CEC Init Structure definition
  */
typedef struct
{
    uint32_t SignalFreeTime;               /*!< Set SFT field, specifies the Signal Free Time.
                                                It can be one of @ref CEC_Signal_Free_Time
                                                and belongs to the set {0,...,7} where
                                                0x0 is the default configuration
                                                else means 0.5 + (SignalFreeTime - 1) nominal data bit periods */
    uint32_t Tolerance;                    /*!< Set RXTOL bit, specifies the tolerance accepted on the received waveforms,
                                                it can be a value of @ref CEC_Tolerance : it is either CEC_STANDARD_TOLERANCE
                                                or CEC_EXTENDED_TOLERANCE */
    uint32_t BRERxStop;                    /*!< Set BRESTP bit @ref CEC_BRERxStop : specifies whether or not a Bit Rising Error stops the reception.
                                                CEC_NO_RX_STOP_ON_BRE: reception is not stopped.
                                                CEC_RX_STOP_ON_BRE:    reception is stopped. */
    uint32_t BREErrorBitGen;               /*!< Set BREGEN bit @ref CEC_BREErrorBitGen : specifies whether or not an Error-Bit is generated on the
                                                CEC line upon Bit Rising Error detection.
                                                CEC_BRE_ERRORBIT_NO_GENERATION: no error-bit generation.
                                                CEC_BRE_ERRORBIT_GENERATION:    error-bit generation if BRESTP is set. */
    uint32_t LBPEErrorBitGen;              /*!< Set LBPEGEN bit @ref CEC_LBPEErrorBitGen : specifies whether or not an Error-Bit is generated on the
                                                CEC line upon Long Bit Period Error detection.
                                                CEC_LBPE_ERRORBIT_NO_GENERATION:  no error-bit generation.
                                                CEC_LBPE_ERRORBIT_GENERATION:     error-bit generation. */
    uint32_t BroadcastMsgNoErrorBitGen;    /*!< Set BRDNOGEN bit @ref CEC_BroadCastMsgErrorBitGen : allows to avoid an Error-Bit generation on the CEC line
                                                upon an error detected on a broadcast message.
                                                It supersedes BREGEN and LBPEGEN bits for a broadcast message error handling. It can take two values:
                                                1) CEC_BROADCASTERROR_ERRORBIT_GENERATION.
                                                    a) BRE detection: error-bit generation on the CEC line if BRESTP=CEC_RX_STOP_ON_BRE
                                                        and BREGEN=CEC_BRE_ERRORBIT_NO_GENERATION.
                                                    b) LBPE detection: error-bit generation on the CEC line
                                                        if LBPGEN=CEC_LBPE_ERRORBIT_NO_GENERATION.
                                                2) CEC_BROADCASTERROR_NO_ERRORBIT_GENERATION.
                                                    no error-bit generation in case neither a) nor b) are satisfied. Additionally,
                                                    there is no error-bit generation in case of Short Bit Period Error detection in
                                                    a broadcast message while LSTN bit is set. */
    uint32_t SignalFreeTimeOption;         /*!< Set SFTOP bit @ref CEC_SFT_Option : specifies when SFT timer starts.
                                                CEC_SFT_START_ON_TXSOM SFT:    timer starts when TXSOM is set by software.
                                                CEC_SFT_START_ON_TX_RX_END:  SFT timer starts automatically at the end of message transmission/reception. */
    uint32_t ListenMode;                   /*!< Set LSTN bit @ref CEC_Listening_Mode : specifies device listening mode. It can take two values:
                                                CEC_REDUCED_LISTENING_MODE: CEC peripheral receives only message addressed to its
                                                    own address (OAR). Messages addressed to different destination are ignored.
                                                    Broadcast messages are always received.
                                                CEC_FULL_LISTENING_MODE: CEC peripheral receives messages addressed to its own
                                                    address (OAR) with positive acknowledge. Messages addressed to different destination
                                                    are received, but without interfering with the CEC bus: no acknowledge sent.  */
    uint16_t  OwnAddress;                 /*!< Own addresses configuration
                                                This parameter can be a value of @ref CEC_OWN_ADDRESS */
} CEC_InitTypeDef;

#define CEC_RF_IP_VER_OFFSET                                             0x0 /*!< IP Version Number */
#define CEC_RF_GIT_VER_OFFSET                                            0x4 /*!< Git Version Number */
#define CEC_RF_CEC_CR_OFFSET                                             0x8 /*!< CEC control register */
#define CEC_RF_CEC_CFGR_OFFSET                                           0xc /*!< This register is used to configure the HDMI-CEC controller.It is mandatory to write CEC_CFGR only when CECEN = 0. */
#define CEC_RF_CEC_TXDR_OFFSET                                           0x10 /*!< CEC Tx data register */
#define CEC_RF_CEC_RXDR_OFFSET                                           0x14 /*!< CEC Rx data register */
#define CEC_RF_CEC_ISR_OFFSET                                            0x18 /*!< CEC interrupt and status register */
#define CEC_RF_CEC_IER_OFFSET                                            0x1c /*!< CEC interrupt enable register */

 /* ===== CEC RF IP_VER Register definition ===== */
#define CEC_RF_IP_VER_IP_VER                       BITS(0,23)

 /* ===== CEC RF GIT_VER Register definition ===== */
#define CEC_RF_GIT_VER_GIT_VER                      BITS(0,31)

 /* ===== CEC RF CEC_CR Register definition ===== */
#define CEC_RF_CEC_CR_CECEN                        BIT(0)                                      /*!< CEC enable The CECEN bit is set and cleared by software. CECEN = 1 starts message reception and enables  the TXSOM control. CECEN = 0 disables the CEC peripheral, clears all bits of CEC_CR register  and aborts any on-going reception or transmission. - 1'b0: off: CEC peripheral is off. - 1'b1: on: CEC peripheral is on. */
#define CEC_RF_CEC_CR_CECEN_OFS                    0U                                          /*!< CEC RF CEC CR: CECEN Bit Offset */
#define CEC_RF_CEC_CR_CECEN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CEC RF CEC CR: CECEN Bit Value */
#define CEC_RF_CEC_CR_CECEN_OFF                         0x0UL                                              /*!< OFF */
#define CEC_RF_CEC_CR_CECEN_ON                          BIT(0)                                                   /*!< ON */

/**
  * @brief Check the CEC_RF cec_cr cecen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cecen bit.
  * @retval 1 This is a valid cecen bit.
  */
#define IS_CEC_RF_CEC_CR_CECEN(regval)                  (\
                                            ((regval) == CEC_RF_CEC_CR_CECEN_OFF                 ) || \
                                            ((regval) == CEC_RF_CEC_CR_CECEN_ON                  )  \
                                                 )

#define CEC_RF_CEC_CR_TXSOM                        BIT(1)                                      /*!< Tx start of message TXSOM is set by software to command transmission of the first byte of a CEC message. If the CEC  message consists of only one byte, TXEOM must be set before of TXSOM. Start-bit is effectively started on the CEC line after SFT is counted. If TXSOM is set while a message  reception is ongoing, transmission starts after the end of reception. TXSOM is cleared by hardware after the last byte of the message is sent with a positive  acknowledge (TXEND = 1), in case of transmission underrun (TXUDR = 1), negative acknowledge  (TXACKE = 1), and transmission error (TXERR = 1). It is also cleared by CECEN = 0. It is not  cleared and transmission is automatically retried in case of arbitration lost (ARBLST = 1). TXSOM can be also used as a status bit informing application whether any transmission request is  pending or under execution. The application can abort a transmission request at any time by  clearing the CECEN bit. - 1'b0: done: No CEC transmission is on-going - 1'b1: start: CEC transmission command Note: TXSOM must be set when CECEN = 1. TXSOM must be set when transmission data is available into TXDR. HEADER first four bits containing own peripheral address are taken from TXDR[7:4], not from  CEC_CFGR.OAR that is used only for reception */
#define CEC_RF_CEC_CR_TXSOM_OFS                    1U                                          /*!< CEC RF CEC CR: TXSOM Bit Offset */
#define CEC_RF_CEC_CR_TXSOM_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CEC RF CEC CR: TXSOM Bit Value */
#define CEC_RF_CEC_CR_TXSOM_DONE                        0x0UL                                              /*!< DONE */
#define CEC_RF_CEC_CR_TXSOM_START                       BIT(1)                                                   /*!< START */

/**
  * @brief Check the CEC_RF cec_cr txsom bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txsom bit.
  * @retval 1 This is a valid txsom bit.
  */
#define IS_CEC_RF_CEC_CR_TXSOM(regval)                  (\
                                            ((regval) == CEC_RF_CEC_CR_TXSOM_DONE                ) || \
                                            ((regval) == CEC_RF_CEC_CR_TXSOM_START               )  \
                                                 )

#define CEC_RF_CEC_CR_TXEOM                        BIT(2)                                      /*!< Tx end of message The TXEOM bit is set by software to command transmission of the last byte of a CEC message. TXEOM is cleared by hardware at the same time and under the same conditions as for TXSOM. - 1'b0: 0: TXDR data byte is transmitted with EOM = 0 - 1'b1: 1: TXDR data byte is transmitted with EOM = 1 Note: TXEOM must be set when CECEN = 1. TXEOM must be set before writing transmission data to TXDR. If TXEOM is set when TXSOM = 0, transmitted message consists of 1 byte (HEADER) only  (PING message). */
#define CEC_RF_CEC_CR_TXEOM_OFS                    2U                                          /*!< CEC RF CEC CR: TXEOM Bit Offset */
#define CEC_RF_CEC_CR_TXEOM_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CEC RF CEC CR: TXEOM Bit Value */
#define CEC_RF_CEC_CR_TXEOM_0                           0x0UL                                              /*!< 0 */
#define CEC_RF_CEC_CR_TXEOM_1                           BIT(2)                                                   /*!< 1 */

/**
  * @brief Check the CEC_RF cec_cr txeom bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txeom bit.
  * @retval 1 This is a valid txeom bit.
  */
#define IS_CEC_RF_CEC_CR_TXEOM(regval)                  (\
                                            ((regval) == CEC_RF_CEC_CR_TXEOM_0                   ) || \
                                            ((regval) == CEC_RF_CEC_CR_TXEOM_1                   )  \
                                                 )

 /* ===== CEC RF CEC_CFGR Register definition ===== */
#define CEC_RF_CEC_CFGR_SFT_MASK                     BITS(0,2)                                   /*!< CEC RF CEC CFGR: SFT Bit Mask */
#define CEC_RF_CEC_CFGR_SFT_OFS                      0U                                          /*!< CEC RF CEC CFGR: SFT Bit Offset */
#define CEC_RF_CEC_CFGR_SFT(regval)                  (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< CEC RF CEC CFGR: SFT Bit Value */
#define CEC_RF_CEC_CFGR_RXTOL                        BIT(3)                                      /*!< Rx-tolerance The RXTOL bit is set and cleared by software. - 1'b0: Standard tolerance margin: Start-bit, +/- 200 µs rise, +/- 200 µs fall. Data-bit: +/- 200 µs rise. +/- 350 µs fall - 1'b1: Extended tolerance: Start-bit: +/- 400 µs rise, +/- 400 µs fall. Data-bit: +/-300 µs rise, +/- 550 µs fall */
#define CEC_RF_CEC_CFGR_RXTOL_OFS                    3U                                          /*!< CEC RF CEC CFGR: RXTOL Bit Offset */
#define CEC_RF_CEC_CFGR_RXTOL_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CEC RF CEC CFGR: RXTOL Bit Value */
#define CEC_RF_CEC_CFGR_RXTOL_STANDARD_TOLERANCE_MARGIN             0x0UL                                            /*!< STANDARD_TOLERANCE_MARGIN */
#define CEC_RF_CEC_CFGR_RXTOL_EXTENDED_TOLERANCE             BIT(3)                                                   /*!< EXTENDED_TOLERANCE */

/**
  * @brief Check the CEC_RF cec_cfgr rxtol bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxtol bit.
  * @retval 1 This is a valid rxtol bit.
  */
#define IS_CEC_RF_CEC_CFGR_RXTOL(regval)                  (\
                                            ((regval) == CEC_RF_CEC_CFGR_RXTOL_STANDARD_TOLERANCE_MARGIN) || \
                                            ((regval) == CEC_RF_CEC_CFGR_RXTOL_EXTENDED_TOLERANCE  )  \
                                                 )

#define CEC_RF_CEC_CFGR_BRESTP                       BIT(4)                                      /*!< Rx-stop on bit rising error The BRESTP bit is set and cleared by software. - 1'b0:  disable: BRE detection does not stop reception of the CEC message. Data bit is sampled at 1.05 ms. - 1'b1:  enable: BRE detection stops message reception. */
#define CEC_RF_CEC_CFGR_BRESTP_OFS                   4U                                          /*!< CEC RF CEC CFGR: BRESTP Bit Offset */
#define CEC_RF_CEC_CFGR_BRESTP_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CEC RF CEC CFGR: BRESTP Bit Value */
#define CEC_RF_CEC_CFGR_BRESTP_DISABLE                    0x0UL                                            /*!< DISABLE */
#define CEC_RF_CEC_CFGR_BRESTP_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_cfgr brestp bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid brestp bit.
  * @retval 1 This is a valid brestp bit.
  */
#define IS_CEC_RF_CEC_CFGR_BRESTP(regval)                 (\
                                           ((regval) == CEC_RF_CEC_CFGR_BRESTP_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_CFGR_BRESTP_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_CFGR_BREGEN                       BIT(5)                                      /*!< Generate error-bit on bit rising error The BREGEN bit is set and cleared by software. - 1'b0: disable: BRE detection does not generate an error-bit on the CEC line. - 1'b1: enable: BRE detection generates an error-bit on the CEC line (if BRESTP is set). Note: If BRDNOGEN = 0, an error-bit is generated upon BRE detection with BRESTP = 1 in  broadcast even if BREGEN = 0. */
#define CEC_RF_CEC_CFGR_BREGEN_OFS                   5U                                          /*!< CEC RF CEC CFGR: BREGEN Bit Offset */
#define CEC_RF_CEC_CFGR_BREGEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CEC RF CEC CFGR: BREGEN Bit Value */
#define CEC_RF_CEC_CFGR_BREGEN_DISABLE                    0x0UL                                            /*!< DISABLE */
#define CEC_RF_CEC_CFGR_BREGEN_ENABLE                     BIT(5)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_cfgr bregen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid bregen bit.
  * @retval 1 This is a valid bregen bit.
  */
#define IS_CEC_RF_CEC_CFGR_BREGEN(regval)                 (\
                                           ((regval) == CEC_RF_CEC_CFGR_BREGEN_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_CFGR_BREGEN_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_CFGR_LBPEGEN                      BIT(6)                                      /*!< Generate error-bit on long bit period error The LBPEGEN bit is set and cleared by software. - 1'b0: disable: LBPE detection does not generate an error-bit on the CEC line. - 1'b1: enable: LBPE detection generates an error-bit on the CEC line. Note: If BRDNOGEN = 0, an error-bit is generated upon LBPE detection in broadcast even if  LBPEGEN = 0. */
#define CEC_RF_CEC_CFGR_LBPEGEN_OFS                  6U                                          /*!< CEC RF CEC CFGR: LBPEGEN Bit Offset */
#define CEC_RF_CEC_CFGR_LBPEGEN_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CEC RF CEC CFGR: LBPEGEN Bit Value */
#define CEC_RF_CEC_CFGR_LBPEGEN_DISABLE                   0x0UL                                            /*!< DISABLE */
#define CEC_RF_CEC_CFGR_LBPEGEN_ENABLE                    BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_cfgr lbpegen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid lbpegen bit.
  * @retval 1 This is a valid lbpegen bit.
  */
#define IS_CEC_RF_CEC_CFGR_LBPEGEN(regval)                (\
                                          ((regval) == CEC_RF_CEC_CFGR_LBPEGEN_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_CFGR_LBPEGEN_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_CFGR_BRDNOGEN                     BIT(7)                                      /*!< Avoid error-bit generation in broadcast The BRDNOGEN bit is set and cleared by software. - 1'b0: BRE detection with BRESTP = 1 and BREGEN = 0 on a broadcast message generates an error-bit on the CEC line. LBPE detection with LBPEGEN = 0 on a broadcast message generates an error-bit on the CEC line. - 1'b1: Error-bit is not generated in the same condition as above. An error-bit is not generated even in case of an SBPE detection in a broadcast message if listen mode is set. */
#define CEC_RF_CEC_CFGR_BRDNOGEN_OFS                 7U                                          /*!< CEC RF CEC CFGR: BRDNOGEN Bit Offset */
#define CEC_RF_CEC_CFGR_BRDNOGEN_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CEC RF CEC CFGR: BRDNOGEN Bit Value */
#define CEC_RF_CEC_CFGR_BRDNOGEN_BRE                      0x0UL                                            /*!< BRE */
#define CEC_RF_CEC_CFGR_BRDNOGEN_ERROR_BIT                BIT(7)                                                   /*!< ERROR_BIT */

/**
  * @brief Check the CEC_RF cec_cfgr brdnogen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid brdnogen bit.
  * @retval 1 This is a valid brdnogen bit.
  */
#define IS_CEC_RF_CEC_CFGR_BRDNOGEN(regval)               (\
                                         ((regval) == CEC_RF_CEC_CFGR_BRDNOGEN_BRE                 ) || \
                                         ((regval) == CEC_RF_CEC_CFGR_BRDNOGEN_ERROR_BIT           )  \
                                                 )

#define CEC_RF_CEC_CFGR_SFTOP                        BIT(8)                                      /*!< SFT option bit The SFTOPT bit is set and cleared by software. - 1'b0: disable: SFT timer starts when TXSOM is set by software. - 1'b1: enable: SFT timer starts automatically at the end of message transmission/reception. */
#define CEC_RF_CEC_CFGR_SFTOP_OFS                    8U                                          /*!< CEC RF CEC CFGR: SFTOP Bit Offset */
#define CEC_RF_CEC_CFGR_SFTOP_VAL(regval)                (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CEC RF CEC CFGR: SFTOP Bit Value */
#define CEC_RF_CEC_CFGR_SFTOP_DISABLE                     0x0UL                                            /*!< DISABLE */
#define CEC_RF_CEC_CFGR_SFTOP_ENABLE                      BIT(8)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_cfgr sftop bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sftop bit.
  * @retval 1 This is a valid sftop bit.
  */
#define IS_CEC_RF_CEC_CFGR_SFTOP(regval)                  (\
                                            ((regval) == CEC_RF_CEC_CFGR_SFTOP_DISABLE             ) || \
                                            ((regval) == CEC_RF_CEC_CFGR_SFTOP_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_CFGR_OAR_MASK                     BITS(16,30)                                   /*!< CEC RF CEC CFGR: OAR Bit Mask */
#define CEC_RF_CEC_CFGR_OAR_OFS                      16U                                          /*!< CEC RF CEC CFGR: OAR Bit Offset */
#define CEC_RF_CEC_CFGR_OAR(regval)                  (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< CEC RF CEC CFGR: OAR Bit Value */
#define CEC_RF_CEC_CFGR_LSTN                         BIT(31)                                      /*!< Listen mode LSTN bit is set and cleared by software. - 1'b0: disable: CEC peripheral receives only message addressed to its own address (OAR). Messages addressed to different destination are ignored. Broadcast messages are always received. - 1'b1: enable: CEC peripheral receives messages addressed to its own address (OAR) with positive acknowledge. Messages addressed to different destination are received, but without interfering with the CEC bus: no acknowledge sent. */
#define CEC_RF_CEC_CFGR_LSTN_OFS                     31U                                          /*!< CEC RF CEC CFGR: LSTN Bit Offset */
#define CEC_RF_CEC_CFGR_LSTN_VAL(regval)                 (BIT(31) & ((uint32_t)(regval) << 31))        /*!< CEC RF CEC CFGR: LSTN Bit Value */
#define CEC_RF_CEC_CFGR_LSTN_DISABLE                      0x0UL                                            /*!< DISABLE */
#define CEC_RF_CEC_CFGR_LSTN_ENABLE                       BIT(31)                                                  /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_cfgr lstn bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid lstn bit.
  * @retval 1 This is a valid lstn bit.
  */
#define IS_CEC_RF_CEC_CFGR_LSTN(regval)                   (\
                                             ((regval) == CEC_RF_CEC_CFGR_LSTN_DISABLE             ) || \
                                             ((regval) == CEC_RF_CEC_CFGR_LSTN_ENABLE              )  \
                                                 )

 /* ===== CEC RF CEC_TXDR Register definition ===== */
#define CEC_RF_CEC_TXDR_TXD_MASK                     BITS(0,7)                                   /*!< CEC RF CEC TXDR: TXD Bit Mask */
#define CEC_RF_CEC_TXDR_TXD_OFS                      0U                                          /*!< CEC RF CEC TXDR: TXD Bit Offset */
#define CEC_RF_CEC_TXDR_TXD(regval)                  (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< CEC RF CEC TXDR: TXD Bit Value */

 /* ===== CEC RF CEC_RXDR Register definition ===== */
#define CEC_RF_CEC_RXDR_RXD                          BITS(0,7)

 /* ===== CEC RF CEC_ISR Register definition ===== */
#define CEC_RF_CEC_ISR_RXBR                         BIT(0)                                      /*!< Rx-long bit period error LBPE is set by hardware in case a data-bit waveform is detected with long bit period error. LBPE is  set at the end of the maximum bit-extension tolerance allowed by RXTOL, in case falling edge is still  longing. LBPE always stops reception of the CEC message. LBPE generates an error-bit on the  CEC line if LBPEGEN = 1. In case of broadcast, error-bit is generated even in case of  LBPEGEN = 0. LBPE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_RXBR_OFS                     0U                                          /*!< CEC RF CEC ISR: RXBR Bit Offset */
#define CEC_RF_CEC_ISR_RXBR_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CEC RF CEC ISR: RXBR Bit Value */
#define CEC_RF_CEC_ISR_RXEND                        BIT(1)                                      /*!< End of reception RXEND is set by hardware to inform application that the last byte of a CEC message is received  from the CEC line and stored into the RXD buffer. RXEND is set at the same time of RXBR. RXEND is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_RXEND_OFS                    1U                                          /*!< CEC RF CEC ISR: RXEND Bit Offset */
#define CEC_RF_CEC_ISR_RXEND_VAL(regval)                (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CEC RF CEC ISR: RXEND Bit Value */
#define CEC_RF_CEC_ISR_RXOVR                        BIT(2)                                      /*!< Rx-overrun RXOVR is set by hardware if RXBR is not yet cleared at the time a new byte is received on the CEC  line and stored into RXD. RXOVR assertion stops message reception so that no acknowledge is  sent. In case of broadcast, a negative acknowledge is sent. RXOVR is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_RXOVR_OFS                    2U                                          /*!< CEC RF CEC ISR: RXOVR Bit Offset */
#define CEC_RF_CEC_ISR_RXOVR_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CEC RF CEC ISR: RXOVR Bit Value */
#define CEC_RF_CEC_ISR_BRE                          BIT(3)                                      /*!< Rx-bit rising error BRE is set by hardware in case a data-bit waveform is detected with bit rising error. BRE is set either  at the time the misplaced rising edge occurs, or at the end of the maximum BRE tolerance allowed  by RXTOL, in case rising edge is still longing. BRE stops message reception if BRESTP = 1. BRE  generates an error-bit on the CEC line if BREGEN = 1. BRE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_BRE_OFS                      3U                                          /*!< CEC RF CEC ISR: BRE Bit Offset */
#define CEC_RF_CEC_ISR_BRE_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CEC RF CEC ISR: BRE Bit Value */
#define CEC_RF_CEC_ISR_SBPE                         BIT(4)                                      /*!< Rx-short bit period error SBPE is set by hardware in case a data-bit waveform is detected with short bit period error. SBPE is  set at the time the anticipated falling edge occurs. SBPE generates an error-bit on the CEC line. SBPE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_SBPE_OFS                     4U                                          /*!< CEC RF CEC ISR: SBPE Bit Offset */
#define CEC_RF_CEC_ISR_SBPE_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CEC RF CEC ISR: SBPE Bit Value */
#define CEC_RF_CEC_ISR_LBPE                         BIT(5)                                      /*!< Rx-long bit period error LBPE is set by hardware in case a data-bit waveform is detected with long bit period error. LBPE is  set at the end of the maximum bit-extension tolerance allowed by RXTOL, in case falling edge is still  longing. LBPE always stops reception of the CEC message. LBPE generates an error-bit on the  CEC line if LBPEGEN = 1. In case of broadcast, error-bit is generated even in case of  LBPEGEN = 0. LBPE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_LBPE_OFS                     5U                                          /*!< CEC RF CEC ISR: LBPE Bit Offset */
#define CEC_RF_CEC_ISR_LBPE_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CEC RF CEC ISR: LBPE Bit Value */
#define CEC_RF_CEC_ISR_RXACKE                       BIT(6)                                      /*!< Rx-missing acknowledge In receive mode, RXACKE is set by hardware to inform application that no acknowledge was seen  on the CEC line. RXACKE applies only for broadcast messages and in listen mode also for not  directly addressed messages (destination address not enabled in OAR). RXACKE aborts message  reception. RXACKE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_RXACKE_OFS                   6U                                          /*!< CEC RF CEC ISR: RXACKE Bit Offset */
#define CEC_RF_CEC_ISR_RXACKE_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CEC RF CEC ISR: RXACKE Bit Value */
#define CEC_RF_CEC_ISR_ARBLST                       BIT(7)                                      /*!< Arbitration lost ARBLST is set by hardware to inform application that CEC device is switching to reception due to  arbitration lost event following the TXSOM command. ARBLST can be due either to a contending  CEC device starting earlier or starting at the same time but with higher HEADER priority. After  ARBLST assertion TXSOM bit keeps pending for next transmission attempt. ARBLST is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_ARBLST_OFS                   7U                                          /*!< CEC RF CEC ISR: ARBLST Bit Offset */
#define CEC_RF_CEC_ISR_ARBLST_VAL(regval)               (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CEC RF CEC ISR: ARBLST Bit Value */
#define CEC_RF_CEC_ISR_TXBR                         BIT(8)                                      /*!< Tx-byte request TXBR is set by hardware to inform application that the next transmission data has to be written to  TXDR. TXBR is set when the 4th bit of currently transmitted byte is sent. Application must write the  next byte to TXDR within six nominal data-bit periods before transmission underrun error occurs  (TXUDR). TXBR is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_TXBR_OFS                     8U                                          /*!< CEC RF CEC ISR: TXBR Bit Offset */
#define CEC_RF_CEC_ISR_TXBR_VAL(regval)                 (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CEC RF CEC ISR: TXBR Bit Value */
#define CEC_RF_CEC_ISR_TXEND                        BIT(9)                                      /*!< End of transmission TXEND is set by hardware to inform application that the last byte of the CEC message has been  successfully transmitted. TXEND clears the TXSOM and TXEOM control bits. TXEND is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_TXEND_OFS                    9U                                          /*!< CEC RF CEC ISR: TXEND Bit Offset */
#define CEC_RF_CEC_ISR_TXEND_VAL(regval)                (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CEC RF CEC ISR: TXEND Bit Value */
#define CEC_RF_CEC_ISR_TXUDR                        BIT(10)                                      /*!< Tx-buffer underrun In transmission mode, TXUDR is set by hardware if application was not in time to load TXDR before  of next byte transmission. TXUDR aborts message transmission and clears TXSOM and TXEOM  control bits. TXUDR is cleared by software write at 1 */
#define CEC_RF_CEC_ISR_TXUDR_OFS                    10U                                          /*!< CEC RF CEC ISR: TXUDR Bit Offset */
#define CEC_RF_CEC_ISR_TXUDR_VAL(regval)                (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CEC RF CEC ISR: TXUDR Bit Value */
#define CEC_RF_CEC_ISR_TXERR                        BIT(11)                                      /*!< Tx-error In transmission mode, TXERR is set by hardware if the CEC initiator detects low impedance on the  CEC line while it is released. TXERR aborts message transmission and clears TXSOM and TXEOM  controls. TXERR is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_TXERR_OFS                    11U                                          /*!< CEC RF CEC ISR: TXERR Bit Offset */
#define CEC_RF_CEC_ISR_TXERR_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CEC RF CEC ISR: TXERR Bit Value */
#define CEC_RF_CEC_ISR_TXACKE                       BIT(12)                                      /*!< Tx-missing acknowledge error In transmission mode, TXACKE is set by hardware to inform application that no acknowledge was  received. In case of broadcast transmission, TXACKE informs application that a negative  acknowledge was received. TXACKE aborts message transmission and clears TXSOM and TXEOM  controls. TXACKE is cleared by software write at 1. */
#define CEC_RF_CEC_ISR_TXACKE_OFS                   12U                                          /*!< CEC RF CEC ISR: TXACKE Bit Offset */
#define CEC_RF_CEC_ISR_TXACKE_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CEC RF CEC ISR: TXACKE Bit Value */

 /* ===== CEC RF CEC_IER Register definition ===== */
#define CEC_RF_CEC_IER_RXBRIE                       BIT(0)                                      /*!< Rx-byte received interrupt enable The RXBRIE bit is set and cleared by software. - 1'b0: disable: RXBR interrupt disabled - 1'b1: enable: RXBR interrupt enabled */
#define CEC_RF_CEC_IER_RXBRIE_OFS                   0U                                          /*!< CEC RF CEC IER: RXBRIE Bit Offset */
#define CEC_RF_CEC_IER_RXBRIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CEC RF CEC IER: RXBRIE Bit Value */
#define CEC_RF_CEC_IER_RXBRIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_RXBRIE_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier rxbrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxbrie bit.
  * @retval 1 This is a valid rxbrie bit.
  */
#define IS_CEC_RF_CEC_IER_RXBRIE(regval)                 (\
                                           ((regval) == CEC_RF_CEC_IER_RXBRIE_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_IER_RXBRIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_RXENDIE                      BIT(1)                                      /*!< End of reception interrupt enable The RXENDIE bit is set and cleared by software. - 1'b0: disable: RXEND interrupt disabled - 1'b1: enable: RXEND interrupt enabled */
#define CEC_RF_CEC_IER_RXENDIE_OFS                  1U                                          /*!< CEC RF CEC IER: RXENDIE Bit Offset */
#define CEC_RF_CEC_IER_RXENDIE_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CEC RF CEC IER: RXENDIE Bit Value */
#define CEC_RF_CEC_IER_RXENDIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_RXENDIE_ENABLE                    BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier rxendie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxendie bit.
  * @retval 1 This is a valid rxendie bit.
  */
#define IS_CEC_RF_CEC_IER_RXENDIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_RXENDIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_RXENDIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_RXOVRIE                      BIT(2)                                      /*!< Rx-buffer overrun interrupt enable The RXOVRIE bit is set and cleared by software. - 1'b0: disable: RXOVR interrupt disabled - 1'b1: enable: RXOVR interrupt enabled */
#define CEC_RF_CEC_IER_RXOVRIE_OFS                  2U                                          /*!< CEC RF CEC IER: RXOVRIE Bit Offset */
#define CEC_RF_CEC_IER_RXOVRIE_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CEC RF CEC IER: RXOVRIE Bit Value */
#define CEC_RF_CEC_IER_RXOVRIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_RXOVRIE_ENABLE                    BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier rxovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxovrie bit.
  * @retval 1 This is a valid rxovrie bit.
  */
#define IS_CEC_RF_CEC_IER_RXOVRIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_RXOVRIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_RXOVRIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_BREIE                        BIT(3)                                      /*!< Bit rising error interrupt enable The BREIE bit is set and cleared by software. - 1'b0: disable: BRE interrupt disabled - 1'b1: enable: BRE interrupt enabled */
#define CEC_RF_CEC_IER_BREIE_OFS                    3U                                          /*!< CEC RF CEC IER: BREIE Bit Offset */
#define CEC_RF_CEC_IER_BREIE_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CEC RF CEC IER: BREIE Bit Value */
#define CEC_RF_CEC_IER_BREIE_DISABLE                     0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_BREIE_ENABLE                      BIT(3)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier breie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid breie bit.
  * @retval 1 This is a valid breie bit.
  */
#define IS_CEC_RF_CEC_IER_BREIE(regval)                  (\
                                            ((regval) == CEC_RF_CEC_IER_BREIE_DISABLE             ) || \
                                            ((regval) == CEC_RF_CEC_IER_BREIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_SBPEIE                       BIT(4)                                      /*!< Short bit period error interrupt enable The SBPEIE bit is set and cleared by software. - 1'b0: disable: SBPE interrupt disabled - 1'b1: enable: SBPE interrupt enabled */
#define CEC_RF_CEC_IER_SBPEIE_OFS                   4U                                          /*!< CEC RF CEC IER: SBPEIE Bit Offset */
#define CEC_RF_CEC_IER_SBPEIE_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CEC RF CEC IER: SBPEIE Bit Value */
#define CEC_RF_CEC_IER_SBPEIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_SBPEIE_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier sbpeie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sbpeie bit.
  * @retval 1 This is a valid sbpeie bit.
  */
#define IS_CEC_RF_CEC_IER_SBPEIE(regval)                 (\
                                           ((regval) == CEC_RF_CEC_IER_SBPEIE_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_IER_SBPEIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_LBPEIE                       BIT(5)                                      /*!< Long bit period error interrupt enable The LBPEIE bit is set and cleared by software. - 1'b0: disable: LBPE interrupt disabled - 1'b1: enable: LBPE interrupt enabled */
#define CEC_RF_CEC_IER_LBPEIE_OFS                   5U                                          /*!< CEC RF CEC IER: LBPEIE Bit Offset */
#define CEC_RF_CEC_IER_LBPEIE_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CEC RF CEC IER: LBPEIE Bit Value */
#define CEC_RF_CEC_IER_LBPEIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_LBPEIE_ENABLE                     BIT(5)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier lbpeie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid lbpeie bit.
  * @retval 1 This is a valid lbpeie bit.
  */
#define IS_CEC_RF_CEC_IER_LBPEIE(regval)                 (\
                                           ((regval) == CEC_RF_CEC_IER_LBPEIE_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_IER_LBPEIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_RXACKIE                      BIT(6)                                      /*!< Rx-missing acknowledge error interrupt enable The RXACKIE bit is set and cleared by software. - 1'b0: disable: RXACKE interrupt disabled - 1'b1: enable: RXACKE interrupt enabled */
#define CEC_RF_CEC_IER_RXACKIE_OFS                  6U                                          /*!< CEC RF CEC IER: RXACKIE Bit Offset */
#define CEC_RF_CEC_IER_RXACKIE_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CEC RF CEC IER: RXACKIE Bit Value */
#define CEC_RF_CEC_IER_RXACKIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_RXACKIE_ENABLE                    BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier rxackie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rxackie bit.
  * @retval 1 This is a valid rxackie bit.
  */
#define IS_CEC_RF_CEC_IER_RXACKIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_RXACKIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_RXACKIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_ARBLSTIE                     BIT(7)                                      /*!< Arbitration lost interrupt enable The ARBLSTIE bit is set and cleared by software. - 1'b0: disable: ARBLST interrupt disabled - 1'b1: enable: ARBLST interrupt enabled */
#define CEC_RF_CEC_IER_ARBLSTIE_OFS                 7U                                          /*!< CEC RF CEC IER: ARBLSTIE Bit Offset */
#define CEC_RF_CEC_IER_ARBLSTIE_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CEC RF CEC IER: ARBLSTIE Bit Value */
#define CEC_RF_CEC_IER_ARBLSTIE_DISABLE                  0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_ARBLSTIE_ENABLE                   BIT(7)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier arblstie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid arblstie bit.
  * @retval 1 This is a valid arblstie bit.
  */
#define IS_CEC_RF_CEC_IER_ARBLSTIE(regval)               (\
                                         ((regval) == CEC_RF_CEC_IER_ARBLSTIE_DISABLE             ) || \
                                         ((regval) == CEC_RF_CEC_IER_ARBLSTIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_TXBRIE                       BIT(8)                                      /*!< Tx-byte request interrupt enable The TXBRIE bit is set and cleared by software. - 1'b0: disable: TXBR interrupt disabled - 1'b1: enable: TXBR interrupt enabled */
#define CEC_RF_CEC_IER_TXBRIE_OFS                   8U                                          /*!< CEC RF CEC IER: TXBRIE Bit Offset */
#define CEC_RF_CEC_IER_TXBRIE_VAL(regval)               (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CEC RF CEC IER: TXBRIE Bit Value */
#define CEC_RF_CEC_IER_TXBRIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_TXBRIE_ENABLE                     BIT(8)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier txbrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txbrie bit.
  * @retval 1 This is a valid txbrie bit.
  */
#define IS_CEC_RF_CEC_IER_TXBRIE(regval)                 (\
                                           ((regval) == CEC_RF_CEC_IER_TXBRIE_DISABLE             ) || \
                                           ((regval) == CEC_RF_CEC_IER_TXBRIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_TXENDIE                      BIT(9)                                      /*!< Tx-end of message interrupt enable The TXENDIE bit is set and cleared by software. - 1'b0: disable: TXEND interrupt disabled - 1'b1: enable: TXEND interrupt enabled */
#define CEC_RF_CEC_IER_TXENDIE_OFS                  9U                                          /*!< CEC RF CEC IER: TXENDIE Bit Offset */
#define CEC_RF_CEC_IER_TXENDIE_VAL(regval)              (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CEC RF CEC IER: TXENDIE Bit Value */
#define CEC_RF_CEC_IER_TXENDIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_TXENDIE_ENABLE                    BIT(9)                                                   /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier txendie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txendie bit.
  * @retval 1 This is a valid txendie bit.
  */
#define IS_CEC_RF_CEC_IER_TXENDIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_TXENDIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_TXENDIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_TXUDRIE                      BIT(10)                                      /*!< Tx-underrun interrupt enable The TXUDRIE bit is set and cleared by software. - 1'b0: disable: TXUDR interrupt disabled - 1'b1: enable: TXUDR interrupt enabled */
#define CEC_RF_CEC_IER_TXUDRIE_OFS                  10U                                          /*!< CEC RF CEC IER: TXUDRIE Bit Offset */
#define CEC_RF_CEC_IER_TXUDRIE_VAL(regval)              (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CEC RF CEC IER: TXUDRIE Bit Value */
#define CEC_RF_CEC_IER_TXUDRIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_TXUDRIE_ENABLE                    BIT(10)                                                  /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier txudrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txudrie bit.
  * @retval 1 This is a valid txudrie bit.
  */
#define IS_CEC_RF_CEC_IER_TXUDRIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_TXUDRIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_TXUDRIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_TXERRIE                      BIT(11)                                      /*!< Tx-error interrupt enable The TXERRIE bit is set and cleared by software. - 1'b0: disable: TXERR interrupt disabled - 1'b1: enable: TXERR interrupt enabled */
#define CEC_RF_CEC_IER_TXERRIE_OFS                  11U                                          /*!< CEC RF CEC IER: TXERRIE Bit Offset */
#define CEC_RF_CEC_IER_TXERRIE_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CEC RF CEC IER: TXERRIE Bit Value */
#define CEC_RF_CEC_IER_TXERRIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_TXERRIE_ENABLE                    BIT(11)                                                  /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier txerrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txerrie bit.
  * @retval 1 This is a valid txerrie bit.
  */
#define IS_CEC_RF_CEC_IER_TXERRIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_TXERRIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_TXERRIE_ENABLE              )  \
                                                 )

#define CEC_RF_CEC_IER_TXACKIE                      BIT(12)                                      /*!< Tx-missing acknowledge error interrupt enable The TXACKEIE bit is set and cleared by software. - 1'b0: disable: TXACKE interrupt disabled - 1'b1: enable: TXACKE interrupt enabled */
#define CEC_RF_CEC_IER_TXACKIE_OFS                  12U                                          /*!< CEC RF CEC IER: TXACKIE Bit Offset */
#define CEC_RF_CEC_IER_TXACKIE_VAL(regval)              (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CEC RF CEC IER: TXACKIE Bit Value */
#define CEC_RF_CEC_IER_TXACKIE_DISABLE                   0x0UL                                             /*!< DISABLE */
#define CEC_RF_CEC_IER_TXACKIE_ENABLE                    BIT(12)                                                  /*!< ENABLE */

/**
  * @brief Check the CEC_RF cec_ier txackie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid txackie bit.
  * @retval 1 This is a valid txackie bit.
  */
#define IS_CEC_RF_CEC_IER_TXACKIE(regval)                (\
                                          ((regval) == CEC_RF_CEC_IER_TXACKIE_DISABLE             ) || \
                                          ((regval) == CEC_RF_CEC_IER_TXACKIE_ENABLE              )  \
                                                 )

/* ------------------------------------------- Private macros ------------------------------------------- */
#define IS_CEC_ADDRESS(__ADDRESS__) ((__ADDRESS__) <= 0xFU)

#define IS_CEC_OWN_ADDRESS(__ADDRESS__) ((__ADDRESS__) <= 0x7FFFU)

#define IS_CEC_SIGNALFREETIME(__SFT__)     ((__SFT__) <= CEC_CFGR_SFT)

#define IS_CEC_TOLERANCE(__RXTOL__)        (((__RXTOL__) == CEC_STANDARD_TOLERANCE) ||                                             ((__RXTOL__) == CEC_EXTENDED_TOLERANCE))

#define IS_CEC_BRERXSTOP(__BRERXSTOP__)   (((__BRERXSTOP__) == CEC_NO_RX_STOP_ON_BRE) ||                                            ((__BRERXSTOP__) == CEC_RX_STOP_ON_BRE))

#define IS_CEC_BREERRORBITGEN(__ERRORBITGEN__) (((__ERRORBITGEN__) == CEC_BRE_ERRORBIT_NO_GENERATION) ||                                                 ((__ERRORBITGEN__) == CEC_BRE_ERRORBIT_GENERATION))

#define IS_CEC_LBPEERRORBITGEN(__ERRORBITGEN__) (((__ERRORBITGEN__) == CEC_LBPE_ERRORBIT_NO_GENERATION) ||                                                  ((__ERRORBITGEN__) == CEC_LBPE_ERRORBIT_GENERATION))

#define IS_CEC_BROADCASTERROR_NO_ERRORBIT_GENERATION(__ERRORBITGEN__) (((__ERRORBITGEN__) == CEC_BROADCASTERROR_ERRORBIT_GENERATION) ||                                                                        ((__ERRORBITGEN__) == CEC_BROADCASTERROR_NO_ERRORBIT_GENERATION))

#define IS_CEC_SFTOP(__SFTOP__)          (((__SFTOP__) == CEC_SFT_START_ON_TXSOM) ||                                           ((__SFTOP__) == CEC_SFT_START_ON_TX_RX_END))

#define IS_CEC_LISTENING_MODE(__MODE__)     (((__MODE__) == CEC_REDUCED_LISTENING_MODE) ||                                              ((__MODE__) == CEC_FULL_LISTENING_MODE))

/* @brief Check CEC message size. */
#define IS_CEC_MSGSIZE(__SIZE__) ((__SIZE__) <= 0x10U)

/* Check CEC device Own Address Register (OAR) setting. */
#define IS_CEC_OWN_ADDRESS(__ADDRESS__) ((__ADDRESS__) <= 0x7FFFU)

/* Check CEC initiator or destination logical address setting. */
#define IS_CEC_ADDRESS(__ADDRESS__) ((__ADDRESS__) <= 0xFU)

/* ------------------------------------------- Configuration functions ------------------------------------------- */
void cec_init(CEC_TypeDef *CECx, CEC_InitTypeDef init);
void cec_transmit(CEC_TypeDef* CECx, uint8_t InitiatorAddress, uint8_t DestinationAddress, uint8_t *pData, uint32_t Size);
void cec_set_device_address(CEC_TypeDef *CECx, uint16_t CEC_OwnAddress);
/* ------------------------------------------- Control functions ------------------------------------------- */
void cec_enable(CEC_TypeDef* CECx, ControlStatus status);
void cec_set_last_byte(CEC_TypeDef* CECx);
void cec_set_first_byte(CEC_TypeDef* CECx);

FlagStatus cec_get_status(CEC_TypeDef* CECx, uint32_t status);
void cec_clear_status(CEC_TypeDef* CECx, uint32_t status);

void cec_interrupt_enable(CEC_TypeDef* CECx, uint32_t interrupt, ControlStatus status);
FlagStatus cec_get_interrupt_enable(CEC_TypeDef* CECx, uint32_t interrupt);

uint8_t cec_receive_rx_data(CEC_TypeDef* CECx);

#ifdef __cplusplus
}
#endif
#endif /* _t0__H */
