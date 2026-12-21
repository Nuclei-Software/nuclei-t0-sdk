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

#define SOC_CLK                            (SystemCoreClock)

#define I2C1_SPEED                         (100000)
#define I2C2_SLAVE_ADDRESS1                (0x62)
#define I2C2_SLAVE_ADDRESS2                (0x72)
#define ARRAYNUM(arr_nanme)                (uint32_t)(sizeof(arr_nanme) / sizeof(*(arr_nanme)))
#define BUFFER_SIZE                        (10)
uint32_t *g_i2c_dst_base_addr = NULL;
uint32_t *g_i2c_src_base_addr = NULL;
volatile ErrStatus g_i2c_state = ERROR;
volatile int  g_i2c_send_flag = 0;
volatile  int g_i2c_receive_flag = 0;

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
ErrStatus i2c_memory_compare(uint32_t *src, uint32_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/**
  * @brief cofigure the I2C1 and I2C2 interfaces
  */
void i2c_config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;

    i2c_init(I2C1, &init);

    init.mode = I2C_SLAVE_MODE;

    init.slave_info1.slave_addr = I2C2_SLAVE_ADDRESS1;
    init.slave_info1.slave_addr_mask = 0x3FF;
    init.slave_info1.slave_addr_en = ENABLE;
    i2c_init(I2C2, &init);
}

void main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    #ifdef MISC_HAS_I2C1_HAS_CLK
    i2c1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C1_RST
    i2c1_set_rst(DISABLE);
    i2c1_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_I2C2_HAS_CLK
    i2c2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C2_RST
    i2c2_set_rst(DISABLE);
    i2c2_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_ACC_UDMA1_HAS_CLK
    acc_udma1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ACC_UDMA1_RST
    acc_udma1_set_rst(DISABLE);
    acc_udma1_set_rst(ENABLE);
    #endif

    g_i2c_dst_base_addr = (uint32_t *)(0xf88000000 + 65536 - 0x200);
    g_i2c_src_base_addr = (uint32_t *)(0xf88000000 + 65536 - 0x100);
    uint32_t *ptmp_data = g_i2c_src_base_addr;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        *ptmp_data++ = ((uint32_t)(i * 4 + 0) << 24 | (uint32_t)(i * 4 + 1) << 16 | (uint32_t)(i * 4 + 2) << 8
                       | (uint32_t)(i * 4 + 3));
    }

    board_i2c1_i2c2_init();

    i2c_config();

    /* send slave address to I2C bus */
    i2c_send_slave_addr(I2C1, I2C2_SLAVE_ADDRESS1, I2C_DIR_WRITE, 0xFFFFFFFF);
    while (!i2c_get_status(I2C2, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C2,I2C_STATUS_ADDR_MATCH );
    while (!i2c_get_status(I2C1, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2C1,I2C_STATUS_ADDR_MATCH );

    UDMA_PAM2MTypeDef UDMA_PAM2MStruct = {0};
    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(&(I2C1->TXDATA));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(g_i2c_src_base_addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&(I2C1->TXDATA)));
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(g_i2c_src_base_addr);
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C1_I2C_DMA_TX;
    udma_pam2m_init(I2C1_I2C_DMA_TX_DMA_CH, &UDMA_PAM2MStruct);

    UDMA_PAM2MStruct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    UDMA_PAM2MStruct.UDMA_DstBaseAddr = CAL_ADDR_LO(g_i2c_dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr = CAL_ADDR_LO(&(I2C2->RXDATA));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    UDMA_PAM2MStruct.UDMA_DstBaseAddr_H = CAL_ADDR_HI(g_i2c_dst_base_addr);
    UDMA_PAM2MStruct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(&(I2C2->RXDATA));
#endif
    UDMA_PAM2MStruct.UDMA_BufferSize = BUFFER_SIZE*4;
    UDMA_PAM2MStruct.UDMA_DstInc = PA2M_MDNA_ENABLE;
    UDMA_PAM2MStruct.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    UDMA_PAM2MStruct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    UDMA_PAM2MStruct.UDMA_Mode = PA2M_MODE_NORMAL;
    UDMA_PAM2MStruct.UDMA_PER_SEL = UDMA_SEL_I2C2_I2C_DMA_RX;
    udma_pam2m_init(I2C2_I2C_DMA_RX_DMA_CH, &UDMA_PAM2MStruct);

    i2c_set_tx_size(I2C1, BUFFER_SIZE*4);
    i2c_set_rx_size(I2C2, BUFFER_SIZE*4);

    i2c_rx_dma_start(I2C2, ENABLE);
    i2c_tx_dma_start(I2C1, ENABLE);

    i2c_dma_cfg(I2C2, ENABLE);
    i2c_dma_cfg(I2C1, ENABLE);

    while (!i2c_get_status(I2C1, I2C_STATUS_EOT)) {}
    i2c_clear_status(I2C1, I2C_STATUS_EOT);
    i2c_stop(I2C1);
    i2c_wait_stop_over(I2C1);
    while (!i2c_get_status(I2C2, I2C_STATUS_EOT)) {}
    i2c_clear_status(I2C2, I2C_STATUS_EOT);

    i2c_dma_cfg(I2C2, DISABLE);
    i2c_dma_cfg(I2C1, DISABLE);

    g_i2c_state = i2c_memory_compare((uint32_t *)g_i2c_src_base_addr, (uint32_t *)g_i2c_dst_base_addr, BUFFER_SIZE);
    if (SUCCESS == g_i2c_state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
