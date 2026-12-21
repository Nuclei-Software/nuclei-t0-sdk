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
#include "t0.h"
#include "t0_cec.h"
#include "t0_conf.h"

/**
  * @brief Initializes the CEC mode according to the specified
  *         parameters in the CEC_InitTypeDef and creates the associated handle .
  * @param CECx where x can be to select the CEC peripheral.
  * @retval None
  */
void cec_init(CEC_TypeDef *CECx, CEC_InitTypeDef init)
{
    /* Check the parameters */
    assert_param(IS_CEC_SIGNALFREETIME(init.SignalFreeTime));
    assert_param(IS_CEC_TOLERANCE(init.Tolerance));
    assert_param(IS_CEC_BRERXSTOP(init.BRERxStop));
    assert_param(IS_CEC_BREERRORBITGEN(init.BREErrorBitGen));
    assert_param(IS_CEC_LBPEERRORBITGEN(init.LBPEErrorBitGen));
    assert_param(IS_CEC_BROADCASTERROR_NO_ERRORBIT_GENERATION(init.BroadcastMsgNoErrorBitGen));
    assert_param(IS_CEC_SFTOP(init.SignalFreeTimeOption));
    assert_param(IS_CEC_LISTENING_MODE(init.ListenMode));
    assert_param(IS_CEC_OWN_ADDRESS(init.OwnAddress));

    /* Disable the Peripheral */
    cec_enable(CECx, DISABLE);

    /* Write to CEC Control Register */
    CECx->CEC_CFGR = init.SignalFreeTime | init.Tolerance | init.BRERxStop | \
                        init.BREErrorBitGen | init.LBPEErrorBitGen | init.BroadcastMsgNoErrorBitGen | \
                        init.SignalFreeTimeOption | ((uint32_t)(init.OwnAddress) << CEC_RF_CEC_CFGR_OAR_OFS) | \
                        init.ListenMode;

    /* Enable the CEC Peripheral */
    cec_enable(CECx, ENABLE);
}

/**
  * @brief Initializes the Own Address of the CEC device
  * @param CECx CEC handle
  * @param  CEC_OwnAddress The CEC own address.
  * @retval none
  */
void cec_set_device_address(CEC_TypeDef *CECx, uint16_t CEC_OwnAddress)
{
    /* Check the parameters */
    assert_param(IS_CEC_OWN_ADDRESS(CEC_OwnAddress));

    /* Disable the Peripheral */
    cec_enable(CECx, DISABLE);

    if (CEC_OwnAddress != CEC_OWN_ADDRESS_NONE)
    {
      CECx->CEC_CFGR |= ((uint32_t)CEC_OwnAddress << 16);
    }
    else
    {
      CECx->CEC_CFGR &= ~(CEC_RF_CEC_CFGR_OAR_MASK);
    }

    /* Enable the Peripheral */
    cec_enable(CECx, ENABLE);
}

/**
  * @brief CEC core mode enable/disable
  * @param CECx where x can be to select the CEC peripheral.
  * @param status
  *     @arg ENABLE
  *     @arg DISABLE
  * @retval None
  */
void cec_enable(CEC_TypeDef* CECx, ControlStatus status)
{
    if (ENABLE == status) {
        CECx->CEC_CR |= CEC_RF_CEC_CR_CECEN_ON;
    } else {
        CECx->CEC_CR &= ~(CEC_RF_CEC_CR_CECEN_ON);
    }
}

/**
  * @brief get rx data
  * @param CECx where x can be to select the CEC peripheral.
  * @retval Rxdata
  */
uint8_t cec_receive_rx_data(CEC_TypeDef* CECx)
{
    uint8_t rxdata = CECx->CEC_RXDR;
    return rxdata;
}

/**
  * @brief Send data in polling mode
  * @param CECx where x can be to select the CEC peripheral.
  * @param InitiatorAddress Initiator address
  * @param DestinationAddress destination logical address
  * @param pData pointer to input byte data buffer
  * @param Size amount of data to be sent in bytes (without counting the header).
  *              0 means only the header is sent (ping operation).
  *              Maximum TX size is 15 bytes (1 opcode and up to 14 operands).
  * @retval None
  */
void cec_transmit(CEC_TypeDef* CECx, uint8_t InitiatorAddress, uint8_t DestinationAddress, uint8_t *pData, uint32_t Size)
{
    assert_param(IS_CEC_ADDRESS(DestinationAddress));
    assert_param(IS_CEC_ADDRESS(InitiatorAddress));
    assert_param(IS_CEC_MSGSIZE(Size));

    /* in case of no payload (Size = 0), sender is only pinging the system;
       Set TX End of Message (TXEOM) bit, must be set before writing data to TXDR */
    if (Size == 0U)
    {
        /* If the CEC message consists of only one byte, TXEOM must be set before of TXSOM. */
        cec_set_last_byte(CECx);
    }

    /* send header block */
    CECx->CEC_TXDR = (uint32_t)(((uint32_t)InitiatorAddress << CEC_INITIATOR_LSB_POS) | DestinationAddress);

    /* Set TX Start of Message (TXSOM) bit */
    cec_set_first_byte(CECx);

    while (Size) {
        while (!cec_get_status(CECx, CEC_RF_CEC_ISR_TXBR));
        cec_clear_status(CECx, CEC_RF_CEC_ISR_TXBR);
        CECx->CEC_TXDR = *pData++;
        Size --;
        if (Size == 0) cec_set_last_byte(CECx);
    }
    while (!cec_get_status(CECx, CEC_RF_CEC_ISR_TXEND));
    cec_clear_status(CECx, CEC_RF_CEC_ISR_TXEND);
}

/** @brief  Set Transmission End flag
  * @param  CECx where x can be to select the CEC peripheral.
  * @retval none
  */
void cec_set_last_byte(CEC_TypeDef* CECx)
{
    CECx->CEC_CR |= CEC_RF_CEC_CR_TXEOM;
}

/** @brief  Set Transmission Start flag
  * @param  CECx where x can be to select the CEC peripheral.
  * @retval none
  */
void cec_set_first_byte(CEC_TypeDef* CECx)
{
    CECx->CEC_CR |= CEC_RF_CEC_CR_TXSOM;
}

/** @brief  Checks whether or not the specified CEC status is set.
  * @param  CECx where x can be to select the CEC peripheral.
  * @param  status specifies the status to check.
  * @retval cec Status
  */
FlagStatus cec_get_status(CEC_TypeDef* CECx, uint32_t status)
{
    if (status == ((CECx->CEC_ISR) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/** @brief  clear the specified CEC status.
  * @param  CECx where x can be to select the CEC peripheral.
  * @param  status specifies the status to clear.
  * @retval None
  */
void cec_clear_status(CEC_TypeDef* CECx, uint32_t status)
{
    CECx->CEC_ISR |= status;
}

/**
  * @brief  Config the cec interrupt enable.
  * @param  CECx where x can be to select the CEC peripheral.
  * @param  interrupt specifies the interrupt to set.
  * @param  status
  *     @arg ENABLE
  *     @arg DISABLE
  * @retval none
  */
void cec_interrupt_enable(CEC_TypeDef* CECx, uint32_t interrupt, ControlStatus status)
{
    if (ENABLE == status) {
        CECx->CEC_IER |= interrupt;
    } else {
        CECx->CEC_IER &= ~(interrupt);
    }
}

/**
  * @brief  Check whether the specified CEC flag is set or not.
  * @param  CECx where x can be to select the CEC peripheral.
  * @param  interrupt specifies the interrupt enable status to get.
  * @retval int en status
  */
FlagStatus cec_get_interrupt_enable(CEC_TypeDef* CECx, uint32_t interrupt)
{
    if (interrupt == ((CECx->CEC_IER) & interrupt)) {
        return SET;
    } else {
        return RESET;
    }
}
