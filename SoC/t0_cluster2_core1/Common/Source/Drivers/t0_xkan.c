/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier Apache-2.0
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
 * @file     t0_xkan.c
 * @brief    This file provides all the XKAN firmware functions
 */

#include "t0_xkan.h"
#include <string.h>
#include "t0.h"
#include "t0_conf.h"

/* ------------------------------------------------- Private macro -------------------------------------------------- */
#define XKAN_ELEMENT_MASK_STDID            ((uint32_t)0x1FFC0000U) /* Standard Identifier Mask */
#define XKAN_ELEMENT_MASK_EXTID            ((uint32_t)0x1FFFFFFFU) /* Extended Identifier Mask */
#define XKAN_ELEMENT_MASK_XTD              ((uint32_t)0x20000000U) /* Extended Identifier */
#define XKAN_ELEMENT_MASK_RTR              ((uint32_t)0x40000000U) /* Remote Transmission Request */
#define XKAN_ELEMENT_MASK_TS               ((uint32_t)0x0000FFFFU) /* Timestamp */
#define XKAN_ELEMENT_MASK_DLC              ((uint32_t)0x000F0000U) /* Data Length Code */
#define XKAN_ELEMENT_MASK_BRS              ((uint32_t)0x00100000U) /* Bit Rate Switch */
#define XKAN_ELEMENT_MASK_FDF              ((uint32_t)0x00200000U) /* FD Format */
#define XKAN_ELEMENT_MASK_ESI              ((uint32_t)0x00400000U) /* Error State Indicator */
#define XKAN_ELEMENT_MASK_FIDX             ((uint32_t)0x7F000000U) /* Filter Index */
#define XKAN_ELEMENT_MASK_ANMF             ((uint32_t)0x80000000U) /* Accepted Non-matching Frame */

/* ----------------------------------------------- Private variables ------------------------------------------------ */
DECLARE_PRIVATE_ARRAY(uint8_t, DLCtoBytes, 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64);
DECLARE_PRIVATE_ARRAY(uint8_t, CvtEltSize, 0, 0, 0, 0, 0, 1, 2, 3, 4, 0, 5, 0, 0, 0, 6, 0, 0, 0, 7);

static ErrStatus xkan_calculate_ram_block_addresses(XKAN_TypeDef *xkan, xkan_init_t *init);
static ErrStatus xkan_copy_message_to_ram(xkan_init_t *init,
                                          xkan_tx_header_t *tx_header,
                                          uint8_t *tx_data,
                                          uint32_t buffer_index,
                                          ramtype_t ram_addr);
static void xkan_config_standard_id_mask(XKAN_TypeDef *xkan, uint32_t Mask);
static void xkan_config_extended_id_mask(XKAN_TypeDef *xkan, uint32_t Mask);
/**
  * @brief  xKan info struct initial.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified xKan.
  * @return none
  */
void xkan_struct_init(xkan_init_t *init)
{
    init->working_mode = XKAN_LOOPBACK_MODE;
    init->frame_format = XKAN_FRAME_CLASSIC;
    init->protocol_except_handle = XKAN_EXCEPT_NACK;
    init->time_stamp = DISABLE;

    init->auto_retransmit = DISABLE;
    init->tx_delay_compensation = DISABLE;
    init->transmit_pause = DISABLE;
    init->receive_in_arb_loss = ENABLE;

    init->normal_time.NominalPrescaler = 0;
    init->normal_time.NominalSyncJumpWidth = 0;
    init->normal_time.NominalTimeSeg1 = 0;
    init->normal_time.NominalTimeSeg2 = 0;

    init->data_time.DataPrescaler = 0;
    init->data_time.DataSyncJumpWidth = 0;
    init->data_time.DataTimeSeg1 = 0;
    init->data_time.DataTimeSeg2 = 0;

    memset(&(init->ram_info), 0, sizeof(xkan_ram_info_t));
}

/**
  * @brief  Initialize flexan.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified xKan.
  * @return none
  */
ErrStatus xkan_init(XKAN_TypeDef *xkan, xkan_init_t *init)
{
    /* disable xkan */
    xkan_enable_kernel(xkan, DISABLE);

    /* exit sleep mode */
    xkan_sleep(xkan, DISABLE);

    /* exit clock stop mode */
    xkan_clk_stop(xkan, DISABLE);

    /* enter initialisation state */
    xkan_enter_init(xkan);

    /* Configure xkan feature */
    /* time trigger communication mode */
    if (ENABLE == init->time_stamp) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_TIMESTAMP_EN;
    } else {
        xkan->CFG_MCR &= ~XKAN_CFG_MCR_TIMESTAMP_EN;
    }

    /* Configure automatic retransmit mode */
    if (ENABLE == init->auto_retransmit) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_AUTO_RETRANS_EN;
    } else {
        xkan->CFG_MCR &= ~XKAN_CFG_MCR_AUTO_RETRANS_EN;
    }

    /* Configure transmit compensation */
    if (ENABLE == init->tx_delay_compensation) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_TDC_EN;
    } else {
        xkan->CFG_MCR &= ~XKAN_CFG_MCR_TDC_EN;
    }

    /* Configure tx pause */
    if (ENABLE == init->transmit_pause) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_TXPAUSE;
    } else {
        xkan->CFG_MCR &= ~XKAN_CFG_MCR_TXPAUSE;
    }

    /* Configure receive mode in case of loss arbitration */
    if (ENABLE == init->receive_in_arb_loss) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_BE_RECEIVER_IN_LOSS;
    } else {
        xkan->CFG_MCR &= ~XKAN_CFG_MCR_BE_RECEIVER_IN_LOSS;
    }

    /* Configure protocol exception handling */
    xkan->CFG_MCR &= ~XKAN_CFG_MCR_PROTOCOL_EXCEPTION_HANDLING_MASK;
    if (XKAN_EXCEPT_NACK == init->protocol_except_handle) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_PROTOCOL_EXCEPTION_HANDLING_PRO_EXE_AS_PXE;
    } else if (XKAN_EXCEPT_RSP_FMT_ERR == init->protocol_except_handle) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_PROTOCOL_EXCEPTION_HANDLING_PRO_EXE_AS_FORM_ERR;
    } else if (XKAN_EXCEPT_ACK == init->protocol_except_handle) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_PROTOCOL_EXCEPTION_HANDLING_PRO_EXE_AS_VALID;
    } else {
        return ERROR;
    }

    /* Set XKAN Frame Format */
    if (XKAN_FRAME_CLASSIC == init->frame_format) {
        xkan->CFG_MCR &= (~(XKAN_CFG_MCR_FD_EN | XKAN_CFG_MCR_BRS_EN));
    } else if (XKAN_FRAME_FD_NO_BRS == init->frame_format) {
        xkan->CFG_MCR |= (XKAN_CFG_MCR_FD_EN & (~XKAN_CFG_MCR_BRS_EN));
    } else if (XKAN_FRAME_FD_BRS == init->frame_format) {
        xkan->CFG_MCR |= (XKAN_CFG_MCR_FD_EN | XKAN_CFG_MCR_BRS_EN);
    } else {
        return ERROR;
    }

    /* Set xKan Operating Mode */
    if (XKAN_NORMAL_MODE == init->working_mode) {
        xkan->CFG_TEST &= ~(XKAN_CFG_TEST_LBKM|XKAN_CFG_TEST_SILM);
    } else {
        if (XKAN_LOOPBACK_MODE == init->working_mode) {
            xkan->CFG_TEST |= (XKAN_CFG_TEST_LBKM);
        } else if (XKAN_SILENT_MODE == init->working_mode) {
            xkan->CFG_TEST |= (XKAN_CFG_TEST_SILM);
        } else if (XKAN_SILENT_LOOPBACK_MODE == init->working_mode) {
            xkan->CFG_TEST |= (XKAN_CFG_TEST_LBKM | XKAN_CFG_TEST_SILM);
        } else if (XKAN_RESTRICTED_OPERATION_MODE == init->working_mode) {
            xkan->CFG_MCR |= (XKAN_CFG_MCR_RESTRICTED_OPERATION);
        } else {
            return ERROR;
        }
    }

    /* Check the value of the normal_time */
    if (IS_XKAN_GREATER(init->normal_time.NominalTimeSeg2, init->normal_time.NominalSyncJumpWidth)) {
        /* Set the nominal bit timing register */
        xkan->CFG_NBTR = (((uint32_t)init->normal_time.NominalSyncJumpWidth) << 24)  | \
                                (((uint32_t)init->normal_time.NominalTimeSeg2 - 1) << 17) | \
                                (((uint32_t)init->normal_time.NominalTimeSeg1 - 1) << 9)  | \
                                ((uint32_t)init->normal_time.NominalPrescaler - 1);
    } else {
        return ERROR;
    }

    /* If FD operation with BRS is selected, set the data bit timing register */
    if (XKAN_FRAME_FD_BRS == init->frame_format) {
        /* Check the value of the data_time */
        if (IS_XKAN_GREATER(init->data_time.DataTimeSeg2, init->data_time.DataSyncJumpWidth)) {
            xkan->CFG_DBTR = (((uint32_t)init->data_time.DataSyncJumpWidth) << 14  | \
                                (((uint32_t)init->data_time.DataTimeSeg2 - 1) << 10) | \
                                (((uint32_t)init->data_time.DataTimeSeg1 - 1) << 5)  | \
                                ((uint32_t)init->data_time.DataPrescaler - 1));
        } else {
            return ERROR;
        }
    }

    /* Configure Tx element size */
    if (init->ram_info.TxBuffersNbr + init->ram_info.TxFifoElmtsNbr > 0) {
        xkan->CFG_TX_DSIZE = CvtEltSize[init->ram_info.TxElmtSize];
    }

    /* Configure Rx FIFO 0 element size */
    if (init->ram_info.RxFifo0ElmtsNbr > 0) {
        xkan->CFG_RX_DSIZE |= CvtEltSize[init->ram_info.RxFifo0ElmtSize] << XKAN_CFG_RX_DSIZE_F0_DSIZE_OFS;
    }

    /* Configure Rx FIFO 1 element size */
    if (init->ram_info.RxFifo1ElmtsNbr > 0) {
        xkan->CFG_RX_DSIZE |= CvtEltSize[init->ram_info.RxFifo1ElmtSize] << XKAN_CFG_RX_DSIZE_F1_DSIZE_OFS;
    }

    /* Configure Rx buffer element size */
    if (init->ram_info.RxBuffersNbr > 0) {
        xkan->CFG_RX_DSIZE |= CvtEltSize[init->ram_info.RxBufferSize] << XKAN_CFG_RX_DSIZE_RB_DSIZE_OFS;
    }

    /* Calculate each RAM block address */
    xkan_calculate_ram_block_addresses(xkan, init);

    /* enable xkan */
    xkan_enable_kernel(xkan, ENABLE);

    /* Return function status */
    return SUCCESS;
}

/**
  * @brief  Abort transmission request
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  buffer_index buffer index.
  *                      This parameter can be any combination of \arg XKAN_Tx_location.
  * @return none
  */
ErrStatus xkan_abort_tx_request(XKAN_TypeDef *xkan, uint32_t buffer_index)
{
    uint32_t tx_abort_req = ((xkan->CFG_TXBAR) & (~xkan->CFG_TXREQ_PENDING) & buffer_index);

    if (tx_abort_req) {
        xkan->CFG_TXABORT_REQ = buffer_index;
    } else {
        return ERROR;
    }

    return SUCCESS;
}

/**
  * @brief  stop can icb & ker clk
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  ena
  *     \arg ENABLE
  *     \arg DISABLE
  * @return err status
  */
ErrStatus xkan_clk_stop(XKAN_TypeDef *xkan, ControlStatus ena)
{
    uint32_t timeout = XKAN_TIMEOUT;
    if (ENABLE == ena) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_CLK_STOP_REQ;
        while (timeout--) {
            if (XKAN_CFG_MCR_CLK_STOP_ACK == (xkan->CFG_MCR & XKAN_CFG_MCR_CLK_STOP_ACK)) {
                return SUCCESS;
            }
        }
        return ERROR;
    } else {
        xkan->CFG_MCR &= (~XKAN_CFG_MCR_CLK_STOP_REQ);
    }
    return SUCCESS;
}

/**
  * @brief  Configure ISO 11898-1 protocol mode or not.
  *         CAN FD frame format is according to ISO 11898-1 standard.
  * @param  xkan pointer to an FDCAN_HandleTypeDef structure that contains
  *         the configuration information for the specified FDCAN.
  * @param  ena
  *     \arg ENABLE
  *     \arg DISABLE
  * @return None
  */
void xkan_config_iso_mode(XKAN_TypeDef *xkan, ControlStatus ena)
{
    if (ENABLE == ena) {
        xkan->CFG_ISO_MODE |= XKAN_CFG_ISO_MODE_ENABLE;
    } else {
        xkan->CFG_ISO_MODE &= (~XKAN_CFG_ISO_MODE_ENABLE);
    }
}

/**
  * @brief  Enable the xKan kernel.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  ena
  *     \arg ENABLE
  *     \arg DISABLE
  * @return none
  */
void xkan_enable_kernel(XKAN_TypeDef *xkan, ControlStatus ena)
{
    if (ENABLE == ena) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_ENABLE;
    } else {
        xkan->CFG_MCR &= (~XKAN_CFG_MCR_ENABLE);
    }
}

/**
  * @brief  Init the xKan module.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @return err status
  */
ErrStatus xkan_enter_init(XKAN_TypeDef *xkan)
{
    uint32_t timeout = XKAN_TIMEOUT;
    /* enter initialisation mode */
    xkan->CFG_MCR |= XKAN_CFG_MCR_INITIAL_REQ;
    /* init mode check */
    while (!xkan_get_msr_status(xkan, XKAN_CFG_MSR_INITIAL_ACK)) {
        if (!timeout --) {
            return ERROR;
        }
    }

    return SUCCESS;
}

/**
  * @brief  Start the xKan module.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @return err status
  */
ErrStatus xkan_start(XKAN_TypeDef *xkan)
{
    uint32_t timeout = XKAN_TIMEOUT;
    /* exit initialisation mode */
    xkan->CFG_MCR &= (~XKAN_CFG_MCR_INITIAL_REQ);

    /* normal mode check */
    while (xkan_get_msr_status(xkan, XKAN_CFG_MSR_INITIAL_ACK)) {
        if (!timeout --) {
            return ERROR;
        }
    }

    timeout = XKAN_TIMEOUT;
    while (!xkan_get_msr_status(xkan, XKAN_CFG_MSR_NORMAL_ACK)) {
        if (!timeout --) {
            return ERROR;
        }
    }

    return SUCCESS;
}

/**
  * @brief  Configure xKan sleep function.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  ena
  *     \arg ENABLE
  *     \arg DISABLE
  * @return err status
  */
ErrStatus xkan_sleep(XKAN_TypeDef *xkan, ControlStatus ena)
{
    uint32_t timeout = XKAN_TIMEOUT;

    if (ENABLE == ena) {
        xkan->CFG_MCR |= XKAN_CFG_MCR_SLEEP_REQ;
        /* check sleep state */
        while (!xkan_get_msr_status(xkan, XKAN_CFG_MSR_SLEEP_ACK)) {
            if (!timeout --) {
                return ERROR;
            }
        }
    } else {
        xkan->CFG_MCR &= (~XKAN_CFG_MCR_SLEEP_REQ);
    }

    return SUCCESS;
}

/**
  * @brief XKAN get XKAN_MSR status
  * @param xkan where x can be to select the XKAN peripheral.
  * @param status xkan CFG_MSR status bit
  * @return FlagStatus
  */
FlagStatus xkan_get_msr_status(XKAN_TypeDef *xkan, uint32_t status)
{
    if (status == ((xkan->CFG_MSR) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief XKAN get current timestamp
  * @param xkan where x can be to select the XKAN peripheral.
  * @return Current timestamp
  */
uint16_t xkan_get_time_stamp(XKAN_TypeDef *xkan)
{
    uint16_t timestamp;
    timestamp = xkan->CFG_TIME_STAMP;
    return timestamp;
}

/**
  * @brief XKAN clear transmission complete
  * @param xkan where x can be to select the XKAN peripheral.
  * @return None
  */
void xkan_clear_tx_complete(XKAN_TypeDef *xkan)
{
    uint32_t tmpreg = xkan->CFG_TXB_TRANS;
    xkan->CFG_TXB_TRANS = XKAN_CFG_TXB_TRANS_TX_COMPLETE(tmpreg);
}

/**
  * @brief XKAN clear tx req pending
  * @param xkan where x can be to select the XKAN peripheral.
  * @param  buffer_index buffer index.
  * @return None
  */
void xkan_clear_tx_req_pending(XKAN_TypeDef *xkan, uint32_t buffer_index)
{
    xkan->CFG_TXREQ_PENDING = buffer_index;
}

/**
  * @brief XKAN clear error code
  * @param xkan where x can be to select the XKAN peripheral.
  * @return None
  */
void xkan_clear_err_code(XKAN_TypeDef *xkan)
{
    xkan->CFG_ESR |= XKAN_CFG_ESR_LEC_MASK;
}

/**
  * @brief  Configure the xKan interrupt enable.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  interrupt
  *     \arg XKAN_CFG_INT_STATUS_RXB_UPD_INT
  *     \arg XKAN_CFG_INT_EN_RXF0_WM_EN
  *     \arg XKAN_CFG_INT_EN_RXF0_FILL_EN
  *     \arg XKAN_CFG_INT_EN_RXF0_LOST_EN
  *     \arg XKAN_CFG_INT_EN_RXF0_FULL_EN
  *     \arg XKAN_CFG_INT_EN_RXF1_WM_EN
  *     \arg XKAN_CFG_INT_EN_RXF1_FILL_EN
  *     \arg XKAN_CFG_INT_EN_RXF1_FULL_EN
  *     \arg XKAN_CFG_INT_EN_RXF1_LOST_EN
  *     \arg XKAN_CFG_INT_EN_RXFF_OF_EN
  *     \arg XKAN_CFG_INT_EN_TXFF_UF_EN
  * @param  status
  *     \arg ENABLE
  *     \arg DISABLE
  * @return none
  */
void xkan_enable_interrupt(XKAN_TypeDef *xkan, uint32_t interrupt, ControlStatus status)
{
    if (ENABLE == status) {
        xkan->CFG_INT_EN |= interrupt;
    } else {
        xkan->CFG_INT_EN &= ~(interrupt);
    }
}

/**
  * @brief  Check whether the specified XKAN flag is set or not.
  * @param  xkan XKAN handle.
  * @param  interrupt XKAN flag.
  *          This parameter can be one of \arg XKAN_flags
  * @return int en status
  */
FlagStatus xkan_get_interrupt_enable(XKAN_TypeDef *xkan, uint32_t interrupt)
{
    if (interrupt == ((xkan->CFG_INT_EN) & interrupt)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief  Check whether the specified XKAN flag is set or not.
  * @param  xkan XKAN handle.
  * @param  status XKAN flag.
  *          This parameter can be one of \arg XKAN_flags
  * @return int stasus
  */
FlagStatus xkan_get_interrupt_status(XKAN_TypeDef *xkan, uint32_t status)
{
    if (status == ((xkan->CFG_INT_STATUS) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief  Clear the specified XKAN flag.
  * @param  xkan XKAN handle.
  * @param  status XKAN flag.
  *          This parameter can be one of \arg XKAN_flags
  * @return int stasus
  */
void xkan_clear_interrupt_status(XKAN_TypeDef *xkan, uint32_t status)
{
    xkan->CFG_INT_STATUS = status;
}

/**
  * @brief  Add a message to a dedicated Tx buffer
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified xKan.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  tx_header pointer to a XKAN_TxHeaderTypeDef structure.
  * @param  tx_data pointer to a buffer containing the payload of the Tx frame.
  * @param  buffer_index index of the buffer to be configured.
  *                      This parameter can be a value of \arg XKAN_Tx_location.
  * @param  ram_addr pointer to xKan RAM base address.
  * @return err status
  */
ErrStatus xkan_add_message_to_tx_buffer(xkan_init_t *init,
                                        XKAN_TypeDef *xkan,
                                        xkan_tx_header_t *tx_header,
                                        uint8_t *tx_data,
                                        uint32_t buffer_index,
                                        ramtype_t ram_addr)
{
    /* Check that there is no transmittion request pending for the selected buffer */
    if ((xkan->CFG_TXREQ_PENDING & buffer_index) != 0 || (xkan->CFG_TXBAR & buffer_index) != 0) {
        return ERROR;
    } else {
        /* Add the message to the Tx buffer */
        xkan_copy_message_to_ram(init, tx_header, tx_data, XKAN_HBIT_POSITION(buffer_index), ram_addr);
    }

    /* Return function status */
    return SUCCESS;
}

/**
  * @brief  Add a message to the Tx FIFO and activate the corresponding transmission request
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified xKan.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  tx_header pointer to a xkan_tx_header_t structure.
  * @param  tx_data pointer to a buffer containing the payload of the Tx frame.
  * @param  ram_addr pointer to xKan RAM base address.
  * @return err status
  */
ErrStatus xkan_add_message_to_tx_fifo(xkan_init_t *init,
                                      XKAN_TypeDef *xkan,
                                      xkan_tx_header_t *tx_header,
                                      uint8_t *tx_data,
                                      ramtype_t ram_addr)
{
    uint32_t PutIndex;

    /* Check that the Tx FIFO has an allocated area into the RAM */
    if ((xkan->CFG_TXBUF & XKAN_CFG_TXBUF_TXFIFO_NUM_MASK) == 0) {
        return ERROR;
    }

    /* Check that the Tx FIFO is not full */
    if (xkan->CFG_TXFIFO_STATUS & XKAN_CFG_TXFIFO_STATUS_TXFF_FULL) {
        return ERROR;
    } else {
        /* Retrieve the Tx FIFO PutIndex */
        PutIndex = ((xkan->CFG_TXFIFO_STATUS & XKAN_CFG_TXFIFO_STATUS_TXFF_WPTR) >> 16) + init->ram_info.TxBuffersNbr;
        /* Add the message to the Tx FIFO/Queue */
        xkan_copy_message_to_ram(init, tx_header, tx_data, PutIndex, ram_addr);
        /* Activate the corresponding transmission request */
        xkan->CFG_TXBAR |= (1 << PutIndex);
    }

    return SUCCESS;
}

/**
  * @brief  Configure the xKan reception filter according to the specified
  *         parameters in the xkan_filter_t structure.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified xKan.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  filter_config pointer to an xkan_filter_t structure that
  *         contains the filter configuration information
  * @param  ram_addr pointer to xKan RAM base address.
  * @return err status
  */
ErrStatus xkan_config_filter(XKAN_TypeDef *xkan, xkan_init_t *init, xkan_filter_t *filter_config, ramtype_t ram_addr)
{
    uint32_t FilterElementW1;
    uint32_t FilterElementW2;
    uint32_t *FilterAddress;

    if (filter_config->IdType == XKAN_STANDARD_ID) {
        /* Build filter element */
        if (filter_config->FilterConfig == XKAN_FILTER_TO_RXBUFFER) {
            FilterElementW1 = ((filter_config->FilterType << 30)   | \
                            (filter_config->FilterConfig << 28)    | \
                            (filter_config->FilterID1 << 16)       | \
                            filter_config->RxBufferIndex);
            xkan_config_standard_id_mask(xkan, filter_config->FilterID2);
        } else {
            FilterElementW1 = ((filter_config->FilterType << 30)   | \
                            (filter_config->FilterConfig << 28)    | \
                            (filter_config->FilterID1 << 16)       | \
                            filter_config->FilterID2);
        }

        /* Calculate filter address */
        FilterAddress = ADDR32P(init->ram_info.ram_addr.StandardFilterSA * 4 + (filter_config->FilterIndex * 4)
                        + ram_addr);

        /* Write filter element to the message RAM */
        *FilterAddress = FilterElementW1;
    } else { /* filter_config->IdType == XKAN_EXTENDED_ID */
        /* Build first word of filter element */
        FilterElementW1 = ((filter_config->FilterType << 30) | filter_config->FilterID1);

        /* Build second word of filter element */
        if (filter_config->FilterConfig == XKAN_FILTER_TO_RXBUFFER) {
            FilterElementW2 = ((filter_config->FilterConfig << 30) | filter_config->RxBufferIndex);
            xkan_config_extended_id_mask(xkan, filter_config->FilterID2);
        } else {
            FilterElementW2 = ((filter_config->FilterConfig << 30) | filter_config->FilterID2);
        }

        /* Calculate filter address */
        FilterAddress = ADDR32P(init->ram_info.ram_addr.ExtendedFilterSA * 4 + (filter_config->FilterIndex * 4 * 2)
                        + ram_addr);

        /* Write filter element to the message RAM */
        *FilterAddress++ = FilterElementW1;
        *FilterAddress = FilterElementW2;
    }

    /* Return function status */
    return SUCCESS;
}

/**
  * @brief  Configure the xkan global filter.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  non_matching_std Defines how received messages with 11-bit IDs that
                            do not match any element of the filter list are treated.
                            This parameter can be a value of \arg xKanx_Non_Matching_Frames.
  * @param  non_matching_ext Defines how received messages with 29-bit IDs that
                            do not match any element of the filter list are treated.
                            This parameter can be a value of \arg xKanx_Non_Matching_Frames.
  * @param  reject_remote_std Enable or disable the remote standard frames rejection.
                             This parameter can be set to ENABLE or DISABLE.
  * @param  reject_remote_ext Enable or disable the remote extended frames rejection.
                             This parameter can be set to ENABLE or DISABLE.
  * @return err status
  */
void xkan_config_global_filter(XKAN_TypeDef *xkan,
                               uint32_t non_matching_std,
                               uint32_t non_matching_ext,
                               uint32_t reject_remote_std,
                               uint32_t reject_remote_ext)
{
    /* Configure global filter */
    xkan->CFG_GLOBAL_FILTER = ((non_matching_std << 4U) | (non_matching_ext << 2U) | (reject_remote_std << 1U)
                              | reject_remote_ext);
}

/**
  * @brief  Enable transmission request.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  buffer_index buffer index.
  *                      This parameter can be any combination of \arg XKAN_Tx_location.
  * @return none
  */
void xkan_enable_tx_buffer_request(XKAN_TypeDef *xkan, uint32_t buffer_index)
{
    /* Add transmission request */
    xkan->CFG_TXBAR = buffer_index;
}

/**
  * @brief  Get an XKAN frame from the Rx Buffer/FIFO zone into the message RAM.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified XKAN.
  * @param  RxLocation Location of the received message to be read.
                        This parameter can be a value of \arg XKAN_Rx_location.
  * @param  rx_header pointer to a xkan_rx_header_t structure.
  * @param  rx_data pointer to a buffer where the payload of the Rx frame will be stored.
  * @param  ram_addr pointer to xkan ram address.
  * @return err status
  */
ErrStatus xkan_get_rx_message(XKAN_TypeDef *xkan,
                              xkan_init_t *init,
                              uint32_t RxLocation,
                              xkan_rx_header_t *rx_header,
                              uint8_t *rx_data,
                              ramtype_t ram_addr)
{
    uint32_t *RxAddress;
    uint8_t  *pData;
    uint32_t ByteCounter;
    uint32_t GetIndex = 0;

    uint32_t left;
    uint32_t ptr = 0;

    if (RxLocation == XKAN_RX_FIFO0) { /* Rx element is assigned to the Rx FIFO 0 */
        /* Check that the Rx FIFO 0 has an allocated area into the RAM */
        if ((xkan->CFG_RXFIFO0 & XKAN_CFG_RXFIFO0_RXFF0_NUM_MASK) == 0) {
            return ERROR;
        }
        /* Check that the Rx FIFO 0 is not empty */
        if ((xkan->CFG_RXFIFO0_STATUS & XKAN_CFG_RXFIFO0_STATUS_RXFF0_ENTRY_NUM) == 0) {
            return ERROR;
        } else {
            /* Calculate Rx FIFO 0 element address */
            GetIndex = ((xkan->CFG_RXFIFO0_STATUS & XKAN_CFG_RXFIFO0_STATUS_RXFF0_RPTR) >> 8);
            RxAddress = ADDR32P(init->ram_info.ram_addr.RxFIFO0SA * 4 + (GetIndex * init->ram_info.RxFifo0ElmtSize * 4
                        + ram_addr));
        }
    } else if (RxLocation == XKAN_RX_FIFO1) { /* Rx element is assigned to the Rx FIFO 1 */
        /* Check that the Rx FIFO 1 has an allocated area into the RAM */
        if ((xkan->CFG_RXFIFO1 & XKAN_CFG_RXFIFO1_RXFF1_NUM_MASK) == 0) {
            return ERROR;
        }

        /* Check that the Rx FIFO 0 is not empty */
        if ((xkan->CFG_RXFIFO1_STATUS & XKAN_CFG_RXFIFO1_STATUS_RXFF1_ENTRY_NUM) == 0) {
            return ERROR;
        } else {
            /* Calculate Rx FIFO 1 element address */
            GetIndex = ((xkan->CFG_RXFIFO1_STATUS & XKAN_CFG_RXFIFO1_STATUS_RXFF1_RPTR) >> 8);
            RxAddress = ADDR32P(init->ram_info.ram_addr.RxFIFO1SA * 4 + (GetIndex * init->ram_info.RxFifo1ElmtSize * 4
                        + ram_addr));
        }
    } else { /* Rx element is assigned to a dedicated Rx buffer */
        /* Check that the selected buffer has an allocated area into the RAM */
        if (RxLocation >= init->ram_info.RxBuffersNbr) {
            return ERROR;
        } else {
        /* Calculate Rx buffer address */
            RxAddress = ADDR32P(init->ram_info.ram_addr.RxBufferSA * 4 + (RxLocation * init->ram_info.RxBufferSize * 4
                        + ram_addr));
        }
    }

    /* Retrieve RxFrameType */
    rx_header->RxFrameType = (*RxAddress & XKAN_ELEMENT_MASK_RTR);

    /* Retrieve IdType */
    rx_header->IdType = *RxAddress & XKAN_ELEMENT_MASK_XTD;

    /* Retrieve Identifier */
    if (rx_header->IdType == XKAN_STANDARD_ID) { /* Standard ID element */
        rx_header->Identifier = ((*RxAddress & XKAN_ELEMENT_MASK_STDID) >> 18);
    } else { /* Extended ID element */
        rx_header->Identifier = (*RxAddress & XKAN_ELEMENT_MASK_EXTID);
    }

    /* Next rx addr point */
    RxAddress += 1;

    /* Retrieve NonMatchingFrame */
    rx_header->IsFilterMatchingFrame = ((*RxAddress & XKAN_ELEMENT_MASK_ANMF) >> 31);

    /* Retrieve FilterIndex */
    if (rx_header->FDFormat
        & XKAN_ELEMENT_MASK_FDF ) { /* Receive frame is extend, filter_id is last addr(hardware defined) */
        rx_header->FilterIndex = ((*RxAddress & XKAN_ELEMENT_MASK_FIDX) >> 24) / 2;
    } else {
        rx_header->FilterIndex = ((*RxAddress & XKAN_ELEMENT_MASK_FIDX) >> 24);
    }

    /* Retrieve ErrorStateIndicator */
    rx_header->ErrorStateIndicator = (*RxAddress & XKAN_ELEMENT_MASK_ESI);

    /* Retrieve FDFormat */
    rx_header->FDFormat = (*RxAddress & XKAN_ELEMENT_MASK_FDF);

    /* Retrieve BitRateSwitch */
    rx_header->BitRateSwitch = (*RxAddress & XKAN_ELEMENT_MASK_BRS);

    /* Retrieve DataLength */
    rx_header->DataLength = (*RxAddress & XKAN_ELEMENT_MASK_DLC);

    /* Retrieve RxTimestamp */
    rx_header->RxTimestamp = (*RxAddress & XKAN_ELEMENT_MASK_TS);

    /* Next rx addr point */
    RxAddress += 1;

    /* Retrieve Rx payload */
    pData = (uint8_t *)RxAddress;
    left = DLCtoBytes[rx_header->DataLength >> 16];

    /* Read according to the amount of remaining data */
    while (left >= 0x4) {
        *(rx_data + ptr) = *(pData + ptr);
        *(rx_data + 1 + ptr) = *(pData + 1 + ptr);
        *(rx_data + 2 + ptr) = *(pData + 2 + ptr);
        *(rx_data + 3 + ptr) = *(pData + 3 + ptr);

        ptr  = ptr  + 4;
        left = left - 4;
    }
    while (left >= 0x3) {
        *(rx_data + ptr) = *(pData + ptr);
        *(rx_data + 1 + ptr) = *(pData + 1 + ptr);
        *(rx_data + 2 + ptr) = *(pData + 2 + ptr);

        ptr  = ptr  + 3;
        left = left - 3;
    }
    while (left >= 0x2) {
        *(rx_data + ptr) = *(pData + ptr);
        *(rx_data + 1 + ptr) = *(pData + 1 + ptr);

        ptr  = ptr  + 2;
        left = left - 2;
    }
    while (left >= 0x1) {
        *(rx_data + ptr) = *(pData + ptr);

        ptr  = ptr  + 1 ;
        left = left - 1 ;
    }

    /* Rx element is assigned to the Rx FIFO 0 */
    if (RxLocation == XKAN_RX_FIFO0) {
        /* Acknowledge the Rx FIFO 0 that the oldest element is read so that it increments the GetIndex */
        xkan->CFG_RXFIFO0_ACK = XKAN_CFG_RXFIFO0_ACK_RXF0_ACK;
    }
    else if (RxLocation == XKAN_RX_FIFO1) { /* Rx element is assigned to the Rx FIFO 1 */
        /* Acknowledge the Rx FIFO 1 that the oldest element is read so that it increments the GetIndex */
        xkan->CFG_RXFIFO1_ACK = XKAN_CFG_RXFIFO1_ACK_RXF1_ACK;
    } else { /* Rx element is assigned to a dedicated Rx buffer */
        /* Clear the New Data flag of the current Rx buffer */
        if (RxLocation < XKAN_RX_BUFFER32) {
            xkan->CFG_RXDATL_RSP = (1 << RxLocation);
        } else { /* XKAN_RX_BUFFER32 <= RxLocation <= XKAN_RX_BUFFER63 */

            xkan->CFG_RXDATH_RSP = (1 << (RxLocation - XKAN_RX_LOW_RSP_SIZE));
        }
    }

    /* Return function status */
    return SUCCESS;
}

/**
  * @brief  RxFifo0 callback.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified XKAN.
  * @param  rx_header pointer to a xkan_rx_header_t structure.
  * @param  rx_data pointer to a buffer where the payload of the Rx frame will be stored.
  * @param  ram_addr pointer to xkan ram address.
  * @return none
  */
void xkan_rx_fifo0_callback(XKAN_TypeDef *xkan,
                            xkan_init_t *init,
                            xkan_rx_header_t *rx_header,
                            uint8_t *rx_data,
                            ramtype_t ram_addr)
{
    xkan_get_rx_message(xkan, init, XKAN_RX_FIFO0, rx_header, rx_data, ram_addr);
}

/**
  * @brief  RxFifo1 callback.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified XKAN.
  * @param  rx_header pointer to a xkan_rx_header_t structure.
  * @param  rx_data pointer to a buffer where the payload of the Rx frame will be stored.
  * @param  ram_addr pointer to xkan ram address.
  * @return none
  */
void xkan_rx_fifo1_callback(XKAN_TypeDef *xkan,
                            xkan_init_t *init,
                            xkan_rx_header_t *rx_header,
                            uint8_t *rx_data,
                            ramtype_t ram_addr)
{
    xkan_get_rx_message(xkan, init, XKAN_RX_FIFO1, rx_header, rx_data, ram_addr);
}

/**
  * @brief  Rx Buffer New Message callback.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified XKAN.
  * @param  rx_header pointer to a xkan_rx_header_t structure.
  * @param  rx_data pointer to a buffer where the payload of the Rx frame will be stored.
  * @param  ram_addr pointer to xkan ram address.
  * @return none
  */
void xkan_rx_buffer_new_message_callback(XKAN_TypeDef *xkan,
                                         xkan_init_t *init,
                                         xkan_rx_header_t *rx_header,
                                         uint8_t *rx_data,
                                         ramtype_t ram_addr)
{
    uint8_t i, off;
    uint8_t arrsize = 32;
    ErrStatus state;

    for (i = 0; i < arrsize; i++) {
        off = (xkan->CFG_RXDATL_RSP & (1 << i)) >> i;
        if (off == 1) {
            /* get data from rx_buffer, i is equal to XKAN_RX_BUFFER */
            state = xkan_get_rx_message(xkan, init, i, rx_header, rx_data, ram_addr);
            goto over;
        }
    }

    for (i = 0; i < arrsize; i++) {
        off = (xkan->CFG_RXDATH_RSP & (1 << i)) >> i;
        if (off == 1) {
            /* get data from rx_buffer, i is equal to XKAN_RX_BUFFER */
            state = xkan_get_rx_message(xkan, init, i + XKAN_RX_LOW_RSP_SIZE, rx_header, rx_data, ram_addr);
            goto over;
        }
    }
over:
    return;
}

/**
  * @brief  Configure the FIFO watermark.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  FIFO select the FIFO to be configured.
  * @param  watermark level for FIFO watermark interrupt.
  *                    This parameter must be a number between
  *                     - 0 and 64, if FIFO is XKAN_CFG_RX_FIFO0 or XKAN_CFG_RX_FIFO1
  * @return none
  */
void xkan_config_rx_fifo_watermark(XKAN_TypeDef *xkan, uint32_t FIFO, uint32_t watermark)
{

    assert_param(IS_XKAN_MAX_VALUE(Watermark, 64));

    /* Set the level for FIFO watermark interrupt */
    if (FIFO == XKAN_CFG_RX_FIFO0) {  /* FIFO == XKAN_CFG_RX_FIFO0 */
        xkan->CFG_RXFIFO0 |= XKAN_CFG_RXFIFO0_RXFF0_WM(watermark);
    } else {  /* FIFO == XKAN_CFG_RX_FIFO1 */
        xkan->CFG_RXFIFO1 |= XKAN_CFG_RXFIFO1_RXFF1_WM(watermark);
    }
}

/**
  * @brief  Configure the FIFO operation mode.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  FIFO select the FIFO to be configured.
  * @param  operation_mode level for FIFO watermark interrupt.
  *     \arg XKAN_RXFIFO_OP_BLOCK
  *     \arg XKAN_RXFIFO_OP_OVERWRITE
  * @return none
  */
void xkan_config_rx_fifo_operation_mode(XKAN_TypeDef *xkan, uint32_t FIFO, uint32_t operation_mode)
{
    /* Set the operation mode for FIFO */
    if (FIFO == XKAN_CFG_RX_FIFO0) {  /* FIFO == XKAN_CFG_RX_FIFO0 */
        xkan->CFG_RXFIFO0 &= (~XKAN_CFG_RXFIFO0_RXFF0_OPM);
        xkan->CFG_RXFIFO0 |= operation_mode;
    } else {  /* FIFO == XKAN_CFG_RX_FIFO1 */
        xkan->CFG_RXFIFO1 &= (~XKAN_CFG_RXFIFO1_RXFF1_OPM);
        xkan->CFG_RXFIFO1 |= operation_mode;
    }
}

/**
  * @brief  Configure the transmitter delay compensation offset value.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param offset Offset value defining the distance between the measured delay from XKAN_TX to XKAN_RX and the
  * secondary sample point.
  * @return none
  */
void xkan_config_tdc_offset(XKAN_TypeDef *xkan, uint8_t offset)
{
    assert_param(IS_XKAN_MAX_VALUE(offset, 0x7F));

    /* Set the transmitter delay compensation offset value */
    xkan->CFG_TRANS_DELAY_COMP = XKAN_CFG_TRANS_DELAY_COMP_OFFSET_VALUE(offset);
}

/* ----------------------------------------------- private functions ------------------------------------------------ */

/**
  * @brief  Configure the standard ID mask.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  Mask standard ID Mask.
                  This parameter must be a number between 0 and 0x1FFFFFFF
  * @return none
  */
static void xkan_config_standard_id_mask(XKAN_TypeDef *xkan, uint32_t Mask)
{
    /* Check function parameters */
    assert_param(IS_XKAN_MAX_VALUE(Mask, 0x3FF));
    /* Configure the standard ID mask */
    xkan->CFG_STIDM = Mask;
}

/**
  * @brief  Configure the extended ID mask.
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  Mask Extended ID Mask.
                  This parameter must be a number between 0 and 0x1FFFFFFF
  * @return none
  */
static void xkan_config_extended_id_mask(XKAN_TypeDef *xkan, uint32_t Mask)
{
    /* Check function parameters */
    assert_param(IS_XKAN_MAX_VALUE(Mask, 0x1FFFFFFF));
    /* Configure the extended ID mask */
    xkan->CFG_EXIDM = Mask;
}

/**
  * @brief  Calculate each RAM block start address and size
  * @param  xkan where x can be to select the XKAN peripheral.
  * @param  init pointer to an xkan_init_t structure that contains
  *         the configuration information for the specified XKAN.
  * @return err status
 */
static ErrStatus xkan_calculate_ram_block_addresses(XKAN_TypeDef *xkan, xkan_init_t *init)
{
    /* Standard filter list start address */
    init->ram_info.ram_addr.StandardFilterSA = init->ram_info.MessageRAMOffset;
    xkan->CFG_ST_FILTER |= (init->ram_info.ram_addr.StandardFilterSA << XKAN_CFG_ST_FILTER_STFLT_ADDR_OFS)
                           & XKAN_CFG_ST_FILTER_STFLT_ADDR_MASK;
    /* Standard filter elements number */
    xkan->CFG_ST_FILTER |= (init->ram_info.StdFiltersNbr << XKAN_CFG_ST_FILTER_STFLT_NUM_OFS)
                           & XKAN_CFG_ST_FILTER_STFLT_NUM_MASK;

    /* Extended filter list start address */
    init->ram_info.ram_addr.ExtendedFilterSA = init->ram_info.ram_addr.StandardFilterSA + init->ram_info.StdFiltersNbr;
    xkan->CFG_EX_FILTER |= (init->ram_info.ram_addr.ExtendedFilterSA << XKAN_CFG_EX_FILTER_EXFLT_ADDR_OFS)
                           & XKAN_CFG_EX_FILTER_EXFLT_ADDR_MASK;
    /* Extended filter elements number(unit: word) */
    xkan->CFG_EX_FILTER |= ((init->ram_info.ExtFiltersNbr * 2) << XKAN_CFG_EX_FILTER_EXFLT_NUM_OFS)
                           & XKAN_CFG_EX_FILTER_EXFLT_NUM_MASK;

    /* Rx FIFO 0 start address */
    init->ram_info.ram_addr.RxFIFO0SA = init->ram_info.ram_addr.ExtendedFilterSA + (init->ram_info.ExtFiltersNbr * 2);
    xkan->CFG_RXFIFO0 |= (init->ram_info.ram_addr.RxFIFO0SA << XKAN_CFG_RXFIFO0_RXFF0_ADDR_OFS)
                         & XKAN_CFG_RXFIFO0_RXFF0_ADDR_MASK;
    /* Rx FIFO 0 elements number */
    xkan->CFG_RXFIFO0 |= (init->ram_info.RxFifo0ElmtsNbr << XKAN_CFG_RXFIFO0_RXFF0_NUM_OFS)
                         & XKAN_CFG_RXFIFO0_RXFF0_NUM_MASK;

    /* Rx FIFO 1 start address */
    init->ram_info.ram_addr.RxFIFO1SA = init->ram_info.ram_addr.RxFIFO0SA + (init->ram_info.RxFifo0ElmtsNbr
                                        * init->ram_info.RxFifo0ElmtSize);
    xkan->CFG_RXFIFO1 |= (init->ram_info.ram_addr.RxFIFO1SA << XKAN_CFG_RXFIFO1_RXFF1_ADDR_OFS)
                         & XKAN_CFG_RXFIFO1_RXFF1_ADDR_MASK;
    /* Rx FIFO 1 elements number */
    xkan->CFG_RXFIFO1 |= (init->ram_info.RxFifo1ElmtsNbr << XKAN_CFG_RXFIFO1_RXFF1_NUM_OFS)
                         & XKAN_CFG_RXFIFO1_RXFF1_NUM_MASK;

    /* Rx buffer list start address */
    init->ram_info.ram_addr.RxBufferSA = init->ram_info.ram_addr.RxFIFO1SA + (init->ram_info.RxFifo1ElmtsNbr
                                         * init->ram_info.RxFifo1ElmtSize);
    xkan->CFG_RXBUF |= (init->ram_info.ram_addr.RxBufferSA << XKAN_CFG_RXBUF_RXBUF_ADDR_OFS)
                       & XKAN_CFG_RXBUF_RXBUF_ADDR_MASK;

    /* Tx buffer list start address */
    init->ram_info.ram_addr.TxBufferSA = init->ram_info.ram_addr.RxBufferSA + (init->ram_info.RxBuffersNbr
                                         * init->ram_info.RxBufferSize);
    xkan->CFG_TXBUF |= (init->ram_info.ram_addr.TxBufferSA << XKAN_CFG_TXBUF_TXBUF_ADDR_OFS)
                       & XKAN_CFG_TXBUF_TXBUF_ADDR_MASK;
    /* Dedicated Tx buffers number */
    xkan->CFG_TXBUF |= (init->ram_info.TxBuffersNbr << XKAN_CFG_TXBUF_TXBUF_NUM_OFS) & XKAN_CFG_TXBUF_TXBUF_NUM_MASK;

    /* Tx FIFO start address */
    init->ram_info.ram_addr.TxFIFOSA = init->ram_info.ram_addr.TxBufferSA + (init->ram_info.TxBuffersNbr
                                       * init->ram_info.TxElmtSize);
    /* Tx FIFO elements number */
    xkan->CFG_TXBUF |= (init->ram_info.TxFifoElmtsNbr << XKAN_CFG_TXBUF_TXFIFO_NUM_OFS)
                       & XKAN_CFG_TXBUF_TXFIFO_NUM_MASK;

    init->ram_info.ram_addr.EndAddress = init->ram_info.ram_addr.TxFIFOSA + (init->ram_info.TxFifoElmtsNbr
                                         * init->ram_info.TxElmtSize * 4);

    /* if beyond xkan ram range */
    if (init->ram_info.ram_addr.EndAddress > init->ram_info.MessageRAMOffset
        + XKAN_RAM_SIZE) { /* Last address of the Message RAM */
        return ERROR;
    }

    /* Return function status */
    return SUCCESS;
}

 /**
  * @brief  Copy Tx message to the message RAM.
  * @param  init pointer to an xkan_init_t structure that contains
  *                 the configuration information for the specified XKAN.
  * @param  tx_header pointer to a XKAN_TxHeaderTypeDef structure.
  * @param  tx_data pointer to a buffer containing the payload of the Tx frame.
  * @param  buffer_index index of the buffer to be configured.
  * @param  ram_addr pointer to xkan ram address.
  * @return err status
 */
static ErrStatus xkan_copy_message_to_ram(xkan_init_t *init,
                                          xkan_tx_header_t *tx_header,
                                          uint8_t *tx_data,
                                          uint32_t buffer_index,
                                          ramtype_t ram_addr)
{
    uint32_t TxElementW1;
    uint32_t TxElementW2;
    uint32_t *TxAddress;
    uint32_t ByteCounter;

    /* Send remote frame only in classic mode */
    if ((tx_header->FDFormat != XKAN_CLASSIC_CAN) && (tx_header->TxFrameType == XKAN_REMOTE_FRAME)) {
        return ERROR;
    }

    /* Build first word of Tx header element */
    if (tx_header->IdType == XKAN_STANDARD_ID) {
        TxElementW1 = (tx_header->FDFormat | \
                    tx_header->IdType | \
                    tx_header->TxFrameType | \
                    (tx_header->Identifier << 18));
    } else { /* tx_header->IdType == XKAN_EXTENDED_ID */
        TxElementW1 = (tx_header->FDFormat | \
                    tx_header->IdType | \
                    tx_header->TxFrameType | \
                    tx_header->Identifier);
    }

    /* Build second word of Tx header element */
    TxElementW2 = (tx_header->ErrorStateIndicator  | \
                    tx_header->BitRateSwitch | \
                    tx_header->DataLength);

    /* Calculate Tx element address */
    TxAddress = ADDR32P(init->ram_info.ram_addr.TxBufferSA * 4 + (buffer_index * init->ram_info.TxElmtSize * 4)
                + ram_addr);

    /* Write Tx element header to the message RAM */
    *TxAddress++ = TxElementW1;
    *TxAddress++ = TxElementW2;

    /* Write Tx payload to the message RAM */
    for (ByteCounter = 0; ByteCounter < DLCtoBytes[tx_header->DataLength >> 16]; ByteCounter += 4) {
        *TxAddress++ = ((tx_data[ByteCounter+3] << 24) | \
                        (tx_data[ByteCounter+2] << 16) | \
                        (tx_data[ByteCounter+1] << 8) | \
                        tx_data[ByteCounter]);
    }

    /* Return function status */
    return SUCCESS;
}
