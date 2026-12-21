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
 * @brief ADVANCED_TIMER2 deadtime_break test case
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
    Generate one complementary PWM signal on channel 1 and channel 1N.
    With an 8MHz system clock and a prescaler of 8, the counter clock is 1MHz.
    The period is 1000 timer counts and the compare value is 500 timer counts,
    producing an approximately 50% duty cycle.

    Set the clock division to CKD2 and the dead-time generator value to 0x40.
    Configure active-low break polarity and automatic output, with locking and
    the break input disabled.
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara={0};
    TIMER_Init_TypeDef timer_initpara={0};
    TIMER_Break_TypeDef timer_breakpara={0};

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
    timer_initpara.period = 1000;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD4;
    timer_initpara.repetitioncounter = 0;
    atimer_init(ADVANCED_TIMER2, &timer_initpara);
    atimer_ckdiv(ADVANCED_TIMER2, ADV_TIMER_TIM_CR1_CKD_CKD2);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* CH0/CH0N configuration in PWM mode0 */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_ENABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;

    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_1, &timer_ocinitpara);
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_1, 500);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_1,  ADV_TIMER_TIM_CCMR1_OC1M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* configure TIMER break function */
    atimer_break_struct_para_init(&timer_breakpara);
    /* automatic output enable, break, dead time and lock configuration*/
    timer_breakpara.runoffstate = ADV_TIMER_TIM_BDTR_OSSR_ENABLE;
    timer_breakpara.ideloffstate = ADV_TIMER_TIM_BDTR_OSSI_ENABLE ;
    timer_breakpara.deadtime = 0x40;
    timer_breakpara.breakpolarity = ADV_TIMER_TIM_BDTR_BKP_LOW;
    timer_breakpara.outputautostate = ADV_TIMER_TIM_BDTR_AOE_SOFTWARE_AUTOMATICALLY;
    timer_breakpara.protectmode = ADV_TIMER_TIM_BDTR_LOCK_LOCK_OFF;
    timer_breakpara.breakstate = ADV_TIMER_TIM_BDTR_BKE_DISABLE;
    atimer_break_config(ADVANCED_TIMER2, &timer_breakpara);

    /* ADVANCED_TIMER2 primary output function enable */
    atimer_primary_output_config(ADVANCED_TIMER2, ENABLE);
    /* auto-reload preload enable */
    atimer_auto_reload_shadow_enable(ADVANCED_TIMER2);
    /* ADVANCED_TIMER2 counter enable */
    atimer_enable(ADVANCED_TIMER2);

}

/**
  * @brief Run the ADVANCED_TIMER2 deadtime_break test case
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

    timer_config();

    delay_1ms(15);

    simulation_check();

    while (1) {}
}
