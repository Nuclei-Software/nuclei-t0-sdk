/**
 * @file main.c
 * @brief USART hw flow ctl test.
 */

#include <stdio.h>
#include <stdlib.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa};
uint8_t g_usart3_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {};
uint8_t g_usart4_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
int g_usart_send_i = 0, send_j = 0, state0 = 0, state1 = 0, rece_i = 0, rece_j = 0;

/**
 * @brief Handle the USART4 interrupt for the test.
 */
void usart4_irq_handler(void)
{
    if (usart_get_it_status(USART4, USART_STATUS_CTS_RISE_FLAG) == SET) {

        usart_clear_it_status(USART4, USART_STATUS_CTS_RISE_FLAG);
    } else if (usart_get_it_status(USART4, USART_STATUS_CTS_FALL_FLAG) == SET) {

        usart_clear_it_status(USART4, USART_STATUS_CTS_FALL_FLAG);
    }
}

/**
 * @brief Handle the USART3 interrupt for the test.
 */
void usart3_irq_handler(void)
{
    if (usart_get_it_status(USART3, USART_STATUS_CTS_RISE_FLAG) == SET) {

        usart_clear_it_status(USART3, USART_STATUS_CTS_RISE_FLAG);
    } else if (usart_get_it_status(USART3, USART_STATUS_CTS_FALL_FLAG) == SET) {

        usart_clear_it_status(USART3, USART_STATUS_CTS_FALL_FLAG);
    }
}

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
 * @brief Run the hw flow ctl test.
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

    board_usart3_usart4_init_v3();

    __enable_irq();
    ECLIC_Register_IRQ(USART4_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, usart4_irq_handler);
    ECLIC_Register_IRQ(USART3_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, usart3_irq_handler);
    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    /* USART hardwareflowcontrol rts cts config */
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_ENABLE | USART_SETUP_CTSE_ENABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init(USART3, &usart_init_t);
    usart_init(USART4, &usart_init_t);

    /* USART cts rise enable */
    usart_it_config(USART4, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), ENABLE);
    /* USART cts fall enable */
    usart_it_config(USART3, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), ENABLE);
    usart_clean_fifo_rx(USART3);
    usart_clean_fifo_tx(USART3);
    usart_clean_fifo_rx(USART4);
    usart_clean_fifo_tx(USART4);
    while (usart_get_txctrl_status(USART3, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART3, USART_RXCTRL_CLR)) {
    }
    while (usart_get_txctrl_status(USART4, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }
    do {
        usart_send_data(USART3, g_usart3_send_buffer[g_usart_send_i]);
        g_usart_send_i++;
    } while ((g_usart_send_i) < 10);
    do {
        usart_send_data(USART4, g_usart4_send_buffer[send_j]);
        send_j++;
    } while (send_j < 10);
    do {
        g_usart4_receive_buffer[rece_i] = usart_receive_data(USART4);
        g_usart3_receive_buffer[rece_j] = usart_receive_data(USART3);
        rece_j++;
        rece_i++;
    } while ((rece_i < USART_ARR_SIZE) && (rece_j < USART_ARR_SIZE));
    state0 = usart_memory_compare(g_usart3_send_buffer, g_usart4_receive_buffer, USART_ARR_SIZE);
    state1 = usart_memory_compare(g_usart3_receive_buffer, g_usart4_send_buffer, USART_ARR_SIZE);
    /* USART cts rise disable */
    usart_it_config(USART4, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), DISABLE);
    /* USART cts fall disable */
    usart_it_config(USART3, (USART_INT_EN_CTSIE_RISE_EN | USART_INT_EN_CTSIE_FALL_EN), DISABLE);
    usart_clean_fifo_rx(USART4);
    usart_clean_fifo_tx(USART4);
    usart_clean_fifo_rx(USART3);
    usart_clean_fifo_tx(USART3);
    while (usart_get_txctrl_status(USART3, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART3, USART_RXCTRL_CLR)) {
    }
    while (usart_get_txctrl_status(USART4, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init(USART3, &usart_init_t);
    usart_init(USART4, &usart_init_t);

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
