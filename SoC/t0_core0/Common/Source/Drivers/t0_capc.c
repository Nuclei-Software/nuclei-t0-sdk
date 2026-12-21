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
 * @file     t0_capc.c
 * @brief    This file provides all the CAPC firmware functions
 */

#include "t0.h"
#include "t0_capc.h"
#include "t0_conf.h"

/**
 * @brief  Initialize the absolute and relative counter thresholds of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  init_cfg pointer to a capc_init_t structure that contains the threshold values
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_init(CAPC_TypeDef *capc, capc_init_t *init_cfg, uint32_t channel)
{
    switch (channel) {
        case CAPC_CH0:
            capc->CH0_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH0_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH0_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH0_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH0_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH0_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH0_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH0_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH0_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH0_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH0_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH0_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH1:
            capc->CH1_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH1_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH1_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH1_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH1_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH1_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH1_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH1_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH1_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH1_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH1_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH1_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH2:
            capc->CH2_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH2_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH2_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH2_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH2_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH2_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH2_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH2_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH2_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH2_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH2_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH2_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH3:
            capc->CH3_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH3_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH3_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH3_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH3_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH3_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH3_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH3_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH3_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH3_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH3_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH3_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH4:
            capc->CH4_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH4_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH4_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH4_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH4_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH4_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH4_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH4_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH4_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH4_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH4_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH4_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH5:
            capc->CH5_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH5_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH5_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH5_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH5_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH5_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH5_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH5_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH5_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH5_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH5_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH5_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH6:
            capc->CH6_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH6_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH6_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH6_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH6_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH6_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH6_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH6_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH6_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH6_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH6_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH6_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        case CAPC_CH7:
            capc->CH7_ABS_CNT0 = init_cfg->ABS_CNT0;
            capc->CH7_ABS_CNT1 = init_cfg->ABS_CNT1;
            capc->CH7_ABS_CNT2 = init_cfg->ABS_CNT2;
            capc->CH7_ABS_CNT3 = init_cfg->ABS_CNT3;
            capc->CH7_REL_CNT0 = init_cfg->REL_CNT0;
            capc->CH7_REL_CNT1 = init_cfg->REL_CNT1;
            capc->CH7_REL_CNT2 = init_cfg->REL_CNT2;
            capc->CH7_REL_CNT3 = init_cfg->REL_CNT3;
            capc->CH7_ABS_DCNT0 = init_cfg->ABS_DCNT0;
            capc->CH7_ABS_DCNT1 = init_cfg->ABS_DCNT1;
            capc->CH7_ABS_DCNT2 = init_cfg->ABS_DCNT2;
            capc->CH7_ABS_DCNT3 = init_cfg->ABS_DCNT3;
            break;
        default:
            break;
    }
}

/**
 * @brief  Configure the sampling and filter settings of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  cfg pointer to a capc_cfg_t structure that contains the sampling and filter settings
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_config(CAPC_TypeDef *capc, capc_cfg_t *cfg, uint32_t channel)
{
    uint32_t reg = 0;
    switch (channel) {
        case CAPC_CH0:
            reg = capc->CH0_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH0_SMP_CFG_SW_MASK | CAPC_CH0_SMP_CFG_MWN_MASK | CAPC_CH0_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH0_SMP_CFG = reg;

            reg = capc->CH0_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH0_FLT_CFG_GAIN_MASK | CAPC_CH0_FLT_CFG_SHIFT_MASK | CAPC_CH0_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH0_FLT_CFG = reg;
            break;
        case CAPC_CH1:
            reg = capc->CH1_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH1_SMP_CFG_SW_MASK | CAPC_CH1_SMP_CFG_MWN_MASK | CAPC_CH1_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH1_SMP_CFG = reg;

            reg = capc->CH1_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH1_FLT_CFG_GAIN_MASK | CAPC_CH1_FLT_CFG_SHIFT_MASK | CAPC_CH1_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH1_FLT_CFG = reg;
            break;
        case CAPC_CH2:
            reg = capc->CH2_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH2_SMP_CFG_SW_MASK | CAPC_CH2_SMP_CFG_MWN_MASK | CAPC_CH2_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH2_SMP_CFG = reg;

            reg = capc->CH2_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH2_FLT_CFG_GAIN_MASK | CAPC_CH2_FLT_CFG_SHIFT_MASK | CAPC_CH2_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH2_FLT_CFG = reg;
            break;
        case CAPC_CH3:
            reg = capc->CH3_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH3_SMP_CFG_SW_MASK | CAPC_CH3_SMP_CFG_MWN_MASK | CAPC_CH3_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH3_SMP_CFG = reg;

            reg = capc->CH3_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH3_FLT_CFG_GAIN_MASK | CAPC_CH3_FLT_CFG_SHIFT_MASK | CAPC_CH3_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH3_FLT_CFG = reg;
            break;
        case CAPC_CH4:
            reg = capc->CH4_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH4_SMP_CFG_SW_MASK | CAPC_CH4_SMP_CFG_MWN_MASK | CAPC_CH4_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH4_SMP_CFG = reg;

            reg = capc->CH4_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH4_FLT_CFG_GAIN_MASK | CAPC_CH4_FLT_CFG_SHIFT_MASK | CAPC_CH4_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH4_FLT_CFG = reg;
            break;
        case CAPC_CH5:
            reg = capc->CH5_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH5_SMP_CFG_SW_MASK | CAPC_CH5_SMP_CFG_MWN_MASK | CAPC_CH5_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH5_SMP_CFG = reg;

            reg = capc->CH5_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH5_FLT_CFG_GAIN_MASK | CAPC_CH5_FLT_CFG_SHIFT_MASK | CAPC_CH5_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH5_FLT_CFG = reg;
            break;
        case CAPC_CH6:
            reg = capc->CH6_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH6_SMP_CFG_SW_MASK | CAPC_CH6_SMP_CFG_MWN_MASK | CAPC_CH6_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH6_SMP_CFG = reg;

            reg = capc->CH6_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH6_FLT_CFG_GAIN_MASK | CAPC_CH6_FLT_CFG_SHIFT_MASK | CAPC_CH6_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH6_FLT_CFG = reg;
            break;
        case CAPC_CH7:
            reg = capc->CH7_SMP_CFG;
            reg &= (~(uint32_t)(CAPC_CH7_SMP_CFG_SW_MASK | CAPC_CH7_SMP_CFG_MWN_MASK | CAPC_CH7_SMP_CFG_REFSEL));
            reg |= (uint32_t)(cfg->SW | cfg->MWN | cfg->REFSEL);
            capc->CH7_SMP_CFG = reg;

            reg = capc->CH7_FLT_CFG;
            reg &= (~(uint32_t)(CAPC_CH7_FLT_CFG_GAIN_MASK | CAPC_CH7_FLT_CFG_SHIFT_MASK | CAPC_CH7_FLT_CFG_BYP));
            reg |= (uint32_t)(cfg->GAIN | cfg->SHIFT | cfg->BYP);
            capc->CH7_FLT_CFG = reg;
            break;
        default:
            break;
    }
}

/**
 * @brief  Enable or disable the CAPC module
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  enable ENABLE to enable the CAPC module, DISABLE to disable it
 */
void capc_enable(CAPC_TypeDef *capc, ControlStatus enable)
{
    if (enable) {
        capc->CFG |= CAPC_CFG_EN;
    } else {
        capc->CFG &= ~CAPC_CFG_EN;
    }
}

/**
 * @brief  Enable or disable the interrupt sources of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  int_mask interrupt enable bits, e.g. CAPC_CH4_IE_ABSTIE0 | CAPC_CH4_IE_ABSTIE1
 * @param  enable ENABLE to enable the interrupts, DISABLE to disable them
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_int_config(CAPC_TypeDef *capc, uint32_t int_mask, ControlStatus enable, uint32_t channel)
{
    switch (channel) {
        case CAPC_CH0:
            if (enable) {
                capc->CH0_IE |= (int_mask);
            } else {
                capc->CH0_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH1:
            if (enable) {
                capc->CH1_IE |= (int_mask);
            } else {
                capc->CH1_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH2:
            if (enable) {
                capc->CH2_IE |= (int_mask);
            } else {
                capc->CH2_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH3:
            if (enable) {
                capc->CH3_IE |= (int_mask);
            } else {
                capc->CH3_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH4:
            if (enable) {
                capc->CH4_IE |= (int_mask);
            } else {
                capc->CH4_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH5:
            if (enable) {
                capc->CH5_IE |= (int_mask);
            } else {
                capc->CH5_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH6:
            if (enable) {
                capc->CH6_IE |= (int_mask);
            } else {
                capc->CH6_IE &= ~(int_mask);
            }
            break;
        case CAPC_CH7:
            if (enable) {
                capc->CH7_IE |= (int_mask);
            } else {
                capc->CH7_IE &= ~(int_mask);
            }
            break;
        default:
            break;
    }
}

/**
 * @brief  Get the interrupt enable status of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  int_mask interrupt enable bits to check, e.g. CAPC_CH4_IE_ABSTIE0
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 * @return SET when any of the specified interrupts is enabled, otherwise RESET
 */
FlagStatus capc_get_int_status(CAPC_TypeDef *capc, uint32_t int_mask, uint32_t channel)
{
    switch (channel) {
        case CAPC_CH0:
            if (capc->CH0_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH1:
            if (capc->CH1_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH2:
            if (capc->CH2_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH3:
            if (capc->CH3_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH4:
            if (capc->CH4_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH5:
            if (capc->CH5_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH6:
            if (capc->CH6_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH7:
            if (capc->CH7_IE & int_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;

        default:
            break;
    }
}

/**
 * @brief  Get the status flags of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  flag_mask status flags to check, e.g. CAPC_CH4_ISR_ABSTF0 | CAPC_CH4_ISR_ABSTF1
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 * @return SET when any of the specified flags is set, otherwise RESET
 */
FlagStatus capc_get_flag(CAPC_TypeDef *capc, uint32_t flag_mask, uint32_t channel)
{
    switch (channel) {
        case CAPC_CH0:
            if (capc->CH0_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH1:
            if (capc->CH1_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH2:
            if (capc->CH2_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH3:
            if (capc->CH3_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH4:
            if (capc->CH4_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH5:
            if (capc->CH5_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH6:
            if (capc->CH6_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;
        case CAPC_CH7:
            if (capc->CH7_ISR & flag_mask) {
                return SET;
            } else {
                return RESET;
            }
            break;

        default:
            break;
    }
}

/**
 * @brief  Clear the status flags of a capture channel
 * @param  capc pointer to the CAPC peripheral, e.g. CAPC0
 * @param  clear_mask status flags to clear, e.g. CAPC_CH4_ICR_ABSTFCR0
 * @param  channel capture channel: CAPC_CH0 ~ CAPC_CH7
 */
void capc_clear_int_status(CAPC_TypeDef *capc, uint32_t clear_mask, uint32_t channel)
{
    switch (channel) {
        case CAPC_CH0:
            capc->CH0_ICR = clear_mask;
            break;
        case CAPC_CH1:
            capc->CH1_ICR = clear_mask;
            break;
        case CAPC_CH2:
            capc->CH2_ICR = clear_mask;
            break;
        case CAPC_CH3:
            capc->CH3_ICR = clear_mask;
            break;
        case CAPC_CH4:
            capc->CH4_ICR = clear_mask;
            break;
        case CAPC_CH5:
            capc->CH5_ICR = clear_mask;
            break;
        case CAPC_CH6:
            capc->CH6_ICR = clear_mask;
            break;
        case CAPC_CH7:
            capc->CH7_ICR = clear_mask;
            break;

        default:
            break;
    }

}
