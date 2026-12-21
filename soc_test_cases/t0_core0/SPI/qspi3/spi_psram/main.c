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

#define PSRAM_READ                         0x03
#define PSRAM_FAST_READ                    0x0B
#define PSRAM_FAST_READ_QUAD               0xEB
#define PSRAM_WRITE                        0x02
#define PSRAM_QUAD_WRITE                   0x38
#define PSRAM_WRAP_READ                    0x8B
#define PSRAM_WRAP_WRITE                   0x82
#define PSRAM_REG_READ                     0xB5
#define PSRAM_REG_WRITE                    0xB1
#define PSRAM_ENTER_QMODE                  0x35
#define PSRAM_EXIT_QMODE                   0xF5
#define PSRAM_RESET_EN                     0x66
#define PSRAM_RESET                        0x99
#define PSRAM_SET_BURST_LEN                0xC0
#define PSRAM_DEVICE_ID                    0x9F

#define PSRAM_ID_MFID                      0xd
#define PSRAM_ID_KGD                       0x5d
#define PSRAM_ID_EID                       0x00

#define SPI_CS_ON                          (qspi_cs_mode_config(QSPI3, QSPI_CSMODE_MODE_HOLD))
#define SPI_CS_OFF                         (qspi_cs_mode_config(QSPI3, QSPI_CSMODE_MODE_OFF))

#define PAGESIZE                           256
#define Dummy_Byte                         0xFF

/**
  * @brief configure the SPI peripheral
  */
void spi_init(void)
{
    QSPI_InitTypeDef spi_init_struct = {0};
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_struct);

    spi_init_struct.ProtolMode = QSPI_FMT_PROTO_SINGLE;
    spi_init_struct.DataSize = QSPI_FMT_LEN_8B;
    spi_init_struct.CPOL = QSPI_SCKMODE_CPOL_LOW;
    spi_init_struct.CPHA = QSPI_SCKMODE_CPHA_EDGE1;
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    spi_init_struct.Endian = QSPI_FMT_ENDIAN_MSB;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;
    spi_init_struct.DevMode = QSPI_CR_MODE_MASTER;

    qspi_init(QSPI3, &spi_init_struct);
}

void spi_write_byte(uint8_t txdata)
{
    qspi_direction_config(QSPI3, QSPI_FMT_DIR_TX);
    while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_TX_FULL)) {}
    qspi_send_data(QSPI3, txdata);
    while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_BUSY)) {}
}

uint8_t spi_read_byte(void)
{
    uint8_t rxdata = 0;
    qspi_direction_config(QSPI3, QSPI_FMT_DIR_RX);
    qspi_send_data(QSPI3, Dummy_Byte);
    while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_RX_EMPTY)) {}
    rxdata = qspi_receive_data(QSPI3) & 0xFF;
    return rxdata;
}

void spi_read_id(void)
{
    SPI_CS_ON;
    spi_write_byte(PSRAM_DEVICE_ID);

    spi_write_byte(0x00);
    spi_write_byte(0x00);
    spi_write_byte(0x00);
    printf("MFID:%#x\n",spi_read_byte());
    printf("KGD:%#x\n",spi_read_byte());
    printf("EID:%#x\n",spi_read_byte());
    SPI_CS_OFF;
}

void spi_quad(void)
{
    SPI_CS_ON;
    spi_write_byte(PSRAM_ENTER_QMODE);
    SPI_CS_OFF;
}

void spi_exit_quad(void)
{
    SPI_CS_ON;
    QSPI3->FMT |= QSPI_FMT_PROTO_QUAD;
    spi_write_byte(PSRAM_EXIT_QMODE);
    SPI_CS_OFF;
}

void spi_page_write(uint8_t cmd, uint8_t *buf, uint32_t addr)
{
    SPI_CS_ON;
    uint32_t value = QSPI3->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;
    if (PSRAM_QUAD_WRITE == cmd) {
        QSPI3->FMT = value | QSPI_FMT_PROTO_QUAD;
    } else if (PSRAM_WRITE == cmd) {
        QSPI3->FMT = value | QSPI_FMT_PROTO_SINGLE;
    }
    spi_write_byte(cmd);
    spi_write_byte(addr >> 16);
    spi_write_byte(addr >> 8);
    spi_write_byte(addr);
    for (int i = 0; i < PAGESIZE; i++) {
        spi_write_byte(buf[i]);
    }
    SPI_CS_OFF;
}

void spi_page_read(uint8_t cmd, uint8_t *buf, uint32_t addr)
{
    SPI_CS_ON;
    spi_write_byte(cmd);
    uint32_t value = QSPI3->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;
    if (PSRAM_FAST_READ_QUAD == cmd) {
        QSPI3->FMT = value | QSPI_FMT_PROTO_QUAD;
    }else if (PSRAM_READ == cmd) {
        QSPI3->FMT = value | QSPI_FMT_PROTO_SINGLE;
    }
    spi_write_byte(addr >> 16);
    spi_write_byte(addr >> 8);
    spi_write_byte(addr);

    if (PSRAM_FAST_READ_QUAD == cmd) {
        for (int i = 0; i < 3; i++) {
            spi_write_byte(0x00);
        }
    }
    for (int i = 0; i < PAGESIZE; i++) {
        buf[i] = spi_read_byte();
    }
    SPI_CS_OFF;
}

void print_data(uint8_t *data)
{
    for (int i = 0; i < 16; i++) {
        printf("0x%x ", data[i]);
    }
    printf("\r\n");
}

void main(void)
{
    uint8_t g_qspi_write[PAGESIZE] = {0};
    uint8_t g_qspi_read[PAGESIZE] = {0};

    #ifdef MISC_HAS_QSPI3_HAS_CLK
    qspi3_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI3_RST
    qspi3_set_rst(DISABLE);
    qspi3_set_rst(ENABLE);
    #endif

    board_qspi3_init();

    for (int i = 0; i < PAGESIZE; i++) {
        g_qspi_write[i] = i;
    }
    spi_init();
    spi_read_id();

    memset(g_qspi_read, 0x00, PAGESIZE);
    spi_page_write(PSRAM_WRITE, g_qspi_write, 0x0);
    spi_page_read(PSRAM_READ, g_qspi_read, 0x0);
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
    spi_quad();

    QSPI3->FORCE &= ~(QSPI_FORCE_EN | QSPI_FORCE_WP);
    spi_page_write(PSRAM_QUAD_WRITE, g_qspi_write, 0x100);
    spi_page_read(PSRAM_FAST_READ_QUAD, g_qspi_read, 0x100);
    if (0 == memcmp(g_qspi_write, g_qspi_read, 256)) {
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

    spi_init();
    spi_exit_quad();
    simulation_pass();

    while (1) {}
}
