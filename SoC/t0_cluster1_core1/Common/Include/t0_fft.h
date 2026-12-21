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

#ifndef _T0_FFT_H_
#define _T0_FFT_H_

/*!
 * @file     t0_fft.h
 * @brief    This file contains all the functions prototypes for the FFT firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/**
  * @brief   FFT Init structure definition
  */
typedef struct{
    uint32_t    FFT_Point;                  /*!< Configure the number of points for FFT operation, such as 16 points and 32 points */
    uint32_t    FFT_Mode;                   /*!< Configure the mode of FFT operation, such as positive transformation in the domain and positive transformation in frequency domain */
    uint32_t    FFT_EN;                     /*!< Enable FFT operation */
    uint32_t    FFT_IMode;                  /*!< input mode of operation data, such as RIRI, R0R0, RRRR */
    uint32_t    FFT_DataFrom;               /*!< Bit selection of FFT calculation data */
    uint32_t    FFT_Scal;                   /*!< FFT calculation input data scaling enable control */
    uint32_t    FFT_Round;                  /*!< FFT rounding enable control */
    uint32_t    FFT_Shift;                  /*!< FFT data shift control */

    uint32_t    FFT_DES_ADDR;               /*!< Configure the lower 32 bits of the starting address for storing calculation data */
    uint32_t    FFT_DES_ADDRH;              /*!< Configure the upper 32 bits of the starting address for storing calculation data */

    uint32_t    FFT_SRAM_SEL;               /*!< Select whether the current parameter is rotation factor or FFT data */
} FFT_InitTypedef;

/**
  * @brief   FFT External Control structure definition
  */
typedef struct{
    uint32_t    FFT_External_En;               /*!< External IP reuse FFT enable */
    uint32_t    FFT_External_Mode;             /*!< Select external mode */
    uint32_t    FFT_External_Mul;              /*!< Enable multiple function calculation*/
    uint32_t    FFT_External_Offset;           /*!< Enable offset function calculation*/
    uint32_t    FFT_External_Scale;            /*!< Enable scale function calculation*/
    uint32_t    FFT_External_Len;              /*!< the length of data to be calculated for external IP */
    uint32_t    FFT_External_Shift_Ofs;        /*!< Enable shift in calculating */
    uint32_t    FFT_External_Src_Addr;         /*!< Configure the lower 32 bits of the starting address of the input data */
    uint32_t    FFT_External_Src_Addrh;        /*!< Configure the upper 32 bits of the starting address of the input data */
    uint32_t    FFT_DES_ADDR;                  /*!< Configure the lower 32 bits of the starting address for storing calculation data */
    uint32_t    FFT_DES_ADDRH;                 /*!< Configure the upper 32 bits of the starting address for storing calculation data */
} FFT_ExtCtrlTypedef;

#define FFT_CTRL_OFFSET                                               0x0 /*!< FFT Computation Mode Configuration */
#define FFT_INT_CTRL_OFFSET                                           0x4 /*!< FFT ICB Bus interrupt configuration */
#define FFT_INT_STATUS_OFFSET                                         0x8 /*!< FFT ICB Bus interrupt status */
#define FFT_BUS_SRC_ADDR_H_OFFSET                                     0xc /*!< ICB Bus High Source Address  */
#define FFT_BUS_DES_ADDR_H_OFFSET                                     0x10 /*!< ICB Bus High Destination Address  */
#define FFT_BUS_SRC_ADDR_OFFSET                                       0x14 /*!< ICB Bus Source Address  */
#define FFT_BUS_DES_ADDR_OFFSET                                       0x18 /*!< ICB Bus Destination Address  */
#define FFT_CFG_DONE_OFFSET                                           0x1c /*!< FFT Configure Done status */
#define FFT_BUS_SRC_IMAGE_ADDR_OFFSET                                 0x24 /*!< ICB Bus Source IMAGE Address  */
#define FFT_SRAM_SEL_OFFSET                                           0x30 /*!< FFT SRAM Select control reg */
#define FFT_IP_VER_OFFSET                                             0x80 /*!< FFT IP VERSION REG */

 /* ===== FFT CTRL Register definition ===== */
#define FFT_CTRL_POINT_MASK                   BITS(0,3)                                   /*!< FFT CTRL: POINT Bit Mask */  
#define FFT_CTRL_POINT_OFS                    0U                                          /*!< FFT CTRL: POINT Bit Offset */
#define FFT_CTRL_POINT(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< FFT CTRL: POINT Bit Value */  
#define FFT_CTRL_POINT_4096                        FFT_CTRL_POINT(0)                                                  /*!< 4096 */
#define FFT_CTRL_POINT_2048                        FFT_CTRL_POINT(1)                                                  /*!< 2048 */
#define FFT_CTRL_POINT_1024                        FFT_CTRL_POINT(2)                                                  /*!< 1024 */
#define FFT_CTRL_POINT_512                         FFT_CTRL_POINT(3)                                                  /*!< 512 */
#define FFT_CTRL_POINT_256                         FFT_CTRL_POINT(4)                                                  /*!< 256 */
#define FFT_CTRL_POINT_128                         FFT_CTRL_POINT(5)                                                  /*!< 128 */
#define FFT_CTRL_POINT_64                          FFT_CTRL_POINT(6)                                                  /*!< 64 */
#define FFT_CTRL_POINT_32                          FFT_CTRL_POINT(7)                                                  /*!< 32 */
#define FFT_CTRL_POINT_16                          FFT_CTRL_POINT(8)                                                  /*!< 16 */

/**
  * @brief Check the FFT ctrl point bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid point bits.
  * @retval 1 This is a valid point bits.
  */
#define IS_FFT_CTRL_POINT(regval)                  (\
                                            ((regval) == FFT_CTRL_POINT_4096                ) || \
                                            ((regval) == FFT_CTRL_POINT_2048                ) || \
                                            ((regval) == FFT_CTRL_POINT_1024                ) || \
                                            ((regval) == FFT_CTRL_POINT_512                 ) || \
                                            ((regval) == FFT_CTRL_POINT_256                 ) || \
                                            ((regval) == FFT_CTRL_POINT_128                 ) || \
                                            ((regval) == FFT_CTRL_POINT_64                  ) || \
                                            ((regval) == FFT_CTRL_POINT_32                  ) || \
                                            ((regval) == FFT_CTRL_POINT_16                  )  \
                                                 )

#define FFT_CTRL_CAL_MODE_MASK                BITS(4,5)                                   /*!< FFT CTRL: CAL_MODE Bit Mask */  
#define FFT_CTRL_CAL_MODE_OFS                 4U                                          /*!< FFT CTRL: CAL_MODE Bit Offset */
#define FFT_CTRL_CAL_MODE(regval)             (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FFT CTRL: CAL_MODE Bit Value */  
#define FFT_CTRL_CAL_MODE_TIME_FFT                 FFT_CTRL_CAL_MODE(0)                                                  /*!< TIME_FFT */
#define FFT_CTRL_CAL_MODE_FREQ_IFFT                FFT_CTRL_CAL_MODE(1)                                                  /*!< FREQ_IFFT */
#define FFT_CTRL_CAL_MODE_FREQ_FFT                 FFT_CTRL_CAL_MODE(2)                                                  /*!< FREQ_FFT */
#define FFT_CTRL_CAL_MODE_TIME_IFFT                FFT_CTRL_CAL_MODE(3)                                                  /*!< TIME_IFFT */

/**
  * @brief Check the FFT ctrl cal_mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid cal_mode bits.
  * @retval 1 This is a valid cal_mode bits.
  */
#define IS_FFT_CTRL_CAL_MODE(regval)               (\
                                         ((regval) == FFT_CTRL_CAL_MODE_TIME_FFT            ) || \
                                         ((regval) == FFT_CTRL_CAL_MODE_FREQ_IFFT           ) || \
                                         ((regval) == FFT_CTRL_CAL_MODE_FREQ_FFT            ) || \
                                         ((regval) == FFT_CTRL_CAL_MODE_TIME_IFFT           )  \
                                                 )

#define FFT_CTRL_EN                           BIT(6)                                      /*!< FFT operation enable  - 1'b0: Disable: Disable - 1'b1: Enable:Enable */
#define FFT_CTRL_EN_OFS                       6U                                          /*!< FFT CTRL: EN Bit Offset */
#define FFT_CTRL_EN_VAL(regval)                   (BIT(6) & ((uint32_t)(regval) << 6))        /*!< FFT CTRL: EN Bit Value */  
#define FFT_CTRL_EN_DISABLE                        0x0UL                                                /*!< DISABLE */
#define FFT_CTRL_EN_ENABLE                         BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the FFT ctrl en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid en bit.
  * @retval 1 This is a valid en bit.
  */
#define IS_FFT_CTRL_EN(regval)                     (\
                                               ((regval) == FFT_CTRL_EN_DISABLE             ) || \
                                               ((regval) == FFT_CTRL_EN_ENABLE              )  \
                                                 )

#define FFT_CTRL_INPUT_MODE_MASK              BITS(7,8)                                   /*!< FFT CTRL: INPUT_MODE Bit Mask */  
#define FFT_CTRL_INPUT_MODE_OFS               7U                                          /*!< FFT CTRL: INPUT_MODE Bit Offset */
#define FFT_CTRL_INPUT_MODE(regval)           (BITS(7,8) & ((uint32_t)(regval) << 7))        /*!< FFT CTRL: INPUT_MODE Bit Value */  
#define FFT_CTRL_INPUT_MODE_RIRI                   FFT_CTRL_INPUT_MODE(0)                                                  /*!< RIRI */
#define FFT_CTRL_INPUT_MODE_RNIN                   FFT_CTRL_INPUT_MODE(1)                                                  /*!< RNIN */
#define FFT_CTRL_INPUT_MODE_R                      FFT_CTRL_INPUT_MODE(2)                                                  /*!< R */
#define FFT_CTRL_INPUT_MODE_R_I                    FFT_CTRL_INPUT_MODE(3)                                                  /*!< R_I */

/**
  * @brief Check the FFT ctrl input_mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid input_mode bits.
  * @retval 1 This is a valid input_mode bits.
  */
#define IS_FFT_CTRL_INPUT_MODE(regval)             (\
                                       ((regval) == FFT_CTRL_INPUT_MODE_RIRI                ) || \
                                       ((regval) == FFT_CTRL_INPUT_MODE_RNIN                ) || \
                                       ((regval) == FFT_CTRL_INPUT_MODE_R                   ) || \
                                       ((regval) == FFT_CTRL_INPUT_MODE_R_I                 )  \
                                                 )

#define FFT_CTRL_DATA_FORM                    BIT(9)                                      /*!< Bit selection of FFT calculation data - 1'b0: Q31: 32bit data calculation - 1'b1: Q15: 16bit data calculation  */
#define FFT_CTRL_DATA_FORM_OFS                9U                                          /*!< FFT CTRL: DATA_FORM Bit Offset */
#define FFT_CTRL_DATA_FORM_VAL(regval)            (BIT(9) & ((uint32_t)(regval) << 9))        /*!< FFT CTRL: DATA_FORM Bit Value */  
#define FFT_CTRL_DATA_FORM_Q31                     0x0UL                                                /*!< Q31 */
#define FFT_CTRL_DATA_FORM_Q15                     BIT(9)                                                   /*!< Q15 */

/**
  * @brief Check the FFT ctrl data_form bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid data_form bit.
  * @retval 1 This is a valid data_form bit.
  */
#define IS_FFT_CTRL_DATA_FORM(regval)              (\
                                        ((regval) == FFT_CTRL_DATA_FORM_Q31                 ) || \
                                        ((regval) == FFT_CTRL_DATA_FORM_Q15                 )  \
                                                 )

#define FFT_CTRL_SCAL_EN                      BIT(10)                                      /*!< FFT data input scal enable ctrl - 1'b0: Disable: Disable - 1'b1: Enable:Enable */
#define FFT_CTRL_SCAL_EN_OFS                  10U                                          /*!< FFT CTRL: SCAL_EN Bit Offset */
#define FFT_CTRL_SCAL_EN_VAL(regval)              (BIT(10) & ((uint32_t)(regval) << 10))        /*!< FFT CTRL: SCAL_EN Bit Value */  
#define FFT_CTRL_SCAL_EN_DISABLE                   0x0UL                                                /*!< DISABLE */
#define FFT_CTRL_SCAL_EN_ENABLE                    BIT(10)                                                  /*!< ENABLE */

/**
  * @brief Check the FFT ctrl scal_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid scal_en bit.
  * @retval 1 This is a valid scal_en bit.
  */
#define IS_FFT_CTRL_SCAL_EN(regval)                (\
                                          ((regval) == FFT_CTRL_SCAL_EN_DISABLE             ) || \
                                          ((regval) == FFT_CTRL_SCAL_EN_ENABLE              )  \
                                                 )

#define FFT_CTRL_ROUND_EN                     BIT(11)                                      /*!< FFT data round enable ctrl - 1'b0: Disable: Disable - 1'b1: Enable:Enable */
#define FFT_CTRL_ROUND_EN_OFS                 11U                                          /*!< FFT CTRL: ROUND_EN Bit Offset */
#define FFT_CTRL_ROUND_EN_VAL(regval)             (BIT(11) & ((uint32_t)(regval) << 11))        /*!< FFT CTRL: ROUND_EN Bit Value */  
#define FFT_CTRL_ROUND_EN_DISABLE                  0x0UL                                                /*!< DISABLE */
#define FFT_CTRL_ROUND_EN_ENABLE                   BIT(11)                                                  /*!< ENABLE */

/**
  * @brief Check the FFT ctrl round_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid round_en bit.
  * @retval 1 This is a valid round_en bit.
  */
#define IS_FFT_CTRL_ROUND_EN(regval)               (\
                                         ((regval) == FFT_CTRL_ROUND_EN_DISABLE             ) || \
                                         ((regval) == FFT_CTRL_ROUND_EN_ENABLE              )  \
                                                 )

#define FFT_CTRL_SHIFT_OFS                    BIT(12)                                      /*!< FFT data shift enable ctrl - 1'b0: Disable: Disable - 1'b1: Enable:Enable */
#define FFT_CTRL_SHIFT_OFS_OFS                12U                                          /*!< FFT CTRL: SHIFT_OFS Bit Offset */
#define FFT_CTRL_SHIFT_OFS_VAL(regval)            (BIT(12) & ((uint32_t)(regval) << 12))        /*!< FFT CTRL: SHIFT_OFS Bit Value */  
#define FFT_CTRL_SHIFT_OFS_DISABLE                 0x0UL                                                /*!< DISABLE */
#define FFT_CTRL_SHIFT_OFS_ENABLE                  BIT(12)                                                  /*!< ENABLE */

/**
  * @brief Check the FFT ctrl shift_ofs bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid shift_ofs bit.
  * @retval 1 This is a valid shift_ofs bit.
  */
#define IS_FFT_CTRL_SHIFT_OFS(regval)              (\
                                        ((regval) == FFT_CTRL_SHIFT_OFS_DISABLE             ) || \
                                        ((regval) == FFT_CTRL_SHIFT_OFS_ENABLE              )  \
                                                 )

 /* ===== FFT INT_CTRL Register definition ===== */
#define FFT_INT_CTRL_BUS_WR_ERR_INTR_MASK         BIT(0)                                      /*!< Interrupt Mask for ICB Bus Write Error */
#define FFT_INT_CTRL_BUS_WR_ERR_INTR_MASK_OFS     0U                                          /*!< FFT INT CTRL: BUS_WR_ERR_INTR_MASK Bit Offset */
#define FFT_INT_CTRL_BUS_WR_ERR_INTR_MASK_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FFT INT CTRL: BUS_WR_ERR_INTR_MASK Bit Value */  
#define FFT_INT_CTRL_BUS_RD_ERR_INTR_MASK         BIT(1)                                      /*!< Interrupt Mask for ICB Bus Read Error */
#define FFT_INT_CTRL_BUS_RD_ERR_INTR_MASK_OFS     1U                                          /*!< FFT INT CTRL: BUS_RD_ERR_INTR_MASK Bit Offset */
#define FFT_INT_CTRL_BUS_RD_ERR_INTR_MASK_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FFT INT CTRL: BUS_RD_ERR_INTR_MASK Bit Value */  
#define FFT_INT_CTRL_DONE_INTR_MASK               BIT(2)                                      /*!< Interrupt Mask for FFT Done */
#define FFT_INT_CTRL_DONE_INTR_MASK_OFS           2U                                          /*!< FFT INT CTRL: DONE_INTR_MASK Bit Offset */
#define FFT_INT_CTRL_DONE_INTR_MASK_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FFT INT CTRL: DONE_INTR_MASK Bit Value */  
#define FFT_INT_CTRL_WORK_INTR_MASK               BIT(3)                                      /*!< Interrupt Mask for FFT WORK */
#define FFT_INT_CTRL_WORK_INTR_MASK_OFS           3U                                          /*!< FFT INT CTRL: WORK_INTR_MASK Bit Offset */
#define FFT_INT_CTRL_WORK_INTR_MASK_VAL(regval)       (BIT(3) & ((uint32_t)(regval) << 3))        /*!< FFT INT CTRL: WORK_INTR_MASK Bit Value */  
#define FFT_INT_CTRL_TF_DONE_INTR_MASK            BIT(4)                                      /*!< Interrupt Mask for Twiddle Factor Done */
#define FFT_INT_CTRL_TF_DONE_INTR_MASK_OFS        4U                                          /*!< FFT INT CTRL: TF_DONE_INTR_MASK Bit Offset */
#define FFT_INT_CTRL_TF_DONE_INTR_MASK_VAL(regval)    (BIT(4) & ((uint32_t)(regval) << 4))        /*!< FFT INT CTRL: TF_DONE_INTR_MASK Bit Value */  
 
 /* ===== FFT INT_STATUS Register definition ===== */
#define FFT_INT_STATUS_BUS_WR_ERR_INTR              BIT(0)                                      /*!< Interrupt for ICB Bus Write Error */
#define FFT_INT_STATUS_BUS_WR_ERR_INTR_OFS          0U                                          /*!< FFT INT STATUS: BUS_WR_ERR_INTR Bit Offset */
#define FFT_INT_STATUS_BUS_WR_ERR_INTR_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FFT INT STATUS: BUS_WR_ERR_INTR Bit Value */  
#define FFT_INT_STATUS_BUS_RD_ERR_INTR              BIT(1)                                      /*!< Interrupt for ICB Bus Read Error */
#define FFT_INT_STATUS_BUS_RD_ERR_INTR_OFS          1U                                          /*!< FFT INT STATUS: BUS_RD_ERR_INTR Bit Offset */
#define FFT_INT_STATUS_BUS_RD_ERR_INTR_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FFT INT STATUS: BUS_RD_ERR_INTR Bit Value */  
#define FFT_INT_STATUS_DONE_INTR                    BIT(2)                                      /*!< Interrupt for FFT Done */
#define FFT_INT_STATUS_DONE_INTR_OFS                2U                                          /*!< FFT INT STATUS: DONE_INTR Bit Offset */
#define FFT_INT_STATUS_DONE_INTR_VAL(regval)            (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FFT INT STATUS: DONE_INTR Bit Value */  
#define FFT_INT_STATUS_WORK_INTR                    BIT(3)                                      /*!< Interrupt for FFT WORK */
#define FFT_INT_STATUS_WORK_INTR_OFS                3U                                          /*!< FFT INT STATUS: WORK_INTR Bit Offset */
#define FFT_INT_STATUS_WORK_INTR_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< FFT INT STATUS: WORK_INTR Bit Value */  
#define FFT_INT_STATUS_TF_DONE_INTR                 BIT(4)                                      /*!< Interrupt for Twiddle Factor Done */
#define FFT_INT_STATUS_TF_DONE_INTR_OFS             4U                                          /*!< FFT INT STATUS: TF_DONE_INTR Bit Offset */
#define FFT_INT_STATUS_TF_DONE_INTR_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4))        /*!< FFT INT STATUS: TF_DONE_INTR Bit Value */  
 
 /* ===== FFT BUS_SRC_ADDR_H Register definition ===== */
#define FFT_BUS_SRC_ADDR_H_VAL_MASK                     BITS(0,31)                                   /*!< FFT BUS SRC ADDR H: VAL Bit Mask */  
#define FFT_BUS_SRC_ADDR_H_VAL_OFS                      0U                                          /*!< FFT BUS SRC ADDR H: VAL Bit Offset */
#define FFT_BUS_SRC_ADDR_H_VAL(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FFT BUS SRC ADDR H: VAL Bit Value */  
 
 /* ===== FFT BUS_DES_ADDR_H Register definition ===== */
#define FFT_BUS_DES_ADDR_H_VAL_MASK                     BITS(0,31)                                   /*!< FFT BUS DES ADDR H: VAL Bit Mask */  
#define FFT_BUS_DES_ADDR_H_VAL_OFS                      0U                                          /*!< FFT BUS DES ADDR H: VAL Bit Offset */
#define FFT_BUS_DES_ADDR_H_VAL(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FFT BUS DES ADDR H: VAL Bit Value */  
 
 /* ===== FFT BUS_SRC_ADDR Register definition ===== */
#define FFT_BUS_SRC_ADDR_VAL_MASK                     BITS(0,31)                                   /*!< FFT BUS SRC ADDR: VAL Bit Mask */  
#define FFT_BUS_SRC_ADDR_VAL_OFS                      0U                                          /*!< FFT BUS SRC ADDR: VAL Bit Offset */
#define FFT_BUS_SRC_ADDR_VAL(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FFT BUS SRC ADDR: VAL Bit Value */  
 
 /* ===== FFT BUS_DES_ADDR Register definition ===== */
#define FFT_BUS_DES_ADDR_VAL_MASK                     BITS(0,31)                                   /*!< FFT BUS DES ADDR: VAL Bit Mask */  
#define FFT_BUS_DES_ADDR_VAL_OFS                      0U                                          /*!< FFT BUS DES ADDR: VAL Bit Offset */
#define FFT_BUS_DES_ADDR_VAL(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FFT BUS DES ADDR: VAL Bit Value */  
 
 /* ===== FFT CFG_DONE Register definition ===== */
#define FFT_CFG_DONE_STATUS                       BIT(0)                                      /*!< FFT Configure Operation Done Control */
#define FFT_CFG_DONE_STATUS_OFS                   0U                                          /*!< FFT CFG DONE: STATUS Bit Offset */
#define FFT_CFG_DONE_STATUS_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FFT CFG DONE: STATUS Bit Value */  
 
 /* ===== FFT BUS_SRC_IMAGE_ADDR Register definition ===== */
#define FFT_BUS_SRC_IMAGE_ADDR_VAL_MASK                     BITS(0,31)                                   /*!< FFT BUS SRC IMAGE ADDR: VAL Bit Mask */  
#define FFT_BUS_SRC_IMAGE_ADDR_VAL_OFS                      0U                                          /*!< FFT BUS SRC IMAGE ADDR: VAL Bit Offset */
#define FFT_BUS_SRC_IMAGE_ADDR_VAL(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FFT BUS SRC IMAGE ADDR: VAL Bit Value */  
 
 /* ===== FFT SRAM_SEL Register definition ===== */
#define FFT_SRAM_SEL_TF_DATA                      BIT(0)                                      /*!< FFT Internal SRAM Selection Control - 1'b0: IN_TF: select twiddle factor tranf to SRAM - 1'b1: IN_DATA: select ori data tranf to SRAM */
#define FFT_SRAM_SEL_TF_DATA_OFS                  0U                                          /*!< FFT SRAM SEL: TF_DATA Bit Offset */
#define FFT_SRAM_SEL_TF_DATA_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FFT SRAM SEL: TF_DATA Bit Value */  
#define FFT_SRAM_SEL_TF_DATA_IN_TF                     0x0UL                                            /*!< IN_TF */
#define FFT_SRAM_SEL_TF_DATA_IN_DATA                   BIT(0)                                                   /*!< IN_DATA */

/**
  * @brief Check the FFT sram_sel tf_data bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid tf_data bit.
  * @retval 1 This is a valid tf_data bit.
  */
#define IS_FFT_SRAM_SEL_TF_DATA(regval)                (\
                                          ((regval) == FFT_SRAM_SEL_TF_DATA_IN_TF               ) || \
                                          ((regval) == FFT_SRAM_SEL_TF_DATA_IN_DATA             )  \
                                                 )

 /* ===== FFT IP_VER Register definition ===== */
#define FFT_IP_VER_IP_VER                       BITS(0,31)                

/**
  * @brief  Initialize FFT  operation mode configuration parameter.
  *
  * @param  FFTx the struct of fft peripheral
  * @param  init the init value struct of the FFT  operation mode configuration
  */
void fft_init(FFT_TypeDef *FFTx, FFT_InitTypedef *init);

/**
  * @brief  Set the starting address of handling data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  addr the lower 32 bits of the starting data address
  * @param  addrh the upper 32 bits of the starting data address
  */
void fft_set_src_addr(FFT_TypeDef *FFTx, uint32_t addr, uint32_t addrh);

/**
  * @brief  Set the starting address of imaginary data
  *
  * @param  FFTx the struct of fft peripheral 
  * @param  addr the 32 bits of the starting data address
  */
void fft_set_img_addr(FFT_TypeDef *FFTx, uint32_t addr);

/**
  * @brief  Set the starting address of output data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  addr the lower 32 bits of the starting data address
  * @param  addrh the upper 32 bits of the starting data address
  */
void fft_set_des_addr(FFT_TypeDef *FFTx, uint32_t addr, uint32_t addrh);

/**
  * @brief  Set the location of handling data
  *
  * @param  FFTx the struct of fft peripheral 
  * @param  sel Choose whether to move to rotation factor SRAM or data SRAM
  *     @arg FFT_SRAM_SEL_TF_DATA_IN_TF: select transfer factor SRAM
  *     @arg FFT_SRAM_SEL_TF_DATA_IN_DATA: select data SRAM
  */
void fft_set_sramsel(FFT_TypeDef *FFTx, uint32_t sel);

/**
  * @brief  Enable FFT to move input or TF data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  enable 
  *     @arg FFT_CFG_DONE_STATUS
  */
void fft_cmd(FFT_TypeDef *FFTx, uint32_t enable);

/**
  * @brief  Enables or disables the specified FFT interrupts.
  *
  * @param  FFTx the struct of fft peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  * @param  FFT_IT specifies the FFT interrupt source to be enabled or disabled.
  *           This parameter can be: 
  *     @arg FFT_INT_CTRL_BUS_WR_ERR_INTR_MASK : Bus write error interrupt mask. 
  *     @arg FFT_INT_CTRL_BUS_RD_ERR_INTR_MASK : Bus read error interrupt mask. 
  *     @arg FFT_INT_CTRL_DONE_INTR_MASK : FFT calculate done interrupt mask. 
  *     @arg FFT_INT_CTRL_WORK_INTR_MASK : FFT in working interrupt mask. 
  *     @arg FFT_INT_CTRL_TF_DONE_INTR_MASK : TF loading done interrupt mask.
  *     @arg FFT_INT_CTRL_EXTER_DONE_INTR_MASK : FFt exter fcn calculate done interrupt mask. 
  */
void fft_it_config(FFT_TypeDef *FFTx, ControlStatus NewState, uint32_t FFT_IT);

/**
  * @brief  Clear the interrupt statue bit.	
  *
  * @param  FFTx the struct of fft peripheral		
  * @param  FFT_IT specifies the FFT interrupt source to be cleared.
  *           This parameter can be: 
  *     @arg FFT_INT_STATUS_BUS_WR_ERR_INTR : Bus write error interrupt status. 
  *     @arg FFT_INT_STATUS_BUS_RD_ERR_INTR : Bus read error interrupt status. 
  *     @arg FFT_INT_STATUS_DONE_INTR : FFT calculate done interrupt status. 
  *     @arg FFT_INT_STATUS_WORK_INTR : FFT in working interrupt status. 
  *     @arg FFT_INT_STATUS_TF_DONE_INTR : TF loading done interrupt status.
  *     @arg FFT_INT_STATUS_EXTER_DONE_INTR : FFt exter fcn calculate done interrupt status. 
  */
void fft_clear_it_pending_bit(FFT_TypeDef *FFTx, uint32_t FFT_IT);

/**
  * @brief  Get the interrupt statue bit.	
  *
  * @param  FFTx the struct of fft peripheral		
  * @param  FFT_IT This parameter can be: 
  *     @arg FFT_INT_STATUS_BUS_WR_ERR_INTR : Bus write error interrupt status. 
  *     @arg FFT_INT_STATUS_BUS_RD_ERR_INTR : Bus read error interrupt status. 
  *     @arg FFT_INT_STATUS_DONE_INTR : FFT calculate done interrupt status. 
  *     @arg FFT_INT_STATUS_WORK_INTR : FFT in working interrupt status. 
  *     @arg FFT_INT_STATUS_TF_DONE_INTR : TF loading done interrupt status.
  *     @arg FFT_INT_STATUS_EXTER_DONE_INTR : FFt exter fcn calculate done interrupt status.   
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
FlagStatus fft_get_it_status(FFT_TypeDef *FFTx, uint32_t FFT_IT);

/**
  * @brief  Get FFT IP Version
  *
  * @param  FFTx the struct of fft peripheral
  * @return  the version of FFT IP
  */
uint32_t fft_get_ip_version(FFT_TypeDef *FFTx);

#ifdef __cplusplus
}
#endif

#endif
/* _t0_FFT_H */
