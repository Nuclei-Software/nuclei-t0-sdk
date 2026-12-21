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
#define I2C1_FIFO_DEPTH                    (2)

volatile int g_i2c_alert_flag = 0;
volatile int g_i2c_addr_match = 0;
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
    I2C_InitTypeDef init1 = {0};
    I2C_InitTypeDef init2 = {0};
    init1.speed = I2C_SPEED_100K;
    init1.time_cfg = DISABLE;
    init1.auto_end = ENABLE;
    init1.mode = I2C_MASTER_MODE;
    init1.scl_pull = ENABLE;
    init1.sda_pull = ENABLE;
    init1.smbus_cfg.smbh_en = ENABLE;
    init1.smbus_cfg.alert_en = ENABLE;
    i2c_init(I2C1, &init1);

    init2.speed = I2C_SPEED_100K;
    init2.time_cfg = DISABLE;
    init2.auto_end = ENABLE;
    init2.mode = I2C_SLAVE_MODE;
    init2.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init2.slave_info1.slave_addr_mask = 0x3FF;
    init2.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init2);
}

I2C_StateTypedef i2c_alert_test(void)
{
    uint8_t slave_addr;
    uint32_t timeout = 0xFFFFFF;
    I2C_StateTypedef g_i2c_state;
    /* alert request */
    i2c_slave_send_alert(I2C2);

    do {
        if (timeout-- == 0) {
            return I2C_TIMEOUT;
        }
    } while (g_i2c_alert_flag == 0);

    i2c_ack(I2C2, ENABLE);

    /* send ara address to I2C bus */
    g_i2c_state = i2c_send_slave_addr(I2C1, SMBUS_ADDR_ARA, I2C_DIR_READ, 0xFFFFFFFF);
    if (g_i2c_state != I2C_OK) {
        return I2C_TIMEOUT;
    }
    /* enable I2C2 addr match */
    i2c_interrupt_en(I2C2, I2C_INT_IE_ADDR_MATCH, ENABLE);
    /* wait for addr match */
    do {
        if (timeout-- == 0) {
            return I2C_TIMEOUT;
        }
    } while (g_i2c_addr_match == 0);

    do {
        if (timeout-- == 0) {
            return I2C_TIMEOUT;
        }
    } while (!i2c_get_status(I2C1, I2C_STATUS_ADDR_MATCH));
    i2c_clear_status(I2C1, I2C_STATUS_ADDR_MATCH );

    i2c_ack(I2C1, DISABLE);
    i2c_read_en(I2C1);
    i2c_set_rx_size(I2C1, 1);
    I2C2->TXDATA = I2C2_SLAVE_ADDRESS1;
    /* wait slave send over and master recv complete */
    do {
        if (timeout-- == 0U) {
            return I2C_TIMEOUT;
        }
    } while (!i2c_get_status(I2C2, I2C_STATUS_TXFIFO_EMPTY));

    do {
        if (timeout-- == 0U) {
            return I2C_TIMEOUT;
        }
    } while (i2c_get_status(I2C1, I2C_STATUS_RXFIFO_EMPTY));

    /* read a data from I2C_DATA */
    slave_addr = I2C1->RXDATA;

    if (slave_addr != I2C2_SLAVE_ADDRESS1) {
        return I2C_ERROR;
    }

    return I2C_OK;
}

/**
 * @brief handles the I2C1 interrupt
 */
void i2c2_irq_handler(void)
{
    if (i2c_get_int_status(I2C2, I2C_INT_IE_ADDR_MATCH) && i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH)) {
        i2c_interrupt_en(I2C2, I2C_INT_IE_ADDR_MATCH, DISABLE);
        i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);
        g_i2c_addr_match = 1;
    }
}

/**
 * @brief handles the I2C1 interrupt
 */
void i2c1_irq_handler(void)
{
    if (i2c_get_int_status(I2C1, I2C_INT_IE_ERROR_ENABLE) && i2c_get_adv_status(I2C1, I2C_ADVANCED_STATUS_ALERT_STUS)) {
        i2c_interrupt_en(I2C1, I2C_INT_IE_ERROR, DISABLE);
        i2c_clear_adv_status(I2C1, I2C_ADVANCED_STATUS_ALERT_STUS);
        g_i2c_alert_flag = 1;
    }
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

    i2c_sys_cfg();

    board_i2c1_i2c2_init_v2();

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt I2C1_IRQn */
    ECLIC_Register_IRQ(I2C1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    i2c1_irq_handler);

    /*register interrupt I2C1_IRQn */
    ECLIC_Register_IRQ(I2C2_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    i2c2_irq_handler);

    i2c_interrupt_en(I2C1, I2C_INT_IE_ERROR, ENABLE);

    /* I2C config */
    i2c_config();

    if (I2C_OK == i2c_alert_test()) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
