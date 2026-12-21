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

/*!
 * @file     main.c
 * @brief    COMP hysteresis test demo
 *
 * Comparator 1 positive input from COMP1_INP1 (adc input 31 pad), negative input
 * 1/2 VREF, output routed to pad COMP_COMP_OUT_3, used with an external ramp
 * input to observe the hysteresis window.
 */

#include <stdio.h>
#include "nuclei_sdk_hal.h"

/**
 * @brief  Configure IOMUX pin function for the comparator output pad
 */
void iomux_config(void)
{
    iomux_ls_iof_oval_cfg(IOMUX_BASE, COMP_COMP_OUT_3_IOF_OVAL, COMP_COMP_OUT_3_PAD_SEL, COMP_COMP_OUT_3_HS_SEL, 0, 0);
}

/**
 * @brief  Run the COMP hysteresis test
 */
void main(void)
{
#ifdef MISC_HAS_COMP_HAS_CLK
    comp_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_COMP_RST
    comp_set_rst(DISABLE);
    comp_set_rst(ENABLE);
#endif
#if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    /* vref trim config */
    vref_set_rst(DISABLE);
    vref_set_rst(ENABLE);
    vref_clk_en(ENABLE);
    printf("Vref:TRIM %d \r\n", REG32(VREF_BASE + 4));

    REG32(VREF_BASE + 4) = (5 << 8);
    printf("Vref:TRIM %0#x \r\n", REG32(VREF_BASE + 4));

    iomux_config();

    /* unlock the config register */
    comp_unlock(COMP_CH1);

    /* pads output from comp1 */
    comp_set_output_route(0x0);

    /* INPSEL : COMP1_INP1, INMSEL : 1/2 VREF, no hysteresis */
    comp_config(COMP_CH1, COMP_INMSEL_1_2_VREF, COMP_HYST_NONE, COMP_POLARITY_NORMAL, COMP_ITEN_DISABLE);

    /* 0x0 : COMP1_INP1_OPAMP1_VINP0_ADC_INP<31>(iomux_85) */
    comp_set_input_select(COMP_CH1, 0x0);

    /* lock the config register */
    comp_lock(COMP_CH1);

    printf("config COMP1 done\r\n");

    while (1) {};
}
