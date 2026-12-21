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
 * @brief ADVANCED_TIMER2 bkin_pwmout test case
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint8_t g_timer_bkin = 1;
uint8_t g_timer_bkin2 = 1;

/**
  * @brief Handle ADVANCED_TIMER2 break interrupt
  */
void ADVANCED_TIMER2_IRQHandler(void)
{
    if (g_timer_bkin==0 & g_timer_bkin2==0){
        atimer_interrupt_disable(ADVANCED_TIMER2, ADV_TIMER_TIM_DIER_BIE);
    }

    if (atimer_flag_get(ADVANCED_TIMER2, ADV_TIMER_TIM_SR_BIF) == SET) {
        atimer_interrupt_flag_clear(ADVANCED_TIMER2, ADV_TIMER_TIM_SR_BIF);
        g_timer_bkin = 0;
    }

    if (atimer_flag_get(ADVANCED_TIMER2, ADV_TIMER_TIM_SR_B2IF) == SET) {
        atimer_interrupt_flag_clear(ADVANCED_TIMER2, ADV_TIMER_TIM_SR_B2IF);
        g_timer_bkin2 = 0;
    }

}

/**
  * @brief configure the TIMER peripheral
  */
void timer_config(void)
{
    /* -----------------------------------------------------------------------
    ADVANCED_TIMER2 configuration: generate four PWM1 signals.
    The period is 100 timer counts. Channels 1 through 4 use compare values of
    10, 20, 30, and 40 timer counts, respectively.
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara = {0};
    TIMER_Init_TypeDef timer_initpara = {0};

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
    timer_initpara.period = 100;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 0;
    atimer_init(ADVANCED_TIMER2, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* Channels 1 through 4 configuration in PWM mode */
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
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC3E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC3NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC3P_HIGH;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC3NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS3_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS3N_DISABLE;

    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_3, &timer_ocinitpara);
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC4E_ENABLE;

    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC4P_HIGH;

    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS4_DISABLE;

    atimer_channel_output_config(ADVANCED_TIMER2, TIMER_CH_4, &timer_ocinitpara);

    /* Channel 1 configuration in PWM1 mode, approximately 10% duty cycle */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_1, 10);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_1,  ADV_TIMER_TIM_CCMR1_OC1M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_1, ADV_TIMER_TIM_CCMR1_OC1PE_DISABLE);

    /* Channel 2 configuration in PWM1 mode, approximately 20% duty cycle */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_2, 20);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_2,  ADV_TIMER_TIM_CCMR1_OC2M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_2, ADV_TIMER_TIM_CCMR1_OC2PE_DISABLE);

    /* Channel 3 configuration in PWM1 mode, approximately 30% duty cycle */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_3, 30);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_3,ADV_TIMER_TIM_CCMR2_OC3M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_3,ADV_TIMER_TIM_CCMR2_OC3PE_DISABLE);

    /* Channel 4 configuration in PWM1 mode, approximately 40% duty cycle */
    atimer_channel_output_pulse_value_config(ADVANCED_TIMER2, TIMER_CH_4, 40);
    atimer_channel_output_mode_config(ADVANCED_TIMER2, TIMER_CH_4,ADV_TIMER_TIM_CCMR2_OC4M_PWM1);
    atimer_channel_output_shadow_config(ADVANCED_TIMER2, TIMER_CH_4,ADV_TIMER_TIM_CCMR2_OC4PE_DISABLE);

    ECLIC_Register_IRQ(ADVANCED_TIMER2_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    ADVANCED_TIMER2_IRQHandler);
    atimer_interrupt_enable(ADVANCED_TIMER2, ADV_TIMER_TIM_DIER_BIE);
    /* auto-reload preload enable */
    atimer_auto_reload_shadow_enable(ADVANCED_TIMER2);
    /* auto-reload preload enable */
    atimer_enable(ADVANCED_TIMER2);

    TIMER_Break_TypeDef break_init={0};

    atimer_break_struct_para_init(&break_init);
    atimer_break_config(ADVANCED_TIMER2, &break_init);

    atimer_auto_matic_output_enable(ADVANCED_TIMER2);
    /* ADVANCED_TIMER2 primary output function enable */
    atimer_primary_output_config(ADVANCED_TIMER2, ENABLE);
    atimer_bkaf1(ADVANCED_TIMER2, ENABLE);
    atimer_bk2_af2(ADVANCED_TIMER2, ENABLE);
    atimer_break_enable(ADVANCED_TIMER2);
    atimer_break2_enable(ADVANCED_TIMER2);

}

/**
  * @brief Run the ADVANCED_TIMER2 bkin_pwmout test case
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
    uint32_t id = __RV_CSR_READ(CSR_MHARTID);

    if (id==0){

    }else{
        simulation_pass();
        while (1) {}
    }

    board_advanced2_init_v3();
    __enable_irq();

    timer_config();
    while (g_timer_bkin == 1 | g_timer_bkin2 == 1){}
    if (g_timer_bkin==0 & g_timer_bkin2==0){
        simulation_pass();
    }else{
        simulation_fail();
    }

    while (1) {}
}
