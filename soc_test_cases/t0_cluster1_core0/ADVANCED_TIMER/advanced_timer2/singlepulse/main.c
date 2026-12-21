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
 * @brief ADVANCED_TIMER2 singlepulse test case
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

/**
  * @brief configure the TIMER peripheral
  */
void timer_config(void)
{
    /* -----------------------------------------------------------------------
    ADVANCED_TIMER2 configuration: single-pulse mode.
    The external signal is connected to channel 1 and the falling edge is used
    as the active edge through TI1FP1.
    The single-pulse signal is output on channel 2.

    the ADVANCED_TIMER2CLK frequency is set to systemcoreclock,the prescaler is8,
    so the ADVANCED_TIMER2 counter clock is 1MHz.

    single pulse value = (ADVANCED_TIMER2_Period - ADVANCED_TIMER2_Pulse) / ADVANCED_TIMER2 counter clock
                        = (1500 - 500) / 1MHz = 1 ms.
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara={0};
    TIMER_Init_TypeDef timer_initpara={0};
    TIMER_Input_TypeDef timer_icinitpara={0};

    /* initialize TIMER init parameter struct */
    atimer_struct_para_init(&timer_initpara);
    /* ADVANCED_TIMER2 configuration */
    #ifdef CFG_SIMULATION
    timer_initpara.prescaler = 0;
    #else
    timer_initpara.prescaler = 8 - 1;
    #endif
    timer_initpara.alignedmode = ADV_TIMER_TIM_CR1_CMS_EDGE_ALIGNED;
    timer_initpara.counterdirection = ADV_TIMER_TIM_CR1_DIR_DISABLE;
    timer_initpara.period = 1500;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 0;
    atimer_init(ADVANCED_TIMER2, &timer_initpara);

    /* auto-reload preload disable */
    atimer_auto_reload_shadow_disable(ADVANCED_TIMER2);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* Channel 2 configuration in PWM2 mode */
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC2P_DISABLE;
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC2E_ENABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC2NP_HIGH;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC2NE_DISABLE;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS2_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS2N_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_2, &timer_ocinitpara);

    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_2, 500);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2M_PWM2);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2PE_DISABLE);

    /* initialize TIMER channel input parameter struct */
    atimer_channel_input_struct_para_init(&timer_icinitpara);
    /* ADVANCED_TIMER2 channel 1 input trigger configuration */
    timer_icinitpara.icpolarity  = ADV_TIMER_TIM_CCER_CC1P_ENABLE;
    timer_icinitpara.icselection = ADV_TIMER_TIM_CCMR1_CC1S_OUTPUT;
    timer_icinitpara.icprescaler = ADV_TIMER_TIM_CCMR1_IC1PSC_NO_PRESCALER;
    timer_icinitpara.icfilter    = ADV_TIMER_TIM_CCMR1_IC1F_NO_FILTER;
    atimer_input_capture_config(ADVANCED_TIMER2, TIMER_CH_1, &timer_icinitpara);

    /* single pulse mode selection */
    atimer_single_pulse_mode_config(ADVANCED_TIMER2, ADV_TIMER_TIM_CR1_OPM_ENABLE);
    /* ADVANCED_TIMER2 primary output enable */
    atimer_primary_output_config(ADVANCED_TIMER2, ENABLE);
    /* slave mode selection : ADVANCED_TIMER2 */
    /* ADVANCED_TIMER2 input trigger: channel 1 filtered input TI1FP1 */
    atimer_input_trigger_source_select(ADVANCED_TIMER2, ADV_TIMER_TIM_SMCR_TS_TI1FP1);
    atimer_slave_mode_select(ADVANCED_TIMER2, ADV_TIMER_TIM_SMCR_SMS_TRIGGER);

}

/**
  * @brief Run the ADVANCED_TIMER2 singlepulse test case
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

    board_advanced2_init_v6();

    timer_config();
    delay_1ms(15);

    simulation_check();

    while (1) {}
}
