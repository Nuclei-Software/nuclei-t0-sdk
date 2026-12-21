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
 * @file     t0_iwdg.c
 * @brief    This file provides all the IWDG firmware functions
 */

#include "t0_iwdg.h"

/**
 * @brief  Enable write access to the IWDG prescaler and reload registers
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_write_enable(IWDG_TypeDef *iwdg)
{
    iwdg->KR = IWDG_WRITEACCESS_ENABLE;
}

/**
 * @brief  Disable write access to the IWDG prescaler and reload registers
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_write_disable(IWDG_TypeDef *iwdg)
{
    iwdg->KR = IWDG_WRITEACCESS_DISABLE;
}

/**
 * @brief  Start the free watchdog timer counter
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_enable(IWDG_TypeDef *iwdg)
{
    iwdg->KR = IWDG_KEY_ENABLE;
}

/**
 * @brief  Reload the counter of the IWDG
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_counter_reload(IWDG_TypeDef *iwdg)
{
    iwdg->KR = IWDG_KEY_RELOAD;
}

/**
 * @brief  Configure the counter reload value and the prescaler divider
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 * @param  reload_value reload value of the counter, range [0x00000000, 0xFFFFFFFF]
 * @param  prescaler_div prescaler divider: IWDG_PR_P_DIVIDER_4 ~ IWDG_PR_P_DIVIDER_512
 * @return ErrStatus ERROR or SUCCESS
 */
ErrStatus iwdg_config(IWDG_TypeDef *iwdg, uint32_t reload_value, uint8_t prescaler_div)
{
    /* Enable write access to IWDG_PR and IWDG_RLR */
    iwdg->KR = IWDG_WRITEACCESS_ENABLE;
    /* Configure the prescaler and the reload value */
    iwdg->PR = (uint32_t)prescaler_div;
    iwdg->RLR = IWDG_RLR_R(reload_value);
    /* Reload the counter */
    iwdg->KR = IWDG_KEY_RELOAD;

    return SUCCESS;
}
