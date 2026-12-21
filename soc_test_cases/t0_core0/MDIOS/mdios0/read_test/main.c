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
 * @brief Run the MDIOS read test: the MDIOS writes the MDIO registers, then the
 *        XEC_GEN2 reads them back and compares.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define PORT_ADDRESS 0x11

#define TEST_REG_NUMS 32

uint32_t g_mdios_reg_addr[TEST_REG_NUMS] = {0x00};
uint16_t g_mdios_write_data[TEST_REG_NUMS] = {0x0000};
uint16_t g_mdios_read_data[TEST_REG_NUMS] = {0x0000};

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
 * @brief Run the MDIOS read test.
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

    /* Fill the data buffer */
    for (int i = 0; i < TEST_REG_NUMS; i++) {
        g_mdios_reg_addr[i] = i;
        int tmp = i % 3;
        switch (tmp) {
            case 0:
                g_mdios_write_data[i] = 0x5577 - i;
                break;
            case 1:
                g_mdios_write_data[i] = 0xcc33 + i;
                break;
            case 2:
                g_mdios_write_data[i] = 0xaa99 - i;
                break;
            default:
                g_mdios_write_data[i] = 0x1111;
                break;
        }
    }

    /* CLAUSE 22 MODE: write to the MDIO registers, then read them back to compare */
    for (int i = 0; i < TEST_REG_NUMS; i++) {
        mdios_write_reg(MDIOS0, g_mdios_reg_addr[i], g_mdios_write_data[i]);
    }

    for (int i = 0; i < TEST_REG_NUMS; i++) {
        g_mdios_read_data[i] = xec_phy_read(&xec_hdl, g_mdios_reg_addr[i],
                                            MAC_MDIO_CTRL_REG_1_MDIO_MODE_CLAUSE22);
    }

    if (SUCCESS != mdios_mem_compare(g_mdios_write_data, g_mdios_read_data, TEST_REG_NUMS)) {
        simulation_fail();
    }

    simulation_pass();

    while (1) {
    }
}
