/**
 * @file main.c
 * @brief USART send receive padma all test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define USART_ARR_SIZE                     10
#define USART_SRC_DATA_ACC_ADDR_BASE       (0xf88000000 + 65536 - 0x200)
#define DES_DATA_ACC_ADDR_BASE             (0xf88000000 + 65536 - 0x100)

#define SRC_DATA_ACC_ADDR_BASE1            (0xf88000000 + 65536 - 0x300)
#define DES_DATA_ACC_ADDR_BASE1            (0xf88000000 + 65536 - 0x400)

uint8_t g_usart3_send_buffer[USART_ARR_SIZE] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a};
uint8_t g_usart4_receive_buffer[USART_ARR_SIZE] = {0};
uint8_t g_usart3_receive_buffer[USART_ARR_SIZE] = {};
uint8_t g_usart4_send_buffer[USART_ARR_SIZE] = {0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBa};
uint8_t g_usart_err_count = 0;
uint8_t g_usart_state0 = 0, g_usart_state1 = 0;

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
 * @brief Run the send receive padma all test.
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
    board_usart3_usart4_init();

    uint8_t *dst_base_addr = (uint8_t *)(DES_DATA_ACC_ADDR_BASE);
    uint8_t *src_base_addr = (uint8_t *)(USART_SRC_DATA_ACC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, USART_ARR_SIZE);
    memcpy((uint8_t *)src_base_addr, (uint8_t *)g_usart3_send_buffer, USART_ARR_SIZE);

    uint8_t *dst_base_addr1 = (uint8_t *)(DES_DATA_ACC_ADDR_BASE1);
    uint8_t *src_base_addr1 = (uint8_t *)(SRC_DATA_ACC_ADDR_BASE1);
    memset((uint8_t *)dst_base_addr1, 0, USART_ARR_SIZE);
    memcpy((uint8_t *)src_base_addr1, (uint8_t *)g_usart4_send_buffer, USART_ARR_SIZE);

    udma_pa2m_it_config(USART4_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    udma_pa2m_it_config(USART3_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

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
    usart_init_t.USART_DMA_EN = USART_SETUP_DMA_EN_ENABLE;
    usart_init_t.USART_RX_DMA_EN = USART_SETUP_RX_DMA_EN_ENABLE;
    usart_init(USART3, &usart_init_t);
    usart_init(USART4, &usart_init_t);

    UDMA_PAM2MTypeDef udma_pam2m_struct = {0};

    udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;

    udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO((dst_base_addr));
    udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(USART4->RXDATA));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr);
    udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(USART4->RXDATA));
#endif

    udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART4_USART_DMA_RX;
    udma_pam2m_init(USART4_USART_DMA_RX_DMA_CH, &udma_pam2m_struct);

    udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(USART3->TXDATA));
    udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((src_base_addr));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(USART3->TXDATA));
    udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr);
#endif

    udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART3_USART_DMA_TX;
    udma_pam2m_init(USART3_USART_DMA_TX_DMA_CH, &udma_pam2m_struct);

    udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO((dst_base_addr1));
    udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(USART3->RXDATA));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr1);
    udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(USART3->RXDATA));
#endif

    udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART3_USART_DMA_RX;
    udma_pam2m_init(USART3_USART_DMA_RX_DMA_CH, &udma_pam2m_struct);

    udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(USART4->TXDATA));
    udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((src_base_addr1));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(USART4->TXDATA));
    udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr1);
#endif

    udma_pam2m_struct.UDMA_BufferSize = USART_ARR_SIZE;
    udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_USART4_USART_DMA_TX;
    udma_pam2m_init(USART4_USART_DMA_TX_DMA_CH, &udma_pam2m_struct);

    while (udma_pa2m_get_it_status(USART4_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == 0) {
    };
    while (udma_pa2m_get_it_status(USART3_USART_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == 0) {
    };
    memcpy((uint8_t *)g_usart4_receive_buffer, (uint8_t *)dst_base_addr, USART_ARR_SIZE);
    memcpy((uint8_t *)g_usart3_receive_buffer, (uint8_t *)dst_base_addr1, USART_ARR_SIZE);

    g_usart_state0 =
        usart_memory_compare((uint8_t *)g_usart3_send_buffer, (uint8_t *)g_usart4_receive_buffer, USART_ARR_SIZE);
    g_usart_state1 = usart_memory_compare(g_usart4_send_buffer, g_usart3_receive_buffer, USART_ARR_SIZE);
    if (g_usart_state0 & g_usart_state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
