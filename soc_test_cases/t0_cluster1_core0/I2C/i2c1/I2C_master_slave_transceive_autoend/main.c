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
#include "t0_sdk_hal.h"

#define I2C2_SLAVE_ADDRESS1                (0x62)
#define I2C2_SLAVE_ADDRESS2                (0x72)
#define BUFSIZE                            12

uint8_t g_i2c_mst_send[BUFSIZE] = {0};
uint8_t g_i2c_slv_recv[BUFSIZE] = {0};

volatile ErrStatus g_i2c_state = ERROR;

#define I2C1_FIFO_DEPTH                    (2)

volatile int g_i2c_send_index = 0;
volatile int g_i2c_recv_index = 0;

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
ErrStatus i2c_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
  * @brief cofigure the I2C1 and I2C2 interfaces
  *         1.cfg mst tx_watermark = I2C1_FIFO_DEPTH g_i2c_tx_size = BUFSIZE
  *         2.cfg slv rx_watermark = 0 rx_size = BUFSIZE
  */
void i2c_config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = ENABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;

    i2c_init(I2C1, &init);
    i2c_set_tx_water_mark(I2C1, I2C1_FIFO_DEPTH);
    i2c_set_tx_size(I2C1, BUFSIZE);

    init.mode = I2C_SLAVE_MODE;
    init.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init.slave_info1.slave_addr_mask = 0x3FF;
    init.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init);
    i2c_set_rx_water_mark(I2C2, 0);
    i2c_set_rx_size(I2C2, BUFSIZE);
}

/**
 * @brief handles the I2C1 interrupt
 *        once tx_fifo_depth <  tx_watermark, it will trigger an interrupt
 */
void i2c1_irq_handler(void)
{
    if (i2c_get_int_status(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE) && i2c_get_status(I2C1, I2C_STATUS_TXFIFO_WM)) {
        I2C1->TXDATA = g_i2c_mst_send[g_i2c_send_index];
        g_i2c_send_index ++;
        if (g_i2c_send_index == BUFSIZE) {
            i2c_interrupt_en(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE, DISABLE);
        }
    }
}

/**
 * @brief handles the I2C2 interrupt
 *        once rx_fifo_depth > rx_watermark, it will trigger an interrupt
 */
void i2c2_irq_handler(void)
{
    if (i2c_get_int_status(I2C2, I2C_INT_IE_RXFIFO_WM_ENABLE) && i2c_get_status(I2C2, I2C_STATUS_RXFIFO_WM)) {
        g_i2c_slv_recv[g_i2c_recv_index] = I2C2->RXDATA;
        g_i2c_recv_index ++;
        if (g_i2c_recv_index == BUFSIZE) {
            i2c_interrupt_en(I2C2, I2C_INT_IE_RXFIFO_WM_ENABLE, DISABLE);
        }
    }
}

void i2c_transceive_int_test(void)
{
    /* send slave address to I2C bus */
    i2c_send_slave_addr(I2C1, I2C2_SLAVE_ADDRESS1, I2C_DIR_WRITE, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);
    while (!i2c_get_status(I2C1, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C1, I2C_STATUS_ADDR_MATCH );

    /* master enable write */
    i2c_write_en(I2C1);
    /* enable int and transceive data via int*/
    i2c_interrupt_en(I2C1, I2C_INT_IE_TXFIFO_WM_ENABLE, ENABLE);
    i2c_interrupt_en(I2C2, I2C_INT_IE_RXFIFO_WM_ENABLE, ENABLE);
    /* wait for mst write over */
    while (!i2c_get_status(I2C1, I2C_STATUS_EOT));

    /* when last byte transmitted, the stop will sent automatically */
    /* wait for slv read over */
    while (!i2c_get_status(I2C2, I2C_STATUS_EOT));
}

void main(void)
{

    uint32_t timeout = 0xFFFFFFFF;

    #ifdef MISC_HAS_I2C1_HAS_CLK
    i2c1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C1_RST
    i2c1_set_rst(DISABLE);
    i2c1_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_I2C2_HAS_CLK
    i2c2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C2_RST
    i2c2_set_rst(DISABLE);
    i2c2_set_rst(ENABLE);
    #endif

    board_i2c1_i2c2_init();
    /* I2C config */
    i2c_config();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt I2C1_IRQn */
    ECLIC_Register_IRQ(I2C1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    i2c1_irq_handler);
    /*register interrupt I2C2_IRQn */
    ECLIC_Register_IRQ(I2C2_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 2, 0,
                                    i2c2_irq_handler);

    /* fill the tx buffer */
    for (int i = 0; i < BUFSIZE; i++) {
        g_i2c_mst_send[i] = i + 0x10;
    }

    i2c_transceive_int_test();

    if (SUCCESS == i2c_memory_compare(g_i2c_mst_send, g_i2c_slv_recv, BUFSIZE)) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
