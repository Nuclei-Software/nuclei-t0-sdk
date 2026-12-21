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
#include <inttypes.h>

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
uint32_t *src_base_addr = NULL;
uint32_t read_buf[BUFSIZE] = {0};
volatile ErrStatus state = ERROR;

typedef struct {
    uint32_t addr_l;
    uint32_t addr_h;
} RAM_ADDR;

int8_t I2C2iCB_WriteCmd(uint8_t cmd, uint32_t timeout)
{
    i2c_write(I2C2, cmd, timeout);
    i2c_start(I2C2);
    i2c_write_en(I2C2);
    /* wait for dev addr send over */
    while(!i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH));
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);

    return 0;
}

ErrStatus I2C2ICB_GetStatus()
{
    uint8_t status;
    uint32_t timeout = 0xFFFFFFFF;
    I2C2iCB_WriteCmd(I2C2ICB_REQ_STATUS_CMD, timeout);
    i2c_set_rx_size(I2C2, CMDLEN);
    i2c_read_en(I2C2);
    i2c_read(I2C2, &status, timeout);
    i2c_read(I2C2, &status, timeout);
    i2c_read(I2C2, &status, timeout);
    i2c_read(I2C2, &status, timeout);
    while(!i2c_get_status(I2C2, I2C_STATUS_EOT));
    i2c_clear_status(I2C2, I2C_STATUS_EOT);

    if ((status & I2C2ICB_BUS_ERR) || !(status & I2C2ICB_HAS_RESPONSE)) {
        return ERROR;
    } else {
        return SUCCESS;
    }
}

I2C_StateTypedef I2C2ICB_Read(RAM_ADDR ram_addr, uint32_t* data)
{
    uint32_t timeout = 0xFFFFFFFF;

    I2C2iCB_WriteCmd(I2C2ICB_ADDR_RWCMD_H, timeout);
    i2c_set_tx_size(I2C2, CMDLEN);
    i2c_write(I2C2, (ram_addr.addr_h >> 24) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_h >> 16) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_h >> 8) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_h >> 0) & 0xFF, timeout);
    while(!i2c_get_status(I2C2, I2C_STATUS_EOT));
    i2c_clear_status(I2C2, I2C_STATUS_EOT);

    I2C2iCB_WriteCmd(I2C2ICB_ADDR_RCMD_L, timeout);
    i2c_set_tx_size(I2C2, CMDLEN);
    i2c_write(I2C2, (ram_addr.addr_l >> 24) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_l >> 16) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_l >> 8) & 0xFF, timeout);
    i2c_write(I2C2, (ram_addr.addr_l >> 0) & 0xFF, timeout);
    while(!i2c_get_status(I2C2, I2C_STATUS_EOT));
    i2c_clear_status(I2C2, I2C_STATUS_EOT);

    do{
        if(!timeout--) {
            return I2C_TIMEOUT;
            break;
        }
    } while (SUCCESS != I2C2ICB_GetStatus());

    I2C2iCB_WriteCmd(I2C2ICB_READ_DATA_CMD, timeout);
    i2c_set_rx_size(I2C2, CMDLEN);
    i2c_read_en(I2C2);
    i2c_read(I2C2, (uint8_t*)data + 3, timeout);
    i2c_read(I2C2, (uint8_t*)data + 2, timeout);
    i2c_read(I2C2, (uint8_t*)data + 1, timeout);
    i2c_read(I2C2, (uint8_t*)data + 0, timeout);
    while(!i2c_get_status(I2C2, I2C_STATUS_EOT));
    i2c_clear_status(I2C2, I2C_STATUS_EOT);
}

/**
  * \brief cofigure the I2C2 interfaces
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
    i2c_init(I2C2, &init);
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

void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SCL_IOF_IVAL, I2C2_SCL_PAD_SEL, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SCL_IOF_OVAL, I2C2_SCL_PAD_SEL, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SDA_IOF_IVAL, I2C2_SDA_PAD_SEL, I2C2_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SDA_IOF_OVAL, I2C2_SDA_PAD_SEL, I2C2_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C2_SCL_PAD_SEL, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C2_SDA_PAD_SEL, I2C2_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SCL_IOF_IVAL, I2C2ICB0_I2C2ICB_SCL_PAD_SEL, I2C2ICB0_I2C2ICB_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SCL_IOF_OVAL, I2C2ICB0_I2C2ICB_SCL_PAD_SEL, I2C2ICB0_I2C2ICB_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SDA_IOF_IVAL, I2C2ICB0_I2C2ICB_SDA_PAD_SEL, I2C2ICB0_I2C2ICB_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SDA_IOF_OVAL, I2C2ICB0_I2C2ICB_SDA_PAD_SEL, I2C2ICB0_I2C2ICB_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SCL_PAD_SEL, I2C2ICB0_I2C2ICB_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C2ICB0_I2C2ICB_SDA_PAD_SEL, I2C2ICB0_I2C2ICB_SDA_HS_SEL, 0, 0);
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
    #ifdef MISC_HAS_I2C2_CLK_DIV
    i2c2_clk_div(0);
    #endif
    #endif

    #ifdef MISC_HAS_I2C2_HAS_CLK
    i2c2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C2_RST
    i2c2_set_rst(DISABLE);
    i2c2_set_rst(ENABLE);
    #endif

    i2c0_clk_en(ENABLE);
    i2c1_clk_en(ENABLE);
    i2c3_clk_en(ENABLE);

    // access inner-ram, must enable g2d0 and jpeg0 clock
    g2d0_clk_en(ENABLE);

    jpeg0_clk_en(ENABLE);
    jpeg0_set_rst(DISABLE);
    jpeg0_set_rst(ENABLE);

    dcmi0_clk_en(DISABLE);
    dcmi0_set_rst(ENABLE);

    iomux_config();

    I2C_Config();

    I2C_StateTypedef i2c_state;
    uint32_t per_num = 4;
    uint64_t per_addr [] = {0xF9c28009C,    //per_g0(i2c0)
                            0xF9c28109C,    //per_g1(i2c1)
                            0xF9c46009C,    //per_g2(i2c2)
                            0xF9c46109C};   //per_g3(i2c3)

    uint32_t ram_num = 17;
    uint64_t test_base[] = {0xF9A000000,    //sys_cache_sram
                            0xFA0000000,    //sys_cache_port0(xip0)
                            // 0xFC0000000,    //sys_cache_port1(gmc)
                            // 0x000000000,    //sys_cache_port2(ddr)
                            0xF8800FF00,    //local mem(from_main_to_hsm)
                            0xF98100000,    //cluster2_core0 local mem
                            0xF98110000,    //cluster2_core1 local mem
                            0xF8C000000,    //brom_mem
                            0xF8C100000,    //efuse_pr
                            0xF8C200000,    //acryp_ram
                            0xF9C010000,    //bkup_ram_mem
                            0xF9E010000,    //disp0_ram
                            0xF9E020000,    //dcmi0_ram
                            0xF9E030000,    //g2d0_ram
                            0xF9E040000,    //jpeg0_ram
                            0xF9E060000,    //nacc0_ram
                            0xF9E080000,    //xkan0_ram
                            0xF9E090000,    //xkan1_ram
                            0xF9E0A0000,    //xkan2_ram
                            0xF9E100000,    //fft0_ram
                            0xF9E200000};   //flt_macc0_ram

    for(int i = 0; i < per_num; i++) {
        printf("per reg 0x%01X%08X\r\n", (uint32_t)(test_base[i] >> 32), (uint32_t)per_addr[i]);
        src_base_addr = ADDR32P(per_addr[i]);

        RAM_ADDR ram_addr = {0};
        ram_addr.addr_l = CAL_ADDR_LO(src_base_addr);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        ram_addr.addr_h = CAL_ADDR_HI(src_base_addr);
    #endif
        for (int i = 0; i < 1; i++) {
            i2c_state = I2C2ICB_Read(ram_addr, &read_buf[i]);
            ram_addr.addr_l += 4;
            if(i2c_state == I2C_TIMEOUT) {
                goto end;
            }
            if(read_buf[i] != 0x00030002) {
                simulation_fail();
            }
        }
    }

    for(int i = 0; i < ram_num; i++) {
        uint32_t high_part = (uint32_t)(test_base[i] >> 32);
        uint32_t low_part = (uint32_t)test_base[i];
        if (high_part != 0) {
            printf("test sram 0x%01X%08X\r\n", high_part, low_part);
        } else {
            printf("test sram 0x%08X\r\n", low_part);
        }

        src_base_addr = ADDR32P(test_base[i]);
        uint32_t *ptmp_data = src_base_addr;
        for(int i = 0; i < BUFSIZE; i++) {
            *ptmp_data++ = ((uint32_t)(i * 4 + 0) << 24 | (uint32_t)(i * 4 + 1) << 16 | (uint32_t)(i * 4 + 2) << 8 | (uint32_t)(i * 4 + 3));
        }

        RAM_ADDR ram_addr = {0};

        ram_addr.addr_l = CAL_ADDR_LO(src_base_addr);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        ram_addr.addr_h = CAL_ADDR_HI(src_base_addr);
    #endif

        for (int i = 0; i < BUFSIZE; i++) {
            i2c_state = I2C2ICB_Read(ram_addr, &read_buf[i]);
            ram_addr.addr_l += 4;
            if(i2c_state == I2C_TIMEOUT) {
                goto end;
            }
        }
        state |= MemoryCompare(src_base_addr, read_buf, BUFSIZE);
    }

end:
    if (SUCCESS == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}