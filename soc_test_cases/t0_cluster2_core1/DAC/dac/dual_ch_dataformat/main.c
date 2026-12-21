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

/*!
 * @file     main.c
 * @brief    DAC dual channel data format demo
 *
 * Both channels output triangle wave in software trigger mode with dual 8-bit
 * right aligned data format, the DOR output is checked against the software
 * triangle wave reference model.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint32_t g_dac_ch1_data_buf[10] = {0x1, 0x2, 0x3, 0xf00, 0x56, 0xfec, 0x67, 0x78, 0xaa, 0x55};
uint32_t g_dac_ch2_data_buf[10] = {0x12, 0x34, 0x23, 0xf12, 0x567, 0x678, 0x345, 0x125, 0xaaa, 0x555};

/**
 * @brief  Run the DAC dual channel data format demo
 * @return never returns
 */
int main(void)
{
    uint8_t i = 0;
    uint32_t expect_ch1_dout;
    uint32_t actual_ch1_dout;
    uint32_t expect_ch2_dout;
    uint32_t actual_ch2_dout;
    uint8_t result = DAC_SUCCESS;

#ifdef MISC_HAS_DAC_HAS_CLK
    dac_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_DAC_RST
    dac_set_rst(DISABLE);
    dac_set_rst(ENABLE);
#endif

    dac_set_trigger_source(DAC_SWTRIG);
    dac_set_wave(DAC_WAVE_ENABLE, DAC_TRIANGLE_WAVE, 0x1);
    dac_channel_enable();
    for (i = 0; i < 10; i++) {
        dac_load_channel_data(DAC_B8R, g_dac_ch1_data_buf[i], g_dac_ch2_data_buf[i]);
        dac_software_trigger();
        expect_ch1_dout = dac_triangle_cnt1(g_dac_ch1_data_buf[i], DAC_B8R);
        actual_ch1_dout = dac_read_data(DAC_CH1);
        expect_ch2_dout = dac_triangle_cnt2(g_dac_ch2_data_buf[i], DAC_B8R);
        actual_ch2_dout = dac_read_data(DAC_CH2);
        if (expect_ch1_dout != actual_ch1_dout) {
            result++;
            printf("CH1 BR8 triangle wave check error!,expect_ch1_dout:0x%x,actual_ch1_dout:0x%x\n",
                   expect_ch1_dout, actual_ch1_dout);
        }
        if (expect_ch2_dout != actual_ch2_dout) {
            result++;
            printf("CH2 BR8 triangle wave check error!\n");
        }
    }

    if (DAC_SUCCESS == result) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {};
}
