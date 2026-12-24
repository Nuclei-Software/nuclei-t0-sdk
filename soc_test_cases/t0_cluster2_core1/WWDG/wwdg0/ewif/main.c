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

#include <stdio.h>
#include "t0_sdk_hal.h"
#ifdef MISC_HAS_BROM_CPU_RST_N_O_RST
#define POR_FLAG                           ~(RESET_CTRL0_WWDG0_WDOGRES | RESET_CTRL_BROM_CPU_RST_N_O)
#else
#define POR_FLAG                           ~por_flag_i
#endif

uint8_t g_wwdg_state = 1;
void wwdg0_irq_handler(void)
{
    if (wwdg_flag_get(WWDG0)==SET) {
        wwdg_flag_clear(WWDG0);
        wwdg_counter_update(WWDG0,0x3fffff);
        g_wwdg_state = 0;
    }
}

/*!
    @brief      main function
    @param  none
    @param none
    @return     none
*/
int main(void)
{
    uint32_t por_flag_i = Get_status_wwdg0_WDOGRES();
    uint32_t id = __RV_CSR_READ(CSR_MHARTID);

    __enable_irq();
    /*register interrupt ACC_UDMA0 */
    ECLIC_Register_IRQ(WWDG0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    wwdg0_irq_handler);

    /* enable WDOGCLKEN */
    #ifdef MISC_HAS_WWDG0_HAS_CLK
    wwdg0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_WWDG0_RST
    wwdg0_set_rst(DISABLE);
    wwdg0_set_rst(ENABLE);
    #endif

    /*
     *  set WWDG clock = (CLK1/4096)/8 = 1648Hz (~606.8 us)
     *  set counter value to 127
     *  set window value to 80
     *  refresh window is: WWDG clock * (127-80)= 28.5ms < refresh window < WWDG clock * (127-63) =38.8ms.
     */
    wwdg_interrupt_enable(WWDG0);
    #ifdef CFG_SIMULATION
    wwdg_config(WWDG0,0x43, 80, WWDG_CFR_WDGTB_DIV_1);
    #else
    wwdg_config(WWDG0,0xfff, 80, WWDG_CFR_WDGTB_DIV_128);
    #endif

    while (1) {
        printf("cnt=%x\r\n",(0x3fffff&WWDG0->CR));
        if (g_wwdg_state == 0) {
        simulation_pass();
        while (1) {}
        }
    }

    
}
