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
 * @brief Run the RTC tamp_overwrite test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"
uint32_t g_rtc_state = 1;

/**
 * @brief Handle the RTC interrupt and update the test state.
 */
void rtc_irq_handler(void)
{
    printf("sr=%x\r\n", rtc_tamper_status_get(RTC0));
    if (rtc_tamper_status_get(RTC0) == 0xc) {
        g_rtc_state = 0;
    }
    rtc_tamper_status_clear(RTC0);
}


/**
 * @brief Configure RTC for the tamp_overwrite test.
 */
void rtc_config(void)
{
    rtc_config_mode_enter(RTC0);
    /* Set the RTC prescaler for this test. */
    rtc_prescaler_set(RTC0, 0xFF);
    rtc_counter_set(RTC0, 0xFFFFFFFFFFFFFF00);
    rtc_config_mode_exit(RTC0);
}


/**
 * @brief Run the RTC tamp_overwrite test.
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

    //ITAMP1_IE=1,ITAMP1_EN=1��TAMP1_MODE=1��TAMP1_IE=1��TAMP1_EN=1
    rtc_tamper_channel1_config(RTC0);
    //TAMPFREQ[2:0]=0x7,TAMP_FLT=0,TAMP1TRG=1(rising edge),TAMP_FLTEN=1(active )
    rtc_tamper_filter_active_rising_config(RTC0);
    /* Global interrupt enable*/
    __enable_irq();
    /* register interrupt */
    ECLIC_Register_IRQ(RTC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_POSTIVE_EDGE_TRIGGER, 1, 1, rtc_irq_handler);
    /* RTC configuration */
    rtc_config();

    while (g_rtc_state) {
        printf("cnt=0x%x\r\n", (RTC0->CNTH << 32 | RTC0->CNTL));
    }
    simulation_pass();
    while (1) {
    }
}
