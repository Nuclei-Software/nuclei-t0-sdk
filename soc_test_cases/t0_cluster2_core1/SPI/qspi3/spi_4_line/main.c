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

#define ARRAYSIZE                          (10)

volatile uint32_t g_qspi_send_n = 0, receive_n = 0;
uint8_t g_qspi_QSPI3_send_array[ARRAYSIZE] = {0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA};
uint8_t g_qspi_QSPI4_send_array[ARRAYSIZE] = {0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA};
uint8_t g_qspi_QSPI3_receive_array[ARRAYSIZE] = {0};
uint8_t g_qspi_QSPI4_receive_array[ARRAYSIZE] = {0};

/**
  * @brief configure the SPI peripheral
  */
void spi_config(void)
{
    QSPI_InitTypeDef spi_init_struct;
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_struct);
    /* QSPI4 parameter config */  /*Adjust the init sequence to prevent the "x" state */
    spi_init_struct.ProtolMode = QSPI_FMT_PROTO_QUAD;
    spi_init_struct.DataSize = QSPI_FMT_LEN_8B;
    spi_init_struct.CPOL = QSPI_SCKMODE_CPOL_LOW;
    spi_init_struct.CPHA = QSPI_SCKMODE_CPHA_EDGE2;
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    spi_init_struct.Endian = QSPI_FMT_ENDIAN_MSB;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;
    spi_init_struct.DevMode = QSPI_CR_MODE_SLAVE;
    qspi_init(QSPI4, &spi_init_struct);
    /* QSPI3 parameter config */
    spi_init_struct.DevMode = QSPI_CR_MODE_MASTER;
    qspi_init(QSPI3, &spi_init_struct);
    }

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
ErrStatus qspi_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void main(void)
{
    int state0 = 0;
    int state1 = 0;

    #ifdef MISC_HAS_QSPI3_HAS_CLK
    qspi3_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI3_RST
    qspi3_set_rst(DISABLE);
    qspi3_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_QSPI4_HAS_CLK
    qspi4_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI4_RST
    qspi4_set_rst(DISABLE);
    qspi4_set_rst(ENABLE);
    #endif

    board_qspi3_qspi4_init_v2();

    /* SPI configure */
    spi_config();
    qspi_direction_config(QSPI3, QSPI_FMT_DIR_TX);
    qspi_direction_config(QSPI4, QSPI_FMT_DIR_RX);
    /* wait for transmit complete */
    while (g_qspi_send_n < ARRAYSIZE) {
        while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_TX_FULL)) {}
        qspi_send_data(QSPI3, g_qspi_QSPI3_send_array[g_qspi_send_n++]);
        while (SET == qspi_get_flag(QSPI4, QSPI_STATUS_RX_EMPTY)) {}
        g_qspi_QSPI4_receive_array[receive_n++] = qspi_receive_data(QSPI4);
    }
    if (qspi_memory_compare(g_qspi_QSPI4_receive_array, g_qspi_QSPI3_send_array, ARRAYSIZE)) {
        state0 = 1;
    }

    g_qspi_send_n = 0;
    receive_n = 0;

     /* Switch the direction */
    qspi_direction_config(QSPI3, QSPI_FMT_DIR_RX);
    qspi_direction_config(QSPI4, QSPI_FMT_DIR_TX);
    /* wait for transmit complete */
    while (g_qspi_send_n < ARRAYSIZE) {
        while (SET == qspi_get_flag(QSPI4, QSPI_STATUS_TX_FULL)) {}
        qspi_send_data(QSPI4, g_qspi_QSPI4_send_array[g_qspi_send_n]);
        while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_TX_FULL)) {}
        qspi_send_data(QSPI3, g_qspi_QSPI3_send_array[g_qspi_send_n++]);
        while (SET == qspi_get_flag(QSPI3, QSPI_STATUS_RX_EMPTY)) {}
        g_qspi_QSPI3_receive_array[receive_n++] = qspi_receive_data(QSPI3);
    }
    if (qspi_memory_compare(g_qspi_QSPI3_receive_array, g_qspi_QSPI4_send_array, ARRAYSIZE)) {
        state1 = 1;
    }

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
