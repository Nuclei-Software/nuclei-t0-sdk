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

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"
#include "eeprom.h"

#if CFG_SIMULATION
#define SOC_CLK                            (100000000)
#else
#define SOC_CLK                            (SystemCoreClock)
#endif
#define EEP_FIRST_PAGE                     (0x00)
#define I2C_OK                             (0)
#define I2C_FAIL                           (1)
#define EEPROM_BLOCK0_ADDRESS              (0x50)
#define BUFFER_SIZE                        (5)
#define I2C0_SPEED                         (100000)
#define I2C0_SLAVE_ADDRESS7                (0x50)
#define I2C_PAGE_SIZE                      (16)
uint16_t g_i2c_transmit_address = 0;
uint8_t *g_i2c_dst_base_addr = NULL;
uint8_t *g_i2c_src_base_addr = NULL;
extern volatile uint8_t g_eeprom_tx_dma_done_flag;
extern volatile uint8_t g_eeprom_rx_dma_done_flag;
volatile ErrStatus g_i2c_state = ERROR;

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
static ErrStatus i2c_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
  * @brief cofigure the I2C0 interfaces
  */
void i2c_config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C0, &init);
}

/**
 * @brief UDMA IRQ Handler
 */
void acc_udma0_irq_handler(void)
{
    if (udma_pa2m_get_it_status(I2C0_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        udma_pa2m_clear_it_status(I2C0_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        g_eeprom_tx_dma_done_flag = 1;
    }
    if (udma_pa2m_get_it_status(I2C0_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {
        udma_pa2m_clear_it_status(I2C0_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        g_eeprom_rx_dma_done_flag = 1;
    }
}

void udma_config(void)
{
      /* enable trasmit over int */
    udma_pa2m_it_config(I2C0_I2C_DMA_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    udma_pa2m_it_config(I2C0_I2C_DMA_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(I2C0->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(g_i2c_src_base_addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(I2C0->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(g_i2c_src_base_addr);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C0_I2C_DMA_TX;
    udma_pam2m_init(I2C0_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(g_i2c_dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(I2C0->RXDATA));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(g_i2c_dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(I2C0->RXDATA));
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C0_I2C_DMA_RX;
    udma_pam2m_init(I2C0_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);
}

ErrStatus i2c_eeprom_test()
{
    eeprom_byte_write_dma(I2C0, g_i2c_transmit_address, BUFFER_SIZE);

    eeprom_wait_standby_state(I2C0);

    eeprom_byte_read_dma(I2C0, g_i2c_transmit_address, BUFFER_SIZE);

    g_i2c_state = i2c_memory_compare((uint8_t *)g_i2c_dst_base_addr, (uint8_t *)g_i2c_src_base_addr, BUFFER_SIZE);

    return g_i2c_state;
}
/**
  * @brief main
  *
  * @return int
  */
int main(void)
{

    g_eeprom_tx_dma_done_flag = 0;
    g_eeprom_rx_dma_done_flag = 0;

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    #ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
    #endif
    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_I2C0_CLK_DIV

    #endif
    #endif

    #ifdef MISC_HAS_I2C0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
    #endif

    g_i2c_dst_base_addr = (uint8_t *)(0xf88000000 + 65536 - 0x200);
    g_i2c_src_base_addr = (uint8_t *)(0xf88000000 + 65536 - 0x100);
    uint8_t *ptmp_data = g_i2c_src_base_addr;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        *ptmp_data++ = (uint8_t)(2*i+1) << 4 | (uint8_t)(2*i+1);
    }

    board_i2c0_init();

    /* configure I2C */
    i2c_config();

    /* Global interrupt enable*/
    __enable_irq();

    /*register interrupt UDMA_IRQn */
    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    acc_udma0_irq_handler);

    udma_config();

    if (SUCCESS == i2c_eeprom_test()) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
