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
 * @file     nor_flash.c
 * @brief    This file provides all the SPI Nor-Flash access functions
 */

/* Includes ------------------------------------------------------------------*/
#include "nor_flash.h"
#include "t0_qspi.h"
/**
 * @brief  Set the QSPI clock divider.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Speed clock divider value
 */
static void spi_div_set(QSPI_TypeDef *QSPIx, uint8_t Speed);
/**
 * @brief  Exchange one byte with the flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Txdata byte to send
 * @return the received byte
 */
static uint8_t spi_readwrite(QSPI_TypeDef *QSPIx, uint8_t Txdata);
/**
 * @brief  Receive a buffer from the flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  RxData pointer to the destination buffer
 * @param  Counts number of bytes to receive
 */
static uint8_t spi_read_data(QSPI_TypeDef *QSPIx, uint8_t *RxData, uint32_t Counts);
/**
 * @brief  Send a buffer and wait until the last byte is on the wire.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  TxData pointer to the data to send
 * @param  Counts number of bytes to send
 */
static void spi_write_data(QSPI_TypeDef *QSPIx, uint8_t *TxData, uint32_t Counts);
/**
 * @brief  Insert the dummy cycles of a fast read command.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  DummyCycle number of dummy clock cycles
 */
static uint8_t spi_send_dummy_data(QSPI_TypeDef *QSPIx, uint8_t DummyCycle);

/* Default is 3 bytes mode */
uint16_t g_nor_flash_addr_mode = BYTE_MODE3;
uint8_t g_nor_flash_tmp_buffer[4096];

static void spi_div_set(QSPI_TypeDef *QSPIx, uint8_t Speed)
{
    QSPIx->SCKDIV = Speed;
}

/**
 * @brief  Send one byte and wait until the transfer completes.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  TxData byte to send
 */
void spi_write_byte(QSPI_TypeDef *QSPIx, uint8_t TxData)
{
    qspi_direction_config(QSPIx, QSPI_FMT_DIR_TX);
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_TX_FULL)) {}
    qspi_send_data(QSPIx, TxData);
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_BUSY)) {}
}

/**
 * @brief  Receive one byte, 0xFF is clocked out meanwhile.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the received byte
 */
uint8_t spi_read_byte(QSPI_TypeDef *QSPIx)
{
    uint8_t rxdata = 0;
    qspi_direction_config(QSPIx, QSPI_FMT_DIR_RX);
    qspi_send_data(QSPIx, 0xff);
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_RX_EMPTY)) {}
    rxdata = qspi_receive_data(QSPIx) & 0xFF;
    return rxdata;
}

static void spi_write_data(QSPI_TypeDef *QSPIx, uint8_t *TxData, uint32_t Counts)
{
    qspi_direction_config(QSPIx, QSPI_FMT_DIR_TX);
    for (int i = 0; i < Counts; i++) {
        while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_TX_FULL)) {}
        qspi_send_data(QSPIx, *TxData++);
    }
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_BUSY)) {}
}

static uint8_t spi_read_data(QSPI_TypeDef *QSPIx, uint8_t *RxData, uint32_t Counts)
{
    qspi_direction_config(QSPIx, QSPI_FMT_DIR_RX);
    for (int i = 0; i < Counts; i++) {
        qspi_send_data(QSPIx, 0xff);
        while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_RX_EMPTY)) {}
        *RxData++ = qspi_receive_data(QSPIx) & 0xFF;
    }
}

static uint8_t spi_send_dummy_data(QSPI_TypeDef *QSPIx, uint8_t DummyCycle)
{
    /* If you need to process the received data: 1.turn on rxfifo reception enable 2.read data from rxfifo */
    qspi_direction_config(QSPIx, QSPI_FMT_DIR_RX);
    qspi_bus_width_switch(QSPIx, QSPI_FMT_PROTO_SINGLE);
    qspi_hds_cmd(QSPIx, ENABLE);
    qspi_rx_fifo_enable(QSPIx, DISABLE);
    qspi_frame_size_config(QSPIx, DummyCycle);

    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_TX_FULL)) {}
    qspi_send_data(QSPIx, DUMMY_BYTE);
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_BUSY)) {}

    qspi_hds_cmd(QSPIx, DISABLE);
    qspi_frame_size_config(QSPIx, 8);
    qspi_rx_fifo_enable(QSPIx, ENABLE);
}

static uint8_t spi_readwrite(QSPI_TypeDef *QSPIx, uint8_t Txdata)
{
    uint8_t Rxdata;
    qspi_transmit_receive(QSPIx, &Txdata, &Rxdata);
    return Rxdata;
}

/**
 * @brief  Assert or release the flash chip select.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  CsMode CS_ON to assert, CS_OFF to release
 */
void spi_nor_flash_cs(QSPI_TypeDef *QSPIx, uint8_t CsMode)
{
    if (CsMode == CS_ON) {
        qspi_cs_mode_config(QSPIx, CS_ON);
    }else{
        qspi_cs_mode_config(QSPIx, CS_OFF);
    }
}

/**
 * @brief  Initialize the QSPI controller for the Nor-Flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_init(QSPI_TypeDef *QSPIx)
{
    uint8_t sta_tmpid;
    spi_nor_flash_cs(QSPIx, CS_OFF);
    QSPI_InitTypeDef spi_init_struct;
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_struct);
    /* QSPIx parameter config */
    spi_init_struct.ProtolMode = QSPI_FMT_PROTO_SINGLE;
    spi_init_struct.DataSize = QSPI_FMT_LEN_8B;
    spi_init_struct.CPOL = QSPI_SCKMODE_CPOL_HIGH;
    spi_init_struct.CPHA = QSPI_SCKMODE_CPHA_EDGE2;
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    spi_init_struct.Endian = QSPI_FMT_ENDIAN_MSB;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;
    /* QSPIx parameter config */
    spi_init_struct.DevMode = QSPI_CR_MODE_MASTER;
    qspi_init(QSPIx, &spi_init_struct);
    QSPIx->CSMODE |= QSPI_CSMODE_MODE_HOLD;

    spi_div_set(QSPIx, QSPI_SCKDIV_PRESCALER_4);
    /* we can know flash mode via reading it's id for different flash.
    g_nor_flash_addr_mode = spi_nor_flash_read_id(QSPIx);
    */
    if (g_nor_flash_addr_mode == BYTE_MODE4) {
        sta_tmpid = spi_nor_flash_read_sr(QSPIx, FLASH_STATUS_REG3);
        if ((sta_tmpid & 0X01) != 1) {
            spi_nor_flash_cs(QSPIx, CS_ON);
            spi_write_byte(QSPIx, FLASH_ENABLE4_BYTE_ADDR);
            spi_nor_flash_cs(QSPIx, CS_OFF);
        }
    }
}

/**
 * @brief  Read one status register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  RegNo status register number (1 to 3)
 * @return the register value
 */
uint8_t spi_nor_flash_read_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo)
{
    uint8_t status = 0, command = 0;
    switch (RegNo) {
        case FLASH_STATUS_REG1:
            command = FLASH_READ_STATUS_REG1;
            break;
        case FLASH_STATUS_REG2:
            command = FLASH_READ_STATUS_REG2;
            break;
        case FLASH_STATUS_REG3:
            command = FLASH_READ_STATUS_REG3;
            break;
        default:
            command = FLASH_READ_STATUS_REG1;
            break;
    }
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, command);
    status = spi_read_byte(QSPIx);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    return status;
}

/**
 * @brief  Write one status register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  RegNo status register number (1 to 3)
 * @param  Status value to write
 */
void spi_nor_flash_write_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo, uint8_t Status)
{
    uint8_t command = 0;
    switch (RegNo) {
        case FLASH_STATUS_REG1:
            command=FLASH_WRITE_STATUS_REG1;
            break;
        case FLASH_STATUS_REG2:
            command=FLASH_WRITE_STATUS_REG2;
            break;
        case FLASH_STATUS_REG3:
            command=FLASH_WRITE_STATUS_REG3;
            break;
        default:
            command=FLASH_WRITE_STATUS_REG1;
            break;
    }
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, command);
    spi_write_byte(QSPIx, Status);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Send the write enable command.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_write_enable(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_WRITE_ENABLE);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Send the write disable command.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_write_disable(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_WRITE_DISABLE);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Read the legacy device ID.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the device ID
 */
uint16_t spi_nor_flash_read_id(QSPI_TypeDef *QSPIx)
{
    uint16_t tmpid = 0;
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_MANUFACT_DEVICE_ID);
    spi_write_byte(QSPIx, 0x00);
    spi_write_byte(QSPIx, 0x00);
    spi_write_byte(QSPIx, 0x00);
    tmpid |= spi_read_byte(QSPIx) << 8;
    tmpid |= spi_read_byte(QSPIx);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    return tmpid;
}

/**
 * @brief  Read the JEDEC ID.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the JEDEC ID
 */
uint32_t spi_nor_flash_read_jedec_id(QSPI_TypeDef *QSPIx)
{
    uint8_t jedec_id[3];
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_JEDEC_DEVICE_ID);
    for (int i = 0; i < 3; i++) {
        jedec_id[i] =  spi_read_byte(QSPIx);
    }
    spi_nor_flash_cs(QSPIx, CS_OFF);
    return (jedec_id[0] | jedec_id[1] << 8 | jedec_id[1] << 16);
}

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
                        uint16_t NumByteToRead)
{
    uint32_t bus_width;
    uint8_t dummy_cycle = 8;
    spi_nor_flash_cs(QSPIx, CS_ON);
    /* spi mode send cmd */
    spi_write_byte(QSPIx, Command);

    /* ddr mode */
    switch (Command) {
        case FLASH_DDR_READ_QUAD:
            bus_width = QSPI_FMT_PROTO_QUAD;
            break;
        case FLASH_DDR_READ_DUAL:
            bus_width = QSPI_FMT_PROTO_DUAL;
            break;
        case FLASH_DDR_READ_DATA:
            bus_width = QSPI_FMT_PROTO_SINGLE;
            break;
        default:
            goto normal;
            break;
    }
    qspi_ddr_mode_enable(QSPIx, ENABLE);
    qspi_bus_width_switch(QSPIx, bus_width);

normal:

    if (g_nor_flash_addr_mode == BYTE_MODE4) {
        spi_write_byte(QSPIx, (uint8_t)((ReadAddr) >> 24));
    }
    spi_write_byte(QSPIx, (uint8_t)((ReadAddr) >> 16));
    spi_write_byte(QSPIx, (uint8_t)((ReadAddr) >> 8));
    spi_write_byte(QSPIx, (uint8_t)ReadAddr);

    if (Command == (FLASH_DDR_READ_QUAD) || (Command == FLASH_DDR_READ_DUAL)) {
        spi_write_byte(QSPIx, CONTI_MODE_DISABLE);
    }

    if (Command == FLASH_FAST_READ_DATA) {
        bus_width = QSPI_FMT_PROTO_SINGLE;
    } else if (Command == FLASH_FAST_READ_DUAL) {
        bus_width = QSPI_FMT_PROTO_DUAL;
    } else if (Command == FLASH_FAST_READ_QUAD) {
        bus_width = QSPI_FMT_PROTO_QUAD;
    } else if (Command == FLASH_DDR_READ_QUAD) {
        dummy_cycle = 7*2;
    } else if (Command == FLASH_DDR_READ_DUAL) {
        dummy_cycle = 4*2;
    } else if (Command == FLASH_DDR_READ_DATA) {
        dummy_cycle = 6*2;
    } else {
        /* more read-cmd need to handle */
    }

    spi_send_dummy_data(QSPIx, dummy_cycle);

    /* sdr mode switch bus width */
    qspi_bus_width_switch(QSPIx, bus_width);

    spi_read_data(QSPIx, pBuffer, NumByteToRead);

    spi_nor_flash_cs(QSPIx, CS_OFF);
}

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
                              uint16_t NumByteToWrite)
{
    uint32_t bus_width;
    spi_nor_flash_write_enable(QSPIx);

    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, Command);
    if (g_nor_flash_addr_mode == BYTE_MODE4) {
        spi_write_byte(QSPIx, (uint8_t)((WriteAddr) >> 24));
    }
    spi_write_byte(QSPIx, (uint8_t)((WriteAddr) >> 16));
    spi_write_byte(QSPIx, (uint8_t)((WriteAddr) >> 8));
    spi_write_byte(QSPIx, (uint8_t)WriteAddr);

    if (Command == FLASH_PAGE_PROGRAM) {
        bus_width = QSPI_FMT_PROTO_SINGLE;
    } else if (Command == FLASH_PAGE_PROGRAM_QUAD) {
        bus_width = QSPI_FMT_PROTO_QUAD;
    } else {
        /* program does not expect to enter */
    }

    qspi_bus_width_switch(QSPIx, bus_width);

    spi_write_data(QSPIx, pBuffer, NumByteToWrite);

    spi_nor_flash_cs(QSPIx, CS_OFF);
    spi_nor_flash_wait_busy(QSPIx);
}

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
                               uint16_t NumByteToWrite)
{
    uint16_t pageremain;
    pageremain = 256 - WriteAddr % 256;
    if (NumByteToWrite <= pageremain) {
        pageremain = NumByteToWrite;
    }
    while (1) {
        spi_nor_flash_write_page(QSPIx, Command, pBuffer,WriteAddr,pageremain);
        if (NumByteToWrite == pageremain) {
            break;
        } else {
            pBuffer += pageremain;
            WriteAddr += pageremain;

            NumByteToWrite -= pageremain;
            if (NumByteToWrite > 256) {
                pageremain=256;
            } else {
                pageremain = NumByteToWrite;
            }
        }
    }
}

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
                         uint16_t NumByteToWrite)
{
    uint32_t secpos;
    uint16_t secoff;
    uint16_t secremain;
    uint16_t i;
    uint8_t * secbuf;
    secbuf = g_nor_flash_tmp_buffer;
    secpos = WriteAddr / 4096;
    secoff = WriteAddr % 4096;
    secremain = 4096-secoff;

    if (NumByteToWrite <= secremain) {
        secremain = NumByteToWrite;
    }
    while (1) {
        spi_nor_flash_read(QSPIx, FLASH_FAST_READ_DATA, secbuf, secpos*4096,4096);
        for (i = 0; i < secremain; i++) {
            if (secbuf[secoff+i] != 0XFF) {
                break;
            }
        }
        if (i < secremain) {
            spi_nor_flash_erase_sector(QSPIx, secpos);
            for (i = 0;i < secremain;i++) {
                secbuf[i+secoff] = pBuffer[i];
            }
            spi_nor_flash_write_check(QSPIx, Command, secbuf, secpos*4096, 4096);
        } else {
            spi_nor_flash_write_check(QSPIx, Command, pBuffer, WriteAddr, secremain);
        }
        if (NumByteToWrite == secremain) {
            break;
        } else {
            secpos ++;
            secoff = 0;

            pBuffer += secremain;
            WriteAddr += secremain;
            NumByteToWrite -= secremain;
            if (NumByteToWrite > 4096) {
                secremain = 4096;
            } else {
                secremain = NumByteToWrite;
            }
        }
    }
}

/**
 * @brief  Erase the whole chip.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_erase_chip(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_write_enable(QSPIx);
    spi_nor_flash_wait_busy(QSPIx);
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_CHIP_ERASE);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    spi_nor_flash_wait_busy(QSPIx);
}

/**
 * @brief  Erase one 4KB sector.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Addr address inside the sector
 */
void spi_nor_flash_erase_sector(QSPI_TypeDef *QSPIx, uint32_t Addr)
{
    Addr*=4096;
    spi_nor_flash_write_enable(QSPIx);
    spi_nor_flash_wait_busy(QSPIx);
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_SECTOR_ERASE);
    if (g_nor_flash_addr_mode == BYTE_MODE4) {
        spi_write_byte(QSPIx, (uint8_t)((Addr) >> 24));
    }
    spi_write_byte(QSPIx, (uint8_t)((Addr) >> 16));
    spi_write_byte(QSPIx, (uint8_t)((Addr) >> 8));
    spi_write_byte(QSPIx, (uint8_t)Addr);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    spi_nor_flash_wait_busy(QSPIx);
}

/**
 * @brief  Switch the flash to 4-byte address mode.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enter4_byte_mode(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_ENABLE4_BYTE_ADDR);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Switch the flash back to 3-byte address mode.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_exit4_byte_mode(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_EXIT4_BYTE_ADDR);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Wait until the flash leaves the busy state.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_wait_busy(QSPI_TypeDef *QSPIx)
{
    uint8_t temp = 0;
    qspi_bus_width_switch(QSPIx, QSPI_FMT_PROTO_SINGLE);
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_READ_STATUS_REG1);
    do {
        temp = spi_read_byte(QSPIx) & FLASH_STATUS1_BUSY;
    } while (temp);
    spi_nor_flash_cs(QSPIx, CS_OFF);
}

/**
 * @brief  Put the flash into deep power down.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_power_down(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_POWER_DOWN);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    delay_1ms(3);
}

/**
 * @brief  Release the flash from deep power down.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_wakeup(QSPI_TypeDef *QSPIx)
{
    spi_nor_flash_cs(QSPIx, CS_ON);
    spi_write_byte(QSPIx, FLASH_RELEASE_POWER_DOWN);
    spi_nor_flash_cs(QSPIx, CS_OFF);
    delay_1ms(3);
}

/**
 * @brief  Enable the quad mode of a WQ25xx flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enable_quad_mode_wq25xx(QSPI_TypeDef *QSPIx)
{
    qspi_bus_width_switch(QSPIx, QSPI_FMT_PROTO_SINGLE);
    spi_nor_flash_write_enable(QSPIx);
    spi_nor_flash_write_sr(QSPIx, FLASH_STATUS_REG2, FLASH_STATUS2_QE);
    spi_nor_flash_wait_busy(QSPIx);
}

/**
 * @brief  Enable the quad mode of a MX25xx flash.
 * @param  QSPIx pointer to the QSPI peripheral base address
 */
void spi_nor_flash_enable_quad_mode_mx25xx(QSPI_TypeDef *QSPIx)
{
    qspi_bus_width_switch(QSPIx, QSPI_FMT_PROTO_SINGLE);
    spi_nor_flash_write_enable(QSPIx);
    spi_nor_flash_write_sr(QSPIx, FLASH_STATUS_REG1, FLASH_STATUS1_QE);
    spi_nor_flash_wait_busy(QSPIx);
}
