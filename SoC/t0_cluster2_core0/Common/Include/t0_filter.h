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

#ifndef _T0_FILTER_H_
#define _T0_FILTER_H_

/*!
 * @file     t0_filter.h
 * @brief    This file contains all the functions prototypes for the FILTER firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/** 
  * @brief  Filter Tx Channel Configuration Structure definition
  */
typedef struct 
{
    uint32_t   NTXCHX; /*!< Specifies the Tx Channel that will be used. */
    uint64_t    TX_Channel_address; /*!< Specifies  the address of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Address Register */
    uint32_t    TX_Channel_DataSize; /*!< Specifies  the DATASIZE of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Configuration Register */
    uint32_t    TX_Channel_Mode; /*!< Specifies  the MODE of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Configuration Register */

    uint32_t    TX_Channel_Kernel_Len;/*!< Specifies  the Kernel Lenth of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Kernel Length Register */
    uint32_t    TX_Channel_Package_Len;/*!< Specifies  the Package Lenth of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Package Length Register */
    uint32_t    TX_Channel_Distance_Len;/*!< Specifies  the Distance Lenth of Tx Channel
                                        This parameter can be a value of FILTER TX Channel Distance Length Register */
} FilterTXCHxTypeDef;

/** 
  * @brief  Filter Rx Channel Configuration Structure definition
  */
typedef struct 
{
    uint64_t    RX_address;/*!< Specifies  the address of Rx Channel
                            This parameter can be a value of FILTER RX Channel Address Register */
    uint32_t    RX_DataSize;/*!< Specifies  the address of Rx Channel
                                        This parameter can be a value of FILTER RX Channel Address Register */
    uint32_t    RX_Mode;/*!< Specifies  the MODE of Rx Channel
                                        This parameter can be a value of FILTER RX Channel Configuration Register */

    uint32_t    RX_Kernel_Len;/*!< Specifies  the Kernel Lenth of Rx Channel
                                        This parameter can be a value of FILTER RX Channel Kernel Length Register */
    uint32_t    RX_Package_Len;/*!< Specifies  the Package Lenth of Rx Channel
                                        This parameter can be a value of FILTER RX Channel Package Length Register */
    uint32_t    RX_Distance_Len;/*!< Specifies  the Distance Lenth of Rx Channel
                                        This parameter can be a value of FILTER RX Channel Distance Length Register */

} FilterRXTypeDef;

/** 
  * @brief  Filter Arithmetic unit Configuration Structure definition
  */
typedef struct 
{

    uint32_t    AU_Cfg_Signed;/*!< Specifies  whether the signed uses or not
                                        This parameter can be a value of FILTER Arithmetic Unit Configuration Register */
    uint32_t    AU_Cfg_ByPass;/*!< Specifies  whether the bypass uses or not
                                        This parameter can be a value of FILTER Arithmetic Unit Configuration Register */
    uint32_t    AU_Cfg_Mode;/*!< Specifies  the arithmetic unit MODE
                                        This parameter can be a value of FILTER Arithmetic Unit Configuration Register */
    uint32_t    AU_REG0;/*!< Specifies  the arithmetic unit register0
                                        This parameter can be a value of FILTER Arithmetic Unit 0 Register */
    uint32_t    AU_REG1;/*!< Specifies  the arithmetic unit register1
                                        This parameter can be a value of FILTER Arithmetic Unit 1 Register */

} FilterAUTypeDef;

/** 
  * @brief  Filter Q Format Configuration Structure definition
  */
typedef struct 
{
    uint32_t    Q_Format;/*!< Specifies  whether is Q format
                                        This parameter can be a value of FILTER Arithmetic Q format configure Register */
    uint32_t    Q_Clipen;/*!< Specifies  whether enable clipping
                                        This parameter can be a value of FILTER Arithmetic Q format configure Register */
    uint32_t    Q_Round_mode;/*!< Specifies  which rounding mode
                                        This parameter can be a value of FILTER Arithmetic Q format configure Register */

} FilterQFormatTypeDef;

/** 
  * @brief  Filter BINCU unit Configuration Structure definition
  */
typedef struct 
{
    uint32_t    BINCU_TH; /*!< Specifies  the value of binarization threshold register
                                        This parameter can be a value of FILTER binarization threshold  Register */
    uint32_t    BINCU_SetUp;/*!< Specifies  the DATASIZE of binarization 
                                        This parameter can be a value of FILTER binarization DATASIZE format  Register */
    uint32_t    BINCU_Cnt_Counter;/*!< Specifies  the value of binarization and counting unit count 
                                    This parameter can be a value of FILTER binarization result count Register */
    uint32_t    BINCU_En_Counter;/*!< Specifies whether use binarization and counting unit
                                        This parameter can be a value of FILTER binarization result count  Register */
} FilterBINCUTypeDef;

/* TX channel */
#define TX_CH0      0    /*!< Tx channel 0 */
#define TX_CH1      1    /*!< Tx channel 1 */

#define FILTER_TX_CH0_ADD_OFFSET                                         0x0 /*!< FILTER Tx Channel0 Address Register */
#define FILTER_TX_CH0_ADDH_OFFSET                                        0x4 /*!< FILTER Tx Channel0 High Address Register (active when the width of tx channel0 address is greater than 32) */
#define FILTER_TX_CH0_CFG_OFFSET                                         0x8 /*!< FILTER Tx Channel0 Configuration Register */
#define FILTER_TX_CH0_KERNEL_LEN_OFFSET                                  0xc /*!< FILTER Tx Channel0 Kernel Length Register (Number of data in a single transfer) */
#define FILTER_TX_CH0_PACKAGE_LEN_OFFSET                                 0x10 /*!< FILTER Tx Channel0 Package Length Register (The total number of transported data) */
#define FILTER_TX_CH0_DISTANCE_LEN_OFFSET                                0x14 /*!< FILTER Tx Channel0 Distance Length Register (The number of data between different data transfers) */
#define FILTER_TX_CH1_ADD_OFFSET                                         0x18 /*!< FILTER Tx Channel1 Address Register */
#define FILTER_TX_CH1_ADDH_OFFSET                                        0x1c /*!< FILTER Tx Channel1 High Address Register (active when the width of tx channel1 address is greater than 32) */
#define FILTER_TX_CH1_CFG_OFFSET                                         0x20 /*!< FILTER Tx Channel1 Configuration Register */
#define FILTER_TX_CH1_KERNEL_LEN_OFFSET                                  0x24 /*!< FILTER Tx Channel1 Kernel Length Register (Number of data in a single transfer) */
#define FILTER_TX_CH1_PACKAGE_LEN_OFFSET                                 0x28 /*!< FILTER Tx Channel1 Package Length Register (The total number of transported data) */
#define FILTER_TX_CH1_DISTANCE_LEN_OFFSET                                0x2c /*!< FILTER Tx Channel1 Distance Length Register (The number of data between different data transfers) */
#define FILTER_RX_ADD_OFFSET                                             0x30 /*!< FILTER Rx Channel Address Register */
#define FILTER_RX_ADDH_OFFSET                                            0x34 /*!< FILTER Rx Channel High Address Register (active when the width of rx channel address is greater than 32) */
#define FILTER_RX_CFG_OFFSET                                             0x38 /*!< FILTER Rx Channel Configuration Register */
#define FILTER_RX_KERNEL_LEN_OFFSET                                      0x3c /*!< FILTER Rx Channel Kernel Length Register (Number of data in a single transfer) */
#define FILTER_RX_PACKAGE_LEN_OFFSET                                     0x40 /*!< FILTER Rx Channel Package Length Register (The total number of transported data) */
#define FILTER_RX_DISTANCE_LEN_OFFSET                                    0x44 /*!< FILTER Rx Channel Distance Length Register (The number of data between different data transfers) */
#define FILTER_AU_CFG_OFFSET                                             0x48 /*!< FILTER Arithmetic Unit Configuration Register */
#define FILTER_AU_REG0_OFFSET                                            0x4c /*!< FILTER Arithmetic Unit 0 Register */
#define FILTER_AU_REG1_OFFSET                                            0x50 /*!< FILTER Arithmetic Unit 1 Register */
#define FILTER_BINCU_TH_OFFSET                                           0x54 /*!< FILTER Binarization Threshold Register */
#define FILTER_BINCU_I_CNT_OFFSET                                        0x5c /*!< FILTER Binarization Count Register */
#define FILTER_BINCU_CNT_OFFSET                                          0x60 /*!< FILTER Binarization Result Count Register */
#define FILTER_MODE_OFFSET                                               0x64 /*!< FILTER Control Mode Register */
#define FILTER_CMD_OFFSET                                                0x68 /*!< FILTER start register */
#define FILTER_STATUS_OFFSET                                             0x6c /*!< FILTER Status Register */
#define FILTER_LAST_CONTINUE_OFFSET                                      0x70 /*!< FILTER Last Continue Configuration Register */
#define FILTER_LAST_CONTINUE_A_ADDR_OFFSET                               0x74 /*!< FILTER Last Continue Tx Channel0 Address Configuration Register */
#define FILTER_LAST_CONTINUE_A_ADDRH_OFFSET                              0x78 /*!< FILTER Last Continue Tx Channel0 High Address Configuration Register */
#define FILTER_LAST_CONTINUE_B_ADDR_OFFSET                               0x7c /*!< FILTER Last Continue Tx Channel1 Address Configuration Register */
#define FILTER_LAST_CONTINUE_B_ADDRH_OFFSET                              0x80 /*!< FILTER Last Continue Tx Channel1 High Address Configuration Register */
#define FILTER_LAST_CONTINUE_A_LEFT_DAT_OFFSET                           0x84 /*!< FILTER Tx Channel0 Left Data Number Register */
#define FILTER_LAST_CONTINUE_B_LEFT_DAT_OFFSET                           0x88 /*!< FILTER Tx Channel1 Left Data Number Register */
#define FILTER_INTR_EN_OFFSET                                            0x8c /*!< FILTER Interrupt Enable Register */
#define FILTER_Q_CFG_OFFSET                                              0x90 /*!< Q Format Config Register */
#define FILTER_VERSION_OFFSET                                            0x100 /*!< FILTER Version Register */

 /* ===== FILTER TX_CH0_ADD Register definition ===== */
#define FILTER_TX_CH0_ADD_ADD_MASK                     BITS(0,31)                                   /*!< FILTER TX CH0 ADD: ADD Bit Mask */  
#define FILTER_TX_CH0_ADD_ADD_OFS                      0U                                          /*!< FILTER TX CH0 ADD: ADD Bit Offset */
#define FILTER_TX_CH0_ADD_ADD(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 ADD: ADD Bit Value */  
 
 /* ===== FILTER TX_CH0_ADDH Register definition ===== */
#define FILTER_TX_CH0_ADDH_ADDH_MASK                    BITS(0,3)                                   /*!< FILTER TX CH0 ADDH: ADDH Bit Mask */  
#define FILTER_TX_CH0_ADDH_ADDH_OFS                     0U                                          /*!< FILTER TX CH0 ADDH: ADDH Bit Offset */
#define FILTER_TX_CH0_ADDH_ADDH(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 ADDH: ADDH Bit Value */  
 
 /* ===== FILTER TX_CH0_CFG Register definition ===== */
#define FILTER_TX_CH0_CFG_DATASIZE_MASK                BITS(0,1)                                   /*!< FILTER TX CH0 CFG: DATASIZE Bit Mask */  
#define FILTER_TX_CH0_CFG_DATASIZE_OFS                 0U                                          /*!< FILTER TX CH0 CFG: DATASIZE Bit Offset */
#define FILTER_TX_CH0_CFG_DATASIZE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 CFG: DATASIZE Bit Value */  
#define FILTER_TX_CH0_CFG_DATASIZE_8_BIT                    FILTER_TX_CH0_CFG_DATASIZE(0)                                            /*!< 8_BIT */
#define FILTER_TX_CH0_CFG_DATASIZE_16_BIT                   FILTER_TX_CH0_CFG_DATASIZE(1)                                            /*!< 16_BIT */
#define FILTER_TX_CH0_CFG_DATASIZE_32_BIT                   FILTER_TX_CH0_CFG_DATASIZE(2)                                            /*!< 32_BIT */

/**
  * @brief Check the FILTER tx_ch0_cfg datasize bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datasize bits.
  * @retval 1 This is a valid datasize bits.
  */
#define IS_FILTER_TX_CH0_CFG_DATASIZE(regval)               (\
                                         ((regval) == FILTER_TX_CH0_CFG_DATASIZE_8_BIT               ) || \
                                         ((regval) == FILTER_TX_CH0_CFG_DATASIZE_16_BIT              ) || \
                                         ((regval) == FILTER_TX_CH0_CFG_DATASIZE_32_BIT              )  \
                                                 )

#define FILTER_TX_CH0_CFG_MODE_MASK                    BITS(8,9)                                   /*!< FILTER TX CH0 CFG: MODE Bit Mask */  
#define FILTER_TX_CH0_CFG_MODE_OFS                     8U                                          /*!< FILTER TX CH0 CFG: MODE Bit Offset */
#define FILTER_TX_CH0_CFG_MODE(regval)                 (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< FILTER TX CH0 CFG: MODE Bit Value */  
#define FILTER_TX_CH0_CFG_MODE_LINEAR                       FILTER_TX_CH0_CFG_MODE(0)                                            /*!< LINEAR */
#define FILTER_TX_CH0_CFG_MODE_SLIDING                      FILTER_TX_CH0_CFG_MODE(1)                                            /*!< SLIDING */
#define FILTER_TX_CH0_CFG_MODE_CIRCULAR                     FILTER_TX_CH0_CFG_MODE(2)                                            /*!< CIRCULAR */
#define FILTER_TX_CH0_CFG_MODE_2D                           FILTER_TX_CH0_CFG_MODE(3)                                            /*!< 2D */

/**
  * @brief Check the FILTER tx_ch0_cfg mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FILTER_TX_CH0_CFG_MODE(regval)                   (\
                                             ((regval) == FILTER_TX_CH0_CFG_MODE_LINEAR              ) || \
                                             ((regval) == FILTER_TX_CH0_CFG_MODE_SLIDING             ) || \
                                             ((regval) == FILTER_TX_CH0_CFG_MODE_CIRCULAR            ) || \
                                             ((regval) == FILTER_TX_CH0_CFG_MODE_2D                  )  \
                                                 )

 /* ===== FILTER TX_CH0_KERNEL_LEN Register definition ===== */
#define FILTER_TX_CH0_KERNEL_LEN_KERNEL_LEN_MASK              BITS(0,15)                                   /*!< FILTER TX CH0 KERNEL LEN: KERNEL_LEN Bit Mask */  
#define FILTER_TX_CH0_KERNEL_LEN_KERNEL_LEN_OFS               0U                                          /*!< FILTER TX CH0 KERNEL LEN: KERNEL_LEN Bit Offset */
#define FILTER_TX_CH0_KERNEL_LEN_KERNEL_LEN(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 KERNEL LEN: KERNEL_LEN Bit Value */  
 
 /* ===== FILTER TX_CH0_PACKAGE_LEN Register definition ===== */
#define FILTER_TX_CH0_PACKAGE_LEN_PACKAGE_LEN_MASK             BITS(0,15)                                   /*!< FILTER TX CH0 PACKAGE LEN: PACKAGE_LEN Bit Mask */  
#define FILTER_TX_CH0_PACKAGE_LEN_PACKAGE_LEN_OFS              0U                                          /*!< FILTER TX CH0 PACKAGE LEN: PACKAGE_LEN Bit Offset */
#define FILTER_TX_CH0_PACKAGE_LEN_PACKAGE_LEN(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 PACKAGE LEN: PACKAGE_LEN Bit Value */  
 
 /* ===== FILTER TX_CH0_DISTANCE_LEN Register definition ===== */
#define FILTER_TX_CH0_DISTANCE_LEN_DISTANCE_LEN_MASK            BITS(0,15)                                   /*!< FILTER TX CH0 DISTANCE LEN: DISTANCE_LEN Bit Mask */  
#define FILTER_TX_CH0_DISTANCE_LEN_DISTANCE_LEN_OFS             0U                                          /*!< FILTER TX CH0 DISTANCE LEN: DISTANCE_LEN Bit Offset */
#define FILTER_TX_CH0_DISTANCE_LEN_DISTANCE_LEN(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH0 DISTANCE LEN: DISTANCE_LEN Bit Value */  
 
 /* ===== FILTER TX_CH1_ADD Register definition ===== */
#define FILTER_TX_CH1_ADD_ADD_MASK                     BITS(0,31)                                   /*!< FILTER TX CH1 ADD: ADD Bit Mask */  
#define FILTER_TX_CH1_ADD_ADD_OFS                      0U                                          /*!< FILTER TX CH1 ADD: ADD Bit Offset */
#define FILTER_TX_CH1_ADD_ADD(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 ADD: ADD Bit Value */  
 
 /* ===== FILTER TX_CH1_ADDH Register definition ===== */
#define FILTER_TX_CH1_ADDH_ADDH_MASK                    BITS(0,3)                                   /*!< FILTER TX CH1 ADDH: ADDH Bit Mask */  
#define FILTER_TX_CH1_ADDH_ADDH_OFS                     0U                                          /*!< FILTER TX CH1 ADDH: ADDH Bit Offset */
#define FILTER_TX_CH1_ADDH_ADDH(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 ADDH: ADDH Bit Value */  
 
 /* ===== FILTER TX_CH1_CFG Register definition ===== */
#define FILTER_TX_CH1_CFG_DATASIZE_MASK                BITS(0,1)                                   /*!< FILTER TX CH1 CFG: DATASIZE Bit Mask */  
#define FILTER_TX_CH1_CFG_DATASIZE_OFS                 0U                                          /*!< FILTER TX CH1 CFG: DATASIZE Bit Offset */
#define FILTER_TX_CH1_CFG_DATASIZE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 CFG: DATASIZE Bit Value */  
#define FILTER_TX_CH1_CFG_DATASIZE_8_BIT                    FILTER_TX_CH1_CFG_DATASIZE(0)                                            /*!< 8_BIT */
#define FILTER_TX_CH1_CFG_DATASIZE_16_BIT                   FILTER_TX_CH1_CFG_DATASIZE(1)                                            /*!< 16_BIT */
#define FILTER_TX_CH1_CFG_DATASIZE_32_BIT                   FILTER_TX_CH1_CFG_DATASIZE(2)                                            /*!< 32_BIT */

/**
  * @brief Check the FILTER tx_ch1_cfg datasize bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datasize bits.
  * @retval 1 This is a valid datasize bits.
  */
#define IS_FILTER_TX_CH1_CFG_DATASIZE(regval)               (\
                                         ((regval) == FILTER_TX_CH1_CFG_DATASIZE_8_BIT               ) || \
                                         ((regval) == FILTER_TX_CH1_CFG_DATASIZE_16_BIT              ) || \
                                         ((regval) == FILTER_TX_CH1_CFG_DATASIZE_32_BIT              )  \
                                                 )

#define FILTER_TX_CH1_CFG_MODE_MASK                    BITS(8,9)                                   /*!< FILTER TX CH1 CFG: MODE Bit Mask */  
#define FILTER_TX_CH1_CFG_MODE_OFS                     8U                                          /*!< FILTER TX CH1 CFG: MODE Bit Offset */
#define FILTER_TX_CH1_CFG_MODE(regval)                 (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< FILTER TX CH1 CFG: MODE Bit Value */  
#define FILTER_TX_CH1_CFG_MODE_LINEAR                       FILTER_TX_CH1_CFG_MODE(0)                                            /*!< LINEAR */
#define FILTER_TX_CH1_CFG_MODE_SLIDING                      FILTER_TX_CH1_CFG_MODE(1)                                            /*!< SLIDING */
#define FILTER_TX_CH1_CFG_MODE_CIRCULAR                     FILTER_TX_CH1_CFG_MODE(2)                                            /*!< CIRCULAR */
#define FILTER_TX_CH1_CFG_MODE_2D                           FILTER_TX_CH1_CFG_MODE(3)                                            /*!< 2D */

/**
  * @brief Check the FILTER tx_ch1_cfg mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FILTER_TX_CH1_CFG_MODE(regval)                   (\
                                             ((regval) == FILTER_TX_CH1_CFG_MODE_LINEAR              ) || \
                                             ((regval) == FILTER_TX_CH1_CFG_MODE_SLIDING             ) || \
                                             ((regval) == FILTER_TX_CH1_CFG_MODE_CIRCULAR            ) || \
                                             ((regval) == FILTER_TX_CH1_CFG_MODE_2D                  )  \
                                                 )

 /* ===== FILTER TX_CH1_KERNEL_LEN Register definition ===== */
#define FILTER_TX_CH1_KERNEL_LEN_KERNEL_LEN_MASK              BITS(0,15)                                   /*!< FILTER TX CH1 KERNEL LEN: KERNEL_LEN Bit Mask */  
#define FILTER_TX_CH1_KERNEL_LEN_KERNEL_LEN_OFS               0U                                          /*!< FILTER TX CH1 KERNEL LEN: KERNEL_LEN Bit Offset */
#define FILTER_TX_CH1_KERNEL_LEN_KERNEL_LEN(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 KERNEL LEN: KERNEL_LEN Bit Value */  
 
 /* ===== FILTER TX_CH1_PACKAGE_LEN Register definition ===== */
#define FILTER_TX_CH1_PACKAGE_LEN_PACKAGE_LEN_MASK             BITS(0,15)                                   /*!< FILTER TX CH1 PACKAGE LEN: PACKAGE_LEN Bit Mask */  
#define FILTER_TX_CH1_PACKAGE_LEN_PACKAGE_LEN_OFS              0U                                          /*!< FILTER TX CH1 PACKAGE LEN: PACKAGE_LEN Bit Offset */
#define FILTER_TX_CH1_PACKAGE_LEN_PACKAGE_LEN(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 PACKAGE LEN: PACKAGE_LEN Bit Value */  
 
 /* ===== FILTER TX_CH1_DISTANCE_LEN Register definition ===== */
#define FILTER_TX_CH1_DISTANCE_LEN_DISTANCE_LEN_MASK            BITS(0,15)                                   /*!< FILTER TX CH1 DISTANCE LEN: DISTANCE_LEN Bit Mask */  
#define FILTER_TX_CH1_DISTANCE_LEN_DISTANCE_LEN_OFS             0U                                          /*!< FILTER TX CH1 DISTANCE LEN: DISTANCE_LEN Bit Offset */
#define FILTER_TX_CH1_DISTANCE_LEN_DISTANCE_LEN(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER TX CH1 DISTANCE LEN: DISTANCE_LEN Bit Value */  
 
 /* ===== FILTER RX_ADD Register definition ===== */
#define FILTER_RX_ADD_ADD_MASK                     BITS(0,31)                                   /*!< FILTER RX ADD: ADD Bit Mask */  
#define FILTER_RX_ADD_ADD_OFS                      0U                                          /*!< FILTER RX ADD: ADD Bit Offset */
#define FILTER_RX_ADD_ADD(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER RX ADD: ADD Bit Value */  
 
 /* ===== FILTER RX_ADDH Register definition ===== */
#define FILTER_RX_ADDH_ADDH_MASK                    BITS(0,3)                                   /*!< FILTER RX ADDH: ADDH Bit Mask */  
#define FILTER_RX_ADDH_ADDH_OFS                     0U                                          /*!< FILTER RX ADDH: ADDH Bit Offset */
#define FILTER_RX_ADDH_ADDH(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< FILTER RX ADDH: ADDH Bit Value */  
 
 /* ===== FILTER RX_CFG Register definition ===== */
#define FILTER_RX_CFG_DATASIZE_MASK                BITS(0,1)                                   /*!< FILTER RX CFG: DATASIZE Bit Mask */  
#define FILTER_RX_CFG_DATASIZE_OFS                 0U                                          /*!< FILTER RX CFG: DATASIZE Bit Offset */
#define FILTER_RX_CFG_DATASIZE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< FILTER RX CFG: DATASIZE Bit Value */  
#define FILTER_RX_CFG_DATASIZE_8_BIT                    FILTER_RX_CFG_DATASIZE(0)                                                /*!< 8_BIT */
#define FILTER_RX_CFG_DATASIZE_16_BIT                   FILTER_RX_CFG_DATASIZE(1)                                                /*!< 16_BIT */
#define FILTER_RX_CFG_DATASIZE_32_BIT                   FILTER_RX_CFG_DATASIZE(2)                                                /*!< 32_BIT */

/**
  * @brief Check the FILTER rx_cfg datasize bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datasize bits.
  * @retval 1 This is a valid datasize bits.
  */
#define IS_FILTER_RX_CFG_DATASIZE(regval)               (\
                                         ((regval) == FILTER_RX_CFG_DATASIZE_8_BIT               ) || \
                                         ((regval) == FILTER_RX_CFG_DATASIZE_16_BIT              ) || \
                                         ((regval) == FILTER_RX_CFG_DATASIZE_32_BIT              )  \
                                                 )

#define FILTER_RX_CFG_MODE_MASK                    BITS(8,9)                                   /*!< FILTER RX CFG: MODE Bit Mask */  
#define FILTER_RX_CFG_MODE_OFS                     8U                                          /*!< FILTER RX CFG: MODE Bit Offset */
#define FILTER_RX_CFG_MODE(regval)                 (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< FILTER RX CFG: MODE Bit Value */  
#define FILTER_RX_CFG_MODE_LINEAR                       FILTER_RX_CFG_MODE(0)                                                /*!< LINEAR */
#define FILTER_RX_CFG_MODE_2D_COL                       FILTER_RX_CFG_MODE(1)                                                /*!< 2D_COL */
#define FILTER_RX_CFG_MODE_2D_ROW                       FILTER_RX_CFG_MODE(2)                                                /*!< 2D_ROW */

/**
  * @brief Check the FILTER rx_cfg mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FILTER_RX_CFG_MODE(regval)                   (\
                                             ((regval) == FILTER_RX_CFG_MODE_LINEAR              ) || \
                                             ((regval) == FILTER_RX_CFG_MODE_2D_COL              ) || \
                                             ((regval) == FILTER_RX_CFG_MODE_2D_ROW              )  \
                                                 )

 /* ===== FILTER RX_KERNEL_LEN Register definition ===== */
#define FILTER_RX_KERNEL_LEN_KERNEL_LEN_MASK              BITS(0,15)                                   /*!< FILTER RX KERNEL LEN: KERNEL_LEN Bit Mask */  
#define FILTER_RX_KERNEL_LEN_KERNEL_LEN_OFS               0U                                          /*!< FILTER RX KERNEL LEN: KERNEL_LEN Bit Offset */
#define FILTER_RX_KERNEL_LEN_KERNEL_LEN(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER RX KERNEL LEN: KERNEL_LEN Bit Value */  
 
 /* ===== FILTER RX_PACKAGE_LEN Register definition ===== */
#define FILTER_RX_PACKAGE_LEN_PACKAGE_LEN_MASK             BITS(0,15)                                   /*!< FILTER RX PACKAGE LEN: PACKAGE_LEN Bit Mask */  
#define FILTER_RX_PACKAGE_LEN_PACKAGE_LEN_OFS              0U                                          /*!< FILTER RX PACKAGE LEN: PACKAGE_LEN Bit Offset */
#define FILTER_RX_PACKAGE_LEN_PACKAGE_LEN(regval)          (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER RX PACKAGE LEN: PACKAGE_LEN Bit Value */  
 
 /* ===== FILTER RX_DISTANCE_LEN Register definition ===== */
#define FILTER_RX_DISTANCE_LEN_DISTANCE_LEN_MASK            BITS(0,15)                                   /*!< FILTER RX DISTANCE LEN: DISTANCE_LEN Bit Mask */  
#define FILTER_RX_DISTANCE_LEN_DISTANCE_LEN_OFS             0U                                          /*!< FILTER RX DISTANCE LEN: DISTANCE_LEN Bit Offset */
#define FILTER_RX_DISTANCE_LEN_DISTANCE_LEN(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER RX DISTANCE LEN: DISTANCE_LEN Bit Value */  
 
 /* ===== FILTER AU_CFG Register definition ===== */
#define FILTER_AU_CFG_USE_SIGNED                   BIT(0)                                      /*!< Arithmetic unit result signed or not - 1'b0: not: not signed - 1'b1: is: signed */
#define FILTER_AU_CFG_USE_SIGNED_OFS               0U                                          /*!< FILTER AU CFG: USE_SIGNED Bit Offset */
#define FILTER_AU_CFG_USE_SIGNED_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER AU CFG: USE_SIGNED Bit Value */  
#define FILTER_AU_CFG_USE_SIGNED_NOT                    0x0UL                                              /*!< NOT */
#define FILTER_AU_CFG_USE_SIGNED_IS                     BIT(0)                                                   /*!< IS */

/**
  * @brief Check the FILTER au_cfg use_signed bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid use_signed bit.
  * @retval 1 This is a valid use_signed bit.
  */
#define IS_FILTER_AU_CFG_USE_SIGNED(regval)             (\
                                       ((regval) == FILTER_AU_CFG_USE_SIGNED_NOT                 ) || \
                                       ((regval) == FILTER_AU_CFG_USE_SIGNED_IS                  )  \
                                                 )

#define FILTER_AU_CFG_BYPASS                       BIT(1)                                      /*!< Arithmetic Unit bypass or not - 1'b0: not: not bypass AU - 1'b1: is: bypass AU */
#define FILTER_AU_CFG_BYPASS_OFS                   1U                                          /*!< FILTER AU CFG: BYPASS Bit Offset */
#define FILTER_AU_CFG_BYPASS_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FILTER AU CFG: BYPASS Bit Value */  
#define FILTER_AU_CFG_BYPASS_NOT                        0x0UL                                              /*!< NOT */
#define FILTER_AU_CFG_BYPASS_IS                         BIT(1)                                                   /*!< IS */

/**
  * @brief Check the FILTER au_cfg bypass bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid bypass bit.
  * @retval 1 This is a valid bypass bit.
  */
#define IS_FILTER_AU_CFG_BYPASS(regval)                 (\
                                           ((regval) == FILTER_AU_CFG_BYPASS_NOT                 ) || \
                                           ((regval) == FILTER_AU_CFG_BYPASS_IS                  )  \
                                                 )

#define FILTER_AU_CFG_MODE_MASK                    BITS(8,11)                                   /*!< FILTER AU CFG: MODE Bit Mask */  
#define FILTER_AU_CFG_MODE_OFS                     8U                                          /*!< FILTER AU CFG: MODE Bit Offset */
#define FILTER_AU_CFG_MODE(regval)                 (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< FILTER AU CFG: MODE Bit Value */  
#define FILTER_AU_CFG_MODE_A_MUL_B                      FILTER_AU_CFG_MODE(0)                                                /*!< A_MUL_B */
#define FILTER_AU_CFG_MODE_A_MUL_B_ADD_REG0             FILTER_AU_CFG_MODE(1)                                                /*!< A_MUL_B_ADD_REG0 */
#define FILTER_AU_CFG_MODE_A_MUL_B_ACCUMULATION             FILTER_AU_CFG_MODE(2)                                                /*!< A_MUL_B_ACCUMULATION */
#define FILTER_AU_CFG_MODE_A_MUL_A                      FILTER_AU_CFG_MODE(3)                                                /*!< A_MUL_A */
#define FILTER_AU_CFG_MODE_A_MUL_A_ADD_B                FILTER_AU_CFG_MODE(4)                                                /*!< A_MUL_A_ADD_B */
#define FILTER_AU_CFG_MODE_A_MUL_A_SUB_B                FILTER_AU_CFG_MODE(5)                                                /*!< A_MUL_A_SUB_B */
#define FILTER_AU_CFG_MODE_A_MUL_A_ACCUMULATION             FILTER_AU_CFG_MODE(6)                                                /*!< A_MUL_A_ACCUMULATION */
#define FILTER_AU_CFG_MODE_A_MUL_A_ADD_REG0             FILTER_AU_CFG_MODE(7)                                                /*!< A_MUL_A_ADD_REG0 */
#define FILTER_AU_CFG_MODE_A_MUL_REG1                   FILTER_AU_CFG_MODE(8)                                                /*!< A_MUL_REG1 */
#define FILTER_AU_CFG_MODE_A_MUL_REG1_ADD_B             FILTER_AU_CFG_MODE(9)                                                /*!< A_MUL_REG1_ADD_B */
#define FILTER_AU_CFG_MODE_A_MUL_REG1_SUB_B             FILTER_AU_CFG_MODE(10)                                                /*!< A_MUL_REG1_SUB_B */
#define FILTER_AU_CFG_MODE_A_MUL_REG1_ADD_REG0             FILTER_AU_CFG_MODE(11)                                                /*!< A_MUL_REG1_ADD_REG0 */
#define FILTER_AU_CFG_MODE_A_MUL_REG1_ACCUMULATION             FILTER_AU_CFG_MODE(12)                                                /*!< A_MUL_REG1_ACCUMULATION */
#define FILTER_AU_CFG_MODE_A_ADD_B                      FILTER_AU_CFG_MODE(13)                                                /*!< A_ADD_B */
#define FILTER_AU_CFG_MODE_A_SUB_B                      FILTER_AU_CFG_MODE(14)                                                /*!< A_SUB_B */
#define FILTER_AU_CFG_MODE_A_ADD_REG0                   FILTER_AU_CFG_MODE(15)                                                /*!< A_ADD_REG0 */

/**
  * @brief Check the FILTER au_cfg mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FILTER_AU_CFG_MODE(regval)                   (\
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_B             ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_B_ADD_REG0    ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_B_ACCUMULATION) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_A             ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_A_ADD_B       ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_A_SUB_B       ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_A_ACCUMULATION) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_A_ADD_REG0    ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_REG1          ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_REG1_ADD_B    ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_REG1_SUB_B    ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_REG1_ADD_REG0 ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_MUL_REG1_ACCUMULATION) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_ADD_B             ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_SUB_B             ) || \
                                             ((regval) == FILTER_AU_CFG_MODE_A_ADD_REG0          )  \
                                                 )

 /* ===== FILTER AU_REG0 Register definition ===== */
#define FILTER_AU_REG0_REG0_MASK                    BITS(0,31)                                   /*!< FILTER AU REG0: REG0 Bit Mask */  
#define FILTER_AU_REG0_REG0_OFS                     0U                                          /*!< FILTER AU REG0: REG0 Bit Offset */
#define FILTER_AU_REG0_REG0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER AU REG0: REG0 Bit Value */  
 
 /* ===== FILTER AU_REG1 Register definition ===== */
#define FILTER_AU_REG1_REG1_MASK                    BITS(0,31)                                   /*!< FILTER AU REG1: REG1 Bit Mask */  
#define FILTER_AU_REG1_REG1_OFS                     0U                                          /*!< FILTER AU REG1: REG1 Bit Offset */
#define FILTER_AU_REG1_REG1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER AU REG1: REG1 Bit Value */  
 
 /* ===== FILTER BINCU_TH Register definition ===== */
#define FILTER_BINCU_TH_TH_MASK                      BITS(0,31)                                   /*!< FILTER BINCU TH: TH Bit Mask */  
#define FILTER_BINCU_TH_TH_OFS                       0U                                          /*!< FILTER BINCU TH: TH Bit Offset */
#define FILTER_BINCU_TH_TH(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FILTER BINCU TH: TH Bit Value */  
 
 /* ===== FILTER BINCU_I_CNT Register definition ===== */
#define FILTER_BINCU_I_CNT_I_COUNTER                    BITS(0,15)                
 
 /* ===== FILTER BINCU_CNT Register definition ===== */
#define FILTER_BINCU_CNT_COUNTER_MASK                 BITS(0,15)                                   /*!< FILTER BINCU CNT: COUNTER Bit Mask */  
#define FILTER_BINCU_CNT_COUNTER_OFS                  0U                                          /*!< FILTER BINCU CNT: COUNTER Bit Offset */
#define FILTER_BINCU_CNT_COUNTER(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< FILTER BINCU CNT: COUNTER Bit Value */  
#define FILTER_BINCU_CNT_EN_COUNTER                   BIT(31)                                      /*!< Binarization and counting unit enable. - 1'b0: disable: not enable - 1'b1: enable: enable */
#define FILTER_BINCU_CNT_EN_COUNTER_OFS               31U                                          /*!< FILTER BINCU CNT: EN_COUNTER Bit Offset */
#define FILTER_BINCU_CNT_EN_COUNTER_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< FILTER BINCU CNT: EN_COUNTER Bit Value */  
#define FILTER_BINCU_CNT_EN_COUNTER_DISABLE                0x0UL                                           /*!< DISABLE */
#define FILTER_BINCU_CNT_EN_COUNTER_ENABLE                 BIT(31)                                                  /*!< ENABLE */

/**
  * @brief Check the FILTER bincu_cnt en_counter bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid en_counter bit.
  * @retval 1 This is a valid en_counter bit.
  */
#define IS_FILTER_BINCU_CNT_EN_COUNTER(regval)             (\
                                       ((regval) == FILTER_BINCU_CNT_EN_COUNTER_DISABLE             ) || \
                                       ((regval) == FILTER_BINCU_CNT_EN_COUNTER_ENABLE              )  \
                                                 )

 /* ===== FILTER MODE Register definition ===== */
#define FILTER_MODE_MODE_MASK                    BITS(0,3)                                   /*!< FILTER MODE: MODE Bit Mask */  
#define FILTER_MODE_MODE_OFS                     0U                                          /*!< FILTER MODE: MODE Bit Offset */
#define FILTER_MODE_MODE(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< FILTER MODE: MODE Bit Value */  
#define FILTER_MODE_MODE_MA_MB_ALU_OUT                FILTER_MODE_MODE(0)                                                  /*!< MA_MB_ALU_OUT */
#define FILTER_MODE_MODE_SA_MB_ALU_OUT                FILTER_MODE_MODE(1)                                                  /*!< SA_MB_ALU_OUT */
#define FILTER_MODE_MODE_MA_ALU_OUT                   FILTER_MODE_MODE(2)                                                  /*!< MA_ALU_OUT */
#define FILTER_MODE_MODE_SA_ALU_OUT                   FILTER_MODE_MODE(3)                                                  /*!< SA_ALU_OUT */
#define FILTER_MODE_MODE_MA_MB_ALU_BINCU              FILTER_MODE_MODE(4)                                                  /*!< MA_MB_ALU_BINCU */
#define FILTER_MODE_MODE_SA_MB_ALU_BINCU              FILTER_MODE_MODE(5)                                                  /*!< SA_MB_ALU_BINCU */
#define FILTER_MODE_MODE_MA_ALU_BINCU                 FILTER_MODE_MODE(6)                                                  /*!< MA_ALU_BINCU */
#define FILTER_MODE_MODE_SA_ALU_BINCU                 FILTER_MODE_MODE(7)                                                  /*!< SA_ALU_BINCU */
#define FILTER_MODE_MODE_MA_MB_ALU_BINCU_OUT             FILTER_MODE_MODE(8)                                                  /*!< MA_MB_ALU_BINCU_OUT */
#define FILTER_MODE_MODE_SA_MB_ALU_BINCU_OUT             FILTER_MODE_MODE(9)                                                  /*!< SA_MB_ALU_BINCU_OUT */
#define FILTER_MODE_MODE_MA_ALU_BINCU_OUT             FILTER_MODE_MODE(10)                                                  /*!< MA_ALU_BINCU_OUT */
#define FILTER_MODE_MODE_SA_ALU_BINCU_OUT             FILTER_MODE_MODE(11)                                                  /*!< SA_ALU_BINCU_OUT */
#define FILTER_MODE_MODE_STREAM_ALU_BINCU             FILTER_MODE_MODE(12)                                                  /*!< STREAM_ALU_BINCU */
#define FILTER_MODE_MODE_STREAM_ALU_BINCU_OUT             FILTER_MODE_MODE(13)                                                  /*!< STREAM_ALU_BINCU_OUT */

/**
  * @brief Check the FILTER mode mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FILTER_MODE_MODE(regval)                   (\
                                             ((regval) == FILTER_MODE_MODE_MA_MB_ALU_OUT       ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_MB_ALU_OUT       ) || \
                                             ((regval) == FILTER_MODE_MODE_MA_ALU_OUT          ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_ALU_OUT          ) || \
                                             ((regval) == FILTER_MODE_MODE_MA_MB_ALU_BINCU     ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_MB_ALU_BINCU     ) || \
                                             ((regval) == FILTER_MODE_MODE_MA_ALU_BINCU        ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_ALU_BINCU        ) || \
                                             ((regval) == FILTER_MODE_MODE_MA_MB_ALU_BINCU_OUT ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_MB_ALU_BINCU_OUT ) || \
                                             ((regval) == FILTER_MODE_MODE_MA_ALU_BINCU_OUT    ) || \
                                             ((regval) == FILTER_MODE_MODE_SA_ALU_BINCU_OUT    ) || \
                                             ((regval) == FILTER_MODE_MODE_STREAM_ALU_BINCU    ) || \
                                             ((regval) == FILTER_MODE_MODE_STREAM_ALU_BINCU_OUT)  \
                                                 )

 /* ===== FILTER CMD Register definition ===== */
#define FILTER_CMD_START                        BIT(0)                                      /*!< Filter start enable. Set 1 to start the filter. - 1'b0: disable: - 1'b1: enable: */
#define FILTER_CMD_START_OFS                    0U                                          /*!< FILTER CMD: START Bit Offset */
#define FILTER_CMD_START_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER CMD: START Bit Value */  
#define FILTER_CMD_START_DISABLE                     0x0UL                                                 /*!< DISABLE */
#define FILTER_CMD_START_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FILTER cmd start bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid start bit.
  * @retval 1 This is a valid start bit.
  */
#define IS_FILTER_CMD_START(regval)                  (\
                                            ((regval) == FILTER_CMD_START_DISABLE             ) || \
                                            ((regval) == FILTER_CMD_START_ENABLE              )  \
                                                 )

 /* ===== FILTER STATUS Register definition ===== */
#define FILTER_STATUS_DONE                         BIT(0)                                      /*!< Trans done software write 0 to clear */
#define FILTER_STATUS_DONE_OFS                     0U                                          /*!< FILTER STATUS: DONE Bit Offset */
#define FILTER_STATUS_DONE_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER STATUS: DONE Bit Value */  
#define FILTER_STATUS_ACT_EVENT                    BIT(1)                                      /*!< This bit field will be set when bincu receives data greater than the 'th' field in BINCU_TH regisetr and the number of data is greater the 'counter' field in BINCU_CNT register. software write 0 to clear */
#define FILTER_STATUS_ACT_EVENT_OFS                1U                                          /*!< FILTER STATUS: ACT_EVENT Bit Offset */
#define FILTER_STATUS_ACT_EVENT_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FILTER STATUS: ACT_EVENT Bit Value */  
#define FILTER_STATUS_TX0_ERR                      BIT(2)                                      /*!< Tx channel0 bus responese error software write 0 to clear */
#define FILTER_STATUS_TX0_ERR_OFS                  2U                                          /*!< FILTER STATUS: TX0_ERR Bit Offset */
#define FILTER_STATUS_TX0_ERR_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FILTER STATUS: TX0_ERR Bit Value */  
#define FILTER_STATUS_TX1_ERR                      BIT(3)                                      /*!< Tx channel1 bus response error software write 0 to clear */
#define FILTER_STATUS_TX1_ERR_OFS                  3U                                          /*!< FILTER STATUS: TX1_ERR Bit Offset */
#define FILTER_STATUS_TX1_ERR_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< FILTER STATUS: TX1_ERR Bit Value */  
#define FILTER_STATUS_RX_ERR                       BIT(4)                                      /*!< Rx channel bus response error software write 0 to clear */
#define FILTER_STATUS_RX_ERR_OFS                   4U                                          /*!< FILTER STATUS: RX_ERR Bit Offset */
#define FILTER_STATUS_RX_ERR_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< FILTER STATUS: RX_ERR Bit Value */  
#define FILTER_STATUS_CAL_ERR                      BIT(5)                                      /*!< calculate error Hardware set 1 when A<B in A-B mode When the error occurs, the calculation is not affected. Software write 0 to clear */
#define FILTER_STATUS_CAL_ERR_OFS                  5U                                          /*!< FILTER STATUS: CAL_ERR Bit Offset */
#define FILTER_STATUS_CAL_ERR_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< FILTER STATUS: CAL_ERR Bit Value */  
#define FILTER_STATUS_CFG_ERR                      BIT(6)                                      /*!< config error Hardware set 1 when config error occurs Software write 0 to clear */
#define FILTER_STATUS_CFG_ERR_OFS                  6U                                          /*!< FILTER STATUS: CFG_ERR Bit Offset */
#define FILTER_STATUS_CFG_ERR_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< FILTER STATUS: CFG_ERR Bit Value */  
#define FILTER_STATUS_SAT                          BIT(7)                                      /*!< Saturation flag Saturation occurs when the result of an accumulation of q format exceeds the numeric range of the accumulator. Hardware set 1 when saturation occurs Software write 0 to clear */
#define FILTER_STATUS_SAT_OFS                      7U                                          /*!< FILTER STATUS: SAT Bit Offset */
#define FILTER_STATUS_SAT_VAL(regval)                  (BIT(7) & ((uint32_t)(regval) << 7))        /*!< FILTER STATUS: SAT Bit Value */  
 
 /* ===== FILTER LAST_CONTINUE Register definition ===== */
#define FILTER_LAST_CONTINUE_A_EN                         BIT(0)                                      /*!< Channel0 last continue enable - 1'b0: disable: - 1'b1: enable: */
#define FILTER_LAST_CONTINUE_A_EN_OFS                     0U                                          /*!< FILTER LAST CONTINUE: A_EN Bit Offset */
#define FILTER_LAST_CONTINUE_A_EN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER LAST CONTINUE: A_EN Bit Value */  
#define FILTER_LAST_CONTINUE_A_EN_DISABLE                      0x0UL                                       /*!< DISABLE */
#define FILTER_LAST_CONTINUE_A_EN_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FILTER last_continue a_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid a_en bit.
  * @retval 1 This is a valid a_en bit.
  */
#define IS_FILTER_LAST_CONTINUE_A_EN(regval)                   (\
                                             ((regval) == FILTER_LAST_CONTINUE_A_EN_DISABLE             ) || \
                                             ((regval) == FILTER_LAST_CONTINUE_A_EN_ENABLE              )  \
                                                 )

#define FILTER_LAST_CONTINUE_B_EN                         BIT(1)                                      /*!< Channel1 last continue enable - 1'b0: disable: - 1'b1: enable: */
#define FILTER_LAST_CONTINUE_B_EN_OFS                     1U                                          /*!< FILTER LAST CONTINUE: B_EN Bit Offset */
#define FILTER_LAST_CONTINUE_B_EN_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FILTER LAST CONTINUE: B_EN Bit Value */  
#define FILTER_LAST_CONTINUE_B_EN_DISABLE                      0x0UL                                       /*!< DISABLE */
#define FILTER_LAST_CONTINUE_B_EN_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FILTER last_continue b_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid b_en bit.
  * @retval 1 This is a valid b_en bit.
  */
#define IS_FILTER_LAST_CONTINUE_B_EN(regval)                   (\
                                             ((regval) == FILTER_LAST_CONTINUE_B_EN_DISABLE             ) || \
                                             ((regval) == FILTER_LAST_CONTINUE_B_EN_ENABLE              )  \
                                                 )

 /* ===== FILTER LAST_CONTINUE_A_ADDR Register definition ===== */
#define FILTER_LAST_CONTINUE_A_ADDR_ADDR                         BITS(0,31)                
 
 /* ===== FILTER LAST_CONTINUE_A_ADDRH Register definition ===== */
#define FILTER_LAST_CONTINUE_A_ADDRH_ADDRH                        BITS(0,3)                
 
 /* ===== FILTER LAST_CONTINUE_B_ADDR Register definition ===== */
#define FILTER_LAST_CONTINUE_B_ADDR_ADDR                         BITS(0,31)                
 
 /* ===== FILTER LAST_CONTINUE_B_ADDRH Register definition ===== */
#define FILTER_LAST_CONTINUE_B_ADDRH_ADDRH                        BITS(0,3)                
 
 /* ===== FILTER LAST_CONTINUE_A_LEFT_DAT Register definition ===== */
#define FILTER_LAST_CONTINUE_A_LEFT_DAT_CNT                          BITS(0,15)                
 
 /* ===== FILTER LAST_CONTINUE_B_LEFT_DAT Register definition ===== */
#define FILTER_LAST_CONTINUE_B_LEFT_DAT_CNT                          BITS(0,15)                
 
 /* ===== FILTER INTR_EN Register definition ===== */
#define FILTER_INTR_EN_DONE                         BIT(0)                                      /*!< Trans done interrupt enable Software set 1 to enable */
#define FILTER_INTR_EN_DONE_OFS                     0U                                          /*!< FILTER INTR EN: DONE Bit Offset */
#define FILTER_INTR_EN_DONE_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER INTR EN: DONE Bit Value */  
#define FILTER_INTR_EN_ACT_EVENT                    BIT(1)                                      /*!< Act event interrupt enable software set 1 to enable */
#define FILTER_INTR_EN_ACT_EVENT_OFS                1U                                          /*!< FILTER INTR EN: ACT_EVENT Bit Offset */
#define FILTER_INTR_EN_ACT_EVENT_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FILTER INTR EN: ACT_EVENT Bit Value */  
#define FILTER_INTR_EN_TX0_ERR                      BIT(2)                                      /*!< Tx channel0 bus response error interrupt enable software set 1 to enable */
#define FILTER_INTR_EN_TX0_ERR_OFS                  2U                                          /*!< FILTER INTR EN: TX0_ERR Bit Offset */
#define FILTER_INTR_EN_TX0_ERR_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FILTER INTR EN: TX0_ERR Bit Value */  
#define FILTER_INTR_EN_TX1_ERR                      BIT(3)                                      /*!< Tx channel1 bus response error interrupt enable software set 1 to enable */
#define FILTER_INTR_EN_TX1_ERR_OFS                  3U                                          /*!< FILTER INTR EN: TX1_ERR Bit Offset */
#define FILTER_INTR_EN_TX1_ERR_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< FILTER INTR EN: TX1_ERR Bit Value */  
#define FILTER_INTR_EN_RX_ERR                       BIT(4)                                      /*!< Rx channel bus response error interrupt enable software set 1 to enable */
#define FILTER_INTR_EN_RX_ERR_OFS                   4U                                          /*!< FILTER INTR EN: RX_ERR Bit Offset */
#define FILTER_INTR_EN_RX_ERR_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< FILTER INTR EN: RX_ERR Bit Value */  
#define FILTER_INTR_EN_CAL_ERR                      BIT(5)                                      /*!< calculate error interrupt enable Software set 1 to enable */
#define FILTER_INTR_EN_CAL_ERR_OFS                  5U                                          /*!< FILTER INTR EN: CAL_ERR Bit Offset */
#define FILTER_INTR_EN_CAL_ERR_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< FILTER INTR EN: CAL_ERR Bit Value */  
#define FILTER_INTR_EN_CFG_ERR                      BIT(6)                                      /*!< config error interrupt enable Software set 1 to enable */
#define FILTER_INTR_EN_CFG_ERR_OFS                  6U                                          /*!< FILTER INTR EN: CFG_ERR Bit Offset */
#define FILTER_INTR_EN_CFG_ERR_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< FILTER INTR EN: CFG_ERR Bit Value */  
#define FILTER_INTR_EN_SAT                          BIT(7)                                      /*!< saturation interrupt enable Software set 1 to enable */
#define FILTER_INTR_EN_SAT_OFS                      7U                                          /*!< FILTER INTR EN: SAT Bit Offset */
#define FILTER_INTR_EN_SAT_VAL(regval)                  (BIT(7) & ((uint32_t)(regval) << 7))        /*!< FILTER INTR EN: SAT Bit Value */  
 
 /* ===== FILTER Q_CFG Register definition ===== */
#define FILTER_Q_CFG_EN                           BIT(0)                                      /*!< Q format enable. - 1'b0: disable: - 1'b1: enable: */
#define FILTER_Q_CFG_EN_OFS                       0U                                          /*!< FILTER Q CFG: EN Bit Offset */
#define FILTER_Q_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FILTER Q CFG: EN Bit Value */  
#define FILTER_Q_CFG_EN_DISABLE                        0x0UL                                               /*!< DISABLE */
#define FILTER_Q_CFG_EN_ENABLE                         BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FILTER q_cfg en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid en bit.
  * @retval 1 This is a valid en bit.
  */
#define IS_FILTER_Q_CFG_EN(regval)                     (\
                                               ((regval) == FILTER_Q_CFG_EN_DISABLE             ) || \
                                               ((regval) == FILTER_Q_CFG_EN_ENABLE              )  \
                                                 )

#define FILTER_Q_CFG_CLIPEN                       BIT(1)                                      /*!< Enable clipping - 1'b0: disable: Values at the output of the accumulator which exceed the range, wrap. - 1'b1: enable: Values at the output of the accumulator which exceed the range are saturated to the maximum positive or negative value (+1 or -1) according to the sign. */
#define FILTER_Q_CFG_CLIPEN_OFS                   1U                                          /*!< FILTER Q CFG: CLIPEN Bit Offset */
#define FILTER_Q_CFG_CLIPEN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FILTER Q CFG: CLIPEN Bit Value */  
#define FILTER_Q_CFG_CLIPEN_DISABLE                    0x0UL                                               /*!< DISABLE */
#define FILTER_Q_CFG_CLIPEN_ENABLE                     BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FILTER q_cfg clipen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid clipen bit.
  * @retval 1 This is a valid clipen bit.
  */
#define IS_FILTER_Q_CFG_CLIPEN(regval)                 (\
                                           ((regval) == FILTER_Q_CFG_CLIPEN_DISABLE             ) || \
                                           ((regval) == FILTER_Q_CFG_CLIPEN_ENABLE              )  \
                                                 )

#define FILTER_Q_CFG_RM_MASK                      BITS(4,5)                                   /*!< FILTER Q CFG: RM Bit Mask */  
#define FILTER_Q_CFG_RM_OFS                       4U                                          /*!< FILTER Q CFG: RM Bit Offset */
#define FILTER_Q_CFG_RM(regval)                   (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FILTER Q CFG: RM Bit Value */  
#define FILTER_Q_CFG_RM_UP                             FILTER_Q_CFG_RM(0)                                                 /*!< UP */
#define FILTER_Q_CFG_RM_EVEN                           FILTER_Q_CFG_RM(1)                                                 /*!< EVEN */
#define FILTER_Q_CFG_RM_DOWN                           FILTER_Q_CFG_RM(2)                                                 /*!< DOWN */
#define FILTER_Q_CFG_RM_ODD                            FILTER_Q_CFG_RM(3)                                                 /*!< ODD */

/**
  * @brief Check the FILTER q_cfg rm bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid rm bits.
  * @retval 1 This is a valid rm bits.
  */
#define IS_FILTER_Q_CFG_RM(regval)                     (\
                                               ((regval) == FILTER_Q_CFG_RM_UP                  ) || \
                                               ((regval) == FILTER_Q_CFG_RM_EVEN                ) || \
                                               ((regval) == FILTER_Q_CFG_RM_DOWN                ) || \
                                               ((regval) == FILTER_Q_CFG_RM_ODD                 )  \
                                                 )

 /* ===== FILTER VERSION Register definition ===== */
#define FILTER_VERSION_VER                          BITS(0,23)                

/**
  * @brief  Initialize Filter TX CHX parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Tx Channel
  */
void filter_txc_hx_init(FILTER_TypeDef *Filter, FilterTXCHxTypeDef *Init);

/**
  * @brief  Initialize Filter RX channel parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Rx Channel
  */
void filter_rxch_init(FILTER_TypeDef *Filter, FilterRXTypeDef* Init);

/**
  * @brief  Initialize Filter arithmetic unit  parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Arithmetic unit
  */
void filter_au_init(FILTER_TypeDef *Filter, FilterAUTypeDef* Init);

/**
  * @brief  Initialize Filter binarization  parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the binarization
  */
void filter_bincu_init(FILTER_TypeDef *Filter, FilterBINCUTypeDef* Init);

/**
  * @brief  Set the control mode
  *
  * @param  Filter the struct of filter peripheral
  * @param  mode Specifies the filter control mode
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_OUT: Operand A & B from memory, Output enable and data from ALU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_OUT: Operand A from stream in, B from memory, Output data from ALU
  *     @arg FILTER_MODE_MODE_MA_ALU_OUT: Operand A from memory, B disable, Output data from ALU
  *     @arg FILTER_MODE_MODE_SA_ALU_OUT: Operand A from stream in, B disable, Output data from ALU
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_BINCU: Operand A & B from memory, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_BINCU: Operand A from stream in, B from memory, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_MA_ALU_BINCU: Operand A from memory, B disable, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_SA_ALU_BINCU: Operand A from stream in, B disable, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_BINCU_OUT: Operand A & B from memory, Binarization enable and the data from ALU, 
  *                                           Output data from BINCU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_BINCU_OUT: Operand A from stream in, B from memory, Binarization enable and the data 
  *                                           from ALU, Output data from BINCU
  *     @arg FILTER_MODE_MODE_MA_ALU_BINCU_OUT: Operand A from memory, B disable, Binarization enable and the data from ALU, 
  *                                        Output data from BINCU
  *     @arg FILTER_MODE_MODE_SA_ALU_BINCU_OUT: Operand A from stream in, B disable, Binarization enable and the data from ALU, 
  *                                        Output data from BINCU
  *     @arg FILTER_MODE_MODE_STREAM_ALU_BINCU: Operand A & B disable, Binarization enable and the data from stream in
  *     @arg FILTER_MODE_MODE_STREAM_ALU_BINCU_OUT: Operand A & B disable, Binarization enable and the data from stream in, 
  *                                           Output data from BINCU
  */
void filter_set_control_mode(FILTER_TypeDef *Filter, uint32_t MODE);

/**
  * @brief  Enable the last Continue
  *
  * @param  Filter the struct of filter peripheral
  * @param  CHx the Specifies TX channel
  *     @arg TX_CH0: TX channle 0
  *     @arg TX_CH1: TX channle 1
  * @param  Status: enable or not the last continue
  *                 This parameter can be: ENABLE or DISABLE.
  */
void filter_enable_last_continue(FILTER_TypeDef *Filter,uint8_t CHx, ControlStatus Status);

/**
  * @brief  Read State of the filter peripheral
  *
  * @param  Filter the struct of filter peripheral
  * @param  Filter_FLAG you want to read that state, can be one of the following
  *     @arg FILTER_STATUS_DONE: Transfer done status flag
  *     @arg FILTER_STATUS_ACT_EVENT: the number of bincu receives data greater than the threshold is greater 
  *                                         the counter status flag 
  *     @arg FILTER_STATUS_TX0_ERR: Tx channel0 bus response err status flag
  *     @arg FILTER_STATUS_TX1_ERR: Tx channel1 bus response err status flag
  *     @arg FILTER_STATUS_RX_ERR: Rx channel bus response err status flag
  *     @arg FILTER_STATUS_CAL_ERR: calculate error status flag
  *     @arg FILTER_STATUS_CFG_ERR: configure error status flag
  *     @arg FILTER_STATUS_SAT: saturation status flag
  *
  * @retval SET the status of specified flag is setted
  * @retval RESET the status of specified flag is cleared
  */
FlagStatus filter_get_flag(FILTER_TypeDef *Filter, uint32_t Filter_FLAG);

/**
  * @brief  Clear Filter state
  *
  * @param  Filter the struct of filter peripheral
  * @param  Filter_FLAG you want to clear that state, can be the combination below
  *     @arg FILTER_STATUS_DONE: Transfer done status flag
  *     @arg FILTER_STATUS_ACT_EVENT: the number of bincu receives data greater than the threshold is greater 
  *                                         the counter status flag 
  *     @arg FILTER_STATUS_TX0_ERR: Tx channel0 bus response err status flag
  *     @arg FILTER_STATUS_TX1_ERR: Tx channel1 bus response err status flag
  *     @arg FILTER_STATUS_RX_ERR: Rx channel bus response err status flag
  *     @arg FILTER_STATUS_CAL_ERR: calculate error status flag
  *     @arg FILTER_STATUS_CFG_ERR: configure error status flag
  *     @arg FILTER_STATUS_SAT: saturation status flag
  */
void filter_clear_flag(FILTER_TypeDef *Filter, uint32_t Filter_FLAG);

/**
  * @brief  Read Binarization result count
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return the number of data rececived by bincu that is greater than the 'th' filed in BINCU_TH reg
  */
uint16_t filter_read_i_counter(FILTER_TypeDef *Filter);

/**
  * @brief  Start the Filter
  *
  * @param  Filter the struct of filter peripheral
  * @param  Status enable or not the filter
  *                 This parameter can be: ENABLE or DISABLE.
  */
void filter_start(FILTER_TypeDef *Filter, ControlStatus Status);

/**
  * @brief  Read Tx channel0 last continue address 
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel0 last continue address
  */
uint64_t filter_read_last_tx0_continue_addr(FILTER_TypeDef *Filter);

/**
  * @brief  Read Tx channel1 last continue address
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel1 last continue address
  */
uint64_t filter_read_last_tx1_continue_addr(FILTER_TypeDef *Filter);

/**
  * @brief  Read Tx channel0 left data number in last transfer
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel0 left data number in last transfer
  */
uint32_t filter_read_last_tx0_left_data(FILTER_TypeDef *Filter);

/**
  * @brief  Read Tx channel1 left data number in last transfer
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel1 left data number in last transfer
  */
uint32_t filter_read_last_tx1_left_data(FILTER_TypeDef *Filter);

/**
  * @brief  Enables or disables the specified Filter interrupts.
  *
  * @param  Filter the struct of filter peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  * @param  Filter_IT specifies the Filter interrupt source to be enabled or disabled.
  *           This parameter can be: 
  *     @arg FILTER_INTR_EN_DONE: Transfer done interrupt enable
  *     @arg FILTER_INTR_EN_ACT_EVENT: ACT event interrupt enable 
  *     @arg FILTER_INTR_EN_TX0_ERR: Tx channel0 bus response err interrupt enable
  *     @arg FILTER_INTR_EN_TX1_ERR: Tx channel1 bus response err interrupt enable
  *     @arg FILTER_INTR_EN_RX_ERR: Rx channel bus response err interrupt enable
  *     @arg FILTER_INTR_EN_CAL_ERR: calculate error interrupt enable
  *     @arg FILTER_INTR_EN_CFG_ERR: configure error interrupt enable 
  *     @arg FILTER_INTR_EN_SAT: saturation interrupt enable 
  */
void filter_it_config(FILTER_TypeDef *Filter, ControlStatus NewState, uint32_t Filter_IT);

/**
  * @brief  Get Filter RTL version
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return the version of the filter
  */
uint32_t filter_get_version(FILTER_TypeDef *Filter);

/**
  * @brief  Q format configuration.
  *
  * @param  Filter the struct of filter peripheral
  * @param  cfg FilterQFormatTypeDef structure pointer containing configure informations about Q format
  */
void filter_q_format_config(FILTER_TypeDef *Filter, FilterQFormatTypeDef* cfg);


#ifdef __cplusplus
}
#endif

#endif
/* _t0_FILTER_H */
