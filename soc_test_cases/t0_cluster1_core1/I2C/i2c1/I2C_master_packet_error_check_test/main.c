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

#define MOD5(a)                            ((a) % (5))
#define I2C2_SLAVE_ADDRESS1                (0x62)
#define I2C2_SLAVE_ADDRESS2                (0x72)
#define BUFSIZE                            12

#define RXSIZE                             3

uint8_t g_i2c_mst_send1[BUFSIZE] = {0};
uint8_t g_i2c_slv_recv1[BUFSIZE] = {0};
uint8_t g_i2c_mst_send2[BUFSIZE] = {0};
uint8_t g_i2c_slv_recv2[BUFSIZE] = {0};
uint8_t g_i2c_mst_send3[BUFSIZE] = {0};
uint8_t g_i2c_slv_recv3[BUFSIZE] = {0};

uint8_t g_i2c_pec_byte_expt[RXSIZE] = {0x83, 0x61 ,0xbd};
uint8_t g_i2c_pec_byte_send[RXSIZE] = {0};
uint8_t g_i2c_pec_byte_recv[RXSIZE] = {0};

ErrStatus g_i2c_state = ERROR;

uint8_t g_i2c_end_flag = 0;
uint8_t g_i2c_tx_size = 0;

#define I2C1_FIFO_DEPTH                    (2)

volatile int g_i2c_send_index = 0;
volatile int g_i2c_recv_index = 0;
volatile int g_i2c_ind = 0;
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
void i2c_config_autoend(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = ENABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    init.smbus_cfg.pec_en = ENABLE;
    i2c_init(I2C1, &init);
    i2c_set_tx_size(I2C1, BUFSIZE + 1);

    init.mode = I2C_SLAVE_MODE;
    init.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init.slave_info1.slave_addr_mask = 0x3FF;
    init.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init);
    i2c_set_rx_size(I2C2, BUFSIZE + 1);
}

void i2c_config_unautoend(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    init.smbus_cfg.pec_en = ENABLE;
    i2c_init(I2C1, &init);
    i2c_set_tx_size(I2C1, BUFSIZE + 1);

    init.mode = I2C_SLAVE_MODE;
    init.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init.slave_info1.slave_addr_mask = 0x3FF;
    init.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init);
    i2c_set_rx_size(I2C2, BUFSIZE + 1);
}

void i2c_pec_transceive_test_autoend(void)
{
    /* pec request */
    i2c_pec_request(I2C1);
    i2c_pec_request(I2C2);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(I2C1, I2C2_SLAVE_ADDRESS1, I2C_DIR_WRITE, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i2c_get_status(I2C1, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C1, I2C_STATUS_ADDR_MATCH );
    while (!i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH );

    /* master enable write */
    i2c_write_en(I2C1);
    for (int i = 0; i < BUFSIZE; i++) {
        /* send a data byte to i2c bus */
        I2C1->TXDATA = g_i2c_mst_send1[i];
        while (i2c_get_status(I2C1, I2C_STATUS_TXFIFO_FULL)) {}
        while (i2c_get_status(I2C2, I2C_STATUS_RXFIFO_EMPTY)) {}
        g_i2c_slv_recv1[i] = I2C2->RXDATA;
    }

    while (!i2c_get_status(I2C1, I2C_STATUS_EOT));
    i2c_clear_status(I2C1, I2C_STATUS_EOT );
    g_i2c_pec_byte_send[0] = i2c_get_pec_code(I2C1);
    g_i2c_pec_byte_recv[0] = i2c_get_pec_code(I2C2);
    while (!i2c_get_status(I2C2, I2C_STATUS_EOT));
    i2c_clear_status(I2C2, I2C_STATUS_EOT );
    /* wait for controller exit from stop stage*/
    while (I2C_CHECK_MST_STATE(I2C1, I2C_STATUS_MASTER_STATE_STOP));
}

/**
 * @brief handles the I2C1 interrupt
 */
void i2c2_irq_handler(void) {}

/**
 * @brief handles the I2C1 interrupt
 */
void i2c1_irq_handler(void)
{
    if (i2c_get_int_status(I2C1, I2C_INT_IE_EOT_ENABLE) && i2c_get_status(I2C1, I2C_STATUS_EOT)) {
        g_i2c_pec_byte_send[1] = i2c_get_pec_code(I2C1);
        g_i2c_pec_byte_recv[1] = i2c_get_pec_code(I2C2);
        i2c_set_tx_size(I2C1, BUFSIZE + 1);
        i2c_int_status_clear(I2C1, I2C_STATUS_EOT);
        i2c_interrupt_en(I2C1, I2C_INT_IE_EOT, DISABLE);

        g_i2c_end_flag = 1;
    }
}

void i2c_pec_transceive_test_unautoend(void)
{
    /* pec request */
    i2c_pec_request(I2C1);
    i2c_pec_request(I2C2);
    i2c_rx_channel_clear(I2C2);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(I2C1, I2C2_SLAVE_ADDRESS1, I2C_DIR_WRITE, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i2c_get_status(I2C1, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C1, I2C_STATUS_ADDR_MATCH );
    while (!i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH );

    /* master enable write */
    i2c_write_en(I2C1);
    for (int i = 0; i < BUFSIZE; i++) {
        /* send a data byte to i2c bus */
        I2C1->TXDATA = (g_i2c_end_flag ? g_i2c_mst_send3[i] : g_i2c_mst_send2[i]);
        while (i2c_get_status(I2C1, I2C_STATUS_TXFIFO_FULL)) {}
        while (i2c_get_status(I2C2, I2C_STATUS_RXFIFO_EMPTY)) {}
        if (g_i2c_end_flag) {
            g_i2c_slv_recv3[i] = I2C2->RXDATA;
        } else {
            g_i2c_slv_recv2[i] = I2C2->RXDATA;
        }
    }
    if (g_i2c_end_flag == 1) {
        while (!i2c_get_status(I2C1, I2C_STATUS_EOT)) {}
        i2c_clear_status(I2C1, I2C_STATUS_EOT);
        g_i2c_pec_byte_send[2] = i2c_get_pec_code(I2C1);
        g_i2c_pec_byte_recv[2] = i2c_get_pec_code(I2C2);
        /* wait for controller exit from ack stage*/
        while (I2C_CHECK_MST_STATE(I2C1, I2C_STATUS_MASTER_STATE_ACK));
        i2c_stop(I2C1);
    }
    do {
        g_i2c_tx_size = i2c_get_tx_size(I2C1);
        if (g_i2c_tx_size == 1) {

            /* wait for controller exit from ack stage*/
            while (I2C_CHECK_MST_STATE(I2C1, I2C_STATUS_MASTER_STATE_ACK));
            i2c_stop(I2C1);
            break;
        }
    } while (g_i2c_tx_size > 0);
}

void i2c_sys_cfg(void)
{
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
}

void main(void)
{

    uint32_t timeout = 0xFFFFFFFF;
    uint8_t mod = 0;
    ErrStatus status = ERROR;

    /* fill the tx buffer */
    for (int i = 0; i < BUFSIZE; i++) {
        mod = MOD5(i);
        if (mod == 0) {
            g_i2c_mst_send1[i] = 0x11 + i;
            g_i2c_mst_send2[i] = 0x22 + i;
            g_i2c_mst_send3[i] = 0x33 + i;
        } else if (mod == 1) {
            g_i2c_mst_send1[i] = 0xff - i;
            g_i2c_mst_send2[i] = 0xee - i;
            g_i2c_mst_send3[i] = 0xdd - i;
        } else if (mod == 2) {
            g_i2c_mst_send1[i] = 0x22 + i;
            g_i2c_mst_send2[i] = 0x33 + i;
            g_i2c_mst_send3[i] = 0x44 + i;
        } else if (mod == 3) {
            g_i2c_mst_send1[i] = 0xee - i;
            g_i2c_mst_send2[i] = 0xdd - i;
            g_i2c_mst_send3[i] = 0xcc + i;
        } else if (mod == 4) {
            g_i2c_mst_send1[i] = 0x33 + i;
            g_i2c_mst_send2[i] = 0x44 + i;
            g_i2c_mst_send3[i] = 0x55 + i;
        } else {
            g_i2c_mst_send1[i] = 0xff - i;
            g_i2c_mst_send2[i] = 0xff - i;
            g_i2c_mst_send3[i] = 0xff - i;
        }
    }

    i2c_sys_cfg();

    board_i2c1_i2c2_init();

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

    /* I2C config */
    i2c_config_autoend();

    i2c_pec_transceive_test_autoend();

    i2c_config_unautoend();
    i2c_interrupt_en(I2C1, I2C_INT_IE_EOT_ENABLE, ENABLE);
    i2c_pec_transceive_test_unautoend();

    while (g_i2c_end_flag != 1) {}
    i2c_sys_cfg();
    i2c_config_unautoend();
    i2c_pec_transceive_test_unautoend();

    if (SUCCESS == i2c_memory_compare(g_i2c_mst_send1, g_i2c_slv_recv1, BUFSIZE) &&  \
        SUCCESS == i2c_memory_compare(g_i2c_mst_send2, g_i2c_slv_recv2, BUFSIZE) && \
        SUCCESS == i2c_memory_compare(g_i2c_mst_send3, g_i2c_slv_recv3, BUFSIZE) && \
        SUCCESS == i2c_memory_compare(g_i2c_pec_byte_recv, g_i2c_pec_byte_send, RXSIZE)) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
