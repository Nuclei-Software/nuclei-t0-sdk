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

/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef T0_QSPI_H
#define T0_QSPI_H
/*!
 * @file     t0_qspi.h
 * @brief    This file contains all the functions prototypes for the QSPI firmware
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "t0.h"

#define QSPI_BUF_DEPTH                     16

/**
  * @brief  QSPI Init Structure definition
  */
typedef struct {
    uint32_t SCKDIV;                    /*!< Specifies the QSPI Clock Divider */

    uint32_t DevMode;                   /*!< Specifies the QSPI Operating Mode : master/slave */

    uint32_t CSMode;                    /*!< Specifies the QSPI Chip Select Mode */
    uint32_t CPOL;                      /*!< Specifies the QSPI Serial Clock Steady State */
    uint32_t CPHA;                      /*!< Specifies the QSPI Clock Active Edge for the Bit Capture */

    uint32_t SSM;                       /*!< Specifies the Software slave management */

    uint32_t Tx_DMA;
    uint32_t Rx_DMA;
    uint32_t TxDmaCont;
    uint32_t RxDmaCont;
    uint32_t ProtolMode;                /*!< Specifies the QSPI Protocol */
    uint32_t Endian;                    /*!< Specifies the QSPI Big Endian or Little Endian */
    uint32_t DataSize;                  /*!< Specifies the QSPI Data Size */
    uint32_t Force;                     /*!< Specifies the QSPI OE Crtl when not Use Other Pad */
} QSPI_InitTypeDef;

/**
 * @brief Check the QSPI periphral parameters.
 * @param PERIPH QSPI periphral to be checked.
 * @return
 *      - 0 This is not a valid QSPI periphral.
 *      - 1 This is a valid QSPI periphral.
 */
#define IS_QSPI_ALL_PERIPH(PERIPH)  \
                                    (((PERIPH) == QSPI_XIP0) || ((PERIPH) == QSPI1) || ((PERIPH) == QSPI2) \
                                    || ((PERIPH) == QSPI3))
#define IS_QSPI_TX_RX_WATERMARK(WaterMark) ((WaterMark) <= QSPI_BUF_DEPTH) /*!< QSPI WaterMark[4:0] */
#define IS_FUNCTIONAL_STATE(Status)        (((Status) == ENABLE) || ((Status) == DISABLE))
#define IS_QSPI_DATA(DATA)                 ((DATA) <= 0xFFFFFFFF)          /*!< USART Transmit/Receive data[31:0] */

#define QSPI_SCKDIV_OFFSET                 0x0  /*!< Serial clock divisor */
#define QSPI_SCKMODE_OFFSET                0x4  /*!< Serial clock mode (master/slave) */
#define QSPI_DDR_SCKSAMPLE_OFFSET          0x8  /*!< SPI data sampling divisor (ddr mode) */
#define QSPI_FORCE_OFFSET                  0xc  /*!< SPI oe crtl when not use other pad */
#define QSPI_CSID_OFFSET                   0x10 /*!< Chip select ID */
#define QSPI_CSDEF_OFFSET                  0x14 /*!< Chip select default */
#define QSPI_CSMODE_OFFSET                 0x18 /*!< Chip select mode */
#define QSPI_VERSION_OFFSET                0x1c /*!< Indicate version 2.0.2 */
#define QSPI_DELAY0_OFFSET                 0x28 /*!< SPI_DELAY0,Delay control 0 */
#define QSPI_DELAY1_OFFSET                 0x2c /*!< SPI_DELAY1,Delay control 1 */
#define QSPI_FIFO_NUM_OFFSET               0x30 /*!< SPI fifo data valid number */
#define QSPI_TSIZE_OFFSET                  0x34 /*!< TX SPI dma size configuration register */
#define QSPI_RSIZE_OFFSET                  0x38 /*!< RX SPI dma size configuration register */
#define QSPI_FMT_OFFSET                    0x40 /*!< Frame format(master/slave)(normal mode non-xip) */
#define QSPI_TXDATA_OFFSET                 0x48 /*!< Tx FIFO Data(master/slave) */
#define QSPI_RXDATA_OFFSET                 0x4c /*!< Rx FIFO data(master/slave) */
#define QSPI_TX_MARK_OFFSET                0x50 /*!< Tx FIFO watermark(master/slave)(normal mode non-xip) */
#define QSPI_RX_MARK_OFFSET                0x54 /*!< Rx FIFO watermark(master/slave)(normal mode non-xip) */
#define QSPI_IE_OFFSET                     0x70 /*!< SPI interrupt enable(master/slave)(normal mode non-xip) */
#define QSPI_IP_OFFSET                     0x74 /*!< SPI interrupt pending(master/slave)(normal mode non-xip) */
#define QSPI_STATUS_OFFSET                 0x7c /*!< SPI busy status(normal mode non-xip) */
#define QSPI_SDR_SCKSAMPLE_OFFSET          0x80 /*!< SPI data sampling divisor (sdr mode) */
#define QSPI_CR_OFFSET                     0x84 /*!< SPI control register */

 /* ===== QSPI SCKDIV Register definition ===== */
#define QSPI_SCKDIV_PRESCALER_MASK         BITS(0,11)                /*!< QSPI SCKDIV: PRESCALER Bit Mask */
#define QSPI_SCKDIV_PRESCALER_OFS          0U                        /*!< QSPI SCKDIV: PRESCALER Bit Offset */
#define QSPI_SCKDIV_PRESCALER(regval)      (BITS(0,11) & ((uint32_t)(regval) << 0)) /*!< QSPI SCKDIV: PRESCALER Bit
                                                                                         Value */
#define QSPI_SCKDIV_PRESCALER_2            QSPI_SCKDIV_PRESCALER(0)  /*!< 2 */
#define QSPI_SCKDIV_PRESCALER_4            QSPI_SCKDIV_PRESCALER(1)  /*!< 4 */
#define QSPI_SCKDIV_PRESCALER_6            QSPI_SCKDIV_PRESCALER(2)  /*!< 6 */
#define QSPI_SCKDIV_PRESCALER_8            QSPI_SCKDIV_PRESCALER(3)  /*!< 8 */
#define QSPI_SCKDIV_PRESCALER_10           QSPI_SCKDIV_PRESCALER(4)  /*!< 10 */
#define QSPI_SCKDIV_PRESCALER_12           QSPI_SCKDIV_PRESCALER(5)  /*!< 12 */
#define QSPI_SCKDIV_PRESCALER_14           QSPI_SCKDIV_PRESCALER(6)  /*!< 14 */
#define QSPI_SCKDIV_PRESCALER_16           QSPI_SCKDIV_PRESCALER(7)  /*!< 16 */
#define QSPI_SCKDIV_PRESCALER_32           QSPI_SCKDIV_PRESCALER(15) /*!< 32 */
#define QSPI_SCKDIV_PRESCALER_64           QSPI_SCKDIV_PRESCALER(31) /*!< 64 */

/**
  * @brief Check the QSPI spi_sckdiv prescaler bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid prescaler bits.
  *      - 1 This is a valid prescaler bits.
  */
#define IS_QSPI_SPI_SCKDIV_PRESCALER(regval)              (\
                                        ((regval) == QSPI_SCKDIV_PRESCALER_2                   ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_4                   ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_6                   ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_8                   ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_10                  ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_12                  ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_14                  ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_16                  ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_32                  ) || \
                                        ((regval) == QSPI_SCKDIV_PRESCALER_64                  )  \
                                                 )

 /* ===== QSPI SCKMODE Register definition ===== */
#define QSPI_SCKMODE_CPHA                  BIT(0) /*!< Serial clock phase - 1'b0: edge1 - 1'b1: edge2 Usage scenario:
                                                       If you want to change the SPI phase, you can control it
                                                       through this register */
#define QSPI_SCKMODE_CPHA_OFS              0U     /*!< QSPI SCKMODE: CPHA Bit Offset */
#define QSPI_SCKMODE_CPHA_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0)) /*!< QSPI SCKMODE: CPHA Bit Value */
#define QSPI_SCKMODE_CPHA_EDGE1            0x0UL  /*!< EDGE1 */
#define QSPI_SCKMODE_CPHA_EDGE2            BIT(0) /*!< EDGE2 */

/**
  * @brief Check the QSPI spi_sckmode cpha bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cpha bit.
  *      - 1 This is a valid cpha bit.
  */
#define IS_QSPI_SPI_SCKMODE_CPHA(regval)                   (\
                                             ((regval) == QSPI_SCKMODE_CPHA_EDGE1               ) || \
                                             ((regval) == QSPI_SCKMODE_CPHA_EDGE2               )  \
                                                 )

#define QSPI_SCKMODE_CPOL                  BIT(1) /*!< Serial clock polarity - 1'b0: low levle is idle state of SCK -
                                                       1'b1: high levle is idle state of SCK Usage scenario: If you
                                                       want to change the polarity of SPI, you can control it through
                                                       this register */
#define QSPI_SCKMODE_CPOL_OFS              1U     /*!< QSPI SCKMODE: CPOL Bit Offset */
#define QSPI_SCKMODE_CPOL_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1)) /*!< QSPI SCKMODE: CPOL Bit Value */
#define QSPI_SCKMODE_CPOL_LOW              0x0UL  /*!< LOW */
#define QSPI_SCKMODE_CPOL_HIGH             BIT(1) /*!< HIGH */

/**
  * @brief Check the QSPI spi_sckmode cpol bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cpol bit.
  *      - 1 This is a valid cpol bit.
  */
#define IS_QSPI_SPI_SCKMODE_CPOL(regval)                   (\
                                             ((regval) == QSPI_SCKMODE_CPOL_LOW                 ) || \
                                             ((regval) == QSPI_SCKMODE_CPOL_HIGH                )  \
                                                 )

 /* ===== QSPI DDR_SCKSAMPLE Register definition ===== */
#define QSPI_DDR_SCKSAMPLE_SCKSAMPLE_MASK  BITS(0,11) /*!< QSPI DDR SCKSAMPLE: SCKSAMPLE Bit Mask */
#define QSPI_DDR_SCKSAMPLE_SCKSAMPLE_OFS   0U         /*!< QSPI DDR SCKSAMPLE: SCKSAMPLE Bit Offset */
#define QSPI_DDR_SCKSAMPLE_SCKSAMPLE(regval)    (BITS(0,11) & ((uint32_t)(regval) << 0))
        /*!< QSPI DDR SCKSAMPLE: SCKSAMPLE Bit Value */

 /* ===== QSPI FORCE Register definition ===== */
#define QSPI_FORCE_EN                      BIT(0) /*!< SPI oe crtl when not use other pad Note:If the register switch
                                                       is turned on, except for the WP pad, all unused SPI pads will
                                                       be forced to output 1, and the output value of the WP pad will
                                                       be determined by spi_force_wp */
#define QSPI_FORCE_EN_OFS                  0U     /*!< QSPI FORCE: EN Bit Offset */
#define QSPI_FORCE_EN_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0)) /*!< QSPI FORCE: EN Bit Value */
#define QSPI_FORCE_WP                      BIT(1) /*!< SPI write protect ctrl Note:This register determines the value
                                                       output by the WP pad when force is in effect */
#define QSPI_FORCE_WP_OFS                  1U     /*!< QSPI FORCE: WP Bit Offset */
#define QSPI_FORCE_WP_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1)) /*!< QSPI FORCE: WP Bit Value */

 /* ===== QSPI CSID Register definition ===== */
#define QSPI_CSID_NUM_MASK                 BITS(0,2)        /*!< QSPI CSID: NUM Bit Mask */
#define QSPI_CSID_NUM_OFS                  0U               /*!< QSPI CSID: NUM Bit Offset */
#define QSPI_CSID_NUM(regval)              (BITS(0,2) & ((uint32_t)(regval) << 0)) /*!< QSPI CSID: NUM Bit Value */
#define QSPI_CSID_NUM_CS                   QSPI_CSID_NUM(0) /*!< CS */
#define QSPI_CSID_NUM_CS0                  QSPI_CSID_NUM(1) /*!< CS0 */
#define QSPI_CSID_NUM_CS1                  QSPI_CSID_NUM(2) /*!< CS1 */
#define QSPI_CSID_NUM_CS2                  QSPI_CSID_NUM(3) /*!< CS2 */
#define QSPI_CSID_NUM_CS3                  QSPI_CSID_NUM(4) /*!< CS3 */

/**
  * @brief Check the QSPI spi_csid num bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid num bits.
  *      - 1 This is a valid num bits.
  */
#define IS_QSPI_SPI_CSID_NUM(regval)                    (\
                                              ((regval) == QSPI_CSID_NUM_CS                  ) || \
                                              ((regval) == QSPI_CSID_NUM_CS0                 ) || \
                                              ((regval) == QSPI_CSID_NUM_CS1                 ) || \
                                              ((regval) == QSPI_CSID_NUM_CS2                 ) || \
                                              ((regval) == QSPI_CSID_NUM_CS3                 )  \
                                                 )

 /* ===== QSPI CSDEF Register definition ===== */
#define QSPI_CSDEF_WIDTH_MASK              BITS(0,3) /*!< QSPI CSDEF: WIDTH Bit Mask */
#define QSPI_CSDEF_WIDTH_OFS               0U        /*!< QSPI CSDEF: WIDTH Bit Offset */
#define QSPI_CSDEF_WIDTH(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0)) /*!< QSPI CSDEF: WIDTH Bit Value */

 /* ===== QSPI CSMODE Register definition ===== */
#define QSPI_CSMODE_MODE_MASK              BITS(0,1)           /*!< QSPI CSMODE: MODE Bit Mask */
#define QSPI_CSMODE_MODE_OFS               0U                  /*!< QSPI CSMODE: MODE Bit Offset */
#define QSPI_CSMODE_MODE(regval)           (BITS(0,1) & ((uint32_t)(regval) << 0)) /*!< QSPI CSMODE: MODE Bit Value */
#define QSPI_CSMODE_MODE_AUTO              QSPI_CSMODE_MODE(0) /*!< AUTO */
#define QSPI_CSMODE_MODE_HOLD              QSPI_CSMODE_MODE(2) /*!< HOLD */
#define QSPI_CSMODE_MODE_OFF               QSPI_CSMODE_MODE(3) /*!< OFF */

/**
  * @brief Check the QSPI spi_csmode mode bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid mode bits.
  *      - 1 This is a valid mode bits.
  */
#define IS_QSPI_SPI_CSMODE_MODE(regval)                   (\
                                             ((regval) == QSPI_CSMODE_MODE_AUTO                ) || \
                                             ((regval) == QSPI_CSMODE_MODE_HOLD                ) || \
                                             ((regval) == QSPI_CSMODE_MODE_OFF                 )  \
                                                 )

 /* ===== QSPI VERSION Register definition ===== */
#define QSPI_VERSION_NUM                   BITS(0,31)

 /* ===== QSPI DELAY0 Register definition ===== */
#define QSPI_DELAY0_CSSCK_MASK             BITS(0,7)   /*!< QSPI DELAY0: CSSCK Bit Mask */
#define QSPI_DELAY0_CSSCK_OFS              0U          /*!< QSPI DELAY0: CSSCK Bit Offset */
#define QSPI_DELAY0_CSSCK(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0)) /*!< QSPI DELAY0: CSSCK Bit Value */
#define QSPI_DELAY0_SCKCS_MASK             BITS(16,23) /*!< QSPI DELAY0: SCKCS Bit Mask */
#define QSPI_DELAY0_SCKCS_OFS              16U         /*!< QSPI DELAY0: SCKCS Bit Offset */
#define QSPI_DELAY0_SCKCS(regval)          (BITS(16,23) & ((uint32_t)(regval) << 16)) /*!< QSPI DELAY0: SCKCS Bit
                                                                                           Value */

 /* ===== QSPI DELAY1 Register definition ===== */
#define QSPI_DELAY1_INTERCS_MASK           BITS(0,7)   /*!< QSPI DELAY1: INTERCS Bit Mask */
#define QSPI_DELAY1_INTERCS_OFS            0U          /*!< QSPI DELAY1: INTERCS Bit Offset */
#define QSPI_DELAY1_INTERCS(regval)        (BITS(0,7) & ((uint32_t)(regval) << 0)) /*!< QSPI DELAY1: INTERCS Bit
                                                                                        Value */
#define QSPI_DELAY1_INTERXFR_MASK          BITS(16,23) /*!< QSPI DELAY1: INTERXFR Bit Mask */
#define QSPI_DELAY1_INTERXFR_OFS           16U         /*!< QSPI DELAY1: INTERXFR Bit Offset */
#define QSPI_DELAY1_INTERXFR(regval)       (BITS(16,23) & ((uint32_t)(regval) << 16)) /*!< QSPI DELAY1: INTERXFR Bit
                                                                                           Value */

 /* ===== QSPI FIFO_NUM Register definition ===== */
#define QSPI_FIFO_NUM_TX                   BITS(0,4)
#define QSPI_FIFO_NUM_RX                   BITS(16,20)

 /* ===== QSPI TSIZE Register definition ===== */
#define QSPI_TSIZE_NUM_MASK                BITS(0,31) /*!< QSPI TSIZE: NUM Bit Mask */
#define QSPI_TSIZE_NUM_OFS                 0U         /*!< QSPI TSIZE: NUM Bit Offset */
#define QSPI_TSIZE_NUM(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< QSPI TSIZE: NUM Bit Value */

 /* ===== QSPI RSIZE Register definition ===== */
#define QSPI_RSIZE_NUM_MASK                BITS(0,31) /*!< QSPI RSIZE: NUM Bit Mask */
#define QSPI_RSIZE_NUM_OFS                 0U         /*!< QSPI RSIZE: NUM Bit Offset */
#define QSPI_RSIZE_NUM(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< QSPI RSIZE: NUM Bit Value */

 /* ===== QSPI FMT Register definition ===== */
#define QSPI_FMT_PROTO_MASK                BITS(0,1)         /*!< QSPI FMT: PROTO Bit Mask */
#define QSPI_FMT_PROTO_OFS                 0U                /*!< QSPI FMT: PROTO Bit Offset */
#define QSPI_FMT_PROTO(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0)) /*!< QSPI FMT: PROTO Bit Value */
#define QSPI_FMT_PROTO_SINGLE              QSPI_FMT_PROTO(0) /*!< SINGLE */
#define QSPI_FMT_PROTO_DUAL                QSPI_FMT_PROTO(1) /*!< DUAL */
#define QSPI_FMT_PROTO_QUAD                QSPI_FMT_PROTO(2) /*!< QUAD */
#define QSPI_FMT_PROTO_OCTOL               QSPI_FMT_PROTO(3) /*!< OCTOL */
#define QSPI_FMT_PROTO_X16                 QSPI_FMT_PROTO(4) /*!< X16 */
#define QSPI_FMT_PROTO_HDS                 QSPI_FMT_PROTO(7) /*!< HDS */

/**
  * @brief Check the QSPI spi_fmt proto bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid proto bits.
  *      - 1 This is a valid proto bits.
  */
#define IS_QSPI_SPI_FMT_PROTO(regval)                  (\
                                            ((regval) == QSPI_FMT_PROTO_SINGLE              ) || \
                                            ((regval) == QSPI_FMT_PROTO_DUAL                ) || \
                                            ((regval) == QSPI_FMT_PROTO_QUAD                ) || \
                                            ((regval) == QSPI_FMT_PROTO_OCTOL               ) || \
                                            ((regval) == QSPI_FMT_PROTO_X16                 ) || \
                                            ((regval) == QSPI_FMT_PROTO_HDS                 )  \
                                                 )

#define QSPI_FMT_ENDIAN                    BIT(2) /*!< SPI endianness bit:(normal mode non-xip) - 1'b0: MSB: Transmit
                                                       bit most-significant bit (MSB) first - 1'b1: LSB: Transmit bit
                                                       least-significant bit (LSB) first */
#define QSPI_FMT_ENDIAN_OFS                2U     /*!< QSPI FMT: ENDIAN Bit Offset */
#define QSPI_FMT_ENDIAN_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2)) /*!< QSPI FMT: ENDIAN Bit Value */
#define QSPI_FMT_ENDIAN_MSB                0x0UL  /*!< MSB */
#define QSPI_FMT_ENDIAN_LSB                BIT(2) /*!< LSB */

/**
  * @brief Check the QSPI spi_fmt endian bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid endian bit.
  *      - 1 This is a valid endian bit.
  */
#define IS_QSPI_SPI_FMT_ENDIAN(regval)                 (\
                                           ((regval) == QSPI_FMT_ENDIAN_MSB                 ) || \
                                           ((regval) == QSPI_FMT_ENDIAN_LSB                 )  \
                                                 )

#define QSPI_FMT_DIR                       BIT(3) /*!< SPI I/O direction. This is reset to 1 for flash-enabled SPI
                                                       controllers, 0 otherwise.(normal mode non-xip) - 1'b0: RX: Rx:
                                                       For dual and quad protocols, the DQ pins are tri-stated. For
                                                       the single protocol, the DQ0 pin is driven with the transmit
                                                       data as normal. - 1'b1: TX: Tx: The receive FIFO is not
                                                       populated. */
#define QSPI_FMT_DIR_OFS                   3U     /*!< QSPI FMT: DIR Bit Offset */
#define QSPI_FMT_DIR_VAL(regval)           (BIT(3) & ((uint32_t)(regval) << 3)) /*!< QSPI FMT: DIR Bit Value */
#define QSPI_FMT_DIR_RX                    0x0UL  /*!< RX */
#define QSPI_FMT_DIR_TX                    BIT(3) /*!< TX */

/**
  * @brief Check the QSPI spi_fmt dir bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dir bit.
  *      - 1 This is a valid dir bit.
  */
#define IS_QSPI_SPI_FMT_DIR(regval)                    (\
                                              ((regval) == QSPI_FMT_DIR_RX                  ) || \
                                              ((regval) == QSPI_FMT_DIR_TX                  )  \
                                                 )

#define QSPI_FMT_PROTO_HI                  BIT(4) /*!< This bit field is used to extend the SPI_FMT.spi_proto
                                                       register to the high bits belonging to SPI_FMT.spi_proto */
#define QSPI_FMT_PROTO_HI_OFS              4U     /*!< QSPI FMT: PROTO_HI Bit Offset */
#define QSPI_FMT_PROTO_HI_VAL(regval)      (BIT(4) & ((uint32_t)(regval) << 4)) /*!< QSPI FMT: PROTO_HI Bit Value */
#define QSPI_FMT_ENDIAN_BYTE               BIT(5) /*!< SPI endianness for byte:(normal mode non-xip) - 1'b0: MSB:
                                                       Transmit byte most-significant bit (MSB) first - 1'b1: LSB:
                                                       Transmit byte least-significant bit (LSB) first */
#define QSPI_FMT_ENDIAN_BYTE_OFS           5U     /*!< QSPI FMT: ENDIAN_BYTE Bit Offset */
#define QSPI_FMT_ENDIAN_BYTE_VAL(regval)   (BIT(5) & ((uint32_t)(regval) << 5)) /*!< QSPI FMT: ENDIAN_BYTE Bit Value */
#define QSPI_FMT_ENDIAN_BYTE_MSB           0x0UL  /*!< MSB */
#define QSPI_FMT_ENDIAN_BYTE_LSB           BIT(5) /*!< LSB */

/**
  * @brief Check the QSPI spi_fmt endian_byte bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid endian_byte bit.
  *      - 1 This is a valid endian_byte bit.
  */
#define IS_QSPI_SPI_FMT_ENDIAN_BYTE(regval)            (\
                                      ((regval) == QSPI_FMT_ENDIAN_BYTE_MSB                 ) || \
                                      ((regval) == QSPI_FMT_ENDIAN_BYTE_LSB                 )  \
                                                 )

#define QSPI_FMT_LEN_MASK                  BITS(16,21)      /*!< QSPI FMT: LEN Bit Mask */
#define QSPI_FMT_LEN_OFS                   16U              /*!< QSPI FMT: LEN Bit Offset */
#define QSPI_FMT_LEN(regval)               (BITS(16,21) & ((uint32_t)(regval) << 16)) /*!< QSPI FMT: LEN Bit Value */
#define QSPI_FMT_LEN_8B                    QSPI_FMT_LEN(8)  /*!< 8B */
#define QSPI_FMT_LEN_16B                   QSPI_FMT_LEN(16) /*!< 16B */
#define QSPI_FMT_LEN_32B                   QSPI_FMT_LEN(32) /*!< 32B */

/**
  * @brief Check the QSPI spi_fmt len bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid len bits.
  *      - 1 This is a valid len bits.
  */
#define IS_QSPI_SPI_FMT_LEN(regval)                    (\
                                              ((regval) == QSPI_FMT_LEN_8B                  ) || \
                                              ((regval) == QSPI_FMT_LEN_16B                 ) || \
                                              ((regval) == QSPI_FMT_LEN_32B                 )  \
                                                 )

 /* ===== QSPI TXDATA Register definition ===== */
#define QSPI_TXDATA_VAL_MASK               BITS(0,31) /*!< QSPI TXDATA: VAL Bit Mask */
#define QSPI_TXDATA_VAL_OFS                0U         /*!< QSPI TXDATA: VAL Bit Offset */
#define QSPI_TXDATA_VAL(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< QSPI TXDATA: VAL Bit Value */

 /* ===== QSPI RXDATA Register definition ===== */
#define QSPI_RXDATA_VAL                    BITS(0,31)

 /* ===== QSPI TX_MARK Register definition ===== */
#define QSPI_TX_MARK_NUM_MASK              BITS(0,4) /*!< QSPI TX MARK: NUM Bit Mask */
#define QSPI_TX_MARK_NUM_OFS               0U        /*!< QSPI TX MARK: NUM Bit Offset */
#define QSPI_TX_MARK_NUM(regval)           (BITS(0,4) & ((uint32_t)(regval) << 0)) /*!< QSPI TX MARK: NUM Bit Value */

 /* ===== QSPI RX_MARK Register definition ===== */
#define QSPI_RX_MARK_NUM_MASK              BITS(0,4) /*!< QSPI RX MARK: NUM Bit Mask */
#define QSPI_RX_MARK_NUM_OFS               0U        /*!< QSPI RX MARK: NUM Bit Offset */
#define QSPI_RX_MARK_NUM(regval)           (BITS(0,4) & ((uint32_t)(regval) << 0)) /*!< QSPI RX MARK: NUM Bit Value */

 /* ===== QSPI IE Register definition ===== */
#define QSPI_IE_TX                         BIT(0) /*!< Transmit watermark enable(normal mode non-xip) - 1'b0: disable
                                                       - 1'b1: enable */
#define QSPI_IE_TX_OFS                     0U     /*!< QSPI IE: TX Bit Offset */
#define QSPI_IE_TX_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0)) /*!< QSPI IE: TX Bit Value */
#define QSPI_IE_TX_DISABLE                 0x0UL  /*!< DISABLE */
#define QSPI_IE_TX_ENABLE                  BIT(0) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie tx bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx bit.
  *      - 1 This is a valid tx bit.
  */
#define IS_QSPI_SPI_IE_TX(regval)                     (\
                                               ((regval) == QSPI_IE_TX_DISABLE             ) || \
                                               ((regval) == QSPI_IE_TX_ENABLE              )  \
                                                 )

#define QSPI_IE_RX                         BIT(1) /*!< Receive watermark enable(normal mode non-xip) - 1'b0: disable
                                                       - 1'b1: enable */
#define QSPI_IE_RX_OFS                     1U     /*!< QSPI IE: RX Bit Offset */
#define QSPI_IE_RX_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1)) /*!< QSPI IE: RX Bit Value */
#define QSPI_IE_RX_DISABLE                 0x0UL  /*!< DISABLE */
#define QSPI_IE_RX_ENABLE                  BIT(1) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie rx bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx bit.
  *      - 1 This is a valid rx bit.
  */
#define IS_QSPI_SPI_IE_RX(regval)                     (\
                                               ((regval) == QSPI_IE_RX_DISABLE             ) || \
                                               ((regval) == QSPI_IE_RX_ENABLE              )  \
                                                 )

#define QSPI_IE_TX_UDR                     BIT(2) /*!< txudr error irq enable(normal mode non-xip) - 1'b0: disable -
                                                       1'b1: enable */
#define QSPI_IE_TX_UDR_OFS                 2U     /*!< QSPI IE: TX_UDR Bit Offset */
#define QSPI_IE_TX_UDR_VAL(regval)         (BIT(2) & ((uint32_t)(regval) << 2)) /*!< QSPI IE: TX_UDR Bit Value */
#define QSPI_IE_TX_UDR_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_IE_TX_UDR_ENABLE              BIT(2) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie tx_udr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_udr bit.
  *      - 1 This is a valid tx_udr bit.
  */
#define IS_QSPI_SPI_IE_TX_UDR(regval)                 (\
                                           ((regval) == QSPI_IE_TX_UDR_DISABLE             ) || \
                                           ((regval) == QSPI_IE_TX_UDR_ENABLE              )  \
                                                 )

#define QSPI_IE_RX_OVR                     BIT(3) /*!< rxovr error irq enable(normal mode non-xip) - 1'b0: disable -
                                                       1'b1: enable */
#define QSPI_IE_RX_OVR_OFS                 3U     /*!< QSPI IE: RX_OVR Bit Offset */
#define QSPI_IE_RX_OVR_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3)) /*!< QSPI IE: RX_OVR Bit Value */
#define QSPI_IE_RX_OVR_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_IE_RX_OVR_ENABLE              BIT(3) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie rx_ovr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_ovr bit.
  *      - 1 This is a valid rx_ovr bit.
  */
#define IS_QSPI_SPI_IE_RX_OVR(regval)                 (\
                                           ((regval) == QSPI_IE_RX_OVR_DISABLE             ) || \
                                           ((regval) == QSPI_IE_RX_OVR_ENABLE              )  \
                                                 )

#define QSPI_IE_RX_UDR                     BIT(4) /*!< rxudr error irq enable(normal mode non-xip) - 1'b0: disable -
                                                       1'b1: enable */
#define QSPI_IE_RX_UDR_OFS                 4U     /*!< QSPI IE: RX_UDR Bit Offset */
#define QSPI_IE_RX_UDR_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4)) /*!< QSPI IE: RX_UDR Bit Value */
#define QSPI_IE_RX_UDR_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_IE_RX_UDR_ENABLE              BIT(4) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie rx_udr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_udr bit.
  *      - 1 This is a valid rx_udr bit.
  */
#define IS_QSPI_SPI_IE_RX_UDR(regval)                 (\
                                           ((regval) == QSPI_IE_RX_UDR_DISABLE             ) || \
                                           ((regval) == QSPI_IE_RX_UDR_ENABLE              )  \
                                                 )

#define QSPI_IE_TX_OVR                     BIT(5) /*!< txovr error irq enable(normal mode non-xip) - 1'b0: disable -
                                                       1'b1: enable */
#define QSPI_IE_TX_OVR_OFS                 5U     /*!< QSPI IE: TX_OVR Bit Offset */
#define QSPI_IE_TX_OVR_VAL(regval)         (BIT(5) & ((uint32_t)(regval) << 5)) /*!< QSPI IE: TX_OVR Bit Value */
#define QSPI_IE_TX_OVR_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_IE_TX_OVR_ENABLE              BIT(5) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie tx_ovr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_ovr bit.
  *      - 1 This is a valid tx_ovr bit.
  */
#define IS_QSPI_SPI_IE_TX_OVR(regval)                 (\
                                           ((regval) == QSPI_IE_TX_OVR_DISABLE             ) || \
                                           ((regval) == QSPI_IE_TX_OVR_ENABLE              )  \
                                                 )

#define QSPI_IE_DONE                       BIT(7) /*!< spi tx done & TX fifo is empty irq enable(normal mode non-xip)
                                                       - 1'b0: disable - 1'b1: enable */
#define QSPI_IE_DONE_OFS                   7U     /*!< QSPI IE: DONE Bit Offset */
#define QSPI_IE_DONE_VAL(regval)           (BIT(7) & ((uint32_t)(regval) << 7)) /*!< QSPI IE: DONE Bit Value */
#define QSPI_IE_DONE_DISABLE               0x0UL  /*!< DISABLE */
#define QSPI_IE_DONE_ENABLE                BIT(7) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie done bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid done bit.
  *      - 1 This is a valid done bit.
  */
#define IS_QSPI_SPI_IE_DONE(regval)                   (\
                                             ((regval) == QSPI_IE_DONE_DISABLE             ) || \
                                             ((regval) == QSPI_IE_DONE_ENABLE              )  \
                                                 )

#define QSPI_IE_TX_DONE                    BIT(11) /*!< spi tx done irq enable(normal mode non-xip) - 1'b0: disable -
                                                        1'b1: enable */
#define QSPI_IE_TX_DONE_OFS                11U     /*!< QSPI IE: TX_DONE Bit Offset */
#define QSPI_IE_TX_DONE_VAL(regval)        (BIT(11) & ((uint32_t)(regval) << 11)) /*!< QSPI IE: TX_DONE Bit Value */
#define QSPI_IE_TX_DONE_DISABLE            0x0UL   /*!< DISABLE */
#define QSPI_IE_TX_DONE_ENABLE             BIT(11) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie tx_done bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_done bit.
  *      - 1 This is a valid tx_done bit.
  */
#define IS_QSPI_SPI_IE_TX_DONE(regval)                (\
                                          ((regval) == QSPI_IE_TX_DONE_DISABLE             ) || \
                                          ((regval) == QSPI_IE_TX_DONE_ENABLE              )  \
                                                 )

#define QSPI_IE_RX_DONE                    BIT(12) /*!< spi rx done irq enable(normal mode non-xip) - 1'b0: disable -
                                                        1'b1: enable */
#define QSPI_IE_RX_DONE_OFS                12U     /*!< QSPI IE: RX_DONE Bit Offset */
#define QSPI_IE_RX_DONE_VAL(regval)        (BIT(12) & ((uint32_t)(regval) << 12)) /*!< QSPI IE: RX_DONE Bit Value */
#define QSPI_IE_RX_DONE_DISABLE            0x0UL   /*!< DISABLE */
#define QSPI_IE_RX_DONE_ENABLE             BIT(12) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie rx_done bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_done bit.
  *      - 1 This is a valid rx_done bit.
  */
#define IS_QSPI_SPI_IE_RX_DONE(regval)                (\
                                          ((regval) == QSPI_IE_RX_DONE_DISABLE             ) || \
                                          ((regval) == QSPI_IE_RX_DONE_ENABLE              )  \
                                                 )

#define QSPI_IE_CFG_ERR                    BIT(14) /*!< spi config fame error irq enable(normal mode and-xip) - 1'b0:
                                                        disable - 1'b1: enable */
#define QSPI_IE_CFG_ERR_OFS                14U     /*!< QSPI IE: CFG_ERR Bit Offset */
#define QSPI_IE_CFG_ERR_VAL(regval)        (BIT(14) & ((uint32_t)(regval) << 14)) /*!< QSPI IE: CFG_ERR Bit Value */
#define QSPI_IE_CFG_ERR_DISABLE            0x0UL   /*!< DISABLE */
#define QSPI_IE_CFG_ERR_ENABLE             BIT(14) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_ie cfg_err bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cfg_err bit.
  *      - 1 This is a valid cfg_err bit.
  */
#define IS_QSPI_SPI_IE_CFG_ERR(regval)                (\
                                          ((regval) == QSPI_IE_CFG_ERR_DISABLE             ) || \
                                          ((regval) == QSPI_IE_CFG_ERR_ENABLE              )  \
                                                 )

 /* ===== QSPI IP Register definition ===== */
#define QSPI_IP_TX                         BIT(0) /*!< Transmit watermark irq pending(normal mode non-xip) */
#define QSPI_IP_RX                         BIT(1) /*!< Receive watermark irq pending(normal mode non-xip) */

 /* ===== QSPI STATUS Register definition ===== */
#define QSPI_STATUS_BUSY                   BIT(0) /*!< SPI Transmit is busy (master/slave)(normal mode non-xip) */
#define QSPI_STATUS_RX_OVR                 BIT(2) /*!< pi rx fifo Overrun flag:(normal mode non-xip) - 1'b0: no over
                                                       - 1'b1: yes: over Note: Software write 1 clear 0 */
#define QSPI_STATUS_RX_OVR_OFS             2U     /*!< QSPI STATUS: RX_OVR Bit Offset */
#define QSPI_STATUS_RX_OVR_VAL(regval)     (BIT(2) & ((uint32_t)(regval) << 2)) /*!< QSPI STATUS: RX_OVR Bit Value */
#define QSPI_STATUS_RX_OVR_NO              0x0UL  /*!< NO */
#define QSPI_STATUS_RX_OVR_YES             BIT(2) /*!< YES */

/**
  * @brief Check the QSPI spi_status rx_ovr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_ovr bit.
  *      - 1 This is a valid rx_ovr bit.
  */
#define IS_QSPI_SPI_STATUS_RX_OVR(regval)                 (\
                                           ((regval) == QSPI_STATUS_RX_OVR_NO                  ) || \
                                           ((regval) == QSPI_STATUS_RX_OVR_YES                 )  \
                                                 )

#define QSPI_STATUS_TX_UDR                 BIT(3) /*!< spi tx fifo Underrun flag:(normal mode non-xip) - 1'b0: no
                                                       under err - 1'b1: yes: under err Note: Software write 1 clear
                                                       0 */
#define QSPI_STATUS_TX_UDR_OFS             3U     /*!< QSPI STATUS: TX_UDR Bit Offset */
#define QSPI_STATUS_TX_UDR_VAL(regval)     (BIT(3) & ((uint32_t)(regval) << 3)) /*!< QSPI STATUS: TX_UDR Bit Value */
#define QSPI_STATUS_TX_UDR_NO              0x0UL  /*!< NO */
#define QSPI_STATUS_TX_UDR_YES             BIT(3) /*!< YES */

/**
  * @brief Check the QSPI spi_status tx_udr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_udr bit.
  *      - 1 This is a valid tx_udr bit.
  */
#define IS_QSPI_SPI_STATUS_TX_UDR(regval)                 (\
                                           ((regval) == QSPI_STATUS_TX_UDR_NO                  ) || \
                                           ((regval) == QSPI_STATUS_TX_UDR_YES                 )  \
                                                 )

#define QSPI_STATUS_TX_FULL                BIT(4) /*!< tx_fifo full flag(normal mode non-xip) */
#define QSPI_STATUS_RX_EMPTY               BIT(5) /*!< rx fifo empty flag(normal mode non-xip) */
#define QSPI_STATUS_RX_UDR                 BIT(9) /*!< spi rx fifo udr flag:(normal mode non-xip) - 1'b0: no over -
                                                       1'b1: yes: over Note: Software write 1 clear 0 */
#define QSPI_STATUS_RX_UDR_OFS             9U     /*!< QSPI STATUS: RX_UDR Bit Offset */
#define QSPI_STATUS_RX_UDR_VAL(regval)     (BIT(9) & ((uint32_t)(regval) << 9)) /*!< QSPI STATUS: RX_UDR Bit Value */
#define QSPI_STATUS_RX_UDR_NO              0x0UL  /*!< NO */
#define QSPI_STATUS_RX_UDR_YES             BIT(9) /*!< YES */

/**
  * @brief Check the QSPI spi_status rx_udr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_udr bit.
  *      - 1 This is a valid rx_udr bit.
  */
#define IS_QSPI_SPI_STATUS_RX_UDR(regval)                 (\
                                           ((regval) == QSPI_STATUS_RX_UDR_NO                  ) || \
                                           ((regval) == QSPI_STATUS_RX_UDR_YES                 )  \
                                                 )

#define QSPI_STATUS_TX_OVR                 BIT(10) /*!< spi tx fifo ovr flag:(normal mode non-xip) - 1'b0: no under
                                                        err - 1'b1: yes: under err Note: Software write 1 clear 0 */
#define QSPI_STATUS_TX_OVR_OFS             10U     /*!< QSPI STATUS: TX_OVR Bit Offset */
#define QSPI_STATUS_TX_OVR_VAL(regval)     (BIT(10) & ((uint32_t)(regval) << 10)) /*!< QSPI STATUS: TX_OVR Bit Value */
#define QSPI_STATUS_TX_OVR_NO              0x0UL   /*!< NO */
#define QSPI_STATUS_TX_OVR_YES             BIT(10) /*!< YES */

/**
  * @brief Check the QSPI spi_status tx_ovr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_ovr bit.
  *      - 1 This is a valid tx_ovr bit.
  */
#define IS_QSPI_SPI_STATUS_TX_OVR(regval)                 (\
                                           ((regval) == QSPI_STATUS_TX_OVR_NO                  ) || \
                                           ((regval) == QSPI_STATUS_TX_OVR_YES                 )  \
                                                 )

#define QSPI_STATUS_TX_EMPTY               BIT(11) /*!< tx fifo empty flag(normal mode non-xip) */
#define QSPI_STATUS_RX_FULL                BIT(12) /*!< rx fifo full flag(normal mode non-xip) */
#define QSPI_STATUS_DONE                   BIT(13) /*!< spi tx done & tx fifo is empty(normal mode non-xip) Note:
                                                        Software write 1 clear 0 */
#define QSPI_STATUS_DONE_OFS               13U     /*!< QSPI STATUS: DONE Bit Offset */
#define QSPI_STATUS_DONE_VAL(regval)       (BIT(13) & ((uint32_t)(regval) << 13)) /*!< QSPI STATUS: DONE Bit Value */
#define QSPI_STATUS_TX_DONE                BIT(17) /*!< spi tx done(normal mode non-xip) Note: Software write 1 clear
                                                        0 */
#define QSPI_STATUS_TX_DONE_OFS            17U     /*!< QSPI STATUS: TX_DONE Bit Offset */
#define QSPI_STATUS_TX_DONE_VAL(regval)    (BIT(17) & ((uint32_t)(regval) << 17)) /*!< QSPI STATUS: TX_DONE Bit Value */
#define QSPI_STATUS_RX_DONE                BIT(18) /*!< spi rx done(normal mode non-xip) Note: Software write 1 clear
                                                        0 */
#define QSPI_STATUS_RX_DONE_OFS            18U     /*!< QSPI STATUS: RX_DONE Bit Offset */
#define QSPI_STATUS_RX_DONE_VAL(regval)    (BIT(18) & ((uint32_t)(regval) << 18)) /*!< QSPI STATUS: RX_DONE Bit Value */
#define QSPI_STATUS_CFG_ERR                BIT(20) /*!< spi_cfg_err(normal mode or xip) Note: Software write 1 clear
                                                        0 */
#define QSPI_STATUS_CFG_ERR_OFS            20U     /*!< QSPI STATUS: CFG_ERR Bit Offset */
#define QSPI_STATUS_CFG_ERR_VAL(regval)    (BIT(20) & ((uint32_t)(regval) << 20)) /*!< QSPI STATUS: CFG_ERR Bit Value */

 /* ===== QSPI SDR_SCKSAMPLE Register definition ===== */
#define QSPI_SDR_SCKSAMPLE_SDR_SCKSAMPLE_MASK   BITS(0,11) /*!< QSPI SDR SCKSAMPLE: SDR_SCKSAMPLE Bit Mask */
#define QSPI_SDR_SCKSAMPLE_SDR_SCKSAMPLE_OFS    0U         /*!< QSPI SDR SCKSAMPLE: SDR_SCKSAMPLE Bit Offset */
#define QSPI_SDR_SCKSAMPLE_SDR_SCKSAMPLE(regval)    (BITS(0,11) & ((uint32_t)(regval) << 0))
        /*!< QSPI SDR SCKSAMPLE: SDR_SCKSAMPLE Bit Value */

 /* ===== QSPI CR Register definition ===== */
#define QSPI_CR_MODE                       BIT(0) /*!< SPI Master Mode selection Select - 1'b0: slave - 1'b1: master */
#define QSPI_CR_MODE_OFS                   0U     /*!< QSPI CR: MODE Bit Offset */
#define QSPI_CR_MODE_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0)) /*!< QSPI CR: MODE Bit Value */
#define QSPI_CR_MODE_SLAVE                 0x0UL  /*!< SLAVE */
#define QSPI_CR_MODE_MASTER                BIT(0) /*!< MASTER */

/**
  * @brief Check the QSPI spi_cr mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid mode bit.
  *      - 1 This is a valid mode bit.
  */
#define IS_QSPI_SPI_CR_MODE(regval)                   (\
                                             ((regval) == QSPI_CR_MODE_SLAVE               ) || \
                                             ((regval) == QSPI_CR_MODE_MASTER              )  \
                                                 )

#define QSPI_CR_DMA                        BIT(1) /*!< DMA mode enable - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_DMA_OFS                    1U     /*!< QSPI CR: DMA Bit Offset */
#define QSPI_CR_DMA_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1)) /*!< QSPI CR: DMA Bit Value */
#define QSPI_CR_DMA_DISABLE                0x0UL  /*!< DISABLE */
#define QSPI_CR_DMA_ENABLE                 BIT(1) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr dma bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma bit.
  *      - 1 This is a valid dma bit.
  */
#define IS_QSPI_SPI_CR_DMA(regval)                    (\
                                              ((regval) == QSPI_CR_DMA_DISABLE             ) || \
                                              ((regval) == QSPI_CR_DMA_ENABLE              )  \
                                                 )

#define QSPI_CR_DDR                        BIT(2) /*!< Double Data Rate (DDR) mode enable , slave mode not support -
                                                       1'b0: disable - 1'b1: enable */
#define QSPI_CR_DDR_OFS                    2U     /*!< QSPI CR: DDR Bit Offset */
#define QSPI_CR_DDR_VAL(regval)            (BIT(2) & ((uint32_t)(regval) << 2)) /*!< QSPI CR: DDR Bit Value */
#define QSPI_CR_DDR_DISABLE                0x0UL  /*!< DISABLE */
#define QSPI_CR_DDR_ENABLE                 BIT(2) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr ddr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid ddr bit.
  *      - 1 This is a valid ddr bit.
  */
#define IS_QSPI_SPI_CR_DDR(regval)                    (\
                                              ((regval) == QSPI_CR_DDR_DISABLE             ) || \
                                              ((regval) == QSPI_CR_DDR_ENABLE              )  \
                                                 )

#define QSPI_CR_CSI                        BIT(3) /*!< Internal slave select (slave mode vaild) - 1'b0: on - 1'b1:
                                                       off */
#define QSPI_CR_CSI_OFS                    3U     /*!< QSPI CR: CSI Bit Offset */
#define QSPI_CR_CSI_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3)) /*!< QSPI CR: CSI Bit Value */
#define QSPI_CR_CSI_ON                     0x0UL  /*!< ON */
#define QSPI_CR_CSI_OFF                    BIT(3) /*!< OFF */

/**
  * @brief Check the QSPI spi_cr csi bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid csi bit.
  *      - 1 This is a valid csi bit.
  */
#define IS_QSPI_SPI_CR_CSI(regval)                    (\
                                              ((regval) == QSPI_CR_CSI_ON                  ) || \
                                              ((regval) == QSPI_CR_CSI_OFF                 )  \
                                                 )

#define QSPI_CR_CSOE                       BIT(4) /*!< CS output enable - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_CSOE_OFS                   4U     /*!< QSPI CR: CSOE Bit Offset */
#define QSPI_CR_CSOE_VAL(regval)           (BIT(4) & ((uint32_t)(regval) << 4)) /*!< QSPI CR: CSOE Bit Value */
#define QSPI_CR_CSOE_DISABLE               0x0UL  /*!< DISABLE */
#define QSPI_CR_CSOE_ENABLE                BIT(4) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr csoe bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid csoe bit.
  *      - 1 This is a valid csoe bit.
  */
#define IS_QSPI_SPI_CR_CSOE(regval)                   (\
                                             ((regval) == QSPI_CR_CSOE_DISABLE             ) || \
                                             ((regval) == QSPI_CR_CSOE_ENABLE              )  \
                                                 )

#define QSPI_CR_SSM                        BIT(5) /*!< Software slave management - 1'b0: hard - 1'b1: soft */
#define QSPI_CR_SSM_OFS                    5U     /*!< QSPI CR: SSM Bit Offset */
#define QSPI_CR_SSM_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5)) /*!< QSPI CR: SSM Bit Value */
#define QSPI_CR_SSM_HARD                   0x0UL  /*!< HARD */
#define QSPI_CR_SSM_SOFT                   BIT(5) /*!< SOFT */

/**
  * @brief Check the QSPI spi_cr ssm bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid ssm bit.
  *      - 1 This is a valid ssm bit.
  */
#define IS_QSPI_SPI_CR_SSM(regval)                    (\
                                              ((regval) == QSPI_CR_SSM_HARD                ) || \
                                              ((regval) == QSPI_CR_SSM_SOFT                )  \
                                                 )

#define QSPI_CR_DMA_TX                     BIT(8) /*!< ST dma tx enable - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_DMA_TX_OFS                 8U     /*!< QSPI CR: DMA_TX Bit Offset */
#define QSPI_CR_DMA_TX_VAL(regval)         (BIT(8) & ((uint32_t)(regval) << 8)) /*!< QSPI CR: DMA_TX Bit Value */
#define QSPI_CR_DMA_TX_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_CR_DMA_TX_ENABLE              BIT(8) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr dma_tx bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_tx bit.
  *      - 1 This is a valid dma_tx bit.
  */
#define IS_QSPI_SPI_CR_DMA_TX(regval)                 (\
                                           ((regval) == QSPI_CR_DMA_TX_DISABLE             ) || \
                                           ((regval) == QSPI_CR_DMA_TX_ENABLE              )  \
                                                 )

#define QSPI_CR_DMA_RX                     BIT(9) /*!< ST dma rx enable - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_DMA_RX_OFS                 9U     /*!< QSPI CR: DMA_RX Bit Offset */
#define QSPI_CR_DMA_RX_VAL(regval)         (BIT(9) & ((uint32_t)(regval) << 9)) /*!< QSPI CR: DMA_RX Bit Value */
#define QSPI_CR_DMA_RX_DISABLE             0x0UL  /*!< DISABLE */
#define QSPI_CR_DMA_RX_ENABLE              BIT(9) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr dma_rx bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_rx bit.
  *      - 1 This is a valid dma_rx bit.
  */
#define IS_QSPI_SPI_CR_DMA_RX(regval)                 (\
                                           ((regval) == QSPI_CR_DMA_RX_DISABLE             ) || \
                                           ((regval) == QSPI_CR_DMA_RX_ENABLE              )  \
                                                 )

#define QSPI_CR_DMA_RCONTINOUS_MODE        BIT(10) /*!< ST dma rxcontinous mode - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_DMA_RCONTINOUS_MODE_OFS    10U     /*!< QSPI CR: DMA_RCONTINOUS_MODE Bit Offset */
#define QSPI_CR_DMA_RCONTINOUS_MODE_VAL(regval) (BIT(10) & ((uint32_t)(regval) << 10)) /*!< QSPI CR:
                                                                                            DMA_RCONTINOUS_MODE Bit
                                                                                            Value */
#define QSPI_CR_DMA_RCONTINOUS_MODE_DISABLE 0x0UL  /*!< DISABLE */
#define QSPI_CR_DMA_RCONTINOUS_MODE_ENABLE BIT(10) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr dma_rcontinous_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_rcontinous_mode bit.
  *      - 1 This is a valid dma_rcontinous_mode bit.
  */
#define IS_QSPI_SPI_CR_DMA_RCONTINOUS_MODE(regval)    (\
                              ((regval) == QSPI_CR_DMA_RCONTINOUS_MODE_DISABLE             ) || \
                              ((regval) == QSPI_CR_DMA_RCONTINOUS_MODE_ENABLE              )  \
                                                 )

#define QSPI_CR_DMA_TCONTINOUS_MODE        BIT(11) /*!< ST dma txcontinous mode - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_DMA_TCONTINOUS_MODE_OFS    11U     /*!< QSPI CR: DMA_TCONTINOUS_MODE Bit Offset */
#define QSPI_CR_DMA_TCONTINOUS_MODE_VAL(regval) (BIT(11) & ((uint32_t)(regval) << 11)) /*!< QSPI CR:
                                                                                            DMA_TCONTINOUS_MODE Bit
                                                                                            Value */
#define QSPI_CR_DMA_TCONTINOUS_MODE_DISABLE 0x0UL  /*!< DISABLE */
#define QSPI_CR_DMA_TCONTINOUS_MODE_ENABLE BIT(11) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr dma_tcontinous_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_tcontinous_mode bit.
  *      - 1 This is a valid dma_tcontinous_mode bit.
  */
#define IS_QSPI_SPI_CR_DMA_TCONTINOUS_MODE(regval)    (\
                              ((regval) == QSPI_CR_DMA_TCONTINOUS_MODE_DISABLE             ) || \
                              ((regval) == QSPI_CR_DMA_TCONTINOUS_MODE_ENABLE              )  \
                                                 )

#define QSPI_CR_RECEIVE_DATA               BIT(13) /*!< RX fifo receive data enable - 1'b0: disable - 1'b1: enable */
#define QSPI_CR_RECEIVE_DATA_OFS           13U     /*!< QSPI CR: RECEIVE_DATA Bit Offset */
#define QSPI_CR_RECEIVE_DATA_VAL(regval)   (BIT(13) & ((uint32_t)(regval) << 13)) /*!< QSPI CR: RECEIVE_DATA Bit
                                                                                       Value */
#define QSPI_CR_RECEIVE_DATA_DISABLE       0x0UL   /*!< DISABLE */
#define QSPI_CR_RECEIVE_DATA_ENABLE        BIT(13) /*!< ENABLE */

/**
  * @brief Check the QSPI spi_cr receive_data bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid receive_data bit.
  *      - 1 This is a valid receive_data bit.
  */
#define IS_QSPI_SPI_CR_RECEIVE_DATA(regval)           (\
                                     ((regval) == QSPI_CR_RECEIVE_DATA_DISABLE             ) || \
                                     ((regval) == QSPI_CR_RECEIVE_DATA_ENABLE              )  \
                                                 )

/* ===== QSPI exported functions ===== */
/**
  * @brief      Initialize QSPI parameter.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_Struct QSPI parameter initialization stuct members of the structure.
  */
/* ===== QSPI exported functions ===== */
/**
  * @brief      Initialize QSPI parameter.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_Struct QSPI parameter initialization stuct members of the structure.
  */
void qspi_init(QSPI_TypeDef *QSPIx, QSPI_InitTypeDef *QSPI_Struct);

/**
  * @brief  Fills each QSPI_InitTypeDef member with its default value.
  * @param  QSPI_Struct pointer to a QSPI_InitTypeDef structure which will be initialized.
  */
void qspi_struct_init(QSPI_InitTypeDef *QSPI_Struct);

/**
  * @brief      Configures QSPI CS in slave mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx CS signal.
  *                     This parameter can be ENABLE or DISABLE.
  */
void qspi_ssm_switch(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief      Configures QSPI frame size .
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  FrameSize QSPI transmit one frame size.
  */
void qspi_frame_size_config(QSPI_TypeDef *QSPIx, uint32_t FrameSize);

/**
  * @brief      just QSPI bus width.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  BusWidth spi bus width.
  */
void qspi_bus_width_switch(QSPI_TypeDef *QSPIx, uint32_t BusWidth);

/**
  * @brief      just QSPI force enable.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  HrStatus spi hold/reset Status.
  * @param  WpStatus spi write protect Status.
  */
void qspi_force_enable(QSPI_TypeDef *QSPIx, ControlStatus HrStatus, ControlStatus WpStatus);

/**
  * @brief      Configures QSPI ddr mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx CS signal.
  *                     This parameter can be ENABLE or DISABLE.
  */
void qspi_ddr_mode_enable(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief      Configures QSPI Sample Point.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param SamplePoint Usage scenario: default value of 0, indicating a delay of 3 time units on top of the standard
  * sampling point in SDR mode, with a delay unit of the bus clock
  */
void qspi_rx_sdr_sample_config(QSPI_TypeDef *QSPIx, uint32_t SamplePoint);

/**
  * @brief      Configures QSPI  TX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Mark Interruption thresholds
  */
void qspi_txmark_config(QSPI_TypeDef *QSPIx, uint32_t Mark);

/**
  * @brief      Configures QSPI RX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Mark Interruption thresholds.
  */
void qspi_rxmark_config(QSPI_TypeDef *QSPIx, uint32_t Mark);

/**
  * @brief      Configures QSPI  TX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Size tx size
  */
void qspi_txsize_config(QSPI_TypeDef *QSPIx, uint32_t Size);

/**
  * @brief      Configures QSPI RX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Size rx size
  */
void qspi_rxsize_config(QSPI_TypeDef *QSPIx, uint32_t Size);

/**
  * @brief      Configures QSPI Direction
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Direction QSPI_FMT_DIR_TX,QSPI_FMT_DIR_RX.
  *  This parameter can be one of the following values
  *     \arg QSPI_FMT_DIR_TX Selects Tx transmission direction.
  *     \arg QSPI_FMT_DIR_RX Selects Rx receive direction.
  */
void qspi_direction_config(QSPI_TypeDef *QSPIx, uint32_t Direction);

/**
  * @brief      Enables or disables QSPI interrupts.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IE specifies the QSPI interrupt source to be enabled or disabled.
  *  This parameter can be one of the following values
  *     \arg QSPI_IE_TX
  *     \arg QSPI_IE_RX
  *     \arg QSPI_IE_TX_UDR
  *     \arg QSPI_IE_RX_OVR
  *     \arg QSPI_IE_RX_UDR
  *     \arg QSPI_IE_TX_OVR
  *     \arg QSPI_IE_DONE
  *     \arg QSPI_IE_TX_DONE
  *     \arg QSPI_IE_RX_DONE
  * @param  Status new state of the QSPIx peripheral.
  *                    This parameter can be ENABLE or DISABLE.
  */
void qspi_it_config(QSPI_TypeDef *QSPIx, uint32_t QSPI_IE, ControlStatus Status);

/**
  * @brief      Enables or disables QSPI interrupts.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IE specifies the QSPI interrupt source to be enabled or disabled.
  *     \arg QSPI_IE_TX
  *     \arg QSPI_IE_RX
  *     \arg QSPI_IE_TX_UDR
  *     \arg QSPI_IE_RX_OVR
  *     \arg QSPI_IE_RX_UDR
  *     \arg QSPI_IE_TX_OVR
  *     \arg QSPI_IE_DONE
  *     \arg QSPI_IE_TX_DONE
  *     \arg QSPI_IE_RX_DONE
  * @return The specified QSPI interrupt Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_it_config(QSPI_TypeDef *QSPIx, uint32_t QSPI_IE);

/**
  * @brief     Enables or disables the QSPI Half-duplex mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  */
void qspi_hds_cmd(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief     Checks whether the specified QSPI interrupt has occurred or not.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IP specifies the QSPI interrupt source to check.
  *     \arg QSPI_IP_TX
  *     \arg QSPI_IP_RX
  * @return The specified QSPI interrupt Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_ip_status(QSPI_TypeDef *QSPIx, uint32_t QSPI_IP);

/**
  * @brief      Checks whether the specified QSPI flag is set or not.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_FLAG specifies the QSPI flag to check.
  *    \arg QSPI_STATUS_BUSY
  *    \arg QSPI_STATUS_RX_OVR
  *    \arg QSPI_STATUS_TX_UDR
  *    \arg QSPI_STATUS_TX_FULL
  *    \arg QSPI_STATUS_RX_EMPTY
  *    \arg QSPI_STATUS_RX_UDR
  *    \arg QSPI_STATUS_TX_OVR
  *    \arg QSPI_STATUS_TX_EMPTY
  *    \arg QSPI_STATUS_RX_FULL
  *    \arg QSPI_STATUS_DONE
  *    \arg QSPI_STATUS_TX_DONE
  *    \arg QSPI_STATUS_RX_DONE
  * @return The specified QSPI flag Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_flag(QSPI_TypeDef *QSPIx, uint32_t QSPI_FLAG);

/**
  * @brief      Clears the specified QSPI flag.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_FLAG specifies the QSPI flag to clears.
  *    \arg QSPI_STATUS_RX_OVR
  *    \arg QSPI_STATUS_TX_UDR
  *    \arg QSPI_STATUS_RX_UDR
  *    \arg QSPI_STATUS_TX_OVR
  *    \arg QSPI_STATUS_DONE
  *    \arg QSPI_STATUS_TX_DONE
  *    \arg QSPI_STATUS_RX_DONE
  */
void qspi_clear_flag(QSPI_TypeDef *QSPIx, uint32_t QSPI_FLAG);

/**
  * @brief      Configures QSPI CS mode for the selected QSPI.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  CsMode specifies the chip select signal mode.
  *     \arg AUTO CS is automatically controlled by the hardware.
  *     \arg HOLD CS is controlled by CSID¡¢CSDef¡¢CSMode and QSPI_FCTRL.
  *     \arg OFF CS is controlled by CSID¡¢CSDef and CSMode.
  */
void qspi_cs_mode_config(QSPI_TypeDef *QSPIx, uint32_t CsMode);

/**
  * @brief      Configures QSPI CSID value.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  CsID configures the value of CSID.
  */
void qspi_csid_config(QSPI_TypeDef *QSPIx, uint32_t CsID);

/**
  * @brief      Configures QSPI delay0
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param Sckcs Specifies how many cycles are still valid at least after the last SCK clock edge, after the end of
  * sending data.
  * @param Cssck Specifies how many cycles are still valid at least after the last SCK clock edge, before the end of
  * sending data.
*/
void qspi_delay0_config(QSPI_TypeDef *QSPIx, uint32_t Sckcs, uint32_t Cssck);

/**
  * @brief      Configures QSPI delay1
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Intercs Specifies Minimum CS inactive time.
  * @param  Interxfr Specifies Maximum interframe delay.
  * \note       This only happen if QSPI_SCKMODE is configured to HOLD or OFF modes.
  */
void qspi_delay1_config(QSPI_TypeDef *QSPIx, uint32_t Intercs, uint32_t Interxfr);

/**
  * @brief      Transmits a Data through the QSPIx peripheral.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Data Data to be transmitted.
  */
void qspi_send_data(QSPI_TypeDef *QSPIx, uint32_t Data);

/**
  * @brief      QSPI receive data function.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return The value of the received data.
  */
uint32_t qspi_receive_data(QSPI_TypeDef *QSPIx);

/**
  * @brief      Read Tx FIFO Entry.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return the num of fifo entry.
  */
uint32_t qspi_tx_read_entry(QSPI_TypeDef *QSPIx);

/**
  * @brief      Read Rx FIFO Entry.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return the num of fifo entry.
  */
uint32_t qspi_rx_read_entry(QSPI_TypeDef *QSPIx);

/**
  * @brief  Transmit and Receive an amount of data in blocking mode(just support single line mode).
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  pTxData pointer to transmission data buffer
  * @param  pRxData pointer to reception data buffer
  * @return FlagStatus
  */
void qspi_transmit_receive(QSPI_TypeDef *QSPIx, uint8_t *pTxData, uint8_t *pRxData);

/**
  * @brief  Configure Chip Select
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  csid Chip select data line
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  * @return None
  */
void qspi_cs_enable(QSPI_TypeDef *QSPIx, uint8_t csid, ControlStatus Status);

/**
  * @brief  Configure rx fifo receive data enable
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  * @return None
  */
void qspi_rx_fifo_enable(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief QSPI tx dma start enable
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param Status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void qspi_tx_dma_start(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief QSPI rx dma start enable
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param Status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void qspi_rx_dma_start(QSPI_TypeDef *QSPIx, ControlStatus Status);

/**
  * @brief QSPI data width config
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param DateWidth data width.
  */
void qspi_data_width_config(QSPI_TypeDef *QSPIx, uint32_t DateWidth);

#ifdef __cplusplus
}
#endif

#endif
/* T0_QSPI_H */
