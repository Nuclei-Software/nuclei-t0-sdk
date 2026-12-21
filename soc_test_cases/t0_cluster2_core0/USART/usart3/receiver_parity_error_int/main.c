/**
 * @file main.c
 * @brief USART receiver parity error int test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
uint8_t g_usart_err_count = 0;
uint8_t g_usart_state = 0;

/**
 * @brief Handle the USART4 interrupt for the test.
 */
void usart4_irq_handler(void)
{
    if (usart_get_it_status(USART4, USART_STATUS_RX_ERROR_PARITY) != 0) {
        g_usart_err_count++;
        usart_clear_it_status(USART4, USART_STATUS_RX_ERROR_PARITY);
    }
}

/* USART PAD CONFIG */

/**
 * @brief Run the receiver parity error int test.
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
    ECLIC_Register_IRQ(USART4_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_POSTIVE_EDGE_TRIGGER, 1, 1, usart4_irq_handler);

    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    /* USART3 parity even config */
    usart_init_t.USART_Parity = (USART_SETUP_PARITY_EN | USART_SETUP_PARITY_SEL_DISABLE);
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init(USART3, &usart_init_t);
    /* USART4 parity odd config */
    usart_init_t.USART_Parity = (USART_SETUP_PARITY_EN | USART_SETUP_PARITY_SEL);
    usart_init(USART4, &usart_init_t);
    /* USART4 parity irq enable */
    usart_it_config(USART4, USART_INT_EN_PARITY_IRQ_EN, ENABLE);

    for (uint8_t i = 0; i < USART_ARR_SIZE; i++) {
        usart_send_data(USART3, g_usart3_send_buffer[i]);
    }
    while (g_usart_err_count < USART_ARR_SIZE) {
    }
    if (g_usart_err_count == USART_ARR_SIZE) {
        g_usart_state = 1;
    }
    /* USART4 parity irq disable */
    usart_it_config(USART4, USART_INT_EN_PARITY_IRQ_EN, DISABLE);
    if (g_usart_state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
