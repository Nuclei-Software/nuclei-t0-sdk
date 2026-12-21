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
 * @file     t0_opamp.c
 * @brief    This file provides all the OPAMP firmware functions
 */

/* Includes ------------------------------------------------------------------*/
#include "t0.h"
#include "t0_opamp.h"
#include "t0_conf.h"

/* dichotomy trim delay between two steps, minimum 1ms for 1 mV accuracy */
#define OPAMP_CAL_STEP_DELAY_MS         1

/* medium trimming value and initial dichotomy range */
#define OPAMP_TRIM_MID_VALUE            16
#define OPAMP_TRIM_DELTA_INIT           8

/**
 * @brief  Get the control/status register offset of one opamp channel
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @return register offset of CSR
 */
static uint32_t opamp_get_csr_offset(uint8_t opamp_id)
{
    return (opamp_id == OPAMP_CH1) ? OPAMP1_CSR : OPAMP2_CSR;
}

/**
 * @brief  Get the offset trimming register offset of one opamp channel
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @return register offset of OTR
 */
static uint32_t opamp_get_otr_offset(uint8_t opamp_id)
{
    return (opamp_id == OPAMP_CH1) ? OPAMP1_OTR : OPAMP2_OTR;
}

/**
 * @brief  Config the opamp mode, inputs and programmable gain
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @param  vm_sel CSR.VM_SEL inverting input source select:
 *         OPAMP_VMSEL_STANDALONE, OPAMP_VMSEL_PGA or OPAMP_VMSEL_FOLLOWER
 * @param  vp_sel CSR.VP_SEL non-inverting input source select, range [0, 3]
 * @param  gain CSR.PGA_GAIN programmable gain setting, range [0, 15]
 */
void opamp_config(uint8_t opamp_id, uint8_t vm_sel, uint8_t vp_sel, uint8_t gain)
{
    uint32_t reg = 0;

    assert_param(IS_OPAMP_CHANNEL(opamp_id));
    assert_param(IS_OPAMP_VMSEL(vm_sel));
    assert_param(IS_OPAMP_VPSEL(vp_sel));
    assert_param(IS_OPAMP_GAIN(gain));

    reg = OPAMP_REG(opamp_get_csr_offset(opamp_id));
    reg &= ~(OPAMP_CSR_VM_SEL | OPAMP_CSR_VP_SEL | OPAMP_CSR_PGA_GAIN);
    reg |= ((uint32_t)vm_sel << 5) | ((uint32_t)vp_sel << 2) | ((uint32_t)gain << 14);
    OPAMP_REG(opamp_get_csr_offset(opamp_id)) = reg;
}

/**
 * @brief  Config the positive input mux of opamp 1
 * @param  sel OPAMP1_VP.SEL positive input select
 */
void opamp_set_vp_select(uint8_t sel)
{
    OPAMP_REG(OPAMP1_VP) = sel & OPAMP_VP_SEL;
}

/**
 * @brief  Enable the opamp, set CSR.OPAEN
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 */
void opamp_enable(uint8_t opamp_id)
{
    assert_param(IS_OPAMP_CHANNEL(opamp_id));

    OPAMP_REG(opamp_get_csr_offset(opamp_id)) |= OPAMP_CSR_OPAEN;
}

/**
 * @brief  Disable the opamp, clear CSR.OPAEN
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 */
void opamp_disable(uint8_t opamp_id)
{
    assert_param(IS_OPAMP_CHANNEL(opamp_id));

    OPAMP_REG(opamp_get_csr_offset(opamp_id)) &= ~OPAMP_CSR_OPAEN;
}

/**
 * @brief  Self calibration of the opamp: dichotomy sweep on the n and p mosfet offset
 *         trim fields, the trim result is stored in the OTR register with user trim
 *         mode enabled
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @return the final OTR register value, TRIMOFFSETP[13:8] and TRIMOFFSETN[5:0]
 */
uint32_t opamp_calibration_config(uint8_t opamp_id)
{
    uint32_t reg = 0;
    uint32_t trimming_value_n = OPAMP_TRIM_MID_VALUE;
    uint32_t trimming_value_p = OPAMP_TRIM_MID_VALUE;
    uint32_t delta = OPAMP_TRIM_DELTA_INIT;

    assert_param(IS_OPAMP_CHANNEL(opamp_id));

    /* user trim mode, calibration on, force internal reference on vp,
       calibration input 3, enable the opamp */
    reg = OPAMP_REG(opamp_get_csr_offset(opamp_id));
    reg |= OPAMP_CSR_USERTRIM | OPAMP_CSR_CALON | OPAMP_CSR_FORCE_VP |
           (0x3 << 12) | OPAMP_CSR_OPAEN;
    OPAMP_REG(opamp_get_csr_offset(opamp_id)) = reg;

    /* 1st calibration - N : dichotomy sweep on trimoffsetn */
    while (delta != 0) {
        /* set candidate trimming */
        OPAMP_REG(opamp_get_otr_offset(opamp_id)) = trimming_value_n;

        /* offset trim time, minimum time between two steps for 1 mV accuracy */
        delay_1ms(OPAMP_CAL_STEP_DELAY_MS);

        if (OPAMP_REG(opamp_get_csr_offset(opamp_id)) & OPAMP_CSR_CALOUT) {
            /* calout is high, try higher trimming */
            trimming_value_n += delta;
        } else {
            /* calout is low, try lower trimming */
            trimming_value_n -= delta;
        }
        /* divide range by 2 to continue dichotomy sweep */
        delta >>= 1;
    }

    /* check if the right calibration is the current value or one step below */
    OPAMP_REG(opamp_get_otr_offset(opamp_id)) = trimming_value_n;
    delay_1ms(OPAMP_CAL_STEP_DELAY_MS);

    if (OPAMP_REG(opamp_get_csr_offset(opamp_id)) & OPAMP_CSR_CALOUT) {
        /* trimming value is actually one value more */
        trimming_value_n++;
        OPAMP_REG(opamp_get_otr_offset(opamp_id)) = trimming_value_n;
    }

    /* 2nd calibration - P : calibration input 1, dichotomy sweep on trimoffsetp */
    OPAMP_REG(opamp_get_csr_offset(opamp_id)) |= (0x1 << 12);
    delta = OPAMP_TRIM_DELTA_INIT;

    while (delta != 0) {
        /* set candidate trimming, keep the trimmed trimoffsetn */
        reg = OPAMP_REG(opamp_get_otr_offset(opamp_id));
        reg = (reg & ~OPAMP_OTR_TRIMOFFSETP) | (trimming_value_p << 8);
        OPAMP_REG(opamp_get_otr_offset(opamp_id)) = reg;

        delay_1ms(OPAMP_CAL_STEP_DELAY_MS);

        if (OPAMP_REG(opamp_get_csr_offset(opamp_id)) & OPAMP_CSR_CALOUT) {
            /* calout is high, try higher trimming */
            trimming_value_p += delta;
        } else {
            /* calout is low, try lower trimming */
            trimming_value_p -= delta;
        }
        delta >>= 1;
    }

    /* check if the right calibration is the current value or one step below */
    reg = OPAMP_REG(opamp_get_otr_offset(opamp_id));
    reg = (reg & ~OPAMP_OTR_TRIMOFFSETP) | (trimming_value_p << 8);
    OPAMP_REG(opamp_get_otr_offset(opamp_id)) = reg;
    delay_1ms(OPAMP_CAL_STEP_DELAY_MS);

    if (OPAMP_REG(opamp_get_csr_offset(opamp_id)) & OPAMP_CSR_CALOUT) {
        /* trimming value is actually one value more */
        trimming_value_p++;
        reg = OPAMP_REG(opamp_get_otr_offset(opamp_id));
        reg = (reg & ~OPAMP_OTR_TRIMOFFSETP) | (trimming_value_p << 8);
        OPAMP_REG(opamp_get_otr_offset(opamp_id)) = reg;
    }

    /* disable calibration, force vp and the opamp, back to normal mode */
    OPAMP_REG(opamp_get_csr_offset(opamp_id)) &= ~(OPAMP_CSR_CALON | OPAMP_CSR_OPAEN | OPAMP_CSR_FORCE_VP);

    return OPAMP_REG(opamp_get_otr_offset(opamp_id));
}
