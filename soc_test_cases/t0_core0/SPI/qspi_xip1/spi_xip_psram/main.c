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
 * @brief SPI qspi_xip1 PSRAM (APS12808L-OBMx octal DDR) test case,
 *        FIFO-mode driver test via the PSRAM component plus XIP-engine
 *        array test through the direct-mapped window.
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

#define PSRAM_MFID_APM                     0x0DU /* MR1[4:0]: AP Memory vendor ID */
#define MR8_HYBRID_WRAP32                  0x05U /* MR8 default: hybrid wrap 32 */
#define MR8_WRAP_1K                        0x03U /* MR8 test value : wrap 1K */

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
 * @brief Configure the XIP engine g_qspi_read frame: command phase SDR,
 *        address + data phase octal DDR, with 4 dummy clocks.
 * @param cmd_code  Read command code (e.g. PSRAM_SYNC_READ)
 * @param proto     Line protocol, use QSPI_XIP_OCTOL_LINE
 */
void xip_rx_timing_config(uint32_t cmd_code, uint32_t proto)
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
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto = (proto & DADA_PROTO_LO);
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto_hi = (proto & DADA_PROTO_HI) ? ENABLE : DISABLE;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_cmd_code = cmd_code;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_code = 0x00;
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_pad_cnt = 4;

    qspi_xip_timing_config(QSPI_XIP1, &xip_timing);

    xip_ddr_en.CMD_DDR_EN = DISABLE;
    xip_ddr_en.ADDR_DDR_EN = ENABLE;
    xip_ddr_en.DATA_DDR_EN = ENABLE;
    qspi_xip_ddr_enable(QSPI_XIP1, xip_ddr_en);
}

/**
 * @brief Configure the XIP engine g_qspi_write frame: command phase SDR,
 *        address + data phase octal DDR, with wpad_cnt dummy clocks.
 * @param cmd_code  Write command code (e.g. PSRAM_SYNC_WRITE)
 * @param proto     Line protocol, use QSPI_XIP_OCTOL_LINE
 * @param wpad_cnt  Write dummy clocks after CA (WL-1 for burst writes)
 */
void xip_tx_timing_config(uint32_t cmd_code, uint32_t proto, uint32_t wpad_cnt)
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
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto = (proto & DADA_PROTO_LO);
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_data_proto_hi = (proto & DADA_PROTO_HI) ? ENABLE : DISABLE;

    xip_timing.QSPI_XIP_FFMT1_u.bit_ffmt1.spi_wcmd_code = cmd_code;
    xip_timing.QSPI_XIP_FFMT1_u.bit_ffmt1.spi_wpad_cnt = wpad_cnt;
    qspi_xip_timing_config(QSPI_XIP1, &xip_timing);

    xip_ddr_en.CMD_DDR_EN = DISABLE;
    xip_ddr_en.ADDR_DDR_EN = ENABLE;
    xip_ddr_en.DATA_DDR_EN = ENABLE;
    qspi_xip_ddr_enable(QSPI_XIP1, xip_ddr_en);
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

/*
 * Mode register access via XIP engine:
 * command 0x40/0xC0, 32-bit CA field with MA in the low byte,
 * register g_qspi_read latency = LC (pad 4), register g_qspi_write latency = 1 (pad 0).
 */

/**
 * @brief Read one PSRAM mode register via the XIP engine.
 * @param reg  Register address (low byte of CA field, e.g. MODE_REG8).
 * @return 8-bit register value latched by the PSRAM.
 */
uint8_t psram_xip_reg_read(uint8_t reg)
{
    qspi_xip_enable(QSPI_XIP1, DISABLE);
    xip_rx_timing_config(REG_READ_CMD, QSPI_XIP_OCTOL_LINE);
    qspi_xip_enable(QSPI_XIP1, ENABLE);
    /* first byte returned on the wire (Data0) is the register content */
    return *(volatile uint8_t *)(QSPI_XIP1_MEM_BASE + reg);
}

/**
 * @brief Write one PSRAM mode register via the XIP engine.
 * @param reg  Register address (low byte of CA field, e.g. MODE_REG8).
 * @param val  8-bit value to program.
 */
void psram_xip_reg_write(uint8_t reg, uint8_t val)
{
    qspi_xip_enable(QSPI_XIP1, DISABLE);
    /* register g_qspi_write latency is fixed at 1: data starts right after address */
    xip_tx_timing_config(REG_WRITE_CMD, QSPI_XIP_OCTOL_LINE, 0);
    qspi_xip_enable(QSPI_XIP1, ENABLE);
    /* first byte on the wire (Data0) is the value latched by the PSRAM */
    *(volatile uint8_t *)(QSPI_XIP1_MEM_BASE + reg) = val;
}

/**
 * @brief Exercise PSRAM mode-register R/W through the XIP engine,
 *        and restore the default MR8 burst setting before returning.
 */
void spi_xip_reg_test(void)
{
    uint8_t mr0, mr1, mr2, mr8, rd;

    printf("====== psram xip reg test ======\r\n");

    mr0 = psram_xip_reg_read(MODE_REG0);
    mr1 = psram_xip_reg_read(MODE_REG1);
    mr2 = psram_xip_reg_read(MODE_REG2);
    mr8 = psram_xip_reg_read(MODE_REG8);

    printf("psram MR0:0x%x MR1:0x%x MR2:0x%x MR8:0x%x\r\n", mr0, mr1, mr2, mr8);

    /* MR8 g_qspi_write-readback: verifies both register g_qspi_write and g_qspi_read path.
     * MR8[2:0] burst length is R/W in real chip, so any value roundtrips. */
    psram_xip_reg_write(MODE_REG8, MR8_WRAP_1K);
    rd = psram_xip_reg_read(MODE_REG8);
    printf("psram MR8 g_qspi_write 0x%x readback 0x%x\r\n", MR8_WRAP_1K, rd);
    if (rd != MR8_WRAP_1K) {
        printf("psram MR8 g_qspi_write readback error\r\n");
        simulation_fail();
        while (1) {}
    }
    printf("psram reg g_qspi_write pass\r\n");
    /* restore burst setting to default (hybrid wrap 32) before array access */
    psram_xip_reg_write(MODE_REG8, MR8_HYBRID_WRAP32);
    rd = psram_xip_reg_read(MODE_REG8);
    if (rd != MR8_HYBRID_WRAP32) {
        printf("psram MR8 restore readback error\r\n");
        simulation_fail();
        while (1) {}
    }
    printf("psram reg g_qspi_write readback pass\r\n");

    /* vendor id: info only. Simulation model MR defaults may differ from
     * real chip (real chip returns 0x0D = AP Memory). */
    if ((mr1 & 0x1FU) != PSRAM_MFID_APM) {
        printf("psram vendor id 0x%x != 0x%x (model default, info only)\r\n",
               mr1 & 0x1FU, PSRAM_MFID_APM);
    } else {
        printf("psram vendor id check pass\r\n");
    }

    qspi_xip_enable(QSPI_XIP1, DISABLE);
}

/**
 * @brief Exercise PSRAM array R/W in octal-DDR XIP mode through the
 *        direct-mapped window, comparing a full-page g_qspi_write against readback.
 */
void spi_xip_psram_x8_test(void)
{
    spi_xip_reg_test();
    printf("====== psram xip x8 data test ======\r\n");
    for (int i = 0; i < PSRAM_PAGESIZE; i++) {
        g_qspi_psram_write_buf[i] = (0xff - i);
    }
    memset(g_qspi_psram_read_buf, 0x00, PSRAM_PAGESIZE);

    qspi_xip_enable(QSPI_XIP1, DISABLE);
    qspi_xip_force_enable(QSPI_XIP1, DISABLE, DISABLE);

    xip_tx_timing_config(PSRAM_SYNC_WRITE, QSPI_XIP_OCTOL_LINE, 4);
    qspi_xip_enable(QSPI_XIP1, ENABLE);
    memcpy((void *)QSPI_XIP1_MEM_BASE, g_qspi_psram_write_buf, PSRAM_PAGESIZE);
    qspi_xip_enable(QSPI_XIP1, DISABLE);

    xip_rx_timing_config(PSRAM_SYNC_READ, QSPI_XIP_OCTOL_LINE);
    qspi_xip_enable(QSPI_XIP1, ENABLE);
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

    qspi_xip_enable(QSPI_XIP1, DISABLE);
}

/**
 * @brief Exercise PSRAM in FIFO mode via the PSRAM component driver:
 *        soft reset, vendor/ID check, 32B and 256B g_qspi_write/g_qspi_read compare.
 */
static void psram_fifo_test(void)
{
    uint8_t mr0, mr1, mr2;

    printf("====== psram FIFO reg test ======\r\n");

    psram_init(QSPI_XIP1);
    /* soft reset: clear stuck state, registers back to defaults */
    psram_reset(QSPI_XIP1);

    /* identity: MR1 vendor APM + MR2 density 128Mb (register g_qspi_read
     * streams the 16-bit pair [MA, MA+1], byte0 = MA value) */
    mr0 = psram_reg_read(QSPI_XIP1, PSRAM_MR0);
    mr1 = psram_reg_read(QSPI_XIP1, PSRAM_MR1);
    mr2 = psram_reg_read(QSPI_XIP1, PSRAM_MR2);
    printf("psram MR0=0x%x, MR1=0x%x, MR2=0x%x\n",
           mr0, mr1, mr2);
    if (0 != psram_check_id(QSPI_XIP1)) {
        printf("psram ID check FAIL\n");
        simulation_fail();
        while (1) {}
    }
    printf("psram ID check pass\n");

    printf("====== psram FIFO x8 data test ======\r\n");
    /* 32B g_qspi_write/g_qspi_read compare */
    for (int i = 0; i < 32; i++) {
        g_qspi_psram_write_buf[i] = (uint8_t)i;
        g_qspi_psram_read_buf[i] = 0;
    }
    psram_write(QSPI_XIP1, 0x00, g_qspi_psram_write_buf, 32);
    psram_read(QSPI_XIP1, 0x00, g_qspi_psram_read_buf, 32);
    if (0 != memcmp(g_qspi_psram_write_buf, g_qspi_psram_read_buf, 32)) {
        printf("psram 32B FIFO test FAIL\n");
        print_data(g_qspi_psram_write_buf);
        print_data(g_qspi_psram_read_buf);
        simulation_fail();
        while (1) {}
    }
    printf("psram 32B FIFO test pass\n");

    /* 256B full page g_qspi_write/g_qspi_read compare */
    for (int i = 0; i < PSRAM_PAGESIZE; i++) {
        g_qspi_psram_write_buf[i] = (uint8_t)(0xFF - i);
        g_qspi_psram_read_buf[i] = 0;
    }
    psram_write(QSPI_XIP1, 0x00, g_qspi_psram_write_buf, PSRAM_PAGESIZE);
    psram_read(QSPI_XIP1, 0x00, g_qspi_psram_read_buf, PSRAM_PAGESIZE);
    if (0 != memcmp(g_qspi_psram_write_buf, g_qspi_psram_read_buf, PSRAM_PAGESIZE)) {
        printf("psram 256B FIFO test FAIL\n");
        print_data(g_qspi_psram_write_buf);
        print_data(g_qspi_psram_read_buf);
        simulation_fail();
        while (1) {}
    }
    printf("psram 256B FIFO test pass\n");
}

/**
 * @brief Entry point for this test case: clocks/reset/init, XIP-mode test,
 *        FIFO-mode test, then report PASS.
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

    /* XIP mode test */
    spi_xip_psram_x8_test();

    /* FIFO mode test */
    psram_fifo_test();

    simulation_pass();

    while (1) {}
}
