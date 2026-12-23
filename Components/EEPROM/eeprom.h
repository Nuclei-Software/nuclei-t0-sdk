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

/*!
 * @file     eeprom.h
 * @brief    This file contains all the function prototypes for the I2C EEPROM driver
 */

#ifndef T0_EEPROM_H
#define T0_EEPROM_H

#include "t0_i2c.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief EEPROM chip model selection.
 *
 * Define exactly one of the EEPROM_MODEL_xxx macros to select the chip in use,
 * either in this file or from the build system (e.g. -DEEPROM_MODEL_24LC64).
 * If no model is defined, the driver defaults to 24LC32A (32Kbit).
 *
 * model      capacity   address bytes   page size
 * 24LC01     1Kbit      1               8
 * 24LC02     2Kbit      1               8
 * 24LC04     4Kbit      1               16
 * 24LC08     8Kbit      1               16
 * 24LC16     16Kbit     1               16
 * 24LC32A    32Kbit     2               32
 * 24LC64     64Kbit     2               32
 * 24LC128    128Kbit    2               64
 * 24LC256    256Kbit    2               64
 * 24LC512    512Kbit    2               128
 *
 * The chips with one address byte address more than 2Kbit through the block
 * bits of the slave address, so the accessible range is extended by selecting
 * another EEPROM_BLOCKx_ADDRESS as EEPROM_ADDR.
 * 24LC512 is the largest model supported by the uint16_t address of the API.
 */
#if defined(EEPROM_MODEL_24LC01)
#define EEPROM_CAPACITY_BYTES               (128U)
#define EEPROM_ADDR_BYTES                   (1U)
#define EEPROM_PAGE_SIZE                    (8U)
#elif defined(EEPROM_MODEL_24LC02)
#define EEPROM_CAPACITY_BYTES               (256U)
#define EEPROM_ADDR_BYTES                   (1U)
#define EEPROM_PAGE_SIZE                    (8U)
#elif defined(EEPROM_MODEL_24LC04)
#define EEPROM_CAPACITY_BYTES               (512U)
#define EEPROM_ADDR_BYTES                   (1U)
#define EEPROM_PAGE_SIZE                    (16U)
#elif defined(EEPROM_MODEL_24LC08)
#define EEPROM_CAPACITY_BYTES               (1024U)
#define EEPROM_ADDR_BYTES                   (1U)
#define EEPROM_PAGE_SIZE                    (16U)
#elif defined(EEPROM_MODEL_24LC16)
#define EEPROM_CAPACITY_BYTES               (2048U)
#define EEPROM_ADDR_BYTES                   (1U)
#define EEPROM_PAGE_SIZE                    (16U)
#elif defined(EEPROM_MODEL_24LC64)
#define EEPROM_CAPACITY_BYTES               (8192U)
#define EEPROM_ADDR_BYTES                   (2U)
#define EEPROM_PAGE_SIZE                    (32U)
#elif defined(EEPROM_MODEL_24LC128)
#define EEPROM_CAPACITY_BYTES               (16384U)
#define EEPROM_ADDR_BYTES                   (2U)
#define EEPROM_PAGE_SIZE                    (64U)
#elif defined(EEPROM_MODEL_24LC256)
#define EEPROM_CAPACITY_BYTES               (32768U)
#define EEPROM_ADDR_BYTES                   (2U)
#define EEPROM_PAGE_SIZE                    (64U)
#elif defined(EEPROM_MODEL_24LC512)
#define EEPROM_CAPACITY_BYTES               (65536U)
#define EEPROM_ADDR_BYTES                   (2U)
#define EEPROM_PAGE_SIZE                    (128U)
#else /* default: 24LC32A */
#define EEPROM_CAPACITY_BYTES               (4096U)
#define EEPROM_ADDR_BYTES                   (2U)
#define EEPROM_PAGE_SIZE                    (32U)
#endif

/* slave address of each block, the block bits extend the address range of the
 * chips which only send one address byte */
#define EEPROM_BLOCK0_ADDRESS              (0x50)
#define EEPROM_BLOCK1_ADDRESS              (0x52)
#define EEPROM_BLOCK2_ADDRESS              (0x54)
#define EEPROM_BLOCK3_ADDRESS              (0x56)
#define EEPROM_BLOCK4_ADDRESS              (0x58)
#define EEPROM_BLOCK5_ADDRESS              (0x5A)
#define EEPROM_BLOCK6_ADDRESS              (0x5C)
#define EEPROM_BLOCK7_ADDRESS              (0x5E)

#ifndef EEPROM_ADDR
#define EEPROM_ADDR                        EEPROM_BLOCK0_ADDRESS
#endif

#define EEPROM_ADDR_MASK_L                 (0xffU)
#define EEPROM_ADDR_MASK_H                 (((EEPROM_CAPACITY_BYTES - 1U) >> 8) & 0xffU)

/**
 * @brief Poll loop timeout of the driver, every wait of the driver is bounded by
 *        it and returns EEPROM_TIMEOUT instead of blocking forever.
 */
#ifndef EEPROM_TIMEOUT_VAL
#define EEPROM_TIMEOUT_VAL                 I2C_TIMEOUT_VAL
#endif

/**
 * @brief  EEPROM driver return status
 */
typedef enum {
    EEPROM_OK            = I2C_OK,
    EEPROM_ERROR         = I2C_ERROR,
    EEPROM_TIMEOUT       = I2C_TIMEOUT,
} EEPROM_StateTypedef;

/**
 * @brief  Write a buffer in interrupt mode.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  write_address EEPROM's internal address to write to
 * @param  buffer_size number of bytes to write
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_byte_write_int(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size);
/**
 * @brief  Read a buffer in interrupt mode.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  read_address EEPROM's internal address to read from
 * @param  buffer_size number of bytes to read
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_byte_read_int(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size);
/**
 * @brief  Read a buffer with the I2C DMA handshake.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  read_address EEPROM's internal address to read from
 * @param  buffer_size number of bytes to read
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_byte_read_dma(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size);
/**
 * @brief  Write a buffer with the I2C DMA handshake.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  write_address EEPROM's internal address to write to
 * @param  buffer_size number of bytes to write
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_byte_write_dma(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size);
/**
 * @brief  Write one byte to the I2C EEPROM.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  p_buffer pointer to the data buffer
 * @param  write_address EEPROM's internal address to write to
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_byte_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address);
/**
 * @brief  Write up to one page in a single write cycle.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  p_buffer pointer to the data buffer
 * @param  write_address EEPROM's internal address to write to
 * @param  number_of_byte number of bytes to write
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_page_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte);
/**
 * @brief  Read a buffer from the EEPROM.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  p_buffer pointer to the data buffer
 * @param  read_address EEPROM's internal address to read from
 * @param  number_of_byte number of bytes to read
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_buffer_read(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t read_address, uint16_t number_of_byte);
/**
 * @brief  Write a buffer of any length, page by page.
 * @param  i2cx pointer to the I2C peripheral base address
 * @param  p_buffer pointer to the data buffer
 * @param  write_address EEPROM's internal address to write to
 * @param  number_of_byte number of bytes to write
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_buffer_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte);
/**
 * @brief  Poll the EEPROM until the internal write cycle is done.
 * @param  i2cx pointer to the I2C peripheral base address
 * @return eeprom status
 */
EEPROM_StateTypedef eeprom_wait_standby_state(I2C_TypeDef *i2cx);
#ifdef __cplusplus
}
#endif

#endif /* _P0I2C_H */
