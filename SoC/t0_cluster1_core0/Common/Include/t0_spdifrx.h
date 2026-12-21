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

/*!
 * @file     t0_spdifrx.h
 * @brief    Nuclei RISC-V SDK SPDIFRX driver
 *
 * The SPDIFRX block receives an S/PDIF stream, recovers the symbol clock,
 * decodes the channel status, user and validity bits, and stores the audio
 * samples in the data registers of the selected data format. The captured
 * control data is available through the CSR register.
 */

#ifndef T0_SPDIFRX_H
#define T0_SPDIFRX_H

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---------------------------------------------- Init structures ---------------------------------------------- */

/**
 * @brief  SPDIFRX block configuration
 */
typedef struct {
    uint32_t rx_en;                 /*!< Specifies the SPDIFRX block enable */
    uint32_t rx_dma;                /*!< Specifies the SPDIFRX DMA enable for data flow */
    uint32_t audio_mode;            /*!< Specifies the SPDIFRX Stereo mode */
    uint32_t rx_data_format;        /*!< Specifies the SPDIFRX RX data format */
    uint32_t parity;                /*!< Specifies the parity error bit */
    uint32_t v_msk;                 /*!< Specifies validity bit */
    uint32_t cu_msk;                /*!< Specifies channel status and user bits */
    uint32_t pt_msk;                /*!< Specifies preamble type bits */
    uint32_t cb_dma_en;             /*!< Specifies Control buffer DMA enable for control flow */
    uint32_t ch_sel;                /*!< Specifies Channel selection */
    uint32_t nbtr;                  /*!< Specifies Maximum allowed re-tries during synchronization phase */
    uint32_t wfa;                   /*!< Specifies Wait for activity */
    uint32_t in_sel;                /*!< Specifies SPDIFRX input selection */
    uint32_t ck_sen;                /*!< Specifies SPDIFRX Symbol clock enable */
    uint32_t ck_bkpen;              /*!< Specifies SPDIFRX Backup symbol clock enable */
} spdifrx_init_t;

/* ---------------------------------------------- Register offset ---------------------------------------------- */
#define SPDIFRX_CR_OFFSET              0x0
#define SPDIFRX_IMR_OFFSET             0x4
#define SPDIFRX_SR_OFFSET              0x8
#define SPDIFRX_IFCR_OFFSET            0xc
#define SPDIFRX_FMT0_DR_OFFSET         0x10
#define SPDIFRX_FMT1_DR_OFFSET         0x14
#define SPDIFRX_FMT2_DR_OFFSET         0x18
#define SPDIFRX_CSR_OFFSET             0x1c
#define SPDIFRX_DIR_OFFSET             0x20
#define SPDIFRX_VERR_OFFSET            0x24
#define SPDIFRX_IPIDR_OFFSET           0x28
#define SPDIFRX_SIDR_OFFSET            0x2c

/* ===== SPDIFRX CR Register definition ===== */
#define SPDIFRX_CR_SPDIFRXEN_MASK      BITS(0,1)                            /*!< SPDIFRX CR: SPDIFRXEN Bit Mask */
#define SPDIFRX_CR_SPDIFRXEN_OFS       0U                                   /*!< SPDIFRX CR: SPDIFRXEN Bit Offset */
#define SPDIFRX_CR_SPDIFRXEN(regval)   (BITS(0,1) & ((uint32_t)(regval) << 0))  /*!< SPDIFRX CR: SPDIFRXEN Bit Value */
#define SPDIFRX_CR_SPDIFRXEN_IDLE      SPDIFRX_CR_SPDIFRXEN(0)              /*!< IDLE */
#define SPDIFRX_CR_SPDIFRXEN_SYNC      SPDIFRX_CR_SPDIFRXEN(1)              /*!< SYNC */
#define SPDIFRX_CR_SPDIFRXEN_RESERVED  SPDIFRX_CR_SPDIFRXEN(2)              /*!< RESERVED */
#define SPDIFRX_CR_SPDIFRXEN_ENABLE    SPDIFRX_CR_SPDIFRXEN(3)              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR SPDIFRXEN field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_SPDIFRXEN(regval) (((regval) == SPDIFRX_CR_SPDIFRXEN_IDLE) || \
                                         ((regval) == SPDIFRX_CR_SPDIFRXEN_SYNC) || \
                                         ((regval) == SPDIFRX_CR_SPDIFRXEN_RESERVED) || \
                                         ((regval) == SPDIFRX_CR_SPDIFRXEN_ENABLE))

/**
 * Receiver DMA enable for data flow. -1'b0: disable: DMA mode is disabled for reception. -1'b1: enable: DMA mode is
 * enabled for reception.
 */
#define SPDIFRX_CR_RXDMAEN             BIT(2)
#define SPDIFRX_CR_RXDMAEN_OFS         2U                                   /*!< SPDIFRX CR: RXDMAEN Bit Offset */
#define SPDIFRX_CR_RXDMAEN_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2)) /*!< SPDIFRX CR: RXDMAEN Bit Value */
#define SPDIFRX_CR_RXDMAEN_DISABLE     0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_RXDMAEN_ENABLE      BIT(2)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR RXDMAEN field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_RXDMAEN(regval) (((regval) == SPDIFRX_CR_RXDMAEN_DISABLE) || \
                                       ((regval) == SPDIFRX_CR_RXDMAEN_ENABLE))

/** Stereo mode. -1'b0:  disable: The peripheral is in mono mode. -1'b1:  enable: The peripheral is in stereo mode. */
#define SPDIFRX_CR_RXSTEO              BIT(3)
#define SPDIFRX_CR_RXSTEO_OFS          3U                                   /*!< SPDIFRX CR: RXSTEO Bit Offset */
#define SPDIFRX_CR_RXSTEO_VAL(regval)  (BIT(3) & ((uint32_t)(regval) << 3)) /*!< SPDIFRX CR: RXSTEO Bit Value */
#define SPDIFRX_CR_RXSTEO_DISABLE      0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_RXSTEO_ENABLE       BIT(3)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR RXSTEO field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_RXSTEO(regval) (((regval) == SPDIFRX_CR_RXSTEO_DISABLE) || \
                                      ((regval) == SPDIFRX_CR_RXSTEO_ENABLE))

#define SPDIFRX_CR_DRFMT_MASK          BITS(4,5)                            /*!< SPDIFRX CR: DRFMT Bit Mask */
#define SPDIFRX_CR_DRFMT_OFS           4U                                   /*!< SPDIFRX CR: DRFMT Bit Offset */
#define SPDIFRX_CR_DRFMT(regval)       (BITS(4,5) & ((uint32_t)(regval) << 4))  /*!< SPDIFRX CR: DRFMT Bit Value */
#define SPDIFRX_CR_DRFMT_LSB           SPDIFRX_CR_DRFMT(0)                  /*!< LSB */
#define SPDIFRX_CR_DRFMT_MSB           SPDIFRX_CR_DRFMT(1)                  /*!< MSB */
#define SPDIFRX_CR_DRFMT_TWO_16BIT     SPDIFRX_CR_DRFMT(2)                  /*!< TWO_16BIT */
#define SPDIFRX_CR_DRFMT_RESERVED      SPDIFRX_CR_DRFMT(3)                  /*!< RESERVED */

/**
 * @brief  Check the SPDIFRX CR DRFMT field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_DRFMT(regval) (((regval) == SPDIFRX_CR_DRFMT_LSB) || \
                                     ((regval) == SPDIFRX_CR_DRFMT_MSB) || \
                                     ((regval) == SPDIFRX_CR_DRFMT_TWO_16BIT) || \
                                     ((regval) == SPDIFRX_CR_DRFMT_RESERVED))

/**
 * Mask parity error bit. -1'b0: disable: The parity error bit is copied into the SPDIFRX_FMTx_DR. -1'b1: enable: The
 * parity error bit is not copied into the SPDIFRX_FMTx_DR, a zero is written instead.
 */
#define SPDIFRX_CR_PMSK                BIT(6)
#define SPDIFRX_CR_PMSK_OFS            6U                                   /*!< SPDIFRX CR: PMSK Bit Offset */
#define SPDIFRX_CR_PMSK_VAL(regval)    (BIT(6) & ((uint32_t)(regval) << 6)) /*!< SPDIFRX CR: PMSK Bit Value */
#define SPDIFRX_CR_PMSK_DISABLE        0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_PMSK_ENABLE         BIT(6)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR PMSK field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_PMSK(regval) (((regval) == SPDIFRX_CR_PMSK_DISABLE) || \
                                    ((regval) == SPDIFRX_CR_PMSK_ENABLE))

/**
 * Mask of validity bit. -1'b0: disable: The validity bit is copied into the SPDIFRX_FMTx_DR. -1'b1: enable: The
 * validity bit is not copied into the SPDIFRX_FMTx_DR, a zero is written instead.
 */
#define SPDIFRX_CR_VMSK                BIT(7)
#define SPDIFRX_CR_VMSK_OFS            7U                                   /*!< SPDIFRX CR: VMSK Bit Offset */
#define SPDIFRX_CR_VMSK_VAL(regval)    (BIT(7) & ((uint32_t)(regval) << 7)) /*!< SPDIFRX CR: VMSK Bit Value */
#define SPDIFRX_CR_VMSK_DISABLE        0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_VMSK_ENABLE         BIT(7)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR VMSK field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_VMSK(regval) (((regval) == SPDIFRX_CR_VMSK_DISABLE) || \
                                    ((regval) == SPDIFRX_CR_VMSK_ENABLE))

/**
 * Mask of channel status and user bits. -1'b0: disable: The channel status and user bits are copied into the
 * SPDIFRX_FMTx_DR. -1'b1: enable: The channel status and user bits are not copied into the SPDIFRX_FMTx_DR, zeros are
 * written instead.
 */
#define SPDIFRX_CR_CUMSK               BIT(8)
#define SPDIFRX_CR_CUMSK_OFS           8U                                   /*!< SPDIFRX CR: CUMSK Bit Offset */
#define SPDIFRX_CR_CUMSK_VAL(regval)   (BIT(8) & ((uint32_t)(regval) << 8)) /*!< SPDIFRX CR: CUMSK Bit Value */
#define SPDIFRX_CR_CUMSK_DISABLE       0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_CUMSK_ENABLE        BIT(8)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR CUMSK field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_CUMSK(regval) (((regval) == SPDIFRX_CR_CUMSK_DISABLE) || \
                                     ((regval) == SPDIFRX_CR_CUMSK_ENABLE))

/**
 * Mask of preamble type bits. -1'b0: disable: The preamble type bits are copied into the SPDIFRX_FMTx_DR. -1'b1:
 * enable: The preamble type bits are not copied into the SPDIFRX_FMTx_DR, zeros are written instead.
 */
#define SPDIFRX_CR_PTMSK               BIT(9)
#define SPDIFRX_CR_PTMSK_OFS           9U                                   /*!< SPDIFRX CR: PTMSK Bit Offset */
#define SPDIFRX_CR_PTMSK_VAL(regval)   (BIT(9) & ((uint32_t)(regval) << 9)) /*!< SPDIFRX CR: PTMSK Bit Value */
#define SPDIFRX_CR_PTMSK_DISABLE       0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_PTMSK_ENABLE        BIT(9)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR PTMSK field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_PTMSK(regval) (((regval) == SPDIFRX_CR_PTMSK_DISABLE) || \
                                     ((regval) == SPDIFRX_CR_PTMSK_ENABLE))

/**
 * Control buffer DMA enable for control flow. -1'b0: disable: DMA mode is disabled for reception of channel status and
 * used data information. -1'b1: enable: DMA mode is enabled for reception of channel status and used data information.
 */
#define SPDIFRX_CR_CBDMAEN             BIT(10)
#define SPDIFRX_CR_CBDMAEN_OFS         10U                                  /*!< SPDIFRX CR: CBDMAEN Bit Offset */
#define SPDIFRX_CR_CBDMAEN_VAL(regval) (BIT(10) & ((uint32_t)(regval) << 10))  /*!< SPDIFRX CR: CBDMAEN Bit Value */
#define SPDIFRX_CR_CBDMAEN_DISABLE     0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_CBDMAEN_ENABLE      BIT(10)                              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR CBDMAEN field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_CBDMAEN(regval) (((regval) == SPDIFRX_CR_CBDMAEN_DISABLE) || \
                                       ((regval) == SPDIFRX_CR_CBDMAEN_ENABLE))

/**
 * Channel selection. -1'b0: disable: The control flow takes the channel status from channel A. -1'b1: enable: The
 * control flow takes the channel status from channel B.
 */
#define SPDIFRX_CR_CHSEL               BIT(11)
#define SPDIFRX_CR_CHSEL_OFS           11U                                  /*!< SPDIFRX CR: CHSEL Bit Offset */
#define SPDIFRX_CR_CHSEL_VAL(regval)   (BIT(11) & ((uint32_t)(regval) << 11))  /*!< SPDIFRX CR: CHSEL Bit Value */
#define SPDIFRX_CR_CHSEL_DISABLE       0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_CHSEL_ENABLE        BIT(11)                              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR CHSEL field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_CHSEL(regval) (((regval) == SPDIFRX_CR_CHSEL_DISABLE) || \
                                     ((regval) == SPDIFRX_CR_CHSEL_ENABLE))

#define SPDIFRX_CR_NBTR_MASK           BITS(12,13)                          /*!< SPDIFRX CR: NBTR Bit Mask */
#define SPDIFRX_CR_NBTR_OFS            12U                                  /*!< SPDIFRX CR: NBTR Bit Offset */
#define SPDIFRX_CR_NBTR(regval)        (BITS(12,13) & ((uint32_t)(regval) << 12))  /*!< SPDIFRX CR: NBTR Bit Value */
#define SPDIFRX_CR_NBTR_NO             SPDIFRX_CR_NBTR(0)                   /*!< NO */
#define SPDIFRX_CR_NBTR_3              SPDIFRX_CR_NBTR(1)                   /*!< 3 */
#define SPDIFRX_CR_NBTR_15             SPDIFRX_CR_NBTR(2)                   /*!< 15 */
#define SPDIFRX_CR_NBTR_63             SPDIFRX_CR_NBTR(3)                   /*!< 63 */

/**
 * @brief  Check the SPDIFRX CR NBTR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_NBTR(regval) (((regval) == SPDIFRX_CR_NBTR_NO) || \
                                    ((regval) == SPDIFRX_CR_NBTR_3) || \
                                    ((regval) == SPDIFRX_CR_NBTR_15) || \
                                    ((regval) == SPDIFRX_CR_NBTR_63))

/**
 * Wait for activity. -1'b0: disable: The SPDIFRX does not wait for activity on SPDIFRX_IN line before performing the
 * synchronization. -1'b1: enable: The SPDIFRX waits for activity on SPDIFRX_IN line (4 transitions) before performing
 * the synchronization.
 */
#define SPDIFRX_CR_WFA                 BIT(14)
#define SPDIFRX_CR_WFA_OFS             14U                                  /*!< SPDIFRX CR: WFA Bit Offset */
#define SPDIFRX_CR_WFA_VAL(regval)     (BIT(14) & ((uint32_t)(regval) << 14))  /*!< SPDIFRX CR: WFA Bit Value */
#define SPDIFRX_CR_WFA_DISABLE         0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_WFA_ENABLE          BIT(14)                              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR WFA field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_WFA(regval) (((regval) == SPDIFRX_CR_WFA_DISABLE) || \
                                   ((regval) == SPDIFRX_CR_WFA_ENABLE))

#define SPDIFRX_CR_INSEL_MASK          BITS(16,18)                          /*!< SPDIFRX CR: INSEL Bit Mask */
#define SPDIFRX_CR_INSEL_OFS           16U                                  /*!< SPDIFRX CR: INSEL Bit Offset */
#define SPDIFRX_CR_INSEL(regval)       (BITS(16,18) & ((uint32_t)(regval) << 16))  /*!< SPDIFRX CR: INSEL Bit Value */
#define SPDIFRX_CR_INSEL_SPDIFRX_IN0   SPDIFRX_CR_INSEL(0)                  /*!< SPDIFRX_IN0 */
#define SPDIFRX_CR_INSEL_SPDIFRX_IN1   SPDIFRX_CR_INSEL(1)                  /*!< SPDIFRX_IN1 */
#define SPDIFRX_CR_INSEL_SPDIFRX_IN2   SPDIFRX_CR_INSEL(2)                  /*!< SPDIFRX_IN2 */
#define SPDIFRX_CR_INSEL_SPDIFRX_IN3   SPDIFRX_CR_INSEL(3)                  /*!< SPDIFRX_IN3 */

/**
 * @brief  Check the SPDIFRX CR INSEL field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_INSEL(regval) (((regval) == SPDIFRX_CR_INSEL_SPDIFRX_IN0) || \
                                     ((regval) == SPDIFRX_CR_INSEL_SPDIFRX_IN1) || \
                                     ((regval) == SPDIFRX_CR_INSEL_SPDIFRX_IN2) || \
                                     ((regval) == SPDIFRX_CR_INSEL_SPDIFRX_IN3))

/**
 * Symbol clock enable. -1'b0: disable: The SPDIFRX does not generate a symbol clock. -1'b1: enable: The SPDIFRX
 * generates a symbol clock.
 */
#define SPDIFRX_CR_CKSEN               BIT(20)
#define SPDIFRX_CR_CKSEN_OFS           20U                                  /*!< SPDIFRX CR: CKSEN Bit Offset */
#define SPDIFRX_CR_CKSEN_VAL(regval)   (BIT(20) & ((uint32_t)(regval) << 20))  /*!< SPDIFRX CR: CKSEN Bit Value */
#define SPDIFRX_CR_CKSEN_DISABLE       0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_CKSEN_ENABLE        BIT(20)                              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR CKSEN field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_CKSEN(regval) (((regval) == SPDIFRX_CR_CKSEN_DISABLE) || \
                                     ((regval) == SPDIFRX_CR_CKSEN_ENABLE))

/**
 * Backup symbol clock enable. -1'b0: disable: The SPDIFRX does not generate a backup symbol clock. -1'b1: enable: The
 * SPDIFRX generates a backup symbol clock if CKSEN = 1.
 */
#define SPDIFRX_CR_CKSBKPEN            BIT(21)
#define SPDIFRX_CR_CKSBKPEN_OFS        21U                                  /*!< SPDIFRX CR: CKSBKPEN Bit Offset */
#define SPDIFRX_CR_CKSBKPEN_VAL(regval) (BIT(21) & ((uint32_t)(regval) << 21))  /*!< SPDIFRX CR: CKSBKPEN Bit Value */
#define SPDIFRX_CR_CKSBKPEN_DISABLE    0x0UL                                /*!< DISABLE */
#define SPDIFRX_CR_CKSBKPEN_ENABLE     BIT(21)                              /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX CR CKSBKPEN field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CR_CKSBKPEN(regval) (((regval) == SPDIFRX_CR_CKSBKPEN_DISABLE) || \
                                        ((regval) == SPDIFRX_CR_CKSBKPEN_ENABLE))

/* ===== SPDIFRX IMR Register definition ===== */

/**
 * RXNE interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface interrupt is
 * generated whenever RXNE=1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_RXNEIE             BIT(0)
#define SPDIFRX_IMR_RXNEIE_OFS         0U                                   /*!< SPDIFRX IMR: RXNEIE Bit Offset */
#define SPDIFRX_IMR_RXNEIE_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0)) /*!< SPDIFRX IMR: RXNEIE Bit Value */
#define SPDIFRX_IMR_RXNEIE_DISABLE     0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_RXNEIE_ENABLE      BIT(0)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR RXNEIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_RXNEIE(regval) (((regval) == SPDIFRX_IMR_RXNEIE_DISABLE) || \
                                       ((regval) == SPDIFRX_IMR_RXNEIE_ENABLE))

/**
 * Control buffer ready interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface
 * interrupt is generated whenever CSRNE = 1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_CSRNEIE            BIT(1)
#define SPDIFRX_IMR_CSRNEIE_OFS        1U                                   /*!< SPDIFRX IMR: CSRNEIE Bit Offset */
#define SPDIFRX_IMR_CSRNEIE_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))  /*!< SPDIFRX IMR: CSRNEIE Bit Value */
#define SPDIFRX_IMR_CSRNEIE_DISABLE    0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_CSRNEIE_ENABLE     BIT(1)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR CSRNEIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_CSRNEIE(regval) (((regval) == SPDIFRX_IMR_CSRNEIE_DISABLE) || \
                                        ((regval) == SPDIFRX_IMR_CSRNEIE_ENABLE))

/**
 * Parity error interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface interrupt
 * is generated whenever PERR=1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_PERRIE             BIT(2)
#define SPDIFRX_IMR_PERRIE_OFS         2U                                   /*!< SPDIFRX IMR: PERRIE Bit Offset */
#define SPDIFRX_IMR_PERRIE_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2)) /*!< SPDIFRX IMR: PERRIE Bit Value */
#define SPDIFRX_IMR_PERRIE_DISABLE     0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_PERRIE_ENABLE      BIT(2)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR PERRIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_PERRIE(regval) (((regval) == SPDIFRX_IMR_PERRIE_DISABLE) || \
                                       ((regval) == SPDIFRX_IMR_PERRIE_ENABLE))

/**
 * Overrun error interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface interrupt
 * is generated whenever OVR=1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_OVRIE              BIT(3)
#define SPDIFRX_IMR_OVRIE_OFS          3U                                   /*!< SPDIFRX IMR: OVRIE Bit Offset */
#define SPDIFRX_IMR_OVRIE_VAL(regval)  (BIT(3) & ((uint32_t)(regval) << 3)) /*!< SPDIFRX IMR: OVRIE Bit Value */
#define SPDIFRX_IMR_OVRIE_DISABLE      0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_OVRIE_ENABLE       BIT(3)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR OVRIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_OVRIE(regval) (((regval) == SPDIFRX_IMR_OVRIE_DISABLE) || \
                                      ((regval) == SPDIFRX_IMR_OVRIE_ENABLE))

/**
 * Synchronization block detected interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX
 * interface interrupt is generated whenever SBD = 1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_SBLKIE             BIT(4)
#define SPDIFRX_IMR_SBLKIE_OFS         4U                                   /*!< SPDIFRX IMR: SBLKIE Bit Offset */
#define SPDIFRX_IMR_SBLKIE_VAL(regval) (BIT(4) & ((uint32_t)(regval) << 4)) /*!< SPDIFRX IMR: SBLKIE Bit Value */
#define SPDIFRX_IMR_SBLKIE_DISABLE     0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_SBLKIE_ENABLE      BIT(4)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR SBLKIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_SBLKIE(regval) (((regval) == SPDIFRX_IMR_SBLKIE_DISABLE) || \
                                       ((regval) == SPDIFRX_IMR_SBLKIE_ENABLE))

/**
 * Synchronization done. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface interrupt is
 * generated whenever SYNCD = 1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_SYNCDIE            BIT(5)
#define SPDIFRX_IMR_SYNCDIE_OFS        5U                                   /*!< SPDIFRX IMR: SYNCDIE Bit Offset */
#define SPDIFRX_IMR_SYNCDIE_VAL(regval) (BIT(5) & ((uint32_t)(regval) << 5))  /*!< SPDIFRX IMR: SYNCDIE Bit Value */
#define SPDIFRX_IMR_SYNCDIE_DISABLE    0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_SYNCDIE_ENABLE     BIT(5)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR SYNCDIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_SYNCDIE(regval) (((regval) == SPDIFRX_IMR_SYNCDIE_DISABLE) || \
                                        ((regval) == SPDIFRX_IMR_SYNCDIE_ENABLE))

/**
 * Serial interface error interrupt enable. -1'b0: disable: Interrupt is inhibited. -1'b1: enable: A SPDIFRX interface
 * interrupt is generated whenever SERR = 1, TERR = 1, or FERR = 1 in the SPDIFRX_SR register.
 */
#define SPDIFRX_IMR_IFEIE              BIT(6)
#define SPDIFRX_IMR_IFEIE_OFS          6U                                   /*!< SPDIFRX IMR: IFEIE Bit Offset */
#define SPDIFRX_IMR_IFEIE_VAL(regval)  (BIT(6) & ((uint32_t)(regval) << 6)) /*!< SPDIFRX IMR: IFEIE Bit Value */
#define SPDIFRX_IMR_IFEIE_DISABLE      0x0UL                                /*!< DISABLE */
#define SPDIFRX_IMR_IFEIE_ENABLE       BIT(6)                               /*!< ENABLE */

/**
 * @brief  Check the SPDIFRX IMR IFEIE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_IMR_IFEIE(regval) (((regval) == SPDIFRX_IMR_IFEIE_DISABLE) || \
                                      ((regval) == SPDIFRX_IMR_IFEIE_ENABLE))

/* ===== SPDIFRX SR Register definition ===== */

/** Read data register not empty. 1'b0:  DAta:Data is not received. 1'b1:  NO_B:Received data is ready to be read. */
#define SPDIFRX_SR_RXNE                BIT(0)
#define SPDIFRX_SR_RXNE_DATA           ((uint32_t)(0) << 0)                 /*!< DATA */
#define SPDIFRX_SR_RXNE_NO_B           ((uint32_t)(1) << 0)                 /*!< NO_B */

/**
 * @brief  Check the SPDIFRX SR RXNE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_RXNE(regval) (((regval) == SPDIFRX_SR_RXNE_DATA) || \
                                    ((regval) == SPDIFRX_SR_RXNE_NO_B))

/**
 * Control buffer register not empty. 1'b0: no_control:No control word available on SPDIFRX_CSR register 1'b1: control:A
 * control word is available on SPDIFRX_CSR register.
 */
#define SPDIFRX_SR_CSRNE               BIT(1)
#define SPDIFRX_SR_CSRNE_NO_CONTROL    ((uint32_t)(0) << 1)                 /*!< NO_CONTROL */
#define SPDIFRX_SR_CSRNE_CONTROL       ((uint32_t)(1) << 1)                 /*!< CONTROL */

/**
 * @brief  Check the SPDIFRX SR CSRNE field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_CSRNE(regval) (((regval) == SPDIFRX_SR_CSRNE_NO_CONTROL) || \
                                     ((regval) == SPDIFRX_SR_CSRNE_CONTROL))

/** Parity error. 1'b0:  no_parity:No parity error 1'b1:  parity:Parity error */
#define SPDIFRX_SR_PERR                BIT(2)
#define SPDIFRX_SR_PERR_NO_PARITY      ((uint32_t)(0) << 2)                 /*!< NO_PARITY */
#define SPDIFRX_SR_PERR_PARITY         ((uint32_t)(1) << 2)                 /*!< PARITY */

/**
 * @brief  Check the SPDIFRX SR PERR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_PERR(regval) (((regval) == SPDIFRX_SR_PERR_NO_PARITY) || \
                                    ((regval) == SPDIFRX_SR_PERR_PARITY))

/** Overrun error. 1'b0:  NO_overrun:No overrun error 1'b1:  oberrun:Overrun error is detected. */
#define SPDIFRX_SR_OVR                 BIT(3)
#define SPDIFRX_SR_OVR_NO_OVERRUN      ((uint32_t)(0) << 3)                 /*!< NO_OVERRUN */
#define SPDIFRX_SR_OVR_OBERRUN         ((uint32_t)(1) << 3)                 /*!< OBERRUN */

/**
 * @brief  Check the SPDIFRX SR OVR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_OVR(regval) (((regval) == SPDIFRX_SR_OVR_NO_OVERRUN) || \
                                   ((regval) == SPDIFRX_SR_OVR_OBERRUN))

/** Synchronization block detected. 1'b0:  NO_B: No “B” preamble is detected. 1'b1:  B: “B” preamble is detected. */
#define SPDIFRX_SR_SBD                 BIT(4)
#define SPDIFRX_SR_SBD_NO_B            ((uint32_t)(0) << 4)                 /*!< NO_B */
#define SPDIFRX_SR_SBD_B               ((uint32_t)(1) << 4)                 /*!< B */

/**
 * @brief  Check the SPDIFRX SR SBD field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_SBD(regval) (((regval) == SPDIFRX_SR_SBD_NO_B) || \
                                   ((regval) == SPDIFRX_SR_SBD_B))

/** Synchronization done. 1'b0:  pending:Synchronization is pending. 1'b1:  completed:Synchronization is completed. */
#define SPDIFRX_SR_SYNCD               BIT(5)
#define SPDIFRX_SR_SYNCD_PENDING       ((uint32_t)(0) << 5)                 /*!< PENDING */
#define SPDIFRX_SR_SYNCD_COMPLETED     ((uint32_t)(1) << 5)                 /*!< COMPLETED */

/**
 * @brief  Check the SPDIFRX SR SYNCD field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_SYNCD(regval) (((regval) == SPDIFRX_SR_SYNCD_PENDING) || \
                                     ((regval) == SPDIFRX_SR_SYNCD_COMPLETED))

/**
 * Framing error. 1'b0: NO_manchester:No Manchester violation detected. 1'b1: manchester:Manchester violation detected.
 */
#define SPDIFRX_SR_FERR                BIT(6)
#define SPDIFRX_SR_FERR_NO_MANCHESTER  ((uint32_t)(0) << 6)                 /*!< NO_MANCHESTER */
#define SPDIFRX_SR_FERR_MANCHESTER     ((uint32_t)(1) << 6)                 /*!< MANCHESTER */

/**
 * @brief  Check the SPDIFRX SR FERR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_FERR(regval) (((regval) == SPDIFRX_SR_FERR_NO_MANCHESTER) || \
                                    ((regval) == SPDIFRX_SR_FERR_MANCHESTER))

/**
 * Synchronization error. 1'b0: NO_synchronization:No synchronization error is detected. 1'b1:
 * synchronization:Synchronization error is detected.
 */
#define SPDIFRX_SR_SERR                BIT(7)
#define SPDIFRX_SR_SERR_NO_SYNCHRONIZATION ((uint32_t)(0) << 7)             /*!< NO_SYNCHRONIZATION */
#define SPDIFRX_SR_SERR_SYNCHRONIZATION ((uint32_t)(1) << 7)                /*!< SYNCHRONIZATION */

/**
 * @brief  Check the SPDIFRX SR SERR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_SERR(regval) (((regval) == SPDIFRX_SR_SERR_NO_SYNCHRONIZATION) || \
                                    ((regval) == SPDIFRX_SR_SERR_SYNCHRONIZATION))

/** Time-out error. 1'b0:  NO_sequence:No sequence error is detected. 1'b1:  sequence:Sequence error is detected. */
#define SPDIFRX_SR_TERR                BIT(8)
#define SPDIFRX_SR_TERR_NO_SEQUENCE    ((uint32_t)(0) << 8)                 /*!< NO_SEQUENCE */
#define SPDIFRX_SR_TERR_SEQUENCE       ((uint32_t)(1) << 8)                 /*!< SEQUENCE */

/**
 * @brief  Check the SPDIFRX SR TERR field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_SR_TERR(regval) (((regval) == SPDIFRX_SR_TERR_NO_SEQUENCE) || \
                                    ((regval) == SPDIFRX_SR_TERR_SEQUENCE))

#define SPDIFRX_SR_WIDTH5              BITS(16,30)

/* ===== SPDIFRX IFCR Register definition ===== */
#define SPDIFRX_IFCR_PERRCF            BIT(2)                               /*!< Clears the parity error flag. */
#define SPDIFRX_IFCR_PERRCF_OFS        2U                                   /*!< SPDIFRX IFCR: PERRCF Bit Offset */
#define SPDIFRX_IFCR_PERRCF_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))  /*!< SPDIFRX IFCR: PERRCF Bit Value */
#define SPDIFRX_IFCR_OVRCF             BIT(3)                               /*!< Clears the overrun error flag. */
#define SPDIFRX_IFCR_OVRCF_OFS         3U                                   /*!< SPDIFRX IFCR: OVRCF Bit Offset */
#define SPDIFRX_IFCR_OVRCF_VAL(regval) (BIT(3) & ((uint32_t)(regval) << 3)) /*!< SPDIFRX IFCR: OVRCF Bit Value */

/** Clears the synchronization block detected flag. */
#define SPDIFRX_IFCR_SBDCF             BIT(4)
#define SPDIFRX_IFCR_SBDCF_OFS         4U                                   /*!< SPDIFRX IFCR: SBDCF Bit Offset */
#define SPDIFRX_IFCR_SBDCF_VAL(regval) (BIT(4) & ((uint32_t)(regval) << 4)) /*!< SPDIFRX IFCR: SBDCF Bit Value */

/** Clears the synchronization done flag. */
#define SPDIFRX_IFCR_SYNCDCF           BIT(5)
#define SPDIFRX_IFCR_SYNCDCF_OFS       5U                                   /*!< SPDIFRX IFCR: SYNCDCF Bit Offset */
#define SPDIFRX_IFCR_SYNCDCF_VAL(regval) (BIT(5) & ((uint32_t)(regval) << 5))  /*!< SPDIFRX IFCR: SYNCDCF Bit Value */

/* ===== SPDIFRX FMT0_DR Register definition ===== */
#define SPDIFRX_FMT0_DR_DR             BITS(0,23)
#define SPDIFRX_FMT0_DR_PE             BIT(24)                              /*!< Parity error bit */
#define SPDIFRX_FMT0_DR_V              BIT(25)                              /*!< Validity bit */
#define SPDIFRX_FMT0_DR_U              BIT(26)                              /*!< User bit */
#define SPDIFRX_FMT0_DR_C              BIT(27)                              /*!< Channel status bit */
#define SPDIFRX_FMT0_DR_PT             BITS(28,29)
#define SPDIFRX_FMT0_DR_PT_NOT         ((uint32_t)(0) << 28)                /*!< NOT */
#define SPDIFRX_FMT0_DR_PT_PREAMBLE_B  ((uint32_t)(1) << 28)                /*!< PREAMBLE_B */
#define SPDIFRX_FMT0_DR_PT_PREAMBLE_M  ((uint32_t)(2) << 28)                /*!< PREAMBLE_M */
#define SPDIFRX_FMT0_DR_PT_PREAMBLE_W  ((uint32_t)(3) << 28)                /*!< PREAMBLE_W */

/**
 * @brief  Check the SPDIFRX FMT0 DR PT field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_FMT0_DR_PT(regval) (((regval) == SPDIFRX_FMT0_DR_PT_NOT) || \
                                       ((regval) == SPDIFRX_FMT0_DR_PT_PREAMBLE_B) || \
                                       ((regval) == SPDIFRX_FMT0_DR_PT_PREAMBLE_M) || \
                                       ((regval) == SPDIFRX_FMT0_DR_PT_PREAMBLE_W))

/* ===== SPDIFRX FMT1_DR Register definition ===== */
#define SPDIFRX_FMT1_DR_PE             BIT(0)                               /*!< Parity error bit */
#define SPDIFRX_FMT1_DR_V              BIT(1)                               /*!< Validity bit */
#define SPDIFRX_FMT1_DR_U              BIT(2)                               /*!< User bit */
#define SPDIFRX_FMT1_DR_C              BIT(3)                               /*!< Channel status bit */
#define SPDIFRX_FMT1_DR_PT             BITS(4,5)
#define SPDIFRX_FMT1_DR_PT_NOT         ((uint32_t)(0) << 4)                 /*!< NOT */
#define SPDIFRX_FMT1_DR_PT_PREAMBLE_B  ((uint32_t)(1) << 4)                 /*!< PREAMBLE_B */
#define SPDIFRX_FMT1_DR_PT_PREAMBLE_M  ((uint32_t)(2) << 4)                 /*!< PREAMBLE_M */
#define SPDIFRX_FMT1_DR_PT_PREAMBLE_W  ((uint32_t)(3) << 4)                 /*!< PREAMBLE_W */

/**
 * @brief  Check the SPDIFRX FMT1 DR PT field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_FMT1_DR_PT(regval) (((regval) == SPDIFRX_FMT1_DR_PT_NOT) || \
                                       ((regval) == SPDIFRX_FMT1_DR_PT_PREAMBLE_B) || \
                                       ((regval) == SPDIFRX_FMT1_DR_PT_PREAMBLE_M) || \
                                       ((regval) == SPDIFRX_FMT1_DR_PT_PREAMBLE_W))

#define SPDIFRX_FMT1_DR_DR             BITS(8,31)

/* ===== SPDIFRX FMT2_DR Register definition ===== */
#define SPDIFRX_FMT2_DR_DRNL1          BITS(0,15)
#define SPDIFRX_FMT2_DR_DRNL2          BITS(16,31)

/* ===== SPDIFRX CSR Register definition ===== */
#define SPDIFRX_CSR_USR                BITS(0,15)
#define SPDIFRX_CSR_CS                 BITS(16,23)

/**
 * Start of block. 1'b0: no_first_bit: CS[0] is not the first bit of a new block. 1'b1: first_bit: CS[0] is the first
 * bit of a new block.
 */
#define SPDIFRX_CSR_SOB                BIT(24)
#define SPDIFRX_CSR_SOB_NO_FIRST_BIT   ((uint32_t)(0) << 24)                /*!< NO_FIRST_BIT */
#define SPDIFRX_CSR_SOB_FIRST_BIT      ((uint32_t)(1) << 24)                /*!< FIRST_BIT */

/**
 * @brief  Check the SPDIFRX CSR SOB field value
 * @param  regval value to be checked
 */
#define IS_SPDIFRX_CSR_SOB(regval) (((regval) == SPDIFRX_CSR_SOB_NO_FIRST_BIT) || \
                                    ((regval) == SPDIFRX_CSR_SOB_FIRST_BIT))

/* ===== SPDIFRX DIR Register definition ===== */
#define SPDIFRX_DIR_THI                BITS(0,12)
#define SPDIFRX_DIR_TLO                BITS(16,28)

/* ===== SPDIFRX VERR Register definition ===== */
#define SPDIFRX_VERR_MINREV            BITS(0,3)
#define SPDIFRX_VERR_MAJREV            BITS(4,7)

/* ===== SPDIFRX IPIDR Register definition ===== */
#define SPDIFRX_IPIDR_ID               BITS(0,31)

/* ===== SPDIFRX SIDR Register definition ===== */
#define SPDIFRX_SIDR_SID               BITS(0,31)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Initialize and enable the SPDIFRX block
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  init block configuration, see @ref spdifrx_init_t
 */
void spdifrx_init(SPDIFRX_TypeDef *spdifrx, spdifrx_init_t *init);

/**
 * @brief  Enable or disable the SPDIFRX block
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  init configuration that holds SPDIFRX rx_en
 */
void spdifrx_enable(SPDIFRX_TypeDef *spdifrx, spdifrx_init_t *init);

/**
 * @brief  Enable or disable the specified SPDIFRX interrupts
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  interrupt interrupt mask, e.g. SPDIFRX_IMR_RXNEIE
 * @param  status ENABLE or DISABLE
 */
void spdifrx_it_config(SPDIFRX_TypeDef *spdifrx, uint32_t interrupt, ControlStatus status);

#ifdef __cplusplus
}
#endif

#endif /* T0_SPDIFRX_H */
