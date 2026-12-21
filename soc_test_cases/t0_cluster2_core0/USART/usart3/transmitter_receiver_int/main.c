/**
 * @file main.c
 * @brief USART transmitter receiver int test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     8

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart3_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart4_send_buffer[USART_ARR_SIZE] = {0x15, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18};
uint8_t g_usart3_send_n = 0, g_usart3_receive_n = 0, g_usart4_send_n = 0, g_usart4_receive_n = 0, g_usart_state0 = 0,
        g_usart_state1 = 0;

/**
 * @brief Compare two buffers element by element.
 *
 * @param src Source buffer containing at least length elements.
 * @param dst Comparison buffer containing at least length elements.
 * @param length Number of buffer elements to compare; zero compares no elements.
 *
 * @return SUCCESS if all compared elements match; ERROR on the first mismatch.
 */
ErrStatus usart_memory_compare(uint8_t *src, uint8_t *dst, uint8_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
 * @brief Handle the USART3 interrupt for the test.
 */
void usart3_irq_handler(void)
{
    if (usart_get_it_status(USART3, USART_STATUS_TXIP) == SET) {
        usart_send_data(USART3, g_usart3_send_buffer[g_usart3_send_n++]);
    }
    if (usart_get_it_status(USART3, USART_STATUS_RXIP) == SET) {
        g_usart3_receive_buffer[g_usart3_receive_n++] = usart_receive_data(USART3);
    }
    if (USART_ARR_SIZE == g_usart3_send_n) {
        usart_it_config(USART3, USART_INT_EN_TXIE, DISABLE);
    }
    if (USART_ARR_SIZE == g_usart3_receive_n) {
        usart_it_config(USART3, USART_INT_EN_RXIE, DISABLE);
    }
}

/**
 * @brief Handle the USART4 interrupt for the test.
 */
void usart4_irq_handler(void)
{
    if (usart_get_it_status(USART4, USART_STATUS_TXIP) == SET) {
        usart_send_data(USART4, g_usart4_send_buffer[g_usart4_send_n++]);
    }
    if (usart_get_it_status(USART4, USART_STATUS_RXIP) == SET) {
        g_usart4_receive_buffer[g_usart4_receive_n++] = usart_receive_data(USART4);
    }
    if (USART_ARR_SIZE == g_usart4_send_n) {
        usart_it_config(USART4, USART_INT_EN_TXIE, DISABLE);
    }
    if (USART_ARR_SIZE == g_usart4_receive_n) {
        usart_it_config(USART4, USART_INT_EN_RXIE, DISABLE);
    }
}

/* USART PAD CONFIG */

/**
 * @brief Run the transmitter receiver int test.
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
    ECLIC_Register_IRQ(USART3_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, usart3_irq_handler);
    ECLIC_Register_IRQ(USART4_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, usart4_irq_handler);
    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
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
    usart_init(USART4, &usart_init_t);

    /* USART set watermark and config tx/rx IE */
    usart_set_rx_water_mark(USART4, 0);
    usart_it_config(USART4, USART_INT_EN_RXIE, ENABLE);
    usart_set_tx_water_mark(USART3, 1);
    usart_it_config(USART3, USART_INT_EN_TXIE, ENABLE);
    usart_set_rx_water_mark(USART3, 0);
    usart_it_config(USART3, USART_INT_EN_RXIE, ENABLE);
    usart_set_tx_water_mark(USART4, 1);
    usart_it_config(USART4, USART_INT_EN_TXIE, ENABLE);

    while (g_usart3_receive_n < USART_ARR_SIZE) {
    }
    while (g_usart3_send_n < USART_ARR_SIZE) {
    }
    while (g_usart4_receive_n < USART_ARR_SIZE) {
    }
    while (g_usart4_send_n < USART_ARR_SIZE) {
    }

    g_usart_state0 = usart_memory_compare(g_usart3_send_buffer, g_usart4_receive_buffer, USART_ARR_SIZE);
    g_usart_state1 = usart_memory_compare(g_usart3_receive_buffer, g_usart4_send_buffer, USART_ARR_SIZE);
    if (g_usart_state0 & g_usart_state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
