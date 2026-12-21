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

#define BUFFER_SIZE                        (16)
#define EEP_FIRST_PAGE                     (0x00)

#define EEPROM_ADDR                        0x50

uint8_t g_i2c_i3c_buffer_write[BUFFER_SIZE] = {1,2,3,4,5,6,7,8,8,7,6,5,4,3,2,1};
uint8_t g_i2c_i3c_buffer_read[BUFFER_SIZE] = {0};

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
  * @brief cofigure the I3C0 interfaces
  */
void i3c_config(void)
{
    I3C_InitTypeDef init = {0};
    init.speed = I3C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = DISABLE;
    init.role = I3C_MASTER_MODE;
    init.mode = I3C_MODE_I2C;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i3c_init(I3C0, &init);
}

/**
  * @brief wait for EEPROM standby g_i2c_state
  */
void i3c_eeprom_wait_standby_state(I3C_TypeDef *i3cx)
{
    uint32_t timeout = 0xFFFFFFFF;
    while (1) {
        /* wait until I3C bus is idle */
        while (i3c_get_status(i3cx, I3C_STATUS_BUSY)) {}
        i3c_ack(i3cx, DISABLE);

        /* send slave address to I3C bus */
        i3c_send_slave_addr(i3cx, EEPROM_ADDR, I3C_DIR_WRITE, timeout);
        /* wait until I3C recv ack */
        if (i3c_get_status(i3cx, I3C_STATUS_ADDR_MATCH)) {
            i3c_status_clear(i3cx, I3C_STATUS_ADDR_MATCH);
            break;
        }

        /* send a stop cmd */
        i3c_stop(i3cx);
        i3c_wait_stop_over(i3cx);
        for (int i = 0; i < 0xff; i++) {
            __NOP();
        }
    }
    /* send a stop cmd */
    i3c_stop(i3cx);
    i3c_wait_stop_over(i3cx);
}

/**
  * @brief write more than one byte to the EEPROM with a single write cycle
  * @param p_buffer pointer to the buffer containing the data to be written to the EEPROM
  * @param write_address EEPROM's internal address to write to
  * @param number_of_byte number of bytes to write to the EEPROM
  */
void i3c_eeprom_page_write(I3C_TypeDef *i3cx, uint8_t *p_buffer, uint8_t write_address, uint8_t number_of_byte)
{
    uint32_t timeout = 0xFFFFFFFF;
    i3c_ack(i3cx, DISABLE);

    i3c_send_slave_addr(i3cx, EEPROM_ADDR, I3C_DIR_WRITE, timeout);
    /* wait until I3C recv ack */
    while (!i3c_get_status(i3cx, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(i3cx, I3C_STATUS_ADDR_MATCH);

    i3c_write_done(i3cx, write_address, timeout);
    while (i3c_get_status(i3cx, I3C_STATUS_NACK)) {}

    /* set tx data num for enhance i3c efficiency(continuous data transmission) */
    i3c_set_tx_size(i3cx, number_of_byte);
    while (number_of_byte--) {
        /* send a data byte */
        i3c_write(i3cx, *p_buffer, timeout);
        /* wait until I3C recv ack */
        while (i3c_get_status(i3cx, I3C_STATUS_NACK)) {}
        /* point to the next byte to be written */
        p_buffer++;
    }

    /* wait unit enf of transmit */
    while (!i3c_get_status(i3cx, I3C_STATUS_EOT)) {}
    /* send stop cmd */
    i3c_stop(i3cx);
    i3c_status_clear(i3cx, I3C_STATUS_EOT);
    i3c_wait_stop_over(i3cx);
}

/**
  * @brief read data from the EEPROM
  * @param p_buffer pointer to the buffer that receives the data read from the EEPROM
  * @param read_address EEPROM's internal address to start reading from
  * @param number_of_byte number of bytes to reads from the EEPROM
  */
void i3c_eeprom_buffer_read(I3C_TypeDef *i3cx, uint8_t *p_buffer, uint8_t read_address, uint16_t number_of_byte)
{
    uint32_t timeout = 0xFFFFFFFF;
    i3c_ack(i3cx, DISABLE);

    i3c_send_slave_addr(i3cx, EEPROM_ADDR, I3C_DIR_WRITE, timeout);
    /* wait until I3C recv ack */
    while (!i3c_get_status(i3cx, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(i3cx, I3C_STATUS_ADDR_MATCH);

    i3c_write_done(i3cx, read_address, timeout);
    while (i3c_get_status(i3cx, I3C_STATUS_NACK)) {}

    i3c_restart_cmd();

    i3c_send_slave_addr(i3cx, EEPROM_ADDR, I3C_DIR_READ, timeout);
    /* wait until I3C recv ack */
    while (!i3c_get_status(i3cx, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(i3cx, I3C_STATUS_ADDR_MATCH);

    i3c_ack(i3cx, ENABLE);
    i3c_read_en(i3cx);
    while (number_of_byte) {
        /* send nack and stop to slave after last byte */
        if (1 == number_of_byte) {
            while (I3C_CHECK_MST_STATE(i3cx, I3C_STATUS_MASTER_STATE_ACK));
            i3c_ack(i3cx, DISABLE);
            i3c_stop(i3cx);
        }
        i3c_read(i3cx, p_buffer, timeout);
        /* point to the next location where the byte read will be saved */
        p_buffer++;
        /* decrement the read bytes counter */
        number_of_byte--;
    }
    /* wait for stop_cmd send over */
    i3c_wait_stop_over(i3cx);
}

/**
  * @brief I3C read and write functions
  *
  * @return None
  */
void i3c_eeprom_test()
{

    i3c_eeprom_page_write(I3C0, g_i2c_i3c_buffer_write, EEP_FIRST_PAGE, BUFFER_SIZE);
    i3c_eeprom_wait_standby_state(I3C0);

    /* EEPROM data read */
    i3c_eeprom_buffer_read(I3C0, g_i2c_i3c_buffer_read, EEP_FIRST_PAGE, BUFFER_SIZE);
}

void main(void)
{

    #ifdef MISC_HAS_I3C0_HAS_CLK
    i3c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I3C0_RST
    i3c0_set_rst(DISABLE);
    i3c0_set_rst(ENABLE);
    #endif

    board_i3c0_init();

    /* configure I3C */
    i3c_config();

    /* I3C0-eeprom read-write polling test*/
    i3c_eeprom_test();

    /* compare the read buffer and write buffer */
    if (SUCCESS != i2c_memory_compare(g_i2c_i3c_buffer_write, g_i2c_i3c_buffer_read , BUFFER_SIZE)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}
}
