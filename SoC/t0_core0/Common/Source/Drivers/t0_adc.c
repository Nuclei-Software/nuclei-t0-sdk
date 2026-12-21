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
 * @file     t0_adc.c
 * @brief    This file provides all the ADC firmware functions
 */

#include "t0.h"
#include "t0_adc.h"
#include "t0_conf.h"

/**
 * @brief  Set the ADC clock divider in the common CCR register
 * @param  div_clk ADC clock divider: ADC_DIV_1 ~ ADC_DIV_10
 */
void adc_set_clk_div(uint8_t div_clk)
{
    uint32_t reg = 0;

    if (IS_ADC_CKMODE_DIV(div_clk)) {
        reg = ADC_REG(ADC_REG_CCR);
        reg &= ~ADC_CCR_CKMODE;
        reg |= (uint32_t)div_clk << ADC_CCR_CKMODE_POS;
        ADC_REG(ADC_REG_CCR) = reg;
    } else {
        printf("CCR CKMMODE configration error!\n");
    }
}

/**
 * @brief  Power up an ADC instance, set CR.ADEN
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_power_up(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) |= ADC_CR_ADEN;
}

/**
 * @brief  Configure the CFGDATA register for simulation data injection
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  is_replace_dout ADC_NOREPLACE_DOUT or ADC_REPLACE_DOUT
 * @param  dout injected conversion data, 12 bit valid
 */
void adc_set_inject_data(uint8_t adc_id, uint8_t is_replace_dout, uint32_t dout)
{
    uint32_t reg = 0;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    if (is_replace_dout) {
        reg = ADC_CFGDATA_DATA_EN | ((dout & 0xFFF) << ADC_CFGDATA_DATA_POS);
    }
    ADC_REG(ADC_REG_CFGDATA(adc_id)) = reg;
}

/**
 * @brief  Configure the ADC work mode fields
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  scan_mode CCR.DUAL mode, only ADC_INDEP is used now
 * @param  is_scan ADC_NOSCAN or ADC_SCAN
 * @param  is_coninu_convert ADC_SINGLE_CONVERT or ADC_CONTINU_CONVERT
 * @param  is_spaced_mode ADC_NOSPACE_MODE or ADC_SPACE_MODE
 * @param  resolu data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 */
void adc_config_scan_mode(uint8_t adc_id, uint8_t scan_mode, uint8_t is_scan, uint8_t is_coninu_convert,
                          uint8_t is_spaced_mode, uint8_t resolu)
{
    uint32_t reg = 0;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));
    assert_param(IS_ADC_RESOLUTION(resolu));

    /* CCR.ADC_CCR_DUAL_POS : common dual/triple/scan mode select */
    reg = ADC_REG(ADC_REG_CCR);
    reg &= ~ADC_CCR_DUAL;
    reg |= (uint32_t)scan_mode << ADC_CCR_DUAL_POS;
    ADC_REG(ADC_REG_CCR) = reg;

    /* CFGR : ADC_CFGR_CONT_POS, ADC_CFGR_DISCEN_POS, ADC_CFGR_SCANEN_POS, ADC_CFGR_RES_POS */
    reg = ADC_REG(ADC_REG_CFGR(adc_id));
    reg &= ~(ADC_CFGR_CONT | ADC_CFGR_DISCEN | ADC_CFGR_SCANEN | ADC_CFGR_RES);
    reg |= ((uint32_t)is_coninu_convert << ADC_CFGR_CONT_POS) | ((uint32_t)is_spaced_mode << ADC_CFGR_DISCEN_POS) |
           ((uint32_t)is_scan << ADC_CFGR_SCANEN_POS) | ((uint32_t)resolu << ADC_CFGR_RES_POS);
    ADC_REG(ADC_REG_CFGR(adc_id)) = reg;
}

/**
 * @brief  Configure the SQR0 register: sequence length and the first channel
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  convert_lenth regular sequence length - 1, range [0, 15]
 * @param  convert_chnnel the first conversion channel of the sequence
 */
void adc_config_channel(uint8_t adc_id, uint8_t convert_lenth, uint8_t convert_chnnel)
{
    uint32_t reg = 0;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));
    assert_param(IS_ADC_CONVERT_LENGTH(convert_lenth));
    assert_param(IS_ADC_CHANNEL(convert_chnnel));

    reg = ADC_REG(ADC_REG_SQR0(adc_id));
    reg &= ~(ADC_SQR0_L | ADC_SQR0_SQ1);
    reg |= ((uint32_t)convert_lenth << ADC_SQR0_L_POS) | ((uint32_t)convert_chnnel << ADC_SQR0_SQ1_POS);
    ADC_REG(ADC_REG_SQR0(adc_id)) = reg;
}

/**
 * @brief  Set the sampling time register, all channels share one value
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  simple_time sampling time value of the SMPR register
 */
void adc_set_sample_time(uint8_t adc_id, uint8_t simple_time)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_SMPR(adc_id)) = simple_time;
}

/**
 * @brief  Configure the conversion trigger
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  trigger_mode ADC_TRIGER_SOFT or ADC_TRIGER_EXTERNEL
 * @param  evnet_id external trigger event id, used when trigger_mode is ADC_TRIGER_EXTERNEL
 */
void adc_config_trigger(uint8_t adc_id, uint8_t trigger_mode, uint8_t evnet_id)
{
    uint32_t reg = 0;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    if (trigger_mode) {
        reg = ADC_REG(ADC_REG_CFGR(adc_id));
        reg &= ~ADC_CFGR_EXTSEL;
        reg |= (uint32_t)evnet_id << ADC_CFGR_EXTSEL_POS;
        reg |= ADC_CFGR_EXTEN;
        ADC_REG(ADC_REG_CFGR(adc_id)) = reg;
    } else {
        ADC_REG(ADC_REG_CR(adc_id)) |= ADC_CR_ADSTART;
    }
}

/**
 * @brief  Get the end of conversion flag
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return 1 when the conversion is done, otherwise 0
 */
uint32_t adc_get_eoc_flag(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    return (ADC_REG(ADC_REG_ISR(adc_id)) & ADC_ISR_EOC) ? 1 : 0;
}

/**
 * @brief  Get the end of sequence flag
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return 1 when the sequence is done, otherwise 0
 */
uint32_t adc_get_eos_flag(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    return (ADC_REG(ADC_REG_ISR(adc_id)) & ADC_ISR_EOS) ? 1 : 0;
}

/**
 * @brief  Clear the end of conversion and end of sequence flags
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_clear_convert_flag(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_ISR(adc_id)) &= ~(ADC_ISR_EOC | ADC_ISR_EOS);
}

/**
 * @brief  Read the conversion result
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return value of the DR register
 */
uint32_t adc_read_data(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    return ADC_REG(ADC_REG_DR(adc_id));
}

/**
 * @brief  Enable the calibration, hardware clears CALEN when the calibration is done
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_calibration_enable(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) |= ADC_CR_CALEN;
}

/**
 * @brief  Disable the calibration
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_calibration_disable(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) &= ~ADC_CR_CALEN;
}

/**
 * @brief  Enable the offset compensation
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_offset_enable(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) |= ADC_CR_OFFSETEN;
}

/**
 * @brief  Disable the offset compensation
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_offset_disable(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) &= ~ADC_CR_OFFSETEN;
}

/**
 * @brief  Power down an ADC instance, set CR.ADDIS
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_power_down(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_CR(adc_id)) |= ADC_CR_ADDIS;
}

/**
 * @brief  Read the offset data register
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @return value of the OFR register
 */
uint32_t adc_get_offset_data(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    return ADC_REG(ADC_REG_OFR(adc_id));
}

/**
 * @brief  Simple init of an ADC instance: power up, clock div 1, independent mode, no scan,
 *         single conversion, no discontinuous mode, first channel only, sampling time 3
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  channel_id the first conversion channel
 * @param  resolusion data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 */
void adc_init(uint8_t adc_id, uint8_t channel_id, uint8_t resolusion)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));
    assert_param(IS_ADC_CHANNEL(channel_id));
    assert_param(IS_ADC_RESOLUTION(resolusion));

    adc_power_up(adc_id);
    adc_set_clk_div(ADC_DIV_1);
    adc_config_scan_mode(adc_id, ADC_INDEP, ADC_NOSCAN, ADC_SINGLE_CONVERT, ADC_NOSPACE_MODE, resolusion);
    adc_config_channel(adc_id, 0, channel_id);
    adc_set_sample_time(adc_id, 3);
}

/**
 * @brief  Do the calibration and wait until it is done
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2, or ADC_CAL_ALL for every instance
 */
void adc_calibration_config(uint8_t adc_id)
{
    uint8_t i;

    if (adc_id == ADC_CAL_ALL) {
        /* no instance given -> calibrate every ADC instance */
        for (i = ADC_ID_0; i <= ADC_ID_2; i++) {
            adc_calibration_enable(i);
            while (ADC_REG(ADC_REG_CR(i)) & ADC_CR_CALEN) {}
        }
        return;
    }

    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    adc_calibration_enable(adc_id);
    while (ADC_REG(ADC_REG_CR(adc_id)) & ADC_CR_CALEN) {}
}

/**
 * @brief  Software convert test: inject each data, start one convert sequence of convert_num
 *         data and compare the read back data with the expect value ADC_DOUT_BASE + adc_id - offset
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  data pointer to the buffer of the injected convert data
 * @param  convert_num convert sequence length
 * @return ADC_SUCCESS when all data match, otherwise the error count
 */
int adc_convert(uint8_t adc_id, uint32_t *data, uint8_t convert_num)
{
    uint32_t actual_data = 0;
    uint32_t dout_mask = 0;
    uint8_t status = ADC_SUCCESS;
    uint8_t resolution = 0;
    uint8_t i = 0;
    uint32_t ofr_data = 0;
    uint32_t expect_data = 0;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    resolution = (ADC_REG(ADC_REG_CFGR(adc_id)) >> ADC_CFGR_RES_POS) & 0x3;
    switch (resolution) {
      case ADC_RESOLUTION_6:   dout_mask = 0xfc0; break;
      case ADC_RESOLUTION_8:   dout_mask = 0xff0; break;
      case ADC_RESOLUTION_10:  dout_mask = 0xffc; break;
      case ADC_RESOLUTION_12:  dout_mask = 0xfff; break;
      default: printf("ADC resolusion config error!\n"); break;
    }

    for (i = 0; i < convert_num; i++) {
      adc_set_inject_data(adc_id, ADC_NOREPLACE_DOUT, *(data + i));
      adc_config_trigger(adc_id, ADC_TRIGER_SOFT, ADC_EVNET_ID_0);
      while (adc_get_eos_flag(adc_id) == 0) {}
      adc_clear_convert_flag(adc_id);
      actual_data = adc_read_data(adc_id);
      ofr_data = adc_get_offset_data(adc_id);
      expect_data = ADC_DOUT_BASE + adc_id - ofr_data;

      if (actual_data != (expect_data & dout_mask)) {
        status++;
        printf("actual data:0x%0x,expect_data:0x%0x\n", actual_data, (expect_data & dout_mask));
      }
    }

    return status;
}

/**
 * @brief  Convert done: clear flags, disable offset and power down
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_convert_done(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    adc_clear_convert_flag(adc_id);
    adc_offset_disable(adc_id);
    adc_power_down(adc_id);
}

/**
 * @brief  Clear all registers of the 3 ADC instances
 */
void adc_clear_regs()
{
    uint8_t i;

    for (i = 0; i <= ADC_ID_2; i++) {
        ADC_REG(ADC_REG_ISR(i))     = 0;
        ADC_REG(ADC_REG_IER(i))     = 0;
        ADC_REG(ADC_REG_CR(i))      = 0;
        ADC_REG(ADC_REG_CFGR(i))    = 0;
        ADC_REG(ADC_REG_CFGR2(i))   = 0;
        ADC_REG(ADC_REG_SMPR(i))    = 0;
        ADC_REG(ADC_REG_CFGDATA(i)) = 0;
        ADC_REG(ADC_REG_SQR0(i))    = 0;
        ADC_REG(ADC_REG_OFR(i))     = 0;
    }
}

/**
 * @brief  Clear the end of conversion and end of sequence flags
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 */
void adc_clear_isr_flag(uint8_t adc_id)
{
    assert_param(IS_ADC_ALL_PERIPH(adc_id));

    ADC_REG(ADC_REG_ISR(adc_id)) &= ~(ADC_ISR_EOC | ADC_ISR_EOS);
}

/**
 * @brief  Single convert test with data injection: power up, config, inject data_out,
 *         software start, read back and compare
 * @param  adc_id ADC instance: ADC_ID_0, ADC_ID_1 or ADC_ID_2
 * @param  data_out injected conversion data, 12 bit valid
 * @param  channel_id the conversion channel
 * @param  resolusion data resolution: ADC_RESOLUTION_6, ADC_RESOLUTION_8, ADC_RESOLUTION_10 or ADC_RESOLUTION_12
 * @return ADC_SUCCESS when the read back data match data_out, otherwise ADC_ERROR
 */
int adc_single_convert(uint8_t adc_id, uint32_t data_out, uint8_t channel_id, uint8_t resolusion)
{
    uint32_t read_data = 0;
    uint8_t status = ADC_SUCCESS;

    assert_param(IS_ADC_ALL_PERIPH(adc_id));
    assert_param(IS_ADC_CHANNEL(channel_id));
    assert_param(IS_ADC_RESOLUTION(resolusion));

    adc_power_up(adc_id);
    adc_set_clk_div(ADC_DIV_2);
    adc_config_scan_mode(adc_id, ADC_INDEP, ADC_NOSCAN, ADC_SINGLE_CONVERT, ADC_NOSPACE_MODE, resolusion);
    adc_config_channel(adc_id, 0, channel_id);
    adc_set_sample_time(adc_id, 3);
    adc_set_inject_data(adc_id, ADC_REPLACE_DOUT, data_out);
    adc_config_trigger(adc_id, ADC_TRIGER_SOFT, ADC_EVNET_ID_0);

    delay_1ms(1);

    read_data = adc_read_data(adc_id);

    if (read_data != (data_out & 0xfff)) {
        status++;
        printf("err read data:0x%x, write data:0x%x ", read_data, (data_out & 0xfff));
        printf(" reg_in: %#x ", ADC_REG(ADC_REG_CFGDATA(adc_id)) >> 1);
        printf(" reg_out: %#x\n", ADC_REG(ADC_REG_DR(adc_id)));
    } else {
        printf("read data:0x%0x,write data:0x%0x \r\n", read_data, (data_out & 0xfff));
    }
    adc_clear_isr_flag(adc_id);
    adc_power_down(adc_id);

    return status;
}
