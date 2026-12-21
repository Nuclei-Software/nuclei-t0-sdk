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
 * @file     t0_mdios.h
 * @brief    This file contains all the function prototypes for the MDIOS firmware
 *
 * The MDIOS answers MDIO frames addressed to its own port address: the data sent
 * by the MDIO master is stored in DOUTR[], and the data read back by the master
 * is taken from DINR[]. Preamble checking and the write / read / error interrupts
 * are configured through the CR register.
 */

#ifndef T0_MDIOS_H
#define T0_MDIOS_H

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---------------------------------------------- Init structure ---------------------------------------------- */

/**
 * @brief  MDIOS initialization parameters
 */
typedef struct {
    uint32_t port_address;      /*!< Port address answered by the MDIOS, range [0, 31] */
    uint32_t preamble_check;    /*!< MDIOS_CR_DPC_DISABLE or MDIOS_CR_DPC_ENABLE */
} mdios_init_t;

/* ---------------------------------------------- Register offset ---------------------------------------------- */
#define MDIOS_CR_OFFSET                0x0
#define MDIOS_WRFR_OFFSET              0x4
#define MDIOS_CWRFR_OFFSET             0x8
#define MDIOS_RDFR_OFFSET              0xc
#define MDIOS_CRDFR_OFFSET             0x10
#define MDIOS_SR_OFFSET                0x14
#define MDIOS_CLRFR_OFFSET             0x18
#define MDIOS_DINR_0_OFFSET            0x100
#define MDIOS_DOUTR_0_OFFSET           0x180
#define MDIOS_DINR_1_OFFSET            0x104
#define MDIOS_DOUTR_1_OFFSET           0x184
#define MDIOS_DINR_2_OFFSET            0x108
#define MDIOS_DOUTR_2_OFFSET           0x188
#define MDIOS_DINR_3_OFFSET            0x10c
#define MDIOS_DOUTR_3_OFFSET           0x18c
#define MDIOS_DINR_4_OFFSET            0x110
#define MDIOS_DOUTR_4_OFFSET           0x190
#define MDIOS_DINR_5_OFFSET            0x114
#define MDIOS_DOUTR_5_OFFSET           0x194
#define MDIOS_DINR_6_OFFSET            0x118
#define MDIOS_DOUTR_6_OFFSET           0x198
#define MDIOS_DINR_7_OFFSET            0x11c
#define MDIOS_DOUTR_7_OFFSET           0x19c
#define MDIOS_DINR_8_OFFSET            0x120
#define MDIOS_DOUTR_8_OFFSET           0x1a0
#define MDIOS_DINR_9_OFFSET            0x124
#define MDIOS_DOUTR_9_OFFSET           0x1a4
#define MDIOS_DINR_10_OFFSET           0x128
#define MDIOS_DOUTR_10_OFFSET          0x1a8
#define MDIOS_DINR_11_OFFSET           0x12c
#define MDIOS_DOUTR_11_OFFSET          0x1ac
#define MDIOS_DINR_12_OFFSET           0x130
#define MDIOS_DOUTR_12_OFFSET          0x1b0
#define MDIOS_DINR_13_OFFSET           0x134
#define MDIOS_DOUTR_13_OFFSET          0x1b4
#define MDIOS_DINR_14_OFFSET           0x138
#define MDIOS_DOUTR_14_OFFSET          0x1b8
#define MDIOS_DINR_15_OFFSET           0x13c
#define MDIOS_DOUTR_15_OFFSET          0x1bc
#define MDIOS_DINR_16_OFFSET           0x140
#define MDIOS_DOUTR_16_OFFSET          0x1c0
#define MDIOS_DINR_17_OFFSET           0x144
#define MDIOS_DOUTR_17_OFFSET          0x1c4
#define MDIOS_DINR_18_OFFSET           0x148
#define MDIOS_DOUTR_18_OFFSET          0x1c8
#define MDIOS_DINR_19_OFFSET           0x14c
#define MDIOS_DOUTR_19_OFFSET          0x1cc
#define MDIOS_DINR_20_OFFSET           0x150
#define MDIOS_DOUTR_20_OFFSET          0x1d0
#define MDIOS_DINR_21_OFFSET           0x154
#define MDIOS_DOUTR_21_OFFSET          0x1d4
#define MDIOS_DINR_22_OFFSET           0x158
#define MDIOS_DOUTR_22_OFFSET          0x1d8
#define MDIOS_DINR_23_OFFSET           0x15c
#define MDIOS_DOUTR_23_OFFSET          0x1dc
#define MDIOS_DINR_24_OFFSET           0x160
#define MDIOS_DOUTR_24_OFFSET          0x1e0
#define MDIOS_DINR_25_OFFSET           0x164
#define MDIOS_DOUTR_25_OFFSET          0x1e4
#define MDIOS_DINR_26_OFFSET           0x168
#define MDIOS_DOUTR_26_OFFSET          0x1e8
#define MDIOS_DINR_27_OFFSET           0x16c
#define MDIOS_DOUTR_27_OFFSET          0x1ec
#define MDIOS_DINR_28_OFFSET           0x170
#define MDIOS_DOUTR_28_OFFSET          0x1f0
#define MDIOS_DINR_29_OFFSET           0x174
#define MDIOS_DOUTR_29_OFFSET          0x1f4
#define MDIOS_DINR_30_OFFSET           0x178
#define MDIOS_DOUTR_30_OFFSET          0x1f8
#define MDIOS_DINR_31_OFFSET           0x17c
#define MDIOS_DOUTR_31_OFFSET          0x1fc
#define MDIOS_HWCFGR_OFFSET            0x3f0
#define MDIOS_VERR_OFFSET              0x3f4
#define MDIOS_IPIDR_OFFSET             0x3f8
#define MDIOS_SIDR_OFFSET              0x3fc

/* ===== MDIOS CR Register definition ===== */

/** Peripheral enable: 1'b0 = MDIOS disabled; 1'b1 = MDIOS enabled and monitoring the MDIO bus (MDC/MDIO). */
#define MDIOS_CR_EN                    BIT(0)
#define MDIOS_CR_EN_OFS                0U                                   /*!< MDIOS CR: EN Bit Offset */
#define MDIOS_CR_EN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0)) /*!< MDIOS CR: EN Bit Value */
#define MDIOS_CR_EN_DISABLE            0x0UL                                /*!< DISABLE */
#define MDIOS_CR_EN_ENABLE             BIT(0)                               /*!< ENABLE */

/**
 * @brief  Check the MDIOS CR EN field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_CR_EN(regval) (((regval) == MDIOS_CR_EN_DISABLE) || \
                                ((regval) == MDIOS_CR_EN_ENABLE))

/** Register write interrupt enable: 1'b0 = disabled; 1'b1 = enabled. */
#define MDIOS_CR_WRIE                  BIT(1)
#define MDIOS_CR_WRIE_OFS              1U                                   /*!< MDIOS CR: WRIE Bit Offset */
#define MDIOS_CR_WRIE_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1)) /*!< MDIOS CR: WRIE Bit Value */
#define MDIOS_CR_WRIE_DISABLE          0x0UL                                /*!< DISABLE */
#define MDIOS_CR_WRIE_ENABLE           BIT(1)                               /*!< ENABLE */

/**
 * @brief  Check the MDIOS CR WRIE field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_CR_WRIE(regval) (((regval) == MDIOS_CR_WRIE_DISABLE) || \
                                  ((regval) == MDIOS_CR_WRIE_ENABLE))

/** Register read interrupt enable: 1'b0 = disabled; 1'b1 = enabled. */
#define MDIOS_CR_RDIE                  BIT(2)
#define MDIOS_CR_RDIE_OFS              2U                                   /*!< MDIOS CR: RDIE Bit Offset */
#define MDIOS_CR_RDIE_VAL(regval)      (BIT(2) & ((uint32_t)(regval) << 2)) /*!< MDIOS CR: RDIE Bit Value */
#define MDIOS_CR_RDIE_DISABLE          0x0UL                                /*!< DISABLE */
#define MDIOS_CR_RDIE_ENABLE           BIT(2)                               /*!< ENABLE */

/**
 * @brief  Check the MDIOS CR RDIE field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_CR_RDIE(regval) (((regval) == MDIOS_CR_RDIE_DISABLE) || \
                                  ((regval) == MDIOS_CR_RDIE_ENABLE))

/** Error interrupt enable: 1'b0 = disabled; 1'b1 = enabled. */
#define MDIOS_CR_EIE                   BIT(3)
#define MDIOS_CR_EIE_OFS               3U                                   /*!< MDIOS CR: EIE Bit Offset */
#define MDIOS_CR_EIE_VAL(regval)       (BIT(3) & ((uint32_t)(regval) << 3)) /*!< MDIOS CR: EIE Bit Value */

/**
 * Disable preamble check: 1'b0 = the MDIO master must send a preamble before each frame; 1'b1 = a frame without a
 * preceding preamble is accepted and no preamble error is signalled.
 */
#define MDIOS_CR_DPC                   BIT(7)
#define MDIOS_CR_DPC_OFS               7U                                   /*!< MDIOS CR: DPC Bit Offset */
#define MDIOS_CR_DPC_VAL(regval)       (BIT(7) & ((uint32_t)(regval) << 7)) /*!< MDIOS CR: DPC Bit Value */
#define MDIOS_CR_DPC_DISABLE           0x0UL                                /*!< DISABLE */
#define MDIOS_CR_DPC_ENABLE            BIT(7)                               /*!< ENABLE */

/**
 * @brief  Check the MDIOS CR DPC field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_CR_DPC(regval) (((regval) == MDIOS_CR_DPC_DISABLE) || \
                                 ((regval) == MDIOS_CR_DPC_ENABLE))

#define MDIOS_CR_PORT_ADDRESS_MASK     BITS(12,16)                          /*!< MDIOS CR: PORT_ADDRESS Bit Mask */
#define MDIOS_CR_PORT_ADDRESS_OFS      12U                                  /*!< MDIOS CR: PORT_ADDRESS Bit Offset */

/** MDIOS CR: PORT_ADDRESS Bit Value */
#define MDIOS_CR_PORT_ADDRESS(regval)  (BITS(12,16) & ((uint32_t)(regval) << 12))

/* ===== MDIOS WRFR Register definition ===== */
#define MDIOS_WRFR_WRF                 BITS(0,31)
#define MDIOS_WRFR_WRF_UNWRITTEN       ((uint32_t)(0) << 0)                 /*!< UNWRITTEN */
#define MDIOS_WRFR_WRF_WRITTEN         ((uint32_t)(1) << 0)                 /*!< WRITTEN */

/**
 * @brief  Check the MDIOS WRFR WRF field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_WRFR_WRF(regval) (((regval) == MDIOS_WRFR_WRF_UNWRITTEN) || \
                                   ((regval) == MDIOS_WRFR_WRF_WRITTEN))

/* ===== MDIOS CWRFR Register definition ===== */
#define MDIOS_CWRFR_CWRFR_MASK         BITS(0,31)                           /*!< MDIOS CWRFR: CWRFR Bit Mask */
#define MDIOS_CWRFR_CWRFR_OFS          0U                                   /*!< MDIOS CWRFR: CWRFR Bit Offset */
#define MDIOS_CWRFR_CWRFR(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< MDIOS CWRFR: CWRFR Bit Value */

/* ===== MDIOS RDFR Register definition ===== */
#define MDIOS_RDFR_RDF                 BITS(0,31)
#define MDIOS_RDFR_RDF_UNREAD          ((uint32_t)(0) << 0)                 /*!< UNREAD */
#define MDIOS_RDFR_RDF_READ            ((uint32_t)(1) << 0)                 /*!< READ */

/**
 * @brief  Check the MDIOS RDFR RDF field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_RDFR_RDF(regval) (((regval) == MDIOS_RDFR_RDF_UNREAD) || \
                                   ((regval) == MDIOS_RDFR_RDF_READ))

/* ===== MDIOS CRDFR Register definition ===== */
#define MDIOS_CRDFR_CRDFR_MASK         BITS(0,31)                           /*!< MDIOS CRDFR: CRDFR Bit Mask */
#define MDIOS_CRDFR_CRDFR_OFS          0U                                   /*!< MDIOS CRDFR: CRDFR Bit Offset */
#define MDIOS_CRDFR_CRDFR(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< MDIOS CRDFR: CRDFR Bit Value */

/* ===== MDIOS SR Register definition ===== */

/**
 * Preamble error flag: 1'b0 = no error; 1'b1 = a preamble error occurred. Writing 1 to CPERF (MDIOS_CLRFR) clears it.
 * It is not set when DPC (MDIOS_CR[7]) is set.
 */
#define MDIOS_SR_PERF                  BIT(0)
#define MDIOS_SR_PERF_NO_ERR           ((uint32_t)(0) << 0)                 /*!< NO_ERR */
#define MDIOS_SR_PERF_ERR              ((uint32_t)(1) << 0)                 /*!< ERR */

/**
 * @brief  Check the MDIOS SR PERF field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_SR_PERF(regval) (((regval) == MDIOS_SR_PERF_NO_ERR) || \
                                  ((regval) == MDIOS_SR_PERF_ERR))

/** Start error flag: 1'b0 = no error; 1'b1 = a start error occurred. Writing 1 to CSERF (MDIOS_CLRFR) clears it. */
#define MDIOS_SR_SERF                  BIT(1)
#define MDIOS_SR_SERF_NO_ERR           ((uint32_t)(0) << 1)                 /*!< NO_ERR */
#define MDIOS_SR_SERF_ERR              ((uint32_t)(1) << 1)                 /*!< ERR */

/**
 * @brief  Check the MDIOS SR SERF field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_SR_SERF(regval) (((regval) == MDIOS_SR_SERF_NO_ERR) || \
                                  ((regval) == MDIOS_SR_SERF_ERR))

/**
 * Turnaround error flag: 1'b0 = no error; 1'b1 = a turnaround error occurred. Writing 1 to CTERF (MDIOS_CLRFR) clears
 * it.
 */
#define MDIOS_SR_TERF                  BIT(2)
#define MDIOS_SR_TERF_NO_ERR           ((uint32_t)(0) << 2)                 /*!< NO_ERR */
#define MDIOS_SR_TERF_ERR              ((uint32_t)(1) << 2)                 /*!< ERR */

/**
 * @brief  Check the MDIOS SR TERF field value
 * @param  regval value to be checked
 */
#define IS_MDIOS_SR_TERF(regval) (((regval) == MDIOS_SR_TERF_NO_ERR) || \
                                  ((regval) == MDIOS_SR_TERF_ERR))

/* ===== MDIOS CLRFR Register definition ===== */

/** Clear the preamble error flag: writing 1 clears PERF in MDIOS_SR. */
#define MDIOS_CLRFR_CPERF              BIT(0)
#define MDIOS_CLRFR_CPERF_OFS          0U                                   /*!< MDIOS CLRFR: CPERF Bit Offset */
#define MDIOS_CLRFR_CPERF_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0)) /*!< MDIOS CLRFR: CPERF Bit Value */

/**
 * Clear the start error flag: writing 1 clears SERF in MDIOS_SR. When DPC = 1 (MDIOS_CR[7]) it must be cleared only
 * when no frame is in progress.
 */
#define MDIOS_CLRFR_CSERF              BIT(1)
#define MDIOS_CLRFR_CSERF_OFS          1U                                   /*!< MDIOS CLRFR: CSERF Bit Offset */
#define MDIOS_CLRFR_CSERF_VAL(regval)  (BIT(1) & ((uint32_t)(regval) << 1)) /*!< MDIOS CLRFR: CSERF Bit Value */

/**
 * Clear the turnaround error flag: writing 1 clears TERF in MDIOS_SR. When DPC = 1 (MDIOS_CR[7]) it must be cleared
 * only when no frame is in progress.
 */
#define MDIOS_CLRFR_CTERF              BIT(2)
#define MDIOS_CLRFR_CTERF_OFS          2U                                   /*!< MDIOS CLRFR: CTERF Bit Offset */
#define MDIOS_CLRFR_CTERF_VAL(regval)  (BIT(2) & ((uint32_t)(regval) << 2)) /*!< MDIOS CLRFR: CTERF Bit Value */

/* ===== MDIOS DINR_0 Register definition ===== */
#define MDIOS_DINR_0_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_0 Register definition ===== */
#define MDIOS_DOUTR_0_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 0: DOUT Bit Mask */
#define MDIOS_DOUTR_0_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 0: DOUT Bit Offset */
#define MDIOS_DOUTR_0_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 0: DOUT Bit Value */

/* ===== MDIOS DINR_1 Register definition ===== */
#define MDIOS_DINR_1_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_1 Register definition ===== */
#define MDIOS_DOUTR_1_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 1: DOUT Bit Mask */
#define MDIOS_DOUTR_1_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 1: DOUT Bit Offset */
#define MDIOS_DOUTR_1_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 1: DOUT Bit Value */

/* ===== MDIOS DINR_2 Register definition ===== */
#define MDIOS_DINR_2_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_2 Register definition ===== */
#define MDIOS_DOUTR_2_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 2: DOUT Bit Mask */
#define MDIOS_DOUTR_2_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 2: DOUT Bit Offset */
#define MDIOS_DOUTR_2_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 2: DOUT Bit Value */

/* ===== MDIOS DINR_3 Register definition ===== */
#define MDIOS_DINR_3_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_3 Register definition ===== */
#define MDIOS_DOUTR_3_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 3: DOUT Bit Mask */
#define MDIOS_DOUTR_3_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 3: DOUT Bit Offset */
#define MDIOS_DOUTR_3_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 3: DOUT Bit Value */

/* ===== MDIOS DINR_4 Register definition ===== */
#define MDIOS_DINR_4_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_4 Register definition ===== */
#define MDIOS_DOUTR_4_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 4: DOUT Bit Mask */
#define MDIOS_DOUTR_4_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 4: DOUT Bit Offset */
#define MDIOS_DOUTR_4_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 4: DOUT Bit Value */

/* ===== MDIOS DINR_5 Register definition ===== */
#define MDIOS_DINR_5_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_5 Register definition ===== */
#define MDIOS_DOUTR_5_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 5: DOUT Bit Mask */
#define MDIOS_DOUTR_5_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 5: DOUT Bit Offset */
#define MDIOS_DOUTR_5_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 5: DOUT Bit Value */

/* ===== MDIOS DINR_6 Register definition ===== */
#define MDIOS_DINR_6_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_6 Register definition ===== */
#define MDIOS_DOUTR_6_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 6: DOUT Bit Mask */
#define MDIOS_DOUTR_6_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 6: DOUT Bit Offset */
#define MDIOS_DOUTR_6_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 6: DOUT Bit Value */

/* ===== MDIOS DINR_7 Register definition ===== */
#define MDIOS_DINR_7_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_7 Register definition ===== */
#define MDIOS_DOUTR_7_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 7: DOUT Bit Mask */
#define MDIOS_DOUTR_7_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 7: DOUT Bit Offset */
#define MDIOS_DOUTR_7_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 7: DOUT Bit Value */

/* ===== MDIOS DINR_8 Register definition ===== */
#define MDIOS_DINR_8_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_8 Register definition ===== */
#define MDIOS_DOUTR_8_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 8: DOUT Bit Mask */
#define MDIOS_DOUTR_8_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 8: DOUT Bit Offset */
#define MDIOS_DOUTR_8_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 8: DOUT Bit Value */

/* ===== MDIOS DINR_9 Register definition ===== */
#define MDIOS_DINR_9_DIN               BITS(0,15)

/* ===== MDIOS DOUTR_9 Register definition ===== */
#define MDIOS_DOUTR_9_DOUT_MASK        BITS(0,15)                           /*!< MDIOS DOUTR 9: DOUT Bit Mask */
#define MDIOS_DOUTR_9_DOUT_OFS         0U                                   /*!< MDIOS DOUTR 9: DOUT Bit Offset */
#define MDIOS_DOUTR_9_DOUT(regval)     (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 9: DOUT Bit Value */

/* ===== MDIOS DINR_10 Register definition ===== */
#define MDIOS_DINR_10_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_10 Register definition ===== */
#define MDIOS_DOUTR_10_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 10: DOUT Bit Mask */
#define MDIOS_DOUTR_10_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 10: DOUT Bit Offset */
#define MDIOS_DOUTR_10_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 10: DOUT Bit Value */

/* ===== MDIOS DINR_11 Register definition ===== */
#define MDIOS_DINR_11_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_11 Register definition ===== */
#define MDIOS_DOUTR_11_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 11: DOUT Bit Mask */
#define MDIOS_DOUTR_11_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 11: DOUT Bit Offset */
#define MDIOS_DOUTR_11_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 11: DOUT Bit Value */

/* ===== MDIOS DINR_12 Register definition ===== */
#define MDIOS_DINR_12_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_12 Register definition ===== */
#define MDIOS_DOUTR_12_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 12: DOUT Bit Mask */
#define MDIOS_DOUTR_12_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 12: DOUT Bit Offset */
#define MDIOS_DOUTR_12_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 12: DOUT Bit Value */

/* ===== MDIOS DINR_13 Register definition ===== */
#define MDIOS_DINR_13_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_13 Register definition ===== */
#define MDIOS_DOUTR_13_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 13: DOUT Bit Mask */
#define MDIOS_DOUTR_13_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 13: DOUT Bit Offset */
#define MDIOS_DOUTR_13_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 13: DOUT Bit Value */

/* ===== MDIOS DINR_14 Register definition ===== */
#define MDIOS_DINR_14_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_14 Register definition ===== */
#define MDIOS_DOUTR_14_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 14: DOUT Bit Mask */
#define MDIOS_DOUTR_14_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 14: DOUT Bit Offset */
#define MDIOS_DOUTR_14_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 14: DOUT Bit Value */

/* ===== MDIOS DINR_15 Register definition ===== */
#define MDIOS_DINR_15_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_15 Register definition ===== */
#define MDIOS_DOUTR_15_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 15: DOUT Bit Mask */
#define MDIOS_DOUTR_15_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 15: DOUT Bit Offset */
#define MDIOS_DOUTR_15_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 15: DOUT Bit Value */

/* ===== MDIOS DINR_16 Register definition ===== */
#define MDIOS_DINR_16_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_16 Register definition ===== */
#define MDIOS_DOUTR_16_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 16: DOUT Bit Mask */
#define MDIOS_DOUTR_16_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 16: DOUT Bit Offset */
#define MDIOS_DOUTR_16_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 16: DOUT Bit Value */

/* ===== MDIOS DINR_17 Register definition ===== */
#define MDIOS_DINR_17_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_17 Register definition ===== */
#define MDIOS_DOUTR_17_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 17: DOUT Bit Mask */
#define MDIOS_DOUTR_17_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 17: DOUT Bit Offset */
#define MDIOS_DOUTR_17_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 17: DOUT Bit Value */

/* ===== MDIOS DINR_18 Register definition ===== */
#define MDIOS_DINR_18_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_18 Register definition ===== */
#define MDIOS_DOUTR_18_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 18: DOUT Bit Mask */
#define MDIOS_DOUTR_18_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 18: DOUT Bit Offset */
#define MDIOS_DOUTR_18_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 18: DOUT Bit Value */

/* ===== MDIOS DINR_19 Register definition ===== */
#define MDIOS_DINR_19_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_19 Register definition ===== */
#define MDIOS_DOUTR_19_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 19: DOUT Bit Mask */
#define MDIOS_DOUTR_19_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 19: DOUT Bit Offset */
#define MDIOS_DOUTR_19_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 19: DOUT Bit Value */

/* ===== MDIOS DINR_20 Register definition ===== */
#define MDIOS_DINR_20_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_20 Register definition ===== */
#define MDIOS_DOUTR_20_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 20: DOUT Bit Mask */
#define MDIOS_DOUTR_20_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 20: DOUT Bit Offset */
#define MDIOS_DOUTR_20_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 20: DOUT Bit Value */

/* ===== MDIOS DINR_21 Register definition ===== */
#define MDIOS_DINR_21_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_21 Register definition ===== */
#define MDIOS_DOUTR_21_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 21: DOUT Bit Mask */
#define MDIOS_DOUTR_21_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 21: DOUT Bit Offset */
#define MDIOS_DOUTR_21_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 21: DOUT Bit Value */

/* ===== MDIOS DINR_22 Register definition ===== */
#define MDIOS_DINR_22_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_22 Register definition ===== */
#define MDIOS_DOUTR_22_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 22: DOUT Bit Mask */
#define MDIOS_DOUTR_22_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 22: DOUT Bit Offset */
#define MDIOS_DOUTR_22_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 22: DOUT Bit Value */

/* ===== MDIOS DINR_23 Register definition ===== */
#define MDIOS_DINR_23_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_23 Register definition ===== */
#define MDIOS_DOUTR_23_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 23: DOUT Bit Mask */
#define MDIOS_DOUTR_23_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 23: DOUT Bit Offset */
#define MDIOS_DOUTR_23_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 23: DOUT Bit Value */

/* ===== MDIOS DINR_24 Register definition ===== */
#define MDIOS_DINR_24_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_24 Register definition ===== */
#define MDIOS_DOUTR_24_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 24: DOUT Bit Mask */
#define MDIOS_DOUTR_24_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 24: DOUT Bit Offset */
#define MDIOS_DOUTR_24_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 24: DOUT Bit Value */

/* ===== MDIOS DINR_25 Register definition ===== */
#define MDIOS_DINR_25_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_25 Register definition ===== */
#define MDIOS_DOUTR_25_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 25: DOUT Bit Mask */
#define MDIOS_DOUTR_25_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 25: DOUT Bit Offset */
#define MDIOS_DOUTR_25_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 25: DOUT Bit Value */

/* ===== MDIOS DINR_26 Register definition ===== */
#define MDIOS_DINR_26_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_26 Register definition ===== */
#define MDIOS_DOUTR_26_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 26: DOUT Bit Mask */
#define MDIOS_DOUTR_26_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 26: DOUT Bit Offset */
#define MDIOS_DOUTR_26_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 26: DOUT Bit Value */

/* ===== MDIOS DINR_27 Register definition ===== */
#define MDIOS_DINR_27_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_27 Register definition ===== */
#define MDIOS_DOUTR_27_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 27: DOUT Bit Mask */
#define MDIOS_DOUTR_27_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 27: DOUT Bit Offset */
#define MDIOS_DOUTR_27_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 27: DOUT Bit Value */

/* ===== MDIOS DINR_28 Register definition ===== */
#define MDIOS_DINR_28_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_28 Register definition ===== */
#define MDIOS_DOUTR_28_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 28: DOUT Bit Mask */
#define MDIOS_DOUTR_28_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 28: DOUT Bit Offset */
#define MDIOS_DOUTR_28_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 28: DOUT Bit Value */

/* ===== MDIOS DINR_29 Register definition ===== */
#define MDIOS_DINR_29_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_29 Register definition ===== */
#define MDIOS_DOUTR_29_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 29: DOUT Bit Mask */
#define MDIOS_DOUTR_29_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 29: DOUT Bit Offset */
#define MDIOS_DOUTR_29_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 29: DOUT Bit Value */

/* ===== MDIOS DINR_30 Register definition ===== */
#define MDIOS_DINR_30_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_30 Register definition ===== */
#define MDIOS_DOUTR_30_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 30: DOUT Bit Mask */
#define MDIOS_DOUTR_30_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 30: DOUT Bit Offset */
#define MDIOS_DOUTR_30_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 30: DOUT Bit Value */

/* ===== MDIOS DINR_31 Register definition ===== */
#define MDIOS_DINR_31_DIN              BITS(0,15)

/* ===== MDIOS DOUTR_31 Register definition ===== */
#define MDIOS_DOUTR_31_DOUT_MASK       BITS(0,15)                           /*!< MDIOS DOUTR 31: DOUT Bit Mask */
#define MDIOS_DOUTR_31_DOUT_OFS        0U                                   /*!< MDIOS DOUTR 31: DOUT Bit Offset */
#define MDIOS_DOUTR_31_DOUT(regval)    (BITS(0,15) & ((uint32_t)(regval) << 0))  /*!< MDIOS DOUTR 31: DOUT Bit Value */

/* ===== MDIOS HWCFGR Register definition ===== */
#define MDIOS_HWCFGR_NBREG             BITS(0,7)

/* ===== MDIOS VERR Register definition ===== */
#define MDIOS_VERR_MINREV              BITS(0,3)
#define MDIOS_VERR_MAJREV              BITS(4,7)

/* ===== MDIOS IPIDR Register definition ===== */
#define MDIOS_IPIDR_ID                 BITS(0,31)

/* ===== MDIOS SIDR Register definition ===== */
#define MDIOS_SIDR_SID                 BITS(0,31)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Initialize the MDIOS and enable the peripheral
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  init initialization parameters, see @ref mdios_init_t
 */
void mdios_init(MDIOS_TypeDef *mdios, mdios_init_t init);

/**
 * @brief  Write one output register of the MDIOS
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num output register index, range [0, 31]
 * @param  data 16-bit value written to DOUTR[reg_num]
 */
void mdios_write_reg(MDIOS_TypeDef *mdios, uint32_t reg_num, uint16_t data);

/**
 * @brief  Read one input register of the MDIOS
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num input register index, range [0, 31]
 * @param  data pointer that receives DINR[reg_num]
 */
void mdios_read_reg(MDIOS_TypeDef *mdios, uint32_t reg_num, uint16_t *data);

/**
 * @brief  Get the registers written by the MDIO master
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @return Bit map of the written register indexes
 */
uint32_t mdios_get_written_reg_address(MDIOS_TypeDef *mdios);

/**
 * @brief  Get the registers read by the MDIO master
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @return Bit map of the read register indexes
 */
uint32_t mdios_get_read_reg_address(MDIOS_TypeDef *mdios);

/**
 * @brief  Clear the written register flags
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num bit map of the register indexes to be cleared, range [0, 31]
 */
void mdios_clear_write_reg_address(MDIOS_TypeDef *mdios, uint32_t reg_num);

/**
 * @brief  Clear the read register flags
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num bit map of the register indexes to be cleared, range [0, 31]
 */
void mdios_clear_read_reg_address(MDIOS_TypeDef *mdios, uint32_t reg_num);

/**
 * @brief  Enable or disable the MDIOS interrupts
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  interrupt interrupt mask, any combination of MDIOS_CR_WRIE, MDIOS_CR_RDIE and MDIOS_CR_EIE
 * @param  status ENABLE or DISABLE
 */
void mdios_interrupt_enable(MDIOS_TypeDef *mdios, uint32_t interrupt, ControlStatus status);

/**
 * @brief  Check whether the given MDIOS interrupt is enabled
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  interrupt interrupt mask to be tested, e.g. MDIOS_CR_WRIE
 * @return SET when the interrupt is enabled, RESET otherwise
 */
FlagStatus mdios_get_interrupt_enable(MDIOS_TypeDef *mdios, uint32_t interrupt);

/**
 * @brief  Check whether the given MDIOS status flag is set
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  status status flag to be tested, e.g. MDIOS_SR_PERF
 * @return SET when the flag is set, RESET otherwise
 */
FlagStatus mdios_get_interrupt_status(MDIOS_TypeDef *mdios, uint32_t status);

/**
 * @brief  Clear the given MDIOS status flag
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  status clear mask, e.g. MDIOS_CLRFR_CPERF
 */
void mdios_clear_interrupt_status(MDIOS_TypeDef *mdios, uint32_t status);

/* ---------------------------------------------- Private macros ---------------------------------------------- */

/**
 * @brief  Check the MDIOS port address parameter
 * @param  addr port address, must be lower than 32
 */
#define IS_MDIOS_PORTADDRESS(addr)                  ((addr) < 32U)

/**
 * @brief  Check the MDIOS register index parameter
 * @param  reg register index, must be lower than 32
 */
#define IS_MDIOS_REGISTER(reg)                      ((reg) < 32U)

#ifdef __cplusplus
}
#endif

#endif /* T0_MDIOS_H */
