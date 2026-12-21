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

#define FRAMENUM                           2
#define MAX_FRAME                          64

xkan_init_t g_xkan_init = {0};
xkan_filter_t g_xkan_rx_filter = {0};
xkan_tx_header_t g_xkan_tx_header = {0};
xkan_rx_header_t g_xkan_rx_header = {0};

uint8_t g_KanRxData[MAX_FRAME*FRAMENUM] = {0};
uint8_t g_KanTxData[MAX_FRAME*FRAMENUM] = {0};
uint8_t *g_xkan_rx_data = g_KanRxData;
uint8_t *g_xkan_tx_data = g_KanTxData;
volatile uint8_t g_xkan_bufsize;
volatile uint32_t g_xkan_rx_done = 0;

uint8_t *g_xkan_tx_msg;
uint8_t g_xkan_tmp_msg0[MAX_FRAME]  = {0};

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
void xkan_send_packet(uint8_t *_DataBuf, uint32_t _Len)
{
    /* step1: cfg send frame */
    g_xkan_tx_header.Identifier = 0x013;
    g_xkan_tx_header.IdType = XKAN_STANDARD_ID;
    g_xkan_tx_header.TxFrameType = XKAN_DATA_FRAME;
    g_xkan_tx_header.DataLength = _Len;
    g_xkan_tx_header.ErrorStateIndicator = XKAN_ESI_ACTIVE;
    g_xkan_tx_header.BitRateSwitch = XKAN_BRS_ON;
    g_xkan_tx_header.FDFormat = XKAN_FD_CAN;

    _DataBuf = g_xkan_tmp_msg0;
    xkan_add_message_to_tx_buffer(&g_xkan_init, XKAN1, &g_xkan_tx_header, _DataBuf, XKAN_TX_BUFFER0, XKAN1_RAM_BASE);

    xkan_enable_tx_buffer_request(XKAN1, XKAN_TX_BUFFER0);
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

void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE, XKAN1_XKAN_RX_IOF_IVAL, XKAN1_XKAN_RX_PAD_SEL, XKAN1_XKAN_RX_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, XKAN1_XKAN_TX_IOF_OVAL, XKAN1_XKAN_TX_PAD_SEL, XKAN1_XKAN_TX_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, XKAN0_XKAN_RX_IOF_IVAL, XKAN0_XKAN_RX_PAD_SEL, XKAN0_XKAN_RX_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, XKAN0_XKAN_TX_IOF_OVAL, XKAN0_XKAN_TX_PAD_SEL, XKAN0_XKAN_TX_HS_SEL, 0, 0);
}

void main(void)
{
    #ifdef MISC_HAS_XKAN1_HAS_CLK
    xkan1_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_XKAN1_RST
    xkan1_set_rst(DISABLE);
    xkan1_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_XKAN1_CLK_DIV
    xkan1_clk_div(1);
    #endif

    #ifdef MISC_HAS_XKAN1_INTF_CLK_DIV
    xkan1_intf_clk_div(4);
    #endif

    #ifdef MISC_HAS_XKAN0_HAS_CLK
    xkan0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_XKAN0_RST
    xkan0_set_rst(DISABLE);
    xkan0_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_XKAN0_CLK_DIV
    xkan0_clk_div(1);
    #endif

    #ifdef MISC_HAS_XKAN0_INTF_CLK_DIV
    xkan0_intf_clk_div(4);
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    iomux_config();

    printf("xkan normal_FD_dlc_test\n\r");
    /* xkan cfg */
    uint32_t data_bytes = 0;
    for (int i = 0; i<16;i++) {
        if (i <= 8) {
            data_bytes = 0x4;
            g_xkan_bufsize = i;
        } else if (i == 9) {
            g_xkan_bufsize = 12;
            data_bytes = 0x5;
        } else if (i == 10) {
            g_xkan_bufsize = 16;
            data_bytes = 0x6;
        } else if (i == 11) {
            g_xkan_bufsize = 20;
            data_bytes = 0x7;
        } else if (i == 12) {
            g_xkan_bufsize = 24;
            data_bytes = 0x8;
        } else if (i == 13) {
            g_xkan_bufsize = 32;
            data_bytes = 0xA;
        } else if (i == 14) {
            g_xkan_bufsize = 48;
            data_bytes = 0xE;
        } else if (i == 15) {
            g_xkan_bufsize = 64;
            data_bytes = 0x12;
        } else {
            printf("wrong cfg\n");
        }

        #ifdef MISC_HAS_XKAN1_RST
        xkan1_set_rst(DISABLE);
        xkan1_set_rst(ENABLE);
        #endif

        #ifdef MISC_HAS_XKAN0_RST
        xkan0_set_rst(DISABLE);
        xkan0_set_rst(ENABLE);
        #endif

        /* step0: clk config */
        /* step1: function config */
        xkan_struct_init(&g_xkan_init);
        g_xkan_init.working_mode = XKAN_NORMAL_MODE;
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

        g_xkan_init.ram_info.RxBuffersNbr = 1;
        g_xkan_init.ram_info.RxBufferSize = data_bytes;
        g_xkan_init.ram_info.TxBuffersNbr = 1;
        g_xkan_init.ram_info.TxElmtSize = data_bytes;

        xkan_init(XKAN1, &g_xkan_init);
        xkan_init(XKAN0, &g_xkan_init);
        /* step4.1: standard filter config */
        g_xkan_rx_filter.IdType = XKAN_STANDARD_ID;
        g_xkan_rx_filter.FilterIndex = 0;
        g_xkan_rx_filter.FilterType = XKAN_FILTER_MASK;
        g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXBUFFER;
        g_xkan_rx_filter.FilterID1 = 0x013;
        g_xkan_rx_filter.FilterID2 = 0x7FF;
        g_xkan_rx_filter.RxBufferIndex = 0;
        xkan_config_filter(XKAN1, &g_xkan_init, &g_xkan_rx_filter, XKAN1_RAM_BASE);
        xkan_config_filter(XKAN0, &g_xkan_init, &g_xkan_rx_filter, XKAN0_RAM_BASE);

        /* 1.reject frame which has non-matching stand_id or filter extend_id
        * 2.filter remote frame either standard or extended frame
        */
        xkan_config_global_filter(XKAN1, XKAN_REJECT, XKAN_REJECT, XKAN_FILTER_REMOTE, XKAN_FILTER_REMOTE);
        xkan_config_global_filter(XKAN0, XKAN_REJECT, XKAN_REJECT, XKAN_FILTER_REMOTE, XKAN_FILTER_REMOTE);
        /* config int handle */
        /* exit g_xkan_init mode */
        xkan_start(XKAN1);
        xkan_start(XKAN0);
        /* fill g_xkan_tx_msg buffer */

        for (int j = 0; j < g_xkan_bufsize; j++) {
            g_xkan_tmp_msg0[j] = 0x10 + j;
            *g_xkan_tx_data ++ = g_xkan_tmp_msg0[j];
        }

        /*send g_xkan_tx_msg */
        xkan_send_packet(g_xkan_tx_msg, i<<16);

        /* wait for read over for rx_buffer */
        while (XKAN0->CFG_RXDATL_RSP == 0 && XKAN0->CFG_RXDATH_RSP == 0);
        xkan_rx_buffer_new_message_callback(XKAN0, &g_xkan_init, &g_xkan_rx_header, g_KanRxData, XKAN0_RAM_BASE);

        /* compare the read buffer and write buffer */
        if (SUCCESS != xkan_mem_compare(g_KanTxData, g_KanRxData, g_xkan_bufsize)) {
            simulation_fail();
        }
        /* point return to header */
        g_xkan_rx_done = 0;
        g_xkan_tx_data -= g_xkan_bufsize;
        g_xkan_rx_data -= g_xkan_bufsize;
    }

    simulation_pass();
    while (1);
}
