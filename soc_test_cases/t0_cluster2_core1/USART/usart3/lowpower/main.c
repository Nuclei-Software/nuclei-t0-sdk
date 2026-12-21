/**
 * @file main.c
 * @brief USART lowpower test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     20

uint16_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x102, 0x11, 0x22, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17};
uint16_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint16_t g_usart3_receive_buffer[USART_ARR_SIZE] = {};
uint16_t g_usart4_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
uint32_t g_usart_baudrateval = 0;
uint32_t g_usart_status = 1;

/**
 * @brief Handle the USART4 interrupt for the test.
 */
void usart4_irq_handler(void)
{
    if (usart_read_low_power_flag(USART4) == USART_ADVANCED_STATUS_WFLF) {
        usart_it_config(USART4, USART_INT_EN_WFLF_IRQ_EN, DISABLE);
        g_usart_status = 0;
    }
}

/**
 * @brief Run the lowpower test.
 */
void main(void)
{
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
#ifdef MISC_HAS_USART3_HAS_CLK
    usart3_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_USART3_RST
    usart3_set_rst(DISABLE);
    usart3_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_USART4_HAS_CLK
    usart4_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_USART4_RST
    usart4_set_rst(DISABLE);
    usart4_set_rst(ENABLE);
#endif

    board_usart3_usart4_init();

    __enable_irq();
    ECLIC_Register_IRQ(USART4_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, usart4_irq_handler);
    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    /* USART_InitStruct members default value */
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_9;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init(USART3, &usart_init_t);
    usart_low_power_mode_en(USART4, ENABLE);
    usart_low_power_wake_up_mode_config(USART4, USART_ADVANCED_SETUP_WLFS_ADDRESS);
    usart_set_rx_address(USART4, USART_ADVANCED_SETUP_ADD7_7_BIT, 0x02);

    usart_init(USART4, &usart_init_t);
    usart_it_config(USART4, USART_INT_EN_WFLF_IRQ_EN, ENABLE);
    int i = 0, j = 0, state0 = 0, state1 = 0;
    /* cleanUSART4 FIFO */
    usart_clean_fifo_rx(USART4);

    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }
    for (uint16_t i = 0; i < 10; i++) {
        usart_send9_bit(USART3, g_usart3_send_buffer[i]);
    }
    while (g_usart_status) {
    };

    if ((USART_ADVANCED_STATUS_WFLF == usart_read_low_power_flag(USART4))) {
        if (usart_receive9_bit(USART4) == 0x102) {
            if (usart_receive9_bit(USART4) == 0x11) {
                if (usart_receive9_bit(USART4) == 0x22) {
                    simulation_pass();
                } else {
                    simulation_fail();
                }
            } else {
                simulation_fail();
            }
        } else {
            simulation_fail();
        }

    } else {
        simulation_fail();
    }

    while (1) {
    }
}
