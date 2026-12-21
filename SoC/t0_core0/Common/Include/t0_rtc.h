/**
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
 * @file     t0_rtc.h
 * @brief    This file contains all the function prototypes for the RTC firmware
 *
 * The RTC counts rtc_clk cycles: PRL sets the prescaler that generates the 1 Hz
 * time base, CNTH/CNTL hold the 64-bit second counter, ALRH/ALRL hold the alarm
 * value, and CRL/CRH report and enable the second / alarm / overflow events.
 * CALR tunes the time base and the TAMP/TS registers keep the tamper and
 * timestamp captures of the backup domain.
 */

#ifndef T0_RTC_H
#define T0_RTC_H

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---------------------------------------------- Register access ---------------------------------------------- */
/** RTC base address */
#define RTC                            RTC1_BASE

#define RTC_BKP0                       REG32(RTC + 0x40U)   /*!< backup register */
#define RTC_BKP1                       REG32(RTC + 0x44U)   /*!< backup register */
#define RTC_BKP2                       REG32(RTC + 0x48U)   /*!< backup register */
#define RTC_BKP3                       REG32(RTC + 0x4CU)   /*!< backup register */
#define RTC_BKP4                       REG32(RTC + 0x50U)   /*!< backup register */
#define RTC_BKP5                       REG32(RTC + 0x54U)   /*!< backup register */
#define RTC_BKP6                       REG32(RTC + 0x58U)   /*!< backup register */
#define RTC_BKP7                       REG32(RTC + 0x5CU)   /*!< backup register */
#define RTC_BKP8                       REG32(RTC + 0x60U)   /*!< backup register */
#define RTC_BKP9                       REG32(RTC + 0x64U)   /*!< backup register */
#define RTC_BKP10                      REG32(RTC + 0x68U)   /*!< backup register */
#define RTC_BKP11                      REG32(RTC + 0x6CU)   /*!< backup register */
#define RTC_BKP12                      REG32(RTC + 0x70U)   /*!< backup register */
#define RTC_BKP13                      REG32(RTC + 0x74U)   /*!< backup register */
#define RTC_BKP14                      REG32(RTC + 0x78U)   /*!< backup register */
#define RTC_BKP15                      REG32(RTC + 0x7CU)   /*!< backup register */
#define RTC_BKP16                      REG32(RTC + 0x80U)   /*!< backup register */
#define RTC_BKP17                      REG32(RTC + 0x84U)   /*!< backup register */
#define RTC_BKP18                      REG32(RTC + 0x88U)   /*!< backup register */
#define RTC_BKP19                      REG32(RTC + 0x8CU)   /*!< backup register */
#define RTC_BKP20                      REG32(RTC + 0x90U)   /*!< backup register */
#define RTC_BKP21                      REG32(RTC + 0x94U)   /*!< backup register */
#define RTC_BKP22                      REG32(RTC + 0x98U)   /*!< backup register */
#define RTC_BKP23                      REG32(RTC + 0x9CU)   /*!< backup register */
#define RTC_BKP24                      REG32(RTC + 0xA0U)   /*!< backup register */
#define RTC_BKP25                      REG32(RTC + 0xA4U)   /*!< backup register */
#define RTC_BKP26                      REG32(RTC + 0xA8U)   /*!< backup register */
#define RTC_BKP27                      REG32(RTC + 0xACU)   /*!< backup register */
#define RTC_BKP28                      REG32(RTC + 0xB0U)   /*!< backup register */
#define RTC_BKP29                      REG32(RTC + 0xB4U)   /*!< backup register */
#define RTC_BKP30                      REG32(RTC + 0xB8U)   /*!< backup register */
#define RTC_BKP31                      REG32(RTC + 0xBCU)   /*!< backup register */

/* ---------------------------------------------- Register offset ---------------------------------------------- */
#define RTC_CRH_OFFSET                 0x0  /*!< RTC Control register high. */
#define RTC_CRL_OFFSET                 0x4  /*!< RTC Control register low. */
#define RTC_PRL_OFFSET                 0x8  /*!< RTC prescaler register. */
#define RTC_DIV_OFFSET                 0xc  /*!< RTC prescaler counter register. */
#define RTC_CNTH_OFFSET                0x10 /*!< RTC counter register high. */
#define RTC_CNTL_OFFSET                0x14 /*!< RTC counter register low. */
#define RTC_ALRH_OFFSET                0x18 /*!< RTC alarm register high. */
#define RTC_ALRL_OFFSET                0x1c /*!< RTC alarm register low. */
#define RTC_CALR_OFFSET                0x20 /*!< RTC calibration register low. */
#define RTC_VERSION_OFFSET             0x24 /*!< IP version */
#define RTC_TS_CR_OFFSET               0x28
#define RTC_TS_SR_OFFSET               0x2c
#define RTC_TS_SEC_H_OFFSET            0x30
#define RTC_TS_SEC_L_OFFSET            0x34
#define RTC_RTC0_OFFSET                0x40
#define RTC_RTC1_OFFSET                0x44
#define RTC_RTC2_OFFSET                0x48
#define RTC_RTC3_OFFSET                0x4c
#define RTC_RTC4_OFFSET                0x50
#define RTC_RTC5_OFFSET                0x54
#define RTC_RTC6_OFFSET                0x58
#define RTC_RTC7_OFFSET                0x5c
#define RTC_RTC8_OFFSET                0x60
#define RTC_RTC9_OFFSET                0x64
#define RTC_RTC10_OFFSET               0x68
#define RTC_RTC11_OFFSET               0x6c
#define RTC_RTC12_OFFSET               0x70
#define RTC_RTC13_OFFSET               0x74
#define RTC_RTC14_OFFSET               0x78
#define RTC_RTC15_OFFSET               0x7c
#define RTC_RTC16_OFFSET               0x80
#define RTC_RTC17_OFFSET               0x84
#define RTC_RTC18_OFFSET               0x88
#define RTC_RTC19_OFFSET               0x8c
#define RTC_RTC20_OFFSET               0x90
#define RTC_RTC21_OFFSET               0x94
#define RTC_RTC22_OFFSET               0x98
#define RTC_RTC23_OFFSET               0x9c
#define RTC_RTC24_OFFSET               0xa0
#define RTC_RTC25_OFFSET               0xa4
#define RTC_RTC26_OFFSET               0xa8
#define RTC_RTC27_OFFSET               0xac
#define RTC_RTC28_OFFSET               0xb0
#define RTC_RTC29_OFFSET               0xb4
#define RTC_RTC30_OFFSET               0xb8
#define RTC_TAMP_CR_OFFSET             0x100/*!< TAMP control register */
#define RTC_TAMP_FLTCR_OFFSET          0x104/*!< TAMP filter control register */
#define RTC_TAMP_SR_OFFSET             0x108

/* ===== RTC CRH Register definition ===== */

/**
 * SECIE: Second interrupt enable. 1'b0 = disabled: Disable second interrupt. 1'b1 = enabled: Enable second interrupt.
 */
#define RTC_CRH_SECIE                  BIT(0)
#define RTC_CRH_SECIE_OFS              0U                                   /*!< RTC CRH: SECIE Bit Offset */
#define RTC_CRH_SECIE_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0)) /*!< RTC CRH: SECIE Bit Value */
#define RTC_CRH_SECIE_DISABLED         0x0UL                                /*!< DISABLED */
#define RTC_CRH_SECIE_ENABLED          BIT(0)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH SECIE field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_SECIE(regval) (((regval) == RTC_CRH_SECIE_DISABLED) || \
                                  ((regval) == RTC_CRH_SECIE_ENABLED))

/**
 * ALRIE: Alarm interrupt enable. 1'b0 = disabled: Disable alarm interrupt. 1'b1 = enabled: Enable alarm interrupt.
 */
#define RTC_CRH_ALRIE                  BIT(1)
#define RTC_CRH_ALRIE_OFS              1U                                   /*!< RTC CRH: ALRIE Bit Offset */
#define RTC_CRH_ALRIE_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1)) /*!< RTC CRH: ALRIE Bit Value */
#define RTC_CRH_ALRIE_DISABLED         0x0UL                                /*!< DISABLED */
#define RTC_CRH_ALRIE_ENABLED          BIT(1)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH ALRIE field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_ALRIE(regval) (((regval) == RTC_CRH_ALRIE_DISABLED) || \
                                  ((regval) == RTC_CRH_ALRIE_ENABLED))

/**
 * OWIE: Overflow interrupt enable. 1'b0 = disabled: Disable overflow interrupt. 1'b1 = enabled: Enable overflow
 * interrupt.
 */
#define RTC_CRH_OWIE                   BIT(2)
#define RTC_CRH_OWIE_OFS               2U                                   /*!< RTC CRH: OWIE Bit Offset */
#define RTC_CRH_OWIE_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2)) /*!< RTC CRH: OWIE Bit Value */
#define RTC_CRH_OWIE_DISABLED          0x0UL                                /*!< DISABLED */
#define RTC_CRH_OWIE_ENABLED           BIT(2)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH OWIE field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_OWIE(regval) (((regval) == RTC_CRH_OWIE_DISABLED) || \
                                 ((regval) == RTC_CRH_OWIE_ENABLED))

/**
 * Calibration enable: 1'b0 = disabled: RTC smooth digital calibration disable. 1'b1 = enabled: RTC smooth digital
 * calibration enable.
 */
#define RTC_CRH_CALIBRATION            BIT(3)
#define RTC_CRH_CALIBRATION_OFS        3U                                   /*!< RTC CRH: CALIBRATION Bit Offset */
#define RTC_CRH_CALIBRATION_VAL(regval) (BIT(3) & ((uint32_t)(regval) << 3))  /*!< RTC CRH: CALIBRATION Bit Value */
#define RTC_CRH_CALIBRATION_DISABLED   0x0UL                                /*!< DISABLED */
#define RTC_CRH_CALIBRATION_ENABLED    BIT(3)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH CALIBRATION field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_CALIBRATION(regval) (((regval) == RTC_CRH_CALIBRATION_DISABLED) || \
                                        ((regval) == RTC_CRH_CALIBRATION_ENABLED))

/** BKP_SRAM Power Off 1'b1 =    Power_Off:  BKP SRAM Power Off 1'b0 =    Power_on:  BKP SRAM Power on */
#define RTC_CRH_BKP_SRAM               BIT(4)
#define RTC_CRH_BKP_SRAM_OFS           4U                                   /*!< RTC CRH: BKP_SRAM Bit Offset */
#define RTC_CRH_BKP_SRAM_VAL(regval)   (BIT(4) & ((uint32_t)(regval) << 4)) /*!< RTC CRH: BKP_SRAM Bit Value */
#define RTC_CRH_BKP_SRAM_POWER_OFF     BIT(4)                               /*!< POWER_OFF */
#define RTC_CRH_BKP_SRAM_POWER_ON      0x0UL                                /*!< POWER_ON */

/**
 * @brief  Check the RTC CRH BKP SRAM field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_BKP_SRAM(regval) (((regval) == RTC_CRH_BKP_SRAM_POWER_OFF) || \
                                     ((regval) == RTC_CRH_BKP_SRAM_POWER_ON))

/**
 * SEC_EVT_EN: Second event enable. 1'b0 = disabled: Disable second event. 1'b1 = enabled: Enable second event.
 */
#define RTC_CRH_SEC_EVT_EN             BIT(8)
#define RTC_CRH_SEC_EVT_EN_OFS         8U                                   /*!< RTC CRH: SEC_EVT_EN Bit Offset */
#define RTC_CRH_SEC_EVT_EN_VAL(regval) (BIT(8) & ((uint32_t)(regval) << 8)) /*!< RTC CRH: SEC_EVT_EN Bit Value */
#define RTC_CRH_SEC_EVT_EN_DISABLED    0x0UL                                /*!< DISABLED */
#define RTC_CRH_SEC_EVT_EN_ENABLED     BIT(8)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH SEC EVT EN field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_SEC_EVT_EN(regval) (((regval) == RTC_CRH_SEC_EVT_EN_DISABLED) || \
                                       ((regval) == RTC_CRH_SEC_EVT_EN_ENABLED))

/** ALR_EVT_EN: Alarm  enable. 1'b0 =    disabled:  Disable alarm event. 1'b1 =    enabled:  Enable alarm event. */
#define RTC_CRH_ALR_EVT_EN             BIT(9)
#define RTC_CRH_ALR_EVT_EN_OFS         9U                                   /*!< RTC CRH: ALR_EVT_EN Bit Offset */
#define RTC_CRH_ALR_EVT_EN_VAL(regval) (BIT(9) & ((uint32_t)(regval) << 9)) /*!< RTC CRH: ALR_EVT_EN Bit Value */
#define RTC_CRH_ALR_EVT_EN_DISABLED    0x0UL                                /*!< DISABLED */
#define RTC_CRH_ALR_EVT_EN_ENABLED     BIT(9)                               /*!< ENABLED */

/**
 * @brief  Check the RTC CRH ALR EVT EN field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_ALR_EVT_EN(regval) (((regval) == RTC_CRH_ALR_EVT_EN_DISABLED) || \
                                       ((regval) == RTC_CRH_ALR_EVT_EN_ENABLED))

/**
 * OW_EVT_EN: Overflow enable. 1'b0 = disabled: Disable overflow event. 1'b1 = enabled: Enable overflow event
 */
#define RTC_CRH_OW_EVT_EN              BIT(10)
#define RTC_CRH_OW_EVT_EN_OFS          10U                                  /*!< RTC CRH: OW_EVT_EN Bit Offset */
#define RTC_CRH_OW_EVT_EN_VAL(regval)  (BIT(10) & ((uint32_t)(regval) << 10))  /*!< RTC CRH: OW_EVT_EN Bit Value */
#define RTC_CRH_OW_EVT_EN_DISABLED     0x0UL                                /*!< DISABLED */
#define RTC_CRH_OW_EVT_EN_ENABLED      BIT(10)                              /*!< ENABLED */

/**
 * @brief  Check the RTC CRH OW EVT EN field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_OW_EVT_EN(regval) (((regval) == RTC_CRH_OW_EVT_EN_DISABLED) || \
                                      ((regval) == RTC_CRH_OW_EVT_EN_ENABLED))

/** TAMP_EVT_EN:  TAMP  enable. 1'b0 =    disabled:  Disable tamp event. 1'b1 =    enabled: Enable tamp event. */
#define RTC_CRH_TAMP_EVT_EN            BIT(11)
#define RTC_CRH_TAMP_EVT_EN_OFS        11U                                  /*!< RTC CRH: TAMP_EVT_EN Bit Offset */
#define RTC_CRH_TAMP_EVT_EN_VAL(regval) (BIT(11) & ((uint32_t)(regval) << 11))  /*!< RTC CRH: TAMP_EVT_EN Bit Value */
#define RTC_CRH_TAMP_EVT_EN_DISABLED   0x0UL                                /*!< DISABLED */
#define RTC_CRH_TAMP_EVT_EN_ENABLED    BIT(11)                              /*!< ENABLED */

/**
 * @brief  Check the RTC CRH TAMP EVT EN field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRH_TAMP_EVT_EN(regval) (((regval) == RTC_CRH_TAMP_EVT_EN_DISABLED) || \
                                        ((regval) == RTC_CRH_TAMP_EVT_EN_ENABLED))

/** TS_EVT_EN:  TS  enable. 1'b0 =    disabled:  Disable  ts event. 1'b1 =    enabled: Enable  ts event. */
#define RTC_CRH_TS_EVT_EN              BIT(12)
#define RTC_CRH_TS_EVT_EN_OFS          12U                                  /*!< RTC CRH: TS_EVT_EN Bit Offset */
#define RTC_CRH_TS_EVT_EN_VAL(regval)  (BIT(12) & ((uint32_t)(regval) << 12))  /*!< RTC CRH: TS_EVT_EN Bit Value */
#define RTC_CRH_TS_EVT_EN_DISABLED     0x0UL                                /*!< DISABLED */
#define RTC_CRH_TS_EVT_EN_ENABLED      BIT(12)                              /*!< ENABLED */

/* ===== RTC CRL Register definition ===== */

/**
 * SECF: Second flag. This bit is set by hardware when the 32-bit programmable prescaler overflows, thus incrementing
 * the RTC counter. Hence this flag provides a periodic signal with a period corresponding to the resolution programmed
 * for the RTC counter (usually one second). An interrupt is generated if SECIE=1 in the RTC_CRH register. It can be
 * cleared only by software. Writing "1" has no effect. 1'b0 = Second flag condition not met. 1'b1 = Second flag
 * condition met.
 */
#define RTC_CRL_SECF                   BIT(0)
#define RTC_CRL_SECF_OFS               0U                                   /*!< RTC CRL: SECF Bit Offset */
#define RTC_CRL_SECF_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0)) /*!< RTC CRL: SECF Bit Value */

/**
 * @brief  Check the RTC CRL SECF field value
 * @param  regval value to be checked
 */

/**
 * ALRF: Alarm flag. This bit is set by hardware when the 64-bit programmable counter reaches the threshold set in the
 * RTC_ALRL/RTC_ALRH register. An interrupt is generated if ALRIE=1 in the RTC_CRH register. It can be cleared only by
 * software. Writing "1" has no effect. 1'b0 = Alarm not detected. 1'b1 = Alarm detected.
 */
#define RTC_CRL_ALRF                   BIT(1)
#define RTC_CRL_ALRF_OFS               1U                                   /*!< RTC CRL: ALRF Bit Offset */
#define RTC_CRL_ALRF_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1)) /*!< RTC CRL: ALRF Bit Value */

/**
 * @brief  Check the RTC CRL ALRF field value
 * @param  regval value to be checked
 */

/**
 * OWF: Overflow flag. This bit is set by hardware when the 64-bit programmable counter overflows. An interrupt is
 * generated if OWIE=1 in the RTC_CRH register. It can be cleared only by software. Writing "1" has no effect. 1'b0 =
 * Overflow not detected. 1'b1 = 64-bit programmable counter overflow occurred.
 */
#define RTC_CRL_OWF                    BIT(2)
#define RTC_CRL_OWF_OFS                2U                                   /*!< RTC CRL: OWF Bit Offset */
#define RTC_CRL_OWF_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2)) /*!< RTC CRL: OWF Bit Value */

/**
 * @brief  Check the RTC CRL OWF field value
 * @param  regval value to be checked
 */

/**
 * CNF: Configuration flag. This bit must be set by software to enter in configuration mode so as to allow new values to
 * be written in the RTC_CNT, RTC_ALR or RTC_PRL registers. The write operation is only executed when the CNF bit is
 * reset by software after has been set. 1'b0 = enabled: Exit configuration mode (start update of RTC registers). 1'b1 =
 * disabled: Enter configuration mode.
 */
#define RTC_CRL_CNF                    BIT(4)
#define RTC_CRL_CNF_OFS                4U                                   /*!< RTC CRL: CNF Bit Offset */
#define RTC_CRL_CNF_VAL(regval)        (BIT(4) & ((uint32_t)(regval) << 4)) /*!< RTC CRL: CNF Bit Value */
#define RTC_CRL_CNF_ENABLED            0x0UL                                /*!< ENABLED */
#define RTC_CRL_CNF_DISABLED           BIT(4)                               /*!< DISABLED */

/**
 * @brief  Check the RTC CRL CNF field value
 * @param  regval value to be checked
 */
#define IS_RTC_CRL_CNF(regval) (((regval) == RTC_CRL_CNF_ENABLED) || \
                                ((regval) == RTC_CRL_CNF_DISABLED))

/** RTOFF: RTC operation OFF The ICB data sync to rtc clk domain done. */
#define RTC_CRL_RTOFF                  BIT(5)

/* ===== RTC PRL Register definition ===== */
#define RTC_PRL_CLK_MASK               BITS(0,19)                           /*!< RTC PRL: CLK Bit Mask */
#define RTC_PRL_CLK_OFS                0U                                   /*!< RTC PRL: CLK Bit Offset */
#define RTC_PRL_CLK(regval)            (BITS(0,19) & ((uint32_t)(regval) << 0))  /*!< RTC PRL: CLK Bit Value */

/* ===== RTC DIV Register definition ===== */
#define RTC_DIV_PRE                    BITS(0,31)

/* ===== RTC CNTH Register definition ===== */
#define RTC_CNTH_NUM_MASK              BITS(0,31)                           /*!< RTC CNTH: NUM Bit Mask */
#define RTC_CNTH_NUM_OFS               0U                                   /*!< RTC CNTH: NUM Bit Offset */
#define RTC_CNTH_NUM(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC CNTH: NUM Bit Value */

/* ===== RTC CNTL Register definition ===== */
#define RTC_CNTL_NUM_MASK              BITS(0,31)                           /*!< RTC CNTL: NUM Bit Mask */
#define RTC_CNTL_NUM_OFS               0U                                   /*!< RTC CNTL: NUM Bit Offset */
#define RTC_CNTL_NUM(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC CNTL: NUM Bit Value */

/* ===== RTC ALRH Register definition ===== */
#define RTC_ALRH_NUM_MASK              BITS(0,31)                           /*!< RTC ALRH: NUM Bit Mask */
#define RTC_ALRH_NUM_OFS               0U                                   /*!< RTC ALRH: NUM Bit Offset */
#define RTC_ALRH_NUM(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC ALRH: NUM Bit Value */

/* ===== RTC ALRL Register definition ===== */
#define RTC_ALRL_NUM_MASK              BITS(0,31)                           /*!< RTC ALRL: NUM Bit Mask */
#define RTC_ALRL_NUM_OFS               0U                                   /*!< RTC ALRL: NUM Bit Offset */
#define RTC_ALRL_NUM(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC ALRL: NUM Bit Value */

/* ===== RTC CALR Register definition ===== */
#define RTC_CALR_CAL_NUM_MASK          BITS(0,8)                            /*!< RTC CALR: CAL_NUM Bit Mask */
#define RTC_CALR_CAL_NUM_OFS           0U                                   /*!< RTC CALR: CAL_NUM Bit Offset */
#define RTC_CALR_CAL_NUM(regval)       (BITS(0,8) & ((uint32_t)(regval) << 0))  /*!< RTC CALR: CAL_NUM Bit Value */

/** Use an 8-second calibration cycle period. */
#define RTC_CALR_CALW8                 BIT(12)
#define RTC_CALR_CALW8_OFS             12U                                  /*!< RTC CALR: CALW8 Bit Offset */
#define RTC_CALR_CALW8_VAL(regval)     (BIT(12) & ((uint32_t)(regval) << 12))  /*!< RTC CALR: CALW8 Bit Value */

/** Use an 16-second calibration cycle period. */
#define RTC_CALR_CALW16                BIT(13)
#define RTC_CALR_CALW16_OFS            13U                                  /*!< RTC CALR: CALW16 Bit Offset */
#define RTC_CALR_CALW16_VAL(regval)    (BIT(13) & ((uint32_t)(regval) << 13))  /*!< RTC CALR: CALW16 Bit Value */

/** Calibration direction 1'b0 = Insert rtc_clk 1'b1 = Mask rtc_clk */
#define RTC_CALR_CAL_DIR               BIT(15)
#define RTC_CALR_CAL_DIR_OFS           15U                                  /*!< RTC CALR: CAL_DIR Bit Offset */
#define RTC_CALR_CAL_DIR_VAL(regval)   (BIT(15) & ((uint32_t)(regval) << 15))  /*!< RTC CALR: CAL_DIR Bit Value */
#define RTC_CALR_CAL_DIR_INSERT        0x0UL                                /*!< INSERT */
#define RTC_CALR_CAL_DIR_MASK          BIT(15)                              /*!< MASK */

/**
 * @brief  Check the RTC CALR CAL DIR field value
 * @param  regval value to be checked
 */
#define IS_RTC_CALR_CAL_DIR(regval) (((regval) == RTC_CALR_CAL_DIR_INSERT) || \
                                     ((regval) == RTC_CALR_CAL_DIR_MASK))

/* ===== RTC VERSION Register definition ===== */
#define RTC_VERSION_NUM                BITS(0,31)

/* ===== RTC TS_CR Register definition ===== */
#define RTC_TS_CR_TSE                  BIT(0)                               /*!< timestamp enable */
#define RTC_TS_CR_TSE_OFS              0U                                   /*!< RTC TS CR: TSE Bit Offset */
#define RTC_TS_CR_TSE_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0)) /*!< RTC TS CR: TSE Bit Value */
#define RTC_TS_CR_TSEDGE               BIT(2)                               /*!< Timestamp event active edge */
#define RTC_TS_CR_TSEDGE_OFS           2U                                   /*!< RTC TS CR: TSEDGE Bit Offset */
#define RTC_TS_CR_TSEDGE_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2)) /*!< RTC TS CR: TSEDGE Bit Value */
#define RTC_TS_CR_TSIE                 BIT(3)                               /*!< Timestamp interrupt enable */
#define RTC_TS_CR_TSIE_OFS             3U                                   /*!< RTC TS CR: TSIE Bit Offset */
#define RTC_TS_CR_TSIE_VAL(regval)     (BIT(3) & ((uint32_t)(regval) << 3)) /*!< RTC TS CR: TSIE Bit Value */

/** Activate timestamp on tamper detection event */
#define RTC_TS_CR_TAMPTS               BIT(8)
#define RTC_TS_CR_TAMPTS_OFS           8U                                   /*!< RTC TS CR: TAMPTS Bit Offset */
#define RTC_TS_CR_TAMPTS_VAL(regval)   (BIT(8) & ((uint32_t)(regval) << 8)) /*!< RTC TS CR: TAMPTS Bit Value */

/* ===== RTC TS_SR Register definition ===== */
#define RTC_TS_SR_TSF                  BIT(0)                               /*!< Timestamp flag */
#define RTC_TS_SR_TSF_OFS              0U                                   /*!< RTC TS SR: TSF Bit Offset */
#define RTC_TS_SR_TSF_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0)) /*!< RTC TS SR: TSF Bit Value */

/* ===== RTC TS_SEC_H Register definition ===== */
#define RTC_TS_SEC_H_TS_SEC_H          BITS(0,31)

/* ===== RTC TS_SEC_L Register definition ===== */
#define RTC_TS_SEC_L_TS_SEC_L          BITS(0,31)

/* ===== RTC RTC0 Register definition ===== */
#define RTC_RTC0_BKP0_MASK             BITS(0,31)                           /*!< RTC RTC0: BKP0 Bit Mask */
#define RTC_RTC0_BKP0_OFS              0U                                   /*!< RTC RTC0: BKP0 Bit Offset */
#define RTC_RTC0_BKP0(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC0: BKP0 Bit Value */

/* ===== RTC RTC1 Register definition ===== */
#define RTC_RTC1_BKP1_MASK             BITS(0,31)                           /*!< RTC RTC1: BKP1 Bit Mask */
#define RTC_RTC1_BKP1_OFS              0U                                   /*!< RTC RTC1: BKP1 Bit Offset */
#define RTC_RTC1_BKP1(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC1: BKP1 Bit Value */

/* ===== RTC RTC2 Register definition ===== */
#define RTC_RTC2_BKP2_MASK             BITS(0,31)                           /*!< RTC RTC2: BKP2 Bit Mask */
#define RTC_RTC2_BKP2_OFS              0U                                   /*!< RTC RTC2: BKP2 Bit Offset */
#define RTC_RTC2_BKP2(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC2: BKP2 Bit Value */

/* ===== RTC RTC3 Register definition ===== */
#define RTC_RTC3_BKP3_MASK             BITS(0,31)                           /*!< RTC RTC3: BKP3 Bit Mask */
#define RTC_RTC3_BKP3_OFS              0U                                   /*!< RTC RTC3: BKP3 Bit Offset */
#define RTC_RTC3_BKP3(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC3: BKP3 Bit Value */

/* ===== RTC RTC4 Register definition ===== */
#define RTC_RTC4_BKP4_MASK             BITS(0,31)                           /*!< RTC RTC4: BKP4 Bit Mask */
#define RTC_RTC4_BKP4_OFS              0U                                   /*!< RTC RTC4: BKP4 Bit Offset */
#define RTC_RTC4_BKP4(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC4: BKP4 Bit Value */

/* ===== RTC RTC5 Register definition ===== */
#define RTC_RTC5_BKP5_MASK             BITS(0,31)                           /*!< RTC RTC5: BKP5 Bit Mask */
#define RTC_RTC5_BKP5_OFS              0U                                   /*!< RTC RTC5: BKP5 Bit Offset */
#define RTC_RTC5_BKP5(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC5: BKP5 Bit Value */

/* ===== RTC RTC6 Register definition ===== */
#define RTC_RTC6_BKP6_MASK             BITS(0,31)                           /*!< RTC RTC6: BKP6 Bit Mask */
#define RTC_RTC6_BKP6_OFS              0U                                   /*!< RTC RTC6: BKP6 Bit Offset */
#define RTC_RTC6_BKP6(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC6: BKP6 Bit Value */

/* ===== RTC RTC7 Register definition ===== */
#define RTC_RTC7_BKP7_MASK             BITS(0,31)                           /*!< RTC RTC7: BKP7 Bit Mask */
#define RTC_RTC7_BKP7_OFS              0U                                   /*!< RTC RTC7: BKP7 Bit Offset */
#define RTC_RTC7_BKP7(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC7: BKP7 Bit Value */

/* ===== RTC RTC8 Register definition ===== */
#define RTC_RTC8_BKP8_MASK             BITS(0,31)                           /*!< RTC RTC8: BKP8 Bit Mask */
#define RTC_RTC8_BKP8_OFS              0U                                   /*!< RTC RTC8: BKP8 Bit Offset */
#define RTC_RTC8_BKP8(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC8: BKP8 Bit Value */

/* ===== RTC RTC9 Register definition ===== */
#define RTC_RTC9_BKP9_MASK             BITS(0,31)                           /*!< RTC RTC9: BKP9 Bit Mask */
#define RTC_RTC9_BKP9_OFS              0U                                   /*!< RTC RTC9: BKP9 Bit Offset */
#define RTC_RTC9_BKP9(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC9: BKP9 Bit Value */

/* ===== RTC RTC10 Register definition ===== */
#define RTC_RTC10_BKP10_MASK           BITS(0,31)                           /*!< RTC RTC10: BKP10 Bit Mask */
#define RTC_RTC10_BKP10_OFS            0U                                   /*!< RTC RTC10: BKP10 Bit Offset */
#define RTC_RTC10_BKP10(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC10: BKP10 Bit Value */

/* ===== RTC RTC11 Register definition ===== */
#define RTC_RTC11_BKP11_MASK           BITS(0,31)                           /*!< RTC RTC11: BKP11 Bit Mask */
#define RTC_RTC11_BKP11_OFS            0U                                   /*!< RTC RTC11: BKP11 Bit Offset */
#define RTC_RTC11_BKP11(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC11: BKP11 Bit Value */

/* ===== RTC RTC12 Register definition ===== */
#define RTC_RTC12_BKP12_MASK           BITS(0,31)                           /*!< RTC RTC12: BKP12 Bit Mask */
#define RTC_RTC12_BKP12_OFS            0U                                   /*!< RTC RTC12: BKP12 Bit Offset */
#define RTC_RTC12_BKP12(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC12: BKP12 Bit Value */

/* ===== RTC RTC13 Register definition ===== */
#define RTC_RTC13_BKP13_MASK           BITS(0,31)                           /*!< RTC RTC13: BKP13 Bit Mask */
#define RTC_RTC13_BKP13_OFS            0U                                   /*!< RTC RTC13: BKP13 Bit Offset */
#define RTC_RTC13_BKP13(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC13: BKP13 Bit Value */

/* ===== RTC RTC14 Register definition ===== */
#define RTC_RTC14_BKP14_MASK           BITS(0,31)                           /*!< RTC RTC14: BKP14 Bit Mask */
#define RTC_RTC14_BKP14_OFS            0U                                   /*!< RTC RTC14: BKP14 Bit Offset */
#define RTC_RTC14_BKP14(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC14: BKP14 Bit Value */

/* ===== RTC RTC15 Register definition ===== */
#define RTC_RTC15_BKP15_MASK           BITS(0,31)                           /*!< RTC RTC15: BKP15 Bit Mask */
#define RTC_RTC15_BKP15_OFS            0U                                   /*!< RTC RTC15: BKP15 Bit Offset */
#define RTC_RTC15_BKP15(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC15: BKP15 Bit Value */

/* ===== RTC RTC16 Register definition ===== */
#define RTC_RTC16_BKP16_MASK           BITS(0,31)                           /*!< RTC RTC16: BKP16 Bit Mask */
#define RTC_RTC16_BKP16_OFS            0U                                   /*!< RTC RTC16: BKP16 Bit Offset */
#define RTC_RTC16_BKP16(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC16: BKP16 Bit Value */

/* ===== RTC RTC17 Register definition ===== */
#define RTC_RTC17_BKP17_MASK           BITS(0,31)                           /*!< RTC RTC17: BKP17 Bit Mask */
#define RTC_RTC17_BKP17_OFS            0U                                   /*!< RTC RTC17: BKP17 Bit Offset */
#define RTC_RTC17_BKP17(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC17: BKP17 Bit Value */

/* ===== RTC RTC18 Register definition ===== */
#define RTC_RTC18_BKP18_MASK           BITS(0,31)                           /*!< RTC RTC18: BKP18 Bit Mask */
#define RTC_RTC18_BKP18_OFS            0U                                   /*!< RTC RTC18: BKP18 Bit Offset */
#define RTC_RTC18_BKP18(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC18: BKP18 Bit Value */

/* ===== RTC RTC19 Register definition ===== */
#define RTC_RTC19_BKP19_MASK           BITS(0,31)                           /*!< RTC RTC19: BKP19 Bit Mask */
#define RTC_RTC19_BKP19_OFS            0U                                   /*!< RTC RTC19: BKP19 Bit Offset */
#define RTC_RTC19_BKP19(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC19: BKP19 Bit Value */

/* ===== RTC RTC20 Register definition ===== */
#define RTC_RTC20_BKP20_MASK           BITS(0,31)                           /*!< RTC RTC20: BKP20 Bit Mask */
#define RTC_RTC20_BKP20_OFS            0U                                   /*!< RTC RTC20: BKP20 Bit Offset */
#define RTC_RTC20_BKP20(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC20: BKP20 Bit Value */

/* ===== RTC RTC21 Register definition ===== */
#define RTC_RTC21_BKP21_MASK           BITS(0,31)                           /*!< RTC RTC21: BKP21 Bit Mask */
#define RTC_RTC21_BKP21_OFS            0U                                   /*!< RTC RTC21: BKP21 Bit Offset */
#define RTC_RTC21_BKP21(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC21: BKP21 Bit Value */

/* ===== RTC RTC22 Register definition ===== */
#define RTC_RTC22_BKP22_MASK           BITS(0,31)                           /*!< RTC RTC22: BKP22 Bit Mask */
#define RTC_RTC22_BKP22_OFS            0U                                   /*!< RTC RTC22: BKP22 Bit Offset */
#define RTC_RTC22_BKP22(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC22: BKP22 Bit Value */

/* ===== RTC RTC23 Register definition ===== */
#define RTC_RTC23_BKP23_MASK           BITS(0,31)                           /*!< RTC RTC23: BKP23 Bit Mask */
#define RTC_RTC23_BKP23_OFS            0U                                   /*!< RTC RTC23: BKP23 Bit Offset */
#define RTC_RTC23_BKP23(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC23: BKP23 Bit Value */

/* ===== RTC RTC24 Register definition ===== */
#define RTC_RTC24_BKP24_MASK           BITS(0,31)                           /*!< RTC RTC24: BKP24 Bit Mask */
#define RTC_RTC24_BKP24_OFS            0U                                   /*!< RTC RTC24: BKP24 Bit Offset */
#define RTC_RTC24_BKP24(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC24: BKP24 Bit Value */

/* ===== RTC RTC25 Register definition ===== */
#define RTC_RTC25_BKP25_MASK           BITS(0,31)                           /*!< RTC RTC25: BKP25 Bit Mask */
#define RTC_RTC25_BKP25_OFS            0U                                   /*!< RTC RTC25: BKP25 Bit Offset */
#define RTC_RTC25_BKP25(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC25: BKP25 Bit Value */

/* ===== RTC RTC26 Register definition ===== */
#define RTC_RTC26_BKP26_MASK           BITS(0,31)                           /*!< RTC RTC26: BKP26 Bit Mask */
#define RTC_RTC26_BKP26_OFS            0U                                   /*!< RTC RTC26: BKP26 Bit Offset */
#define RTC_RTC26_BKP26(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC26: BKP26 Bit Value */

/* ===== RTC RTC27 Register definition ===== */
#define RTC_RTC27_BKP27_MASK           BITS(0,31)                           /*!< RTC RTC27: BKP27 Bit Mask */
#define RTC_RTC27_BKP27_OFS            0U                                   /*!< RTC RTC27: BKP27 Bit Offset */
#define RTC_RTC27_BKP27(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC27: BKP27 Bit Value */

/* ===== RTC RTC28 Register definition ===== */
#define RTC_RTC28_BKP28_MASK           BITS(0,31)                           /*!< RTC RTC28: BKP28 Bit Mask */
#define RTC_RTC28_BKP28_OFS            0U                                   /*!< RTC RTC28: BKP28 Bit Offset */
#define RTC_RTC28_BKP28(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC28: BKP28 Bit Value */

/* ===== RTC RTC29 Register definition ===== */
#define RTC_RTC29_BKP29_MASK           BITS(0,31)                           /*!< RTC RTC29: BKP29 Bit Mask */
#define RTC_RTC29_BKP29_OFS            0U                                   /*!< RTC RTC29: BKP29 Bit Offset */
#define RTC_RTC29_BKP29(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC29: BKP29 Bit Value */

/* ===== RTC RTC30 Register definition ===== */
#define RTC_RTC30_BKP30_MASK           BITS(0,31)                           /*!< RTC RTC30: BKP30 Bit Mask */
#define RTC_RTC30_BKP30_OFS            0U                                   /*!< RTC RTC30: BKP30 Bit Offset */
#define RTC_RTC30_BKP30(regval)        (BITS(0,31) & ((uint32_t)(regval) << 0))  /*!< RTC RTC30: BKP30 Bit Value */

/* ===== RTC TAMP_CR Register definition ===== */
#define RTC_TAMP_CR_TAMP0_EN           BIT(0)                               /*!< Tamper detection on TAMP_IN1 enable */
#define RTC_TAMP_CR_TAMP0_EN_OFS       0U                                   /*!< RTC TAMP CR: TAMP0_EN Bit Offset */
#define RTC_TAMP_CR_TAMP0_EN_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))  /*!< RTC TAMP CR: TAMP0_EN Bit Value */
#define RTC_TAMP_CR_TAMP0_IE           BIT(1)                               /*!< Tamper 1 interrupt enable */
#define RTC_TAMP_CR_TAMP0_IE_OFS       1U                                   /*!< RTC TAMP CR: TAMP0_IE Bit Offset */
#define RTC_TAMP_CR_TAMP0_IE_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))  /*!< RTC TAMP CR: TAMP0_IE Bit Value */
#define RTC_TAMP_CR_TAMP0_MSK          BIT(2)                               /*!< Tamper 1 mask */
#define RTC_TAMP_CR_TAMP0_MSK_OFS      2U                                   /*!< RTC TAMP CR: TAMP0_MSK Bit Offset */
#define RTC_TAMP_CR_TAMP0_MSK_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))  /*!< RTC TAMP CR: TAMP0_MSK Bit Value */
#define RTC_TAMP_CR_TAMP0_MODE         BIT(3)                               /*!< Tamper 1 active mode */
#define RTC_TAMP_CR_TAMP0_MODE_OFS     3U                                   /*!< RTC TAMP CR: TAMP0_MODE Bit Offset */

/** RTC TAMP CR: TAMP0_MODE Bit Value */
#define RTC_TAMP_CR_TAMP0_MODE_VAL(regval) (BIT(3) & ((uint32_t)(regval) << 3))
#define RTC_TAMP_CR_TAMP1_EN           BIT(4)                               /*!< Tamper detection on TAMP_IN1 enable */
#define RTC_TAMP_CR_TAMP1_EN_OFS       4U                                   /*!< RTC TAMP CR: TAMP1_EN Bit Offset */
#define RTC_TAMP_CR_TAMP1_EN_VAL(regval) (BIT(4) & ((uint32_t)(regval) << 4))  /*!< RTC TAMP CR: TAMP1_EN Bit Value */
#define RTC_TAMP_CR_TAMP1_IE           BIT(5)                               /*!< Tamper 1 interrupt enable */
#define RTC_TAMP_CR_TAMP1_IE_OFS       5U                                   /*!< RTC TAMP CR: TAMP1_IE Bit Offset */
#define RTC_TAMP_CR_TAMP1_IE_VAL(regval) (BIT(5) & ((uint32_t)(regval) << 5))  /*!< RTC TAMP CR: TAMP1_IE Bit Value */
#define RTC_TAMP_CR_TAMP1_MSK          BIT(6)                               /*!< Tamper 1 mask */
#define RTC_TAMP_CR_TAMP1_MSK_OFS      6U                                   /*!< RTC TAMP CR: TAMP1_MSK Bit Offset */
#define RTC_TAMP_CR_TAMP1_MSK_VAL(regval) (BIT(6) & ((uint32_t)(regval) << 6))  /*!< RTC TAMP CR: TAMP1_MSK Bit Value */
#define RTC_TAMP_CR_TAMP1_MODE         BIT(7)                               /*!< Tamper 1 active mode */
#define RTC_TAMP_CR_TAMP1_MODE_OFS     7U                                   /*!< RTC TAMP CR: TAMP1_MODE Bit Offset */

/** RTC TAMP CR: TAMP1_MODE Bit Value */
#define RTC_TAMP_CR_TAMP1_MODE_VAL(regval) (BIT(7) & ((uint32_t)(regval) << 7))
#define RTC_TAMP_CR_ITAMP0_EN          BIT(8)                               /*!< Tamper detection on TAMP_IN1 enable */
#define RTC_TAMP_CR_ITAMP0_EN_OFS      8U                                   /*!< RTC TAMP CR: ITAMP0_EN Bit Offset */
#define RTC_TAMP_CR_ITAMP0_EN_VAL(regval) (BIT(8) & ((uint32_t)(regval) << 8))  /*!< RTC TAMP CR: ITAMP0_EN Bit Value */
#define RTC_TAMP_CR_ITAMP0_IE          BIT(9)                               /*!< Tamper 1 interrupt enable */
#define RTC_TAMP_CR_ITAMP0_IE_OFS      9U                                   /*!< RTC TAMP CR: ITAMP0_IE Bit Offset */
#define RTC_TAMP_CR_ITAMP0_IE_VAL(regval) (BIT(9) & ((uint32_t)(regval) << 9))  /*!< RTC TAMP CR: ITAMP0_IE Bit Value */
#define RTC_TAMP_CR_ITAMP0_MSK         BIT(10)                              /*!< Tamper 1 mask */
#define RTC_TAMP_CR_ITAMP0_MSK_OFS     10U                                  /*!< RTC TAMP CR: ITAMP0_MSK Bit Offset */

/** RTC TAMP CR: ITAMP0_MSK Bit Value */
#define RTC_TAMP_CR_ITAMP0_MSK_VAL(regval) (BIT(10) & ((uint32_t)(regval) << 10))
#define RTC_TAMP_CR_ITAMP1_EN          BIT(11)                              /*!< Tamper detection on TAMP_IN1 enable */
#define RTC_TAMP_CR_ITAMP1_EN_OFS      11U                                  /*!< RTC TAMP CR: ITAMP1_EN Bit Offset */

/** RTC TAMP CR: ITAMP1_EN Bit Value */
#define RTC_TAMP_CR_ITAMP1_EN_VAL(regval) (BIT(11) & ((uint32_t)(regval) << 11))
#define RTC_TAMP_CR_ITAMP1_IE          BIT(12)                              /*!< Tamper 1 interrupt enable */
#define RTC_TAMP_CR_ITAMP1_IE_OFS      12U                                  /*!< RTC TAMP CR: ITAMP1_IE Bit Offset */

/** RTC TAMP CR: ITAMP1_IE Bit Value */
#define RTC_TAMP_CR_ITAMP1_IE_VAL(regval) (BIT(12) & ((uint32_t)(regval) << 12))
#define RTC_TAMP_CR_ITAMP1_MSK         BIT(13)                              /*!< Tamper 1 mask */
#define RTC_TAMP_CR_ITAMP1_MSK_OFS     13U                                  /*!< RTC TAMP CR: ITAMP1_MSK Bit Offset */

/** RTC TAMP CR: ITAMP1_MSK Bit Value */
#define RTC_TAMP_CR_ITAMP1_MSK_VAL(regval) (BIT(13) & ((uint32_t)(regval) << 13))

/* ===== RTC TAMP_FLTCR Register definition ===== */

/**
 * Active tamper filter enable 0: Active tamper filtering disable 1: Active tamper filtering enable: a tamper event is
 * detected when 2 comparison mismatches occur out of 4 consecutive samples.
 */
#define RTC_TAMP_FLTCR_TAMP_FLTEN      BIT(0)

/** RTC TAMP FLTCR: TAMP_FLTEN Bit Offset */
#define RTC_TAMP_FLTCR_TAMP_FLTEN_OFS  0U

/** RTC TAMP FLTCR: TAMP_FLTEN Bit Value */
#define RTC_TAMP_FLTCR_TAMP_FLTEN_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))
#define RTC_TAMP_FLTCR_TAMP_FREQ_MASK  BITS(1,3)                            /*!< RTC TAMP FLTCR: TAMP_FREQ Bit Mask */
#define RTC_TAMP_FLTCR_TAMP_FREQ_OFS   1U                                   /*!< RTC TAMP FLTCR: TAMP_FREQ Bit Offset */

/** RTC TAMP FLTCR: TAMP_FREQ Bit Value */
#define RTC_TAMP_FLTCR_TAMP_FREQ(regval) (BITS(1,3) & ((uint32_t)(regval) << 1))
#define RTC_TAMP_FLTCR_TAMP_FLT_MASK   BITS(4,5)                            /*!< RTC TAMP FLTCR: TAMP_FLT Bit Mask */
#define RTC_TAMP_FLTCR_TAMP_FLT_OFS    4U                                   /*!< RTC TAMP FLTCR: TAMP_FLT Bit Offset */

/** RTC TAMP FLTCR: TAMP_FLT Bit Value */
#define RTC_TAMP_FLTCR_TAMP_FLT(regval) (BITS(4,5) & ((uint32_t)(regval) << 4))
#define RTC_TAMP_FLTCR_TAMP0_TRG       BIT(16)                              /*!< Active level for tamper 1 input */
#define RTC_TAMP_FLTCR_TAMP0_TRG_OFS   16U                                  /*!< RTC TAMP FLTCR: TAMP0_TRG Bit Offset */

/** RTC TAMP FLTCR: TAMP0_TRG Bit Value */
#define RTC_TAMP_FLTCR_TAMP0_TRG_VAL(regval) (BIT(16) & ((uint32_t)(regval) << 16))
#define RTC_TAMP_FLTCR_TAMP1_TRG       BIT(17)                              /*!< Active level for tamper 1 input */
#define RTC_TAMP_FLTCR_TAMP1_TRG_OFS   17U                                  /*!< RTC TAMP FLTCR: TAMP1_TRG Bit Offset */

/** RTC TAMP FLTCR: TAMP1_TRG Bit Value */
#define RTC_TAMP_FLTCR_TAMP1_TRG_VAL(regval) (BIT(17) & ((uint32_t)(regval) << 17))

/* ===== RTC TAMP_SR Register definition ===== */
#define RTC_TAMP_SR_TAMP0_F            BIT(0)                               /*!< TAMP1 status flag */
#define RTC_TAMP_SR_TAMP0_F_OFS        0U                                   /*!< RTC TAMP SR: TAMP0_F Bit Offset */
#define RTC_TAMP_SR_TAMP0_F_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))  /*!< RTC TAMP SR: TAMP0_F Bit Value */
#define RTC_TAMP_SR_TAMP0_IF           BIT(1)                               /*!< TAMP1 interrupt status flag */
#define RTC_TAMP_SR_TAMP1_F            BIT(2)                               /*!< TAMP1 status flag */
#define RTC_TAMP_SR_TAMP1_F_OFS        2U                                   /*!< RTC TAMP SR: TAMP1_F Bit Offset */
#define RTC_TAMP_SR_TAMP1_F_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))  /*!< RTC TAMP SR: TAMP1_F Bit Value */
#define RTC_TAMP_SR_TAMP1_IF           BIT(3)                               /*!< TAMP1 interrupt status flag */
#define RTC_TAMP_SR_ITAMP0_F           BIT(4)                               /*!< TAMP1 status flag */
#define RTC_TAMP_SR_ITAMP0_F_OFS       4U                                   /*!< RTC TAMP SR: ITAMP0_F Bit Offset */
#define RTC_TAMP_SR_ITAMP0_F_VAL(regval) (BIT(4) & ((uint32_t)(regval) << 4))  /*!< RTC TAMP SR: ITAMP0_F Bit Value */
#define RTC_TAMP_SR_ITAMP0_IF          BIT(5)                               /*!< TAMP1 interrupt status flag */
#define RTC_TAMP_SR_ITAMP1_F           BIT(6)                               /*!< TAMP1 status flag */
#define RTC_TAMP_SR_ITAMP1_F_OFS       6U                                   /*!< RTC TAMP SR: ITAMP1_F Bit Offset */
#define RTC_TAMP_SR_ITAMP1_F_VAL(regval) (BIT(6) & ((uint32_t)(regval) << 6))  /*!< RTC TAMP SR: ITAMP1_F Bit Value */
#define RTC_TAMP_SR_ITAMP1_IF          BIT(7)                               /*!< TAMP1 interrupt status flag */

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Wait RTC last write operation finished
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_lw_off_wait(RTC_TypeDef *rtc);

/**
 * @brief  Enter RTC configuration mode
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_config_mode_enter(RTC_TypeDef *rtc);

/**
 * @brief  Exit RTC configuration mode
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_config_mode_exit(RTC_TypeDef *rtc);

/**
 * @brief  Set RTC counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  cnt set the value of counter register,range from
 *         0 to 2^64-1
 */
void rtc_counter_set(RTC_TypeDef *rtc, uint64_t cnt);

/**
 * @brief  Set RTC prescaler value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  prl set the value of prescaler register,range from
 *         0 to 2^20-1
 */
void rtc_prescaler_set(RTC_TypeDef *rtc, uint32_t prl);

/**
 * @brief  Set RTC alarm value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  alarm set the value of alarm register,range from
 *         0 to 2^64-1
 */
void rtc_alarm_set(RTC_TypeDef *rtc, uint64_t alarm);

/**
 * @brief  Get RTC counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 *
 * @return RTC counter value
 */
uint64_t rtc_counter_get(RTC_TypeDef *rtc);

/**
 * @brief  Get RTC prescaler counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 *
 * @return RTC prescaler counter value
 */
uint32_t rtc_divider_get(RTC_TypeDef *rtc);

/**
 * @brief  Get RTC flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_FLAG_SECOND: second interrupt flag
 *     - RTC_FLAG_ALARM: alarm interrupt flag
 *     - RTC_FLAG_OVERFLOW: overflow interrupt flag
 *     - RTC_FLAG_CNF: configuration flag
 *     - RTC_FLAG_RTOFF: RTC operation OFF (icb_clk -> rtc_clk done) flag
 *
 * @return SET or RESET
 */
FlagStatus rtc_flag_get(RTC_TypeDef *rtc, uint32_t flag);

/**
 * @brief  Clear RTC flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_FLAG_SECOND: second interrupt flag
 *     - RTC_FLAG_ALARM: alarm interrupt flag
 *     - RTC_FLAG_OVERFLOW: overflow interrupt flag
 *     - RTC_FLAG_CNF: configuration flag
 *     - RTC_FLAG_RTOFF: RTC operation OFF (icb_clk -> rtc_clk done) flag
 */
void rtc_flag_clear(RTC_TypeDef *rtc, uint32_t flag);

/**
 * @brief  Get RTC interrupt flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_CRL_SECF: second interrupt flag
 *     - RTC_CRL_ALRF: alarm interrupt flag
 *     - RTC_CRL_OWF: overflow interrupt flag
 *
 * @return SET or RESET
 */
FlagStatus rtc_interrupt_flag_get(RTC_TypeDef *rtc, uint32_t flag);

/**
 * @brief  Clear RTC interrupt flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_CRL_SECF: second interrupt flag
 *     - RTC_CRL_ALRF: alarm interrupt flag
 *     - RTC_CRL_OWF: overflow interrupt flag
 */
void rtc_interrupt_flag_clear(RTC_TypeDef *rtc, uint32_t flag);

/**
 * @brief  Enable RTC interrupt
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  interrupt which interrupt want to enable
 *     - RTC_CRH_SECIE: second interrupt Enable
 *     - RTC_CRH_ALRIE: alarm interrupt Enable
 *     - RTC_CRH_OWIE: overflow interrupt Enable
 */
void rtc_interrupt_enable(RTC_TypeDef *rtc, uint32_t interrupt);

/**
 * @brief  Disable RTC Interrupt
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  interrupt which interrupt want to disable
 *     - RTC_CRH_SECIE: second interrupt Enable
 *     - RTC_CRH_ALRIE: alarm interrupt Enable
 *     - RTC_CRH_OWIE: overflow interrupt Enable
 */
void rtc_interrupt_disable(RTC_TypeDef *rtc, uint32_t interrupt);

/**
 * @brief  RTC smooth digital calibration config
 *
 * During each calibration cycle (default 32s, i.e. 2^20 rtc_clk cycles), cal_num rtc_clk
 * cycles are evenly inserted or masked, so the average rtc_clk frequency is corrected by
 * cal_num / calibration_cycles.
 *
 * The value is latched together with the enable bit, so this function may be
 * called before or after rtc_calibration_enable(ENABLE).
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  cal_num number of rtc_clk cycles inserted/masked per calibration cycle(0 ~ RTC_CAL_NUM_MAX)
 * @param  cal_dir RTC_CALR_CAL_DIR_INSERT (speed up) or RTC_CALR_CAL_DIR_MASK (slow down)
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 */
void rtc_calibration_config(RTC_TypeDef *rtc, uint32_t cal_num, uint32_t cal_dir, uint32_t window);

/**
 * @brief  Enable or disable the RTC smooth digital calibration
 *
 * The enable bit is written inside the configuration mode, and the last value
 * written by rtc_calibration_config() is written again in the same transaction,
 * because this is the only way the ip latches the calibration.
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  enable ENABLE or DISABLE
 */
void rtc_calibration_enable(RTC_TypeDef *rtc, uint32_t enable);

/**
 * @brief  Convert frequency error(ppm) to cal_num
 *
 * @param  ppm frequency error, positive means the RTC is too fast
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 *
 * @return cal_num (0 ~ RTC_CAL_NUM_MAX)
 */
uint32_t rtc_calibration_ppm_to_num(int32_t ppm, uint32_t window);

/**
 * @brief  Convert cal_num to frequency error(ppm)
 *
 * @param  cal_num number of rtc_clk cycles inserted/masked per calibration cycle
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 *
 * @return frequency correction in ppm
 */
int32_t rtc_calibration_num_to_ppm(uint32_t cal_num, uint32_t window);

/**
 * @brief  Config RTC calibration by frequency error(ppm)
 *
 * The direction is chosen so that the rtc is really corrected on this ip, see
 * RTC_CAL_DIR_POLARITY_INVERTED. rtc_calibration_enable(ENABLE) is still needed
 * to start the calibration.
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  ppm frequency error, positive means the RTC is too fast(mask rtc_clk),
 *            negative means the RTC is too slow(insert rtc_clk)
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 */
void rtc_calibration_ppm_config(RTC_TypeDef *rtc, int32_t ppm, uint32_t window);

/**
 * @brief  Write the timestamp control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TS_CR
 */
void rtc_timestamp_control_set(RTC_TypeDef *rtc, uint32_t value);

/**
 * @brief  Enable the timestamp capture on the timestamp pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_pad_config(RTC_TypeDef *rtc);

/**
 * @brief  Enable the timestamp capture on a tamper event
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_tamper_config(RTC_TypeDef *rtc);

/**
 * @brief  Get the timestamp status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SR register
 */
uint32_t rtc_timestamp_status_get(RTC_TypeDef *rtc);

/**
 * @brief  Clear the timestamp status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_status_clear(RTC_TypeDef *rtc);

/**
 * @brief  Get the high 32 bits of the timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SEC_H register
 */
uint32_t rtc_timestamp_seconds_high_get(RTC_TypeDef *rtc);

/**
 * @brief  Get the low 32 bits of the timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SEC_L register
 */
uint32_t rtc_timestamp_seconds_low_get(RTC_TypeDef *rtc);

/**
 * @brief  Get the 64-bit timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Timestamp of the last capture, in seconds
 */
uint64_t rtc_timestamp_seconds_get(RTC_TypeDef *rtc);

/**
 * @brief  Write the tamper control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TAMP_CR
 */
void rtc_tamper_control_set(RTC_TypeDef *rtc, uint32_t value);

/**
 * @brief  Configure the tampers in active mode on the tamper pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_active_pad_config(RTC_TypeDef *rtc);

/**
 * @brief  Configure the tampers in passive mode on the tamper pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_passive_pad_config(RTC_TypeDef *rtc);

/**
 * @brief  Enable the tamper channel 1
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_channel1_config(RTC_TypeDef *rtc);

/**
 * @brief  Write the tamper filter control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TAMP_FLTCR
 */
void rtc_tamper_filter_config(RTC_TypeDef *rtc, uint32_t value);

/**
 * @brief  Configure the tamper filter for an active rising edge
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_filter_active_rising_config(RTC_TypeDef *rtc);

/**
 * @brief  Configure the tamper filter for a passive pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_filter_passive_config(RTC_TypeDef *rtc);

/**
 * @brief  Get the tamper status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TAMP_SR register
 */
uint32_t rtc_tamper_status_get(RTC_TypeDef *rtc);

/**
 * @brief  Clear the tamper status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_status_clear(RTC_TypeDef *rtc);

#ifdef __cplusplus
}
#endif

#endif /* T0_RTC_H */
