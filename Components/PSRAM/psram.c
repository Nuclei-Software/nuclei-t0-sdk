/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/*!
 * @file     psram.c
 * @brief    APS12808L-OBMx Xccela octal DDR PSRAM driver (FIFO mode)
 *           and XIP engine frame configuration.
 */

#include <stdint.h>
#include <stddef.h>
#include "psram.h"

#define PSRAM_CS_ON(QSPIx)                 qspi_xip_cs_mode_config(QSPIx, QSPI_XIP_CSMODE_MODE_HOLD)
#define PSRAM_CS_OFF(QSPIx)                qspi_xip_cs_mode_config(QSPIx, QSPI_XIP_CSMODE_MODE_OFF)

/**
 * @brief  Initialize the PSRAM controller in FIFO (octal DDR) mode.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 */

void psram_init(QSPI_XIP_TypeDef *QSPIx)
{
    QSPI_XIP_InitTypeDef spi_init_struct;

    qspi_xip_struct_init(&spi_init_struct);
    spi_init_struct.ProtolMode = QSPI_XIP_FMT_PROTO_OCTOL;
    spi_init_struct.DataSize   = QSPI_XIP_FMT_LEN_8B;
    spi_init_struct.CPOL       = QSPI_XIP_SCKMODE_CPOL_LOW;
    spi_init_struct.CPHA       = QSPI_XIP_SCKMODE_CPHA_EDGE1;
    /* fast SCK: one 32B segment must fit tCEM (8us) */
    spi_init_struct.SCKDIV     = QSPI_XIP_SCKDIV_PRESCALER_4;
    spi_init_struct.Endian     = QSPI_XIP_FMT_ENDIAN_MSB;
    spi_init_struct.SSM        = QSPI_XIP_CR_SSM_HARD;
    spi_init_struct.DevMode    = QSPI_XIP_CR_MODE_MASTER;
    spi_init_struct.Force      = (QSPI_XIP_FORCE_EN | QSPI_XIP_FORCE_WP);
    /* controller-wide "use DQS to sync data" switch (CR bit23):
     * without it neither DDR reads capture valid data nor do writes
     * get a DQS write strobe (proven on silicon). */
    spi_init_struct.DQSMode    = QSPI_XIP_CR_DQS_MODE_ENABLE;
    spi_init_struct.CSMode     = QSPI_XIP_CSMODE_MODE_AUTO;
    qspi_xip_init(QSPIx, &spi_init_struct);
    /* DDR input sample point (delay-line taps), keep board default */
    // QSPIx->DDR_SCKSAMPLE = 5;
    /* enable XIP write */
    qspi_xip_enable_xip_write(QSPIx, ENABLE);
}

/* ==================== low-level SPI primitives ==================== */

/**
 * @brief  Send one frame of the given width and wait until it is on the wire.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  data word to send
 * @param  datawidth frame width in bits
 */
static void psram_spi_tx(QSPI_XIP_TypeDef *QSPIx, uint32_t data, uint32_t datawidth)
{
    qspi_xip_direction_config(QSPIx, QSPI_XIP_FMT_DIR_TX);
    qspi_xip_data_width_config(QSPIx, datawidth);
    while (SET == qspi_xip_get_flag(QSPIx, QSPI_XIP_STATUS_TX_FULL)) {}
    qspi_xip_send_data(QSPIx, data);
    while (SET == qspi_xip_get_flag(QSPIx, QSPI_XIP_STATUS_BUSY)) {}
}

/**
 * @brief  Receive one frame of the given width, a dummy word is clocked out.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  datawidth frame width in bits
 * @return the received word, 0 when the RX FIFO does not become ready
 */
static uint32_t psram_spi_rx(QSPI_XIP_TypeDef *QSPIx, uint32_t datawidth)
{
    uint32_t timeout = PSRAM_RX_TIMEOUT;

    qspi_xip_direction_config(QSPIx, QSPI_XIP_FMT_DIR_RX);
    qspi_xip_data_width_config(QSPIx, datawidth);
    while (SET == qspi_xip_get_flag(QSPIx, QSPI_XIP_STATUS_TX_FULL)) {}
    qspi_xip_send_data(QSPIx, 0xFF);
    while (SET == qspi_xip_get_flag(QSPIx, QSPI_XIP_STATUS_RX_EMPTY)) {
        if (0 == --timeout) {
            return 0x0U;                /* bus stuck: give up instead of hanging */
        }
    }
    return qspi_xip_receive_data(QSPIx) & 0xFFFFFFFFU;
}

/*
 * Command phase (spec 8.3): 8-bit INST is latched on the 1st CLK rising
 * edge only -> send it in SDR (1 clock on 8 lines), then re-enable DDR
 * for CA/data. Matches the XIP engine config CMD_DDR_EN=DISABLE,
 * ADDR_DDR_EN=ENABLE, DATA_DDR_EN=ENABLE.
 */
static void psram_spi_cmd(QSPI_XIP_TypeDef *QSPIx, uint8_t cmd)
{
    qspi_xip_ddr_mode_enable(QSPIx, DISABLE);
    psram_spi_tx(QSPIx, cmd, QSPI_XIP_FMT_LEN_8B);
    qspi_xip_ddr_mode_enable(QSPIx, ENABLE);
}

/*
 * Open a transaction: CS low, INST (SDR), CA field (DDR).
 * ca32 is the raw 32-bit CA field: MA or A[23:16] in bits[31:24]
 * (first byte on the wire).
 */
static void psram_begin(QSPI_XIP_TypeDef *QSPIx, uint8_t cmd, uint32_t ca32)
{
    PSRAM_CS_ON(QSPIx);
    psram_spi_cmd(QSPIx, cmd);
    psram_spi_tx(QSPIx, ca32, QSPI_XIP_FMT_LEN_32B); /* 4 bytes DDR */
}

/**
 * @brief  Insert the given number of dummy clocks.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  cycles number of dummy clock cycles
 */
static void psram_dummy_clocks(QSPI_XIP_TypeDef *QSPIx, uint32_t cycles)
{
    for (uint32_t i = 0; i < cycles / 2; i++) {
        psram_spi_tx(QSPIx, 0xFFFFFFFF, QSPI_XIP_FMT_LEN_32B);
    }
}

/**
 * @brief  Close the transaction and release the chip select.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 */
static void psram_end(QSPI_XIP_TypeDef *QSPIx)
{
    PSRAM_CS_OFF(QSPIx);
}

/**
 * @brief  Build the CA field of a memory access.
 * @param  addr memory address inside the PSRAM
 * @return the CA word with A[23:0] placed in bits[31:8]
 */
static uint32_t psram_ca_field(uint32_t addr)
{
    return (addr & 0xFFFFFFU) << 8;
}

/**
 * @brief  Issue a global reset and wait for tRST.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 */

void psram_reset(QSPI_XIP_TypeDef *QSPIx)
{
    psram_begin(QSPIx, PSRAM_CMD_GLOBAL_RESET, 0xFFFFFFFF);
    psram_end(QSPIx);
    delay_1ms(1);                       /* > tRST (2us) */
}

/**
 * @brief  Read a mode register and return the whole 32-bit frame.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  ma mode register address
 * @return the raw 32-bit frame, the value of MA is in bits[7:0]
 */
uint32_t psram_reg_read_raw(QSPI_XIP_TypeDef *QSPIx, uint8_t ma)
{
    uint32_t v;

    psram_begin(QSPIx, PSRAM_CMD_REG_READ, (uint32_t)ma << 24);
    psram_dummy_clocks(QSPIx, PSRAM_READ_DUMMY_CLK);

    /* capture a full 32-bit frame: register reads drive a 16-bit pair
     * [MA, MA+1] repeating with wrap; only full-clock frames are safe
     * in DDR mode. LSB byte of the word = value at MA. */
    qspi_xip_rx_fifo_enable(QSPIx, ENABLE);
    qspi_xip_dqs_enable(QSPIx, ENABLE);
    qspi_xip_dm_enable(QSPIx, ENABLE);
    v = psram_spi_rx(QSPIx, QSPI_XIP_FMT_LEN_32B);
    qspi_xip_dm_enable(QSPIx, DISABLE);
    qspi_xip_dqs_enable(QSPIx, DISABLE);
    qspi_xip_rx_fifo_enable(QSPIx, DISABLE);

    psram_end(QSPIx);
    return v;
}

/**
 * @brief  Read an 8-bit mode register.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  ma mode register address
 * @return the register value
 */
uint8_t psram_reg_read(QSPI_XIP_TypeDef *QSPIx, uint8_t ma)
{
    return (uint8_t)(psram_reg_read_raw(QSPIx, ma) & 0xFFU);
}

/**
 * @brief  Write an 8-bit mode register.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @param  ma mode register address
 * @param  val value to write
 */
void psram_reg_write(QSPI_XIP_TypeDef *QSPIx, uint8_t ma, uint8_t val)
{
    /* register write latency is fixed at 1: data right after CA,
     * no dummy and no DQS/DM strobe (ref ST APS6408 BSP WriteReg) */
    psram_begin(QSPIx, PSRAM_CMD_REG_WRITE, (uint32_t)ma << 24);
    psram_spi_tx(QSPIx, val, QSPI_XIP_FMT_LEN_8B);
    psram_end(QSPIx);
}

/**
 * @brief  Check the vendor ID and the density reported by the device.
 * @param  QSPIx pointer to the QSPI XIP peripheral base address
 * @return 0 when both match, -1 otherwise
 */
int psram_check_id(QSPI_XIP_TypeDef *QSPIx)
{
    uint32_t mr1 = psram_reg_read_raw(QSPIx, PSRAM_MR1);
    uint32_t mr2 = psram_reg_read_raw(QSPIx, PSRAM_MR2);

    /* wire byte0 of each frame: MR1 = [MA, MA+1] pair LSB */
    if (((mr1 & 0x1FU) != PSRAM_VENDOR_ID_APM) ||
        ((mr2 & 0x7U) != PSRAM_DENSITY_128MB)) {
        return -1;
    }
    return 0;
}

/* ==================== memory access (FIFO mode) ==================== */

/*
 * One 32B write segment (spec 8.6): 0x80 + CA, WL-1 dummy clocks, then
 * data frames with DQS/DM write strobe (CR bit23 + bit25, both proven
 * required on silicon: without them data never lands).
 */
static void psram_write_segment(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                                const uint8_t *buf)
{
    const uint32_t *w = (const uint32_t*)(uintptr_t)buf;

    psram_begin(QSPIx, PSRAM_CMD_WRITE, psram_ca_field(addr));
    psram_dummy_clocks(QSPIx, PSRAM_WRITE_DUMMY_CLK);

    qspi_xip_dqs_enable(QSPIx, ENABLE);
    qspi_xip_dm_enable(QSPIx, ENABLE);
    for (uint32_t i = 0; i < PSRAM_BURST_SEG / 4; i++) {
        /* TX/RX are symmetric: the RAW little-endian word lands buf[]
         * linearly in memory - do NOT byte-swap (proven on silicon) */
        psram_spi_tx(QSPIx, w[i], QSPI_XIP_FMT_LEN_32B);
    }
    qspi_xip_dm_enable(QSPIx, DISABLE);
    qspi_xip_dqs_enable(QSPIx, DISABLE);

    psram_end(QSPIx);
}

void psram_write(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                     const uint8_t *buf, uint32_t len)
{
    while (len >= PSRAM_BURST_SEG) {
        psram_write_segment(QSPIx, addr, buf);
        addr += PSRAM_BURST_SEG;
        buf += PSRAM_BURST_SEG;
        len -= PSRAM_BURST_SEG;
    }
}

/*
 * One 32B read segment (spec 8.5): 0x00 + CA, LC-1 dummy clocks, then
 * data out captured with DQS sync (CR bit23 + bit25 + RX FIFO).
 */
static void psram_read_segment(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                               uint8_t *buf)
{
    uint32_t *w = (uint32_t*)(uintptr_t)buf;

    psram_begin(QSPIx, PSRAM_CMD_READ, psram_ca_field(addr));
    psram_dummy_clocks(QSPIx, PSRAM_READ_DUMMY_CLK);

    qspi_xip_rx_fifo_enable(QSPIx, ENABLE);
    qspi_xip_dqs_enable(QSPIx, ENABLE);
    qspi_xip_dm_enable(QSPIx, ENABLE);
    for (uint32_t i = 0; i < PSRAM_BURST_SEG / 4; i++) {
        /* RX word packs the FIRST wire byte in bits[7:0]: a plain
         * little-endian store gives wire order directly */
        w[i] = psram_spi_rx(QSPIx, QSPI_XIP_FMT_LEN_32B);
    }
    qspi_xip_dm_enable(QSPIx, DISABLE);
    qspi_xip_dqs_enable(QSPIx, DISABLE);
    qspi_xip_rx_fifo_enable(QSPIx, DISABLE);

    psram_end(QSPIx);
}

void psram_read(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                    uint8_t *buf, uint32_t len)
{
    while (len >= PSRAM_BURST_SEG) {
        psram_read_segment(QSPIx, addr, buf);
        addr += PSRAM_BURST_SEG;
        buf += PSRAM_BURST_SEG;
        len -= PSRAM_BURST_SEG;
    }
}
