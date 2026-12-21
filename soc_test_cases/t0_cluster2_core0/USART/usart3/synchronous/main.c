/**
 * @file main.c
 * @brief USART synchronous test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define USART_TXBUFFER_SIZE1               (USART_COUNTOF(g_usart_txbuffer1))
#define USART_TXBUFFER_SIZE2               (USART_COUNTOF(g_usart_txbuffer2))
#define USART_DUMMY_BYTE                   0x00000000
#define USART_COUNTOF(a)                   (sizeof(a) / sizeof(*(a)))

#if 0
uint8_t g_usart_txbuffer1[] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12,
    0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
    0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E,
    0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71,
    0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F};
uint8_t g_usart_txbuffer2[] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12,
    0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
    0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E,
    0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71,
    0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F};
#endif

uint8_t g_usart_txbuffer1[] = {0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaA};
uint8_t g_usart_txbuffer2[] = {0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xbA};

uint8_t g_usart_rxbuffer1[USART_TXBUFFER_SIZE2] = {0};
uint8_t g_usart_rxbuffer2[USART_TXBUFFER_SIZE1] = {0};
__IO uint8_t g_usart_data_read1 = USART_TXBUFFER_SIZE2;
__IO uint8_t g_usart_data_read2 = USART_TXBUFFER_SIZE1;
__IO uint8_t g_usart_tx_counter1 = 0, g_usart_rx_counter1 = 0;
__IO uint8_t g_usart_tx_counter2 = 0, g_usart_rx_counter2 = 0;
__IO ErrStatus g_usart_state1 = ERROR;
__IO ErrStatus g_usart_state2 = ERROR;

/**
 * @brief Configure QSPI6 as the synchronous communication slave.
 */
void usart_spi_config(void)
{
    QSPI_InitTypeDef spi_init_parameter = {0};
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_parameter);
    /* configure QSPI6 */
    spi_init_parameter.DevMode = QSPI_CR_MODE_SLAVE;
    spi_init_parameter.SSM = QSPI_CR_SSM_SOFT;
    spi_init_parameter.DataSize = QSPI_FMT_LEN_8B;
    spi_init_parameter.Endian = QSPI_FMT_ENDIAN_LSB;
    spi_init_parameter.CPOL = QSPI_SCKMODE_CPOL_LOW;
    spi_init_parameter.CPHA = QSPI_SCKMODE_CPHA_EDGE1;
    spi_init_parameter.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    qspi_init(QSPI6, &spi_init_parameter);
}

/*USART and QSPI6 COMUNICATION */

#ifdef USART3_SCLK_PAD_SEL

#else

#endif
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

/**
 * @brief Run the synchronous test.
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

#ifdef MISC_HAS_QSPI6_HAS_CLK
    qspi6_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI6_RST
    qspi6_set_rst(DISABLE);
    qspi6_set_rst(ENABLE);
#endif

    board_qspi6_usart3_init();

    /* configure SPI */
    usart_spi_config();
    /* configure USART */
    USART_ClockInitTypeDef usart_clock_init_struct = {0};
    usart_clock_init_struct.USART_Clock = ENABLE;
    usart_clock_init_struct.USART_CPOL = 0;
    usart_clock_init_struct.USART_CPHA = 0;
    usart_clock_init_struct.USART_LastBit = USART_SETUP_LBCL;
    usart_clock_init(USART3, &usart_clock_init_struct);

    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_DMA_EN = 0;
    usart_init_t.USART_RX_DMA_EN = 0;
    usart_init(USART3, &usart_init_t);

    usart_syn_clock_config(USART3, ENABLE);
    usart_clean_fifo_rx(USART3);
    usart_clean_fifo_tx(USART3);

    while (usart_get_txctrl_status(USART3, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART3, USART_RXCTRL_CLR)) {
    }

    while (g_usart_data_read2--) {
        qspi_ssm_switch(QSPI6, ENABLE);
        /* write one byte in the USART3 data register */
        usart_send_data(USART3, g_usart_txbuffer1[g_usart_tx_counter1++]);
        /* wait until end of transmit */
        while (SET == usart_get_flag(USART3, USART_STATUS_TX_BUSY)) {
        }
        /* wait the byte is entirely received by QSPI6 */
        while (SET == qspi_get_flag(QSPI6, QSPI_STATUS_RX_EMPTY)) {
        }
        /* store the received byte in the rxbuffer2 */
        g_usart_rxbuffer2[g_usart_rx_counter2++] = qspi_receive_data(QSPI6);
        qspi_ssm_switch(QSPI6, DISABLE);
    }
    /* configure USART */
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init(USART3, &usart_init_t);
    /* clear the USART3 data register */
    usart_clean_fifo_rx(USART3);
    usart_clean_fifo_tx(USART3);

    while (usart_get_txctrl_status(USART3, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART3, USART_RXCTRL_CLR)) {
    }

    while (g_usart_data_read1--) {
        qspi_ssm_switch(QSPI6, ENABLE);
        /* wait until end of transmit */
        while (SET == qspi_get_flag(QSPI6, QSPI_STATUS_TX_FULL)) {
        }
        /* write one byte in the QSPI6 transmit data register */
        qspi_send_data(QSPI6, g_usart_txbuffer2[g_usart_tx_counter2++]);
        /* send a dummy byte to generate clock to slave */
        usart_send_data(USART3, 0xff);
        /* wait until end of transmit */
        while (SET == usart_get_flag(USART3, USART_STATUS_TX_BUSY)) {
        }
        /* wait the byte is entirely received by USART3 */
        while (SET == usart_get_flag(USART3, USART_STATUS_RX_BUSY)) {
        }
        /* store the received byte in the rxbuffer1 */
        g_usart_rxbuffer1[g_usart_rx_counter1++] = usart_receive_data(USART3);
        qspi_ssm_switch(QSPI6, DISABLE);
    }
    /* check the received data with the send ones */
    g_usart_state1 = usart_memory_compare(g_usart_txbuffer1, g_usart_rxbuffer2, USART_TXBUFFER_SIZE1);
    g_usart_state2 = usart_memory_compare(g_usart_txbuffer2, g_usart_rxbuffer1, USART_TXBUFFER_SIZE2);
    if (g_usart_state1 & g_usart_state2) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
