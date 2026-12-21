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

#ifndef T0_COMP_H
#define T0_COMP_H

/*!
 * @file     t0_comp.h
 * @brief    This file contains all the function prototypes for the COMP firmware
 *
 * The COMP IP provides 2 comparators (CFG1 / CFG2), shared input select
 * registers (INP1 / INP2) and output routing register (OR).
 */

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ===== Raw register access ===== */
/*! Register address is : COMP_BASE + offset */
#define COMP_REG32(p, i)                        (*(volatile uint32_t *) ((p) + (i)))
#define COMP_REG(offset)                        COMP_REG32(COMP_BASE, offset)

/* ===== Register offset ===== */
#define COMP_SR                                 0x00    /*!< COMP status register, c1val/c2val and interrupt flags */
#define COMP_ICFR                               0x04    /*!< COMP interrupt clear flag register */
#define COMP_CFG1                               0x0C    /*!< COMP channel 1 configuration register */
#define COMP_CFG2                               0x10    /*!< COMP channel 2 configuration register */
#define COMP_OR                                 0x18    /*!< COMP output routing register */
#define COMP_INP1                               0x1C    /*!< COMP channel 1 input select register */
#define COMP_INP2                               0x20    /*!< COMP channel 2 input select register */
#define COMP_VER                                0x24    /*!< COMP version register */

/* ===== Register field bit mask ===== */
/* ===== COMP SR register definition ===== */
#define COMP_SR_C1VAL                           BIT(0)      /*!< C1VAL : comparator 1 output level */
#define COMP_SR_C2VAL                           BIT(1)      /*!< C2VAL : comparator 2 output level */
#define COMP_SR_C1IF                            BIT(16)     /*!< C1IF : comparator 1 interrupt flag */
#define COMP_SR_C2IF                            BIT(17)     /*!< C2IF : comparator 2 interrupt flag */

/* ===== COMP ICFR register definition ===== */
#define COMP_ICFR_CC1IF                         BIT(0)      /*!< CC1IF : clear comparator 1 interrupt flag */
#define COMP_ICFR_CC2IF                         BIT(1)      /*!< CC2IF : clear comparator 2 interrupt flag */

/* ===== COMP CFG1 / CFG2 register definition ===== */
#define COMP_CFGR_LOCK                          BIT(31)     /*!< LOCK : write protection of the config register */
#define COMP_CFGR_BLANKING                      BITS(24,27) /*!< BLANKING[27:24] : blanking source select */
#define COMP_CFGR_INPSEL                        BIT(20)     /*!< INPSEL : positive input select */
#define COMP_CFGR_INMSEL                        BITS(16,18) /*!< INMSEL[18:16] : negative input select */
#define COMP_CFGR_PWRMODE                       BITS(12,13) /*!< PWRMODE[13:12] : power mode select */
#define COMP_CFGR_HYST                          BITS(8,9)   /*!< HYST[9:8] : hysteresis select */
#define COMP_CFGR_ITEN                          BIT(6)      /*!< ITEN : interrupt enable */
#define COMP_CFGR_WINMODE                       BIT(4)      /*!< WINMODE : window mode, CFG2 only */
#define COMP_CFGR_POLARITY                      BIT(3)      /*!< POLARITY : output polarity inversion */
#define COMP_CFGR_SCALEN                        BIT(2)      /*!< SCALEN : internal scaling network enable */
#define COMP_CFGR_BRGEN                         BIT(1)      /*!< BRGEN : internal bridge generator enable */
#define COMP_CFGR_EN                            BIT(0)      /*!< EN : comparator enable */

/* ===== COMP OR register definition ===== */
#define COMP_OR_OR                              BITS(11,31) /*!< OR[31:11] : output routing select */
#define COMP_OR_AFOP                            BITS(0,10)  /*!< AFOP[10:0] : alternate function output pads */

/* ===== COMP INP1 / INP2 register definition ===== */
#define COMP_INP_SEL                            BIT(0)      /*!< SEL : positive input mux select */

/* ===== Value definitions ===== */
#define COMP_CH1                                0           /*!< COMP channel 1, config register CFG1 / INP1 */
#define COMP_CH2                                1           /*!< COMP channel 2, config register CFG2 / INP2 */

#define COMP_INMSEL_1_2_VREF                    3           /*!< CFG.INMSEL : negative input = 1/2 VREF (bridge) */

#define COMP_HYST_NONE                          0           /*!< CFG.HYST : no hysteresis */
#define COMP_POLARITY_NORMAL                    0           /*!< CFG.POLARITY : output not inverted */
#define COMP_POLARITY_INVERTED                  1           /*!< CFG.POLARITY : output inverted */
#define COMP_ITEN_DISABLE                       0           /*!< CFG.ITEN : interrupt disable */
#define COMP_ITEN_ENABLE                        1           /*!< CFG.ITEN : interrupt enable */

/**
 * @brief  Check the COMP channel id parameters
 */
#define IS_COMP_CHANNEL(CHANNEL)                (((CHANNEL) == COMP_CH1) || ((CHANNEL) == COMP_CH2))
#define IS_COMP_INMSEL(INMSEL)                  ((INMSEL) <= 0x7)
#define IS_COMP_HYST(HYST)                      ((HYST) <= 0x3)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Unlock the config register of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 */
void comp_unlock(uint8_t comp_id);

/**
 * @brief  Lock the config register of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 *
 * No register is writable until the next reset.
 */
void comp_lock(uint8_t comp_id);

/**
 * @brief  Configure the output routing register
 * @param  or_val value written to the OR register, OR[31:11] selects the output routing, AFOP[10:0] the af output pads
 */
void comp_set_output_route(uint32_t or_val);

/**
 * @brief  Configure a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @param  inmsel negative input select, e.g. COMP_INMSEL_1_2_VREF
 * @param  hyst hysteresis select: COMP_HYST_NONE ~ 3
 * @param  polarity COMP_POLARITY_NORMAL or COMP_POLARITY_INVERTED
 * @param  iten COMP_ITEN_DISABLE or COMP_ITEN_ENABLE
 *
 * The comparator is enabled with the internal bridge generator and scaling network.
 */
void comp_config(uint8_t comp_id, uint8_t inmsel, uint8_t hyst, uint8_t polarity, uint8_t iten);

/**
 * @brief  Configure the positive input mux select of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @param  sel INP1/INP2.SEL : positive input select
 */
void comp_set_input_select(uint8_t comp_id, uint8_t sel);

/**
 * @brief  Get the output level of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @return 1 when Vin+ > Vin- (polarity normal), otherwise 0
 */
uint32_t comp_get_output_level(uint8_t comp_id);

/**
 * @brief  Clear the interrupt flag of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 */
void comp_clear_int_flag(uint8_t comp_id);

#ifdef __cplusplus
}
#endif

#endif /* T0_COMP_H */
