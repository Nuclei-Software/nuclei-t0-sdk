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
 * @brief BASIC_TIMER0 opm test case
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

/** Set by the interrupt handler after a timer update. */
uint8_t g_basic_timer_update_received = 0;

/**
 * @brief Handle the BASIC_TIMER0 update interrupt.
 */
void BASIC_TIMER0_IRQHandler(void)
{
    if (SET == btimer_interrupt_flag_get(BASIC_TIMER0, BASIC_TIMER_DIER_UIE)) {
        /* Clear the timer update interrupt flag. */
        btimer_interrupt_flag_clear(BASIC_TIMER0, BASIC_TIMER_DIER_UIE);
        btimer_interrupt_disable(BASIC_TIMER0, BASIC_TIMER_DIER_UIE);

        g_basic_timer_update_received = 1;
    }
}


/**
 * @brief Configure BASIC_TIMER0 for the update-interrupt test.
 */
void timer_config(void)
{
    /* Configure the update period using the prescaler and reload values below.
     * Simulation uses a zero prescaler; hardware uses the test-specific prescaler.
     */
    Basic_TIMER_Init_TypeDef timer_params;

    /* Initialize the timer configuration with driver defaults. */
    btimer_struct_para_init(&timer_params);
    /* BASIC_TIMER0 configuration */

#ifdef CFG_SIMULATION
    timer_params.prescaler = 0;
#else
    timer_params.prescaler = 200000;
#endif
    timer_params.period = 0x500;
    btimer_init(BASIC_TIMER0, &timer_params);
    btimer_single_pulse_mode_config(BASIC_TIMER0, BASIC_TIMER_CR1_OPM);
    btimer_ug(BASIC_TIMER0);
    btimer_interrupt_flag_clear(BASIC_TIMER0, BASIC_TIMER_SR_EVT_STATUS);
    btimer_interrupt_enable(BASIC_TIMER0, BASIC_TIMER_DIER_UIE);
    btimer_enable(BASIC_TIMER0);
}


/**
 * @brief Run the BASIC_TIMER0 opm test case
 *
 * @note Reports the test result and remains in an infinite loop.
 */
int main(void)
{
#ifdef MISC_HAS_BASIC_TIMER0_HAS_CLK
    basic_timer0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_BASIC_TIMER0_RST
    basic_timer0_set_rst(DISABLE);
    basic_timer0_set_rst(ENABLE);
#endif
    basic_timer0_clk_div(100);
    /* Global interrupt enable */
    __enable_irq();
    /* register interrupt BASIC_TIMER0_IRQn */
    ECLIC_Register_IRQ(BASIC_TIMER0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0,
                       BASIC_TIMER0_IRQHandler);
    timer_config();

    while (!g_basic_timer_update_received) {
        printf("cnt=%x,falg=%d\r\n", BASIC_TIMER0->CNT, g_basic_timer_update_received);
    }
    if (g_basic_timer_update_received) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    
    while (1) {
    }
}
