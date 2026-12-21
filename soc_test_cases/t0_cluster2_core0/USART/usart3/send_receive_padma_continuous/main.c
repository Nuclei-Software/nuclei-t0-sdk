/**
 * @file main.c
 * @brief USART send receive padma continuous test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10

#define USART_SRC_DATA_ACC_ADDR_BASE       (0xf88000000 + 65536 - 0x200)
#define DES_DATA_ACC_ADDR_BASE             (0xf88000000 + 65536 - 0x100)

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart4_receive_buffer2[USART_ARR_SIZE] = {0};
uint8_t g_usart_state0 = 0;
uint8_t g_usart_interrupt_time_tx = 0;
uint8_t g_usart_interrupt_time_rx = 0;

UDMA_PAM2MTypeDef g_usart_udma_pam2m_struct = {0};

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
 * @brief Handle the ACC UDMA0 interrupt for the test.
 */
void acc_udma0_irq_handler(void)
{
    if (udma_pa2m_get_it_status(USART3_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if (g_usart_interrupt_time_tx > 3) {
            g_usart_udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            g_usart_udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART3_USART_DMA_TX;
            udma_pam2m_init(USART3_USART_DMA_TX_DMA_CH, &g_usart_udma_pam2m_struct);
        }
        udma_pa2m_clear_it_status(USART3_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        g_usart_interrupt_time_tx++;
    }
    if (udma_pa2m_get_it_status(USART4_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        if (g_usart_interrupt_time_rx > 3) {
            g_usart_udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_DISABLE;
            g_usart_udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART4_USART_DMA_RX;
            udma_pam2m_init(USART4_USART_DMA_RX_DMA_CH, &g_usart_udma_pam2m_struct);
        }
        udma_pa2m_clear_it_status(USART4_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        g_usart_interrupt_time_rx++;
    }
}

/**
 * @brief Run the send receive padma continuous test.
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
#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_USART4_HAS_CLK
    usart4_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_USART4_RST
    usart4_set_rst(DISABLE);
    usart4_set_rst(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif

    uint8_t *dst_base_addr = (uint8_t *)(DES_DATA_ACC_ADDR_BASE);
    uint8_t *src_base_addr = (uint8_t *)(USART_SRC_DATA_ACC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, USART_ARR_SIZE);
    memcpy((uint8_t *)src_base_addr, (uint8_t *)g_usart3_send_buffer, USART_ARR_SIZE);

    board_usart3_usart4_init();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt ACC_UDMA0 */
    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, acc_udma0_irq_handler);
    /*Enable UMDA transmission interrupt in PA2M mode*/
    udma_pa2m_it_config(USART3_USART_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    udma_pa2m_it_config(USART4_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    USART_InitTypeDef usart_init_t = {0};
    usart_struct_init(&usart_init_t);
    usart_init_t.USART_BaudRate = 115200;
    usart_init_t.USART_WordLength = USART_SETUP_BIT_LENGTH_8;
    usart_init_t.USART_StopBits = USART_SETUP_CFG_STOP_BIT_1BIT;
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_ENABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_DISABLE;
    usart_init_t.USART_Parity = USART_SETUP_PARITY_EN_DISABLE;
    usart_init_t.USART_HardwareFlowControl = USART_SETUP_RTSE_DISABLE | USART_SETUP_CTSE_DISABLE;
    usart_init_t.USART_RX_IDLE_Timeout = 0xFF;
    usart_init_t.USART_RX_WM_Timeout = 0xFF;
    usart_init_t.USART_TX_Data_Size = USART_TX_DATASIZE_NUM_BYTE;
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_ENABLE;
    usart_init(USART3, &usart_init_t);
    usart_init_t.USART_TX_CTL = USART_TXCTRL_TXEN_DISABLE;
    usart_init_t.USART_RX_CTL = USART_RXCTRL_RXEN_ENABLE;
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_DISABLE;
    usart_init_t.USART_RX_DMA_EN = USART_SETUP_RX_DMA_EN_ENABLE;
    usart_init_t.USART_RX_Data_Size = USART_RX_DATASIZE_NUM_BYTE;
    usart_init(USART4, &usart_init_t);

    g_usart_udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    g_usart_udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO((dst_base_addr));
    g_usart_udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(USART4->RXDATA));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    g_usart_udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr);
    g_usart_udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(USART4->RXDATA));
#endif

    g_usart_udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    g_usart_udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    g_usart_udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    g_usart_udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    g_usart_udma_pam2m_struct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    g_usart_udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART4_USART_DMA_RX;
    udma_pam2m_init(USART4_USART_DMA_RX_DMA_CH, &g_usart_udma_pam2m_struct);

    g_usart_udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    g_usart_udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(USART3->TXDATA));
    g_usart_udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((src_base_addr));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    g_usart_udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(USART3->TXDATA));
    g_usart_udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr);
#endif

    g_usart_udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    g_usart_udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    g_usart_udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    g_usart_udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    g_usart_udma_pam2m_struct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    g_usart_udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART3_USART_DMA_TX;
    udma_pam2m_init(USART3_USART_DMA_TX_DMA_CH, &g_usart_udma_pam2m_struct);

    /* Wait for some time to complete at least one complete transmission */
    /*usart clean fifo*/
    while (usart_get_flag(USART3, USART_STATUS_TX_BUSY)) {
    }
    while (usart_get_flag(USART4, USART_STATUS_RX_BUSY)) {
    }
    while (g_usart_interrupt_time_tx < 3) {
    }
    while (g_usart_interrupt_time_rx < 3) {
    }
    memcpy((uint8_t *)g_usart4_receive_buffer, (uint8_t *)dst_base_addr, USART_ARR_SIZE);

    g_usart_state0 =
        usart_memory_compare((uint8_t *)g_usart3_send_buffer, (uint8_t *)g_usart4_receive_buffer, USART_ARR_SIZE);

    usart_clean_fifo_rx(USART4);
    usart_clean_fifo_tx(USART4);

    while (usart_get_txctrl_status(USART4, USART_TXCTRL_CLR)) {
    }
    while (usart_get_rxctrl_status(USART4, USART_RXCTRL_CLR)) {
    }

    if (g_usart_state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
