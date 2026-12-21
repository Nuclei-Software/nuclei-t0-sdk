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
#include "t0_sdk_hal.h"
#include "nor_flash.h"

#define FLASH_JEDECID                      0XEF7019
#define FLASH_PAGESIZE                     256
#define FLASH_ADDR                         0x000000

uint32_t *dst_base_addr;
uint32_t *src_base_addr;

/**
  * @brief configure the SPI peripheral
  */
void spi_init(void)
{
    QSPI_InitTypeDef spi_init_struct = {0};
    /* deinitilize SPI and the parameters */
    qspi_struct_init(&spi_init_struct);

    spi_init_struct.ProtolMode = QSPI_FMT_PROTO_SINGLE;
    spi_init_struct.DataSize = QSPI_FMT_LEN_8B;
    spi_init_struct.CPOL = QSPI_SCKMODE_CPOL_LOW;
    spi_init_struct.CPHA = QSPI_SCKMODE_CPHA_EDGE1;
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_4;
    spi_init_struct.Endian = QSPI_FMT_ENDIAN_MSB;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;
    spi_init_struct.DevMode = (QSPI_CR_MODE_MASTER | QSPI_CR_DMA_ENABLE);

    qspi_init(QSPI3, &spi_init_struct);
}

void spi_page_write_dma(uint8_t cmd, uint32_t addr)
{
    spi_nor_flash_write_enable(QSPI3);
    spi_nor_flash_cs(QSPI3, CS_ON);
    spi_write_byte(QSPI3, cmd);
    spi_write_byte(QSPI3, addr >> 16);
    spi_write_byte(QSPI3, addr >> 8);
    spi_write_byte(QSPI3, addr);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(src_base_addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = FLASH_PAGESIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI3_TX_DMA;
    udma_pam2m_init(QSPI3_TX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    qspi_tx_dma_start(QSPI3, ENABLE);

    while (!udma_pa2m_get_it_status(QSPI3_TX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {}
    while (qspi_get_flag(QSPI3,QSPI_STATUS_BUSY) == SET) {}
    spi_nor_flash_cs(QSPI3, CS_OFF);
    qspi_tx_dma_start(QSPI3, DISABLE);
    spi_nor_flash_wait_busy(QSPI3);
}

void spi_page_read_dma(uint8_t cmd, uint32_t addr)
{
    uint32_t bus_width;
    spi_nor_flash_cs(QSPI3, CS_ON);
    spi_write_byte(QSPI3, cmd);
    spi_write_byte(QSPI3, addr >> 16);
    spi_write_byte(QSPI3, addr >> 8);
    spi_write_byte(QSPI3, addr);
    spi_write_byte(QSPI3, DUMMY_BYTE);

    uint32_t value = QSPI3->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;
    if (FLASH_FAST_READ_DUAL == cmd) {
        bus_width = QSPI_FMT_PROTO_DUAL;
    }
    if (FLASH_FAST_READ_QUAD == cmd) {
        bus_width = QSPI_FMT_PROTO_QUAD;
    }

    qspi_bus_width_switch(QSPI3, bus_width);
    qspi_direction_config(QSPI3, QSPI_FMT_DIR_RX);

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(QSPI3->RXDATA));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(QSPI3->RXDATA));
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = FLASH_PAGESIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI3_RX_DMA;
    udma_pam2m_init(QSPI3_RX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    /* for send sck */
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(src_base_addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = FLASH_PAGESIZE;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI3_TX_DMA;
    udma_pam2m_init(QSPI3_TX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    qspi_tx_dma_start(QSPI3, ENABLE);
    qspi_rx_dma_start(QSPI3, ENABLE);

    while (!udma_pa2m_get_it_status(QSPI3_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {}
    spi_nor_flash_cs(QSPI3, CS_OFF);
    qspi_tx_dma_start(QSPI3, DISABLE);
    qspi_rx_dma_start(QSPI3, DISABLE);
}

void print_data(uint32_t *data)
{
    for (int i = 0; i < FLASH_PAGESIZE/4; i++) {
        printf("0x%x ", data[i]);
    }
    printf("\r\n");
}

void main(void)
{
#ifdef MISC_HAS_QSPI3_HAS_CLK
    qspi3_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_QSPI3_CLK_DIV
    qspi3_clk_div(0);
#endif
#ifdef MISC_HAS_QSPI3_RST
    qspi3_set_rst(DISABLE);
    qspi3_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_ACC_UDMA0_CLK_DIV
    acc_udma0_clk_div(0);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    dst_base_addr = (uint32_t *)(0xf88000000 + 65536 - 0x200);
    src_base_addr = (uint32_t *)(0xf88000000 + 65536 - 0x100);

    uint32_t *src_base_addr_tmp = src_base_addr;

    for (int i = 0; i < FLASH_PAGESIZE/4; i++) {
        *src_base_addr_tmp++ = 0x12345678 + i;
    }

    board_qspi3_init();

    udma_pa2m_it_config(QSPI3_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    udma_pa2m_it_config(QSPI3_TX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    spi_init();
    spi_nor_flash_read_jedec_id(QSPI3);
    spi_nor_flash_erase_sector(QSPI3, FLASH_ADDR);

    spi_page_write_dma(FLASH_PAGE_PROGRAM, FLASH_ADDR);

    qspi_force_enable(QSPI3, DISABLE, DISABLE);
    spi_nor_flash_enable_quad_mode_wq25xx(QSPI3);

    spi_page_read_dma(FLASH_FAST_READ_QUAD, FLASH_ADDR);
    if (0 == memcmp(dst_base_addr, src_base_addr, FLASH_PAGESIZE/4)) {
        printf("4 line data cmp pass\n");
    } else {
        printf("4 line data cmp error\n");
        simulation_fail();
        printf("dst_base_addr : ");
        print_data(dst_base_addr);
        printf("src_base_addr  : ");
        print_data(src_base_addr);
        while (1) {}
    }

    spi_init();
    simulation_pass();

    while (1) {}
}
