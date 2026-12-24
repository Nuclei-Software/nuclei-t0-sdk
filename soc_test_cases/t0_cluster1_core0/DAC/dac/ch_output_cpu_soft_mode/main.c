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
 * @brief    DAC channel output cpu soft mode demo
 *
 * Both channels output triangle/square wave data in software trigger mode, the
 * data is loaded by the cpu to the dual 12-bit left aligned holding register.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint16_t g_dac_wave_buff1[64] = {
        2047, 2248, 2447, 2642, 2830, 3010, 3181, 3341,
        3494, 3635, 3763, 3876, 3938, 4003, 4055, 4084,
        4094, 4084, 4055, 4003, 3938, 3876, 3763, 3635,
        3494, 3341, 3181, 3010, 2830, 2642, 2447, 2248,
        2047, 1846, 1647, 1452, 1264, 1084,  913,  753,
         600,  459,  331,  218,  156,   91,   39,   10,
           0,   10,   39,   91,  156,  218,  331,  459,
         600,  753,  913, 1084, 1264, 1452, 1647, 1846
}; /* sine wave data */

uint16_t g_dac_wave_buff2[64] = {
        2047, 2248, 2447, 2642, 2830, 3010, 3181, 3341,
        3494, 3635, 3763, 3876, 3938, 4003, 4055, 4084,
        4094, 4084, 4055, 4003, 3938, 3876, 3763, 3635,
        3494, 3341, 3181, 3010, 2830, 2642, 2447, 2248,
        2047, 1846, 1647, 1452, 1264, 1084,  913,  753,
         600,  459,  331,  218,  156,   91,   39,   10,
           0,   10,   39,   91,  156,  218,  331,  459,
         600,  753,  913, 1084, 1264, 1452, 1647, 1846
}; /* sine wave data */

/**
 * @brief  Fill the channel 1 buffer with a triangle wave
 */
void dac_triangular_wave_data(void)
{
    uint8_t i;

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff1[i] = 4095 / 32 * i;
    }

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff1[i + 32] = 4095 - 4095 / 32 * i;
    }
}

/**
 * @brief  Fill the channel 2 buffer with a square wave
 */
void dac_square_wave_data(void)
{
    uint8_t i;

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff2[i] = 0;
    }

    for (i = 0; i < 32; i++) {
        g_dac_wave_buff2[i + 32] = 4095;
    }
}

/**
 * @brief  Run the DAC channel output cpu soft mode demo
 * @return never returns
 */
int main(void)
{
    uint8_t i = 0;

    dac_clk_div(1);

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
    dac_set_wave(DAC_WAVE_ENABLE, DAC_NO_WAVE, 0x0);

    /* both channels output buffer mode */
    dac_config_mode(2, 2);

    dac_channel_enable();

    while (1) {
        for (i = 0; i < 64; i++) {
            dac_load_channel_data(DAC_B12L, g_dac_wave_buff1[i], g_dac_wave_buff2[i]);
            dac_software_trigger();

            for (int j = 0; j < 1000; j++) __NOP();
        }
    }
    
}
