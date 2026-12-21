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
/*!
 * @file     t0_comp.c
 * @brief    This file provides all the COMP firmware functions
 */

#include "t0.h"
#include "t0_comp.h"
#include "t0_conf.h"

/**
 * @brief  Get the config register offset of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @return register offset of CFG1 or CFG2
 */
static uint32_t comp_get_cfg_offset(uint8_t comp_id)
{
    return (comp_id == COMP_CH1) ? COMP_CFG1 : COMP_CFG2;
}

/**
 * @brief  Unlock the config register of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 */
void comp_unlock(uint8_t comp_id)
{
    assert_param(IS_COMP_CHANNEL(comp_id));

    COMP_REG(comp_get_cfg_offset(comp_id)) &= ~COMP_CFGR_LOCK;
}

/**
 * @brief  Lock the config register of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 *
 * No register is writable until the next reset.
 */
void comp_lock(uint8_t comp_id)
{
    assert_param(IS_COMP_CHANNEL(comp_id));

    COMP_REG(comp_get_cfg_offset(comp_id)) |= COMP_CFGR_LOCK;
}

/**
 * @brief  Configure the output routing register
 * @param  or_val value written to the OR register, OR[31:11] selects the output routing, AFOP[10:0] the af output pads
 */
void comp_set_output_route(uint32_t or_val)
{
    COMP_REG(COMP_OR) = or_val;
}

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
void comp_config(uint8_t comp_id, uint8_t inmsel, uint8_t hyst, uint8_t polarity, uint8_t iten)
{
    uint32_t reg = 0;

    assert_param(IS_COMP_CHANNEL(comp_id));
    assert_param(IS_COMP_INMSEL(inmsel));
    assert_param(IS_COMP_HYST(hyst));

    reg = COMP_REG(comp_get_cfg_offset(comp_id));
    reg &= ~(COMP_CFGR_INMSEL | COMP_CFGR_HYST | COMP_CFGR_POLARITY | COMP_CFGR_ITEN);
    reg |= COMP_CFGR_EN | COMP_CFGR_SCALEN | COMP_CFGR_BRGEN;
    reg |= ((uint32_t)inmsel << 16) | ((uint32_t)hyst << 8);
    if (polarity) {
        reg |= COMP_CFGR_POLARITY;
    }
    if (iten) {
        reg |= COMP_CFGR_ITEN;
    }
    COMP_REG(comp_get_cfg_offset(comp_id)) = reg;
}

/**
 * @brief  Configure the positive input mux select of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @param  sel INP1/INP2.SEL : positive input select
 */
void comp_set_input_select(uint8_t comp_id, uint8_t sel)
{
    uint32_t offset = (comp_id == COMP_CH1) ? COMP_INP1 : COMP_INP2;

    assert_param(IS_COMP_CHANNEL(comp_id));

    COMP_REG(offset) = sel & COMP_INP_SEL;
}

/**
 * @brief  Get the output level of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 * @return 1 when Vin+ > Vin- (polarity normal), otherwise 0
 */
uint32_t comp_get_output_level(uint8_t comp_id)
{
    uint32_t mask = (comp_id == COMP_CH1) ? COMP_SR_C1VAL : COMP_SR_C2VAL;

    assert_param(IS_COMP_CHANNEL(comp_id));

    return (COMP_REG(COMP_SR) & mask) ? 1 : 0;
}

/**
 * @brief  Clear the interrupt flag of a comparator channel
 * @param  comp_id comparator channel: COMP_CH1 or COMP_CH2
 */
void comp_clear_int_flag(uint8_t comp_id)
{
    assert_param(IS_COMP_CHANNEL(comp_id));

    if (comp_id == COMP_CH1) {
        COMP_REG(COMP_ICFR) = COMP_ICFR_CC1IF;
    } else {
        COMP_REG(COMP_ICFR) = COMP_ICFR_CC2IF;
    }
}
