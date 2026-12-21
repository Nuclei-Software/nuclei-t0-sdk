/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file  psram.h
 * @brief APM APS12808L-OBMx (Xccela octal DDR PSRAM) driver over
 *        QSPI_XIP FIFO mode, plus XIP-engine frame configuration.
 *        Reference: APM Octal PSRAM Datasheet Rev 3.4.
 *
 * Protocol model (per spec):
 *  - 8.3  INST is latched on the 1st CLK rising edge only (SDR, 8 lines,
 *         1 clock); CA[31:0] follows in DDR (2 clocks).
 *  - 8.5  Read : data out after LC clocks (MR0[4:2], default '010 = 5)
 *         -> host inserts LC-1 = 4 dummy clocks.
 *  - 8.6  Write: data in after WL clocks (MR4[7:5], default '010 = 5),
 *         strobed by DQS/DM -> host inserts WL-1 = 4 dummy clocks and
 *         enables the DQS write strobe (CR bit23 DQS_MODE + bit25
 *         DQS_DM_EN) around the data frames.
 *  - 8.7  Register access: latency 1 (write) / LC (read). Register read
 *         returns a 16-bit pair [MA, MA+1] repeating with wrap.
 *  - 8.2/Table 27 tCEM: CE# low max 8us -> bursts are segmented at 32
 *         bytes (default hybrid wrap 32) and SCK must stay fast enough
 *         for one segment (see psram_init).
 *  - 7.2  Global reset F0h: all registers back to defaults, tRST 2us.
 *
 * Byte order (empirically proven on silicon):
 *  - FIFO TX and RX are symmetric: raw little-endian words on both
 *    directions give linear byte streams - do NOT byte-swap.
 *  - CA field: MA or A[23:16] must sit in bits[31:24] of the CA word.
 *  - FIFO RX word: the first byte on the wire lands in bits[7:0].
 */

#ifndef PSRAM_H
#define PSRAM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "t0_sdk_hal.h"

/* ------------------------------------------ PSRAM command set (spec 8.4) ------------------------------------------ */
#define PSRAM_CMD_READ                     0x00U /* burst read (MR8 setting) */
#define PSRAM_CMD_WRITE                    0x80U /* burst write (MR8 setting) */
#define PSRAM_CMD_REG_READ                 0x40U
#define PSRAM_CMD_REG_WRITE                0xC0U
#define PSRAM_CMD_GLOBAL_RESET             0xF0U

/* mode registers (spec Table 5, page 17) */
#define PSRAM_MR0                          0x00U /* R/W: LT[5], LC[4:2], DS[1:0] */
#define PSRAM_MR1                          0x01U /* R : ULP[7], Vendor ID[4:0] */
#define PSRAM_MR2                          0x02U /* R : GB[7], DevID[4:3], Density[2:0] */
#define PSRAM_MR3                          0x03U /* R : RBXen[7], VCC[6], SRF[5] */
#define PSRAM_MR4                          0x04U /* R/W: WL[7:5], RF[2], PASR[1:0] */
#define PSRAM_MR8                          0x08U /* R/W: RBX[2], BT[1], BL[0] */

#define PSRAM_VENDOR_ID_APM                0x0DU /* MR1[4:0] = 01101 = APM */
#define PSRAM_DENSITY_128MB                0x05U /* MR2[2:0] = '101 = 128Mb */

/* MR8 burst length (BT=0 hybrid wrap) */
#define PSRAM_MR8_HYBRID_WRAP32            0x05U
#define PSRAM_MR8_WRAP_1K                  0x03U

/* default latencies after power-up / global reset (LC=5, WL=5) */
#define PSRAM_READ_DUMMY_CLK               4
#define PSRAM_WRITE_DUMMY_CLK              4

/* segment a burst so one CE# low period keeps inside tCEM (8us) and
 * matches the default hybrid wrap 32. len for Write/Read must be a
 * multiple of this. */
#define PSRAM_BURST_SEG                    32

/* RX guard timeout (bus cycles) so the driver never hangs forever */
#define PSRAM_RX_TIMEOUT                   10000000U

/**
 * @brief  Init the QSPI_XIP controller for FIFO-mode PSRAM access
 *
 * SCK = PCLK/4: one 32B segment must stay inside tCEM (8us).
 *
 * @param  QSPIx QSPI_XIP instance, e.g. QSPI_XIP1
 * @return None
 */
void psram_init(QSPI_XIP_TypeDef *QSPIx);

/**
 * @brief  PSRAM global reset (F0h): registers back to defaults
 *
 * Restores LC=5, WL=5, hybrid wrap 32; waits tRST (>= 2us).
 *
 * @param  QSPIx QSPI_XIP instance
 * @return None
 */
void psram_reset(QSPI_XIP_TypeDef *QSPIx);

/**
 * @brief  Read one mode register (spec 8.7)
 *
 * Register reads stream a 16-bit pair [MA, MA+1]; this returns the
 * byte at MA.
 *
 * @param  QSPIx QSPI_XIP instance
 * @param  ma    mode register address, PSRAM_MR0 .. PSRAM_MR8
 * @return register value at MA
 */
uint8_t psram_reg_read(QSPI_XIP_TypeDef *QSPIx, uint8_t ma);

/**
 * @brief  Raw 32-bit capture of a register read (diagnostic use)
 *
 * @param  QSPIx QSPI_XIP instance
 * @param  ma    mode register address
 * @return 4 wire bytes; LSB byte = value at MA
 */
uint32_t psram_reg_read_raw(QSPI_XIP_TypeDef *QSPIx, uint8_t ma);

/**
 * @brief  Write one mode register (spec 8.7)
 *
 * Register write latency is fixed at 1: no dummy, no DQS/DM strobe.
 *
 * @param  QSPIx QSPI_XIP instance
 * @param  ma    mode register address
 * @param  val   value to write
 * @return None
 */
void psram_reg_write(QSPI_XIP_TypeDef *QSPIx, uint8_t ma, uint8_t val);

/**
 * @brief  Write to PSRAM memory
 *
 * len must be a multiple of PSRAM_BURST_SEG; one CS-low transaction
 * per 32B segment.
 *
 * @param  QSPIx QSPI_XIP instance
 * @param  addr  byte address, multiple of 4 (spec 8.1 even address)
 * @param  buf   data to write, len bytes
 * @param  len   length in bytes, multiple of PSRAM_BURST_SEG
 * @return None
 */
void psram_write(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                 const uint8_t *buf, uint32_t len);

/**
 * @brief  Read from PSRAM memory
 *
 * len must be a multiple of PSRAM_BURST_SEG; one CS-low transaction
 * per 32B segment.
 *
 * @param  QSPIx QSPI_XIP instance
 * @param  addr  byte address, multiple of 4
 * @param  buf   read buffer, len bytes
 * @param  len   length in bytes, multiple of PSRAM_BURST_SEG
 * @return None
 */
void psram_read(QSPI_XIP_TypeDef *QSPIx, uint32_t addr,
                uint8_t *buf, uint32_t len);

/**
 * @brief  Identity check: MR1 vendor == APM and MR2 density == 128Mb
 *
 * @param  QSPIx QSPI_XIP instance
 * @return 0 check pass, -1 check fail
 */
int psram_check_id(QSPI_XIP_TypeDef *QSPIx);

#ifdef __cplusplus
}
#endif

#endif
