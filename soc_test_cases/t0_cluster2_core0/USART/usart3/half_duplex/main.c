/**
 * @file main.c
 * @brief USART half duplex test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart3_receive_buffer[USART_ARR_SIZE] = {};
uint8_t g_usart4_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};

/**
 * @brief Compare two buffers element by element.
 *
 * @param src Source buffer containing at least length elements.
 * @param dst Comparison buffer containing at least length elements.
 * @param length Number of buffer elements to compare; zero compares no elements.
 *
 * @return SUCCESS if all compared elements match; ERROR on the first mismatch.
 */
ErrStatus usart_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/* USART PAD CONFIG */

/**
 * @brief Run the half duplex test.
 *
 * @return This test does not return.
 */
int main(void)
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

    board_usart3_usart4_init_v2();

    /* USART half duplex mode enable */
    usart_simplex_config(USART3, ENABLE);
    usart_simplex_config(USART4, ENABLE);
    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    /* USART3 tx enable rx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    usart_init(USART3, &usart_init_t);
    /* USART4 tx disable rx enable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init(USART4, &usart_init_t);
    int i = 0, j = 0, state0 = 0, state1 = 0;
    usart_clean_fifo_rx(USART4);
    usart_clean_fifo_tx(USART4);
    while (usart_get_txctrl_status(USART4, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }
    do {
        usart_send_data(USART3, g_usart3_send_buffer[i]);
        g_usart4_receive_buffer[i] = usart_receive_data(USART4);
    } while ((++i) < USART_ARR_SIZE);
    /* USART4 tx enable rx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    usart_init(USART4, &usart_init_t);
    /* USART3 rx enable tx disable */
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init(USART3, &usart_init_t);
    usart_clean_fifo_rx(USART3);
    usart_clean_fifo_tx(USART3);
    while (usart_get_txctrl_status(USART3, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART3, USART_RXCTRL_CLR)) {
    }
    do {
        usart_send_data(USART4, g_usart4_send_buffer[j]);
        g_usart3_receive_buffer[j] = usart_receive_data(USART3);
    } while ((++j) < USART_ARR_SIZE);
    /* compare receive data with send data */
    state0 = usart_memory_compare(g_usart3_send_buffer, g_usart4_receive_buffer, USART_ARR_SIZE);
    state1 = usart_memory_compare(g_usart3_receive_buffer, g_usart4_send_buffer, USART_ARR_SIZE);
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    usart_init(USART3, &usart_init_t);

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
