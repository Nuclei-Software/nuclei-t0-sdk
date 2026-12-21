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
 * @brief ADVANCED_TIMER2 etr_adv_clk test case
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

/**
  * @brief configure the TIMER peripheral
  */
void timer_config(void)
{
    /* -----------------------------------------------------------------------
    ADVANCED_TIMER2 configuration:
    Select ETRF as the trigger source and use external-clock slave mode.
    Generate PWM1 outputs on channels 1 and 2 with a period of 16000 timer
    counts and compare values of 4000 and 8000 timer counts, respectively.
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara={0};
    TIMER_Init_TypeDef timer_initpara={0};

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
    timer_initpara.period = 16000;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 0;
    atimer_init(ADVANCED_TIMER2, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* CH0, CH1 and CH2 configuration in PWM mode */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_1, &timer_ocinitpara);

    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC2E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC2NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC2P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC2NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS2_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS2N_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_2, &timer_ocinitpara);

    /* CH1 configuration in PWM mode1,duty cycle 25% */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_1, 4000);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_1,  ADV_TIMER_TIM_CCMR1_OC1M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* CH2 configuration in PWM mode1,duty cycle 50% */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_2, 8000);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_2,  ADV_TIMER_TIM_CCMR1_OC2M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2PE_DISABLE);

    atimer_input_trigger_source_select(ADVANCED_TIMER2, ADV_TIMER_TIM_SMCR_TS_ETRF);
    atimer_slave_mode_select(ADVANCED_TIMER2, ADV_TIMER_TIM_SMCR_SMS_EXTERNAL_CLOCK);

    /* ADVANCED_TIMER2 primary output function enable */
    atimer_primary_output_config(ADVANCED_TIMER2, ENABLE);
    /* auto-reload preload enable */
    atimer_auto_reload_shadow_enable(ADVANCED_TIMER2);
    /* auto-reload preload enable */
    atimer_enable(ADVANCED_TIMER2);
}

/**
  * @brief Run the ADVANCED_TIMER2 etr_adv_clk test case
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

    board_advanced2_init_v7();

    timer_config();
    delay_1ms(15);

    simulation_check();

    while (1) {}
}
