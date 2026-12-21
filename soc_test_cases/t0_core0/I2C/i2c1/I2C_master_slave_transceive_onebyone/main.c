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
#define BUFSIZE                            8

uint8_t g_i2c_mst_send[BUFSIZE] = {0};
uint8_t g_i2c_slv_recv[BUFSIZE] = {0};
uint8_t g_i2c_mst_recv[BUFSIZE] = {0};
uint8_t g_i2c_slv_send[BUFSIZE] = {0};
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
    i2c_init(I2C1, &init);

    init.mode = I2C_SLAVE_MODE;

    init.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init.slave_info1.slave_addr_mask = 0x3FF;
    init.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init);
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
    /* fill the tx buffer */
    for (int i = 0; i < BUFSIZE; i++) {
        g_i2c_mst_send[i] = i + 0x10;
        g_i2c_slv_send[i] = 0xff - i;
    }

    i2c_master_recv_slave_send_one_by_one(I2C1, I2C2, I2C2_SLAVE_ADDRESS1, g_i2c_slv_send, g_i2c_mst_recv, BUFSIZE);

    i2c_master_send_slave_recv_one_by_one(I2C1, I2C2, I2C2_SLAVE_ADDRESS1, g_i2c_mst_send, g_i2c_slv_recv, BUFSIZE);

    if ((SUCCESS == i2c_memory_compare(g_i2c_mst_send, g_i2c_slv_recv, BUFSIZE)) & (SUCCESS
        == i2c_memory_compare(g_i2c_slv_send, g_i2c_mst_recv, BUFSIZE))) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
