/*
 * Copyright (c) 2022 Nuclei Limited. All rights reserved.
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

#ifndef _T0_DFSDM_H
#define _T0_DFSDM_H

/*!
 * @file     t0_dfsdm.h
 * @brief    This file contains all the functions prototypes for the DFSDM firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include "t0.h"

#define DFSDM_CH0CFGR1_OFFSET                                           0x0 /*!< N/A */
#define DFSDM_CH0CFGR2_OFFSET                                           0x4 /*!< N/A */
#define DFSDM_CH0AWSCDR_OFFSET                                          0x8 /*!< N/A */
#define DFSDM_CH0WDATR_OFFSET                                           0xc /*!< N/A */
#define DFSDM_CH0DATINR_OFFSET                                          0x10 /*!< N/A */
#define DFSDM_CH0DLYR_OFFSET                                            0x14 /*!< N/A */
#define DFSDM_CH1CFGR1_OFFSET                                           0x20 /*!< N/A */
#define DFSDM_CH1CFGR2_OFFSET                                           0x24 /*!< N/A */
#define DFSDM_CH1AWSCDR_OFFSET                                          0x28 /*!< N/A */
#define DFSDM_CH1WDATR_OFFSET                                           0x2c /*!< N/A */
#define DFSDM_CH1DATINR_OFFSET                                          0x30 /*!< N/A */
#define DFSDM_CH1DLYR_OFFSET                                            0x34 /*!< N/A */
#define DFSDM_CH2CFGR1_OFFSET                                           0x40 /*!< N/A */
#define DFSDM_CH2CFGR2_OFFSET                                           0x44 /*!< N/A */
#define DFSDM_CH2AWSCDR_OFFSET                                          0x48 /*!< N/A */
#define DFSDM_CH2WDATR_OFFSET                                           0x4c /*!< N/A */
#define DFSDM_CH2DATINR_OFFSET                                          0x50 /*!< N/A */
#define DFSDM_CH2DLYR_OFFSET                                            0x54 /*!< N/A */
#define DFSDM_CH3CFGR1_OFFSET                                           0x60 /*!< N/A */
#define DFSDM_CH3CFGR2_OFFSET                                           0x64 /*!< N/A */
#define DFSDM_CH3AWSCDR_OFFSET                                          0x68 /*!< N/A */
#define DFSDM_CH3WDATR_OFFSET                                           0x6c /*!< N/A */
#define DFSDM_CH3DATINR_OFFSET                                          0x70 /*!< N/A */
#define DFSDM_CH3DLYR_OFFSET                                            0x74 /*!< N/A */
#define DFSDM_CH4CFGR1_OFFSET                                           0x80 /*!< N/A */
#define DFSDM_CH4CFGR2_OFFSET                                           0x84 /*!< N/A */
#define DFSDM_CH4AWSCDR_OFFSET                                          0x88 /*!< N/A */
#define DFSDM_CH4WDATR_OFFSET                                           0x8c /*!< N/A */
#define DFSDM_CH4DATINR_OFFSET                                          0x90 /*!< N/A */
#define DFSDM_CH4DLYR_OFFSET                                            0x94 /*!< N/A */
#define DFSDM_CH5CFGR1_OFFSET                                           0xa0 /*!< N/A */
#define DFSDM_CH5CFGR2_OFFSET                                           0xa4 /*!< N/A */
#define DFSDM_CH5AWSCDR_OFFSET                                          0xa8 /*!< N/A */
#define DFSDM_CH5WDATR_OFFSET                                           0xac /*!< N/A */
#define DFSDM_CH5DATINR_OFFSET                                          0xb0 /*!< N/A */
#define DFSDM_CH5DLYR_OFFSET                                            0xb4 /*!< N/A */
#define DFSDM_CH6CFGR1_OFFSET                                           0xc0 /*!< N/A */
#define DFSDM_CH6CFGR2_OFFSET                                           0xc4 /*!< N/A */
#define DFSDM_CH6AWSCDR_OFFSET                                          0xc8 /*!< N/A */
#define DFSDM_CH6WDATR_OFFSET                                           0xcc /*!< N/A */
#define DFSDM_CH6DATINR_OFFSET                                          0xd0 /*!< N/A */
#define DFSDM_CH6DLYR_OFFSET                                            0xd4 /*!< N/A */
#define DFSDM_CH7CFGR1_OFFSET                                           0xe0 /*!< N/A */
#define DFSDM_CH7CFGR2_OFFSET                                           0xe4 /*!< N/A */
#define DFSDM_CH7AWSCDR_OFFSET                                          0xe8 /*!< N/A */
#define DFSDM_CH7WDATR_OFFSET                                           0xec /*!< N/A */
#define DFSDM_CH7DATINR_OFFSET                                          0xf0 /*!< N/A */
#define DFSDM_CH7DLYR_OFFSET                                            0xf4 /*!< N/A */
#define DFSDM_FLT0CR1_OFFSET                                            0x100 /*!< N/A */
#define DFSDM_FLT0CR2_OFFSET                                            0x104 /*!< N/A */
#define DFSDM_FLT0ISR_OFFSET                                            0x108 /*!< N/A */
#define DFSDM_FLT0ICR_OFFSET                                            0x10c /*!< N/A */
#define DFSDM_FLT0JCHGR_OFFSET                                          0x110 /*!< N/A */
#define DFSDM_FLT0FCR_OFFSET                                            0x114 /*!< N/A */
#define DFSDM_FLT0JDATAR_OFFSET                                         0x118 /*!< N/A */
#define DFSDM_FLT0RDATAR_OFFSET                                         0x11c /*!< N/A */
#define DFSDM_FLT0AWHTR_OFFSET                                          0x120 /*!< N/A */
#define DFSDM_FLT0AWLTR_OFFSET                                          0x124 /*!< N/A */
#define DFSDM_FLT0AWSR_OFFSET                                           0x128 /*!< N/A */
#define DFSDM_FLT0AWCFR_OFFSET                                          0x12c /*!< N/A */
#define DFSDM_FLT0EXMAX_OFFSET                                          0x130 /*!< N/A */
#define DFSDM_FLT0EXMIN_OFFSET                                          0x134 /*!< N/A */
#define DFSDM_FLT0CNVTIMR_OFFSET                                        0x138 /*!< N/A */
#define DFSDM_FLT1CR1_OFFSET                                            0x180 /*!< N/A */
#define DFSDM_FLT1CR2_OFFSET                                            0x184 /*!< N/A */
#define DFSDM_FLT1ISR_OFFSET                                            0x188 /*!< N/A */
#define DFSDM_FLT1ICR_OFFSET                                            0x18c /*!< N/A */
#define DFSDM_FLT1JCHGR_OFFSET                                          0x190 /*!< N/A */
#define DFSDM_FLT1FCR_OFFSET                                            0x194 /*!< N/A */
#define DFSDM_FLT1JDATAR_OFFSET                                         0x198 /*!< N/A */
#define DFSDM_FLT1RDATAR_OFFSET                                         0x19c /*!< N/A */
#define DFSDM_FLT1AWHTR_OFFSET                                          0x1a0 /*!< N/A */
#define DFSDM_FLT1AWLTR_OFFSET                                          0x1a4 /*!< N/A */
#define DFSDM_FLT1AWSR_OFFSET                                           0x1a8 /*!< N/A */
#define DFSDM_FLT1AWCFR_OFFSET                                          0x1ac /*!< N/A */
#define DFSDM_FLT1EXMAX_OFFSET                                          0x1b0 /*!< N/A */
#define DFSDM_FLT1EXMIN_OFFSET                                          0x1b4 /*!< N/A */
#define DFSDM_FLT1CNVTIMR_OFFSET                                        0x1b8 /*!< N/A */
#define DFSDM_FLT2CR1_OFFSET                                            0x200 /*!< N/A */
#define DFSDM_FLT2CR2_OFFSET                                            0x204 /*!< N/A */
#define DFSDM_FLT2ISR_OFFSET                                            0x208 /*!< N/A */
#define DFSDM_FLT2ICR_OFFSET                                            0x20c /*!< N/A */
#define DFSDM_FLT2JCHGR_OFFSET                                          0x210 /*!< N/A */
#define DFSDM_FLT2FCR_OFFSET                                            0x214 /*!< N/A */
#define DFSDM_FLT2JDATAR_OFFSET                                         0x218 /*!< N/A */
#define DFSDM_FLT2RDATAR_OFFSET                                         0x21c /*!< N/A */
#define DFSDM_FLT2AWHTR_OFFSET                                          0x220 /*!< N/A */
#define DFSDM_FLT2AWLTR_OFFSET                                          0x224 /*!< N/A */
#define DFSDM_FLT2AWSR_OFFSET                                           0x228 /*!< N/A */
#define DFSDM_FLT2AWCFR_OFFSET                                          0x22c /*!< N/A */
#define DFSDM_FLT2EXMAX_OFFSET                                          0x230 /*!< N/A */
#define DFSDM_FLT2EXMIN_OFFSET                                          0x234 /*!< N/A */
#define DFSDM_FLT2CNVTIMR_OFFSET                                        0x238 /*!< N/A */
#define DFSDM_FLT3CR1_OFFSET                                            0x280 /*!< N/A */
#define DFSDM_FLT3CR2_OFFSET                                            0x284 /*!< N/A */
#define DFSDM_FLT3ISR_OFFSET                                            0x288 /*!< N/A */
#define DFSDM_FLT3ICR_OFFSET                                            0x28c /*!< N/A */
#define DFSDM_FLT3JCHGR_OFFSET                                          0x290 /*!< N/A */
#define DFSDM_FLT3FCR_OFFSET                                            0x294 /*!< N/A */
#define DFSDM_FLT3JDATAR_OFFSET                                         0x298 /*!< N/A */
#define DFSDM_FLT3RDATAR_OFFSET                                         0x29c /*!< N/A */
#define DFSDM_FLT3AWHTR_OFFSET                                          0x2a0 /*!< N/A */
#define DFSDM_FLT3AWLTR_OFFSET                                          0x2a4 /*!< N/A */
#define DFSDM_FLT3AWSR_OFFSET                                           0x2a8 /*!< N/A */
#define DFSDM_FLT3AWCFR_OFFSET                                          0x2ac /*!< N/A */
#define DFSDM_FLT3EXMAX_OFFSET                                          0x2b0 /*!< N/A */
#define DFSDM_FLT3EXMIN_OFFSET                                          0x2b4 /*!< N/A */
#define DFSDM_FLT3CNVTIMR_OFFSET                                        0x2b8 /*!< N/A */
#define DFSDM_FLT4CR1_OFFSET                                            0x300 /*!< N/A */
#define DFSDM_FLT4CR2_OFFSET                                            0x304 /*!< N/A */
#define DFSDM_FLT4ISR_OFFSET                                            0x308 /*!< N/A */
#define DFSDM_FLT4ICR_OFFSET                                            0x30c /*!< N/A */
#define DFSDM_FLT4JCHGR_OFFSET                                          0x310 /*!< N/A */
#define DFSDM_FLT4FCR_OFFSET                                            0x314 /*!< N/A */
#define DFSDM_FLT4JDATAR_OFFSET                                         0x318 /*!< N/A */
#define DFSDM_FLT4RDATAR_OFFSET                                         0x31c /*!< N/A */
#define DFSDM_FLT4AWHTR_OFFSET                                          0x320 /*!< N/A */
#define DFSDM_FLT4AWLTR_OFFSET                                          0x324 /*!< N/A */
#define DFSDM_FLT4AWSR_OFFSET                                           0x328 /*!< N/A */
#define DFSDM_FLT4AWCFR_OFFSET                                          0x32c /*!< N/A */
#define DFSDM_FLT4EXMAX_OFFSET                                          0x330 /*!< N/A */
#define DFSDM_FLT4EXMIN_OFFSET                                          0x334 /*!< N/A */
#define DFSDM_FLT4CNVTIMR_OFFSET                                        0x338 /*!< N/A */
#define DFSDM_FLT5CR1_OFFSET                                            0x380 /*!< N/A */
#define DFSDM_FLT5CR2_OFFSET                                            0x384 /*!< N/A */
#define DFSDM_FLT5ISR_OFFSET                                            0x388 /*!< N/A */
#define DFSDM_FLT5ICR_OFFSET                                            0x38c /*!< N/A */
#define DFSDM_FLT5JCHGR_OFFSET                                          0x390 /*!< N/A */
#define DFSDM_FLT5FCR_OFFSET                                            0x394 /*!< N/A */
#define DFSDM_FLT5JDATAR_OFFSET                                         0x398 /*!< N/A */
#define DFSDM_FLT5RDATAR_OFFSET                                         0x39c /*!< N/A */
#define DFSDM_FLT5AWHTR_OFFSET                                          0x3a0 /*!< N/A */
#define DFSDM_FLT5AWLTR_OFFSET                                          0x3a4 /*!< N/A */
#define DFSDM_FLT5AWSR_OFFSET                                           0x3a8 /*!< N/A */
#define DFSDM_FLT5AWCFR_OFFSET                                          0x3ac /*!< N/A */
#define DFSDM_FLT5EXMAX_OFFSET                                          0x3b0 /*!< N/A */
#define DFSDM_FLT5EXMIN_OFFSET                                          0x3b4 /*!< N/A */
#define DFSDM_FLT5CNVTIMR_OFFSET                                        0x3b8 /*!< N/A */
#define DFSDM_HWCFGR_OFFSET                                             0x7f0 /*!< N/A */
#define DFSDM_VERR_OFFSET                                               0x7f4 /*!< N/A */
#define DFSDM_ACTIVE_OFFSET                                             0x7f8 /*!< N/A */

 /* ===== DFSDM CH0CFGR1 Register definition ===== */
#define DFSDM_CH0CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH0CFGR1: SITP Bit Mask */
#define DFSDM_CH0CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH0CFGR1: SITP Bit Offset */
#define DFSDM_CH0CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH0CFGR1: SITP Bit Value */
#define DFSDM_CH0CFGR1_SITP_RISING                       DFSDM_CH0CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH0CFGR1_SITP_FALLING                      DFSDM_CH0CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH0CFGR1_SITP_R0F1                         DFSDM_CH0CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH0CFGR1_SITP_R1F0                         DFSDM_CH0CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch0cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH0CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH0CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH0CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH0CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH0CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH0CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH0CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH0CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH0CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH0CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH0CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH0CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH0CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH0CFGR1_SPICKSEL_SITP                     DFSDM_CH0CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH0CFGR1_SPICKSEL_FALLING                  DFSDM_CH0CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH0CFGR1_SPICKSEL_RISING                   DFSDM_CH0CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch0cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH0CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH0CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH0CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH0CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH0CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH0CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 0 - 1'b0:  Disabled:Input channel 0 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 0 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH0CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH0CFGR1: SCDEN Bit Offset */
#define DFSDM_CH0CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH0CFGR1: SCDEN Bit Value */
#define DFSDM_CH0CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH0CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH0CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH0CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH0CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 0 - 1'b0:  Disabled: Clock absence detector disabled on channel 0 - 1'b1:  ENabled: Clock absence detector enabled on channel 0 */
#define DFSDM_CH0CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH0CFGR1: CKABEN Bit Offset */
#define DFSDM_CH0CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH0CFGR1: CKABEN Bit Value */
#define DFSDM_CH0CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH0CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH0CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH0CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH0CFGR1_CHEN                         BIT(7)                                      /*!< Channel 0 enable - 1'b0:  Disabled: Channel 0 disabled - 1'b1:  ENabled: Channel 0 enabled If channel 0 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH0CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH0CFGR1: CHEN Bit Offset */
#define DFSDM_CH0CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH0CFGR1: CHEN Bit Value */
#define DFSDM_CH0CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH0CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH0CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH0CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH0CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH0CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH0CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH0CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH0CFGR1: CHINSEL Bit Value */
#define DFSDM_CH0CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH0CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH0CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH0CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH0CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH0CFGR1: DATMPX Bit Mask */
#define DFSDM_CH0CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH0CFGR1: DATMPX Bit Offset */
#define DFSDM_CH0CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH0CFGR1: DATMPX Bit Value */
#define DFSDM_CH0CFGR1_DATMPX_EXTERNAL                   DFSDM_CH0CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH0CFGR1_DATMPX_INTERNAL                   DFSDM_CH0CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH0CFGR1_DATMPX_CPU_DMA                    DFSDM_CH0CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH0CFGR1_DATMPX_RESERVED                   DFSDM_CH0CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch0cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH0CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH0CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH0CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH0CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH0CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH0CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH0CFGR1: DATPACK Bit Mask */
#define DFSDM_CH0CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH0CFGR1: DATPACK Bit Offset */
#define DFSDM_CH0CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH0CFGR1: DATPACK Bit Value */
#define DFSDM_CH0CFGR1_DATPACK_STANDARD                  DFSDM_CH0CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH0CFGR1_DATPACK_INTERLEAVED               DFSDM_CH0CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH0CFGR1_DATPACK_DUAL                      DFSDM_CH0CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH0CFGR1_DATPACK_RESERVED                  DFSDM_CH0CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch0cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH0CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH0CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH0CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH0CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH0CFGR1_DATPACK_RESERVED            )  \
                                                 )

#define DFSDM_CH0CFGR1_CKOUTDIV_MASK                BITS(16,23)                                   /*!< DFSDM CH0CFGR1: CKOUTDIV Bit Mask */
#define DFSDM_CH0CFGR1_CKOUTDIV_OFS                 16U                                          /*!< DFSDM CH0CFGR1: CKOUTDIV Bit Offset */
#define DFSDM_CH0CFGR1_CKOUTDIV(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH0CFGR1: CKOUTDIV Bit Value */
#define DFSDM_CH0CFGR1_CKOUTSRC                     BIT(30)                                      /*!< Output serial clock source selection - 1'b0:  Disabled:Source for output clock is from system clock - 1'b1:  enabled:Source for output clock is from audio clock This value can be modified only when DFSDMEN=0 (in DFSDM_CH0CFGR1 register). */
#define DFSDM_CH0CFGR1_CKOUTSRC_OFS                 30U                                          /*!< DFSDM CH0CFGR1: CKOUTSRC Bit Offset */
#define DFSDM_CH0CFGR1_CKOUTSRC_VAL(regval)             (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM CH0CFGR1: CKOUTSRC Bit Value */
#define DFSDM_CH0CFGR1_CKOUTSRC_DISABLED                 0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_CKOUTSRC_ENABLED                  BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 ckoutsrc bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckoutsrc bit.
  * @retval 1 This is a valid ckoutsrc bit.
  */
#define IS_DFSDM_CH0CFGR1_CKOUTSRC(regval)               (\
                                         ((regval) == DFSDM_CH0CFGR1_CKOUTSRC_DISABLED            ) || \
                                         ((regval) == DFSDM_CH0CFGR1_CKOUTSRC_ENABLED             )  \
                                                 )

#define DFSDM_CH0CFGR1_DFSDMEN                      BIT(31)                                      /*!< Global enable for DFSDM interface - 1'b0:  Disabled: DFSDM interface disabled - 1'b1:  enabled: DFSDM interface enabled If DFSDM interface is enabled, then it is started to operate according to enabled y channels and  enabled x filters settings (CHEN bit in DFSDM_CHyCFGR1 and DFEN bit in DFSDM_FLTxCR1).  Data cleared by setting DFSDMEN=0: ¨Call registers DFSDM_FLTxISR are set to reset state (x = 0..5) ¨Call registers DFSDM_FLTxAWSR are set to reset state (x = 0..5) */
#define DFSDM_CH0CFGR1_DFSDMEN_OFS                  31U                                          /*!< DFSDM CH0CFGR1: DFSDMEN Bit Offset */
#define DFSDM_CH0CFGR1_DFSDMEN_VAL(regval)              (BIT(31) & ((uint32_t)(regval) << 31))        /*!< DFSDM CH0CFGR1: DFSDMEN Bit Value */
#define DFSDM_CH0CFGR1_DFSDMEN_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH0CFGR1_DFSDMEN_ENABLED                   BIT(31)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM ch0cfgr1 dfsdmen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfsdmen bit.
  * @retval 1 This is a valid dfsdmen bit.
  */
#define IS_DFSDM_CH0CFGR1_DFSDMEN(regval)                (\
                                          ((regval) == DFSDM_CH0CFGR1_DFSDMEN_DISABLED            ) || \
                                          ((regval) == DFSDM_CH0CFGR1_DFSDMEN_ENABLED             )  \
                                                 )

 /* ===== DFSDM CH0CFGR2 Register definition ===== */
#define DFSDM_CH0CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH0CFGR2: DTRBS Bit Mask */
#define DFSDM_CH0CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH0CFGR2: DTRBS Bit Offset */
#define DFSDM_CH0CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH0CFGR2: DTRBS Bit Value */
#define DFSDM_CH0CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH0CFGR2: OF_ST Bit Mask */
#define DFSDM_CH0CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH0CFGR2: OF_ST Bit Offset */
#define DFSDM_CH0CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH0CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH0AWSCDR Register definition ===== */
#define DFSDM_CH0AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH0AWSCDR: SCDT Bit Mask */
#define DFSDM_CH0AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH0AWSCDR: SCDT Bit Offset */
#define DFSDM_CH0AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH0AWSCDR: SCDT Bit Value */
#define DFSDM_CH0AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH0AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH0AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH0AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH0AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH0AWSCDR: BKSCD Bit Value */
#define DFSDM_CH0AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH0AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH0AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH0AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH0AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH0AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH0AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH0AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH0AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH0AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH0AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH0AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH0WDATR Register definition ===== */
#define DFSDM_CH0WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH0DATINR Register definition ===== */
#define DFSDM_CH0DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH0DATINR: INDAT0 Bit Mask */
#define DFSDM_CH0DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH0DATINR: INDAT0 Bit Offset */
#define DFSDM_CH0DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH0DATINR: INDAT0 Bit Value */
#define DFSDM_CH0DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH0DATINR: INDAT1 Bit Mask */
#define DFSDM_CH0DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH0DATINR: INDAT1 Bit Offset */
#define DFSDM_CH0DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH0DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH0DLYR Register definition ===== */
#define DFSDM_CH0DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH0DLYR: PLSSKP Bit Mask */
#define DFSDM_CH0DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH0DLYR: PLSSKP Bit Offset */
#define DFSDM_CH0DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH0DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH1CFGR1 Register definition ===== */
#define DFSDM_CH1CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH1CFGR1: SITP Bit Mask */
#define DFSDM_CH1CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH1CFGR1: SITP Bit Offset */
#define DFSDM_CH1CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH1CFGR1: SITP Bit Value */
#define DFSDM_CH1CFGR1_SITP_RISING                       DFSDM_CH1CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH1CFGR1_SITP_FALLING                      DFSDM_CH1CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH1CFGR1_SITP_R0F1                         DFSDM_CH1CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH1CFGR1_SITP_R1F0                         DFSDM_CH1CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch1cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH1CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH1CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH1CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH1CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH1CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH1CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH1CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH1CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH1CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH1CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH1CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH1CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH1CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH1CFGR1_SPICKSEL_SITP                     DFSDM_CH1CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH1CFGR1_SPICKSEL_FALLING                  DFSDM_CH1CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH1CFGR1_SPICKSEL_RISING                   DFSDM_CH1CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch1cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH1CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH1CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH1CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH1CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH1CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH1CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 1 - 1'b0:  Disabled:Input channel 1 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 1 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH1CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH1CFGR1: SCDEN Bit Offset */
#define DFSDM_CH1CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH1CFGR1: SCDEN Bit Value */
#define DFSDM_CH1CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH1CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch1cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH1CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH1CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH1CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH1CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 1 - 1'b0:  Disabled: Clock absence detector disabled on channel 1 - 1'b1:  ENabled: Clock absence detector enabled on channel 1 */
#define DFSDM_CH1CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH1CFGR1: CKABEN Bit Offset */
#define DFSDM_CH1CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH1CFGR1: CKABEN Bit Value */
#define DFSDM_CH1CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH1CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch1cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH1CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH1CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH1CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH1CFGR1_CHEN                         BIT(7)                                      /*!< Channel 1 enable - 1'b0:  Disabled: Channel 1 disabled - 1'b1:  ENabled: Channel 1 enabled If channel 1 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH1CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH1CFGR1: CHEN Bit Offset */
#define DFSDM_CH1CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH1CFGR1: CHEN Bit Value */
#define DFSDM_CH1CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH1CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch1cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH1CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH1CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH1CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH1CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH1CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH1CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH1CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH1CFGR1: CHINSEL Bit Value */
#define DFSDM_CH1CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH1CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch1cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH1CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH1CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH1CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH1CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH1CFGR1: DATMPX Bit Mask */
#define DFSDM_CH1CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH1CFGR1: DATMPX Bit Offset */
#define DFSDM_CH1CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH1CFGR1: DATMPX Bit Value */
#define DFSDM_CH1CFGR1_DATMPX_EXTERNAL                   DFSDM_CH1CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH1CFGR1_DATMPX_INTERNAL                   DFSDM_CH1CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH1CFGR1_DATMPX_CPU_DMA                    DFSDM_CH1CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH1CFGR1_DATMPX_RESERVED                   DFSDM_CH1CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch1cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH1CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH1CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH1CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH1CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH1CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH1CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH1CFGR1: DATPACK Bit Mask */
#define DFSDM_CH1CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH1CFGR1: DATPACK Bit Offset */
#define DFSDM_CH1CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH1CFGR1: DATPACK Bit Value */
#define DFSDM_CH1CFGR1_DATPACK_STANDARD                  DFSDM_CH1CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH1CFGR1_DATPACK_INTERLEAVED               DFSDM_CH1CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH1CFGR1_DATPACK_DUAL                      DFSDM_CH1CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH1CFGR1_DATPACK_RESERVED                  DFSDM_CH1CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch1cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH1CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH1CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH1CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH1CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH1CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH1CFGR2 Register definition ===== */
#define DFSDM_CH1CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH1CFGR2: DTRBS Bit Mask */
#define DFSDM_CH1CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH1CFGR2: DTRBS Bit Offset */
#define DFSDM_CH1CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH1CFGR2: DTRBS Bit Value */
#define DFSDM_CH1CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH1CFGR2: OF_ST Bit Mask */
#define DFSDM_CH1CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH1CFGR2: OF_ST Bit Offset */
#define DFSDM_CH1CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH1CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH1AWSCDR Register definition ===== */
#define DFSDM_CH1AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH1AWSCDR: SCDT Bit Mask */
#define DFSDM_CH1AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH1AWSCDR: SCDT Bit Offset */
#define DFSDM_CH1AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH1AWSCDR: SCDT Bit Value */
#define DFSDM_CH1AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH1AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH1AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH1AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH1AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH1AWSCDR: BKSCD Bit Value */
#define DFSDM_CH1AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH1AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH1AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH1AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH1AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH1AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH1AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH1AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH1AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH1AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH1AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH1AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH1WDATR Register definition ===== */
#define DFSDM_CH1WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH1DATINR Register definition ===== */
#define DFSDM_CH1DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH1DATINR: INDAT0 Bit Mask */
#define DFSDM_CH1DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH1DATINR: INDAT0 Bit Offset */
#define DFSDM_CH1DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH1DATINR: INDAT0 Bit Value */
#define DFSDM_CH1DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH1DATINR: INDAT1 Bit Mask */
#define DFSDM_CH1DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH1DATINR: INDAT1 Bit Offset */
#define DFSDM_CH1DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH1DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH1DLYR Register definition ===== */
#define DFSDM_CH1DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH1DLYR: PLSSKP Bit Mask */
#define DFSDM_CH1DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH1DLYR: PLSSKP Bit Offset */
#define DFSDM_CH1DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH1DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH2CFGR1 Register definition ===== */
#define DFSDM_CH2CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH2CFGR1: SITP Bit Mask */
#define DFSDM_CH2CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH2CFGR1: SITP Bit Offset */
#define DFSDM_CH2CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH2CFGR1: SITP Bit Value */
#define DFSDM_CH2CFGR1_SITP_RISING                       DFSDM_CH2CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH2CFGR1_SITP_FALLING                      DFSDM_CH2CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH2CFGR1_SITP_R0F1                         DFSDM_CH2CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH2CFGR1_SITP_R1F0                         DFSDM_CH2CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch2cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH2CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH2CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH2CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH2CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH2CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH2CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH2CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH2CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH2CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH2CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH2CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH2CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH2CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH2CFGR1_SPICKSEL_SITP                     DFSDM_CH2CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH2CFGR1_SPICKSEL_FALLING                  DFSDM_CH2CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH2CFGR1_SPICKSEL_RISING                   DFSDM_CH2CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch2cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH2CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH2CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH2CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH2CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH2CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH2CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 2 - 1'b0:  Disabled:Input channel 2 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 2 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH2CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH2CFGR1: SCDEN Bit Offset */
#define DFSDM_CH2CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH2CFGR1: SCDEN Bit Value */
#define DFSDM_CH2CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH2CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch2cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH2CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH2CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH2CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH2CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 2 - 1'b0:  Disabled: Clock absence detector disabled on channel 2 - 1'b1:  ENabled: Clock absence detector enabled on channel 2 */
#define DFSDM_CH2CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH2CFGR1: CKABEN Bit Offset */
#define DFSDM_CH2CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH2CFGR1: CKABEN Bit Value */
#define DFSDM_CH2CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH2CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch2cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH2CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH2CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH2CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH2CFGR1_CHEN                         BIT(7)                                      /*!< Channel 2 enable - 1'b0:  Disabled: Channel 2 disabled - 1'b1:  ENabled: Channel 2 enabled If channel 2 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH2CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH2CFGR1: CHEN Bit Offset */
#define DFSDM_CH2CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH2CFGR1: CHEN Bit Value */
#define DFSDM_CH2CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH2CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch2cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH2CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH2CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH2CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH2CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH2CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH2CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH2CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH2CFGR1: CHINSEL Bit Value */
#define DFSDM_CH2CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH2CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch2cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH2CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH2CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH2CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH2CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH2CFGR1: DATMPX Bit Mask */
#define DFSDM_CH2CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH2CFGR1: DATMPX Bit Offset */
#define DFSDM_CH2CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH2CFGR1: DATMPX Bit Value */
#define DFSDM_CH2CFGR1_DATMPX_EXTERNAL                   DFSDM_CH2CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH2CFGR1_DATMPX_INTERNAL                   DFSDM_CH2CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH2CFGR1_DATMPX_CPU_DMA                    DFSDM_CH2CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH2CFGR1_DATMPX_RESERVED                   DFSDM_CH2CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch2cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH2CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH2CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH2CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH2CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH2CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH2CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH2CFGR1: DATPACK Bit Mask */
#define DFSDM_CH2CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH2CFGR1: DATPACK Bit Offset */
#define DFSDM_CH2CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH2CFGR1: DATPACK Bit Value */
#define DFSDM_CH2CFGR1_DATPACK_STANDARD                  DFSDM_CH2CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH2CFGR1_DATPACK_INTERLEAVED               DFSDM_CH2CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH2CFGR1_DATPACK_DUAL                      DFSDM_CH2CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH2CFGR1_DATPACK_RESERVED                  DFSDM_CH2CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch2cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH2CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH2CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH2CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH2CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH2CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH2CFGR2 Register definition ===== */
#define DFSDM_CH2CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH2CFGR2: DTRBS Bit Mask */
#define DFSDM_CH2CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH2CFGR2: DTRBS Bit Offset */
#define DFSDM_CH2CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH2CFGR2: DTRBS Bit Value */
#define DFSDM_CH2CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH2CFGR2: OF_ST Bit Mask */
#define DFSDM_CH2CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH2CFGR2: OF_ST Bit Offset */
#define DFSDM_CH2CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH2CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH2AWSCDR Register definition ===== */
#define DFSDM_CH2AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH2AWSCDR: SCDT Bit Mask */
#define DFSDM_CH2AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH2AWSCDR: SCDT Bit Offset */
#define DFSDM_CH2AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH2AWSCDR: SCDT Bit Value */
#define DFSDM_CH2AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH2AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH2AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH2AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH2AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH2AWSCDR: BKSCD Bit Value */
#define DFSDM_CH2AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH2AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH2AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH2AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH2AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH2AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH2AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH2AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH2AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH2AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH2AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH2AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH2WDATR Register definition ===== */
#define DFSDM_CH2WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH2DATINR Register definition ===== */
#define DFSDM_CH2DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH2DATINR: INDAT0 Bit Mask */
#define DFSDM_CH2DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH2DATINR: INDAT0 Bit Offset */
#define DFSDM_CH2DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH2DATINR: INDAT0 Bit Value */
#define DFSDM_CH2DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH2DATINR: INDAT1 Bit Mask */
#define DFSDM_CH2DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH2DATINR: INDAT1 Bit Offset */
#define DFSDM_CH2DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH2DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH2DLYR Register definition ===== */
#define DFSDM_CH2DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH2DLYR: PLSSKP Bit Mask */
#define DFSDM_CH2DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH2DLYR: PLSSKP Bit Offset */
#define DFSDM_CH2DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH2DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH3CFGR1 Register definition ===== */
#define DFSDM_CH3CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH3CFGR1: SITP Bit Mask */
#define DFSDM_CH3CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH3CFGR1: SITP Bit Offset */
#define DFSDM_CH3CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH3CFGR1: SITP Bit Value */
#define DFSDM_CH3CFGR1_SITP_RISING                       DFSDM_CH3CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH3CFGR1_SITP_FALLING                      DFSDM_CH3CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH3CFGR1_SITP_R0F1                         DFSDM_CH3CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH3CFGR1_SITP_R1F0                         DFSDM_CH3CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch3cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH3CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH3CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH3CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH3CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH3CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH3CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH3CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH3CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH3CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH3CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH3CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH3CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH3CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH3CFGR1_SPICKSEL_SITP                     DFSDM_CH3CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH3CFGR1_SPICKSEL_FALLING                  DFSDM_CH3CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH3CFGR1_SPICKSEL_RISING                   DFSDM_CH3CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch3cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH3CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH3CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH3CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH3CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH3CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH3CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 3 - 1'b0:  Disabled:Input channel 3 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 3 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH3CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH3CFGR1: SCDEN Bit Offset */
#define DFSDM_CH3CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH3CFGR1: SCDEN Bit Value */
#define DFSDM_CH3CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH3CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch3cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH3CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH3CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH3CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH3CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 3 - 1'b0:  Disabled: Clock absence detector disabled on channel 3 - 1'b1:  ENabled: Clock absence detector enabled on channel 3 */
#define DFSDM_CH3CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH3CFGR1: CKABEN Bit Offset */
#define DFSDM_CH3CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH3CFGR1: CKABEN Bit Value */
#define DFSDM_CH3CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH3CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch3cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH3CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH3CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH3CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH3CFGR1_CHEN                         BIT(7)                                      /*!< Channel 3 enable - 1'b0:  Disabled: Channel 3 disabled - 1'b1:  ENabled: Channel 3 enabled If channel 3 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH3CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH3CFGR1: CHEN Bit Offset */
#define DFSDM_CH3CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH3CFGR1: CHEN Bit Value */
#define DFSDM_CH3CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH3CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch3cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH3CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH3CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH3CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH3CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH3CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH3CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH3CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH3CFGR1: CHINSEL Bit Value */
#define DFSDM_CH3CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH3CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch3cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH3CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH3CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH3CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH3CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH3CFGR1: DATMPX Bit Mask */
#define DFSDM_CH3CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH3CFGR1: DATMPX Bit Offset */
#define DFSDM_CH3CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH3CFGR1: DATMPX Bit Value */
#define DFSDM_CH3CFGR1_DATMPX_EXTERNAL                   DFSDM_CH3CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH3CFGR1_DATMPX_INTERNAL                   DFSDM_CH3CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH3CFGR1_DATMPX_CPU_DMA                    DFSDM_CH3CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH3CFGR1_DATMPX_RESERVED                   DFSDM_CH3CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch3cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH3CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH3CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH3CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH3CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH3CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH3CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH3CFGR1: DATPACK Bit Mask */
#define DFSDM_CH3CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH3CFGR1: DATPACK Bit Offset */
#define DFSDM_CH3CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH3CFGR1: DATPACK Bit Value */
#define DFSDM_CH3CFGR1_DATPACK_STANDARD                  DFSDM_CH3CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH3CFGR1_DATPACK_INTERLEAVED               DFSDM_CH3CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH3CFGR1_DATPACK_DUAL                      DFSDM_CH3CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH3CFGR1_DATPACK_RESERVED                  DFSDM_CH3CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch3cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH3CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH3CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH3CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH3CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH3CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH3CFGR2 Register definition ===== */
#define DFSDM_CH3CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH3CFGR2: DTRBS Bit Mask */
#define DFSDM_CH3CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH3CFGR2: DTRBS Bit Offset */
#define DFSDM_CH3CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH3CFGR2: DTRBS Bit Value */
#define DFSDM_CH3CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH3CFGR2: OF_ST Bit Mask */
#define DFSDM_CH3CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH3CFGR2: OF_ST Bit Offset */
#define DFSDM_CH3CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH3CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH3AWSCDR Register definition ===== */
#define DFSDM_CH3AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH3AWSCDR: SCDT Bit Mask */
#define DFSDM_CH3AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH3AWSCDR: SCDT Bit Offset */
#define DFSDM_CH3AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH3AWSCDR: SCDT Bit Value */
#define DFSDM_CH3AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH3AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH3AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH3AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH3AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH3AWSCDR: BKSCD Bit Value */
#define DFSDM_CH3AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH3AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH3AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH3AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH3AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH3AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH3AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH3AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH3AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH3AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH3AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH3AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH3WDATR Register definition ===== */
#define DFSDM_CH3WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH3DATINR Register definition ===== */
#define DFSDM_CH3DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH3DATINR: INDAT0 Bit Mask */
#define DFSDM_CH3DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH3DATINR: INDAT0 Bit Offset */
#define DFSDM_CH3DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH3DATINR: INDAT0 Bit Value */
#define DFSDM_CH3DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH3DATINR: INDAT1 Bit Mask */
#define DFSDM_CH3DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH3DATINR: INDAT1 Bit Offset */
#define DFSDM_CH3DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH3DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH3DLYR Register definition ===== */
#define DFSDM_CH3DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH3DLYR: PLSSKP Bit Mask */
#define DFSDM_CH3DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH3DLYR: PLSSKP Bit Offset */
#define DFSDM_CH3DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH3DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH4CFGR1 Register definition ===== */
#define DFSDM_CH4CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH4CFGR1: SITP Bit Mask */
#define DFSDM_CH4CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH4CFGR1: SITP Bit Offset */
#define DFSDM_CH4CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH4CFGR1: SITP Bit Value */
#define DFSDM_CH4CFGR1_SITP_RISING                       DFSDM_CH4CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH4CFGR1_SITP_FALLING                      DFSDM_CH4CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH4CFGR1_SITP_R0F1                         DFSDM_CH4CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH4CFGR1_SITP_R1F0                         DFSDM_CH4CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch4cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH4CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH4CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH4CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH4CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH4CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH4CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH4CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH4CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH4CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH4CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH4CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH4CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH4CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH4CFGR1_SPICKSEL_SITP                     DFSDM_CH4CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH4CFGR1_SPICKSEL_FALLING                  DFSDM_CH4CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH4CFGR1_SPICKSEL_RISING                   DFSDM_CH4CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch4cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH4CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH4CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH4CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH4CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH4CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH4CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 4 - 1'b0:  Disabled:Input channel 4 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 4 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH4CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH4CFGR1: SCDEN Bit Offset */
#define DFSDM_CH4CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH4CFGR1: SCDEN Bit Value */
#define DFSDM_CH4CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH4CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch4cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH4CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH4CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH4CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH4CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 4 - 1'b0:  Disabled: Clock absence detector disabled on channel 4 - 1'b1:  ENabled: Clock absence detector enabled on channel 4 */
#define DFSDM_CH4CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH4CFGR1: CKABEN Bit Offset */
#define DFSDM_CH4CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH4CFGR1: CKABEN Bit Value */
#define DFSDM_CH4CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH4CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch4cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH4CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH4CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH4CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH4CFGR1_CHEN                         BIT(7)                                      /*!< Channel 4 enable - 1'b0:  Disabled: Channel 4 disabled - 1'b1:  ENabled: Channel 4 enabled If channel 4 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH4CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH4CFGR1: CHEN Bit Offset */
#define DFSDM_CH4CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH4CFGR1: CHEN Bit Value */
#define DFSDM_CH4CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH4CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch4cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH4CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH4CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH4CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH4CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH4CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH4CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH4CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH4CFGR1: CHINSEL Bit Value */
#define DFSDM_CH4CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH4CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch4cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH4CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH4CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH4CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH4CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH4CFGR1: DATMPX Bit Mask */
#define DFSDM_CH4CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH4CFGR1: DATMPX Bit Offset */
#define DFSDM_CH4CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH4CFGR1: DATMPX Bit Value */
#define DFSDM_CH4CFGR1_DATMPX_EXTERNAL                   DFSDM_CH4CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH4CFGR1_DATMPX_INTERNAL                   DFSDM_CH4CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH4CFGR1_DATMPX_CPU_DMA                    DFSDM_CH4CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH4CFGR1_DATMPX_RESERVED                   DFSDM_CH4CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch4cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH4CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH4CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH4CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH4CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH4CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH4CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH4CFGR1: DATPACK Bit Mask */
#define DFSDM_CH4CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH4CFGR1: DATPACK Bit Offset */
#define DFSDM_CH4CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH4CFGR1: DATPACK Bit Value */
#define DFSDM_CH4CFGR1_DATPACK_STANDARD                  DFSDM_CH4CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH4CFGR1_DATPACK_INTERLEAVED               DFSDM_CH4CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH4CFGR1_DATPACK_DUAL                      DFSDM_CH4CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH4CFGR1_DATPACK_RESERVED                  DFSDM_CH4CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch4cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH4CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH4CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH4CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH4CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH4CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH4CFGR2 Register definition ===== */
#define DFSDM_CH4CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH4CFGR2: DTRBS Bit Mask */
#define DFSDM_CH4CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH4CFGR2: DTRBS Bit Offset */
#define DFSDM_CH4CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH4CFGR2: DTRBS Bit Value */
#define DFSDM_CH4CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH4CFGR2: OF_ST Bit Mask */
#define DFSDM_CH4CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH4CFGR2: OF_ST Bit Offset */
#define DFSDM_CH4CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH4CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH4AWSCDR Register definition ===== */
#define DFSDM_CH4AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH4AWSCDR: SCDT Bit Mask */
#define DFSDM_CH4AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH4AWSCDR: SCDT Bit Offset */
#define DFSDM_CH4AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH4AWSCDR: SCDT Bit Value */
#define DFSDM_CH4AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH4AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH4AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH4AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH4AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH4AWSCDR: BKSCD Bit Value */
#define DFSDM_CH4AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH4AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH4AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH4AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH4AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH4AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH4AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH4AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH4AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH4AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH4AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH4AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH4WDATR Register definition ===== */
#define DFSDM_CH4WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH4DATINR Register definition ===== */
#define DFSDM_CH4DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH4DATINR: INDAT0 Bit Mask */
#define DFSDM_CH4DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH4DATINR: INDAT0 Bit Offset */
#define DFSDM_CH4DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH4DATINR: INDAT0 Bit Value */
#define DFSDM_CH4DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH4DATINR: INDAT1 Bit Mask */
#define DFSDM_CH4DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH4DATINR: INDAT1 Bit Offset */
#define DFSDM_CH4DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH4DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH4DLYR Register definition ===== */
#define DFSDM_CH4DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH4DLYR: PLSSKP Bit Mask */
#define DFSDM_CH4DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH4DLYR: PLSSKP Bit Offset */
#define DFSDM_CH4DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH4DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH5CFGR1 Register definition ===== */
#define DFSDM_CH5CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH5CFGR1: SITP Bit Mask */
#define DFSDM_CH5CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH5CFGR1: SITP Bit Offset */
#define DFSDM_CH5CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH5CFGR1: SITP Bit Value */
#define DFSDM_CH5CFGR1_SITP_RISING                       DFSDM_CH5CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH5CFGR1_SITP_FALLING                      DFSDM_CH5CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH5CFGR1_SITP_R0F1                         DFSDM_CH5CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH5CFGR1_SITP_R1F0                         DFSDM_CH5CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch5cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH5CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH5CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH5CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH5CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH5CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH5CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH5CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH5CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH5CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH5CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH5CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH5CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH5CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH5CFGR1_SPICKSEL_SITP                     DFSDM_CH5CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH5CFGR1_SPICKSEL_FALLING                  DFSDM_CH5CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH5CFGR1_SPICKSEL_RISING                   DFSDM_CH5CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch5cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH5CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH5CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH5CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH5CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH5CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH5CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 5 - 1'b0:  Disabled:Input channel 5 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 5 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH5CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH5CFGR1: SCDEN Bit Offset */
#define DFSDM_CH5CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH5CFGR1: SCDEN Bit Value */
#define DFSDM_CH5CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH5CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch5cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH5CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH5CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH5CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH5CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 5 - 1'b0:  Disabled: Clock absence detector disabled on channel 5 - 1'b1:  ENabled: Clock absence detector enabled on channel 5 */
#define DFSDM_CH5CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH5CFGR1: CKABEN Bit Offset */
#define DFSDM_CH5CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH5CFGR1: CKABEN Bit Value */
#define DFSDM_CH5CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH5CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch5cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH5CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH5CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH5CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH5CFGR1_CHEN                         BIT(7)                                      /*!< Channel 5 enable - 1'b0:  Disabled: Channel 5 disabled - 1'b1:  ENabled: Channel 5 enabled If channel 5 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH5CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH5CFGR1: CHEN Bit Offset */
#define DFSDM_CH5CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH5CFGR1: CHEN Bit Value */
#define DFSDM_CH5CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH5CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch5cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH5CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH5CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH5CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH5CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH5CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH5CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH5CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH5CFGR1: CHINSEL Bit Value */
#define DFSDM_CH5CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH5CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch5cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH5CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH5CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH5CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH5CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH5CFGR1: DATMPX Bit Mask */
#define DFSDM_CH5CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH5CFGR1: DATMPX Bit Offset */
#define DFSDM_CH5CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH5CFGR1: DATMPX Bit Value */
#define DFSDM_CH5CFGR1_DATMPX_EXTERNAL                   DFSDM_CH5CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH5CFGR1_DATMPX_INTERNAL                   DFSDM_CH5CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH5CFGR1_DATMPX_CPU_DMA                    DFSDM_CH5CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH5CFGR1_DATMPX_RESERVED                   DFSDM_CH5CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch5cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH5CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH5CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH5CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH5CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH5CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH5CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH5CFGR1: DATPACK Bit Mask */
#define DFSDM_CH5CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH5CFGR1: DATPACK Bit Offset */
#define DFSDM_CH5CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH5CFGR1: DATPACK Bit Value */
#define DFSDM_CH5CFGR1_DATPACK_STANDARD                  DFSDM_CH5CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH5CFGR1_DATPACK_INTERLEAVED               DFSDM_CH5CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH5CFGR1_DATPACK_DUAL                      DFSDM_CH5CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH5CFGR1_DATPACK_RESERVED                  DFSDM_CH5CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch5cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH5CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH5CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH5CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH5CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH5CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH5CFGR2 Register definition ===== */
#define DFSDM_CH5CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH5CFGR2: DTRBS Bit Mask */
#define DFSDM_CH5CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH5CFGR2: DTRBS Bit Offset */
#define DFSDM_CH5CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH5CFGR2: DTRBS Bit Value */
#define DFSDM_CH5CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH5CFGR2: OF_ST Bit Mask */
#define DFSDM_CH5CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH5CFGR2: OF_ST Bit Offset */
#define DFSDM_CH5CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH5CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH5AWSCDR Register definition ===== */
#define DFSDM_CH5AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH5AWSCDR: SCDT Bit Mask */
#define DFSDM_CH5AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH5AWSCDR: SCDT Bit Offset */
#define DFSDM_CH5AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH5AWSCDR: SCDT Bit Value */
#define DFSDM_CH5AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH5AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH5AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH5AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH5AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH5AWSCDR: BKSCD Bit Value */
#define DFSDM_CH5AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH5AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH5AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH5AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH5AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH5AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH5AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH5AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH5AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH5AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH5AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH5AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH5WDATR Register definition ===== */
#define DFSDM_CH5WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH5DATINR Register definition ===== */
#define DFSDM_CH5DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH5DATINR: INDAT0 Bit Mask */
#define DFSDM_CH5DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH5DATINR: INDAT0 Bit Offset */
#define DFSDM_CH5DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH5DATINR: INDAT0 Bit Value */
#define DFSDM_CH5DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH5DATINR: INDAT1 Bit Mask */
#define DFSDM_CH5DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH5DATINR: INDAT1 Bit Offset */
#define DFSDM_CH5DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH5DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH5DLYR Register definition ===== */
#define DFSDM_CH5DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH5DLYR: PLSSKP Bit Mask */
#define DFSDM_CH5DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH5DLYR: PLSSKP Bit Offset */
#define DFSDM_CH5DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH5DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH6CFGR1 Register definition ===== */
#define DFSDM_CH6CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH6CFGR1: SITP Bit Mask */
#define DFSDM_CH6CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH6CFGR1: SITP Bit Offset */
#define DFSDM_CH6CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH6CFGR1: SITP Bit Value */
#define DFSDM_CH6CFGR1_SITP_RISING                       DFSDM_CH6CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH6CFGR1_SITP_FALLING                      DFSDM_CH6CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH6CFGR1_SITP_R0F1                         DFSDM_CH6CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH6CFGR1_SITP_R1F0                         DFSDM_CH6CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch6cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH6CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH6CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH6CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH6CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH6CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH6CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH6CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH6CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH6CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH6CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH6CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH6CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH6CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH6CFGR1_SPICKSEL_SITP                     DFSDM_CH6CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH6CFGR1_SPICKSEL_FALLING                  DFSDM_CH6CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH6CFGR1_SPICKSEL_RISING                   DFSDM_CH6CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch6cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH6CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH6CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH6CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH6CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH6CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH6CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 6 - 1'b0:  Disabled:Input channel 6 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 6 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH6CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH6CFGR1: SCDEN Bit Offset */
#define DFSDM_CH6CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH6CFGR1: SCDEN Bit Value */
#define DFSDM_CH6CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH6CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch6cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH6CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH6CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH6CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH6CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 6 - 1'b0:  Disabled: Clock absence detector disabled on channel 6 - 1'b1:  ENabled: Clock absence detector enabled on channel 6 */
#define DFSDM_CH6CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH6CFGR1: CKABEN Bit Offset */
#define DFSDM_CH6CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH6CFGR1: CKABEN Bit Value */
#define DFSDM_CH6CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH6CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch6cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH6CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH6CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH6CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH6CFGR1_CHEN                         BIT(7)                                      /*!< Channel 6 enable - 1'b0:  Disabled: Channel 6 disabled - 1'b1:  ENabled: Channel 6 enabled If channel 6 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH6CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH6CFGR1: CHEN Bit Offset */
#define DFSDM_CH6CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH6CFGR1: CHEN Bit Value */
#define DFSDM_CH6CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH6CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch6cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH6CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH6CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH6CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH6CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH6CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH6CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH6CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH6CFGR1: CHINSEL Bit Value */
#define DFSDM_CH6CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH6CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch6cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH6CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH6CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH6CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH6CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH6CFGR1: DATMPX Bit Mask */
#define DFSDM_CH6CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH6CFGR1: DATMPX Bit Offset */
#define DFSDM_CH6CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH6CFGR1: DATMPX Bit Value */
#define DFSDM_CH6CFGR1_DATMPX_EXTERNAL                   DFSDM_CH6CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH6CFGR1_DATMPX_INTERNAL                   DFSDM_CH6CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH6CFGR1_DATMPX_CPU_DMA                    DFSDM_CH6CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH6CFGR1_DATMPX_RESERVED                   DFSDM_CH6CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch6cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH6CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH6CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH6CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH6CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH6CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH6CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH6CFGR1: DATPACK Bit Mask */
#define DFSDM_CH6CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH6CFGR1: DATPACK Bit Offset */
#define DFSDM_CH6CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH6CFGR1: DATPACK Bit Value */
#define DFSDM_CH6CFGR1_DATPACK_STANDARD                  DFSDM_CH6CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH6CFGR1_DATPACK_INTERLEAVED               DFSDM_CH6CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH6CFGR1_DATPACK_DUAL                      DFSDM_CH6CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH6CFGR1_DATPACK_RESERVED                  DFSDM_CH6CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch6cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH6CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH6CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH6CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH6CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH6CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH6CFGR2 Register definition ===== */
#define DFSDM_CH6CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH6CFGR2: DTRBS Bit Mask */
#define DFSDM_CH6CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH6CFGR2: DTRBS Bit Offset */
#define DFSDM_CH6CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH6CFGR2: DTRBS Bit Value */
#define DFSDM_CH6CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH6CFGR2: OF_ST Bit Mask */
#define DFSDM_CH6CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH6CFGR2: OF_ST Bit Offset */
#define DFSDM_CH6CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH6CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH6AWSCDR Register definition ===== */
#define DFSDM_CH6AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH6AWSCDR: SCDT Bit Mask */
#define DFSDM_CH6AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH6AWSCDR: SCDT Bit Offset */
#define DFSDM_CH6AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH6AWSCDR: SCDT Bit Value */
#define DFSDM_CH6AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH6AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH6AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH6AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH6AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH6AWSCDR: BKSCD Bit Value */
#define DFSDM_CH6AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH6AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH6AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH6AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH6AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH6AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH6AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH6AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH6AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH6AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH6AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH6AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH6WDATR Register definition ===== */
#define DFSDM_CH6WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH6DATINR Register definition ===== */
#define DFSDM_CH6DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH6DATINR: INDAT0 Bit Mask */
#define DFSDM_CH6DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH6DATINR: INDAT0 Bit Offset */
#define DFSDM_CH6DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH6DATINR: INDAT0 Bit Value */
#define DFSDM_CH6DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH6DATINR: INDAT1 Bit Mask */
#define DFSDM_CH6DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH6DATINR: INDAT1 Bit Offset */
#define DFSDM_CH6DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH6DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH6DLYR Register definition ===== */
#define DFSDM_CH6DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH6DLYR: PLSSKP Bit Mask */
#define DFSDM_CH6DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH6DLYR: PLSSKP Bit Offset */
#define DFSDM_CH6DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH6DLYR: PLSSKP Bit Value */

 /* ===== DFSDM CH7CFGR1 Register definition ===== */
#define DFSDM_CH7CFGR1_SITP_MASK                    BITS(0,1)                                   /*!< DFSDM CH7CFGR1: SITP Bit Mask */
#define DFSDM_CH7CFGR1_SITP_OFS                     0U                                          /*!< DFSDM CH7CFGR1: SITP Bit Offset */
#define DFSDM_CH7CFGR1_SITP(regval)                 (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH7CFGR1: SITP Bit Value */
#define DFSDM_CH7CFGR1_SITP_RISING                       DFSDM_CH7CFGR1_SITP(0)                                              /*!< RISING */
#define DFSDM_CH7CFGR1_SITP_FALLING                      DFSDM_CH7CFGR1_SITP(1)                                              /*!< FALLING */
#define DFSDM_CH7CFGR1_SITP_R0F1                         DFSDM_CH7CFGR1_SITP(2)                                              /*!< R0F1 */
#define DFSDM_CH7CFGR1_SITP_R1F0                         DFSDM_CH7CFGR1_SITP(3)                                              /*!< R1F0 */

/**
  * @brief Check the DFSDM ch7cfgr1 sitp bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sitp bits.
  * @retval 1 This is a valid sitp bits.
  */
#define IS_DFSDM_CH7CFGR1_SITP(regval)                   (\
                                             ((regval) == DFSDM_CH7CFGR1_SITP_RISING              ) || \
                                             ((regval) == DFSDM_CH7CFGR1_SITP_FALLING             ) || \
                                             ((regval) == DFSDM_CH7CFGR1_SITP_R0F1                ) || \
                                             ((regval) == DFSDM_CH7CFGR1_SITP_R1F0                )  \
                                                 )

#define DFSDM_CH7CFGR1_SPICKSEL_MASK                BITS(2,3)                                   /*!< DFSDM CH7CFGR1: SPICKSEL Bit Mask */
#define DFSDM_CH7CFGR1_SPICKSEL_OFS                 2U                                          /*!< DFSDM CH7CFGR1: SPICKSEL Bit Offset */
#define DFSDM_CH7CFGR1_SPICKSEL(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< DFSDM CH7CFGR1: SPICKSEL Bit Value */
#define DFSDM_CH7CFGR1_SPICKSEL_EXTERNAL                 DFSDM_CH7CFGR1_SPICKSEL(0)                                              /*!< EXTERNAL */
#define DFSDM_CH7CFGR1_SPICKSEL_SITP                     DFSDM_CH7CFGR1_SPICKSEL(1)                                              /*!< SITP */
#define DFSDM_CH7CFGR1_SPICKSEL_FALLING                  DFSDM_CH7CFGR1_SPICKSEL(2)                                              /*!< FALLING */
#define DFSDM_CH7CFGR1_SPICKSEL_RISING                   DFSDM_CH7CFGR1_SPICKSEL(3)                                              /*!< RISING */

/**
  * @brief Check the DFSDM ch7cfgr1 spicksel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid spicksel bits.
  * @retval 1 This is a valid spicksel bits.
  */
#define IS_DFSDM_CH7CFGR1_SPICKSEL(regval)               (\
                                         ((regval) == DFSDM_CH7CFGR1_SPICKSEL_EXTERNAL            ) || \
                                         ((regval) == DFSDM_CH7CFGR1_SPICKSEL_SITP                ) || \
                                         ((regval) == DFSDM_CH7CFGR1_SPICKSEL_FALLING             ) || \
                                         ((regval) == DFSDM_CH7CFGR1_SPICKSEL_RISING              )  \
                                                 )

#define DFSDM_CH7CFGR1_SCDEN                        BIT(5)                                      /*!< Short-circuit detector enable on channel 7 - 1'b0:  Disabled:Input channel 7 will not be guarded by the short-circuit detector - 1'b1:  ENabled:Input channel 7 will be continuously guarded by the short-circuit detector */
#define DFSDM_CH7CFGR1_SCDEN_OFS                    5U                                          /*!< DFSDM CH7CFGR1: SCDEN Bit Offset */
#define DFSDM_CH7CFGR1_SCDEN_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM CH7CFGR1: SCDEN Bit Value */
#define DFSDM_CH7CFGR1_SCDEN_DISABLED                    0x0UL                                            /*!< DISABLED */
#define DFSDM_CH7CFGR1_SCDEN_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch7cfgr1 scden bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scden bit.
  * @retval 1 This is a valid scden bit.
  */
#define IS_DFSDM_CH7CFGR1_SCDEN(regval)                  (\
                                            ((regval) == DFSDM_CH7CFGR1_SCDEN_DISABLED            ) || \
                                            ((regval) == DFSDM_CH7CFGR1_SCDEN_ENABLED             )  \
                                                 )

#define DFSDM_CH7CFGR1_CKABEN                       BIT(6)                                      /*!< Clock absence detector enable on channel 7 - 1'b0:  Disabled: Clock absence detector disabled on channel 7 - 1'b1:  ENabled: Clock absence detector enabled on channel 7 */
#define DFSDM_CH7CFGR1_CKABEN_OFS                   6U                                          /*!< DFSDM CH7CFGR1: CKABEN Bit Offset */
#define DFSDM_CH7CFGR1_CKABEN_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM CH7CFGR1: CKABEN Bit Value */
#define DFSDM_CH7CFGR1_CKABEN_DISABLED                   0x0UL                                            /*!< DISABLED */
#define DFSDM_CH7CFGR1_CKABEN_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch7cfgr1 ckaben bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckaben bit.
  * @retval 1 This is a valid ckaben bit.
  */
#define IS_DFSDM_CH7CFGR1_CKABEN(regval)                 (\
                                           ((regval) == DFSDM_CH7CFGR1_CKABEN_DISABLED            ) || \
                                           ((regval) == DFSDM_CH7CFGR1_CKABEN_ENABLED             )  \
                                                 )

#define DFSDM_CH7CFGR1_CHEN                         BIT(7)                                      /*!< Channel 7 enable - 1'b0:  Disabled: Channel 7 disabled - 1'b1:  ENabled: Channel 7 enabled If channel 7 is enabled, then serial data receiving is started according to the given channel setting. */
#define DFSDM_CH7CFGR1_CHEN_OFS                     7U                                          /*!< DFSDM CH7CFGR1: CHEN Bit Offset */
#define DFSDM_CH7CFGR1_CHEN_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< DFSDM CH7CFGR1: CHEN Bit Value */
#define DFSDM_CH7CFGR1_CHEN_DISABLED                     0x0UL                                            /*!< DISABLED */
#define DFSDM_CH7CFGR1_CHEN_ENABLED                      BIT(7)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch7cfgr1 chen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chen bit.
  * @retval 1 This is a valid chen bit.
  */
#define IS_DFSDM_CH7CFGR1_CHEN(regval)                   (\
                                             ((regval) == DFSDM_CH7CFGR1_CHEN_DISABLED            ) || \
                                             ((regval) == DFSDM_CH7CFGR1_CHEN_ENABLED             )  \
                                                 )

#define DFSDM_CH7CFGR1_CHINSEL                      BIT(8)                                      /*!< Channel inputs selection - 1'b0:  Disabled: Channel inputs are taken from pins of the same channel y. - 1'b1:  ENabled: Channel inputs are taken from pins of the following channel (channel (y+1) modulo 8). This value can be modified only when CHEN=0 (in DFSDM_CHyCFGR1 register). */
#define DFSDM_CH7CFGR1_CHINSEL_OFS                  8U                                          /*!< DFSDM CH7CFGR1: CHINSEL Bit Offset */
#define DFSDM_CH7CFGR1_CHINSEL_VAL(regval)              (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH7CFGR1: CHINSEL Bit Value */
#define DFSDM_CH7CFGR1_CHINSEL_DISABLED                  0x0UL                                            /*!< DISABLED */
#define DFSDM_CH7CFGR1_CHINSEL_ENABLED                   BIT(8)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM ch7cfgr1 chinsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid chinsel bit.
  * @retval 1 This is a valid chinsel bit.
  */
#define IS_DFSDM_CH7CFGR1_CHINSEL(regval)                (\
                                          ((regval) == DFSDM_CH7CFGR1_CHINSEL_DISABLED            ) || \
                                          ((regval) == DFSDM_CH7CFGR1_CHINSEL_ENABLED             )  \
                                                 )

#define DFSDM_CH7CFGR1_DATMPX_MASK                  BITS(12,13)                                   /*!< DFSDM CH7CFGR1: DATMPX Bit Mask */
#define DFSDM_CH7CFGR1_DATMPX_OFS                   12U                                          /*!< DFSDM CH7CFGR1: DATMPX Bit Offset */
#define DFSDM_CH7CFGR1_DATMPX(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH7CFGR1: DATMPX Bit Value */
#define DFSDM_CH7CFGR1_DATMPX_EXTERNAL                   DFSDM_CH7CFGR1_DATMPX(0)                                              /*!< EXTERNAL */
#define DFSDM_CH7CFGR1_DATMPX_INTERNAL                   DFSDM_CH7CFGR1_DATMPX(1)                                              /*!< INTERNAL */
#define DFSDM_CH7CFGR1_DATMPX_CPU_DMA                    DFSDM_CH7CFGR1_DATMPX(2)                                              /*!< CPU_DMA */
#define DFSDM_CH7CFGR1_DATMPX_RESERVED                   DFSDM_CH7CFGR1_DATMPX(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch7cfgr1 datmpx bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datmpx bits.
  * @retval 1 This is a valid datmpx bits.
  */
#define IS_DFSDM_CH7CFGR1_DATMPX(regval)                 (\
                                           ((regval) == DFSDM_CH7CFGR1_DATMPX_EXTERNAL            ) || \
                                           ((regval) == DFSDM_CH7CFGR1_DATMPX_INTERNAL            ) || \
                                           ((regval) == DFSDM_CH7CFGR1_DATMPX_CPU_DMA             ) || \
                                           ((regval) == DFSDM_CH7CFGR1_DATMPX_RESERVED            )  \
                                                 )

#define DFSDM_CH7CFGR1_DATPACK_MASK                 BITS(14,15)                                   /*!< DFSDM CH7CFGR1: DATPACK Bit Mask */
#define DFSDM_CH7CFGR1_DATPACK_OFS                  14U                                          /*!< DFSDM CH7CFGR1: DATPACK Bit Offset */
#define DFSDM_CH7CFGR1_DATPACK(regval)              (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< DFSDM CH7CFGR1: DATPACK Bit Value */
#define DFSDM_CH7CFGR1_DATPACK_STANDARD                  DFSDM_CH7CFGR1_DATPACK(0)                                              /*!< STANDARD */
#define DFSDM_CH7CFGR1_DATPACK_INTERLEAVED               DFSDM_CH7CFGR1_DATPACK(1)                                              /*!< INTERLEAVED */
#define DFSDM_CH7CFGR1_DATPACK_DUAL                      DFSDM_CH7CFGR1_DATPACK(2)                                              /*!< DUAL */
#define DFSDM_CH7CFGR1_DATPACK_RESERVED                  DFSDM_CH7CFGR1_DATPACK(3)                                              /*!< RESERVED */

/**
  * @brief Check the DFSDM ch7cfgr1 datpack bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datpack bits.
  * @retval 1 This is a valid datpack bits.
  */
#define IS_DFSDM_CH7CFGR1_DATPACK(regval)                (\
                                          ((regval) == DFSDM_CH7CFGR1_DATPACK_STANDARD            ) || \
                                          ((regval) == DFSDM_CH7CFGR1_DATPACK_INTERLEAVED         ) || \
                                          ((regval) == DFSDM_CH7CFGR1_DATPACK_DUAL                ) || \
                                          ((regval) == DFSDM_CH7CFGR1_DATPACK_RESERVED            )  \
                                                 )

 /* ===== DFSDM CH7CFGR2 Register definition ===== */
#define DFSDM_CH7CFGR2_DTRBS_MASK                   BITS(3,7)                                   /*!< DFSDM CH7CFGR2: DTRBS Bit Mask */
#define DFSDM_CH7CFGR2_DTRBS_OFS                    3U                                          /*!< DFSDM CH7CFGR2: DTRBS Bit Offset */
#define DFSDM_CH7CFGR2_DTRBS(regval)                (BITS(3,7) & ((uint32_t)(regval) << 3))        /*!< DFSDM CH7CFGR2: DTRBS Bit Value */
#define DFSDM_CH7CFGR2_OF_ST_MASK                   BITS(8,31)                                   /*!< DFSDM CH7CFGR2: OF_ST Bit Mask */
#define DFSDM_CH7CFGR2_OF_ST_OFS                    8U                                          /*!< DFSDM CH7CFGR2: OF_ST Bit Offset */
#define DFSDM_CH7CFGR2_OF_ST(regval)                (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM CH7CFGR2: OF_ST Bit Value */

 /* ===== DFSDM CH7AWSCDR Register definition ===== */
#define DFSDM_CH7AWSCDR_SCDT_MASK                    BITS(0,7)                                   /*!< DFSDM CH7AWSCDR: SCDT Bit Mask */
#define DFSDM_CH7AWSCDR_SCDT_OFS                     0U                                          /*!< DFSDM CH7AWSCDR: SCDT Bit Offset */
#define DFSDM_CH7AWSCDR_SCDT(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH7AWSCDR: SCDT Bit Value */
#define DFSDM_CH7AWSCDR_BKSCD_MASK                   BITS(12,15)                                   /*!< DFSDM CH7AWSCDR: BKSCD Bit Mask */
#define DFSDM_CH7AWSCDR_BKSCD_OFS                    12U                                          /*!< DFSDM CH7AWSCDR: BKSCD Bit Offset */
#define DFSDM_CH7AWSCDR_BKSCD(regval)                (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DFSDM CH7AWSCDR: BKSCD Bit Value */
#define DFSDM_CH7AWSCDR_AWFOSR_MASK                  BITS(16,20)                                   /*!< DFSDM CH7AWSCDR: AWFOSR Bit Mask */
#define DFSDM_CH7AWSCDR_AWFOSR_OFS                   16U                                          /*!< DFSDM CH7AWSCDR: AWFOSR Bit Offset */
#define DFSDM_CH7AWSCDR_AWFOSR(regval)               (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH7AWSCDR: AWFOSR Bit Value */
#define DFSDM_CH7AWSCDR_AWFORD_MASK                  BITS(22,23)                                   /*!< DFSDM CH7AWSCDR: AWFORD Bit Mask */
#define DFSDM_CH7AWSCDR_AWFORD_OFS                   22U                                          /*!< DFSDM CH7AWSCDR: AWFORD Bit Offset */
#define DFSDM_CH7AWSCDR_AWFORD(regval)               (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< DFSDM CH7AWSCDR: AWFORD Bit Value */

 /* ===== DFSDM CH7WDATR Register definition ===== */
#define DFSDM_CH7WDATR_WDATA                        BITS(0,15)

 /* ===== DFSDM CH7DATINR Register definition ===== */
#define DFSDM_CH7DATINR_INDAT0_MASK                  BITS(0,15)                                   /*!< DFSDM CH7DATINR: INDAT0 Bit Mask */
#define DFSDM_CH7DATINR_INDAT0_OFS                   0U                                          /*!< DFSDM CH7DATINR: INDAT0 Bit Offset */
#define DFSDM_CH7DATINR_INDAT0(regval)               (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH7DATINR: INDAT0 Bit Value */
#define DFSDM_CH7DATINR_INDAT1_MASK                  BITS(16,31)                                   /*!< DFSDM CH7DATINR: INDAT1 Bit Mask */
#define DFSDM_CH7DATINR_INDAT1_OFS                   16U                                          /*!< DFSDM CH7DATINR: INDAT1 Bit Offset */
#define DFSDM_CH7DATINR_INDAT1(regval)               (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DFSDM CH7DATINR: INDAT1 Bit Value */

 /* ===== DFSDM CH7DLYR Register definition ===== */
#define DFSDM_CH7DLYR_PLSSKP_MASK                  BITS(0,5)                                   /*!< DFSDM CH7DLYR: PLSSKP Bit Mask */
#define DFSDM_CH7DLYR_PLSSKP_OFS                   0U                                          /*!< DFSDM CH7DLYR: PLSSKP Bit Offset */
#define DFSDM_CH7DLYR_PLSSKP(regval)               (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DFSDM CH7DLYR: PLSSKP Bit Value */

 /* ===== DFSDM FLT0CR1 Register definition ===== */
#define DFSDM_FLT0CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT0 enable - 1'b0:  Disabled: DFSDM_FLT0 is disabled. All conversions of given DFSDM_FLT0 are stopped immediately and  all DFSDM_FLT0 functions are stopped. - 1'b1:  enabled: DFSDM_FLT0 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT0 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT0ISR is set to the reset state ¨Cregister DFSDM_FLT0AWSR is set to the reset state */
#define DFSDM_FLT0CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT0CR1: DFEN Bit Offset */
#define DFSDM_FLT0CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0CR1: DFEN Bit Value */
#define DFSDM_FLT0CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT0CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT0CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT0CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT0CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT0CR1: JSWSTART Bit Offset */
#define DFSDM_FLT0CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT0CR1: JSWSTART Bit Value */
#define DFSDM_FLT0CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT0CR1). */
#define DFSDM_FLT0CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT0CR1: JSYNC Bit Offset */
#define DFSDM_FLT0CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT0CR1: JSYNC Bit Value */
#define DFSDM_FLT0CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT0CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT0CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT0CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT0CR1: JSCAN Bit Offset */
#define DFSDM_FLT0CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT0CR1: JSCAN Bit Value */
#define DFSDM_FLT0CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT0CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT0CR1). */
#define DFSDM_FLT0CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT0CR1: JDMAEN Bit Offset */
#define DFSDM_FLT0CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT0CR1: JDMAEN Bit Value */
#define DFSDM_FLT0CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT0CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT0CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT0CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT0CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT0CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT0CR1: JEXTSEL Bit Value */
#define DFSDM_FLT0CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT0CR1: JEXTEN Bit Mask */
#define DFSDM_FLT0CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT0CR1: JEXTEN Bit Offset */
#define DFSDM_FLT0CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT0CR1: JEXTEN Bit Value */
#define DFSDM_FLT0CR1_JEXTEN_TRIGGER                    DFSDM_FLT0CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT0CR1_JEXTEN_RISING                     DFSDM_FLT0CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT0CR1_JEXTEN_FALLING                    DFSDM_FLT0CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT0CR1_JEXTEN_BOTH                       DFSDM_FLT0CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt0cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT0CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT0CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT0CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT0CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT0CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT0CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT0CR1: RSWSTART Bit Offset */
#define DFSDM_FLT0CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT0CR1: RSWSTART Bit Value */
#define DFSDM_FLT0CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT0CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT0CR1: RCONT Bit Offset */
#define DFSDM_FLT0CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT0CR1: RCONT Bit Value */
#define DFSDM_FLT0CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT0CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT0CR1). */
#define DFSDM_FLT0CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT0CR1: RSYNC Bit Offset */
#define DFSDM_FLT0CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT0CR1: RSYNC Bit Value */
#define DFSDM_FLT0CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT0CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT0CR1). */
#define DFSDM_FLT0CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT0CR1: RDMAEN Bit Offset */
#define DFSDM_FLT0CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT0CR1: RDMAEN Bit Value */
#define DFSDM_FLT0CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT0CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT0CR1: RCH Bit Mask */
#define DFSDM_FLT0CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT0CR1: RCH Bit Offset */
#define DFSDM_FLT0CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT0CR1: RCH Bit Value */
#define DFSDM_FLT0CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT0CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT0CR1: FAST Bit Offset */
#define DFSDM_FLT0CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT0CR1: FAST Bit Value */
#define DFSDM_FLT0CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT0CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT0CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT0CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT0CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT0CR1: AWFSEL Bit Offset */
#define DFSDM_FLT0CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT0CR1: AWFSEL Bit Value */
#define DFSDM_FLT0CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT0CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT0CR2 Register definition ===== */
#define DFSDM_FLT0CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT0CR2: JEOCIE Bit Offset */
#define DFSDM_FLT0CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0CR2: JEOCIE Bit Value */
#define DFSDM_FLT0CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT0CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT0CR2: REOCIE Bit Offset */
#define DFSDM_FLT0CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT0CR2: REOCIE Bit Value */
#define DFSDM_FLT0CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT0CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT0CR2: JOVRIE Bit Offset */
#define DFSDM_FLT0CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT0CR2: JOVRIE Bit Value */
#define DFSDM_FLT0CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT0CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT0CR2: ROVRIE Bit Offset */
#define DFSDM_FLT0CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT0CR2: ROVRIE Bit Value */
#define DFSDM_FLT0CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT0CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT0CR2: AWDIE Bit Offset */
#define DFSDM_FLT0CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT0CR2: AWDIE Bit Value */
#define DFSDM_FLT0CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT0CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_SCDIE                        BIT(5)                                      /*!< Short-circuit detector interrupt enable - 1'b0:  Disabled: short-circuit detector interrupt is disabled - 1'b1:  enabled: short-circuit detector interrupt is enabled Please see the explanation of SCDF[7:0] in DFSDM_FLT0ISR. */
#define DFSDM_FLT0CR2_SCDIE_OFS                    5U                                          /*!< DFSDM FLT0CR2: SCDIE Bit Offset */
#define DFSDM_FLT0CR2_SCDIE_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT0CR2: SCDIE Bit Value */
#define DFSDM_FLT0CR2_SCDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_SCDIE_ENABLED                     BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 scdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scdie bit.
  * @retval 1 This is a valid scdie bit.
  */
#define IS_DFSDM_FLT0CR2_SCDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT0CR2_SCDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT0CR2_SCDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_CKABIE                       BIT(6)                                      /*!< Clock absence interrupt enable - 1'b0:  Disabled: Detection of channel input clock absence interrupt is disabled - 1'b1:  enabled: Detection of channel input clock absence interrupt is enabled Please see the explanation of CKABF[7:0] in DFSDM_FLTxISR. */
#define DFSDM_FLT0CR2_CKABIE_OFS                   6U                                          /*!< DFSDM FLT0CR2: CKABIE Bit Offset */
#define DFSDM_FLT0CR2_CKABIE_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< DFSDM FLT0CR2: CKABIE Bit Value */
#define DFSDM_FLT0CR2_CKABIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT0CR2_CKABIE_ENABLED                    BIT(6)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt0cr2 ckabie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ckabie bit.
  * @retval 1 This is a valid ckabie bit.
  */
#define IS_DFSDM_FLT0CR2_CKABIE(regval)                 (\
                                           ((regval) == DFSDM_FLT0CR2_CKABIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT0CR2_CKABIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT0CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT0CR2: AWDCH Bit Mask */
#define DFSDM_FLT0CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT0CR2: AWDCH Bit Offset */
#define DFSDM_FLT0CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT0CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT0ISR Register definition ===== */
#define DFSDM_FLT0ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT0JDATAR. */
#define DFSDM_FLT0ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT0RDATAR. */
#define DFSDM_FLT0ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT0ICR register. */
#define DFSDM_FLT0ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT0ICR register. */
#define DFSDM_FLT0ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT0AWLTR or DFSDM_FLT0AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT0AWSR register (by writing 1 into the clear bits in  DFSDM_FLT0AWCFR register). */
#define DFSDM_FLT0ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT0ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */
#define DFSDM_FLT0ISR_CKABF                        BITS(16,23)
#define DFSDM_FLT0ISR_SCDF                         BITS(24,31)

 /* ===== DFSDM FLT0ICR Register definition ===== */
#define DFSDM_FLT0ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT0ISR register */
#define DFSDM_FLT0ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT0ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT0ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT0ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT0ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT0ISR register */
#define DFSDM_FLT0ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT0ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT0ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT0ICR: CLRROVRF Bit Value */
#define DFSDM_FLT0ICR_CLRCKABF_MASK                BITS(16,23)                                   /*!< DFSDM FLT0ICR: CLRCKABF Bit Mask */
#define DFSDM_FLT0ICR_CLRCKABF_OFS                 16U                                          /*!< DFSDM FLT0ICR: CLRCKABF Bit Offset */
#define DFSDM_FLT0ICR_CLRCKABF(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT0ICR: CLRCKABF Bit Value */
#define DFSDM_FLT0ICR_CLRSCDF_MASK                 BITS(24,31)                                   /*!< DFSDM FLT0ICR: CLRSCDF Bit Mask */
#define DFSDM_FLT0ICR_CLRSCDF_OFS                  24U                                          /*!< DFSDM FLT0ICR: CLRSCDF Bit Offset */
#define DFSDM_FLT0ICR_CLRSCDF(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT0ICR: CLRSCDF Bit Value */

 /* ===== DFSDM FLT0JCHGR Register definition ===== */
#define DFSDM_FLT0JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT0JCHGR: JCHG Bit Mask */
#define DFSDM_FLT0JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT0JCHGR: JCHG Bit Offset */
#define DFSDM_FLT0JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT0FCR Register definition ===== */
#define DFSDM_FLT0FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT0FCR: IOSR Bit Mask */
#define DFSDM_FLT0FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT0FCR: IOSR Bit Offset */
#define DFSDM_FLT0FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0FCR: IOSR Bit Value */
#define DFSDM_FLT0FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT0FCR: FOSR Bit Mask */
#define DFSDM_FLT0FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT0FCR: FOSR Bit Offset */
#define DFSDM_FLT0FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT0FCR: FOSR Bit Value */
#define DFSDM_FLT0FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT0FCR: FORD Bit Mask */
#define DFSDM_FLT0FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT0FCR: FORD Bit Offset */
#define DFSDM_FLT0FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT0FCR: FORD Bit Value */

 /* ===== DFSDM FLT0JDATAR Register definition ===== */
#define DFSDM_FLT0JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT0JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT0RDATAR Register definition ===== */
#define DFSDM_FLT0RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT0RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT0RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT0AWHTR Register definition ===== */
#define DFSDM_FLT0AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT0AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT0AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT0AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT0AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0AWHTR: BKAWH Bit Value */
#define DFSDM_FLT0AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT0AWHTR: AWHT Bit Mask */
#define DFSDM_FLT0AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT0AWHTR: AWHT Bit Offset */
#define DFSDM_FLT0AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT0AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT0AWLTR Register definition ===== */
#define DFSDM_FLT0AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT0AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT0AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT0AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT0AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0AWLTR: BKAWL Bit Value */
#define DFSDM_FLT0AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT0AWLTR: AWLT Bit Mask */
#define DFSDM_FLT0AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT0AWLTR: AWLT Bit Offset */
#define DFSDM_FLT0AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT0AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT0AWSR Register definition ===== */
#define DFSDM_FLT0AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT0AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT0AWCFR Register definition ===== */
#define DFSDM_FLT0AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT0AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT0AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT0AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT0AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT0AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT0AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT0AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT0AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT0AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT0AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT0AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT0EXMAX Register definition ===== */
#define DFSDM_FLT0EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT0EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT0EXMIN Register definition ===== */
#define DFSDM_FLT0EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT0EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT0CNVTIMR Register definition ===== */
#define DFSDM_FLT0CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM FLT1CR1 Register definition ===== */
#define DFSDM_FLT1CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT1 enable - 1'b0:  Disabled: DFSDM_FLT1 is disabled. All conversions of given DFSDM_FLT1 are stopped immediately and  all DFSDM_FLT1 functions are stopped. - 1'b1:  enabled: DFSDM_FLT1 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT1 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT1ISR is set to the reset state ¨Cregister DFSDM_FLT1AWSR is set to the reset state */
#define DFSDM_FLT1CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT1CR1: DFEN Bit Offset */
#define DFSDM_FLT1CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1CR1: DFEN Bit Value */
#define DFSDM_FLT1CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT1CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT1CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT1CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT1CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT1CR1: JSWSTART Bit Offset */
#define DFSDM_FLT1CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT1CR1: JSWSTART Bit Value */
#define DFSDM_FLT1CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT1CR1). */
#define DFSDM_FLT1CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT1CR1: JSYNC Bit Offset */
#define DFSDM_FLT1CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT1CR1: JSYNC Bit Value */
#define DFSDM_FLT1CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT1CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT1CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT1CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT1CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT1CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT1CR1: JSCAN Bit Offset */
#define DFSDM_FLT1CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT1CR1: JSCAN Bit Value */
#define DFSDM_FLT1CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT1CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT1CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT1CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT1CR1). */
#define DFSDM_FLT1CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT1CR1: JDMAEN Bit Offset */
#define DFSDM_FLT1CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT1CR1: JDMAEN Bit Value */
#define DFSDM_FLT1CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT1CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT1CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT1CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT1CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT1CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT1CR1: JEXTSEL Bit Value */
#define DFSDM_FLT1CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT1CR1: JEXTEN Bit Mask */
#define DFSDM_FLT1CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT1CR1: JEXTEN Bit Offset */
#define DFSDM_FLT1CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT1CR1: JEXTEN Bit Value */
#define DFSDM_FLT1CR1_JEXTEN_TRIGGER                    DFSDM_FLT1CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT1CR1_JEXTEN_RISING                     DFSDM_FLT1CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT1CR1_JEXTEN_FALLING                    DFSDM_FLT1CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT1CR1_JEXTEN_BOTH                       DFSDM_FLT1CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt1cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT1CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT1CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT1CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT1CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT1CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT1CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT1CR1: RSWSTART Bit Offset */
#define DFSDM_FLT1CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT1CR1: RSWSTART Bit Value */
#define DFSDM_FLT1CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT1CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT1CR1: RCONT Bit Offset */
#define DFSDM_FLT1CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT1CR1: RCONT Bit Value */
#define DFSDM_FLT1CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT1CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT1CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT1CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT1CR1). */
#define DFSDM_FLT1CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT1CR1: RSYNC Bit Offset */
#define DFSDM_FLT1CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT1CR1: RSYNC Bit Value */
#define DFSDM_FLT1CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT1CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT1CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT1CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT1CR1). */
#define DFSDM_FLT1CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT1CR1: RDMAEN Bit Offset */
#define DFSDM_FLT1CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT1CR1: RDMAEN Bit Value */
#define DFSDM_FLT1CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT1CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT1CR1: RCH Bit Mask */
#define DFSDM_FLT1CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT1CR1: RCH Bit Offset */
#define DFSDM_FLT1CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT1CR1: RCH Bit Value */
#define DFSDM_FLT1CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT1CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT1CR1: FAST Bit Offset */
#define DFSDM_FLT1CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT1CR1: FAST Bit Value */
#define DFSDM_FLT1CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT1CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT1CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT1CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT1CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT1CR1: AWFSEL Bit Offset */
#define DFSDM_FLT1CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT1CR1: AWFSEL Bit Value */
#define DFSDM_FLT1CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT1CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT1CR2 Register definition ===== */
#define DFSDM_FLT1CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT1ISR. */
#define DFSDM_FLT1CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT1CR2: JEOCIE Bit Offset */
#define DFSDM_FLT1CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1CR2: JEOCIE Bit Value */
#define DFSDM_FLT1CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT1CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT1ISR. */
#define DFSDM_FLT1CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT1CR2: REOCIE Bit Offset */
#define DFSDM_FLT1CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT1CR2: REOCIE Bit Value */
#define DFSDM_FLT1CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT1CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT1ISR. */
#define DFSDM_FLT1CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT1CR2: JOVRIE Bit Offset */
#define DFSDM_FLT1CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT1CR2: JOVRIE Bit Value */
#define DFSDM_FLT1CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT1CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT1ISR. */
#define DFSDM_FLT1CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT1CR2: ROVRIE Bit Offset */
#define DFSDM_FLT1CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT1CR2: ROVRIE Bit Value */
#define DFSDM_FLT1CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT1CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT1CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT1CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT1ISR. */
#define DFSDM_FLT1CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT1CR2: AWDIE Bit Offset */
#define DFSDM_FLT1CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT1CR2: AWDIE Bit Value */
#define DFSDM_FLT1CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT1CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt1cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT1CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT1CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT1CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT1CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT1CR2: AWDCH Bit Mask */
#define DFSDM_FLT1CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT1CR2: AWDCH Bit Offset */
#define DFSDM_FLT1CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT1CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT1ISR Register definition ===== */
#define DFSDM_FLT1ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT1JDATAR. */
#define DFSDM_FLT1ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT1RDATAR. */
#define DFSDM_FLT1ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT1ICR register. */
#define DFSDM_FLT1ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT1ICR register. */
#define DFSDM_FLT1ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT1AWLTR or DFSDM_FLT1AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT1AWSR register (by writing 1 into the clear bits in  DFSDM_FLT1AWCFR register). */
#define DFSDM_FLT1ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT1ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */

 /* ===== DFSDM FLT1ICR Register definition ===== */
#define DFSDM_FLT1ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT1ISR register */
#define DFSDM_FLT1ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT1ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT1ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT1ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT1ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT1ISR register */
#define DFSDM_FLT1ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT1ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT1ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT1ICR: CLRROVRF Bit Value */

 /* ===== DFSDM FLT1JCHGR Register definition ===== */
#define DFSDM_FLT1JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT1JCHGR: JCHG Bit Mask */
#define DFSDM_FLT1JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT1JCHGR: JCHG Bit Offset */
#define DFSDM_FLT1JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT1FCR Register definition ===== */
#define DFSDM_FLT1FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT1FCR: IOSR Bit Mask */
#define DFSDM_FLT1FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT1FCR: IOSR Bit Offset */
#define DFSDM_FLT1FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1FCR: IOSR Bit Value */
#define DFSDM_FLT1FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT1FCR: FOSR Bit Mask */
#define DFSDM_FLT1FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT1FCR: FOSR Bit Offset */
#define DFSDM_FLT1FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT1FCR: FOSR Bit Value */
#define DFSDM_FLT1FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT1FCR: FORD Bit Mask */
#define DFSDM_FLT1FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT1FCR: FORD Bit Offset */
#define DFSDM_FLT1FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT1FCR: FORD Bit Value */

 /* ===== DFSDM FLT1JDATAR Register definition ===== */
#define DFSDM_FLT1JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT1JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT1RDATAR Register definition ===== */
#define DFSDM_FLT1RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT1RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT1RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT1AWHTR Register definition ===== */
#define DFSDM_FLT1AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT1AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT1AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT1AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT1AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1AWHTR: BKAWH Bit Value */
#define DFSDM_FLT1AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT1AWHTR: AWHT Bit Mask */
#define DFSDM_FLT1AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT1AWHTR: AWHT Bit Offset */
#define DFSDM_FLT1AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT1AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT1AWLTR Register definition ===== */
#define DFSDM_FLT1AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT1AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT1AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT1AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT1AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1AWLTR: BKAWL Bit Value */
#define DFSDM_FLT1AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT1AWLTR: AWLT Bit Mask */
#define DFSDM_FLT1AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT1AWLTR: AWLT Bit Offset */
#define DFSDM_FLT1AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT1AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT1AWSR Register definition ===== */
#define DFSDM_FLT1AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT1AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT1AWCFR Register definition ===== */
#define DFSDM_FLT1AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT1AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT1AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT1AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT1AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT1AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT1AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT1AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT1AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT1AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT1AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT1AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT1EXMAX Register definition ===== */
#define DFSDM_FLT1EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT1EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT1EXMIN Register definition ===== */
#define DFSDM_FLT1EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT1EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT1CNVTIMR Register definition ===== */
#define DFSDM_FLT1CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM FLT2CR1 Register definition ===== */
#define DFSDM_FLT2CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT2 enable - 1'b0:  Disabled: DFSDM_FLT2 is disabled. All conversions of given DFSDM_FLT2 are stopped immediately and  all DFSDM_FLT2 functions are stopped. - 1'b1:  enabled: DFSDM_FLT2 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT2 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT2ISR is set to the reset state ¨Cregister DFSDM_FLT2AWSR is set to the reset state */
#define DFSDM_FLT2CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT2CR1: DFEN Bit Offset */
#define DFSDM_FLT2CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2CR1: DFEN Bit Value */
#define DFSDM_FLT2CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT2CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT2CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT2CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT2CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT2CR1: JSWSTART Bit Offset */
#define DFSDM_FLT2CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT2CR1: JSWSTART Bit Value */
#define DFSDM_FLT2CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT2CR1). */
#define DFSDM_FLT2CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT2CR1: JSYNC Bit Offset */
#define DFSDM_FLT2CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT2CR1: JSYNC Bit Value */
#define DFSDM_FLT2CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT2CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT2CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT2CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT2CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT2CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT2CR1: JSCAN Bit Offset */
#define DFSDM_FLT2CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT2CR1: JSCAN Bit Value */
#define DFSDM_FLT2CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT2CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT2CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT2CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT2CR1). */
#define DFSDM_FLT2CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT2CR1: JDMAEN Bit Offset */
#define DFSDM_FLT2CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT2CR1: JDMAEN Bit Value */
#define DFSDM_FLT2CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT2CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT2CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT2CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT2CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT2CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT2CR1: JEXTSEL Bit Value */
#define DFSDM_FLT2CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT2CR1: JEXTEN Bit Mask */
#define DFSDM_FLT2CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT2CR1: JEXTEN Bit Offset */
#define DFSDM_FLT2CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT2CR1: JEXTEN Bit Value */
#define DFSDM_FLT2CR1_JEXTEN_TRIGGER                    DFSDM_FLT2CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT2CR1_JEXTEN_RISING                     DFSDM_FLT2CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT2CR1_JEXTEN_FALLING                    DFSDM_FLT2CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT2CR1_JEXTEN_BOTH                       DFSDM_FLT2CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt2cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT2CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT2CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT2CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT2CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT2CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT2CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT2CR1: RSWSTART Bit Offset */
#define DFSDM_FLT2CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT2CR1: RSWSTART Bit Value */
#define DFSDM_FLT2CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT2CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT2CR1: RCONT Bit Offset */
#define DFSDM_FLT2CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT2CR1: RCONT Bit Value */
#define DFSDM_FLT2CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT2CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT2CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT2CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT2CR1). */
#define DFSDM_FLT2CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT2CR1: RSYNC Bit Offset */
#define DFSDM_FLT2CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT2CR1: RSYNC Bit Value */
#define DFSDM_FLT2CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT2CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT2CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT2CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT2CR1). */
#define DFSDM_FLT2CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT2CR1: RDMAEN Bit Offset */
#define DFSDM_FLT2CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT2CR1: RDMAEN Bit Value */
#define DFSDM_FLT2CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT2CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT2CR1: RCH Bit Mask */
#define DFSDM_FLT2CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT2CR1: RCH Bit Offset */
#define DFSDM_FLT2CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT2CR1: RCH Bit Value */
#define DFSDM_FLT2CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT2CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT2CR1: FAST Bit Offset */
#define DFSDM_FLT2CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT2CR1: FAST Bit Value */
#define DFSDM_FLT2CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT2CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT2CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT2CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT2CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT2CR1: AWFSEL Bit Offset */
#define DFSDM_FLT2CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT2CR1: AWFSEL Bit Value */
#define DFSDM_FLT2CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT2CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT2CR2 Register definition ===== */
#define DFSDM_FLT2CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT2ISR. */
#define DFSDM_FLT2CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT2CR2: JEOCIE Bit Offset */
#define DFSDM_FLT2CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2CR2: JEOCIE Bit Value */
#define DFSDM_FLT2CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT2CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT2ISR. */
#define DFSDM_FLT2CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT2CR2: REOCIE Bit Offset */
#define DFSDM_FLT2CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT2CR2: REOCIE Bit Value */
#define DFSDM_FLT2CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT2CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT2ISR. */
#define DFSDM_FLT2CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT2CR2: JOVRIE Bit Offset */
#define DFSDM_FLT2CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT2CR2: JOVRIE Bit Value */
#define DFSDM_FLT2CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT2CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT2ISR. */
#define DFSDM_FLT2CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT2CR2: ROVRIE Bit Offset */
#define DFSDM_FLT2CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT2CR2: ROVRIE Bit Value */
#define DFSDM_FLT2CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT2CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT2CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT2CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT2ISR. */
#define DFSDM_FLT2CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT2CR2: AWDIE Bit Offset */
#define DFSDM_FLT2CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT2CR2: AWDIE Bit Value */
#define DFSDM_FLT2CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT2CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt2cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT2CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT2CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT2CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT2CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT2CR2: AWDCH Bit Mask */
#define DFSDM_FLT2CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT2CR2: AWDCH Bit Offset */
#define DFSDM_FLT2CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT2CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT2ISR Register definition ===== */
#define DFSDM_FLT2ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT2JDATAR. */
#define DFSDM_FLT2ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT2RDATAR. */
#define DFSDM_FLT2ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT2ICR register. */
#define DFSDM_FLT2ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT2ICR register. */
#define DFSDM_FLT2ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT2AWLTR or DFSDM_FLT2AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT2AWSR register (by writing 1 into the clear bits in  DFSDM_FLT2AWCFR register). */
#define DFSDM_FLT2ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT2ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */

 /* ===== DFSDM FLT2ICR Register definition ===== */
#define DFSDM_FLT2ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT2ISR register */
#define DFSDM_FLT2ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT2ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT2ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT2ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT2ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT2ISR register */
#define DFSDM_FLT2ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT2ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT2ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT2ICR: CLRROVRF Bit Value */

 /* ===== DFSDM FLT2JCHGR Register definition ===== */
#define DFSDM_FLT2JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT2JCHGR: JCHG Bit Mask */
#define DFSDM_FLT2JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT2JCHGR: JCHG Bit Offset */
#define DFSDM_FLT2JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT2FCR Register definition ===== */
#define DFSDM_FLT2FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT2FCR: IOSR Bit Mask */
#define DFSDM_FLT2FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT2FCR: IOSR Bit Offset */
#define DFSDM_FLT2FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2FCR: IOSR Bit Value */
#define DFSDM_FLT2FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT2FCR: FOSR Bit Mask */
#define DFSDM_FLT2FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT2FCR: FOSR Bit Offset */
#define DFSDM_FLT2FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT2FCR: FOSR Bit Value */
#define DFSDM_FLT2FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT2FCR: FORD Bit Mask */
#define DFSDM_FLT2FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT2FCR: FORD Bit Offset */
#define DFSDM_FLT2FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT2FCR: FORD Bit Value */

 /* ===== DFSDM FLT2JDATAR Register definition ===== */
#define DFSDM_FLT2JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT2JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT2RDATAR Register definition ===== */
#define DFSDM_FLT2RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT2RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT2RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT2AWHTR Register definition ===== */
#define DFSDM_FLT2AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT2AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT2AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT2AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT2AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2AWHTR: BKAWH Bit Value */
#define DFSDM_FLT2AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT2AWHTR: AWHT Bit Mask */
#define DFSDM_FLT2AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT2AWHTR: AWHT Bit Offset */
#define DFSDM_FLT2AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT2AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT2AWLTR Register definition ===== */
#define DFSDM_FLT2AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT2AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT2AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT2AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT2AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2AWLTR: BKAWL Bit Value */
#define DFSDM_FLT2AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT2AWLTR: AWLT Bit Mask */
#define DFSDM_FLT2AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT2AWLTR: AWLT Bit Offset */
#define DFSDM_FLT2AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT2AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT2AWSR Register definition ===== */
#define DFSDM_FLT2AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT2AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT2AWCFR Register definition ===== */
#define DFSDM_FLT2AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT2AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT2AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT2AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT2AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT2AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT2AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT2AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT2AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT2AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT2AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT2AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT2EXMAX Register definition ===== */
#define DFSDM_FLT2EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT2EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT2EXMIN Register definition ===== */
#define DFSDM_FLT2EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT2EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT2CNVTIMR Register definition ===== */
#define DFSDM_FLT2CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM FLT3CR1 Register definition ===== */
#define DFSDM_FLT3CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT3 enable - 1'b0:  Disabled: DFSDM_FLT3 is disabled. All conversions of given DFSDM_FLT3 are stopped immediately and  all DFSDM_FLT3 functions are stopped. - 1'b1:  enabled: DFSDM_FLT3 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT3 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT3ISR is set to the reset state ¨Cregister DFSDM_FLT3AWSR is set to the reset state */
#define DFSDM_FLT3CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT3CR1: DFEN Bit Offset */
#define DFSDM_FLT3CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3CR1: DFEN Bit Value */
#define DFSDM_FLT3CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT3CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT3CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT3CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT3CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT3CR1: JSWSTART Bit Offset */
#define DFSDM_FLT3CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT3CR1: JSWSTART Bit Value */
#define DFSDM_FLT3CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT3CR1). */
#define DFSDM_FLT3CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT3CR1: JSYNC Bit Offset */
#define DFSDM_FLT3CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT3CR1: JSYNC Bit Value */
#define DFSDM_FLT3CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT3CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT3CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT3CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT3CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT3CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT3CR1: JSCAN Bit Offset */
#define DFSDM_FLT3CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT3CR1: JSCAN Bit Value */
#define DFSDM_FLT3CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT3CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT3CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT3CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT3CR1). */
#define DFSDM_FLT3CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT3CR1: JDMAEN Bit Offset */
#define DFSDM_FLT3CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT3CR1: JDMAEN Bit Value */
#define DFSDM_FLT3CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT3CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT3CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT3CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT3CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT3CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT3CR1: JEXTSEL Bit Value */
#define DFSDM_FLT3CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT3CR1: JEXTEN Bit Mask */
#define DFSDM_FLT3CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT3CR1: JEXTEN Bit Offset */
#define DFSDM_FLT3CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT3CR1: JEXTEN Bit Value */
#define DFSDM_FLT3CR1_JEXTEN_TRIGGER                    DFSDM_FLT3CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT3CR1_JEXTEN_RISING                     DFSDM_FLT3CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT3CR1_JEXTEN_FALLING                    DFSDM_FLT3CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT3CR1_JEXTEN_BOTH                       DFSDM_FLT3CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt3cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT3CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT3CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT3CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT3CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT3CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT3CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT3CR1: RSWSTART Bit Offset */
#define DFSDM_FLT3CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT3CR1: RSWSTART Bit Value */
#define DFSDM_FLT3CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT3CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT3CR1: RCONT Bit Offset */
#define DFSDM_FLT3CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT3CR1: RCONT Bit Value */
#define DFSDM_FLT3CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT3CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT3CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT3CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT3CR1). */
#define DFSDM_FLT3CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT3CR1: RSYNC Bit Offset */
#define DFSDM_FLT3CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT3CR1: RSYNC Bit Value */
#define DFSDM_FLT3CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT3CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT3CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT3CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT3CR1). */
#define DFSDM_FLT3CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT3CR1: RDMAEN Bit Offset */
#define DFSDM_FLT3CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT3CR1: RDMAEN Bit Value */
#define DFSDM_FLT3CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT3CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT3CR1: RCH Bit Mask */
#define DFSDM_FLT3CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT3CR1: RCH Bit Offset */
#define DFSDM_FLT3CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT3CR1: RCH Bit Value */
#define DFSDM_FLT3CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT3CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT3CR1: FAST Bit Offset */
#define DFSDM_FLT3CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT3CR1: FAST Bit Value */
#define DFSDM_FLT3CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT3CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT3CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT3CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT3CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT3CR1: AWFSEL Bit Offset */
#define DFSDM_FLT3CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT3CR1: AWFSEL Bit Value */
#define DFSDM_FLT3CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT3CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT3CR2 Register definition ===== */
#define DFSDM_FLT3CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT3ISR. */
#define DFSDM_FLT3CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT3CR2: JEOCIE Bit Offset */
#define DFSDM_FLT3CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3CR2: JEOCIE Bit Value */
#define DFSDM_FLT3CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT3CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT3ISR. */
#define DFSDM_FLT3CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT3CR2: REOCIE Bit Offset */
#define DFSDM_FLT3CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT3CR2: REOCIE Bit Value */
#define DFSDM_FLT3CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT3CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT3ISR. */
#define DFSDM_FLT3CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT3CR2: JOVRIE Bit Offset */
#define DFSDM_FLT3CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT3CR2: JOVRIE Bit Value */
#define DFSDM_FLT3CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT3CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT3ISR. */
#define DFSDM_FLT3CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT3CR2: ROVRIE Bit Offset */
#define DFSDM_FLT3CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT3CR2: ROVRIE Bit Value */
#define DFSDM_FLT3CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT3CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT3CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT3CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT3ISR. */
#define DFSDM_FLT3CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT3CR2: AWDIE Bit Offset */
#define DFSDM_FLT3CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT3CR2: AWDIE Bit Value */
#define DFSDM_FLT3CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT3CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt3cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT3CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT3CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT3CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT3CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT3CR2: AWDCH Bit Mask */
#define DFSDM_FLT3CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT3CR2: AWDCH Bit Offset */
#define DFSDM_FLT3CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT3CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT3ISR Register definition ===== */
#define DFSDM_FLT3ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT3JDATAR. */
#define DFSDM_FLT3ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT3RDATAR. */
#define DFSDM_FLT3ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT3ICR register. */
#define DFSDM_FLT3ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT3ICR register. */
#define DFSDM_FLT3ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT3AWLTR or DFSDM_FLT3AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT3AWSR register (by writing 1 into the clear bits in  DFSDM_FLT3AWCFR register). */
#define DFSDM_FLT3ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT3ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */

 /* ===== DFSDM FLT3ICR Register definition ===== */
#define DFSDM_FLT3ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT3ISR register */
#define DFSDM_FLT3ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT3ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT3ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT3ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT3ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT3ISR register */
#define DFSDM_FLT3ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT3ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT3ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT3ICR: CLRROVRF Bit Value */

 /* ===== DFSDM FLT3JCHGR Register definition ===== */
#define DFSDM_FLT3JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT3JCHGR: JCHG Bit Mask */
#define DFSDM_FLT3JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT3JCHGR: JCHG Bit Offset */
#define DFSDM_FLT3JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT3FCR Register definition ===== */
#define DFSDM_FLT3FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT3FCR: IOSR Bit Mask */
#define DFSDM_FLT3FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT3FCR: IOSR Bit Offset */
#define DFSDM_FLT3FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3FCR: IOSR Bit Value */
#define DFSDM_FLT3FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT3FCR: FOSR Bit Mask */
#define DFSDM_FLT3FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT3FCR: FOSR Bit Offset */
#define DFSDM_FLT3FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT3FCR: FOSR Bit Value */
#define DFSDM_FLT3FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT3FCR: FORD Bit Mask */
#define DFSDM_FLT3FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT3FCR: FORD Bit Offset */
#define DFSDM_FLT3FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT3FCR: FORD Bit Value */

 /* ===== DFSDM FLT3JDATAR Register definition ===== */
#define DFSDM_FLT3JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT3JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT3RDATAR Register definition ===== */
#define DFSDM_FLT3RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT3RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT3RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT3AWHTR Register definition ===== */
#define DFSDM_FLT3AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT3AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT3AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT3AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT3AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3AWHTR: BKAWH Bit Value */
#define DFSDM_FLT3AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT3AWHTR: AWHT Bit Mask */
#define DFSDM_FLT3AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT3AWHTR: AWHT Bit Offset */
#define DFSDM_FLT3AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT3AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT3AWLTR Register definition ===== */
#define DFSDM_FLT3AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT3AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT3AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT3AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT3AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3AWLTR: BKAWL Bit Value */
#define DFSDM_FLT3AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT3AWLTR: AWLT Bit Mask */
#define DFSDM_FLT3AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT3AWLTR: AWLT Bit Offset */
#define DFSDM_FLT3AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT3AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT3AWSR Register definition ===== */
#define DFSDM_FLT3AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT3AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT3AWCFR Register definition ===== */
#define DFSDM_FLT3AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT3AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT3AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT3AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT3AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT3AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT3AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT3AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT3AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT3AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT3AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT3AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT3EXMAX Register definition ===== */
#define DFSDM_FLT3EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT3EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT3EXMIN Register definition ===== */
#define DFSDM_FLT3EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT3EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT3CNVTIMR Register definition ===== */
#define DFSDM_FLT3CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM FLT4CR1 Register definition ===== */
#define DFSDM_FLT4CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT4 enable - 1'b0:  Disabled: DFSDM_FLT4 is disabled. All conversions of given DFSDM_FLT4 are stopped immediately and  all DFSDM_FLT4 functions are stopped. - 1'b1:  enabled: DFSDM_FLT4 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT4 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT4ISR is set to the reset state ¨Cregister DFSDM_FLT4AWSR is set to the reset state */
#define DFSDM_FLT4CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT4CR1: DFEN Bit Offset */
#define DFSDM_FLT4CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4CR1: DFEN Bit Value */
#define DFSDM_FLT4CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT4CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT4CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT4CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT4CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT4CR1: JSWSTART Bit Offset */
#define DFSDM_FLT4CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT4CR1: JSWSTART Bit Value */
#define DFSDM_FLT4CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT4CR1). */
#define DFSDM_FLT4CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT4CR1: JSYNC Bit Offset */
#define DFSDM_FLT4CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT4CR1: JSYNC Bit Value */
#define DFSDM_FLT4CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT4CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT4CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT4CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT4CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT4CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT4CR1: JSCAN Bit Offset */
#define DFSDM_FLT4CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT4CR1: JSCAN Bit Value */
#define DFSDM_FLT4CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT4CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT4CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT4CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT4CR1). */
#define DFSDM_FLT4CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT4CR1: JDMAEN Bit Offset */
#define DFSDM_FLT4CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT4CR1: JDMAEN Bit Value */
#define DFSDM_FLT4CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT4CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT4CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT4CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT4CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT4CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT4CR1: JEXTSEL Bit Value */
#define DFSDM_FLT4CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT4CR1: JEXTEN Bit Mask */
#define DFSDM_FLT4CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT4CR1: JEXTEN Bit Offset */
#define DFSDM_FLT4CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT4CR1: JEXTEN Bit Value */
#define DFSDM_FLT4CR1_JEXTEN_TRIGGER                    DFSDM_FLT4CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT4CR1_JEXTEN_RISING                     DFSDM_FLT4CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT4CR1_JEXTEN_FALLING                    DFSDM_FLT4CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT4CR1_JEXTEN_BOTH                       DFSDM_FLT4CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt4cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT4CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT4CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT4CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT4CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT4CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT4CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT4CR1: RSWSTART Bit Offset */
#define DFSDM_FLT4CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT4CR1: RSWSTART Bit Value */
#define DFSDM_FLT4CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT4CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT4CR1: RCONT Bit Offset */
#define DFSDM_FLT4CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT4CR1: RCONT Bit Value */
#define DFSDM_FLT4CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT4CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT4CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT4CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT4CR1). */
#define DFSDM_FLT4CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT4CR1: RSYNC Bit Offset */
#define DFSDM_FLT4CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT4CR1: RSYNC Bit Value */
#define DFSDM_FLT4CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT4CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT4CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT4CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT4CR1). */
#define DFSDM_FLT4CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT4CR1: RDMAEN Bit Offset */
#define DFSDM_FLT4CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT4CR1: RDMAEN Bit Value */
#define DFSDM_FLT4CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT4CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT4CR1: RCH Bit Mask */
#define DFSDM_FLT4CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT4CR1: RCH Bit Offset */
#define DFSDM_FLT4CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT4CR1: RCH Bit Value */
#define DFSDM_FLT4CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT4CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT4CR1: FAST Bit Offset */
#define DFSDM_FLT4CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT4CR1: FAST Bit Value */
#define DFSDM_FLT4CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT4CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT4CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT4CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT4CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT4CR1: AWFSEL Bit Offset */
#define DFSDM_FLT4CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT4CR1: AWFSEL Bit Value */
#define DFSDM_FLT4CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT4CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT4CR2 Register definition ===== */
#define DFSDM_FLT4CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT4ISR. */
#define DFSDM_FLT4CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT4CR2: JEOCIE Bit Offset */
#define DFSDM_FLT4CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4CR2: JEOCIE Bit Value */
#define DFSDM_FLT4CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT4CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT4ISR. */
#define DFSDM_FLT4CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT4CR2: REOCIE Bit Offset */
#define DFSDM_FLT4CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT4CR2: REOCIE Bit Value */
#define DFSDM_FLT4CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT4CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT4ISR. */
#define DFSDM_FLT4CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT4CR2: JOVRIE Bit Offset */
#define DFSDM_FLT4CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT4CR2: JOVRIE Bit Value */
#define DFSDM_FLT4CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT4CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT4ISR. */
#define DFSDM_FLT4CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT4CR2: ROVRIE Bit Offset */
#define DFSDM_FLT4CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT4CR2: ROVRIE Bit Value */
#define DFSDM_FLT4CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT4CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT4CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT4CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT4ISR. */
#define DFSDM_FLT4CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT4CR2: AWDIE Bit Offset */
#define DFSDM_FLT4CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT4CR2: AWDIE Bit Value */
#define DFSDM_FLT4CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT4CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt4cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT4CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT4CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT4CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT4CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT4CR2: AWDCH Bit Mask */
#define DFSDM_FLT4CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT4CR2: AWDCH Bit Offset */
#define DFSDM_FLT4CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT4CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT4ISR Register definition ===== */
#define DFSDM_FLT4ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT4JDATAR. */
#define DFSDM_FLT4ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT4RDATAR. */
#define DFSDM_FLT4ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT4ICR register. */
#define DFSDM_FLT4ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT4ICR register. */
#define DFSDM_FLT4ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT4AWLTR or DFSDM_FLT4AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT4AWSR register (by writing 1 into the clear bits in  DFSDM_FLT4AWCFR register). */
#define DFSDM_FLT4ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT4ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */

 /* ===== DFSDM FLT4ICR Register definition ===== */
#define DFSDM_FLT4ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT4ISR register */
#define DFSDM_FLT4ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT4ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT4ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT4ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT4ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT4ISR register */
#define DFSDM_FLT4ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT4ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT4ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT4ICR: CLRROVRF Bit Value */

 /* ===== DFSDM FLT4JCHGR Register definition ===== */
#define DFSDM_FLT4JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT4JCHGR: JCHG Bit Mask */
#define DFSDM_FLT4JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT4JCHGR: JCHG Bit Offset */
#define DFSDM_FLT4JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT4FCR Register definition ===== */
#define DFSDM_FLT4FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT4FCR: IOSR Bit Mask */
#define DFSDM_FLT4FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT4FCR: IOSR Bit Offset */
#define DFSDM_FLT4FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4FCR: IOSR Bit Value */
#define DFSDM_FLT4FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT4FCR: FOSR Bit Mask */
#define DFSDM_FLT4FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT4FCR: FOSR Bit Offset */
#define DFSDM_FLT4FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT4FCR: FOSR Bit Value */
#define DFSDM_FLT4FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT4FCR: FORD Bit Mask */
#define DFSDM_FLT4FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT4FCR: FORD Bit Offset */
#define DFSDM_FLT4FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT4FCR: FORD Bit Value */

 /* ===== DFSDM FLT4JDATAR Register definition ===== */
#define DFSDM_FLT4JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT4JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT4RDATAR Register definition ===== */
#define DFSDM_FLT4RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT4RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT4RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT4AWHTR Register definition ===== */
#define DFSDM_FLT4AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT4AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT4AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT4AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT4AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4AWHTR: BKAWH Bit Value */
#define DFSDM_FLT4AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT4AWHTR: AWHT Bit Mask */
#define DFSDM_FLT4AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT4AWHTR: AWHT Bit Offset */
#define DFSDM_FLT4AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT4AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT4AWLTR Register definition ===== */
#define DFSDM_FLT4AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT4AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT4AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT4AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT4AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4AWLTR: BKAWL Bit Value */
#define DFSDM_FLT4AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT4AWLTR: AWLT Bit Mask */
#define DFSDM_FLT4AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT4AWLTR: AWLT Bit Offset */
#define DFSDM_FLT4AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT4AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT4AWSR Register definition ===== */
#define DFSDM_FLT4AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT4AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT4AWCFR Register definition ===== */
#define DFSDM_FLT4AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT4AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT4AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT4AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT4AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT4AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT4AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT4AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT4AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT4AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT4AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT4AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT4EXMAX Register definition ===== */
#define DFSDM_FLT4EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT4EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT4EXMIN Register definition ===== */
#define DFSDM_FLT4EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT4EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT4CNVTIMR Register definition ===== */
#define DFSDM_FLT4CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM FLT5CR1 Register definition ===== */
#define DFSDM_FLT5CR1_DFEN                         BIT(0)                                      /*!< DFSDM_FLT5 enable - 1'b0:  Disabled: DFSDM_FLT5 is disabled. All conversions of given DFSDM_FLT5 are stopped immediately and  all DFSDM_FLT5 functions are stopped. - 1'b1:  enabled: DFSDM_FLT5 is enabled. If DFSDM_FLTx is enabled, then DFSDM_FLT5 starts operating  according to its setting. Data which are cleared by setting DFEN=0: ¨Cregister DFSDM_FLT5ISR is set to the reset state ¨Cregister DFSDM_FLT5AWSR is set to the reset state */
#define DFSDM_FLT5CR1_DFEN_OFS                     0U                                          /*!< DFSDM FLT5CR1: DFEN Bit Offset */
#define DFSDM_FLT5CR1_DFEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5CR1: DFEN Bit Value */
#define DFSDM_FLT5CR1_DFEN_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_DFEN_ENABLED                      BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 dfen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dfen bit.
  * @retval 1 This is a valid dfen bit.
  */
#define IS_DFSDM_FLT5CR1_DFEN(regval)                   (\
                                             ((regval) == DFSDM_FLT5CR1_DFEN_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT5CR1_DFEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_JSWSTART                     BIT(1)                                      /*!< Start a conversion of the injected group of channels 0: Writing 0 has no effect. 1: Writing 1 makes a request to convert the channels in the injected conversion group, causing  JCIP to become 1 at the same time. If JCIP=1 already, then writing to JSWSTART has no effect.  Writing 1 has no effect if JSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT5CR1_JSWSTART_OFS                 1U                                          /*!< DFSDM FLT5CR1: JSWSTART Bit Offset */
#define DFSDM_FLT5CR1_JSWSTART_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT5CR1: JSWSTART Bit Value */
#define DFSDM_FLT5CR1_JSYNC                        BIT(3)                                      /*!< Launch an injected conversion synchronously with the DFSDM_FLT0 JSWSTART trigger - 1'b0:  Disabled: Do not launch an injected conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled: Launch an injected conversion in this DFSDM_FLTx(x>0) at the very moment when an injected  conversion is launched in DFSDM_FLT0 by its JSWSTART trigger This bit can be modified only when DFEN=0 (DFSDM_FLT5CR1). */
#define DFSDM_FLT5CR1_JSYNC_OFS                    3U                                          /*!< DFSDM FLT5CR1: JSYNC Bit Offset */
#define DFSDM_FLT5CR1_JSYNC_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT5CR1: JSYNC Bit Value */
#define DFSDM_FLT5CR1_JSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_JSYNC_ENABLED                     BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 jsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jsync bit.
  * @retval 1 This is a valid jsync bit.
  */
#define IS_DFSDM_FLT5CR1_JSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT5CR1_JSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT5CR1_JSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_JSCAN                        BIT(4)                                      /*!< Scanning conversion mode for injected conversions - 1'b0:  Disabled: One channel conversion is performed from the injected channel group and next the selected  channel from this group is selected. - 1'b1:  enabled: The series of conversions for the injected group channels is executed, starting over with the  lowest selected channel. This bit can be modified only when DFEN=0 (DFSDM_FLT5CR1). Writing JCHG if JSCAN=0 resets the channel selection to the lowest selected channel. */
#define DFSDM_FLT5CR1_JSCAN_OFS                    4U                                          /*!< DFSDM FLT5CR1: JSCAN Bit Offset */
#define DFSDM_FLT5CR1_JSCAN_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT5CR1: JSCAN Bit Value */
#define DFSDM_FLT5CR1_JSCAN_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_JSCAN_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 jscan bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jscan bit.
  * @retval 1 This is a valid jscan bit.
  */
#define IS_DFSDM_FLT5CR1_JSCAN(regval)                  (\
                                            ((regval) == DFSDM_FLT5CR1_JSCAN_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT5CR1_JSCAN_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_JDMAEN                       BIT(5)                                      /*!< DMA channel enabled to read data for the injected channel group - 1'b0:  Disabled: The DMA channel is not enabled to read injected data - 1'b1:  enabled: The DMA channel is enabled to read injected data This bit can be modified only when DFEN=0 (DFSDM_FLT5CR1). */
#define DFSDM_FLT5CR1_JDMAEN_OFS                   5U                                          /*!< DFSDM FLT5CR1: JDMAEN Bit Offset */
#define DFSDM_FLT5CR1_JDMAEN_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< DFSDM FLT5CR1: JDMAEN Bit Value */
#define DFSDM_FLT5CR1_JDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_JDMAEN_ENABLED                    BIT(5)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 jdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jdmaen bit.
  * @retval 1 This is a valid jdmaen bit.
  */
#define IS_DFSDM_FLT5CR1_JDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR1_JDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR1_JDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_JEXTSEL_MASK                 BITS(8,12)                                   /*!< DFSDM FLT5CR1: JEXTSEL Bit Mask */
#define DFSDM_FLT5CR1_JEXTSEL_OFS                  8U                                          /*!< DFSDM FLT5CR1: JEXTSEL Bit Offset */
#define DFSDM_FLT5CR1_JEXTSEL(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT5CR1: JEXTSEL Bit Value */
#define DFSDM_FLT5CR1_JEXTEN_MASK                  BITS(13,14)                                   /*!< DFSDM FLT5CR1: JEXTEN Bit Mask */
#define DFSDM_FLT5CR1_JEXTEN_OFS                   13U                                          /*!< DFSDM FLT5CR1: JEXTEN Bit Offset */
#define DFSDM_FLT5CR1_JEXTEN(regval)               (BITS(13,14) & ((uint32_t)(regval) << 13))        /*!< DFSDM FLT5CR1: JEXTEN Bit Value */
#define DFSDM_FLT5CR1_JEXTEN_TRIGGER                    DFSDM_FLT5CR1_JEXTEN(0)                                               /*!< TRIGGER */
#define DFSDM_FLT5CR1_JEXTEN_RISING                     DFSDM_FLT5CR1_JEXTEN(1)                                               /*!< RISING */
#define DFSDM_FLT5CR1_JEXTEN_FALLING                    DFSDM_FLT5CR1_JEXTEN(2)                                               /*!< FALLING */
#define DFSDM_FLT5CR1_JEXTEN_BOTH                       DFSDM_FLT5CR1_JEXTEN(3)                                               /*!< BOTH */

/**
  * @brief Check the DFSDM flt5cr1 jexten bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid jexten bits.
  * @retval 1 This is a valid jexten bits.
  */
#define IS_DFSDM_FLT5CR1_JEXTEN(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR1_JEXTEN_TRIGGER             ) || \
                                           ((regval) == DFSDM_FLT5CR1_JEXTEN_RISING              ) || \
                                           ((regval) == DFSDM_FLT5CR1_JEXTEN_FALLING             ) || \
                                           ((regval) == DFSDM_FLT5CR1_JEXTEN_BOTH                )  \
                                                 )

#define DFSDM_FLT5CR1_RSWSTART                     BIT(17)                                      /*!< Software start of a conversion on the regular channel 0: Writing 0 has no effect 1: Writing 1 makes a request to start a conversion on the regular channel and causes RCIP to  become 1. If RCIP=1 already, writing to RSWSTART has no effect. Writing 1 has no effect if  RSYNC=1. This bit is always read as 0. */
#define DFSDM_FLT5CR1_RSWSTART_OFS                 17U                                          /*!< DFSDM FLT5CR1: RSWSTART Bit Offset */
#define DFSDM_FLT5CR1_RSWSTART_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DFSDM FLT5CR1: RSWSTART Bit Value */
#define DFSDM_FLT5CR1_RCONT                        BIT(18)                                      /*!< Continuous mode selection for regular conversions - 1'b0:  Disabled: The regular channel is converted just once for each conversion request - 1'b1:  enabled: The regular channel is converted repeatedly after each conversion request Writing 0 to this bit while a continuous regular conversion is already in progress stops the  continuous mode immediately. */
#define DFSDM_FLT5CR1_RCONT_OFS                    18U                                          /*!< DFSDM FLT5CR1: RCONT Bit Offset */
#define DFSDM_FLT5CR1_RCONT_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DFSDM FLT5CR1: RCONT Bit Value */
#define DFSDM_FLT5CR1_RCONT_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_RCONT_ENABLED                     BIT(18)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 rcont bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rcont bit.
  * @retval 1 This is a valid rcont bit.
  */
#define IS_DFSDM_FLT5CR1_RCONT(regval)                  (\
                                            ((regval) == DFSDM_FLT5CR1_RCONT_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT5CR1_RCONT_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_RSYNC                        BIT(19)                                      /*!< Launch regular conversion synchronously with DFSDM_FLT0 - 1'b0:  Disabled: Do not launch a regular conversion synchronously with DFSDM_FLT0 - 1'b1:  enabled:  Launch a regular conversion in this DFSDM_FLTx(x>0) at the very moment when a regular conversion  is launched in DFSDM_FLT0 This bit can be modified only when DFEN=0 (DFSDM_FLT5CR1). */
#define DFSDM_FLT5CR1_RSYNC_OFS                    19U                                          /*!< DFSDM FLT5CR1: RSYNC Bit Offset */
#define DFSDM_FLT5CR1_RSYNC_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DFSDM FLT5CR1: RSYNC Bit Value */
#define DFSDM_FLT5CR1_RSYNC_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_RSYNC_ENABLED                     BIT(19)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 rsync bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rsync bit.
  * @retval 1 This is a valid rsync bit.
  */
#define IS_DFSDM_FLT5CR1_RSYNC(regval)                  (\
                                            ((regval) == DFSDM_FLT5CR1_RSYNC_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT5CR1_RSYNC_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_RDMAEN                       BIT(21)                                      /*!< DMA channel enabled to read data for the regular conversion - 1'b0:  Disabled: The DMA channel is not enabled to read regular data - 1'b1:  enabled: The DMA channel is enabled to read regular data This bit can be modified only when DFEN=0 (DFSDM_FLT5CR1). */
#define DFSDM_FLT5CR1_RDMAEN_OFS                   21U                                          /*!< DFSDM FLT5CR1: RDMAEN Bit Offset */
#define DFSDM_FLT5CR1_RDMAEN_VAL(regval)               (BIT(21) & ((uint32_t)(regval) << 21))        /*!< DFSDM FLT5CR1: RDMAEN Bit Value */
#define DFSDM_FLT5CR1_RDMAEN_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_RDMAEN_ENABLED                    BIT(21)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 rdmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rdmaen bit.
  * @retval 1 This is a valid rdmaen bit.
  */
#define IS_DFSDM_FLT5CR1_RDMAEN(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR1_RDMAEN_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR1_RDMAEN_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_RCH_MASK                     BITS(24,26)                                   /*!< DFSDM FLT5CR1: RCH Bit Mask */
#define DFSDM_FLT5CR1_RCH_OFS                      24U                                          /*!< DFSDM FLT5CR1: RCH Bit Offset */
#define DFSDM_FLT5CR1_RCH(regval)                  (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< DFSDM FLT5CR1: RCH Bit Value */
#define DFSDM_FLT5CR1_FAST                         BIT(29)                                      /*!< - 1'b0:  Disabled:  - 1'b1:  enabled:  */
#define DFSDM_FLT5CR1_FAST_OFS                     29U                                          /*!< DFSDM FLT5CR1: FAST Bit Offset */
#define DFSDM_FLT5CR1_FAST_VAL(regval)                 (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT5CR1: FAST Bit Value */
#define DFSDM_FLT5CR1_FAST_DISABLED                     0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_FAST_ENABLED                      BIT(29)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 fast bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fast bit.
  * @retval 1 This is a valid fast bit.
  */
#define IS_DFSDM_FLT5CR1_FAST(regval)                   (\
                                             ((regval) == DFSDM_FLT5CR1_FAST_DISABLED            ) || \
                                             ((regval) == DFSDM_FLT5CR1_FAST_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR1_AWFSEL                       BIT(30)                                      /*!< Analog watchdog fast mode select - 1'b0:  Disabled: Analog watchdog on data output value (after the digital filter). The comparison is done after offset  correction and shift - 1'b1:  enabled: Analog watchdog on channel transceivers value (after watchdog filter) */
#define DFSDM_FLT5CR1_AWFSEL_OFS                   30U                                          /*!< DFSDM FLT5CR1: AWFSEL Bit Offset */
#define DFSDM_FLT5CR1_AWFSEL_VAL(regval)               (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DFSDM FLT5CR1: AWFSEL Bit Value */
#define DFSDM_FLT5CR1_AWFSEL_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR1_AWFSEL_ENABLED                    BIT(30)                                                  /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr1 awfsel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awfsel bit.
  * @retval 1 This is a valid awfsel bit.
  */
#define IS_DFSDM_FLT5CR1_AWFSEL(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR1_AWFSEL_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR1_AWFSEL_ENABLED             )  \
                                                 )

 /* ===== DFSDM FLT5CR2 Register definition ===== */
#define DFSDM_FLT5CR2_JEOCIE                       BIT(0)                                      /*!< Injected end of conversion interrupt enable - 1'b0:  Disabled: Injected end of conversion interrupt is disabled - 1'b1:  enabled:  Injected end of conversion interrupt is enabled Please see the explanation of JEOCF in DFSDM_FLT5ISR. */
#define DFSDM_FLT5CR2_JEOCIE_OFS                   0U                                          /*!< DFSDM FLT5CR2: JEOCIE Bit Offset */
#define DFSDM_FLT5CR2_JEOCIE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5CR2: JEOCIE Bit Value */
#define DFSDM_FLT5CR2_JEOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR2_JEOCIE_ENABLED                    BIT(0)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr2 jeocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jeocie bit.
  * @retval 1 This is a valid jeocie bit.
  */
#define IS_DFSDM_FLT5CR2_JEOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR2_JEOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR2_JEOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR2_REOCIE                       BIT(1)                                      /*!< Regular end of conversion interrupt enable - 1'b0:  Disabled: Regular end of conversion interrupt is disabled - 1'b1:  enabled: Regular end of conversion interrupt is enabled Please see the explanation of REOCF in DFSDM_FLT5ISR. */
#define DFSDM_FLT5CR2_REOCIE_OFS                   1U                                          /*!< DFSDM FLT5CR2: REOCIE Bit Offset */
#define DFSDM_FLT5CR2_REOCIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DFSDM FLT5CR2: REOCIE Bit Value */
#define DFSDM_FLT5CR2_REOCIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR2_REOCIE_ENABLED                    BIT(1)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr2 reocie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reocie bit.
  * @retval 1 This is a valid reocie bit.
  */
#define IS_DFSDM_FLT5CR2_REOCIE(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR2_REOCIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR2_REOCIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR2_JOVRIE                       BIT(2)                                      /*!< Injected data overrun interrupt enable - 1'b0:  Disabled: Injected data overrun interrupt is disabled - 1'b1:  enabled: Injected data overrun interrupt is enabled Please see the explanation of JOVRF in DFSDM_FLT5ISR. */
#define DFSDM_FLT5CR2_JOVRIE_OFS                   2U                                          /*!< DFSDM FLT5CR2: JOVRIE Bit Offset */
#define DFSDM_FLT5CR2_JOVRIE_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT5CR2: JOVRIE Bit Value */
#define DFSDM_FLT5CR2_JOVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR2_JOVRIE_ENABLED                    BIT(2)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr2 jovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid jovrie bit.
  * @retval 1 This is a valid jovrie bit.
  */
#define IS_DFSDM_FLT5CR2_JOVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR2_JOVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR2_JOVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR2_ROVRIE                       BIT(3)                                      /*!< Regular data overrun interrupt enable - 1'b0:  Disabled: Regular data overrun interrupt is disabled - 1'b1:  enabled: Regular data overrun interrupt is enabled Please see the explanation of ROVRF in DFSDM_FLT5ISR. */
#define DFSDM_FLT5CR2_ROVRIE_OFS                   3U                                          /*!< DFSDM FLT5CR2: ROVRIE Bit Offset */
#define DFSDM_FLT5CR2_ROVRIE_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT5CR2: ROVRIE Bit Value */
#define DFSDM_FLT5CR2_ROVRIE_DISABLED                   0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR2_ROVRIE_ENABLED                    BIT(3)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr2 rovrie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rovrie bit.
  * @retval 1 This is a valid rovrie bit.
  */
#define IS_DFSDM_FLT5CR2_ROVRIE(regval)                 (\
                                           ((regval) == DFSDM_FLT5CR2_ROVRIE_DISABLED            ) || \
                                           ((regval) == DFSDM_FLT5CR2_ROVRIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR2_AWDIE                        BIT(4)                                      /*!< Analog watchdog interrupt enable - 1'b0:  Disabled: Analog watchdog interrupt is disabled - 1'b1:  enabled: Analog watchdog interrupt is enabled Please see the explanation of AWDF in DFSDM_FLT5ISR. */
#define DFSDM_FLT5CR2_AWDIE_OFS                    4U                                          /*!< DFSDM FLT5CR2: AWDIE Bit Offset */
#define DFSDM_FLT5CR2_AWDIE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< DFSDM FLT5CR2: AWDIE Bit Value */
#define DFSDM_FLT5CR2_AWDIE_DISABLED                    0x0UL                                             /*!< DISABLED */
#define DFSDM_FLT5CR2_AWDIE_ENABLED                     BIT(4)                                                   /*!< ENABLED */

/**
  * @brief Check the DFSDM flt5cr2 awdie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid awdie bit.
  * @retval 1 This is a valid awdie bit.
  */
#define IS_DFSDM_FLT5CR2_AWDIE(regval)                  (\
                                            ((regval) == DFSDM_FLT5CR2_AWDIE_DISABLED            ) || \
                                            ((regval) == DFSDM_FLT5CR2_AWDIE_ENABLED             )  \
                                                 )

#define DFSDM_FLT5CR2_AWDCH_MASK                   BITS(16,23)                                   /*!< DFSDM FLT5CR2: AWDCH Bit Mask */
#define DFSDM_FLT5CR2_AWDCH_OFS                    16U                                          /*!< DFSDM FLT5CR2: AWDCH Bit Offset */
#define DFSDM_FLT5CR2_AWDCH(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT5CR2: AWDCH Bit Value */

 /* ===== DFSDM FLT5ISR Register definition ===== */
#define DFSDM_FLT5ISR_JEOCF                        BIT(0)                                      /*!< End of injected conversion flag 0: No injected conversion has completed 1: An injected conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT5JDATAR. */
#define DFSDM_FLT5ISR_REOCF                        BIT(1)                                      /*!< End of regular conversion flag 0: No regular conversion has completed 1: A regular conversion has completed and its data may be read This bit is set by hardware. It is cleared when the software or DMA reads DFSDM_FLT5RDATAR. */
#define DFSDM_FLT5ISR_JOVRF                        BIT(2)                                      /*!< Injected conversion overrun flag 0: No injected conversion overrun has occurred 1: An injected conversion overrun has occurred, which means that an injected conversion finished  while JEOCF was already 1. JDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRJOVRF bit in the  DFSDM_FLT5ICR register. */
#define DFSDM_FLT5ISR_ROVRF                        BIT(3)                                      /*!< Regular conversion overrun flag 0: No regular conversion overrun has occurred 1: A regular conversion overrun has occurred, which means that a regular conversion finished while  REOCF was already 1. RDATAR is not affected by overruns This bit is set by hardware. It can be cleared by software using the CLRROVRF bit in the  DFSDM_FLT5ICR register. */
#define DFSDM_FLT5ISR_AWDF                         BIT(4)                                      /*!< Analog watchdog 0: No Analog watchdog event occurred 1: The analog watchdog block detected voltage which crosses the value programmed in the  DFSDM_FLT5AWLTR or DFSDM_FLT5AWHTR registers. This bit is set by hardware. It is cleared by software by clearing all source flag bits AWHTF[7:0] and  AWLTF[7:0] in DFSDM_FLT5AWSR register (by writing 1 into the clear bits in  DFSDM_FLT5AWCFR register). */
#define DFSDM_FLT5ISR_JCIP                         BIT(13)                                      /*!< Injected conversion in progress status 0: No request to convert the injected channel group (neither by software nor by trigger) has been  issued 1: The conversion of the injected channel group is in progress or a request for a injected conversion  is pending, due either to 1 being written to JSWSTART or to a trigger detection A request to start an injected conversion is ignored when JCIP=1. */
#define DFSDM_FLT5ISR_RCIP                         BIT(14)                                      /*!< Regular conversion in progress status 0: No request to convert the regular channel has been issued 1: The conversion of the regular channel is in progress or a request for a regular conversion is  pending A request to start a regular conversion is ignored when RCIP=1. */

 /* ===== DFSDM FLT5ICR Register definition ===== */
#define DFSDM_FLT5ICR_CLRJOVRF                     BIT(2)                                      /*!< Clear the injected conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the JOVRF bit in the DFSDM_FLT5ISR register */
#define DFSDM_FLT5ICR_CLRJOVRF_OFS                 2U                                          /*!< DFSDM FLT5ICR: CLRJOVRF Bit Offset */
#define DFSDM_FLT5ICR_CLRJOVRF_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DFSDM FLT5ICR: CLRJOVRF Bit Value */
#define DFSDM_FLT5ICR_CLRROVRF                     BIT(3)                                      /*!< Clear the regular conversion overrun flag 0: Writing 0 has no effect 1: Writing 1 clears the ROVRF bit in the DFSDM_FLT5ISR register */
#define DFSDM_FLT5ICR_CLRROVRF_OFS                 3U                                          /*!< DFSDM FLT5ICR: CLRROVRF Bit Offset */
#define DFSDM_FLT5ICR_CLRROVRF_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DFSDM FLT5ICR: CLRROVRF Bit Value */

 /* ===== DFSDM FLT5JCHGR Register definition ===== */
#define DFSDM_FLT5JCHGR_JCHG_MASK                    BITS(0,7)                                   /*!< DFSDM FLT5JCHGR: JCHG Bit Mask */
#define DFSDM_FLT5JCHGR_JCHG_OFS                     0U                                          /*!< DFSDM FLT5JCHGR: JCHG Bit Offset */
#define DFSDM_FLT5JCHGR_JCHG(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5JCHGR: JCHG Bit Value */

 /* ===== DFSDM FLT5FCR Register definition ===== */
#define DFSDM_FLT5FCR_IOSR_MASK                    BITS(0,7)                                   /*!< DFSDM FLT5FCR: IOSR Bit Mask */
#define DFSDM_FLT5FCR_IOSR_OFS                     0U                                          /*!< DFSDM FLT5FCR: IOSR Bit Offset */
#define DFSDM_FLT5FCR_IOSR(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5FCR: IOSR Bit Value */
#define DFSDM_FLT5FCR_FOSR_MASK                    BITS(16,25)                                   /*!< DFSDM FLT5FCR: FOSR Bit Mask */
#define DFSDM_FLT5FCR_FOSR_OFS                     16U                                          /*!< DFSDM FLT5FCR: FOSR Bit Offset */
#define DFSDM_FLT5FCR_FOSR(regval)                 (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< DFSDM FLT5FCR: FOSR Bit Value */
#define DFSDM_FLT5FCR_FORD_MASK                    BITS(29,31)                                   /*!< DFSDM FLT5FCR: FORD Bit Mask */
#define DFSDM_FLT5FCR_FORD_OFS                     29U                                          /*!< DFSDM FLT5FCR: FORD Bit Offset */
#define DFSDM_FLT5FCR_FORD(regval)                 (BITS(29,31) & ((uint32_t)(regval) << 29))        /*!< DFSDM FLT5FCR: FORD Bit Value */

 /* ===== DFSDM FLT5JDATAR Register definition ===== */
#define DFSDM_FLT5JDATAR_JDATACH                      BITS(0,2)
#define DFSDM_FLT5JDATAR_JDATA                        BITS(8,31)

 /* ===== DFSDM FLT5RDATAR Register definition ===== */
#define DFSDM_FLT5RDATAR_RDATACH                      BITS(0,2)
#define DFSDM_FLT5RDATAR_RPEND                        BIT(4)                                      /*!< Regular channel pending data Regular data in RDATA[23:0] was delayed due to an injected channel trigger during the conversion  */
#define DFSDM_FLT5RDATAR_RDATA                        BITS(8,31)

 /* ===== DFSDM FLT5AWHTR Register definition ===== */
#define DFSDM_FLT5AWHTR_BKAWH_MASK                   BITS(0,3)                                   /*!< DFSDM FLT5AWHTR: BKAWH Bit Mask */
#define DFSDM_FLT5AWHTR_BKAWH_OFS                    0U                                          /*!< DFSDM FLT5AWHTR: BKAWH Bit Offset */
#define DFSDM_FLT5AWHTR_BKAWH(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5AWHTR: BKAWH Bit Value */
#define DFSDM_FLT5AWHTR_AWHT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT5AWHTR: AWHT Bit Mask */
#define DFSDM_FLT5AWHTR_AWHT_OFS                     8U                                          /*!< DFSDM FLT5AWHTR: AWHT Bit Offset */
#define DFSDM_FLT5AWHTR_AWHT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT5AWHTR: AWHT Bit Value */

 /* ===== DFSDM FLT5AWLTR Register definition ===== */
#define DFSDM_FLT5AWLTR_BKAWL_MASK                   BITS(0,3)                                   /*!< DFSDM FLT5AWLTR: BKAWL Bit Mask */
#define DFSDM_FLT5AWLTR_BKAWL_OFS                    0U                                          /*!< DFSDM FLT5AWLTR: BKAWL Bit Offset */
#define DFSDM_FLT5AWLTR_BKAWL(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5AWLTR: BKAWL Bit Value */
#define DFSDM_FLT5AWLTR_AWLT_MASK                    BITS(8,31)                                   /*!< DFSDM FLT5AWLTR: AWLT Bit Mask */
#define DFSDM_FLT5AWLTR_AWLT_OFS                     8U                                          /*!< DFSDM FLT5AWLTR: AWLT Bit Offset */
#define DFSDM_FLT5AWLTR_AWLT(regval)                 (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT5AWLTR: AWLT Bit Value */

 /* ===== DFSDM FLT5AWSR Register definition ===== */
#define DFSDM_FLT5AWSR_AWLTF                        BITS(0,7)
#define DFSDM_FLT5AWSR_AWHTF                        BITS(8,15)

 /* ===== DFSDM FLT5AWCFR Register definition ===== */
#define DFSDM_FLT5AWCFR_CLRAWLTF_MASK                BITS(0,7)                                   /*!< DFSDM FLT5AWCFR: CLRAWLTF Bit Mask */
#define DFSDM_FLT5AWCFR_CLRAWLTF_OFS                 0U                                          /*!< DFSDM FLT5AWCFR: CLRAWLTF Bit Offset */
#define DFSDM_FLT5AWCFR_CLRAWLTF(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DFSDM FLT5AWCFR: CLRAWLTF Bit Value */
#define DFSDM_FLT5AWCFR_CLRAWHTF_MASK                BITS(8,15)                                   /*!< DFSDM FLT5AWCFR: CLRAWHTF Bit Mask */
#define DFSDM_FLT5AWCFR_CLRAWHTF_OFS                 8U                                          /*!< DFSDM FLT5AWCFR: CLRAWHTF Bit Offset */
#define DFSDM_FLT5AWCFR_CLRAWHTF(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DFSDM FLT5AWCFR: CLRAWHTF Bit Value */

 /* ===== DFSDM FLT5EXMAX Register definition ===== */
#define DFSDM_FLT5EXMAX_EXMAXCH                      BITS(0,2)
#define DFSDM_FLT5EXMAX_EXMAX                        BITS(8,31)

 /* ===== DFSDM FLT5EXMIN Register definition ===== */
#define DFSDM_FLT5EXMIN_EXMINCH                      BITS(0,2)
#define DFSDM_FLT5EXMIN_EXMIN                        BITS(8,31)

 /* ===== DFSDM FLT5CNVTIMR Register definition ===== */
#define DFSDM_FLT5CNVTIMR_CNVCNT                       BITS(4,31)

 /* ===== DFSDM HWCFGR Register definition ===== */
#define DFSDM_HWCFGR_NBT                          BITS(0,7)
#define DFSDM_HWCFGR_NBF                          BITS(8,15)

 /* ===== DFSDM VERR Register definition ===== */
#define DFSDM_VERR_VER                          BITS(0,31)

 /* ===== DFSDM ACTIVE Register definition ===== */
#define DFSDM_ACTIVE_ACTIVE                       BIT(0)                                      /*!< This register specifies the active flag of DFSDM */

#define DFSDM0_Channel0_BASE  (DFSDM0_BASE + 0x00UL)
#define DFSDM0_Channel1_BASE  (DFSDM0_BASE + 0x20UL)
#define DFSDM0_Channel2_BASE  (DFSDM0_BASE + 0x40UL)
#define DFSDM0_Channel3_BASE  (DFSDM0_BASE + 0x60UL)
#define DFSDM0_Channel4_BASE  (DFSDM0_BASE + 0x80UL)
#define DFSDM0_Channel5_BASE  (DFSDM0_BASE + 0xA0UL)
#define DFSDM0_Channel6_BASE  (DFSDM0_BASE + 0xC0UL)
#define DFSDM0_Channel7_BASE  (DFSDM0_BASE + 0xE0UL)
#define DFSDM0_Filter0_BASE   (DFSDM0_BASE + 0x000UL)
#define DFSDM0_Filter1_BASE   (DFSDM0_BASE + 0x080UL)
#define DFSDM0_Filter2_BASE   (DFSDM0_BASE + 0x100UL)
#define DFSDM0_Filter3_BASE   (DFSDM0_BASE + 0x180UL)
#define DFSDM0_Filter4_BASE   (DFSDM0_BASE + 0x200UL)
#define DFSDM0_Filter5_BASE   (DFSDM0_BASE + 0x280UL)
#define DFSDM0_Filter6_BASE   (DFSDM0_BASE + 0x300UL)
#define DFSDM0_Filter7_BASE   (DFSDM0_BASE + 0x380UL)

#define DFSDM0_Channel0     ((DFSDM_TypeDef *) DFSDM0_Channel0_BASE)
#define DFSDM0_Channel1     ((DFSDM_TypeDef *) DFSDM0_Channel1_BASE)
#define DFSDM0_Channel2     ((DFSDM_TypeDef *) DFSDM0_Channel2_BASE)
#define DFSDM0_Channel3     ((DFSDM_TypeDef *) DFSDM0_Channel3_BASE)
#define DFSDM0_Channel4     ((DFSDM_TypeDef *) DFSDM0_Channel4_BASE)
#define DFSDM0_Channel5     ((DFSDM_TypeDef *) DFSDM0_Channel5_BASE)
#define DFSDM0_Channel6     ((DFSDM_TypeDef *) DFSDM0_Channel6_BASE)
#define DFSDM0_Channel7     ((DFSDM_TypeDef *) DFSDM0_Channel7_BASE)
#define DFSDM0_Filter0      ((DFSDM_TypeDef *) DFSDM0_Filter0_BASE)
#define DFSDM0_Filter1      ((DFSDM_TypeDef *) DFSDM0_Filter1_BASE)
#define DFSDM0_Filter2      ((DFSDM_TypeDef *) DFSDM0_Filter2_BASE)
#define DFSDM0_Filter3      ((DFSDM_TypeDef *) DFSDM0_Filter3_BASE)
#define DFSDM0_Filter4      ((DFSDM_TypeDef *) DFSDM0_Filter4_BASE)
#define DFSDM0_Filter5      ((DFSDM_TypeDef *) DFSDM0_Filter5_BASE)
#define DFSDM0_Filter6      ((DFSDM_TypeDef *) DFSDM0_Filter6_BASE)
#define DFSDM0_Filter7      ((DFSDM_TypeDef *) DFSDM0_Filter7_BASE)

typedef enum
{
  HAL_OK       = 0x00,
  HAL_ERROR    = 0x01,
  HAL_BUSY     = 0x02,
  HAL_TIMEOUT  = 0x03
} HAL_StatusTypeDef;

typedef enum
{
  HAL_DFSDM_CHANNEL_STATE_RESET = 0x00U, /*!< DFSDM channel not initialized */
  HAL_DFSDM_CHANNEL_STATE_READY = 0x01U, /*!< DFSDM channel initialized and ready for use */
  HAL_DFSDM_CHANNEL_STATE_ERROR = 0xFFU  /*!< DFSDM channel state error */
}HAL_DFSDM_Channel_StateTypeDef;

/**
  * @brief  DFSDM channel output clock structure definition
  */
typedef struct
{
  FunctionalState Activation; /*!< Output clock enable/disable */
  uint32_t        Selection;  /*!< Output clock is system clock or audio clock.
                                   This parameter can be a value of @ref DFSDM_Channel_OuputClock */
  uint32_t        Divider;    /*!< Output clock divider.
                                   This parameter must be a number between Min_Data = 2 and Max_Data = 256 */
}DFSDM_Channel_OutputClockTypeDef;

/**
  * @brief  DFSDM channel input structure definition
  */
typedef struct
{
  uint32_t Multiplexer; /*!< Input is external serial inputs, internal register or ADC output.
                             ADC output is available only on STM32L451xx, STM32L452xx, STM32L462xx,
                             STM32L496xx, STM32L4A6xx products.
                             This parameter can be a value of @ref DFSDM_Channel_InputMultiplexer */
  uint32_t DataPacking; /*!< Standard, interleaved or dual mode for internal register.
                             This parameter can be a value of @ref DFSDM_Channel_DataPacking */
  uint32_t Pins;        /*!< Input pins are taken from same or following channel.
                             This parameter can be a value of @ref DFSDM_Channel_InputPins */
}DFSDM_Channel_InputTypeDef;

/**
  * @brief  DFSDM channel serial interface structure definition
  */
typedef struct
{
  uint32_t Type;     /*!< SPI or Manchester modes.
                          This parameter can be a value of @ref DFSDM_Channel_SerialInterfaceType */
  uint32_t SpiClock; /*!< SPI clock select (external or internal with different sampling point).
                          This parameter can be a value of @ref DFSDM_Channel_SpiClock */
}DFSDM_Channel_SerialInterfaceTypeDef;

/**
  * @brief  DFSDM channel analog watchdog structure definition
  */
typedef struct
{
  uint32_t FilterOrder;  /*!< Analog watchdog Sinc filter order.
                              This parameter can be a value of @ref DFSDM_Channel_AwdFilterOrder */
  uint32_t Oversampling; /*!< Analog watchdog filter oversampling ratio.
                              This parameter must be a number between Min_Data = 1 and Max_Data = 32 */
}DFSDM_Channel_AwdTypeDef;

/**
  * @brief  DFSDM channel init structure definition
  */
typedef struct
{
  DFSDM_Channel_OutputClockTypeDef     OutputClock;     /*!< DFSDM channel output clock parameters */
  DFSDM_Channel_InputTypeDef           Input;           /*!< DFSDM channel input parameters */
  DFSDM_Channel_SerialInterfaceTypeDef SerialInterface; /*!< DFSDM channel serial interface parameters */
  DFSDM_Channel_AwdTypeDef             Awd;             /*!< DFSDM channel analog watchdog parameters */
  int32_t                              Offset;          /*!< DFSDM channel offset.
                                                             This parameter must be a number between Min_Data = -8388608 and Max_Data = 8388607 */
  uint32_t                             RightBitShift;   /*!< DFSDM channel right bit shift.
                                                             This parameter must be a number between Min_Data = 0x00 and Max_Data = 0x1F */
}DFSDM_Channel_InitTypeDef;

/**
  * @brief  DFSDM channel handle structure definition
  */
typedef struct
{
  DFSDM_TypeDef          *Instance; /*!< DFSDM channel instance */
  DFSDM_Channel_InitTypeDef      Init;      /*!< DFSDM channel init parameters */
  HAL_DFSDM_Channel_StateTypeDef State;     /*!< DFSDM channel state */
}DFSDM_Channel_HandleTypeDef;

/**
  * @brief  HAL DFSDM Filter states definition
  */
typedef enum
{
  HAL_DFSDM_FILTER_STATE_RESET   = 0x00U, /*!< DFSDM filter not initialized */
  HAL_DFSDM_FILTER_STATE_READY   = 0x01U, /*!< DFSDM filter initialized and ready for use */
  HAL_DFSDM_FILTER_STATE_REG     = 0x02U, /*!< DFSDM filter regular conversion in progress */
  HAL_DFSDM_FILTER_STATE_INJ     = 0x03U, /*!< DFSDM filter injected conversion in progress */
  HAL_DFSDM_FILTER_STATE_REG_INJ = 0x04U, /*!< DFSDM filter regular and injected conversions in progress */
  HAL_DFSDM_FILTER_STATE_ERROR   = 0xFFU  /*!< DFSDM filter state error */
}HAL_DFSDM_Filter_StateTypeDef;

/**
  * @brief  DFSDM filter regular conversion parameters structure definition
  */
typedef struct
{
  uint32_t        Trigger;  /*!< Trigger used to start regular conversion: software or synchronous.
                                 This parameter can be a value of @ref DFSDM_Filter_Trigger */
  FunctionalState FastMode; /*!< Enable/disable fast mode for regular conversion */
  FunctionalState DmaMode;  /*!< Enable/disable DMA for regular conversion */
}DFSDM_Filter_RegularParamTypeDef;

/**
  * @brief  DFSDM filter injected conversion parameters structure definition
  */
typedef struct
{
  uint32_t        Trigger;        /*!< Trigger used to start injected conversion: software, external or synchronous.
                                       This parameter can be a value of @ref DFSDM_Filter_Trigger */
  FunctionalState ScanMode;       /*!< Enable/disable scanning mode for injected conversion */
  FunctionalState DmaMode;        /*!< Enable/disable DMA for injected conversion */
  uint32_t        ExtTrigger;     /*!< External trigger.
                                       This parameter can be a value of @ref DFSDM_Filter_ExtTrigger */
  uint32_t        ExtTriggerEdge; /*!< External trigger edge: rising, falling or both.
                                       This parameter can be a value of @ref DFSDM_Filter_ExtTriggerEdge */
}DFSDM_Filter_InjectedParamTypeDef;

/**
  * @brief  DFSDM filter parameters structure definition
  */
typedef struct
{
  uint32_t SincOrder;       /*!< Sinc filter order.
                                 This parameter can be a value of @ref DFSDM_Filter_SincOrder */
  uint32_t Oversampling;    /*!< Filter oversampling ratio.
                                 This parameter must be a number between Min_Data = 1 and Max_Data = 1024 */
  uint32_t IntOversampling; /*!< Integrator oversampling ratio.
                                 This parameter must be a number between Min_Data = 1 and Max_Data = 256 */
}DFSDM_Filter_FilterParamTypeDef;

/**
  * @brief  DFSDM filter init structure definition
  */
typedef struct
{
  DFSDM_Filter_RegularParamTypeDef  RegularParam;  /*!< DFSDM regular conversion parameters */
  DFSDM_Filter_InjectedParamTypeDef InjectedParam; /*!< DFSDM injected conversion parameters */
  DFSDM_Filter_FilterParamTypeDef   FilterParam;   /*!< DFSDM filter parameters */
}DFSDM_Filter_InitTypeDef;

/**
  * @brief  DFSDM filter handle structure definition
  */
typedef struct
{
  DFSDM_TypeDef          *Instance;           /*!< DFSDM filter instance */
  DFSDM_Filter_InitTypeDef      Init;                /*!< DFSDM filter init parameters */
  uint32_t                      RegularContMode;     /*!< Regular conversion continuous mode */
  uint32_t                      RegularTrigger;      /*!< Trigger used for regular conversion */
  uint32_t                      InjectedTrigger;     /*!< Trigger used for injected conversion */
  uint32_t                      ExtTriggerEdge;      /*!< Rising, falling or both edges selected */
  FunctionalState               InjectedScanMode;    /*!< Injected scanning mode */
  uint32_t                      InjectedChannelsNbr; /*!< Number of channels in injected sequence */
  uint32_t                      InjConvRemaining;    /*!< Injected conversions remaining */
  HAL_DFSDM_Filter_StateTypeDef State;               /*!< DFSDM filter state */
  uint32_t                      ErrorCode;           /*!< DFSDM filter error code */
}DFSDM_Filter_HandleTypeDef;

/**
  * @brief  DFSDM filter analog watchdog parameters structure definition
  */
typedef struct
{
  uint32_t DataSource;      /*!< Values from digital filter or from channel watchdog filter.
                                 This parameter can be a value of @ref DFSDM_Filter_AwdDataSource */
  uint32_t Channel;         /*!< Analog watchdog channel selection.
                                 This parameter can be a values combination of @ref DFSDM_Channel_Selection */
  int32_t  HighThreshold;   /*!< High threshold for the analog watchdog.
                                 This parameter must be a number between Min_Data = -8388608 and Max_Data = 8388607 */
  int32_t  LowThreshold;    /*!< Low threshold for the analog watchdog.
                                 This parameter must be a number between Min_Data = -8388608 and Max_Data = 8388607 */
  uint32_t HighBreakSignal; /*!< Break signal assigned to analog watchdog high threshold event.
                                 This parameter can be a values combination of @ref DFSDM_BreakSignals */
  uint32_t LowBreakSignal;  /*!< Break signal assigned to analog watchdog low threshold event.
                                 This parameter can be a values combination of @ref DFSDM_BreakSignals */
}DFSDM_Filter_AwdParamTypeDef;

#define DFSDM_FILTER_SW_TRIGGER   ((uint32_t)0x00000000U) /*!< Software trigger */
#define DFSDM_FILTER_SYNC_TRIGGER 0x00000001U /*!< Synchronous with DFSDM_FLT0 */
#define DFSDM_FILTER_EXT_TRIGGER  0x00000002U /*!< External trigger (only for injected conversion) */



/** @defgroup DFSDM_BreakSignals DFSDM break signals
  * @{
  */
#define DFSDM_NO_BREAK_SIGNAL 0x00000000U /*!< No break signal */
#define DFSDM_BREAK_SIGNAL_0  0x00000001U /*!< Break signal 0 */
#define DFSDM_BREAK_SIGNAL_1  0x00000002U /*!< Break signal 1 */
#define DFSDM_BREAK_SIGNAL_2  0x00000004U /*!< Break signal 2 */
#define DFSDM_BREAK_SIGNAL_3  0x00000008U /*!< Break signal 3 */


/** @defgroup DFSDM_Filter_ExtTriggerEdge DFSDM filter external trigger edge
  * @{
  */
#define DFSDM_FILTER_EXT_TRIG_RISING_EDGE   DFSDM_FLT0CR1_JEXTEN(1) /*!< External rising edge */
#define DFSDM_FILTER_EXT_TRIG_FALLING_EDGE  DFSDM_FLT0CR1_JEXTEN(2) /*!< External falling edge */
#define DFSDM_FILTER_EXT_TRIG_BOTH_EDGES    DFSDM_FLT0CR1_JEXTEN(3)   /*!< External rising and falling edges */





#define DFSDM_FILTER_ERROR_NONE             ((uint32_t)0x00000000U) /*!< No error */

#define DFSDM_CHANNEL_0                              ((uint32_t)0x00000001U)
#define DFSDM_CHANNEL_1                              ((uint32_t)0x00010002U)
#define DFSDM_CHANNEL_2                              ((uint32_t)0x00020004U)
#define DFSDM_CHANNEL_3                              ((uint32_t)0x00030008U)
#define DFSDM_CHANNEL_4                              ((uint32_t)0x00040010U)
#define DFSDM_CHANNEL_5                              ((uint32_t)0x00050020U)
#define DFSDM_CHANNEL_6                              ((uint32_t)0x00060040U)
#define DFSDM_CHANNEL_7                              ((uint32_t)0x00070080U)
#define DFSDM_CONTINUOUS_CONV_OFF            ((uint32_t)0x00000000U) /*!< Conversion are not continuous */
#define DFSDM_CONTINUOUS_CONV_ON             ((uint32_t)0x00000001U) /*!< Conversion are continuous */

void dfsdm_channel_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_channel_de_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_channel_msp_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_channel_msp_de_init(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
int16_t           dfsdm_channel_get_awd_value(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_channel_modify_offset(DFSDM_Channel_HandleTypeDef *hdfsdm_channel, int32_t Offset);
void dfsdm_filter_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_de_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_msp_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_msp_de_init(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_config_reg_channel(DFSDM_Filter_HandleTypeDef *hdfsdm_filter,
                                                   uint32_t                    Channel,
                                                   uint32_t                    ContinuousMode);
void dfsdm_filter_config_inj_channel(DFSDM_Filter_HandleTypeDef *hdfsdm_filter,
                                                   uint32_t                    Channel);
void dfsdm_filter_reg_conv_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_reg_conv_half_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_inj_conv_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_inj_conv_half_cplt_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_filter_awd_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter, uint32_t Channel, uint32_t Threshold);
void dfsdm_filter_error_callback(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
static uint32_t dfsdm_get_inj_channels_nbr(uint32_t Channels);
static uint32_t dfsdm_get_channel_from_instance(DFSDM_TypeDef* Instance);
void dfsdm_reg_conv_start(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
void dfsdm_reg_conv_stop(DFSDM_Filter_HandleTypeDef* hdfsdm_filter);
void dfsdm_inj_conv_start(DFSDM_Filter_HandleTypeDef* hdfsdm_filter);
void dfsdm_inj_conv_stop(DFSDM_Filter_HandleTypeDef* hdfsdm_filter);

void dfsdm_channel_poll_for_scd(const DFSDM_Channel_HandleTypeDef *hdfsdm_channel,uint32_t Timeout);
void dfsdm_channel_poll_for_ckab(const DFSDM_Channel_HandleTypeDef *hdfsdm_channel,uint32_t Timeout);

void dfsdm_channel_ckab_start_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_filter_awd_start_it(DFSDM_Filter_HandleTypeDef   *hdfsdm_filter,const DFSDM_Filter_AwdParamTypeDef *awdParam);
void dfsdm_channel_scd_start_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel,uint32_t Threshold,uint32_t BreakSignal);

void dfsdm_channel_scd_stop_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_channel_ckab_stop_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_filter_awd_stop_it(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);

FlagStatus dfsdm_get_it_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter, uint32_t DFSDM_IT);

uint32_t dfsdm_get_awtf_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);
uint32_t dfsdm_get_isr_status(DFSDM_Filter_HandleTypeDef *hdfsdm_filter);

void dfsdm_clear_channel_scd_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);
void dfsdm_clear_channel_ckab_it(DFSDM_Channel_HandleTypeDef *hdfsdm_channel);


void dfsdm_channel_data_inr(DFSDM_Channel_HandleTypeDef *hdfsdm_channel, uint32_t Data);

#ifdef __cplusplus
}
#endif

#endif
