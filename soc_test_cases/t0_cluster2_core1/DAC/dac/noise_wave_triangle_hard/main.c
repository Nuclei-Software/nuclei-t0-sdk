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
 * @brief    DAC noise/triangle wave hardware generation demo
 *
 * Channel 1 generates noise wave, channel 2 generates triangle wave, both
 * triggered by software, the wave is added on the dhr base data.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint16_t g_dac_wave_buff1[64];

uint16_t g_dac_wave_buff2[64];

/**
 * @brief  Fill the channel 1 buffer with the triangle wave base data
 */
void dac_triangular_wave_data(void)
{
    uint8_t i;

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff1[i] = 1000;
    }

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff1[i + 32] = 1000;
    }
}

/**
 * @brief  Fill the channel 2 buffer with the noise wave base data
 */
void dac_square_wave_data(void)
{
    uint8_t i;

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff2[i] = 0;
    }

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff2[i + 32] = 0;
    }
}

/**
 * @brief  Run the DAC noise/triangle wave hardware generation demo
 * @return never returns
 */
int main(void)
{
    uint8_t i = 0;

    dac_clk_div(9);

#ifdef MISC_HAS_DAC_HAS_CLK
    dac_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_DAC_RST
    dac_set_rst(DISABLE);
    dac_set_rst(ENABLE);
#endif

    /* vrefbuff config */
    vref_set_rst(DISABLE);
    vref_set_rst(ENABLE);
    vref_clk_en(ENABLE);

    REG32(VREF_BASE) |= (BIT(0) | (3 << 4));
    REG32(VREF_BASE) &= ~BIT(1);

    while ((REG32(VREF_BASE) & BIT(3)) == 0) {}

    printf("vrfbuff = %0#x\r\n", REG32(VREF_BASE));

    dac_triangular_wave_data();
    dac_square_wave_data();

    dac_set_trigger_source(DAC_SWTRIG);

    /* channel 1 noise wave, channel 2 triangle wave, same amplitude */
    dac_config_wave(DAC_CH1, DAC_NOISE_WAVE, 0xd);
    dac_config_wave(DAC_CH2, DAC_TRIANGLE_WAVE, 0xd);

    /* both channels output buffer mode */
    dac_config_mode(2, 2);

    dac_channel_enable();

    while (1) {
        for (i = 0; i < 64; i++) {
            dac_load_channel_data(DAC_B12L, g_dac_wave_buff1[i], g_dac_wave_buff2[i]);
            dac_software_trigger();

            for (int j = 0; j < 100; j++) __NOP();
        }
    }
    
}
