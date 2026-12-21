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

#ifndef T0_CAPC_H
#define T0_CAPC_H

/*!
 * @file     t0_capc.h
 * @brief    This file contains all the function prototypes for the CAPC firmware
 */

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ===== CAPC channel selection ===== */
#define CAPC_CH0                          ((uint32_t)0x0000U)               /*!< CAPC channel 0 */
#define CAPC_CH1                          ((uint32_t)0x0001U)               /*!< CAPC channel 1 */
#define CAPC_CH2                          ((uint32_t)0x0002U)               /*!< CAPC channel 2 */
#define CAPC_CH3                          ((uint32_t)0x0003U)               /*!< CAPC channel 3 */
#define CAPC_CH4                          ((uint32_t)0x0004U)               /*!< CAPC channel 4 */
#define CAPC_CH5                          ((uint32_t)0x0005U)               /*!< CAPC channel 5 */
#define CAPC_CH6                          ((uint32_t)0x0006U)               /*!< CAPC channel 6 */
#define CAPC_CH7                          ((uint32_t)0x0007U)               /*!< CAPC channel 7 */

/**
 * @brief  CAPC counter threshold configuration
 */
typedef struct
{
    uint32_t ABS_CNT0;                          /*!< CHx absolute counter threshold 0 */
    uint32_t ABS_CNT1;                          /*!< CHx absolute counter threshold 1 */
    uint32_t ABS_CNT2;                          /*!< CHx absolute counter threshold 2 */
    uint32_t ABS_CNT3;                          /*!< CHx absolute counter threshold 3 */
    uint32_t REL_CNT0;                          /*!< CHx relative counter threshold 0 */
    uint32_t REL_CNT1;                          /*!< CHx relative counter threshold 1 */
    uint32_t REL_CNT2;                          /*!< CHx relative counter threshold 2 */
    uint32_t REL_CNT3;                          /*!< CHx relative counter threshold 3 */
    uint32_t ABS_DCNT0;                         /*!< CHx absolute delta counter threshold 0 */
    uint32_t ABS_DCNT1;                         /*!< CHx absolute delta counter threshold 1 */
    uint32_t ABS_DCNT2;                         /*!< CHx absolute delta counter threshold 2 */
    uint32_t ABS_DCNT3;                         /*!< CHx absolute delta counter threshold 3 */
} capc_init_t;

/**
 * @brief  CAPC sampling and filter configuration
 */
typedef struct
{
    uint32_t SW;                                /*!< Oversampling ratio of the sampling window */
    uint32_t MWN;                               /*!< Moving window number of the counter */
    uint32_t REFSEL;                            /*!< Reference voltage selection */
    uint32_t GAIN;                              /*!< Gain of the digital filter */
    uint32_t SHIFT;                             /*!< Shift of the digital filter */
    uint32_t BYP;                               /*!< 1 to bypass the Kalman filter, 0 to enable it */
    uint32_t EN;                                /*!< Reserved, not used by capc_config() */
    uint32_t ACTIVE;                            /*!< Reserved, not used by capc_config() */
} capc_cfg_t;

#define CAPC_CH0_ABS_CNT0_OFFSET                                       0x0 /*!< N/A */
#define CAPC_CH0_ABS_CNT1_OFFSET                                       0x4 /*!< N/A */
#define CAPC_CH0_ABS_CNT2_OFFSET                                       0x8 /*!< N/A */
#define CAPC_CH0_ABS_CNT3_OFFSET                                       0xc /*!< N/A */
#define CAPC_CH0_REL_CNT0_OFFSET                                       0x10 /*!< N/A */
#define CAPC_CH0_REL_CNT1_OFFSET                                       0x14 /*!< N/A */
#define CAPC_CH0_REL_CNT2_OFFSET                                       0x18 /*!< N/A */
#define CAPC_CH0_REL_CNT3_OFFSET                                       0x1c /*!< N/A */
#define CAPC_CH0_ABS_DCNT0_OFFSET                                      0x20 /*!< N/A */
#define CAPC_CH0_ABS_DCNT1_OFFSET                                      0x24 /*!< N/A */
#define CAPC_CH0_ABS_DCNT2_OFFSET                                      0x28 /*!< N/A */
#define CAPC_CH0_ABS_DCNT3_OFFSET                                      0x2c /*!< N/A */
#define CAPC_CH0_ISR_OFFSET                                            0x30 /*!< N/A */
#define CAPC_CH0_ICR_OFFSET                                            0x34 /*!< N/A */
#define CAPC_CH0_IE_OFFSET                                             0x38 /*!< N/A */
#define CAPC_CH0_SMP_CFG_OFFSET                                        0x3c /*!< N/A */
#define CAPC_CH0_FLT_CFG_OFFSET                                        0x300 /*!< N/A */
#define CAPC_CH1_ABS_CNT0_OFFSET                                       0x40 /*!< N/A */
#define CAPC_CH1_ABS_CNT1_OFFSET                                       0x44 /*!< N/A */
#define CAPC_CH1_ABS_CNT2_OFFSET                                       0x48 /*!< N/A */
#define CAPC_CH1_ABS_CNT3_OFFSET                                       0x4c /*!< N/A */
#define CAPC_CH1_REL_CNT0_OFFSET                                       0x50 /*!< N/A */
#define CAPC_CH1_REL_CNT1_OFFSET                                       0x54 /*!< N/A */
#define CAPC_CH1_REL_CNT2_OFFSET                                       0x58 /*!< N/A */
#define CAPC_CH1_REL_CNT3_OFFSET                                       0x5c /*!< N/A */
#define CAPC_CH1_ABS_DCNT0_OFFSET                                      0x60 /*!< N/A */
#define CAPC_CH1_ABS_DCNT1_OFFSET                                      0x64 /*!< N/A */
#define CAPC_CH1_ABS_DCNT2_OFFSET                                      0x68 /*!< N/A */
#define CAPC_CH1_ABS_DCNT3_OFFSET                                      0x6c /*!< N/A */
#define CAPC_CH1_ISR_OFFSET                                            0x70 /*!< N/A */
#define CAPC_CH1_ICR_OFFSET                                            0x74 /*!< N/A */
#define CAPC_CH1_IE_OFFSET                                             0x78 /*!< N/A */
#define CAPC_CH1_SMP_CFG_OFFSET                                        0x7c /*!< N/A */
#define CAPC_CH1_FLT_CFG_OFFSET                                        0x304 /*!< N/A */
#define CAPC_CH2_ABS_CNT0_OFFSET                                       0x80 /*!< N/A */
#define CAPC_CH2_ABS_CNT1_OFFSET                                       0x84 /*!< N/A */
#define CAPC_CH2_ABS_CNT2_OFFSET                                       0x88 /*!< N/A */
#define CAPC_CH2_ABS_CNT3_OFFSET                                       0x8c /*!< N/A */
#define CAPC_CH2_REL_CNT0_OFFSET                                       0x90 /*!< N/A */
#define CAPC_CH2_REL_CNT1_OFFSET                                       0x94 /*!< N/A */
#define CAPC_CH2_REL_CNT2_OFFSET                                       0x98 /*!< N/A */
#define CAPC_CH2_REL_CNT3_OFFSET                                       0x9c /*!< N/A */
#define CAPC_CH2_ABS_DCNT0_OFFSET                                      0xa0 /*!< N/A */
#define CAPC_CH2_ABS_DCNT1_OFFSET                                      0xa4 /*!< N/A */
#define CAPC_CH2_ABS_DCNT2_OFFSET                                      0xa8 /*!< N/A */
#define CAPC_CH2_ABS_DCNT3_OFFSET                                      0xac /*!< N/A */
#define CAPC_CH2_ISR_OFFSET                                            0xb0 /*!< N/A */
#define CAPC_CH2_ICR_OFFSET                                            0xb4 /*!< N/A */
#define CAPC_CH2_IE_OFFSET                                             0xb8 /*!< N/A */
#define CAPC_CH2_SMP_CFG_OFFSET                                        0xbc /*!< N/A */
#define CAPC_CH2_FLT_CFG_OFFSET                                        0x308 /*!< N/A */
#define CAPC_CH3_ABS_CNT0_OFFSET                                       0xc0 /*!< N/A */
#define CAPC_CH3_ABS_CNT1_OFFSET                                       0xc4 /*!< N/A */
#define CAPC_CH3_ABS_CNT2_OFFSET                                       0xc8 /*!< N/A */
#define CAPC_CH3_ABS_CNT3_OFFSET                                       0xcc /*!< N/A */
#define CAPC_CH3_REL_CNT0_OFFSET                                       0xd0 /*!< N/A */
#define CAPC_CH3_REL_CNT1_OFFSET                                       0xd4 /*!< N/A */
#define CAPC_CH3_REL_CNT2_OFFSET                                       0xd8 /*!< N/A */
#define CAPC_CH3_REL_CNT3_OFFSET                                       0xdc /*!< N/A */
#define CAPC_CH3_ABS_DCNT0_OFFSET                                      0xe0 /*!< N/A */
#define CAPC_CH3_ABS_DCNT1_OFFSET                                      0xe4 /*!< N/A */
#define CAPC_CH3_ABS_DCNT2_OFFSET                                      0xe8 /*!< N/A */
#define CAPC_CH3_ABS_DCNT3_OFFSET                                      0xec /*!< N/A */
#define CAPC_CH3_ISR_OFFSET                                            0xf0 /*!< N/A */
#define CAPC_CH3_ICR_OFFSET                                            0xf4 /*!< N/A */
#define CAPC_CH3_IE_OFFSET                                             0xf8 /*!< N/A */
#define CAPC_CH3_SMP_CFG_OFFSET                                        0xfc /*!< N/A */
#define CAPC_CH3_FLT_CFG_OFFSET                                        0x30c /*!< N/A */
#define CAPC_CH4_ABS_CNT0_OFFSET                                       0x100 /*!< N/A */
#define CAPC_CH4_ABS_CNT1_OFFSET                                       0x104 /*!< N/A */
#define CAPC_CH4_ABS_CNT2_OFFSET                                       0x108 /*!< N/A */
#define CAPC_CH4_ABS_CNT3_OFFSET                                       0x10c /*!< N/A */
#define CAPC_CH4_REL_CNT0_OFFSET                                       0x110 /*!< N/A */
#define CAPC_CH4_REL_CNT1_OFFSET                                       0x114 /*!< N/A */
#define CAPC_CH4_REL_CNT2_OFFSET                                       0x118 /*!< N/A */
#define CAPC_CH4_REL_CNT3_OFFSET                                       0x11c /*!< N/A */
#define CAPC_CH4_ABS_DCNT0_OFFSET                                      0x120 /*!< N/A */
#define CAPC_CH4_ABS_DCNT1_OFFSET                                      0x124 /*!< N/A */
#define CAPC_CH4_ABS_DCNT2_OFFSET                                      0x128 /*!< N/A */
#define CAPC_CH4_ABS_DCNT3_OFFSET                                      0x12c /*!< N/A */
#define CAPC_CH4_ISR_OFFSET                                            0x130 /*!< N/A */
#define CAPC_CH4_ICR_OFFSET                                            0x134 /*!< N/A */
#define CAPC_CH4_IE_OFFSET                                             0x138 /*!< N/A */
#define CAPC_CH4_SMP_CFG_OFFSET                                        0x13c /*!< N/A */
#define CAPC_CH4_FLT_CFG_OFFSET                                        0x310 /*!< N/A */
#define CAPC_CH5_ABS_CNT0_OFFSET                                       0x140 /*!< N/A */
#define CAPC_CH5_ABS_CNT1_OFFSET                                       0x144 /*!< N/A */
#define CAPC_CH5_ABS_CNT2_OFFSET                                       0x148 /*!< N/A */
#define CAPC_CH5_ABS_CNT3_OFFSET                                       0x14c /*!< N/A */
#define CAPC_CH5_REL_CNT0_OFFSET                                       0x150 /*!< N/A */
#define CAPC_CH5_REL_CNT1_OFFSET                                       0x154 /*!< N/A */
#define CAPC_CH5_REL_CNT2_OFFSET                                       0x158 /*!< N/A */
#define CAPC_CH5_REL_CNT3_OFFSET                                       0x15c /*!< N/A */
#define CAPC_CH5_ABS_DCNT0_OFFSET                                      0x160 /*!< N/A */
#define CAPC_CH5_ABS_DCNT1_OFFSET                                      0x164 /*!< N/A */
#define CAPC_CH5_ABS_DCNT2_OFFSET                                      0x168 /*!< N/A */
#define CAPC_CH5_ABS_DCNT3_OFFSET                                      0x16c /*!< N/A */
#define CAPC_CH5_ISR_OFFSET                                            0x170 /*!< N/A */
#define CAPC_CH5_ICR_OFFSET                                            0x174 /*!< N/A */
#define CAPC_CH5_IE_OFFSET                                             0x178 /*!< N/A */
#define CAPC_CH5_SMP_CFG_OFFSET                                        0x17c /*!< N/A */
#define CAPC_CH5_FLT_CFG_OFFSET                                        0x314 /*!< N/A */
#define CAPC_CH6_ABS_CNT0_OFFSET                                       0x180 /*!< N/A */
#define CAPC_CH6_ABS_CNT1_OFFSET                                       0x184 /*!< N/A */
#define CAPC_CH6_ABS_CNT2_OFFSET                                       0x188 /*!< N/A */
#define CAPC_CH6_ABS_CNT3_OFFSET                                       0x18c /*!< N/A */
#define CAPC_CH6_REL_CNT0_OFFSET                                       0x190 /*!< N/A */
#define CAPC_CH6_REL_CNT1_OFFSET                                       0x194 /*!< N/A */
#define CAPC_CH6_REL_CNT2_OFFSET                                       0x198 /*!< N/A */
#define CAPC_CH6_REL_CNT3_OFFSET                                       0x19c /*!< N/A */
#define CAPC_CH6_ABS_DCNT0_OFFSET                                      0x1a0 /*!< N/A */
#define CAPC_CH6_ABS_DCNT1_OFFSET                                      0x1a4 /*!< N/A */
#define CAPC_CH6_ABS_DCNT2_OFFSET                                      0x1a8 /*!< N/A */
#define CAPC_CH6_ABS_DCNT3_OFFSET                                      0x1ac /*!< N/A */
#define CAPC_CH6_ISR_OFFSET                                            0x1b0 /*!< N/A */
#define CAPC_CH6_ICR_OFFSET                                            0x1b4 /*!< N/A */
#define CAPC_CH6_IE_OFFSET                                             0x1b8 /*!< N/A */
#define CAPC_CH6_SMP_CFG_OFFSET                                        0x1bc /*!< N/A */
#define CAPC_CH6_FLT_CFG_OFFSET                                        0x318 /*!< N/A */
#define CAPC_CH7_ABS_CNT0_OFFSET                                       0x1c0 /*!< N/A */
#define CAPC_CH7_ABS_CNT1_OFFSET                                       0x1c4 /*!< N/A */
#define CAPC_CH7_ABS_CNT2_OFFSET                                       0x1c8 /*!< N/A */
#define CAPC_CH7_ABS_CNT3_OFFSET                                       0x1cc /*!< N/A */
#define CAPC_CH7_REL_CNT0_OFFSET                                       0x1d0 /*!< N/A */
#define CAPC_CH7_REL_CNT1_OFFSET                                       0x1d4 /*!< N/A */
#define CAPC_CH7_REL_CNT2_OFFSET                                       0x1d8 /*!< N/A */
#define CAPC_CH7_REL_CNT3_OFFSET                                       0x1dc /*!< N/A */
#define CAPC_CH7_ABS_DCNT0_OFFSET                                      0x1e0 /*!< N/A */
#define CAPC_CH7_ABS_DCNT1_OFFSET                                      0x1e4 /*!< N/A */
#define CAPC_CH7_ABS_DCNT2_OFFSET                                      0x1e8 /*!< N/A */
#define CAPC_CH7_ABS_DCNT3_OFFSET                                      0x1ec /*!< N/A */
#define CAPC_CH7_ISR_OFFSET                                            0x1f0 /*!< N/A */
#define CAPC_CH7_ICR_OFFSET                                            0x1f4 /*!< N/A */
#define CAPC_CH7_IE_OFFSET                                             0x1f8 /*!< N/A */
#define CAPC_CH7_SMP_CFG_OFFSET                                        0x1fc /*!< N/A */
#define CAPC_CH7_FLT_CFG_OFFSET                                        0x31c /*!< N/A */
#define CAPC_CFG_OFFSET                                                0x200 /*!< N/A */
#define CAPC_VER_OFFSET                                                0x3c0 /*!< CAPC Version Register(CAPCVER) */

 /* ===== CAPC CH0_ABS_CNT0 Register definition ===== */
#define CAPC_CH0_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS CNT0: THRD Bit Mask */
#define CAPC_CH0_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS CNT0: THRD Bit Offset */
#define CAPC_CH0_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH0_ABS_CNT1 Register definition ===== */
#define CAPC_CH0_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS CNT1: THRD Bit Mask */
#define CAPC_CH0_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS CNT1: THRD Bit Offset */
#define CAPC_CH0_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH0_ABS_CNT2 Register definition ===== */
#define CAPC_CH0_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS CNT2: THRD Bit Mask */
#define CAPC_CH0_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS CNT2: THRD Bit Offset */
#define CAPC_CH0_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH0_ABS_CNT3 Register definition ===== */
#define CAPC_CH0_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS CNT3: THRD Bit Mask */
#define CAPC_CH0_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS CNT3: THRD Bit Offset */
#define CAPC_CH0_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH0_REL_CNT0 Register definition ===== */
#define CAPC_CH0_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 REL CNT0: THRD Bit Mask */
#define CAPC_CH0_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH0 REL CNT0: THRD Bit Offset */
#define CAPC_CH0_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH0_REL_CNT1 Register definition ===== */
#define CAPC_CH0_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 REL CNT1: THRD Bit Mask */
#define CAPC_CH0_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH0 REL CNT1: THRD Bit Offset */
#define CAPC_CH0_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH0_REL_CNT2 Register definition ===== */
#define CAPC_CH0_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 REL CNT2: THRD Bit Mask */
#define CAPC_CH0_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH0 REL CNT2: THRD Bit Offset */
#define CAPC_CH0_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH0_REL_CNT3 Register definition ===== */
#define CAPC_CH0_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 REL CNT3: THRD Bit Mask */
#define CAPC_CH0_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH0 REL CNT3: THRD Bit Offset */
#define CAPC_CH0_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH0_ABS_DCNT0 Register definition ===== */
#define CAPC_CH0_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH0_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH0_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH0_ABS_DCNT1 Register definition ===== */
#define CAPC_CH0_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH0_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH0_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH0_ABS_DCNT2 Register definition ===== */
#define CAPC_CH0_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH0_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH0_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH0_ABS_DCNT3 Register definition ===== */
#define CAPC_CH0_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH0 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH0_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH0 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH0_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH0_ISR Register definition ===== */
#define CAPC_CH0_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH0_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH0_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH0_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH0_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH0_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH0_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH0_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH0_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH0_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH0_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH0_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH0_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH0_ICR Register definition ===== */
#define CAPC_CH0_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH0_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH0 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH0_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH0_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH0_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH0 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH0_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH0 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH0_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH0_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH0 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH0_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH0 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH0_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH0_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH0 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH0_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH0 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH0_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH0_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH0 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH0_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH0 ICR: RELTFCR0 Bit Value */
#define CAPC_CH0_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH0_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH0 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH0_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH0 ICR: RELTFCR1 Bit Value */
#define CAPC_CH0_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH0_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH0 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH0_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH0 ICR: RELTFCR2 Bit Value */
#define CAPC_CH0_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH0_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH0 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH0_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH0 ICR: RELTFCR3 Bit Value */
#define CAPC_CH0_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH0_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH0 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH0_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH0 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH0_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH0_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH0 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH0_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH0 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH0_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH0_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH0 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH0_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH0 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH0_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH0_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH0 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH0_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH0 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH0_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH0_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH0 ICR: OVRFCR Bit Offset */
#define CAPC_CH0_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH0 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH0_IE Register definition ===== */
#define CAPC_CH0_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH0 IE: ABSTIE0 Bit Offset */
#define CAPC_CH0_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 IE: ABSTIE0 Bit Value */
#define CAPC_CH0_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH0 IE: ABSTIE1 Bit Offset */
#define CAPC_CH0_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH0 IE: ABSTIE1 Bit Value */
#define CAPC_CH0_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH0 IE: ABSTIE2 Bit Offset */
#define CAPC_CH0_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH0 IE: ABSTIE2 Bit Value */
#define CAPC_CH0_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH0 IE: ABSTIE3 Bit Offset */
#define CAPC_CH0_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH0 IE: ABSTIE3 Bit Value */
#define CAPC_CH0_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH0 IE: RELTIE0 Bit Offset */
#define CAPC_CH0_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH0 IE: RELTIE0 Bit Value */
#define CAPC_CH0_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH0 IE: RELTIE1 Bit Offset */
#define CAPC_CH0_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH0 IE: RELTIE1 Bit Value */
#define CAPC_CH0_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH0 IE: RELTIE2 Bit Offset */
#define CAPC_CH0_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH0 IE: RELTIE2 Bit Value */
#define CAPC_CH0_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH0 IE: RELTIE3 Bit Offset */
#define CAPC_CH0_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH0 IE: RELTIE3 Bit Value */
#define CAPC_CH0_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH0 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH0_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH0 IE: ABSDTIE0 Bit Value */
#define CAPC_CH0_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH0 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH0_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH0 IE: ABSDTIE1 Bit Value */
#define CAPC_CH0_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH0 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH0_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH0 IE: ABSDTIE2 Bit Value */
#define CAPC_CH0_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH0 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH0_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH0 IE: ABSDTIE3 Bit Value */
#define CAPC_CH0_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH0_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH0 IE: OVRIE Bit Offset */
#define CAPC_CH0_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH0 IE: OVRIE Bit Value */

 /* ===== CAPC CH0_SMP_CFG Register definition ===== */
#define CAPC_CH0_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH0 SMP CFG: SW Bit Mask */
#define CAPC_CH0_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH0 SMP CFG: SW Bit Offset */
#define CAPC_CH0_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 SMP CFG: SW Bit Value */
#define CAPC_CH0_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH0 SMP CFG: MWN Bit Mask */
#define CAPC_CH0_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH0 SMP CFG: MWN Bit Offset */
#define CAPC_CH0_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH0 SMP CFG: MWN Bit Value */
#define CAPC_CH0_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH0_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH0 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH0_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH0 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH0_FLT_CFG Register definition ===== */
#define CAPC_CH0_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH0 FLT CFG: GAIN Bit Mask */
#define CAPC_CH0_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH0 FLT CFG: GAIN Bit Offset */
#define CAPC_CH0_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH0 FLT CFG: GAIN Bit Value */
#define CAPC_CH0_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH0 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH0_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH0 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH0_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH0 FLT CFG: SHIFT Bit Value */
#define CAPC_CH0_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH0_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH0 FLT CFG: BYP Bit Offset */
#define CAPC_CH0_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH0 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH1_ABS_CNT0 Register definition ===== */
#define CAPC_CH1_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS CNT0: THRD Bit Mask */
#define CAPC_CH1_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS CNT0: THRD Bit Offset */
#define CAPC_CH1_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH1_ABS_CNT1 Register definition ===== */
#define CAPC_CH1_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS CNT1: THRD Bit Mask */
#define CAPC_CH1_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS CNT1: THRD Bit Offset */
#define CAPC_CH1_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH1_ABS_CNT2 Register definition ===== */
#define CAPC_CH1_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS CNT2: THRD Bit Mask */
#define CAPC_CH1_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS CNT2: THRD Bit Offset */
#define CAPC_CH1_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH1_ABS_CNT3 Register definition ===== */
#define CAPC_CH1_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS CNT3: THRD Bit Mask */
#define CAPC_CH1_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS CNT3: THRD Bit Offset */
#define CAPC_CH1_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH1_REL_CNT0 Register definition ===== */
#define CAPC_CH1_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 REL CNT0: THRD Bit Mask */
#define CAPC_CH1_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH1 REL CNT0: THRD Bit Offset */
#define CAPC_CH1_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH1_REL_CNT1 Register definition ===== */
#define CAPC_CH1_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 REL CNT1: THRD Bit Mask */
#define CAPC_CH1_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH1 REL CNT1: THRD Bit Offset */
#define CAPC_CH1_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH1_REL_CNT2 Register definition ===== */
#define CAPC_CH1_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 REL CNT2: THRD Bit Mask */
#define CAPC_CH1_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH1 REL CNT2: THRD Bit Offset */
#define CAPC_CH1_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH1_REL_CNT3 Register definition ===== */
#define CAPC_CH1_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 REL CNT3: THRD Bit Mask */
#define CAPC_CH1_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH1 REL CNT3: THRD Bit Offset */
#define CAPC_CH1_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH1_ABS_DCNT0 Register definition ===== */
#define CAPC_CH1_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH1_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH1_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH1_ABS_DCNT1 Register definition ===== */
#define CAPC_CH1_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH1_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH1_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH1_ABS_DCNT2 Register definition ===== */
#define CAPC_CH1_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH1_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH1_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH1_ABS_DCNT3 Register definition ===== */
#define CAPC_CH1_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH1 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH1_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH1 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH1_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH1_ISR Register definition ===== */
#define CAPC_CH1_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH1_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH1_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH1_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH1_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH1_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH1_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH1_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH1_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH1_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH1_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH1_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH1_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH1_ICR Register definition ===== */
#define CAPC_CH1_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH1_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH1 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH1_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH1_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH1_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH1 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH1_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH1 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH1_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH1_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH1 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH1_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH1 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH1_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH1_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH1 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH1_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH1 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH1_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH1_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH1 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH1_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH1 ICR: RELTFCR0 Bit Value */
#define CAPC_CH1_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH1_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH1 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH1_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH1 ICR: RELTFCR1 Bit Value */
#define CAPC_CH1_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH1_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH1 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH1_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH1 ICR: RELTFCR2 Bit Value */
#define CAPC_CH1_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH1_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH1 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH1_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH1 ICR: RELTFCR3 Bit Value */
#define CAPC_CH1_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH1_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH1 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH1_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH1 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH1_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH1_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH1 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH1_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH1 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH1_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH1_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH1 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH1_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH1 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH1_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH1_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH1 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH1_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH1 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH1_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH1_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH1 ICR: OVRFCR Bit Offset */
#define CAPC_CH1_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH1 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH1_IE Register definition ===== */
#define CAPC_CH1_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH1 IE: ABSTIE0 Bit Offset */
#define CAPC_CH1_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 IE: ABSTIE0 Bit Value */
#define CAPC_CH1_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH1 IE: ABSTIE1 Bit Offset */
#define CAPC_CH1_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH1 IE: ABSTIE1 Bit Value */
#define CAPC_CH1_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH1 IE: ABSTIE2 Bit Offset */
#define CAPC_CH1_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH1 IE: ABSTIE2 Bit Value */
#define CAPC_CH1_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH1 IE: ABSTIE3 Bit Offset */
#define CAPC_CH1_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH1 IE: ABSTIE3 Bit Value */
#define CAPC_CH1_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH1 IE: RELTIE0 Bit Offset */
#define CAPC_CH1_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH1 IE: RELTIE0 Bit Value */
#define CAPC_CH1_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH1 IE: RELTIE1 Bit Offset */
#define CAPC_CH1_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH1 IE: RELTIE1 Bit Value */
#define CAPC_CH1_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH1 IE: RELTIE2 Bit Offset */
#define CAPC_CH1_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH1 IE: RELTIE2 Bit Value */
#define CAPC_CH1_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH1 IE: RELTIE3 Bit Offset */
#define CAPC_CH1_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH1 IE: RELTIE3 Bit Value */
#define CAPC_CH1_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH1 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH1_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH1 IE: ABSDTIE0 Bit Value */
#define CAPC_CH1_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH1 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH1_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH1 IE: ABSDTIE1 Bit Value */
#define CAPC_CH1_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH1 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH1_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH1 IE: ABSDTIE2 Bit Value */
#define CAPC_CH1_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH1 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH1_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH1 IE: ABSDTIE3 Bit Value */
#define CAPC_CH1_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH1_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH1 IE: OVRIE Bit Offset */
#define CAPC_CH1_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH1 IE: OVRIE Bit Value */

 /* ===== CAPC CH1_SMP_CFG Register definition ===== */
#define CAPC_CH1_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH1 SMP CFG: SW Bit Mask */
#define CAPC_CH1_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH1 SMP CFG: SW Bit Offset */
#define CAPC_CH1_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 SMP CFG: SW Bit Value */
#define CAPC_CH1_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH1 SMP CFG: MWN Bit Mask */
#define CAPC_CH1_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH1 SMP CFG: MWN Bit Offset */
#define CAPC_CH1_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH1 SMP CFG: MWN Bit Value */
#define CAPC_CH1_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH1_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH1 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH1_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH1 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH1_FLT_CFG Register definition ===== */
#define CAPC_CH1_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH1 FLT CFG: GAIN Bit Mask */
#define CAPC_CH1_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH1 FLT CFG: GAIN Bit Offset */
#define CAPC_CH1_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH1 FLT CFG: GAIN Bit Value */
#define CAPC_CH1_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH1 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH1_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH1 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH1_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH1 FLT CFG: SHIFT Bit Value */
#define CAPC_CH1_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH1_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH1 FLT CFG: BYP Bit Offset */
#define CAPC_CH1_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH1 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH2_ABS_CNT0 Register definition ===== */
#define CAPC_CH2_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS CNT0: THRD Bit Mask */
#define CAPC_CH2_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS CNT0: THRD Bit Offset */
#define CAPC_CH2_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH2_ABS_CNT1 Register definition ===== */
#define CAPC_CH2_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS CNT1: THRD Bit Mask */
#define CAPC_CH2_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS CNT1: THRD Bit Offset */
#define CAPC_CH2_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH2_ABS_CNT2 Register definition ===== */
#define CAPC_CH2_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS CNT2: THRD Bit Mask */
#define CAPC_CH2_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS CNT2: THRD Bit Offset */
#define CAPC_CH2_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH2_ABS_CNT3 Register definition ===== */
#define CAPC_CH2_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS CNT3: THRD Bit Mask */
#define CAPC_CH2_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS CNT3: THRD Bit Offset */
#define CAPC_CH2_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH2_REL_CNT0 Register definition ===== */
#define CAPC_CH2_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 REL CNT0: THRD Bit Mask */
#define CAPC_CH2_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH2 REL CNT0: THRD Bit Offset */
#define CAPC_CH2_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH2_REL_CNT1 Register definition ===== */
#define CAPC_CH2_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 REL CNT1: THRD Bit Mask */
#define CAPC_CH2_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH2 REL CNT1: THRD Bit Offset */
#define CAPC_CH2_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH2_REL_CNT2 Register definition ===== */
#define CAPC_CH2_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 REL CNT2: THRD Bit Mask */
#define CAPC_CH2_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH2 REL CNT2: THRD Bit Offset */
#define CAPC_CH2_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH2_REL_CNT3 Register definition ===== */
#define CAPC_CH2_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 REL CNT3: THRD Bit Mask */
#define CAPC_CH2_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH2 REL CNT3: THRD Bit Offset */
#define CAPC_CH2_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH2_ABS_DCNT0 Register definition ===== */
#define CAPC_CH2_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH2_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH2_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH2_ABS_DCNT1 Register definition ===== */
#define CAPC_CH2_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH2_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH2_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH2_ABS_DCNT2 Register definition ===== */
#define CAPC_CH2_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH2_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH2_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH2_ABS_DCNT3 Register definition ===== */
#define CAPC_CH2_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH2 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH2_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH2 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH2_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH2_ISR Register definition ===== */
#define CAPC_CH2_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH2_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH2_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH2_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH2_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH2_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH2_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH2_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH2_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH2_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH2_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH2_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH2_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH2_ICR Register definition ===== */
#define CAPC_CH2_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH2_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH2 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH2_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH2_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH2_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH2 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH2_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH2 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH2_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH2_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH2 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH2_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH2 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH2_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH2_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH2 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH2_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH2 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH2_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH2_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH2 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH2_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH2 ICR: RELTFCR0 Bit Value */
#define CAPC_CH2_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH2_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH2 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH2_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH2 ICR: RELTFCR1 Bit Value */
#define CAPC_CH2_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH2_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH2 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH2_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH2 ICR: RELTFCR2 Bit Value */
#define CAPC_CH2_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH2_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH2 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH2_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH2 ICR: RELTFCR3 Bit Value */
#define CAPC_CH2_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH2_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH2 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH2_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH2 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH2_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH2_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH2 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH2_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH2 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH2_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH2_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH2 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH2_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH2 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH2_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH2_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH2 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH2_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH2 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH2_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH2_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH2 ICR: OVRFCR Bit Offset */
#define CAPC_CH2_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH2 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH2_IE Register definition ===== */
#define CAPC_CH2_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH2 IE: ABSTIE0 Bit Offset */
#define CAPC_CH2_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 IE: ABSTIE0 Bit Value */
#define CAPC_CH2_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH2 IE: ABSTIE1 Bit Offset */
#define CAPC_CH2_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH2 IE: ABSTIE1 Bit Value */
#define CAPC_CH2_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH2 IE: ABSTIE2 Bit Offset */
#define CAPC_CH2_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH2 IE: ABSTIE2 Bit Value */
#define CAPC_CH2_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH2 IE: ABSTIE3 Bit Offset */
#define CAPC_CH2_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH2 IE: ABSTIE3 Bit Value */
#define CAPC_CH2_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH2 IE: RELTIE0 Bit Offset */
#define CAPC_CH2_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH2 IE: RELTIE0 Bit Value */
#define CAPC_CH2_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH2 IE: RELTIE1 Bit Offset */
#define CAPC_CH2_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH2 IE: RELTIE1 Bit Value */
#define CAPC_CH2_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH2 IE: RELTIE2 Bit Offset */
#define CAPC_CH2_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH2 IE: RELTIE2 Bit Value */
#define CAPC_CH2_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH2 IE: RELTIE3 Bit Offset */
#define CAPC_CH2_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH2 IE: RELTIE3 Bit Value */
#define CAPC_CH2_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH2 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH2_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH2 IE: ABSDTIE0 Bit Value */
#define CAPC_CH2_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH2 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH2_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH2 IE: ABSDTIE1 Bit Value */
#define CAPC_CH2_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH2 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH2_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH2 IE: ABSDTIE2 Bit Value */
#define CAPC_CH2_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH2 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH2_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH2 IE: ABSDTIE3 Bit Value */
#define CAPC_CH2_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH2_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH2 IE: OVRIE Bit Offset */
#define CAPC_CH2_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH2 IE: OVRIE Bit Value */

 /* ===== CAPC CH2_SMP_CFG Register definition ===== */
#define CAPC_CH2_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH2 SMP CFG: SW Bit Mask */
#define CAPC_CH2_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH2 SMP CFG: SW Bit Offset */
#define CAPC_CH2_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 SMP CFG: SW Bit Value */
#define CAPC_CH2_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH2 SMP CFG: MWN Bit Mask */
#define CAPC_CH2_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH2 SMP CFG: MWN Bit Offset */
#define CAPC_CH2_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH2 SMP CFG: MWN Bit Value */
#define CAPC_CH2_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH2_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH2 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH2_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH2 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH2_FLT_CFG Register definition ===== */
#define CAPC_CH2_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH2 FLT CFG: GAIN Bit Mask */
#define CAPC_CH2_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH2 FLT CFG: GAIN Bit Offset */
#define CAPC_CH2_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH2 FLT CFG: GAIN Bit Value */
#define CAPC_CH2_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH2 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH2_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH2 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH2_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH2 FLT CFG: SHIFT Bit Value */
#define CAPC_CH2_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH2_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH2 FLT CFG: BYP Bit Offset */
#define CAPC_CH2_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH2 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH3_ABS_CNT0 Register definition ===== */
#define CAPC_CH3_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS CNT0: THRD Bit Mask */
#define CAPC_CH3_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS CNT0: THRD Bit Offset */
#define CAPC_CH3_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH3_ABS_CNT1 Register definition ===== */
#define CAPC_CH3_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS CNT1: THRD Bit Mask */
#define CAPC_CH3_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS CNT1: THRD Bit Offset */
#define CAPC_CH3_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH3_ABS_CNT2 Register definition ===== */
#define CAPC_CH3_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS CNT2: THRD Bit Mask */
#define CAPC_CH3_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS CNT2: THRD Bit Offset */
#define CAPC_CH3_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH3_ABS_CNT3 Register definition ===== */
#define CAPC_CH3_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS CNT3: THRD Bit Mask */
#define CAPC_CH3_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS CNT3: THRD Bit Offset */
#define CAPC_CH3_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH3_REL_CNT0 Register definition ===== */
#define CAPC_CH3_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 REL CNT0: THRD Bit Mask */
#define CAPC_CH3_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH3 REL CNT0: THRD Bit Offset */
#define CAPC_CH3_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH3_REL_CNT1 Register definition ===== */
#define CAPC_CH3_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 REL CNT1: THRD Bit Mask */
#define CAPC_CH3_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH3 REL CNT1: THRD Bit Offset */
#define CAPC_CH3_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH3_REL_CNT2 Register definition ===== */
#define CAPC_CH3_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 REL CNT2: THRD Bit Mask */
#define CAPC_CH3_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH3 REL CNT2: THRD Bit Offset */
#define CAPC_CH3_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH3_REL_CNT3 Register definition ===== */
#define CAPC_CH3_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 REL CNT3: THRD Bit Mask */
#define CAPC_CH3_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH3 REL CNT3: THRD Bit Offset */
#define CAPC_CH3_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH3_ABS_DCNT0 Register definition ===== */
#define CAPC_CH3_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH3_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH3_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH3_ABS_DCNT1 Register definition ===== */
#define CAPC_CH3_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH3_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH3_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH3_ABS_DCNT2 Register definition ===== */
#define CAPC_CH3_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH3_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH3_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH3_ABS_DCNT3 Register definition ===== */
#define CAPC_CH3_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH3 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH3_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH3 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH3_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH3_ISR Register definition ===== */
#define CAPC_CH3_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH3_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH3_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH3_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH3_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH3_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH3_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH3_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH3_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH3_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH3_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH3_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH3_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH3_ICR Register definition ===== */
#define CAPC_CH3_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH3_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH3 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH3_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH3_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH3_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH3 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH3_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH3 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH3_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH3_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH3 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH3_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH3 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH3_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH3_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH3 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH3_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH3 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH3_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH3_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH3 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH3_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH3 ICR: RELTFCR0 Bit Value */
#define CAPC_CH3_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH3_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH3 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH3_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH3 ICR: RELTFCR1 Bit Value */
#define CAPC_CH3_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH3_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH3 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH3_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH3 ICR: RELTFCR2 Bit Value */
#define CAPC_CH3_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH3_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH3 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH3_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH3 ICR: RELTFCR3 Bit Value */
#define CAPC_CH3_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH3_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH3 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH3_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH3 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH3_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH3_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH3 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH3_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH3 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH3_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH3_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH3 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH3_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH3 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH3_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH3_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH3 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH3_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH3 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH3_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH3_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH3 ICR: OVRFCR Bit Offset */
#define CAPC_CH3_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH3 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH3_IE Register definition ===== */
#define CAPC_CH3_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH3 IE: ABSTIE0 Bit Offset */
#define CAPC_CH3_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 IE: ABSTIE0 Bit Value */
#define CAPC_CH3_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH3 IE: ABSTIE1 Bit Offset */
#define CAPC_CH3_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH3 IE: ABSTIE1 Bit Value */
#define CAPC_CH3_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH3 IE: ABSTIE2 Bit Offset */
#define CAPC_CH3_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH3 IE: ABSTIE2 Bit Value */
#define CAPC_CH3_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH3 IE: ABSTIE3 Bit Offset */
#define CAPC_CH3_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH3 IE: ABSTIE3 Bit Value */
#define CAPC_CH3_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH3 IE: RELTIE0 Bit Offset */
#define CAPC_CH3_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH3 IE: RELTIE0 Bit Value */
#define CAPC_CH3_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH3 IE: RELTIE1 Bit Offset */
#define CAPC_CH3_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH3 IE: RELTIE1 Bit Value */
#define CAPC_CH3_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH3 IE: RELTIE2 Bit Offset */
#define CAPC_CH3_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH3 IE: RELTIE2 Bit Value */
#define CAPC_CH3_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH3 IE: RELTIE3 Bit Offset */
#define CAPC_CH3_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH3 IE: RELTIE3 Bit Value */
#define CAPC_CH3_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH3 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH3_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH3 IE: ABSDTIE0 Bit Value */
#define CAPC_CH3_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH3 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH3_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH3 IE: ABSDTIE1 Bit Value */
#define CAPC_CH3_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH3 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH3_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH3 IE: ABSDTIE2 Bit Value */
#define CAPC_CH3_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH3 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH3_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH3 IE: ABSDTIE3 Bit Value */
#define CAPC_CH3_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH3_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH3 IE: OVRIE Bit Offset */
#define CAPC_CH3_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH3 IE: OVRIE Bit Value */

 /* ===== CAPC CH3_SMP_CFG Register definition ===== */
#define CAPC_CH3_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH3 SMP CFG: SW Bit Mask */
#define CAPC_CH3_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH3 SMP CFG: SW Bit Offset */
#define CAPC_CH3_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 SMP CFG: SW Bit Value */
#define CAPC_CH3_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH3 SMP CFG: MWN Bit Mask */
#define CAPC_CH3_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH3 SMP CFG: MWN Bit Offset */
#define CAPC_CH3_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH3 SMP CFG: MWN Bit Value */
#define CAPC_CH3_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH3_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH3 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH3_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH3 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH3_FLT_CFG Register definition ===== */
#define CAPC_CH3_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH3 FLT CFG: GAIN Bit Mask */
#define CAPC_CH3_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH3 FLT CFG: GAIN Bit Offset */
#define CAPC_CH3_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH3 FLT CFG: GAIN Bit Value */
#define CAPC_CH3_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH3 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH3_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH3 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH3_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH3 FLT CFG: SHIFT Bit Value */
#define CAPC_CH3_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH3_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH3 FLT CFG: BYP Bit Offset */
#define CAPC_CH3_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH3 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH4_ABS_CNT0 Register definition ===== */
#define CAPC_CH4_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS CNT0: THRD Bit Mask */
#define CAPC_CH4_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS CNT0: THRD Bit Offset */
#define CAPC_CH4_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH4_ABS_CNT1 Register definition ===== */
#define CAPC_CH4_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS CNT1: THRD Bit Mask */
#define CAPC_CH4_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS CNT1: THRD Bit Offset */
#define CAPC_CH4_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH4_ABS_CNT2 Register definition ===== */
#define CAPC_CH4_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS CNT2: THRD Bit Mask */
#define CAPC_CH4_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS CNT2: THRD Bit Offset */
#define CAPC_CH4_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH4_ABS_CNT3 Register definition ===== */
#define CAPC_CH4_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS CNT3: THRD Bit Mask */
#define CAPC_CH4_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS CNT3: THRD Bit Offset */
#define CAPC_CH4_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH4_REL_CNT0 Register definition ===== */
#define CAPC_CH4_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 REL CNT0: THRD Bit Mask */
#define CAPC_CH4_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH4 REL CNT0: THRD Bit Offset */
#define CAPC_CH4_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH4_REL_CNT1 Register definition ===== */
#define CAPC_CH4_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 REL CNT1: THRD Bit Mask */
#define CAPC_CH4_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH4 REL CNT1: THRD Bit Offset */
#define CAPC_CH4_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH4_REL_CNT2 Register definition ===== */
#define CAPC_CH4_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 REL CNT2: THRD Bit Mask */
#define CAPC_CH4_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH4 REL CNT2: THRD Bit Offset */
#define CAPC_CH4_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH4_REL_CNT3 Register definition ===== */
#define CAPC_CH4_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 REL CNT3: THRD Bit Mask */
#define CAPC_CH4_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH4 REL CNT3: THRD Bit Offset */
#define CAPC_CH4_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH4_ABS_DCNT0 Register definition ===== */
#define CAPC_CH4_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH4_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH4_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH4_ABS_DCNT1 Register definition ===== */
#define CAPC_CH4_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH4_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH4_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH4_ABS_DCNT2 Register definition ===== */
#define CAPC_CH4_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH4_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH4_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH4_ABS_DCNT3 Register definition ===== */
#define CAPC_CH4_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH4 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH4_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH4 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH4_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH4_ISR Register definition ===== */
#define CAPC_CH4_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH4_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH4_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH4_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH4_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH4_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH4_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH4_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH4_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH4_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH4_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH4_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH4_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH4_ICR Register definition ===== */
#define CAPC_CH4_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH4_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH4 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH4_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH4_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH4_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH4 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH4_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH4 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH4_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH4_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH4 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH4_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH4 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH4_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH4_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH4 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH4_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH4 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH4_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH4_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH4 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH4_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH4 ICR: RELTFCR0 Bit Value */
#define CAPC_CH4_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH4_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH4 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH4_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH4 ICR: RELTFCR1 Bit Value */
#define CAPC_CH4_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH4_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH4 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH4_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH4 ICR: RELTFCR2 Bit Value */
#define CAPC_CH4_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH4_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH4 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH4_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH4 ICR: RELTFCR3 Bit Value */
#define CAPC_CH4_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH4_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH4 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH4_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH4 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH4_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH4_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH4 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH4_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH4 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH4_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH4_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH4 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH4_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH4 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH4_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH4_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH4 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH4_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH4 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH4_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH4_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH4 ICR: OVRFCR Bit Offset */
#define CAPC_CH4_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH4 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH4_IE Register definition ===== */
#define CAPC_CH4_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH4 IE: ABSTIE0 Bit Offset */
#define CAPC_CH4_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 IE: ABSTIE0 Bit Value */
#define CAPC_CH4_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH4 IE: ABSTIE1 Bit Offset */
#define CAPC_CH4_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH4 IE: ABSTIE1 Bit Value */
#define CAPC_CH4_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH4 IE: ABSTIE2 Bit Offset */
#define CAPC_CH4_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH4 IE: ABSTIE2 Bit Value */
#define CAPC_CH4_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH4 IE: ABSTIE3 Bit Offset */
#define CAPC_CH4_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH4 IE: ABSTIE3 Bit Value */
#define CAPC_CH4_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH4 IE: RELTIE0 Bit Offset */
#define CAPC_CH4_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH4 IE: RELTIE0 Bit Value */
#define CAPC_CH4_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH4 IE: RELTIE1 Bit Offset */
#define CAPC_CH4_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH4 IE: RELTIE1 Bit Value */
#define CAPC_CH4_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH4 IE: RELTIE2 Bit Offset */
#define CAPC_CH4_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH4 IE: RELTIE2 Bit Value */
#define CAPC_CH4_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH4 IE: RELTIE3 Bit Offset */
#define CAPC_CH4_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH4 IE: RELTIE3 Bit Value */
#define CAPC_CH4_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH4 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH4_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH4 IE: ABSDTIE0 Bit Value */
#define CAPC_CH4_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH4 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH4_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH4 IE: ABSDTIE1 Bit Value */
#define CAPC_CH4_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH4 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH4_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH4 IE: ABSDTIE2 Bit Value */
#define CAPC_CH4_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH4 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH4_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH4 IE: ABSDTIE3 Bit Value */
#define CAPC_CH4_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH4_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH4 IE: OVRIE Bit Offset */
#define CAPC_CH4_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH4 IE: OVRIE Bit Value */

 /* ===== CAPC CH4_SMP_CFG Register definition ===== */
#define CAPC_CH4_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH4 SMP CFG: SW Bit Mask */
#define CAPC_CH4_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH4 SMP CFG: SW Bit Offset */
#define CAPC_CH4_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 SMP CFG: SW Bit Value */
#define CAPC_CH4_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH4 SMP CFG: MWN Bit Mask */
#define CAPC_CH4_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH4 SMP CFG: MWN Bit Offset */
#define CAPC_CH4_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH4 SMP CFG: MWN Bit Value */
#define CAPC_CH4_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH4_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH4 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH4_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH4 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH4_FLT_CFG Register definition ===== */
#define CAPC_CH4_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH4 FLT CFG: GAIN Bit Mask */
#define CAPC_CH4_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH4 FLT CFG: GAIN Bit Offset */
#define CAPC_CH4_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH4 FLT CFG: GAIN Bit Value */
#define CAPC_CH4_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH4 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH4_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH4 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH4_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH4 FLT CFG: SHIFT Bit Value */
#define CAPC_CH4_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH4_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH4 FLT CFG: BYP Bit Offset */
#define CAPC_CH4_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH4 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH5_ABS_CNT0 Register definition ===== */
#define CAPC_CH5_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS CNT0: THRD Bit Mask */
#define CAPC_CH5_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS CNT0: THRD Bit Offset */
#define CAPC_CH5_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH5_ABS_CNT1 Register definition ===== */
#define CAPC_CH5_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS CNT1: THRD Bit Mask */
#define CAPC_CH5_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS CNT1: THRD Bit Offset */
#define CAPC_CH5_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH5_ABS_CNT2 Register definition ===== */
#define CAPC_CH5_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS CNT2: THRD Bit Mask */
#define CAPC_CH5_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS CNT2: THRD Bit Offset */
#define CAPC_CH5_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH5_ABS_CNT3 Register definition ===== */
#define CAPC_CH5_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS CNT3: THRD Bit Mask */
#define CAPC_CH5_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS CNT3: THRD Bit Offset */
#define CAPC_CH5_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH5_REL_CNT0 Register definition ===== */
#define CAPC_CH5_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 REL CNT0: THRD Bit Mask */
#define CAPC_CH5_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH5 REL CNT0: THRD Bit Offset */
#define CAPC_CH5_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH5_REL_CNT1 Register definition ===== */
#define CAPC_CH5_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 REL CNT1: THRD Bit Mask */
#define CAPC_CH5_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH5 REL CNT1: THRD Bit Offset */
#define CAPC_CH5_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH5_REL_CNT2 Register definition ===== */
#define CAPC_CH5_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 REL CNT2: THRD Bit Mask */
#define CAPC_CH5_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH5 REL CNT2: THRD Bit Offset */
#define CAPC_CH5_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH5_REL_CNT3 Register definition ===== */
#define CAPC_CH5_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 REL CNT3: THRD Bit Mask */
#define CAPC_CH5_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH5 REL CNT3: THRD Bit Offset */
#define CAPC_CH5_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH5_ABS_DCNT0 Register definition ===== */
#define CAPC_CH5_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH5_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH5_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH5_ABS_DCNT1 Register definition ===== */
#define CAPC_CH5_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH5_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH5_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH5_ABS_DCNT2 Register definition ===== */
#define CAPC_CH5_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH5_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH5_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH5_ABS_DCNT3 Register definition ===== */
#define CAPC_CH5_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH5 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH5_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH5 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH5_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH5_ISR Register definition ===== */
#define CAPC_CH5_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH5_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH5_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH5_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH5_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH5_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH5_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH5_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH5_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH5_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH5_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH5_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH5_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH5_ICR Register definition ===== */
#define CAPC_CH5_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH5_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH5 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH5_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH5_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH5_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH5 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH5_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH5 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH5_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH5_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH5 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH5_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH5 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH5_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH5_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH5 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH5_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH5 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH5_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH5_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH5 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH5_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH5 ICR: RELTFCR0 Bit Value */
#define CAPC_CH5_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH5_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH5 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH5_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH5 ICR: RELTFCR1 Bit Value */
#define CAPC_CH5_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH5_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH5 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH5_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH5 ICR: RELTFCR2 Bit Value */
#define CAPC_CH5_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH5_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH5 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH5_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH5 ICR: RELTFCR3 Bit Value */
#define CAPC_CH5_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH5_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH5 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH5_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH5 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH5_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH5_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH5 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH5_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH5 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH5_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH5_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH5 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH5_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH5 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH5_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH5_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH5 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH5_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH5 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH5_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH5_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH5 ICR: OVRFCR Bit Offset */
#define CAPC_CH5_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH5 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH5_IE Register definition ===== */
#define CAPC_CH5_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH5 IE: ABSTIE0 Bit Offset */
#define CAPC_CH5_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 IE: ABSTIE0 Bit Value */
#define CAPC_CH5_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH5 IE: ABSTIE1 Bit Offset */
#define CAPC_CH5_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH5 IE: ABSTIE1 Bit Value */
#define CAPC_CH5_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH5 IE: ABSTIE2 Bit Offset */
#define CAPC_CH5_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH5 IE: ABSTIE2 Bit Value */
#define CAPC_CH5_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH5 IE: ABSTIE3 Bit Offset */
#define CAPC_CH5_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH5 IE: ABSTIE3 Bit Value */
#define CAPC_CH5_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH5 IE: RELTIE0 Bit Offset */
#define CAPC_CH5_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH5 IE: RELTIE0 Bit Value */
#define CAPC_CH5_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH5 IE: RELTIE1 Bit Offset */
#define CAPC_CH5_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH5 IE: RELTIE1 Bit Value */
#define CAPC_CH5_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH5 IE: RELTIE2 Bit Offset */
#define CAPC_CH5_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH5 IE: RELTIE2 Bit Value */
#define CAPC_CH5_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH5 IE: RELTIE3 Bit Offset */
#define CAPC_CH5_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH5 IE: RELTIE3 Bit Value */
#define CAPC_CH5_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH5 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH5_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH5 IE: ABSDTIE0 Bit Value */
#define CAPC_CH5_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH5 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH5_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH5 IE: ABSDTIE1 Bit Value */
#define CAPC_CH5_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH5 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH5_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH5 IE: ABSDTIE2 Bit Value */
#define CAPC_CH5_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH5 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH5_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH5 IE: ABSDTIE3 Bit Value */
#define CAPC_CH5_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH5_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH5 IE: OVRIE Bit Offset */
#define CAPC_CH5_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH5 IE: OVRIE Bit Value */

 /* ===== CAPC CH5_SMP_CFG Register definition ===== */
#define CAPC_CH5_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH5 SMP CFG: SW Bit Mask */
#define CAPC_CH5_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH5 SMP CFG: SW Bit Offset */
#define CAPC_CH5_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 SMP CFG: SW Bit Value */
#define CAPC_CH5_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH5 SMP CFG: MWN Bit Mask */
#define CAPC_CH5_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH5 SMP CFG: MWN Bit Offset */
#define CAPC_CH5_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH5 SMP CFG: MWN Bit Value */
#define CAPC_CH5_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH5_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH5 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH5_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH5 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH5_FLT_CFG Register definition ===== */
#define CAPC_CH5_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH5 FLT CFG: GAIN Bit Mask */
#define CAPC_CH5_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH5 FLT CFG: GAIN Bit Offset */
#define CAPC_CH5_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH5 FLT CFG: GAIN Bit Value */
#define CAPC_CH5_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH5 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH5_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH5 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH5_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH5 FLT CFG: SHIFT Bit Value */
#define CAPC_CH5_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH5_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH5 FLT CFG: BYP Bit Offset */
#define CAPC_CH5_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH5 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH6_ABS_CNT0 Register definition ===== */
#define CAPC_CH6_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS CNT0: THRD Bit Mask */
#define CAPC_CH6_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS CNT0: THRD Bit Offset */
#define CAPC_CH6_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH6_ABS_CNT1 Register definition ===== */
#define CAPC_CH6_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS CNT1: THRD Bit Mask */
#define CAPC_CH6_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS CNT1: THRD Bit Offset */
#define CAPC_CH6_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH6_ABS_CNT2 Register definition ===== */
#define CAPC_CH6_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS CNT2: THRD Bit Mask */
#define CAPC_CH6_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS CNT2: THRD Bit Offset */
#define CAPC_CH6_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH6_ABS_CNT3 Register definition ===== */
#define CAPC_CH6_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS CNT3: THRD Bit Mask */
#define CAPC_CH6_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS CNT3: THRD Bit Offset */
#define CAPC_CH6_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH6_REL_CNT0 Register definition ===== */
#define CAPC_CH6_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 REL CNT0: THRD Bit Mask */
#define CAPC_CH6_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH6 REL CNT0: THRD Bit Offset */
#define CAPC_CH6_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH6_REL_CNT1 Register definition ===== */
#define CAPC_CH6_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 REL CNT1: THRD Bit Mask */
#define CAPC_CH6_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH6 REL CNT1: THRD Bit Offset */
#define CAPC_CH6_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH6_REL_CNT2 Register definition ===== */
#define CAPC_CH6_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 REL CNT2: THRD Bit Mask */
#define CAPC_CH6_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH6 REL CNT2: THRD Bit Offset */
#define CAPC_CH6_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH6_REL_CNT3 Register definition ===== */
#define CAPC_CH6_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 REL CNT3: THRD Bit Mask */
#define CAPC_CH6_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH6 REL CNT3: THRD Bit Offset */
#define CAPC_CH6_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH6_ABS_DCNT0 Register definition ===== */
#define CAPC_CH6_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH6_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH6_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH6_ABS_DCNT1 Register definition ===== */
#define CAPC_CH6_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH6_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH6_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH6_ABS_DCNT2 Register definition ===== */
#define CAPC_CH6_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH6_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH6_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH6_ABS_DCNT3 Register definition ===== */
#define CAPC_CH6_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH6 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH6_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH6 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH6_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH6_ISR Register definition ===== */
#define CAPC_CH6_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH6_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH6_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH6_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH6_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH6_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH6_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH6_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH6_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH6_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH6_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH6_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH6_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH6_ICR Register definition ===== */
#define CAPC_CH6_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH6_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH6 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH6_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH6_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH6_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH6 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH6_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH6 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH6_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH6_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH6 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH6_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH6 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH6_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH6_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH6 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH6_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH6 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH6_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH6_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH6 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH6_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH6 ICR: RELTFCR0 Bit Value */
#define CAPC_CH6_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH6_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH6 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH6_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH6 ICR: RELTFCR1 Bit Value */
#define CAPC_CH6_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH6_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH6 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH6_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH6 ICR: RELTFCR2 Bit Value */
#define CAPC_CH6_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH6_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH6 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH6_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH6 ICR: RELTFCR3 Bit Value */
#define CAPC_CH6_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH6_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH6 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH6_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH6 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH6_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH6_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH6 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH6_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH6 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH6_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH6_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH6 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH6_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH6 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH6_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH6_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH6 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH6_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH6 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH6_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH6_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH6 ICR: OVRFCR Bit Offset */
#define CAPC_CH6_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH6 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH6_IE Register definition ===== */
#define CAPC_CH6_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH6 IE: ABSTIE0 Bit Offset */
#define CAPC_CH6_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 IE: ABSTIE0 Bit Value */
#define CAPC_CH6_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH6 IE: ABSTIE1 Bit Offset */
#define CAPC_CH6_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH6 IE: ABSTIE1 Bit Value */
#define CAPC_CH6_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH6 IE: ABSTIE2 Bit Offset */
#define CAPC_CH6_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH6 IE: ABSTIE2 Bit Value */
#define CAPC_CH6_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH6 IE: ABSTIE3 Bit Offset */
#define CAPC_CH6_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH6 IE: ABSTIE3 Bit Value */
#define CAPC_CH6_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH6 IE: RELTIE0 Bit Offset */
#define CAPC_CH6_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH6 IE: RELTIE0 Bit Value */
#define CAPC_CH6_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH6 IE: RELTIE1 Bit Offset */
#define CAPC_CH6_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH6 IE: RELTIE1 Bit Value */
#define CAPC_CH6_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH6 IE: RELTIE2 Bit Offset */
#define CAPC_CH6_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH6 IE: RELTIE2 Bit Value */
#define CAPC_CH6_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH6 IE: RELTIE3 Bit Offset */
#define CAPC_CH6_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH6 IE: RELTIE3 Bit Value */
#define CAPC_CH6_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH6 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH6_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH6 IE: ABSDTIE0 Bit Value */
#define CAPC_CH6_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH6 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH6_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH6 IE: ABSDTIE1 Bit Value */
#define CAPC_CH6_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH6 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH6_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH6 IE: ABSDTIE2 Bit Value */
#define CAPC_CH6_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH6 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH6_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH6 IE: ABSDTIE3 Bit Value */
#define CAPC_CH6_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH6_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH6 IE: OVRIE Bit Offset */
#define CAPC_CH6_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH6 IE: OVRIE Bit Value */

 /* ===== CAPC CH6_SMP_CFG Register definition ===== */
#define CAPC_CH6_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH6 SMP CFG: SW Bit Mask */
#define CAPC_CH6_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH6 SMP CFG: SW Bit Offset */
#define CAPC_CH6_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 SMP CFG: SW Bit Value */
#define CAPC_CH6_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH6 SMP CFG: MWN Bit Mask */
#define CAPC_CH6_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH6 SMP CFG: MWN Bit Offset */
#define CAPC_CH6_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH6 SMP CFG: MWN Bit Value */
#define CAPC_CH6_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH6_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH6 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH6_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH6 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH6_FLT_CFG Register definition ===== */
#define CAPC_CH6_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH6 FLT CFG: GAIN Bit Mask */
#define CAPC_CH6_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH6 FLT CFG: GAIN Bit Offset */
#define CAPC_CH6_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH6 FLT CFG: GAIN Bit Value */
#define CAPC_CH6_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH6 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH6_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH6 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH6_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH6 FLT CFG: SHIFT Bit Value */
#define CAPC_CH6_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH6_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH6 FLT CFG: BYP Bit Offset */
#define CAPC_CH6_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH6 FLT CFG: BYP Bit Value */

 /* ===== CAPC CH7_ABS_CNT0 Register definition ===== */
#define CAPC_CH7_ABS_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS CNT0: THRD Bit Mask */
#define CAPC_CH7_ABS_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS CNT0: THRD Bit Offset */
#define CAPC_CH7_ABS_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS CNT0: THRD Bit Value */

 /* ===== CAPC CH7_ABS_CNT1 Register definition ===== */
#define CAPC_CH7_ABS_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS CNT1: THRD Bit Mask */
#define CAPC_CH7_ABS_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS CNT1: THRD Bit Offset */
#define CAPC_CH7_ABS_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS CNT1: THRD Bit Value */

 /* ===== CAPC CH7_ABS_CNT2 Register definition ===== */
#define CAPC_CH7_ABS_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS CNT2: THRD Bit Mask */
#define CAPC_CH7_ABS_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS CNT2: THRD Bit Offset */
#define CAPC_CH7_ABS_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS CNT2: THRD Bit Value */

 /* ===== CAPC CH7_ABS_CNT3 Register definition ===== */
#define CAPC_CH7_ABS_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS CNT3: THRD Bit Mask */
#define CAPC_CH7_ABS_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS CNT3: THRD Bit Offset */
#define CAPC_CH7_ABS_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS CNT3: THRD Bit Value */

 /* ===== CAPC CH7_REL_CNT0 Register definition ===== */
#define CAPC_CH7_REL_CNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 REL CNT0: THRD Bit Mask */
#define CAPC_CH7_REL_CNT0_THRD_OFS                     0U                                          /*!< CAPC CH7 REL CNT0: THRD Bit Offset */
#define CAPC_CH7_REL_CNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 REL CNT0: THRD Bit Value */

 /* ===== CAPC CH7_REL_CNT1 Register definition ===== */
#define CAPC_CH7_REL_CNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 REL CNT1: THRD Bit Mask */
#define CAPC_CH7_REL_CNT1_THRD_OFS                     0U                                          /*!< CAPC CH7 REL CNT1: THRD Bit Offset */
#define CAPC_CH7_REL_CNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 REL CNT1: THRD Bit Value */

 /* ===== CAPC CH7_REL_CNT2 Register definition ===== */
#define CAPC_CH7_REL_CNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 REL CNT2: THRD Bit Mask */
#define CAPC_CH7_REL_CNT2_THRD_OFS                     0U                                          /*!< CAPC CH7 REL CNT2: THRD Bit Offset */
#define CAPC_CH7_REL_CNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 REL CNT2: THRD Bit Value */

 /* ===== CAPC CH7_REL_CNT3 Register definition ===== */
#define CAPC_CH7_REL_CNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 REL CNT3: THRD Bit Mask */
#define CAPC_CH7_REL_CNT3_THRD_OFS                     0U                                          /*!< CAPC CH7 REL CNT3: THRD Bit Offset */
#define CAPC_CH7_REL_CNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 REL CNT3: THRD Bit Value */

 /* ===== CAPC CH7_ABS_DCNT0 Register definition ===== */
#define CAPC_CH7_ABS_DCNT0_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS DCNT0: THRD Bit Mask */
#define CAPC_CH7_ABS_DCNT0_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS DCNT0: THRD Bit Offset */
#define CAPC_CH7_ABS_DCNT0_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS DCNT0: THRD Bit Value */

 /* ===== CAPC CH7_ABS_DCNT1 Register definition ===== */
#define CAPC_CH7_ABS_DCNT1_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS DCNT1: THRD Bit Mask */
#define CAPC_CH7_ABS_DCNT1_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS DCNT1: THRD Bit Offset */
#define CAPC_CH7_ABS_DCNT1_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS DCNT1: THRD Bit Value */

 /* ===== CAPC CH7_ABS_DCNT2 Register definition ===== */
#define CAPC_CH7_ABS_DCNT2_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS DCNT2: THRD Bit Mask */
#define CAPC_CH7_ABS_DCNT2_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS DCNT2: THRD Bit Offset */
#define CAPC_CH7_ABS_DCNT2_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS DCNT2: THRD Bit Value */

 /* ===== CAPC CH7_ABS_DCNT3 Register definition ===== */
#define CAPC_CH7_ABS_DCNT3_THRD_MASK                    BITS(0,15)                                   /*!< CAPC CH7 ABS DCNT3: THRD Bit Mask */
#define CAPC_CH7_ABS_DCNT3_THRD_OFS                     0U                                          /*!< CAPC CH7 ABS DCNT3: THRD Bit Offset */
#define CAPC_CH7_ABS_DCNT3_THRD(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ABS DCNT3: THRD Bit Value */

 /* ===== CAPC CH7_ISR Register definition ===== */
#define CAPC_CH7_ISR_ABSTF0                       BIT(0)                                      /*!< Counter crossing absolute threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH7_ISR_ABSTF1                       BIT(1)                                      /*!< Counter crossing absolute threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH7_ISR_ABSTF2                       BIT(2)                                      /*!< Counter crossing absolute threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH7_ISR_ABSTF3                       BIT(3)                                      /*!< Counter crossing absolute threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH7_ISR_RELTF0                       BIT(4)                                      /*!< Counter crossing relative threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH7_ISR_RELTF1                       BIT(5)                                      /*!< Counter crossing relative threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH7_ISR_RELTF2                       BIT(6)                                      /*!< Counter crossing relative threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH7_ISR_RELTF3                       BIT(7)                                      /*!< Counter crossing relative threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH7_ISR_ABSDTF0                      BIT(8)                                      /*!< Counter crossing absolute change rate threshold 0 flag 0: No crossing absolute counter threshold 0 event occurred 1: Crossing absolute counter threshold 0 */
#define CAPC_CH7_ISR_ABSDTF1                      BIT(9)                                      /*!< Counter crossing absolute change rate threshold 1 flag 0: No crossing absolute counter threshold 1 event occurred 1: Crossing absolute counter threshold 1 */
#define CAPC_CH7_ISR_ABSDTF2                      BIT(10)                                      /*!< Counter crossing absolute change rate threshold 2 flag 0: No crossing absolute counter threshold 2 event occurred 1: Crossing absolute counter threshold 2 */
#define CAPC_CH7_ISR_ABSDTF3                      BIT(11)                                      /*!< Counter crossing absolute change rate threshold 3 flag 0: No crossing absolute counter threshold 3 event occurred 1: Crossing absolute counter threshold 3 */
#define CAPC_CH7_ISR_OVRF                         BIT(12)                                      /*!< Counter overrun flag 1: No counter overrun event occurred 1: Counter overrun event occurred */

 /* ===== CAPC CH7_ICR Register definition ===== */
#define CAPC_CH7_ICR_ABSTFCR0                     BIT(0)                                      /*!< Clear crossing absolute threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF0 */
#define CAPC_CH7_ICR_ABSTFCR0_OFS                 0U                                          /*!< CAPC CH7 ICR: ABSTFCR0 Bit Offset */
#define CAPC_CH7_ICR_ABSTFCR0_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 ICR: ABSTFCR0 Bit Value */
#define CAPC_CH7_ICR_ABSTFCR1                     BIT(1)                                      /*!< Clear crossing absolute threshold 1 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF1 */
#define CAPC_CH7_ICR_ABSTFCR1_OFS                 1U                                          /*!< CAPC CH7 ICR: ABSTFCR1 Bit Offset */
#define CAPC_CH7_ICR_ABSTFCR1_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH7 ICR: ABSTFCR1 Bit Value */
#define CAPC_CH7_ICR_ABSTFCR2                     BIT(2)                                      /*!< Clear crossing absolute threshold 2 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF2 */
#define CAPC_CH7_ICR_ABSTFCR2_OFS                 2U                                          /*!< CAPC CH7 ICR: ABSTFCR2 Bit Offset */
#define CAPC_CH7_ICR_ABSTFCR2_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH7 ICR: ABSTFCR2 Bit Value */
#define CAPC_CH7_ICR_ABSTFCR3                     BIT(3)                                      /*!< Clear crossing absolute threshold 3 flag 0: Write 0 no effect 1: Write 1 will clear ABSTF3 */
#define CAPC_CH7_ICR_ABSTFCR3_OFS                 3U                                          /*!< CAPC CH7 ICR: ABSTFCR3 Bit Offset */
#define CAPC_CH7_ICR_ABSTFCR3_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH7 ICR: ABSTFCR3 Bit Value */
#define CAPC_CH7_ICR_RELTFCR0                     BIT(4)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF0 */
#define CAPC_CH7_ICR_RELTFCR0_OFS                 4U                                          /*!< CAPC CH7 ICR: RELTFCR0 Bit Offset */
#define CAPC_CH7_ICR_RELTFCR0_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH7 ICR: RELTFCR0 Bit Value */
#define CAPC_CH7_ICR_RELTFCR1                     BIT(5)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF1 */
#define CAPC_CH7_ICR_RELTFCR1_OFS                 5U                                          /*!< CAPC CH7 ICR: RELTFCR1 Bit Offset */
#define CAPC_CH7_ICR_RELTFCR1_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH7 ICR: RELTFCR1 Bit Value */
#define CAPC_CH7_ICR_RELTFCR2                     BIT(6)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF2 */
#define CAPC_CH7_ICR_RELTFCR2_OFS                 6U                                          /*!< CAPC CH7 ICR: RELTFCR2 Bit Offset */
#define CAPC_CH7_ICR_RELTFCR2_VAL(regval)             (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH7 ICR: RELTFCR2 Bit Value */
#define CAPC_CH7_ICR_RELTFCR3                     BIT(7)                                      /*!< Clear crossing relative threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear RELTF3 */
#define CAPC_CH7_ICR_RELTFCR3_OFS                 7U                                          /*!< CAPC CH7 ICR: RELTFCR3 Bit Offset */
#define CAPC_CH7_ICR_RELTFCR3_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH7 ICR: RELTFCR3 Bit Value */
#define CAPC_CH7_ICR_ABSDTFCR0                    BIT(8)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF0 */
#define CAPC_CH7_ICR_ABSDTFCR0_OFS                8U                                          /*!< CAPC CH7 ICR: ABSDTFCR0 Bit Offset */
#define CAPC_CH7_ICR_ABSDTFCR0_VAL(regval)            (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH7 ICR: ABSDTFCR0 Bit Value */
#define CAPC_CH7_ICR_ABSDTFCR1                    BIT(9)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF1 */
#define CAPC_CH7_ICR_ABSDTFCR1_OFS                9U                                          /*!< CAPC CH7 ICR: ABSDTFCR1 Bit Offset */
#define CAPC_CH7_ICR_ABSDTFCR1_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH7 ICR: ABSDTFCR1 Bit Value */
#define CAPC_CH7_ICR_ABSDTFCR2                    BIT(10)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF2 */
#define CAPC_CH7_ICR_ABSDTFCR2_OFS                10U                                          /*!< CAPC CH7 ICR: ABSDTFCR2 Bit Offset */
#define CAPC_CH7_ICR_ABSDTFCR2_VAL(regval)            (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH7 ICR: ABSDTFCR2 Bit Value */
#define CAPC_CH7_ICR_ABSDTFCR3                    BIT(11)                                      /*!< Clear crossing absolute change rate threshold 0 flag 0: Write 0 no effect 1: Write 1 will clear ABSDTF3 */
#define CAPC_CH7_ICR_ABSDTFCR3_OFS                11U                                          /*!< CAPC CH7 ICR: ABSDTFCR3 Bit Offset */
#define CAPC_CH7_ICR_ABSDTFCR3_VAL(regval)            (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH7 ICR: ABSDTFCR3 Bit Value */
#define CAPC_CH7_ICR_OVRFCR                       BIT(12)                                      /*!< Clear counter overrun flag 0: Write 0 no effect 1: Write 1 will clear OVRF */
#define CAPC_CH7_ICR_OVRFCR_OFS                   12U                                          /*!< CAPC CH7 ICR: OVRFCR Bit Offset */
#define CAPC_CH7_ICR_OVRFCR_VAL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH7 ICR: OVRFCR Bit Value */

 /* ===== CAPC CH7_IE Register definition ===== */
#define CAPC_CH7_IE_ABSTIE0                      BIT(0)                                      /*!< Crossing absolute threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSTIE0_OFS                  0U                                          /*!< CAPC CH7 IE: ABSTIE0 Bit Offset */
#define CAPC_CH7_IE_ABSTIE0_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 IE: ABSTIE0 Bit Value */
#define CAPC_CH7_IE_ABSTIE1                      BIT(1)                                      /*!< Crossing absolute threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSTIE1_OFS                  1U                                          /*!< CAPC CH7 IE: ABSTIE1 Bit Offset */
#define CAPC_CH7_IE_ABSTIE1_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CAPC CH7 IE: ABSTIE1 Bit Value */
#define CAPC_CH7_IE_ABSTIE2                      BIT(2)                                      /*!< Crossing absolute threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSTIE2_OFS                  2U                                          /*!< CAPC CH7 IE: ABSTIE2 Bit Offset */
#define CAPC_CH7_IE_ABSTIE2_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CAPC CH7 IE: ABSTIE2 Bit Value */
#define CAPC_CH7_IE_ABSTIE3                      BIT(3)                                      /*!< Crossing absolute threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSTIE3_OFS                  3U                                          /*!< CAPC CH7 IE: ABSTIE3 Bit Offset */
#define CAPC_CH7_IE_ABSTIE3_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CAPC CH7 IE: ABSTIE3 Bit Value */
#define CAPC_CH7_IE_RELTIE0                      BIT(4)                                      /*!< Crossing relative threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_RELTIE0_OFS                  4U                                          /*!< CAPC CH7 IE: RELTIE0 Bit Offset */
#define CAPC_CH7_IE_RELTIE0_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CAPC CH7 IE: RELTIE0 Bit Value */
#define CAPC_CH7_IE_RELTIE1                      BIT(5)                                      /*!< Crossing relative threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_RELTIE1_OFS                  5U                                          /*!< CAPC CH7 IE: RELTIE1 Bit Offset */
#define CAPC_CH7_IE_RELTIE1_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< CAPC CH7 IE: RELTIE1 Bit Value */
#define CAPC_CH7_IE_RELTIE2                      BIT(6)                                      /*!< Crossing relative threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_RELTIE2_OFS                  6U                                          /*!< CAPC CH7 IE: RELTIE2 Bit Offset */
#define CAPC_CH7_IE_RELTIE2_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< CAPC CH7 IE: RELTIE2 Bit Value */
#define CAPC_CH7_IE_RELTIE3                      BIT(7)                                      /*!< Crossing relative threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_RELTIE3_OFS                  7U                                          /*!< CAPC CH7 IE: RELTIE3 Bit Offset */
#define CAPC_CH7_IE_RELTIE3_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< CAPC CH7 IE: RELTIE3 Bit Value */
#define CAPC_CH7_IE_ABSDTIE0                     BIT(8)                                      /*!< Crossing absolute change rate threshold 0 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSDTIE0_OFS                 8U                                          /*!< CAPC CH7 IE: ABSDTIE0 Bit Offset */
#define CAPC_CH7_IE_ABSDTIE0_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< CAPC CH7 IE: ABSDTIE0 Bit Value */
#define CAPC_CH7_IE_ABSDTIE1                     BIT(9)                                      /*!< Crossing absolute change rate threshold 1 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSDTIE1_OFS                 9U                                          /*!< CAPC CH7 IE: ABSDTIE1 Bit Offset */
#define CAPC_CH7_IE_ABSDTIE1_VAL(regval)             (BIT(9) & ((uint32_t)(regval) << 9))        /*!< CAPC CH7 IE: ABSDTIE1 Bit Value */
#define CAPC_CH7_IE_ABSDTIE2                     BIT(10)                                      /*!< Crossing absolute change rate threshold 2 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSDTIE2_OFS                 10U                                          /*!< CAPC CH7 IE: ABSDTIE2 Bit Offset */
#define CAPC_CH7_IE_ABSDTIE2_VAL(regval)             (BIT(10) & ((uint32_t)(regval) << 10))        /*!< CAPC CH7 IE: ABSDTIE2 Bit Value */
#define CAPC_CH7_IE_ABSDTIE3                     BIT(11)                                      /*!< Crossing absolute change rate threshold 3 interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_ABSDTIE3_OFS                 11U                                          /*!< CAPC CH7 IE: ABSDTIE3 Bit Offset */
#define CAPC_CH7_IE_ABSDTIE3_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< CAPC CH7 IE: ABSDTIE3 Bit Value */
#define CAPC_CH7_IE_OVRIE                        BIT(12)                                      /*!< Counter or cdc fifo overrun interrupt enable 0: Disable 1: Enable */
#define CAPC_CH7_IE_OVRIE_OFS                    12U                                          /*!< CAPC CH7 IE: OVRIE Bit Offset */
#define CAPC_CH7_IE_OVRIE_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< CAPC CH7 IE: OVRIE Bit Value */

 /* ===== CAPC CH7_SMP_CFG Register definition ===== */
#define CAPC_CH7_SMP_CFG_SW_MASK                      BITS(0,15)                                   /*!< CAPC CH7 SMP CFG: SW Bit Mask */
#define CAPC_CH7_SMP_CFG_SW_OFS                       0U                                          /*!< CAPC CH7 SMP CFG: SW Bit Offset */
#define CAPC_CH7_SMP_CFG_SW(regval)                   (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 SMP CFG: SW Bit Value */
#define CAPC_CH7_SMP_CFG_MWN_MASK                     BITS(16,17)                                   /*!< CAPC CH7 SMP CFG: MWN Bit Mask */
#define CAPC_CH7_SMP_CFG_MWN_OFS                      16U                                          /*!< CAPC CH7 SMP CFG: MWN Bit Offset */
#define CAPC_CH7_SMP_CFG_MWN(regval)                  (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< CAPC CH7 SMP CFG: MWN Bit Value */
#define CAPC_CH7_SMP_CFG_REFSEL                       BIT(18)                                      /*!< ref clk sel 0: capc work clock 1: cap io  */
#define CAPC_CH7_SMP_CFG_REFSEL_OFS                   18U                                          /*!< CAPC CH7 SMP CFG: REFSEL Bit Offset */
#define CAPC_CH7_SMP_CFG_REFSEL_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CAPC CH7 SMP CFG: REFSEL Bit Value */

 /* ===== CAPC CH7_FLT_CFG Register definition ===== */
#define CAPC_CH7_FLT_CFG_GAIN_MASK                    BITS(0,15)                                   /*!< CAPC CH7 FLT CFG: GAIN Bit Mask */
#define CAPC_CH7_FLT_CFG_GAIN_OFS                     0U                                          /*!< CAPC CH7 FLT CFG: GAIN Bit Offset */
#define CAPC_CH7_FLT_CFG_GAIN(regval)                 (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< CAPC CH7 FLT CFG: GAIN Bit Value */
#define CAPC_CH7_FLT_CFG_SHIFT_MASK                   BITS(16,23)                                   /*!< CAPC CH7 FLT CFG: SHIFT Bit Mask */
#define CAPC_CH7_FLT_CFG_SHIFT_OFS                    16U                                          /*!< CAPC CH7 FLT CFG: SHIFT Bit Offset */
#define CAPC_CH7_FLT_CFG_SHIFT(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< CAPC CH7 FLT CFG: SHIFT Bit Value */
#define CAPC_CH7_FLT_CFG_BYP                          BIT(24)                                      /*!< kalman filter bypass 0: no bypass 1: bypass */
#define CAPC_CH7_FLT_CFG_BYP_OFS                      24U                                          /*!< CAPC CH7 FLT CFG: BYP Bit Offset */
#define CAPC_CH7_FLT_CFG_BYP_VAL(regval)                  (BIT(24) & ((uint32_t)(regval) << 24))        /*!< CAPC CH7 FLT CFG: BYP Bit Value */

 /* ===== CAPC CFG Register definition ===== */
#define CAPC_CFG_EN                           BIT(0)                                      /*!< N/A */
#define CAPC_CFG_EN_OFS                       0U                                          /*!< CAPC CFG: EN Bit Offset */
#define CAPC_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CAPC CFG: EN Bit Value */
#define CAPC_CFG_ACTIVE                       BIT(1)                                      /*!< N/A */

 /* ===== CAPC VER Register definition ===== */
#define CAPC_VER_IDVAL                        BITS(0,23)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Initialize the absolute and relative counter thresholds of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  init_cfg pointer to a capc_init_t structure that contains the threshold values
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_init(CAPC_TypeDef *capc, capc_init_t *init_cfg, uint32_t channel);

/**
 * @brief  Configure the sampling and filter settings of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  cfg pointer to a capc_cfg_t structure that contains the sampling and filter settings
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_config(CAPC_TypeDef *capc, capc_cfg_t *cfg, uint32_t channel);

/**
 * @brief  Enable or disable the CAPC module
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  enable ENABLE to enable the CAPC module, DISABLE to disable it
 */
void capc_enable(CAPC_TypeDef *capc, ControlStatus enable);

/**
 * @brief  Enable or disable the interrupt sources of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  int_mask interrupt enable bits, e.g. CAPC_CH4_IE_ABSTIE0 | CAPC_CH4_IE_ABSTIE1
 * @param  enable ENABLE to enable the interrupts, DISABLE to disable them
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_int_config(CAPC_TypeDef *capc, uint32_t int_mask, ControlStatus enable, uint32_t channel);

/**
 * @brief  Get the interrupt enable status of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  int_mask interrupt enable bits to check, e.g. CAPC_CH4_IE_ABSTIE0
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 * @return SET when any of the specified interrupts is enabled, otherwise RESET
 */
FlagStatus capc_get_int_status(CAPC_TypeDef *capc, uint32_t int_mask, uint32_t channel);

/**
 * @brief  Get the status flags of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  flag_mask status flags to check, e.g. CAPC_CH4_ISR_ABSTF0 | CAPC_CH4_ISR_ABSTF1
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 * @return SET when any of the specified flags is set, otherwise RESET
 */
FlagStatus capc_get_flag(CAPC_TypeDef *capc, uint32_t flag_mask, uint32_t channel);

/**
 * @brief  Clear the status flags of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  clear_mask status flags to clear, e.g. CAPC_CH4_ICR_ABSTFCR0
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_clear_int_status(CAPC_TypeDef *capc, uint32_t clear_mask, uint32_t channel);

#ifdef __cplusplus
}
#endif

#endif /* T0_CAPC_H */
