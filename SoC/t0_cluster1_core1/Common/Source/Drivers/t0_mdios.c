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
 * @file     t0_mdios.c
 * @brief    This file provides all the MDIOS firmware functions
 */

#include <string.h>
#include "t0.h"
#include "t0_mdios.h"
#include "t0_conf.h"

/**
 * @brief  Initialize the MDIOS and enable the peripheral
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  init initialization parameters, see @ref mdios_init_t
 */
void mdios_init(MDIOS_TypeDef *mdios, mdios_init_t init)
{
    uint32_t tmpcr;

    /* Check the parameters */
    assert_param(IS_MDIOS_PORTADDRESS(init.port_address));
    assert_param(IS_MDIOS_CR_DPC(init.preamble_check));

    /* Get the MDIOS CR value */
    tmpcr = mdios->CR;

    /* Clear the PORT_ADDRESS, DPC and EN bits */
    tmpcr &= (~(MDIOS_CR_EN | MDIOS_CR_DPC | MDIOS_CR_PORT_ADDRESS_MASK));

    /* Set the control parameters and enable the peripheral */
    tmpcr |= ((init.port_address) << MDIOS_CR_PORT_ADDRESS_OFS) | (init.preamble_check) | (MDIOS_CR_EN);

    /* Write the MDIOS CR */
    mdios->CR = tmpcr;
}

/**
 * @brief  Write one output register of the MDIOS
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num output register index, range [0, 31]
 * @param  data 16-bit value written to DOUTR[reg_num]
 */
void mdios_write_reg(MDIOS_TypeDef *mdios, uint32_t reg_num, uint16_t data)
{
    /* Check the parameters */
    assert_param(IS_MDIOS_REGISTER(reg_num));

    /* Write to DOUTR[reg_num] */
    mdios->DOUTR[reg_num] = data;
}

/**
 * @brief  Read one input register of the MDIOS
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num input register index, range [0, 31]
 * @param  data pointer that receives DINR[reg_num]
 */
void mdios_read_reg(MDIOS_TypeDef *mdios, uint32_t reg_num, uint16_t *data)
{
    /* Check the parameters */
    assert_param(IS_MDIOS_REGISTER(reg_num));

    /* Read DINR[reg_num] */
    *data = mdios->DINR[reg_num];
}

/**
 * @brief  Get the registers written by the MDIO master
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @return Bit map of the written register indexes
 */
uint32_t mdios_get_written_reg_address(MDIOS_TypeDef *mdios)
{
    return mdios->WRFR;
}

/**
 * @brief  Get the registers read by the MDIO master
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @return Bit map of the read register indexes
 */
uint32_t mdios_get_read_reg_address(MDIOS_TypeDef *mdios)
{
    return mdios->RDFR;
}

/**
 * @brief  Clear the written register flags
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num bit map of the register indexes to be cleared, range [0, 31]
 */
void mdios_clear_write_reg_address(MDIOS_TypeDef *mdios, uint32_t reg_num)
{
    /* Check the parameters */
    assert_param(IS_MDIOS_REGISTER(reg_num));

    /* Clear the written register flags */
    mdios->CWRFR |= reg_num;
}

/**
 * @brief  Clear the read register flags
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  reg_num bit map of the register indexes to be cleared, range [0, 31]
 */
void mdios_clear_read_reg_address(MDIOS_TypeDef *mdios, uint32_t reg_num)
{
    /* Check the parameters */
    assert_param(IS_MDIOS_REGISTER(reg_num));

    /* Clear the read register flags */
    mdios->CRDFR |= reg_num;
}

/**
 * @brief  Enable or disable the MDIOS interrupts
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  interrupt interrupt mask, any combination of MDIOS_CR_WRIE, MDIOS_CR_RDIE and MDIOS_CR_EIE
 * @param  status ENABLE or DISABLE
 */
void mdios_interrupt_enable(MDIOS_TypeDef *mdios, uint32_t interrupt, ControlStatus status)
{
    if (ENABLE == status) {
        mdios->CR |= interrupt;
    } else {
        mdios->CR &= ~(interrupt);
    }
}

/**
 * @brief  Check whether the given MDIOS interrupt is enabled
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  interrupt interrupt mask to be tested, e.g. MDIOS_CR_WRIE
 * @return SET when the interrupt is enabled, RESET otherwise
 */
FlagStatus mdios_get_interrupt_enable(MDIOS_TypeDef *mdios, uint32_t interrupt)
{
    if (interrupt == ((mdios->CR) & interrupt)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Check whether the given MDIOS status flag is set
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  status status flag to be tested, e.g. MDIOS_SR_PERF
 * @return SET when the flag is set, RESET otherwise
 */
FlagStatus mdios_get_interrupt_status(MDIOS_TypeDef *mdios, uint32_t status)
{
    if (status == ((mdios->SR) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Clear the given MDIOS status flag
 * @param  mdios pointer to the MDIOS peripheral, e.g. MDIOS0
 * @param  status clear mask, e.g. MDIOS_CLRFR_CPERF
 */
void mdios_clear_interrupt_status(MDIOS_TypeDef *mdios, uint32_t status)
{
    mdios->CLRFR |= status;
}
