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
 * @brief Run the IWDG feed test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

/**
 * @brief Run the IWDG feed test.
 */
void main(void)
{
    printf("\r\n start \r\n");
    uint32_t feed_count = 0;
#ifdef MISC_HAS_IWDG0_HAS_CLK
    iwdg0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_IWDG0_RST
    iwdg0_set_rst(DISABLE);
    iwdg0_set_rst(ENABLE);
#endif

#ifdef CFG_SIMULATION
    iwdg_config(IWDG0, 500, IWDG_PR_P_DIVIDER_4);
#else
    iwdg_config(IWDG0, 6000, IWDG_PR_P_DIVIDER_128);
#endif

    iwdg_enable(IWDG0);

    while (1) {
        delay_1ms(0.3);

        feed_count++;

        iwdg_counter_reload(IWDG0);

        if (feed_count == 5) {
            simulation_pass();
            while (1) {
                iwdg_counter_reload(IWDG0);
            }
        }
    }
}
