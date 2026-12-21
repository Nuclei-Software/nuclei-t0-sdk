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
 * @file     spi_sdcard.c
 * @brief    This file provides all the SPI SD card access functions
 */

/* Includes ------------------------------------------------------------------*/
#include "spi_sdcard.h"
#include "t0_qspi.h"

#define DUMMY_BYTE                         0xFF

uint8_t g_sd_test;
uint8_t SD_TYPE=0x00;

MSD_CARDINFO g_sd_card_info;

/**
 * @brief  Drive the chip select of the SD card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  p 0 to assert the chip select, 1 to release it
 */
void sd_cs(QSPI_TypeDef *QSPIx, uint8_t p)
{
    if (p == 0) {
        qspi_cs_enable(QSPIx, QSPI_CSID_NUM_CS0, DISABLE);
    }else{
        qspi_cs_enable(QSPIx, QSPI_CSID_NUM_CS0, ENABLE);
    }
}

/**
 * @brief  Send a command frame and return the R1 response.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  cmd command index
 * @param  arg 32-bit command argument
 * @param  crc CRC byte appended to the command
 * @return the R1 response, 0xFF when no answer is received
 */
int sd_send_cmd(QSPI_TypeDef *QSPIx, uint8_t cmd, uint32_t arg, uint8_t crc)
{
    uint8_t r1;
    uint8_t retry;

    sd_cs(QSPIx, 0);
    delay_1ms(1);
    sd_cs(QSPIx, 1);
    do{
        retry=spi_readwrite(QSPIx, DUMMY_BYTE);
    }while (retry!=0xFF);

    spi_readwrite(QSPIx, cmd | 0x40);
    spi_readwrite(QSPIx, arg >> 24);
    spi_readwrite(QSPIx, arg >> 16);
    spi_readwrite(QSPIx, arg >> 8);
    spi_readwrite(QSPIx, arg);
    spi_readwrite(QSPIx, crc);

    if (cmd==CMD12)spi_readwrite(QSPIx, DUMMY_BYTE);

    do{
        r1=spi_readwrite(QSPIx, 0xFF);
    }while (r1&0X80);

    return r1;
}

/**
 * @brief  Initialize the SD card and read its CSD.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_init(QSPI_TypeDef *QSPIx)
{
    uint8_t r1;
    uint8_t buff[6] = {0};
    uint16_t retry;
    uint8_t i;

    spi_set_speed(QSPIx, QSPI_SCKDIV_PRESCALER_64);
    sd_cs(QSPIx, 0);
    for (retry=0;retry<10;retry++) {
            spi_readwrite(QSPIx, DUMMY_BYTE);
    }

    do{
        r1 = sd_send_cmd(QSPIx, CMD0 ,0, 0x95);
    }while (r1!=0x01);

    SD_TYPE=0;
    r1 = sd_send_cmd(QSPIx, CMD8, 0x1AA, 0x87);
    if (r1==0x01) {
        for (i=0;i<4;i++)buff[i]=spi_readwrite(QSPIx, DUMMY_BYTE);
        if (buff[2]==0X01&&buff[3]==0XAA) {
            retry=0XFFFE;
            do {
                sd_send_cmd(QSPIx, CMD55,0,0X01);
                r1=sd_send_cmd(QSPIx, CMD41,0x40000000,0X01);
            }while (r1&&retry--);

            if (retry&&sd_send_cmd(QSPIx, CMD58,0,0X01)==0) {

                for (i=0;i<4;i++)buff[i]=spi_readwrite(QSPIx, 0XFF);
                if (buff[0]&0x40) {
                    SD_TYPE=V2HC;
                }else {
                    SD_TYPE=V2;
                }
            }
        }else{
            sd_send_cmd(QSPIx, CMD55,0,0X01);
            r1=sd_send_cmd(QSPIx, CMD41,0,0X01);
            if (r1<=1) {
                SD_TYPE=V1;
                retry=0XFFFE;

                do {
                    sd_send_cmd(QSPIx, CMD55,0,0X01);
                    r1=sd_send_cmd(QSPIx, CMD41,0,0X01);
                }while (r1&&retry--);
            }else
            {
                SD_TYPE=MMC;
                retry=0XFFFE;
                do {
                    r1=sd_send_cmd(QSPIx, CMD1,0,0X01);
                }while (r1&&retry--);
            }
            if (retry==0||sd_send_cmd(QSPIx, CMD16,512,0X01)!=0)SD_TYPE=ERR;
        }
    }
    sd_cs(QSPIx, 0);
    spi_set_speed(QSPIx, QSPI_SCKDIV_PRESCALER_8);
    if (SD_TYPE)return 0;
    else return 1;
}

/**
 * @brief  Receive a data block from the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  data pointer to the destination buffer
 * @param  len number of bytes to receive
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_receive_data(QSPI_TypeDef *QSPIx, uint8_t *data, uint16_t len)
{
    uint8_t r1;
    sd_cs(QSPIx, 1);
    do {
        r1 = spi_readwrite(QSPIx, 0xFF);
        delay_1ms(100);
        }while (r1 != 0xFE);
    while (len--) {
    *data = spi_readwrite(QSPIx, 0xFF);
    data++;
    }
    spi_readwrite(QSPIx, 0xFF);
    spi_readwrite(QSPIx, 0xFF);
    return 0;
}

/**
 * @brief  Send a data block to the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  buf pointer to the data to send
 * @param  cmd write command that opens the transfer
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_send_block(QSPI_TypeDef *QSPIx, uint8_t*buf, uint8_t cmd)
{
    uint16_t t;
    uint8_t r1;
    do{
        r1=spi_readwrite(QSPIx, 0xFF);
    }while (r1!=0xFF);

    spi_readwrite(QSPIx, cmd);
    if (cmd!=0XFD) {
        for (t=0;t<512;t++)spi_readwrite(QSPIx, buf[t]);
        spi_readwrite(QSPIx, 0xFF);
        spi_readwrite(QSPIx, 0xFF);
        t=spi_readwrite(QSPIx, 0xFF);
        if ((t&0x1F)!=0x05)return 2;
    }
    return 0;
}

/**
 * @brief  Read the 16-byte card identification register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  cid_data pointer to the CID buffer
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_get_cid (QSPI_TypeDef *QSPIx, uint8_t *cid_data)
{
    uint8_t r1;
    r1=sd_send_cmd(QSPIx, CMD10,0,0x01);
    if (r1==0x00) {
        r1=sd_receive_data(QSPIx, cid_data,16);
    }
    sd_cs(QSPIx, 0);
    if (r1)return 1;
    else return 0;
}

/**
 * @brief  Read the 16-byte card specific data register.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  csd_data pointer to the CSD buffer
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_get_csd(QSPI_TypeDef *QSPIx, uint8_t *csd_data)
{
    uint8_t r1;
    r1=sd_send_cmd(QSPIx, CMD9,0,0x01);
    if (r1==0) {
        r1=sd_receive_data(QSPIx, csd_data, 16);
    }
    sd_cs(QSPIx, 0);
    if (r1)return 1;
    else return 0;
}

/**
 * @brief  Get the number of 512-byte sectors of the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @return the sector count
 */
uint32_t sd_get_sector_count(QSPI_TypeDef *QSPIx)
{
    uint8_t csd[16];
    uint32_t Capacity;
    uint8_t n;
    uint16_t csize;
    if (sd_get_csd(QSPIx, csd)!=0) return 0;

    if ((csd[0]&0xC0)==0x40) {
        csize = csd[9] + ((uint16_t)csd[8] << 8) + 1;
        Capacity = (uint32_t)csize << 10;
    }else
    {
        n = (csd[5] & 15) + ((csd[10] & 128) >> 7) + ((csd[9] & 3) << 1) + 2;
        csize = (csd[8] >> 6) + ((uint16_t)csd[7] << 2) + ((uint16_t)(csd[6] & 3) << 10) + 1;
        Capacity= (uint32_t)csize << (n - 9);
    }
    return Capacity;
}

/**
 * @brief  Collect the capacity information of the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  g_sd_card_info pointer to the card information structure
 * @return 0 on success, non-zero on failure
 */
int msd0_get_card_info(QSPI_TypeDef *QSPIx, PMSD_CARDINFO g_sd_card_info)
{
    uint8_t r1;
    uint8_t CSD_Tab[16];
    uint8_t CID_Tab[16];

    /* Send CMD9, Read CSD */
    r1 = sd_send_cmd(QSPIx, CMD9, 0, 0xFF);
    if (r1 != 0x00) {
        return r1;
    }

    if (sd_receive_data(QSPIx, CSD_Tab, 16)) {
        return 1;
    }

    /* Send CMD10, Read CID */
    r1 = sd_send_cmd(QSPIx, CMD10, 0, 0xFF);
    if (r1 != 0x00) {
        return r1;
    }

    if (sd_receive_data(QSPIx, CID_Tab, 16)) {
        return 2;
    }

    /* Byte 0 */
    g_sd_card_info->CSD.CSDStruct = (CSD_Tab[0] & 0xC0) >> 6;
    g_sd_card_info->CSD.SysSpecVersion = (CSD_Tab[0] & 0x3C) >> 2;
    g_sd_card_info->CSD.Reserved1 = CSD_Tab[0] & 0x03;
    /* Byte 1 */
    g_sd_card_info->CSD.TAAC = CSD_Tab[1] ;
    /* Byte 2 */
    g_sd_card_info->CSD.NSAC = CSD_Tab[2];
    /* Byte 3 */
    g_sd_card_info->CSD.MaxBusClkFrec = CSD_Tab[3];
    /* Byte 4 */
    g_sd_card_info->CSD.CardComdClasses = CSD_Tab[4] << 4;
    /* Byte 5 */
    g_sd_card_info->CSD.CardComdClasses |= (CSD_Tab[5] & 0xF0) >> 4;
    g_sd_card_info->CSD.RdBlockLen = CSD_Tab[5] & 0x0F;
    /* Byte 6 */
    g_sd_card_info->CSD.PartBlockRead = (CSD_Tab[6] & 0x80) >> 7;
    g_sd_card_info->CSD.WrBlockMisalign = (CSD_Tab[6] & 0x40) >> 6;
    g_sd_card_info->CSD.RdBlockMisalign = (CSD_Tab[6] & 0x20) >> 5;
    g_sd_card_info->CSD.DSRImpl = (CSD_Tab[6] & 0x10) >> 4;
    g_sd_card_info->CSD.Reserved2 = 0;  /* Reserved */
    g_sd_card_info->CSD.DeviceSize = (CSD_Tab[6] & 0x03) << 10;
    /* Byte 7 */
    g_sd_card_info->CSD.DeviceSize |= (CSD_Tab[7]) << 2;
    /* Byte 8 */
    g_sd_card_info->CSD.DeviceSize |= (CSD_Tab[8] & 0xC0) >> 6;
    g_sd_card_info->CSD.MaxRdCurrentVDDMin = (CSD_Tab[8] & 0x38) >> 3;
    g_sd_card_info->CSD.MaxRdCurrentVDDMax = (CSD_Tab[8] & 0x07);
    /* Byte 9 */
    g_sd_card_info->CSD.MaxWrCurrentVDDMin = (CSD_Tab[9] & 0xE0) >> 5;
    g_sd_card_info->CSD.MaxWrCurrentVDDMax = (CSD_Tab[9] & 0x1C) >> 2;
    g_sd_card_info->CSD.DeviceSizeMul = (CSD_Tab[9] & 0x03) << 1;
    /* Byte 10 */
    g_sd_card_info->CSD.DeviceSizeMul |= (CSD_Tab[10] & 0x80) >> 7;
    g_sd_card_info->CSD.EraseGrSize = (CSD_Tab[10] & 0x7C) >> 2;
    g_sd_card_info->CSD.EraseGrMul = (CSD_Tab[10] & 0x03) << 3;
    /* Byte 11 */
    g_sd_card_info->CSD.EraseGrMul |= (CSD_Tab[11] & 0xE0) >> 5;
    g_sd_card_info->CSD.WrProtectGrSize = (CSD_Tab[11] & 0x1F);
    /* Byte 12 */
    g_sd_card_info->CSD.WrProtectGrEnable = (CSD_Tab[12] & 0x80) >> 7;
    g_sd_card_info->CSD.ManDeflECC = (CSD_Tab[12] & 0x60) >> 5;
    g_sd_card_info->CSD.WrSpeedFact = (CSD_Tab[12] & 0x1C) >> 2;
    g_sd_card_info->CSD.MaxWrBlockLen = (CSD_Tab[12] & 0x03) << 2;
    /* Byte 13 */
    g_sd_card_info->CSD.MaxWrBlockLen |= (CSD_Tab[13] & 0xc0) >> 6;
    g_sd_card_info->CSD.WriteBlockPaPartial = (CSD_Tab[13] & 0x20) >> 5;
    g_sd_card_info->CSD.Reserved3 = 0;
    g_sd_card_info->CSD.ContentProtectAppli = (CSD_Tab[13] & 0x01);
    /* Byte 14 */
    g_sd_card_info->CSD.FileFormatGrouop = (CSD_Tab[14] & 0x80) >> 7;
    g_sd_card_info->CSD.CopyFlag = (CSD_Tab[14] & 0x40) >> 6;
    g_sd_card_info->CSD.PermWrProtect = (CSD_Tab[14] & 0x20) >> 5;
    g_sd_card_info->CSD.TempWrProtect = (CSD_Tab[14] & 0x10) >> 4;
    g_sd_card_info->CSD.FileFormat = (CSD_Tab[14] & 0x0C) >> 2;
    g_sd_card_info->CSD.ECC = (CSD_Tab[14] & 0x03);
    /* Byte 15 */
    g_sd_card_info->CSD.CSD_CRC = (CSD_Tab[15] & 0xFE) >> 1;
    g_sd_card_info->CSD.Reserved4 = 1;

    if (g_sd_card_info->CardType == V2HC) {
        /* Byte 7 */
        g_sd_card_info->CSD.DeviceSize = (uint16_t)(CSD_Tab[8]) *256;
        /* Byte 8 */
        g_sd_card_info->CSD.DeviceSize += CSD_Tab[9] ;
    }

    g_sd_card_info->Capacity = g_sd_card_info->CSD.DeviceSize * MSD_BLOCKSIZE * 1024;
    g_sd_card_info->BlockSize = MSD_BLOCKSIZE;

    /* Byte 0 */
    g_sd_card_info->CID.ManufacturerID = CID_Tab[0];
    /* Byte 1 */
    g_sd_card_info->CID.OEM_AppliID = CID_Tab[1] << 8;
    /* Byte 2 */
    g_sd_card_info->CID.OEM_AppliID |= CID_Tab[2];
    /* Byte 3 */
    g_sd_card_info->CID.ProdName1 = CID_Tab[3] << 24;
    /* Byte 4 */
    g_sd_card_info->CID.ProdName1 |= CID_Tab[4] << 16;
    /* Byte 5 */
    g_sd_card_info->CID.ProdName1 |= CID_Tab[5] << 8;
    /* Byte 6 */
    g_sd_card_info->CID.ProdName1 |= CID_Tab[6];
    /* Byte 7 */
    g_sd_card_info->CID.ProdName2 = CID_Tab[7];
    /* Byte 8 */
    g_sd_card_info->CID.ProdRev = CID_Tab[8];
    /* Byte 9 */
    g_sd_card_info->CID.ProdSN = CID_Tab[9] << 24;
    /* Byte 10 */
    g_sd_card_info->CID.ProdSN |= CID_Tab[10] << 16;
    /* Byte 11 */
    g_sd_card_info->CID.ProdSN |= CID_Tab[11] << 8;
    /* Byte 12 */
    g_sd_card_info->CID.ProdSN |= CID_Tab[12];
    /* Byte 13 */
    g_sd_card_info->CID.Reserved1 |= (CID_Tab[13] & 0xF0) >> 4;
    /* Byte 14 */
    g_sd_card_info->CID.ManufactDate = (CID_Tab[13] & 0x0F) << 8;
    /* Byte 15 */
    g_sd_card_info->CID.ManufactDate |= CID_Tab[14];
    /* Byte 16 */
    g_sd_card_info->CID.CID_CRC = (CID_Tab[15] & 0xFE) >> 1;
    g_sd_card_info->CID.Reserved2 = 1;

    return 0;
}

/**
 * @brief  Write sectors to the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  buf pointer to the data to write
 * @param  sector start sector number
 * @param  cnt number of sectors
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_write_disk(QSPI_TypeDef *QSPIx, uint8_t*buf, uint32_t sector, uint8_t cnt)
{
    uint8_t r1;
    if (SD_TYPE!=V2HC)sector *= 512;
    if (cnt==1) {
        r1=sd_send_cmd(QSPIx, CMD24,sector,0X01);
        if (r1==0) {
            r1=sd_send_block(QSPIx, buf,0xFE);
        }
    } else {
        if (SD_TYPE!=MMC) {
            sd_send_cmd(QSPIx, CMD55,0,0X01);
            sd_send_cmd(QSPIx, CMD23,cnt,0X01);
        }
        r1=sd_send_cmd(QSPIx, CMD25,sector,0X01);
        if (r1==0) {
            do {
                r1=sd_send_block(QSPIx, buf,0xFC);
                buf+=512;
            }while (--cnt && r1==0);
            r1=sd_send_block(QSPIx, 0,0xFD);
        }
    }
    sd_cs(QSPIx, 0);
    return r1;
}

/**
 * @brief  Read sectors from the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  buf pointer to the destination buffer
 * @param  sector start sector number
 * @param  cnt number of sectors
 * @return 0 on success, non-zero on failure
 */
uint8_t sd_read_disk(QSPI_TypeDef *QSPIx, uint8_t*buf, uint32_t sector, uint8_t cnt)
{
    uint8_t r1;
    if (SD_TYPE!=V2HC)sector <<= 9;
    if (cnt==1) {
        r1=sd_send_cmd(QSPIx, CMD17,sector,0X01);
        if (r1==0) {
            r1=sd_receive_data(QSPIx, buf,512);
        }
    } else {
        r1=sd_send_cmd(QSPIx, CMD18,sector,0X01);
        do {
            r1=sd_receive_data(QSPIx, buf,512);
            buf+=512;
        }while (--cnt && r1==0);
        sd_send_cmd(QSPIx, CMD12,0,0X01);
    }
    sd_cs(QSPIx, 0);
    return r1;
}

/**
 * @brief  Exchange one byte with the card.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  Txdata byte to send
 * @return the received byte
 */
uint8_t spi_readwrite(QSPI_TypeDef *QSPIx, uint8_t Txdata) {
    uint8_t Rxdata;
    qspi_transmit_receive(QSPIx, &Txdata, &Rxdata);
    return Rxdata;
}

/**
 * @brief  Set the QSPI clock divider of the card interface.
 * @param  QSPIx pointer to the QSPI peripheral base address
 * @param  speed clock divider value
 */
void spi_set_speed(QSPI_TypeDef *QSPIx, uint8_t speed) {
    QSPIx->SCKDIV = speed;
}
