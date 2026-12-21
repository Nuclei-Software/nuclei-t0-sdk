/*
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

#define I2C2ICB_WRITE_DATA_CMD      (0x74)
#define I2C2ICB_READ_DATA_CMD       (0x75)
#define I2C2ICB_REQ_STATUS_CMD      (0x71)

#define I2C2ICB_ADDR_RWCMD_H        (0x72)
#define I2C2ICB_ADDR_WCMD_L         (0x70)
#define I2C2ICB_ADDR_RCMD_L         (0x78)

#define I2C2ICB_BUS_ERR             BIT(1)
#define I2C2ICB_BUS_NO_ERR          0
#define I2C2ICB_HAS_RESPONSE        BIT(0)
#define I2C2ICB_HAS_NO_RESPONSE     0

#define CMDLEN                      4
#define BUFSIZE                     5
uint32_t write_buf[BUFSIZE] = {0x12345678, 0x23456789, 0x34567890};
uint32_t *dst_base_addr = NULL;
volatile  ErrStatus state = ERROR;

typedef struct {
    uint32_t addr_l;
    uint32_t addr_h;
} RAM_ADDR;

int8_t I2C2iCB_WriteCmd(uint8_t cmd, uint32_t timeout)
{
    i2c_write(I2C0, cmd, timeout);
    i2c_start(I2C0);
    i2c_write_en(I2C0);
    /* wait for dev addr send over */
    while(!i2c_get_status(I2C0, I2C_STATUS_ADDR_MATCH));
    i2c_clear_status(I2C0, I2C_STATUS_ADDR_MATCH);

    return 0;
}

ErrStatus I2C2ICB_GetStatus()
{
    uint8_t status;
    uint32_t timeout = 0xFFFFFFFF;
    I2C2iCB_WriteCmd(I2C2ICB_REQ_STATUS_CMD, timeout);
    i2c_set_rx_size(I2C0, CMDLEN);
    i2c_read_en(I2C0);
    i2c_read(I2C0, &status, timeout);
    i2c_read(I2C0, &status, timeout);
    i2c_read(I2C0, &status, timeout);
    i2c_read(I2C0, &status, timeout);
    while(!i2c_get_status(I2C0, I2C_STATUS_EOT));
    i2c_clear_status(I2C0, I2C_STATUS_EOT);

    if ((status & I2C2ICB_BUS_ERR) || !(status & I2C2ICB_HAS_RESPONSE)) {
        return ERROR;
    } else {
        return SUCCESS;
    }
}

int8_t I2C2ICB_Write(RAM_ADDR ram_addr, uint32_t data)
{
    uint32_t timeout = 0xFFFFFFFF;

    I2C2iCB_WriteCmd(I2C2ICB_WRITE_DATA_CMD, timeout);
    i2c_set_tx_size(I2C0, CMDLEN);
    i2c_write(I2C0, (data >> 24) & 0xFF, timeout);
    i2c_write(I2C0, (data >> 16) & 0xFF, timeout);
    i2c_write(I2C0, (data >> 8) & 0xFF, timeout);
    i2c_write(I2C0, (data >> 0) & 0xFF, timeout);
    while(!i2c_get_status(I2C0, I2C_STATUS_EOT));
    i2c_clear_status(I2C0, I2C_STATUS_EOT);

    I2C2iCB_WriteCmd(I2C2ICB_ADDR_RWCMD_H, timeout);
    i2c_set_tx_size(I2C0, CMDLEN);
    i2c_write(I2C0, (ram_addr.addr_h >> 24) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_h >> 16) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_h >> 8) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_h >> 0) & 0xFF, timeout);
    while(!i2c_get_status(I2C0, I2C_STATUS_EOT));
    i2c_clear_status(I2C0, I2C_STATUS_EOT);

    I2C2iCB_WriteCmd(I2C2ICB_ADDR_WCMD_L, timeout);
    i2c_set_tx_size(I2C0, CMDLEN);
    i2c_write(I2C0, (ram_addr.addr_l >> 24) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_l >> 16) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_l >> 8) & 0xFF, timeout);
    i2c_write(I2C0, (ram_addr.addr_l >> 0) & 0xFF, timeout);
    while(!i2c_get_status(I2C0, I2C_STATUS_EOT));
    i2c_clear_status(I2C0, I2C_STATUS_EOT);
    
    while (SUCCESS != I2C2ICB_GetStatus()) {}
}

/**
  * \brief cofigure the I2C0 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = ENABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C0, &init);
}

ErrStatus MemoryCompare(uint32_t* src, uint32_t* dst, uint32_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    #ifdef MISC_HAS_I2C2ICB0_HAS_CLK
    i2c2icb0_clk_en(ENABLE);
    #endif

    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_I2C2ICB0_CLK_DIV
    i2c2icb0_clk_div(0);
    #endif
    #endif

    #ifdef MISC_HAS_I2C2ICB0_RST
    i2c2icb0_set_rst(DISABLE);
    i2c2icb0_set_rst(ENABLE);
    #endif

    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_I2C0_CLK_DIV
    i2c0_clk_div(0);
    #endif
    #endif

    #ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
    #endif

    dst_base_addr = (uint32_t *)(0xf88000000 + 65536 - 0x200);

    RAM_ADDR ram_addr = {0};

    ram_addr.addr_l = CAL_ADDR_LO(dst_base_addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    ram_addr.addr_h = CAL_ADDR_HI(dst_base_addr);
#endif

    board_i2c0_i2c2icb0_init();

    I2C_Config();

    for (int i = 0; i < BUFSIZE; i++) {
        I2C2ICB_Write(ram_addr, write_buf[i]);
        ram_addr.addr_l += 4;
    }

    state = MemoryCompare(write_buf, dst_base_addr, BUFSIZE);

    if (SUCCESS == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
