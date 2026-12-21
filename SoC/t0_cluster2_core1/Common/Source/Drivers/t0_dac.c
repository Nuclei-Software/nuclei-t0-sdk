/*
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
 * @file     t0_dac.c
 * @brief    This file provides all the DAC firmware functions
 */

#include "t0.h"
#include "t0_dac.h"
#include "t0_conf.h"

/**
 * @brief  Load the dual channel data to the DHR register selected by the data format
 * @param  dataformat DHR register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @param  ch1_data channel 1 data, 12 bit valid
 * @param  ch2_data channel 2 data, 12 bit valid
 */
void dac_load_channel_data(uint8_t dataformat, uint32_t ch1_data, uint32_t ch2_data)
{
    switch (dataformat) {
    case DAC_B8R:
        DAC_REG(ADDR_DAC_DHR8RD) = ((ch1_data & 0xFF) << DAC_DHR8RD_C1_POS) |
                                   ((ch2_data & 0xFF) << DAC_DHR8RD_C2_POS);
        break;
    case DAC_B12L:
        DAC_REG(ADDR_DAC_DHR12LD) = ((ch1_data & 0xFFF) << DAC_DHR12LD_C1_POS) |
                                    ((ch2_data & 0xFFF) << DAC_DHR12LD_C2_POS);
        break;
    case DAC_B12R:
        DAC_REG(ADDR_DAC_DHR12RD) = ((ch1_data & 0xFFF) << DAC_DHR12RD_C1_POS) |
                                    ((ch2_data & 0xFFF) << DAC_DHR12RD_C2_POS);
        break;
    default:
        printf("dataformat configration error!\n");
        break;
    }
}

/**
 * @brief  Configure the trigger source of both channels, set CR.TEN and CR.TSEL
 * @param  trigger_source trigger source id: DAC_TIM1_TRGO ~ DAC_SWTRIG
 */
void dac_set_trigger_source(uint8_t trigger_source)
{
    uint32_t reg = 0;

    assert_param(IS_DAC_TRIGGER_SOURCE(trigger_source));

    reg = DAC_REG(ADDR_DAC_CR);
    reg &= ~(DAC_CR_TSEL1 | DAC_CR_TSEL2);
    reg |= DAC_CR_TEN1 | DAC_CR_TEN2;
    reg |= ((uint32_t)trigger_source << DAC_CR_TSEL1_POS) | ((uint32_t)trigger_source << DAC_CR_TSEL2_POS);
    DAC_REG(ADDR_DAC_CR) = reg;
}

/**
 * @brief  Enable both DAC channels, set CR.EN1 and CR.EN2
 */
void dac_channel_enable(void)
{
    DAC_REG(ADDR_DAC_CR) |= DAC_CR_EN1 | DAC_CR_EN2;
}

/**
 * @brief  Software trigger both channels, set SWTRGR.SWTRIG1 and SWTRGR.SWTRIG2
 */
void dac_software_trigger(void)
{
    DAC_REG(ADDR_DAC_SWTRGR) = DAC_SWTRGR_SWTRIG1 | DAC_SWTRGR_SWTRIG2;
}

/**
 * @brief  Configure the wave generation of one channel, set CR.WAVEx and CR.MAMPx
 * @param  channel_id DAC channel: DAC_CH1 or DAC_CH2
 * @param  wave_type DAC_NO_WAVE, DAC_NOISE_WAVE or DAC_TRIANGLE_WAVE
 * @param  set_mamp wave amplitude select, 4 bit valid
 */
void dac_config_wave(uint8_t channel_id, uint8_t wave_type, uint8_t set_mamp)
{
    uint32_t reg = 0;

    assert_param(IS_DAC_CHANNEL(channel_id));
    assert_param(IS_DAC_WAVE_TYPE(wave_type));
    assert_param(IS_DAC_MAMP(set_mamp));

    reg = DAC_REG(ADDR_DAC_CR);
    if (channel_id == DAC_CH1) {
        reg &= ~(DAC_CR_WAVE1 | DAC_CR_MAMP1);
        reg |= ((uint32_t)wave_type << DAC_CR_WAVE1_POS) | ((uint32_t)set_mamp << DAC_CR_MAMP1_POS);
    } else {
        reg &= ~(DAC_CR_WAVE2 | DAC_CR_MAMP2);
        reg |= ((uint32_t)wave_type << DAC_CR_WAVE2_POS) | ((uint32_t)set_mamp << DAC_CR_MAMP2_POS);
    }
    DAC_REG(ADDR_DAC_CR) = reg;
}

/**
 * @brief  Configure the same wave generation on both channels
 * @param  wave_en DAC_WAVE_DISABLE or DAC_WAVE_ENABLE
 * @param  wave_type DAC_NO_WAVE, DAC_NOISE_WAVE or DAC_TRIANGLE_WAVE
 * @param  set_mamp wave amplitude select, 4 bit valid
 */
void dac_set_wave(uint8_t wave_en, uint8_t wave_type, uint8_t set_mamp)
{
    if (wave_en == DAC_WAVE_ENABLE) {
        dac_config_wave(DAC_CH1, wave_type, set_mamp);
        dac_config_wave(DAC_CH2, wave_type, set_mamp);
    }
}

/**
 * @brief  Configure the output mode of both channels, set MCR.MODE1 and MCR.MODE2
 * @param  mode_ch1 channel 1 mode, 2 bit valid, bit1 set means buffer mode
 * @param  mode_ch2 channel 2 mode, 2 bit valid, bit1 set means buffer mode
 */
void dac_config_mode(uint8_t mode_ch1, uint8_t mode_ch2)
{
    uint32_t reg = 0;

    assert_param(IS_DAC_MODE(mode_ch1));
    assert_param(IS_DAC_MODE(mode_ch2));

    reg = DAC_REG(ADDR_DAC_MCR);
    reg &= ~(DAC_MCR_MODE1 | DAC_MCR_MODE2);
    reg |= ((uint32_t)mode_ch1 << 0) | ((uint32_t)mode_ch2 << 16);
    DAC_REG(ADDR_DAC_MCR) = reg;
}

/**
 * @brief  Enable the DMA request of both channels, set CR.DMAEN1 and CR.DMAEN2
 */
void dac_dma_enable(void)
{
    DAC_REG(ADDR_DAC_CR) |= DAC_CR_DMAEN1 | DAC_CR_DMAEN2;
}

/**
 * @brief  Read the channel output data register
 * @param  channel_id DAC channel: DAC_CH1 or DAC_CH2
 * @return value of the DOR register of the selected channel
 */
uint32_t dac_read_data(uint8_t channel_id)
{
    assert_param(IS_DAC_CHANNEL(channel_id));

    return (channel_id == DAC_CH1) ? DAC_REG(ADDR_DAC_DOR1) : DAC_REG(ADDR_DAC_DOR2);
}

/**
 * @brief  Triangle wave reference model of channel 1: the expect DOR1 value is the dhr
 *         base data plus the hardware triangle counter
 * @param  din the loaded dhr base data of channel 1
 * @param  dataformat dhr register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @return the expect DOR1 value of the next conversion
 */
int dac_triangle_cnt1(uint32_t din, uint8_t dataformat)
{
    uint8_t mamp1 = 0;
    uint32_t except_dout1 = 0;
    static int cnt1 = 0;
    static int num1 = 1;

    assert_param(IS_DAC_DATAFORMAT(dataformat));

    mamp1 = (DAC_REG(ADDR_DAC_CR) >> DAC_CR_MAMP1_POS) & 0xF;
    mamp1 = (1 << (mamp1 + 1)) - 1;

    switch (dataformat) {
    case DAC_B8R:
        din = (din & 0xFF) << 4;
        break;
    case DAC_B12L:
    case DAC_B12R:
        din = din & 0xFFF;
        break;
    default:
        printf("dataformat configration error!\n");
        break;
    }

    if (num1 <= (mamp1 + 1)) {
        except_dout1 = din + cnt1;

        if (num1 != (mamp1 + 1)) {
            cnt1++;
        }
        num1++;
    } else if (num1 <= (mamp1 * 2 + 1)) {
        cnt1--;

        except_dout1 = din + cnt1;
        num1++;
        if (num1 == (mamp1 * 2 + 1)) {
            num1 = 1;
            cnt1 = 0;
        }
    } else {
        printf("expect dout1 error!\n");
    }

    return except_dout1;
}

/**
 * @brief  Triangle wave reference model of channel 2: the expect DOR2 value is the dhr
 *         base data plus the hardware triangle counter
 * @param  din the loaded dhr base data of channel 2
 * @param  dataformat dhr register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @return the expect DOR2 value of the next conversion
 */
int dac_triangle_cnt2(uint32_t din, uint8_t dataformat)
{
    uint8_t mamp2 = 0;
    uint32_t except_dout2 = 0;
    static int cnt2 = 0;
    static int num2 = 1;

    assert_param(IS_DAC_DATAFORMAT(dataformat));

    mamp2 = (DAC_REG(ADDR_DAC_CR) >> DAC_CR_MAMP2_POS) & 0xF;
    mamp2 = (1 << (mamp2 + 1)) - 1;

    switch (dataformat) {
    case DAC_B8R:
        din = (din & 0xFF) << 4;
        break;
    case DAC_B12L:
    case DAC_B12R:
        din = din & 0xFFF;
        break;
    default:
        printf("dataformat configration error!\n");
        break;
    }

    if (num2 <= (mamp2 + 1)) {
        except_dout2 = din + cnt2;

        if (num2 != (mamp2 + 1)) {
            cnt2++;
        }
        num2++;
    } else if (num2 <= (mamp2 * 2 + 1)) {
        cnt2--;

        except_dout2 = din + cnt2;
        num2++;
        if (num2 == (mamp2 * 2 + 1)) {
            num2 = 1;
            cnt2 = 0;
        }
    } else {
        printf("expect dout2 error!\n");
    }

    return except_dout2;
}

/**
 * @brief  Clear all DAC registers
 */
void dac_clear_regs(void)
{
    DAC_REG(ADDR_DAC_CR) = 0;
    DAC_REG(ADDR_DAC_DHR8RD) = 0;
    DAC_REG(ADDR_DAC_DHR12LD) = 0;
    DAC_REG(ADDR_DAC_DHR12RD) = 0;
    DAC_REG(ADDR_DAC_SWTRGR) = 0;
}
