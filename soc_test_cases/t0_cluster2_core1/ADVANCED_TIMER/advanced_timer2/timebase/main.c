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
 * @brief ADVANCED_TIMER2 timebase test case
 */

#include <stdio.h>
#include "t0_sdk_hal.h"
__IO uint8_t g_timer_status = 0;
/**
  * @brief This function handles ADVANCED_TIMER2 interrupt request.
  */
void ADVANCED_TIMER2_IRQHandler(void)
{
    if ( SET == atimer_interrupt_flag_get(ADVANCED_TIMER2, ADV_TIMER_TIM_DIER_CC1IE)) {
        /* clear channel 1 compare interrupt flag */
        atimer_interrupt_flag_clear(ADVANCED_TIMER2, ADV_TIMER_TIM_DIER_CC1IE);
        g_timer_status = 1;
    }
}

/**
  * @brief configure the TIMER peripheral
  */
void timer_config(void)
{
    /* ----------------------------------------------------------------------------
    ADVANCED_TIMER2 configuration:
    ADVANCED_TIMER2CLK = SystemCoreClock / 400 = 20KHz.
    Channel 1 uses frozen output-compare mode with a compare value of 4000.
    The first compare interrupt occurs after approximately 0.2s. Subsequent
    compare events occur after the counter wraps through the 65535 period.
    ---------------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara={0};
    TIMER_Init_TypeDef timer_initpara={0};

    /* initialize TIMER init parameter struct */
    atimer_struct_para_init(&timer_initpara);
    /* ADVANCED_TIMER2 configuration */
    #ifdef CFG_SIMULATION
    timer_initpara.prescaler = 0;
    #else
    timer_initpara.prescaler = 400 - 1;
    #endif
    timer_initpara.alignedmode = ADV_TIMER_TIM_CR1_CMS_EDGE_ALIGNED;
    timer_initpara.counterdirection = ADV_TIMER_TIM_CR1_DIR_DISABLE;
    timer_initpara.period = 65535;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    atimer_init(ADVANCED_TIMER2, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* Channel 1 output configuration */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_1, &timer_ocinitpara);

    /* Channel 1 configuration in frozen output-compare mode */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_1, 4000);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1M_FROZEN);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    atimer_interrupt_enable(ADVANCED_TIMER2, ADV_TIMER_TIM_DIER_CC1IE);
    atimer_enable(ADVANCED_TIMER2);
}

/**
  * @brief Run the ADVANCED_TIMER2 timebase test case
  */
void main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    #ifdef MISC_HAS_ADVANCED_TIMER2_HAS_CLK
    advanced_timer2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ADVANCED_TIMER2_RST
    advanced_timer2_set_rst(DISABLE);
    advanced_timer2_set_rst(ENABLE);
    #endif

    board_advanced2_init_v5();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt CAN0_RX0_IRQn */
    ECLIC_Register_IRQ(ADVANCED_TIMER2_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    ADVANCED_TIMER2_IRQHandler);
    timer_config();

    while (1) {
        if (g_timer_status) {
            simulation_pass();
        }
    }
}
