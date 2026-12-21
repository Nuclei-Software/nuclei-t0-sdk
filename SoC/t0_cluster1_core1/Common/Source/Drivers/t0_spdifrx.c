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
 * @file     t0_spdifrx.c
 * @brief    This file provides all the SPDIFRX firmware functions
 */

#include "t0.h"
#include "t0_spdifrx.h"
#include "t0_conf.h"

/**
 * @brief  Initialize the SPDIFRX block
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  init block configuration, see @ref spdifrx_init_t
 */
void spdifrx_init(SPDIFRX_TypeDef *spdifrx, spdifrx_init_t *init)
{
    uint32_t reg = 0;

    /* Configure the CR register */
    reg = spdifrx->CR;
    reg &= ~(SPDIFRX_CR_RXDMAEN | SPDIFRX_CR_RXSTEO | SPDIFRX_CR_DRFMT_MASK | SPDIFRX_CR_PMSK |
             SPDIFRX_CR_VMSK | SPDIFRX_CR_CUMSK | SPDIFRX_CR_PTMSK | SPDIFRX_CR_CBDMAEN |
             SPDIFRX_CR_CHSEL | SPDIFRX_CR_NBTR_MASK | SPDIFRX_CR_WFA | SPDIFRX_CR_INSEL_MASK |
             SPDIFRX_CR_CKSEN | SPDIFRX_CR_CKSBKPEN);
    reg |= (uint32_t)(init->rx_dma | init->audio_mode | init->rx_data_format | init->parity |
                      init->v_msk | init->cu_msk | init->pt_msk | init->cb_dma_en | init->ch_sel |
                      init->nbtr | init->wfa | init->in_sel | init->ck_sen | init->ck_bkpen);
    spdifrx->CR = reg;
}

/**
 * @brief  Enable or disable the SPDIFRX block
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  init configuration that holds SPDIFRX rx_en
 */
void spdifrx_enable(SPDIFRX_TypeDef *spdifrx, spdifrx_init_t *init)
{
    uint32_t reg = 0;

    reg = spdifrx->CR;
    reg &= ~(SPDIFRX_CR_SPDIFRXEN_MASK);
    reg |= (uint32_t)(init->rx_en);
    spdifrx->CR = reg;
}

/**
 * @brief  Enable or disable the specified SPDIFRX interrupts
 * @param  spdifrx pointer to the SPDIFRX peripheral, e.g. SPDIFRX0
 * @param  interrupt interrupt mask, e.g. SPDIFRX_IMR_RXNEIE
 * @param  status ENABLE or DISABLE
 */
void spdifrx_it_config(SPDIFRX_TypeDef *spdifrx, uint32_t interrupt, ControlStatus status)
{
    if (status) {
        spdifrx->IMR |= interrupt;
    } else {
        spdifrx->IMR &= ~interrupt;
    }
}
