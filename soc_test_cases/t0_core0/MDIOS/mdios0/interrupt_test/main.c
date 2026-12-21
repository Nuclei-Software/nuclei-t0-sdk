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
/**
 * @file main.c
 * @brief Run the MDIOS interrupt test: the write / read interrupts collect the
 *        registers accessed by the MDIO master and the result is compared.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define BIT_POSITION(num)                       \
({                                              \
    typeof(num) _num = (num);                   \
    typeof(num) _hbit_position = 0;             \
    while (_num != 1) {                         \
        _hbit_position++;                       \
        _num >>= 1;                             \
    }                                           \
    (_hbit_position);                           \
})

#define PORT_ADDRESS 0x11

#define TEST_REG_NUMS 10

uint32_t g_mdios_reg_addr[TEST_REG_NUMS] = {0, 3, 7, 9, 15, 20, 22, 25, 30, 31};
uint16_t g_mdios_write_data[TEST_REG_NUMS] = {0x1234, 0x2345, 0x3456, 0x4567, 0x5678,
                                              0x6789, 0x789a, 0x89ab, 0x9abc, 0xabcd};
uint16_t g_xec_gen2_read_data[TEST_REG_NUMS] = {0x00};

uint16_t g_xec_gen2_write_data[TEST_REG_NUMS] = {0x4321, 0x5432, 0x6543, 0x7654, 0x8765,
                                                 0x9876, 0xa987, 0xba98, 0xcba9, 0xdcba};
uint16_t g_mdios_read_data[TEST_REG_NUMS] = {0x00};

uint16_t *g_mdio_read_tmp = g_mdios_read_data;
uint16_t *g_xec_gen2_read_tmp = g_xec_gen2_read_data;

uint32_t g_mdios_reg_written = 0x00;
uint32_t g_mdios_reg_read = 0x00;

uint8_t g_mdios_write_done = 0;
uint8_t g_mdios_read_done = 0;

/**
 * @brief  Compare two 16-bit data buffers
 * @param  src source data pointer
 * @param  dst destination data pointer
 * @param  length number of 16-bit words to be compared
 * @return SUCCESS when all words are equal, ERROR otherwise
 */
static ErrStatus mdios_mem_compare(uint16_t *src, uint16_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }

    return SUCCESS;
}

/**
 * @brief  MDIOS0 interrupt handler
 *
 * Collects the register written by the MDIO master and clears the read / write
 * flags, then disables the interrupt once all registers have been transferred.
 */
void mdios_irq_handler(void)
{
    g_mdios_reg_written = mdios_get_written_reg_address(MDIOS0);
    g_mdios_reg_read = mdios_get_read_reg_address(MDIOS0);
    if (mdios_get_interrupt_enable(MDIOS0, MDIOS_CR_WRIE) && g_mdios_reg_written) {
        mdios_read_reg(MDIOS0, BIT_POSITION(g_mdios_reg_written), g_mdio_read_tmp++);
        mdios_clear_write_reg_address(MDIOS0, g_mdios_reg_written);
        g_mdios_write_done++;
        g_mdios_reg_written = 0x00;
        if (g_mdios_write_done == TEST_REG_NUMS) {
            mdios_interrupt_enable(MDIOS0, MDIOS_CR_WRIE, DISABLE);
        }
    }
    if (mdios_get_interrupt_enable(MDIOS0, MDIOS_CR_RDIE) && g_mdios_reg_read) {
        mdios_clear_read_reg_address(MDIOS0, g_mdios_reg_read);
        g_mdios_read_done++;
        g_mdios_reg_read = 0x00;
        if (g_mdios_read_done == TEST_REG_NUMS) {
            mdios_interrupt_enable(MDIOS0, MDIOS_CR_RDIE, DISABLE);
        }
    }
}

/**
 * @brief Run the MDIOS interrupt test.
 */
void main(void)
{
    mdios_init_t mdios_cfg = {0};

#ifdef MISC_HAS_MDIOS0_HAS_CLK
    mdios0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_MDIOS0_RST
    mdios0_set_rst(DISABLE);
    mdios0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_XEC_GEN20_HAS_CLK
    xec_gen20_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_XEC_GEN20_RST
    xec_gen20_set_rst(DISABLE);
    xec_gen20_set_rst(ENABLE);
#endif
#if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
#ifndef CFG_SIMULATION
#ifdef MISC_HAS_XEC_SYS_CLK_DIV
    xec_sys_clk_div(0);
#endif
#endif

    /* Global interrupt enable */
    __enable_irq();
    /* Register the MDIOS0 interrupt handler */
    ECLIC_Register_IRQ(MDIOS0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, mdios_irq_handler);

    mdios_interrupt_enable(MDIOS0, MDIOS_CR_WRIE, ENABLE);
    mdios_interrupt_enable(MDIOS0, MDIOS_CR_RDIE, ENABLE);

    board_mdios0_xec_init();

    /* Init the MDIOS */
    mdios_cfg.port_address = PORT_ADDRESS;
    mdios_cfg.preamble_check = MDIOS_CR_DPC_ENABLE;
    mdios_init(MDIOS0, mdios_cfg);

    XEC_HandleTypeDef xec_hdl;
    XEC_MdioPhyInitTypeDef xec_mdio_cfg;

    xec_hdl.reg = XEC_GEN20;
    /* Can't exceed 2.5M */
    xec_mdio_cfg.MdioClkSel = MAC_MDIO_CTRL_REG_1_MDIO_CLK_SEL_SYSCLK_DIV8;
    xec_mdio_cfg.MdioMode = MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22;

    /* PHY address, only 22 mode used */
    xec_mdio_cfg.PhyAddr = PORT_ADDRESS;
    xec_mdio_init(&xec_hdl, &xec_mdio_cfg);
    while (SET == xec_mdio_busy_status(&xec_hdl)) {
    }

    /* CLAUSE 22 MODE: write to the MDIO registers, then read them back to compare */
    for (int i = 0; i < TEST_REG_NUMS; i++) {
        mdios_write_reg(MDIOS0, g_mdios_reg_addr[i], g_mdios_write_data[i]);
    }

    for (int i = 0; i < TEST_REG_NUMS; i++) {
        g_xec_gen2_read_data[i] = xec_phy_read(&xec_hdl, g_mdios_reg_addr[i],
                                               MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22);
    }

    /* XEC_GEN2 writes to the MDIO registers */
    for (int i = 0; i < TEST_REG_NUMS; i++) {
        xec_phy_write(&xec_hdl, g_mdios_reg_addr[i], g_xec_gen2_write_data[i],
                      MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22);
    }

    while (g_mdios_write_done != TEST_REG_NUMS || g_mdios_read_done != TEST_REG_NUMS) {
    }

    if (SUCCESS != mdios_mem_compare(g_mdios_write_data, g_xec_gen2_read_data, TEST_REG_NUMS) ||
        SUCCESS != mdios_mem_compare(g_xec_gen2_write_data, g_mdios_read_data, TEST_REG_NUMS)) {
        simulation_fail();
    }

    simulation_pass();

    while (1) {
    }
}
