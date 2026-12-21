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

#define ARRAYSIZE                          (10)
uint32_t *dst_base_addr1, *src_base_addr1, *dst_base_addr2, *src_base_addr2;
/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
ErrStatus qspi_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
  * @brief configure the SPI peripheral
  */
void spi_config(void)
{
    QSPI_InitTypeDef spi_init_struct;
    qspi_struct_init(&spi_init_struct);
    spi_init_struct.DevMode = (QSPI_CR_MODE_MASTER | QSPI_CR_DMA_ENABLE);
    spi_init_struct.SCKDIV = QSPI_SCKDIV_PRESCALER_8;
    spi_init_struct.SSM = QSPI_CR_SSM_HARD;

    spi_init_struct.DataSize = QSPI_FMT_LEN_32B;

    qspi_init(QSPI3, &spi_init_struct);
    spi_init_struct.DevMode = (QSPI_CR_MODE_SLAVE | QSPI_CR_DMA_ENABLE);
    qspi_init(QSPI4, &spi_init_struct);
}

void main(void)
{
    int state0 = 0;
    int state1 = 0;

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    dst_base_addr1 = (uint32_t *)(0xf88000000 + 65536 - 0x400);
    src_base_addr1 = (uint32_t *)(0xf88000000 + 65536 - 0x300);
    dst_base_addr2 = (uint32_t *)(0xf88000000 + 65536 - 0x200);
    src_base_addr2 = (uint32_t *)(0xf88000000 + 65536 - 0x100);

    uint32_t * src_base_addr1_tmp = src_base_addr1;
    uint32_t * src_base_addr2_tmp = src_base_addr2;

    for (int i = 0; i < ARRAYSIZE; i++) {
        *src_base_addr1_tmp++ = 0x12345678 + i;
        *src_base_addr2_tmp++ = 0x87654321 - i;
    }

    #ifdef MISC_HAS_QSPI3_HAS_CLK
    qspi3_clk_en(ENABLE);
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

    #ifdef MISC_HAS_QSPI4_HAS_CLK
    qspi4_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_QSPI4_RST
    qspi4_set_rst(DISABLE);
    qspi4_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_ACC_UDMA1_HAS_CLK
    acc_udma1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ACC_UDMA1_RST
    acc_udma1_set_rst(DISABLE);
    acc_udma1_set_rst(ENABLE);
    #endif

    board_qspi3_qspi4_init_v2();

    udma_pa2m_it_config(QSPI3_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    udma_pa2m_it_config(QSPI4_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    spi_config();

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(dst_base_addr1);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(QSPI3->RXDATA));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr1);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(QSPI3->RXDATA));
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = ARRAYSIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_32BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI3_RX_DMA;
    udma_pam2m_init(QSPI3_RX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(dst_base_addr2);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(QSPI4->RXDATA));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr2);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(QSPI4->RXDATA));
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = ARRAYSIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_32BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI4_RX_DMA;
    udma_pam2m_init(QSPI4_RX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(QSPI4->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(src_base_addr2);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(QSPI4->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr2);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = ARRAYSIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_32BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI4_TX_DMA;
    udma_pam2m_init(QSPI4_TX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(src_base_addr1);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(&(QSPI3->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(src_base_addr1);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = ARRAYSIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_32BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_QSPI3_TX_DMA;
    udma_pam2m_init(QSPI3_TX_DMA_DMA_CH, &UDMA_PAM2MStruct);

    qspi_tx_dma_start(QSPI4, ENABLE);
    qspi_rx_dma_start(QSPI4, ENABLE);
    qspi_tx_dma_start(QSPI3, ENABLE);
    qspi_rx_dma_start(QSPI3, ENABLE);

    while (!udma_pa2m_get_it_status(QSPI3_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {}
    while (!udma_pa2m_get_it_status(QSPI4_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT)) {}

    state0 = qspi_memory_compare((uint8_t *)dst_base_addr2, (uint8_t *)src_base_addr1, ARRAYSIZE*4);
    state1 = qspi_memory_compare((uint8_t *)src_base_addr2, (uint8_t *)dst_base_addr1, ARRAYSIZE*4);

    if (state0 & state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
