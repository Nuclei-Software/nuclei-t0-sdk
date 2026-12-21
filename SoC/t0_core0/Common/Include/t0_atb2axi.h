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

#ifndef _T0_ATB2AXI_H_
#define _T0_ATB2AXI_H_

/*!
 * @file     t0atb2axi.h
 * @brief    This file contains all the functions prototypes for the ATB2AXI firmware
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "t0.h"

#define ATB2AXI_BASE_HI_OFFSET                                            0x0 /*!< The high 32bits of start address of trace transfer */
#define ATB2AXI_BASE_LO_OFFSET                                            0x4 /*!< The low 32bits of start address of trace transfer */
#define ATB2AXI_WLEN_OFFSET                                               0x8 /*!< The trace transfer address region */
#define ATB2AXI_ENA_OFFSET                                                0xc /*!< The trace transfer enable */
#define ATB2AXI_INTERRUPT_OFFSET                                          0x10 /*!< The trace interrupt enable */
#define ATB2AXI_MAXTIME_OFFSET                                            0x14 /*!< The trace max value count used to determine timeout */
#define ATB2AXI_EARLY_OFFSET                                              0x18 /*!< The trace early response config.The response of stream enginee can early return when this bit be set,otherwise normal return. */
#define ATB2AXI_ATOVF_OFFSET                                              0x1c /*!< The trace ATOVF status.This corresponding bit of register can be set when fifo of corresponding core has full. */
#define ATB2AXI_ENDOFSET_OFFSET                                           0x20 /*!< The trace transfer end address offsetThis register indicates the offset of the start address when in wrap mode,other wise indicates the start address of the next transmission. */
#define ATB2AXI_FLG_OFFSET                                                0x24 /*!< The trace transfer full flagThis register be set when the number of atb trace stream has reached WLEN. */
#define ATB2AXI_ONGOING_OFFSET                                            0x28 /*!< The trace active status of 32 cores. */
#define ATB2AXI_TIMEOUT_OFFSET                                            0x2c /*!< The trace core atb timeout of 32 cores.This corresponding bit of register can be set when atb_valid of corresponding core is low,and the duration has reached MAXTIME. */
#define ATB2AXI_IDLE_OFFSET                                               0x30 /*!< The trace FSM whether in IDLE status or not */
#define ATB2AXI_FIFO_OFFSET                                               0x34 /*!< The trace final fifo output valid status */
#define ATB2AXI_ATBDW_OFFSET                                              0x38 /*!< The trace atb data width */
#define ATB2AXI_REISSUE_OFFSET                                            0x3c /*!< The trace atb data reissue write data request */
#define ATB2AXI_COMPACT_OFFSET                                            0x40 /*!< The trace atb data compact mode */

 /* ===== ATB2AXI BASE_HI Register definition ===== */
#define ATB2AXI_BASE_HI_START_ADDR_MASK              BITS(0,3)                                   /*!< ATB2AXI BASE HI: START_ADDR Bit Mask */  
#define ATB2AXI_BASE_HI_START_ADDR_OFS               0U                                          /*!< ATB2AXI BASE HI: START_ADDR Bit Offset */
#define ATB2AXI_BASE_HI_START_ADDR(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI BASE HI: START_ADDR Bit Value */  
 
 /* ===== ATB2AXI BASE_LO Register definition ===== */
#define ATB2AXI_BASE_LO_START_ADDR_MASK              BITS(0,31)                                   /*!< ATB2AXI BASE LO: START_ADDR Bit Mask */  
#define ATB2AXI_BASE_LO_START_ADDR_OFS               0U                                          /*!< ATB2AXI BASE LO: START_ADDR Bit Offset */
#define ATB2AXI_BASE_LO_START_ADDR(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI BASE LO: START_ADDR Bit Value */  
 
 /* ===== ATB2AXI WLEN Register definition ===== */
#define ATB2AXI_WLEN_LENGTH_MASK                  BITS(0,31)                                   /*!< ATB2AXI WLEN: LENGTH Bit Mask */  
#define ATB2AXI_WLEN_LENGTH_OFS                   0U                                          /*!< ATB2AXI WLEN: LENGTH Bit Offset */
#define ATB2AXI_WLEN_LENGTH(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI WLEN: LENGTH Bit Value */  
 
 /* ===== ATB2AXI ENA Register definition ===== */
#define ATB2AXI_ENA_ENABLE                       BIT(0)                                      /*!< The trace transfer enable  - 1'b0: unactive: ATB2AXI unactive - 1'b1: active: ATB2AXI active */
#define ATB2AXI_ENA_ENABLE_OFS                   0U                                          /*!< ATB2AXI ENA: ENABLE Bit Offset */
#define ATB2AXI_ENA_ENABLE_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI ENA: ENABLE Bit Value */  
#define ATB2AXI_ENA_ENABLE_UNACTIVE                   0x0UL                                                 /*!< UNACTIVE */
#define ATB2AXI_ENA_ENABLE_ACTIVE                     BIT(0)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ena enable bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid enable bit.
  * \retval 1 This is a valid enable bit.
  */
#define IS_ATB2AXI_ENA_ENABLE(regval)                 (\
                                           ((regval) == ATB2AXI_ENA_ENABLE_UNACTIVE            ) || \
                                           ((regval) == ATB2AXI_ENA_ENABLE_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI INTERRUPT Register definition ===== */
#define ATB2AXI_INTERRUPT_INTERRUPT_MASK               BITS(0,31)                                   /*!< ATB2AXI INTERRUPT: INTERRUPT Bit Mask */  
#define ATB2AXI_INTERRUPT_INTERRUPT_OFS                0U                                          /*!< ATB2AXI INTERRUPT: INTERRUPT Bit Offset */
#define ATB2AXI_INTERRUPT_INTERRUPT(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI INTERRUPT: INTERRUPT Bit Value */  
#define ATB2AXI_INTERRUPT_INTERRUPT_UNACTIVE                ATB2AXI_INTERRUPT_INTERRUPT(0)                                             /*!< UNACTIVE */
#define ATB2AXI_INTERRUPT_INTERRUPT_ACTIVE                  ATB2AXI_INTERRUPT_INTERRUPT(1)                                             /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI interrupt interrupt bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid interrupt bits.
  * \retval 1 This is a valid interrupt bits.
  */
#define IS_ATB2AXI_INTERRUPT_INTERRUPT(regval)              (\
                                        ((regval) == ATB2AXI_INTERRUPT_INTERRUPT_UNACTIVE            ) || \
                                        ((regval) == ATB2AXI_INTERRUPT_INTERRUPT_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI MAXTIME Register definition ===== */
#define ATB2AXI_MAXTIME_MAXTIME_MASK                 BITS(0,31)                                   /*!< ATB2AXI MAXTIME: MAXTIME Bit Mask */  
#define ATB2AXI_MAXTIME_MAXTIME_OFS                  0U                                          /*!< ATB2AXI MAXTIME: MAXTIME Bit Offset */
#define ATB2AXI_MAXTIME_MAXTIME(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI MAXTIME: MAXTIME Bit Value */  
 
 /* ===== ATB2AXI EARLY Register definition ===== */
#define ATB2AXI_EARLY_RSP                          BIT(0)                                      /*!< The trace early response config - 1'b0: unactive: trace early response unactive - 1'b1: active: trace early response active */
#define ATB2AXI_EARLY_RSP_OFS                      0U                                          /*!< ATB2AXI EARLY: RSP Bit Offset */
#define ATB2AXI_EARLY_RSP_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI EARLY: RSP Bit Value */  
#define ATB2AXI_EARLY_RSP_UNACTIVE                      0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_EARLY_RSP_ACTIVE                        BIT(0)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI early rsp bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rsp bit.
  * \retval 1 This is a valid rsp bit.
  */
#define IS_ATB2AXI_EARLY_RSP(regval)                    (\
                                              ((regval) == ATB2AXI_EARLY_RSP_UNACTIVE            ) || \
                                              ((regval) == ATB2AXI_EARLY_RSP_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI ATOVF Register definition ===== */
#define ATB2AXI_ATOVF_0                            BIT(0)                                      /*!< The core0 trace ATOVF status - 1'b0: unactive: core0 ATOVF unactive - 1'b1: active: core0 ATVOF active */
#define ATB2AXI_ATOVF_0_OFS                        0U                                          /*!< ATB2AXI ATOVF: 0 Bit Offset */
#define ATB2AXI_ATOVF_0_VAL(regval)                    (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI ATOVF: 0 Bit Value */  
#define ATB2AXI_ATOVF_0_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_0_ACTIVE                          BIT(0)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 0 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 0 bit.
  * \retval 1 This is a valid 0 bit.
  */
#define IS_ATB2AXI_ATOVF_0(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_0_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_0_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_1                            BIT(1)                                      /*!< The core1 trace ATOVF status - 1'b0: unactive: core1 ATOVF unactive - 1'b1: active: core1 ATVOF active */
#define ATB2AXI_ATOVF_1_OFS                        1U                                          /*!< ATB2AXI ATOVF: 1 Bit Offset */
#define ATB2AXI_ATOVF_1_VAL(regval)                    (BIT(1) & ((uint32_t)(regval) << 1))        /*!< ATB2AXI ATOVF: 1 Bit Value */  
#define ATB2AXI_ATOVF_1_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_1_ACTIVE                          BIT(1)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 1 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 1 bit.
  * \retval 1 This is a valid 1 bit.
  */
#define IS_ATB2AXI_ATOVF_1(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_1_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_1_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_2                            BIT(2)                                      /*!< The core2 trace ATOVF status - 1'b0: unactive: core2 ATOVF unactive - 1'b1: active: core2 ATVOF active */
#define ATB2AXI_ATOVF_2_OFS                        2U                                          /*!< ATB2AXI ATOVF: 2 Bit Offset */
#define ATB2AXI_ATOVF_2_VAL(regval)                    (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ATB2AXI ATOVF: 2 Bit Value */  
#define ATB2AXI_ATOVF_2_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_2_ACTIVE                          BIT(2)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 2 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 2 bit.
  * \retval 1 This is a valid 2 bit.
  */
#define IS_ATB2AXI_ATOVF_2(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_2_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_2_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_3                            BIT(3)                                      /*!< The core3 trace ATOVF status - 1'b0: unactive: core3 ATOVF unactive - 1'b1: active: core3 ATVOF active */
#define ATB2AXI_ATOVF_3_OFS                        3U                                          /*!< ATB2AXI ATOVF: 3 Bit Offset */
#define ATB2AXI_ATOVF_3_VAL(regval)                    (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ATB2AXI ATOVF: 3 Bit Value */  
#define ATB2AXI_ATOVF_3_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_3_ACTIVE                          BIT(3)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 3 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 3 bit.
  * \retval 1 This is a valid 3 bit.
  */
#define IS_ATB2AXI_ATOVF_3(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_3_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_3_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_4                            BIT(4)                                      /*!< The core4 trace ATOVF status - 1'b0: unactive: core4 ATOVF unactive - 1'b1: active: core4 ATVOF active */
#define ATB2AXI_ATOVF_4_OFS                        4U                                          /*!< ATB2AXI ATOVF: 4 Bit Offset */
#define ATB2AXI_ATOVF_4_VAL(regval)                    (BIT(4) & ((uint32_t)(regval) << 4))        /*!< ATB2AXI ATOVF: 4 Bit Value */  
#define ATB2AXI_ATOVF_4_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_4_ACTIVE                          BIT(4)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 4 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 4 bit.
  * \retval 1 This is a valid 4 bit.
  */
#define IS_ATB2AXI_ATOVF_4(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_4_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_4_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_5                            BIT(5)                                      /*!< The core5 trace ATOVF status - 1'b0: unactive: core5 ATOVF unactive - 1'b1: active: core5 ATVOF active */
#define ATB2AXI_ATOVF_5_OFS                        5U                                          /*!< ATB2AXI ATOVF: 5 Bit Offset */
#define ATB2AXI_ATOVF_5_VAL(regval)                    (BIT(5) & ((uint32_t)(regval) << 5))        /*!< ATB2AXI ATOVF: 5 Bit Value */  
#define ATB2AXI_ATOVF_5_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_5_ACTIVE                          BIT(5)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 5 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 5 bit.
  * \retval 1 This is a valid 5 bit.
  */
#define IS_ATB2AXI_ATOVF_5(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_5_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_5_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_6                            BIT(6)                                      /*!< The core6 trace ATOVF status - 1'b0: unactive: core6 ATOVF unactive - 1'b1: active: core6 ATVOF active */
#define ATB2AXI_ATOVF_6_OFS                        6U                                          /*!< ATB2AXI ATOVF: 6 Bit Offset */
#define ATB2AXI_ATOVF_6_VAL(regval)                    (BIT(6) & ((uint32_t)(regval) << 6))        /*!< ATB2AXI ATOVF: 6 Bit Value */  
#define ATB2AXI_ATOVF_6_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_6_ACTIVE                          BIT(6)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 6 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 6 bit.
  * \retval 1 This is a valid 6 bit.
  */
#define IS_ATB2AXI_ATOVF_6(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_6_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_6_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_7                            BIT(7)                                      /*!< The core7 trace ATOVF status - 1'b0: unactive: core7 ATOVF unactive - 1'b1: active: core7 ATVOF active */
#define ATB2AXI_ATOVF_7_OFS                        7U                                          /*!< ATB2AXI ATOVF: 7 Bit Offset */
#define ATB2AXI_ATOVF_7_VAL(regval)                    (BIT(7) & ((uint32_t)(regval) << 7))        /*!< ATB2AXI ATOVF: 7 Bit Value */  
#define ATB2AXI_ATOVF_7_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_7_ACTIVE                          BIT(7)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 7 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 7 bit.
  * \retval 1 This is a valid 7 bit.
  */
#define IS_ATB2AXI_ATOVF_7(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_7_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_7_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_8                            BIT(8)                                      /*!< The core8 trace ATOVF status - 1'b0: unactive: core8 ATOVF unactive - 1'b1: active: core8 ATVOF active */
#define ATB2AXI_ATOVF_8_OFS                        8U                                          /*!< ATB2AXI ATOVF: 8 Bit Offset */
#define ATB2AXI_ATOVF_8_VAL(regval)                    (BIT(8) & ((uint32_t)(regval) << 8))        /*!< ATB2AXI ATOVF: 8 Bit Value */  
#define ATB2AXI_ATOVF_8_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_8_ACTIVE                          BIT(8)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 8 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 8 bit.
  * \retval 1 This is a valid 8 bit.
  */
#define IS_ATB2AXI_ATOVF_8(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_8_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_8_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_9                            BIT(9)                                      /*!< The core9 trace ATOVF status - 1'b0: unactive: core9 ATOVF unactive - 1'b1: active: core9 ATVOF active */
#define ATB2AXI_ATOVF_9_OFS                        9U                                          /*!< ATB2AXI ATOVF: 9 Bit Offset */
#define ATB2AXI_ATOVF_9_VAL(regval)                    (BIT(9) & ((uint32_t)(regval) << 9))        /*!< ATB2AXI ATOVF: 9 Bit Value */  
#define ATB2AXI_ATOVF_9_UNACTIVE                        0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_9_ACTIVE                          BIT(9)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 9 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 9 bit.
  * \retval 1 This is a valid 9 bit.
  */
#define IS_ATB2AXI_ATOVF_9(regval)                      (\
                                                ((regval) == ATB2AXI_ATOVF_9_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ATOVF_9_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_10                           BIT(10)                                      /*!< The core10 trace ATOVF status - 1'b0: unactive: core10 ATOVF unactive - 1'b1: active: core10 ATVOF active */
#define ATB2AXI_ATOVF_10_OFS                       10U                                          /*!< ATB2AXI ATOVF: 10 Bit Offset */
#define ATB2AXI_ATOVF_10_VAL(regval)                   (BIT(10) & ((uint32_t)(regval) << 10))        /*!< ATB2AXI ATOVF: 10 Bit Value */  
#define ATB2AXI_ATOVF_10_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_10_ACTIVE                         BIT(10)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 10 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 10 bit.
  * \retval 1 This is a valid 10 bit.
  */
#define IS_ATB2AXI_ATOVF_10(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_10_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_10_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_11                           BIT(11)                                      /*!< The core11 trace ATOVF status - 1'b0: unactive: core11 ATOVF unactive - 1'b1: active: core11 ATVOF active */
#define ATB2AXI_ATOVF_11_OFS                       11U                                          /*!< ATB2AXI ATOVF: 11 Bit Offset */
#define ATB2AXI_ATOVF_11_VAL(regval)                   (BIT(11) & ((uint32_t)(regval) << 11))        /*!< ATB2AXI ATOVF: 11 Bit Value */  
#define ATB2AXI_ATOVF_11_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_11_ACTIVE                         BIT(11)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 11 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 11 bit.
  * \retval 1 This is a valid 11 bit.
  */
#define IS_ATB2AXI_ATOVF_11(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_11_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_11_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_12                           BIT(12)                                      /*!< The core12 trace ATOVF status - 1'b0: unactive: core12 ATOVF unactive - 1'b1: active: core12 ATVOF active */
#define ATB2AXI_ATOVF_12_OFS                       12U                                          /*!< ATB2AXI ATOVF: 12 Bit Offset */
#define ATB2AXI_ATOVF_12_VAL(regval)                   (BIT(12) & ((uint32_t)(regval) << 12))        /*!< ATB2AXI ATOVF: 12 Bit Value */  
#define ATB2AXI_ATOVF_12_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_12_ACTIVE                         BIT(12)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 12 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 12 bit.
  * \retval 1 This is a valid 12 bit.
  */
#define IS_ATB2AXI_ATOVF_12(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_12_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_12_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_13                           BIT(13)                                      /*!< The core13 trace ATOVF status - 1'b0: unactive: core13 ATOVF unactive - 1'b1: active: core13 ATVOF active */
#define ATB2AXI_ATOVF_13_OFS                       13U                                          /*!< ATB2AXI ATOVF: 13 Bit Offset */
#define ATB2AXI_ATOVF_13_VAL(regval)                   (BIT(13) & ((uint32_t)(regval) << 13))        /*!< ATB2AXI ATOVF: 13 Bit Value */  
#define ATB2AXI_ATOVF_13_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_13_ACTIVE                         BIT(13)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 13 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 13 bit.
  * \retval 1 This is a valid 13 bit.
  */
#define IS_ATB2AXI_ATOVF_13(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_13_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_13_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_14                           BIT(14)                                      /*!< The core14 trace ATOVF status - 1'b0: unactive: core14 ATOVF unactive - 1'b1: active: core14 ATVOF active */
#define ATB2AXI_ATOVF_14_OFS                       14U                                          /*!< ATB2AXI ATOVF: 14 Bit Offset */
#define ATB2AXI_ATOVF_14_VAL(regval)                   (BIT(14) & ((uint32_t)(regval) << 14))        /*!< ATB2AXI ATOVF: 14 Bit Value */  
#define ATB2AXI_ATOVF_14_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_14_ACTIVE                         BIT(14)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 14 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 14 bit.
  * \retval 1 This is a valid 14 bit.
  */
#define IS_ATB2AXI_ATOVF_14(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_14_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_14_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_15                           BIT(15)                                      /*!< The core15 trace ATOVF status - 1'b0: unactive: core15 ATOVF unactive - 1'b1: active: core15 ATVOF active */
#define ATB2AXI_ATOVF_15_OFS                       15U                                          /*!< ATB2AXI ATOVF: 15 Bit Offset */
#define ATB2AXI_ATOVF_15_VAL(regval)                   (BIT(15) & ((uint32_t)(regval) << 15))        /*!< ATB2AXI ATOVF: 15 Bit Value */  
#define ATB2AXI_ATOVF_15_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_15_ACTIVE                         BIT(15)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 15 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 15 bit.
  * \retval 1 This is a valid 15 bit.
  */
#define IS_ATB2AXI_ATOVF_15(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_15_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_15_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_16                           BIT(16)                                      /*!< The core16 trace ATOVF status - 1'b0: unactive: core16 ATOVF unactive - 1'b1: active: core16 ATVOF active */
#define ATB2AXI_ATOVF_16_OFS                       16U                                          /*!< ATB2AXI ATOVF: 16 Bit Offset */
#define ATB2AXI_ATOVF_16_VAL(regval)                   (BIT(16) & ((uint32_t)(regval) << 16))        /*!< ATB2AXI ATOVF: 16 Bit Value */  
#define ATB2AXI_ATOVF_16_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_16_ACTIVE                         BIT(16)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 16 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 16 bit.
  * \retval 1 This is a valid 16 bit.
  */
#define IS_ATB2AXI_ATOVF_16(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_16_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_16_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_17                           BIT(17)                                      /*!< The core17 trace ATOVF status - 1'b0: unactive: core17 ATOVF unactive - 1'b1: active: core17 ATVOF active */
#define ATB2AXI_ATOVF_17_OFS                       17U                                          /*!< ATB2AXI ATOVF: 17 Bit Offset */
#define ATB2AXI_ATOVF_17_VAL(regval)                   (BIT(17) & ((uint32_t)(regval) << 17))        /*!< ATB2AXI ATOVF: 17 Bit Value */  
#define ATB2AXI_ATOVF_17_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_17_ACTIVE                         BIT(17)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 17 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 17 bit.
  * \retval 1 This is a valid 17 bit.
  */
#define IS_ATB2AXI_ATOVF_17(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_17_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_17_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_18                           BIT(18)                                      /*!< The core18 trace ATOVF status - 1'b0: unactive: core18 ATOVF unactive - 1'b1: active: core18 ATVOF active */
#define ATB2AXI_ATOVF_18_OFS                       18U                                          /*!< ATB2AXI ATOVF: 18 Bit Offset */
#define ATB2AXI_ATOVF_18_VAL(regval)                   (BIT(18) & ((uint32_t)(regval) << 18))        /*!< ATB2AXI ATOVF: 18 Bit Value */  
#define ATB2AXI_ATOVF_18_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_18_ACTIVE                         BIT(18)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 18 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 18 bit.
  * \retval 1 This is a valid 18 bit.
  */
#define IS_ATB2AXI_ATOVF_18(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_18_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_18_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_19                           BIT(19)                                      /*!< The core19 trace ATOVF status - 1'b0: unactive: core19 ATOVF unactive - 1'b1: active: core19 ATVOF active */
#define ATB2AXI_ATOVF_19_OFS                       19U                                          /*!< ATB2AXI ATOVF: 19 Bit Offset */
#define ATB2AXI_ATOVF_19_VAL(regval)                   (BIT(19) & ((uint32_t)(regval) << 19))        /*!< ATB2AXI ATOVF: 19 Bit Value */  
#define ATB2AXI_ATOVF_19_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_19_ACTIVE                         BIT(19)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 19 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 19 bit.
  * \retval 1 This is a valid 19 bit.
  */
#define IS_ATB2AXI_ATOVF_19(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_19_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_19_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_20                           BIT(20)                                      /*!< The core20 trace ATOVF status - 1'b0: unactive: core20 ATOVF unactive - 1'b1: active: core20 ATVOF active */
#define ATB2AXI_ATOVF_20_OFS                       20U                                          /*!< ATB2AXI ATOVF: 20 Bit Offset */
#define ATB2AXI_ATOVF_20_VAL(regval)                   (BIT(20) & ((uint32_t)(regval) << 20))        /*!< ATB2AXI ATOVF: 20 Bit Value */  
#define ATB2AXI_ATOVF_20_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_20_ACTIVE                         BIT(20)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 20 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 20 bit.
  * \retval 1 This is a valid 20 bit.
  */
#define IS_ATB2AXI_ATOVF_20(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_20_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_20_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_21                           BIT(21)                                      /*!< The core21 trace ATOVF status - 1'b0: unactive: core21 ATOVF unactive - 1'b1: active: core21 ATVOF active */
#define ATB2AXI_ATOVF_21_OFS                       21U                                          /*!< ATB2AXI ATOVF: 21 Bit Offset */
#define ATB2AXI_ATOVF_21_VAL(regval)                   (BIT(21) & ((uint32_t)(regval) << 21))        /*!< ATB2AXI ATOVF: 21 Bit Value */  
#define ATB2AXI_ATOVF_21_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_21_ACTIVE                         BIT(21)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 21 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 21 bit.
  * \retval 1 This is a valid 21 bit.
  */
#define IS_ATB2AXI_ATOVF_21(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_21_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_21_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_22                           BIT(22)                                      /*!< The core22 trace ATOVF status - 1'b0: unactive: core22 ATOVF unactive - 1'b1: active: core22 ATVOF active */
#define ATB2AXI_ATOVF_22_OFS                       22U                                          /*!< ATB2AXI ATOVF: 22 Bit Offset */
#define ATB2AXI_ATOVF_22_VAL(regval)                   (BIT(22) & ((uint32_t)(regval) << 22))        /*!< ATB2AXI ATOVF: 22 Bit Value */  
#define ATB2AXI_ATOVF_22_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_22_ACTIVE                         BIT(22)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 22 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 22 bit.
  * \retval 1 This is a valid 22 bit.
  */
#define IS_ATB2AXI_ATOVF_22(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_22_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_22_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_23                           BIT(23)                                      /*!< The core23 trace ATOVF status - 1'b0: unactive: core23 ATOVF unactive - 1'b1: active: core23 ATVOF active */
#define ATB2AXI_ATOVF_23_OFS                       23U                                          /*!< ATB2AXI ATOVF: 23 Bit Offset */
#define ATB2AXI_ATOVF_23_VAL(regval)                   (BIT(23) & ((uint32_t)(regval) << 23))        /*!< ATB2AXI ATOVF: 23 Bit Value */  
#define ATB2AXI_ATOVF_23_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_23_ACTIVE                         BIT(23)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 23 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 23 bit.
  * \retval 1 This is a valid 23 bit.
  */
#define IS_ATB2AXI_ATOVF_23(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_23_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_23_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_24                           BIT(24)                                      /*!< The core24 trace ATOVF status - 1'b0: unactive: core24 ATOVF unactive - 1'b1: active: core24 ATVOF active */
#define ATB2AXI_ATOVF_24_OFS                       24U                                          /*!< ATB2AXI ATOVF: 24 Bit Offset */
#define ATB2AXI_ATOVF_24_VAL(regval)                   (BIT(24) & ((uint32_t)(regval) << 24))        /*!< ATB2AXI ATOVF: 24 Bit Value */  
#define ATB2AXI_ATOVF_24_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_24_ACTIVE                         BIT(24)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 24 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 24 bit.
  * \retval 1 This is a valid 24 bit.
  */
#define IS_ATB2AXI_ATOVF_24(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_24_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_24_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_25                           BIT(25)                                      /*!< The core25 trace ATOVF status - 1'b0: unactive: core25 ATOVF unactive - 1'b1: active: core25 ATVOF active */
#define ATB2AXI_ATOVF_25_OFS                       25U                                          /*!< ATB2AXI ATOVF: 25 Bit Offset */
#define ATB2AXI_ATOVF_25_VAL(regval)                   (BIT(25) & ((uint32_t)(regval) << 25))        /*!< ATB2AXI ATOVF: 25 Bit Value */  
#define ATB2AXI_ATOVF_25_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_25_ACTIVE                         BIT(25)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 25 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 25 bit.
  * \retval 1 This is a valid 25 bit.
  */
#define IS_ATB2AXI_ATOVF_25(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_25_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_25_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_26                           BIT(26)                                      /*!< The core26 trace ATOVF status - 1'b0: unactive: core26 ATOVF unactive - 1'b1: active: core26 ATVOF active */
#define ATB2AXI_ATOVF_26_OFS                       26U                                          /*!< ATB2AXI ATOVF: 26 Bit Offset */
#define ATB2AXI_ATOVF_26_VAL(regval)                   (BIT(26) & ((uint32_t)(regval) << 26))        /*!< ATB2AXI ATOVF: 26 Bit Value */  
#define ATB2AXI_ATOVF_26_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_26_ACTIVE                         BIT(26)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 26 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 26 bit.
  * \retval 1 This is a valid 26 bit.
  */
#define IS_ATB2AXI_ATOVF_26(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_26_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_26_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_27                           BIT(27)                                      /*!< The core27 trace ATOVF status - 1'b0: unactive: core27 ATOVF unactive - 1'b1: active: core27 ATVOF active */
#define ATB2AXI_ATOVF_27_OFS                       27U                                          /*!< ATB2AXI ATOVF: 27 Bit Offset */
#define ATB2AXI_ATOVF_27_VAL(regval)                   (BIT(27) & ((uint32_t)(regval) << 27))        /*!< ATB2AXI ATOVF: 27 Bit Value */  
#define ATB2AXI_ATOVF_27_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_27_ACTIVE                         BIT(27)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 27 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 27 bit.
  * \retval 1 This is a valid 27 bit.
  */
#define IS_ATB2AXI_ATOVF_27(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_27_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_27_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_28                           BIT(28)                                      /*!< The core28 trace ATOVF status - 1'b0: unactive: core28 ATOVF unactive - 1'b1: active: core28 ATVOF active */
#define ATB2AXI_ATOVF_28_OFS                       28U                                          /*!< ATB2AXI ATOVF: 28 Bit Offset */
#define ATB2AXI_ATOVF_28_VAL(regval)                   (BIT(28) & ((uint32_t)(regval) << 28))        /*!< ATB2AXI ATOVF: 28 Bit Value */  
#define ATB2AXI_ATOVF_28_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_28_ACTIVE                         BIT(28)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 28 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 28 bit.
  * \retval 1 This is a valid 28 bit.
  */
#define IS_ATB2AXI_ATOVF_28(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_28_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_28_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_29                           BIT(29)                                      /*!< The core29 trace ATOVF status - 1'b0: unactive: core29 ATOVF unactive - 1'b1: active: core29 ATVOF active */
#define ATB2AXI_ATOVF_29_OFS                       29U                                          /*!< ATB2AXI ATOVF: 29 Bit Offset */
#define ATB2AXI_ATOVF_29_VAL(regval)                   (BIT(29) & ((uint32_t)(regval) << 29))        /*!< ATB2AXI ATOVF: 29 Bit Value */  
#define ATB2AXI_ATOVF_29_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_29_ACTIVE                         BIT(29)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 29 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 29 bit.
  * \retval 1 This is a valid 29 bit.
  */
#define IS_ATB2AXI_ATOVF_29(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_29_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_29_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_30                           BIT(30)                                      /*!< The core30 trace ATOVF status - 1'b0: unactive: core30 ATOVF unactive - 1'b1: active: core30 ATVOF active */
#define ATB2AXI_ATOVF_30_OFS                       30U                                          /*!< ATB2AXI ATOVF: 30 Bit Offset */
#define ATB2AXI_ATOVF_30_VAL(regval)                   (BIT(30) & ((uint32_t)(regval) << 30))        /*!< ATB2AXI ATOVF: 30 Bit Value */  
#define ATB2AXI_ATOVF_30_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_30_ACTIVE                         BIT(30)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 30 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 30 bit.
  * \retval 1 This is a valid 30 bit.
  */
#define IS_ATB2AXI_ATOVF_30(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_30_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_30_ACTIVE              )  \
                                                 )

#define ATB2AXI_ATOVF_31                           BIT(31)                                      /*!< The core31 trace ATOVF status - 1'b0: unactive: core31 ATOVF unactive - 1'b1: active: core31 ATVOF active */
#define ATB2AXI_ATOVF_31_OFS                       31U                                          /*!< ATB2AXI ATOVF: 31 Bit Offset */
#define ATB2AXI_ATOVF_31_VAL(regval)                   (BIT(31) & ((uint32_t)(regval) << 31))        /*!< ATB2AXI ATOVF: 31 Bit Value */  
#define ATB2AXI_ATOVF_31_UNACTIVE                       0x0UL                                               /*!< UNACTIVE */
#define ATB2AXI_ATOVF_31_ACTIVE                         BIT(31)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI atovf 31 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 31 bit.
  * \retval 1 This is a valid 31 bit.
  */
#define IS_ATB2AXI_ATOVF_31(regval)                     (\
                                               ((regval) == ATB2AXI_ATOVF_31_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ATOVF_31_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI ENDOFSET Register definition ===== */
#define ATB2AXI_ENDOFSET_ENDOFFSET_MASK               BITS(0,31)                                   /*!< ATB2AXI ENDOFSET: ENDOFFSET Bit Mask */  
#define ATB2AXI_ENDOFSET_ENDOFFSET_OFS                0U                                          /*!< ATB2AXI ENDOFSET: ENDOFFSET Bit Offset */
#define ATB2AXI_ENDOFSET_ENDOFFSET(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI ENDOFSET: ENDOFFSET Bit Value */  
 
 /* ===== ATB2AXI FLG Register definition ===== */
#define ATB2AXI_FLG_TRANSFER_FULL                BIT(0)                                      /*!< The trace transfer full flag */
#define ATB2AXI_FLG_TRANSFER_FULL_OFS            0U                                          /*!< ATB2AXI FLG: TRANSFER_FULL Bit Offset */
#define ATB2AXI_FLG_TRANSFER_FULL_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI FLG: TRANSFER_FULL Bit Value */  
 
 /* ===== ATB2AXI ONGOING Register definition ===== */
#define ATB2AXI_ONGOING_0                            BIT(0)                                      /*!< The core0 trace active status: - 1'b0:unactive: core0 trace unactive - 1'b1:active: core0 trace active */
#define ATB2AXI_ONGOING_0_UNACTIVE                        ((uint32_t)(0) << 0)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_0_ACTIVE                          ((uint32_t)(1) << 0)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 0 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 0 bit.
  * \retval 1 This is a valid 0 bit.
  */
#define IS_ATB2AXI_ONGOING_0(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_0_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_0_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_1                            BIT(1)                                      /*!< The core1 trace active status: - 1'b0:unactive: core1 trace unactive - 1'b1:active: core1 trace active */
#define ATB2AXI_ONGOING_1_UNACTIVE                        ((uint32_t)(0) << 1)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_1_ACTIVE                          ((uint32_t)(1) << 1)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 1 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 1 bit.
  * \retval 1 This is a valid 1 bit.
  */
#define IS_ATB2AXI_ONGOING_1(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_1_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_1_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_2                            BIT(2)                                      /*!< The core2 trace active status: - 1'b0:unactive: core2 trace unactive - 1'b1:active: core2 trace active */
#define ATB2AXI_ONGOING_2_UNACTIVE                        ((uint32_t)(0) << 2)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_2_ACTIVE                          ((uint32_t)(1) << 2)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 2 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 2 bit.
  * \retval 1 This is a valid 2 bit.
  */
#define IS_ATB2AXI_ONGOING_2(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_2_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_2_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_3                            BIT(3)                                      /*!< The core3 trace active status: - 1'b0:unactive: core3 trace unactive - 1'b1:active: core3 trace active */
#define ATB2AXI_ONGOING_3_UNACTIVE                        ((uint32_t)(0) << 3)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_3_ACTIVE                          ((uint32_t)(1) << 3)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 3 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 3 bit.
  * \retval 1 This is a valid 3 bit.
  */
#define IS_ATB2AXI_ONGOING_3(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_3_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_3_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_4                            BIT(4)                                      /*!< The core4 trace active status: - 1'b0:unactive: core4 trace unactive - 1'b1:active: core4 trace active */
#define ATB2AXI_ONGOING_4_UNACTIVE                        ((uint32_t)(0) << 4)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_4_ACTIVE                          ((uint32_t)(1) << 4)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 4 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 4 bit.
  * \retval 1 This is a valid 4 bit.
  */
#define IS_ATB2AXI_ONGOING_4(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_4_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_4_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_5                            BIT(5)                                      /*!< The core5 trace active status: - 1'b0:unactive: core5 trace unactive - 1'b1:active: core5 trace active */
#define ATB2AXI_ONGOING_5_UNACTIVE                        ((uint32_t)(0) << 5)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_5_ACTIVE                          ((uint32_t)(1) << 5)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 5 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 5 bit.
  * \retval 1 This is a valid 5 bit.
  */
#define IS_ATB2AXI_ONGOING_5(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_5_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_5_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_6                            BIT(6)                                      /*!< The core6 trace active status: - 1'b0:unactive: core6 trace unactive - 1'b1:active: core6 trace active */
#define ATB2AXI_ONGOING_6_UNACTIVE                        ((uint32_t)(0) << 6)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_6_ACTIVE                          ((uint32_t)(1) << 6)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 6 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 6 bit.
  * \retval 1 This is a valid 6 bit.
  */
#define IS_ATB2AXI_ONGOING_6(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_6_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_6_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_7                            BIT(7)                                      /*!< The core7 trace active status: - 1'b0:unactive: core7 trace unactive - 1'b1:active: core7 trace active */
#define ATB2AXI_ONGOING_7_UNACTIVE                        ((uint32_t)(0) << 7)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_7_ACTIVE                          ((uint32_t)(1) << 7)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 7 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 7 bit.
  * \retval 1 This is a valid 7 bit.
  */
#define IS_ATB2AXI_ONGOING_7(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_7_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_7_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_8                            BIT(8)                                      /*!< The core8 trace active status: - 1'b0:unactive: core8 trace unactive - 1'b1:active: core8 trace active */
#define ATB2AXI_ONGOING_8_UNACTIVE                        ((uint32_t)(0) << 8)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_8_ACTIVE                          ((uint32_t)(1) << 8)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 8 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 8 bit.
  * \retval 1 This is a valid 8 bit.
  */
#define IS_ATB2AXI_ONGOING_8(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_8_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_8_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_9                            BIT(9)                                      /*!< The core9 trace active status: - 1'b0:unactive: core9 trace unactive - 1'b1:active: core9 trace active */
#define ATB2AXI_ONGOING_9_UNACTIVE                        ((uint32_t)(0) << 9)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_9_ACTIVE                          ((uint32_t)(1) << 9)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 9 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 9 bit.
  * \retval 1 This is a valid 9 bit.
  */
#define IS_ATB2AXI_ONGOING_9(regval)                      (\
                                                ((regval) == ATB2AXI_ONGOING_9_UNACTIVE            ) || \
                                                ((regval) == ATB2AXI_ONGOING_9_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_10                           BIT(10)                                      /*!< The core10 trace active status: - 1'b0:unactive: core10 trace unactive - 1'b1:active: core10 trace active */
#define ATB2AXI_ONGOING_10_UNACTIVE                       ((uint32_t)(0) << 10)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_10_ACTIVE                         ((uint32_t)(1) << 10)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 10 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 10 bit.
  * \retval 1 This is a valid 10 bit.
  */
#define IS_ATB2AXI_ONGOING_10(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_10_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_10_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_11                           BIT(11)                                      /*!< The core11 trace active status: - 1'b0:unactive: core11 trace unactive - 1'b1:active: core11 trace active */
#define ATB2AXI_ONGOING_11_UNACTIVE                       ((uint32_t)(0) << 11)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_11_ACTIVE                         ((uint32_t)(1) << 11)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 11 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 11 bit.
  * \retval 1 This is a valid 11 bit.
  */
#define IS_ATB2AXI_ONGOING_11(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_11_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_11_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_12                           BIT(12)                                      /*!< The core12 trace active status: - 1'b0:unactive: core12 trace unactive - 1'b1:active: core12 trace active */
#define ATB2AXI_ONGOING_12_UNACTIVE                       ((uint32_t)(0) << 12)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_12_ACTIVE                         ((uint32_t)(1) << 12)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 12 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 12 bit.
  * \retval 1 This is a valid 12 bit.
  */
#define IS_ATB2AXI_ONGOING_12(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_12_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_12_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_13                           BIT(13)                                      /*!< The core13 trace active status: - 1'b0:unactive: core13 trace unactive - 1'b1:active: core13 trace active */
#define ATB2AXI_ONGOING_13_UNACTIVE                       ((uint32_t)(0) << 13)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_13_ACTIVE                         ((uint32_t)(1) << 13)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 13 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 13 bit.
  * \retval 1 This is a valid 13 bit.
  */
#define IS_ATB2AXI_ONGOING_13(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_13_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_13_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_14                           BIT(14)                                      /*!< The core14 trace active status: - 1'b0:unactive: core14 trace unactive - 1'b1:active: core14 trace active */
#define ATB2AXI_ONGOING_14_UNACTIVE                       ((uint32_t)(0) << 14)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_14_ACTIVE                         ((uint32_t)(1) << 14)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 14 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 14 bit.
  * \retval 1 This is a valid 14 bit.
  */
#define IS_ATB2AXI_ONGOING_14(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_14_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_14_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_15                           BIT(15)                                      /*!< The core15 trace active status: - 1'b0:unactive: core15 trace unactive - 1'b1:active: core15 trace active */
#define ATB2AXI_ONGOING_15_UNACTIVE                       ((uint32_t)(0) << 15)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_15_ACTIVE                         ((uint32_t)(1) << 15)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 15 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 15 bit.
  * \retval 1 This is a valid 15 bit.
  */
#define IS_ATB2AXI_ONGOING_15(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_15_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_15_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_16                           BIT(16)                                      /*!< The core16 trace active status: - 1'b0:unactive: core16 trace unactive - 1'b1:active: core16 trace active */
#define ATB2AXI_ONGOING_16_UNACTIVE                       ((uint32_t)(0) << 16)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_16_ACTIVE                         ((uint32_t)(1) << 16)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 16 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 16 bit.
  * \retval 1 This is a valid 16 bit.
  */
#define IS_ATB2AXI_ONGOING_16(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_16_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_16_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_17                           BIT(17)                                      /*!< The core17 trace active status: - 1'b0:unactive: core17 trace unactive - 1'b1:active: core17 trace active */
#define ATB2AXI_ONGOING_17_UNACTIVE                       ((uint32_t)(0) << 17)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_17_ACTIVE                         ((uint32_t)(1) << 17)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 17 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 17 bit.
  * \retval 1 This is a valid 17 bit.
  */
#define IS_ATB2AXI_ONGOING_17(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_17_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_17_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_18                           BIT(18)                                      /*!< The core18 trace active status: - 1'b0:unactive: core18 trace unactive - 1'b1:active: core18 trace active */
#define ATB2AXI_ONGOING_18_UNACTIVE                       ((uint32_t)(0) << 18)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_18_ACTIVE                         ((uint32_t)(1) << 18)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 18 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 18 bit.
  * \retval 1 This is a valid 18 bit.
  */
#define IS_ATB2AXI_ONGOING_18(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_18_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_18_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_19                           BIT(19)                                      /*!< The core19 trace active status: - 1'b0:unactive: core19 trace unactive - 1'b1:active: core19 trace active */
#define ATB2AXI_ONGOING_19_UNACTIVE                       ((uint32_t)(0) << 19)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_19_ACTIVE                         ((uint32_t)(1) << 19)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 19 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 19 bit.
  * \retval 1 This is a valid 19 bit.
  */
#define IS_ATB2AXI_ONGOING_19(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_19_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_19_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_20                           BIT(20)                                      /*!< The core20 trace active status: - 1'b0:unactive: core20 trace unactive - 1'b1:active: core20 trace active */
#define ATB2AXI_ONGOING_20_UNACTIVE                       ((uint32_t)(0) << 20)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_20_ACTIVE                         ((uint32_t)(1) << 20)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 20 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 20 bit.
  * \retval 1 This is a valid 20 bit.
  */
#define IS_ATB2AXI_ONGOING_20(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_20_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_20_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_21                           BIT(21)                                      /*!< The core21 trace active status: - 1'b0:unactive: core21 trace unactive - 1'b1:active: core21 trace active */
#define ATB2AXI_ONGOING_21_UNACTIVE                       ((uint32_t)(0) << 21)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_21_ACTIVE                         ((uint32_t)(1) << 21)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 21 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 21 bit.
  * \retval 1 This is a valid 21 bit.
  */
#define IS_ATB2AXI_ONGOING_21(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_21_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_21_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_22                           BIT(22)                                      /*!< The core22 trace active status: - 1'b0:unactive: core22 trace unactive - 1'b1:active: core22 trace active */
#define ATB2AXI_ONGOING_22_UNACTIVE                       ((uint32_t)(0) << 22)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_22_ACTIVE                         ((uint32_t)(1) << 22)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 22 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 22 bit.
  * \retval 1 This is a valid 22 bit.
  */
#define IS_ATB2AXI_ONGOING_22(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_22_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_22_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_23                           BIT(23)                                      /*!< The core23 trace active status: - 1'b0:unactive: core23 trace unactive - 1'b1:active: core23 trace active */
#define ATB2AXI_ONGOING_23_UNACTIVE                       ((uint32_t)(0) << 23)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_23_ACTIVE                         ((uint32_t)(1) << 23)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 23 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 23 bit.
  * \retval 1 This is a valid 23 bit.
  */
#define IS_ATB2AXI_ONGOING_23(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_23_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_23_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_24                           BIT(24)                                      /*!< The core24 trace active status: - 1'b0:unactive: core24 trace unactive - 1'b1:active: core24 trace active */
#define ATB2AXI_ONGOING_24_UNACTIVE                       ((uint32_t)(0) << 24)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_24_ACTIVE                         ((uint32_t)(1) << 24)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 24 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 24 bit.
  * \retval 1 This is a valid 24 bit.
  */
#define IS_ATB2AXI_ONGOING_24(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_24_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_24_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_25                           BIT(25)                                      /*!< The core25 trace active status: - 1'b0:unactive: core25 trace unactive - 1'b1:active: core25 trace active */
#define ATB2AXI_ONGOING_25_UNACTIVE                       ((uint32_t)(0) << 25)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_25_ACTIVE                         ((uint32_t)(1) << 25)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 25 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 25 bit.
  * \retval 1 This is a valid 25 bit.
  */
#define IS_ATB2AXI_ONGOING_25(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_25_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_25_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_26                           BIT(26)                                      /*!< The core26 trace active status: - 1'b0:unactive: core26 trace unactive - 1'b1:active: core26 trace active */
#define ATB2AXI_ONGOING_26_UNACTIVE                       ((uint32_t)(0) << 26)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_26_ACTIVE                         ((uint32_t)(1) << 26)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 26 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 26 bit.
  * \retval 1 This is a valid 26 bit.
  */
#define IS_ATB2AXI_ONGOING_26(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_26_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_26_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_27                           BIT(27)                                      /*!< The core27 trace active status: - 1'b0:unactive: core27 trace unactive - 1'b1:active: core27 trace active */
#define ATB2AXI_ONGOING_27_UNACTIVE                       ((uint32_t)(0) << 27)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_27_ACTIVE                         ((uint32_t)(1) << 27)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 27 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 27 bit.
  * \retval 1 This is a valid 27 bit.
  */
#define IS_ATB2AXI_ONGOING_27(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_27_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_27_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_28                           BIT(28)                                      /*!< The core28 trace active status: - 1'b0:unactive: core28 trace unactive - 1'b1:active: core28 trace active */
#define ATB2AXI_ONGOING_28_UNACTIVE                       ((uint32_t)(0) << 28)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_28_ACTIVE                         ((uint32_t)(1) << 28)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 28 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 28 bit.
  * \retval 1 This is a valid 28 bit.
  */
#define IS_ATB2AXI_ONGOING_28(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_28_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_28_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_29                           BIT(29)                                      /*!< The core29 trace active status: - 1'b0:unactive: core29 trace unactive - 1'b1:active: core29 trace active */
#define ATB2AXI_ONGOING_29_UNACTIVE                       ((uint32_t)(0) << 29)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_29_ACTIVE                         ((uint32_t)(1) << 29)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 29 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 29 bit.
  * \retval 1 This is a valid 29 bit.
  */
#define IS_ATB2AXI_ONGOING_29(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_29_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_29_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_30                           BIT(30)                                      /*!< The core30 trace active status: - 1'b0:unactive: core30 trace unactive - 1'b1:active: core30 trace active */
#define ATB2AXI_ONGOING_30_UNACTIVE                       ((uint32_t)(0) << 30)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_30_ACTIVE                         ((uint32_t)(1) << 30)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 30 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 30 bit.
  * \retval 1 This is a valid 30 bit.
  */
#define IS_ATB2AXI_ONGOING_30(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_30_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_30_ACTIVE              )  \
                                                 )

#define ATB2AXI_ONGOING_31                           BIT(31)                                      /*!< The core31 trace active status: - 1'b0:unactive: core31 trace unactive - 1'b1:active: core31 trace active */
#define ATB2AXI_ONGOING_31_UNACTIVE                       ((uint32_t)(0) << 31)                                               /*!< UNACTIVE */
#define ATB2AXI_ONGOING_31_ACTIVE                         ((uint32_t)(1) << 31)                                               /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI ongoing 31 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid 31 bit.
  * \retval 1 This is a valid 31 bit.
  */
#define IS_ATB2AXI_ONGOING_31(regval)                     (\
                                               ((regval) == ATB2AXI_ONGOING_31_UNACTIVE            ) || \
                                               ((regval) == ATB2AXI_ONGOING_31_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI TIMEOUT Register definition ===== */
#define ATB2AXI_TIMEOUT_FLG0                         BIT(0)                                      /*!< The core0 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG0_OFS                     0U                                          /*!< ATB2AXI TIMEOUT: FLG0 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG0_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI TIMEOUT: FLG0 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG0_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG0_ACTIVE                       BIT(0)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg0 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg0 bit.
  * \retval 1 This is a valid flg0 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG0(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG0_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG0_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG1                         BIT(1)                                      /*!< The core1 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG1_OFS                     1U                                          /*!< ATB2AXI TIMEOUT: FLG1 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG1_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< ATB2AXI TIMEOUT: FLG1 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG1_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG1_ACTIVE                       BIT(1)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg1 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg1 bit.
  * \retval 1 This is a valid flg1 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG1(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG1_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG1_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG2                         BIT(2)                                      /*!< The core2 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG2_OFS                     2U                                          /*!< ATB2AXI TIMEOUT: FLG2 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG2_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ATB2AXI TIMEOUT: FLG2 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG2_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG2_ACTIVE                       BIT(2)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg2 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg2 bit.
  * \retval 1 This is a valid flg2 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG2(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG2_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG2_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG3                         BIT(3)                                      /*!< The core3 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG3_OFS                     3U                                          /*!< ATB2AXI TIMEOUT: FLG3 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG3_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ATB2AXI TIMEOUT: FLG3 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG3_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG3_ACTIVE                       BIT(3)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg3 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg3 bit.
  * \retval 1 This is a valid flg3 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG3(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG3_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG3_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG4                         BIT(4)                                      /*!< The core4 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG4_OFS                     4U                                          /*!< ATB2AXI TIMEOUT: FLG4 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG4_VAL(regval)                 (BIT(4) & ((uint32_t)(regval) << 4))        /*!< ATB2AXI TIMEOUT: FLG4 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG4_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG4_ACTIVE                       BIT(4)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg4 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg4 bit.
  * \retval 1 This is a valid flg4 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG4(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG4_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG4_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG5                         BIT(5)                                      /*!< The core5 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG5_OFS                     5U                                          /*!< ATB2AXI TIMEOUT: FLG5 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG5_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< ATB2AXI TIMEOUT: FLG5 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG5_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG5_ACTIVE                       BIT(5)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg5 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg5 bit.
  * \retval 1 This is a valid flg5 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG5(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG5_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG5_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG6                         BIT(6)                                      /*!< The core6 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG6_OFS                     6U                                          /*!< ATB2AXI TIMEOUT: FLG6 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG6_VAL(regval)                 (BIT(6) & ((uint32_t)(regval) << 6))        /*!< ATB2AXI TIMEOUT: FLG6 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG6_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG6_ACTIVE                       BIT(6)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg6 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg6 bit.
  * \retval 1 This is a valid flg6 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG6(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG6_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG6_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG7                         BIT(7)                                      /*!< The core7 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG7_OFS                     7U                                          /*!< ATB2AXI TIMEOUT: FLG7 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG7_VAL(regval)                 (BIT(7) & ((uint32_t)(regval) << 7))        /*!< ATB2AXI TIMEOUT: FLG7 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG7_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG7_ACTIVE                       BIT(7)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg7 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg7 bit.
  * \retval 1 This is a valid flg7 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG7(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG7_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG7_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG8                         BIT(8)                                      /*!< The core8 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG8_OFS                     8U                                          /*!< ATB2AXI TIMEOUT: FLG8 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG8_VAL(regval)                 (BIT(8) & ((uint32_t)(regval) << 8))        /*!< ATB2AXI TIMEOUT: FLG8 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG8_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG8_ACTIVE                       BIT(8)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg8 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg8 bit.
  * \retval 1 This is a valid flg8 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG8(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG8_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG8_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG9                         BIT(9)                                      /*!< The core9 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG9_OFS                     9U                                          /*!< ATB2AXI TIMEOUT: FLG9 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG9_VAL(regval)                 (BIT(9) & ((uint32_t)(regval) << 9))        /*!< ATB2AXI TIMEOUT: FLG9 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG9_UNACTIVE                     0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG9_ACTIVE                       BIT(9)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg9 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg9 bit.
  * \retval 1 This is a valid flg9 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG9(regval)                   (\
                                             ((regval) == ATB2AXI_TIMEOUT_FLG9_UNACTIVE            ) || \
                                             ((regval) == ATB2AXI_TIMEOUT_FLG9_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG10                        BIT(10)                                      /*!< The core10 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG10_OFS                    10U                                          /*!< ATB2AXI TIMEOUT: FLG10 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG10_VAL(regval)                (BIT(10) & ((uint32_t)(regval) << 10))        /*!< ATB2AXI TIMEOUT: FLG10 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG10_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG10_ACTIVE                      BIT(10)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg10 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg10 bit.
  * \retval 1 This is a valid flg10 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG10(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG10_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG10_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG11                        BIT(11)                                      /*!< The core11 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG11_OFS                    11U                                          /*!< ATB2AXI TIMEOUT: FLG11 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG11_VAL(regval)                (BIT(11) & ((uint32_t)(regval) << 11))        /*!< ATB2AXI TIMEOUT: FLG11 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG11_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG11_ACTIVE                      BIT(11)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg11 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg11 bit.
  * \retval 1 This is a valid flg11 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG11(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG11_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG11_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG12                        BIT(12)                                      /*!< The core12 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG12_OFS                    12U                                          /*!< ATB2AXI TIMEOUT: FLG12 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG12_VAL(regval)                (BIT(12) & ((uint32_t)(regval) << 12))        /*!< ATB2AXI TIMEOUT: FLG12 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG12_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG12_ACTIVE                      BIT(12)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg12 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg12 bit.
  * \retval 1 This is a valid flg12 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG12(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG12_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG12_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG13                        BIT(13)                                      /*!< The core13 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG13_OFS                    13U                                          /*!< ATB2AXI TIMEOUT: FLG13 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG13_VAL(regval)                (BIT(13) & ((uint32_t)(regval) << 13))        /*!< ATB2AXI TIMEOUT: FLG13 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG13_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG13_ACTIVE                      BIT(13)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg13 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg13 bit.
  * \retval 1 This is a valid flg13 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG13(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG13_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG13_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG14                        BIT(14)                                      /*!< The core14 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG14_OFS                    14U                                          /*!< ATB2AXI TIMEOUT: FLG14 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG14_VAL(regval)                (BIT(14) & ((uint32_t)(regval) << 14))        /*!< ATB2AXI TIMEOUT: FLG14 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG14_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG14_ACTIVE                      BIT(14)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg14 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg14 bit.
  * \retval 1 This is a valid flg14 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG14(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG14_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG14_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG15                        BIT(15)                                      /*!< The core15 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG15_OFS                    15U                                          /*!< ATB2AXI TIMEOUT: FLG15 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG15_VAL(regval)                (BIT(15) & ((uint32_t)(regval) << 15))        /*!< ATB2AXI TIMEOUT: FLG15 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG15_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG15_ACTIVE                      BIT(15)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg15 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg15 bit.
  * \retval 1 This is a valid flg15 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG15(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG15_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG15_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG16                        BIT(16)                                      /*!< The core16 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG16_OFS                    16U                                          /*!< ATB2AXI TIMEOUT: FLG16 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG16_VAL(regval)                (BIT(16) & ((uint32_t)(regval) << 16))        /*!< ATB2AXI TIMEOUT: FLG16 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG16_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG16_ACTIVE                      BIT(16)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg16 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg16 bit.
  * \retval 1 This is a valid flg16 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG16(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG16_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG16_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG17                        BIT(17)                                      /*!< The core17 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG17_OFS                    17U                                          /*!< ATB2AXI TIMEOUT: FLG17 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG17_VAL(regval)                (BIT(17) & ((uint32_t)(regval) << 17))        /*!< ATB2AXI TIMEOUT: FLG17 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG17_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG17_ACTIVE                      BIT(17)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg17 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg17 bit.
  * \retval 1 This is a valid flg17 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG17(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG17_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG17_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG18                        BIT(18)                                      /*!< The core18 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG18_OFS                    18U                                          /*!< ATB2AXI TIMEOUT: FLG18 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG18_VAL(regval)                (BIT(18) & ((uint32_t)(regval) << 18))        /*!< ATB2AXI TIMEOUT: FLG18 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG18_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG18_ACTIVE                      BIT(18)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg18 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg18 bit.
  * \retval 1 This is a valid flg18 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG18(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG18_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG18_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG19                        BIT(19)                                      /*!< The core19 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG19_OFS                    19U                                          /*!< ATB2AXI TIMEOUT: FLG19 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG19_VAL(regval)                (BIT(19) & ((uint32_t)(regval) << 19))        /*!< ATB2AXI TIMEOUT: FLG19 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG19_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG19_ACTIVE                      BIT(19)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg19 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg19 bit.
  * \retval 1 This is a valid flg19 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG19(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG19_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG19_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG20                        BIT(20)                                      /*!< The core20 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG20_OFS                    20U                                          /*!< ATB2AXI TIMEOUT: FLG20 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG20_VAL(regval)                (BIT(20) & ((uint32_t)(regval) << 20))        /*!< ATB2AXI TIMEOUT: FLG20 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG20_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG20_ACTIVE                      BIT(20)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg20 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg20 bit.
  * \retval 1 This is a valid flg20 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG20(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG20_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG20_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG21                        BIT(21)                                      /*!< The core21 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG21_OFS                    21U                                          /*!< ATB2AXI TIMEOUT: FLG21 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG21_VAL(regval)                (BIT(21) & ((uint32_t)(regval) << 21))        /*!< ATB2AXI TIMEOUT: FLG21 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG21_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG21_ACTIVE                      BIT(21)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg21 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg21 bit.
  * \retval 1 This is a valid flg21 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG21(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG21_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG21_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG22                        BIT(22)                                      /*!< The core22 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG22_OFS                    22U                                          /*!< ATB2AXI TIMEOUT: FLG22 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG22_VAL(regval)                (BIT(22) & ((uint32_t)(regval) << 22))        /*!< ATB2AXI TIMEOUT: FLG22 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG22_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG22_ACTIVE                      BIT(22)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg22 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg22 bit.
  * \retval 1 This is a valid flg22 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG22(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG22_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG22_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG23                        BIT(23)                                      /*!< The core23 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG23_OFS                    23U                                          /*!< ATB2AXI TIMEOUT: FLG23 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG23_VAL(regval)                (BIT(23) & ((uint32_t)(regval) << 23))        /*!< ATB2AXI TIMEOUT: FLG23 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG23_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG23_ACTIVE                      BIT(23)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg23 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg23 bit.
  * \retval 1 This is a valid flg23 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG23(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG23_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG23_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG24                        BIT(24)                                      /*!< The core24 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG24_OFS                    24U                                          /*!< ATB2AXI TIMEOUT: FLG24 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG24_VAL(regval)                (BIT(24) & ((uint32_t)(regval) << 24))        /*!< ATB2AXI TIMEOUT: FLG24 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG24_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG24_ACTIVE                      BIT(24)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg24 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg24 bit.
  * \retval 1 This is a valid flg24 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG24(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG24_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG24_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG25                        BIT(25)                                      /*!< The core25 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG25_OFS                    25U                                          /*!< ATB2AXI TIMEOUT: FLG25 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG25_VAL(regval)                (BIT(25) & ((uint32_t)(regval) << 25))        /*!< ATB2AXI TIMEOUT: FLG25 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG25_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG25_ACTIVE                      BIT(25)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg25 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg25 bit.
  * \retval 1 This is a valid flg25 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG25(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG25_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG25_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG26                        BIT(26)                                      /*!< The core26 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG26_OFS                    26U                                          /*!< ATB2AXI TIMEOUT: FLG26 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG26_VAL(regval)                (BIT(26) & ((uint32_t)(regval) << 26))        /*!< ATB2AXI TIMEOUT: FLG26 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG26_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG26_ACTIVE                      BIT(26)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg26 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg26 bit.
  * \retval 1 This is a valid flg26 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG26(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG26_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG26_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG27                        BIT(27)                                      /*!< The core27 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG27_OFS                    27U                                          /*!< ATB2AXI TIMEOUT: FLG27 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG27_VAL(regval)                (BIT(27) & ((uint32_t)(regval) << 27))        /*!< ATB2AXI TIMEOUT: FLG27 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG27_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG27_ACTIVE                      BIT(27)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg27 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg27 bit.
  * \retval 1 This is a valid flg27 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG27(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG27_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG27_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG28                        BIT(28)                                      /*!< The core28 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG28_OFS                    28U                                          /*!< ATB2AXI TIMEOUT: FLG28 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG28_VAL(regval)                (BIT(28) & ((uint32_t)(regval) << 28))        /*!< ATB2AXI TIMEOUT: FLG28 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG28_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG28_ACTIVE                      BIT(28)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg28 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg28 bit.
  * \retval 1 This is a valid flg28 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG28(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG28_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG28_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG29                        BIT(29)                                      /*!< The core29 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG29_OFS                    29U                                          /*!< ATB2AXI TIMEOUT: FLG29 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG29_VAL(regval)                (BIT(29) & ((uint32_t)(regval) << 29))        /*!< ATB2AXI TIMEOUT: FLG29 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG29_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG29_ACTIVE                      BIT(29)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg29 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg29 bit.
  * \retval 1 This is a valid flg29 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG29(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG29_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG29_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG30                        BIT(30)                                      /*!< The core30 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG30_OFS                    30U                                          /*!< ATB2AXI TIMEOUT: FLG30 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG30_VAL(regval)                (BIT(30) & ((uint32_t)(regval) << 30))        /*!< ATB2AXI TIMEOUT: FLG30 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG30_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG30_ACTIVE                      BIT(30)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg30 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg30 bit.
  * \retval 1 This is a valid flg30 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG30(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG30_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG30_ACTIVE              )  \
                                                 )

#define ATB2AXI_TIMEOUT_FLG31                        BIT(31)                                      /*!< The core31 atb timeout - 1'b0:unactive: unactive flag - 1'b1:active: active flag */
#define ATB2AXI_TIMEOUT_FLG31_OFS                    31U                                          /*!< ATB2AXI TIMEOUT: FLG31 Bit Offset */
#define ATB2AXI_TIMEOUT_FLG31_VAL(regval)                (BIT(31) & ((uint32_t)(regval) << 31))        /*!< ATB2AXI TIMEOUT: FLG31 Bit Value */  
#define ATB2AXI_TIMEOUT_FLG31_UNACTIVE                    0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_TIMEOUT_FLG31_ACTIVE                      BIT(31)                                                  /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI timeout flg31 bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid flg31 bit.
  * \retval 1 This is a valid flg31 bit.
  */
#define IS_ATB2AXI_TIMEOUT_FLG31(regval)                  (\
                                            ((regval) == ATB2AXI_TIMEOUT_FLG31_UNACTIVE            ) || \
                                            ((regval) == ATB2AXI_TIMEOUT_FLG31_ACTIVE              )  \
                                                 )

 /* ===== ATB2AXI IDLE Register definition ===== */
#define ATB2AXI_IDLE_FLAG                         BIT(0)                                      /*!< The trace FSM whether in IDLE status or not */
 
 /* ===== ATB2AXI FIFO Register definition ===== */
#define ATB2AXI_FIFO_VLD                          BIT(0)                                      /*!< The trace final fifo output valid status */
 
 /* ===== ATB2AXI ATBDW Register definition ===== */
#define ATB2AXI_ATBDW_ATBDW                        BITS(0,7)                
 
 /* ===== ATB2AXI REISSUE Register definition ===== */
#define ATB2AXI_REISSUE_WRAP                         BIT(0)                                      /*!< The trace atb data reissue write data request */
#define ATB2AXI_REISSUE_WRAP_OFS                     0U                                          /*!< ATB2AXI REISSUE: WRAP Bit Offset */
#define ATB2AXI_REISSUE_WRAP_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI REISSUE: WRAP Bit Value */  
 
 /* ===== ATB2AXI COMPACT Register definition ===== */
#define ATB2AXI_COMPACT_COMPACT                      BIT(0)                                      /*!< The trace atb data compact mode - 1'b0:unactive: atb2axi not in compact mode - 1'b1:active: atb2axi in compact mode */
#define ATB2AXI_COMPACT_COMPACT_OFS                  0U                                          /*!< ATB2AXI COMPACT: COMPACT Bit Offset */
#define ATB2AXI_COMPACT_COMPACT_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ATB2AXI COMPACT: COMPACT Bit Value */  
#define ATB2AXI_COMPACT_COMPACT_UNACTIVE                  0x0UL                                             /*!< UNACTIVE */
#define ATB2AXI_COMPACT_COMPACT_ACTIVE                    BIT(0)                                                   /*!< ACTIVE */

/**
  * \brief Check the ATB2AXI compact compact bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid compact bit.
  * \retval 1 This is a valid compact bit.
  */
#define IS_ATB2AXI_COMPACT_COMPACT(regval)                (\
                                          ((regval) == ATB2AXI_COMPACT_COMPACT_UNACTIVE            ) || \
                                          ((regval) == ATB2AXI_COMPACT_COMPACT_ACTIVE              )  \
                                                 )

#ifdef __cplusplus
}
#endif

#endif
/* _T0_ATB2AXI_H_ */
