/**
 * @file main.c
 * @brief USART autobaudrate test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart3_receive_buffer[USART_ARR_SIZE] = {};
uint8_t g_usart4_send_buffer[USART_ARR_SIZE] = {0x55, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
uint32_t g_usart_baudrateval = 0;

/**
 * @brief Wait for start-bit autobaud detection and read the detected baud rate.
 */
static void usart_autobaudrate_start_bit_method(void)
{
    uint8_t tmp[25];
    /* Loop until the end of Autobaudrate phase */
    while (usart_get_abr_status(USART3, USART_ADVANCED_STATUS_ABRF) == RESET) {
    }

    /* If AutoBaudBate error occurred */
    if (usart_get_abr_status(USART3, USART_ADVANCED_STATUS_ABRE) != RESET) {

    } else {

#ifdef USE_USART_V3_0_0
        USART_InitTypeDef usart_init_t = {0};
        usart_struct_init(&usart_init_t);
        g_usart_baudrateval = usart_init_t.USART_CLK_Feq / ((USART3->DIV) + 1);
#else
        g_usart_baudrateval = SystemCoreClock / ((USART3->DIV) + 1);
#endif
    }
}

/**
 * @brief Run the autobaudrate test.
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

    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    /* USART_InitStruct members default value */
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
    usart_init_t.USART_Fra_Baud = 1;
    usart_init(USART4, &usart_init_t);
    usart_init_t.USART_BaudRate = 200000;
    usart_init_t.AutoBaudRateEnable = USART_ADVANCED_SETUP_ABR_EN_ENABLE;
    /*Uncomment your appropriate mode */
    usart_init_t.AutoBaudRateMode = USART_ADVANCED_SETUP_ABR_MOD_0X55;
    usart_init_t.USART_Fra_Baud = 1;
    /* usart_struct_init(&usart_init_t) */
    usart_init(USART3, &usart_init_t);

    int i = 0, j = 0, state0 = 0, state1 = 0;
    /* cleanUSART4 FIFO */
    usart_clean_fifo_rx(USART4);
    usart_clean_fifo_tx(USART4);

    while (usart_get_txctrl_status(USART4, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }

    for (uint8_t i; i < 10; i++) {
        usart_send_data(USART4, g_usart4_send_buffer[i]);
    }
    for (uint8_t i; i < 10; i++) {
        usart_send_data(USART4, g_usart4_send_buffer[i]);
    }
    usart_autobaudrate_start_bit_method();

    if (abs(g_usart_baudrateval - 115200) < 115200 * 0.05) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
