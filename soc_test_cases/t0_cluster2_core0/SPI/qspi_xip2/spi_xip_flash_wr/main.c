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

#define sFLASH_ID                          0XEF7019

#ifndef QSPI_XIP2_MEM_BASE
#ifdef QSPI_XIP2_FRTDEC_XIP_BASE
#define QSPI_XIP2_MEM_BASE                 QSPI_XIP2_FRTDEC_XIP_BASE
#else
#define QSPI_XIP2_MEM_BASE                 QSPI_FLASH_BASE
#endif
#endif

/* flash operation cmd instruction */
#define FLASH_WRITE_ENABLE                 0x06
#define FLASH_WRITE_DISABLE                0x04
#define FLASH_READ_STATUS_REG1             0x05
#define FLASH_READ_STATUS_REG2             0x35
#define FLASH_READ_STATUS_REG3             0x15
#define FLASH_WRITE_STATUS_REG1            0x01
#define FLASH_WRITE_STATUS_REG2            0x31
#define FLASH_WRITE_STATUS_REG3            0x11
#define FLASH_READ_DATA                    0x03
#define FLASH_FAST_READ_DATA               0x0B
#define FLASH_FAST_READ_DUAL               0x3B
#define FLASH_FAST_READ_QUAD               0x6B
#define FLASH_PAGE_PROGRAM                 0x02
#define FLASH_BLOCK_ERASE                  0xD8
#define FLASH_SECTOR_ERASE                 0x20
#define FLASH_CHIP_ERASE                   0xC7
#define FLASH_POWER_DOWN                   0xB9
#define FLASH_RELEASE_POWER_DOWN           0xAB
#define FLASH_DEVICE_ID                    0xAB
#define FLASH_MANUFACT_DEVICE_ID           0x90
#define FLASH_JEDEC_DEVICE_ID              0x9F
#define FLASH_ENABLE4_BYTE_ADDR            0xB7
#define FLASH_EXIT4_BYTE_ADDR              0xE9

/* WIP(busy) flag */
#define WIP_Flag                           0x01
#define Dummy_Byte                         0xFF

#define SPI_CS_ON                          (qspi_xip_cs_mode_config(QSPI_XIP2, QSPI_XIP_CSMODE_MODE_HOLD))
#define SPI_CS_OFF                         (qspi_xip_cs_mode_config(QSPI_XIP2, QSPI_XIP_CSMODE_MODE_OFF))

#define PAGESIZE                           256
uint8_t g_qspi_write[PAGESIZE] = {0};
uint8_t g_qspi_read[PAGESIZE] = {0};
/**
  * @brief configure the SPI peripheral
  */
void spi_init(void)
{
    QSPI_XIP_InitTypeDef spixip_init_struct = {0};
    /* deinitilize SPI and the parameters */
    qspi_xip_struct_init(&spixip_init_struct);

    spixip_init_struct.ProtolMode = QSPI_XIP_FMT_PROTO_SINGLE;
    spixip_init_struct.DataSize = QSPI_XIP_FMT_LEN_8B;
    spixip_init_struct.CPOL = QSPI_XIP_SCKMODE_CPOL_LOW;
    spixip_init_struct.CPHA = QSPI_XIP_SCKMODE_CPHA_EDGE1;
    spixip_init_struct.SCKDIV = QSPI_XIP_SCKDIV_PRESCALER_8;
    spixip_init_struct.Endian = QSPI_XIP_FMT_ENDIAN_MSB;
    spixip_init_struct.SSM = QSPI_XIP_CR_SSM_HARD;
    spixip_init_struct.DevMode = QSPI_XIP_CR_MODE_MASTER;
    spixip_init_struct.Force = (QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    qspi_xip_init(QSPI_XIP2, &spixip_init_struct);
}

void spi_write_byte(uint8_t txdata)
{
    qspi_xip_direction_config(QSPI_XIP2, QSPI_XIP_FMT_DIR_TX);
    while (SET == qspi_xip_get_flag(QSPI_XIP2, QSPI_XIP_STATUS_TX_FULL)) {}
    qspi_xip_send_data(QSPI_XIP2, txdata);
    while (SET == qspi_xip_get_flag(QSPI_XIP2, QSPI_XIP_STATUS_BUSY)) {}
}

uint8_t spi_read_byte(void)
{
    uint8_t rxdata = 0;
    qspi_xip_direction_config(QSPI_XIP2, QSPI_XIP_FMT_DIR_RX);
    qspi_xip_send_data(QSPI_XIP2, Dummy_Byte);
    while (SET == qspi_xip_get_flag(QSPI_XIP2, QSPI_XIP_STATUS_RX_EMPTY)) {}
    rxdata = qspi_xip_receive_data(QSPI_XIP2) & 0xFF;
    return rxdata;
}

void spi_read_jedec(void)
{
    SPI_CS_ON;
    spi_write_byte(FLASH_JEDEC_DEVICE_ID);
    for (int i = 0; i < 3; i++) {
        printf("JEDEC[%d]:%#x\n", i, spi_read_byte());
    }
    SPI_CS_OFF;
}

void spi_wip(void)
{
    uint8_t temp = 0;
    SPI_CS_ON;
    spi_write_byte(FLASH_READ_STATUS_REG1);
    do {
        temp = spi_read_byte() & WIP_Flag;
    } while (temp);
    SPI_CS_OFF;
}

void spi_write_enable(void)
{
    SPI_CS_ON;
    spi_write_byte(FLASH_WRITE_ENABLE);
    SPI_CS_OFF;
}

void spi_quad(void)
{
    uint32_t value = QSPI_XIP2->FMT;
    value &= ~QSPI_XIP_FMT_PROTO_MASK;
    QSPI_XIP2->FMT = value | QSPI_XIP_FMT_PROTO_SINGLE;
    spi_write_enable();
    SPI_CS_ON;
    spi_write_byte(FLASH_WRITE_STATUS_REG2);
    spi_write_byte(0x1 << 1);
    SPI_CS_OFF;
    spi_wip();
}

void spi_erase(uint8_t cmd, uint32_t addr)
{
    spi_write_enable();
    SPI_CS_ON;
    spi_write_byte(cmd);
    spi_write_byte(addr >> 16);
    spi_write_byte(addr >> 8);
    spi_write_byte(addr);
    SPI_CS_OFF;
    spi_wip();
}

void spi_page_write(uint8_t cmd, uint8_t *buf, uint32_t addr)
{
    spi_write_enable();
    SPI_CS_ON;
    spi_write_byte(cmd);
    spi_write_byte(addr >> 16);
    spi_write_byte(addr >> 8);
    spi_write_byte(addr);
    for (int i = 0; i < PAGESIZE; i++) {
        spi_write_byte(buf[i]);
    }
    SPI_CS_OFF;
    spi_wip();
}

void spi_page_read(uint8_t cmd, uint8_t *buf, uint32_t addr)
{
    SPI_CS_ON;
    spi_write_byte(cmd);
    spi_write_byte(addr >> 16);
    spi_write_byte(addr >> 8);
    spi_write_byte(addr);
    spi_write_byte(Dummy_Byte);
    uint32_t value = QSPI_XIP2->FMT;
    value &= ~QSPI_XIP_FMT_PROTO_MASK;
    if (FLASH_FAST_READ_DUAL == cmd) {
        QSPI_XIP2->FMT = value | QSPI_XIP_FMT_PROTO_DUAL;
    }
    if (FLASH_FAST_READ_QUAD == cmd) {
        QSPI_XIP2->FMT = value | QSPI_XIP_FMT_PROTO_QUAD;
    }
    for (int i = 0; i < PAGESIZE; i++) {
        buf[i] = spi_read_byte();
    }
    SPI_CS_OFF;
}

void xip_rx_timing_config(uint32_t cmd_code, uint32_t data_proto)
{
    QSPI_XIP_TimingTypedef xip_timing;
    xip_timing.QSPI_XIP_FFMT_u.reg_ffmt = 0;
    xip_timing.QSPI_XIP_FFMT1_u.reg_ffmt1 = 0;

    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_en = ENABLE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_endina_f = QSPI_XIP_ENDIAN_MSB;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_addr_len = QSPI_XIP_3BYTE_MODE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_proto = QSPI_XIP_SINGLE_LINE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_addr_proto = QSPI_XIP_SINGLE_LINE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto = data_proto;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_code = cmd_code;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_code = 0x00;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_cnt = 8;

    qspi_xip_timing_config(QSPI_XIP2, &xip_timing);
}

void print_data(uint8_t *data)
{
    for (int i = 0; i < 16; i++) {
        printf("0x%x ", data[i]);
    }
    printf("\r\n");
}

/* spi xip g_qspi_read-g_qspi_write flash via normal mode */
void spi_normal_mode_test(void) {
    for (int i = 0; i < PAGESIZE; i++) {
        g_qspi_write[i] = i;
    }

    spi_erase(FLASH_SECTOR_ERASE, 0x0);
    spi_page_write(FLASH_PAGE_PROGRAM, g_qspi_write, 0x0);
    spi_page_read(FLASH_FAST_READ_DATA, g_qspi_read, 0x0);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("1 line data cmp pass\n");
    } else {
        printf("1 line data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }

    memset(g_qspi_read, 0x00, PAGESIZE);

    spi_page_read(FLASH_FAST_READ_DUAL, g_qspi_read, 0x0);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("2 line data cmp pass\n");
    } else {
        printf("2 line data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }

    memset(g_qspi_read, 0x00, PAGESIZE);
    spi_quad();
    QSPI_XIP2->FORCE &= ~(QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    spi_page_read(FLASH_FAST_READ_QUAD, g_qspi_read, 0x0);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("4 line data cmp pass\n");
    } else {
        printf("4 line data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }
}

/* spi xip g_qspi_read-g_qspi_write flash via xip mode */
void spi_xip_mode_test(void) {
    xip_rx_timing_config(FLASH_FAST_READ_DATA, QSPI_XIP_SINGLE_LINE);
    qspi_xip_enable(QSPI_XIP2, ENABLE);
    memcpy(g_qspi_read, (void*)QSPI_XIP2_MEM_BASE, PAGESIZE);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("1 line XIP g_qspi_read data cmp pass\n");
    } else {
        printf("1 line XIP g_qspi_read data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }

    memset(g_qspi_read, 0x00, PAGESIZE);
    QSPI_XIP2->FORCE = 3;
    xip_rx_timing_config(FLASH_FAST_READ_DUAL, QSPI_XIP_DUAL_LINE);
    qspi_xip_enable(QSPI_XIP2, ENABLE);
    memcpy(g_qspi_read, (void*)QSPI_XIP2_MEM_BASE, PAGESIZE);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("2 line XIP g_qspi_read data cmp pass\n");
    } else {
        printf("2 line XIP g_qspi_read data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }

    /* duad proto need to send cmd to flash via normal mode */
    qspi_xip_enable(QSPI_XIP2, DISABLE);
    spi_quad();
    QSPI_XIP2->FORCE &= ~(QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    memset(g_qspi_read, 0x00, PAGESIZE);

    xip_rx_timing_config(FLASH_FAST_READ_QUAD, QSPI_XIP_QUAD_LINE);
    qspi_xip_enable(QSPI_XIP2, ENABLE);
    memcpy(g_qspi_read, (void*)QSPI_XIP2_MEM_BASE, PAGESIZE);
    if (0 == memcmp(g_qspi_write, g_qspi_read, PAGESIZE)) {
        printf("4 line XIP g_qspi_read data cmp pass\n");
    } else {
        printf("4 line XIP g_qspi_read data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_write);
        printf("g_qspi_read  : ");
        print_data(g_qspi_read);
        while (1) {}
    }

    qspi_xip_enable(QSPI_XIP2, DISABLE);
}

void main(void)
{
#ifdef MISC_HAS_QSPI_XIP2_HAS_CLK
    qspi_xip2_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI_XIP2_CLK_DIV
    qspi_xip2_clk_div(0);
#endif
#ifdef MISC_HAS_QSPI_XIP2_RST
    qspi_xip2_set_rst(DISABLE);
    qspi_xip2_set_rst(ENABLE);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    board_qspi_init_v2();
    printf("xip start...\n");
    spi_init();
    spi_read_jedec();

    spi_normal_mode_test();

    spi_xip_mode_test();

    spi_init();
    simulation_pass();

    while (1) {}
}
