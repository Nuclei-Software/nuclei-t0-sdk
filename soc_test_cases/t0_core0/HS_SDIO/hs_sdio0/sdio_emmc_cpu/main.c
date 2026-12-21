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

#include "t0_sdk_hal.h"
#include "sdmmc.h"
#include <stdio.h>
#include "t0_sdk_hal.h"
#include "sdmmc.h"
#include <string.h>

#define BUFSIZE                            (128 * 12)
#define BLKSIZE                            (BUFSIZE * 4)

uint32_t g_hs_sdio_buf_write[BUFSIZE] = {0};
uint32_t g_hs_sdio_buf_read[BUFSIZE] = {0};

SDMMC_HandleTypeDef g_sd_handle;        /* SDMMC handle */
SDMMC_CardInfoTypeDef CardInfo;         /* Card information */
void show_sdcard_info(void)
{
    sdmmc_get_card_info(g_sd_handle, &CardInfo);

    printf("########## card info ##########\r\n");
    switch (CardInfo.CardType) {
        case CARD_SDHC_SDXC:
            printf("Card Type: CARD_SDHC_SDXC\r\n");
            break;
        case CARD_SDSC:
            printf("Card Type: CARD_SDSC\r\n");
            break;
        case MMC_LOW_CAPACITY_CARD:
            printf("Card Type: MMC_LOW_CAPACITY_CARD\r\n");
            break;
        case MMC_HIGH_CAPACITY_CARD:
            printf("Card Type: MMC_HIGH_CAPACITY_CARD\r\n");
            break;
    }

    printf("Card ManufacturerID: %d\r\n", CardInfo.CardCID.ManufacturerID);
    printf("Card RCA: %d\r\n", CardInfo.RCA);
    printf("Card Capacity: %d MB\r\n", (uint32_t)(CardInfo.CardCapacity >> 20));
    printf("Card BlockSize: %d\r\n\r\n", CardInfo.CardBlockSize);
}

void iomux_config(void)
{

    iomux_ls_iof_oval_cfg(IOMUX_BASE, HS_SDIO0_SDCLK_IOF_OVAL, HS_SDIO0_SDCLK_PAD_SEL, HS_SDIO0_SDCLK_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, HS_SDIO0_SDCMD_IOF_IVAL, HS_SDIO0_SDCMD_PAD_SEL, HS_SDIO0_SDCMD_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, HS_SDIO0_SDCMD_IOF_OVAL, HS_SDIO0_SDCMD_PAD_SEL, HS_SDIO0_SDCMD_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA0_IOF_IVAL,
                          HS_SDIO0_SDDATA0_PAD_SEL,
                          HS_SDIO0_SDDATA0_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA0_IOF_OVAL,
                          HS_SDIO0_SDDATA0_PAD_SEL,
                          HS_SDIO0_SDDATA0_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA1_IOF_IVAL,
                          HS_SDIO0_SDDATA1_PAD_SEL,
                          HS_SDIO0_SDDATA1_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA1_IOF_OVAL,
                          HS_SDIO0_SDDATA1_PAD_SEL,
                          HS_SDIO0_SDDATA1_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA2_IOF_IVAL,
                          HS_SDIO0_SDDATA2_PAD_SEL,
                          HS_SDIO0_SDDATA2_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA2_IOF_OVAL,
                          HS_SDIO0_SDDATA2_PAD_SEL,
                          HS_SDIO0_SDDATA2_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA3_IOF_IVAL,
                          HS_SDIO0_SDDATA3_PAD_SEL,
                          HS_SDIO0_SDDATA3_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA3_IOF_OVAL,
                          HS_SDIO0_SDDATA3_PAD_SEL,
                          HS_SDIO0_SDDATA3_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA4_IOF_IVAL,
                          HS_SDIO0_SDDATA4_PAD_SEL,
                          HS_SDIO0_SDDATA4_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA4_IOF_OVAL,
                          HS_SDIO0_SDDATA4_PAD_SEL,
                          HS_SDIO0_SDDATA4_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA5_IOF_IVAL,
                          HS_SDIO0_SDDATA5_PAD_SEL,
                          HS_SDIO0_SDDATA5_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA5_IOF_OVAL,
                          HS_SDIO0_SDDATA5_PAD_SEL,
                          HS_SDIO0_SDDATA5_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA6_IOF_IVAL,
                          HS_SDIO0_SDDATA6_PAD_SEL,
                          HS_SDIO0_SDDATA6_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA6_IOF_OVAL,
                          HS_SDIO0_SDDATA6_PAD_SEL,
                          HS_SDIO0_SDDATA6_HS_SEL,
                          0,
                          0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA7_IOF_IVAL,
                          HS_SDIO0_SDDATA7_PAD_SEL,
                          HS_SDIO0_SDDATA7_HS_SEL,
                          0,
                          0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE,
                          HS_SDIO0_SDDATA7_IOF_OVAL,
                          HS_SDIO0_SDDATA7_PAD_SEL,
                          HS_SDIO0_SDDATA7_HS_SEL,
                          0,
                          0);
}

void sdio_config(void)
{
    sdio_struct_init(&g_sd_handle.Sdio_init);
    g_sd_handle.Instance = ((SDIO_TypeDef *) HS_SDIO0_BASE);
    g_sd_handle.Sdio_init.ClkDiv = 0x64;
    g_sd_handle.Sdio_init.AutoStop = DISABLE;

    g_sd_handle.Sdio_init.ClkStop = DISABLE;
    g_sd_handle.Sdio_init.HighWidthMode = ENABLE;
    g_sd_handle.Sdio_init.DataCrcChk = ENABLE;

    g_sd_handle.Sdio_cfg.BusMode = SDIO_SDR_MODE;
    g_sd_handle.Sdio_cfg.BusWidth = SDIO_1LINE;
    g_sd_handle.Sdio_cfg.DeviceMode = SDIO_POLLING_MODE;
    g_sd_handle.Sdio_cfg.CardType = SDIO_MULTIMEDIA_CARD;
}

ErrStatus hs_sdio_memory_compare(uint8_t *src, uint8_t *dst, uint32_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

int main(void)
{
    #ifdef MISC_HAS_SDIO0_HAS_CLK
    hs_sdio0_clk_en(ENABLE);

    #endif
    #ifdef MISC_HAS_SDIO0_RST
    hs_sdio0_set_rst(DISABLE);
    hs_sdio0_set_rst(ENABLE);

    #endif

    sdio_config();

    uint32_t j = 0, ret = 0;
    /*init data and hs_sdio */
    printf("eMMCard read-write test\r\n");

    iomux_config();
    uint8_t dst_base_addr[BLKSIZE] = {0};
    uint8_t src_base_addr[BLKSIZE] = {0};

    /* 1 lines mode */
    for (j = 0; j < BUFSIZE; j++) {
        g_hs_sdio_buf_write[j] = 0x12345678 + j;
    }

    memcpy(src_base_addr, g_hs_sdio_buf_write, BLKSIZE);

    while (sdmmc_init(&g_sd_handle)) {
        printf("Please check your SD card!\r\n");
    }

    show_sdcard_info();

    // for (int i = 0; i < BLKSIZE; i += 512) {
        if (HAL_SDMMC_OK != sdmmc_read_blocks(&g_sd_handle, ADDR8P(dst_base_addr), 0, 12)) {
            printf("Write sector fail\r\n");
        }
        // printf("sec: %d\r\n", i);
        // for (int j = 0; j < 512; j++)
        //     printf("%02x", dst_base_addr[i + j]);
        // printf("\r\n");
    // }

    for (int i = 0; i < BLKSIZE; i += 512) {
        printf("sec: %d\r\n", i/512);
        for (int j = 0; j < 512; j++)
            printf("%02x", dst_base_addr[i + j]);
        printf("\r\n");
    }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_write_disk(&g_sd_handle, ADDR8P(src_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_read_disk(&g_sd_handle, ADDR8P(dst_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // if(SUCCESS != hs_sdio_memory_compare(src_base_addr, dst_base_addr, BLKSIZE)){
    //     printf("hs_sdio read write fail with 1 line cpu mode.\r\n");
    //     goto fail;
    // } else {
    //     printf("hs_sdio read write successfully with 1 line cpu mode.\r\n");
    // }

    // /* 4 lines mode */
    // g_sd_handle.Sdio_cfg.BusWidth = SDIO_4LINE;
    // for (j = 0; j < BUFSIZE; j++) {
    //     g_hs_sdio_buf_write[j] = 0x87654321 + j;
    // }
    // memcpy(src_base_addr, g_hs_sdio_buf_write, BLKSIZE );
    // memset(ADDR32P(dst_base_addr), 0, BLKSIZE );

    // while (sdmmc_init(&g_sd_handle)) {
    //     printf("Please check your SD card!\r\n");
    // }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_write_disk(&g_sd_handle, ADDR8P(src_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_read_disk(&g_sd_handle, ADDR8P(dst_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // if(SUCCESS != hs_sdio_memory_compare(src_base_addr, dst_base_addr, BLKSIZE )){
    //     printf("hs_sdio read write fail with 4 line cpu mode.\r\n");
    //     goto fail;
    // } else {
    //     printf("hs_sdio read write successfully with 4 line cpu mode.\r\n");
    // }

    // /* 8 lines mode */
    // g_sd_handle.Sdio_cfg.BusWidth = SDIO_8LINE;
    // for (j = 0; j < BUFSIZE; j++) {
    //     g_hs_sdio_buf_write[j] = 0x87654321 + j;
    // }
    // memcpy(src_base_addr, g_hs_sdio_buf_write, BLKSIZE );
    // memset(ADDR32P(dst_base_addr), 0, BLKSIZE );

    // while (sdmmc_init(&g_sd_handle)) {
    //     printf("Please check your SD card!\r\n");
    // }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_write_disk(&g_sd_handle, ADDR8P(src_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // for (int i = 0; i < BLKSIZE; i += 512) {
    //     if (HAL_SDMMC_OK != sdmmc_read_disk(&g_sd_handle, ADDR8P(dst_base_addr + i), i / 512, 1)) {
    //         printf("Write sector fail\r\n");
    //     }
    // }

    // if(SUCCESS != hs_sdio_memory_compare(src_base_addr, dst_base_addr, BLKSIZE )){
    //     printf("hs_sdio read write fail with 8 line cpu mode.\r\n");
    //     goto fail;
    // } else {
    //     printf("hs_sdio read write successfully with 8 line cpu mode.\r\n");
    // }

success:
    simulation_pass();
    while (1) {}

fail:
            simulation_fail();
    while (1) {}
}
