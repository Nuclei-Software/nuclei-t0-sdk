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

#ifndef _T0_CORDIC_H
#define _T0_CORDIC_H

/*!
 * @file     t0_cordic.h
 * @brief    This file contains all the functions prototypes for the CORDIC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include "t0.h"

typedef enum
{
  HAL_CORDIC_STATE_RESET     = 0x00U,  /*!< CORDIC not yet initialized or disabled */
  HAL_CORDIC_STATE_READY     = 0x01U,  /*!< CORDIC initialized and ready for use   */
  HAL_CORDIC_STATE_BUSY      = 0x02U,  /*!< CORDIC internal process is ongoing     */
  HAL_CORDIC_STATE_ERROR     = 0x03U   /*!< CORDIC error state                     */
} HAL_CORDIC_StateTypeDef;

/**
  * @brief  CORDIC Config Structure definition
  */
typedef struct
{
  uint32_t   Function;     /*!< Function
                                This parameter can be a value of @ref CORDIC_Function */

  uint32_t   Scale;        /*!< Scaling factor
                                This parameter can be a value of @ref CORDIC_Scale */

  uint32_t   InSize;       /*!< Width of input data
                                This parameter can be a value of @ref CORDIC_In_Size */

  uint32_t   OutSize;      /*!< Width of output data
                                This parameter can be a value of @ref CORDIC_Out_Size */

  uint32_t   NbWrite;      /*!< Number of 32-bit write expected for one calculation
                                This parameter can be a value of @ref CORDIC_Nb_Write */

  uint32_t   NbRead;       /*!< Number of 32-bit read expected after one calculation
                                This parameter can be a value of @ref CORDIC_Nb_Read */

  uint32_t   Precision;    /*!< Number of cycles for calculation
                                This parameter can be a value of @ref CORDIC_Precision_In_Cycles_Number */

  uint32_t   dmaren;    /*!< Number of cycles for calculation
                                This parameter can be a value of @ref CORDIC_Precision_In_Cycles_Number */

  uint32_t   dmawen;    /*!< Number of cycles for calculation
                                This parameter can be a value of @ref CORDIC_Precision_In_Cycles_Number */
} CORDIC_InitTypeDef;

/**
  * @brief  HAL CORDIC Callback ID enumeration definition
  */
typedef enum
{
  HAL_CORDIC_ERROR_CB_ID             = 0x00U,    /*!< CORDIC error callback ID */
  HAL_CORDIC_CALCULATE_CPLT_CB_ID    = 0x01U,    /*!< CORDIC calculate complete callback ID */

  HAL_CORDIC_MSPINIT_CB_ID           = 0x02U,    /*!< CORDIC MspInit callback ID */
  HAL_CORDIC_MSPDEINIT_CB_ID         = 0x03U,    /*!< CORDIC MspDeInit callback ID */

} HAL_CORDIC_CallbackIDTypeDef;

void cordic_init(CORDIC_TypeDef *cordic,CORDIC_InitTypeDef *CordicInitStruct);
uint32_t cordic_get_state(CORDIC_TypeDef *cordic);
void cordic_intr_config(CORDIC_TypeDef *cordicx,ControlStatus Status);
FlagStatus cordic_get_intr_status(CORDIC_TypeDef *cordicx);
void cordic_send_data(CORDIC_TypeDef *cordicx, int32_t Data);
int32_t cordic_receive_data(CORDIC_TypeDef *cordicx);
uint32_t cordic_check_residual_error(int32_t VarA, int32_t VarB, uint32_t MaxError);
uint32_t cordic_check_residual_float_error(float VarA, float VarB, float MaxError);
#define CORDIC_IP_VER_OFFSET                                             0x0 /*!< IP Version Number */
#define CORDIC_GIT_VER_OFFSET                                            0x4 /*!< Git Version Number */
#define CORDIC_CSR_OFFSET                                                0x8 /*!< CORDIC control/status register */
#define CORDIC_WDATA_OFFSET                                              0xc /*!< CORDIC argument register */
#define CORDIC_RDATA_OFFSET                                              0x10 /*!< CORDIC result register */
#define CORDIC_DBG_OFFSET                                                0x14 /*!< CORDIC debug register */

 /* ===== CORDIC IP_VER Register definition ===== */
#define CORDIC_IP_VER_IP_VER                       BITS(0,23)

 /* ===== CORDIC GIT_VER Register definition ===== */
#define CORDIC_GIT_VER_GIT_VER                      BITS(0,31)

 /* ===== CORDIC CSR Register definition ===== */
#define CORDIC_CSR_FUNC_MASK                    BITS(0,3)                                   /*!< CORDIC CSR: FUNC Bit Mask */
#define CORDIC_CSR_FUNC_OFS                     0U                                          /*!< CORDIC CSR: FUNC Bit Offset */
#define CORDIC_CSR_FUNC(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< CORDIC CSR: FUNC Bit Value */
#define CORDIC_CSR_FUNC_COS                          CORDIC_CSR_FUNC(0)                                                   /*!< COS */
#define CORDIC_CSR_FUNC_SIN                          CORDIC_CSR_FUNC(1)                                                   /*!< SIN */
#define CORDIC_CSR_FUNC_PHASE                        CORDIC_CSR_FUNC(2)                                                   /*!< PHASE */
#define CORDIC_CSR_FUNC_MOD                          CORDIC_CSR_FUNC(3)                                                   /*!< MOD */
#define CORDIC_CSR_FUNC_ATAN                         CORDIC_CSR_FUNC(4)                                                   /*!< ATAN */
#define CORDIC_CSR_FUNC_COSH                         CORDIC_CSR_FUNC(5)                                                   /*!< COSH */
#define CORDIC_CSR_FUNC_SINH                         CORDIC_CSR_FUNC(6)                                                   /*!< SINH */
#define CORDIC_CSR_FUNC_ATANH                        CORDIC_CSR_FUNC(7)                                                   /*!< ATANH */
#define CORDIC_CSR_FUNC_LN                           CORDIC_CSR_FUNC(8)                                                   /*!< LN */
#define CORDIC_CSR_FUNC_SQRT                         CORDIC_CSR_FUNC(9)                                                   /*!< SQRT */
#define CORDIC_CSR_FUNC_EXP                          CORDIC_CSR_FUNC(10)                                                   /*!< EXP */

/**
  * @brief Check the CORDIC csr func bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid func bits.
  * @retval 1 This is a valid func bits.
  */
#define IS_CORDIC_CSR_FUNC(regval)                   (\
                                             ((regval) == CORDIC_CSR_FUNC_COS                 ) || \
                                             ((regval) == CORDIC_CSR_FUNC_SIN                 ) || \
                                             ((regval) == CORDIC_CSR_FUNC_PHASE               ) || \
                                             ((regval) == CORDIC_CSR_FUNC_MOD                 ) || \
                                             ((regval) == CORDIC_CSR_FUNC_ATAN                ) || \
                                             ((regval) == CORDIC_CSR_FUNC_COSH                ) || \
                                             ((regval) == CORDIC_CSR_FUNC_SINH                ) || \
                                             ((regval) == CORDIC_CSR_FUNC_ATANH               ) || \
                                             ((regval) == CORDIC_CSR_FUNC_LN                  ) || \
                                             ((regval) == CORDIC_CSR_FUNC_SQRT                ) || \
                                             ((regval) == CORDIC_CSR_FUNC_EXP                 )  \
                                                 )

#define CORDIC_CSR_PRECISION_MASK               BITS(4,7)                                   /*!< CORDIC CSR: PRECISION Bit Mask */
#define CORDIC_CSR_PRECISION_OFS                4U                                          /*!< CORDIC CSR: PRECISION Bit Offset */
#define CORDIC_CSR_PRECISION(regval)            (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< CORDIC CSR: PRECISION Bit Value */
#define CORDIC_CSR_PRECISION_RESERVED                CORDIC_CSR_PRECISION(0)                                                   /*!< RESERVED */
#define CORDIC_CSR_PRECISION_ITER4                   CORDIC_CSR_PRECISION(1)                                                   /*!< ITER4 */
#define CORDIC_CSR_PRECISION_ITER8                   CORDIC_CSR_PRECISION(2)                                                   /*!< ITER8 */
#define CORDIC_CSR_PRECISION_ITER12                  CORDIC_CSR_PRECISION(3)                                                   /*!< ITER12 */
#define CORDIC_CSR_PRECISION_ITER16                  CORDIC_CSR_PRECISION(4)                                                   /*!< ITER16 */
#define CORDIC_CSR_PRECISION_ITER20                  CORDIC_CSR_PRECISION(5)                                                   /*!< ITER20 */
#define CORDIC_CSR_PRECISION_ITER24                  CORDIC_CSR_PRECISION(6)                                                   /*!< ITER24 */
#define CORDIC_CSR_PRECISION_ITER28                  CORDIC_CSR_PRECISION(7)                                                   /*!< ITER28 */

/**
  * @brief Check the CORDIC csr precision bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid precision bits.
  * @retval 1 This is a valid precision bits.
  */
#define IS_CORDIC_CSR_PRECISION(regval)              (\
                                        ((regval) == CORDIC_CSR_PRECISION_RESERVED            ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER4               ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER8               ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER12              ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER16              ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER20              ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER24              ) || \
                                        ((regval) == CORDIC_CSR_PRECISION_ITER28              )  \
                                                 )

#define CORDIC_CSR_SCALE_MASK                   BITS(8,10)                                   /*!< CORDIC CSR: SCALE Bit Mask */
#define CORDIC_CSR_SCALE_OFS                    8U                                          /*!< CORDIC CSR: SCALE Bit Offset */
#define CORDIC_CSR_SCALE(regval)                (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< CORDIC CSR: SCALE Bit Value */
#define CORDIC_CSR_IEN                          BIT(16)                                      /*!< Enable interrupt - 1'b0:  Disabled:Disabled  - 1'b1:  Enabled:Enabled */
#define CORDIC_CSR_IEN_OFS                      16U                                          /*!< CORDIC CSR: IEN Bit Offset */
#define CORDIC_CSR_IEN_VAL(regval)                  (BIT(16) & ((uint32_t)(regval) << 16))        /*!< CORDIC CSR: IEN Bit Value */
#define CORDIC_CSR_IEN_DISABLED                      0x0UL                                                 /*!< DISABLED */
#define CORDIC_CSR_IEN_ENABLED                       BIT(16)                                                  /*!< ENABLED */

/**
  * @brief Check the CORDIC csr ien bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ien bit.
  * @retval 1 This is a valid ien bit.
  */
#define IS_CORDIC_CSR_IEN(regval)                    (\
                                              ((regval) == CORDIC_CSR_IEN_DISABLED            ) || \
                                              ((regval) == CORDIC_CSR_IEN_ENABLED             )  \
                                                 )

#define CORDIC_CSR_DMAREN                       BIT(17)                                      /*!< Enable DMA read channel - 1'b0:  Disabled:Disable DMA read  - 1'b1:  Enable:Enable DMA read */
#define CORDIC_CSR_DMAREN_OFS                   17U                                          /*!< CORDIC CSR: DMAREN Bit Offset */
#define CORDIC_CSR_DMAREN_VAL(regval)               (BIT(17) & ((uint32_t)(regval) << 17))        /*!< CORDIC CSR: DMAREN Bit Value */
#define CORDIC_CSR_DMAREN_DISABLED                   0x0UL                                                 /*!< DISABLED */
#define CORDIC_CSR_DMAREN_ENABLE                     BIT(17)                                                  /*!< ENABLE */

/**
  * @brief Check the CORDIC csr dmaren bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dmaren bit.
  * @retval 1 This is a valid dmaren bit.
  */
#define IS_CORDIC_CSR_DMAREN(regval)                 (\
                                           ((regval) == CORDIC_CSR_DMAREN_DISABLED            ) || \
                                           ((regval) == CORDIC_CSR_DMAREN_ENABLE              )  \
                                                 )

#define CORDIC_CSR_DMAWEN                       BIT(18)                                      /*!< Enable DMA write channel  - 1'b0:  Disabled:Disabled DMA write.  - 1'b1:  Enable:Enable DMA write */
#define CORDIC_CSR_DMAWEN_OFS                   18U                                          /*!< CORDIC CSR: DMAWEN Bit Offset */
#define CORDIC_CSR_DMAWEN_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< CORDIC CSR: DMAWEN Bit Value */
#define CORDIC_CSR_DMAWEN_DISABLED                   0x0UL                                                 /*!< DISABLED */
#define CORDIC_CSR_DMAWEN_ENABLE                     BIT(18)                                                  /*!< ENABLE */

/**
  * @brief Check the CORDIC csr dmawen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dmawen bit.
  * @retval 1 This is a valid dmawen bit.
  */
#define IS_CORDIC_CSR_DMAWEN(regval)                 (\
                                           ((regval) == CORDIC_CSR_DMAWEN_DISABLED            ) || \
                                           ((regval) == CORDIC_CSR_DMAWEN_ENABLE              )  \
                                                 )

#define CORDIC_CSR_NRES                         BIT(19)                                      /*!< Number of results in the CORDIC_RDATA register - 1'b0:  One:One 32bit value: Only one 32-bit value (or two 16-bit values if RESSIZE = 1) is transferred to the CORDIC_RDATA register on completion of the next calculation. One read from CORDIC_RDATA resets the RRDY flag. - 1'b1:  Two:Two 32bit values: Two 32-bit values are transferred to the CORDIC_RDATA register on completion of the next calculation. Two reads from CORDIC_RDATA are necessary to reset the RRDY flag. Reads return the current state of the bit. */
#define CORDIC_CSR_NRES_OFS                     19U                                          /*!< CORDIC CSR: NRES Bit Offset */
#define CORDIC_CSR_NRES_VAL(regval)                 (BIT(19) & ((uint32_t)(regval) << 19))        /*!< CORDIC CSR: NRES Bit Value */
#define CORDIC_CSR_NRES_ONE                          0x0UL                                                 /*!< ONE */
#define CORDIC_CSR_NRES_TWO                          BIT(19)                                                  /*!< TWO */

/**
  * @brief Check the CORDIC csr nres bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid nres bit.
  * @retval 1 This is a valid nres bit.
  */
#define IS_CORDIC_CSR_NRES(regval)                   (\
                                             ((regval) == CORDIC_CSR_NRES_ONE                 ) || \
                                             ((regval) == CORDIC_CSR_NRES_TWO                 )  \
                                                 )

#define CORDIC_CSR_NARGS                        BIT(20)                                      /*!< Number of arguments expected by the CORDIC_WDATA register - 1'b0:  One:One 32bit arg: Only one 32-bit write(or two 16-bit values if ARGSIZE = 1)is needed for the next calculation.  - 1'b1:  Two:Two 32bit args: two 32-bit values must be wrritten to the CORDIC_WDATA register to trigger the next calculation. */
#define CORDIC_CSR_NARGS_OFS                    20U                                          /*!< CORDIC CSR: NARGS Bit Offset */
#define CORDIC_CSR_NARGS_VAL(regval)                (BIT(20) & ((uint32_t)(regval) << 20))        /*!< CORDIC CSR: NARGS Bit Value */
#define CORDIC_CSR_NARGS_ONE                         0x0UL                                                 /*!< ONE */
#define CORDIC_CSR_NARGS_TWO                         BIT(20)                                                  /*!< TWO */

/**
  * @brief Check the CORDIC csr nargs bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid nargs bit.
  * @retval 1 This is a valid nargs bit.
  */
#define IS_CORDIC_CSR_NARGS(regval)                  (\
                                            ((regval) == CORDIC_CSR_NARGS_ONE                 ) || \
                                            ((regval) == CORDIC_CSR_NARGS_TWO                 )  \
                                                 )

#define CORDIC_CSR_RESSIZE                      BIT(21)                                      /*!< Width of output data - 1'b0:  32bit:32-bit  - 1'b1:  16bit:16-bit */
#define CORDIC_CSR_RESSIZE_OFS                  21U                                          /*!< CORDIC CSR: RESSIZE Bit Offset */
#define CORDIC_CSR_RESSIZE_VAL(regval)              (BIT(21) & ((uint32_t)(regval) << 21))        /*!< CORDIC CSR: RESSIZE Bit Value */
#define CORDIC_CSR_RESSIZE_32BIT                     0x0UL                                                 /*!< 32BIT */
#define CORDIC_CSR_RESSIZE_16BIT                     BIT(21)                                                  /*!< 16BIT */

/**
  * @brief Check the CORDIC csr ressize bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ressize bit.
  * @retval 1 This is a valid ressize bit.
  */
#define IS_CORDIC_CSR_RESSIZE(regval)                (\
                                          ((regval) == CORDIC_CSR_RESSIZE_32BIT               ) || \
                                          ((regval) == CORDIC_CSR_RESSIZE_16BIT               )  \
                                                 )

#define CORDIC_CSR_ARGSIZE                      BIT(22)                                      /*!< Width of input data - 1'b0:  32bit:32-bit - 1'b1:  16bit:16-bit */
#define CORDIC_CSR_ARGSIZE_OFS                  22U                                          /*!< CORDIC CSR: ARGSIZE Bit Offset */
#define CORDIC_CSR_ARGSIZE_VAL(regval)              (BIT(22) & ((uint32_t)(regval) << 22))        /*!< CORDIC CSR: ARGSIZE Bit Value */
#define CORDIC_CSR_ARGSIZE_32BIT                     0x0UL                                                 /*!< 32BIT */
#define CORDIC_CSR_ARGSIZE_16BIT                     BIT(22)                                                  /*!< 16BIT */

/**
  * @brief Check the CORDIC csr argsize bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid argsize bit.
  * @retval 1 This is a valid argsize bit.
  */
#define IS_CORDIC_CSR_ARGSIZE(regval)                (\
                                          ((regval) == CORDIC_CSR_ARGSIZE_32BIT               ) || \
                                          ((regval) == CORDIC_CSR_ARGSIZE_16BIT               )  \
                                                 )

#define CORDIC_CSR_RRDY                         BIT(31)                                      /*!< Result ready flag - 1'b0: Result not ready: No new result in output register  - 1'b1: Result ready: CORDIC_RDATA register contains new data. This bit is set by hardware when a CORDIC operation completes. It is reset by hardware when the CORDIC_RDATA register is read (NRES+1) times. When this bit is set, if the IEN bit is also set, the CORDIC interrupt is asserted. If the DMAREN bit is set, a DMA read channel request is generated. While this bit is set, no new  calculation is started. */
#define CORDIC_CSR_RRDY_RESULT_NOT_READY             ((uint32_t)(0) << 31)                                                   /*!< RESULT_NOT_READY */
#define CORDIC_CSR_RRDY_RESULT_READY                 ((uint32_t)(1) << 31)                                                   /*!< RESULT_READY */

/**
  * @brief Check the CORDIC csr rrdy bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid rrdy bit.
  * @retval 1 This is a valid rrdy bit.
  */
#define IS_CORDIC_CSR_RRDY(regval)                   (\
                                             ((regval) == CORDIC_CSR_RRDY_RESULT_NOT_READY    ) || \
                                             ((regval) == CORDIC_CSR_RRDY_RESULT_READY        )  \
                                                 )

 /* ===== CORDIC WDATA Register definition ===== */
#define CORDIC_WDATA_ARG_MASK                     BITS(0,31)                                   /*!< CORDIC WDATA: ARG Bit Mask */
#define CORDIC_WDATA_ARG_OFS                      0U                                          /*!< CORDIC WDATA: ARG Bit Offset */
#define CORDIC_WDATA_ARG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CORDIC WDATA: ARG Bit Value */

 /* ===== CORDIC RDATA Register definition ===== */
#define CORDIC_RDATA_RES                          BITS(0,31)

 /* ===== CORDIC DBG Register definition ===== */
#define CORDIC_DBG_ARG_CNT                      BITS(0,7)
#define CORDIC_DBG_RES_CNT                      BITS(8,15)
#define CORDIC_DBG_CORE_BUSY                    BIT(30)                                      /*!< core_busy, it indicates CORE is busy */
#define CORDIC_DBG_BUSY                         BIT(31)                                      /*!< busy, it indicates IP is busy. Busy is set when argument is pending, core is busy, or result is pending. */

#ifdef __cplusplus
}
#endif

#endif
