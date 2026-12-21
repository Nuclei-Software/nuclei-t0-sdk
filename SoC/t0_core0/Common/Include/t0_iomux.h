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
#ifndef _T0_IOMUX_H
#define _T0_IOMUX_H

/*!
 * @file     t0_iomux.h
 * @brief    This file contains all the functions prototypes for the IOMUX firmware
 */
#ifdef __cplusplus
 extern "C" {
#endif

#include "t0_iomux_reg.h"

#define PAD_NUM      169
#define LS_IOF_NUM      404

#define PAD_NUM                    169

/************************PAD Info Start***********************************/

#define PAD0                          0
#define PAD0_LS_GROUP                 0
#define PAD0_HS0_PAD_QSPI_XIP0_CS_0       PAD_QSPI_XIP0_CS_0
#define PAD0_HS1_PAD_GMC0_DQ_27       PAD_GMC0_DQ_27
#define PAD0_HS2_NONE       NONE

#define PAD1                          1
#define PAD1_LS_GROUP                 0
#define PAD1_HS0_PAD_QSPI_XIP0_DQ_1       PAD_QSPI_XIP0_DQ_1
#define PAD1_HS1_PAD_GMC0_DQ_26       PAD_GMC0_DQ_26
#define PAD1_HS2_NONE       NONE

#define PAD2                          2
#define PAD2_LS_GROUP                 0
#define PAD2_HS0_PAD_QSPI_XIP0_DQ_2       PAD_QSPI_XIP0_DQ_2
#define PAD2_HS1_PAD_GMC0_DQ_25       PAD_GMC0_DQ_25
#define PAD2_HS2_NONE       NONE

#define PAD3                          3
#define PAD3_LS_GROUP                 0
#define PAD3_HS0_PAD_QSPI_XIP0_DQ_3       PAD_QSPI_XIP0_DQ_3
#define PAD3_HS1_PAD_GMC0_DQ_24       PAD_GMC0_DQ_24
#define PAD3_HS2_NONE       NONE

#define PAD4                          4
#define PAD4_LS_GROUP                 0
#define PAD4_HS0_PAD_QSPI_XIP0_SCK       PAD_QSPI_XIP0_SCK
#define PAD4_HS1_PAD_GMC0_DQ_23       PAD_GMC0_DQ_23
#define PAD4_HS2_NONE       NONE

#define PAD5                          5
#define PAD5_LS_GROUP                 0
#define PAD5_HS0_PAD_QSPI_XIP0_DQ_0       PAD_QSPI_XIP0_DQ_0
#define PAD5_HS1_PAD_GMC0_DQ_22       PAD_GMC0_DQ_22
#define PAD5_HS2_NONE       NONE

#define PAD6                          6
#define PAD6_LS_GROUP                 0
#define PAD6_HS0_PAD_SDIO0_SDDATA1       PAD_SDIO0_SDDATA1
#define PAD6_HS1_PAD_GMC0_DQ_21       PAD_GMC0_DQ_21
#define PAD6_HS2_PAD_XEC_GEN20_GMII_TXD3       PAD_XEC_GEN20_GMII_TXD3

#define PAD7                          7
#define PAD7_LS_GROUP                 0
#define PAD7_HS0_PAD_SDIO0_SDDATA0       PAD_SDIO0_SDDATA0
#define PAD7_HS1_PAD_GMC0_DQ_20       PAD_GMC0_DQ_20
#define PAD7_HS2_NONE       NONE

#define PAD8                          8
#define PAD8_LS_GROUP                 0
#define PAD8_HS0_PAD_SDIO0_SDCMD       PAD_SDIO0_SDCMD
#define PAD8_HS1_PAD_GMC0_DQ_19       PAD_GMC0_DQ_19
#define PAD8_HS2_NONE       NONE

#define PAD9                          9
#define PAD9_LS_GROUP                 0
#define PAD9_HS0_PAD_SDIO0_SDCLK       PAD_SDIO0_SDCLK
#define PAD9_HS1_PAD_GMC0_DQ_18       PAD_GMC0_DQ_18
#define PAD9_HS2_NONE       NONE

#define PAD10                          10
#define PAD10_LS_GROUP                 0
#define PAD10_HS0_PAD_SDIO0_SDDATA3       PAD_SDIO0_SDDATA3
#define PAD10_HS1_PAD_GMC0_DQ_17       PAD_GMC0_DQ_17
#define PAD10_HS2_PAD_XEC_GEN20_GMII_TXD2       PAD_XEC_GEN20_GMII_TXD2

#define PAD11                          11
#define PAD11_LS_GROUP                 0
#define PAD11_HS0_PAD_SDIO0_SDDATA2       PAD_SDIO0_SDDATA2
#define PAD11_HS1_PAD_GMC0_DQ_16       PAD_GMC0_DQ_16
#define PAD11_HS2_PAD_XEC_GEN20_GMII_RXD3       PAD_XEC_GEN20_GMII_RXD3

#define PAD12                          12
#define PAD12_LS_GROUP                 0
#define PAD12_HS0_PAD_SDIO0_SDDATA4       PAD_SDIO0_SDDATA4
#define PAD12_HS1_PAD_GMC0_SDR_CKE_1       PAD_GMC0_SDR_CKE_1
#define PAD12_HS2_PAD_XEC_GEN20_GMII_RXD2       PAD_XEC_GEN20_GMII_RXD2

#define PAD13                          13
#define PAD13_LS_GROUP                 0
#define PAD13_HS0_PAD_SDIO0_SDDATA5       PAD_SDIO0_SDDATA5
#define PAD13_HS1_PAD_GMC0_SDR_CS_N_1       PAD_GMC0_SDR_CS_N_1
#define PAD13_HS2_PAD_XEC_GEN20_GMII_COL       PAD_XEC_GEN20_GMII_COL

#define PAD14                          14
#define PAD14_LS_GROUP                 0
#define PAD14_HS0_PAD_SDIO0_SDDATA6       PAD_SDIO0_SDDATA6
#define PAD14_HS1_PAD_GMC0_NPC_NBL_2       PAD_GMC0_NPC_NBL_2
#define PAD14_HS2_PAD_XEC_GEN20_GMII_CRS       PAD_XEC_GEN20_GMII_CRS

#define PAD15                          15
#define PAD15_LS_GROUP                 0
#define PAD15_HS0_PAD_SDIO0_SDDATA7       PAD_SDIO0_SDDATA7
#define PAD15_HS1_PAD_GMC0_NPC_NBL_3       PAD_GMC0_NPC_NBL_3
#define PAD15_HS2_PAD_XEC_GEN20_GMII_TXER       PAD_XEC_GEN20_GMII_TXER

#define PAD16                          16
#define PAD16_LS_GROUP                 0
#define PAD16_HS0_PAD_XEC_GEN20_MDIO       PAD_XEC_GEN20_MDIO
#define PAD16_HS1_PAD_GMC0_ADDR_23       PAD_GMC0_ADDR_23
#define PAD16_HS2_PAD_QSPI_XIP0_CS_0       PAD_QSPI_XIP0_CS_0

#define PAD17                          17
#define PAD17_LS_GROUP                 0
#define PAD17_HS0_PAD_XEC_GEN20_MDC       PAD_XEC_GEN20_MDC
#define PAD17_HS1_PAD_GMC0_ADDR_22       PAD_GMC0_ADDR_22
#define PAD17_HS2_PAD_QSPI_XIP0_DQ_1       PAD_QSPI_XIP0_DQ_1

#define PAD18                          18
#define PAD18_LS_GROUP                 0
#define PAD18_HS0_PAD_XEC_GEN20_GMII_TXEN       PAD_XEC_GEN20_GMII_TXEN
#define PAD18_HS1_PAD_GMC0_ADDR_21       PAD_GMC0_ADDR_21
#define PAD18_HS2_PAD_QSPI_XIP0_DQ_2       PAD_QSPI_XIP0_DQ_2

#define PAD19                          19
#define PAD19_LS_GROUP                 0
#define PAD19_HS0_NONE       NONE
#define PAD19_HS1_PAD_GMC0_ADDR_15       PAD_GMC0_ADDR_15
#define PAD19_HS2_NONE       NONE

#define PAD20                          20
#define PAD20_LS_GROUP                 0
#define PAD20_HS0_NONE       NONE
#define PAD20_HS1_PAD_GMC0_ADDR_14       PAD_GMC0_ADDR_14
#define PAD20_HS2_NONE       NONE

#define PAD21                          21
#define PAD21_LS_GROUP                 0
#define PAD21_HS0_PAD_XEC_GEN20_GMII_TXD3       PAD_XEC_GEN20_GMII_TXD3
#define PAD21_HS1_PAD_GMC0_ADDR_13       PAD_GMC0_ADDR_13
#define PAD21_HS2_NONE       NONE

#define PAD22                          22
#define PAD22_LS_GROUP                 1
#define PAD22_HS0_PAD_XEC_GEN20_GMII_TXD2       PAD_XEC_GEN20_GMII_TXD2
#define PAD22_HS1_PAD_GMC0_ADDR_12       PAD_GMC0_ADDR_12
#define PAD22_HS2_PAD_QSPI_XIP0_DQ_3       PAD_QSPI_XIP0_DQ_3

#define PAD23                          23
#define PAD23_LS_GROUP                 1
#define PAD23_HS0_PAD_XEC_GEN20_GMII_TXD1       PAD_XEC_GEN20_GMII_TXD1
#define PAD23_HS1_PAD_GMC0_ADDR_19       PAD_GMC0_ADDR_19
#define PAD23_HS2_PAD_QSPI_XIP0_SCK       PAD_QSPI_XIP0_SCK

#define PAD24                          24
#define PAD24_LS_GROUP                 1
#define PAD24_HS0_PAD_XEC_GEN20_GMII_TXD0       PAD_XEC_GEN20_GMII_TXD0
#define PAD24_HS1_PAD_GMC0_ADDR_20       PAD_GMC0_ADDR_20
#define PAD24_HS2_PAD_QSPI_XIP0_DQ_0       PAD_QSPI_XIP0_DQ_0

#define PAD25                          25
#define PAD25_LS_GROUP                 1
#define PAD25_HS0_PAD_XEC_GEN20_XMII_TXC       PAD_XEC_GEN20_XMII_TXC
#define PAD25_HS1_PAD_QSPI_XIP1_DQ_7       PAD_QSPI_XIP1_DQ_7
#define PAD25_HS2_NONE       NONE

#define PAD26                          26
#define PAD26_LS_GROUP                 1
#define PAD26_HS0_PAD_XEC_GEN20_GMII_RXC       PAD_XEC_GEN20_GMII_RXC
#define PAD26_HS1_PAD_QSPI_XIP1_DQ_6       PAD_QSPI_XIP1_DQ_6
#define PAD26_HS2_NONE       NONE

#define PAD27                          27
#define PAD27_LS_GROUP                 1
#define PAD27_HS0_PAD_XEC_GEN20_GMII_RXD3       PAD_XEC_GEN20_GMII_RXD3
#define PAD27_HS1_PAD_GMC0_ADDR_11       PAD_GMC0_ADDR_11
#define PAD27_HS2_NONE       NONE

#define PAD28                          28
#define PAD28_LS_GROUP                 1
#define PAD28_HS0_PAD_XEC_GEN20_GMII_RXD2       PAD_XEC_GEN20_GMII_RXD2
#define PAD28_HS1_PAD_GMC0_ADDR_10       PAD_GMC0_ADDR_10
#define PAD28_HS2_NONE       NONE

#define PAD29                          29
#define PAD29_LS_GROUP                 1
#define PAD29_HS0_PAD_XEC_GEN20_GMII_RXD1       PAD_XEC_GEN20_GMII_RXD1
#define PAD29_HS1_PAD_QSPI_XIP1_DQ_5       PAD_QSPI_XIP1_DQ_5
#define PAD29_HS2_NONE       NONE

#define PAD30                          30
#define PAD30_LS_GROUP                 1
#define PAD30_HS0_PAD_XEC_GEN20_GMII_RXD0       PAD_XEC_GEN20_GMII_RXD0
#define PAD30_HS1_PAD_QSPI_XIP1_DQ_4       PAD_QSPI_XIP1_DQ_4
#define PAD30_HS2_NONE       NONE

#define PAD31                          31
#define PAD31_LS_GROUP                 1
#define PAD31_HS0_PAD_XEC_GEN20_GMII_RXDV       PAD_XEC_GEN20_GMII_RXDV
#define PAD31_HS1_PAD_QSPI_XIP1_DQ_2       PAD_QSPI_XIP1_DQ_2
#define PAD31_HS2_NONE       NONE

#define PAD32                          32
#define PAD32_LS_GROUP                 1
#define PAD32_HS0_PAD_XEC_GEN20_GMII_RXER       PAD_XEC_GEN20_GMII_RXER
#define PAD32_HS1_PAD_QSPI_XIP1_DQ_3       PAD_QSPI_XIP1_DQ_3
#define PAD32_HS2_NONE       NONE

#define PAD33                          33
#define PAD33_LS_GROUP                 1
#define PAD33_HS0_PAD_XEC_GEN20_GMII_COL       PAD_XEC_GEN20_GMII_COL
#define PAD33_HS1_PAD_GMC0_ADDR_17       PAD_GMC0_ADDR_17
#define PAD33_HS2_NONE       NONE

#define PAD34                          34
#define PAD34_LS_GROUP                 1
#define PAD34_HS0_PAD_XEC_GEN20_GMII_CRS       PAD_XEC_GEN20_GMII_CRS
#define PAD34_HS1_PAD_GMC0_ADDR_16       PAD_GMC0_ADDR_16
#define PAD34_HS2_NONE       NONE

#define PAD35                          35
#define PAD35_LS_GROUP                 1
#define PAD35_HS0_PAD_XEC_GEN20_GMII_TXER       PAD_XEC_GEN20_GMII_TXER
#define PAD35_HS1_PAD_GMC0_ADDR_9       PAD_GMC0_ADDR_9
#define PAD35_HS2_NONE       NONE

#define PAD36                          36
#define PAD36_LS_GROUP                 1
#define PAD36_HS0_PAD_XEC_GEN20_PPS_OUT       PAD_XEC_GEN20_PPS_OUT
#define PAD36_HS1_PAD_GMC0_ADDR_8       PAD_GMC0_ADDR_8
#define PAD36_HS2_NONE       NONE

#define PAD37                          37
#define PAD37_LS_GROUP                 1
#define PAD37_HS0_NONE       NONE
#define PAD37_HS1_PAD_GMC0_ADDR_7       PAD_GMC0_ADDR_7
#define PAD37_HS2_NONE       NONE

#define PAD38                          38
#define PAD38_LS_GROUP                 1
#define PAD38_HS0_PAD_QSPI_XIP1_DQS       PAD_QSPI_XIP1_DQS
#define PAD38_HS1_PAD_GMC0_ADDR_6       PAD_GMC0_ADDR_6
#define PAD38_HS2_NONE       NONE

#define PAD39                          39
#define PAD39_LS_GROUP                 1
#define PAD39_HS0_PAD_QSPI_XIP1_DQ_4       PAD_QSPI_XIP1_DQ_4
#define PAD39_HS1_PAD_GMC0_ADDR_5       PAD_GMC0_ADDR_5
#define PAD39_HS2_NONE       NONE

#define PAD40                          40
#define PAD40_LS_GROUP                 1
#define PAD40_HS0_PAD_QSPI_XIP1_DQ_5       PAD_QSPI_XIP1_DQ_5
#define PAD40_HS1_PAD_GMC0_ADDR_4       PAD_GMC0_ADDR_4
#define PAD40_HS2_NONE       NONE

#define PAD41                          41
#define PAD41_LS_GROUP                 1
#define PAD41_HS0_PAD_QSPI_XIP1_DQ_6       PAD_QSPI_XIP1_DQ_6
#define PAD41_HS1_PAD_GMC0_ADDR_3       PAD_GMC0_ADDR_3
#define PAD41_HS2_NONE       NONE

#define PAD42                          42
#define PAD42_LS_GROUP                 1
#define PAD42_HS0_PAD_QSPI_XIP1_DQ_7       PAD_QSPI_XIP1_DQ_7
#define PAD42_HS1_PAD_GMC0_ADDR_2       PAD_GMC0_ADDR_2
#define PAD42_HS2_NONE       NONE

#define PAD43                          43
#define PAD43_LS_GROUP                 2
#define PAD43_HS0_PAD_QSPI_XIP1_DQ_2       PAD_QSPI_XIP1_DQ_2
#define PAD43_HS1_PAD_GMC0_ADDR_1       PAD_GMC0_ADDR_1
#define PAD43_HS2_NONE       NONE

#define PAD44                          44
#define PAD44_LS_GROUP                 2
#define PAD44_HS0_PAD_QSPI_XIP1_DQ_3       PAD_QSPI_XIP1_DQ_3
#define PAD44_HS1_PAD_GMC0_ADDR_0       PAD_GMC0_ADDR_0
#define PAD44_HS2_NONE       NONE

#define PAD45                          45
#define PAD45_LS_GROUP                 2
#define PAD45_HS0_PAD_QSPI_XIP1_CS_0       PAD_QSPI_XIP1_CS_0
#define PAD45_HS1_PAD_SDIO0_SDDATA4       PAD_SDIO0_SDDATA4
#define PAD45_HS2_NONE       NONE

#define PAD46                          46
#define PAD46_LS_GROUP                 2
#define PAD46_HS0_PAD_QSPI_XIP1_DQ_1       PAD_QSPI_XIP1_DQ_1
#define PAD46_HS1_PAD_SDIO0_SDDATA5       PAD_SDIO0_SDDATA5
#define PAD46_HS2_NONE       NONE

#define PAD47                          47
#define PAD47_LS_GROUP                 2
#define PAD47_HS0_PAD_QSPI_XIP1_SCK       PAD_QSPI_XIP1_SCK
#define PAD47_HS1_PAD_SDIO0_SDDATA6       PAD_SDIO0_SDDATA6
#define PAD47_HS2_NONE       NONE

#define PAD48                          48
#define PAD48_LS_GROUP                 2
#define PAD48_HS0_PAD_QSPI_XIP1_DQ_0       PAD_QSPI_XIP1_DQ_0
#define PAD48_HS1_PAD_SDIO0_SDDATA7       PAD_SDIO0_SDDATA7
#define PAD48_HS2_NONE       NONE

#define PAD49                          49
#define PAD49_LS_GROUP                 2
#define PAD49_HS0_NONE       NONE
#define PAD49_HS1_NONE       NONE
#define PAD49_HS2_PAD_PID0_PAD_EPPO_RD_READY       PAD_PID0_PAD_EPPO_RD_READY

#define PAD50                          50
#define PAD50_LS_GROUP                 2
#define PAD50_HS0_NONE       NONE
#define PAD50_HS1_NONE       NONE
#define PAD50_HS2_PAD_PID0_LED_WORKING       PAD_PID0_LED_WORKING

#define PAD51                          51
#define PAD51_LS_GROUP                 2
#define PAD51_HS0_NONE       NONE
#define PAD51_HS1_NONE       NONE
#define PAD51_HS2_PAD_PID0_EPPI_PAD_SCK_M       PAD_PID0_EPPI_PAD_SCK_M

#define PAD52                          52
#define PAD52_LS_GROUP                 2
#define PAD52_HS0_NONE       NONE
#define PAD52_HS1_NONE       NONE
#define PAD52_HS2_PAD_PID0_EPPI_VLD       PAD_PID0_EPPI_VLD

#define PAD53                          53
#define PAD53_LS_GROUP                 2
#define PAD53_HS0_NONE       NONE
#define PAD53_HS1_NONE       NONE
#define PAD53_HS2_PAD_PID0_EPPI_PAD_CS_N_0       PAD_PID0_EPPI_PAD_CS_N_0

#define PAD54                          54
#define PAD54_LS_GROUP                 2
#define PAD54_HS0_NONE       NONE
#define PAD54_HS1_NONE       NONE
#define PAD54_HS2_PAD_PID0_EPPI_PAD_CS_N_1       PAD_PID0_EPPI_PAD_CS_N_1

#define PAD55                          55
#define PAD55_LS_GROUP                 2
#define PAD55_HS0_NONE       NONE
#define PAD55_HS1_NONE       NONE
#define PAD55_HS2_PAD_PID0_EPPI_PAD_CS_N_2       PAD_PID0_EPPI_PAD_CS_N_2

#define PAD56                          56
#define PAD56_LS_GROUP                 2
#define PAD56_HS0_NONE       NONE
#define PAD56_HS1_NONE       NONE
#define PAD56_HS2_PAD_PID0_SDA0       PAD_PID0_SDA0

#define PAD57                          57
#define PAD57_LS_GROUP                 2
#define PAD57_HS0_NONE       NONE
#define PAD57_HS1_NONE       NONE
#define PAD57_HS2_PAD_PID0_SDA1       PAD_PID0_SDA1

#define PAD58                          58
#define PAD58_LS_GROUP                 2
#define PAD58_HS0_NONE       NONE
#define PAD58_HS1_NONE       NONE
#define PAD58_HS2_PAD_PID0_SDA2       PAD_PID0_SDA2

#define PAD59                          59
#define PAD59_LS_GROUP                 2
#define PAD59_HS0_NONE       NONE
#define PAD59_HS1_NONE       NONE
#define PAD59_HS2_PAD_PID0_SDA3       PAD_PID0_SDA3

#define PAD60                          60
#define PAD60_LS_GROUP                 2
#define PAD60_HS0_NONE       NONE
#define PAD60_HS1_NONE       NONE
#define PAD60_HS2_PAD_PID0_SDA4       PAD_PID0_SDA4

#define PAD61                          61
#define PAD61_LS_GROUP                 2
#define PAD61_HS0_NONE       NONE
#define PAD61_HS1_NONE       NONE
#define PAD61_HS2_PAD_PID0_SDA5       PAD_PID0_SDA5

#define PAD62                          62
#define PAD62_LS_GROUP                 2
#define PAD62_HS0_NONE       NONE
#define PAD62_HS1_NONE       NONE
#define PAD62_HS2_PAD_PID0_SDA6       PAD_PID0_SDA6

#define PAD63                          63
#define PAD63_LS_GROUP                 2
#define PAD63_HS0_NONE       NONE
#define PAD63_HS1_NONE       NONE
#define PAD63_HS2_PAD_PID0_SDA7       PAD_PID0_SDA7

#define PAD64                          64
#define PAD64_LS_GROUP                 3
#define PAD64_HS0_PAD_DISP0_VS       PAD_DISP0_VS
#define PAD64_HS1_NONE       NONE
#define PAD64_HS2_NONE       NONE

#define PAD65                          65
#define PAD65_LS_GROUP                 3
#define PAD65_HS0_PAD_DISP0_HS       PAD_DISP0_HS
#define PAD65_HS1_PAD_GMC0_ADDR_25       PAD_GMC0_ADDR_25
#define PAD65_HS2_NONE       NONE

#define PAD66                          66
#define PAD66_LS_GROUP                 3
#define PAD66_HS0_PAD_DISP0_PIXCLK       PAD_DISP0_PIXCLK
#define PAD66_HS1_PAD_GMC0_ADDR_24       PAD_GMC0_ADDR_24
#define PAD66_HS2_NONE       NONE

#define PAD67                          67
#define PAD67_LS_GROUP                 3
#define PAD67_HS0_PAD_DISP0_DE       PAD_DISP0_DE
#define PAD67_HS1_PAD_GMC0_ADDR_23       PAD_GMC0_ADDR_23
#define PAD67_HS2_NONE       NONE

#define PAD68                          68
#define PAD68_LS_GROUP                 3
#define PAD68_HS0_PAD_DISP0_RED7       PAD_DISP0_RED7
#define PAD68_HS1_PAD_GMC0_ADDR_22       PAD_GMC0_ADDR_22
#define PAD68_HS2_NONE       NONE

#define PAD69                          69
#define PAD69_LS_GROUP                 3
#define PAD69_HS0_PAD_DISP0_RED6       PAD_DISP0_RED6
#define PAD69_HS1_PAD_GMC0_ADDR_21       PAD_GMC0_ADDR_21
#define PAD69_HS2_NONE       NONE

#define PAD70                          70
#define PAD70_LS_GROUP                 3
#define PAD70_HS0_PAD_DISP0_RED5       PAD_DISP0_RED5
#define PAD70_HS1_PAD_GMC0_ADDR_20       PAD_GMC0_ADDR_20
#define PAD70_HS2_NONE       NONE

#define PAD71                          71
#define PAD71_LS_GROUP                 3
#define PAD71_HS0_PAD_DISP0_RED4       PAD_DISP0_RED4
#define PAD71_HS1_PAD_GMC0_ADDR_19       PAD_GMC0_ADDR_19
#define PAD71_HS2_NONE       NONE

#define PAD72                          72
#define PAD72_LS_GROUP                 3
#define PAD72_HS0_PAD_DISP0_RED3       PAD_DISP0_RED3
#define PAD72_HS1_PAD_GMC0_ADDR_18       PAD_GMC0_ADDR_18
#define PAD72_HS2_NONE       NONE

#define PAD73                          73
#define PAD73_LS_GROUP                 3
#define PAD73_HS0_PAD_DISP0_RED2       PAD_DISP0_RED2
#define PAD73_HS1_PAD_GMC0_ADDR_17       PAD_GMC0_ADDR_17
#define PAD73_HS2_NONE       NONE

#define PAD74                          74
#define PAD74_LS_GROUP                 3
#define PAD74_HS0_PAD_DISP0_RED1       PAD_DISP0_RED1
#define PAD74_HS1_PAD_GMC0_ADDR_16       PAD_GMC0_ADDR_16
#define PAD74_HS2_NONE       NONE

#define PAD75                          75
#define PAD75_LS_GROUP                 3
#define PAD75_HS0_PAD_DISP0_RED0       PAD_DISP0_RED0
#define PAD75_HS1_NONE       NONE
#define PAD75_HS2_NONE       NONE

#define PAD76                          76
#define PAD76_LS_GROUP                 3
#define PAD76_HS0_PAD_DISP0_GREEN7       PAD_DISP0_GREEN7
#define PAD76_HS1_NONE       NONE
#define PAD76_HS2_NONE       NONE

#define PAD77                          77
#define PAD77_LS_GROUP                 3
#define PAD77_HS0_PAD_DISP0_GREEN6       PAD_DISP0_GREEN6
#define PAD77_HS1_NONE       NONE
#define PAD77_HS2_NONE       NONE

#define PAD78                          78
#define PAD78_LS_GROUP                 3
#define PAD78_HS0_PAD_DISP0_GREEN5       PAD_DISP0_GREEN5
#define PAD78_HS1_NONE       NONE
#define PAD78_HS2_NONE       NONE

#define PAD79                          79
#define PAD79_LS_GROUP                 3
#define PAD79_HS0_PAD_DISP0_GREEN4       PAD_DISP0_GREEN4
#define PAD79_HS1_NONE       NONE
#define PAD79_HS2_NONE       NONE

#define PAD80                          80
#define PAD80_LS_GROUP                 3
#define PAD80_HS0_PAD_DISP0_GREEN3       PAD_DISP0_GREEN3
#define PAD80_HS1_NONE       NONE
#define PAD80_HS2_NONE       NONE

#define PAD81                          81
#define PAD81_LS_GROUP                 3
#define PAD81_HS0_PAD_DISP0_GREEN2       PAD_DISP0_GREEN2
#define PAD81_HS1_NONE       NONE
#define PAD81_HS2_NONE       NONE

#define PAD82                          82
#define PAD82_LS_GROUP                 3
#define PAD82_HS0_PAD_DISP0_GREEN1       PAD_DISP0_GREEN1
#define PAD82_HS1_PAD_GMC0_DQ_15       PAD_GMC0_DQ_15
#define PAD82_HS2_NONE       NONE

#define PAD83                          83
#define PAD83_LS_GROUP                 3
#define PAD83_HS0_PAD_DISP0_GREEN0       PAD_DISP0_GREEN0
#define PAD83_HS1_PAD_GMC0_DQ_14       PAD_GMC0_DQ_14
#define PAD83_HS2_NONE       NONE

#define PAD84                          84
#define PAD84_LS_GROUP                 3
#define PAD84_HS0_PAD_DISP0_BLUE7       PAD_DISP0_BLUE7
#define PAD84_HS1_NONE       NONE
#define PAD84_HS2_NONE       NONE

#define PAD85                          85
#define PAD85_LS_GROUP                 4
#define PAD85_HS0_PAD_DISP0_BLUE6       PAD_DISP0_BLUE6
#define PAD85_HS1_NONE       NONE
#define PAD85_HS2_NONE       NONE

#define PAD86                          86
#define PAD86_LS_GROUP                 4
#define PAD86_HS0_PAD_DISP0_BLUE5       PAD_DISP0_BLUE5
#define PAD86_HS1_NONE       NONE
#define PAD86_HS2_NONE       NONE

#define PAD87                          87
#define PAD87_LS_GROUP                 4
#define PAD87_HS0_PAD_DISP0_BLUE4       PAD_DISP0_BLUE4
#define PAD87_HS1_NONE       NONE
#define PAD87_HS2_NONE       NONE

#define PAD88                          88
#define PAD88_LS_GROUP                 4
#define PAD88_HS0_PAD_DISP0_BLUE3       PAD_DISP0_BLUE3
#define PAD88_HS1_NONE       NONE
#define PAD88_HS2_NONE       NONE

#define PAD89                          89
#define PAD89_LS_GROUP                 4
#define PAD89_HS0_PAD_DISP0_BLUE2       PAD_DISP0_BLUE2
#define PAD89_HS1_PAD_USB_TOP0_DRVBUS       PAD_USB_TOP0_DRVBUS
#define PAD89_HS2_NONE       NONE

#define PAD90                          90
#define PAD90_LS_GROUP                 4
#define PAD90_HS0_PAD_DISP0_BLUE1       PAD_DISP0_BLUE1
#define PAD90_HS1_PAD_USB_TOP0_CLK480M_DIV16       PAD_USB_TOP0_CLK480M_DIV16
#define PAD90_HS2_NONE       NONE

#define PAD91                          91
#define PAD91_LS_GROUP                 4
#define PAD91_HS0_PAD_DISP0_BLUE0       PAD_DISP0_BLUE0
#define PAD91_HS1_PAD_USB_TOP0_XUC_SOF       PAD_USB_TOP0_XUC_SOF
#define PAD91_HS2_NONE       NONE

#define PAD92                          92
#define PAD92_LS_GROUP                 4
#define PAD92_HS0_NONE       NONE
#define PAD92_HS1_PAD_GMC0_DQ_13       PAD_GMC0_DQ_13
#define PAD92_HS2_NONE       NONE

#define PAD93                          93
#define PAD93_LS_GROUP                 4
#define PAD93_HS0_NONE       NONE
#define PAD93_HS1_PAD_GMC0_DQ_12       PAD_GMC0_DQ_12
#define PAD93_HS2_NONE       NONE

#define PAD94                          94
#define PAD94_LS_GROUP                 4
#define PAD94_HS0_NONE       NONE
#define PAD94_HS1_PAD_DISP0_VS       PAD_DISP0_VS
#define PAD94_HS2_NONE       NONE

#define PAD95                          95
#define PAD95_LS_GROUP                 4
#define PAD95_HS0_PAD_XUC_PLL_DIV_32_CLK_T       PAD_XUC_PLL_DIV_32_CLK_T
#define PAD95_HS1_PAD_DISP0_HS       PAD_DISP0_HS
#define PAD95_HS2_NONE       NONE

#define PAD96                          96
#define PAD96_LS_GROUP                 4
#define PAD96_HS0_PAD_ICB_DIV_32_CLK_T       PAD_ICB_DIV_32_CLK_T
#define PAD96_HS1_PAD_DISP0_PIXCLK       PAD_DISP0_PIXCLK
#define PAD96_HS2_NONE       NONE

#define PAD97                          97
#define PAD97_LS_GROUP                 4
#define PAD97_HS0_PAD_ddr_top0_PLL_CLK_DIV32       PAD_ddr_top0_PLL_CLK_DIV32
#define PAD97_HS1_PAD_DISP0_DE       PAD_DISP0_DE
#define PAD97_HS2_NONE       NONE

#define PAD98                          98
#define PAD98_LS_GROUP                 4
#define PAD98_HS0_PAD_HSI_DIV_2_CLK_T       PAD_HSI_DIV_2_CLK_T
#define PAD98_HS1_PAD_DISP0_RED7       PAD_DISP0_RED7
#define PAD98_HS2_NONE       NONE

#define PAD99                          99
#define PAD99_LS_GROUP                 4
#define PAD99_HS0_PAD_LSI_DIV_2_CLK_T       PAD_LSI_DIV_2_CLK_T
#define PAD99_HS1_PAD_DISP0_RED6       PAD_DISP0_RED6
#define PAD99_HS2_NONE       NONE

#define PAD100                          100
#define PAD100_LS_GROUP                 4
#define PAD100_HS0_PAD_SYS_PLL_DIV_32_CLK_T       PAD_SYS_PLL_DIV_32_CLK_T
#define PAD100_HS1_PAD_DISP0_RED5       PAD_DISP0_RED5
#define PAD100_HS2_NONE       NONE

#define PAD101                          101
#define PAD101_LS_GROUP                 4
#define PAD101_HS0_PAD_CORE1_PLL_DIV_32_CLK_T       PAD_CORE1_PLL_DIV_32_CLK_T
#define PAD101_HS1_PAD_DISP0_RED4       PAD_DISP0_RED4
#define PAD101_HS2_NONE       NONE

#define PAD102                          102
#define PAD102_LS_GROUP                 4
#define PAD102_HS0_PAD_CLK_IN1       PAD_CLK_IN1
#define PAD102_HS1_PAD_DISP0_RED3       PAD_DISP0_RED3
#define PAD102_HS2_NONE       NONE

#define PAD103                          103
#define PAD103_LS_GROUP                 4
#define PAD103_HS0_PAD_CLK_IN2       PAD_CLK_IN2
#define PAD103_HS1_PAD_DISP0_RED2       PAD_DISP0_RED2
#define PAD103_HS2_PAD_USB_TOP0_DRVBUS       PAD_USB_TOP0_DRVBUS

#define PAD104                          104
#define PAD104_LS_GROUP                 4
#define PAD104_HS0_PAD_CLK_IN3       PAD_CLK_IN3
#define PAD104_HS1_PAD_DISP0_RED1       PAD_DISP0_RED1
#define PAD104_HS2_PAD_USB_TOP0_CLK480M_DIV16       PAD_USB_TOP0_CLK480M_DIV16

#define PAD105                          105
#define PAD105_LS_GROUP                 4
#define PAD105_HS0_PAD_CLK_IN4       PAD_CLK_IN4
#define PAD105_HS1_PAD_DISP0_RED0       PAD_DISP0_RED0
#define PAD105_HS2_PAD_USB_TOP0_XUC_SOF       PAD_USB_TOP0_XUC_SOF

#define PAD106                          106
#define PAD106_LS_GROUP                 5
#define PAD106_HS0_PAD_DCMI0_VS       PAD_DCMI0_VS
#define PAD106_HS1_PAD_XUC0_XCLK       PAD_XUC0_XCLK
#define PAD106_HS2_NONE       NONE

#define PAD107                          107
#define PAD107_LS_GROUP                 5
#define PAD107_HS0_PAD_DCMI0_HS       PAD_DCMI0_HS
#define PAD107_HS1_PAD_XUC0_ULPI_STP       PAD_XUC0_ULPI_STP
#define PAD107_HS2_NONE       NONE

#define PAD108                          108
#define PAD108_LS_GROUP                 5
#define PAD108_HS0_PAD_DCMI0_PIX15       PAD_DCMI0_PIX15
#define PAD108_HS1_PAD_XUC0_ULPI_DIR       PAD_XUC0_ULPI_DIR
#define PAD108_HS2_NONE       NONE

#define PAD109                          109
#define PAD109_LS_GROUP                 5
#define PAD109_HS0_PAD_DCMI0_CAMCLK       PAD_DCMI0_CAMCLK
#define PAD109_HS1_PAD_XUC0_DRVBUS       PAD_XUC0_DRVBUS
#define PAD109_HS2_NONE       NONE

#define PAD110                          110
#define PAD110_LS_GROUP                 5
#define PAD110_HS0_PAD_DCMI0_PIX14       PAD_DCMI0_PIX14
#define PAD110_HS1_PAD_XUC0_ULPI_NXT       PAD_XUC0_ULPI_NXT
#define PAD110_HS2_NONE       NONE

#define PAD111                          111
#define PAD111_LS_GROUP                 5
#define PAD111_HS0_PAD_DCMI0_PIX13       PAD_DCMI0_PIX13
#define PAD111_HS1_PAD_XUC0_ULPI_DATA_BIT0       PAD_XUC0_ULPI_DATA_BIT0
#define PAD111_HS2_NONE       NONE

#define PAD112                          112
#define PAD112_LS_GROUP                 5
#define PAD112_HS0_PAD_DCMI0_PIXCLK       PAD_DCMI0_PIXCLK
#define PAD112_HS1_PAD_XUC0_ULPI_DATA_BIT1       PAD_XUC0_ULPI_DATA_BIT1
#define PAD112_HS2_NONE       NONE

#define PAD113                          113
#define PAD113_LS_GROUP                 5
#define PAD113_HS0_PAD_DCMI0_PIX12       PAD_DCMI0_PIX12
#define PAD113_HS1_PAD_XUC0_ULPI_DATA_BIT2       PAD_XUC0_ULPI_DATA_BIT2
#define PAD113_HS2_NONE       NONE

#define PAD114                          114
#define PAD114_LS_GROUP                 5
#define PAD114_HS0_PAD_DCMI0_PIX8       PAD_DCMI0_PIX8
#define PAD114_HS1_PAD_XUC0_ULPI_DATA_BIT3       PAD_XUC0_ULPI_DATA_BIT3
#define PAD114_HS2_NONE       NONE

#define PAD115                          115
#define PAD115_LS_GROUP                 5
#define PAD115_HS0_PAD_DCMI0_PIX11       PAD_DCMI0_PIX11
#define PAD115_HS1_PAD_XUC0_ULPI_DATA_BIT4       PAD_XUC0_ULPI_DATA_BIT4
#define PAD115_HS2_NONE       NONE

#define PAD116                          116
#define PAD116_LS_GROUP                 5
#define PAD116_HS0_PAD_DCMI0_PIX9       PAD_DCMI0_PIX9
#define PAD116_HS1_PAD_XUC0_ULPI_DATA_BIT5       PAD_XUC0_ULPI_DATA_BIT5
#define PAD116_HS2_NONE       NONE

#define PAD117                          117
#define PAD117_LS_GROUP                 5
#define PAD117_HS0_PAD_DCMI0_PIX10       PAD_DCMI0_PIX10
#define PAD117_HS1_PAD_XUC0_ULPI_DATA_BIT6       PAD_XUC0_ULPI_DATA_BIT6
#define PAD117_HS2_NONE       NONE

#define PAD118                          118
#define PAD118_LS_GROUP                 5
#define PAD118_HS0_PAD_DCMI0_PIX7       PAD_DCMI0_PIX7
#define PAD118_HS1_PAD_XUC0_ULPI_DATA_BIT7       PAD_XUC0_ULPI_DATA_BIT7
#define PAD118_HS2_NONE       NONE

#define PAD119                          119
#define PAD119_LS_GROUP                 5
#define PAD119_HS0_PAD_DCMI0_PIX6       PAD_DCMI0_PIX6
#define PAD119_HS1_NONE       NONE
#define PAD119_HS2_NONE       NONE

#define PAD120                          120
#define PAD120_LS_GROUP                 5
#define PAD120_HS0_PAD_DCMI0_PIX5       PAD_DCMI0_PIX5
#define PAD120_HS1_PAD_XUC0_XRSTN       PAD_XUC0_XRSTN
#define PAD120_HS2_NONE       NONE

#define PAD121                          121
#define PAD121_LS_GROUP                 5
#define PAD121_HS0_PAD_DCMI0_PIX4       PAD_DCMI0_PIX4
#define PAD121_HS1_PAD_XUC0_XUC_SOF       PAD_XUC0_XUC_SOF
#define PAD121_HS2_NONE       NONE

#define PAD122                          122
#define PAD122_LS_GROUP                 5
#define PAD122_HS0_PAD_DCMI0_PIX3       PAD_DCMI0_PIX3
#define PAD122_HS1_PAD_JTAG_TDI       PAD_JTAG_TDI
#define PAD122_HS2_PAD_XUC0_XCLK_PLL_DIV2_N       PAD_XUC0_XCLK_PLL_DIV2_N

#define PAD123                          123
#define PAD123_LS_GROUP                 5
#define PAD123_HS0_PAD_DCMI0_PIX2       PAD_DCMI0_PIX2
#define PAD123_HS1_PAD_JTAG_TDO       PAD_JTAG_TDO
#define PAD123_HS2_PAD_XUC0_XCLK_PLL_DIV2_P       PAD_XUC0_XCLK_PLL_DIV2_P

#define PAD124                          124
#define PAD124_LS_GROUP                 5
#define PAD124_HS0_PAD_DCMI0_PIX1       PAD_DCMI0_PIX1
#define PAD124_HS1_PAD_JTAG_TCK       PAD_JTAG_TCK
#define PAD124_HS2_NONE       NONE

#define PAD125                          125
#define PAD125_LS_GROUP                 5
#define PAD125_HS0_PAD_DCMI0_PIX0       PAD_DCMI0_PIX0
#define PAD125_HS1_PAD_JTAG_TMS       PAD_JTAG_TMS
#define PAD125_HS2_NONE       NONE

#define PAD126                          126
#define PAD126_LS_GROUP                 5
#define PAD126_HS0_NONE       NONE
#define PAD126_HS1_PAD_DBG_DDR_TOP_JTAG_EN       PAD_DBG_DDR_TOP_JTAG_EN
#define PAD126_HS2_NONE       NONE

#define PAD127                          127
#define PAD127_LS_GROUP                 6
#define PAD127_HS0_NONE       NONE
#define PAD127_HS1_PAD_GMC0_DQ_11       PAD_GMC0_DQ_11
#define PAD127_HS2_NONE       NONE

#define PAD128                          128
#define PAD128_LS_GROUP                 6
#define PAD128_HS0_NONE       NONE
#define PAD128_HS1_PAD_GMC0_DQ_10       PAD_GMC0_DQ_10
#define PAD128_HS2_NONE       NONE

#define PAD129                          129
#define PAD129_LS_GROUP                 6
#define PAD129_HS0_PAD_HS_SDIO0_SDCLK       PAD_HS_SDIO0_SDCLK
#define PAD129_HS1_PAD_GMC0_NPC_NE_0       PAD_GMC0_NPC_NE_0
#define PAD129_HS2_PAD_QSPI6_SCK       PAD_QSPI6_SCK

#define PAD130                          130
#define PAD130_LS_GROUP                 6
#define PAD130_HS0_PAD_HS_SDIO0_SDCLKIN       PAD_HS_SDIO0_SDCLKIN
#define PAD130_HS1_PAD_GMC0_DQ_9       PAD_GMC0_DQ_9
#define PAD130_HS2_NONE       NONE

#define PAD131                          131
#define PAD131_LS_GROUP                 6
#define PAD131_HS0_PAD_HS_SDIO0_SDCMD_DIR       PAD_HS_SDIO0_SDCMD_DIR
#define PAD131_HS1_PAD_GMC0_DQ_8       PAD_GMC0_DQ_8
#define PAD131_HS2_NONE       NONE

#define PAD132                          132
#define PAD132_LS_GROUP                 6
#define PAD132_HS0_PAD_HS_SDIO0_SDDATA0_DIR       PAD_HS_SDIO0_SDDATA0_DIR
#define PAD132_HS1_PAD_GMC0_DQ_7       PAD_GMC0_DQ_7
#define PAD132_HS2_NONE       NONE

#define PAD133                          133
#define PAD133_LS_GROUP                 6
#define PAD133_HS0_PAD_HS_SDIO0_SDDATA123_DIR       PAD_HS_SDIO0_SDDATA123_DIR
#define PAD133_HS1_PAD_GMC0_DQ_6       PAD_GMC0_DQ_6
#define PAD133_HS2_NONE       NONE

#define PAD134                          134
#define PAD134_LS_GROUP                 6
#define PAD134_HS0_PAD_HS_SDIO0_SDCMD       PAD_HS_SDIO0_SDCMD
#define PAD134_HS1_PAD_GMC0_NPC_NE_1       PAD_GMC0_NPC_NE_1
#define PAD134_HS2_PAD_QSPI6_DQ_0       PAD_QSPI6_DQ_0

#define PAD135                          135
#define PAD135_LS_GROUP                 6
#define PAD135_HS0_PAD_QSPI_XIP2_DQ_2       PAD_QSPI_XIP2_DQ_2
#define PAD135_HS1_NONE       NONE
#define PAD135_HS2_NONE       NONE

#define PAD136                          136
#define PAD136_LS_GROUP                 6
#define PAD136_HS0_PAD_QSPI_XIP2_DQ_1       PAD_QSPI_XIP2_DQ_1
#define PAD136_HS1_NONE       NONE
#define PAD136_HS2_NONE       NONE

#define PAD137                          137
#define PAD137_LS_GROUP                 6
#define PAD137_HS0_PAD_QSPI_XIP2_CS_0       PAD_QSPI_XIP2_CS_0
#define PAD137_HS1_NONE       NONE
#define PAD137_HS2_NONE       NONE

#define PAD138                          138
#define PAD138_LS_GROUP                 6
#define PAD138_HS0_PAD_HS_SDIO0_SDDATA0       PAD_HS_SDIO0_SDDATA0
#define PAD138_HS1_NONE       NONE
#define PAD138_HS2_PAD_QSPI6_DQ_1       PAD_QSPI6_DQ_1

#define PAD139                          139
#define PAD139_LS_GROUP                 6
#define PAD139_HS0_PAD_HS_SDIO0_SDDATA1       PAD_HS_SDIO0_SDDATA1
#define PAD139_HS1_PAD_GMC0_WE_N       PAD_GMC0_WE_N
#define PAD139_HS2_NONE       NONE

#define PAD140                          140
#define PAD140_LS_GROUP                 6
#define PAD140_HS0_PAD_HS_SDIO0_SDDATA2       PAD_HS_SDIO0_SDDATA2
#define PAD140_HS1_PAD_GMC0_NPC_NBL_0       PAD_GMC0_NPC_NBL_0
#define PAD140_HS2_NONE       NONE

#define PAD141                          141
#define PAD141_LS_GROUP                 6
#define PAD141_HS0_PAD_HS_SDIO0_SDDATA3       PAD_HS_SDIO0_SDDATA3
#define PAD141_HS1_PAD_GMC0_NPC_NBL_1       PAD_GMC0_NPC_NBL_1
#define PAD141_HS2_PAD_QSPI6_CS_0       PAD_QSPI6_CS_0

#define PAD142                          142
#define PAD142_LS_GROUP                 6
#define PAD142_HS0_PAD_HS_SDIO0_SDDATA4       PAD_HS_SDIO0_SDDATA4
#define PAD142_HS1_PAD_GMC0_DQ_5       PAD_GMC0_DQ_5
#define PAD142_HS2_PAD_JTAG_TDI       PAD_JTAG_TDI

#define PAD143                          143
#define PAD143_LS_GROUP                 6
#define PAD143_HS0_PAD_HS_SDIO0_SDDATA5       PAD_HS_SDIO0_SDDATA5
#define PAD143_HS1_PAD_GMC0_DQ_4       PAD_GMC0_DQ_4
#define PAD143_HS2_PAD_JTAG_TDO       PAD_JTAG_TDO

#define PAD144                          144
#define PAD144_LS_GROUP                 6
#define PAD144_HS0_PAD_HS_SDIO0_SDDATA6       PAD_HS_SDIO0_SDDATA6
#define PAD144_HS1_PAD_GMC0_DQ_3       PAD_GMC0_DQ_3
#define PAD144_HS2_PAD_JTAG_TCK       PAD_JTAG_TCK

#define PAD145                          145
#define PAD145_LS_GROUP                 6
#define PAD145_HS0_PAD_HS_SDIO0_SDDATA7       PAD_HS_SDIO0_SDDATA7
#define PAD145_HS1_PAD_GMC0_DQ_2       PAD_GMC0_DQ_2
#define PAD145_HS2_PAD_JTAG_TMS       PAD_JTAG_TMS

#define PAD146                          146
#define PAD146_LS_GROUP                 6
#define PAD146_HS0_NONE       NONE
#define PAD146_HS1_PAD_GMC0_DQ_1       PAD_GMC0_DQ_1
#define PAD146_HS2_NONE       NONE

#define PAD147                          147
#define PAD147_LS_GROUP                 6
#define PAD147_HS0_NONE       NONE
#define PAD147_HS1_PAD_GMC0_DQ_0       PAD_GMC0_DQ_0
#define PAD147_HS2_NONE       NONE

#define PAD148                          148
#define PAD148_LS_GROUP                 7
#define PAD148_HS0_PAD_QSPI_XIP2_DQ_0       PAD_QSPI_XIP2_DQ_0
#define PAD148_HS1_NONE       NONE
#define PAD148_HS2_NONE       NONE

#define PAD149                          149
#define PAD149_LS_GROUP                 7
#define PAD149_HS0_PAD_QSPI_XIP2_DQ_3       PAD_QSPI_XIP2_DQ_3
#define PAD149_HS1_NONE       NONE
#define PAD149_HS2_NONE       NONE

#define PAD150                          150
#define PAD150_LS_GROUP                 7
#define PAD150_HS0_PAD_QSPI_XIP2_SCK       PAD_QSPI_XIP2_SCK
#define PAD150_HS1_NONE       NONE
#define PAD150_HS2_NONE       NONE

#define PAD151                          151
#define PAD151_LS_GROUP                 7
#define PAD151_HS0_PAD_GMC0_CAS_N       PAD_GMC0_CAS_N
#define PAD151_HS1_NONE       NONE
#define PAD151_HS2_PAD_GMC0_NPC_CLK       PAD_GMC0_NPC_CLK

#define PAD152                          152
#define PAD152_LS_GROUP                 7
#define PAD152_HS0_PAD_GMC0_RAS_N       PAD_GMC0_RAS_N
#define PAD152_HS1_NONE       NONE
#define PAD152_HS2_PAD_GMC0_NPC_NADV       PAD_GMC0_NPC_NADV

#define PAD153                          153
#define PAD153_LS_GROUP                 7
#define PAD153_HS0_PAD_GMC0_SDR_CS_N_0       PAD_GMC0_SDR_CS_N_0
#define PAD153_HS1_NONE       NONE
#define PAD153_HS2_PAD_GMC0_NPC_NWE       PAD_GMC0_NPC_NWE

#define PAD154                          154
#define PAD154_LS_GROUP                 7
#define PAD154_HS0_PAD_GMC0_SDR_CKE_0       PAD_GMC0_SDR_CKE_0
#define PAD154_HS1_NONE       NONE
#define PAD154_HS2_PAD_GMC0_NPC_NOE       PAD_GMC0_NPC_NOE

#define PAD155                          155
#define PAD155_LS_GROUP                 7
#define PAD155_HS0_PAD_GMC0_SDR_CLK       PAD_GMC0_SDR_CLK
#define PAD155_HS1_NONE       NONE
#define PAD155_HS2_PAD_GMC0_NPC_NWAIT       PAD_GMC0_NPC_NWAIT

#define PAD156                          156
#define PAD156_LS_GROUP                 7
#define PAD156_HS0_NONE       NONE
#define PAD156_HS1_PAD_GMC0_WE_N       PAD_GMC0_WE_N
#define PAD156_HS2_PAD_GMC0_NPC_NE_0       PAD_GMC0_NPC_NE_0

#define PAD157                          157
#define PAD157_LS_GROUP                 7
#define PAD157_HS0_NONE       NONE
#define PAD157_HS1_PAD_GMC0_NPC_NBL_0       PAD_GMC0_NPC_NBL_0
#define PAD157_HS2_NONE       NONE

#define PAD158                          158
#define PAD158_LS_GROUP                 7
#define PAD158_HS0_NONE       NONE
#define PAD158_HS1_PAD_GMC0_NPC_NBL_1       PAD_GMC0_NPC_NBL_1
#define PAD158_HS2_NONE       NONE

#define PAD159                          159
#define PAD159_LS_GROUP                 7
#define PAD159_HS0_PAD_QSPI6_DQ_2       PAD_QSPI6_DQ_2
#define PAD159_HS1_NONE       NONE
#define PAD159_HS2_PAD_GMC0_NPC_NE_2       PAD_GMC0_NPC_NE_2

#define PAD160                          160
#define PAD160_LS_GROUP                 7
#define PAD160_HS0_PAD_QSPI6_DQ_3       PAD_QSPI6_DQ_3
#define PAD160_HS1_NONE       NONE
#define PAD160_HS2_PAD_GMC0_NPC_NE_3       PAD_GMC0_NPC_NE_3

#define PAD161                          161
#define PAD161_LS_GROUP                 7
#define PAD161_HS0_PAD_QSPI6_CS_0       PAD_QSPI6_CS_0
#define PAD161_HS1_PAD_GMC0_DQ_31       PAD_GMC0_DQ_31
#define PAD161_HS2_PAD_HS_SDIO0_SDDATA4       PAD_HS_SDIO0_SDDATA4

#define PAD162                          162
#define PAD162_LS_GROUP                 7
#define PAD162_HS0_PAD_QSPI6_SCK       PAD_QSPI6_SCK
#define PAD162_HS1_PAD_GMC0_DQ_30       PAD_GMC0_DQ_30
#define PAD162_HS2_PAD_HS_SDIO0_SDDATA5       PAD_HS_SDIO0_SDDATA5

#define PAD163                          163
#define PAD163_LS_GROUP                 7
#define PAD163_HS0_PAD_QSPI6_DQ_0       PAD_QSPI6_DQ_0
#define PAD163_HS1_PAD_GMC0_DQ_29       PAD_GMC0_DQ_29
#define PAD163_HS2_PAD_HS_SDIO0_SDDATA6       PAD_HS_SDIO0_SDDATA6

#define PAD164                          164
#define PAD164_LS_GROUP                 7
#define PAD164_HS0_PAD_QSPI6_DQ_1       PAD_QSPI6_DQ_1
#define PAD164_HS1_PAD_GMC0_DQ_28       PAD_GMC0_DQ_28
#define PAD164_HS2_PAD_HS_SDIO0_SDDATA7       PAD_HS_SDIO0_SDDATA7

#define PAD165                          165
#define PAD165_LS_GROUP                 7
#define PAD165_HS0_NONE       NONE
#define PAD165_HS1_PAD_GMC0_CTL_DIR       PAD_GMC0_CTL_DIR
#define PAD165_HS2_NONE       NONE

#define PAD166                          166
#define PAD166_LS_GROUP                 7
#define PAD166_HS0_NONE       NONE
#define PAD166_HS1_PAD_GMC0_DQ_DIR       PAD_GMC0_DQ_DIR
#define PAD166_HS2_NONE       NONE

#define PAD167                          167
#define PAD167_LS_GROUP                 7
#define PAD167_HS0_NONE       NONE
#define PAD167_HS1_NONE       NONE
#define PAD167_HS2_NONE       NONE

#define PAD168                          168
#define PAD168_LS_GROUP                 7
#define PAD168_HS0_NONE       NONE
#define PAD168_HS1_NONE       NONE
#define PAD168_HS2_NONE       NONE

struct pad_group{
    uint32_t pad_id;
    uint32_t group_id;
};

struct ls_iof_t{
    uint32_t iof_id;
    uint32_t grp_id;
};

struct ls_grp_iof_t{
    uint32_t grp_iof_start_id;
    uint32_t grp_iof_end_id;
};

enum hs_function_e{

    FUNC_DBG_TDO = 123,  /*!< DBG TDO  */

    FUNC_DBG_TMS = 125,  /*!< DBG TMS  */

    FUNC_DBG_TCK = 124,  /*!< DBG TCK  */

    FUNC_DBG_TDI = 122,  /*!< DBG TDI  */

    FUNC_PID0_SDA0 = 56,  /*!< PID0 SDA0  */

    FUNC_PID0_SDA1 = 57,  /*!< PID0 SDA1  */

    FUNC_PID0_SDA2 = 58,  /*!< PID0 SDA2  */

    FUNC_PID0_SDA3 = 59,  /*!< PID0 SDA3  */

    FUNC_PID0_SDA4 = 60,  /*!< PID0 SDA4  */

    FUNC_PID0_SDA5 = 61,  /*!< PID0 SDA5  */

    FUNC_PID0_SDA6 = 62,  /*!< PID0 SDA6  */

    FUNC_PID0_SDA7 = 63,  /*!< PID0 SDA7  */

    FUNC_PID0_PAD_EPPO_RD_READY = 49,  /*!< PID0 PAD EPPO RD READY  */

    FUNC_PID0_LED_WORKING = 50,  /*!< PID0 LED WORKING  */

    FUNC_PID0_EPPI_PAD_SCK_M = 51,  /*!< PID0 EPPI PAD SCK M  */

    FUNC_PID0_EPPI_VLD = 52,  /*!< PID0 EPPI VLD  */

    FUNC_PID0_EPPI_PAD_CS_N_0 = 53,  /*!< PID0 EPPI PAD CS N 0  */

    FUNC_PID0_EPPI_PAD_CS_N_1 = 54,  /*!< PID0 EPPI PAD CS N 1  */

    FUNC_PID0_EPPI_PAD_CS_N_2 = 55,  /*!< PID0 EPPI PAD CS N 2  */

    FUNC_QSPI_XIP0_SCK = 4,  /*!< QSPI XIP0 SCK  */

    FUNC_QSPI_XIP0_CS_0 = 0,  /*!< QSPI XIP0 CS 0  */

    FUNC_QSPI_XIP0_DQ_0 = 5,  /*!< QSPI XIP0 DQ 0  */

    FUNC_QSPI_XIP0_DQ_1 = 1,  /*!< QSPI XIP0 DQ 1  */

    FUNC_QSPI_XIP0_DQ_2 = 2,  /*!< QSPI XIP0 DQ 2  */

    FUNC_QSPI_XIP0_DQ_3 = 3,  /*!< QSPI XIP0 DQ 3  */

    FUNC_QSPI_XIP1_SCK = 47,  /*!< QSPI XIP1 SCK  */

    FUNC_QSPI_XIP1_CS_0 = 45,  /*!< QSPI XIP1 CS 0  */

    FUNC_QSPI_XIP1_DQ_0 = 48,  /*!< QSPI XIP1 DQ 0  */

    FUNC_QSPI_XIP1_DQ_1 = 46,  /*!< QSPI XIP1 DQ 1  */

    FUNC_QSPI_XIP1_DQ_2 = 31,  /*!< QSPI XIP1 DQ 2  */

    FUNC_QSPI_XIP1_DQ_3 = 32,  /*!< QSPI XIP1 DQ 3  */

    FUNC_QSPI_XIP1_DQ_4 = 30,  /*!< QSPI XIP1 DQ 4  */

    FUNC_QSPI_XIP1_DQ_5 = 29,  /*!< QSPI XIP1 DQ 5  */

    FUNC_QSPI_XIP1_DQ_6 = 26,  /*!< QSPI XIP1 DQ 6  */

    FUNC_QSPI_XIP1_DQ_7 = 25,  /*!< QSPI XIP1 DQ 7  */

    FUNC_QSPI_XIP1_DQS = 38,  /*!< QSPI XIP1 DQS  */

    FUNC_QSPI_XIP2_SCK = 150,  /*!< QSPI XIP2 SCK  */

    FUNC_QSPI_XIP2_CS_0 = 137,  /*!< QSPI XIP2 CS 0  */

    FUNC_QSPI_XIP2_DQ_0 = 148,  /*!< QSPI XIP2 DQ 0  */

    FUNC_QSPI_XIP2_DQ_1 = 136,  /*!< QSPI XIP2 DQ 1  */

    FUNC_QSPI_XIP2_DQ_2 = 135,  /*!< QSPI XIP2 DQ 2  */

    FUNC_QSPI_XIP2_DQ_3 = 149,  /*!< QSPI XIP2 DQ 3  */

    FUNC_QSPI6_SCK = 129,  /*!< QSPI6 SCK  */

    FUNC_QSPI6_CS_0 = 141,  /*!< QSPI6 CS 0  */

    FUNC_QSPI6_DQ_0 = 134,  /*!< QSPI6 DQ 0  */

    FUNC_QSPI6_DQ_1 = 138,  /*!< QSPI6 DQ 1  */

    FUNC_QSPI6_DQ_2 = 159,  /*!< QSPI6 DQ 2  */

    FUNC_QSPI6_DQ_3 = 160,  /*!< QSPI6 DQ 3  */

    FUNC_DISP0_DISP_HS = 65,  /*!< DISP0 DISP HS  */

    FUNC_DISP0_DISP_VS = 64,  /*!< DISP0 DISP VS  */

    FUNC_DISP0_DISP_DE = 67,  /*!< DISP0 DISP DE  */

    FUNC_DISP0_DISP_PIXCLK = 66,  /*!< DISP0 DISP PIXCLK  */

    FUNC_DISP0_DISP_RED0 = 75,  /*!< DISP0 DISP RED0  */

    FUNC_DISP0_DISP_RED1 = 74,  /*!< DISP0 DISP RED1  */

    FUNC_DISP0_DISP_RED2 = 73,  /*!< DISP0 DISP RED2  */

    FUNC_DISP0_DISP_RED3 = 72,  /*!< DISP0 DISP RED3  */

    FUNC_DISP0_DISP_RED4 = 71,  /*!< DISP0 DISP RED4  */

    FUNC_DISP0_DISP_RED5 = 70,  /*!< DISP0 DISP RED5  */

    FUNC_DISP0_DISP_RED6 = 69,  /*!< DISP0 DISP RED6  */

    FUNC_DISP0_DISP_RED7 = 68,  /*!< DISP0 DISP RED7  */

    FUNC_DISP0_DISP_GREEN0 = 83,  /*!< DISP0 DISP GREEN0  */

    FUNC_DISP0_DISP_GREEN1 = 82,  /*!< DISP0 DISP GREEN1  */

    FUNC_DISP0_DISP_GREEN2 = 81,  /*!< DISP0 DISP GREEN2  */

    FUNC_DISP0_DISP_GREEN3 = 80,  /*!< DISP0 DISP GREEN3  */

    FUNC_DISP0_DISP_GREEN4 = 79,  /*!< DISP0 DISP GREEN4  */

    FUNC_DISP0_DISP_GREEN5 = 78,  /*!< DISP0 DISP GREEN5  */

    FUNC_DISP0_DISP_GREEN6 = 77,  /*!< DISP0 DISP GREEN6  */

    FUNC_DISP0_DISP_GREEN7 = 76,  /*!< DISP0 DISP GREEN7  */

    FUNC_DISP0_DISP_BLUE0 = 91,  /*!< DISP0 DISP BLUE0  */

    FUNC_DISP0_DISP_BLUE1 = 90,  /*!< DISP0 DISP BLUE1  */

    FUNC_DISP0_DISP_BLUE2 = 89,  /*!< DISP0 DISP BLUE2  */

    FUNC_DISP0_DISP_BLUE3 = 88,  /*!< DISP0 DISP BLUE3  */

    FUNC_DISP0_DISP_BLUE4 = 87,  /*!< DISP0 DISP BLUE4  */

    FUNC_DISP0_DISP_BLUE5 = 86,  /*!< DISP0 DISP BLUE5  */

    FUNC_DISP0_DISP_BLUE6 = 85,  /*!< DISP0 DISP BLUE6  */

    FUNC_DISP0_DISP_BLUE7 = 84,  /*!< DISP0 DISP BLUE7  */

    FUNC_DCMI0_DCMI_VS = 106,  /*!< DCMI0 DCMI VS  */

    FUNC_DCMI0_DCMI_HS = 107,  /*!< DCMI0 DCMI HS  */

    FUNC_DCMI0_DCMI_PIX_CLK = 112,  /*!< DCMI0 DCMI PIX CLK  */

    FUNC_DCMI0_DCMI_PIX0 = 125,  /*!< DCMI0 DCMI PIX0  */

    FUNC_DCMI0_DCMI_PIX1 = 124,  /*!< DCMI0 DCMI PIX1  */

    FUNC_DCMI0_DCMI_PIX2 = 123,  /*!< DCMI0 DCMI PIX2  */

    FUNC_DCMI0_DCMI_PIX3 = 122,  /*!< DCMI0 DCMI PIX3  */

    FUNC_DCMI0_DCMI_PIX4 = 121,  /*!< DCMI0 DCMI PIX4  */

    FUNC_DCMI0_DCMI_PIX5 = 120,  /*!< DCMI0 DCMI PIX5  */

    FUNC_DCMI0_DCMI_PIX6 = 119,  /*!< DCMI0 DCMI PIX6  */

    FUNC_DCMI0_DCMI_PIX7 = 118,  /*!< DCMI0 DCMI PIX7  */

    FUNC_DCMI0_DCMI_PIX8 = 114,  /*!< DCMI0 DCMI PIX8  */

    FUNC_DCMI0_DCMI_PIX9 = 116,  /*!< DCMI0 DCMI PIX9  */

    FUNC_DCMI0_DCMI_PIX10 = 117,  /*!< DCMI0 DCMI PIX10  */

    FUNC_DCMI0_DCMI_PIX11 = 115,  /*!< DCMI0 DCMI PIX11  */

    FUNC_DCMI0_DCMI_PIX12 = 113,  /*!< DCMI0 DCMI PIX12  */

    FUNC_DCMI0_DCMI_PIX13 = 111,  /*!< DCMI0 DCMI PIX13  */

    FUNC_DCMI0_DCMI_PIX14 = 110,  /*!< DCMI0 DCMI PIX14  */

    FUNC_DCMI0_DCMI_PIX15 = 108,  /*!< DCMI0 DCMI PIX15  */

    FUNC_DCMI0_DCMI_CAMCLK = 109,  /*!< DCMI0 DCMI CAMCLK  */

    FUNC_GMC0_GMC_CTL_DIR = 165,  /*!< GMC0 GMC CTL DIR  */

    FUNC_GMC0_GMC_DQ_DIR = 166,  /*!< GMC0 GMC DQ DIR  */

    FUNC_GMC0_SDR_CLK = 155,  /*!< GMC0 SDR CLK  */

    FUNC_GMC0_SDR_CKE_0 = 154,  /*!< GMC0 SDR CKE 0  */

    FUNC_GMC0_SDR_CKE_1 = 12,  /*!< GMC0 SDR CKE 1  */

    FUNC_GMC0_SDR_CS_N_0 = 153,  /*!< GMC0 SDR CS N 0  */

    FUNC_GMC0_SDR_CS_N_1 = 13,  /*!< GMC0 SDR CS N 1  */

    FUNC_GMC0_SDR_RAS_N = 152,  /*!< GMC0 SDR RAS N  */

    FUNC_GMC0_SDR_CAS_N = 151,  /*!< GMC0 SDR CAS N  */

    FUNC_GMC0_SDR_WE_N = 139,  /*!< GMC0 SDR WE N  */

    FUNC_GMC0_GMC_ADDR_0 = 44,  /*!< GMC0 GMC ADDR 0  */

    FUNC_GMC0_GMC_ADDR_1 = 43,  /*!< GMC0 GMC ADDR 1  */

    FUNC_GMC0_GMC_ADDR_2 = 42,  /*!< GMC0 GMC ADDR 2  */

    FUNC_GMC0_GMC_ADDR_3 = 41,  /*!< GMC0 GMC ADDR 3  */

    FUNC_GMC0_GMC_ADDR_4 = 40,  /*!< GMC0 GMC ADDR 4  */

    FUNC_GMC0_GMC_ADDR_5 = 39,  /*!< GMC0 GMC ADDR 5  */

    FUNC_GMC0_GMC_ADDR_6 = 38,  /*!< GMC0 GMC ADDR 6  */

    FUNC_GMC0_GMC_ADDR_7 = 37,  /*!< GMC0 GMC ADDR 7  */

    FUNC_GMC0_GMC_ADDR_8 = 36,  /*!< GMC0 GMC ADDR 8  */

    FUNC_GMC0_GMC_ADDR_9 = 35,  /*!< GMC0 GMC ADDR 9  */

    FUNC_GMC0_GMC_ADDR_10 = 28,  /*!< GMC0 GMC ADDR 10  */

    FUNC_GMC0_GMC_ADDR_11 = 27,  /*!< GMC0 GMC ADDR 11  */

    FUNC_GMC0_GMC_ADDR_12 = 22,  /*!< GMC0 GMC ADDR 12  */

    FUNC_GMC0_GMC_ADDR_13 = 21,  /*!< GMC0 GMC ADDR 13  */

    FUNC_GMC0_GMC_ADDR_14 = 20,  /*!< GMC0 GMC ADDR 14  */

    FUNC_GMC0_GMC_ADDR_15 = 19,  /*!< GMC0 GMC ADDR 15  */

    FUNC_GMC0_GMC_ADDR_16 = 34,  /*!< GMC0 GMC ADDR 16  */

    FUNC_GMC0_GMC_ADDR_17 = 33,  /*!< GMC0 GMC ADDR 17  */

    FUNC_GMC0_GMC_ADDR_18 = 72,  /*!< GMC0 GMC ADDR 18  */

    FUNC_GMC0_GMC_ADDR_19 = 23,  /*!< GMC0 GMC ADDR 19  */

    FUNC_GMC0_GMC_ADDR_20 = 24,  /*!< GMC0 GMC ADDR 20  */

    FUNC_GMC0_GMC_ADDR_21 = 18,  /*!< GMC0 GMC ADDR 21  */

    FUNC_GMC0_GMC_ADDR_22 = 17,  /*!< GMC0 GMC ADDR 22  */

    FUNC_GMC0_GMC_ADDR_23 = 16,  /*!< GMC0 GMC ADDR 23  */

    FUNC_GMC0_GMC_ADDR_24 = 66,  /*!< GMC0 GMC ADDR 24  */

    FUNC_GMC0_GMC_ADDR_25 = 65,  /*!< GMC0 GMC ADDR 25  */

    FUNC_GMC0_GMC_DQ_0 = 147,  /*!< GMC0 GMC DQ 0  */

    FUNC_GMC0_GMC_DQ_1 = 146,  /*!< GMC0 GMC DQ 1  */

    FUNC_GMC0_GMC_DQ_2 = 145,  /*!< GMC0 GMC DQ 2  */

    FUNC_GMC0_GMC_DQ_3 = 144,  /*!< GMC0 GMC DQ 3  */

    FUNC_GMC0_GMC_DQ_4 = 143,  /*!< GMC0 GMC DQ 4  */

    FUNC_GMC0_GMC_DQ_5 = 142,  /*!< GMC0 GMC DQ 5  */

    FUNC_GMC0_GMC_DQ_6 = 133,  /*!< GMC0 GMC DQ 6  */

    FUNC_GMC0_GMC_DQ_7 = 132,  /*!< GMC0 GMC DQ 7  */

    FUNC_GMC0_GMC_DQ_8 = 131,  /*!< GMC0 GMC DQ 8  */

    FUNC_GMC0_GMC_DQ_9 = 130,  /*!< GMC0 GMC DQ 9  */

    FUNC_GMC0_GMC_DQ_10 = 128,  /*!< GMC0 GMC DQ 10  */

    FUNC_GMC0_GMC_DQ_11 = 127,  /*!< GMC0 GMC DQ 11  */

    FUNC_GMC0_GMC_DQ_12 = 93,  /*!< GMC0 GMC DQ 12  */

    FUNC_GMC0_GMC_DQ_13 = 92,  /*!< GMC0 GMC DQ 13  */

    FUNC_GMC0_GMC_DQ_14 = 83,  /*!< GMC0 GMC DQ 14  */

    FUNC_GMC0_GMC_DQ_15 = 82,  /*!< GMC0 GMC DQ 15  */

    FUNC_GMC0_GMC_DQ_16 = 11,  /*!< GMC0 GMC DQ 16  */

    FUNC_GMC0_GMC_DQ_17 = 10,  /*!< GMC0 GMC DQ 17  */

    FUNC_GMC0_GMC_DQ_18 = 9,  /*!< GMC0 GMC DQ 18  */

    FUNC_GMC0_GMC_DQ_19 = 8,  /*!< GMC0 GMC DQ 19  */

    FUNC_GMC0_GMC_DQ_20 = 7,  /*!< GMC0 GMC DQ 20  */

    FUNC_GMC0_GMC_DQ_21 = 6,  /*!< GMC0 GMC DQ 21  */

    FUNC_GMC0_GMC_DQ_22 = 5,  /*!< GMC0 GMC DQ 22  */

    FUNC_GMC0_GMC_DQ_23 = 4,  /*!< GMC0 GMC DQ 23  */

    FUNC_GMC0_GMC_DQ_24 = 3,  /*!< GMC0 GMC DQ 24  */

    FUNC_GMC0_GMC_DQ_25 = 2,  /*!< GMC0 GMC DQ 25  */

    FUNC_GMC0_GMC_DQ_26 = 1,  /*!< GMC0 GMC DQ 26  */

    FUNC_GMC0_GMC_DQ_27 = 0,  /*!< GMC0 GMC DQ 27  */

    FUNC_GMC0_GMC_DQ_28 = 164,  /*!< GMC0 GMC DQ 28  */

    FUNC_GMC0_GMC_DQ_29 = 163,  /*!< GMC0 GMC DQ 29  */

    FUNC_GMC0_GMC_DQ_30 = 162,  /*!< GMC0 GMC DQ 30  */

    FUNC_GMC0_GMC_DQ_31 = 161,  /*!< GMC0 GMC DQ 31  */

    FUNC_GMC0_O_GMC_NPC_CLK = 151,  /*!< GMC0 O GMC NPC CLK  */

    FUNC_GMC0_O_GMC_NPC_NADV = 152,  /*!< GMC0 O GMC NPC NADV  */

    FUNC_GMC0_O_GMC_NPC_NE_0 = 129,  /*!< GMC0 O GMC NPC NE 0  */

    FUNC_GMC0_O_GMC_NPC_NE_1 = 134,  /*!< GMC0 O GMC NPC NE 1  */

    FUNC_GMC0_O_GMC_NPC_NE_2 = 159,  /*!< GMC0 O GMC NPC NE 2  */

    FUNC_GMC0_O_GMC_NPC_NE_3 = 160,  /*!< GMC0 O GMC NPC NE 3  */

    FUNC_GMC0_O_GMC_NPC_NWE = 153,  /*!< GMC0 O GMC NPC NWE  */

    FUNC_GMC0_O_GMC_NPC_NOE = 154,  /*!< GMC0 O GMC NPC NOE  */

    FUNC_GMC0_O_GMC_NPC_NWAIT = 155,  /*!< GMC0 O GMC NPC NWAIT  */

    FUNC_GMC0_O_GMC_NBL_0 = 140,  /*!< GMC0 O GMC NBL 0  */

    FUNC_GMC0_O_GMC_NBL_1 = 141,  /*!< GMC0 O GMC NBL 1  */

    FUNC_GMC0_O_GMC_NBL_2 = 14,  /*!< GMC0 O GMC NBL 2  */

    FUNC_GMC0_O_GMC_NBL_3 = 15,  /*!< GMC0 O GMC NBL 3  */

    FUNC_XEC_GEN20_XMII_TXC = 25,  /*!< XEC GEN20 XMII TXC  */

    FUNC_XEC_GEN20_GMII_RXC = 26,  /*!< XEC GEN20 GMII RXC  */

    FUNC_XEC_GEN20_GMII_RXD_BIT0 = 30,  /*!< XEC GEN20 GMII RXD BIT0  */

    FUNC_XEC_GEN20_GMII_TXD_BIT0 = 24,  /*!< XEC GEN20 GMII TXD BIT0  */

    FUNC_XEC_GEN20_GMII_RXD_BIT1 = 29,  /*!< XEC GEN20 GMII RXD BIT1  */

    FUNC_XEC_GEN20_GMII_TXD_BIT1 = 23,  /*!< XEC GEN20 GMII TXD BIT1  */

    FUNC_XEC_GEN20_GMII_RXD_BIT2 = 12,  /*!< XEC GEN20 GMII RXD BIT2  */

    FUNC_XEC_GEN20_GMII_TXD_BIT2 = 10,  /*!< XEC GEN20 GMII TXD BIT2  */

    FUNC_XEC_GEN20_GMII_RXD_BIT3 = 11,  /*!< XEC GEN20 GMII RXD BIT3  */

    FUNC_XEC_GEN20_GMII_TXD_BIT3 = 6,  /*!< XEC GEN20 GMII TXD BIT3  */

    FUNC_XEC_GEN20_GMII_CRS = 14,  /*!< XEC GEN20 GMII CRS  */

    FUNC_XEC_GEN20_GMII_COL = 13,  /*!< XEC GEN20 GMII COL  */

    FUNC_XEC_GEN20_GMII_RXDV = 31,  /*!< XEC GEN20 GMII RXDV  */

    FUNC_XEC_GEN20_GMII_RXER = 32,  /*!< XEC GEN20 GMII RXER  */

    FUNC_XEC_GEN20_GMII_TXEN = 18,  /*!< XEC GEN20 GMII TXEN  */

    FUNC_XEC_GEN20_GMII_TXER = 15,  /*!< XEC GEN20 GMII TXER  */

    FUNC_XEC_GEN20_MDIO = 16,  /*!< XEC GEN20 MDIO  */

    FUNC_XEC_GEN20_MDC = 17,  /*!< XEC GEN20 MDC  */

    FUNC_XEC_GEN20_PPS_OUT = 36,  /*!< XEC GEN20 PPS OUT  */

    FUNC_XUC0_XUC_SOF = 121,  /*!< XUC0 XUC SOF  */

    FUNC_XUC0_XCLK_PAD = 106,  /*!< XUC0 XCLK PAD  */

    FUNC_XUC0_XRSTN_PAD = 120,  /*!< XUC0 XRSTN PAD  */

    FUNC_XUC0_XCLK_PLL_DIV2_P_PAD = 123,  /*!< XUC0 XCLK PLL DIV2 P PAD  */

    FUNC_XUC0_XCLK_PLL_DIV2_N_PAD = 122,  /*!< XUC0 XCLK PLL DIV2 N PAD  */

    FUNC_XUC0_ULPI_DATA_BIT0 = 111,  /*!< XUC0 ULPI DATA BIT0  */

    FUNC_XUC0_ULPI_DATA_BIT1 = 112,  /*!< XUC0 ULPI DATA BIT1  */

    FUNC_XUC0_ULPI_DATA_BIT2 = 113,  /*!< XUC0 ULPI DATA BIT2  */

    FUNC_XUC0_ULPI_DATA_BIT3 = 114,  /*!< XUC0 ULPI DATA BIT3  */

    FUNC_XUC0_ULPI_DATA_BIT4 = 115,  /*!< XUC0 ULPI DATA BIT4  */

    FUNC_XUC0_ULPI_DATA_BIT5 = 116,  /*!< XUC0 ULPI DATA BIT5  */

    FUNC_XUC0_ULPI_DATA_BIT6 = 117,  /*!< XUC0 ULPI DATA BIT6  */

    FUNC_XUC0_ULPI_DATA_BIT7 = 118,  /*!< XUC0 ULPI DATA BIT7  */

    FUNC_XUC0_ULPI_STP = 107,  /*!< XUC0 ULPI STP  */

    FUNC_XUC0_ULPI_DIR = 108,  /*!< XUC0 ULPI DIR  */

    FUNC_XUC0_ULPI_NXT = 110,  /*!< XUC0 ULPI NXT  */

    FUNC_XUC0_DRVVBUS = 109,  /*!< XUC0 DRVVBUS  */

    FUNC_USB_TOP0_CLK480M_DIV16 = 90,  /*!< USB TOP0 CLK480M DIV16  */

    FUNC_USB_TOP0_XUC_SOF = 91,  /*!< USB TOP0 XUC SOF  */

    FUNC_USB_TOP0_DRVVBUS = 89,  /*!< USB TOP0 DRVVBUS  */

    FUNC_DBG_DDR_TOP_JTAG_EN = 126,  /*!< DBG DDR TOP JTAG EN  */

    FUNC_SDIO0_SDCLK = 9,  /*!< SDIO0 SDCLK  */

    FUNC_SDIO0_SDCMD = 8,  /*!< SDIO0 SDCMD  */

    FUNC_SDIO0_SDDATA0 = 7,  /*!< SDIO0 SDDATA0  */

    FUNC_SDIO0_SDDATA1 = 6,  /*!< SDIO0 SDDATA1  */

    FUNC_SDIO0_SDDATA2 = 11,  /*!< SDIO0 SDDATA2  */

    FUNC_SDIO0_SDDATA3 = 10,  /*!< SDIO0 SDDATA3  */

    FUNC_SDIO0_SDDATA4 = 12,  /*!< SDIO0 SDDATA4  */

    FUNC_SDIO0_SDDATA5 = 13,  /*!< SDIO0 SDDATA5  */

    FUNC_SDIO0_SDDATA6 = 14,  /*!< SDIO0 SDDATA6  */

    FUNC_SDIO0_SDDATA7 = 15,  /*!< SDIO0 SDDATA7  */

    FUNC_HS_SDIO0_SDCLK = 129,  /*!< HS SDIO0 SDCLK  */

    FUNC_HS_SDIO0_SDCLKIN = 130,  /*!< HS SDIO0 SDCLKIN  */

    FUNC_HS_SDIO0_SDCMD_DIR = 131,  /*!< HS SDIO0 SDCMD DIR  */

    FUNC_HS_SDIO0_SDDATA0_DIR = 132,  /*!< HS SDIO0 SDDATA0 DIR  */

    FUNC_HS_SDIO0_SDDATA123_DIR = 133,  /*!< HS SDIO0 SDDATA123 DIR  */

    FUNC_HS_SDIO0_SDCMD = 134,  /*!< HS SDIO0 SDCMD  */

    FUNC_HS_SDIO0_SDDATA0 = 138,  /*!< HS SDIO0 SDDATA0  */

    FUNC_HS_SDIO0_SDDATA1 = 139,  /*!< HS SDIO0 SDDATA1  */

    FUNC_HS_SDIO0_SDDATA2 = 140,  /*!< HS SDIO0 SDDATA2  */

    FUNC_HS_SDIO0_SDDATA3 = 141,  /*!< HS SDIO0 SDDATA3  */

    FUNC_HS_SDIO0_SDDATA4 = 142,  /*!< HS SDIO0 SDDATA4  */

    FUNC_HS_SDIO0_SDDATA5 = 143,  /*!< HS SDIO0 SDDATA5  */

    FUNC_HS_SDIO0_SDDATA6 = 144,  /*!< HS SDIO0 SDDATA6  */

    FUNC_HS_SDIO0_SDDATA7 = 145,  /*!< HS SDIO0 SDDATA7  */

    FUNC_IOMUX_CLK_IN1 = 102,  /*!< IOMUX CLK IN1  */

    FUNC_IOMUX_CLK_IN2 = 103,  /*!< IOMUX CLK IN2  */

    FUNC_IOMUX_CLK_IN3 = 104,  /*!< IOMUX CLK IN3  */

    FUNC_IOMUX_CLK_IN4 = 105,  /*!< IOMUX CLK IN4  */

    FUNC_IOMUX_SYS_PLL_DIV_32_CLK_T = 100,  /*!< IOMUX SYS PLL DIV 32 CLK T  */

    FUNC_IOMUX_CORE1_PLL_DIV_32_CLK_T = 101,  /*!< IOMUX CORE1 PLL DIV 32 CLK T  */

    FUNC_IOMUX_XUC_PLL_DIV_32_CLK_T = 95,  /*!< IOMUX XUC PLL DIV 32 CLK T  */

    FUNC_IOMUX_ddr_top0_PLL_CLK_DIV32 = 97,  /*!< IOMUX DDR TOP0 PLL CLK DIV32  */

    FUNC_IOMUX_ICB_DIV_32_CLK_T = 96,  /*!< IOMUX ICB DIV 32 CLK T  */

    FUNC_IOMUX_HSI_DIV_2_CLK_T = 98,  /*!< IOMUX HSI DIV 2 CLK T  */

    FUNC_IOMUX_LSI_DIV_2_CLK_T = 99,  /*!< IOMUX LSI DIV 2 CLK T  */
};

enum ls_function_e {

    FUNC_CEC0_LINE_IOF = 0,

    FUNC_COMP_COMP1_OUT_IOF = 1,

    FUNC_COMP_COMP2_OUT_IOF = 2,

    FUNC_COMP_COMP_OUT_0_IOF = 3,

    FUNC_COMP_COMP_OUT_8_IOF = 4,

    FUNC_USART0_RX_IOF = 5,

    FUNC_USART0_TX_IOF = 6,

    FUNC_USART0_SCLK_IOF = 7,

    FUNC_USART0_CTS_IOF = 8,

    FUNC_USART0_RTS_IOF = 9,

    FUNC_XKAN0_TX_IOF = 10,

    FUNC_XKAN0_RX_IOF = 11,

    FUNC_SAI0_S0_A_FS_IOF = 12,

    FUNC_SAI0_S0_A_SCK_IOF = 13,

    FUNC_SAI0_S0_A_SD0_IOF = 14,

    FUNC_SAI0_S0_A_SD1_IOF = 15,

    FUNC_SAI0_S0_A_SD2_IOF = 16,

    FUNC_SAI0_S0_A_SD3_IOF = 17,

    FUNC_SAI0_S0_A_MCLK_IOF = 18,

    FUNC_ADVANCED_TIMER0_ETR_0_IOF = 19,

    FUNC_ADVANCED_TIMER0_CH1_IOF = 20,

    FUNC_ADVANCED_TIMER0_CH2_IOF = 21,

    FUNC_ADVANCED_TIMER0_CH3_IOF = 22,

    FUNC_ADVANCED_TIMER0_CH4_IOF = 23,

    FUNC_ADVANCED_TIMER0_BKIN_0_IOF = 24,

    FUNC_ADVANCED_TIMER0_BKIN2_0_IOF = 25,

    FUNC_ADVANCED_TIMER0_CH1N_IOF = 26,

    FUNC_ADVANCED_TIMER0_CH2N_IOF = 27,

    FUNC_ADVANCED_TIMER0_CH3N_IOF = 28,

    FUNC_ADVANCED_TIMER8_ETR_0_IOF = 29,

    FUNC_ADVANCED_TIMER8_CH1_IOF = 30,

    FUNC_ADVANCED_TIMER8_CH2_IOF = 31,

    FUNC_ADVANCED_TIMER8_CH3_IOF = 32,

    FUNC_ADVANCED_TIMER8_CH4_IOF = 33,

    FUNC_ADVANCED_TIMER8_BKIN_0_IOF = 34,

    FUNC_ADVANCED_TIMER8_BKIN2_0_IOF = 35,

    FUNC_ADVANCED_TIMER8_CH1N_IOF = 36,

    FUNC_ADVANCED_TIMER8_CH2N_IOF = 37,

    FUNC_ADVANCED_TIMER8_CH3N_IOF = 38,

    FUNC_LGPIO0_0_IOF = 39,

    FUNC_LGPIO0_1_IOF = 40,

    FUNC_LGPIO0_2_IOF = 41,

    FUNC_LGPIO0_3_IOF = 42,

    FUNC_SPDIFRX0_IN1_IOF = 43,

    FUNC_DFSDM0_CH0_DATIN_IOF = 44,

    FUNC_DFSDM0_CH0_CKIN_IOF = 45,

    FUNC_DFSDM0_CH1_DATIN_IOF = 46,

    FUNC_DFSDM0_CH1_CKIN_IOF = 47,

    FUNC_COMP_COMP_OUT_1_IOF = 48,

    FUNC_COMP_COMP_OUT_9_IOF = 49,

    FUNC_USART1_RX_IOF = 50,

    FUNC_USART1_TX_IOF = 51,

    FUNC_USART1_SCLK_IOF = 52,

    FUNC_USART1_CTS_IOF = 53,

    FUNC_USART1_RTS_IOF = 54,

    FUNC_USART2_RX_IOF = 55,

    FUNC_USART2_TX_IOF = 56,

    FUNC_USART2_SCLK_IOF = 57,

    FUNC_USART2_CTS_IOF = 58,

    FUNC_USART2_RTS_IOF = 59,

    FUNC_I2C0_SCL_IOF = 60,

    FUNC_I2C0_SDA_IOF = 61,

    FUNC_I2C0_SMBALERT_IOF = 62,

    FUNC_XKAN1_TX_IOF = 63,

    FUNC_XKAN1_RX_IOF = 64,

    FUNC_SAI0_S0_B_FS_IOF = 65,

    FUNC_SAI0_S0_B_SCK_IOF = 66,

    FUNC_SAI0_S0_B_SD0_IOF = 67,

    FUNC_SAI0_S0_B_SD1_IOF = 68,

    FUNC_SAI0_S0_B_SD2_IOF = 69,

    FUNC_SAI0_S0_B_SD3_IOF = 70,

    FUNC_SAI0_S0_B_MCLK_IOF = 71,

    FUNC_ADVANCED_TIMER1_ETR_0_IOF = 72,

    FUNC_ADVANCED_TIMER1_CH1_IOF = 73,

    FUNC_ADVANCED_TIMER1_CH2_IOF = 74,

    FUNC_ADVANCED_TIMER1_CH3_IOF = 75,

    FUNC_ADVANCED_TIMER1_CH4_IOF = 76,

    FUNC_ADVANCED_TIMER1_BKIN_0_IOF = 77,

    FUNC_ADVANCED_TIMER1_BKIN2_0_IOF = 78,

    FUNC_ADVANCED_TIMER1_CH1N_IOF = 79,

    FUNC_ADVANCED_TIMER1_CH2N_IOF = 80,

    FUNC_ADVANCED_TIMER1_CH3N_IOF = 81,

    FUNC_ADVANCED_TIMER9_ETR_0_IOF = 82,

    FUNC_ADVANCED_TIMER9_CH1_IOF = 83,

    FUNC_ADVANCED_TIMER9_CH2_IOF = 84,

    FUNC_ADVANCED_TIMER9_CH3_IOF = 85,

    FUNC_ADVANCED_TIMER9_CH4_IOF = 86,

    FUNC_ADVANCED_TIMER9_BKIN_0_IOF = 87,

    FUNC_ADVANCED_TIMER9_BKIN2_0_IOF = 88,

    FUNC_ADVANCED_TIMER9_CH1N_IOF = 89,

    FUNC_ADVANCED_TIMER9_CH2N_IOF = 90,

    FUNC_ADVANCED_TIMER9_CH3N_IOF = 91,

    FUNC_LGPIO0_4_IOF = 92,

    FUNC_LGPIO0_5_IOF = 93,

    FUNC_LGPIO0_6_IOF = 94,

    FUNC_LGPIO0_7_IOF = 95,

    FUNC_I2C2ICB0_SCL_IOF = 96,

    FUNC_I2C2ICB0_SDA_IOF = 97,

    FUNC_SPDIFRX0_IN2_IOF = 98,

    FUNC_SWPMI0_TX_IOF = 99,

    FUNC_SWPMI0_SUSPEND_IOF = 100,

    FUNC_SWPMI0_RX_IOF = 101,

    FUNC_DFSDM0_CH2_DATIN_IOF = 102,

    FUNC_DFSDM0_CH2_CKIN_IOF = 103,

    FUNC_DFSDM0_CH3_DATIN_IOF = 104,

    FUNC_DFSDM0_CH3_CKIN_IOF = 105,

    FUNC_DFSDM0_EXTRG0_IOF = 106,

    FUNC_COMP_COMP_OUT_2_IOF = 107,

    FUNC_COMP_COMP_OUT_10_IOF = 108,

    FUNC_USART3_RX_IOF = 109,

    FUNC_USART3_TX_IOF = 110,

    FUNC_USART3_SCLK_IOF = 111,

    FUNC_USART3_CTS_IOF = 112,

    FUNC_USART3_RTS_IOF = 113,

    FUNC_USART4_RX_IOF = 114,

    FUNC_USART4_TX_IOF = 115,

    FUNC_USART4_SCLK_IOF = 116,

    FUNC_USART4_CTS_IOF = 117,

    FUNC_USART4_RTS_IOF = 118,

    FUNC_I2C1_SCL_IOF = 119,

    FUNC_I2C1_SDA_IOF = 120,

    FUNC_I2C1_SMBALERT_IOF = 121,

    FUNC_XKAN2_TX_IOF = 122,

    FUNC_XKAN2_RX_IOF = 123,

    FUNC_SAI0_S1_A_FS_IOF = 124,

    FUNC_SAI0_S1_A_SCK_IOF = 125,

    FUNC_SAI0_S1_A_SD0_IOF = 126,

    FUNC_SAI0_S1_A_SD1_IOF = 127,

    FUNC_SAI0_S1_A_SD2_IOF = 128,

    FUNC_SAI0_S1_A_SD3_IOF = 129,

    FUNC_SAI0_S1_A_MCLK_IOF = 130,

    FUNC_SAI0_S2_A_SD1_IOF = 131,

    FUNC_ADVANCED_TIMER2_ETR_0_IOF = 132,

    FUNC_ADVANCED_TIMER2_CH1_IOF = 133,

    FUNC_ADVANCED_TIMER2_CH2_IOF = 134,

    FUNC_ADVANCED_TIMER2_CH3_IOF = 135,

    FUNC_ADVANCED_TIMER2_CH4_IOF = 136,

    FUNC_ADVANCED_TIMER2_BKIN_0_IOF = 137,

    FUNC_ADVANCED_TIMER2_BKIN2_0_IOF = 138,

    FUNC_ADVANCED_TIMER2_CH1N_IOF = 139,

    FUNC_ADVANCED_TIMER2_CH2N_IOF = 140,

    FUNC_ADVANCED_TIMER2_CH3N_IOF = 141,

    FUNC_ADVANCED_TIMER10_ETR_0_IOF = 142,

    FUNC_ADVANCED_TIMER10_CH1_IOF = 143,

    FUNC_ADVANCED_TIMER10_CH2_IOF = 144,

    FUNC_ADVANCED_TIMER10_CH3_IOF = 145,

    FUNC_ADVANCED_TIMER10_CH4_IOF = 146,

    FUNC_ADVANCED_TIMER10_BKIN_0_IOF = 147,

    FUNC_ADVANCED_TIMER10_BKIN2_0_IOF = 148,

    FUNC_ADVANCED_TIMER10_CH1N_IOF = 149,

    FUNC_ADVANCED_TIMER10_CH2N_IOF = 150,

    FUNC_ADVANCED_TIMER10_CH3N_IOF = 151,

    FUNC_LGPIO0_8_IOF = 152,

    FUNC_LGPIO0_9_IOF = 153,

    FUNC_LGPIO0_10_IOF = 154,

    FUNC_LGPIO0_11_IOF = 155,

    FUNC_SPDIFRX0_IN3_IOF = 156,

    FUNC_DFSDM0_CKOUT_IOF = 157,

    FUNC_DFSDM0_CH4_DATIN_IOF = 158,

    FUNC_DFSDM0_CH4_CKIN_IOF = 159,

    FUNC_DFSDM0_CH5_DATIN_IOF = 160,

    FUNC_DFSDM0_CH5_CKIN_IOF = 161,

    FUNC_DFSDM0_EXTRG1_IOF = 162,

    FUNC_COMP_COMP_OUT_3_IOF = 163,

    FUNC_USART5_RX_IOF = 164,

    FUNC_USART5_TX_IOF = 165,

    FUNC_USART5_SCLK_IOF = 166,

    FUNC_USART5_RTS_IOF = 167,

    FUNC_USART6_RX_IOF = 168,

    FUNC_USART6_TX_IOF = 169,

    FUNC_USART6_SCLK_IOF = 170,

    FUNC_USART6_CTS_IOF = 171,

    FUNC_USART6_RTS_IOF = 172,

    FUNC_I2C2_SCL_IOF = 173,

    FUNC_I2C2_SDA_IOF = 174,

    FUNC_I2C2_SMBALERT_IOF = 175,

    FUNC_QSPI3_SCK_IOF = 176,

    FUNC_QSPI3_CS_0_IOF = 177,

    FUNC_QSPI3_DQ_0_IOF = 178,

    FUNC_QSPI3_DQ_1_IOF = 179,

    FUNC_QSPI3_DQ_2_IOF = 180,

    FUNC_QSPI3_DQ_3_IOF = 181,

    FUNC_SAI0_S1_B_FS_IOF = 182,

    FUNC_SAI0_S1_B_SCK_IOF = 183,

    FUNC_SAI0_S1_B_SD0_IOF = 184,

    FUNC_SAI0_S1_B_SD1_IOF = 185,

    FUNC_SAI0_S1_B_SD2_IOF = 186,

    FUNC_SAI0_S1_B_SD3_IOF = 187,

    FUNC_SAI0_S1_B_MCLK_IOF = 188,

    FUNC_ADVANCED_TIMER3_ETR_0_IOF = 189,

    FUNC_ADVANCED_TIMER3_CH1_IOF = 190,

    FUNC_ADVANCED_TIMER3_CH2_IOF = 191,

    FUNC_ADVANCED_TIMER3_CH3_IOF = 192,

    FUNC_ADVANCED_TIMER3_CH4_IOF = 193,

    FUNC_ADVANCED_TIMER3_BKIN_0_IOF = 194,

    FUNC_ADVANCED_TIMER3_BKIN2_0_IOF = 195,

    FUNC_ADVANCED_TIMER3_CH1N_IOF = 196,

    FUNC_ADVANCED_TIMER3_CH2N_IOF = 197,

    FUNC_ADVANCED_TIMER3_CH3N_IOF = 198,

    FUNC_ADVANCED_TIMER11_ETR_0_IOF = 199,

    FUNC_ADVANCED_TIMER11_CH1_IOF = 200,

    FUNC_ADVANCED_TIMER11_CH2_IOF = 201,

    FUNC_ADVANCED_TIMER11_CH3_IOF = 202,

    FUNC_ADVANCED_TIMER11_CH4_IOF = 203,

    FUNC_ADVANCED_TIMER11_BKIN_0_IOF = 204,

    FUNC_ADVANCED_TIMER11_BKIN2_0_IOF = 205,

    FUNC_ADVANCED_TIMER11_CH1N_IOF = 206,

    FUNC_ADVANCED_TIMER11_CH2N_IOF = 207,

    FUNC_ADVANCED_TIMER11_CH3N_IOF = 208,

    FUNC_LGPIO0_12_IOF = 209,

    FUNC_LGPIO0_13_IOF = 210,

    FUNC_LGPIO0_14_IOF = 211,

    FUNC_LGPIO0_15_IOF = 212,

    FUNC_SPDIFRX0_IN4_IOF = 213,

    FUNC_DFSDM0_CH6_DATIN_IOF = 214,

    FUNC_DFSDM0_CH6_CKIN_IOF = 215,

    FUNC_DFSDM0_CH7_DATIN_IOF = 216,

    FUNC_DFSDM0_CH7_CKIN_IOF = 217,

    FUNC_COMP_COMP_OUT_4_IOF = 218,

    FUNC_USART7_RX_IOF = 219,

    FUNC_USART7_TX_IOF = 220,

    FUNC_USART7_SCLK_IOF = 221,

    FUNC_USART7_CTS_IOF = 222,

    FUNC_USART7_RTS_IOF = 223,

    FUNC_USART8_RX_IOF = 224,

    FUNC_USART8_TX_IOF = 225,

    FUNC_USART8_SCLK_IOF = 226,

    FUNC_USART8_CTS_IOF = 227,

    FUNC_USART8_RTS_IOF = 228,

    FUNC_I2C3_SCL_IOF = 229,

    FUNC_I2C3_SDA_IOF = 230,

    FUNC_I2C3_SMBALERT_IOF = 231,

    FUNC_QSPI4_SCK_IOF = 232,

    FUNC_QSPI4_CS_0_IOF = 233,

    FUNC_QSPI4_DQ_0_IOF = 234,

    FUNC_QSPI4_DQ_1_IOF = 235,

    FUNC_QSPI4_DQ_2_IOF = 236,

    FUNC_QSPI4_DQ_3_IOF = 237,

    FUNC_SAI0_S2_A_FS_IOF = 238,

    FUNC_SAI0_S2_A_SCK_IOF = 239,

    FUNC_SAI0_S2_A_SD0_IOF = 240,

    FUNC_SAI0_S2_A_SD2_IOF = 241,

    FUNC_SAI0_S2_A_SD3_IOF = 242,

    FUNC_SAI0_S2_A_MCLK_IOF = 243,

    FUNC_ADVANCED_TIMER4_ETR_0_IOF = 244,

    FUNC_ADVANCED_TIMER4_CH1_IOF = 245,

    FUNC_ADVANCED_TIMER4_CH2_IOF = 246,

    FUNC_ADVANCED_TIMER4_CH3_IOF = 247,

    FUNC_ADVANCED_TIMER4_CH4_IOF = 248,

    FUNC_ADVANCED_TIMER4_BKIN_0_IOF = 249,

    FUNC_ADVANCED_TIMER4_BKIN2_0_IOF = 250,

    FUNC_ADVANCED_TIMER4_CH1N_IOF = 251,

    FUNC_ADVANCED_TIMER4_CH2N_IOF = 252,

    FUNC_ADVANCED_TIMER4_CH3N_IOF = 253,

    FUNC_ADVANCED_TIMER12_ETR_0_IOF = 254,

    FUNC_ADVANCED_TIMER12_CH1_IOF = 255,

    FUNC_ADVANCED_TIMER12_CH2_IOF = 256,

    FUNC_ADVANCED_TIMER12_CH3_IOF = 257,

    FUNC_ADVANCED_TIMER12_CH4_IOF = 258,

    FUNC_ADVANCED_TIMER12_BKIN_0_IOF = 259,

    FUNC_ADVANCED_TIMER12_BKIN2_0_IOF = 260,

    FUNC_ADVANCED_TIMER12_CH1N_IOF = 261,

    FUNC_ADVANCED_TIMER12_CH2N_IOF = 262,

    FUNC_ADVANCED_TIMER12_CH3N_IOF = 263,

    FUNC_LGPIO0_16_IOF = 264,

    FUNC_LGPIO0_17_IOF = 265,

    FUNC_LGPIO0_18_IOF = 266,

    FUNC_LGPIO0_19_IOF = 267,

    FUNC_COMP_COMP_OUT_5_IOF = 268,

    FUNC_USART5_CTS_IOF = 269,

    FUNC_USART9_RX_IOF = 270,

    FUNC_USART9_TX_IOF = 271,

    FUNC_USART9_SCLK_IOF = 272,

    FUNC_USART9_CTS_IOF = 273,

    FUNC_USART9_RTS_IOF = 274,

    FUNC_USART10_RX_IOF = 275,

    FUNC_USART10_TX_IOF = 276,

    FUNC_USART10_SCLK_IOF = 277,

    FUNC_USART10_CTS_IOF = 278,

    FUNC_USART10_RTS_IOF = 279,

    FUNC_QSPI5_SCK_IOF = 280,

    FUNC_QSPI5_CS_0_IOF = 281,

    FUNC_QSPI5_DQ_0_IOF = 282,

    FUNC_QSPI5_DQ_1_IOF = 283,

    FUNC_QSPI5_DQ_2_IOF = 284,

    FUNC_QSPI5_DQ_3_IOF = 285,

    FUNC_SAI0_S2_B_FS_IOF = 286,

    FUNC_SAI0_S2_B_SCK_IOF = 287,

    FUNC_SAI0_S2_B_SD0_IOF = 288,

    FUNC_SAI0_S2_B_SD1_IOF = 289,

    FUNC_SAI0_S2_B_SD2_IOF = 290,

    FUNC_SAI0_S2_B_SD3_IOF = 291,

    FUNC_SAI0_S2_B_MCLK_IOF = 292,

    FUNC_ADVANCED_TIMER5_ETR_0_IOF = 293,

    FUNC_ADVANCED_TIMER5_CH1_IOF = 294,

    FUNC_ADVANCED_TIMER5_CH2_IOF = 295,

    FUNC_ADVANCED_TIMER5_CH3_IOF = 296,

    FUNC_ADVANCED_TIMER5_CH4_IOF = 297,

    FUNC_ADVANCED_TIMER5_BKIN_0_IOF = 298,

    FUNC_ADVANCED_TIMER5_BKIN2_0_IOF = 299,

    FUNC_ADVANCED_TIMER5_CH1N_IOF = 300,

    FUNC_ADVANCED_TIMER5_CH2N_IOF = 301,

    FUNC_ADVANCED_TIMER5_CH3N_IOF = 302,

    FUNC_ADVANCED_TIMER13_ETR_0_IOF = 303,

    FUNC_ADVANCED_TIMER13_CH1_IOF = 304,

    FUNC_ADVANCED_TIMER13_CH2_IOF = 305,

    FUNC_ADVANCED_TIMER13_CH3_IOF = 306,

    FUNC_ADVANCED_TIMER13_CH4_IOF = 307,

    FUNC_ADVANCED_TIMER13_BKIN_0_IOF = 308,

    FUNC_ADVANCED_TIMER13_BKIN2_0_IOF = 309,

    FUNC_ADVANCED_TIMER13_CH1N_IOF = 310,

    FUNC_ADVANCED_TIMER13_CH2N_IOF = 311,

    FUNC_ADVANCED_TIMER13_CH3N_IOF = 312,

    FUNC_LGPIO0_20_IOF = 313,

    FUNC_LGPIO0_21_IOF = 314,

    FUNC_LGPIO0_22_IOF = 315,

    FUNC_LGPIO0_23_IOF = 316,

    FUNC_COMP_COMP_OUT_6_IOF = 317,

    FUNC_USART11_RX_IOF = 318,

    FUNC_USART11_TX_IOF = 319,

    FUNC_USART11_SCLK_IOF = 320,

    FUNC_USART11_CTS_IOF = 321,

    FUNC_USART11_RTS_IOF = 322,

    FUNC_SAI0_S3_A_FS_IOF = 323,

    FUNC_SAI0_S3_A_SCK_IOF = 324,

    FUNC_SAI0_S3_A_SD0_IOF = 325,

    FUNC_SAI0_S3_A_SD1_IOF = 326,

    FUNC_SAI0_S3_A_SD2_IOF = 327,

    FUNC_SAI0_S3_A_SD3_IOF = 328,

    FUNC_SAI0_S3_A_MCLK_IOF = 329,

    FUNC_ADVANCED_TIMER6_ETR_0_IOF = 330,

    FUNC_ADVANCED_TIMER6_CH1_IOF = 331,

    FUNC_ADVANCED_TIMER6_CH2_IOF = 332,

    FUNC_ADVANCED_TIMER6_CH3_IOF = 333,

    FUNC_ADVANCED_TIMER6_CH4_IOF = 334,

    FUNC_ADVANCED_TIMER6_BKIN_0_IOF = 335,

    FUNC_ADVANCED_TIMER6_BKIN2_0_IOF = 336,

    FUNC_ADVANCED_TIMER6_CH1N_IOF = 337,

    FUNC_ADVANCED_TIMER6_CH2N_IOF = 338,

    FUNC_ADVANCED_TIMER6_CH3N_IOF = 339,

    FUNC_ADVANCED_TIMER14_ETR_0_IOF = 340,

    FUNC_ADVANCED_TIMER14_CH1_IOF = 341,

    FUNC_ADVANCED_TIMER14_CH2_IOF = 342,

    FUNC_ADVANCED_TIMER14_CH3_IOF = 343,

    FUNC_ADVANCED_TIMER14_CH4_IOF = 344,

    FUNC_ADVANCED_TIMER14_BKIN_0_IOF = 345,

    FUNC_ADVANCED_TIMER14_BKIN2_0_IOF = 346,

    FUNC_ADVANCED_TIMER14_CH1N_IOF = 347,

    FUNC_ADVANCED_TIMER14_CH2N_IOF = 348,

    FUNC_ADVANCED_TIMER14_CH3N_IOF = 349,

    FUNC_LGPIO0_24_IOF = 350,

    FUNC_LGPIO0_25_IOF = 351,

    FUNC_LGPIO0_26_IOF = 352,

    FUNC_LGPIO0_27_IOF = 353,

    FUNC_I3C0_SCL_IOF = 354,

    FUNC_I3C0_SDA_IOF = 355,

    FUNC_I3C0_SMBALERT_IOF = 356,

    FUNC_CAPC0_CH1_IOF = 357,

    FUNC_CAPC0_CH2_IOF = 358,

    FUNC_CAPC0_CH3_IOF = 359,

    FUNC_CAPC0_CH0_IOF = 360,

    FUNC_COMP_COMP_OUT_7_IOF = 361,

    FUNC_USART12_RX_IOF = 362,

    FUNC_USART12_TX_IOF = 363,

    FUNC_USART12_SCLK_IOF = 364,

    FUNC_USART12_CTS_IOF = 365,

    FUNC_USART12_RTS_IOF = 366,

    FUNC_SAI0_S3_B_FS_IOF = 367,

    FUNC_SAI0_S3_B_SCK_IOF = 368,

    FUNC_SAI0_S3_B_SD0_IOF = 369,

    FUNC_SAI0_S3_B_SD1_IOF = 370,

    FUNC_SAI0_S3_B_SD2_IOF = 371,

    FUNC_SAI0_S3_B_SD3_IOF = 372,

    FUNC_SAI0_S3_B_MCLK_IOF = 373,

    FUNC_ADVANCED_TIMER7_ETR_0_IOF = 374,

    FUNC_ADVANCED_TIMER7_CH1_IOF = 375,

    FUNC_ADVANCED_TIMER7_CH2_IOF = 376,

    FUNC_ADVANCED_TIMER7_CH3_IOF = 377,

    FUNC_ADVANCED_TIMER7_CH4_IOF = 378,

    FUNC_ADVANCED_TIMER7_BKIN_0_IOF = 379,

    FUNC_ADVANCED_TIMER7_BKIN2_0_IOF = 380,

    FUNC_ADVANCED_TIMER7_CH1N_IOF = 381,

    FUNC_ADVANCED_TIMER7_CH2N_IOF = 382,

    FUNC_ADVANCED_TIMER7_CH3N_IOF = 383,

    FUNC_ADVANCED_TIMER15_ETR_0_IOF = 384,

    FUNC_ADVANCED_TIMER15_CH1_IOF = 385,

    FUNC_ADVANCED_TIMER15_CH2_IOF = 386,

    FUNC_ADVANCED_TIMER15_CH3_IOF = 387,

    FUNC_ADVANCED_TIMER15_CH4_IOF = 388,

    FUNC_ADVANCED_TIMER15_BKIN_0_IOF = 389,

    FUNC_ADVANCED_TIMER15_BKIN2_0_IOF = 390,

    FUNC_ADVANCED_TIMER15_CH1N_IOF = 391,

    FUNC_ADVANCED_TIMER15_CH2N_IOF = 392,

    FUNC_ADVANCED_TIMER15_CH3N_IOF = 393,

    FUNC_LGPIO0_28_IOF = 394,

    FUNC_LGPIO0_29_IOF = 395,

    FUNC_LGPIO0_30_IOF = 396,

    FUNC_LGPIO0_31_IOF = 397,

    FUNC_MDIOS0_MDIOS_IOF = 398,

    FUNC_MDIOS0_MDC_IOF = 399,

    FUNC_CAPC0_CH4_IOF = 400,

    FUNC_CAPC0_CH5_IOF = 401,

    FUNC_CAPC0_CH6_IOF = 402,

    FUNC_CAPC0_CH7_IOF = 403,
};

/************************PAD Info End***********************************/

/************************LS Info Start**********************************/

#define CEC0_LINE_LS_GROUP     0
#define CEC0_LINE_IOF_OVAL     0
#define CEC0_LINE_IOF_IVAL     0
#define CEC0_LINE_HS_SEL       0

#define COMP_COMP1_OUT_LS_GROUP     1
#define COMP_COMP1_OUT_IOF_OVAL     1
#define COMP_COMP1_OUT_IOF_IVAL     1
#define COMP_COMP1_OUT_HS_SEL       0

#define COMP_COMP2_OUT_LS_GROUP     2
#define COMP_COMP2_OUT_IOF_OVAL     2
#define COMP_COMP2_OUT_IOF_IVAL     2
#define COMP_COMP2_OUT_HS_SEL       0

#define COMP_COMP_OUT_0_LS_GROUP     0
#define COMP_COMP_OUT_0_IOF_OVAL     3
#define COMP_COMP_OUT_0_IOF_IVAL     3
#define COMP_COMP_OUT_0_HS_SEL       0

#define COMP_COMP_OUT_8_LS_GROUP     0
#define COMP_COMP_OUT_8_IOF_OVAL     4
#define COMP_COMP_OUT_8_IOF_IVAL     4
#define COMP_COMP_OUT_8_HS_SEL       0

#define USART0_RX_LS_GROUP     0
#define USART0_RX_IOF_OVAL     5
#define USART0_RX_IOF_IVAL     5
#define USART0_RX_HS_SEL       0

#define USART0_TX_LS_GROUP     0
#define USART0_TX_IOF_OVAL     6
#define USART0_TX_IOF_IVAL     6
#define USART0_TX_HS_SEL       0

#define USART0_SCLK_LS_GROUP     0
#define USART0_SCLK_IOF_OVAL     7
#define USART0_SCLK_IOF_IVAL     7
#define USART0_SCLK_HS_SEL       0

#define USART0_CTS_LS_GROUP     0
#define USART0_CTS_IOF_OVAL     8
#define USART0_CTS_IOF_IVAL     8
#define USART0_CTS_HS_SEL       0

#define USART0_RTS_LS_GROUP     0
#define USART0_RTS_IOF_OVAL     9
#define USART0_RTS_IOF_IVAL     9
#define USART0_RTS_HS_SEL       0

#define XKAN0_TX_LS_GROUP     0
#define XKAN0_TX_IOF_OVAL     10
#define XKAN0_TX_IOF_IVAL     10
#define XKAN0_TX_HS_SEL       0

#define XKAN0_RX_LS_GROUP     0
#define XKAN0_RX_IOF_OVAL     11
#define XKAN0_RX_IOF_IVAL     11
#define XKAN0_RX_HS_SEL       0

#define SAI0_S0_A_FS_LS_GROUP     0
#define SAI0_S0_A_FS_IOF_OVAL     12
#define SAI0_S0_A_FS_IOF_IVAL     12
#define SAI0_S0_A_FS_HS_SEL       0

#define SAI0_S0_A_SCK_LS_GROUP     0
#define SAI0_S0_A_SCK_IOF_OVAL     13
#define SAI0_S0_A_SCK_IOF_IVAL     13
#define SAI0_S0_A_SCK_HS_SEL       0

#define SAI0_S0_A_SD0_LS_GROUP     0
#define SAI0_S0_A_SD0_IOF_OVAL     14
#define SAI0_S0_A_SD0_IOF_IVAL     14
#define SAI0_S0_A_SD0_HS_SEL       0

#define SAI0_S0_A_SD1_LS_GROUP     0
#define SAI0_S0_A_SD1_IOF_OVAL     15
#define SAI0_S0_A_SD1_IOF_IVAL     15
#define SAI0_S0_A_SD1_HS_SEL       0

#define SAI0_S0_A_SD2_LS_GROUP     0
#define SAI0_S0_A_SD2_IOF_OVAL     16
#define SAI0_S0_A_SD2_IOF_IVAL     16
#define SAI0_S0_A_SD2_HS_SEL       0

#define SAI0_S0_A_SD3_LS_GROUP     0
#define SAI0_S0_A_SD3_IOF_OVAL     17
#define SAI0_S0_A_SD3_IOF_IVAL     17
#define SAI0_S0_A_SD3_HS_SEL       0

#define SAI0_S0_A_MCLK_LS_GROUP     0
#define SAI0_S0_A_MCLK_IOF_OVAL     18
#define SAI0_S0_A_MCLK_IOF_IVAL     18
#define SAI0_S0_A_MCLK_HS_SEL       0

#define ADVANCED_TIMER0_ETR_0_LS_GROUP     0
#define ADVANCED_TIMER0_ETR_0_IOF_OVAL     19
#define ADVANCED_TIMER0_ETR_0_IOF_IVAL     19
#define ADVANCED_TIMER0_ETR_0_HS_SEL       0

#define ADVANCED_TIMER0_CH1_LS_GROUP     0
#define ADVANCED_TIMER0_CH1_IOF_OVAL     20
#define ADVANCED_TIMER0_CH1_IOF_IVAL     20
#define ADVANCED_TIMER0_CH1_HS_SEL       0

#define ADVANCED_TIMER0_CH2_LS_GROUP     0
#define ADVANCED_TIMER0_CH2_IOF_OVAL     21
#define ADVANCED_TIMER0_CH2_IOF_IVAL     21
#define ADVANCED_TIMER0_CH2_HS_SEL       0

#define ADVANCED_TIMER0_CH3_LS_GROUP     0
#define ADVANCED_TIMER0_CH3_IOF_OVAL     22
#define ADVANCED_TIMER0_CH3_IOF_IVAL     22
#define ADVANCED_TIMER0_CH3_HS_SEL       0

#define ADVANCED_TIMER0_CH4_LS_GROUP     0
#define ADVANCED_TIMER0_CH4_IOF_OVAL     23
#define ADVANCED_TIMER0_CH4_IOF_IVAL     23
#define ADVANCED_TIMER0_CH4_HS_SEL       0

#define ADVANCED_TIMER0_BKIN_0_LS_GROUP     0
#define ADVANCED_TIMER0_BKIN_0_IOF_OVAL     24
#define ADVANCED_TIMER0_BKIN_0_IOF_IVAL     24
#define ADVANCED_TIMER0_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER0_BKIN2_0_LS_GROUP     0
#define ADVANCED_TIMER0_BKIN2_0_IOF_OVAL     25
#define ADVANCED_TIMER0_BKIN2_0_IOF_IVAL     25
#define ADVANCED_TIMER0_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER0_CH1N_LS_GROUP     0
#define ADVANCED_TIMER0_CH1N_IOF_OVAL     26
#define ADVANCED_TIMER0_CH1N_IOF_IVAL     26
#define ADVANCED_TIMER0_CH1N_HS_SEL       0

#define ADVANCED_TIMER0_CH2N_LS_GROUP     0
#define ADVANCED_TIMER0_CH2N_IOF_OVAL     27
#define ADVANCED_TIMER0_CH2N_IOF_IVAL     27
#define ADVANCED_TIMER0_CH2N_HS_SEL       0

#define ADVANCED_TIMER0_CH3N_LS_GROUP     0
#define ADVANCED_TIMER0_CH3N_IOF_OVAL     28
#define ADVANCED_TIMER0_CH3N_IOF_IVAL     28
#define ADVANCED_TIMER0_CH3N_HS_SEL       0

#define ADVANCED_TIMER8_ETR_0_LS_GROUP     0
#define ADVANCED_TIMER8_ETR_0_IOF_OVAL     29
#define ADVANCED_TIMER8_ETR_0_IOF_IVAL     29
#define ADVANCED_TIMER8_ETR_0_HS_SEL       0

#define ADVANCED_TIMER8_CH1_LS_GROUP     0
#define ADVANCED_TIMER8_CH1_IOF_OVAL     30
#define ADVANCED_TIMER8_CH1_IOF_IVAL     30
#define ADVANCED_TIMER8_CH1_HS_SEL       0

#define ADVANCED_TIMER8_CH2_LS_GROUP     0
#define ADVANCED_TIMER8_CH2_IOF_OVAL     31
#define ADVANCED_TIMER8_CH2_IOF_IVAL     31
#define ADVANCED_TIMER8_CH2_HS_SEL       0

#define ADVANCED_TIMER8_CH3_LS_GROUP     0
#define ADVANCED_TIMER8_CH3_IOF_OVAL     32
#define ADVANCED_TIMER8_CH3_IOF_IVAL     32
#define ADVANCED_TIMER8_CH3_HS_SEL       0

#define ADVANCED_TIMER8_CH4_LS_GROUP     0
#define ADVANCED_TIMER8_CH4_IOF_OVAL     33
#define ADVANCED_TIMER8_CH4_IOF_IVAL     33
#define ADVANCED_TIMER8_CH4_HS_SEL       0

#define ADVANCED_TIMER8_BKIN_0_LS_GROUP     0
#define ADVANCED_TIMER8_BKIN_0_IOF_OVAL     34
#define ADVANCED_TIMER8_BKIN_0_IOF_IVAL     34
#define ADVANCED_TIMER8_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER8_BKIN2_0_LS_GROUP     0
#define ADVANCED_TIMER8_BKIN2_0_IOF_OVAL     35
#define ADVANCED_TIMER8_BKIN2_0_IOF_IVAL     35
#define ADVANCED_TIMER8_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER8_CH1N_LS_GROUP     0
#define ADVANCED_TIMER8_CH1N_IOF_OVAL     36
#define ADVANCED_TIMER8_CH1N_IOF_IVAL     36
#define ADVANCED_TIMER8_CH1N_HS_SEL       0

#define ADVANCED_TIMER8_CH2N_LS_GROUP     0
#define ADVANCED_TIMER8_CH2N_IOF_OVAL     37
#define ADVANCED_TIMER8_CH2N_IOF_IVAL     37
#define ADVANCED_TIMER8_CH2N_HS_SEL       0

#define ADVANCED_TIMER8_CH3N_LS_GROUP     0
#define ADVANCED_TIMER8_CH3N_IOF_OVAL     38
#define ADVANCED_TIMER8_CH3N_IOF_IVAL     38
#define ADVANCED_TIMER8_CH3N_HS_SEL       0

#define LGPIO0_0_LS_GROUP     0
#define LGPIO0_0_IOF_OVAL     39
#define LGPIO0_0_IOF_IVAL     39
#define LGPIO0_0_HS_SEL       0

#define LGPIO0_1_LS_GROUP     0
#define LGPIO0_1_IOF_OVAL     40
#define LGPIO0_1_IOF_IVAL     40
#define LGPIO0_1_HS_SEL       0

#define LGPIO0_2_LS_GROUP     0
#define LGPIO0_2_IOF_OVAL     41
#define LGPIO0_2_IOF_IVAL     41
#define LGPIO0_2_HS_SEL       0

#define LGPIO0_3_LS_GROUP     0
#define LGPIO0_3_IOF_OVAL     42
#define LGPIO0_3_IOF_IVAL     42
#define LGPIO0_3_HS_SEL       0

#define SPDIFRX0_IN1_LS_GROUP     0
#define SPDIFRX0_IN1_IOF_OVAL     43
#define SPDIFRX0_IN1_IOF_IVAL     43
#define SPDIFRX0_IN1_HS_SEL       0

#define DFSDM0_CH0_DATIN_LS_GROUP     0
#define DFSDM0_CH0_DATIN_IOF_OVAL     44
#define DFSDM0_CH0_DATIN_IOF_IVAL     44
#define DFSDM0_CH0_DATIN_HS_SEL       0

#define DFSDM0_CH0_CKIN_LS_GROUP     0
#define DFSDM0_CH0_CKIN_IOF_OVAL     45
#define DFSDM0_CH0_CKIN_IOF_IVAL     45
#define DFSDM0_CH0_CKIN_HS_SEL       0

#define DFSDM0_CH1_DATIN_LS_GROUP     0
#define DFSDM0_CH1_DATIN_IOF_OVAL     46
#define DFSDM0_CH1_DATIN_IOF_IVAL     46
#define DFSDM0_CH1_DATIN_HS_SEL       0

#define DFSDM0_CH1_CKIN_LS_GROUP     0
#define DFSDM0_CH1_CKIN_IOF_OVAL     47
#define DFSDM0_CH1_CKIN_IOF_IVAL     47
#define DFSDM0_CH1_CKIN_HS_SEL       0

#define COMP_COMP_OUT_1_LS_GROUP     1
#define COMP_COMP_OUT_1_IOF_OVAL     48
#define COMP_COMP_OUT_1_IOF_IVAL     48
#define COMP_COMP_OUT_1_HS_SEL       0

#define COMP_COMP_OUT_9_LS_GROUP     1
#define COMP_COMP_OUT_9_IOF_OVAL     49
#define COMP_COMP_OUT_9_IOF_IVAL     49
#define COMP_COMP_OUT_9_HS_SEL       0

#define USART1_RX_LS_GROUP     1
#define USART1_RX_IOF_OVAL     50
#define USART1_RX_IOF_IVAL     50
#define USART1_RX_HS_SEL       0

#define USART1_TX_LS_GROUP     1
#define USART1_TX_IOF_OVAL     51
#define USART1_TX_IOF_IVAL     51
#define USART1_TX_HS_SEL       0

#define USART1_SCLK_LS_GROUP     1
#define USART1_SCLK_IOF_OVAL     52
#define USART1_SCLK_IOF_IVAL     52
#define USART1_SCLK_HS_SEL       0

#define USART1_CTS_LS_GROUP     1
#define USART1_CTS_IOF_OVAL     53
#define USART1_CTS_IOF_IVAL     53
#define USART1_CTS_HS_SEL       0

#define USART1_RTS_LS_GROUP     1
#define USART1_RTS_IOF_OVAL     54
#define USART1_RTS_IOF_IVAL     54
#define USART1_RTS_HS_SEL       0

#define USART2_RX_LS_GROUP     1
#define USART2_RX_IOF_OVAL     55
#define USART2_RX_IOF_IVAL     55
#define USART2_RX_HS_SEL       0

#define USART2_TX_LS_GROUP     1
#define USART2_TX_IOF_OVAL     56
#define USART2_TX_IOF_IVAL     56
#define USART2_TX_HS_SEL       0

#define USART2_SCLK_LS_GROUP     1
#define USART2_SCLK_IOF_OVAL     57
#define USART2_SCLK_IOF_IVAL     57
#define USART2_SCLK_HS_SEL       0

#define USART2_CTS_LS_GROUP     1
#define USART2_CTS_IOF_OVAL     58
#define USART2_CTS_IOF_IVAL     58
#define USART2_CTS_HS_SEL       0

#define USART2_RTS_LS_GROUP     1
#define USART2_RTS_IOF_OVAL     59
#define USART2_RTS_IOF_IVAL     59
#define USART2_RTS_HS_SEL       0

#define I2C0_SCL_LS_GROUP     1
#define I2C0_SCL_IOF_OVAL     60
#define I2C0_SCL_IOF_IVAL     60
#define I2C0_SCL_HS_SEL       0

#define I2C0_SDA_LS_GROUP     1
#define I2C0_SDA_IOF_OVAL     61
#define I2C0_SDA_IOF_IVAL     61
#define I2C0_SDA_HS_SEL       0

#define I2C0_SMBALERT_LS_GROUP     1
#define I2C0_SMBALERT_IOF_OVAL     62
#define I2C0_SMBALERT_IOF_IVAL     62
#define I2C0_SMBALERT_HS_SEL       0

#define XKAN1_TX_LS_GROUP     1
#define XKAN1_TX_IOF_OVAL     63
#define XKAN1_TX_IOF_IVAL     63
#define XKAN1_TX_HS_SEL       0

#define XKAN1_RX_LS_GROUP     1
#define XKAN1_RX_IOF_OVAL     64
#define XKAN1_RX_IOF_IVAL     64
#define XKAN1_RX_HS_SEL       0

#define SAI0_S0_B_FS_LS_GROUP     1
#define SAI0_S0_B_FS_IOF_OVAL     65
#define SAI0_S0_B_FS_IOF_IVAL     65
#define SAI0_S0_B_FS_HS_SEL       0

#define SAI0_S0_B_SCK_LS_GROUP     1
#define SAI0_S0_B_SCK_IOF_OVAL     66
#define SAI0_S0_B_SCK_IOF_IVAL     66
#define SAI0_S0_B_SCK_HS_SEL       0

#define SAI0_S0_B_SD0_LS_GROUP     1
#define SAI0_S0_B_SD0_IOF_OVAL     67
#define SAI0_S0_B_SD0_IOF_IVAL     67
#define SAI0_S0_B_SD0_HS_SEL       0

#define SAI0_S0_B_SD1_LS_GROUP     1
#define SAI0_S0_B_SD1_IOF_OVAL     68
#define SAI0_S0_B_SD1_IOF_IVAL     68
#define SAI0_S0_B_SD1_HS_SEL       0

#define SAI0_S0_B_SD2_LS_GROUP     1
#define SAI0_S0_B_SD2_IOF_OVAL     69
#define SAI0_S0_B_SD2_IOF_IVAL     69
#define SAI0_S0_B_SD2_HS_SEL       0

#define SAI0_S0_B_SD3_LS_GROUP     1
#define SAI0_S0_B_SD3_IOF_OVAL     70
#define SAI0_S0_B_SD3_IOF_IVAL     70
#define SAI0_S0_B_SD3_HS_SEL       0

#define SAI0_S0_B_MCLK_LS_GROUP     1
#define SAI0_S0_B_MCLK_IOF_OVAL     71
#define SAI0_S0_B_MCLK_IOF_IVAL     71
#define SAI0_S0_B_MCLK_HS_SEL       0

#define ADVANCED_TIMER1_ETR_0_LS_GROUP     1
#define ADVANCED_TIMER1_ETR_0_IOF_OVAL     72
#define ADVANCED_TIMER1_ETR_0_IOF_IVAL     72
#define ADVANCED_TIMER1_ETR_0_HS_SEL       0

#define ADVANCED_TIMER1_CH1_LS_GROUP     1
#define ADVANCED_TIMER1_CH1_IOF_OVAL     73
#define ADVANCED_TIMER1_CH1_IOF_IVAL     73
#define ADVANCED_TIMER1_CH1_HS_SEL       0

#define ADVANCED_TIMER1_CH2_LS_GROUP     1
#define ADVANCED_TIMER1_CH2_IOF_OVAL     74
#define ADVANCED_TIMER1_CH2_IOF_IVAL     74
#define ADVANCED_TIMER1_CH2_HS_SEL       0

#define ADVANCED_TIMER1_CH3_LS_GROUP     1
#define ADVANCED_TIMER1_CH3_IOF_OVAL     75
#define ADVANCED_TIMER1_CH3_IOF_IVAL     75
#define ADVANCED_TIMER1_CH3_HS_SEL       0

#define ADVANCED_TIMER1_CH4_LS_GROUP     1
#define ADVANCED_TIMER1_CH4_IOF_OVAL     76
#define ADVANCED_TIMER1_CH4_IOF_IVAL     76
#define ADVANCED_TIMER1_CH4_HS_SEL       0

#define ADVANCED_TIMER1_BKIN_0_LS_GROUP     1
#define ADVANCED_TIMER1_BKIN_0_IOF_OVAL     77
#define ADVANCED_TIMER1_BKIN_0_IOF_IVAL     77
#define ADVANCED_TIMER1_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER1_BKIN2_0_LS_GROUP     1
#define ADVANCED_TIMER1_BKIN2_0_IOF_OVAL     78
#define ADVANCED_TIMER1_BKIN2_0_IOF_IVAL     78
#define ADVANCED_TIMER1_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER1_CH1N_LS_GROUP     1
#define ADVANCED_TIMER1_CH1N_IOF_OVAL     79
#define ADVANCED_TIMER1_CH1N_IOF_IVAL     79
#define ADVANCED_TIMER1_CH1N_HS_SEL       0

#define ADVANCED_TIMER1_CH2N_LS_GROUP     1
#define ADVANCED_TIMER1_CH2N_IOF_OVAL     80
#define ADVANCED_TIMER1_CH2N_IOF_IVAL     80
#define ADVANCED_TIMER1_CH2N_HS_SEL       0

#define ADVANCED_TIMER1_CH3N_LS_GROUP     1
#define ADVANCED_TIMER1_CH3N_IOF_OVAL     81
#define ADVANCED_TIMER1_CH3N_IOF_IVAL     81
#define ADVANCED_TIMER1_CH3N_HS_SEL       0

#define ADVANCED_TIMER9_ETR_0_LS_GROUP     1
#define ADVANCED_TIMER9_ETR_0_IOF_OVAL     82
#define ADVANCED_TIMER9_ETR_0_IOF_IVAL     82
#define ADVANCED_TIMER9_ETR_0_HS_SEL       0

#define ADVANCED_TIMER9_CH1_LS_GROUP     1
#define ADVANCED_TIMER9_CH1_IOF_OVAL     83
#define ADVANCED_TIMER9_CH1_IOF_IVAL     83
#define ADVANCED_TIMER9_CH1_HS_SEL       0

#define ADVANCED_TIMER9_CH2_LS_GROUP     1
#define ADVANCED_TIMER9_CH2_IOF_OVAL     84
#define ADVANCED_TIMER9_CH2_IOF_IVAL     84
#define ADVANCED_TIMER9_CH2_HS_SEL       0

#define ADVANCED_TIMER9_CH3_LS_GROUP     1
#define ADVANCED_TIMER9_CH3_IOF_OVAL     85
#define ADVANCED_TIMER9_CH3_IOF_IVAL     85
#define ADVANCED_TIMER9_CH3_HS_SEL       0

#define ADVANCED_TIMER9_CH4_LS_GROUP     1
#define ADVANCED_TIMER9_CH4_IOF_OVAL     86
#define ADVANCED_TIMER9_CH4_IOF_IVAL     86
#define ADVANCED_TIMER9_CH4_HS_SEL       0

#define ADVANCED_TIMER9_BKIN_0_LS_GROUP     1
#define ADVANCED_TIMER9_BKIN_0_IOF_OVAL     87
#define ADVANCED_TIMER9_BKIN_0_IOF_IVAL     87
#define ADVANCED_TIMER9_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER9_BKIN2_0_LS_GROUP     1
#define ADVANCED_TIMER9_BKIN2_0_IOF_OVAL     88
#define ADVANCED_TIMER9_BKIN2_0_IOF_IVAL     88
#define ADVANCED_TIMER9_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER9_CH1N_LS_GROUP     1
#define ADVANCED_TIMER9_CH1N_IOF_OVAL     89
#define ADVANCED_TIMER9_CH1N_IOF_IVAL     89
#define ADVANCED_TIMER9_CH1N_HS_SEL       0

#define ADVANCED_TIMER9_CH2N_LS_GROUP     1
#define ADVANCED_TIMER9_CH2N_IOF_OVAL     90
#define ADVANCED_TIMER9_CH2N_IOF_IVAL     90
#define ADVANCED_TIMER9_CH2N_HS_SEL       0

#define ADVANCED_TIMER9_CH3N_LS_GROUP     1
#define ADVANCED_TIMER9_CH3N_IOF_OVAL     91
#define ADVANCED_TIMER9_CH3N_IOF_IVAL     91
#define ADVANCED_TIMER9_CH3N_HS_SEL       0

#define LGPIO0_4_LS_GROUP     1
#define LGPIO0_4_IOF_OVAL     92
#define LGPIO0_4_IOF_IVAL     92
#define LGPIO0_4_HS_SEL       0

#define LGPIO0_5_LS_GROUP     1
#define LGPIO0_5_IOF_OVAL     93
#define LGPIO0_5_IOF_IVAL     93
#define LGPIO0_5_HS_SEL       0

#define LGPIO0_6_LS_GROUP     1
#define LGPIO0_6_IOF_OVAL     94
#define LGPIO0_6_IOF_IVAL     94
#define LGPIO0_6_HS_SEL       0

#define LGPIO0_7_LS_GROUP     1
#define LGPIO0_7_IOF_OVAL     95
#define LGPIO0_7_IOF_IVAL     95
#define LGPIO0_7_HS_SEL       0

#define I2C2ICB0_SCL_LS_GROUP     1
#define I2C2ICB0_SCL_IOF_OVAL     96
#define I2C2ICB0_SCL_IOF_IVAL     96
#define I2C2ICB0_SCL_HS_SEL       0

#define I2C2ICB0_SDA_LS_GROUP     1
#define I2C2ICB0_SDA_IOF_OVAL     97
#define I2C2ICB0_SDA_IOF_IVAL     97
#define I2C2ICB0_SDA_HS_SEL       0

#define SPDIFRX0_IN2_LS_GROUP     1
#define SPDIFRX0_IN2_IOF_OVAL     98
#define SPDIFRX0_IN2_IOF_IVAL     98
#define SPDIFRX0_IN2_HS_SEL       0

#define SWPMI0_TX_LS_GROUP     1
#define SWPMI0_TX_IOF_OVAL     99
#define SWPMI0_TX_IOF_IVAL     99
#define SWPMI0_TX_HS_SEL       0

#define SWPMI0_SUSPEND_LS_GROUP     1
#define SWPMI0_SUSPEND_IOF_OVAL     100
#define SWPMI0_SUSPEND_IOF_IVAL     100
#define SWPMI0_SUSPEND_HS_SEL       0

#define SWPMI0_RX_LS_GROUP     1
#define SWPMI0_RX_IOF_OVAL     101
#define SWPMI0_RX_IOF_IVAL     101
#define SWPMI0_RX_HS_SEL       0

#define DFSDM0_CH2_DATIN_LS_GROUP     1
#define DFSDM0_CH2_DATIN_IOF_OVAL     102
#define DFSDM0_CH2_DATIN_IOF_IVAL     102
#define DFSDM0_CH2_DATIN_HS_SEL       0

#define DFSDM0_CH2_CKIN_LS_GROUP     1
#define DFSDM0_CH2_CKIN_IOF_OVAL     103
#define DFSDM0_CH2_CKIN_IOF_IVAL     103
#define DFSDM0_CH2_CKIN_HS_SEL       0

#define DFSDM0_CH3_DATIN_LS_GROUP     1
#define DFSDM0_CH3_DATIN_IOF_OVAL     104
#define DFSDM0_CH3_DATIN_IOF_IVAL     104
#define DFSDM0_CH3_DATIN_HS_SEL       0

#define DFSDM0_CH3_CKIN_LS_GROUP     1
#define DFSDM0_CH3_CKIN_IOF_OVAL     105
#define DFSDM0_CH3_CKIN_IOF_IVAL     105
#define DFSDM0_CH3_CKIN_HS_SEL       0

#define DFSDM0_EXTRG0_LS_GROUP     1
#define DFSDM0_EXTRG0_IOF_OVAL     106
#define DFSDM0_EXTRG0_IOF_IVAL     106
#define DFSDM0_EXTRG0_HS_SEL       0

#define COMP_COMP_OUT_2_LS_GROUP     2
#define COMP_COMP_OUT_2_IOF_OVAL     107
#define COMP_COMP_OUT_2_IOF_IVAL     107
#define COMP_COMP_OUT_2_HS_SEL       0

#define COMP_COMP_OUT_10_LS_GROUP     2
#define COMP_COMP_OUT_10_IOF_OVAL     108
#define COMP_COMP_OUT_10_IOF_IVAL     108
#define COMP_COMP_OUT_10_HS_SEL       0

#define USART3_RX_LS_GROUP     2
#define USART3_RX_IOF_OVAL     109
#define USART3_RX_IOF_IVAL     109
#define USART3_RX_HS_SEL       0

#define USART3_TX_LS_GROUP     2
#define USART3_TX_IOF_OVAL     110
#define USART3_TX_IOF_IVAL     110
#define USART3_TX_HS_SEL       0

#define USART3_SCLK_LS_GROUP     2
#define USART3_SCLK_IOF_OVAL     111
#define USART3_SCLK_IOF_IVAL     111
#define USART3_SCLK_HS_SEL       0

#define USART3_CTS_LS_GROUP     2
#define USART3_CTS_IOF_OVAL     112
#define USART3_CTS_IOF_IVAL     112
#define USART3_CTS_HS_SEL       0

#define USART3_RTS_LS_GROUP     2
#define USART3_RTS_IOF_OVAL     113
#define USART3_RTS_IOF_IVAL     113
#define USART3_RTS_HS_SEL       0

#define USART4_RX_LS_GROUP     2
#define USART4_RX_IOF_OVAL     114
#define USART4_RX_IOF_IVAL     114
#define USART4_RX_HS_SEL       0

#define USART4_TX_LS_GROUP     2
#define USART4_TX_IOF_OVAL     115
#define USART4_TX_IOF_IVAL     115
#define USART4_TX_HS_SEL       0

#define USART4_SCLK_LS_GROUP     2
#define USART4_SCLK_IOF_OVAL     116
#define USART4_SCLK_IOF_IVAL     116
#define USART4_SCLK_HS_SEL       0

#define USART4_CTS_LS_GROUP     2
#define USART4_CTS_IOF_OVAL     117
#define USART4_CTS_IOF_IVAL     117
#define USART4_CTS_HS_SEL       0

#define USART4_RTS_LS_GROUP     2
#define USART4_RTS_IOF_OVAL     118
#define USART4_RTS_IOF_IVAL     118
#define USART4_RTS_HS_SEL       0

#define I2C1_SCL_LS_GROUP     2
#define I2C1_SCL_IOF_OVAL     119
#define I2C1_SCL_IOF_IVAL     119
#define I2C1_SCL_HS_SEL       0

#define I2C1_SDA_LS_GROUP     2
#define I2C1_SDA_IOF_OVAL     120
#define I2C1_SDA_IOF_IVAL     120
#define I2C1_SDA_HS_SEL       0

#define I2C1_SMBALERT_LS_GROUP     2
#define I2C1_SMBALERT_IOF_OVAL     121
#define I2C1_SMBALERT_IOF_IVAL     121
#define I2C1_SMBALERT_HS_SEL       0

#define XKAN2_TX_LS_GROUP     2
#define XKAN2_TX_IOF_OVAL     122
#define XKAN2_TX_IOF_IVAL     122
#define XKAN2_TX_HS_SEL       0

#define XKAN2_RX_LS_GROUP     2
#define XKAN2_RX_IOF_OVAL     123
#define XKAN2_RX_IOF_IVAL     123
#define XKAN2_RX_HS_SEL       0

#define SAI0_S1_A_FS_LS_GROUP     2
#define SAI0_S1_A_FS_IOF_OVAL     124
#define SAI0_S1_A_FS_IOF_IVAL     124
#define SAI0_S1_A_FS_HS_SEL       0

#define SAI0_S1_A_SCK_LS_GROUP     2
#define SAI0_S1_A_SCK_IOF_OVAL     125
#define SAI0_S1_A_SCK_IOF_IVAL     125
#define SAI0_S1_A_SCK_HS_SEL       0

#define SAI0_S1_A_SD0_LS_GROUP     2
#define SAI0_S1_A_SD0_IOF_OVAL     126
#define SAI0_S1_A_SD0_IOF_IVAL     126
#define SAI0_S1_A_SD0_HS_SEL       0

#define SAI0_S1_A_SD1_LS_GROUP     2
#define SAI0_S1_A_SD1_IOF_OVAL     127
#define SAI0_S1_A_SD1_IOF_IVAL     127
#define SAI0_S1_A_SD1_HS_SEL       0

#define SAI0_S1_A_SD2_LS_GROUP     2
#define SAI0_S1_A_SD2_IOF_OVAL     128
#define SAI0_S1_A_SD2_IOF_IVAL     128
#define SAI0_S1_A_SD2_HS_SEL       0

#define SAI0_S1_A_SD3_LS_GROUP     2
#define SAI0_S1_A_SD3_IOF_OVAL     129
#define SAI0_S1_A_SD3_IOF_IVAL     129
#define SAI0_S1_A_SD3_HS_SEL       0

#define SAI0_S1_A_MCLK_LS_GROUP     2
#define SAI0_S1_A_MCLK_IOF_OVAL     130
#define SAI0_S1_A_MCLK_IOF_IVAL     130
#define SAI0_S1_A_MCLK_HS_SEL       0

#define SAI0_S2_A_SD1_LS_GROUP     2
#define SAI0_S2_A_SD1_IOF_OVAL     131
#define SAI0_S2_A_SD1_IOF_IVAL     131
#define SAI0_S2_A_SD1_HS_SEL       0

#define ADVANCED_TIMER2_ETR_0_LS_GROUP     2
#define ADVANCED_TIMER2_ETR_0_IOF_OVAL     132
#define ADVANCED_TIMER2_ETR_0_IOF_IVAL     132
#define ADVANCED_TIMER2_ETR_0_HS_SEL       0

#define ADVANCED_TIMER2_CH1_LS_GROUP     2
#define ADVANCED_TIMER2_CH1_IOF_OVAL     133
#define ADVANCED_TIMER2_CH1_IOF_IVAL     133
#define ADVANCED_TIMER2_CH1_HS_SEL       0

#define ADVANCED_TIMER2_CH2_LS_GROUP     2
#define ADVANCED_TIMER2_CH2_IOF_OVAL     134
#define ADVANCED_TIMER2_CH2_IOF_IVAL     134
#define ADVANCED_TIMER2_CH2_HS_SEL       0

#define ADVANCED_TIMER2_CH3_LS_GROUP     2
#define ADVANCED_TIMER2_CH3_IOF_OVAL     135
#define ADVANCED_TIMER2_CH3_IOF_IVAL     135
#define ADVANCED_TIMER2_CH3_HS_SEL       0

#define ADVANCED_TIMER2_CH4_LS_GROUP     2
#define ADVANCED_TIMER2_CH4_IOF_OVAL     136
#define ADVANCED_TIMER2_CH4_IOF_IVAL     136
#define ADVANCED_TIMER2_CH4_HS_SEL       0

#define ADVANCED_TIMER2_BKIN_0_LS_GROUP     2
#define ADVANCED_TIMER2_BKIN_0_IOF_OVAL     137
#define ADVANCED_TIMER2_BKIN_0_IOF_IVAL     137
#define ADVANCED_TIMER2_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER2_BKIN2_0_LS_GROUP     2
#define ADVANCED_TIMER2_BKIN2_0_IOF_OVAL     138
#define ADVANCED_TIMER2_BKIN2_0_IOF_IVAL     138
#define ADVANCED_TIMER2_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER2_CH1N_LS_GROUP     2
#define ADVANCED_TIMER2_CH1N_IOF_OVAL     139
#define ADVANCED_TIMER2_CH1N_IOF_IVAL     139
#define ADVANCED_TIMER2_CH1N_HS_SEL       0

#define ADVANCED_TIMER2_CH2N_LS_GROUP     2
#define ADVANCED_TIMER2_CH2N_IOF_OVAL     140
#define ADVANCED_TIMER2_CH2N_IOF_IVAL     140
#define ADVANCED_TIMER2_CH2N_HS_SEL       0

#define ADVANCED_TIMER2_CH3N_LS_GROUP     2
#define ADVANCED_TIMER2_CH3N_IOF_OVAL     141
#define ADVANCED_TIMER2_CH3N_IOF_IVAL     141
#define ADVANCED_TIMER2_CH3N_HS_SEL       0

#define ADVANCED_TIMER10_ETR_0_LS_GROUP     2
#define ADVANCED_TIMER10_ETR_0_IOF_OVAL     142
#define ADVANCED_TIMER10_ETR_0_IOF_IVAL     142
#define ADVANCED_TIMER10_ETR_0_HS_SEL       0

#define ADVANCED_TIMER10_CH1_LS_GROUP     2
#define ADVANCED_TIMER10_CH1_IOF_OVAL     143
#define ADVANCED_TIMER10_CH1_IOF_IVAL     143
#define ADVANCED_TIMER10_CH1_HS_SEL       0

#define ADVANCED_TIMER10_CH2_LS_GROUP     2
#define ADVANCED_TIMER10_CH2_IOF_OVAL     144
#define ADVANCED_TIMER10_CH2_IOF_IVAL     144
#define ADVANCED_TIMER10_CH2_HS_SEL       0

#define ADVANCED_TIMER10_CH3_LS_GROUP     2
#define ADVANCED_TIMER10_CH3_IOF_OVAL     145
#define ADVANCED_TIMER10_CH3_IOF_IVAL     145
#define ADVANCED_TIMER10_CH3_HS_SEL       0

#define ADVANCED_TIMER10_CH4_LS_GROUP     2
#define ADVANCED_TIMER10_CH4_IOF_OVAL     146
#define ADVANCED_TIMER10_CH4_IOF_IVAL     146
#define ADVANCED_TIMER10_CH4_HS_SEL       0

#define ADVANCED_TIMER10_BKIN_0_LS_GROUP     2
#define ADVANCED_TIMER10_BKIN_0_IOF_OVAL     147
#define ADVANCED_TIMER10_BKIN_0_IOF_IVAL     147
#define ADVANCED_TIMER10_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER10_BKIN2_0_LS_GROUP     2
#define ADVANCED_TIMER10_BKIN2_0_IOF_OVAL     148
#define ADVANCED_TIMER10_BKIN2_0_IOF_IVAL     148
#define ADVANCED_TIMER10_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER10_CH1N_LS_GROUP     2
#define ADVANCED_TIMER10_CH1N_IOF_OVAL     149
#define ADVANCED_TIMER10_CH1N_IOF_IVAL     149
#define ADVANCED_TIMER10_CH1N_HS_SEL       0

#define ADVANCED_TIMER10_CH2N_LS_GROUP     2
#define ADVANCED_TIMER10_CH2N_IOF_OVAL     150
#define ADVANCED_TIMER10_CH2N_IOF_IVAL     150
#define ADVANCED_TIMER10_CH2N_HS_SEL       0

#define ADVANCED_TIMER10_CH3N_LS_GROUP     2
#define ADVANCED_TIMER10_CH3N_IOF_OVAL     151
#define ADVANCED_TIMER10_CH3N_IOF_IVAL     151
#define ADVANCED_TIMER10_CH3N_HS_SEL       0

#define LGPIO0_8_LS_GROUP     2
#define LGPIO0_8_IOF_OVAL     152
#define LGPIO0_8_IOF_IVAL     152
#define LGPIO0_8_HS_SEL       0

#define LGPIO0_9_LS_GROUP     2
#define LGPIO0_9_IOF_OVAL     153
#define LGPIO0_9_IOF_IVAL     153
#define LGPIO0_9_HS_SEL       0

#define LGPIO0_10_LS_GROUP     2
#define LGPIO0_10_IOF_OVAL     154
#define LGPIO0_10_IOF_IVAL     154
#define LGPIO0_10_HS_SEL       0

#define LGPIO0_11_LS_GROUP     2
#define LGPIO0_11_IOF_OVAL     155
#define LGPIO0_11_IOF_IVAL     155
#define LGPIO0_11_HS_SEL       0

#define SPDIFRX0_IN3_LS_GROUP     2
#define SPDIFRX0_IN3_IOF_OVAL     156
#define SPDIFRX0_IN3_IOF_IVAL     156
#define SPDIFRX0_IN3_HS_SEL       0

#define DFSDM0_CKOUT_LS_GROUP     2
#define DFSDM0_CKOUT_IOF_OVAL     157
#define DFSDM0_CKOUT_IOF_IVAL     157
#define DFSDM0_CKOUT_HS_SEL       0

#define DFSDM0_CH4_DATIN_LS_GROUP     2
#define DFSDM0_CH4_DATIN_IOF_OVAL     158
#define DFSDM0_CH4_DATIN_IOF_IVAL     158
#define DFSDM0_CH4_DATIN_HS_SEL       0

#define DFSDM0_CH4_CKIN_LS_GROUP     2
#define DFSDM0_CH4_CKIN_IOF_OVAL     159
#define DFSDM0_CH4_CKIN_IOF_IVAL     159
#define DFSDM0_CH4_CKIN_HS_SEL       0

#define DFSDM0_CH5_DATIN_LS_GROUP     2
#define DFSDM0_CH5_DATIN_IOF_OVAL     160
#define DFSDM0_CH5_DATIN_IOF_IVAL     160
#define DFSDM0_CH5_DATIN_HS_SEL       0

#define DFSDM0_CH5_CKIN_LS_GROUP     2
#define DFSDM0_CH5_CKIN_IOF_OVAL     161
#define DFSDM0_CH5_CKIN_IOF_IVAL     161
#define DFSDM0_CH5_CKIN_HS_SEL       0

#define DFSDM0_EXTRG1_LS_GROUP     2
#define DFSDM0_EXTRG1_IOF_OVAL     162
#define DFSDM0_EXTRG1_IOF_IVAL     162
#define DFSDM0_EXTRG1_HS_SEL       0

#define COMP_COMP_OUT_3_LS_GROUP     3
#define COMP_COMP_OUT_3_IOF_OVAL     163
#define COMP_COMP_OUT_3_IOF_IVAL     163
#define COMP_COMP_OUT_3_HS_SEL       0

#define USART5_RX_LS_GROUP     3
#define USART5_RX_IOF_OVAL     164
#define USART5_RX_IOF_IVAL     164
#define USART5_RX_HS_SEL       0

#define USART5_TX_LS_GROUP     3
#define USART5_TX_IOF_OVAL     165
#define USART5_TX_IOF_IVAL     165
#define USART5_TX_HS_SEL       0

#define USART5_SCLK_LS_GROUP     3
#define USART5_SCLK_IOF_OVAL     166
#define USART5_SCLK_IOF_IVAL     166
#define USART5_SCLK_HS_SEL       0

#define USART5_RTS_LS_GROUP     3
#define USART5_RTS_IOF_OVAL     167
#define USART5_RTS_IOF_IVAL     167
#define USART5_RTS_HS_SEL       0

#define USART6_RX_LS_GROUP     3
#define USART6_RX_IOF_OVAL     168
#define USART6_RX_IOF_IVAL     168
#define USART6_RX_HS_SEL       0

#define USART6_TX_LS_GROUP     3
#define USART6_TX_IOF_OVAL     169
#define USART6_TX_IOF_IVAL     169
#define USART6_TX_HS_SEL       0

#define USART6_SCLK_LS_GROUP     3
#define USART6_SCLK_IOF_OVAL     170
#define USART6_SCLK_IOF_IVAL     170
#define USART6_SCLK_HS_SEL       0

#define USART6_CTS_LS_GROUP     3
#define USART6_CTS_IOF_OVAL     171
#define USART6_CTS_IOF_IVAL     171
#define USART6_CTS_HS_SEL       0

#define USART6_RTS_LS_GROUP     3
#define USART6_RTS_IOF_OVAL     172
#define USART6_RTS_IOF_IVAL     172
#define USART6_RTS_HS_SEL       0

#define I2C2_SCL_LS_GROUP     3
#define I2C2_SCL_IOF_OVAL     173
#define I2C2_SCL_IOF_IVAL     173
#define I2C2_SCL_HS_SEL       0

#define I2C2_SDA_LS_GROUP     3
#define I2C2_SDA_IOF_OVAL     174
#define I2C2_SDA_IOF_IVAL     174
#define I2C2_SDA_HS_SEL       0

#define I2C2_SMBALERT_LS_GROUP     3
#define I2C2_SMBALERT_IOF_OVAL     175
#define I2C2_SMBALERT_IOF_IVAL     175
#define I2C2_SMBALERT_HS_SEL       0

#define QSPI3_SCK_LS_GROUP     3
#define QSPI3_SCK_IOF_OVAL     176
#define QSPI3_SCK_IOF_IVAL     176
#define QSPI3_SCK_HS_SEL       0

#define QSPI3_CS_0_LS_GROUP     3
#define QSPI3_CS_0_IOF_OVAL     177
#define QSPI3_CS_0_IOF_IVAL     177
#define QSPI3_CS_0_HS_SEL       0

#define QSPI3_DQ_0_LS_GROUP     3
#define QSPI3_DQ_0_IOF_OVAL     178
#define QSPI3_DQ_0_IOF_IVAL     178
#define QSPI3_DQ_0_HS_SEL       0

#define QSPI3_DQ_1_LS_GROUP     3
#define QSPI3_DQ_1_IOF_OVAL     179
#define QSPI3_DQ_1_IOF_IVAL     179
#define QSPI3_DQ_1_HS_SEL       0

#define QSPI3_DQ_2_LS_GROUP     3
#define QSPI3_DQ_2_IOF_OVAL     180
#define QSPI3_DQ_2_IOF_IVAL     180
#define QSPI3_DQ_2_HS_SEL       0

#define QSPI3_DQ_3_LS_GROUP     3
#define QSPI3_DQ_3_IOF_OVAL     181
#define QSPI3_DQ_3_IOF_IVAL     181
#define QSPI3_DQ_3_HS_SEL       0

#define SAI0_S1_B_FS_LS_GROUP     3
#define SAI0_S1_B_FS_IOF_OVAL     182
#define SAI0_S1_B_FS_IOF_IVAL     182
#define SAI0_S1_B_FS_HS_SEL       0

#define SAI0_S1_B_SCK_LS_GROUP     3
#define SAI0_S1_B_SCK_IOF_OVAL     183
#define SAI0_S1_B_SCK_IOF_IVAL     183
#define SAI0_S1_B_SCK_HS_SEL       0

#define SAI0_S1_B_SD0_LS_GROUP     3
#define SAI0_S1_B_SD0_IOF_OVAL     184
#define SAI0_S1_B_SD0_IOF_IVAL     184
#define SAI0_S1_B_SD0_HS_SEL       0

#define SAI0_S1_B_SD1_LS_GROUP     3
#define SAI0_S1_B_SD1_IOF_OVAL     185
#define SAI0_S1_B_SD1_IOF_IVAL     185
#define SAI0_S1_B_SD1_HS_SEL       0

#define SAI0_S1_B_SD2_LS_GROUP     3
#define SAI0_S1_B_SD2_IOF_OVAL     186
#define SAI0_S1_B_SD2_IOF_IVAL     186
#define SAI0_S1_B_SD2_HS_SEL       0

#define SAI0_S1_B_SD3_LS_GROUP     3
#define SAI0_S1_B_SD3_IOF_OVAL     187
#define SAI0_S1_B_SD3_IOF_IVAL     187
#define SAI0_S1_B_SD3_HS_SEL       0

#define SAI0_S1_B_MCLK_LS_GROUP     3
#define SAI0_S1_B_MCLK_IOF_OVAL     188
#define SAI0_S1_B_MCLK_IOF_IVAL     188
#define SAI0_S1_B_MCLK_HS_SEL       0

#define ADVANCED_TIMER3_ETR_0_LS_GROUP     3
#define ADVANCED_TIMER3_ETR_0_IOF_OVAL     189
#define ADVANCED_TIMER3_ETR_0_IOF_IVAL     189
#define ADVANCED_TIMER3_ETR_0_HS_SEL       0

#define ADVANCED_TIMER3_CH1_LS_GROUP     3
#define ADVANCED_TIMER3_CH1_IOF_OVAL     190
#define ADVANCED_TIMER3_CH1_IOF_IVAL     190
#define ADVANCED_TIMER3_CH1_HS_SEL       0

#define ADVANCED_TIMER3_CH2_LS_GROUP     3
#define ADVANCED_TIMER3_CH2_IOF_OVAL     191
#define ADVANCED_TIMER3_CH2_IOF_IVAL     191
#define ADVANCED_TIMER3_CH2_HS_SEL       0

#define ADVANCED_TIMER3_CH3_LS_GROUP     3
#define ADVANCED_TIMER3_CH3_IOF_OVAL     192
#define ADVANCED_TIMER3_CH3_IOF_IVAL     192
#define ADVANCED_TIMER3_CH3_HS_SEL       0

#define ADVANCED_TIMER3_CH4_LS_GROUP     3
#define ADVANCED_TIMER3_CH4_IOF_OVAL     193
#define ADVANCED_TIMER3_CH4_IOF_IVAL     193
#define ADVANCED_TIMER3_CH4_HS_SEL       0

#define ADVANCED_TIMER3_BKIN_0_LS_GROUP     3
#define ADVANCED_TIMER3_BKIN_0_IOF_OVAL     194
#define ADVANCED_TIMER3_BKIN_0_IOF_IVAL     194
#define ADVANCED_TIMER3_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER3_BKIN2_0_LS_GROUP     3
#define ADVANCED_TIMER3_BKIN2_0_IOF_OVAL     195
#define ADVANCED_TIMER3_BKIN2_0_IOF_IVAL     195
#define ADVANCED_TIMER3_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER3_CH1N_LS_GROUP     3
#define ADVANCED_TIMER3_CH1N_IOF_OVAL     196
#define ADVANCED_TIMER3_CH1N_IOF_IVAL     196
#define ADVANCED_TIMER3_CH1N_HS_SEL       0

#define ADVANCED_TIMER3_CH2N_LS_GROUP     3
#define ADVANCED_TIMER3_CH2N_IOF_OVAL     197
#define ADVANCED_TIMER3_CH2N_IOF_IVAL     197
#define ADVANCED_TIMER3_CH2N_HS_SEL       0

#define ADVANCED_TIMER3_CH3N_LS_GROUP     3
#define ADVANCED_TIMER3_CH3N_IOF_OVAL     198
#define ADVANCED_TIMER3_CH3N_IOF_IVAL     198
#define ADVANCED_TIMER3_CH3N_HS_SEL       0

#define ADVANCED_TIMER11_ETR_0_LS_GROUP     3
#define ADVANCED_TIMER11_ETR_0_IOF_OVAL     199
#define ADVANCED_TIMER11_ETR_0_IOF_IVAL     199
#define ADVANCED_TIMER11_ETR_0_HS_SEL       0

#define ADVANCED_TIMER11_CH1_LS_GROUP     3
#define ADVANCED_TIMER11_CH1_IOF_OVAL     200
#define ADVANCED_TIMER11_CH1_IOF_IVAL     200
#define ADVANCED_TIMER11_CH1_HS_SEL       0

#define ADVANCED_TIMER11_CH2_LS_GROUP     3
#define ADVANCED_TIMER11_CH2_IOF_OVAL     201
#define ADVANCED_TIMER11_CH2_IOF_IVAL     201
#define ADVANCED_TIMER11_CH2_HS_SEL       0

#define ADVANCED_TIMER11_CH3_LS_GROUP     3
#define ADVANCED_TIMER11_CH3_IOF_OVAL     202
#define ADVANCED_TIMER11_CH3_IOF_IVAL     202
#define ADVANCED_TIMER11_CH3_HS_SEL       0

#define ADVANCED_TIMER11_CH4_LS_GROUP     3
#define ADVANCED_TIMER11_CH4_IOF_OVAL     203
#define ADVANCED_TIMER11_CH4_IOF_IVAL     203
#define ADVANCED_TIMER11_CH4_HS_SEL       0

#define ADVANCED_TIMER11_BKIN_0_LS_GROUP     3
#define ADVANCED_TIMER11_BKIN_0_IOF_OVAL     204
#define ADVANCED_TIMER11_BKIN_0_IOF_IVAL     204
#define ADVANCED_TIMER11_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER11_BKIN2_0_LS_GROUP     3
#define ADVANCED_TIMER11_BKIN2_0_IOF_OVAL     205
#define ADVANCED_TIMER11_BKIN2_0_IOF_IVAL     205
#define ADVANCED_TIMER11_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER11_CH1N_LS_GROUP     3
#define ADVANCED_TIMER11_CH1N_IOF_OVAL     206
#define ADVANCED_TIMER11_CH1N_IOF_IVAL     206
#define ADVANCED_TIMER11_CH1N_HS_SEL       0

#define ADVANCED_TIMER11_CH2N_LS_GROUP     3
#define ADVANCED_TIMER11_CH2N_IOF_OVAL     207
#define ADVANCED_TIMER11_CH2N_IOF_IVAL     207
#define ADVANCED_TIMER11_CH2N_HS_SEL       0

#define ADVANCED_TIMER11_CH3N_LS_GROUP     3
#define ADVANCED_TIMER11_CH3N_IOF_OVAL     208
#define ADVANCED_TIMER11_CH3N_IOF_IVAL     208
#define ADVANCED_TIMER11_CH3N_HS_SEL       0

#define LGPIO0_12_LS_GROUP     3
#define LGPIO0_12_IOF_OVAL     209
#define LGPIO0_12_IOF_IVAL     209
#define LGPIO0_12_HS_SEL       0

#define LGPIO0_13_LS_GROUP     3
#define LGPIO0_13_IOF_OVAL     210
#define LGPIO0_13_IOF_IVAL     210
#define LGPIO0_13_HS_SEL       0

#define LGPIO0_14_LS_GROUP     3
#define LGPIO0_14_IOF_OVAL     211
#define LGPIO0_14_IOF_IVAL     211
#define LGPIO0_14_HS_SEL       0

#define LGPIO0_15_LS_GROUP     3
#define LGPIO0_15_IOF_OVAL     212
#define LGPIO0_15_IOF_IVAL     212
#define LGPIO0_15_HS_SEL       0

#define SPDIFRX0_IN4_LS_GROUP     3
#define SPDIFRX0_IN4_IOF_OVAL     213
#define SPDIFRX0_IN4_IOF_IVAL     213
#define SPDIFRX0_IN4_HS_SEL       0

#define DFSDM0_CH6_DATIN_LS_GROUP     3
#define DFSDM0_CH6_DATIN_IOF_OVAL     214
#define DFSDM0_CH6_DATIN_IOF_IVAL     214
#define DFSDM0_CH6_DATIN_HS_SEL       0

#define DFSDM0_CH6_CKIN_LS_GROUP     3
#define DFSDM0_CH6_CKIN_IOF_OVAL     215
#define DFSDM0_CH6_CKIN_IOF_IVAL     215
#define DFSDM0_CH6_CKIN_HS_SEL       0

#define DFSDM0_CH7_DATIN_LS_GROUP     3
#define DFSDM0_CH7_DATIN_IOF_OVAL     216
#define DFSDM0_CH7_DATIN_IOF_IVAL     216
#define DFSDM0_CH7_DATIN_HS_SEL       0

#define DFSDM0_CH7_CKIN_LS_GROUP     3
#define DFSDM0_CH7_CKIN_IOF_OVAL     217
#define DFSDM0_CH7_CKIN_IOF_IVAL     217
#define DFSDM0_CH7_CKIN_HS_SEL       0

#define COMP_COMP_OUT_4_LS_GROUP     4
#define COMP_COMP_OUT_4_IOF_OVAL     218
#define COMP_COMP_OUT_4_IOF_IVAL     218
#define COMP_COMP_OUT_4_HS_SEL       0

#define USART7_RX_LS_GROUP     4
#define USART7_RX_IOF_OVAL     219
#define USART7_RX_IOF_IVAL     219
#define USART7_RX_HS_SEL       0

#define USART7_TX_LS_GROUP     4
#define USART7_TX_IOF_OVAL     220
#define USART7_TX_IOF_IVAL     220
#define USART7_TX_HS_SEL       0

#define USART7_SCLK_LS_GROUP     4
#define USART7_SCLK_IOF_OVAL     221
#define USART7_SCLK_IOF_IVAL     221
#define USART7_SCLK_HS_SEL       0

#define USART7_CTS_LS_GROUP     4
#define USART7_CTS_IOF_OVAL     222
#define USART7_CTS_IOF_IVAL     222
#define USART7_CTS_HS_SEL       0

#define USART7_RTS_LS_GROUP     4
#define USART7_RTS_IOF_OVAL     223
#define USART7_RTS_IOF_IVAL     223
#define USART7_RTS_HS_SEL       0

#define USART8_RX_LS_GROUP     4
#define USART8_RX_IOF_OVAL     224
#define USART8_RX_IOF_IVAL     224
#define USART8_RX_HS_SEL       0

#define USART8_TX_LS_GROUP     4
#define USART8_TX_IOF_OVAL     225
#define USART8_TX_IOF_IVAL     225
#define USART8_TX_HS_SEL       0

#define USART8_SCLK_LS_GROUP     4
#define USART8_SCLK_IOF_OVAL     226
#define USART8_SCLK_IOF_IVAL     226
#define USART8_SCLK_HS_SEL       0

#define USART8_CTS_LS_GROUP     4
#define USART8_CTS_IOF_OVAL     227
#define USART8_CTS_IOF_IVAL     227
#define USART8_CTS_HS_SEL       0

#define USART8_RTS_LS_GROUP     4
#define USART8_RTS_IOF_OVAL     228
#define USART8_RTS_IOF_IVAL     228
#define USART8_RTS_HS_SEL       0

#define I2C3_SCL_LS_GROUP     4
#define I2C3_SCL_IOF_OVAL     229
#define I2C3_SCL_IOF_IVAL     229
#define I2C3_SCL_HS_SEL       0

#define I2C3_SDA_LS_GROUP     4
#define I2C3_SDA_IOF_OVAL     230
#define I2C3_SDA_IOF_IVAL     230
#define I2C3_SDA_HS_SEL       0

#define I2C3_SMBALERT_LS_GROUP     4
#define I2C3_SMBALERT_IOF_OVAL     231
#define I2C3_SMBALERT_IOF_IVAL     231
#define I2C3_SMBALERT_HS_SEL       0

#define QSPI4_SCK_LS_GROUP     4
#define QSPI4_SCK_IOF_OVAL     232
#define QSPI4_SCK_IOF_IVAL     232
#define QSPI4_SCK_HS_SEL       0

#define QSPI4_CS_0_LS_GROUP     4
#define QSPI4_CS_0_IOF_OVAL     233
#define QSPI4_CS_0_IOF_IVAL     233
#define QSPI4_CS_0_HS_SEL       0

#define QSPI4_DQ_0_LS_GROUP     4
#define QSPI4_DQ_0_IOF_OVAL     234
#define QSPI4_DQ_0_IOF_IVAL     234
#define QSPI4_DQ_0_HS_SEL       0

#define QSPI4_DQ_1_LS_GROUP     4
#define QSPI4_DQ_1_IOF_OVAL     235
#define QSPI4_DQ_1_IOF_IVAL     235
#define QSPI4_DQ_1_HS_SEL       0

#define QSPI4_DQ_2_LS_GROUP     4
#define QSPI4_DQ_2_IOF_OVAL     236
#define QSPI4_DQ_2_IOF_IVAL     236
#define QSPI4_DQ_2_HS_SEL       0

#define QSPI4_DQ_3_LS_GROUP     4
#define QSPI4_DQ_3_IOF_OVAL     237
#define QSPI4_DQ_3_IOF_IVAL     237
#define QSPI4_DQ_3_HS_SEL       0

#define SAI0_S2_A_FS_LS_GROUP     4
#define SAI0_S2_A_FS_IOF_OVAL     238
#define SAI0_S2_A_FS_IOF_IVAL     238
#define SAI0_S2_A_FS_HS_SEL       0

#define SAI0_S2_A_SCK_LS_GROUP     4
#define SAI0_S2_A_SCK_IOF_OVAL     239
#define SAI0_S2_A_SCK_IOF_IVAL     239
#define SAI0_S2_A_SCK_HS_SEL       0

#define SAI0_S2_A_SD0_LS_GROUP     4
#define SAI0_S2_A_SD0_IOF_OVAL     240
#define SAI0_S2_A_SD0_IOF_IVAL     240
#define SAI0_S2_A_SD0_HS_SEL       0

#define SAI0_S2_A_SD2_LS_GROUP     4
#define SAI0_S2_A_SD2_IOF_OVAL     241
#define SAI0_S2_A_SD2_IOF_IVAL     241
#define SAI0_S2_A_SD2_HS_SEL       0

#define SAI0_S2_A_SD3_LS_GROUP     4
#define SAI0_S2_A_SD3_IOF_OVAL     242
#define SAI0_S2_A_SD3_IOF_IVAL     242
#define SAI0_S2_A_SD3_HS_SEL       0

#define SAI0_S2_A_MCLK_LS_GROUP     4
#define SAI0_S2_A_MCLK_IOF_OVAL     243
#define SAI0_S2_A_MCLK_IOF_IVAL     243
#define SAI0_S2_A_MCLK_HS_SEL       0

#define ADVANCED_TIMER4_ETR_0_LS_GROUP     4
#define ADVANCED_TIMER4_ETR_0_IOF_OVAL     244
#define ADVANCED_TIMER4_ETR_0_IOF_IVAL     244
#define ADVANCED_TIMER4_ETR_0_HS_SEL       0

#define ADVANCED_TIMER4_CH1_LS_GROUP     4
#define ADVANCED_TIMER4_CH1_IOF_OVAL     245
#define ADVANCED_TIMER4_CH1_IOF_IVAL     245
#define ADVANCED_TIMER4_CH1_HS_SEL       0

#define ADVANCED_TIMER4_CH2_LS_GROUP     4
#define ADVANCED_TIMER4_CH2_IOF_OVAL     246
#define ADVANCED_TIMER4_CH2_IOF_IVAL     246
#define ADVANCED_TIMER4_CH2_HS_SEL       0

#define ADVANCED_TIMER4_CH3_LS_GROUP     4
#define ADVANCED_TIMER4_CH3_IOF_OVAL     247
#define ADVANCED_TIMER4_CH3_IOF_IVAL     247
#define ADVANCED_TIMER4_CH3_HS_SEL       0

#define ADVANCED_TIMER4_CH4_LS_GROUP     4
#define ADVANCED_TIMER4_CH4_IOF_OVAL     248
#define ADVANCED_TIMER4_CH4_IOF_IVAL     248
#define ADVANCED_TIMER4_CH4_HS_SEL       0

#define ADVANCED_TIMER4_BKIN_0_LS_GROUP     4
#define ADVANCED_TIMER4_BKIN_0_IOF_OVAL     249
#define ADVANCED_TIMER4_BKIN_0_IOF_IVAL     249
#define ADVANCED_TIMER4_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER4_BKIN2_0_LS_GROUP     4
#define ADVANCED_TIMER4_BKIN2_0_IOF_OVAL     250
#define ADVANCED_TIMER4_BKIN2_0_IOF_IVAL     250
#define ADVANCED_TIMER4_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER4_CH1N_LS_GROUP     4
#define ADVANCED_TIMER4_CH1N_IOF_OVAL     251
#define ADVANCED_TIMER4_CH1N_IOF_IVAL     251
#define ADVANCED_TIMER4_CH1N_HS_SEL       0

#define ADVANCED_TIMER4_CH2N_LS_GROUP     4
#define ADVANCED_TIMER4_CH2N_IOF_OVAL     252
#define ADVANCED_TIMER4_CH2N_IOF_IVAL     252
#define ADVANCED_TIMER4_CH2N_HS_SEL       0

#define ADVANCED_TIMER4_CH3N_LS_GROUP     4
#define ADVANCED_TIMER4_CH3N_IOF_OVAL     253
#define ADVANCED_TIMER4_CH3N_IOF_IVAL     253
#define ADVANCED_TIMER4_CH3N_HS_SEL       0

#define ADVANCED_TIMER12_ETR_0_LS_GROUP     4
#define ADVANCED_TIMER12_ETR_0_IOF_OVAL     254
#define ADVANCED_TIMER12_ETR_0_IOF_IVAL     254
#define ADVANCED_TIMER12_ETR_0_HS_SEL       0

#define ADVANCED_TIMER12_CH1_LS_GROUP     4
#define ADVANCED_TIMER12_CH1_IOF_OVAL     255
#define ADVANCED_TIMER12_CH1_IOF_IVAL     255
#define ADVANCED_TIMER12_CH1_HS_SEL       0

#define ADVANCED_TIMER12_CH2_LS_GROUP     4
#define ADVANCED_TIMER12_CH2_IOF_OVAL     256
#define ADVANCED_TIMER12_CH2_IOF_IVAL     256
#define ADVANCED_TIMER12_CH2_HS_SEL       0

#define ADVANCED_TIMER12_CH3_LS_GROUP     4
#define ADVANCED_TIMER12_CH3_IOF_OVAL     257
#define ADVANCED_TIMER12_CH3_IOF_IVAL     257
#define ADVANCED_TIMER12_CH3_HS_SEL       0

#define ADVANCED_TIMER12_CH4_LS_GROUP     4
#define ADVANCED_TIMER12_CH4_IOF_OVAL     258
#define ADVANCED_TIMER12_CH4_IOF_IVAL     258
#define ADVANCED_TIMER12_CH4_HS_SEL       0

#define ADVANCED_TIMER12_BKIN_0_LS_GROUP     4
#define ADVANCED_TIMER12_BKIN_0_IOF_OVAL     259
#define ADVANCED_TIMER12_BKIN_0_IOF_IVAL     259
#define ADVANCED_TIMER12_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER12_BKIN2_0_LS_GROUP     4
#define ADVANCED_TIMER12_BKIN2_0_IOF_OVAL     260
#define ADVANCED_TIMER12_BKIN2_0_IOF_IVAL     260
#define ADVANCED_TIMER12_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER12_CH1N_LS_GROUP     4
#define ADVANCED_TIMER12_CH1N_IOF_OVAL     261
#define ADVANCED_TIMER12_CH1N_IOF_IVAL     261
#define ADVANCED_TIMER12_CH1N_HS_SEL       0

#define ADVANCED_TIMER12_CH2N_LS_GROUP     4
#define ADVANCED_TIMER12_CH2N_IOF_OVAL     262
#define ADVANCED_TIMER12_CH2N_IOF_IVAL     262
#define ADVANCED_TIMER12_CH2N_HS_SEL       0

#define ADVANCED_TIMER12_CH3N_LS_GROUP     4
#define ADVANCED_TIMER12_CH3N_IOF_OVAL     263
#define ADVANCED_TIMER12_CH3N_IOF_IVAL     263
#define ADVANCED_TIMER12_CH3N_HS_SEL       0

#define LGPIO0_16_LS_GROUP     4
#define LGPIO0_16_IOF_OVAL     264
#define LGPIO0_16_IOF_IVAL     264
#define LGPIO0_16_HS_SEL       0

#define LGPIO0_17_LS_GROUP     4
#define LGPIO0_17_IOF_OVAL     265
#define LGPIO0_17_IOF_IVAL     265
#define LGPIO0_17_HS_SEL       0

#define LGPIO0_18_LS_GROUP     4
#define LGPIO0_18_IOF_OVAL     266
#define LGPIO0_18_IOF_IVAL     266
#define LGPIO0_18_HS_SEL       0

#define LGPIO0_19_LS_GROUP     4
#define LGPIO0_19_IOF_OVAL     267
#define LGPIO0_19_IOF_IVAL     267
#define LGPIO0_19_HS_SEL       0

#define COMP_COMP_OUT_5_LS_GROUP     5
#define COMP_COMP_OUT_5_IOF_OVAL     268
#define COMP_COMP_OUT_5_IOF_IVAL     268
#define COMP_COMP_OUT_5_HS_SEL       0

#define USART5_CTS_LS_GROUP     5
#define USART5_CTS_IOF_OVAL     269
#define USART5_CTS_IOF_IVAL     269
#define USART5_CTS_HS_SEL       0

#define USART9_RX_LS_GROUP     5
#define USART9_RX_IOF_OVAL     270
#define USART9_RX_IOF_IVAL     270
#define USART9_RX_HS_SEL       0

#define USART9_TX_LS_GROUP     5
#define USART9_TX_IOF_OVAL     271
#define USART9_TX_IOF_IVAL     271
#define USART9_TX_HS_SEL       0

#define USART9_SCLK_LS_GROUP     5
#define USART9_SCLK_IOF_OVAL     272
#define USART9_SCLK_IOF_IVAL     272
#define USART9_SCLK_HS_SEL       0

#define USART9_CTS_LS_GROUP     5
#define USART9_CTS_IOF_OVAL     273
#define USART9_CTS_IOF_IVAL     273
#define USART9_CTS_HS_SEL       0

#define USART9_RTS_LS_GROUP     5
#define USART9_RTS_IOF_OVAL     274
#define USART9_RTS_IOF_IVAL     274
#define USART9_RTS_HS_SEL       0

#define USART10_RX_LS_GROUP     5
#define USART10_RX_IOF_OVAL     275
#define USART10_RX_IOF_IVAL     275
#define USART10_RX_HS_SEL       0

#define USART10_TX_LS_GROUP     5
#define USART10_TX_IOF_OVAL     276
#define USART10_TX_IOF_IVAL     276
#define USART10_TX_HS_SEL       0

#define USART10_SCLK_LS_GROUP     5
#define USART10_SCLK_IOF_OVAL     277
#define USART10_SCLK_IOF_IVAL     277
#define USART10_SCLK_HS_SEL       0

#define USART10_CTS_LS_GROUP     5
#define USART10_CTS_IOF_OVAL     278
#define USART10_CTS_IOF_IVAL     278
#define USART10_CTS_HS_SEL       0

#define USART10_RTS_LS_GROUP     5
#define USART10_RTS_IOF_OVAL     279
#define USART10_RTS_IOF_IVAL     279
#define USART10_RTS_HS_SEL       0

#define QSPI5_SCK_LS_GROUP     5
#define QSPI5_SCK_IOF_OVAL     280
#define QSPI5_SCK_IOF_IVAL     280
#define QSPI5_SCK_HS_SEL       0

#define QSPI5_CS_0_LS_GROUP     5
#define QSPI5_CS_0_IOF_OVAL     281
#define QSPI5_CS_0_IOF_IVAL     281
#define QSPI5_CS_0_HS_SEL       0

#define QSPI5_DQ_0_LS_GROUP     5
#define QSPI5_DQ_0_IOF_OVAL     282
#define QSPI5_DQ_0_IOF_IVAL     282
#define QSPI5_DQ_0_HS_SEL       0

#define QSPI5_DQ_1_LS_GROUP     5
#define QSPI5_DQ_1_IOF_OVAL     283
#define QSPI5_DQ_1_IOF_IVAL     283
#define QSPI5_DQ_1_HS_SEL       0

#define QSPI5_DQ_2_LS_GROUP     5
#define QSPI5_DQ_2_IOF_OVAL     284
#define QSPI5_DQ_2_IOF_IVAL     284
#define QSPI5_DQ_2_HS_SEL       0

#define QSPI5_DQ_3_LS_GROUP     5
#define QSPI5_DQ_3_IOF_OVAL     285
#define QSPI5_DQ_3_IOF_IVAL     285
#define QSPI5_DQ_3_HS_SEL       0

#define SAI0_S2_B_FS_LS_GROUP     5
#define SAI0_S2_B_FS_IOF_OVAL     286
#define SAI0_S2_B_FS_IOF_IVAL     286
#define SAI0_S2_B_FS_HS_SEL       0

#define SAI0_S2_B_SCK_LS_GROUP     5
#define SAI0_S2_B_SCK_IOF_OVAL     287
#define SAI0_S2_B_SCK_IOF_IVAL     287
#define SAI0_S2_B_SCK_HS_SEL       0

#define SAI0_S2_B_SD0_LS_GROUP     5
#define SAI0_S2_B_SD0_IOF_OVAL     288
#define SAI0_S2_B_SD0_IOF_IVAL     288
#define SAI0_S2_B_SD0_HS_SEL       0

#define SAI0_S2_B_SD1_LS_GROUP     5
#define SAI0_S2_B_SD1_IOF_OVAL     289
#define SAI0_S2_B_SD1_IOF_IVAL     289
#define SAI0_S2_B_SD1_HS_SEL       0

#define SAI0_S2_B_SD2_LS_GROUP     5
#define SAI0_S2_B_SD2_IOF_OVAL     290
#define SAI0_S2_B_SD2_IOF_IVAL     290
#define SAI0_S2_B_SD2_HS_SEL       0

#define SAI0_S2_B_SD3_LS_GROUP     5
#define SAI0_S2_B_SD3_IOF_OVAL     291
#define SAI0_S2_B_SD3_IOF_IVAL     291
#define SAI0_S2_B_SD3_HS_SEL       0

#define SAI0_S2_B_MCLK_LS_GROUP     5
#define SAI0_S2_B_MCLK_IOF_OVAL     292
#define SAI0_S2_B_MCLK_IOF_IVAL     292
#define SAI0_S2_B_MCLK_HS_SEL       0

#define ADVANCED_TIMER5_ETR_0_LS_GROUP     5
#define ADVANCED_TIMER5_ETR_0_IOF_OVAL     293
#define ADVANCED_TIMER5_ETR_0_IOF_IVAL     293
#define ADVANCED_TIMER5_ETR_0_HS_SEL       0

#define ADVANCED_TIMER5_CH1_LS_GROUP     5
#define ADVANCED_TIMER5_CH1_IOF_OVAL     294
#define ADVANCED_TIMER5_CH1_IOF_IVAL     294
#define ADVANCED_TIMER5_CH1_HS_SEL       0

#define ADVANCED_TIMER5_CH2_LS_GROUP     5
#define ADVANCED_TIMER5_CH2_IOF_OVAL     295
#define ADVANCED_TIMER5_CH2_IOF_IVAL     295
#define ADVANCED_TIMER5_CH2_HS_SEL       0

#define ADVANCED_TIMER5_CH3_LS_GROUP     5
#define ADVANCED_TIMER5_CH3_IOF_OVAL     296
#define ADVANCED_TIMER5_CH3_IOF_IVAL     296
#define ADVANCED_TIMER5_CH3_HS_SEL       0

#define ADVANCED_TIMER5_CH4_LS_GROUP     5
#define ADVANCED_TIMER5_CH4_IOF_OVAL     297
#define ADVANCED_TIMER5_CH4_IOF_IVAL     297
#define ADVANCED_TIMER5_CH4_HS_SEL       0

#define ADVANCED_TIMER5_BKIN_0_LS_GROUP     5
#define ADVANCED_TIMER5_BKIN_0_IOF_OVAL     298
#define ADVANCED_TIMER5_BKIN_0_IOF_IVAL     298
#define ADVANCED_TIMER5_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER5_BKIN2_0_LS_GROUP     5
#define ADVANCED_TIMER5_BKIN2_0_IOF_OVAL     299
#define ADVANCED_TIMER5_BKIN2_0_IOF_IVAL     299
#define ADVANCED_TIMER5_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER5_CH1N_LS_GROUP     5
#define ADVANCED_TIMER5_CH1N_IOF_OVAL     300
#define ADVANCED_TIMER5_CH1N_IOF_IVAL     300
#define ADVANCED_TIMER5_CH1N_HS_SEL       0

#define ADVANCED_TIMER5_CH2N_LS_GROUP     5
#define ADVANCED_TIMER5_CH2N_IOF_OVAL     301
#define ADVANCED_TIMER5_CH2N_IOF_IVAL     301
#define ADVANCED_TIMER5_CH2N_HS_SEL       0

#define ADVANCED_TIMER5_CH3N_LS_GROUP     5
#define ADVANCED_TIMER5_CH3N_IOF_OVAL     302
#define ADVANCED_TIMER5_CH3N_IOF_IVAL     302
#define ADVANCED_TIMER5_CH3N_HS_SEL       0

#define ADVANCED_TIMER13_ETR_0_LS_GROUP     5
#define ADVANCED_TIMER13_ETR_0_IOF_OVAL     303
#define ADVANCED_TIMER13_ETR_0_IOF_IVAL     303
#define ADVANCED_TIMER13_ETR_0_HS_SEL       0

#define ADVANCED_TIMER13_CH1_LS_GROUP     5
#define ADVANCED_TIMER13_CH1_IOF_OVAL     304
#define ADVANCED_TIMER13_CH1_IOF_IVAL     304
#define ADVANCED_TIMER13_CH1_HS_SEL       0

#define ADVANCED_TIMER13_CH2_LS_GROUP     5
#define ADVANCED_TIMER13_CH2_IOF_OVAL     305
#define ADVANCED_TIMER13_CH2_IOF_IVAL     305
#define ADVANCED_TIMER13_CH2_HS_SEL       0

#define ADVANCED_TIMER13_CH3_LS_GROUP     5
#define ADVANCED_TIMER13_CH3_IOF_OVAL     306
#define ADVANCED_TIMER13_CH3_IOF_IVAL     306
#define ADVANCED_TIMER13_CH3_HS_SEL       0

#define ADVANCED_TIMER13_CH4_LS_GROUP     5
#define ADVANCED_TIMER13_CH4_IOF_OVAL     307
#define ADVANCED_TIMER13_CH4_IOF_IVAL     307
#define ADVANCED_TIMER13_CH4_HS_SEL       0

#define ADVANCED_TIMER13_BKIN_0_LS_GROUP     5
#define ADVANCED_TIMER13_BKIN_0_IOF_OVAL     308
#define ADVANCED_TIMER13_BKIN_0_IOF_IVAL     308
#define ADVANCED_TIMER13_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER13_BKIN2_0_LS_GROUP     5
#define ADVANCED_TIMER13_BKIN2_0_IOF_OVAL     309
#define ADVANCED_TIMER13_BKIN2_0_IOF_IVAL     309
#define ADVANCED_TIMER13_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER13_CH1N_LS_GROUP     5
#define ADVANCED_TIMER13_CH1N_IOF_OVAL     310
#define ADVANCED_TIMER13_CH1N_IOF_IVAL     310
#define ADVANCED_TIMER13_CH1N_HS_SEL       0

#define ADVANCED_TIMER13_CH2N_LS_GROUP     5
#define ADVANCED_TIMER13_CH2N_IOF_OVAL     311
#define ADVANCED_TIMER13_CH2N_IOF_IVAL     311
#define ADVANCED_TIMER13_CH2N_HS_SEL       0

#define ADVANCED_TIMER13_CH3N_LS_GROUP     5
#define ADVANCED_TIMER13_CH3N_IOF_OVAL     312
#define ADVANCED_TIMER13_CH3N_IOF_IVAL     312
#define ADVANCED_TIMER13_CH3N_HS_SEL       0

#define LGPIO0_20_LS_GROUP     5
#define LGPIO0_20_IOF_OVAL     313
#define LGPIO0_20_IOF_IVAL     313
#define LGPIO0_20_HS_SEL       0

#define LGPIO0_21_LS_GROUP     5
#define LGPIO0_21_IOF_OVAL     314
#define LGPIO0_21_IOF_IVAL     314
#define LGPIO0_21_HS_SEL       0

#define LGPIO0_22_LS_GROUP     5
#define LGPIO0_22_IOF_OVAL     315
#define LGPIO0_22_IOF_IVAL     315
#define LGPIO0_22_HS_SEL       0

#define LGPIO0_23_LS_GROUP     5
#define LGPIO0_23_IOF_OVAL     316
#define LGPIO0_23_IOF_IVAL     316
#define LGPIO0_23_HS_SEL       0

#define COMP_COMP_OUT_6_LS_GROUP     6
#define COMP_COMP_OUT_6_IOF_OVAL     317
#define COMP_COMP_OUT_6_IOF_IVAL     317
#define COMP_COMP_OUT_6_HS_SEL       0

#define USART11_RX_LS_GROUP     6
#define USART11_RX_IOF_OVAL     318
#define USART11_RX_IOF_IVAL     318
#define USART11_RX_HS_SEL       0

#define USART11_TX_LS_GROUP     6
#define USART11_TX_IOF_OVAL     319
#define USART11_TX_IOF_IVAL     319
#define USART11_TX_HS_SEL       0

#define USART11_SCLK_LS_GROUP     6
#define USART11_SCLK_IOF_OVAL     320
#define USART11_SCLK_IOF_IVAL     320
#define USART11_SCLK_HS_SEL       0

#define USART11_CTS_LS_GROUP     6
#define USART11_CTS_IOF_OVAL     321
#define USART11_CTS_IOF_IVAL     321
#define USART11_CTS_HS_SEL       0

#define USART11_RTS_LS_GROUP     6
#define USART11_RTS_IOF_OVAL     322
#define USART11_RTS_IOF_IVAL     322
#define USART11_RTS_HS_SEL       0

#define SAI0_S3_A_FS_LS_GROUP     6
#define SAI0_S3_A_FS_IOF_OVAL     323
#define SAI0_S3_A_FS_IOF_IVAL     323
#define SAI0_S3_A_FS_HS_SEL       0

#define SAI0_S3_A_SCK_LS_GROUP     6
#define SAI0_S3_A_SCK_IOF_OVAL     324
#define SAI0_S3_A_SCK_IOF_IVAL     324
#define SAI0_S3_A_SCK_HS_SEL       0

#define SAI0_S3_A_SD0_LS_GROUP     6
#define SAI0_S3_A_SD0_IOF_OVAL     325
#define SAI0_S3_A_SD0_IOF_IVAL     325
#define SAI0_S3_A_SD0_HS_SEL       0

#define SAI0_S3_A_SD1_LS_GROUP     6
#define SAI0_S3_A_SD1_IOF_OVAL     326
#define SAI0_S3_A_SD1_IOF_IVAL     326
#define SAI0_S3_A_SD1_HS_SEL       0

#define SAI0_S3_A_SD2_LS_GROUP     6
#define SAI0_S3_A_SD2_IOF_OVAL     327
#define SAI0_S3_A_SD2_IOF_IVAL     327
#define SAI0_S3_A_SD2_HS_SEL       0

#define SAI0_S3_A_SD3_LS_GROUP     6
#define SAI0_S3_A_SD3_IOF_OVAL     328
#define SAI0_S3_A_SD3_IOF_IVAL     328
#define SAI0_S3_A_SD3_HS_SEL       0

#define SAI0_S3_A_MCLK_LS_GROUP     6
#define SAI0_S3_A_MCLK_IOF_OVAL     329
#define SAI0_S3_A_MCLK_IOF_IVAL     329
#define SAI0_S3_A_MCLK_HS_SEL       0

#define ADVANCED_TIMER6_ETR_0_LS_GROUP     6
#define ADVANCED_TIMER6_ETR_0_IOF_OVAL     330
#define ADVANCED_TIMER6_ETR_0_IOF_IVAL     330
#define ADVANCED_TIMER6_ETR_0_HS_SEL       0

#define ADVANCED_TIMER6_CH1_LS_GROUP     6
#define ADVANCED_TIMER6_CH1_IOF_OVAL     331
#define ADVANCED_TIMER6_CH1_IOF_IVAL     331
#define ADVANCED_TIMER6_CH1_HS_SEL       0

#define ADVANCED_TIMER6_CH2_LS_GROUP     6
#define ADVANCED_TIMER6_CH2_IOF_OVAL     332
#define ADVANCED_TIMER6_CH2_IOF_IVAL     332
#define ADVANCED_TIMER6_CH2_HS_SEL       0

#define ADVANCED_TIMER6_CH3_LS_GROUP     6
#define ADVANCED_TIMER6_CH3_IOF_OVAL     333
#define ADVANCED_TIMER6_CH3_IOF_IVAL     333
#define ADVANCED_TIMER6_CH3_HS_SEL       0

#define ADVANCED_TIMER6_CH4_LS_GROUP     6
#define ADVANCED_TIMER6_CH4_IOF_OVAL     334
#define ADVANCED_TIMER6_CH4_IOF_IVAL     334
#define ADVANCED_TIMER6_CH4_HS_SEL       0

#define ADVANCED_TIMER6_BKIN_0_LS_GROUP     6
#define ADVANCED_TIMER6_BKIN_0_IOF_OVAL     335
#define ADVANCED_TIMER6_BKIN_0_IOF_IVAL     335
#define ADVANCED_TIMER6_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER6_BKIN2_0_LS_GROUP     6
#define ADVANCED_TIMER6_BKIN2_0_IOF_OVAL     336
#define ADVANCED_TIMER6_BKIN2_0_IOF_IVAL     336
#define ADVANCED_TIMER6_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER6_CH1N_LS_GROUP     6
#define ADVANCED_TIMER6_CH1N_IOF_OVAL     337
#define ADVANCED_TIMER6_CH1N_IOF_IVAL     337
#define ADVANCED_TIMER6_CH1N_HS_SEL       0

#define ADVANCED_TIMER6_CH2N_LS_GROUP     6
#define ADVANCED_TIMER6_CH2N_IOF_OVAL     338
#define ADVANCED_TIMER6_CH2N_IOF_IVAL     338
#define ADVANCED_TIMER6_CH2N_HS_SEL       0

#define ADVANCED_TIMER6_CH3N_LS_GROUP     6
#define ADVANCED_TIMER6_CH3N_IOF_OVAL     339
#define ADVANCED_TIMER6_CH3N_IOF_IVAL     339
#define ADVANCED_TIMER6_CH3N_HS_SEL       0

#define ADVANCED_TIMER14_ETR_0_LS_GROUP     6
#define ADVANCED_TIMER14_ETR_0_IOF_OVAL     340
#define ADVANCED_TIMER14_ETR_0_IOF_IVAL     340
#define ADVANCED_TIMER14_ETR_0_HS_SEL       0

#define ADVANCED_TIMER14_CH1_LS_GROUP     6
#define ADVANCED_TIMER14_CH1_IOF_OVAL     341
#define ADVANCED_TIMER14_CH1_IOF_IVAL     341
#define ADVANCED_TIMER14_CH1_HS_SEL       0

#define ADVANCED_TIMER14_CH2_LS_GROUP     6
#define ADVANCED_TIMER14_CH2_IOF_OVAL     342
#define ADVANCED_TIMER14_CH2_IOF_IVAL     342
#define ADVANCED_TIMER14_CH2_HS_SEL       0

#define ADVANCED_TIMER14_CH3_LS_GROUP     6
#define ADVANCED_TIMER14_CH3_IOF_OVAL     343
#define ADVANCED_TIMER14_CH3_IOF_IVAL     343
#define ADVANCED_TIMER14_CH3_HS_SEL       0

#define ADVANCED_TIMER14_CH4_LS_GROUP     6
#define ADVANCED_TIMER14_CH4_IOF_OVAL     344
#define ADVANCED_TIMER14_CH4_IOF_IVAL     344
#define ADVANCED_TIMER14_CH4_HS_SEL       0

#define ADVANCED_TIMER14_BKIN_0_LS_GROUP     6
#define ADVANCED_TIMER14_BKIN_0_IOF_OVAL     345
#define ADVANCED_TIMER14_BKIN_0_IOF_IVAL     345
#define ADVANCED_TIMER14_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER14_BKIN2_0_LS_GROUP     6
#define ADVANCED_TIMER14_BKIN2_0_IOF_OVAL     346
#define ADVANCED_TIMER14_BKIN2_0_IOF_IVAL     346
#define ADVANCED_TIMER14_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER14_CH1N_LS_GROUP     6
#define ADVANCED_TIMER14_CH1N_IOF_OVAL     347
#define ADVANCED_TIMER14_CH1N_IOF_IVAL     347
#define ADVANCED_TIMER14_CH1N_HS_SEL       0

#define ADVANCED_TIMER14_CH2N_LS_GROUP     6
#define ADVANCED_TIMER14_CH2N_IOF_OVAL     348
#define ADVANCED_TIMER14_CH2N_IOF_IVAL     348
#define ADVANCED_TIMER14_CH2N_HS_SEL       0

#define ADVANCED_TIMER14_CH3N_LS_GROUP     6
#define ADVANCED_TIMER14_CH3N_IOF_OVAL     349
#define ADVANCED_TIMER14_CH3N_IOF_IVAL     349
#define ADVANCED_TIMER14_CH3N_HS_SEL       0

#define LGPIO0_24_LS_GROUP     6
#define LGPIO0_24_IOF_OVAL     350
#define LGPIO0_24_IOF_IVAL     350
#define LGPIO0_24_HS_SEL       0

#define LGPIO0_25_LS_GROUP     6
#define LGPIO0_25_IOF_OVAL     351
#define LGPIO0_25_IOF_IVAL     351
#define LGPIO0_25_HS_SEL       0

#define LGPIO0_26_LS_GROUP     6
#define LGPIO0_26_IOF_OVAL     352
#define LGPIO0_26_IOF_IVAL     352
#define LGPIO0_26_HS_SEL       0

#define LGPIO0_27_LS_GROUP     6
#define LGPIO0_27_IOF_OVAL     353
#define LGPIO0_27_IOF_IVAL     353
#define LGPIO0_27_HS_SEL       0

#define I3C0_SCL_LS_GROUP     6
#define I3C0_SCL_IOF_OVAL     354
#define I3C0_SCL_IOF_IVAL     354
#define I3C0_SCL_HS_SEL       0

#define I3C0_SDA_LS_GROUP     6
#define I3C0_SDA_IOF_OVAL     355
#define I3C0_SDA_IOF_IVAL     355
#define I3C0_SDA_HS_SEL       0

#define I3C0_SMBALERT_LS_GROUP     6
#define I3C0_SMBALERT_IOF_OVAL     356
#define I3C0_SMBALERT_IOF_IVAL     356
#define I3C0_SMBALERT_HS_SEL       0

#define CAPC0_CH1_LS_GROUP     6
#define CAPC0_CH1_IOF_OVAL     357
#define CAPC0_CH1_IOF_IVAL     357
#define CAPC0_CH1_HS_SEL       0

#define CAPC0_CH2_LS_GROUP     6
#define CAPC0_CH2_IOF_OVAL     358
#define CAPC0_CH2_IOF_IVAL     358
#define CAPC0_CH2_HS_SEL       0

#define CAPC0_CH3_LS_GROUP     6
#define CAPC0_CH3_IOF_OVAL     359
#define CAPC0_CH3_IOF_IVAL     359
#define CAPC0_CH3_HS_SEL       0

#define CAPC0_CH0_LS_GROUP     6
#define CAPC0_CH0_IOF_OVAL     360
#define CAPC0_CH0_IOF_IVAL     360
#define CAPC0_CH0_HS_SEL       0

#define COMP_COMP_OUT_7_LS_GROUP     7
#define COMP_COMP_OUT_7_IOF_OVAL     361
#define COMP_COMP_OUT_7_IOF_IVAL     361
#define COMP_COMP_OUT_7_HS_SEL       0

#define USART12_RX_LS_GROUP     7
#define USART12_RX_IOF_OVAL     362
#define USART12_RX_IOF_IVAL     362
#define USART12_RX_HS_SEL       0

#define USART12_TX_LS_GROUP     7
#define USART12_TX_IOF_OVAL     363
#define USART12_TX_IOF_IVAL     363
#define USART12_TX_HS_SEL       0

#define USART12_SCLK_LS_GROUP     7
#define USART12_SCLK_IOF_OVAL     364
#define USART12_SCLK_IOF_IVAL     364
#define USART12_SCLK_HS_SEL       0

#define USART12_CTS_LS_GROUP     7
#define USART12_CTS_IOF_OVAL     365
#define USART12_CTS_IOF_IVAL     365
#define USART12_CTS_HS_SEL       0

#define USART12_RTS_LS_GROUP     7
#define USART12_RTS_IOF_OVAL     366
#define USART12_RTS_IOF_IVAL     366
#define USART12_RTS_HS_SEL       0

#define SAI0_S3_B_FS_LS_GROUP     7
#define SAI0_S3_B_FS_IOF_OVAL     367
#define SAI0_S3_B_FS_IOF_IVAL     367
#define SAI0_S3_B_FS_HS_SEL       0

#define SAI0_S3_B_SCK_LS_GROUP     7
#define SAI0_S3_B_SCK_IOF_OVAL     368
#define SAI0_S3_B_SCK_IOF_IVAL     368
#define SAI0_S3_B_SCK_HS_SEL       0

#define SAI0_S3_B_SD0_LS_GROUP     7
#define SAI0_S3_B_SD0_IOF_OVAL     369
#define SAI0_S3_B_SD0_IOF_IVAL     369
#define SAI0_S3_B_SD0_HS_SEL       0

#define SAI0_S3_B_SD1_LS_GROUP     7
#define SAI0_S3_B_SD1_IOF_OVAL     370
#define SAI0_S3_B_SD1_IOF_IVAL     370
#define SAI0_S3_B_SD1_HS_SEL       0

#define SAI0_S3_B_SD2_LS_GROUP     7
#define SAI0_S3_B_SD2_IOF_OVAL     371
#define SAI0_S3_B_SD2_IOF_IVAL     371
#define SAI0_S3_B_SD2_HS_SEL       0

#define SAI0_S3_B_SD3_LS_GROUP     7
#define SAI0_S3_B_SD3_IOF_OVAL     372
#define SAI0_S3_B_SD3_IOF_IVAL     372
#define SAI0_S3_B_SD3_HS_SEL       0

#define SAI0_S3_B_MCLK_LS_GROUP     7
#define SAI0_S3_B_MCLK_IOF_OVAL     373
#define SAI0_S3_B_MCLK_IOF_IVAL     373
#define SAI0_S3_B_MCLK_HS_SEL       0

#define ADVANCED_TIMER7_ETR_0_LS_GROUP     7
#define ADVANCED_TIMER7_ETR_0_IOF_OVAL     374
#define ADVANCED_TIMER7_ETR_0_IOF_IVAL     374
#define ADVANCED_TIMER7_ETR_0_HS_SEL       0

#define ADVANCED_TIMER7_CH1_LS_GROUP     7
#define ADVANCED_TIMER7_CH1_IOF_OVAL     375
#define ADVANCED_TIMER7_CH1_IOF_IVAL     375
#define ADVANCED_TIMER7_CH1_HS_SEL       0

#define ADVANCED_TIMER7_CH2_LS_GROUP     7
#define ADVANCED_TIMER7_CH2_IOF_OVAL     376
#define ADVANCED_TIMER7_CH2_IOF_IVAL     376
#define ADVANCED_TIMER7_CH2_HS_SEL       0

#define ADVANCED_TIMER7_CH3_LS_GROUP     7
#define ADVANCED_TIMER7_CH3_IOF_OVAL     377
#define ADVANCED_TIMER7_CH3_IOF_IVAL     377
#define ADVANCED_TIMER7_CH3_HS_SEL       0

#define ADVANCED_TIMER7_CH4_LS_GROUP     7
#define ADVANCED_TIMER7_CH4_IOF_OVAL     378
#define ADVANCED_TIMER7_CH4_IOF_IVAL     378
#define ADVANCED_TIMER7_CH4_HS_SEL       0

#define ADVANCED_TIMER7_BKIN_0_LS_GROUP     7
#define ADVANCED_TIMER7_BKIN_0_IOF_OVAL     379
#define ADVANCED_TIMER7_BKIN_0_IOF_IVAL     379
#define ADVANCED_TIMER7_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER7_BKIN2_0_LS_GROUP     7
#define ADVANCED_TIMER7_BKIN2_0_IOF_OVAL     380
#define ADVANCED_TIMER7_BKIN2_0_IOF_IVAL     380
#define ADVANCED_TIMER7_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER7_CH1N_LS_GROUP     7
#define ADVANCED_TIMER7_CH1N_IOF_OVAL     381
#define ADVANCED_TIMER7_CH1N_IOF_IVAL     381
#define ADVANCED_TIMER7_CH1N_HS_SEL       0

#define ADVANCED_TIMER7_CH2N_LS_GROUP     7
#define ADVANCED_TIMER7_CH2N_IOF_OVAL     382
#define ADVANCED_TIMER7_CH2N_IOF_IVAL     382
#define ADVANCED_TIMER7_CH2N_HS_SEL       0

#define ADVANCED_TIMER7_CH3N_LS_GROUP     7
#define ADVANCED_TIMER7_CH3N_IOF_OVAL     383
#define ADVANCED_TIMER7_CH3N_IOF_IVAL     383
#define ADVANCED_TIMER7_CH3N_HS_SEL       0

#define ADVANCED_TIMER15_ETR_0_LS_GROUP     7
#define ADVANCED_TIMER15_ETR_0_IOF_OVAL     384
#define ADVANCED_TIMER15_ETR_0_IOF_IVAL     384
#define ADVANCED_TIMER15_ETR_0_HS_SEL       0

#define ADVANCED_TIMER15_CH1_LS_GROUP     7
#define ADVANCED_TIMER15_CH1_IOF_OVAL     385
#define ADVANCED_TIMER15_CH1_IOF_IVAL     385
#define ADVANCED_TIMER15_CH1_HS_SEL       0

#define ADVANCED_TIMER15_CH2_LS_GROUP     7
#define ADVANCED_TIMER15_CH2_IOF_OVAL     386
#define ADVANCED_TIMER15_CH2_IOF_IVAL     386
#define ADVANCED_TIMER15_CH2_HS_SEL       0

#define ADVANCED_TIMER15_CH3_LS_GROUP     7
#define ADVANCED_TIMER15_CH3_IOF_OVAL     387
#define ADVANCED_TIMER15_CH3_IOF_IVAL     387
#define ADVANCED_TIMER15_CH3_HS_SEL       0

#define ADVANCED_TIMER15_CH4_LS_GROUP     7
#define ADVANCED_TIMER15_CH4_IOF_OVAL     388
#define ADVANCED_TIMER15_CH4_IOF_IVAL     388
#define ADVANCED_TIMER15_CH4_HS_SEL       0

#define ADVANCED_TIMER15_BKIN_0_LS_GROUP     7
#define ADVANCED_TIMER15_BKIN_0_IOF_OVAL     389
#define ADVANCED_TIMER15_BKIN_0_IOF_IVAL     389
#define ADVANCED_TIMER15_BKIN_0_HS_SEL       0

#define ADVANCED_TIMER15_BKIN2_0_LS_GROUP     7
#define ADVANCED_TIMER15_BKIN2_0_IOF_OVAL     390
#define ADVANCED_TIMER15_BKIN2_0_IOF_IVAL     390
#define ADVANCED_TIMER15_BKIN2_0_HS_SEL       0

#define ADVANCED_TIMER15_CH1N_LS_GROUP     7
#define ADVANCED_TIMER15_CH1N_IOF_OVAL     391
#define ADVANCED_TIMER15_CH1N_IOF_IVAL     391
#define ADVANCED_TIMER15_CH1N_HS_SEL       0

#define ADVANCED_TIMER15_CH2N_LS_GROUP     7
#define ADVANCED_TIMER15_CH2N_IOF_OVAL     392
#define ADVANCED_TIMER15_CH2N_IOF_IVAL     392
#define ADVANCED_TIMER15_CH2N_HS_SEL       0

#define ADVANCED_TIMER15_CH3N_LS_GROUP     7
#define ADVANCED_TIMER15_CH3N_IOF_OVAL     393
#define ADVANCED_TIMER15_CH3N_IOF_IVAL     393
#define ADVANCED_TIMER15_CH3N_HS_SEL       0

#define LGPIO0_28_LS_GROUP     7
#define LGPIO0_28_IOF_OVAL     394
#define LGPIO0_28_IOF_IVAL     394
#define LGPIO0_28_HS_SEL       0

#define LGPIO0_29_LS_GROUP     7
#define LGPIO0_29_IOF_OVAL     395
#define LGPIO0_29_IOF_IVAL     395
#define LGPIO0_29_HS_SEL       0

#define LGPIO0_30_LS_GROUP     7
#define LGPIO0_30_IOF_OVAL     396
#define LGPIO0_30_IOF_IVAL     396
#define LGPIO0_30_HS_SEL       0

#define LGPIO0_31_LS_GROUP     7
#define LGPIO0_31_IOF_OVAL     397
#define LGPIO0_31_IOF_IVAL     397
#define LGPIO0_31_HS_SEL       0

#define MDIOS0_MDIOS_LS_GROUP     7
#define MDIOS0_MDIOS_IOF_OVAL     398
#define MDIOS0_MDIOS_IOF_IVAL     398
#define MDIOS0_MDIOS_HS_SEL       0

#define MDIOS0_MDC_LS_GROUP     7
#define MDIOS0_MDC_IOF_OVAL     399
#define MDIOS0_MDC_IOF_IVAL     399
#define MDIOS0_MDC_HS_SEL       0

#define CAPC0_CH4_LS_GROUP     7
#define CAPC0_CH4_IOF_OVAL     400
#define CAPC0_CH4_IOF_IVAL     400
#define CAPC0_CH4_HS_SEL       0

#define CAPC0_CH5_LS_GROUP     7
#define CAPC0_CH5_IOF_OVAL     401
#define CAPC0_CH5_IOF_IVAL     401
#define CAPC0_CH5_HS_SEL       0

#define CAPC0_CH6_LS_GROUP     7
#define CAPC0_CH6_IOF_OVAL     402
#define CAPC0_CH6_IOF_IVAL     402
#define CAPC0_CH6_HS_SEL       0

#define CAPC0_CH7_LS_GROUP     7
#define CAPC0_CH7_IOF_OVAL     403
#define CAPC0_CH7_IOF_IVAL     403
#define CAPC0_CH7_HS_SEL       0

/************************LS Info End**********************************/

#define DBG_TDO_IOF_OVAL     123
#define DBG_TDO_IOF_IVAL     123
#define DBG_TDO_HS_SEL       2
#define DBG_TDO_IOMUX_SEL    IOMUX

#define DBG_TMS_IOF_OVAL     125
#define DBG_TMS_IOF_IVAL     125
#define DBG_TMS_HS_SEL       2
#define DBG_TMS_IOMUX_SEL    IOMUX

#define DBG_TCK_IOF_OVAL     124
#define DBG_TCK_IOF_IVAL     124
#define DBG_TCK_HS_SEL       2
#define DBG_TCK_IOMUX_SEL    IOMUX

#define DBG_TDI_IOF_OVAL     122
#define DBG_TDI_IOF_IVAL     122
#define DBG_TDI_HS_SEL       2
#define DBG_TDI_IOMUX_SEL    IOMUX

#define PID0_SDA0_IOF_OVAL     56
#define PID0_SDA0_IOF_IVAL     56
#define PID0_SDA0_HS_SEL       3
#define PID0_SDA0_IOMUX_SEL    IOMUX

#define PID0_SDA1_IOF_OVAL     57
#define PID0_SDA1_IOF_IVAL     57
#define PID0_SDA1_HS_SEL       3
#define PID0_SDA1_IOMUX_SEL    IOMUX

#define PID0_SDA2_IOF_OVAL     58
#define PID0_SDA2_IOF_IVAL     58
#define PID0_SDA2_HS_SEL       3
#define PID0_SDA2_IOMUX_SEL    IOMUX

#define PID0_SDA3_IOF_OVAL     59
#define PID0_SDA3_IOF_IVAL     59
#define PID0_SDA3_HS_SEL       3
#define PID0_SDA3_IOMUX_SEL    IOMUX

#define PID0_SDA4_IOF_OVAL     60
#define PID0_SDA4_IOF_IVAL     60
#define PID0_SDA4_HS_SEL       3
#define PID0_SDA4_IOMUX_SEL    IOMUX

#define PID0_SDA5_IOF_OVAL     61
#define PID0_SDA5_IOF_IVAL     61
#define PID0_SDA5_HS_SEL       3
#define PID0_SDA5_IOMUX_SEL    IOMUX

#define PID0_SDA6_IOF_OVAL     62
#define PID0_SDA6_IOF_IVAL     62
#define PID0_SDA6_HS_SEL       3
#define PID0_SDA6_IOMUX_SEL    IOMUX

#define PID0_SDA7_IOF_OVAL     63
#define PID0_SDA7_IOF_IVAL     63
#define PID0_SDA7_HS_SEL       3
#define PID0_SDA7_IOMUX_SEL    IOMUX

#define PID0_PAD_EPPO_RD_READY_IOF_OVAL     49
#define PID0_PAD_EPPO_RD_READY_IOF_IVAL     49
#define PID0_PAD_EPPO_RD_READY_HS_SEL       3
#define PID0_PAD_EPPO_RD_READY_IOMUX_SEL    IOMUX

#define PID0_LED_WORKING_IOF_OVAL     50
#define PID0_LED_WORKING_IOF_IVAL     50
#define PID0_LED_WORKING_HS_SEL       3
#define PID0_LED_WORKING_IOMUX_SEL    IOMUX

#define PID0_EPPI_PAD_SCK_M_IOF_OVAL     51
#define PID0_EPPI_PAD_SCK_M_IOF_IVAL     51
#define PID0_EPPI_PAD_SCK_M_HS_SEL       3
#define PID0_EPPI_PAD_SCK_M_IOMUX_SEL    IOMUX

#define PID0_EPPI_VLD_IOF_OVAL     52
#define PID0_EPPI_VLD_IOF_IVAL     52
#define PID0_EPPI_VLD_HS_SEL       3
#define PID0_EPPI_VLD_IOMUX_SEL    IOMUX

#define PID0_EPPI_PAD_CS_N_0_IOF_OVAL     53
#define PID0_EPPI_PAD_CS_N_0_IOF_IVAL     53
#define PID0_EPPI_PAD_CS_N_0_HS_SEL       3
#define PID0_EPPI_PAD_CS_N_0_IOMUX_SEL    IOMUX

#define PID0_EPPI_PAD_CS_N_1_IOF_OVAL     54
#define PID0_EPPI_PAD_CS_N_1_IOF_IVAL     54
#define PID0_EPPI_PAD_CS_N_1_HS_SEL       3
#define PID0_EPPI_PAD_CS_N_1_IOMUX_SEL    IOMUX

#define PID0_EPPI_PAD_CS_N_2_IOF_OVAL     55
#define PID0_EPPI_PAD_CS_N_2_IOF_IVAL     55
#define PID0_EPPI_PAD_CS_N_2_HS_SEL       3
#define PID0_EPPI_PAD_CS_N_2_IOMUX_SEL    IOMUX

#define QSPI_XIP0_SCK_IOF_OVAL     4
#define QSPI_XIP0_SCK_IOF_IVAL     4
#define QSPI_XIP0_SCK_HS_SEL       1
#define QSPI_XIP0_SCK_IOMUX_SEL    IOMUX

#define QSPI_XIP0_CS_0_IOF_OVAL     0
#define QSPI_XIP0_CS_0_IOF_IVAL     0
#define QSPI_XIP0_CS_0_HS_SEL       1
#define QSPI_XIP0_CS_0_IOMUX_SEL    IOMUX

#define QSPI_XIP0_DQ_0_IOF_OVAL     5
#define QSPI_XIP0_DQ_0_IOF_IVAL     5
#define QSPI_XIP0_DQ_0_HS_SEL       1
#define QSPI_XIP0_DQ_0_IOMUX_SEL    IOMUX

#define QSPI_XIP0_DQ_1_IOF_OVAL     1
#define QSPI_XIP0_DQ_1_IOF_IVAL     1
#define QSPI_XIP0_DQ_1_HS_SEL       1
#define QSPI_XIP0_DQ_1_IOMUX_SEL    IOMUX

#define QSPI_XIP0_DQ_2_IOF_OVAL     2
#define QSPI_XIP0_DQ_2_IOF_IVAL     2
#define QSPI_XIP0_DQ_2_HS_SEL       1
#define QSPI_XIP0_DQ_2_IOMUX_SEL    IOMUX

#define QSPI_XIP0_DQ_3_IOF_OVAL     3
#define QSPI_XIP0_DQ_3_IOF_IVAL     3
#define QSPI_XIP0_DQ_3_HS_SEL       1
#define QSPI_XIP0_DQ_3_IOMUX_SEL    IOMUX

#define QSPI_XIP1_SCK_IOF_OVAL     47
#define QSPI_XIP1_SCK_IOF_IVAL     47
#define QSPI_XIP1_SCK_HS_SEL       1
#define QSPI_XIP1_SCK_IOMUX_SEL    IOMUX

#define QSPI_XIP1_CS_0_IOF_OVAL     45
#define QSPI_XIP1_CS_0_IOF_IVAL     45
#define QSPI_XIP1_CS_0_HS_SEL       1
#define QSPI_XIP1_CS_0_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_0_IOF_OVAL     48
#define QSPI_XIP1_DQ_0_IOF_IVAL     48
#define QSPI_XIP1_DQ_0_HS_SEL       1
#define QSPI_XIP1_DQ_0_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_1_IOF_OVAL     46
#define QSPI_XIP1_DQ_1_IOF_IVAL     46
#define QSPI_XIP1_DQ_1_HS_SEL       1
#define QSPI_XIP1_DQ_1_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_2_IOF_OVAL     43
#define QSPI_XIP1_DQ_2_IOF_IVAL     43
#define QSPI_XIP1_DQ_2_HS_SEL       1
#define QSPI_XIP1_DQ_2_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_3_IOF_OVAL     44
#define QSPI_XIP1_DQ_3_IOF_IVAL     44
#define QSPI_XIP1_DQ_3_HS_SEL       1
#define QSPI_XIP1_DQ_3_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_4_IOF_OVAL     39
#define QSPI_XIP1_DQ_4_IOF_IVAL     39
#define QSPI_XIP1_DQ_4_HS_SEL       1
#define QSPI_XIP1_DQ_4_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_5_IOF_OVAL     40
#define QSPI_XIP1_DQ_5_IOF_IVAL     40
#define QSPI_XIP1_DQ_5_HS_SEL       1
#define QSPI_XIP1_DQ_5_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_6_IOF_OVAL     41
#define QSPI_XIP1_DQ_6_IOF_IVAL     41
#define QSPI_XIP1_DQ_6_HS_SEL       1
#define QSPI_XIP1_DQ_6_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQ_7_IOF_OVAL     42
#define QSPI_XIP1_DQ_7_IOF_IVAL     42
#define QSPI_XIP1_DQ_7_HS_SEL       1
#define QSPI_XIP1_DQ_7_IOMUX_SEL    IOMUX

#define QSPI_XIP1_DQS_IOF_OVAL     38
#define QSPI_XIP1_DQS_IOF_IVAL     38
#define QSPI_XIP1_DQS_HS_SEL       1
#define QSPI_XIP1_DQS_IOMUX_SEL    IOMUX

#define QSPI_XIP2_SCK_IOF_OVAL     150
#define QSPI_XIP2_SCK_IOF_IVAL     150
#define QSPI_XIP2_SCK_HS_SEL       1
#define QSPI_XIP2_SCK_IOMUX_SEL    IOMUX

#define QSPI_XIP2_CS_0_IOF_OVAL     137
#define QSPI_XIP2_CS_0_IOF_IVAL     137
#define QSPI_XIP2_CS_0_HS_SEL       1
#define QSPI_XIP2_CS_0_IOMUX_SEL    IOMUX

#define QSPI_XIP2_DQ_0_IOF_OVAL     148
#define QSPI_XIP2_DQ_0_IOF_IVAL     148
#define QSPI_XIP2_DQ_0_HS_SEL       1
#define QSPI_XIP2_DQ_0_IOMUX_SEL    IOMUX

#define QSPI_XIP2_DQ_1_IOF_OVAL     136
#define QSPI_XIP2_DQ_1_IOF_IVAL     136
#define QSPI_XIP2_DQ_1_HS_SEL       1
#define QSPI_XIP2_DQ_1_IOMUX_SEL    IOMUX

#define QSPI_XIP2_DQ_2_IOF_OVAL     135
#define QSPI_XIP2_DQ_2_IOF_IVAL     135
#define QSPI_XIP2_DQ_2_HS_SEL       1
#define QSPI_XIP2_DQ_2_IOMUX_SEL    IOMUX

#define QSPI_XIP2_DQ_3_IOF_OVAL     149
#define QSPI_XIP2_DQ_3_IOF_IVAL     149
#define QSPI_XIP2_DQ_3_HS_SEL       1
#define QSPI_XIP2_DQ_3_IOMUX_SEL    IOMUX

#define QSPI6_SCK_IOF_OVAL     162
#define QSPI6_SCK_IOF_IVAL     162
#define QSPI6_SCK_HS_SEL       1
#define QSPI6_SCK_IOMUX_SEL    IOMUX

#define QSPI6_CS_0_IOF_OVAL     161
#define QSPI6_CS_0_IOF_IVAL     161
#define QSPI6_CS_0_HS_SEL       1
#define QSPI6_CS_0_IOMUX_SEL    IOMUX

#define QSPI6_DQ_0_IOF_OVAL     163
#define QSPI6_DQ_0_IOF_IVAL     163
#define QSPI6_DQ_0_HS_SEL       1
#define QSPI6_DQ_0_IOMUX_SEL    IOMUX

#define QSPI6_DQ_1_IOF_OVAL     164
#define QSPI6_DQ_1_IOF_IVAL     164
#define QSPI6_DQ_1_HS_SEL       1
#define QSPI6_DQ_1_IOMUX_SEL    IOMUX

#define QSPI6_DQ_2_IOF_OVAL     159
#define QSPI6_DQ_2_IOF_IVAL     159
#define QSPI6_DQ_2_HS_SEL       1
#define QSPI6_DQ_2_IOMUX_SEL    IOMUX

#define QSPI6_DQ_3_IOF_OVAL     160
#define QSPI6_DQ_3_IOF_IVAL     160
#define QSPI6_DQ_3_HS_SEL       1
#define QSPI6_DQ_3_IOMUX_SEL    IOMUX

#define DISP0_DISP_HS_IOF_OVAL     65
#define DISP0_DISP_HS_IOF_IVAL     65
#define DISP0_DISP_HS_HS_SEL       1
#define DISP0_DISP_HS_IOMUX_SEL    IOMUX

#define DISP0_DISP_VS_IOF_OVAL     64
#define DISP0_DISP_VS_IOF_IVAL     64
#define DISP0_DISP_VS_HS_SEL       1
#define DISP0_DISP_VS_IOMUX_SEL    IOMUX

#define DISP0_DISP_DE_IOF_OVAL     67
#define DISP0_DISP_DE_IOF_IVAL     67
#define DISP0_DISP_DE_HS_SEL       1
#define DISP0_DISP_DE_IOMUX_SEL    IOMUX

#define DISP0_DISP_PIXCLK_IOF_OVAL     66
#define DISP0_DISP_PIXCLK_IOF_IVAL     66
#define DISP0_DISP_PIXCLK_HS_SEL       1
#define DISP0_DISP_PIXCLK_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED0_IOF_OVAL     75
#define DISP0_DISP_RED0_IOF_IVAL     75
#define DISP0_DISP_RED0_HS_SEL       1
#define DISP0_DISP_RED0_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED1_IOF_OVAL     74
#define DISP0_DISP_RED1_IOF_IVAL     74
#define DISP0_DISP_RED1_HS_SEL       1
#define DISP0_DISP_RED1_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED2_IOF_OVAL     73
#define DISP0_DISP_RED2_IOF_IVAL     73
#define DISP0_DISP_RED2_HS_SEL       1
#define DISP0_DISP_RED2_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED3_IOF_OVAL     72
#define DISP0_DISP_RED3_IOF_IVAL     72
#define DISP0_DISP_RED3_HS_SEL       1
#define DISP0_DISP_RED3_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED4_IOF_OVAL     71
#define DISP0_DISP_RED4_IOF_IVAL     71
#define DISP0_DISP_RED4_HS_SEL       1
#define DISP0_DISP_RED4_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED5_IOF_OVAL     70
#define DISP0_DISP_RED5_IOF_IVAL     70
#define DISP0_DISP_RED5_HS_SEL       1
#define DISP0_DISP_RED5_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED6_IOF_OVAL     69
#define DISP0_DISP_RED6_IOF_IVAL     69
#define DISP0_DISP_RED6_HS_SEL       1
#define DISP0_DISP_RED6_IOMUX_SEL    IOMUX

#define DISP0_DISP_RED7_IOF_OVAL     68
#define DISP0_DISP_RED7_IOF_IVAL     68
#define DISP0_DISP_RED7_HS_SEL       1
#define DISP0_DISP_RED7_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN0_IOF_OVAL     83
#define DISP0_DISP_GREEN0_IOF_IVAL     83
#define DISP0_DISP_GREEN0_HS_SEL       1
#define DISP0_DISP_GREEN0_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN1_IOF_OVAL     82
#define DISP0_DISP_GREEN1_IOF_IVAL     82
#define DISP0_DISP_GREEN1_HS_SEL       1
#define DISP0_DISP_GREEN1_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN2_IOF_OVAL     81
#define DISP0_DISP_GREEN2_IOF_IVAL     81
#define DISP0_DISP_GREEN2_HS_SEL       1
#define DISP0_DISP_GREEN2_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN3_IOF_OVAL     80
#define DISP0_DISP_GREEN3_IOF_IVAL     80
#define DISP0_DISP_GREEN3_HS_SEL       1
#define DISP0_DISP_GREEN3_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN4_IOF_OVAL     79
#define DISP0_DISP_GREEN4_IOF_IVAL     79
#define DISP0_DISP_GREEN4_HS_SEL       1
#define DISP0_DISP_GREEN4_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN5_IOF_OVAL     78
#define DISP0_DISP_GREEN5_IOF_IVAL     78
#define DISP0_DISP_GREEN5_HS_SEL       1
#define DISP0_DISP_GREEN5_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN6_IOF_OVAL     77
#define DISP0_DISP_GREEN6_IOF_IVAL     77
#define DISP0_DISP_GREEN6_HS_SEL       1
#define DISP0_DISP_GREEN6_IOMUX_SEL    IOMUX

#define DISP0_DISP_GREEN7_IOF_OVAL     76
#define DISP0_DISP_GREEN7_IOF_IVAL     76
#define DISP0_DISP_GREEN7_HS_SEL       1
#define DISP0_DISP_GREEN7_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE0_IOF_OVAL     91
#define DISP0_DISP_BLUE0_IOF_IVAL     91
#define DISP0_DISP_BLUE0_HS_SEL       1
#define DISP0_DISP_BLUE0_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE1_IOF_OVAL     90
#define DISP0_DISP_BLUE1_IOF_IVAL     90
#define DISP0_DISP_BLUE1_HS_SEL       1
#define DISP0_DISP_BLUE1_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE2_IOF_OVAL     89
#define DISP0_DISP_BLUE2_IOF_IVAL     89
#define DISP0_DISP_BLUE2_HS_SEL       1
#define DISP0_DISP_BLUE2_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE3_IOF_OVAL     88
#define DISP0_DISP_BLUE3_IOF_IVAL     88
#define DISP0_DISP_BLUE3_HS_SEL       1
#define DISP0_DISP_BLUE3_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE4_IOF_OVAL     87
#define DISP0_DISP_BLUE4_IOF_IVAL     87
#define DISP0_DISP_BLUE4_HS_SEL       1
#define DISP0_DISP_BLUE4_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE5_IOF_OVAL     86
#define DISP0_DISP_BLUE5_IOF_IVAL     86
#define DISP0_DISP_BLUE5_HS_SEL       1
#define DISP0_DISP_BLUE5_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE6_IOF_OVAL     85
#define DISP0_DISP_BLUE6_IOF_IVAL     85
#define DISP0_DISP_BLUE6_HS_SEL       1
#define DISP0_DISP_BLUE6_IOMUX_SEL    IOMUX

#define DISP0_DISP_BLUE7_IOF_OVAL     84
#define DISP0_DISP_BLUE7_IOF_IVAL     84
#define DISP0_DISP_BLUE7_HS_SEL       1
#define DISP0_DISP_BLUE7_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_VS_IOF_OVAL     106
#define DCMI0_DCMI_VS_IOF_IVAL     106
#define DCMI0_DCMI_VS_HS_SEL       1
#define DCMI0_DCMI_VS_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_HS_IOF_OVAL     107
#define DCMI0_DCMI_HS_IOF_IVAL     107
#define DCMI0_DCMI_HS_HS_SEL       1
#define DCMI0_DCMI_HS_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX_CLK_IOF_OVAL     112
#define DCMI0_DCMI_PIX_CLK_IOF_IVAL     112
#define DCMI0_DCMI_PIX_CLK_HS_SEL       1
#define DCMI0_DCMI_PIX_CLK_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX0_IOF_OVAL     125
#define DCMI0_DCMI_PIX0_IOF_IVAL     125
#define DCMI0_DCMI_PIX0_HS_SEL       1
#define DCMI0_DCMI_PIX0_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX1_IOF_OVAL     124
#define DCMI0_DCMI_PIX1_IOF_IVAL     124
#define DCMI0_DCMI_PIX1_HS_SEL       1
#define DCMI0_DCMI_PIX1_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX2_IOF_OVAL     123
#define DCMI0_DCMI_PIX2_IOF_IVAL     123
#define DCMI0_DCMI_PIX2_HS_SEL       1
#define DCMI0_DCMI_PIX2_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX3_IOF_OVAL     122
#define DCMI0_DCMI_PIX3_IOF_IVAL     122
#define DCMI0_DCMI_PIX3_HS_SEL       1
#define DCMI0_DCMI_PIX3_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX4_IOF_OVAL     121
#define DCMI0_DCMI_PIX4_IOF_IVAL     121
#define DCMI0_DCMI_PIX4_HS_SEL       1
#define DCMI0_DCMI_PIX4_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX5_IOF_OVAL     120
#define DCMI0_DCMI_PIX5_IOF_IVAL     120
#define DCMI0_DCMI_PIX5_HS_SEL       1
#define DCMI0_DCMI_PIX5_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX6_IOF_OVAL     119
#define DCMI0_DCMI_PIX6_IOF_IVAL     119
#define DCMI0_DCMI_PIX6_HS_SEL       1
#define DCMI0_DCMI_PIX6_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX7_IOF_OVAL     118
#define DCMI0_DCMI_PIX7_IOF_IVAL     118
#define DCMI0_DCMI_PIX7_HS_SEL       1
#define DCMI0_DCMI_PIX7_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX8_IOF_OVAL     114
#define DCMI0_DCMI_PIX8_IOF_IVAL     114
#define DCMI0_DCMI_PIX8_HS_SEL       1
#define DCMI0_DCMI_PIX8_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX9_IOF_OVAL     116
#define DCMI0_DCMI_PIX9_IOF_IVAL     116
#define DCMI0_DCMI_PIX9_HS_SEL       1
#define DCMI0_DCMI_PIX9_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX10_IOF_OVAL     117
#define DCMI0_DCMI_PIX10_IOF_IVAL     117
#define DCMI0_DCMI_PIX10_HS_SEL       1
#define DCMI0_DCMI_PIX10_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX11_IOF_OVAL     115
#define DCMI0_DCMI_PIX11_IOF_IVAL     115
#define DCMI0_DCMI_PIX11_HS_SEL       1
#define DCMI0_DCMI_PIX11_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX12_IOF_OVAL     113
#define DCMI0_DCMI_PIX12_IOF_IVAL     113
#define DCMI0_DCMI_PIX12_HS_SEL       1
#define DCMI0_DCMI_PIX12_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX13_IOF_OVAL     111
#define DCMI0_DCMI_PIX13_IOF_IVAL     111
#define DCMI0_DCMI_PIX13_HS_SEL       1
#define DCMI0_DCMI_PIX13_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX14_IOF_OVAL     110
#define DCMI0_DCMI_PIX14_IOF_IVAL     110
#define DCMI0_DCMI_PIX14_HS_SEL       1
#define DCMI0_DCMI_PIX14_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_PIX15_IOF_OVAL     108
#define DCMI0_DCMI_PIX15_IOF_IVAL     108
#define DCMI0_DCMI_PIX15_HS_SEL       1
#define DCMI0_DCMI_PIX15_IOMUX_SEL    IOMUX

#define DCMI0_DCMI_CAMCLK_IOF_OVAL     109
#define DCMI0_DCMI_CAMCLK_IOF_IVAL     109
#define DCMI0_DCMI_CAMCLK_HS_SEL       1
#define DCMI0_DCMI_CAMCLK_IOMUX_SEL    IOMUX

#define GMC0_GMC_CTL_DIR_IOF_OVAL     165
#define GMC0_GMC_CTL_DIR_IOF_IVAL     165
#define GMC0_GMC_CTL_DIR_HS_SEL       2
#define GMC0_GMC_CTL_DIR_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_DIR_IOF_OVAL     166
#define GMC0_GMC_DQ_DIR_IOF_IVAL     166
#define GMC0_GMC_DQ_DIR_HS_SEL       2
#define GMC0_GMC_DQ_DIR_IOMUX_SEL    IOMUX

#define GMC0_SDR_CLK_IOF_OVAL     155
#define GMC0_SDR_CLK_IOF_IVAL     155
#define GMC0_SDR_CLK_HS_SEL       1
#define GMC0_SDR_CLK_IOMUX_SEL    IOMUX

#define GMC0_SDR_CKE_0_IOF_OVAL     154
#define GMC0_SDR_CKE_0_IOF_IVAL     154
#define GMC0_SDR_CKE_0_HS_SEL       1
#define GMC0_SDR_CKE_0_IOMUX_SEL    IOMUX

#define GMC0_SDR_CKE_1_IOF_OVAL     12
#define GMC0_SDR_CKE_1_IOF_IVAL     12
#define GMC0_SDR_CKE_1_HS_SEL       2
#define GMC0_SDR_CKE_1_IOMUX_SEL    IOMUX

#define GMC0_SDR_CS_N_0_IOF_OVAL     153
#define GMC0_SDR_CS_N_0_IOF_IVAL     153
#define GMC0_SDR_CS_N_0_HS_SEL       1
#define GMC0_SDR_CS_N_0_IOMUX_SEL    IOMUX

#define GMC0_SDR_CS_N_1_IOF_OVAL     13
#define GMC0_SDR_CS_N_1_IOF_IVAL     13
#define GMC0_SDR_CS_N_1_HS_SEL       2
#define GMC0_SDR_CS_N_1_IOMUX_SEL    IOMUX

#define GMC0_SDR_RAS_N_IOF_OVAL     152
#define GMC0_SDR_RAS_N_IOF_IVAL     152
#define GMC0_SDR_RAS_N_HS_SEL       1
#define GMC0_SDR_RAS_N_IOMUX_SEL    IOMUX

#define GMC0_SDR_CAS_N_IOF_OVAL     151
#define GMC0_SDR_CAS_N_IOF_IVAL     151
#define GMC0_SDR_CAS_N_HS_SEL       1
#define GMC0_SDR_CAS_N_IOMUX_SEL    IOMUX

#define GMC0_SDR_WE_N_IOF_OVAL     139
#define GMC0_SDR_WE_N_IOF_IVAL     139
#define GMC0_SDR_WE_N_HS_SEL       2
#define GMC0_SDR_WE_N_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_0_IOF_OVAL     44
#define GMC0_GMC_ADDR_0_IOF_IVAL     44
#define GMC0_GMC_ADDR_0_HS_SEL       2
#define GMC0_GMC_ADDR_0_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_1_IOF_OVAL     43
#define GMC0_GMC_ADDR_1_IOF_IVAL     43
#define GMC0_GMC_ADDR_1_HS_SEL       2
#define GMC0_GMC_ADDR_1_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_2_IOF_OVAL     42
#define GMC0_GMC_ADDR_2_IOF_IVAL     42
#define GMC0_GMC_ADDR_2_HS_SEL       2
#define GMC0_GMC_ADDR_2_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_3_IOF_OVAL     41
#define GMC0_GMC_ADDR_3_IOF_IVAL     41
#define GMC0_GMC_ADDR_3_HS_SEL       2
#define GMC0_GMC_ADDR_3_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_4_IOF_OVAL     40
#define GMC0_GMC_ADDR_4_IOF_IVAL     40
#define GMC0_GMC_ADDR_4_HS_SEL       2
#define GMC0_GMC_ADDR_4_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_5_IOF_OVAL     39
#define GMC0_GMC_ADDR_5_IOF_IVAL     39
#define GMC0_GMC_ADDR_5_HS_SEL       2
#define GMC0_GMC_ADDR_5_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_6_IOF_OVAL     38
#define GMC0_GMC_ADDR_6_IOF_IVAL     38
#define GMC0_GMC_ADDR_6_HS_SEL       2
#define GMC0_GMC_ADDR_6_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_7_IOF_OVAL     37
#define GMC0_GMC_ADDR_7_IOF_IVAL     37
#define GMC0_GMC_ADDR_7_HS_SEL       2
#define GMC0_GMC_ADDR_7_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_8_IOF_OVAL     36
#define GMC0_GMC_ADDR_8_IOF_IVAL     36
#define GMC0_GMC_ADDR_8_HS_SEL       2
#define GMC0_GMC_ADDR_8_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_9_IOF_OVAL     35
#define GMC0_GMC_ADDR_9_IOF_IVAL     35
#define GMC0_GMC_ADDR_9_HS_SEL       2
#define GMC0_GMC_ADDR_9_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_10_IOF_OVAL     28
#define GMC0_GMC_ADDR_10_IOF_IVAL     28
#define GMC0_GMC_ADDR_10_HS_SEL       2
#define GMC0_GMC_ADDR_10_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_11_IOF_OVAL     27
#define GMC0_GMC_ADDR_11_IOF_IVAL     27
#define GMC0_GMC_ADDR_11_HS_SEL       2
#define GMC0_GMC_ADDR_11_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_12_IOF_OVAL     22
#define GMC0_GMC_ADDR_12_IOF_IVAL     22
#define GMC0_GMC_ADDR_12_HS_SEL       2
#define GMC0_GMC_ADDR_12_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_13_IOF_OVAL     21
#define GMC0_GMC_ADDR_13_IOF_IVAL     21
#define GMC0_GMC_ADDR_13_HS_SEL       2
#define GMC0_GMC_ADDR_13_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_14_IOF_OVAL     20
#define GMC0_GMC_ADDR_14_IOF_IVAL     20
#define GMC0_GMC_ADDR_14_HS_SEL       2
#define GMC0_GMC_ADDR_14_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_15_IOF_OVAL     19
#define GMC0_GMC_ADDR_15_IOF_IVAL     19
#define GMC0_GMC_ADDR_15_HS_SEL       2
#define GMC0_GMC_ADDR_15_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_16_IOF_OVAL     34
#define GMC0_GMC_ADDR_16_IOF_IVAL     34
#define GMC0_GMC_ADDR_16_HS_SEL       2
#define GMC0_GMC_ADDR_16_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_17_IOF_OVAL     33
#define GMC0_GMC_ADDR_17_IOF_IVAL     33
#define GMC0_GMC_ADDR_17_HS_SEL       2
#define GMC0_GMC_ADDR_17_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_18_IOF_OVAL     72
#define GMC0_GMC_ADDR_18_IOF_IVAL     72
#define GMC0_GMC_ADDR_18_HS_SEL       2
#define GMC0_GMC_ADDR_18_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_19_IOF_OVAL     23
#define GMC0_GMC_ADDR_19_IOF_IVAL     23
#define GMC0_GMC_ADDR_19_HS_SEL       2
#define GMC0_GMC_ADDR_19_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_20_IOF_OVAL     24
#define GMC0_GMC_ADDR_20_IOF_IVAL     24
#define GMC0_GMC_ADDR_20_HS_SEL       2
#define GMC0_GMC_ADDR_20_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_21_IOF_OVAL     18
#define GMC0_GMC_ADDR_21_IOF_IVAL     18
#define GMC0_GMC_ADDR_21_HS_SEL       2
#define GMC0_GMC_ADDR_21_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_22_IOF_OVAL     17
#define GMC0_GMC_ADDR_22_IOF_IVAL     17
#define GMC0_GMC_ADDR_22_HS_SEL       2
#define GMC0_GMC_ADDR_22_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_23_IOF_OVAL     16
#define GMC0_GMC_ADDR_23_IOF_IVAL     16
#define GMC0_GMC_ADDR_23_HS_SEL       2
#define GMC0_GMC_ADDR_23_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_24_IOF_OVAL     66
#define GMC0_GMC_ADDR_24_IOF_IVAL     66
#define GMC0_GMC_ADDR_24_HS_SEL       2
#define GMC0_GMC_ADDR_24_IOMUX_SEL    IOMUX

#define GMC0_GMC_ADDR_25_IOF_OVAL     65
#define GMC0_GMC_ADDR_25_IOF_IVAL     65
#define GMC0_GMC_ADDR_25_HS_SEL       2
#define GMC0_GMC_ADDR_25_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_0_IOF_OVAL     147
#define GMC0_GMC_DQ_0_IOF_IVAL     147
#define GMC0_GMC_DQ_0_HS_SEL       2
#define GMC0_GMC_DQ_0_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_1_IOF_OVAL     146
#define GMC0_GMC_DQ_1_IOF_IVAL     146
#define GMC0_GMC_DQ_1_HS_SEL       2
#define GMC0_GMC_DQ_1_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_2_IOF_OVAL     145
#define GMC0_GMC_DQ_2_IOF_IVAL     145
#define GMC0_GMC_DQ_2_HS_SEL       2
#define GMC0_GMC_DQ_2_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_3_IOF_OVAL     144
#define GMC0_GMC_DQ_3_IOF_IVAL     144
#define GMC0_GMC_DQ_3_HS_SEL       2
#define GMC0_GMC_DQ_3_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_4_IOF_OVAL     143
#define GMC0_GMC_DQ_4_IOF_IVAL     143
#define GMC0_GMC_DQ_4_HS_SEL       2
#define GMC0_GMC_DQ_4_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_5_IOF_OVAL     142
#define GMC0_GMC_DQ_5_IOF_IVAL     142
#define GMC0_GMC_DQ_5_HS_SEL       2
#define GMC0_GMC_DQ_5_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_6_IOF_OVAL     133
#define GMC0_GMC_DQ_6_IOF_IVAL     133
#define GMC0_GMC_DQ_6_HS_SEL       2
#define GMC0_GMC_DQ_6_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_7_IOF_OVAL     132
#define GMC0_GMC_DQ_7_IOF_IVAL     132
#define GMC0_GMC_DQ_7_HS_SEL       2
#define GMC0_GMC_DQ_7_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_8_IOF_OVAL     131
#define GMC0_GMC_DQ_8_IOF_IVAL     131
#define GMC0_GMC_DQ_8_HS_SEL       2
#define GMC0_GMC_DQ_8_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_9_IOF_OVAL     130
#define GMC0_GMC_DQ_9_IOF_IVAL     130
#define GMC0_GMC_DQ_9_HS_SEL       2
#define GMC0_GMC_DQ_9_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_10_IOF_OVAL     128
#define GMC0_GMC_DQ_10_IOF_IVAL     128
#define GMC0_GMC_DQ_10_HS_SEL       2
#define GMC0_GMC_DQ_10_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_11_IOF_OVAL     127
#define GMC0_GMC_DQ_11_IOF_IVAL     127
#define GMC0_GMC_DQ_11_HS_SEL       2
#define GMC0_GMC_DQ_11_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_12_IOF_OVAL     93
#define GMC0_GMC_DQ_12_IOF_IVAL     93
#define GMC0_GMC_DQ_12_HS_SEL       2
#define GMC0_GMC_DQ_12_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_13_IOF_OVAL     92
#define GMC0_GMC_DQ_13_IOF_IVAL     92
#define GMC0_GMC_DQ_13_HS_SEL       2
#define GMC0_GMC_DQ_13_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_14_IOF_OVAL     83
#define GMC0_GMC_DQ_14_IOF_IVAL     83
#define GMC0_GMC_DQ_14_HS_SEL       2
#define GMC0_GMC_DQ_14_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_15_IOF_OVAL     82
#define GMC0_GMC_DQ_15_IOF_IVAL     82
#define GMC0_GMC_DQ_15_HS_SEL       2
#define GMC0_GMC_DQ_15_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_16_IOF_OVAL     11
#define GMC0_GMC_DQ_16_IOF_IVAL     11
#define GMC0_GMC_DQ_16_HS_SEL       2
#define GMC0_GMC_DQ_16_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_17_IOF_OVAL     10
#define GMC0_GMC_DQ_17_IOF_IVAL     10
#define GMC0_GMC_DQ_17_HS_SEL       2
#define GMC0_GMC_DQ_17_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_18_IOF_OVAL     9
#define GMC0_GMC_DQ_18_IOF_IVAL     9
#define GMC0_GMC_DQ_18_HS_SEL       2
#define GMC0_GMC_DQ_18_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_19_IOF_OVAL     8
#define GMC0_GMC_DQ_19_IOF_IVAL     8
#define GMC0_GMC_DQ_19_HS_SEL       2
#define GMC0_GMC_DQ_19_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_20_IOF_OVAL     7
#define GMC0_GMC_DQ_20_IOF_IVAL     7
#define GMC0_GMC_DQ_20_HS_SEL       2
#define GMC0_GMC_DQ_20_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_21_IOF_OVAL     6
#define GMC0_GMC_DQ_21_IOF_IVAL     6
#define GMC0_GMC_DQ_21_HS_SEL       2
#define GMC0_GMC_DQ_21_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_22_IOF_OVAL     5
#define GMC0_GMC_DQ_22_IOF_IVAL     5
#define GMC0_GMC_DQ_22_HS_SEL       2
#define GMC0_GMC_DQ_22_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_23_IOF_OVAL     4
#define GMC0_GMC_DQ_23_IOF_IVAL     4
#define GMC0_GMC_DQ_23_HS_SEL       2
#define GMC0_GMC_DQ_23_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_24_IOF_OVAL     3
#define GMC0_GMC_DQ_24_IOF_IVAL     3
#define GMC0_GMC_DQ_24_HS_SEL       2
#define GMC0_GMC_DQ_24_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_25_IOF_OVAL     2
#define GMC0_GMC_DQ_25_IOF_IVAL     2
#define GMC0_GMC_DQ_25_HS_SEL       2
#define GMC0_GMC_DQ_25_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_26_IOF_OVAL     1
#define GMC0_GMC_DQ_26_IOF_IVAL     1
#define GMC0_GMC_DQ_26_HS_SEL       2
#define GMC0_GMC_DQ_26_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_27_IOF_OVAL     0
#define GMC0_GMC_DQ_27_IOF_IVAL     0
#define GMC0_GMC_DQ_27_HS_SEL       2
#define GMC0_GMC_DQ_27_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_28_IOF_OVAL     164
#define GMC0_GMC_DQ_28_IOF_IVAL     164
#define GMC0_GMC_DQ_28_HS_SEL       2
#define GMC0_GMC_DQ_28_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_29_IOF_OVAL     163
#define GMC0_GMC_DQ_29_IOF_IVAL     163
#define GMC0_GMC_DQ_29_HS_SEL       2
#define GMC0_GMC_DQ_29_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_30_IOF_OVAL     162
#define GMC0_GMC_DQ_30_IOF_IVAL     162
#define GMC0_GMC_DQ_30_HS_SEL       2
#define GMC0_GMC_DQ_30_IOMUX_SEL    IOMUX

#define GMC0_GMC_DQ_31_IOF_OVAL     161
#define GMC0_GMC_DQ_31_IOF_IVAL     161
#define GMC0_GMC_DQ_31_HS_SEL       2
#define GMC0_GMC_DQ_31_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_CLK_IOF_OVAL     151
#define GMC0_O_GMC_NPC_CLK_IOF_IVAL     151
#define GMC0_O_GMC_NPC_CLK_HS_SEL       3
#define GMC0_O_GMC_NPC_CLK_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NADV_IOF_OVAL     152
#define GMC0_O_GMC_NPC_NADV_IOF_IVAL     152
#define GMC0_O_GMC_NPC_NADV_HS_SEL       3
#define GMC0_O_GMC_NPC_NADV_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NE_0_IOF_OVAL     129
#define GMC0_O_GMC_NPC_NE_0_IOF_IVAL     129
#define GMC0_O_GMC_NPC_NE_0_HS_SEL       2
#define GMC0_O_GMC_NPC_NE_0_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NE_1_IOF_OVAL     134
#define GMC0_O_GMC_NPC_NE_1_IOF_IVAL     134
#define GMC0_O_GMC_NPC_NE_1_HS_SEL       2
#define GMC0_O_GMC_NPC_NE_1_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NE_2_IOF_OVAL     159
#define GMC0_O_GMC_NPC_NE_2_IOF_IVAL     159
#define GMC0_O_GMC_NPC_NE_2_HS_SEL       3
#define GMC0_O_GMC_NPC_NE_2_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NE_3_IOF_OVAL     160
#define GMC0_O_GMC_NPC_NE_3_IOF_IVAL     160
#define GMC0_O_GMC_NPC_NE_3_HS_SEL       3
#define GMC0_O_GMC_NPC_NE_3_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NWE_IOF_OVAL     153
#define GMC0_O_GMC_NPC_NWE_IOF_IVAL     153
#define GMC0_O_GMC_NPC_NWE_HS_SEL       3
#define GMC0_O_GMC_NPC_NWE_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NOE_IOF_OVAL     154
#define GMC0_O_GMC_NPC_NOE_IOF_IVAL     154
#define GMC0_O_GMC_NPC_NOE_HS_SEL       3
#define GMC0_O_GMC_NPC_NOE_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NPC_NWAIT_IOF_OVAL     155
#define GMC0_O_GMC_NPC_NWAIT_IOF_IVAL     155
#define GMC0_O_GMC_NPC_NWAIT_HS_SEL       3
#define GMC0_O_GMC_NPC_NWAIT_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NBL_0_IOF_OVAL     140
#define GMC0_O_GMC_NBL_0_IOF_IVAL     140
#define GMC0_O_GMC_NBL_0_HS_SEL       2
#define GMC0_O_GMC_NBL_0_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NBL_1_IOF_OVAL     141
#define GMC0_O_GMC_NBL_1_IOF_IVAL     141
#define GMC0_O_GMC_NBL_1_HS_SEL       2
#define GMC0_O_GMC_NBL_1_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NBL_2_IOF_OVAL     14
#define GMC0_O_GMC_NBL_2_IOF_IVAL     14
#define GMC0_O_GMC_NBL_2_HS_SEL       2
#define GMC0_O_GMC_NBL_2_IOMUX_SEL    IOMUX

#define GMC0_O_GMC_NBL_3_IOF_OVAL     15
#define GMC0_O_GMC_NBL_3_IOF_IVAL     15
#define GMC0_O_GMC_NBL_3_HS_SEL       2
#define GMC0_O_GMC_NBL_3_IOMUX_SEL    IOMUX

#define XEC_GEN20_XMII_TXC_IOF_OVAL     25
#define XEC_GEN20_XMII_TXC_IOF_IVAL     25
#define XEC_GEN20_XMII_TXC_HS_SEL       1
#define XEC_GEN20_XMII_TXC_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXC_IOF_OVAL     26
#define XEC_GEN20_GMII_RXC_IOF_IVAL     26
#define XEC_GEN20_GMII_RXC_HS_SEL       1
#define XEC_GEN20_GMII_RXC_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXD_BIT0_IOF_OVAL     30
#define XEC_GEN20_GMII_RXD_BIT0_IOF_IVAL     30
#define XEC_GEN20_GMII_RXD_BIT0_HS_SEL       1
#define XEC_GEN20_GMII_RXD_BIT0_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXD_BIT0_IOF_OVAL     24
#define XEC_GEN20_GMII_TXD_BIT0_IOF_IVAL     24
#define XEC_GEN20_GMII_TXD_BIT0_HS_SEL       1
#define XEC_GEN20_GMII_TXD_BIT0_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXD_BIT1_IOF_OVAL     29
#define XEC_GEN20_GMII_RXD_BIT1_IOF_IVAL     29
#define XEC_GEN20_GMII_RXD_BIT1_HS_SEL       1
#define XEC_GEN20_GMII_RXD_BIT1_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXD_BIT1_IOF_OVAL     23
#define XEC_GEN20_GMII_TXD_BIT1_IOF_IVAL     23
#define XEC_GEN20_GMII_TXD_BIT1_HS_SEL       1
#define XEC_GEN20_GMII_TXD_BIT1_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXD_BIT2_IOF_OVAL     12
#define XEC_GEN20_GMII_RXD_BIT2_IOF_IVAL     12
#define XEC_GEN20_GMII_RXD_BIT2_HS_SEL       3
#define XEC_GEN20_GMII_RXD_BIT2_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXD_BIT2_IOF_OVAL     10
#define XEC_GEN20_GMII_TXD_BIT2_IOF_IVAL     10
#define XEC_GEN20_GMII_TXD_BIT2_HS_SEL       3
#define XEC_GEN20_GMII_TXD_BIT2_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXD_BIT3_IOF_OVAL     11
#define XEC_GEN20_GMII_RXD_BIT3_IOF_IVAL     11
#define XEC_GEN20_GMII_RXD_BIT3_HS_SEL       3
#define XEC_GEN20_GMII_RXD_BIT3_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXD_BIT3_IOF_OVAL     6
#define XEC_GEN20_GMII_TXD_BIT3_IOF_IVAL     6
#define XEC_GEN20_GMII_TXD_BIT3_HS_SEL       3
#define XEC_GEN20_GMII_TXD_BIT3_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_CRS_IOF_OVAL     14
#define XEC_GEN20_GMII_CRS_IOF_IVAL     14
#define XEC_GEN20_GMII_CRS_HS_SEL       3
#define XEC_GEN20_GMII_CRS_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_COL_IOF_OVAL     13
#define XEC_GEN20_GMII_COL_IOF_IVAL     13
#define XEC_GEN20_GMII_COL_HS_SEL       3
#define XEC_GEN20_GMII_COL_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXDV_IOF_OVAL     31
#define XEC_GEN20_GMII_RXDV_IOF_IVAL     31
#define XEC_GEN20_GMII_RXDV_HS_SEL       1
#define XEC_GEN20_GMII_RXDV_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_RXER_IOF_OVAL     32
#define XEC_GEN20_GMII_RXER_IOF_IVAL     32
#define XEC_GEN20_GMII_RXER_HS_SEL       1
#define XEC_GEN20_GMII_RXER_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXEN_IOF_OVAL     18
#define XEC_GEN20_GMII_TXEN_IOF_IVAL     18
#define XEC_GEN20_GMII_TXEN_HS_SEL       1
#define XEC_GEN20_GMII_TXEN_IOMUX_SEL    IOMUX

#define XEC_GEN20_GMII_TXER_IOF_OVAL     15
#define XEC_GEN20_GMII_TXER_IOF_IVAL     15
#define XEC_GEN20_GMII_TXER_HS_SEL       3
#define XEC_GEN20_GMII_TXER_IOMUX_SEL    IOMUX

#define XEC_GEN20_MDIO_IOF_OVAL     16
#define XEC_GEN20_MDIO_IOF_IVAL     16
#define XEC_GEN20_MDIO_HS_SEL       1
#define XEC_GEN20_MDIO_IOMUX_SEL    IOMUX

#define XEC_GEN20_MDC_IOF_OVAL     17
#define XEC_GEN20_MDC_IOF_IVAL     17
#define XEC_GEN20_MDC_HS_SEL       1
#define XEC_GEN20_MDC_IOMUX_SEL    IOMUX

#define XEC_GEN20_PPS_OUT_IOF_OVAL     36
#define XEC_GEN20_PPS_OUT_IOF_IVAL     36
#define XEC_GEN20_PPS_OUT_HS_SEL       1
#define XEC_GEN20_PPS_OUT_IOMUX_SEL    IOMUX

#define XUC0_XUC_SOF_IOF_OVAL     121
#define XUC0_XUC_SOF_IOF_IVAL     121
#define XUC0_XUC_SOF_HS_SEL       2
#define XUC0_XUC_SOF_IOMUX_SEL    IOMUX

#define XUC0_XCLK_PAD_IOF_OVAL     106
#define XUC0_XCLK_PAD_IOF_IVAL     106
#define XUC0_XCLK_PAD_HS_SEL       2
#define XUC0_XCLK_PAD_IOMUX_SEL    IOMUX

#define XUC0_XRSTN_PAD_IOF_OVAL     120
#define XUC0_XRSTN_PAD_IOF_IVAL     120
#define XUC0_XRSTN_PAD_HS_SEL       2
#define XUC0_XRSTN_PAD_IOMUX_SEL    IOMUX

#define XUC0_XCLK_PLL_DIV2_P_PAD_IOF_OVAL     123
#define XUC0_XCLK_PLL_DIV2_P_PAD_IOF_IVAL     123
#define XUC0_XCLK_PLL_DIV2_P_PAD_HS_SEL       3
#define XUC0_XCLK_PLL_DIV2_P_PAD_IOMUX_SEL    IOMUX

#define XUC0_XCLK_PLL_DIV2_N_PAD_IOF_OVAL     122
#define XUC0_XCLK_PLL_DIV2_N_PAD_IOF_IVAL     122
#define XUC0_XCLK_PLL_DIV2_N_PAD_HS_SEL       3
#define XUC0_XCLK_PLL_DIV2_N_PAD_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT0_IOF_OVAL     111
#define XUC0_ULPI_DATA_BIT0_IOF_IVAL     111
#define XUC0_ULPI_DATA_BIT0_HS_SEL       2
#define XUC0_ULPI_DATA_BIT0_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT1_IOF_OVAL     112
#define XUC0_ULPI_DATA_BIT1_IOF_IVAL     112
#define XUC0_ULPI_DATA_BIT1_HS_SEL       2
#define XUC0_ULPI_DATA_BIT1_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT2_IOF_OVAL     113
#define XUC0_ULPI_DATA_BIT2_IOF_IVAL     113
#define XUC0_ULPI_DATA_BIT2_HS_SEL       2
#define XUC0_ULPI_DATA_BIT2_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT3_IOF_OVAL     114
#define XUC0_ULPI_DATA_BIT3_IOF_IVAL     114
#define XUC0_ULPI_DATA_BIT3_HS_SEL       2
#define XUC0_ULPI_DATA_BIT3_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT4_IOF_OVAL     115
#define XUC0_ULPI_DATA_BIT4_IOF_IVAL     115
#define XUC0_ULPI_DATA_BIT4_HS_SEL       2
#define XUC0_ULPI_DATA_BIT4_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT5_IOF_OVAL     116
#define XUC0_ULPI_DATA_BIT5_IOF_IVAL     116
#define XUC0_ULPI_DATA_BIT5_HS_SEL       2
#define XUC0_ULPI_DATA_BIT5_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT6_IOF_OVAL     117
#define XUC0_ULPI_DATA_BIT6_IOF_IVAL     117
#define XUC0_ULPI_DATA_BIT6_HS_SEL       2
#define XUC0_ULPI_DATA_BIT6_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DATA_BIT7_IOF_OVAL     118
#define XUC0_ULPI_DATA_BIT7_IOF_IVAL     118
#define XUC0_ULPI_DATA_BIT7_HS_SEL       2
#define XUC0_ULPI_DATA_BIT7_IOMUX_SEL    IOMUX

#define XUC0_ULPI_STP_IOF_OVAL     107
#define XUC0_ULPI_STP_IOF_IVAL     107
#define XUC0_ULPI_STP_HS_SEL       2
#define XUC0_ULPI_STP_IOMUX_SEL    IOMUX

#define XUC0_ULPI_DIR_IOF_OVAL     108
#define XUC0_ULPI_DIR_IOF_IVAL     108
#define XUC0_ULPI_DIR_HS_SEL       2
#define XUC0_ULPI_DIR_IOMUX_SEL    IOMUX

#define XUC0_ULPI_NXT_IOF_OVAL     110
#define XUC0_ULPI_NXT_IOF_IVAL     110
#define XUC0_ULPI_NXT_HS_SEL       2
#define XUC0_ULPI_NXT_IOMUX_SEL    IOMUX

#define XUC0_DRVVBUS_IOF_OVAL     109
#define XUC0_DRVVBUS_IOF_IVAL     109
#define XUC0_DRVVBUS_HS_SEL       2
#define XUC0_DRVVBUS_IOMUX_SEL    IOMUX

#define USB_TOP0_CLK480M_DIV16_IOF_OVAL     90
#define USB_TOP0_CLK480M_DIV16_IOF_IVAL     90
#define USB_TOP0_CLK480M_DIV16_HS_SEL       2
#define USB_TOP0_CLK480M_DIV16_IOMUX_SEL    IOMUX

#define USB_TOP0_XUC_SOF_IOF_OVAL     91
#define USB_TOP0_XUC_SOF_IOF_IVAL     91
#define USB_TOP0_XUC_SOF_HS_SEL       2
#define USB_TOP0_XUC_SOF_IOMUX_SEL    IOMUX

#define USB_TOP0_DRVVBUS_IOF_OVAL     89
#define USB_TOP0_DRVVBUS_IOF_IVAL     89
#define USB_TOP0_DRVVBUS_HS_SEL       2
#define USB_TOP0_DRVVBUS_IOMUX_SEL    IOMUX

#define DBG_DDR_TOP_JTAG_EN_IOF_OVAL     126
#define DBG_DDR_TOP_JTAG_EN_IOF_IVAL     126
#define DBG_DDR_TOP_JTAG_EN_HS_SEL       2
#define DBG_DDR_TOP_JTAG_EN_IOMUX_SEL    IOMUX

#define SDIO0_SDCLK_IOF_OVAL     9
#define SDIO0_SDCLK_IOF_IVAL     9
#define SDIO0_SDCLK_HS_SEL       1
#define SDIO0_SDCLK_IOMUX_SEL    IOMUX

#define SDIO0_SDCMD_IOF_OVAL     8
#define SDIO0_SDCMD_IOF_IVAL     8
#define SDIO0_SDCMD_HS_SEL       1
#define SDIO0_SDCMD_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA0_IOF_OVAL     7
#define SDIO0_SDDATA0_IOF_IVAL     7
#define SDIO0_SDDATA0_HS_SEL       1
#define SDIO0_SDDATA0_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA1_IOF_OVAL     6
#define SDIO0_SDDATA1_IOF_IVAL     6
#define SDIO0_SDDATA1_HS_SEL       1
#define SDIO0_SDDATA1_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA2_IOF_OVAL     11
#define SDIO0_SDDATA2_IOF_IVAL     11
#define SDIO0_SDDATA2_HS_SEL       1
#define SDIO0_SDDATA2_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA3_IOF_OVAL     10
#define SDIO0_SDDATA3_IOF_IVAL     10
#define SDIO0_SDDATA3_HS_SEL       1
#define SDIO0_SDDATA3_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA4_IOF_OVAL     12
#define SDIO0_SDDATA4_IOF_IVAL     12
#define SDIO0_SDDATA4_HS_SEL       1
#define SDIO0_SDDATA4_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA5_IOF_OVAL     13
#define SDIO0_SDDATA5_IOF_IVAL     13
#define SDIO0_SDDATA5_HS_SEL       1
#define SDIO0_SDDATA5_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA6_IOF_OVAL     14
#define SDIO0_SDDATA6_IOF_IVAL     14
#define SDIO0_SDDATA6_HS_SEL       1
#define SDIO0_SDDATA6_IOMUX_SEL    IOMUX

#define SDIO0_SDDATA7_IOF_OVAL     15
#define SDIO0_SDDATA7_IOF_IVAL     15
#define SDIO0_SDDATA7_HS_SEL       1
#define SDIO0_SDDATA7_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDCLK_IOF_OVAL     129
#define HS_SDIO0_SDCLK_IOF_IVAL     129
#define HS_SDIO0_SDCLK_HS_SEL       1
#define HS_SDIO0_SDCLK_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDCLKIN_IOF_OVAL     130
#define HS_SDIO0_SDCLKIN_IOF_IVAL     130
#define HS_SDIO0_SDCLKIN_HS_SEL       1
#define HS_SDIO0_SDCLKIN_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDCMD_DIR_IOF_OVAL     131
#define HS_SDIO0_SDCMD_DIR_IOF_IVAL     131
#define HS_SDIO0_SDCMD_DIR_HS_SEL       1
#define HS_SDIO0_SDCMD_DIR_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA0_DIR_IOF_OVAL     132
#define HS_SDIO0_SDDATA0_DIR_IOF_IVAL     132
#define HS_SDIO0_SDDATA0_DIR_HS_SEL       1
#define HS_SDIO0_SDDATA0_DIR_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA123_DIR_IOF_OVAL     133
#define HS_SDIO0_SDDATA123_DIR_IOF_IVAL     133
#define HS_SDIO0_SDDATA123_DIR_HS_SEL       1
#define HS_SDIO0_SDDATA123_DIR_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDCMD_IOF_OVAL     134
#define HS_SDIO0_SDCMD_IOF_IVAL     134
#define HS_SDIO0_SDCMD_HS_SEL       1
#define HS_SDIO0_SDCMD_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA0_IOF_OVAL     138
#define HS_SDIO0_SDDATA0_IOF_IVAL     138
#define HS_SDIO0_SDDATA0_HS_SEL       1
#define HS_SDIO0_SDDATA0_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA1_IOF_OVAL     139
#define HS_SDIO0_SDDATA1_IOF_IVAL     139
#define HS_SDIO0_SDDATA1_HS_SEL       1
#define HS_SDIO0_SDDATA1_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA2_IOF_OVAL     140
#define HS_SDIO0_SDDATA2_IOF_IVAL     140
#define HS_SDIO0_SDDATA2_HS_SEL       1
#define HS_SDIO0_SDDATA2_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA3_IOF_OVAL     141
#define HS_SDIO0_SDDATA3_IOF_IVAL     141
#define HS_SDIO0_SDDATA3_HS_SEL       1
#define HS_SDIO0_SDDATA3_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA4_IOF_OVAL     142
#define HS_SDIO0_SDDATA4_IOF_IVAL     142
#define HS_SDIO0_SDDATA4_HS_SEL       1
#define HS_SDIO0_SDDATA4_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA5_IOF_OVAL     143
#define HS_SDIO0_SDDATA5_IOF_IVAL     143
#define HS_SDIO0_SDDATA5_HS_SEL       1
#define HS_SDIO0_SDDATA5_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA6_IOF_OVAL     144
#define HS_SDIO0_SDDATA6_IOF_IVAL     144
#define HS_SDIO0_SDDATA6_HS_SEL       1
#define HS_SDIO0_SDDATA6_IOMUX_SEL    IOMUX

#define HS_SDIO0_SDDATA7_IOF_OVAL     145
#define HS_SDIO0_SDDATA7_IOF_IVAL     145
#define HS_SDIO0_SDDATA7_HS_SEL       1
#define HS_SDIO0_SDDATA7_IOMUX_SEL    IOMUX

#define IOMUX_CLK_IN1_IOF_OVAL     102
#define IOMUX_CLK_IN1_IOF_IVAL     102
#define IOMUX_CLK_IN1_HS_SEL       1
#define IOMUX_CLK_IN1_IOMUX_SEL    IOMUX

#define IOMUX_CLK_IN2_IOF_OVAL     103
#define IOMUX_CLK_IN2_IOF_IVAL     103
#define IOMUX_CLK_IN2_HS_SEL       1
#define IOMUX_CLK_IN2_IOMUX_SEL    IOMUX

#define IOMUX_CLK_IN3_IOF_OVAL     104
#define IOMUX_CLK_IN3_IOF_IVAL     104
#define IOMUX_CLK_IN3_HS_SEL       1
#define IOMUX_CLK_IN3_IOMUX_SEL    IOMUX

#define IOMUX_CLK_IN4_IOF_OVAL     105
#define IOMUX_CLK_IN4_IOF_IVAL     105
#define IOMUX_CLK_IN4_HS_SEL       1
#define IOMUX_CLK_IN4_IOMUX_SEL    IOMUX

#define IOMUX_SYS_PLL_DIV_32_CLK_T_IOF_OVAL     100
#define IOMUX_SYS_PLL_DIV_32_CLK_T_IOF_IVAL     100
#define IOMUX_SYS_PLL_DIV_32_CLK_T_HS_SEL       1
#define IOMUX_SYS_PLL_DIV_32_CLK_T_IOMUX_SEL    IOMUX

#define IOMUX_CORE1_PLL_DIV_32_CLK_T_IOF_OVAL     101
#define IOMUX_CORE1_PLL_DIV_32_CLK_T_IOF_IVAL     101
#define IOMUX_CORE1_PLL_DIV_32_CLK_T_HS_SEL       1
#define IOMUX_CORE1_PLL_DIV_32_CLK_T_IOMUX_SEL    IOMUX

#define IOMUX_XUC_PLL_DIV_32_CLK_T_IOF_OVAL     95
#define IOMUX_XUC_PLL_DIV_32_CLK_T_IOF_IVAL     95
#define IOMUX_XUC_PLL_DIV_32_CLK_T_HS_SEL       1
#define IOMUX_XUC_PLL_DIV_32_CLK_T_IOMUX_SEL    IOMUX

#define IOMUX_ddr_top0_PLL_CLK_DIV32_IOF_OVAL     97
#define IOMUX_ddr_top0_PLL_CLK_DIV32_IOF_IVAL     97
#define IOMUX_ddr_top0_PLL_CLK_DIV32_HS_SEL       1
#define IOMUX_ddr_top0_PLL_CLK_DIV32_IOMUX_SEL    IOMUX

#define IOMUX_ICB_DIV_32_CLK_T_IOF_OVAL     96
#define IOMUX_ICB_DIV_32_CLK_T_IOF_IVAL     96
#define IOMUX_ICB_DIV_32_CLK_T_HS_SEL       1
#define IOMUX_ICB_DIV_32_CLK_T_IOMUX_SEL    IOMUX

#define IOMUX_HSI_DIV_2_CLK_T_IOF_OVAL     98
#define IOMUX_HSI_DIV_2_CLK_T_IOF_IVAL     98
#define IOMUX_HSI_DIV_2_CLK_T_HS_SEL       1
#define IOMUX_HSI_DIV_2_CLK_T_IOMUX_SEL    IOMUX

#define IOMUX_LSI_DIV_2_CLK_T_IOF_OVAL     99
#define IOMUX_LSI_DIV_2_CLK_T_IOF_IVAL     99
#define IOMUX_LSI_DIV_2_CLK_T_HS_SEL       1
#define IOMUX_LSI_DIV_2_CLK_T_IOMUX_SEL    IOMUX

#define COMP_COMP1_OUT_IOF_OVAL     1
#define COMP_COMP1_OUT_IOF_IVAL     1
#define COMP_COMP1_OUT_HS_SEL       0
#define COMP_COMP1_OUT_IOMUX_SEL    IOMUX

#define COMP_COMP2_OUT_IOF_OVAL     2
#define COMP_COMP2_OUT_IOF_IVAL     2
#define COMP_COMP2_OUT_HS_SEL       0
#define COMP_COMP2_OUT_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_0_IOF_OVAL     3
#define COMP_COMP_OUT_0_IOF_IVAL     3
#define COMP_COMP_OUT_0_HS_SEL       0
#define COMP_COMP_OUT_0_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_1_IOF_OVAL     48
#define COMP_COMP_OUT_1_IOF_IVAL     48
#define COMP_COMP_OUT_1_HS_SEL       0
#define COMP_COMP_OUT_1_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_2_IOF_OVAL     107
#define COMP_COMP_OUT_2_IOF_IVAL     107
#define COMP_COMP_OUT_2_HS_SEL       0
#define COMP_COMP_OUT_2_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_3_IOF_OVAL     163
#define COMP_COMP_OUT_3_IOF_IVAL     163
#define COMP_COMP_OUT_3_HS_SEL       0
#define COMP_COMP_OUT_3_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_4_IOF_OVAL     218
#define COMP_COMP_OUT_4_IOF_IVAL     218
#define COMP_COMP_OUT_4_HS_SEL       0
#define COMP_COMP_OUT_4_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_5_IOF_OVAL     268
#define COMP_COMP_OUT_5_IOF_IVAL     268
#define COMP_COMP_OUT_5_HS_SEL       0
#define COMP_COMP_OUT_5_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_6_IOF_OVAL     317
#define COMP_COMP_OUT_6_IOF_IVAL     317
#define COMP_COMP_OUT_6_HS_SEL       0
#define COMP_COMP_OUT_6_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_7_IOF_OVAL     361
#define COMP_COMP_OUT_7_IOF_IVAL     361
#define COMP_COMP_OUT_7_HS_SEL       0
#define COMP_COMP_OUT_7_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_8_IOF_OVAL     4
#define COMP_COMP_OUT_8_IOF_IVAL     4
#define COMP_COMP_OUT_8_HS_SEL       0
#define COMP_COMP_OUT_8_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_9_IOF_OVAL     49
#define COMP_COMP_OUT_9_IOF_IVAL     49
#define COMP_COMP_OUT_9_HS_SEL       0
#define COMP_COMP_OUT_9_IOMUX_SEL    IOMUX

#define COMP_COMP_OUT_10_IOF_OVAL     108
#define COMP_COMP_OUT_10_IOF_IVAL     108
#define COMP_COMP_OUT_10_HS_SEL       0
#define COMP_COMP_OUT_10_IOMUX_SEL    IOMUX

#define USART0_RX_IOF_OVAL     5
#define USART0_RX_IOF_IVAL     5
#define USART0_RX_HS_SEL       0
#define USART0_RX_IOMUX_SEL    IOMUX

#define USART0_TX_IOF_OVAL     6
#define USART0_TX_IOF_IVAL     6
#define USART0_TX_HS_SEL       0
#define USART0_TX_IOMUX_SEL    IOMUX

#define USART0_SCLK_IOF_OVAL     7
#define USART0_SCLK_IOF_IVAL     7
#define USART0_SCLK_HS_SEL       0
#define USART0_SCLK_IOMUX_SEL    IOMUX

#define USART0_CTS_IOF_OVAL     8
#define USART0_CTS_IOF_IVAL     8
#define USART0_CTS_HS_SEL       0
#define USART0_CTS_IOMUX_SEL    IOMUX

#define USART0_RTS_IOF_OVAL     9
#define USART0_RTS_IOF_IVAL     9
#define USART0_RTS_HS_SEL       0
#define USART0_RTS_IOMUX_SEL    IOMUX

#define USART1_RX_IOF_OVAL     50
#define USART1_RX_IOF_IVAL     50
#define USART1_RX_HS_SEL       0
#define USART1_RX_IOMUX_SEL    IOMUX

#define USART1_TX_IOF_OVAL     51
#define USART1_TX_IOF_IVAL     51
#define USART1_TX_HS_SEL       0
#define USART1_TX_IOMUX_SEL    IOMUX

#define USART1_SCLK_IOF_OVAL     52
#define USART1_SCLK_IOF_IVAL     52
#define USART1_SCLK_HS_SEL       0
#define USART1_SCLK_IOMUX_SEL    IOMUX

#define USART1_CTS_IOF_OVAL     53
#define USART1_CTS_IOF_IVAL     53
#define USART1_CTS_HS_SEL       0
#define USART1_CTS_IOMUX_SEL    IOMUX

#define USART1_RTS_IOF_OVAL     54
#define USART1_RTS_IOF_IVAL     54
#define USART1_RTS_HS_SEL       0
#define USART1_RTS_IOMUX_SEL    IOMUX

#define USART2_RX_IOF_OVAL     55
#define USART2_RX_IOF_IVAL     55
#define USART2_RX_HS_SEL       0
#define USART2_RX_IOMUX_SEL    IOMUX

#define USART2_TX_IOF_OVAL     56
#define USART2_TX_IOF_IVAL     56
#define USART2_TX_HS_SEL       0
#define USART2_TX_IOMUX_SEL    IOMUX

#define USART2_SCLK_IOF_OVAL     57
#define USART2_SCLK_IOF_IVAL     57
#define USART2_SCLK_HS_SEL       0
#define USART2_SCLK_IOMUX_SEL    IOMUX

#define USART2_CTS_IOF_OVAL     58
#define USART2_CTS_IOF_IVAL     58
#define USART2_CTS_HS_SEL       0
#define USART2_CTS_IOMUX_SEL    IOMUX

#define USART2_RTS_IOF_OVAL     59
#define USART2_RTS_IOF_IVAL     59
#define USART2_RTS_HS_SEL       0
#define USART2_RTS_IOMUX_SEL    IOMUX

#define USART3_RX_IOF_OVAL     109
#define USART3_RX_IOF_IVAL     109
#define USART3_RX_HS_SEL       0
#define USART3_RX_IOMUX_SEL    IOMUX

#define USART3_TX_IOF_OVAL     110
#define USART3_TX_IOF_IVAL     110
#define USART3_TX_HS_SEL       0
#define USART3_TX_IOMUX_SEL    IOMUX

#define USART3_SCLK_IOF_OVAL     111
#define USART3_SCLK_IOF_IVAL     111
#define USART3_SCLK_HS_SEL       0
#define USART3_SCLK_IOMUX_SEL    IOMUX

#define USART3_CTS_IOF_OVAL     112
#define USART3_CTS_IOF_IVAL     112
#define USART3_CTS_HS_SEL       0
#define USART3_CTS_IOMUX_SEL    IOMUX

#define USART3_RTS_IOF_OVAL     113
#define USART3_RTS_IOF_IVAL     113
#define USART3_RTS_HS_SEL       0
#define USART3_RTS_IOMUX_SEL    IOMUX

#define USART4_RX_IOF_OVAL     114
#define USART4_RX_IOF_IVAL     114
#define USART4_RX_HS_SEL       0
#define USART4_RX_IOMUX_SEL    IOMUX

#define USART4_TX_IOF_OVAL     115
#define USART4_TX_IOF_IVAL     115
#define USART4_TX_HS_SEL       0
#define USART4_TX_IOMUX_SEL    IOMUX

#define USART4_SCLK_IOF_OVAL     116
#define USART4_SCLK_IOF_IVAL     116
#define USART4_SCLK_HS_SEL       0
#define USART4_SCLK_IOMUX_SEL    IOMUX

#define USART4_CTS_IOF_OVAL     117
#define USART4_CTS_IOF_IVAL     117
#define USART4_CTS_HS_SEL       0
#define USART4_CTS_IOMUX_SEL    IOMUX

#define USART4_RTS_IOF_OVAL     118
#define USART4_RTS_IOF_IVAL     118
#define USART4_RTS_HS_SEL       0
#define USART4_RTS_IOMUX_SEL    IOMUX

#define USART5_RX_IOF_OVAL     164
#define USART5_RX_IOF_IVAL     164
#define USART5_RX_HS_SEL       0
#define USART5_RX_IOMUX_SEL    IOMUX

#define USART5_TX_IOF_OVAL     165
#define USART5_TX_IOF_IVAL     165
#define USART5_TX_HS_SEL       0
#define USART5_TX_IOMUX_SEL    IOMUX

#define USART5_SCLK_IOF_OVAL     166
#define USART5_SCLK_IOF_IVAL     166
#define USART5_SCLK_HS_SEL       0
#define USART5_SCLK_IOMUX_SEL    IOMUX

#define USART5_CTS_IOF_OVAL     269
#define USART5_CTS_IOF_IVAL     269
#define USART5_CTS_HS_SEL       0
#define USART5_CTS_IOMUX_SEL    IOMUX

#define USART5_RTS_IOF_OVAL     167
#define USART5_RTS_IOF_IVAL     167
#define USART5_RTS_HS_SEL       0
#define USART5_RTS_IOMUX_SEL    IOMUX

#define USART6_RX_IOF_OVAL     168
#define USART6_RX_IOF_IVAL     168
#define USART6_RX_HS_SEL       0
#define USART6_RX_IOMUX_SEL    IOMUX

#define USART6_TX_IOF_OVAL     169
#define USART6_TX_IOF_IVAL     169
#define USART6_TX_HS_SEL       0
#define USART6_TX_IOMUX_SEL    IOMUX

#define USART6_SCLK_IOF_OVAL     170
#define USART6_SCLK_IOF_IVAL     170
#define USART6_SCLK_HS_SEL       0
#define USART6_SCLK_IOMUX_SEL    IOMUX

#define USART6_CTS_IOF_OVAL     171
#define USART6_CTS_IOF_IVAL     171
#define USART6_CTS_HS_SEL       0
#define USART6_CTS_IOMUX_SEL    IOMUX

#define USART6_RTS_IOF_OVAL     172
#define USART6_RTS_IOF_IVAL     172
#define USART6_RTS_HS_SEL       0
#define USART6_RTS_IOMUX_SEL    IOMUX

#define USART7_RX_IOF_OVAL     219
#define USART7_RX_IOF_IVAL     219
#define USART7_RX_HS_SEL       0
#define USART7_RX_IOMUX_SEL    IOMUX

#define USART7_TX_IOF_OVAL     220
#define USART7_TX_IOF_IVAL     220
#define USART7_TX_HS_SEL       0
#define USART7_TX_IOMUX_SEL    IOMUX

#define USART7_SCLK_IOF_OVAL     221
#define USART7_SCLK_IOF_IVAL     221
#define USART7_SCLK_HS_SEL       0
#define USART7_SCLK_IOMUX_SEL    IOMUX

#define USART7_CTS_IOF_OVAL     222
#define USART7_CTS_IOF_IVAL     222
#define USART7_CTS_HS_SEL       0
#define USART7_CTS_IOMUX_SEL    IOMUX

#define USART7_RTS_IOF_OVAL     223
#define USART7_RTS_IOF_IVAL     223
#define USART7_RTS_HS_SEL       0
#define USART7_RTS_IOMUX_SEL    IOMUX

#define USART8_RX_IOF_OVAL     224
#define USART8_RX_IOF_IVAL     224
#define USART8_RX_HS_SEL       0
#define USART8_RX_IOMUX_SEL    IOMUX

#define USART8_TX_IOF_OVAL     225
#define USART8_TX_IOF_IVAL     225
#define USART8_TX_HS_SEL       0
#define USART8_TX_IOMUX_SEL    IOMUX

#define USART8_SCLK_IOF_OVAL     226
#define USART8_SCLK_IOF_IVAL     226
#define USART8_SCLK_HS_SEL       0
#define USART8_SCLK_IOMUX_SEL    IOMUX

#define USART8_CTS_IOF_OVAL     227
#define USART8_CTS_IOF_IVAL     227
#define USART8_CTS_HS_SEL       0
#define USART8_CTS_IOMUX_SEL    IOMUX

#define USART8_RTS_IOF_OVAL     228
#define USART8_RTS_IOF_IVAL     228
#define USART8_RTS_HS_SEL       0
#define USART8_RTS_IOMUX_SEL    IOMUX

#define USART9_RX_IOF_OVAL     270
#define USART9_RX_IOF_IVAL     270
#define USART9_RX_HS_SEL       0
#define USART9_RX_IOMUX_SEL    IOMUX

#define USART9_TX_IOF_OVAL     271
#define USART9_TX_IOF_IVAL     271
#define USART9_TX_HS_SEL       0
#define USART9_TX_IOMUX_SEL    IOMUX

#define USART9_SCLK_IOF_OVAL     272
#define USART9_SCLK_IOF_IVAL     272
#define USART9_SCLK_HS_SEL       0
#define USART9_SCLK_IOMUX_SEL    IOMUX

#define USART9_CTS_IOF_OVAL     273
#define USART9_CTS_IOF_IVAL     273
#define USART9_CTS_HS_SEL       0
#define USART9_CTS_IOMUX_SEL    IOMUX

#define USART9_RTS_IOF_OVAL     274
#define USART9_RTS_IOF_IVAL     274
#define USART9_RTS_HS_SEL       0
#define USART9_RTS_IOMUX_SEL    IOMUX

#define USART10_RX_IOF_OVAL     275
#define USART10_RX_IOF_IVAL     275
#define USART10_RX_HS_SEL       0
#define USART10_RX_IOMUX_SEL    IOMUX

#define USART10_TX_IOF_OVAL     276
#define USART10_TX_IOF_IVAL     276
#define USART10_TX_HS_SEL       0
#define USART10_TX_IOMUX_SEL    IOMUX

#define USART10_SCLK_IOF_OVAL     277
#define USART10_SCLK_IOF_IVAL     277
#define USART10_SCLK_HS_SEL       0
#define USART10_SCLK_IOMUX_SEL    IOMUX

#define USART10_CTS_IOF_OVAL     278
#define USART10_CTS_IOF_IVAL     278
#define USART10_CTS_HS_SEL       0
#define USART10_CTS_IOMUX_SEL    IOMUX

#define USART10_RTS_IOF_OVAL     279
#define USART10_RTS_IOF_IVAL     279
#define USART10_RTS_HS_SEL       0
#define USART10_RTS_IOMUX_SEL    IOMUX

#define USART11_RX_IOF_OVAL     318
#define USART11_RX_IOF_IVAL     318
#define USART11_RX_HS_SEL       0
#define USART11_RX_IOMUX_SEL    IOMUX

#define USART11_TX_IOF_OVAL     319
#define USART11_TX_IOF_IVAL     319
#define USART11_TX_HS_SEL       0
#define USART11_TX_IOMUX_SEL    IOMUX

#define USART11_SCLK_IOF_OVAL     320
#define USART11_SCLK_IOF_IVAL     320
#define USART11_SCLK_HS_SEL       0
#define USART11_SCLK_IOMUX_SEL    IOMUX

#define USART11_CTS_IOF_OVAL     321
#define USART11_CTS_IOF_IVAL     321
#define USART11_CTS_HS_SEL       0
#define USART11_CTS_IOMUX_SEL    IOMUX

#define USART11_RTS_IOF_OVAL     322
#define USART11_RTS_IOF_IVAL     322
#define USART11_RTS_HS_SEL       0
#define USART11_RTS_IOMUX_SEL    IOMUX

#define USART12_RX_IOF_OVAL     362
#define USART12_RX_IOF_IVAL     362
#define USART12_RX_HS_SEL       0
#define USART12_RX_IOMUX_SEL    IOMUX

#define USART12_TX_IOF_OVAL     363
#define USART12_TX_IOF_IVAL     363
#define USART12_TX_HS_SEL       0
#define USART12_TX_IOMUX_SEL    IOMUX

#define USART12_SCLK_IOF_OVAL     364
#define USART12_SCLK_IOF_IVAL     364
#define USART12_SCLK_HS_SEL       0
#define USART12_SCLK_IOMUX_SEL    IOMUX

#define USART12_CTS_IOF_OVAL     365
#define USART12_CTS_IOF_IVAL     365
#define USART12_CTS_HS_SEL       0
#define USART12_CTS_IOMUX_SEL    IOMUX

#define USART12_RTS_IOF_OVAL     366
#define USART12_RTS_IOF_IVAL     366
#define USART12_RTS_HS_SEL       0
#define USART12_RTS_IOMUX_SEL    IOMUX

#define I2C0_SCL_IOF_OVAL     60
#define I2C0_SCL_IOF_IVAL     60
#define I2C0_SCL_HS_SEL       0
#define I2C0_SCL_IOMUX_SEL    IOMUX

#define I2C0_SDA_IOF_OVAL     61
#define I2C0_SDA_IOF_IVAL     61
#define I2C0_SDA_HS_SEL       0
#define I2C0_SDA_IOMUX_SEL    IOMUX

#define I2C0_SMBALERT_IOF_OVAL     62
#define I2C0_SMBALERT_IOF_IVAL     62
#define I2C0_SMBALERT_HS_SEL       0
#define I2C0_SMBALERT_IOMUX_SEL    IOMUX

#define I2C1_SCL_IOF_OVAL     119
#define I2C1_SCL_IOF_IVAL     119
#define I2C1_SCL_HS_SEL       0
#define I2C1_SCL_IOMUX_SEL    IOMUX

#define I2C1_SDA_IOF_OVAL     120
#define I2C1_SDA_IOF_IVAL     120
#define I2C1_SDA_HS_SEL       0
#define I2C1_SDA_IOMUX_SEL    IOMUX

#define I2C1_SMBALERT_IOF_OVAL     121
#define I2C1_SMBALERT_IOF_IVAL     121
#define I2C1_SMBALERT_HS_SEL       0
#define I2C1_SMBALERT_IOMUX_SEL    IOMUX

#define I2C2_SCL_IOF_OVAL     173
#define I2C2_SCL_IOF_IVAL     173
#define I2C2_SCL_HS_SEL       0
#define I2C2_SCL_IOMUX_SEL    IOMUX

#define I2C2_SDA_IOF_OVAL     174
#define I2C2_SDA_IOF_IVAL     174
#define I2C2_SDA_HS_SEL       0
#define I2C2_SDA_IOMUX_SEL    IOMUX

#define I2C2_SMBALERT_IOF_OVAL     175
#define I2C2_SMBALERT_IOF_IVAL     175
#define I2C2_SMBALERT_HS_SEL       0
#define I2C2_SMBALERT_IOMUX_SEL    IOMUX

#define I2C3_SCL_IOF_OVAL     229
#define I2C3_SCL_IOF_IVAL     229
#define I2C3_SCL_HS_SEL       0
#define I2C3_SCL_IOMUX_SEL    IOMUX

#define I2C3_SDA_IOF_OVAL     230
#define I2C3_SDA_IOF_IVAL     230
#define I2C3_SDA_HS_SEL       0
#define I2C3_SDA_IOMUX_SEL    IOMUX

#define I2C3_SMBALERT_IOF_OVAL     231
#define I2C3_SMBALERT_IOF_IVAL     231
#define I2C3_SMBALERT_HS_SEL       0
#define I2C3_SMBALERT_IOMUX_SEL    IOMUX

#define QSPI3_SCK_IOF_OVAL     176
#define QSPI3_SCK_IOF_IVAL     176
#define QSPI3_SCK_HS_SEL       0
#define QSPI3_SCK_IOMUX_SEL    IOMUX

#define QSPI3_CS_0_IOF_OVAL     177
#define QSPI3_CS_0_IOF_IVAL     177
#define QSPI3_CS_0_HS_SEL       0
#define QSPI3_CS_0_IOMUX_SEL    IOMUX

#define QSPI3_DQ_0_IOF_OVAL     178
#define QSPI3_DQ_0_IOF_IVAL     178
#define QSPI3_DQ_0_HS_SEL       0
#define QSPI3_DQ_0_IOMUX_SEL    IOMUX

#define QSPI3_DQ_1_IOF_OVAL     179
#define QSPI3_DQ_1_IOF_IVAL     179
#define QSPI3_DQ_1_HS_SEL       0
#define QSPI3_DQ_1_IOMUX_SEL    IOMUX

#define QSPI3_DQ_2_IOF_OVAL     180
#define QSPI3_DQ_2_IOF_IVAL     180
#define QSPI3_DQ_2_HS_SEL       0
#define QSPI3_DQ_2_IOMUX_SEL    IOMUX

#define QSPI3_DQ_3_IOF_OVAL     181
#define QSPI3_DQ_3_IOF_IVAL     181
#define QSPI3_DQ_3_HS_SEL       0
#define QSPI3_DQ_3_IOMUX_SEL    IOMUX

#define QSPI4_SCK_IOF_OVAL     232
#define QSPI4_SCK_IOF_IVAL     232
#define QSPI4_SCK_HS_SEL       0
#define QSPI4_SCK_IOMUX_SEL    IOMUX

#define QSPI4_CS_0_IOF_OVAL     233
#define QSPI4_CS_0_IOF_IVAL     233
#define QSPI4_CS_0_HS_SEL       0
#define QSPI4_CS_0_IOMUX_SEL    IOMUX

#define QSPI4_DQ_0_IOF_OVAL     234
#define QSPI4_DQ_0_IOF_IVAL     234
#define QSPI4_DQ_0_HS_SEL       0
#define QSPI4_DQ_0_IOMUX_SEL    IOMUX

#define QSPI4_DQ_1_IOF_OVAL     235
#define QSPI4_DQ_1_IOF_IVAL     235
#define QSPI4_DQ_1_HS_SEL       0
#define QSPI4_DQ_1_IOMUX_SEL    IOMUX

#define QSPI4_DQ_2_IOF_OVAL     236
#define QSPI4_DQ_2_IOF_IVAL     236
#define QSPI4_DQ_2_HS_SEL       0
#define QSPI4_DQ_2_IOMUX_SEL    IOMUX

#define QSPI4_DQ_3_IOF_OVAL     237
#define QSPI4_DQ_3_IOF_IVAL     237
#define QSPI4_DQ_3_HS_SEL       0
#define QSPI4_DQ_3_IOMUX_SEL    IOMUX

#define QSPI5_SCK_IOF_OVAL     280
#define QSPI5_SCK_IOF_IVAL     280
#define QSPI5_SCK_HS_SEL       0
#define QSPI5_SCK_IOMUX_SEL    IOMUX

#define QSPI5_CS_0_IOF_OVAL     281
#define QSPI5_CS_0_IOF_IVAL     281
#define QSPI5_CS_0_HS_SEL       0
#define QSPI5_CS_0_IOMUX_SEL    IOMUX

#define QSPI5_DQ_0_IOF_OVAL     282
#define QSPI5_DQ_0_IOF_IVAL     282
#define QSPI5_DQ_0_HS_SEL       0
#define QSPI5_DQ_0_IOMUX_SEL    IOMUX

#define QSPI5_DQ_1_IOF_OVAL     283
#define QSPI5_DQ_1_IOF_IVAL     283
#define QSPI5_DQ_1_HS_SEL       0
#define QSPI5_DQ_1_IOMUX_SEL    IOMUX

#define QSPI5_DQ_2_IOF_OVAL     284
#define QSPI5_DQ_2_IOF_IVAL     284
#define QSPI5_DQ_2_HS_SEL       0
#define QSPI5_DQ_2_IOMUX_SEL    IOMUX

#define QSPI5_DQ_3_IOF_OVAL     285
#define QSPI5_DQ_3_IOF_IVAL     285
#define QSPI5_DQ_3_HS_SEL       0
#define QSPI5_DQ_3_IOMUX_SEL    IOMUX

#define XKAN0_XKAN_TX_IOF_OVAL     10
#define XKAN0_XKAN_TX_IOF_IVAL     10
#define XKAN0_XKAN_TX_HS_SEL       0
#define XKAN0_XKAN_TX_IOMUX_SEL    IOMUX

#define XKAN0_XKAN_RX_IOF_OVAL     11
#define XKAN0_XKAN_RX_IOF_IVAL     11
#define XKAN0_XKAN_RX_HS_SEL       0
#define XKAN0_XKAN_RX_IOMUX_SEL    IOMUX

#define XKAN1_XKAN_TX_IOF_OVAL     63
#define XKAN1_XKAN_TX_IOF_IVAL     63
#define XKAN1_XKAN_TX_HS_SEL       0
#define XKAN1_XKAN_TX_IOMUX_SEL    IOMUX

#define XKAN1_XKAN_RX_IOF_OVAL     64
#define XKAN1_XKAN_RX_IOF_IVAL     64
#define XKAN1_XKAN_RX_HS_SEL       0
#define XKAN1_XKAN_RX_IOMUX_SEL    IOMUX

#define XKAN2_XKAN_TX_IOF_OVAL     122
#define XKAN2_XKAN_TX_IOF_IVAL     122
#define XKAN2_XKAN_TX_HS_SEL       0
#define XKAN2_XKAN_TX_IOMUX_SEL    IOMUX

#define XKAN2_XKAN_RX_IOF_OVAL     123
#define XKAN2_XKAN_RX_IOF_IVAL     123
#define XKAN2_XKAN_RX_HS_SEL       0
#define XKAN2_XKAN_RX_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_FS_IOF_OVAL     12
#define SAI0_SAI0_A_FS_IOF_IVAL     12
#define SAI0_SAI0_A_FS_HS_SEL       0
#define SAI0_SAI0_A_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_SCK_IOF_OVAL     13
#define SAI0_SAI0_A_SCK_IOF_IVAL     13
#define SAI0_SAI0_A_SCK_HS_SEL       0
#define SAI0_SAI0_A_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_SD0_IOF_OVAL     14
#define SAI0_SAI0_A_SD0_IOF_IVAL     14
#define SAI0_SAI0_A_SD0_HS_SEL       0
#define SAI0_SAI0_A_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_SD1_IOF_OVAL     15
#define SAI0_SAI0_A_SD1_IOF_IVAL     15
#define SAI0_SAI0_A_SD1_HS_SEL       0
#define SAI0_SAI0_A_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_SD2_IOF_OVAL     16
#define SAI0_SAI0_A_SD2_IOF_IVAL     16
#define SAI0_SAI0_A_SD2_HS_SEL       0
#define SAI0_SAI0_A_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_SD3_IOF_OVAL     17
#define SAI0_SAI0_A_SD3_IOF_IVAL     17
#define SAI0_SAI0_A_SD3_HS_SEL       0
#define SAI0_SAI0_A_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI0_A_MCLK_IOF_OVAL     18
#define SAI0_SAI0_A_MCLK_IOF_IVAL     18
#define SAI0_SAI0_A_MCLK_HS_SEL       0
#define SAI0_SAI0_A_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_FS_IOF_OVAL     65
#define SAI0_SAI0_B_FS_IOF_IVAL     65
#define SAI0_SAI0_B_FS_HS_SEL       0
#define SAI0_SAI0_B_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_SCK_IOF_OVAL     66
#define SAI0_SAI0_B_SCK_IOF_IVAL     66
#define SAI0_SAI0_B_SCK_HS_SEL       0
#define SAI0_SAI0_B_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_SD0_IOF_OVAL     67
#define SAI0_SAI0_B_SD0_IOF_IVAL     67
#define SAI0_SAI0_B_SD0_HS_SEL       0
#define SAI0_SAI0_B_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_SD1_IOF_OVAL     68
#define SAI0_SAI0_B_SD1_IOF_IVAL     68
#define SAI0_SAI0_B_SD1_HS_SEL       0
#define SAI0_SAI0_B_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_SD2_IOF_OVAL     69
#define SAI0_SAI0_B_SD2_IOF_IVAL     69
#define SAI0_SAI0_B_SD2_HS_SEL       0
#define SAI0_SAI0_B_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_SD3_IOF_OVAL     70
#define SAI0_SAI0_B_SD3_IOF_IVAL     70
#define SAI0_SAI0_B_SD3_HS_SEL       0
#define SAI0_SAI0_B_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI0_B_MCLK_IOF_OVAL     71
#define SAI0_SAI0_B_MCLK_IOF_IVAL     71
#define SAI0_SAI0_B_MCLK_HS_SEL       0
#define SAI0_SAI0_B_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_FS_IOF_OVAL     124
#define SAI0_SAI1_A_FS_IOF_IVAL     124
#define SAI0_SAI1_A_FS_HS_SEL       0
#define SAI0_SAI1_A_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_SCK_IOF_OVAL     125
#define SAI0_SAI1_A_SCK_IOF_IVAL     125
#define SAI0_SAI1_A_SCK_HS_SEL       0
#define SAI0_SAI1_A_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_SD0_IOF_OVAL     126
#define SAI0_SAI1_A_SD0_IOF_IVAL     126
#define SAI0_SAI1_A_SD0_HS_SEL       0
#define SAI0_SAI1_A_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_SD1_IOF_OVAL     127
#define SAI0_SAI1_A_SD1_IOF_IVAL     127
#define SAI0_SAI1_A_SD1_HS_SEL       0
#define SAI0_SAI1_A_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_SD2_IOF_OVAL     128
#define SAI0_SAI1_A_SD2_IOF_IVAL     128
#define SAI0_SAI1_A_SD2_HS_SEL       0
#define SAI0_SAI1_A_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_SD3_IOF_OVAL     129
#define SAI0_SAI1_A_SD3_IOF_IVAL     129
#define SAI0_SAI1_A_SD3_HS_SEL       0
#define SAI0_SAI1_A_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI1_A_MCLK_IOF_OVAL     130
#define SAI0_SAI1_A_MCLK_IOF_IVAL     130
#define SAI0_SAI1_A_MCLK_HS_SEL       0
#define SAI0_SAI1_A_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_FS_IOF_OVAL     182
#define SAI0_SAI1_B_FS_IOF_IVAL     182
#define SAI0_SAI1_B_FS_HS_SEL       0
#define SAI0_SAI1_B_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_SCK_IOF_OVAL     183
#define SAI0_SAI1_B_SCK_IOF_IVAL     183
#define SAI0_SAI1_B_SCK_HS_SEL       0
#define SAI0_SAI1_B_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_SD0_IOF_OVAL     184
#define SAI0_SAI1_B_SD0_IOF_IVAL     184
#define SAI0_SAI1_B_SD0_HS_SEL       0
#define SAI0_SAI1_B_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_SD1_IOF_OVAL     185
#define SAI0_SAI1_B_SD1_IOF_IVAL     185
#define SAI0_SAI1_B_SD1_HS_SEL       0
#define SAI0_SAI1_B_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_SD2_IOF_OVAL     186
#define SAI0_SAI1_B_SD2_IOF_IVAL     186
#define SAI0_SAI1_B_SD2_HS_SEL       0
#define SAI0_SAI1_B_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_SD3_IOF_OVAL     187
#define SAI0_SAI1_B_SD3_IOF_IVAL     187
#define SAI0_SAI1_B_SD3_HS_SEL       0
#define SAI0_SAI1_B_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI1_B_MCLK_IOF_OVAL     188
#define SAI0_SAI1_B_MCLK_IOF_IVAL     188
#define SAI0_SAI1_B_MCLK_HS_SEL       0
#define SAI0_SAI1_B_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_FS_IOF_OVAL     238
#define SAI0_SAI2_A_FS_IOF_IVAL     238
#define SAI0_SAI2_A_FS_HS_SEL       0
#define SAI0_SAI2_A_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_SCK_IOF_OVAL     239
#define SAI0_SAI2_A_SCK_IOF_IVAL     239
#define SAI0_SAI2_A_SCK_HS_SEL       0
#define SAI0_SAI2_A_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_SD0_IOF_OVAL     240
#define SAI0_SAI2_A_SD0_IOF_IVAL     240
#define SAI0_SAI2_A_SD0_HS_SEL       0
#define SAI0_SAI2_A_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_SD1_IOF_OVAL     131
#define SAI0_SAI2_A_SD1_IOF_IVAL     131
#define SAI0_SAI2_A_SD1_HS_SEL       0
#define SAI0_SAI2_A_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_SD2_IOF_OVAL     241
#define SAI0_SAI2_A_SD2_IOF_IVAL     241
#define SAI0_SAI2_A_SD2_HS_SEL       0
#define SAI0_SAI2_A_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_SD3_IOF_OVAL     242
#define SAI0_SAI2_A_SD3_IOF_IVAL     242
#define SAI0_SAI2_A_SD3_HS_SEL       0
#define SAI0_SAI2_A_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI2_A_MCLK_IOF_OVAL     243
#define SAI0_SAI2_A_MCLK_IOF_IVAL     243
#define SAI0_SAI2_A_MCLK_HS_SEL       0
#define SAI0_SAI2_A_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_FS_IOF_OVAL     286
#define SAI0_SAI2_B_FS_IOF_IVAL     286
#define SAI0_SAI2_B_FS_HS_SEL       0
#define SAI0_SAI2_B_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_SCK_IOF_OVAL     287
#define SAI0_SAI2_B_SCK_IOF_IVAL     287
#define SAI0_SAI2_B_SCK_HS_SEL       0
#define SAI0_SAI2_B_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_SD0_IOF_OVAL     288
#define SAI0_SAI2_B_SD0_IOF_IVAL     288
#define SAI0_SAI2_B_SD0_HS_SEL       0
#define SAI0_SAI2_B_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_SD1_IOF_OVAL     289
#define SAI0_SAI2_B_SD1_IOF_IVAL     289
#define SAI0_SAI2_B_SD1_HS_SEL       0
#define SAI0_SAI2_B_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_SD2_IOF_OVAL     290
#define SAI0_SAI2_B_SD2_IOF_IVAL     290
#define SAI0_SAI2_B_SD2_HS_SEL       0
#define SAI0_SAI2_B_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_SD3_IOF_OVAL     291
#define SAI0_SAI2_B_SD3_IOF_IVAL     291
#define SAI0_SAI2_B_SD3_HS_SEL       0
#define SAI0_SAI2_B_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI2_B_MCLK_IOF_OVAL     292
#define SAI0_SAI2_B_MCLK_IOF_IVAL     292
#define SAI0_SAI2_B_MCLK_HS_SEL       0
#define SAI0_SAI2_B_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_FS_IOF_OVAL     323
#define SAI0_SAI3_A_FS_IOF_IVAL     323
#define SAI0_SAI3_A_FS_HS_SEL       0
#define SAI0_SAI3_A_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_SCK_IOF_OVAL     324
#define SAI0_SAI3_A_SCK_IOF_IVAL     324
#define SAI0_SAI3_A_SCK_HS_SEL       0
#define SAI0_SAI3_A_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_SD0_IOF_OVAL     325
#define SAI0_SAI3_A_SD0_IOF_IVAL     325
#define SAI0_SAI3_A_SD0_HS_SEL       0
#define SAI0_SAI3_A_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_SD1_IOF_OVAL     326
#define SAI0_SAI3_A_SD1_IOF_IVAL     326
#define SAI0_SAI3_A_SD1_HS_SEL       0
#define SAI0_SAI3_A_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_SD2_IOF_OVAL     327
#define SAI0_SAI3_A_SD2_IOF_IVAL     327
#define SAI0_SAI3_A_SD2_HS_SEL       0
#define SAI0_SAI3_A_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_SD3_IOF_OVAL     328
#define SAI0_SAI3_A_SD3_IOF_IVAL     328
#define SAI0_SAI3_A_SD3_HS_SEL       0
#define SAI0_SAI3_A_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI3_A_MCLK_IOF_OVAL     329
#define SAI0_SAI3_A_MCLK_IOF_IVAL     329
#define SAI0_SAI3_A_MCLK_HS_SEL       0
#define SAI0_SAI3_A_MCLK_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_FS_IOF_OVAL     367
#define SAI0_SAI3_B_FS_IOF_IVAL     367
#define SAI0_SAI3_B_FS_HS_SEL       0
#define SAI0_SAI3_B_FS_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_SCK_IOF_OVAL     368
#define SAI0_SAI3_B_SCK_IOF_IVAL     368
#define SAI0_SAI3_B_SCK_HS_SEL       0
#define SAI0_SAI3_B_SCK_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_SD0_IOF_OVAL     369
#define SAI0_SAI3_B_SD0_IOF_IVAL     369
#define SAI0_SAI3_B_SD0_HS_SEL       0
#define SAI0_SAI3_B_SD0_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_SD1_IOF_OVAL     370
#define SAI0_SAI3_B_SD1_IOF_IVAL     370
#define SAI0_SAI3_B_SD1_HS_SEL       0
#define SAI0_SAI3_B_SD1_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_SD2_IOF_OVAL     371
#define SAI0_SAI3_B_SD2_IOF_IVAL     371
#define SAI0_SAI3_B_SD2_HS_SEL       0
#define SAI0_SAI3_B_SD2_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_SD3_IOF_OVAL     372
#define SAI0_SAI3_B_SD3_IOF_IVAL     372
#define SAI0_SAI3_B_SD3_HS_SEL       0
#define SAI0_SAI3_B_SD3_IOMUX_SEL    IOMUX

#define SAI0_SAI3_B_MCLK_IOF_OVAL     373
#define SAI0_SAI3_B_MCLK_IOF_IVAL     373
#define SAI0_SAI3_B_MCLK_HS_SEL       0
#define SAI0_SAI3_B_MCLK_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_ETR_0_IOF_OVAL     19
#define ADVANCED_TIMER0_TIM_ETR_0_IOF_IVAL     19
#define ADVANCED_TIMER0_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER0_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH1_IOF_OVAL     20
#define ADVANCED_TIMER0_TIM_CH1_IOF_IVAL     20
#define ADVANCED_TIMER0_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH2_IOF_OVAL     21
#define ADVANCED_TIMER0_TIM_CH2_IOF_IVAL     21
#define ADVANCED_TIMER0_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH3_IOF_OVAL     22
#define ADVANCED_TIMER0_TIM_CH3_IOF_IVAL     22
#define ADVANCED_TIMER0_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH4_IOF_OVAL     23
#define ADVANCED_TIMER0_TIM_CH4_IOF_IVAL     23
#define ADVANCED_TIMER0_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_BKIN_0_IOF_OVAL     24
#define ADVANCED_TIMER0_TIM_BKIN_0_IOF_IVAL     24
#define ADVANCED_TIMER0_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER0_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_BKIN2_0_IOF_OVAL     25
#define ADVANCED_TIMER0_TIM_BKIN2_0_IOF_IVAL     25
#define ADVANCED_TIMER0_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER0_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH1N_IOF_OVAL     26
#define ADVANCED_TIMER0_TIM_CH1N_IOF_IVAL     26
#define ADVANCED_TIMER0_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH2N_IOF_OVAL     27
#define ADVANCED_TIMER0_TIM_CH2N_IOF_IVAL     27
#define ADVANCED_TIMER0_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER0_TIM_CH3N_IOF_OVAL     28
#define ADVANCED_TIMER0_TIM_CH3N_IOF_IVAL     28
#define ADVANCED_TIMER0_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER0_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_ETR_0_IOF_OVAL     72
#define ADVANCED_TIMER1_TIM_ETR_0_IOF_IVAL     72
#define ADVANCED_TIMER1_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER1_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH1_IOF_OVAL     73
#define ADVANCED_TIMER1_TIM_CH1_IOF_IVAL     73
#define ADVANCED_TIMER1_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH2_IOF_OVAL     74
#define ADVANCED_TIMER1_TIM_CH2_IOF_IVAL     74
#define ADVANCED_TIMER1_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH3_IOF_OVAL     75
#define ADVANCED_TIMER1_TIM_CH3_IOF_IVAL     75
#define ADVANCED_TIMER1_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH4_IOF_OVAL     76
#define ADVANCED_TIMER1_TIM_CH4_IOF_IVAL     76
#define ADVANCED_TIMER1_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_BKIN_0_IOF_OVAL     77
#define ADVANCED_TIMER1_TIM_BKIN_0_IOF_IVAL     77
#define ADVANCED_TIMER1_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER1_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_BKIN2_0_IOF_OVAL     78
#define ADVANCED_TIMER1_TIM_BKIN2_0_IOF_IVAL     78
#define ADVANCED_TIMER1_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER1_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH1N_IOF_OVAL     79
#define ADVANCED_TIMER1_TIM_CH1N_IOF_IVAL     79
#define ADVANCED_TIMER1_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH2N_IOF_OVAL     80
#define ADVANCED_TIMER1_TIM_CH2N_IOF_IVAL     80
#define ADVANCED_TIMER1_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER1_TIM_CH3N_IOF_OVAL     81
#define ADVANCED_TIMER1_TIM_CH3N_IOF_IVAL     81
#define ADVANCED_TIMER1_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER1_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_ETR_0_IOF_OVAL     132
#define ADVANCED_TIMER2_TIM_ETR_0_IOF_IVAL     132
#define ADVANCED_TIMER2_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER2_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH1_IOF_OVAL     133
#define ADVANCED_TIMER2_TIM_CH1_IOF_IVAL     133
#define ADVANCED_TIMER2_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH2_IOF_OVAL     134
#define ADVANCED_TIMER2_TIM_CH2_IOF_IVAL     134
#define ADVANCED_TIMER2_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH3_IOF_OVAL     135
#define ADVANCED_TIMER2_TIM_CH3_IOF_IVAL     135
#define ADVANCED_TIMER2_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH4_IOF_OVAL     136
#define ADVANCED_TIMER2_TIM_CH4_IOF_IVAL     136
#define ADVANCED_TIMER2_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_BKIN_0_IOF_OVAL     137
#define ADVANCED_TIMER2_TIM_BKIN_0_IOF_IVAL     137
#define ADVANCED_TIMER2_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER2_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_BKIN2_0_IOF_OVAL     138
#define ADVANCED_TIMER2_TIM_BKIN2_0_IOF_IVAL     138
#define ADVANCED_TIMER2_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER2_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH1N_IOF_OVAL     139
#define ADVANCED_TIMER2_TIM_CH1N_IOF_IVAL     139
#define ADVANCED_TIMER2_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH2N_IOF_OVAL     140
#define ADVANCED_TIMER2_TIM_CH2N_IOF_IVAL     140
#define ADVANCED_TIMER2_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER2_TIM_CH3N_IOF_OVAL     141
#define ADVANCED_TIMER2_TIM_CH3N_IOF_IVAL     141
#define ADVANCED_TIMER2_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER2_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_ETR_0_IOF_OVAL     189
#define ADVANCED_TIMER3_TIM_ETR_0_IOF_IVAL     189
#define ADVANCED_TIMER3_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER3_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH1_IOF_OVAL     190
#define ADVANCED_TIMER3_TIM_CH1_IOF_IVAL     190
#define ADVANCED_TIMER3_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH2_IOF_OVAL     191
#define ADVANCED_TIMER3_TIM_CH2_IOF_IVAL     191
#define ADVANCED_TIMER3_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH3_IOF_OVAL     192
#define ADVANCED_TIMER3_TIM_CH3_IOF_IVAL     192
#define ADVANCED_TIMER3_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH4_IOF_OVAL     193
#define ADVANCED_TIMER3_TIM_CH4_IOF_IVAL     193
#define ADVANCED_TIMER3_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_BKIN_0_IOF_OVAL     194
#define ADVANCED_TIMER3_TIM_BKIN_0_IOF_IVAL     194
#define ADVANCED_TIMER3_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER3_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_BKIN2_0_IOF_OVAL     195
#define ADVANCED_TIMER3_TIM_BKIN2_0_IOF_IVAL     195
#define ADVANCED_TIMER3_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER3_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH1N_IOF_OVAL     196
#define ADVANCED_TIMER3_TIM_CH1N_IOF_IVAL     196
#define ADVANCED_TIMER3_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH2N_IOF_OVAL     197
#define ADVANCED_TIMER3_TIM_CH2N_IOF_IVAL     197
#define ADVANCED_TIMER3_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER3_TIM_CH3N_IOF_OVAL     198
#define ADVANCED_TIMER3_TIM_CH3N_IOF_IVAL     198
#define ADVANCED_TIMER3_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER3_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_ETR_0_IOF_OVAL     244
#define ADVANCED_TIMER4_TIM_ETR_0_IOF_IVAL     244
#define ADVANCED_TIMER4_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER4_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH1_IOF_OVAL     245
#define ADVANCED_TIMER4_TIM_CH1_IOF_IVAL     245
#define ADVANCED_TIMER4_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH2_IOF_OVAL     246
#define ADVANCED_TIMER4_TIM_CH2_IOF_IVAL     246
#define ADVANCED_TIMER4_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH3_IOF_OVAL     247
#define ADVANCED_TIMER4_TIM_CH3_IOF_IVAL     247
#define ADVANCED_TIMER4_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH4_IOF_OVAL     248
#define ADVANCED_TIMER4_TIM_CH4_IOF_IVAL     248
#define ADVANCED_TIMER4_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_BKIN_0_IOF_OVAL     249
#define ADVANCED_TIMER4_TIM_BKIN_0_IOF_IVAL     249
#define ADVANCED_TIMER4_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER4_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_BKIN2_0_IOF_OVAL     250
#define ADVANCED_TIMER4_TIM_BKIN2_0_IOF_IVAL     250
#define ADVANCED_TIMER4_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER4_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH1N_IOF_OVAL     251
#define ADVANCED_TIMER4_TIM_CH1N_IOF_IVAL     251
#define ADVANCED_TIMER4_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH2N_IOF_OVAL     252
#define ADVANCED_TIMER4_TIM_CH2N_IOF_IVAL     252
#define ADVANCED_TIMER4_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER4_TIM_CH3N_IOF_OVAL     253
#define ADVANCED_TIMER4_TIM_CH3N_IOF_IVAL     253
#define ADVANCED_TIMER4_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER4_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_ETR_0_IOF_OVAL     293
#define ADVANCED_TIMER5_TIM_ETR_0_IOF_IVAL     293
#define ADVANCED_TIMER5_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER5_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH1_IOF_OVAL     294
#define ADVANCED_TIMER5_TIM_CH1_IOF_IVAL     294
#define ADVANCED_TIMER5_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH2_IOF_OVAL     295
#define ADVANCED_TIMER5_TIM_CH2_IOF_IVAL     295
#define ADVANCED_TIMER5_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH3_IOF_OVAL     296
#define ADVANCED_TIMER5_TIM_CH3_IOF_IVAL     296
#define ADVANCED_TIMER5_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH4_IOF_OVAL     297
#define ADVANCED_TIMER5_TIM_CH4_IOF_IVAL     297
#define ADVANCED_TIMER5_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_BKIN_0_IOF_OVAL     298
#define ADVANCED_TIMER5_TIM_BKIN_0_IOF_IVAL     298
#define ADVANCED_TIMER5_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER5_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_BKIN2_0_IOF_OVAL     299
#define ADVANCED_TIMER5_TIM_BKIN2_0_IOF_IVAL     299
#define ADVANCED_TIMER5_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER5_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH1N_IOF_OVAL     300
#define ADVANCED_TIMER5_TIM_CH1N_IOF_IVAL     300
#define ADVANCED_TIMER5_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH2N_IOF_OVAL     301
#define ADVANCED_TIMER5_TIM_CH2N_IOF_IVAL     301
#define ADVANCED_TIMER5_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER5_TIM_CH3N_IOF_OVAL     302
#define ADVANCED_TIMER5_TIM_CH3N_IOF_IVAL     302
#define ADVANCED_TIMER5_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER5_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_ETR_0_IOF_OVAL     330
#define ADVANCED_TIMER6_TIM_ETR_0_IOF_IVAL     330
#define ADVANCED_TIMER6_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER6_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH1_IOF_OVAL     331
#define ADVANCED_TIMER6_TIM_CH1_IOF_IVAL     331
#define ADVANCED_TIMER6_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH2_IOF_OVAL     332
#define ADVANCED_TIMER6_TIM_CH2_IOF_IVAL     332
#define ADVANCED_TIMER6_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH3_IOF_OVAL     333
#define ADVANCED_TIMER6_TIM_CH3_IOF_IVAL     333
#define ADVANCED_TIMER6_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH4_IOF_OVAL     334
#define ADVANCED_TIMER6_TIM_CH4_IOF_IVAL     334
#define ADVANCED_TIMER6_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_BKIN_0_IOF_OVAL     335
#define ADVANCED_TIMER6_TIM_BKIN_0_IOF_IVAL     335
#define ADVANCED_TIMER6_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER6_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_BKIN2_0_IOF_OVAL     336
#define ADVANCED_TIMER6_TIM_BKIN2_0_IOF_IVAL     336
#define ADVANCED_TIMER6_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER6_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH1N_IOF_OVAL     337
#define ADVANCED_TIMER6_TIM_CH1N_IOF_IVAL     337
#define ADVANCED_TIMER6_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH2N_IOF_OVAL     338
#define ADVANCED_TIMER6_TIM_CH2N_IOF_IVAL     338
#define ADVANCED_TIMER6_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER6_TIM_CH3N_IOF_OVAL     339
#define ADVANCED_TIMER6_TIM_CH3N_IOF_IVAL     339
#define ADVANCED_TIMER6_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER6_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_ETR_0_IOF_OVAL     374
#define ADVANCED_TIMER7_TIM_ETR_0_IOF_IVAL     374
#define ADVANCED_TIMER7_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER7_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH1_IOF_OVAL     375
#define ADVANCED_TIMER7_TIM_CH1_IOF_IVAL     375
#define ADVANCED_TIMER7_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH2_IOF_OVAL     376
#define ADVANCED_TIMER7_TIM_CH2_IOF_IVAL     376
#define ADVANCED_TIMER7_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH3_IOF_OVAL     377
#define ADVANCED_TIMER7_TIM_CH3_IOF_IVAL     377
#define ADVANCED_TIMER7_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH4_IOF_OVAL     378
#define ADVANCED_TIMER7_TIM_CH4_IOF_IVAL     378
#define ADVANCED_TIMER7_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_BKIN_0_IOF_OVAL     379
#define ADVANCED_TIMER7_TIM_BKIN_0_IOF_IVAL     379
#define ADVANCED_TIMER7_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER7_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_BKIN2_0_IOF_OVAL     380
#define ADVANCED_TIMER7_TIM_BKIN2_0_IOF_IVAL     380
#define ADVANCED_TIMER7_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER7_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH1N_IOF_OVAL     381
#define ADVANCED_TIMER7_TIM_CH1N_IOF_IVAL     381
#define ADVANCED_TIMER7_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH2N_IOF_OVAL     382
#define ADVANCED_TIMER7_TIM_CH2N_IOF_IVAL     382
#define ADVANCED_TIMER7_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER7_TIM_CH3N_IOF_OVAL     383
#define ADVANCED_TIMER7_TIM_CH3N_IOF_IVAL     383
#define ADVANCED_TIMER7_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER7_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_ETR_0_IOF_OVAL     29
#define ADVANCED_TIMER8_TIM_ETR_0_IOF_IVAL     29
#define ADVANCED_TIMER8_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER8_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH1_IOF_OVAL     30
#define ADVANCED_TIMER8_TIM_CH1_IOF_IVAL     30
#define ADVANCED_TIMER8_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH2_IOF_OVAL     31
#define ADVANCED_TIMER8_TIM_CH2_IOF_IVAL     31
#define ADVANCED_TIMER8_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH3_IOF_OVAL     32
#define ADVANCED_TIMER8_TIM_CH3_IOF_IVAL     32
#define ADVANCED_TIMER8_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH4_IOF_OVAL     33
#define ADVANCED_TIMER8_TIM_CH4_IOF_IVAL     33
#define ADVANCED_TIMER8_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_BKIN_0_IOF_OVAL     34
#define ADVANCED_TIMER8_TIM_BKIN_0_IOF_IVAL     34
#define ADVANCED_TIMER8_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER8_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_BKIN2_0_IOF_OVAL     35
#define ADVANCED_TIMER8_TIM_BKIN2_0_IOF_IVAL     35
#define ADVANCED_TIMER8_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER8_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH1N_IOF_OVAL     36
#define ADVANCED_TIMER8_TIM_CH1N_IOF_IVAL     36
#define ADVANCED_TIMER8_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH2N_IOF_OVAL     37
#define ADVANCED_TIMER8_TIM_CH2N_IOF_IVAL     37
#define ADVANCED_TIMER8_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER8_TIM_CH3N_IOF_OVAL     38
#define ADVANCED_TIMER8_TIM_CH3N_IOF_IVAL     38
#define ADVANCED_TIMER8_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER8_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_ETR_0_IOF_OVAL     82
#define ADVANCED_TIMER9_TIM_ETR_0_IOF_IVAL     82
#define ADVANCED_TIMER9_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER9_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH1_IOF_OVAL     83
#define ADVANCED_TIMER9_TIM_CH1_IOF_IVAL     83
#define ADVANCED_TIMER9_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH2_IOF_OVAL     84
#define ADVANCED_TIMER9_TIM_CH2_IOF_IVAL     84
#define ADVANCED_TIMER9_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH3_IOF_OVAL     85
#define ADVANCED_TIMER9_TIM_CH3_IOF_IVAL     85
#define ADVANCED_TIMER9_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH4_IOF_OVAL     86
#define ADVANCED_TIMER9_TIM_CH4_IOF_IVAL     86
#define ADVANCED_TIMER9_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_BKIN_0_IOF_OVAL     87
#define ADVANCED_TIMER9_TIM_BKIN_0_IOF_IVAL     87
#define ADVANCED_TIMER9_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER9_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_BKIN2_0_IOF_OVAL     88
#define ADVANCED_TIMER9_TIM_BKIN2_0_IOF_IVAL     88
#define ADVANCED_TIMER9_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER9_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH1N_IOF_OVAL     89
#define ADVANCED_TIMER9_TIM_CH1N_IOF_IVAL     89
#define ADVANCED_TIMER9_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH2N_IOF_OVAL     90
#define ADVANCED_TIMER9_TIM_CH2N_IOF_IVAL     90
#define ADVANCED_TIMER9_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER9_TIM_CH3N_IOF_OVAL     91
#define ADVANCED_TIMER9_TIM_CH3N_IOF_IVAL     91
#define ADVANCED_TIMER9_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER9_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_ETR_0_IOF_OVAL     142
#define ADVANCED_TIMER10_TIM_ETR_0_IOF_IVAL     142
#define ADVANCED_TIMER10_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER10_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH1_IOF_OVAL     143
#define ADVANCED_TIMER10_TIM_CH1_IOF_IVAL     143
#define ADVANCED_TIMER10_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH2_IOF_OVAL     144
#define ADVANCED_TIMER10_TIM_CH2_IOF_IVAL     144
#define ADVANCED_TIMER10_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH3_IOF_OVAL     145
#define ADVANCED_TIMER10_TIM_CH3_IOF_IVAL     145
#define ADVANCED_TIMER10_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH4_IOF_OVAL     146
#define ADVANCED_TIMER10_TIM_CH4_IOF_IVAL     146
#define ADVANCED_TIMER10_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_BKIN_0_IOF_OVAL     147
#define ADVANCED_TIMER10_TIM_BKIN_0_IOF_IVAL     147
#define ADVANCED_TIMER10_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER10_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_BKIN2_0_IOF_OVAL     148
#define ADVANCED_TIMER10_TIM_BKIN2_0_IOF_IVAL     148
#define ADVANCED_TIMER10_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER10_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH1N_IOF_OVAL     149
#define ADVANCED_TIMER10_TIM_CH1N_IOF_IVAL     149
#define ADVANCED_TIMER10_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH2N_IOF_OVAL     150
#define ADVANCED_TIMER10_TIM_CH2N_IOF_IVAL     150
#define ADVANCED_TIMER10_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER10_TIM_CH3N_IOF_OVAL     151
#define ADVANCED_TIMER10_TIM_CH3N_IOF_IVAL     151
#define ADVANCED_TIMER10_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER10_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_ETR_0_IOF_OVAL     199
#define ADVANCED_TIMER11_TIM_ETR_0_IOF_IVAL     199
#define ADVANCED_TIMER11_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER11_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH1_IOF_OVAL     200
#define ADVANCED_TIMER11_TIM_CH1_IOF_IVAL     200
#define ADVANCED_TIMER11_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH2_IOF_OVAL     201
#define ADVANCED_TIMER11_TIM_CH2_IOF_IVAL     201
#define ADVANCED_TIMER11_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH3_IOF_OVAL     202
#define ADVANCED_TIMER11_TIM_CH3_IOF_IVAL     202
#define ADVANCED_TIMER11_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH4_IOF_OVAL     203
#define ADVANCED_TIMER11_TIM_CH4_IOF_IVAL     203
#define ADVANCED_TIMER11_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_BKIN_0_IOF_OVAL     204
#define ADVANCED_TIMER11_TIM_BKIN_0_IOF_IVAL     204
#define ADVANCED_TIMER11_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER11_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_BKIN2_0_IOF_OVAL     205
#define ADVANCED_TIMER11_TIM_BKIN2_0_IOF_IVAL     205
#define ADVANCED_TIMER11_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER11_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH1N_IOF_OVAL     206
#define ADVANCED_TIMER11_TIM_CH1N_IOF_IVAL     206
#define ADVANCED_TIMER11_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH2N_IOF_OVAL     207
#define ADVANCED_TIMER11_TIM_CH2N_IOF_IVAL     207
#define ADVANCED_TIMER11_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER11_TIM_CH3N_IOF_OVAL     208
#define ADVANCED_TIMER11_TIM_CH3N_IOF_IVAL     208
#define ADVANCED_TIMER11_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER11_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_ETR_0_IOF_OVAL     254
#define ADVANCED_TIMER12_TIM_ETR_0_IOF_IVAL     254
#define ADVANCED_TIMER12_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER12_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH1_IOF_OVAL     255
#define ADVANCED_TIMER12_TIM_CH1_IOF_IVAL     255
#define ADVANCED_TIMER12_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH2_IOF_OVAL     256
#define ADVANCED_TIMER12_TIM_CH2_IOF_IVAL     256
#define ADVANCED_TIMER12_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH3_IOF_OVAL     257
#define ADVANCED_TIMER12_TIM_CH3_IOF_IVAL     257
#define ADVANCED_TIMER12_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH4_IOF_OVAL     258
#define ADVANCED_TIMER12_TIM_CH4_IOF_IVAL     258
#define ADVANCED_TIMER12_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_BKIN_0_IOF_OVAL     259
#define ADVANCED_TIMER12_TIM_BKIN_0_IOF_IVAL     259
#define ADVANCED_TIMER12_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER12_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_BKIN2_0_IOF_OVAL     260
#define ADVANCED_TIMER12_TIM_BKIN2_0_IOF_IVAL     260
#define ADVANCED_TIMER12_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER12_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH1N_IOF_OVAL     261
#define ADVANCED_TIMER12_TIM_CH1N_IOF_IVAL     261
#define ADVANCED_TIMER12_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH2N_IOF_OVAL     262
#define ADVANCED_TIMER12_TIM_CH2N_IOF_IVAL     262
#define ADVANCED_TIMER12_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER12_TIM_CH3N_IOF_OVAL     263
#define ADVANCED_TIMER12_TIM_CH3N_IOF_IVAL     263
#define ADVANCED_TIMER12_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER12_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_ETR_0_IOF_OVAL     303
#define ADVANCED_TIMER13_TIM_ETR_0_IOF_IVAL     303
#define ADVANCED_TIMER13_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER13_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH1_IOF_OVAL     304
#define ADVANCED_TIMER13_TIM_CH1_IOF_IVAL     304
#define ADVANCED_TIMER13_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH2_IOF_OVAL     305
#define ADVANCED_TIMER13_TIM_CH2_IOF_IVAL     305
#define ADVANCED_TIMER13_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH3_IOF_OVAL     306
#define ADVANCED_TIMER13_TIM_CH3_IOF_IVAL     306
#define ADVANCED_TIMER13_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH4_IOF_OVAL     307
#define ADVANCED_TIMER13_TIM_CH4_IOF_IVAL     307
#define ADVANCED_TIMER13_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_BKIN_0_IOF_OVAL     308
#define ADVANCED_TIMER13_TIM_BKIN_0_IOF_IVAL     308
#define ADVANCED_TIMER13_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER13_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_BKIN2_0_IOF_OVAL     309
#define ADVANCED_TIMER13_TIM_BKIN2_0_IOF_IVAL     309
#define ADVANCED_TIMER13_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER13_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH1N_IOF_OVAL     310
#define ADVANCED_TIMER13_TIM_CH1N_IOF_IVAL     310
#define ADVANCED_TIMER13_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH2N_IOF_OVAL     311
#define ADVANCED_TIMER13_TIM_CH2N_IOF_IVAL     311
#define ADVANCED_TIMER13_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER13_TIM_CH3N_IOF_OVAL     312
#define ADVANCED_TIMER13_TIM_CH3N_IOF_IVAL     312
#define ADVANCED_TIMER13_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER13_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_ETR_0_IOF_OVAL     340
#define ADVANCED_TIMER14_TIM_ETR_0_IOF_IVAL     340
#define ADVANCED_TIMER14_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER14_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH1_IOF_OVAL     341
#define ADVANCED_TIMER14_TIM_CH1_IOF_IVAL     341
#define ADVANCED_TIMER14_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH2_IOF_OVAL     342
#define ADVANCED_TIMER14_TIM_CH2_IOF_IVAL     342
#define ADVANCED_TIMER14_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH3_IOF_OVAL     343
#define ADVANCED_TIMER14_TIM_CH3_IOF_IVAL     343
#define ADVANCED_TIMER14_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH4_IOF_OVAL     344
#define ADVANCED_TIMER14_TIM_CH4_IOF_IVAL     344
#define ADVANCED_TIMER14_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_BKIN_0_IOF_OVAL     345
#define ADVANCED_TIMER14_TIM_BKIN_0_IOF_IVAL     345
#define ADVANCED_TIMER14_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER14_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_BKIN2_0_IOF_OVAL     346
#define ADVANCED_TIMER14_TIM_BKIN2_0_IOF_IVAL     346
#define ADVANCED_TIMER14_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER14_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH1N_IOF_OVAL     347
#define ADVANCED_TIMER14_TIM_CH1N_IOF_IVAL     347
#define ADVANCED_TIMER14_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH2N_IOF_OVAL     348
#define ADVANCED_TIMER14_TIM_CH2N_IOF_IVAL     348
#define ADVANCED_TIMER14_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER14_TIM_CH3N_IOF_OVAL     349
#define ADVANCED_TIMER14_TIM_CH3N_IOF_IVAL     349
#define ADVANCED_TIMER14_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER14_TIM_CH3N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_ETR_0_IOF_OVAL     384
#define ADVANCED_TIMER15_TIM_ETR_0_IOF_IVAL     384
#define ADVANCED_TIMER15_TIM_ETR_0_HS_SEL       0
#define ADVANCED_TIMER15_TIM_ETR_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH1_IOF_OVAL     385
#define ADVANCED_TIMER15_TIM_CH1_IOF_IVAL     385
#define ADVANCED_TIMER15_TIM_CH1_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH1_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH2_IOF_OVAL     386
#define ADVANCED_TIMER15_TIM_CH2_IOF_IVAL     386
#define ADVANCED_TIMER15_TIM_CH2_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH2_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH3_IOF_OVAL     387
#define ADVANCED_TIMER15_TIM_CH3_IOF_IVAL     387
#define ADVANCED_TIMER15_TIM_CH3_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH3_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH4_IOF_OVAL     388
#define ADVANCED_TIMER15_TIM_CH4_IOF_IVAL     388
#define ADVANCED_TIMER15_TIM_CH4_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH4_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_BKIN_0_IOF_OVAL     389
#define ADVANCED_TIMER15_TIM_BKIN_0_IOF_IVAL     389
#define ADVANCED_TIMER15_TIM_BKIN_0_HS_SEL       0
#define ADVANCED_TIMER15_TIM_BKIN_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_BKIN2_0_IOF_OVAL     390
#define ADVANCED_TIMER15_TIM_BKIN2_0_IOF_IVAL     390
#define ADVANCED_TIMER15_TIM_BKIN2_0_HS_SEL       0
#define ADVANCED_TIMER15_TIM_BKIN2_0_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH1N_IOF_OVAL     391
#define ADVANCED_TIMER15_TIM_CH1N_IOF_IVAL     391
#define ADVANCED_TIMER15_TIM_CH1N_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH1N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH2N_IOF_OVAL     392
#define ADVANCED_TIMER15_TIM_CH2N_IOF_IVAL     392
#define ADVANCED_TIMER15_TIM_CH2N_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH2N_IOMUX_SEL    IOMUX

#define ADVANCED_TIMER15_TIM_CH3N_IOF_OVAL     393
#define ADVANCED_TIMER15_TIM_CH3N_IOF_IVAL     393
#define ADVANCED_TIMER15_TIM_CH3N_HS_SEL       0
#define ADVANCED_TIMER15_TIM_CH3N_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_0_IOF_OVAL     39
#define LGPIO0_IO_PORT_PINS_0_IOF_IVAL     39
#define LGPIO0_IO_PORT_PINS_0_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_0_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_1_IOF_OVAL     40
#define LGPIO0_IO_PORT_PINS_1_IOF_IVAL     40
#define LGPIO0_IO_PORT_PINS_1_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_1_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_2_IOF_OVAL     41
#define LGPIO0_IO_PORT_PINS_2_IOF_IVAL     41
#define LGPIO0_IO_PORT_PINS_2_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_2_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_3_IOF_OVAL     42
#define LGPIO0_IO_PORT_PINS_3_IOF_IVAL     42
#define LGPIO0_IO_PORT_PINS_3_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_3_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_4_IOF_OVAL     92
#define LGPIO0_IO_PORT_PINS_4_IOF_IVAL     92
#define LGPIO0_IO_PORT_PINS_4_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_4_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_5_IOF_OVAL     93
#define LGPIO0_IO_PORT_PINS_5_IOF_IVAL     93
#define LGPIO0_IO_PORT_PINS_5_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_5_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_6_IOF_OVAL     94
#define LGPIO0_IO_PORT_PINS_6_IOF_IVAL     94
#define LGPIO0_IO_PORT_PINS_6_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_6_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_7_IOF_OVAL     95
#define LGPIO0_IO_PORT_PINS_7_IOF_IVAL     95
#define LGPIO0_IO_PORT_PINS_7_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_7_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_8_IOF_OVAL     152
#define LGPIO0_IO_PORT_PINS_8_IOF_IVAL     152
#define LGPIO0_IO_PORT_PINS_8_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_8_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_9_IOF_OVAL     153
#define LGPIO0_IO_PORT_PINS_9_IOF_IVAL     153
#define LGPIO0_IO_PORT_PINS_9_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_9_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_10_IOF_OVAL     154
#define LGPIO0_IO_PORT_PINS_10_IOF_IVAL     154
#define LGPIO0_IO_PORT_PINS_10_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_10_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_11_IOF_OVAL     155
#define LGPIO0_IO_PORT_PINS_11_IOF_IVAL     155
#define LGPIO0_IO_PORT_PINS_11_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_11_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_12_IOF_OVAL     209
#define LGPIO0_IO_PORT_PINS_12_IOF_IVAL     209
#define LGPIO0_IO_PORT_PINS_12_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_12_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_13_IOF_OVAL     210
#define LGPIO0_IO_PORT_PINS_13_IOF_IVAL     210
#define LGPIO0_IO_PORT_PINS_13_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_13_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_14_IOF_OVAL     211
#define LGPIO0_IO_PORT_PINS_14_IOF_IVAL     211
#define LGPIO0_IO_PORT_PINS_14_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_14_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_15_IOF_OVAL     212
#define LGPIO0_IO_PORT_PINS_15_IOF_IVAL     212
#define LGPIO0_IO_PORT_PINS_15_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_15_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_16_IOF_OVAL     264
#define LGPIO0_IO_PORT_PINS_16_IOF_IVAL     264
#define LGPIO0_IO_PORT_PINS_16_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_16_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_17_IOF_OVAL     265
#define LGPIO0_IO_PORT_PINS_17_IOF_IVAL     265
#define LGPIO0_IO_PORT_PINS_17_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_17_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_18_IOF_OVAL     266
#define LGPIO0_IO_PORT_PINS_18_IOF_IVAL     266
#define LGPIO0_IO_PORT_PINS_18_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_18_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_19_IOF_OVAL     267
#define LGPIO0_IO_PORT_PINS_19_IOF_IVAL     267
#define LGPIO0_IO_PORT_PINS_19_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_19_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_20_IOF_OVAL     313
#define LGPIO0_IO_PORT_PINS_20_IOF_IVAL     313
#define LGPIO0_IO_PORT_PINS_20_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_20_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_21_IOF_OVAL     314
#define LGPIO0_IO_PORT_PINS_21_IOF_IVAL     314
#define LGPIO0_IO_PORT_PINS_21_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_21_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_22_IOF_OVAL     315
#define LGPIO0_IO_PORT_PINS_22_IOF_IVAL     315
#define LGPIO0_IO_PORT_PINS_22_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_22_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_23_IOF_OVAL     316
#define LGPIO0_IO_PORT_PINS_23_IOF_IVAL     316
#define LGPIO0_IO_PORT_PINS_23_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_23_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_24_IOF_OVAL     350
#define LGPIO0_IO_PORT_PINS_24_IOF_IVAL     350
#define LGPIO0_IO_PORT_PINS_24_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_24_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_25_IOF_OVAL     351
#define LGPIO0_IO_PORT_PINS_25_IOF_IVAL     351
#define LGPIO0_IO_PORT_PINS_25_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_25_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_26_IOF_OVAL     352
#define LGPIO0_IO_PORT_PINS_26_IOF_IVAL     352
#define LGPIO0_IO_PORT_PINS_26_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_26_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_27_IOF_OVAL     353
#define LGPIO0_IO_PORT_PINS_27_IOF_IVAL     353
#define LGPIO0_IO_PORT_PINS_27_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_27_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_28_IOF_OVAL     394
#define LGPIO0_IO_PORT_PINS_28_IOF_IVAL     394
#define LGPIO0_IO_PORT_PINS_28_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_28_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_29_IOF_OVAL     395
#define LGPIO0_IO_PORT_PINS_29_IOF_IVAL     395
#define LGPIO0_IO_PORT_PINS_29_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_29_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_30_IOF_OVAL     396
#define LGPIO0_IO_PORT_PINS_30_IOF_IVAL     396
#define LGPIO0_IO_PORT_PINS_30_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_30_IOMUX_SEL    IOMUX

#define LGPIO0_IO_PORT_PINS_31_IOF_OVAL     397
#define LGPIO0_IO_PORT_PINS_31_IOF_IVAL     397
#define LGPIO0_IO_PORT_PINS_31_HS_SEL       0
#define LGPIO0_IO_PORT_PINS_31_IOMUX_SEL    IOMUX

#define I2C2ICB0_I2C2ICB_SCL_IOF_OVAL     96
#define I2C2ICB0_I2C2ICB_SCL_IOF_IVAL     96
#define I2C2ICB0_I2C2ICB_SCL_HS_SEL       0
#define I2C2ICB0_I2C2ICB_SCL_IOMUX_SEL    IOMUX

#define I2C2ICB0_I2C2ICB_SDA_IOF_OVAL     97
#define I2C2ICB0_I2C2ICB_SDA_IOF_IVAL     97
#define I2C2ICB0_I2C2ICB_SDA_HS_SEL       0
#define I2C2ICB0_I2C2ICB_SDA_IOMUX_SEL    IOMUX

#define I3C0_SCL_IOF_OVAL     354
#define I3C0_SCL_IOF_IVAL     354
#define I3C0_SCL_HS_SEL       0
#define I3C0_SCL_IOMUX_SEL    IOMUX

#define I3C0_SDA_IOF_OVAL     355
#define I3C0_SDA_IOF_IVAL     355
#define I3C0_SDA_HS_SEL       0
#define I3C0_SDA_IOMUX_SEL    IOMUX

#define I3C0_SMBALERT_IOF_OVAL     356
#define I3C0_SMBALERT_IOF_IVAL     356
#define I3C0_SMBALERT_HS_SEL       0
#define I3C0_SMBALERT_IOMUX_SEL    IOMUX

#define MDIOS0_MDIOS_IOF_OVAL     398
#define MDIOS0_MDIOS_IOF_IVAL     398
#define MDIOS0_MDIOS_HS_SEL       0
#define MDIOS0_MDIOS_IOMUX_SEL    IOMUX

#define MDIOS0_MDC_IOF_OVAL     399
#define MDIOS0_MDC_IOF_IVAL     399
#define MDIOS0_MDC_HS_SEL       0
#define MDIOS0_MDC_IOMUX_SEL    IOMUX

#define SPDIFRX0_SPDIFRX_IN1_IOF_OVAL     43
#define SPDIFRX0_SPDIFRX_IN1_IOF_IVAL     43
#define SPDIFRX0_SPDIFRX_IN1_HS_SEL       0
#define SPDIFRX0_SPDIFRX_IN1_IOMUX_SEL    IOMUX

#define SPDIFRX0_SPDIFRX_IN2_IOF_OVAL     98
#define SPDIFRX0_SPDIFRX_IN2_IOF_IVAL     98
#define SPDIFRX0_SPDIFRX_IN2_HS_SEL       0
#define SPDIFRX0_SPDIFRX_IN2_IOMUX_SEL    IOMUX

#define SPDIFRX0_SPDIFRX_IN3_IOF_OVAL     156
#define SPDIFRX0_SPDIFRX_IN3_IOF_IVAL     156
#define SPDIFRX0_SPDIFRX_IN3_HS_SEL       0
#define SPDIFRX0_SPDIFRX_IN3_IOMUX_SEL    IOMUX

#define SPDIFRX0_SPDIFRX_IN4_IOF_OVAL     213
#define SPDIFRX0_SPDIFRX_IN4_IOF_IVAL     213
#define SPDIFRX0_SPDIFRX_IN4_HS_SEL       0
#define SPDIFRX0_SPDIFRX_IN4_IOMUX_SEL    IOMUX

#define SWPMI0_SWP_TX_IOF_OVAL     99
#define SWPMI0_SWP_TX_IOF_IVAL     99
#define SWPMI0_SWP_TX_HS_SEL       0
#define SWPMI0_SWP_TX_IOMUX_SEL    IOMUX

#define SWPMI0_SWP_SUSPEND_IOF_OVAL     100
#define SWPMI0_SWP_SUSPEND_IOF_IVAL     100
#define SWPMI0_SWP_SUSPEND_HS_SEL       0
#define SWPMI0_SWP_SUSPEND_IOMUX_SEL    IOMUX

#define SWPMI0_SWP_RX_IOF_OVAL     101
#define SWPMI0_SWP_RX_IOF_IVAL     101
#define SWPMI0_SWP_RX_HS_SEL       0
#define SWPMI0_SWP_RX_IOMUX_SEL    IOMUX

#define CEC0_CEC_LINE_IOF_OVAL     0
#define CEC0_CEC_LINE_IOF_IVAL     0
#define CEC0_CEC_LINE_HS_SEL       0
#define CEC0_CEC_LINE_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CKOUT_IOF_OVAL     157
#define DFSDM0_DFSDM_CKOUT_IOF_IVAL     157
#define DFSDM0_DFSDM_CKOUT_HS_SEL       0
#define DFSDM0_DFSDM_CKOUT_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH0_DATIN_IOF_OVAL     44
#define DFSDM0_DFSDM_CH0_DATIN_IOF_IVAL     44
#define DFSDM0_DFSDM_CH0_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH0_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH0_CKIN_IOF_OVAL     45
#define DFSDM0_DFSDM_CH0_CKIN_IOF_IVAL     45
#define DFSDM0_DFSDM_CH0_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH0_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH1_DATIN_IOF_OVAL     46
#define DFSDM0_DFSDM_CH1_DATIN_IOF_IVAL     46
#define DFSDM0_DFSDM_CH1_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH1_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH1_CKIN_IOF_OVAL     47
#define DFSDM0_DFSDM_CH1_CKIN_IOF_IVAL     47
#define DFSDM0_DFSDM_CH1_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH1_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH2_DATIN_IOF_OVAL     102
#define DFSDM0_DFSDM_CH2_DATIN_IOF_IVAL     102
#define DFSDM0_DFSDM_CH2_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH2_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH2_CKIN_IOF_OVAL     103
#define DFSDM0_DFSDM_CH2_CKIN_IOF_IVAL     103
#define DFSDM0_DFSDM_CH2_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH2_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH3_DATIN_IOF_OVAL     104
#define DFSDM0_DFSDM_CH3_DATIN_IOF_IVAL     104
#define DFSDM0_DFSDM_CH3_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH3_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH3_CKIN_IOF_OVAL     105
#define DFSDM0_DFSDM_CH3_CKIN_IOF_IVAL     105
#define DFSDM0_DFSDM_CH3_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH3_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH4_DATIN_IOF_OVAL     158
#define DFSDM0_DFSDM_CH4_DATIN_IOF_IVAL     158
#define DFSDM0_DFSDM_CH4_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH4_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH4_CKIN_IOF_OVAL     159
#define DFSDM0_DFSDM_CH4_CKIN_IOF_IVAL     159
#define DFSDM0_DFSDM_CH4_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH4_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH5_DATIN_IOF_OVAL     160
#define DFSDM0_DFSDM_CH5_DATIN_IOF_IVAL     160
#define DFSDM0_DFSDM_CH5_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH5_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH5_CKIN_IOF_OVAL     161
#define DFSDM0_DFSDM_CH5_CKIN_IOF_IVAL     161
#define DFSDM0_DFSDM_CH5_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH5_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH6_DATIN_IOF_OVAL     214
#define DFSDM0_DFSDM_CH6_DATIN_IOF_IVAL     214
#define DFSDM0_DFSDM_CH6_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH6_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH6_CKIN_IOF_OVAL     215
#define DFSDM0_DFSDM_CH6_CKIN_IOF_IVAL     215
#define DFSDM0_DFSDM_CH6_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH6_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH7_DATIN_IOF_OVAL     216
#define DFSDM0_DFSDM_CH7_DATIN_IOF_IVAL     216
#define DFSDM0_DFSDM_CH7_DATIN_HS_SEL       0
#define DFSDM0_DFSDM_CH7_DATIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_CH7_CKIN_IOF_OVAL     217
#define DFSDM0_DFSDM_CH7_CKIN_IOF_IVAL     217
#define DFSDM0_DFSDM_CH7_CKIN_HS_SEL       0
#define DFSDM0_DFSDM_CH7_CKIN_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_EXTRG0_IOF_OVAL     106
#define DFSDM0_DFSDM_EXTRG0_IOF_IVAL     106
#define DFSDM0_DFSDM_EXTRG0_HS_SEL       0
#define DFSDM0_DFSDM_EXTRG0_IOMUX_SEL    IOMUX

#define DFSDM0_DFSDM_EXTRG1_IOF_OVAL     162
#define DFSDM0_DFSDM_EXTRG1_IOF_IVAL     162
#define DFSDM0_DFSDM_EXTRG1_HS_SEL       0
#define DFSDM0_DFSDM_EXTRG1_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH1_PAD_IOF_OVAL     357
#define CAPC0_CAPC_CH1_PAD_IOF_IVAL     357
#define CAPC0_CAPC_CH1_PAD_HS_SEL       0
#define CAPC0_CAPC_CH1_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH2_PAD_IOF_OVAL     358
#define CAPC0_CAPC_CH2_PAD_IOF_IVAL     358
#define CAPC0_CAPC_CH2_PAD_HS_SEL       0
#define CAPC0_CAPC_CH2_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH3_PAD_IOF_OVAL     359
#define CAPC0_CAPC_CH3_PAD_IOF_IVAL     359
#define CAPC0_CAPC_CH3_PAD_HS_SEL       0
#define CAPC0_CAPC_CH3_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH4_PAD_IOF_OVAL     400
#define CAPC0_CAPC_CH4_PAD_IOF_IVAL     400
#define CAPC0_CAPC_CH4_PAD_HS_SEL       0
#define CAPC0_CAPC_CH4_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH5_PAD_IOF_OVAL     401
#define CAPC0_CAPC_CH5_PAD_IOF_IVAL     401
#define CAPC0_CAPC_CH5_PAD_HS_SEL       0
#define CAPC0_CAPC_CH5_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH6_PAD_IOF_OVAL     402
#define CAPC0_CAPC_CH6_PAD_IOF_IVAL     402
#define CAPC0_CAPC_CH6_PAD_HS_SEL       0
#define CAPC0_CAPC_CH6_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH7_PAD_IOF_OVAL     403
#define CAPC0_CAPC_CH7_PAD_IOF_IVAL     403
#define CAPC0_CAPC_CH7_PAD_HS_SEL       0
#define CAPC0_CAPC_CH7_PAD_IOMUX_SEL    IOMUX

#define CAPC0_CAPC_CH0_PAD_IOF_OVAL     360
#define CAPC0_CAPC_CH0_PAD_IOF_IVAL     360
#define CAPC0_CAPC_CH0_PAD_HS_SEL       0
#define CAPC0_CAPC_CH0_PAD_IOMUX_SEL    IOMUX

uint8_t iomux_set_io_ival(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls);
uint8_t iomux_set_io_oval(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls);
uint32_t iomux_set_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id, enum iomux_pull_e pull);
void iomux_ls_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
uint8_t iomux_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  pad_grp,uint8_t ls_per_grp);
uint8_t iomux_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  pad_grp,uint8_t ls_per_grp);
void iomux_ls_iof_pullup_cfg(unsigned long IO_MUX_BASE, uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_pullup_cfg_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_pulldown_cfg(unsigned long IO_MUX_BASE, uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_loopback_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_ival_num ,uint32_t PER_iof_oval_num ,uint32_t pad_num, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_pu_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pd_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pu_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pd_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pad_phy_ctrl(unsigned long IO_MUX_BASE, uint32_t pad_num ,uint32_t ctrl );
uint32_t iomux_get_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id);

/* --------------------------------------------- sequence gen hardware config interface --------------------------------------------- */
void iomux_seg_init(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef *init);
void iomux_seq_step_cfg(unsigned long IO_MUX_BASE, uint32_t sequence_step);
uint32_t iomux_get_write_ptr(unsigned long IO_MUX_BASE);
uint32_t iomux_get_remain_space(unsigned long IO_MUX_BASE);
void iomux_seqence_gen_pad_cfg(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index);
void iomux_seqence_gen_ie_disable(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index);
void iomux_get_seqinfo(unsigned long IO_MUX_BASE, IOMUX_SeqInfoTypedef *sequence_info);
void iomux_wrap_mode_cfg(unsigned long IO_MUX_BASE, ControlStatus status);
/* --------------------------------------------- sequence gen software produces data interface --------------------------------------------- */
uint64_t pack_pads_to_64bit(SEQ_PAD pads[SEQUENCE_PAD_NUM_PER_FIFO]);
void iomux_send_byte_uart(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data);

void iomux_send_addr_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t addr);
void iomux_send_byte_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data);
void iomux_send_stop_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init);
void iomux_ls_iof_pullup_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_pulldown_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_pad_phy_ctrl_output(unsigned long IO_MUX_BASE, uint32_t pad_id ,uint32_t ctrl,uint32_t val);
uint32_t iomux_pad_get_phy_ctrl_ival(unsigned long IO_MUX_BASE, uint32_t pad_id  );
void iomux_pad_ctrl_sel_physical(unsigned long IO_MUX_BASE, uint32_t pad_id, uint32_t sel_mask);
#ifdef __cplusplus
}
#endif
#endif
