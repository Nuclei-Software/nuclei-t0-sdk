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
#include "nuclei_sdk_hal.h"

#define AES_TEXT_SIZE                      256 /* 16 x 16, 16 blocks */

#define sFLASH_ID                          0XEF7019
#ifndef QSPI_XIP2_FRTDEC_XIP_BASE
#define QSPI_XIP2_FRTDEC_XIP_BASE          QSPI_FLASH_BASE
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
#define PAGESIZE                           256
#define SPI_CS_ON                          (qspi_xip_cs_mode_config(QSPI_XIP2, QSPI_XIP_CSMODE_MODE_HOLD))
#define SPI_CS_OFF                         (qspi_xip_cs_mode_config(QSPI_XIP2, QSPI_XIP_CSMODE_MODE_OFF))

#ifdef QSPI_XIP2_SCK_PAD_SEL

#endif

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
#ifndef CFG_SIMULATION
    for (int i = 0; i < 3; i++) {
        printf("JEDEC[%d]:%#x\n", i, spi_read_byte());
    }
#else
    for (int i = 0; i < 3; i++) {
        spi_read_byte();
    }
#endif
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

void spi_enter4_byte_mode(void)
{
	SPI_CS_ON;
	spi_write_byte(FLASH_ENABLE4_BYTE_ADDR);
	SPI_CS_OFF;
}

void spi_exit4_byte_mode(void)
{
	SPI_CS_ON;
	spi_write_byte(FLASH_EXIT4_BYTE_ADDR);
	SPI_CS_OFF;
}

void spi_erase4_byte(uint8_t cmd, uint32_t addr)
{
    spi_write_enable();
	SPI_CS_ON;
	spi_write_byte(cmd);
	// spi_write_byte(addr >> 24);
	spi_write_byte(addr >> 16);
	spi_write_byte(addr >> 8);
	spi_write_byte(addr);
	SPI_CS_OFF;
    spi_wip();
}

void spi_page_write4_byte(uint8_t *buf, uint32_t addr)
{
    spi_write_enable();
	SPI_CS_ON;
	spi_write_byte(FLASH_PAGE_PROGRAM);
	// spi_write_byte(addr >> 24);
	spi_write_byte(addr >> 16);
	spi_write_byte(addr >> 8);
	spi_write_byte(addr);
    for (int i = 0; i < PAGESIZE; i++) {
	    spi_write_byte(buf[i]);
    }
	SPI_CS_OFF;
    spi_wip();
}

void spi_page_read4_byte(uint8_t *buf, uint32_t addr)
{
	SPI_CS_ON;
	spi_write_byte(FLASH_FAST_READ_DATA);
	// spi_write_byte(addr >> 24);
	spi_write_byte(addr >> 16);
	spi_write_byte(addr >> 8);
	spi_write_byte(addr);
    spi_write_byte(Dummy_Byte);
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
    xip_timing.QSPI_XIP_FFMT_u.bit_ffmt.spi_addr_len = QSPI_XIP_3BYTE_MODE;//QSPI_XIP_4BYTE_MODE;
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
	    printf("%#x\r\n", data[i]);
    }
}

void frtdec_in_data_get(uint8_t *ciphertext, uint8_t *frtdec_data, uint32_t len)
{
    for (uint32_t i = 0; i < len/16; i++) {
	    for (int j = 0; j < 16; j++) {
            frtdec_data[15 - j + i * 16] = ciphertext[j + i * 16];
        }
    }
}

void frtdec_out_data_transfer(uint8_t *plaintext, uint8_t *frtdec_data, uint32_t len)
{
    for (uint32_t i = 0; i < len/16; i++) {
	    for (int j = 0; j < 16; j++) {
            plaintext[15 - j + i * 16] = frtdec_data[j + i * 16];
        }
    }
}

void main(void)
{
    #ifdef MISC_HAS_QSPI_XIP2_HAS_CLK
    qspi_xip2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI_XIP2_RST
    qspi_xip2_set_rst(DISABLE);
    qspi_xip2_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI_XIP2_FRTDEC_HAS_CLK
    qspi_xip2_frtdec_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI_XIP2_FRTDEC_RST
    qspi_xip2_frtdec_set_rst(DISABLE);
    qspi_xip2_frtdec_set_rst(ENABLE);
    #endif

#ifdef QSPI_XIP2_SCK_PAD_SEL
    board_qspi_init_v2();
#endif

    FRTDEC_RegionConfigTypedef regionConfig = {0};
    uint32_t *rd_data = 0;
    uint8_t Ciphertext[AES_TEXT_SIZE] =  {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
                                          0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
                                          0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
                                          0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
                                          0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
                                          0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
                                          0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
                                          0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
                                          0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
                                          0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
                                          0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
                                          0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
                                          0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
                                          0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
                                          0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
                                          0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,};
    uint8_t ciphertext_frtdec_in[AES_TEXT_SIZE] = {0};
    /* data get from online calculator */
    uint8_t plaintext[AES_TEXT_SIZE] = {0x79, 0x9C, 0xC5, 0xD3, 0x30, 0x31, 0x65, 0x1F, 0x0B, 0xC4, 0xF2, 0xD5, 0x45, 0x24, 0x75, 0x7B,
                                        0xA2, 0x36, 0xB5, 0xE7, 0x80, 0xA7, 0xDA, 0x43, 0x61, 0x05, 0x8E, 0x2E, 0x7B, 0xB1, 0x5A, 0xD7,
                                        0x0D, 0x9A, 0xD2, 0x43, 0x55, 0x2A, 0x4C, 0x7C, 0x73, 0xE6, 0x2A, 0x7A, 0x3A, 0xDA, 0x3C, 0x72,
                                        0x81, 0xAB, 0x7B, 0x84, 0x88, 0x25, 0x47, 0x4D, 0xF5, 0xB1, 0x7A, 0x83, 0xE7, 0xF6, 0xE1, 0x34,

                                        0x8D, 0x24, 0x50, 0xEC, 0x96, 0x72, 0x9A, 0xD3, 0x4E, 0x3A, 0x07, 0xE6, 0x01, 0xEB, 0xC0, 0xDD,
                                        0xFE, 0x8F, 0x3C, 0x6F, 0xA6, 0x17, 0x56, 0x47, 0x04, 0x22, 0x7D, 0xBF, 0xC9, 0x39, 0x87, 0x8B,
                                        0x6A, 0xE3, 0x99, 0xBF, 0xDD, 0x6B, 0xEE, 0x07, 0x4A, 0xE4, 0x48, 0x7A, 0x44, 0x04, 0x1E, 0xFE,
                                        0x56, 0xB0, 0xA1, 0x6C, 0x0C, 0x3A, 0x9F, 0xC6, 0x69, 0xD4, 0xB5, 0x91, 0xE2, 0x2E, 0x1E, 0x03,

                                        0x7A, 0x35, 0xBA, 0x7F, 0x09, 0x50, 0xC6, 0xE5, 0x59, 0xF5, 0xFB, 0xFB, 0xBC, 0x4C, 0xCD, 0x18,
                                        0xA9, 0x29, 0x4F, 0xC3, 0x55, 0xAD, 0x63, 0x70, 0x09, 0x44, 0x83, 0x9E, 0x73, 0x81, 0x98, 0x67,
                                        0xD0, 0xB2, 0xC0, 0x12, 0xC9, 0xD4, 0x91, 0xF0, 0xCD, 0x95, 0x51, 0x50, 0x61, 0x55, 0xCA, 0xC9,
                                        0x4C, 0xDD, 0x4B, 0xDB, 0x00, 0x96, 0x01, 0x6E, 0x8B, 0x21, 0x28, 0x40, 0x8E, 0xA2, 0x00, 0xCC,

                                        0x53, 0xCB, 0x61, 0xC5, 0xA5, 0x2F, 0x9E, 0xCE, 0x07, 0x33, 0x2E, 0xA3, 0x5E, 0x63, 0xD4, 0x07,
                                        0xE3, 0x24, 0xB6, 0x81, 0x81, 0xD3, 0x13, 0xBF, 0x85, 0xDE, 0xFC, 0xBA, 0x08, 0x67, 0x0E, 0xDE,
                                        0xD4, 0xDB, 0xFE, 0x2B, 0x7F, 0xB0, 0x57, 0x4D, 0xD7, 0x15, 0x27, 0x47, 0xF1, 0x0A, 0x33, 0x3A,
                                        0x86, 0x3F, 0x5C, 0xA5, 0x93, 0xAF, 0x4B, 0xAC, 0x00, 0xFD, 0xBD, 0x13, 0x0B, 0xC4, 0x7D, 0xBE};
    uint8_t AES128key[16] = {0x09, 0xcf, 0x4f, 0x3c, 0xab, 0xf7, 0x15, 0x88,
                             0x28, 0xae, 0xd2, 0xa6, 0x2b, 0x7e, 0x15, 0x16}; /* key size 128 bits */
    uint8_t plaintext_frtdec_out[AES_TEXT_SIZE] = {0};
    uint8_t g_qspi_read[AES_TEXT_SIZE] = {0};
    uint8_t IV[16] = {0};
    uint8_t region_num = 0;
    uint8_t keycrc = 0;
    uint8_t keycrcip = 0;

    spi_init();
    spi_read_jedec();

    frtdec_algo_config(QSPI_XIP2_FRTDEC, FRTDEC_RF_CR_ALGO_SEL_AES);
    regionConfig.Op_Mode = FRTDEC_RF_R0CFGR_MODE_DATA_ONLY;
    regionConfig.Fm_Ver = 0x1000;
    regionConfig.Start_Addr = 0x100;    /* low 12bit & high 4 bit ignore */
    regionConfig.End_Addr = 0x1000;
    regionConfig.Nonce0 = 0x01234567;
    regionConfig.Nonce1 = 0x89abcdef;
    regionConfig.Key = AES128key;
    regionConfig.Region_Num = FRTDEC_DECRYPTION_REGION_0;
    frtdec_region_config(QSPI_XIP2_FRTDEC, &regionConfig);

    frtdec_region_cmd(QSPI_XIP2_FRTDEC, FRTDEC_DECRYPTION_REGION_0, ENABLE);
    keycrcip = frtdec_get_key_crc(QSPI_XIP2_FRTDEC, FRTDEC_DECRYPTION_REGION_0);
    keycrc = frtdec_cal_key_crc((uint32_t*)(AES128key));
    /* g_qspi_write the encrypted data to region */
    memset(g_qspi_read, 0x00, AES_TEXT_SIZE);
    spi_enter4_byte_mode();
    spi_erase4_byte(FLASH_SECTOR_ERASE, 0x0);
    frtdec_in_data_get(Ciphertext, ciphertext_frtdec_in, AES_TEXT_SIZE);
    spi_page_write4_byte(ciphertext_frtdec_in, 0x0);

    /* g_qspi_read out the decrypted data by XIP mode */
    xip_rx_timing_config(FLASH_FAST_READ_DATA, QSPI_XIP_SINGLE_LINE);
    qspi_xip_enable(QSPI_XIP2, ENABLE);
    rd_data = (uint32_t*)(plaintext_frtdec_out);
    for (int i = 0; i < 256; i += 4) {
        rd_data[i/4] = REG32(QSPI_XIP2_FRTDEC_XIP_BASE + i);
    }
    frtdec_out_data_transfer(g_qspi_read, plaintext_frtdec_out, AES_TEXT_SIZE);

    if (0 != memcmp(plaintext, g_qspi_read, AES_TEXT_SIZE)) {
        printf("data cmp error\n");
        print_data(g_qspi_read);
        delay_1ms(2);
        simulation_fail();
        while (1) {}
    }
    qspi_xip_enable(QSPI_XIP2, DISABLE);
    spi_exit4_byte_mode();
    spi_init();

    if (keycrcip == keycrc) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
