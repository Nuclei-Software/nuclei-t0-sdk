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
 * @file     t0_rtc.c
 * @brief    This file provides all the RTC firmware functions
 */

#include "t0_rtc.h"

/* RTC register high / low bits mask */
#define RTC_HIGH_BITS_MASK         ((uint32_t)0xFFFFFFFFU)  /* RTC high bits mask */
#define RTC_LOW_BITS_MASK          ((uint32_t)0xFFFFFFFFU)  /* RTC low bits mask */

/* RTC register high bits offset */
#define RTC_HIGH_BITS_OFFSET       ((uint32_t)32U)

/* RTC smooth calibration inner definitions */
#define RTC_CAL_NUM_MAX            ((uint32_t)0x1FFU)      /* CAL_NUM is 9 bits wide */
#define RTC_CAL_CYCLES_32S         ((uint32_t)(1UL << 20)) /* 2^20 rtc_clk cycles = 32s @32768Hz */
#define RTC_CAL_CYCLES_16S         ((uint32_t)(1UL << 19)) /* 2^19 rtc_clk cycles = 16s @32768Hz */
#define RTC_CAL_CYCLES_8S          ((uint32_t)(1UL << 18)) /* 2^18 rtc_clk cycles = 8s @32768Hz */

/**
 * @brief  Wait RTC last write operation finished
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_lw_off_wait(RTC_TypeDef *rtc)
{
    /* loop until LWOFF flag is set */
    while (RESET == (rtc->CRL & RTC_CRL_RTOFF)) {}
}

/**
 * @brief  Enter RTC configuration mode
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_config_mode_enter(RTC_TypeDef *rtc)
{
    rtc->CRL |= RTC_CRL_CNF;
    rtc_lw_off_wait(rtc);
}

/**
 * @brief  Exit RTC configuration mode
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_config_mode_exit(RTC_TypeDef *rtc)
{
    rtc->CRL &= ~RTC_CRL_CNF;
    rtc_lw_off_wait(rtc);
}

/**
 * @brief  Set RTC counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  cnt set the value of counter register,range from
 *         0 to 2^64-1
 */
void rtc_counter_set(RTC_TypeDef *rtc, uint64_t cnt)
{
    rtc_config_mode_enter(rtc);
    /* set the RTC counter high bits */
    rtc->CNTH = cnt >> 32;
    rtc_lw_off_wait(rtc);
    /* set the RTC counter low bits */
    rtc->CNTL = cnt;
    rtc_lw_off_wait(rtc);
    rtc_config_mode_exit(rtc);
}

/**
 * @brief  Set RTC prescaler value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  prl set the value of prescaler register,range from
 *         0 to 2^20-1
 */
void rtc_prescaler_set(RTC_TypeDef *rtc, uint32_t prl)
{
    rtc_config_mode_enter(rtc);
    /* set the RTC prescaler */
    rtc->PRL = (prl & RTC_PRL_CLK_MASK);
    rtc_lw_off_wait(rtc);
    rtc_config_mode_exit(rtc);
}

/**
 * @brief  Set RTC alarm value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  alarm set the value of alarm register,range from
 *         0 to 2^64-1
 */
void rtc_alarm_set(RTC_TypeDef *rtc, uint64_t alarm)
{
    rtc_config_mode_enter(rtc);
    /* set the alarm high bits */
    rtc->ALRH = alarm >> 32;
    rtc_lw_off_wait(rtc);
    /* set the alarm low bits */
    rtc->ALRL = alarm;
    rtc_lw_off_wait(rtc);
    rtc_config_mode_exit(rtc);
}

/**
 * @brief  Get RTC counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 *
 * @return RTC counter value
 */
uint64_t rtc_counter_get(RTC_TypeDef *rtc)
{
    uint64_t counter = rtc->CNTH;
    counter <<= 32;
    counter |= rtc->CNTL;
    return counter;
}

/**
 * @brief  Get RTC prescaler counter value
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 *
 * @return RTC prescaler counter value
 */
uint32_t rtc_divider_get(RTC_TypeDef *rtc)
{
    uint32_t temp = 0x00U;
    temp = rtc->DIV;
    return temp;
}

/**
 * @brief  Get RTC flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_FLAG_SECOND: second interrupt flag
 *     - RTC_FLAG_ALARM: alarm interrupt flag
 *     - RTC_FLAG_OVERFLOW: overflow interrupt flag
 *     - RTC_FLAG_CNF: configuration flag
 *     - RTC_FLAG_RTOFF: RTC operation OFF (icb_clk -> rtc_clk done) flag
 *
 * @return SET or RESET
 */
FlagStatus rtc_flag_get(RTC_TypeDef *rtc, uint32_t flag)
{
    if (RESET != (rtc->CRL & flag)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Clear RTC flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_FLAG_SECOND: second interrupt flag
 *     - RTC_FLAG_ALARM: alarm interrupt flag
 *     - RTC_FLAG_OVERFLOW: overflow interrupt flag
 *     - RTC_FLAG_CNF: configuration flag
 *     - RTC_FLAG_RTOFF: RTC operation OFF (icb_clk -> rtc_clk done) flag
 */
void rtc_flag_clear(RTC_TypeDef *rtc, uint32_t flag)
{
    /* clear RTC flag */
    rtc->CRL &= ~flag;
}

/**
 * @brief  Get RTC interrupt flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_CRL_SECF: second interrupt flag
 *     - RTC_CRL_ALRF: alarm interrupt flag
 *     - RTC_CRL_OWF: overflow interrupt flag
 *
 * @return SET or RESET
 */
FlagStatus rtc_interrupt_flag_get(RTC_TypeDef *rtc, uint32_t flag)
{
    if (RESET != (rtc->CRL & flag)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Clear RTC interrupt flag status
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  flag specify which flag status to get
 *     only one parameter can be selected which is shown as below:
 *     - RTC_CRL_SECF: second interrupt flag
 *     - RTC_CRL_ALRF: alarm interrupt flag
 *     - RTC_CRL_OWF: overflow interrupt flag
 */
void rtc_interrupt_flag_clear(RTC_TypeDef *rtc, uint32_t flag)
{
    /* clear RTC flag */
    rtc->CRL &= ~flag;
}

/**
 * @brief  Enable RTC interrupt
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  interrupt which interrupt want to enable
 *     - RTC_CRH_SECIE: second interrupt Enable
 *     - RTC_CRH_ALRIE: alarm interrupt Enable
 *     - RTC_CRH_OWIE: overflow interrupt Enable
 */
void rtc_interrupt_enable(RTC_TypeDef *rtc, uint32_t interrupt)
{
    rtc->CRH |= interrupt;
}

/**
 * @brief  Disable RTC Interrupt
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  interrupt which interrupt want to disable
 *     - RTC_CRH_SECIE: second interrupt Enable
 *     - RTC_CRH_ALRIE: alarm interrupt Enable
 *     - RTC_CRH_OWIE: overflow interrupt Enable
 */
void rtc_interrupt_disable(RTC_TypeDef *rtc, uint32_t interrupt)
{
    rtc->CRH &= ~interrupt;
}

/**
 * @brief  Get rtc_clk cycles number of one calibration cycle
 *
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 *
 * @return rtc_clk cycles number of the calibration cycle
 */
static uint32_t rtc_calibration_window_cycles(uint32_t window)
{
    if (0U != (window & RTC_CALR_CALW8)) {
        return RTC_CAL_CYCLES_8S;
    }
    if (0U != (window & RTC_CALR_CALW16)) {
        return RTC_CAL_CYCLES_16S;
    }
    return RTC_CAL_CYCLES_32S;
}

/* The ip latches RTC_CALR together with RTC_CRH.CALIBRATION, inside ONE
   configuration mode transaction, and the enable bit must be written before
   CALR. Writing CALR in the configuration mode and then setting CALIBRATION
   outside of it(the order of rtc_calibration_config() followed by
   rtc_calibration_enable() as it was implemented before) leaves the calibration
   inert: RTC_CALR still reads back the written value but the time base is not
   corrected at all. So the last written value is kept here and is written again
   together with the enable bit. */
static RTC_TypeDef *s_rtc_cal_inst = 0;
static uint32_t     s_rtc_cal_value = 0U;

/**
 * @brief  RTC smooth digital calibration config
 *
 * During each calibration cycle (default 32s, i.e. 2^20 rtc_clk cycles), cal_num rtc_clk
 * cycles are evenly inserted or masked, so the average rtc_clk frequency is corrected by
 * cal_num / calibration_cycles.
 *
 * The value is latched together with the enable bit, so this function may be
 * called before or after rtc_calibration_enable(ENABLE).
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  cal_num number of rtc_clk cycles inserted/masked per calibration cycle(0 ~ RTC_CAL_NUM_MAX)
 * @param  cal_dir RTC_CALR_CAL_DIR_INSERT (speed up) or RTC_CALR_CAL_DIR_MASK (slow down)
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 */
void rtc_calibration_config(RTC_TypeDef *rtc, uint32_t cal_num, uint32_t cal_dir, uint32_t window)
{
    uint32_t temp = 0;
    uint32_t enable;

    if (cal_num > RTC_CAL_NUM_MAX) {
        cal_num = RTC_CAL_NUM_MAX;
    }

    temp |= RTC_CALR_CAL_NUM(cal_num);
    temp |= (RTC_CALR_CAL_DIR_MASK == cal_dir) ? RTC_CALR_CAL_DIR_MASK : RTC_CALR_CAL_DIR_INSERT;
    temp |= (window & (RTC_CALR_CALW8 | RTC_CALR_CALW16));

    s_rtc_cal_inst = rtc;
    s_rtc_cal_value = temp;

    /* keep the enable bit in the same transaction: when the calibration is already
       running, a new value is only latched together with it */
    enable = (0U != (rtc->CRH & RTC_CRH_CALIBRATION)) ? 1U : 0U;

    rtc_config_mode_enter(rtc);
    if (0U != enable) {
        rtc->CRH |= RTC_CRH_CALIBRATION;
    }
    rtc->CALR = temp;
    rtc_lw_off_wait(rtc);
    rtc_config_mode_exit(rtc);
}

/**
 * @brief  Enable or disable the RTC smooth digital calibration
 *
 * The enable bit is written inside the configuration mode, and the last value
 * written by rtc_calibration_config() is written again in the same transaction,
 * because this is the only way the ip latches the calibration.
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  enable ENABLE or DISABLE
 */
void rtc_calibration_enable(RTC_TypeDef *rtc, uint32_t enable)
{
    rtc_config_mode_enter(rtc);

    if (ENABLE == enable) {
        rtc->CRH |= RTC_CRH_CALIBRATION;
        if (s_rtc_cal_inst == rtc) {
            rtc->CALR = s_rtc_cal_value;
        }
    } else {
        rtc->CRH &= ~RTC_CRH_CALIBRATION;
    }

    rtc_lw_off_wait(rtc);
    rtc_config_mode_exit(rtc);
}

/**
 * @brief  Convert frequency error(ppm) to cal_num
 *
 * @param  ppm frequency error, positive means the RTC is too fast
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 *
 * @return cal_num (0 ~ RTC_CAL_NUM_MAX)
 */
uint32_t rtc_calibration_ppm_to_num(int32_t ppm, uint32_t window)
{
    uint32_t cycles = rtc_calibration_window_cycles(window);
    uint32_t abs_ppm;
    uint64_t cal_num;

    if (ppm < 0) {
        abs_ppm = (uint32_t)(-ppm);
    } else {
        abs_ppm = (uint32_t)ppm;
    }

    cal_num = ((uint64_t)abs_ppm * cycles + 500000ULL) / 1000000ULL;
    if (cal_num > RTC_CAL_NUM_MAX) {
        cal_num = RTC_CAL_NUM_MAX;
    }

    return (uint32_t)cal_num;
}

/**
 * @brief  Convert cal_num to frequency error(ppm)
 *
 * @param  cal_num number of rtc_clk cycles inserted/masked per calibration cycle
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 *
 * @return frequency correction in ppm
 */
int32_t rtc_calibration_num_to_ppm(uint32_t cal_num, uint32_t window)
{
    uint32_t cycles = rtc_calibration_window_cycles(window);

    if (cal_num > RTC_CAL_NUM_MAX) {
        cal_num = RTC_CAL_NUM_MAX;
    }

    return (int32_t)(((uint64_t)cal_num * 1000000ULL) / (uint64_t)cycles);
}

/* The t0 ip(RTC version 0x00010300) speeds the rtc up when RTC_CALR.CAL_DIR is
   set, i.e. the opposite of the v1.3.0 manual and of the RTC_CALR_CAL_DIR_*
   macro names(0 = insert/speed up, 1 = mask/slow down).
   Only this ppm level api is corrected, rtc_calibration_config() stays bit
   faithful so that a register dump can still be compared with the manual.
   Set it to 0 when the polarity of the ip is fixed. */
#define RTC_CAL_DIR_POLARITY_INVERTED   1U

/**
 * @brief  Config RTC calibration by frequency error(ppm)
 *
 * The direction is chosen so that the rtc is really corrected on this ip, see
 * RTC_CAL_DIR_POLARITY_INVERTED. rtc_calibration_enable(ENABLE) is still needed
 * to start the calibration.
 *
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  ppm frequency error, positive means the RTC is too fast(mask rtc_clk),
 *            negative means the RTC is too slow(insert rtc_clk)
 * @param  window calibration cycle select: 0(32s) / RTC_CALR_CALW16(16s) / RTC_CALR_CALW8(8s)
 */
void rtc_calibration_ppm_config(RTC_TypeDef *rtc, int32_t ppm, uint32_t window)
{
#if RTC_CAL_DIR_POLARITY_INVERTED
    /* CAL_DIR set = faster, so a too fast rtc(ppm > 0) needs CAL_DIR = 0 */
    uint32_t cal_dir = (ppm >= 0) ? RTC_CALR_CAL_DIR_INSERT : RTC_CALR_CAL_DIR_MASK;
#else
    /* per manual: CAL_DIR set = mask = slower, so a too fast rtc needs it set */
    uint32_t cal_dir = (ppm >= 0) ? RTC_CALR_CAL_DIR_MASK : RTC_CALR_CAL_DIR_INSERT;
#endif

    rtc_calibration_config(rtc, rtc_calibration_ppm_to_num(ppm, window), cal_dir, window);
}

/**
 * @brief  Write the timestamp control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TS_CR
 */
void rtc_timestamp_control_set(RTC_TypeDef *rtc, uint32_t value)
{
    rtc->TS_CR = value;
}

/**
 * @brief  Enable the timestamp capture on the timestamp pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_pad_config(RTC_TypeDef *rtc)
{
    rtc->TS_CR = RTC_TS_CR_TSE | RTC_TS_CR_TSIE;
}

/**
 * @brief  Enable the timestamp capture on a tamper event
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_tamper_config(RTC_TypeDef *rtc)
{
    rtc->TS_CR = RTC_TS_CR_TSEDGE | RTC_TS_CR_TSIE | RTC_TS_CR_TAMPTS;
}

/**
 * @brief  Get the timestamp status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SR register
 */
uint32_t rtc_timestamp_status_get(RTC_TypeDef *rtc)
{
    return rtc->TS_SR;
}

/**
 * @brief  Clear the timestamp status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_timestamp_status_clear(RTC_TypeDef *rtc)
{
    rtc->TS_SR = 0U;
}

/**
 * @brief  Get the high 32 bits of the timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SEC_H register
 */
uint32_t rtc_timestamp_seconds_high_get(RTC_TypeDef *rtc)
{
    return rtc->TS_SEC_H;
}

/**
 * @brief  Get the low 32 bits of the timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TS_SEC_L register
 */
uint32_t rtc_timestamp_seconds_low_get(RTC_TypeDef *rtc)
{
    return rtc->TS_SEC_L;
}

/**
 * @brief  Get the 64-bit timestamp second value
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Timestamp of the last capture, in seconds
 */
uint64_t rtc_timestamp_seconds_get(RTC_TypeDef *rtc)
{
    uint64_t seconds = rtc_timestamp_seconds_high_get(rtc);
    seconds <<= RTC_HIGH_BITS_OFFSET;
    seconds |= rtc_timestamp_seconds_low_get(rtc);
    return seconds;
}

/**
 * @brief  Write the tamper control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TAMP_CR
 */
void rtc_tamper_control_set(RTC_TypeDef *rtc, uint32_t value)
{
    rtc->TAMP_CR = value;
}

/**
 * @brief  Configure the tampers in active mode on the tamper pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_active_pad_config(RTC_TypeDef *rtc)
{
    rtc->TAMP_CR = RTC_TAMP_CR_TAMP0_EN | RTC_TAMP_CR_TAMP0_IE | RTC_TAMP_CR_TAMP0_MODE;
}

/**
 * @brief  Configure the tampers in passive mode on the tamper pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_passive_pad_config(RTC_TypeDef *rtc)
{
    rtc->TAMP_CR = RTC_TAMP_CR_TAMP0_EN | RTC_TAMP_CR_TAMP0_IE;
}

/**
 * @brief  Enable the tamper channel 1
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_channel1_config(RTC_TypeDef *rtc)
{
    rtc->TAMP_CR = RTC_TAMP_CR_TAMP1_EN | RTC_TAMP_CR_TAMP1_IE;
}

/**
 * @brief  Write the tamper filter control register
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @param  value value written to TAMP_FLTCR
 */
void rtc_tamper_filter_config(RTC_TypeDef *rtc, uint32_t value)
{
    rtc->TAMP_FLTCR = value;
}

/**
 * @brief  Configure the tamper filter for an active rising edge
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_filter_active_rising_config(RTC_TypeDef *rtc)
{
    rtc->TAMP_FLTCR = RTC_TAMP_FLTCR_TAMP_FLTEN | RTC_TAMP_FLTCR_TAMP1_TRG;
}

/**
 * @brief  Configure the tamper filter for a passive pad
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_filter_passive_config(RTC_TypeDef *rtc)
{
    rtc->TAMP_FLTCR = RTC_TAMP_FLTCR_TAMP_FLTEN |
                        RTC_TAMP_FLTCR_TAMP_FREQ(7U) |
                        RTC_TAMP_FLTCR_TAMP_FLT(0U) |
                        RTC_TAMP_FLTCR_TAMP0_TRG;
}

/**
 * @brief  Get the tamper status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 * @return Content of the TAMP_SR register
 */
uint32_t rtc_tamper_status_get(RTC_TypeDef *rtc)
{
    return rtc->TAMP_SR;
}

/**
 * @brief  Clear the tamper status
 * @param  rtc pointer to the RTC peripheral, e.g. RTC0
 */
void rtc_tamper_status_clear(RTC_TypeDef *rtc)
{
    rtc->TAMP_SR = 0U;
}
