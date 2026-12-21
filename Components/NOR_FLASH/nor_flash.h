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
 * @file     nor_flash.h
 * @brief    This file contains all the functions prototypes for the SPI Nor-Flash firmware
 */

#ifndef T0_SPI_NOR_FLASH_H
#define T0_SPI_NOR_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "t0_sdk_hal.h"

#define DUMMY_BYTE                         0xFF

/* flash byte mode */
#define BYTE_MODE3                         0x03
#define BYTE_MODE4                         0x04

/* flash mode control byte */
#define CONTI_MODE_ENABLE                  (1<<5)
#define CONTI_MODE_DISABLE                 0xFF

#define CS_ON                              QSPI_CSMODE_MODE_HOLD
#define CS_OFF                             QSPI_CSMODE_MODE_OFF

#define FLASH_STATUS_REG1                  0x1
#define FLASH_STATUS_REG2                  0x2
#define FLASH_STATUS_REG3                  0x3

/* the follow status flag is used for wq25xx flash */
/* flash status define (used) */
#define FLASH_STATUS1_BUSY                 (0x01 << 0)
#define FLASH_STATUS1_WEN                  (0x01 << 1)

#define FLASH_STATUS2_QE                   (0x01 << 1)

/* the follow status flag is used for mx25xx flash */
#define FLASH_STATUS1_QE                   (0x01 << 6)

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
#define FLASH_PAGE_PROGRAM_QUAD            0x32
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

/* ddr read cmd */
#define FLASH_DDR_READ_DATA                0x0D
#define FLASH_DDR_READ_DUAL                0xBD
#define FLASH_DDR_READ_QUAD                0xED

/**
 * @brief  Initialize the QSPI controller for the Nor-Flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_init(QSPI_TypeDef *QSPIx);                                 /*!< QSPI init */
/**
 * @brief  Read the legacy device ID.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the device ID
 */
uint16_t spi_nor_flash_read_id(QSPI_TypeDef *QSPIx);                           /*!< Read flash ID */
/**
 * @brief  Read the JEDEC ID.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the JEDEC ID
 */
uint32_t spi_nor_flash_read_jedec_id(QSPI_TypeDef *QSPIx);                           /*!< Read flash JEDEC */
/**
 * @brief  Read one status register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  RegNo status register number (1 to 3)
 * @return the register value
 */
uint8_t spi_nor_flash_read_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo);             /*!< Read flash status register */
/**
 * @brief  Switch the flash to 4-byte address mode.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enter4_byte_mode(QSPI_TypeDef *QSPIx);                       /*!< Enter flash 4 byte modes */
/**
 * @brief  Switch the flash back to 3-byte address mode.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_exit4_byte_mode(QSPI_TypeDef *QSPIx);                        /*!< Exit flash 4 byte modes */
/**
 * @brief  Write one status register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  RegNo status register number (1 to 3)
 * @param  Status value to write
 */
void spi_nor_flash_write_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo, uint8_t Status);   /*!< write to flash status register */
/**
 * @brief  Send the write enable command.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_write_enable(QSPI_TypeDef *QSPIx);                         /*!< Enable flash write enable */
/**
 * @brief  Send the write disable command.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_write_disable(QSPI_TypeDef *QSPIx);                        /*!< flash write protection */

/**
 * @brief  Program one page and check the written data.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Command page program command
 * @param  pBuffer pointer to the data to write
 * @param  WriteAddr address to write to
 * @param  NumByteToWrite number of bytes to write
 */
void spi_nor_flash_write_check(QSPI_TypeDef *QSPIx,
                               uint16_t Command,
                               uint8_t *pBuffer,
                               uint32_t WriteAddr,
                               uint16_t NumByteToWrite);
        /*!< write data to flash with checking */
/**
 * @brief  Read data from the flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Command read command
 * @param  pBuffer pointer to the destination buffer
 * @param  ReadAddr address to read from
 * @param  NumByteToRead number of bytes to read
 */
void spi_nor_flash_read(QSPI_TypeDef *QSPIx,
                        uint16_t Command,
                        uint8_t *pBuffer,
                        uint32_t ReadAddr,
                        uint16_t NumByteToRead);
        /*!< read data from flash */
/**
 * @brief  Write data of any length, page by page.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Command page program command
 * @param  pBuffer pointer to the data to write
 * @param  WriteAddr address to write to
 * @param  NumByteToWrite number of bytes to write
 */
void spi_nor_flash_write(QSPI_TypeDef *QSPIx,
                         uint16_t Command,
                         uint8_t *pBuffer,
                         uint32_t WriteAddr,
                         uint16_t NumByteToWrite);
        /*!< Writes block of data to the FLASH */
/**
 * @brief  Program one page of the flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Command page program command
 * @param  pBuffer pointer to the data to write
 * @param  WriteAddr address to write to
 * @param  NumByteToWrite number of bytes to write
 */
void spi_nor_flash_write_page(QSPI_TypeDef *QSPIx,
                              uint16_t Command,
                              uint8_t *pBuffer,
                              uint32_t WriteAddr,
                              uint16_t NumByteToWrite);
        /*!< Writes more than one byte to the FLASH with a single WRITE
              cycle(Page WRITE sequence). The number of bytes cannot exceed
              the FLASH page size. */
/**
 * @brief  Erase the whole chip.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_erase_chip(QSPI_TypeDef *QSPIx);                           /*!< erase the whole flash chip ram */
/**
 * @brief  Erase one 4KB sector.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Addr address inside the sector
 */
void spi_nor_flash_erase_sector(QSPI_TypeDef *QSPIx, uint32_t Addr);          /*!< Erase sector flash chip ram */
/**
 * @brief  Wait until the flash leaves the busy state.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_wait_busy(QSPI_TypeDef *QSPIx);                            /*!< Wait for flash enter into idle */
/**
 * @brief  Put the flash into deep power down.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_power_down(QSPI_TypeDef *QSPIx);                            /*!< Enter power down mode */
/**
 * @brief  Release the flash from deep power down.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_wakeup(QSPI_TypeDef *QSPIx);                               /*!< wake up flash chip */
/**
 * @brief  Assert or release the flash chip select.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  CsMode CS_ON to assert, CS_OFF to release
 */
void spi_nor_flash_cs(QSPI_TypeDef *QSPIx, uint8_t CsMode);                   /*!< CS bus control */

/**
 * @brief  Enable the quad mode of a WQ25xx flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enable_quad_mode_wq25xx(QSPI_TypeDef *QSPIx);
/**
 * @brief  Enable the quad mode of a MX25xx flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enable_quad_mode_mx25xx(QSPI_TypeDef *QSPIx);

/**
 * @brief  Receive one byte, 0xFF is clocked out meanwhile.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the received byte
 */
uint8_t spi_read_byte(QSPI_TypeDef *QSPIx);
/**
 * @brief  Send one byte and wait until the transfer completes.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  TxData byte to send
 */
void spi_write_byte(QSPI_TypeDef *QSPIx, uint8_t TxData);

#ifdef __cplusplus
}
#endif

#endif
