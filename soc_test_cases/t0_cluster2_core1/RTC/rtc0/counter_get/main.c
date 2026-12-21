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
 * @brief Run the RTC counter_get test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint32_t g_rtc_state = 1;
uint32_t g_rtc_state1 = 1;

/**
 * @brief Handle the RTC interrupt and update the test state.
 */
void rtc_irq_handler(void)
{
    uint64_t cnt_val = 0;

    cnt_val = rtc_counter_get(RTC0);
    if (SET == rtc_interrupt_flag_get(RTC0, RTC_CRL_SECF)) {
        rtc_interrupt_flag_clear(RTC0, RTC_CRL_SECF);
        rtc_interrupt_disable(RTC0, RTC_CRL_SECF);

        g_rtc_state1 = 0;
    }
    if (SET == rtc_interrupt_flag_get(RTC0, RTC_CRL_ALRF)) {
        rtc_interrupt_flag_clear(RTC0, RTC_CRL_ALRF);
    }
    if (SET == rtc_interrupt_flag_get(RTC0, RTC_CRL_OWF)) {
        rtc_interrupt_flag_clear(RTC0, RTC_CRL_OWF);
        rtc_interrupt_disable(RTC0, RTC_CRH_OWIE);

        g_rtc_state = 0;
    }
}


/**
 * @brief Configure RTC for the counter_get test.
 */
void rtc_config(void)
{
    rtc_config_mode_enter(RTC0);
    rtc_counter_set(RTC0, 0xFFFFFFFFFFFFFFF0);
    /* Set the RTC prescaler for this test. */
    rtc_prescaler_set(RTC0, 0xFF);
    rtc_config_mode_exit(RTC0);
    /* enable the RTC alarm interrupt */
    rtc_interrupt_enable(RTC0, RTC_CRH_OWIE);
    /* enable the RTC second interrupt */
    rtc_interrupt_enable(RTC0, RTC_CRH_SECIE);
}


/**
 * @brief Run the RTC counter_get test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
#ifdef MISC_HAS_IDU_HAS_CLK
    idu_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_RTC0_HAS_CLK
    rtc0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_RTC0_RST
    rtc0_set_rst(DISABLE);
    rtc0_set_rst(ENABLE);
#endif
    printf("RTC Start Config\n");
    /* Global interrupt enable */
    __enable_irq();
    /* register interrupt */
    ECLIC_Register_IRQ(RTC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_POSTIVE_EDGE_TRIGGER, 1, 1, rtc_irq_handler);
    /* RTC configuration */
    rtc_config();

    while (g_rtc_state | g_rtc_state1) {
    }
    simulation_pass();
    while (1) {
    }
}
