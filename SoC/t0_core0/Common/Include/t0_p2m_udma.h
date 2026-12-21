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

#ifndef _T0_P2M_UDMA_H_
#define _T0_P2M_UDMA_H_
/*!
 * \file     t0_p2m_udma.h
 * @brief    This file contains all the functions prototypes for the UDMA firmware
  */

#ifdef __cplusplus
 extern "C" {
#endif
#include "t0.h"

/**
  * @brief  DMA PA CHx Config Register structure definition
  */
typedef struct {
    uint32_t MSRCADDR;              /*!< PA CHx Source Data Base Address */
    uint32_t MDSTADDR;              /*!< PA CHx Destination Data Base Address */
    uint32_t MCTRL;                 /*!< PA CHx M2M Transfer Type Config */
    uint32_t MSIZE;                 /*!< PA CHx M2M Transfer Size */
    uint32_t MSRCADDR_H;            /*!< PA CHx Source Data Base Address High Bits */
    uint32_t MSRCADDR_L;            /*!< PA CHx Source Data Base Address Low Bits */
} UDMA_P2M_CHxCfg_TypeDef;

typedef struct
{
    uint32_t CHX_IRQ_EN;
    uint32_t CHX_IRQ_STAT;
    uint32_t CHX_IRQ_CLR;
} UDMA_P2M_CHx_Irq_TypeDef;

/* ===== All DMA Periphral Channel definition ===== */
#define RX_CHANNEL                              (0UL)                                           /*!< DMA Periphral RX Channel */
#define TX_CHANNEL                              (1UL)                                           /*!< DMA Periphral TX Channel */
#define COMMAND_CHANNEL                         (2UL)                                           /*!< DMA Periphral COMMAND Channel */

/**
 * @brief Check the UDMA channel parameters.
 * @param CHANNEL UDMA channel to be checked.
 * @retval 0 This is not a valid UDMA channel.
 * @retval 1 This is a valid UDMA channel.
 */
#define IS_UDMA_CHANNEL(CHANNEL)                ( ((CHANNEL) == RX_CHANNEL)   ||                                                   ((CHANNEL) == TX_CHANNEL)   ||                                                   ((CHANNEL) == COMMAND_CHANNEL) )

/*! @name RX_SIZE - RX TX UDMA buffer transfer size register */
#define UDMA_SIZE_SIZE_MASK                  (0x1FFFFU)
#define UDMA_SIZE_SIZE_SHIFT                 (0U)
#define UDMA_SIZE_SIZE(x)                    (((uint32_t)(((uint32_t)(x)) << UDMA_SIZE_SIZE_SHIFT)) & UDMA_SIZE_SIZE_MASK)

/*! @name RX_CFG - RX TX UDMA transfer configuration register */
#define UDMA_CFG_CONTINOUS_MASK(x)              (0x1U)<<x
#define UDMA_CFG_CONTINOUS_SHIFT(x)             (x)/* UDMA_CFG_CONTINOUS_SHIFT*/
#define UDMA_CFG_CONTINOUS(x)                (((uint32_t)(((uint32_t)(0x1)) << x ))  & UDMA_CFG_CONTINOUS_MASK(x))
#define UDMA_CFG_DATA_SIZE_MASK              (0x6U)
#define UDMA_CFG_DATA_SIZE_SHIFT             (1U)
#define UDMA_CFG_DATA_SIZE(x)                (((uint32_t)(((uint32_t)(x)) << UDMA_CFG_DATA_SIZE_SHIFT)) & UDMA_CFG_DATA_SIZE_MASK)
#define UDMA_CFG_EN_MASK(x)                     (0x1U)<<x
#define UDMA_CFG_EN(x)                       (((uint32_t)(((uint32_t)(0x1)) << x )) & UDMA_CFG_EN_MASK(x))
#define UDMA_CFG_PENDING_MASK                (0x20U)
#define UDMA_CFG_PENDING_SHIFT               (5U)
#define UDMA_CFG_PENDING(x)                  (((uint32_t)(((uint32_t)(x)) << UDMA_CFG_PENDING_SHIFT)) & UDMA_CFG_PENDING_MASK)
#define UDMA_CFG_CLR_MASK                    (0x20U)
#define UDMA_CFG_CLR_SHIFT                   (5U)
#define UDMA_CFG_CLR(x)                      (((uint32_t)(((uint32_t)(x)) << UDMA_CFG_CLR_SHIFT)) & UDMA_CFG_CLR_MASK)
#define UDMA_SADDR_ADDR_MASK                 (0xFFFFU)
#define UDMA_SADDR_ADDR_SHIFT                (0U)
#define UDMA_SADDR_ADDR(x)                   (((uint32_t)(((uint32_t)(x)))) & UDMA_SADDR_ADDR_MASK)

/* ===== DMA P2M IT definition ===== */
#define UDMA_RX_FTRANS_IRQ                       BIT(0)                                          /*!< RX Interrupt Enable for Channelx Full Transfer */
#define UDMA_RX_HTRANS_IRQ                       BIT(1)                                          /*!< RX Interrupt Enable for ChannelX Half Transfer */
#define UDMA_RX_ERR_IRQ                          BIT(2)                                          /*!< RX Interrupt Enable for Channel DMA Access Error */
#define UDMA_TX_FTRANS_IRQ                       BIT(3)                                          /*!< TX Interrupt Enable for Channelx Full Transfer */
#define UDMA_TX_HTRANS_IRQ                       BIT(4)                                          /*!< TX Interrupt Enable for Channelx Half Transfer */
#define UDMA_TX_ERR_IRQ                          BIT(5)                                          /*!< TX Interrupt Enable for Channel DMA Access Error */
#define UDMA_CMD_FTRANS_IRQ                      BIT(6)                                          /*!< CMD Interrupt Enable for Channelx Full Transfer */
#define UDMA_CMD_HTRANS_IRQ                      BIT(7)                                          /*!< CMD Interrupt Enable for Channelx Half Transfer */
#define UDMA_CMD_ERR_IRQ                         BIT(8)                                          /*!< CMD Interrupt Enable for Channel DMA Access Error */

/**
 * @brief Check the P2M UDMA IE bit parameters.
 * @param IE IE bit value to be checked.
 * @retval 0 This is not a valid IE bit.
 * @retval 1 This is a valid IE bit.
 */
#define IS_P2M_UDMA_CONFIG_IE(IE)             ( ((IE) == UDMA_RX_FTRANS_IRQ)   ||                                                 ((IE) == UDMA_RX_HTRANS_IRQ)   ||                                                 ((IE) == UDMA_RX_ERR_IRQ)      ||                                                 ((IE) == UDMA_TX_FTRANS_IRQ)   ||                                                 ((IE) == UDMA_TX_HTRANS_IRQ)   ||                                                 ((IE) == UDMA_TX_ERR_IRQ)      ||                                                 ((IE) == UDMA_CMD_FTRANS_IRQ)  ||                                                 ((IE) == UDMA_CMD_HTRANS_IRQ)  ||                                                 ((IE) == UDMA_CMD_ERR_IRQ) )

/**
 * @brief Check the P2M UDMA Clear IT bit parameters.
 * @param IT Clear IT bit value to be checked.
 * @retval 0 This is not a valid Clear IT bit.
 * @retval 1 This is a valid Clear IT bit.
 */
#define IS_P2M_UDMA_CLR_IT(IT)                ( ((IT) == UDMA_RX_FTRANS_IRQ)   ||                                                 ((IT) == UDMA_RX_HTRANS_IRQ)   ||                                                 ((IT) == UDMA_RX_ERR_IRQ)      ||                                                 ((IT) == UDMA_TX_FTRANS_IRQ)   ||                                                 ((IT) == UDMA_TX_HTRANS_IRQ)   ||                                                 ((IT) == UDMA_TX_ERR_IRQ)      ||                                                 ((IT) == UDMA_CMD_FTRANS_IRQ)  ||                                                 ((IT) == UDMA_CMD_HTRANS_IRQ)  ||                                                 ((IT) == UDMA_CMD_ERR_IRQ) )

/**
 * @brief Check the P2M UDMA IF bit parameters.
 * @param IF IF bit value to be checked.
 * @retval 0 This is not a valid IF bit.
 * @retval 1 This is a valid IF bit.
 */
#define IS_P2M_UDMA_GET_IT(IF)                ( ((IF) == UDMA_RX_FTRANS_IRQ)   ||                                                 ((IF) == UDMA_RX_HTRANS_IRQ)   ||                                                 ((IF) == UDMA_RX_ERR_IRQ)      ||                                                 ((IF) == UDMA_TX_FTRANS_IRQ)   ||                                                 ((IF) == UDMA_TX_HTRANS_IRQ)   ||                                                 ((IF) == UDMA_TX_ERR_IRQ)      ||                                                 ((IF) == UDMA_CMD_FTRANS_IRQ)  ||                                                 ((IF) == UDMA_CMD_HTRANS_IRQ)  ||                                                 ((IF) == UDMA_CMD_ERR_IRQ) )

/**
  * @brief  Checks whether the specified P2M DMAy CHannelx interrupt has occurred or not.
  * @param  UDMAChannelx: the P2M UDMA channel interrupt.
  *   This parameter can be one of the following values:
  *     @arg UDMAx_CH0_P2M_IRQ
  *     @arg UDMAx_CH1_P2M_IRQ
  *     @arg UDMAx_CH2_P2M_IRQ
  *     @arg UDMAx_CH3_P2M_IRQ
  *     @arg UDMAx_CH4_P2M_IRQ
  *     @arg UDMAx_CH5_P2M_IRQ
  *     @arg UDMAx_CH6_P2M_IRQ
  *     @arg UDMAx_CH7_P2M_IRQ
  *     @arg UDMAx_CH8_P2M_IRQ
  *     @arg UDMAx_CH9_P2M_IRQ
  * @param  UDMA_IT: specifies the UDMA interrupt source to check.
  *   This parameter can be one of the following values:
  *     @arg UDMA_RX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_RX_ERR_IRQ
  *     @arg UDMA_TX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_TX_ERR_IRQ
  *     @arg UDMA_CMD_FTRANS_IRQ
  *     @arg UDMA_CMD_HTRANS_IRQ
  *     @arg UDMA_CMD_ERR_IRQ
  * @retval SET: the specified DMA P2M Interrupt is SET.
  * @retval RESET: the specified DMA P2M Interrupt is RESET.
  */
FlagStatus udma_p2m_get_it_status(UDMA_P2M_CHx_Irq_TypeDef * DMAChannelx, uint32_t UDMA_IT);

/**
  * @brief  Clears the specified P2M UDMA interrupt source.
  * @param  UDMAChannelx: the P2M UDMA channel interrupt.
  *   This parameter can be one of the following values:
  *     @arg UDMAx_CH0_P2M_IRQ
  *     @arg UDMAx_CH1_P2M_IRQ
  *     @arg UDMAx_CH2_P2M_IRQ
  *     @arg UDMAx_CH3_P2M_IRQ
  *     @arg UDMAx_CH4_P2M_IRQ
  *     @arg UDMAx_CH5_P2M_IRQ
  *     @arg UDMAx_CH6_P2M_IRQ
  *     @arg UDMAx_CH7_P2M_IRQ
  *     @arg UDMAx_CH8_P2M_IRQ
  *     @arg UDMAx_CH9_P2M_IRQ
  * @param  UDMA_IT: specifies the UDMA interrupt source to check.
  *   This parameter can be one of the following values:
  *     @arg UDMA_RX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_RX_ERR_IRQ
  *     @arg UDMA_TX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_TX_ERR_IRQ
  *     @arg UDMA_CMD_FTRANS_IRQ
  *     @arg UDMA_CMD_HTRANS_IRQ
  *     @arg UDMA_CMD_ERR_IRQ
  */
void udma_p2m_clear_it_status(UDMA_P2M_CHx_Irq_TypeDef* DMAChannelx, uint32_t UDMA_IT);

/**
  * @brief  Enables or disables the specified P2M UDMA interrupts.
  * @param  UDMAChannelx: the P2M UDMA channel interrupt.
  *   This parameter can be one of the following values:
  *     @arg UDMAx_CH0_P2M_IRQ
  *     @arg UDMAx_CH1_P2M_IRQ
  *     @arg UDMAx_CH2_P2M_IRQ
  *     @arg UDMAx_CH3_P2M_IRQ
  *     @arg UDMAx_CH4_P2M_IRQ
  *     @arg UDMAx_CH5_P2M_IRQ
  *     @arg UDMAx_CH6_P2M_IRQ
  *     @arg UDMAx_CH7_P2M_IRQ
  *     @arg UDMAx_CH8_P2M_IRQ
  *     @arg UDMAx_CH9_P2M_IRQ
  * @param  UDMA_IE: specifies the P2M UDMA interrupt sources to be enabled or disabled.
  *   This parameter can be one of the following values:
  *     @arg UDMA_RX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_RX_ERR_IRQ
  *     @arg UDMA_TX_FTRANS_IRQ
  *     @arg UDMA_RX_HTRANS_IRQ
  *     @arg UDMA_TX_ERR_IRQ
  *     @arg UDMA_CMD_FTRANS_IRQ
  *     @arg UDMA_CMD_HTRANS_IRQ
  *     @arg UDMA_CMD_ERR_IRQ
  * @param  Status: Status of the specified UDMA interrupts.
  *                 This parameter can be: ENABLE or DISABLE.
  */
void udma_p2m_it_config(UDMA_P2M_CHx_Irq_TypeDef* DMAChannelx, uint32_t UDMA_IE, ControlStatus Status);

/**
  * @brief  Initializes the UDMA enqueue channel.
  * @param  UDMA_Struct: general struct of the UDMA peripheral.
  * @param  Addr: channel UDMA transfer address of associated buffer.
  * @param  Size: channel UDMA transfer size of buffer.
  * @param  Config:  channel UDMA transfer configuration.
  * @param  Channel: Channel of the UDMA Request sources.
  *  This parameter can be one of the following values:
  *     @arg RX_CHANNEL
  *     @arg TX_CHANNEL
  *     @arg COMMAND_CHANNEL
  */
void udma_p2m_enqueue_channel(UDMA_PeriphCfg_TypeDef *UDMA_Struct, uint32_t Addr, uint32_t Size, uint32_t Config, uint32_t Channel);

/**
  * @brief  Clears the UDMA enqueue channel.
  * @param  UDMA_Struct: general struct of the UDMA peripheral.
  * @param  Channel: Channel of the UDMA Request sources.
  *  This parameter can be one of the following values:
  *     @arg RX_CHANNEL
  *     @arg TX_CHANNEL
  *     @arg COMMAND_CHANNEL
  */
void udma_p2m_clear_channel(UDMA_PeriphCfg_TypeDef *UDMA_Struct, uint32_t Channel);

#ifdef __cplusplus
}
#endif
#endif
