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
 * @brief    ADC single convert demo
 *
 * ADC 0/1/2 single convert the vbat / vrefint / tempsensor channel.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

uint32_t g_adc_bat_num;
float g_adc_bat_val;
uint32_t g_adc_tmp_num;
float g_adc_tmp_val;
uint32_t g_adc_ref_num;
float g_adc_ref_val;

/**
 * @brief  Run the ADC single convert demo
 * @return never returns
 */
int main(void)
{
#ifdef MISC_HAS_ADC_HAS_CLK
    adc_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ADC_RST
    adc_set_rst(DISABLE);
    adc_set_rst(ENABLE);
#endif

    adc_clk_div(1);

    /* pad 77 input disable */
    iomux_pad_phy_ctrl(IOMUX_BASE, 77, IE_INV);

    /* adc 0 : vbat channel 33, adc 1 : vrefint channel 36, adc 2 : tempsensor channel 37 */
    adc_power_up(ADC_ID_0);
    adc_set_clk_div(ADC_DIV_4);
    adc_config_scan_mode(ADC_ID_0, ADC_INDEP, ADC_NOSCAN, ADC_SINGLE_CONVERT, ADC_NOSPACE_MODE, ADC_RESOLUTION_12);
    adc_config_channel(ADC_ID_0, 0, 33);
    adc_set_sample_time(ADC_ID_0, 2);

    adc_power_up(ADC_ID_1);
    adc_set_clk_div(ADC_DIV_4);
    adc_config_scan_mode(ADC_ID_1, ADC_INDEP, ADC_NOSCAN, ADC_SINGLE_CONVERT, ADC_NOSPACE_MODE, ADC_RESOLUTION_12);
    adc_config_channel(ADC_ID_1, 0, 36);
    adc_set_sample_time(ADC_ID_1, 2);

    adc_power_up(ADC_ID_2);
    adc_set_clk_div(ADC_DIV_4);
    adc_config_scan_mode(ADC_ID_2, ADC_INDEP, ADC_NOSCAN, ADC_SINGLE_CONVERT, ADC_NOSPACE_MODE, ADC_RESOLUTION_12);
    adc_config_channel(ADC_ID_2, 0, 37);
    adc_set_sample_time(ADC_ID_2, 2);

    /* enable vbat/vrefint/tempsensor paths, every instance monitors all of them */
    ADC_REG(ADC_REG_CCR) |= (1 << ADC_CCR_VBATEN_POS) | (1 << ADC_CCR_VSENSEEN_POS) | (1 << ADC_CCR_VREFEN_POS);
    ADC_REG(ADC_REG_VSVB(ADC_ID_0)) = (33) | (37 << 6) | (36 << 12);
    ADC_REG(ADC_REG_VSVB(ADC_ID_1)) = (33) | (37 << 6) | (36 << 12);
    ADC_REG(ADC_REG_VSVB(ADC_ID_2)) = (33) | (37 << 6) | (36 << 12);

    uint8_t calen_num = 1;
    while (1) {
        while (calen_num) {
            ADC_CAL_CONFIG(ADC_ID_0);
            adc_offset_enable(ADC_ID_0);
            calen_num--;
        }

        adc_config_trigger(ADC_ID_0, ADC_TRIGER_SOFT, ADC_EVNET_ID_0);
        adc_config_trigger(ADC_ID_1, ADC_TRIGER_SOFT, ADC_EVNET_ID_0);
        adc_config_trigger(ADC_ID_2, ADC_TRIGER_SOFT, ADC_EVNET_ID_0);

        while (adc_get_eos_flag(ADC_ID_0) == 0) {}
        adc_read_data(ADC_ID_0);
        adc_clear_convert_flag(ADC_ID_0);
        g_adc_bat_num = ADC_REG(ADC_V(ADC_ID_0)) & 0xFFFF;
        g_adc_bat_val = (g_adc_bat_num * 3.3 / 4096);

        while (adc_get_eos_flag(ADC_ID_1) == 0) {}
        adc_read_data(ADC_ID_1);
        adc_clear_convert_flag(ADC_ID_1);
        g_adc_ref_num = (ADC_REG(ADC_V(ADC_ID_1)) >> 16) & 0xFFFF;
        g_adc_ref_val = (g_adc_ref_num * 3.3 / 4096);

        while (adc_get_eos_flag(ADC_ID_2) == 0) {}
        adc_read_data(ADC_ID_2);
        adc_clear_convert_flag(ADC_ID_2);
        g_adc_tmp_num = ADC_REG(ADC_T(ADC_ID_2)) & 0xFFFF;
        g_adc_tmp_val = ((g_adc_tmp_num * 3.3 / 4096) * 1000 - 1258.29) / 4.152 + 25;

        printf("ADC_ID_%d: Vbat/4 = %5.3fV(%d), ADC_ID_%d: VrefInt = %5.3fV(%d),"
               " ADC_ID_%d: TempSensor = %5.3fC(%d) \n",
               ADC_ID_0, g_adc_bat_val, g_adc_bat_num, ADC_ID_1, g_adc_ref_val, g_adc_ref_num,
               ADC_ID_2, g_adc_tmp_val, g_adc_tmp_num);
        delay_1ms(500);
    }
    
}
