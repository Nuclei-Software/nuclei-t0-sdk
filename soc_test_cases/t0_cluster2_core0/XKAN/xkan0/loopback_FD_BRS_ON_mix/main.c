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
#include "t0_sdk_hal.h"

#define BUFSIZE                            8

xkan_init_t g_xkan_init = {0};
xkan_filter_t g_xkan_rx_filter = {0};
xkan_tx_header_t g_xkan_tx_header = {0};
xkan_rx_header_t g_xkan_rx_header = {0};

uint8_t g_xkan_tx_msg[BUFSIZE];
uint8_t g_xkan_tx_msg1[BUFSIZE];
uint8_t g_KanRxData[BUFSIZE];
uint8_t g_KanRxData1[BUFSIZE];

volatile uint8_t g_xkan_rxfifo_done = 0;
volatile uint8_t g_xkan_rxbuf_done = 0;

void xkan_config(uint8_t tx_fifo, uint8_t tx_buffer, uint8_t rx_fifo, uint8_t rx_buffer)
{
    /* step0: clk config */

    /* step1: function config */
    xkan_struct_init(&g_xkan_init);
    g_xkan_init.working_mode = XKAN_LOOPBACK_MODE;
    g_xkan_init.frame_format = XKAN_FRAME_FD_BRS;
    g_xkan_init.time_stamp = DISABLE;
    g_xkan_init.auto_retransmit = DISABLE;
    g_xkan_init.tx_delay_compensation = DISABLE;
    g_xkan_init.transmit_pause = DISABLE;

    /* step2.1: nominal bit timing config(sample-point:75%) */
    g_xkan_init.normal_time.NominalPrescaler = 0x4;
    g_xkan_init.normal_time.NominalSyncJumpWidth = 0x3;
    g_xkan_init.normal_time.NominalTimeSeg1 = 0xb;
    g_xkan_init.normal_time.NominalTimeSeg2 = 0x4;

    /* step2.2: data bit timing config(sample-point:75%) */
    g_xkan_init.data_time.DataPrescaler = 0x2;
    g_xkan_init.data_time.DataSyncJumpWidth = 0x3;
    g_xkan_init.data_time.DataTimeSeg1 = 0xb;
    g_xkan_init.data_time.DataTimeSeg2 = 0x4;

    /* step3: ram config */
    g_xkan_init.ram_info.MessageRAMOffset = 0;
    g_xkan_init.ram_info.StdFiltersNbr = 1;
    g_xkan_init.ram_info.ExtFiltersNbr = 0;
    g_xkan_init.ram_info.RxFifo0ElmtsNbr = rx_fifo;
    g_xkan_init.ram_info.RxFifo0ElmtSize = XKAN_DATA_BYTES_8;
    g_xkan_init.ram_info.RxFifo1ElmtsNbr = 0;
    g_xkan_init.ram_info.RxFifo1ElmtSize = XKAN_DATA_BYTES_8;
    g_xkan_init.ram_info.RxBuffersNbr = rx_buffer;
    g_xkan_init.ram_info.RxBufferSize = XKAN_DATA_BYTES_8;

    g_xkan_init.ram_info.TxBuffersNbr = tx_buffer;
    g_xkan_init.ram_info.TxFifoElmtsNbr = tx_fifo;

    g_xkan_init.ram_info.TxElmtSize = XKAN_DATA_BYTES_8;

    xkan_init(XKAN0, &g_xkan_init);

    /* step4.1: standard filter config */
    g_xkan_rx_filter.IdType = XKAN_STANDARD_ID;
    g_xkan_rx_filter.FilterIndex = 0;
    g_xkan_rx_filter.FilterType = XKAN_FILTER_MASK;
    if (rx_buffer == 1) {
        g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXBUFFER;
    } else if (rx_fifo == 1) {
        g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXFIFO0;
    }
    g_xkan_rx_filter.FilterID1 = 0x014;
    g_xkan_rx_filter.FilterID2 = 0x7FF;

    g_xkan_rx_filter.RxBufferIndex = 0;
    xkan_config_filter(XKAN0, &g_xkan_init, &g_xkan_rx_filter, XKAN0_RAM_BASE);

    /* step4.2: extend filter config */

    /* 1.reject frame which has non-matching stand_id or filter extend_id
     * 2.filter remote frame either standard or extended frame
    */
    xkan_config_global_filter(XKAN0, XKAN_REJECT, XKAN_REJECT, XKAN_FILTER_REMOTE, XKAN_FILTER_REMOTE);
    xkan_config_rx_fifo_watermark(XKAN0, XKAN_CFG_RX_FIFO0, 0);
}

/**
  * @brief  xkan_send_packet send xkan frame to bus
  * @param  _DataBuf: send data buffer
  * @param  _Len: data length
  *             XKAN_DLC_BYTES_0
  *             XKAN_DLC_BYTES_1
  *             XKAN_DLC_BYTES_2
  *             XKAN_DLC_BYTES_3
  *             XKAN_DLC_BYTES_4
  *             XKAN_DLC_BYTES_5
  *             XKAN_DLC_BYTES_6
  *             XKAN_DLC_BYTES_7
  *             XKAN_DLC_BYTES_8
  *             XKAN_DLC_BYTES_12
  *             XKAN_DLC_BYTES_16
  *             XKAN_DLC_BYTES_20
  *             XKAN_DLC_BYTES_24
  *             XKAN_DLC_BYTES_32
  *             XKAN_DLC_BYTES_48
  *             XKAN_DLC_BYTES_64
  */
void xkan_send_packet(uint8_t *_DataBuf, uint32_t _Len, BOOL fifo)
{
    /* step1: cfg send frame */
    g_xkan_tx_header.Identifier = 0x014;
    g_xkan_tx_header.IdType = XKAN_STANDARD_ID;
    g_xkan_tx_header.TxFrameType = XKAN_DATA_FRAME;
    g_xkan_tx_header.DataLength = _Len;
    g_xkan_tx_header.ErrorStateIndicator = XKAN_ESI_ACTIVE;
    g_xkan_tx_header.BitRateSwitch = XKAN_BRS_ON;
    g_xkan_tx_header.FDFormat = XKAN_FD_CAN;

    if (fifo) {
        xkan_add_message_to_tx_fifo(&g_xkan_init, XKAN0, &g_xkan_tx_header, _DataBuf, XKAN0_RAM_BASE);
    } else {
        xkan_add_message_to_tx_buffer(&g_xkan_init,
                                      XKAN0,
                                      &g_xkan_tx_header,
                                      _DataBuf,
                                      XKAN_TX_BUFFER0,
                                      XKAN0_RAM_BASE);
        xkan_enable_tx_buffer_request(XKAN0, XKAN_TX_BUFFER0);
    }
}

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
static ErrStatus xkan_mem_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/* XKAN iomux cfg */

void xkan0_irq_handler(void)
{
    if (xkan_get_interrupt_status(XKAN0, XKAN_CFG_INT_STATUS_RXB_UPD_INT)
        && xkan_get_interrupt_enable(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN)) {
        xkan_rx_buffer_new_message_callback(XKAN0, &g_xkan_init, &g_xkan_rx_header, g_KanRxData, XKAN0_RAM_BASE);
        xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN, DISABLE);
        g_xkan_rxbuf_done = 1;
    }
    if (xkan_get_interrupt_status(XKAN0, XKAN_CFG_INT_STATUS_RXF0_WM_INT)
        && xkan_get_interrupt_enable(XKAN0, XKAN_CFG_INT_EN_RXF0_WM_EN)) {
        xkan_rx_fifo0_callback(XKAN0, &g_xkan_init, &g_xkan_rx_header, g_KanRxData1, XKAN0_RAM_BASE);
        xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXF0_WM_EN, DISABLE);
        g_xkan_rxfifo_done = 1;
    }
}

void main(void)
{

    #ifdef MISC_HAS_XKAN0_HAS_CLK
    xkan0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_XKAN0_RST
    xkan0_set_rst(DISABLE);
    xkan0_set_rst(ENABLE);
    #endif

    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_XKAN0_CLK_DIV
    xkan0_clk_div(0);
    #endif

    #ifdef MISC_HAS_XKAN0_INTF_CLK_DIV
    xkan0_intf_clk_div(1);
    #endif
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt XKAN0_IRQn */
    ECLIC_Register_IRQ(XKAN0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    xkan0_irq_handler);

    xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXF0_WM_EN, ENABLE);

    board_xkan0_init();

    /* fill g_xkan_tx_msg buffer */
    for (int i = 0; i < BUFSIZE; i++) {
        g_xkan_tx_msg[i] = i + 0x10;
        g_xkan_tx_msg1[i] = 0xff - i;
    }

    printf("xkan loopback_FD_BRS_ON_mix test\n\r");
    /* xkan cfg */

    xkan_config(0,1,1,0);
    /* exit g_xkan_init mode */
    xkan_start(XKAN0);
    /*send g_xkan_tx_msg */
    xkan_send_packet(g_xkan_tx_msg, XKAN_DLC_BYTES_8, 0);
    while (!g_xkan_rxfifo_done);

    #ifdef MISC_HAS_XKAN0_RST
    xkan0_set_rst(DISABLE);
    xkan0_set_rst(ENABLE);
    #endif

    xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN, ENABLE);
    xkan_config(1,0,0,1);
    /* exit g_xkan_init mode */
    xkan_start(XKAN0);
    /*send g_xkan_tx_msg */
    xkan_send_packet(g_xkan_tx_msg1, XKAN_DLC_BYTES_8, 1);
    while (!g_xkan_rxbuf_done);

    /* compare the read buffer and write buffer */
    if (SUCCESS != xkan_mem_compare(g_xkan_tx_msg, g_KanRxData1, BUFSIZE) || SUCCESS
        != xkan_mem_compare(g_xkan_tx_msg1, g_KanRxData, BUFSIZE)) {
        simulation_fail();
    }

    simulation_pass();

    while (1);
}
