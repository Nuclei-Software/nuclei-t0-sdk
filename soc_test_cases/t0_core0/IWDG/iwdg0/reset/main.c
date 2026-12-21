/**
  * Copyright (c) 2021 Nuclei Limited. All rights reserved.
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
 * @brief Run the IWDG reset test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#ifdef MISC_HAS_BROM_CPU_RST_N_O_RST
#define IWDG_POR_FLAG ~(RESET_CTRL_IWDG0_WDOGRES | RESET_CTRL_BROM_CPU_RST_N_O)
#else
#define IWDG_POR_FLAG ~por_flag_i
#endif
/**
 * @brief Run the IWDG reset test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
#ifdef GET_STATUS_IWDG0_IWDG_RST_O
    uint32_t por_flag_i = Get_status_iwdg0_iwdg_rst_o();
#else
    uint32_t por_flag_i = Get_status_iwdg0_iwdg_rst_o();
#endif
    uint32_t id = __RV_CSR_READ(CSR_MHARTID);

#ifdef MISC_HAS_IWDG0_HAS_CLK
    iwdg0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_IWDG0_RST
    iwdg0_set_rst(DISABLE);
    iwdg0_set_rst(ENABLE);
#endif

#if defined RESET_CTRL0_BROM_CPU_RST_N_O || defined RESET_CTRL_BROM_CPU_RST_N_O

#if defined RESET_CTRL_OFS
    if (REG32(MISC_CTL_BASE + RESET_CTRL_OFS) != (Get_status_brom_cpu_rst_n_o() | por_flag_i)) {
        clear_reset_status();
        delay_1ms(1);
    }
#else
    if (REG32(MISC_CTL_BASE + RESET_CTRL0_OFS) != (Get_status_brom_cpu_rst_n_o() | por_flag_i)) {
        clear_reset_status();
        delay_1ms(1);
    }
#endif
#else
#if defined RESET_CTRL_OFS
    if ((REG32(MISC_CTL_BASE + RESET_CTRL_OFS) & IWDG_POR_FLAG) != 0) {
        clear_reset_status();
        delay_1ms(1);
    }
#else
    if ((REG32(MISC_CTL_BASE + RESET_CTRL0_OFS) & IWDG_POR_FLAG) != 0) {
        clear_reset_status();
        delay_1ms(1);
    }
#endif
#endif

    if (id == 0) {
        if (Get_status_iwdg0_iwdg_rst_o()) {
            clear_reset_status();
            delay_1ms(1);
            if ((Get_status_iwdg0_iwdg_rst_o() == 0)) {
                printf("this is IWDG0 reset,test pass\r\n");
                simulation_pass();
                while (1) {
                }
            } else {
                simulation_fail();
                while (1) {
                }
            }
        }
    } else {
        if ((Get_status_iwdg0_iwdg_rst_o() == 0)) {
            simulation_pass();
            while (1) {
            }
        } else {
            simulation_fail();
            while (1) {
            }
        }
    }

#ifdef CFG_SIMULATION
    iwdg_config(IWDG0, 125, IWDG_PR_P_DIVIDER_4);
#else
    iwdg_config(IWDG0, 0x600, IWDG_PR_P_DIVIDER_8);
#endif

    iwdg_enable(IWDG0);

    while (1) {
    }
}
