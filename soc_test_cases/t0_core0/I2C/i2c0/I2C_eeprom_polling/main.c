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
#include "eeprom.h"

#define BUFFER_SIZE                        (16)
#define EEP_FIRST_PAGE                     (0x00)

uint8_t g_i2c_buffer_write[BUFFER_SIZE] = {0};
uint8_t g_i2c_buffer_read[BUFFER_SIZE] = {0};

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
  * @brief cofigure the I2C0 interfaces
  */
void i2c_config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C0, &init);
}

/**
  * @brief I2C read and write functions
  *
  * @return None
  */
void i2c_eeprom_test()
{

    /* EEPROM data write */
    eeprom_buffer_write(I2C0, g_i2c_buffer_write, EEP_FIRST_PAGE, BUFFER_SIZE);

    /* EEPROM data read */
    eeprom_buffer_read(I2C0, g_i2c_buffer_read, EEP_FIRST_PAGE, BUFFER_SIZE);
}

void main(void)
{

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

    /* initialize g_i2c_buffer_write */
    for (int i = 0;i < BUFFER_SIZE; i++) {
        g_i2c_buffer_write[i] = i;
    }

    board_i2c0_init();

    /* configure I2C */
    i2c_config();

    /* I2C0-eeprom read-write polling test*/
    i2c_eeprom_test();

    /* compare the read buffer and write buffer */
    if (SUCCESS != i2c_memory_compare(g_i2c_buffer_write, g_i2c_buffer_read , BUFFER_SIZE)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}
}
