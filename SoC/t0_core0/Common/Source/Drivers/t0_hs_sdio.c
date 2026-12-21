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

/**
  * @file t0_hs_sdio.c
  * @brief source file for the HS_SDIO
  */

#define DMA_IRQ_OFFSET                     0x1C00U

/* Includes ------------------------------------------------------------------*/
#include "t0_hs_sdio.h"
#include "t0.h"

/**
  * @brief  Initialize the HS SDIO init structure with default values.
  *
  * @param  sdio_init  pointer to a HS_SDIO_InitTypeDef structure to fill
  */
void hs_sdio_struct_init(HS_SDIO_InitTypeDef *sdio_init)
{
    sdio_init->ClkDiv = 0;

    sdio_init->AutoStop = DISABLE;
    sdio_init->DataLineBsyChk = DISABLE;
    sdio_init->ClkStop = ENABLE;
    sdio_init->HighWidthMode = ENABLE;
    sdio_init->DataCrcChk = ENABLE;

    sdio_init->DataTimeOutCnt = 2047;
    sdio_init->PowerUpCnt = 73;
    sdio_init->WaitRspCnt = 63;
    sdio_init->WaitEotCnt = 15;
    sdio_init->TxDelayCnt = 7;
    sdio_init->SlvMode = DISABLE;
}

/**
  * @brief  Initialize the HS SDIO peripheral with the given configuration.
  *
  * @param  HS_SDIOx   select the HS SDIO peripheral
  * @param  sdio_init  pointer to a HS_SDIO_InitTypeDef structure
  */
void hs_sdio_init(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_InitTypeDef *sdio_init)
{
    uint32_t reg_tmp = 0;
    /* timeout and delay cnt cfg */
    HS_SDIOx->DATA_TIMEOUT = (sdio_init->DataTimeOutCnt & HS_SDIO_DATA_TIMEOUT_CNT_MASK);
    HS_SDIOx->CMD_POWERUP = (sdio_init->PowerUpCnt & HS_SDIO_CMD_POWERUP_CNT_MASK);
    HS_SDIOx->CMD_WAIT_RSP = (sdio_init->WaitRspCnt & HS_SDIO_CMD_WAIT_RSP_CNT_MASK);
    HS_SDIOx->CMD_WAIT_EOT = (sdio_init->WaitEotCnt & HS_SDIO_CMD_WAIT_EOT_CNT_MASK);
    HS_SDIOx->DATA_TX_DELAY = (sdio_init->TxDelayCnt & HS_SDIO_DATA_TX_DELAY_CNT_MASK);

    /* clk div config */
    hs_sdio_clock_div_config(HS_SDIOx, sdio_init->ClkDiv);

    /* control reg config */
    reg_tmp = HS_SDIOx->CR;
    reg_tmp &= ~(HS_SDIO_CR_AUTO_CMD12 | HS_SDIO_CR_DAT_LINE_BSY_CHECK | HS_SDIO_CR_CLK_STOP |  \
                HS_SDIO_CR_HIGH_WIDTH_MODE | HS_SDIO_CR_DATA_CRC_CHECK | HS_SDIO_CR_SLAVE_MODE);
    if (ENABLE == sdio_init->AutoStop) {
        reg_tmp |= HS_SDIO_CR_AUTO_CMD12_ENABLE;
    }
    if (ENABLE == sdio_init->DataLineBsyChk) {
        reg_tmp |= HS_SDIO_CR_DAT_LINE_BSY_CHECK;
    }
    if (ENABLE == sdio_init->ClkStop) {
        reg_tmp |= HS_SDIO_CR_CLK_STOP_ENABLE;
    }
    if (ENABLE == sdio_init->HighWidthMode) {
        reg_tmp |= HS_SDIO_CR_HIGH_WIDTH_MODE_ENABLE;
    }
    if (ENABLE == sdio_init->DataCrcChk) {
        reg_tmp |= HS_SDIO_CR_DATA_CRC_CHECK_ENABLE;
    }

    if (ENABLE == sdio_init->SlvMode) {
        reg_tmp |= HS_SDIO_CR_SLAVE_MODE;
    }

    HS_SDIOx->CR = reg_tmp;
}

/**
  * @brief  Set HS_SDIO Power state to ON.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @return None
  */
void hs_sdio_power_state_on(HS_SDIO_TypeDef *HS_SDIOx)
{
    /* Set power state to ON */
    HS_SDIOx->CR |= HS_SDIO_POWER_ON;
}

/**
  * @brief  Set HS_SDIO Power state to OFF.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @return None
  */
void hs_sdio_power_state_off(HS_SDIO_TypeDef *HS_SDIOx)
{
  /* Set power state to OFF */
  HS_SDIOx->CR &= ((~HS_SDIO_CR_POWER_ON_MODE_ENABLE_MASK) | HS_SDIO_POWER_OFF);
}

/**
  * @brief  Get HS_SDIO Power state.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @return Power status of the controller. The returned value can be one of the
  *         following values:
  *            - 0x01: Power OFF
  *            - 0x03: Power ON
  */
uint32_t hs_sdio_get_power_state(HS_SDIO_TypeDef *HS_SDIOx)
{
  return ((HS_SDIOx->CR & HS_SDIO_CR_POWER_ON_MODE_ENABLE_MASK) >> HS_SDIO_CR_POWER_ON_MODE_ENABLE_OFS);
}

/**
 * @brief  HS_SDIO dma enable control.
 * @param  HS_SDIOx select the HS_SDIO peripheral.
 * @param  control dma enable control status
 *         This parameter can be ENABLE or DISABLE.
 */
void hs_sdio_dma_start(HS_SDIO_TypeDef *HS_SDIOx, ControlStatus control)
{
    if (ENABLE == control) {
        HS_SDIOx->CR |= HS_SDIO_CR_DMA_ENABLE;
    } else {
        HS_SDIOx->CR &= ~(HS_SDIO_CR_DMA_ENABLE);
    }
}

/**
  * @brief  Checks whether the specified HS_SDIO flag is set or not.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  status specifies the flag to check.
  *   @arg  HS_SDIO_STATUS_EOT  Transmission end flag
  *   @arg  HS_SDIO_STATUS_ERR  Transmission error flag
  *   @arg  HS_SDIO_STATUS_TXUDR_ERR  tx udr error flag
  *   @arg  HS_SDIO_STATUS_TXOVF_ERR  tx ovf error flag
  *   @arg  HS_SDIO_STATUS_RXUDR_ERR  rx udr error flag
  *   @arg  HS_SDIO_STATUS_RXOVF_ERR  rx udr error flag
  *   @arg  HS_SDIO_STATUS_BUSY  sdio busy flag
  *   @arg  HS_SDIO_STATUS_IRQ_CHECK  sdio interrupt check
  *   @arg  HS_SDIO_STATUS_BLOCK_DONE  sdio block done
  *   @arg  HS_SDIO_STATUS_CMD_ERR_NO  No error
  *   @arg  HS_SDIO_STATUS_CMD_ERR_TIMEOUT  cmd timeout error
  *   @arg  HS_SDIO_STATUS_CMD_ERR_DIR  cmd DIR error
  *   @arg  HS_SDIO_STATUS_CMD_ERR_BUSY cmd BUSY
  *   @arg  HS_SDIO_STATUS_CMD_ERR_CRCERR  cmd CRC error
  *   @arg  HS_SDIO_STATUS_DATA_ERR_NO  No error
  *   @arg  HS_SDIO_STATUS_DATA_ERR_TIMEOUT data TIMEOUT error
  *   @arg  HS_SDIO_STATUS_DATA_ERR_BUSY  data BUSY
  *   @arg  HS_SDIO_STATUS_DATA_ERR_CRCTIMEOUT data CRC TIMEOUT
  *   @arg  HS_SDIO_STATUS_DATA_ERR_CRCERR  data CRC ERR
  * @return The state of HS_SDIO_STATUS.
  */
uint32_t hs_sdio_get_flag_status(HS_SDIO_TypeDef *HS_SDIOx, uint32_t status)
{
    return HS_SDIOx->STATUS & status;
}

/**
  * @brief  Get interrupt enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  interrupt sdio interrupt enable
  *   @arg  HS_SDIO_IE_TX_IRQ_EN  Transmit watermark enable
  *   @arg  HS_SDIO_IE_RX_IRQ_EN  Receive watermark enable
  *   @arg  HS_SDIO_IE_EOT_IRQ_EN  end interrupt enable
  *   @arg  HS_SDIO_IE_ERR_IRQ_EN  error interrupt enable
  *   @arg  HS_SDIO_IE_TXUDR_ERR_EN  tx udr error interrupt enable
  *   @arg  HS_SDIO_IE_TXOVF_ERR_EN  tx ovf error interrupt enable
  *   @arg  HS_SDIO_IE_RXUDR_ERR_EN  rx udr error interrupt enable
  *   @arg  HS_SDIO_IE_RXOVF_ERR_EN  rx ovf error interrupt enable
  *   @arg  HS_SDIO_IE_IRQ_CHECK_EN  sdio check interrupt enable
  *   @arg  HS_SDIO_IE_BLOCK_DONE_EN   sdio blcok done
  *                 This parameter can be ENABLE or DISABLE.
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_get_interrupt_en(HS_SDIO_TypeDef *HS_SDIOx, uint32_t interrupt)
{
    return (HS_SDIOx->IE & interrupt);
}

/**
  * @brief  Clears the HS_SDIO's pending flags.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  status specifies the flag to clear.
  *   @arg  HS_SDIO_STATUS_EOT  Transmission end flag
  *   @arg  HS_SDIO_STATUS_ERR  Transmission error flag
  *   @arg  HS_SDIO_STATUS_TXUDR_ERR  tx udr error flag
  *   @arg  HS_SDIO_STATUS_TXOVF_ERR  tx ovf error flag
  *   @arg  HS_SDIO_STATUS_RXUDR_ERR  rx udr error flag
  *   @arg  HS_SDIO_STATUS_RXOVF_ERR  rx udr error flag
  */
void hs_sdio_clear_flag(HS_SDIO_TypeDef *HS_SDIOx, uint32_t status)
{
    HS_SDIOx->STATUS = status ;
}

/**
  * @brief  Checks whether the specified HS_SDIO interrupt has occurred or not.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  status specifies the HS_SDIO interrupt source to check.
  *   @arg  HS_SDIO_IP_TX_IRQ Transmit watermark enable
  *   @arg  HS_SDIO_IP_RX_IRQ Receive watermark enable
  *   @arg  HS_SDIO_IP_RX_EMPTY receive fifo empt
  *   @arg  HS_SDIO_IP_TX_FULL send fifo full
  *   @arg  HS_SDIO_IP_TX_EMPTY send fifo empt
  *   @arg  HS_SDIO_IP_RX_FULL receive fifo full
  * @return The new state of HS_SDIO_IT (SET or RESET).
  */
uint32_t hs_sdio_get_ip_status(HS_SDIO_TypeDef *HS_SDIOx, uint32_t status)
{
    return HS_SDIOx->IP & status;
}

/**
  * @brief  Fills each HS_SDIO_CmdInitStruct member with its default value.
  * @param  HS_SDIO_CmdInitStruct pointer to an HS_SDIO_CmdInitTypeDef
  *         structure which will be initialized.
  */
void hs_sdio_cmd_init_struct_init(HS_SDIO_CmdInitTypeDef *HS_SDIO_CmdInitStruct)
{
    HS_SDIO_CmdInitStruct->HS_SDIO_CmdIndex = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_Response = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_RspLen = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_BusyCheck = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_CrcEn = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_PowerUp = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_CrcCheck= 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_IsStopCmd = 0;
    HS_SDIO_CmdInitStruct->HS_SDIO_Argument= 0;
}

/**
  * @brief  Fills each HS_SDIO_DataInitStruct member with its default value.
  * @param  HS_SDIO_DataSetupStruct pointer to an HS_SDIO_DataInitTypeDef structure
  *         which will be initialized.
  */
void hs_sdio_data_setup_struct_init(HS_SDIO_DataSetupTypeDef *HS_SDIO_DataSetupStruct)
{
    HS_SDIO_DataSetupStruct->DataChannelEn = 0;
    HS_SDIO_DataSetupStruct->TransferDir = 0;
    HS_SDIO_DataSetupStruct->DataBusWidth = 0;
    HS_SDIO_DataSetupStruct->TransferMode = 0;
    HS_SDIO_DataSetupStruct->BlockNum = 0;
    HS_SDIO_DataSetupStruct->BlockSize = 0;
}

/**
  * @brief  Initializes the HS_SDIO data setup according to the specified
  *         parameters in the HS_SDIO_DataSetupStruct.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  HS_SDIO_DataSetupStruct pointer to a HS_SDIO_DataInitTypeDef structure
  *         that contains the configuration information for the HS_SDIO command.
  */
void hs_sdio_data_setup(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_DataSetupTypeDef *HS_SDIO_DataSetupStruct)
{
    uint32_t reg_tmp = 0;

    if (HS_SDIO_CR_STREAM_MODE_ENABLE == HS_SDIO_DataSetupStruct->TransferMode) {
        HS_SDIOx->CR |= HS_SDIO_CR_STREAM_MODE;
    }

    reg_tmp = HS_SDIO_DataSetupStruct->DataChannelEn
              | HS_SDIO_DataSetupStruct->TransferDir
              | HS_SDIO_DataSetupStruct->DataBusWidth
              | HS_SDIO_DataSetupStruct->BlockNum
              | HS_SDIO_DataSetupStruct->BlockSize;
    HS_SDIOx->DATA_SETUP = reg_tmp;
}

/**
  * @brief  config sdio tx rx
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  dir transmit direction
  * @param  buswidth transmit proto
  * @param  blockcnt transmit blk cnt
  * @param  blocksize transmit blk size
  * @param  mode transmit mode
  */
void hs_sdio_tx_rx_config(HS_SDIO_TypeDef *HS_SDIOx,
                          uint32_t dir,
                          uint32_t buswidth,
                          uint32_t blockcnt,
                          uint32_t blocksize,
                          uint32_t mode)
{
    HS_SDIO_DataSetupTypeDef sdio_datasetup;
    hs_sdio_data_setup_struct_init(&sdio_datasetup);
    /* channel enable default */
    sdio_datasetup.DataChannelEn = HS_SDIO_DATA_SETUP_CHANNEL_ENABLE;
    sdio_datasetup.TransferDir = dir;
    sdio_datasetup.DataBusWidth = buswidth;
    sdio_datasetup.BlockNum = HS_SDIO_DATA_SETUP_BLOCK_NUM(blockcnt - 1);
    sdio_datasetup.BlockSize = HS_SDIO_DATA_SETUP_BLOCK_SIZE(blocksize - 1);
    hs_sdio_data_setup(HS_SDIOx, &sdio_datasetup);
}

/**
  * @brief  Clear the HS_SDIO data setup .
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  */
void hs_sdio_clear_data_setup(HS_SDIO_TypeDef *HS_SDIOx)
{
    uint32_t reg_tmp = 0;
    HS_SDIOx->DATA_SETUP = reg_tmp;
}

/**
  * @brief  This bit field represents the HS_SDIO write data timeout counter.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  timeout 32-bit data word to write.
  */
void hs_sdio_set_date_timeout(HS_SDIO_TypeDef *HS_SDIOx, uint32_t timeout)
{
    HS_SDIOx->DATA_TIMEOUT = timeout;
}

/**
  * @brief  Setup sdio clock divider.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  clkdiv clock div number.
  */
void hs_sdio_clock_div_config( HS_SDIO_TypeDef *HS_SDIOx, uint32_t clkdiv)
{
      HS_SDIOx->CLK_DIV = (clkdiv & HS_SDIO_CLK_DIV_NUM_MASK);
}

/**
  * @brief  Write one data word to Tx FIFO.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  data 32-bit data word to write.
  */
void hs_sdio_send_data(HS_SDIO_TypeDef *HS_SDIOx, uint32_t data)
{
    HS_SDIOx->TX_DATA = data;
}

/**
  * @brief  Read one data word from Rx FIFO.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @return Data sdio received
  */
uint32_t hs_sdio_read_data(HS_SDIO_TypeDef *HS_SDIOx)
{
    return HS_SDIOx->RX_DATA;
}

/**
  * @brief  Config Tx FIFO watermark.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  depth Tx watermark
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_set_tx_mark(HS_SDIO_TypeDef *HS_SDIOx, uint32_t depth)
{
    HS_SDIOx->TX_MARK = depth;
}

/**
  * @brief  Config Rx FIFO watermark.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  depth Rx watermark
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_set_rx_mark(HS_SDIO_TypeDef *HS_SDIOx, uint32_t depth)
{
    HS_SDIOx->RX_MARK = depth;
}

/**
  * @brief  Config power count.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  count count
  */
void hs_sdio_set_cmd_power_up_cnt(HS_SDIO_TypeDef *HS_SDIOx, uint32_t count)
{
    HS_SDIOx->CMD_POWERUP = (count - 1);
}

/**
  * @brief  Config interrupt enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  interrupt sdio interrupt enable
  *   @arg  HS_SDIO_IE_TX_IRQ_EN  Transmit watermark enable
  *   @arg  HS_SDIO_IE_RX_IRQ_EN  Receive watermark enable
  *   @arg  HS_SDIO_IE_EOT_IRQ_EN  end interrupt enable
  *   @arg  HS_SDIO_IE_ERR_IRQ_EN  error interrupt enable
  *   @arg  HS_SDIO_IE_TXUDR_ERR_EN  tx udr error interrupt enable
  *   @arg  HS_SDIO_IE_TXOVF_ERR_EN  tx ovf error interrupt enable
  *   @arg  HS_SDIO_IE_RXUDR_ERR_EN  rx udr error interrupt enable
  *   @arg  HS_SDIO_IE_RXOVF_ERR_EN  rx ovf error interrupt enable
  *   @arg  HS_SDIO_IE_IRQ_CHECK_EN  sdio check interrupt enable
  *   @arg  HS_SDIO_IE_BLOCK_DONE_EN   sdio blcok done
  * @param  control interrupt enable control status
  *                 This parameter can be ENABLE or DISABLE.
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_interrupt_en(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_IntTypedef interrupt, ControlStatus control)
{
    if (ENABLE == control) {
        HS_SDIOx->IE |= interrupt;
    } else {
        HS_SDIOx->IE &= ~(interrupt);
    }
}

/**
  * @brief  Config Dma interrupt enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  interrupt select the HS_SDIO DMA interrupt.
  *   @arg  PA2M_FTRANS_IRQ_EN  interrupt enable for Channel0 full transfer
  *   @arg  PA2M_HTRANS_IRQ_EN  interrupt enable for Channel0 half transfer
  *   @arg  PA2M_RSP_ERR_IRQ_EN interrupt enable for Channel0 DMA access error
  * @param  control interrupt enable control status
  *                 This parameter can be ENABLE or DISABLE.
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_dma_interrupt_en(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_DmaIntTypedef interrupt, ControlStatus control)
{
    UDMA_P2M_CHx_Irq_TypeDef *HS_SDIO_DMA = (UDMA_P2M_CHx_Irq_TypeDef *)(ADDR32(HS_SDIOx) + DMA_IRQ_OFFSET);

    if (ENABLE == control) {
        HS_SDIO_DMA->CHX_IRQ_EN |= interrupt;
    } else {
        HS_SDIO_DMA->CHX_IRQ_EN &= ~(interrupt);
    }
}

/**
  * @brief  Clear Dma interrupt enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  interrupt_clr select the HS_SDIO DMA interrupt_clr flag.
  *   @arg  PA2M_FTRANS_IRQ_CLEAR_STAT   clear irq status flag for Channel0 full transfer
  *   @arg  PA2M_HTRANS_IRQ_CLEAR_STAT   clear irq status flag for Channel0 half transfer
  *   @arg  PA2M_RSP_ERR_IRQ_CLEAR_STAT  clear irq status flag for Channel0 DMA access error
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_dma_interrupt_clr(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_DmaIntClrTypedef interrupt_clr)
{
    UDMA_P2M_CHx_Irq_TypeDef *HS_SDIO_DMA = (UDMA_P2M_CHx_Irq_TypeDef *)(ADDR32(HS_SDIOx) + DMA_IRQ_OFFSET);
    HS_SDIO_DMA->CHX_IRQ_CLR = interrupt_clr;
}

/**
  * @brief  Get sdio Dma interrupt status.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  status select the HS_SDIO DMA interrupt status.
  *   @arg  PA2M_FTRANS_IRQ_STAT  interrupt irq status flag for Channel0 full transfer
  *   @arg  PA2M_HTRANS_IRQ_STAT  interrupt irq status flag for Channel0 full transfer
  *   @arg  PA2M_RSP_ERR_IRQ_STAT  interrupt irq status flag for Channel0 DMA access error
  * @return HS_SDIO DMA interrupt status
  */
uint32_t hs_sdio_dma_get_int_stat(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_DmaIntStatTypedef status)
{
    UDMA_P2M_CHx_Irq_TypeDef *HS_SDIO_DMA = (UDMA_P2M_CHx_Irq_TypeDef *)(ADDR32(HS_SDIOx) + DMA_IRQ_OFFSET);
    return (HS_SDIO_DMA->CHX_IRQ_STAT & status);
}

/**
  * @brief  Config sdio clk_stop enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  control clk_stop enable control status
  *                 This parameter can be ENABLE or DISABLE.
  */
void hs_sdio_stop_clk_en(HS_SDIO_TypeDef *HS_SDIOx, ControlStatus control)
{
    if (ENABLE == control) {
        HS_SDIOx->CR |= HS_SDIO_CR_CLK_STOP_ENABLE;
    } else {
        HS_SDIOx->CR &= ~(HS_SDIO_CR_CLK_STOP_ENABLE);
    }
}

/**
  * @brief  Config read wait enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  control clk_stop enable control status
  *                 This parameter can be ENABLE or DISABLE.
  */
void hs_sdio_read_wait_en(HS_SDIO_TypeDef *HS_SDIOx, ControlStatus control)
{
    if (ENABLE == control) {
        HS_SDIOx->CR |= HS_SDIO_CR_READ_WAIT_REQ;
    } else {
        HS_SDIOx->CR &= ~(HS_SDIO_CR_READ_WAIT_REQ);
    }
}

/**
  * @brief  Config sdio DDR mode enable.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  control DDR mode enable
  *                 This parameter can be ENABLE or DISABLE.
  */
void hs_sdio_cfg_ddr_mode(HS_SDIO_TypeDef *HS_SDIOx, ControlStatus control)
{
    if (ENABLE == control) {
        HS_SDIOx->CR |= HS_SDIO_CR_DDR_ENABLE;
    } else {
        HS_SDIOx->CR &= ~(HS_SDIO_CR_DDR_ENABLE);
    }
}

/**
  * @brief  Clears the status of HS_SDIO channel in udma mode.
  * @param  HS_SDIOx: where x can be 0, 1 to select the HS_SDIO peripheral.
  * @param  channel: channel of the DMA Request.
  *                  This parameter can be: COMMAND_CHANNEL,TX_CHANNEL or RX_CHANNEL.
  */
void hs_sdio_udma_clear_channel(HS_SDIO_TypeDef *HS_SDIOx, uint32_t channel)
{
    switch (channel) {
        case RX_CHANNEL:
            HS_SDIOx->RX_CFG = HS_SDIO_RX_CFG_CLR;
            break;
        case TX_CHANNEL:
            HS_SDIOx->TX_CFG = HS_SDIO_TX_CFG_CLR;
            break;
        default :
            break;
    }
}

/**
  * @brief  Initializes the UDMA enqueue channel.
  * @param  HS_SDIOx: where x can be to select the HS_SDIO peripheral.
  * @param  addr: channel UDMA transfer address of associated buffer.
  * @param  size: channel UDMA transfer size of buffer.
  * @param  config:  channel UDMA transfer configuration.
  * @param  channel: dst_base_addr of the UDMA Request sources.
  *  This parameter can be one of the following values:
  *     @arg RX_CHANNEL
  *     @arg TX_CHANNEL
  */

void hs_sdio_udma_enqueue_channel(HS_SDIO_TypeDef *HS_SDIOx,
                                  uint32_t *addr,
                                  uint32_t size,
                                  uint32_t config,
                                  uint32_t channel)
{

    switch (channel) {
        /* push to rx dst_base_addr */
        case (RX_CHANNEL):
            HS_SDIOx->RX_SADDR = CAL_ADDR_LO(addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
            HS_SDIOx->RX_SADDR_HI = CAL_ADDR_HI(addr);
#endif
            HS_SDIOx->RX_SIZE = size;
            HS_SDIOx->RX_CFG = config;
            break;
        /* push to tx dst_base_addr */
        case (TX_CHANNEL):
            HS_SDIOx->TX_SADDR = CAL_ADDR_LO(addr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
            HS_SDIOx->TX_SADDR_HI = CAL_ADDR_HI(addr);
#endif
            HS_SDIOx->TX_SIZE = size;
            HS_SDIOx->TX_CFG = config;
            break;
        default:
            break;
    }
}

/**
  * @brief  Initializes the HS_SDIO Command according to the specified parameters
  *         in the HS_SDIO_CmdInitStruct and send the command.
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  HS_SDIO_CmdInitStruct  pointer to a HS_SDIO_CmdInitTypeDef structure that
  *         contains the configuration information for the HS_SDIO command.
  */
void hs_sdio_send_command(HS_SDIO_TypeDef *HS_SDIOx, HS_SDIO_CmdInitTypeDef *HS_SDIO_CmdInitStruct)
{
    uint32_t tmpreg = 0;

    /* HS_SDIO ARG Configuration */
    HS_SDIOx->CMD_ARG = HS_SDIO_CmdInitStruct->HS_SDIO_Argument;

    /* HS_SDIO CMD Configuration */
    tmpreg = HS_SDIOx->CMD_OP;

    tmpreg &= ~(HS_SDIO_CMD_OP_RSP | HS_SDIO_CMD_OP_RSP_LEN | HS_SDIO_CMD_OP_CRC |                 HS_SDIO_CMD_OP_BUSY
              | HS_SDIO_CMD_OP_POWER_UP | HS_SDIO_CMD_OP_CRC_CHECK |                 HS_SDIO_CMD_OP_STOP_CMD
              | HS_SDIO_CMD_OP_CMD_ENABLE | HS_SDIO_CMD_OP_INDEX_MASK );

    tmpreg = HS_SDIO_CmdInitStruct->HS_SDIO_Response | HS_SDIO_CmdInitStruct->HS_SDIO_RspLen
             | HS_SDIO_CmdInitStruct->HS_SDIO_CrcEn |               HS_SDIO_CmdInitStruct->HS_SDIO_BusyCheck
             | HS_SDIO_CmdInitStruct->HS_SDIO_PowerUp | HS_SDIO_CmdInitStruct->HS_SDIO_CrcCheck
             |               HS_SDIO_CmdInitStruct->HS_SDIO_IsStopCmd | HS_SDIO_CmdInitStruct->HS_SDIO_CmdIndex;

    /* cmd seng enable default when send cmd */
    tmpreg |= HS_SDIO_CMD_OP_CMD_ENABLE_ENABLE;

    /* Write to HS_SDIO CMD_OP */
    HS_SDIOx->CMD_OP = tmpreg;

    /* Start transmission CMD */
    HS_SDIOx->START = HS_SDIO_START_ENABLE;
}

/**
  * @brief  Return the response received from the card for the last command
  * @param  HS_SDIOx select the HS_SDIO peripheral.
  * @param  Response: Specifies the HS_SDIO response register.
  *          This parameter can be one of the following values:
  *            @arg HS_SDIO_RESP1: Response Register 1
  *            @arg HS_SDIO_RESP2: Response Register 2
  *            @arg HS_SDIO_RESP3: Response Register 3
  *            @arg HS_SDIO_RESP4: Response Register 4
  * @retval The Corresponding response register value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_get_response(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Response)
{
    /* Get the response */
    return (*(&(HS_SDIOx->RSP0) + Response));
}

/**
  * @brief  Send the Go Idle State command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_go_idle_state(HS_SDIO_TypeDef *HS_SDIOx)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = 0x0;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_GO_IDLE_STATE;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_NO;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_error(HS_SDIOx);
    return errorstate;
}

/**
  * @brief  Sends host capacity support information and activates the card's
  *         initialization process. Send HS_SDIO_CMD_SEND_OP_COND command
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @parame Argument: Argument used for the command
  * @retval HAL status
  * @param  Argument   configuration value
  * @param  Response   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_op_condition(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument, uint32_t *Response)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SEND_OP_COND;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp3(HS_SDIOx, Response);

    return errorstate;
}

/**
  * @brief  Send the Send CID command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  CID        configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_send_cid(HS_SDIO_TypeDef *HS_SDIOx, uint32_t *CID)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;
    uint32_t reg_status;
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    /* Send CMD2 ALL_SEND_CID */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = 0x0;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_ALL_SEND_CID;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_136;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);
    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & HS_SDIO_STATUS_EOT));

    CID[0] = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP1);
    CID[1] = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP2);
    CID[2] = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP3);
    CID[3] = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP4);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp2(HS_SDIOx);

    return errorstate;
}

/**
  * @brief  Send the Send CSD command and check the response.
  * @param  HS_SDIOx: Pointer to SDMMC register base
  * @param  pRCA: Card RCA
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_set_rel_add(HS_SDIO_TypeDef *HS_SDIOx, uint16_t *pRCA)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Send CMD3 SD_CMD_SET_REL_ADDR */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = 0x0;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SET_REL_ADDR;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp6(HS_SDIOx, SDMMC_CMD_SET_REL_ADDR, pRCA);

    return errorstate;
}

/**
  * @brief  Send the Select Deselect command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  Addr       configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_sel_desel(HS_SDIO_TypeDef *HS_SDIOx, uint64_t Addr)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Send CMD7 HS_SDIO_SEL_DESEL_CARD */
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Addr;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SEL_DESEL_CARD;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_SEL_DESEL_CARD, NULL);

    return errorstate;
}

/**
  * @brief  Send the Bus Width command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @param  BusWidth: BusWidth
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_bus_width(HS_SDIO_TypeDef *HS_SDIOx, uint32_t BusWidth)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = BusWidth;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_APP_SD_SET_BUSWIDTH;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_APP_SD_SET_BUSWIDTH, NULL);

    return errorstate;
}

/**
  * @brief  Send the Send CSD command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @param  Argument: Command Argument
  * @retval HAL status
  * @param  CSD        configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_send_csd(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument, uint32_t *CSD)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Send CMD9 SEND_CSD */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SEND_CSD;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_136;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp2(HS_SDIOx);

    /* Get Card Specific Data */
    CSD[3] = HS_SDIOx->RSP0;
    CSD[2] = HS_SDIOx->RSP1;
    CSD[1] = HS_SDIOx->RSP2;
    CSD[0] = HS_SDIOx->RSP3;

    return errorstate;
}

/**
  * @brief  Send the Operating Condition command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_oper_cond(HS_SDIO_TypeDef *HS_SDIOx)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = HS_SDIO_CHECK_PATTERN;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_HS_SEND_EXT_CSD;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp7(HS_SDIOx);

    return errorstate;
}

/**
  * @brief  Send the Send EXT_CSD command and check the response.
  * @param  HS_SDIOx: Pointer to SDMMC register base
  * @param  Argument: Command Argument
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_send_extcsd(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_HS_SEND_EXT_CSD;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Send the Stop Transfer command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_stop_transfer(HS_SDIO_TypeDef *HS_SDIOx)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Send CMD12 STOP_TRANSMISSION  */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = 0x00;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_STOP_TRANSMISSION;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    HS_SDIO_CmdInitStructure.HS_SDIO_IsStopCmd = HS_SDIO_CMD_OP_STOP_CMD_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_STOP_TRANSMISSION, NULL);

    /* Ignore Address Out Of Range Error, Not relevant at end of memory */
    if (errorstate == HS_SDIO_ERROR_ADDR_OUT_OF_RANGE) {
        errorstate = HS_SDIO_ERROR_NONE;
    }

    return errorstate;
}

/**
  * @brief  Send the Status command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @param  Argument: Command Argument
  * @retval HAL status
  * @param  Response   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_send_status(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument, uint32_t *Response)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SEND_STATUS;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_SEND_STATUS, Response);

    return errorstate;
}

/**
  * @brief  Send the Status register command and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  Argument   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_status_register(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SD_APP_STATUS;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_SD_APP_STATUS, NULL);

    return errorstate;
}

/**
  * @brief  Send the Data Block Lenght command and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  BlockSize  configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_block_length(HS_SDIO_TypeDef *HS_SDIOx, uint32_t BlockSize)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Set Block Size for Card */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = BlockSize;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SET_BLOCKLEN;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_SET_BLOCKLEN, NULL);

    return errorstate;
}

/**
  * @brief  Send the Read Single Block command and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  ReadAdd    configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_read_single_block(HS_SDIO_TypeDef *HS_SDIOx, uint32_t ReadAdd)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

  /* Set Block Size for Card */
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = ReadAdd;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_READ_SINGLE_BLOCK;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

  /* Check for error conditions */

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Send the Read Multi Block command and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  ReadAdd    configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_read_multi_block(HS_SDIO_TypeDef *HS_SDIOx, uint32_t ReadAdd)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Set Block Size for Card */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = ReadAdd;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_READ_MULT_BLOCK;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Set Multi-Block Cmd block len for SDCard and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  BlockCount configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_multi_block_count(HS_SDIO_TypeDef *HS_SDIOx, uint32_t BlockCount)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Set Block Size for Card */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = (uint32_t)BlockCount;;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SET_BLOCK_COUNT;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_WRITE_SINGLE_BLOCK, NULL);

    return errorstate;
}

/**
  * @brief  Send the Write Single Block command and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  WriteAdd   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_write_single_block(HS_SDIO_TypeDef *HS_SDIOx, uint32_t WriteAdd)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    /* Set Block Size for Card */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = (uint32_t)WriteAdd;;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_WRITE_SINGLE_BLOCK;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Send the Write Multi Block command and check the response
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @param  WriteAdd   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_write_multi_block(HS_SDIO_TypeDef *HS_SDIOx, uint32_t WriteAdd)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

  /* Set Block Size for Card */
    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = (uint32_t)WriteAdd;;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_WRITE_MULT_BLOCK;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Send the command asking the accessed card to send its operating
  *         condition register (OCR)
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @param  Argument: Command Argument
  * @retval HAL status
  * @param  Response   configuration value
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_app_oper_command(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument, uint32_t *Response)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = Argument;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_SD_APP_OP_COND;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    errorstate = hs_sdio_get_cmd_resp3(HS_SDIOx, Response);

    return errorstate;
}

/**
  * @brief  Send the Application command to verify that that the next command
  *         is an application specific com-mand rather than a standard command
  *         and check the response.
  * @param  HS_SDIOx: Pointer to HS_SDIO register base
  * @retval HAL status
  * @return SDIO_ERROR_NONE on success, negative error code on failure
  */
uint32_t hs_sdio_cmd_app_command(HS_SDIO_TypeDef *HS_SDIOx, uint32_t Argument)
{
    HS_SDIO_CmdInitTypeDef HS_SDIO_CmdInitStructure;
    uint32_t errorstate;

    hs_sdio_cmd_init_struct_init(&HS_SDIO_CmdInitStructure);
    HS_SDIO_CmdInitStructure.HS_SDIO_Argument = (uint32_t)Argument;;
    HS_SDIO_CmdInitStructure.HS_SDIO_CmdIndex = SDMMC_CMD_APP_CMD;
    HS_SDIO_CmdInitStructure.HS_SDIO_Response = HS_SDIO_CMD_OP_RSP_YES;
    HS_SDIO_CmdInitStructure.HS_SDIO_RspLen = HS_SDIO_CMD_OP_RSP_LEN_48;
    HS_SDIO_CmdInitStructure.HS_SDIO_CrcEn = HS_SDIO_CMD_OP_CRC_ENABLE;
    hs_sdio_send_command(HS_SDIOx, &HS_SDIO_CmdInitStructure);

    /* Check for error conditions */
    /* If there is a HAL_ERROR, it is a MMC card, else
    it is a SD card: SD card 2.0 (voltage range mismatch)
        or SD card 1.x */
    errorstate = hs_sdio_get_cmd_resp1(HS_SDIOx, SDMMC_CMD_APP_CMD, NULL);

    return errorstate;
}

/**
  * @brief  Check the command error status of the last transfer.
  *
  * @param  HS_SDIOx   peripheral or buffer argument
  * @return SDIO_ERROR_NONE when no error is pending
  */
uint32_t hs_sdio_get_cmd_error(HS_SDIO_TypeDef *HS_SDIOx)
{
    uint32_t timeout = HS_SDIO_CMD0TIMEOUT;
    do{
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
    } while (!hs_sdio_get_flag_status(HS_SDIOx, HS_SDIO_STATUS_EOT));

    hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATIC_FLAGS);
    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Wait for the response of the given command and decode the R1 response.
  *
  * @param  HS_SDIOx   select the HS SDIO peripheral
  * @return SDIO_ERROR_NONE on success, SDIO_ERROR_CMD_RSP_TIMEOUT or SDIO_ERROR_CMD_CRC_FAIL on failure
  */
uint32_t hs_sdio_get_cmd_resp1(HS_SDIO_TypeDef *HS_SDIOx, uint16_t SD_CMD, uint32_t *Response)
{
    uint32_t response_r1;
    uint32_t reg_status;
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & (HS_SDIO_STATUS_EOT | HS_SDIO_STATUS_ERR | HS_SDIO_STATUS_CMD_ERR
            | HS_SDIO_STATUS_DATA_ERR)));

    if ((timeout == 0) || (reg_status & HS_SDIO_STATUS_CMD_ERR_TIMEOUT)) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_TIMEOUT);
        return HS_SDIO_ERROR_CMD_RSP_TIMEOUT;
    } else if (reg_status & HS_SDIO_STATUS_CMD_ERR_CRCERR) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_CRCERR);
        return HS_SDIO_ERROR_CMD_CRC_FAIL;
    } else {
        /* Nothing to do */
    }

    /* We have received response, retrieve it for analysis  */
    response_r1 = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP1);
    if (Response) {
        *Response = response_r1;
    }

    hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATIC_FLAGS);

    if ((response_r1 & HS_SDIO_OCR_ERRORBITS) == 0U) {
        return HS_SDIO_ERROR_NONE;
    }
    else if ((response_r1 & HS_SDIO_OCR_ADDR_OUT_OF_RANGE) == HS_SDIO_OCR_ADDR_OUT_OF_RANGE) {
        return HS_SDIO_ERROR_ADDR_OUT_OF_RANGE;
    }
    else if ((response_r1 & HS_SDIO_OCR_ADDR_MISALIGNED) == HS_SDIO_OCR_ADDR_MISALIGNED) {
        return HS_SDIO_ERROR_ADDR_MISALIGNED;
    }
    else if ((response_r1 & HS_SDIO_OCR_BLOCK_LEN_ERR) == HS_SDIO_OCR_BLOCK_LEN_ERR) {
        return HS_SDIO_ERROR_BLOCK_LEN_ERR;
    }
    else if ((response_r1 & HS_SDIO_OCR_ERASE_SEQ_ERR) == HS_SDIO_OCR_ERASE_SEQ_ERR) {
        return HS_SDIO_ERROR_ERASE_SEQ_ERR;
    }
    else if ((response_r1 & HS_SDIO_OCR_BAD_ERASE_PARAM) == HS_SDIO_OCR_BAD_ERASE_PARAM) {
        return HS_SDIO_ERROR_BAD_ERASE_PARAM;
    }
    else if ((response_r1 & HS_SDIO_OCR_WRITE_PROT_VIOLATION) == HS_SDIO_OCR_WRITE_PROT_VIOLATION) {
        return HS_SDIO_ERROR_WRITE_PROT_VIOLATION;
    }
    else if ((response_r1 & HS_SDIO_OCR_LOCK_UNLOCK_FAILED) == HS_SDIO_OCR_LOCK_UNLOCK_FAILED) {
        return HS_SDIO_ERROR_LOCK_UNLOCK_FAILED;
    }
    else if ((response_r1 & HS_SDIO_OCR_COM_CRC_FAILED) == HS_SDIO_OCR_COM_CRC_FAILED) {
        return HS_SDIO_ERROR_COM_CRC_FAILED;
    }
    else if ((response_r1 & HS_SDIO_OCR_ILLEGAL_CMD) == HS_SDIO_OCR_ILLEGAL_CMD) {
        return HS_SDIO_ERROR_ILLEGAL_CMD;
    }
    else if ((response_r1 & HS_SDIO_OCR_CARD_ECC_FAILED) == HS_SDIO_OCR_CARD_ECC_FAILED) {
        return HS_SDIO_ERROR_CARD_ECC_FAILED;
    }
    else if ((response_r1 & HS_SDIO_OCR_CC_ERROR) == HS_SDIO_OCR_CC_ERROR) {
        return HS_SDIO_ERROR_CC_ERR;
    }
    else if ((response_r1 & HS_SDIO_OCR_STREAM_READ_UNDERRUN) == HS_SDIO_OCR_STREAM_READ_UNDERRUN) {
        return HS_SDIO_ERROR_STREAM_READ_UNDERRUN;
    }
    else if ((response_r1 & HS_SDIO_OCR_STREAM_WRITE_OVERRUN) == HS_SDIO_OCR_STREAM_WRITE_OVERRUN) {
        return HS_SDIO_ERROR_STREAM_WRITE_OVERRUN;
    }
    else if ((response_r1 & HS_SDIO_OCR_CID_CSD_OVERWRITE) == HS_SDIO_OCR_CID_CSD_OVERWRITE) {
        return HS_SDIO_ERROR_CID_CSD_OVERWRITE;
    }
    else if ((response_r1 & HS_SDIO_OCR_WP_ERASE_SKIP) == HS_SDIO_OCR_WP_ERASE_SKIP) {
        return HS_SDIO_ERROR_WP_ERASE_SKIP;
    }
    else if ((response_r1 & HS_SDIO_OCR_CARD_ECC_DISABLED) == HS_SDIO_OCR_CARD_ECC_DISABLED) {
        return HS_SDIO_ERROR_CARD_ECC_DISABLED;
    }
    else if ((response_r1 & HS_SDIO_OCR_ERASE_RESET) == HS_SDIO_OCR_ERASE_RESET) {
        return HS_SDIO_ERROR_ERASE_RESET;
    }
    else if ((response_r1 & HS_SDIO_OCR_AKE_SEQ_ERROR) == HS_SDIO_OCR_AKE_SEQ_ERROR) {
        return HS_SDIO_ERROR_AKE_SEQ_ERR;
    }
    else {
        return HS_SDIO_ERROR_GENERAL_UNKNOWN_ERR;
    }
}

/**
  * @brief  Get the R2 response (CID/CSD) of the last command.
  *
  * @param  SDIOx      peripheral or buffer argument
  * @param  pResponse  peripheral or buffer argument
  * @return SDIO_ERROR_NONE on success
  */
uint32_t hs_sdio_get_cmd_resp2(HS_SDIO_TypeDef *HS_SDIOx)
{
    uint32_t reg_status;
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & (HS_SDIO_STATUS_EOT | HS_SDIO_STATUS_ERR | HS_SDIO_STATUS_CMD_ERR
            | HS_SDIO_STATUS_DATA_ERR)));

    if ((timeout == 0) || (reg_status & HS_SDIO_STATUS_CMD_ERR_TIMEOUT)) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_TIMEOUT);
        return HS_SDIO_ERROR_CMD_RSP_TIMEOUT;
    } else if (reg_status & HS_SDIO_STATUS_CMD_ERR_CRCERR) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_CRCERR);
        return HS_SDIO_ERROR_CMD_CRC_FAIL;
    } else {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATIC_CMD_FLAGS);
    }

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Get the R3 response (OCR) of the last command.
  *
  * @param  HS_SDIOx      peripheral or buffer argument
  * @param  response  peripheral or buffer argument
  * @return SDIO_ERROR_NONE on success
  */
uint32_t hs_sdio_get_cmd_resp3(HS_SDIO_TypeDef *HS_SDIOx, uint32_t *response)
{
    uint32_t reg_status;
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & (HS_SDIO_STATUS_EOT | HS_SDIO_STATUS_ERR | HS_SDIO_STATUS_CMD_ERR
            | HS_SDIO_STATUS_DATA_ERR)));

    /* Get command response */
    if (NULL != response) {
        *response = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP1);
    }

    if ((timeout == 0) || (reg_status & HS_SDIO_STATUS_CMD_ERR_TIMEOUT)) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_TIMEOUT);
        return HS_SDIO_ERROR_CMD_RSP_TIMEOUT;
    } else {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATIC_CMD_FLAGS);
    }

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Get the R7 response of the last command.
  *
  * @param  SDIOx      peripheral or buffer argument
  * @param  pResponse  peripheral or buffer argument
  * @return SDIO_ERROR_NONE on success
  */
uint32_t hs_sdio_get_cmd_resp7(HS_SDIO_TypeDef *HS_SDIOx)
{
    uint32_t reg_status;
    /* 8 is the number of required instructions cycles for the below loop statement.The HS_SDIO_CMDTIMEOUT is
       expressed in ms */
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & (HS_SDIO_STATUS_EOT | HS_SDIO_STATUS_ERR | HS_SDIO_STATUS_CMD_ERR
            | HS_SDIO_STATUS_DATA_ERR)));

    if ((timeout == 0) || (reg_status & HS_SDIO_STATUS_CMD_ERR_TIMEOUT)) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_TIMEOUT);
        return HS_SDIO_ERROR_CMD_RSP_TIMEOUT;
    } else if (reg_status & HS_SDIO_STATUS_CMD_ERR_CRCERR) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_CRCERR);
        return HS_SDIO_ERROR_CMD_CRC_FAIL;
    } else {
        /* Nothing to do */
    }

    if (reg_status & HS_SDIO_STATUS_EOT) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_EOT);
    }

    return HS_SDIO_ERROR_NONE;
}

/**
  * @brief  Wait for the response of the given command and decode the R6 response.
  *
  * @param  HS_SDIOx   select the HS SDIO peripheral
  * @param  SD_CMD     command index whose response is read
  * @param  pRCA       pointer that receives the relative card address
  * @return SDIO_ERROR_NONE on success, SDIO_ERROR_CMD_RSP_TIMEOUT or SDIO_ERROR_CMD_CRC_FAIL on failure
  */
uint32_t hs_sdio_get_cmd_resp6(HS_SDIO_TypeDef *HS_SDIOx, uint16_t SD_CMD, uint16_t *pRCA)
{
    uint32_t response_r1;
    uint32_t reg_status;
    uint32_t timeout = HS_SDIO_CMDTIMEOUT * (SystemCoreClock / 8U /1000U);

    do {
        if (timeout-- == 0U) {
            return HS_SDIO_ERROR_TIMEOUT;
        }
        reg_status = HS_SDIO_GET_STATUS(HS_SDIOx);
    } while (!(reg_status & (HS_SDIO_STATUS_EOT | HS_SDIO_STATUS_ERR | HS_SDIO_STATUS_CMD_ERR
            | HS_SDIO_STATUS_DATA_ERR)));

    if ((timeout == 0) || (reg_status & HS_SDIO_STATUS_CMD_ERR_TIMEOUT)) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_TIMEOUT);
        return HS_SDIO_ERROR_CMD_RSP_TIMEOUT;
    } else if (reg_status & HS_SDIO_STATUS_CMD_ERR_CRCERR) {
        hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATUS_CMD_ERR_CRCERR);
        return HS_SDIO_ERROR_CMD_CRC_FAIL;
    } else {
        /* Nothing to do */
    }

    /* We have received response, retrieve it.  */
    response_r1 = hs_sdio_get_response(HS_SDIOx, HS_SDIO_RESP1);
    hs_sdio_clear_flag(HS_SDIOx, HS_SDIO_STATIC_CMD_FLAGS);

    if ((response_r1 & (HS_SDIO_R6_GENERAL_UNKNOWN_ERROR | HS_SDIO_R6_ILLEGAL_CMD | HS_SDIO_R6_COM_CRC_FAILED)) == 0U) {
        *pRCA = (uint16_t) (response_r1 >> 16);

        return HS_SDIO_ERROR_NONE;
    }
    else if ((response_r1 & HS_SDIO_R6_ILLEGAL_CMD) == HS_SDIO_R6_ILLEGAL_CMD) {
        return HS_SDIO_ERROR_ILLEGAL_CMD;
    }
    else if ((response_r1 & HS_SDIO_R6_COM_CRC_FAILED) == HS_SDIO_R6_COM_CRC_FAILED) {
        return HS_SDIO_ERROR_COM_CRC_FAILED;
    }
    else {
        return HS_SDIO_ERROR_GENERAL_UNKNOWN_ERR;
    }
}
