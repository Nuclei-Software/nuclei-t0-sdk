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
 * @brief    DAC channel output dma timer mode demo
 *
 * Advanced timer 0 trgo triggers both channels, udma0 ch2 moves the 64-word dual
 * channel wave data to the dual 12-bit right aligned holding register circularly.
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

uint32_t g_dac_wave_buff[64];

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
 * @brief  Configure advanced timer 0 to generate the DAC trigger
 */
void adv_timer_config(void)
{
    /* -----------------------------------------------------------------------
    ADVANCED_TIMER0 configuration: generate 3 PWM signals with 3 different duty cycles:
    ADVANCED_TIMER0CLK = SystemCoreClock / 8 = 1MHz

    ADVANCED_TIMER0 channel1 duty cycle = (4000/ 16000)* 100  = 25%
    ADVANCED_TIMER0 channel2 duty cycle = (8000/ 16000)* 100  = 50%
    ADVANCED_TIMER0 channel3 duty cycle = (12000/ 16000)* 100 = 75%
    ----------------------------------------------------------------------- */
    TIMER_Output_TypeDef timer_ocinitpara = {0};
    TIMER_Init_TypeDef timer_initpara = {0};

    /* initialize TIMER init parameter struct */
    atimer_struct_para_init(&timer_initpara);
    /* ADVANCED_TIMER0 configuration */
    timer_initpara.prescaler = 0;
    timer_initpara.alignedmode = ADV_TIMER_TIM_CR1_CMS_EDGE_ALIGNED;
    timer_initpara.counterdirection = ADV_TIMER_TIM_CR1_DIR_DISABLE;
    timer_initpara.period = 1;
    timer_initpara.clockdivision = ADV_TIMER_TIM_CR1_CKD_CKD1;
    timer_initpara.repetitioncounter = 0;
    atimer_init(ADVANCED_TIMER0, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    atimer_channel_output_struct_para_init(&timer_ocinitpara);
    /* CH0, CH1 and CH2 configuration in PWM mode */
    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC1E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC1NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC1P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC1NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS1_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS1N_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER0, TIMER_CH_1, &timer_ocinitpara);

    timer_ocinitpara.outputstate = ADV_TIMER_TIM_CCER_CC2E_ENABLE;
    timer_ocinitpara.outputnstate = ADV_TIMER_TIM_CCER_CC2NE_DISABLE;
    timer_ocinitpara.ocpolarity = ADV_TIMER_TIM_CCER_CC2P_DISABLE;
    timer_ocinitpara.ocnpolarity = ADV_TIMER_TIM_CCER_CC2NP_HIGH;
    timer_ocinitpara.ocidlestate = ADV_TIMER_TIM_CR2_OIS2_DISABLE;
    timer_ocinitpara.ocnidlestate = ADV_TIMER_TIM_CR2_OIS2N_DISABLE;
    atimer_channel_output_config(ADVANCED_TIMER0, TIMER_CH_2, &timer_ocinitpara);

    atimer_input_trigger_source_select(ADVANCED_TIMER0, ADV_TIMER_TIM_SMCR_TS_TI1FP1);
    atimer_slave_mode_select(ADVANCED_TIMER0, ADV_TIMER_TIM_SMCR_SMS_TRIGGER);
    atimer_master_slave_mode_config(ADVANCED_TIMER0, ADV_TIMER_TIM_SMCR_MSM_ENABLE);
    atimer_repetition_value_config(ADVANCED_TIMER0, ADV_TIMER_TIM_RCR_REP(5));
    atimer_master_output_trigger_source_select(ADVANCED_TIMER0, ADV_TIMER_TIM_CR2_MMS_TRIGGER_OUTPUT);

    /* ADVANCED_TIMER0 primary output function enable */
    atimer_primary_output_config(ADVANCED_TIMER0, ENABLE);
    /* auto-reload preload enable */
    atimer_auto_reload_shadow_enable(ADVANCED_TIMER0);
    /* ADVANCED_TIMER0 enable */
    atimer_enable(ADVANCED_TIMER0);
}

/**
 * @brief  Configure UDMA channel moving the dual channel wave data to DHR12RD
 */
void udma_config(void)
{
    udma_pa2m_it_config(DAC_CH1_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    UDMA_PAM2MTypeDef udma_pam2m_struct_ch1 = {0};
    udma_pam2m_struct_ch1.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct_ch1.UDMA_SrcBaseAddr = CAL_ADDR_LO(g_dac_wave_buff);
    udma_pam2m_struct_ch1.UDMA_DstBaseAddr = CAL_ADDR_LO(DAC_BASE + ADDR_DAC_DHR12RD);

    udma_pam2m_struct_ch1.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(g_dac_wave_buff);
    udma_pam2m_struct_ch1.UDMA_DstBaseAddr_H = CAL_ADDR_HI(DAC_BASE + ADDR_DAC_DHR12RD);

    udma_pam2m_struct_ch1.UDMA_BufferSize = (64 * 4);
    udma_pam2m_struct_ch1.UDMA_DstInc = PA2M_MDNA_DISABLE;
    udma_pam2m_struct_ch1.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    udma_pam2m_struct_ch1.UDMA_Width = PA2M_MDWIDTH_32BIT;
    udma_pam2m_struct_ch1.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    udma_pam2m_struct_ch1.UDMA_PER_SEL = UDMA_SEL_DAC_CH1_DMA;
    udma_pam2m_init(DAC_CH1_DMA_DMA_CH, &udma_pam2m_struct_ch1);
}

/**
 * @brief  Run the DAC channel output dma timer mode demo
 * @return never returns
 */
int main(void)
{
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    /* advanced timer0 enable */
#ifdef MISC_HAS_ADVANCED_TIMER0_HAS_CLK
    advanced_timer0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ADVANCED_TIMER0_RST
    advanced_timer0_set_rst(DISABLE);
    advanced_timer0_set_rst(ENABLE);
#endif
    advanced_timer0_clk_div(9);

    dac_clk_div(0);

    /* dac enable */
#ifdef MISC_HAS_DAC_HAS_CLK
    dac_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_DAC_RST
    dac_set_rst(DISABLE);
    dac_set_rst(ENABLE);
#endif

    /* udma enable */
    acc_udma0_clk_en(ENABLE);
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);

    acc_udma0_clk_div(0);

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
    for (int i = 0; i < 64; i++) {
        g_dac_wave_buff[i] = g_dac_wave_buff1[i] | (g_dac_wave_buff2[i] << 16);
    }

    udma_config();

    dac_set_trigger_source(DAC_TIM1_TRGO);
    dac_set_wave(DAC_WAVE_ENABLE, DAC_NO_WAVE, 0x0);

    dac_dma_enable();

    /* both channels output buffer mode */
    dac_config_mode(2, 2);

    dac_channel_enable();

    /* adv timer config */
    adv_timer_config();

    while (1) {};
}
