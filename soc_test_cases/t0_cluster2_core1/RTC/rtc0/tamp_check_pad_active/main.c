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
 * @brief Run the RTC tamp_check_pad_active test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint16_t g_rtc_status = 1;

/**
 * @brief Handle the RTC interrupt and update the test state.
 */
void rtc_irq_handler(void)
{
    g_rtc_status = 0;
    //printf("sr=%x\r\n",REG32(RTC0_BASE + RTC_TAMP_SR_OFFSET));
    rtc_tamper_status_clear(RTC0);
}


/**
 * @brief Configure the RTC test pin multiplexing.
 */
void rtc_iomux_config(void)
{
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 1, RTC0_RTC_TAMP_IN_0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 2, RTC0_RTC_TAMP_OUT_0_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, RTC0_RTC_TAMP_IN_0_IOF_IVAL, RTC0_RTC_TAMP_IN_0_PAD_SEL,
                          RTC0_RTC_TAMP_IN_0_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, RTC0_RTC_TAMP_OUT_0_IOF_OVAL, RTC0_RTC_TAMP_OUT_0_PAD_SEL,
                          RTC0_RTC_TAMP_OUT_0_HS_SEL, 0, 0);
}


/**
 * @brief Run the RTC tamp_check_pad_active test.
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
    rtc_iomux_config();

    /* Global interrupt enable */
    __enable_irq();
    /* register interrupt */
    ECLIC_Register_IRQ(RTC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_POSTIVE_EDGE_TRIGGER, 1, 1, rtc_irq_handler);

    //ITAMP1_IE=1,ITAMP1_EN=1��TAMP1_MODE=1��TAMP1_IE=1��TAMP1_EN=1
    rtc_tamper_active_pad_config(RTC0);
    //TAMPFREQ[2:0]=0x7,TAMP_FLT=0,TAMP1TRG=1(rising edge),TAMP_FLTEN=1(active )
    rtc_tamper_filter_active_rising_config(RTC0);

    while (g_rtc_status) {
    }

    simulation_pass();
}
