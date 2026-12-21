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
#define FRAMENUM                           4

xkan_init_t g_xkan_init = {0};
xkan_filter_t g_xkan_rx_filter = {0};
xkan_tx_header_t g_xkan_tx_header = {0};
xkan_rx_header_t g_xkan_rx_header = {0};

uint8_t g_KanRxData[BUFSIZE*FRAMENUM];
uint8_t g_KanTxData[BUFSIZE*FRAMENUM];
uint8_t *g_xkan_rx_data = g_KanRxData;
uint8_t *g_xkan_tx_data = g_KanTxData;
volatile uint32_t g_xkan_rx_done = 0;
volatile uint32_t g_xkan_tx_done = 0;

uint8_t g_xkan_tx_msg[8];
uint8_t g_xkan_tmp_msg0[8], tmp_msg1[8], tmp_msg2[8], tmp_msg3[8];

uint16_t g_xkan_timestamp_t[FRAMENUM] = {0};
uint16_t g_xkan_timestamp_r[FRAMENUM] = {0};
uint16_t g_xkan_timestamp_golden[FRAMENUM] = {0x6e, 0x70, 0x82, 0x80};

void xkan_config(void)
{
    /* step0: clk config */

    /* step1: function config */
    xkan_struct_init(&g_xkan_init);
    g_xkan_init.working_mode = XKAN_NORMAL_MODE;
    g_xkan_init.frame_format = XKAN_FRAME_CLASSIC;
    g_xkan_init.time_stamp = ENABLE;
    g_xkan_init.auto_retransmit = DISABLE;
    g_xkan_init.tx_delay_compensation = DISABLE;
    g_xkan_init.transmit_pause = DISABLE;

    /* step2.1: nominal bit timing config(sample-point:75%) */
    g_xkan_init.normal_time.NominalPrescaler = 0x4;
    g_xkan_init.normal_time.NominalSyncJumpWidth = 0x3;
    g_xkan_init.normal_time.NominalTimeSeg1 = 0xb;
    g_xkan_init.normal_time.NominalTimeSeg2 = 0x4;

    /* step2.2: data bit timing config */
    g_xkan_init.data_time.DataPrescaler = 0;
    g_xkan_init.data_time.DataSyncJumpWidth = 0;
    g_xkan_init.data_time.DataTimeSeg1 = 0;
    g_xkan_init.data_time.DataTimeSeg2 = 0;

    /* step3: ram config */
    g_xkan_init.ram_info.MessageRAMOffset = 0;
    g_xkan_init.ram_info.StdFiltersNbr = 2;
    g_xkan_init.ram_info.ExtFiltersNbr = 2;
    g_xkan_init.ram_info.RxFifo0ElmtsNbr = 0;
    g_xkan_init.ram_info.RxFifo0ElmtSize = XKAN_DATA_BYTES_8;
    g_xkan_init.ram_info.RxFifo1ElmtsNbr = 0;
    g_xkan_init.ram_info.RxFifo1ElmtSize = XKAN_DATA_BYTES_8;
    g_xkan_init.ram_info.RxBuffersNbr = 4;
    g_xkan_init.ram_info.RxBufferSize = XKAN_DATA_BYTES_8;

    g_xkan_init.ram_info.TxBuffersNbr = 4;
    g_xkan_init.ram_info.TxFifoElmtsNbr = 0;

    g_xkan_init.ram_info.TxElmtSize = XKAN_DATA_BYTES_8;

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
    g_xkan_rx_filter.IdType = XKAN_STANDARD_ID;
    g_xkan_rx_filter.FilterIndex = 1;
    g_xkan_rx_filter.FilterType = XKAN_FILTER_MASK;
    g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXBUFFER;
    g_xkan_rx_filter.FilterID1 = 0x014;
    g_xkan_rx_filter.FilterID2 = 0x7FF;
    g_xkan_rx_filter.RxBufferIndex = 1;
    xkan_config_filter(XKAN1, &g_xkan_init, &g_xkan_rx_filter, XKAN1_RAM_BASE);
    xkan_config_filter(XKAN0, &g_xkan_init, &g_xkan_rx_filter, XKAN0_RAM_BASE);

    /* step4.2: extend filter config */
    g_xkan_rx_filter.IdType = XKAN_EXTENDED_ID;
    g_xkan_rx_filter.FilterIndex = 0;
    g_xkan_rx_filter.FilterType = XKAN_FILTER_MASK;
    g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXBUFFER;
    g_xkan_rx_filter.FilterID1 = 0x12345678;
    g_xkan_rx_filter.FilterID2 = 0x1FFFFFFF;
    g_xkan_rx_filter.RxBufferIndex = 2;
    xkan_config_filter(XKAN1, &g_xkan_init, &g_xkan_rx_filter, XKAN1_RAM_BASE);
    xkan_config_filter(XKAN0, &g_xkan_init, &g_xkan_rx_filter, XKAN0_RAM_BASE);

    g_xkan_rx_filter.IdType = XKAN_EXTENDED_ID;
    g_xkan_rx_filter.FilterIndex = 1;
    g_xkan_rx_filter.FilterType = XKAN_FILTER_MASK;
    g_xkan_rx_filter.FilterConfig = XKAN_FILTER_TO_RXBUFFER;
    g_xkan_rx_filter.FilterID1 = 0x12345679;
    g_xkan_rx_filter.FilterID2 = 0x1FFFFFFF;
    g_xkan_rx_filter.RxBufferIndex = 3;
    xkan_config_filter(XKAN1, &g_xkan_init, &g_xkan_rx_filter, XKAN1_RAM_BASE);
    xkan_config_filter(XKAN0, &g_xkan_init, &g_xkan_rx_filter, XKAN0_RAM_BASE);

    /* 1.reject frame which has non-matching stand_id or filter extend_id
     * 2.filter remote frame either standard or extended frame
    */
    xkan_config_global_filter(XKAN1, XKAN_REJECT, XKAN_REJECT, XKAN_FILTER_REMOTE, XKAN_FILTER_REMOTE);
    xkan_config_global_filter(XKAN0, XKAN_REJECT, XKAN_REJECT, XKAN_FILTER_REMOTE, XKAN_FILTER_REMOTE);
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
void xkan_send_packet(uint8_t *_DataBuf, uint32_t _Len)
{
    /* step1: cfg send frame */
    g_xkan_tx_header.Identifier = 0x013;
    g_xkan_tx_header.IdType = XKAN_STANDARD_ID;
    g_xkan_tx_header.TxFrameType = XKAN_DATA_FRAME;
    g_xkan_tx_header.DataLength = _Len;
    g_xkan_tx_header.ErrorStateIndicator = XKAN_ESI_ACTIVE;
    g_xkan_tx_header.BitRateSwitch = XKAN_BRS_OFF;
    g_xkan_tx_header.FDFormat = XKAN_CLASSIC_CAN;

    _DataBuf = g_xkan_tmp_msg0;
    xkan_add_message_to_tx_buffer(&g_xkan_init, XKAN1, &g_xkan_tx_header, _DataBuf, XKAN_TX_BUFFER0, XKAN1_RAM_BASE);

    g_xkan_tx_header.Identifier = 0x014;
    g_xkan_tx_header.IdType = XKAN_STANDARD_ID;
    _DataBuf = tmp_msg1;
    xkan_add_message_to_tx_buffer(&g_xkan_init, XKAN1, &g_xkan_tx_header, _DataBuf, XKAN_TX_BUFFER1, XKAN1_RAM_BASE);

    g_xkan_tx_header.Identifier = 0x12345678;
    g_xkan_tx_header.IdType = XKAN_EXTENDED_ID;
    _DataBuf = tmp_msg2;
    xkan_add_message_to_tx_buffer(&g_xkan_init, XKAN1, &g_xkan_tx_header, _DataBuf, XKAN_TX_BUFFER2, XKAN1_RAM_BASE);

    g_xkan_tx_header.Identifier = 0x12345679;
    g_xkan_tx_header.IdType = XKAN_EXTENDED_ID;
    _DataBuf = tmp_msg3;
    xkan_add_message_to_tx_buffer(&g_xkan_init, XKAN1, &g_xkan_tx_header, _DataBuf, XKAN_TX_BUFFER3, XKAN1_RAM_BASE);

    xkan_enable_tx_buffer_request(XKAN1, XKAN_TX_BUFFER0|XKAN_TX_BUFFER1|XKAN_TX_BUFFER2|XKAN_TX_BUFFER3);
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

void xkan0_irq_handler(void)
{
    if (xkan_get_interrupt_status(XKAN0, XKAN_CFG_INT_STATUS_RXB_UPD_INT)
        && xkan_get_interrupt_enable(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN)) {
        xkan_rx_buffer_new_message_callback(XKAN0, &g_xkan_init, &g_xkan_rx_header, g_xkan_rx_data, XKAN0_RAM_BASE);
        g_xkan_timestamp_r[g_xkan_rx_done] = xkan_get_time_stamp(XKAN0);
        g_xkan_rx_done ++;
        g_xkan_rx_data += BUFSIZE;
        if (g_xkan_rx_done == 4 ) xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN, DISABLE);
    }
}

void xkan1_irq_handler(void)
{
    if (xkan_get_interrupt_status(XKAN1, XKAN_CFG_INT_STATUS_TX_TRANS_COMPLETE_INT)
        && xkan_get_interrupt_enable(XKAN1, XKAN_CFG_INT_EN_TX_TRANS_COMPLETE_EN)) {
        xkan_clear_tx_complete(XKAN1);
        g_xkan_timestamp_t[g_xkan_tx_done] = xkan_get_time_stamp(XKAN1);
        g_xkan_tx_done ++;
        if (g_xkan_tx_done == 4 ) xkan_enable_interrupt(XKAN1, XKAN_CFG_INT_EN_TX_TRANS_COMPLETE_EN, DISABLE);
    }
}

void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE, XKAN1_XKAN_RX_IOF_IVAL, XKAN1_XKAN_RX_PAD_SEL, XKAN1_XKAN_RX_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, XKAN1_XKAN_TX_IOF_OVAL, XKAN1_XKAN_TX_PAD_SEL, XKAN1_XKAN_TX_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, XKAN0_XKAN_RX_IOF_IVAL, XKAN0_XKAN_RX_PAD_SEL, XKAN0_XKAN_RX_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, XKAN0_XKAN_TX_IOF_OVAL, XKAN0_XKAN_TX_PAD_SEL, XKAN0_XKAN_TX_HS_SEL, 0, 0);
}

ErrStatus xkan_timestamp_check(uint16_t *ts_t, uint16_t *ts_r)
{
    uint16_t timestamp_dt[FRAMENUM];
    uint16_t timestamp_dr[FRAMENUM];
    timestamp_dt[0] = ts_t[0];
    timestamp_dr[0] = ts_r[0];
    for (int i = 1; i < FRAMENUM; i++) {

        timestamp_dt[i] = ts_t[i] - ts_t[i-1];
        timestamp_dr[i] = ts_r[i] - ts_t[i-1];
    }

    for (int k = 0; k < FRAMENUM; k++) {
        if (timestamp_dt[k] != g_xkan_timestamp_golden[k] || timestamp_dr[k] != g_xkan_timestamp_golden[k]) {
            return ERROR;
        }
    }
    return SUCCESS;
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
    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt XKAN0_IRQn */
    ECLIC_Register_IRQ(XKAN0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    xkan0_irq_handler);

    ECLIC_Register_IRQ(XKAN1_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    xkan1_irq_handler);

    xkan_enable_interrupt(XKAN1, XKAN_CFG_INT_EN_TX_TRANS_COMPLETE_EN, ENABLE);
    xkan_enable_interrupt(XKAN0, XKAN_CFG_INT_EN_RXB_UPD_EN, ENABLE);

    printf("xkan normal_2.0AB_multi_frame test\n\r");
    /* xkan cfg */
    xkan_config();

    /* config int handle */

    /* exit g_xkan_init mode */
    xkan_start(XKAN1);
    xkan_start(XKAN0);

    /* fill g_xkan_tx_msg buffer */
    for (int i = 0; i < BUFSIZE; i++) {
        g_xkan_tmp_msg0[i] = 0x11;
        tmp_msg1[i] = 0x22;
        tmp_msg2[i] = 0x33;
        tmp_msg3[i] = 0x44;

        *(g_xkan_tx_data+BUFSIZE*(FRAMENUM-1)) = tmp_msg3[i];
        *(g_xkan_tx_data+BUFSIZE*(FRAMENUM-2)) = tmp_msg2[i];
        *(g_xkan_tx_data+BUFSIZE*(FRAMENUM-3)) = tmp_msg1[i];
        *g_xkan_tx_data ++ = g_xkan_tmp_msg0[i];
    }

    /*send g_xkan_tx_msg */
    xkan_send_packet(g_xkan_tx_msg, XKAN_DLC_BYTES_8);

    /* wait for read over for rx_buffer */
    while (g_xkan_rx_done != FRAMENUM || g_xkan_tx_done != FRAMENUM) {}

    /* compare the read buffer and write buffer */
    if (SUCCESS != xkan_mem_compare(g_KanTxData, g_KanRxData, BUFSIZE * FRAMENUM) || SUCCESS
        != xkan_timestamp_check(g_xkan_timestamp_t, g_xkan_timestamp_r)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1);
}
