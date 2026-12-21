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

#ifndef T0_ADC_H
#define T0_ADC_H

/*!
 * @file     t0_adc.h
 * @brief    This file contains all the function prototypes for the ADC firmware
 *
 * The ADC IP is derived from the STM32 ADC (3 instances, common CCR).
 * Register map : each per-instance register type has 3 consecutive slots,
 * one per ADC instance (i = ADC_ID_0 .. ADC_ID_2).
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/* ---------------------------------------------- raw register access ---------------------------------------------- */
/*! Register address is : ADC_BASE + offset, offset = register type base + instance id * 4 */
#define ADC_REG32(p, i)         (*(volatile uint32_t *) ((p) + (i)))
#define ADC_REG(offset)         ADC_REG32(ADC_BASE, offset)

/* per instance registers, i = adc_id */
#define ADC_REG_ISR(i)          (0x00   +   i*4)    /*!< ADC interrupt and status register */
#define ADC_REG_IER(i)          (0x010  +   i*4)    /*!< ADC interrupt enable register */
#define ADC_REG_CR(i)           (0x020  +   i*4)    /*!< ADC control register */
#define ADC_REG_CFGR(i)         (0x030  +   i*4)    /*!< ADC configuration register */
#define ADC_REG_CFGR2(i)        (0x040  +   i*4)    /*!< ADC configuration register 2 */
#define ADC_REG_SMPR(i)         (0x050  +   i*4)    /*!< ADC sampling time register, all channels share one value */
#define ADC_REG_CFGDATA(i)      (0x080  +   i*4)    /*!< convert data input register, simulation data injection */
#define ADC_REG_LTR1(i)         (0x0A0  +   i*4)    /*!< ADC analog watchdog 1 lower threshold register */
#define ADC_REG_HTR1(i)         (0x0B0  +   i*4)    /*!< ADC analog watchdog 1 higher threshold register */
#define ADC_REG_SQR0(i)         (0x0C0  +   i*4)    /*!< ADC regular sequence register 0, L + SQ1..SQ4 */
#define ADC_REG_SQR1(i)         (0x0D0  +   i*4)    /*!< ADC regular sequence register 1, SQ5..SQ9 */
#define ADC_REG_SQR2(i)         (0x0E0  +   i*4)    /*!< ADC regular sequence register 2, SQ10..SQ14 */
#define ADC_REG_SQR3(i)         (0x0F0  +   i*4)    /*!< ADC regular sequence register 3, SQ15..SQ19 */
#define ADC_REG_SQR4(i)         (0x100  +   i*4)    /*!< ADC regular sequence register 4, SQ20..SQ24 */
#define ADC_REG_SQR5(i)         (0x110  +   i*4)    /*!< ADC regular sequence register 5, SQ25..SQ29 */
#define ADC_REG_SQR6(i)         (0x120  +   i*4)    /*!< ADC regular sequence register 6, SQ30..SQ34 */
#define ADC_REG_SQR7(i)         (0x130  +   i*4)    /*!< ADC regular sequence register 7, SQ35..SQ39 */
#define ADC_REG_DR(i)           (0x140  +   i*4)    /*!< ADC data register */
#define ADC_REG_AWD2CR0(i)      (0x150  +   i*4)    /*!< ADC analog watchdog 2 channel selection register 0 */
#define ADC_REG_AWD2CR1(i)      (0x160  +   i*4)    /*!< ADC analog watchdog 2 channel selection register 1 */
#define ADC_REG_AWD3CR0(i)      (0x170  +   i*4)    /*!< ADC analog watchdog 3 channel selection register 0 */
#define ADC_REG_AWD3CR1(i)      (0x180  +   i*4)    /*!< ADC analog watchdog 3 channel selection register 1 */
#define ADC_REG_LTR2(i)         (0x190  +   i*4)    /*!< ADC analog watchdog 2 lower threshold register */
#define ADC_REG_HTR2(i)         (0x1A0  +   i*4)    /*!< ADC analog watchdog 2 higher threshold register */
#define ADC_REG_LTR3(i)         (0x1B0  +   i*4)    /*!< ADC analog watchdog 3 lower threshold register */
#define ADC_REG_HTR3(i)         (0x1C0  +   i*4)    /*!< ADC analog watchdog 3 higher threshold register */
#define ADC_REG_VSVB(i)         (0x1F0  +   i*4)    /*!< ADC vbat/vref/temp channel select register */
#define ADC_REG_OFR(i)          (0x200  +   i*4)    /*!< ADC offset data register */
#define ADC_V(i)                (0x210  +   i*4)    /*!< ADC vbat/vref monitor data register */
#define ADC_T(i)                (0x220  +   i*4)    /*!< ADC temperature monitor data register */

/* common registers, shared by all instances */
#define ADC_REG_CSR             0x230               /*!< ADC common status register */
#define ADC_REG_CSR_CLR         0x234               /*!< ADC common status clear register */
#define ADC_REG_CCR             0x238               /*!< ADC common control register */
#define ADC_REG_DMADATA0        0x23C               /*!< ADC dma data register 0 */
#define ADC_REG_DMADATA1        0x240               /*!< ADC dma data register 1 */

/* ------------------------------------------- register field bit offset ------------------------------------------- */
/* CCR register field offset */
#define ADC_CCR_DUAL_POS        0                   /*!< DUAL[3:0] position */
#define ADC_CCR_DELAY_POS       4                   /*!< DELAY[7:4] position */
#define ADC_CCR_CKMODE_POS      8                   /*!< CKMODE[11:8] position */
#define ADC_CCR_PRESC_POS       12                  /*!< PRESC[15:12] position */
#define ADC_CCR_VREFEN_POS      16                  /*!< VREFEN bit position */
#define ADC_CCR_VSENSEEN_POS    20                  /*!< VSENSEEN bit position */
#define ADC_CCR_VBATEN_POS      24                  /*!< VBATEN bit position */
#define ADC_CCR_FIFO2EMPT_POS   25                  /*!< FIFO2EMPT bit position */

/* CFGR register field offset */
#define ADC_CFGR_DMAEN_POS      0                   /*!< DMAEN bit position */
#define ADC_CFGR_RES_POS        1                   /*!< RES[2:1] position */
#define ADC_CFGR_EXTSEL_POS     3                   /*!< EXTSEL[7:3] position */
#define ADC_CFGR_EXTEN_POS      8                   /*!< EXTEN[9:8] position */
#define ADC_CFGR_OVRMOD_POS     10                  /*!< OVRMOD bit position */
#define ADC_CFGR_CONT_POS       11                  /*!< CONT bit position */
#define ADC_CFGR_SCANEN_POS     12                  /*!< SCANEN bit position */
#define ADC_CFGR_DISCEN_POS     13                  /*!< DISCEN bit position */
#define ADC_CFGR_DISCNUM_POS    14                  /*!< DISCNUM[16:14] position */
#define ADC_CFGR_AWD1SGL_POS    17                  /*!< AWD1SGL bit position */
#define ADC_CFGR_AWD1EN_POS     18                  /*!< AWD1EN bit position */
#define ADC_CFGR_AWD1CH_POS     19                  /*!< AWD1CH[23:19] position */
#define ADC_CFGR_AWD1OVR_POS    25                  /*!< AWD1OVR bit position */
#define ADC_CFGR_TROVS_POS      26                  /*!< TROVS bit position */

/* SQR0 register field offset */
#define ADC_SQR0_L_POS          0                   /*!< L[3:0] position */
#define ADC_SQR0_SQ1_POS        6                   /*!< SQ1[11:6] position */
#define ADC_SQR0_SQ2_POS        12                  /*!< SQ2[17:12] position */
#define ADC_SQR0_SQ3_POS        18                  /*!< SQ3[23:18] position */
#define ADC_SQR0_SQ4_POS        24                  /*!< SQ4[29:24] position */

/* SQR1 register field offset */
#define ADC_SQR1_SQR5_POS            0
#define ADC_SQR1_SQR6_POS            6
#define ADC_SQR1_SQR7_POS           12
#define ADC_SQR1_SQR8_POS           18
#define ADC_SQR1_SQR9_POS           24

/* SQR2 register field offset */
#define ADC_SQR2_SQR10_POS           0
#define ADC_SQR2_SQR11_POS           6
#define ADC_SQR2_SQR12_POS          12
#define ADC_SQR2_SQR13_POS          18
#define ADC_SQR2_SQR14_POS          24

/* SQR3 register field offset */
#define ADC_SQR3_SQR15_POS           0
#define ADC_SQR3_SQR16_POS           6
#define ADC_SQR3_SQR17_POS          12
#define ADC_SQR3_SQR18_POS          18
#define ADC_SQR3_SQR19_POS          24

/* SQR4 register field offset */
#define ADC_SQR4_SQR20_POS           0
#define ADC_SQR4_SQR21_POS           6
#define ADC_SQR4_SQR22_POS          12
#define ADC_SQR4_SQR23_POS          18
#define ADC_SQR4_SQR24_POS          24

/* SQR5 register field offset */
#define ADC_SQR5_SQR25_POS           0
#define ADC_SQR5_SQR26_POS           6
#define ADC_SQR5_SQR27_POS          12
#define ADC_SQR5_SQR28_POS          18
#define ADC_SQR5_SQR29_POS          24

/* SQR6 register field offset */
#define ADC_SQR6_SQR30_POS           0
#define ADC_SQR6_SQR31_POS           6
#define ADC_SQR6_SQR32_POS          12
#define ADC_SQR6_SQR33_POS          18
#define ADC_SQR6_SQR34_POS          24

/* SQR7 register field offset */
#define ADC_SQR7_SQR35_POS           0
#define ADC_SQR7_SQR36_POS           6
#define ADC_SQR7_SQR37_POS          12
#define ADC_SQR7_SQR38_POS          18
#define ADC_SQR7_SQR39_POS          24

/* CR register field offset */
#define ADC_CR_CALEN_POS             0
#define ADC_CR_OFFSETEN_POS          1
#define ADC_CR_ADEN_POS              2
#define ADC_CR_ADDIS_POS             3
#define ADC_CR_ADSTART_POS           4
#define ADC_CR_ADSTP_POS             5

/* ISR / IER register field offset */
#define ADC_ISR_EOSMP_POS            0
#define ADC_ISR_EOC_POS              1
#define ADC_ISR_EOS_POS              2
#define ADC_ISR_OVR_POS              3
#define ADC_ISR_AWD1_POS             4
#define ADC_ISR_AWD2_POS             5
#define ADC_ISR_AWD3_POS             6

/* CFGDATA register field offset */
#define ADC_CFGDATA_DATA_EN_POS  0                  /*!< DATA_EN bit position */
#define ADC_CFGDATA_DATA_POS    1                   /*!< DATA[12:1] position */

/* ------------------------------ legacy aliases (kept for compatibility, deprecated) ------------------------------ */
#define DUAL                ADC_CCR_DUAL_POS
#define DELAY               ADC_CCR_DELAY_POS
#define CKMODE              ADC_CCR_CKMODE_POS
#define PRESC               ADC_CCR_PRESC_POS
#define VREFEN              ADC_CCR_VREFEN_POS
#define VSENSEEN            ADC_CCR_VSENSEEN_POS
#define VBATEN              ADC_CCR_VBATEN_POS
#define FIFO2EMPT           ADC_CCR_FIFO2EMPT_POS
#define DMAEN               ADC_CFGR_DMAEN_POS
#define RES                 ADC_CFGR_RES_POS
#define EXTSEL              ADC_CFGR_EXTSEL_POS
#define EXTEN               ADC_CFGR_EXTEN_POS
#define OVRMOD              ADC_CFGR_OVRMOD_POS
#define CONT                ADC_CFGR_CONT_POS
#define SCANEN              ADC_CFGR_SCANEN_POS
#define DISCEN              ADC_CFGR_DISCEN_POS
#define DISCNUM             ADC_CFGR_DISCNUM_POS
#define AWD1SGL             ADC_CFGR_AWD1SGL_POS
#define AWD1EN              ADC_CFGR_AWD1EN_POS
#define AWD1CH              ADC_CFGR_AWD1CH_POS
#define AWD1OVR             ADC_CFGR_AWD1OVR_POS
#define TROVS               ADC_CFGR_TROVS_POS
#define L                   ADC_SQR0_L_POS
#define SQ1                 ADC_SQR0_SQ1_POS
#define SQ2                 ADC_SQR0_SQ2_POS
#define SQ3                 ADC_SQR0_SQ3_POS
#define SQ4                 ADC_SQR0_SQ4_POS
#define SQR5                ADC_SQR1_SQR5_POS
#define SQR6                ADC_SQR1_SQR6_POS
#define SQR7                ADC_SQR1_SQR7_POS
#define SQR8                ADC_SQR1_SQR8_POS
#define SQR9                ADC_SQR1_SQR9_POS
#define SQR10               ADC_SQR2_SQR10_POS
#define SQR11               ADC_SQR2_SQR11_POS
#define SQR12               ADC_SQR2_SQR12_POS
#define SQR13               ADC_SQR2_SQR13_POS
#define SQR14               ADC_SQR2_SQR14_POS
#define SQR15               ADC_SQR3_SQR15_POS
#define SQR16               ADC_SQR3_SQR16_POS
#define SQR17               ADC_SQR3_SQR17_POS
#define SQR18               ADC_SQR3_SQR18_POS
#define SQR19               ADC_SQR3_SQR19_POS
#define SQR20               ADC_SQR4_SQR20_POS
#define SQR21               ADC_SQR4_SQR21_POS
#define SQR22               ADC_SQR4_SQR22_POS
#define SQR23               ADC_SQR4_SQR23_POS
#define SQR24               ADC_SQR4_SQR24_POS
#define SQR25               ADC_SQR5_SQR25_POS
#define SQR26               ADC_SQR5_SQR26_POS
#define SQR27               ADC_SQR5_SQR27_POS
#define SQR28               ADC_SQR5_SQR28_POS
#define SQR29               ADC_SQR5_SQR29_POS
#define SQR30               ADC_SQR6_SQR30_POS
#define SQR31               ADC_SQR6_SQR31_POS
#define SQR32               ADC_SQR6_SQR32_POS
#define SQR33               ADC_SQR6_SQR33_POS
#define SQR34               ADC_SQR6_SQR34_POS
#define SQR35               ADC_SQR7_SQR35_POS
#define SQR36               ADC_SQR7_SQR36_POS
#define SQR37               ADC_SQR7_SQR37_POS
#define SQR38               ADC_SQR7_SQR38_POS
#define SQR39               ADC_SQR7_SQR39_POS
#define CALEN               ADC_CR_CALEN_POS
#define OFFSETEN            ADC_CR_OFFSETEN_POS
#define ADEN                ADC_CR_ADEN_POS
#define ADDIS               ADC_CR_ADDIS_POS
#define ADSTART             ADC_CR_ADSTART_POS
#define ADSTP               ADC_CR_ADSTP_POS
#define EOSMP               ADC_ISR_EOSMP_POS
#define EOC                 ADC_ISR_EOC_POS
#define EOS                 ADC_ISR_EOS_POS
#define OVR                 ADC_ISR_OVR_POS
#define AWD1                ADC_ISR_AWD1_POS
#define AWD2                ADC_ISR_AWD2_POS
#define AWD3                ADC_ISR_AWD3_POS
#define DATA_EN             ADC_CFGDATA_DATA_EN_POS
#define DATA                ADC_CFGDATA_DATA_POS

/* -------------------------------------------- register field bit mask -------------------------------------------- */
/* ===== ADC CCR register definition ===== */
#define ADC_CCR_DUAL            BITS(0,3)           /*!< DUAL[3:0] : dual/triple/scan mode select */
#define ADC_CCR_DELAY           BITS(4,7)           /*!< DELAY[7:4] : delay between 2 sampling phases */
#define ADC_CCR_CKMODE          BITS(8,11)          /*!< CKMODE[11:8] : adc kernel clock mode divider */
#define ADC_CCR_PRESC           BITS(12,15)         /*!< PRESC[15:12] : adc kernel clock prescaler */
#define ADC_CCR_VREFEN          BIT(16)             /*!< VREFEN : vrefint enable */
#define ADC_CCR_VSENSEEN        BIT(20)             /*!< VSENSEEN : temperature sensor enable */
#define ADC_CCR_VBATEN          BIT(24)             /*!< VBATEN : vbat channel enable */
#define ADC_CCR_FIFO2EMPT       BIT(25)             /*!< FIFO2EMPT : fifo 2 empty flag */

/* ===== ADC ISR/IER register definition ===== */
#define ADC_ISR_EOSMP           BIT(0)              /*!< EOSMP : end of sampling phase flag */
#define ADC_ISR_EOC             BIT(1)              /*!< EOC : end of conversion flag */
#define ADC_ISR_EOS             BIT(2)              /*!< EOS : end of sequence flag */
#define ADC_ISR_OVR             BIT(3)              /*!< OVR : overrun flag */
#define ADC_ISR_AWD1            BIT(4)              /*!< AWD1 : analog watchdog 1 flag */
#define ADC_ISR_AWD2            BIT(5)              /*!< AWD2 : analog watchdog 2 flag */
#define ADC_ISR_AWD3            BIT(6)              /*!< AWD3 : analog watchdog 3 flag */

/* ===== ADC CR register definition ===== */
#define ADC_CR_CALEN            BIT(0)              /*!< CALEN : calibration enable, cleared by hardware when done */
#define ADC_CR_OFFSETEN         BIT(1)              /*!< OFFSETEN : offset enable */
#define ADC_CR_ADEN             BIT(2)              /*!< ADEN : adc enable */
#define ADC_CR_ADDIS            BIT(3)              /*!< ADDIS : adc disable */
#define ADC_CR_ADSTART          BIT(4)              /*!< ADSTART : adc start of conversion */
#define ADC_CR_ADSTP            BIT(5)              /*!< ADSTP : adc stop of conversion */

/* ===== ADC CFGR register definition ===== */
#define ADC_CFGR_DMAEN          BIT(0)              /*!< DMAEN : dma enable */
#define ADC_CFGR_RES            BITS(1,2)           /*!< RES[2:1] : data resolution */
#define ADC_CFGR_EXTSEL         BITS(3,7)           /*!< EXTSEL[7:3] : external trigger select */
#define ADC_CFGR_EXTEN          BITS(8,9)           /*!< EXTEN[9:8] : external trigger polarity enable */
#define ADC_CFGR_OVRMOD         BIT(10)             /*!< OVRMOD : overrun mode */
#define ADC_CFGR_CONT           BIT(11)             /*!< CONT : continuous conversion mode */
#define ADC_CFGR_SCANEN         BIT(12)             /*!< SCANEN : scan sequence mode enable */
#define ADC_CFGR_DISCEN         BIT(13)             /*!< DISCEN : discontinuous mode enable */
#define ADC_CFGR_DISCNUM        BITS(14,16)         /*!< DISCNUM[16:14] : discontinuous mode channel count */
#define ADC_CFGR_AWD1SGL        BIT(17)             /*!< AWD1SGL : watchdog 1 on single channel */
#define ADC_CFGR_AWD1EN         BIT(18)             /*!< AWD1EN : watchdog 1 enable */
#define ADC_CFGR_AWD1CH         BITS(19,23)         /*!< AWD1CH[23:19] : watchdog 1 channel select */
#define ADC_CFGR_AWD1OVR        BIT(25)             /*!< AWD1OVR : watchdog 1 overrun */
#define ADC_CFGR_TROVS          BIT(26)             /*!< TROVS : trigger overrun */

/* ===== ADC SQR0 register definition ===== */
#define ADC_SQR0_L              BITS(0,3)           /*!< L[3:0] : regular sequence length - 1 */
#define ADC_SQR0_SQ1            BITS(6,11)          /*!< SQ1[11:6] : 1st conversion of the sequence */

/* ===== ADC CFGDATA register definition ===== */
#define ADC_CFGDATA_DATA_EN     BIT(0)              /*!< DATA_EN : simulation data injection enable */
#define ADC_CFGDATA_DATA        BITS(1,12)          /*!< DATA[12:1] : simulation data */

/* ----------------------------------------------- value definitions ----------------------------------------------- */
#define ADC_ID_0                0
#define ADC_ID_1                1
#define ADC_ID_2                2

#define ADC_INDEP               0                   /*!< CCR.DUAL : independent mode */

#define ADC_DIV_1               0                   /*!< CCR.CKMODE : adc clock = kernel clock / 1 */
#define ADC_DIV_2               1
#define ADC_DIV_3               2
#define ADC_DIV_4               3
#define ADC_DIV_5               4
#define ADC_DIV_6               5
#define ADC_DIV_7               6
#define ADC_DIV_8               7
#define ADC_DIV_9               8
#define ADC_DIV_10              9

/* ------------------------------------- value definitions (with ADC_ prefix) -------------------------------------- */
#define ADC_SCAN                1                   /*!< scan sequence mode */
#define ADC_NOSCAN               0

#define ADC_SINGLE_CONVERT      0                   /*!< CFGR.CONT : single conversion mode */
#define ADC_CONTINU_CONVERT     1                   /*!< CFGR.CONT : continuous conversion mode */

#define ADC_NOSPACE_MODE        0                   /*!< CFGR.DISCEN : discontinuous mode disable */
#define ADC_SPACE_MODE          1                   /*!< CFGR.DISCEN : discontinuous mode enable */

#define ADC_TRIGER_EXTERNEL     1                   /*!< external trigger on configured event */
#define ADC_TRIGER_SOFT         0                   /*!< software start, write CR.ADSTART */

#define ADC_EVNET_ID_0          0                   /*!< CFGR.EXTSEL : external event 0 */

#define ADC_NOREPLACE_DOUT      0                   /*!< CFGDATA.DATA_EN : do not replace convert data out */
#define ADC_REPLACE_DOUT        1                   /*!< CFGDATA.DATA_EN : replace convert data out by CFGDATA.DATA */

#define ADC_RESOLUTION_6        0                   /*!< CFGR.RES : 6 bit resolution, data in DR[11:6] */
#define ADC_RESOLUTION_8        1                   /*!< CFGR.RES : 8 bit resolution, data in DR[11:4] */
#define ADC_RESOLUTION_10       2                   /*!< CFGR.RES : 10 bit resolution, data in DR[11:2] */
#define ADC_RESOLUTION_12       3                   /*!< CFGR.RES : 12 bit resolution, data in DR[11:0] */

#define ADC_CHANNEL_0            0
#define ADC_CHANNEL_1            1
#define ADC_CHANNEL_2            2
#define ADC_CHANNEL_3            3
#define ADC_CHANNEL_4            4
#define ADC_CHANNEL_5            5
#define ADC_CHANNEL_6            6
#define ADC_CHANNEL_7            7
#define ADC_CHANNEL_8            8
#define ADC_CHANNEL_9            9
#define ADC_CHANNEL_10           10
#define ADC_CHANNEL_11           11
#define ADC_CHANNEL_12           12
#define ADC_CHANNEL_13           13
#define ADC_CHANNEL_14           14
#define ADC_CHANNEL_15           15

/* ------------------------------ legacy aliases (kept for compatibility, deprecated) ------------------------------ */
#define SCAN                    ADC_SCAN
#define NOSCAN                  ADC_NOSCAN
#define SINGLE_CONVERT          ADC_SINGLE_CONVERT
#define CONTINU_CONVERT         ADC_CONTINU_CONVERT
#define NOSPACE_MODE            ADC_NOSPACE_MODE
#define SPACE_MODE              ADC_SPACE_MODE
#define TRIGER_EXTERNEL         ADC_TRIGER_EXTERNEL
#define TRIGER_SOFT             ADC_TRIGER_SOFT
#define EVNET_ID_0              ADC_EVNET_ID_0
#define NOREPLACE_DOUT          ADC_NOREPLACE_DOUT
#define REPLACE_DOUT            ADC_REPLACE_DOUT
#define RESOLUTION_6            ADC_RESOLUTION_6
#define RESOLUTION_8            ADC_RESOLUTION_8
#define RESOLUTION_10           ADC_RESOLUTION_10
#define RESOLUTION_12           ADC_RESOLUTION_12
#define CHANNEL_0               ADC_CHANNEL_0
#define CHANNEL_1               ADC_CHANNEL_1
#define CHANNEL_2               ADC_CHANNEL_2
#define CHANNEL_3               ADC_CHANNEL_3
#define CHANNEL_4               ADC_CHANNEL_4
#define CHANNEL_5               ADC_CHANNEL_5
#define CHANNEL_6               ADC_CHANNEL_6
#define CHANNEL_7               ADC_CHANNEL_7
#define CHANNEL_8               ADC_CHANNEL_8
#define CHANNEL_9               ADC_CHANNEL_9
#define CHANNEL_10              ADC_CHANNEL_10
#define CHANNEL_11              ADC_CHANNEL_11
#define CHANNEL_12              ADC_CHANNEL_12
#define CHANNEL_13              ADC_CHANNEL_13
#define CHANNEL_14              ADC_CHANNEL_14
#define CHANNEL_15              ADC_CHANNEL_15

#define ADC_SUCCESS             0
#define ADC_ERROR               1

#define ADC_DOUT_BASE           2095                /*!< simulation expect convert data base value */

/**
 * @brief  Check the ADC instance id parameter
 */
#define IS_ADC_ALL_PERIPH(PERIPH)               (((PERIPH) == ADC_ID_0) || ((PERIPH) == ADC_ID_1) || \
                                                 ((PERIPH) == ADC_ID_2))
#define IS_ADC_RESOLUTION(RESO)                 (((RESO) == ADC_RESOLUTION_6) || ((RESO) == ADC_RESOLUTION_8) || \
                                                 ((RESO) == ADC_RESOLUTION_10) || ((RESO) == ADC_RESOLUTION_12))
#define IS_ADC_CHANNEL(CHANNEL)                 ((CHANNEL) <= 0x3F)           /*!< SQx field is 6 bits */
#define IS_ADC_CONVERT_LENGTH(LEN)              ((LEN) <= 0xF)                /*!< L field is 4 bits */
#define IS_ADC_CKMODE_DIV(DIV)                  ((DIV) <= ADC_DIV_10)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Set the ADC clock divider in the common CCR register
 * @param  div_clk ADC clock divider: ADC_DIV_1 ~ ADC_DIV_10
 */
void adc_set_clk_div(uint8_t div_clk);

/**
 * @brief  Power up an ADC instance
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_power_up(uint8_t adc_id);

/**
 * @brief  Configure the CFGDATA register for simulation data injection
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  is_replace_dout ADC_NOREPLACE_DOUT or ADC_REPLACE_DOUT
 * @param  dout injected conversion data, 12 bit valid
 */
void adc_set_inject_data(uint8_t adc_id, uint8_t is_replace_dout, uint32_t dout);

/**
 * @brief  Configure the ADC work mode fields
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  scan_mode CCR.DUAL mode, only ADC_INDEP is used now
 * @param  is_scan ADC_NOSCAN or ADC_SCAN
 * @param  is_coninu_convert ADC_SINGLE_CONVERT or ADC_CONTINU_CONVERT
 * @param  is_spaced_mode ADC_NOSPACE_MODE or ADC_SPACE_MODE
 * @param  resolu data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 */
void adc_config_scan_mode(uint8_t adc_id, uint8_t scan_mode, uint8_t is_scan, uint8_t is_coninu_convert,
                          uint8_t is_spaced_mode, uint8_t resolu);

/**
 * @brief  Configure the SQR0 register: sequence length and the first channel
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  convert_lenth regular sequence length - 1, range [0, 15]
 * @param  convert_chnnel the first conversion channel of the sequence
 */
void adc_config_channel(uint8_t adc_id, uint8_t convert_lenth, uint8_t convert_chnnel);

/**
 * @brief  Set the sampling time register, all channels share one value
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  simple_time sampling time value of the SMPR register
 */
void adc_set_sample_time(uint8_t adc_id, uint8_t simple_time);

/**
 * @brief  Configure the conversion trigger
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  trigger_mode ADC_TRIGER_SOFT or ADC_TRIGER_EXTERNEL
 * @param  evnet_id external trigger event id, used when trigger_mode is ADC_TRIGER_EXTERNEL
 */
void adc_config_trigger(uint8_t adc_id, uint8_t trigger_mode, uint8_t evnet_id);

/**
 * @brief  Get the end of conversion flag
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return 1 when the conversion is done, otherwise 0
 */
uint32_t adc_get_eoc_flag(uint8_t adc_id);

/**
 * @brief  Get the end of sequence flag
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return 1 when the sequence is done, otherwise 0
 */
uint32_t adc_get_eos_flag(uint8_t adc_id);

/**
 * @brief  Clear the end of conversion and end of sequence flags
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_clear_convert_flag(uint8_t adc_id);

/**
 * @brief  Read the conversion result
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return value of the DR register
 */
uint32_t adc_read_data(uint8_t adc_id);

/**
 * @brief  Enable the calibration, hardware clears CALEN when the calibration is done
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_calibration_enable(uint8_t adc_id);

/**
 * @brief  Disable the calibration
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_calibration_disable(uint8_t adc_id);

/**
 * @brief  Enable the offset compensation
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_offset_enable(uint8_t adc_id);

/**
 * @brief  Disable the offset compensation
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_offset_disable(uint8_t adc_id);

/**
 * @brief  Power down an ADC instance
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_power_down(uint8_t adc_id);

/**
 * @brief  Read the offset data register
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return value of the OFR register
 */
uint32_t adc_get_offset_data(uint8_t adc_id);

/**
 * @brief  Simple init of an ADC instance: power up, clock div 1, independent mode, no scan,
 *         single conversion, no discontinuous mode, first channel only, sampling time 3
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  channel_id the first conversion channel
 * @param  resolusion data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 */
void adc_init(uint8_t adc_id, uint8_t channel_id, uint8_t resolusion);

/**
 * @brief  Do the calibration and wait until it is done
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2, or ADC_CAL_ALL for every instance
 */
void adc_calibration_config(uint8_t adc_id);

/*
 * ADC calibration helper:
 *   ADC_CAL_CONFIG(ADC_ID_x) : calibrate one instance
 *   ADC_CAL_CONFIG()         : calibrate every instance
 */
#define ADC_CAL_ALL             0xFFu
#define ADC_CAL_PICK(_unused, _id, ...) (_id)
#define ADC_CAL_CONFIG(...) \
    adc_calibration_config(ADC_CAL_PICK(_unused, ##__VA_ARGS__, ADC_CAL_ALL, _unused))

/**
 * @brief  Convert convert_num data and compare with the expect value
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  data pointer to the buffer of the injected convert data
 * @param  convert_num convert sequence length
 * @return ADC_SUCCESS when all data match, otherwise the error count
 */
int adc_convert(uint8_t adc_id, uint32_t *data, uint8_t convert_num);

/**
 * @brief  Convert done: clear flags, disable offset and power down
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_convert_done(uint8_t adc_id);

/**
 * @brief  Clear all registers of the 3 ADC instances
 */
void adc_clear_regs();

/**
 * @brief  Clear the end of conversion and end of sequence flags
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_clear_isr_flag(uint8_t adc_id);

/**
 * @brief  Single convert test with data injection
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  data_out injected conversion data, 12 bit valid
 * @param  channel_id the conversion channel
 * @param  resolusion data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 * @return ADC_SUCCESS when the read back data match data_out, otherwise ADC_ERROR
 */
int adc_single_convert(uint8_t adc_id, uint32_t data_out, uint8_t channel_id, uint8_t resolusion);

#ifdef __cplusplus
}
#endif

#endif /* T0_ADC_H */
