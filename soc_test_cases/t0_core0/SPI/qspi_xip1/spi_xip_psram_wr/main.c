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

/**
 * @file main.c
 * @brief SPI qspi_xip1 PSRAM (APS12808L-OBMx octal DDR) g_qspi_write/g_qspi_read test case,
 *        exercising XIP engine with simultaneous g_qspi_read/g_qspi_write timing config.
 * @date 2026-11-10
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"
#include "psram.h"

/* APS12808L-OBMx Xccela OPI PSRAM command codes */
#define PSRAM_SYNC_WRITE                   0x80U
#define PSRAM_SYNC_READ                    0x00U
#define REG_READ_CMD                       0x40U /* Mode Register Read */
#define REG_WRITE_CMD                      0xC0U /* Mode Register Write */

/* APS12808L-OBMx mode registers (MA = low byte of CA field) */
#define MODE_REG0                          0x00U /* R/W: LT/LC/Drive */
#define MODE_REG1                          0x01U /* R : vendor ID MFID */
#define MODE_REG2                          0x02U /* R : KGD/density/Gen */
#define MODE_REG8                          0x08U /* R/W: burst type/length */

#ifndef QSPI_XIP1_MEM_BASE
#ifdef QSPI_XIP1_FRTDEC_XIP_BASE
#define QSPI_XIP1_MEM_BASE                 QSPI_XIP1_FRTDEC_XIP_BASE
#else
#define QSPI_XIP1_MEM_BASE                 QSPI_FLASH_BASE
#endif
#endif

#define PSRAM_PAGESIZE                     256

uint8_t g_qspi_psram_write_buf[PSRAM_PAGESIZE] = {0};
uint8_t g_qspi_psram_read_buf[PSRAM_PAGESIZE] = {0};

/**
 * @brief Configure the SPI QSPI_XIP1 peripheral for octal-DDR OPI mode.
 */
void spi_init(void)
{
    QSPI_XIP_InitTypeDef spixip_init_struct = {0};
    /* deinitialize SPI and the parameters */
    qspi_xip_struct_init(&spixip_init_struct);

    spixip_init_struct.ProtolMode = QSPI_XIP_OCTOL_LINE;
    spixip_init_struct.DataSize = QSPI_XIP_FMT_LEN_8B;
    spixip_init_struct.CPOL = QSPI_XIP_SCKMODE_CPOL_LOW;
    spixip_init_struct.CPHA = QSPI_XIP_SCKMODE_CPHA_EDGE1;
    spixip_init_struct.SCKDIV = QSPI_XIP_SCKDIV_PRESCALER_4;
    spixip_init_struct.Endian = QSPI_XIP_FMT_ENDIAN_MSB;
    spixip_init_struct.SSM = QSPI_XIP_CR_SSM_HARD;
    spixip_init_struct.DevMode = QSPI_XIP_CR_MODE_MASTER;
    spixip_init_struct.Force = (QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    spixip_init_struct.DQSMode = QSPI_XIP_CR_DQS_MODE_ENABLE;
    qspi_xip_init(QSPI_XIP1, &spixip_init_struct);
    qspi_xip_enable_xip_write(QSPI_XIP1, ENABLE);
}

/**
 * @brief Configure the XIP engine with both g_qspi_read (CMD=0x00, pad=4)
 *        and g_qspi_write (WCMD=0x80, wpad=4) timing frames, all DDR on
 *        address and data phases, then enable the engine.
 */
void xip_timing_config(void)
{
    QSPI_XIP_TimingTypedef xip_timing;
    QSPI_XIP_DdrEnableTypedef xip_ddr_en = {0};
    xip_timing.QSPI_XIP_FFMT_u.reg_ffmt = 0;
    xip_timing.QSPI_XIP_FFMT1_u.reg_ffmt1 = 0;

    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_en = ENABLE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_endina_f = QSPI_XIP_ENDIAN_MSB;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_addr_len = QSPI_XIP_4BYTE_MODE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_proto = QSPI_XIP_OCTOL_LINE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_addr_proto = QSPI_XIP_OCTOL_LINE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto = (QSPI_XIP_OCTOL_LINE & DADA_PROTO_LO);
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto_hi = (QSPI_XIP_OCTOL_LINE & DADA_PROTO_HI) ? ENABLE : DISABLE;

    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_code = PSRAM_SYNC_READ;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_code = 0x00;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_cnt = 4;

    xip_timing.QSPI_XIP_FFMT1_u.bit_ffmt1.spi_wcmd_code = PSRAM_SYNC_WRITE;
    xip_timing.QSPI_XIP_FFMT1_u.bit_ffmt1.spi_wpad_cnt = 4;

    qspi_xip_timing_config(QSPI_XIP1, &xip_timing);

    xip_ddr_en.CMD_DDR_EN = DISABLE;
    xip_ddr_en.ADDR_DDR_EN = ENABLE;
    xip_ddr_en.DATA_DDR_EN = ENABLE;
    qspi_xip_ddr_enable(QSPI_XIP1, xip_ddr_en);
    qspi_xip_enable(QSPI_XIP1, ENABLE);
}

/**
 * @brief Dump the first 16 bytes of a buffer over printf.
 * @param data  Buffer to print.
 */
void print_data(uint8_t *data)
{
    for (int i = 0; i < 16; i++) {
        printf("0x%x ", data[i]);
    }
    printf("\r\n");
}

/**
 * @brief Entry point for this g_qspi_write/g_qspi_read test: clocks/reset/init,
 *        full-page g_qspi_write followed by full-page readback through the
 *        XIP window, then compare and report PASS/FAIL.
 */
void main(void)
{
#ifdef MISC_HAS_QSPI_XIP1_HAS_CLK
    qspi_xip1_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI_XIP1_RST
    qspi_xip1_set_rst(DISABLE);
    qspi_xip1_set_rst(ENABLE);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    board_qspi_init();

    spi_init();

    printf("====== psram xip x8 data test ======\r\n");
    for (int i = 0; i < PSRAM_PAGESIZE; i++) {
        g_qspi_psram_write_buf[i] = (0xff - i);
    }
    memset(g_qspi_psram_read_buf, 0x00, PSRAM_PAGESIZE);

    qspi_xip_force_enable(QSPI_XIP1, DISABLE, DISABLE);

    xip_timing_config();

    memcpy((void *)QSPI_XIP1_MEM_BASE, g_qspi_psram_write_buf, PSRAM_PAGESIZE);
    memcpy(g_qspi_psram_read_buf, (void *)QSPI_XIP1_MEM_BASE, PSRAM_PAGESIZE);

    if (0 == memcmp(g_qspi_psram_write_buf, g_qspi_psram_read_buf, PSRAM_PAGESIZE)) {
        printf("8 line XIP g_qspi_read data cmp pass\n");
    } else {
        printf("8 line XIP g_qspi_read data cmp error\n");
        simulation_fail();
        printf("g_qspi_write : ");
        print_data(g_qspi_psram_write_buf);
        printf("g_qspi_read  : ");
        print_data(g_qspi_psram_read_buf);
        while (1) {}
    }

    simulation_pass();

    while (1) {}
}
