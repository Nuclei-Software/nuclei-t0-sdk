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

#ifndef T0_FLT_MACC_H
#define T0_FLT_MACC_H

/*!
 * @file     t0_flt_macc.h
 * @brief    This file contains all the function prototypes for the FLT_MACC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include "t0.h"

/* Data width of the filter: define exactly one of FLT_MACC_SIZE7 / FLT_MACC_SIZE15 / FLT_MACC_SIZE31 */
#define FLT_MACC_SIZE15         FLT_MACC_CFG_FM_Q15

#ifdef  FLT_MACC_SIZE7
#define FLT_MACC_SIZE   int8_t
#endif

#ifdef  FLT_MACC_SIZE15
#define FLT_MACC_SIZE   int16_t
#endif

#ifdef  FLT_MACC_SIZE31
#define FLT_MACC_SIZE   int32_t
#endif
#define FLT_MACC_THRESHOLD_NO_VALUE             0xFFFFFFFFU     /*!< The configured threshold value shouldn't be
                                                                    changed */
#define PRELOAD_ACCESS_DMA                      0x00U
#define PRELOAD_ACCESS_POLLING                  0x01U

#define FLT_MACC_GET_START_BIT(__HANDLE__)      ((((__HANDLE__)->PARAM1) & (FLT_MACC_PARAM1_START)))
#define FLT_MACC_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)   (((__HANDLE__)->CR) & (__INTERRUPT__))
#define FLT_MACC_GET_FLAG(__HANDLE__, __FLAG__) ((((__HANDLE__)->SR) & (__FLAG__)) == (__FLAG__))
/**
 * @brief  FLT_MACC status structures definition
 */
typedef enum
{
    FLT_MACC_OK       = 0x00,
    FLT_MACC_ERROR    = 0x01,
    FLT_MACC_BUSY     = 0x02,
    FLT_MACC_TIMEOUT  = 0x03
} flt_macc_status_t;

/**
 * @brief  FLT_MACC buffer access definition
 */
typedef enum
{
    FLT_MACC_BUFFER_ACCESS_NONE    = 0x00U,    /*!< Buffer handled by an external IP (ADC for instance) */
    FLT_MACC_BUFFER_ACCESS_DMA     = 0x01U,    /*!< Buffer accessed through DMA */
    FLT_MACC_BUFFER_ACCESS_POLLING = 0x02U,    /*!< Buffer accessed through polling */
    FLT_MACC_BUFFER_ACCESS_IT      = 0x03U     /*!< Buffer accessed through interruptions */
} flt_macc_access_t;

/**
 * @brief  FLT_MACC state structures definition
 */
typedef enum
{
    FLT_MACC_STATE_RESET       = 0x00U,    /*!< FLT_MACC not yet initialized or disabled */
    FLT_MACC_STATE_READY       = 0x20U,    /*!< FLT_MACC initialized and ready for use */
    FLT_MACC_STATE_BUSY        = 0x24U,    /*!< FLT_MACC internal process is ongoing */
    FLT_MACC_STATE_BUSY_RD     = 0x25U,    /*!< FLT_MACC reading configuration is ongoing */
    FLT_MACC_STATE_BUSY_WR     = 0x26U,    /*!< FLT_MACC writing configuration is ongoing */
    FLT_MACC_STATE_TIMEOUT     = 0xA0U,    /*!< FLT_MACC in timeout state */
    FLT_MACC_STATE_ERROR       = 0xE0U     /*!< FLT_MACC in error state */
} flt_macc_state_t;

/**
 * @brief  FLT_MACC filter configuration structure definition
 */
typedef struct
{
    uint32_t input_base_address;        /*!< Base address of the input buffer (X1) within the internal memory (0x00 to
                                        0xFF). Ignored if input_buffer_size is set to 0 (previous configuration
                                        kept). */
    uint32_t input_buffer_size;         /*!< Number of 16-bit words allocated to the input buffer (including the
                                        optional headroom). 0 if a previous configuration should be kept. */
    uint32_t input_threshold;           /*!< Input threshold: the buffer full flag will be set if the number of free
                                        spaces in the buffer is lower than this threshold. */
    uint32_t coeff_base_address;        /*!< Base address of the coefficient buffer (X2) within the internal memory
                                        (0x00 to 0xFF). Ignored if coeff_buffer_size is set to 0 (previous
                                        configuration kept). */
    uint32_t coeff_buffer_size;         /*!< Number of 16-bit words allocated to the coefficient buffer. 0 if a previous
                                        configuration should be kept. */
    uint32_t output_base_address;       /*!< Base address of the output buffer (Y) within the internal memory (0x00 to
                                        0xFF). Ignored if output_buffer_size is set to 0 (previous configuration
                                        kept). */
    uint32_t output_buffer_size;        /*!< Number of 16-bit words allocated to the output buffer (including the
                                        optional headroom). 0 if a previous configuration should be kept. */
    uint32_t output_threshold;          /*!< Output threshold: the buffer empty flag will be set if the number of unread
                                        values in the buffer is lower than this threshold. */
    FLT_MACC_SIZE *coeff_a;             /*!< [IIR only] Initialization of the coefficient vector A. If not needed, set
                                        to NULL. */
    uint32_t coeff_a_size;              /*!< Size of the coefficient vector A. */
    FLT_MACC_SIZE *coeff_b;             /*!< Initialization of the coefficient vector B. If not needed (re-use of a
                                        previously loaded buffer), set to NULL. */
    uint32_t coeff_b_size;              /*!< Size of the coefficient vector B. */
    uint32_t input_access;              /*!< Access to the input buffer (internal memory area): DMA, IT, polling or
                                        none. */
    uint32_t output_access;             /*!< Access to the output buffer (internal memory area): DMA, IT, polling or
                                        none. */
    uint32_t clip;                      /*!< Enable or disable the clipping feature. If the q1.15 range is exceeded,
                                        wrapping is done when clipping is disabled and saturation is done when
                                        clipping is enabled. */
    uint32_t filter;                    /*!< Filter type, e.g. FLT_MACC_PARAM1_FUNC_FIR or FLT_MACC_PARAM1_FUNC_IIR. */
    uint32_t p;                         /*!< Parameter P (vector length, number of filter taps, etc.). */
    uint32_t q;                         /*!< Parameter Q (vector length, etc.). Ignored if not needed. */
    uint32_t r;                         /*!< Parameter R (gain, etc.). Ignored if not needed. */
} flt_macc_filter_config_t;

/**
 * @brief  FLT_MACC handle structure definition
 */
typedef struct
{
    uint32_t filter_param;              /*!< Filter configuration (operation and parameters). Set to 0 if no valid
                                        configuration was applied. */
    uint8_t input_access;               /*!< Access to the input buffer (internal memory area): DMA, IT, polling or
                                        none. */
    uint8_t output_access;              /*!< Access to the output buffer (internal memory area): DMA, IT, polling or
                                        none. */
    FLT_MACC_SIZE *input;               /*!< Pointer to FLT_MACC input data buffer. */
    uint16_t input_current_size;        /*!< Number of the input elements already written into FLT_MACC. */
    uint16_t *input_size;               /*!< Number of input elements to write (memory allocated to input). */
    FLT_MACC_SIZE *output;              /*!< Pointer to FLT_MACC output data buffer. */
    uint16_t output_current_size;       /*!< Number of the output elements already read from FLT_MACC. */
    uint16_t *output_size;              /*!< Number of output elements to read (memory allocated to output). */
} flt_macc_handle_t;

#define FLT_MACC_X1BUF_CFG_OFFSET                   0x0     /*!< FLT_MACC X1 buffer configuration register */
#define FLT_MACC_X2BUF_CFG_OFFSET                   0x4     /*!< FLT_MACC X2 buffer configuration register */
#define FLT_MACC_YBUF_CFG_OFFSET                    0x8     /*!< FLT_MACC Y buffer configuration register */
#define FLT_MACC_PARAM0_OFFSET                      0xc     /*!< FLT_MACC parameter0 register */
#define FLT_MACC_PARAM1_OFFSET                      0x10    /*!< FLT_MACC parameter1 register */
#define FLT_MACC_CR_OFFSET                          0x14    /*!< FLT_MACC control register */
#define FLT_MACC_SR_OFFSET                          0x18    /*!< FLT_MACC status register */
#define FLT_MACC_WDATA_OFFSET                       0x1c    /*!< FLT_MACC x buffer write data register */
#define FLT_MACC_RDATA_OFFSET                       0x20    /*!< FLT_MACC read data register */
#define FLT_MACC_YWDATA_OFFSET                      0x24    /*!< FLT_MACC y buffer write data register */
#define FLT_MACC_CFG_OFFSET                         0x2c    /*!< FLT_MACC configuration register */
#define FLT_MACC_VER_OFFSET                         0x30    /*!< FLT_MACC version register */

 /* ===== FLT MACC X1BUF_CFG Register definition ===== */
#define FLT_MACC_X1BUF_CFG_BASE_MASK                BITS(0,11)      /*!< FLT MACC X1BUF CFG: BASE Bit Mask */
#define FLT_MACC_X1BUF_CFG_BASE_OFS                 0U              /*!< FLT MACC X1BUF CFG: BASE Bit Offset */
#define FLT_MACC_X1BUF_CFG_BASE(regval)             (BITS(0,11) & ((uint32_t)(regval) << 0)) /*!< FLT MACC X1BUF CFG:
                                                                                             BASE Bit Value */
#define FLT_MACC_X1BUF_CFG_SIZE_MASK                BITS(16,26)     /*!< FLT MACC X1BUF CFG: SIZE Bit Mask */
#define FLT_MACC_X1BUF_CFG_SIZE_OFS                 16U             /*!< FLT MACC X1BUF CFG: SIZE Bit Offset */
#define FLT_MACC_X1BUF_CFG_SIZE(regval)             (BITS(16,26) & ((uint32_t)(regval) << 16)) /*!< FLT MACC X1BUF
                                                                                               CFG: SIZE Bit Value */
#define FLT_MACC_X1BUF_CFG_FULL_WM_MASK             BITS(30,31)     /*!< FLT MACC X1BUF CFG: FULL_WM Bit Mask */
#define FLT_MACC_X1BUF_CFG_FULL_WM_OFS              30U             /*!< FLT MACC X1BUF CFG: FULL_WM Bit Offset */
#define FLT_MACC_X1BUF_CFG_FULL_WM(regval)          (BITS(30,31) & ((uint32_t)(regval) << 30)) /*!< FLT MACC X1BUF
                                                                                               CFG: FULL_WM Bit Value */
#define FLT_MACC_X1BUF_CFG_FULL_WM_1                FLT_MACC_X1BUF_CFG_FULL_WM(0) /*!< 1 */
#define FLT_MACC_X1BUF_CFG_FULL_WM_2                FLT_MACC_X1BUF_CFG_FULL_WM(1) /*!< 2 */
#define FLT_MACC_X1BUF_CFG_FULL_WM_4                FLT_MACC_X1BUF_CFG_FULL_WM(2) /*!< 4 */
#define FLT_MACC_X1BUF_CFG_FULL_WM_8                FLT_MACC_X1BUF_CFG_FULL_WM(3) /*!< 8 */

/**
  * \brief Check the FLT_MACC flt_x1buf_cfg full_wm bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid full_wm bits.
  * \retval 1 This is a valid full_wm bits.
  */
#define IS_FLT_MACC_FLT_X1BUF_CFG_FULL_WM(regval)                (\
                                          ((regval) == FLT_MACC_X1BUF_CFG_FULL_WM_1                   ) || \
                                          ((regval) == FLT_MACC_X1BUF_CFG_FULL_WM_2                   ) || \
                                          ((regval) == FLT_MACC_X1BUF_CFG_FULL_WM_4                   ) || \
                                          ((regval) == FLT_MACC_X1BUF_CFG_FULL_WM_8                   )  \
                                                 )

 /* ===== FLT MACC X2BUF_CFG Register definition ===== */
#define FLT_MACC_X2BUF_CFG_BASE_MASK                BITS(0,11)      /*!< FLT MACC X2BUF CFG: BASE Bit Mask */
#define FLT_MACC_X2BUF_CFG_BASE_OFS                 0U              /*!< FLT MACC X2BUF CFG: BASE Bit Offset */
#define FLT_MACC_X2BUF_CFG_BASE(regval)             (BITS(0,11) & ((uint32_t)(regval) << 0)) /*!< FLT MACC X2BUF CFG:
                                                                                             BASE Bit Value */
#define FLT_MACC_X2BUF_CFG_SIZE_MASK                BITS(16,26)     /*!< FLT MACC X2BUF CFG: SIZE Bit Mask */
#define FLT_MACC_X2BUF_CFG_SIZE_OFS                 16U             /*!< FLT MACC X2BUF CFG: SIZE Bit Offset */
#define FLT_MACC_X2BUF_CFG_SIZE(regval)             (BITS(16,26) & ((uint32_t)(regval) << 16)) /*!< FLT MACC X2BUF
                                                                                               CFG: SIZE Bit Value */

 /* ===== FLT MACC YBUF_CFG Register definition ===== */
#define FLT_MACC_YBUF_CFG_BASE_MASK                 BITS(0,11)      /*!< FLT MACC YBUF CFG: BASE Bit Mask */
#define FLT_MACC_YBUF_CFG_BASE_OFS                  0U              /*!< FLT MACC YBUF CFG: BASE Bit Offset */
#define FLT_MACC_YBUF_CFG_BASE(regval)              (BITS(0,11) & ((uint32_t)(regval) << 0)) /*!< FLT MACC YBUF CFG:
                                                                                             BASE Bit Value */
#define FLT_MACC_YBUF_CFG_SIZE_MASK                 BITS(16,26)     /*!< FLT MACC YBUF CFG: SIZE Bit Mask */
#define FLT_MACC_YBUF_CFG_SIZE_OFS                  16U             /*!< FLT MACC YBUF CFG: SIZE Bit Offset */
#define FLT_MACC_YBUF_CFG_SIZE(regval)              (BITS(16,26) & ((uint32_t)(regval) << 16)) /*!< FLT MACC YBUF
                                                                                               CFG: SIZE Bit Value */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_MASK             BITS(30,31)     /*!< FLT MACC YBUF CFG: EMPTY_WM Bit Mask */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_OFS              30U             /*!< FLT MACC YBUF CFG: EMPTY_WM Bit Offset */
#define FLT_MACC_YBUF_CFG_EMPTY_WM(regval)          (BITS(30,31) & ((uint32_t)(regval) << 30)) /*!< FLT MACC YBUF
                                                                                               CFG: EMPTY_WM Bit
                                                                                               Value */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_1                FLT_MACC_YBUF_CFG_EMPTY_WM(0) /*!< 1 */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_2                FLT_MACC_YBUF_CFG_EMPTY_WM(1) /*!< 2 */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_4                FLT_MACC_YBUF_CFG_EMPTY_WM(2) /*!< 4 */
#define FLT_MACC_YBUF_CFG_EMPTY_WM_8                FLT_MACC_YBUF_CFG_EMPTY_WM(3) /*!< 8 */

/**
  * \brief Check the FLT_MACC flt_ybuf_cfg empty_wm bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid empty_wm bits.
  * \retval 1 This is a valid empty_wm bits.
  */
#define IS_FLT_MACC_FLT_YBUF_CFG_EMPTY_WM(regval)               (\
                                         ((regval) == FLT_MACC_YBUF_CFG_EMPTY_WM_1                   ) || \
                                         ((regval) == FLT_MACC_YBUF_CFG_EMPTY_WM_2                   ) || \
                                         ((regval) == FLT_MACC_YBUF_CFG_EMPTY_WM_4                   ) || \
                                         ((regval) == FLT_MACC_YBUF_CFG_EMPTY_WM_8                   )  \
                                                 )

 /* ===== FLT MACC PARAM0 Register definition ===== */
#define FLT_MACC_PARAM0_N_MASK                      BITS(0,10)      /*!< FLT MACC PARAM0: N Bit Mask */
#define FLT_MACC_PARAM0_N_OFS                       0U              /*!< FLT MACC PARAM0: N Bit Offset */
#define FLT_MACC_PARAM0_N(regval)                   (BITS(0,10) & ((uint32_t)(regval) << 0)) /*!< FLT MACC PARAM0: N
                                                                                             Bit Value */
#define FLT_MACC_PARAM0_M_MASK                      BITS(11,21)     /*!< FLT MACC PARAM0: M Bit Mask */
#define FLT_MACC_PARAM0_M_OFS                       11U             /*!< FLT MACC PARAM0: M Bit Offset */
#define FLT_MACC_PARAM0_M(regval)                   (BITS(11,21) & ((uint32_t)(regval) << 11)) /*!< FLT MACC PARAM0:
                                                                                               M Bit Value */
#define FLT_MACC_PARAM0_G_MASK                      BITS(22,26)     /*!< FLT MACC PARAM0: G Bit Mask */
#define FLT_MACC_PARAM0_G_OFS                       22U             /*!< FLT MACC PARAM0: G Bit Offset */
#define FLT_MACC_PARAM0_G(regval)                   (BITS(22,26) & ((uint32_t)(regval) << 22)) /*!< FLT MACC PARAM0:
                                                                                               G Bit Value */

 /* ===== FLT MACC PARAM1 Register definition ===== */
#define FLT_MACC_PARAM1_FUNC_MASK                   BITS(0,6)       /*!< FLT MACC PARAM1: FUNC Bit Mask */
#define FLT_MACC_PARAM1_FUNC_OFS                    0U              /*!< FLT MACC PARAM1: FUNC Bit Offset */
#define FLT_MACC_PARAM1_FUNC(regval)                (BITS(0,6) & ((uint32_t)(regval) << 0)) /*!< FLT MACC PARAM1:
                                                                                            FUNC Bit Value */
#define FLT_MACC_PARAM1_FUNC_LDX1                   FLT_MACC_PARAM1_FUNC(1) /*!< LDX1 */
#define FLT_MACC_PARAM1_FUNC_LDX2                   FLT_MACC_PARAM1_FUNC(2) /*!< LDX2 */
#define FLT_MACC_PARAM1_FUNC_LDY                    FLT_MACC_PARAM1_FUNC(4) /*!< LDY */
#define FLT_MACC_PARAM1_FUNC_FIR                    FLT_MACC_PARAM1_FUNC(8) /*!< FIR */
#define FLT_MACC_PARAM1_FUNC_IIR                    FLT_MACC_PARAM1_FUNC(16) /*!< IIR */

/**
  * \brief Check the FLT_MACC flt_param1 func bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid func bits.
  * \retval 1 This is a valid func bits.
  */
#define IS_FLT_MACC_FLT_PARAM1_FUNC(regval)                   (\
                                             ((regval) == FLT_MACC_PARAM1_FUNC_LDX1                ) || \
                                             ((regval) == FLT_MACC_PARAM1_FUNC_LDX2                ) || \
                                             ((regval) == FLT_MACC_PARAM1_FUNC_LDY                 ) || \
                                             ((regval) == FLT_MACC_PARAM1_FUNC_FIR                 ) || \
                                             ((regval) == FLT_MACC_PARAM1_FUNC_IIR                 )  \
                                                 )

#define FLT_MACC_PARAM1_START                       BIT(31)         /*!< Enable execution 1'b0: disable: Stop
                                                                    execution 1'b1: enable: Start execution Setting
                                                                    this bit triggers the execution of the function
                                                                    selected in the FUNC bitfield. Resetting it by
                                                                    software stops any ongoing function. */
#define FLT_MACC_PARAM1_START_OFS                   31U             /*!< FLT MACC PARAM1: START Bit Offset */
#define FLT_MACC_PARAM1_START_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31)) /*!< FLT MACC PARAM1:
                                                                                           START Bit Value */
#define FLT_MACC_PARAM1_START_DISABLE               0x0UL           /*!< DISABLE */
#define FLT_MACC_PARAM1_START_ENABLE                BIT(31)         /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_param1 start bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid start bit.
  * \retval 1 This is a valid start bit.
  */
#define IS_FLT_MACC_FLT_PARAM1_START(regval)                  (\
                                            ((regval) == FLT_MACC_PARAM1_START_DISABLE             ) || \
                                            ((regval) == FLT_MACC_PARAM1_START_ENABLE              )  \
                                                 )

 /* ===== FLT MACC CR Register definition ===== */
#define FLT_MACC_CR_RI                              BIT(0)          /*!< Enable read interrupt 1'b0: disable:
                                                                    Disable. No read interrupt requests are
                                                                    generated. 1'b1: enable: Enable. An interrupt
                                                                    request is generated while the Y buffer EMPTY
                                                                    flag is not set. This bit is set and cleared by
                                                                    software. A read returns the current state of the
                                                                    bit. */
#define FLT_MACC_CR_RI_OFS                          0U              /*!< FLT MACC CR: RI Bit Offset */
#define FLT_MACC_CR_RI_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0)) /*!< FLT MACC CR: RI Bit
                                                                                         Value */
#define FLT_MACC_CR_RI_DISABLE                      0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_RI_ENABLE                       BIT(0)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr ri bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ri bit.
  * \retval 1 This is a valid ri bit.
  */
#define IS_FLT_MACC_FLT_CR_RI(regval)                     (\
                                               ((regval) == FLT_MACC_CR_RI_DISABLE             ) || \
                                               ((regval) == FLT_MACC_CR_RI_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_WI                              BIT(1)          /*!< Enable write interrupt 1'b0: disable:
                                                                    Disabled. No write interrupt requests are
                                                                    generated. 1'b1: enable: Enabled. An interrupt
                                                                    request is generated while the X1 buffer FULL
                                                                    flag is not set. This bit is set and cleared by
                                                                    software. A read returns the current state of the
                                                                    bit. */
#define FLT_MACC_CR_WI_OFS                          1U              /*!< FLT MACC CR: WI Bit Offset */
#define FLT_MACC_CR_WI_VAL(regval)                  (BIT(1) & ((uint32_t)(regval) << 1)) /*!< FLT MACC CR: WI Bit
                                                                                         Value */
#define FLT_MACC_CR_WI_DISABLE                      0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_WI_ENABLE                       BIT(1)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr wi bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid wi bit.
  * \retval 1 This is a valid wi bit.
  */
#define IS_FLT_MACC_FLT_CR_WI(regval)                     (\
                                               ((regval) == FLT_MACC_CR_WI_DISABLE             ) || \
                                               ((regval) == FLT_MACC_CR_WI_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_OVFLI                           BIT(2)          /*!< Enable overflow error interrupts 1'b0:
                                                                    disable: Disabled. No inetrrupts are generated
                                                                    upon overflow detection. 1'b1: enable: Enabled.
                                                                    An interrupt request is generated if the OVFL
                                                                    flag is set. This bit is set and cleared by
                                                                    software. A read returns the current state of the
                                                                    bit. */
#define FLT_MACC_CR_OVFLI_OFS                       2U              /*!< FLT MACC CR: OVFLI Bit Offset */
#define FLT_MACC_CR_OVFLI_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2)) /*!< FLT MACC CR: OVFLI Bit
                                                                                         Value */
#define FLT_MACC_CR_OVFLI_DISABLE                   0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_OVFLI_ENABLE                    BIT(2)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr ovfli bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ovfli bit.
  * \retval 1 This is a valid ovfli bit.
  */
#define IS_FLT_MACC_FLT_CR_OVFLI(regval)                  (\
                                            ((regval) == FLT_MACC_CR_OVFLI_DISABLE             ) || \
                                            ((regval) == FLT_MACC_CR_OVFLI_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_UNFLI                           BIT(3)          /*!< Enable underflow error interrupts 1'b0:
                                                                    disable: Disabled. No interrupts are generated
                                                                    upon underflow detection. 1'b1: enable: Enabled.
                                                                    An interrupt request is generated if the UNFL
                                                                    flag is set. This bit is set and cleared by
                                                                    software. A read returns the current state of the
                                                                    bit. */
#define FLT_MACC_CR_UNFLI_OFS                       3U              /*!< FLT MACC CR: UNFLI Bit Offset */
#define FLT_MACC_CR_UNFLI_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3)) /*!< FLT MACC CR: UNFLI Bit
                                                                                         Value */
#define FLT_MACC_CR_UNFLI_DISABLE                   0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_UNFLI_ENABLE                    BIT(3)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr unfli bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid unfli bit.
  * \retval 1 This is a valid unfli bit.
  */
#define IS_FLT_MACC_FLT_CR_UNFLI(regval)                  (\
                                            ((regval) == FLT_MACC_CR_UNFLI_DISABLE             ) || \
                                            ((regval) == FLT_MACC_CR_UNFLI_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_SATI                            BIT(4)          /*!< Enable saturation error interrupts 1'b0:
                                                                    disable: Disabled. No interrupts are generated
                                                                    upon saturation detection. 1'b1: enable: Enabled.
                                                                    An interrupt request is generated if the SAT flag
                                                                    is set. This bit is set and cleared by software.
                                                                    A read returns the current state of the bit. */
#define FLT_MACC_CR_SATI_OFS                        4U              /*!< FLT MACC CR: SATI Bit Offset */
#define FLT_MACC_CR_SATI_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4)) /*!< FLT MACC CR: SATI Bit
                                                                                         Value */
#define FLT_MACC_CR_SATI_DISABLE                    0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_SATI_ENABLE                     BIT(4)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr sati bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid sati bit.
  * \retval 1 This is a valid sati bit.
  */
#define IS_FLT_MACC_FLT_CR_SATI(regval)                   (\
                                             ((regval) == FLT_MACC_CR_SATI_DISABLE             ) || \
                                             ((regval) == FLT_MACC_CR_SATI_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_DMAR                            BIT(5)          /*!< Enable DMA read channel requests 1'b0:
                                                                    disable: Disabled. No DMA requests are generated
                                                                    1'b1: enable: Enabled. DMA requested are
                                                                    generated while the Y buffer is not empty. This
                                                                    bit can only be modified when START=0 in the
                                                                    FLT_PARAM register. A read returns the current
                                                                    state of the bit. */
#define FLT_MACC_CR_DMAR_OFS                        5U              /*!< FLT MACC CR: DMAR Bit Offset */
#define FLT_MACC_CR_DMAR_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5)) /*!< FLT MACC CR: DMAR Bit
                                                                                         Value */
#define FLT_MACC_CR_DMAR_DISABLE                    0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_DMAR_ENABLE                     BIT(5)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr dmar bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dmar bit.
  * \retval 1 This is a valid dmar bit.
  */
#define IS_FLT_MACC_FLT_CR_DMAR(regval)                   (\
                                             ((regval) == FLT_MACC_CR_DMAR_DISABLE             ) || \
                                             ((regval) == FLT_MACC_CR_DMAR_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_DMAW                            BIT(6)          /*!< Enable DMA write channel requests 1'b0:
                                                                    disable: Disabled. No DMA requests are generated
                                                                    1'b1: enable: Enabled. DMA requested are
                                                                    generated while the X1 buffer is not full. This
                                                                    bit can only be modified when START=0 in the
                                                                    FLT_PARAM register. A read returns the current
                                                                    state of the bit. */
#define FLT_MACC_CR_DMAW_OFS                        6U              /*!< FLT MACC CR: DMAW Bit Offset */
#define FLT_MACC_CR_DMAW_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6)) /*!< FLT MACC CR: DMAW Bit
                                                                                         Value */
#define FLT_MACC_CR_DMAW_DISABLE                    0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_DMAW_ENABLE                     BIT(6)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr dmaw bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid dmaw bit.
  * \retval 1 This is a valid dmaw bit.
  */
#define IS_FLT_MACC_FLT_CR_DMAW(regval)                   (\
                                             ((regval) == FLT_MACC_CR_DMAW_DISABLE             ) || \
                                             ((regval) == FLT_MACC_CR_DMAW_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_CLIP                            BIT(7)          /*!< Enable clipping 1'b0: disable: Clipping
                                                                    disabled. Values at the output of the accumulator
                                                                    which exceed the q1.15 range, wrap. 1'b1: enable:
                                                                    Clipping enabled. Values at the output of the
                                                                    accumulator which exceed the q1.15 range are
                                                                    Saturated to the maximum positive or negative
                                                                    value (+1 or -1) according to the sign. */
#define FLT_MACC_CR_CLIP_OFS                        7U              /*!< FLT MACC CR: CLIP Bit Offset */
#define FLT_MACC_CR_CLIP_VAL(regval)                (BIT(7) & ((uint32_t)(regval) << 7)) /*!< FLT MACC CR: CLIP Bit
                                                                                         Value */
#define FLT_MACC_CR_CLIP_DISABLE                    0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_CLIP_ENABLE                     BIT(7)          /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr clip bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid clip bit.
  * \retval 1 This is a valid clip bit.
  */
#define IS_FLT_MACC_FLT_CR_CLIP(regval)                   (\
                                             ((regval) == FLT_MACC_CR_CLIP_DISABLE             ) || \
                                             ((regval) == FLT_MACC_CR_CLIP_ENABLE              )  \
                                                 )

#define FLT_MACC_CR_RESET                           BIT(16)         /*!< Reset FLT_MACC unit This resets the write
                                                                    and read pointers, the internal control logic,
                                                                    the FLT_SR register and the FLT_PARAM Register,
                                                                    including the START bit if active. Other register
                                                                    setting are not affected. This bit is reset by
                                                                    hardware. 1'b0: disable: Reset inactive 1'b1:
                                                                    enable: Reset active */
#define FLT_MACC_CR_RESET_OFS                       16U             /*!< FLT MACC CR: RESET Bit Offset */
#define FLT_MACC_CR_RESET_VAL(regval)               (BIT(16) & ((uint32_t)(regval) << 16)) /*!< FLT MACC CR: RESET
                                                                                           Bit Value */
#define FLT_MACC_CR_RESET_DISABLE                   0x0UL           /*!< DISABLE */
#define FLT_MACC_CR_RESET_ENABLE                    BIT(16)         /*!< ENABLE */

/**
  * \brief Check the FLT_MACC flt_cr reset bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid reset bit.
  * \retval 1 This is a valid reset bit.
  */
#define IS_FLT_MACC_FLT_CR_RESET(regval)                  (\
                                            ((regval) == FLT_MACC_CR_RESET_DISABLE             ) || \
                                            ((regval) == FLT_MACC_CR_RESET_ENABLE              )  \
                                                 )

 /* ===== FLT MACC SR Register definition ===== */
#define FLT_MACC_SR_YEMPTY                          BIT(0)          /*!< Y buffer empty flag The buffer is flagged as
                                                                    empty if the number of unread data is less than
                                                                    the EMPTY_WM threshold. The number of unread data
                                                                    is the difference between the read pointer and
                                                                    the current output destination address. 1'b0: no:
                                                                    Y buffer not empty. If the RIEN bit is set, the
                                                                    interrupt request is asserted until the flag is
                                                                    set. If DMAREN is set, DMA read channel requests
                                                                    are generated until the flag is set. 1'b1: yes: Y
                                                                    buffer empty. This bit is set and cleared by
                                                                    hardware, or by a reset. */
#define FLT_MACC_SR_YEMPTY_NO                       ((uint32_t)(0) << 0) /*!< NO */
#define FLT_MACC_SR_YEMPTY_YES                      ((uint32_t)(1) << 0) /*!< YES */

/**
  * \brief Check the FLT_MACC flt_sr yempty bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid yempty bit.
  * \retval 1 This is a valid yempty bit.
  */
#define IS_FLT_MACC_FLT_SR_YEMPTY(regval)                 (\
                                           ((regval) == FLT_MACC_SR_YEMPTY_NO                  ) || \
                                           ((regval) == FLT_MACC_SR_YEMPTY_YES                 )  \
                                                 )

#define FLT_MACC_SR_X1FULL                          BIT(1)          /*!< X1 buffer full flag The buffer is flagged as
                                                                    full if the number of available spaces is less
                                                                    than the FULL_WM threshold. The number of
                                                                    available spaces is the difference between the
                                                                    write pointer and the least recent samples
                                                                    currently in use.. 1'b0: no: X1 buffer not full.
                                                                    If the WIEN bit is set, the interrupt request is
                                                                    asserted until the flag is set. If DMAWEN is set,
                                                                    DMA write channel requests are generated until
                                                                    the flag is set. 1'b1: yes: X1 buffer full. This
                                                                    bit is set and cleared by hardware, or by a
                                                                    reset. */
#define FLT_MACC_SR_X1FULL_NO                       ((uint32_t)(0) << 1) /*!< NO */
#define FLT_MACC_SR_X1FULL_YES                      ((uint32_t)(1) << 1) /*!< YES */

/**
  * \brief Check the FLT_MACC flt_sr x1full bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid x1full bit.
  * \retval 1 This is a valid x1full bit.
  */
#define IS_FLT_MACC_FLT_SR_X1FULL(regval)                 (\
                                           ((regval) == FLT_MACC_SR_X1FULL_NO                  ) || \
                                           ((regval) == FLT_MACC_SR_X1FULL_YES                 )  \
                                                 )

#define FLT_MACC_SR_OVFL                            BIT(2)          /*!< Overflow error flag An overflow occurs when
                                                                    a write is made to FLT_WDATA when no free space
                                                                    is available in the X1 buffer. 1'b0: No overflow
                                                                    detected. 1'b1: yes: Overflow detected. If the
                                                                    OVFILEN bit is set, an interrupt is generated.
                                                                    This flag is cleared by a reset of the unit. */
#define FLT_MACC_SR_OVFL_NO                         ((uint32_t)(0) << 2) /*!< NO */
#define FLT_MACC_SR_OVFL_YES                        ((uint32_t)(1) << 2) /*!< YES */

/**
  * \brief Check the FLT_MACC flt_sr ovfl bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid ovfl bit.
  * \retval 1 This is a valid ovfl bit.
  */
#define IS_FLT_MACC_FLT_SR_OVFL(regval)                   (\
                                             ((regval) == FLT_MACC_SR_OVFL_NO                  ) || \
                                             ((regval) == FLT_MACC_SR_OVFL_YES                 )  \
                                                 )

#define FLT_MACC_SR_UNFL                            BIT(3)          /*!< Underflow error flag An underflow occurs
                                                                    when a read is made from FLT_RDATA when no valid
                                                                    data is available in the Y buffer. 1'b0: No
                                                                    underflow detected 1'b1: yes: Underflow detected.
                                                                    If the UNFLIEN is set, an interrupt is generated.
                                                                    This flag is cleared by a reset of the unit. */
#define FLT_MACC_SR_UNFL_NO                         ((uint32_t)(0) << 3) /*!< NO */
#define FLT_MACC_SR_UNFL_YES                        ((uint32_t)(1) << 3) /*!< YES */

/**
  * \brief Check the FLT_MACC flt_sr unfl bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid unfl bit.
  * \retval 1 This is a valid unfl bit.
  */
#define IS_FLT_MACC_FLT_SR_UNFL(regval)                   (\
                                             ((regval) == FLT_MACC_SR_UNFL_NO                  ) || \
                                             ((regval) == FLT_MACC_SR_UNFL_YES                 )  \
                                                 )

#define FLT_MACC_SR_SAT                             BIT(4)          /*!< Saturation error flag Saturation occurs when
                                                                    the result of an accumulation exceeds the numeric
                                                                    range of the accumulator. 1'b0: No saturation
                                                                    detected 1'b1: yes: Saturation detected. If the
                                                                    SATIEN bit is set, an interrupt is generated.
                                                                    This bit is cleared by a reset of the unit. */
#define FLT_MACC_SR_SAT_NO                          ((uint32_t)(0) << 4) /*!< NO */
#define FLT_MACC_SR_SAT_YES                         ((uint32_t)(1) << 4) /*!< YES */

/**
  * \brief Check the FLT_MACC flt_sr sat bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid sat bit.
  * \retval 1 This is a valid sat bit.
  */
#define IS_FLT_MACC_FLT_SR_SAT(regval)                    (\
                                              ((regval) == FLT_MACC_SR_SAT_NO                  ) || \
                                              ((regval) == FLT_MACC_SR_SAT_YES                 )  \
                                                 )

#define FLT_MACC_SR_RIF                          BIT(5)                                      /*!< Read interrupt flag */
#define FLT_MACC_SR_RIF_OFS                         5U              /*!< FLT MACC SR: RIF Bit Offset */
#define FLT_MACC_SR_RIF_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5)) /*!< FLT MACC SR: RIF Bit
                                                                                         Value */
#define FLT_MACC_SR_WIF                             BIT(6)          /*!< write interrupt flag */
#define FLT_MACC_SR_WIF_OFS                         6U              /*!< FLT MACC SR: WIF Bit Offset */
#define FLT_MACC_SR_WIF_VAL(regval)                 (BIT(6) & ((uint32_t)(regval) << 6)) /*!< FLT MACC SR: WIF Bit
                                                                                         Value */

 /* ===== FLT MACC WDATA Register definition ===== */
#define FLT_MACC_WDATA_NUM_MASK                     BITS(0,31)      /*!< FLT MACC WDATA: NUM Bit Mask */
#define FLT_MACC_WDATA_NUM_OFS                      0U              /*!< FLT MACC WDATA: NUM Bit Offset */
#define FLT_MACC_WDATA_NUM(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< FLT MACC WDATA: NUM
                                                                                             Bit Value */

 /* ===== FLT MACC RDATA Register definition ===== */
#define FLT_MACC_RDATA_NUM                          BITS(0,31)

 /* ===== FLT MACC YWDATA Register definition ===== */
#define FLT_MACC_YWDATA_WDATA_MASK                  BITS(0,31)      /*!< FLT MACC YWDATA: WDATA Bit Mask */
#define FLT_MACC_YWDATA_WDATA_OFS                   0U              /*!< FLT MACC YWDATA: WDATA Bit Offset */
#define FLT_MACC_YWDATA_WDATA(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< FLT MACC YWDATA:
                                                                                             WDATA Bit Value */

 /* ===== FLT MACC CFG Register definition ===== */
#define FLT_MACC_CFG_RM_MASK                        BITS(0,2)       /*!< FLT MACC CFG: RM Bit Mask */
#define FLT_MACC_CFG_RM_OFS                         0U              /*!< FLT MACC CFG: RM Bit Offset */
#define FLT_MACC_CFG_RM(regval)                     (BITS(0,2) & ((uint32_t)(regval) << 0)) /*!< FLT MACC CFG: RM Bit
                                                                                            Value */
#define FLT_MACC_CFG_RM_QDOWN                       FLT_MACC_CFG_RM(0) /*!< QDOWN */
#define FLT_MACC_CFG_RM_QEVEN                       FLT_MACC_CFG_RM(1) /*!< QEVEN */
#define FLT_MACC_CFG_RM_QUP                         FLT_MACC_CFG_RM(2) /*!< QUP */
#define FLT_MACC_CFG_RM_QODD                        FLT_MACC_CFG_RM(3) /*!< QODD */
#define FLT_MACC_CFG_RM_FEVEN                       FLT_MACC_CFG_RM(0) /*!< FEVEN */
#define FLT_MACC_CFG_RM_FZERO                       FLT_MACC_CFG_RM(1) /*!< FZERO */
#define FLT_MACC_CFG_RM_FDOWN                       FLT_MACC_CFG_RM(2) /*!< FDOWN */
#define FLT_MACC_CFG_RM_FUP                         FLT_MACC_CFG_RM(3) /*!< FUP */
#define FLT_MACC_CFG_RM_FMAXMG                      FLT_MACC_CFG_RM(4) /*!< FMAXMG */
#define FLT_MACC_CFG_RM_FODD                        FLT_MACC_CFG_RM(5) /*!< FODD */

/**
  * \brief Check the FLT_MACC flt_cfg rm bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid rm bits.
  * \retval 1 This is a valid rm bits.
  */
#define IS_FLT_MACC_FLT_CFG_RM(regval)                     (\
                                               ((regval) == FLT_MACC_CFG_RM_QDOWN               ) || \
                                               ((regval) == FLT_MACC_CFG_RM_QEVEN               ) || \
                                               ((regval) == FLT_MACC_CFG_RM_QUP                 ) || \
                                               ((regval) == FLT_MACC_CFG_RM_QODD                ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FEVEN               ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FZERO               ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FDOWN               ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FUP                 ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FMAXMG              ) || \
                                               ((regval) == FLT_MACC_CFG_RM_FODD                )  \
                                                 )

#define FLT_MACC_CFG_FM_MASK                        BITS(4,5)       /*!< FLT MACC CFG: FM Bit Mask */
#define FLT_MACC_CFG_FM_OFS                         4U              /*!< FLT MACC CFG: FM Bit Offset */
#define FLT_MACC_CFG_FM(regval)                     (BITS(4,5) & ((uint32_t)(regval) << 4)) /*!< FLT MACC CFG: FM Bit
                                                                                            Value */
#define FLT_MACC_CFG_FM_Q7                          FLT_MACC_CFG_FM(0) /*!< Q7 */
#define FLT_MACC_CFG_FM_Q15                         FLT_MACC_CFG_FM(1) /*!< Q15 */
#define FLT_MACC_CFG_FM_Q31                         FLT_MACC_CFG_FM(2) /*!< Q31 */
#define FLT_MACC_CFG_FM_RESERVED                    FLT_MACC_CFG_FM(3) /*!< RESERVED */

/**
  * \brief Check the FLT_MACC flt_cfg fm bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid fm bits.
  * \retval 1 This is a valid fm bits.
  */
#define IS_FLT_MACC_FLT_CFG_FM(regval)                     (\
                                               ((regval) == FLT_MACC_CFG_FM_Q7                  ) || \
                                               ((regval) == FLT_MACC_CFG_FM_Q15                 ) || \
                                               ((regval) == FLT_MACC_CFG_FM_Q31                 ) || \
                                               ((regval) == FLT_MACC_CFG_FM_RESERVED            )  \
                                                 )

 /* ===== FLT MACC VER Register definition ===== */
#define FLT_MACC_VER_VER                          BITS(0,31)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Configure the FLT_MACC filter
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_config pointer to a flt_macc_filter_config_t structure that contains the FLT_MACC configuration
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_config(FLT_MACC_TypeDef *flt_macc, flt_macc_filter_config_t *p_config);

/**
 * @brief  Configure the FLT_MACC filter with a DMA based preload
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_config pointer to a flt_macc_filter_config_t structure that contains the FLT_MACC configuration
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_config_dma(FLT_MACC_TypeDef *flt_macc, flt_macc_filter_config_t *p_config);

/**
 * @brief  Preload the input (FIR, IIR) and output data (IIR) of the FLT_MACC filter
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_input pointer to the first elements of the input buffer (X1), NULL if not needed
 * @param  input_size size of the input vector
 * @param  p_output [IIR] pointer to the first elements of the output vector (Y), NULL if not needed
 * @param  output_size size of the output vector
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_preload(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_input, uint8_t input_size,
                                          FLT_MACC_SIZE *p_output, uint8_t output_size);

/**
 * @brief  Preload the input (FIR, IIR) and output data (IIR) of the FLT_MACC filter with DMA
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_input pointer to the first elements of the input buffer (X1), NULL if not needed
 * @param  input_size size of the input vector
 * @param  p_output [IIR] pointer to the first elements of the output vector (Y), NULL if not needed
 * @param  output_size size of the output vector
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_preload_dma(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_input, uint8_t input_size,
                                              FLT_MACC_SIZE *p_output, uint8_t output_size);

/**
 * @brief  Start the FLT_MACC processing according to the existing FLT_MACC configuration
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_config pointer to a flt_macc_filter_config_t structure that contains the FLT_MACC configuration
 * @param  p_output pointer to the buffer where the output data will be stored, NULL if the output buffer
 *         is emptied by an external IP
 * @param  output_size size of the output buffer
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_start(FLT_MACC_TypeDef *flt_macc, flt_macc_filter_config_t *p_config,
                                        FLT_MACC_SIZE *p_output, uint16_t output_size);

/**
 * @brief  Append new input data to the FLT_MACC unit
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_input pointer to the input data buffer
 * @param  p_input_size pointer to the number of input elements to write
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_append_filter_data(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_input,
                                              uint16_t *p_input_size);

/**
 * @brief  Register a new output buffer of the FLT_MACC unit
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  p_output new output vector
 * @param  p_output_size pointer to the size of the output vector
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_config_filter_output_buffer(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_output,
                                                       uint16_t *p_output_size);

/**
 * @brief  Poll the FLT_MACC unit until the output data are available
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @param  timeout maximum number of polling loops
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_poll_filter_data(FLT_MACC_TypeDef *flt_macc, uint32_t timeout);

/**
 * @brief  Stop the FLT_MACC processing
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_stop(FLT_MACC_TypeDef *flt_macc);

/**
 * @brief  Get the FLT_MACC handle state
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @return flt_macc_state_t FLT_MACC state
 */
flt_macc_state_t flt_macc_get_state(FLT_MACC_TypeDef *flt_macc);

/**
 * @brief  Perform a reset of the FLT_MACC unit
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_reset(FLT_MACC_TypeDef *flt_macc);

/**
 * @brief  Reset the data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_data_pointers(flt_macc_handle_t *handle);

/**
 * @brief  Reset the output state and data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_output_state_and_data_pointers(flt_macc_handle_t *handle);

/**
 * @brief  Reset the input state and data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_input_state_and_data_pointers(flt_macc_handle_t *handle);

/**
 * @brief  Get the FLT_MACC error flags
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains the configuration information
 * @return value of the SR register error flags
 */
uint32_t flt_macc_get_error(FLT_MACC_TypeDef *flt_macc);

#ifdef __cplusplus
}
#endif

#endif /* T0_FLT_MACC_H */
