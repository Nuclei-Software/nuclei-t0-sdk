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
 * @brief BASIC_TIMER0 autubuff test case
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "t0_sdk_hal.h"

#define BASIC_TIMER_SRC_ADDR_BASE (0xf88000000 + 65536 - 0x200)
#define BASIC_TIMER_DST_ADDR_BASE (0xf88000000 + 65536 - 0x100)

#define BASIC_TIMER_BUFFER_SIZE (2)
/** Reload values transferred to the timer by DMA. */
uint32_t g_basic_timer_buffer[BASIC_TIMER_BUFFER_SIZE] = {400, 800};

/** Cleared after the third update interrupt disables the timer. */
uint8_t g_basic_timer_pending = 1;

/**
 * @brief Handle the BASIC_TIMER0 update interrupt.
 */
void BASIC_TIMER0_IRQHandler(void)
{
    static uint8_t s_basic_timer_interrupt_count = 0;
    if (SET == btimer_interrupt_flag_get(BASIC_TIMER0, BASIC_TIMER_DIER_UIE)) {
        /* Clear the timer update interrupt flag. */
        btimer_interrupt_flag_clear(BASIC_TIMER0, BASIC_TIMER_DIER_UIE);
        s_basic_timer_interrupt_count++;
        if (3 <= s_basic_timer_interrupt_count) {
            g_basic_timer_pending = 0;
            btimer_disable(BASIC_TIMER0);
        }
    }
}


/**
 * @brief Run the BASIC_TIMER0 autubuff test case
 *
 * @note Reports the test result and remains in an infinite loop.
 */
int main(void)
{
#ifdef MISC_HAS_BASIC_TIMER0_HAS_CLK
    basic_timer0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_BASIC_TIMER0_RST
    basic_timer0_set_rst(DISABLE);
    basic_timer0_set_rst(ENABLE);
#endif
#ifdef MISC_HAS_HSM_UDMA_HAS_CLK
    hsm_udma_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_HSM_UDMA_RST
    hsm_udma_set_rst(DISABLE);
    hsm_udma_set_rst(ENABLE);
#endif
    basic_timer0_clk_div(100);
    uint8_t *dst_base_addr = (uint8_t *)(BASIC_TIMER_DST_ADDR_BASE);
    uint8_t *src_base_addr = (uint8_t *)(BASIC_TIMER_SRC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, BASIC_TIMER_BUFFER_SIZE * 4);
    memcpy((uint8_t *)src_base_addr, (uint8_t *)g_basic_timer_buffer, BASIC_TIMER_BUFFER_SIZE * 4);

    /* Global interrupt enable */
    __enable_irq();
    /* register interrupt BASIC_TIMER0_IRQn */
    ECLIC_Register_IRQ(BASIC_TIMER0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0,
                       BASIC_TIMER0_IRQHandler);
    UDMA_PAM2MTypeDef dma_config = {0};
    dma_config.UDMA_TransEn = PA2M_TRANS_ENABLE;
    dma_config.UDMA_DstBaseAddr = CAL_ADDR_LO(BASIC_TIMER0_BASE + 0x2C);
    dma_config.UDMA_SrcBaseAddr = CAL_ADDR_LO((src_base_addr));

    dma_config.UDMA_DstBaseAddr_H = 0x00;
    dma_config.UDMA_SrcBaseAddr_H = 0x00;

    dma_config.UDMA_BufferSize = (BASIC_TIMER_BUFFER_SIZE * 4);
    dma_config.UDMA_DstInc = PA2M_MDNA_DISABLE;
    dma_config.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    dma_config.UDMA_Width = PA2M_MDWIDTH_32BIT;
    dma_config.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    dma_config.UDMA_PER_SEL = UDMA_SEL_BASIC_TIMER0_I;
    udma_pam2m_init(BASIC_TIMER0_I_DMA_CH, &dma_config);

    /* Configure the update period using the prescaler and reload values below.
     * Simulation uses a zero prescaler; hardware uses the test-specific prescaler.
     */
    Basic_TIMER_Init_TypeDef timer_config;
    /* Initialize the timer configuration with driver defaults. */
    btimer_struct_para_init(&timer_config);
    btimer_auto_reload_shadow_enable(BASIC_TIMER0);
/* BASIC_TIMER0 configuration */
#ifdef CFG_SIMULATION
    timer_config.prescaler = 0;
#else
    timer_config.prescaler = 2000;
#endif
    timer_config.period = 0x100;
    btimer_init(BASIC_TIMER0, &timer_config);
    btimer_ug(BASIC_TIMER0);
    btimer_interrupt_flag_clear(BASIC_TIMER0, BASIC_TIMER_SR_EVT_STATUS);
    btimer_dma_enable(BASIC_TIMER0, BASIC_TIMER_DIER_UDE);
    btimer_interrupt_enable(BASIC_TIMER0, BASIC_TIMER_DIER_UIE);
    btimer_enable(BASIC_TIMER0);

    while (g_basic_timer_pending) {
    };
    simulation_pass();
    
    while (1) {
    }
}
