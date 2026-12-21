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
#include "nor_flash.h"

#define FLASH_JEDECID                      0XC22019
#define FLASH_PAGESIZE                     256
#define FLASH_ADDR                         0x000000

/**
  * @brief configure the SPI peripheral
  */
void spi_init(void)
{
    QSPI_InitTypeDef spi_init_struct = {0};
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_struct);
    /* QSPI3 parameter config */ /*Adjust the init sequence to prevent the "x" state */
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

void print_data(uint8_t *data)
{
    for (int i = 0; i < 16; i++) {
        printf("0x%x ", data[i]);
    }
    printf("\r\n");
}

void main(void)
{
    uint8_t write_buf[FLASH_PAGESIZE] = {0};
    uint8_t read_buf[FLASH_PAGESIZE] = {0};

#ifdef MISC_HAS_QSPI3_HAS_CLK
    qspi3_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI3_CLK_DIV
    qspi3_clk_div(0);
#endif
#ifdef MISC_HAS_QSPI3_RST
    qspi3_set_rst(DISABLE);
    qspi3_set_rst(ENABLE);
#endif

    board_qspi3_init();

    for (int i = 0; i < FLASH_PAGESIZE; i++) {
        write_buf[i] = i;
    }

    spi_init();
    qspi_force_enable(QSPI3, DISABLE, DISABLE);
    spi_nor_flash_read_jedec_id(QSPI3);
    spi_nor_flash_erase_sector(QSPI3, FLASH_ADDR);
    spi_nor_flash_write_page(QSPI3, FLASH_PAGE_PROGRAM, write_buf, FLASH_ADDR, FLASH_PAGESIZE);

    spi_nor_flash_read(QSPI3, FLASH_DDR_READ_DATA, read_buf, FLASH_ADDR, FLASH_PAGESIZE);
    if (0 == memcmp(write_buf, read_buf, FLASH_PAGESIZE)) {
        printf("1 line data cmp pass\n");
    } else {
        printf("1 line data cmp error\n");
        simulation_fail();
        printf("write_buf : ");
        print_data(write_buf);
        printf("read_buf  : ");
        print_data(read_buf);
        while (1) {}
    }

    spi_init();
    memset(read_buf,0x00,FLASH_PAGESIZE);
    spi_nor_flash_read(QSPI3, FLASH_DDR_READ_DUAL, read_buf, FLASH_ADDR, FLASH_PAGESIZE);
    if (0 == memcmp(write_buf, read_buf, FLASH_PAGESIZE)) {
        printf("2 line data cmp pass\n");
    } else {
        printf("2 line data cmp error\n");
        simulation_fail();
        printf("write_buf : ");
        print_data(write_buf);
        printf("read_buf  : ");
        print_data(read_buf);
        while (1) {}
    }

    spi_init();
    memset(read_buf,0x00,FLASH_PAGESIZE);
    qspi_force_enable(QSPI3, DISABLE, DISABLE);
    spi_nor_flash_enable_quad_mode_wq25xx(QSPI3);

    spi_nor_flash_read(QSPI3, FLASH_DDR_READ_QUAD, read_buf, FLASH_ADDR, FLASH_PAGESIZE);

    if (0 == memcmp(write_buf, read_buf, FLASH_PAGESIZE)) {
        printf("4 line data cmp pass\n");
    } else {
        printf("4 line data cmp error\n");
        simulation_fail();
        printf("write_buf : ");
        print_data(write_buf);
        printf("read_buf  : ");
        print_data(read_buf);
        while (1) {}
    }

    spi_init();
    simulation_pass();

    while (1) {}
}
