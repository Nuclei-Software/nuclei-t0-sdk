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
 * @brief    OPAMP PGA bias mode demo
 *
 * Opamp 1 works in PGA mode with the internal bias network, positive input
 * from the external vp pad.
 */

#include <stdio.h>
#include "nuclei_sdk_hal.h"

/**
 * @brief  Run the OPAMP PGA bias mode demo
 */
void main(void)
{
#ifdef MISC_HAS_OPAMP_HAS_CLK
    opamp_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_OPAMP_RST
    opamp_set_rst(DISABLE);
    opamp_set_rst(ENABLE);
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

    /* PGA mode, no gain, internal bias network */
    opamp_config(OPAMP_CH1, OPAMP_VMSEL_PGA, 0, 0);

    opamp_set_vp_select(0);

    opamp_enable(OPAMP_CH1);

    printf("CSR:%0#x\r\n", OPAMP_REG(OPAMP1_CSR));
    printf("config opamp1 done\r\n");

    while (1) {};
}
