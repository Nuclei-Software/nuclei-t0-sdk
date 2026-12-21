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
/**
 * @file    t0_udma.c
 * @brief   This file provides all the UDMA firmware functions.
 */

#include "t0_udma.h"
#include "t0_conf.h"

static inline void hal_compiler_barrier();
static inline void hal_write32(volatile void *addr, uint32_t value);

/**
 * @brief Initialize the UDMA memory-to-memory channel
 *
 * @param UDMAy_CHannelx  Pointer to the M2M UDMA channel configuration registers
 * @param UDMA_InitStruct Pointer to the UDMA initialization structure
 */
void udma_m2m_init(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, UDMA_InitTypeDef *UDMA_InitStruct)
{
    uint32_t tmpreg = 0;

    /* Check the parameters */
    assert_param(IS_DMA_PRIORITY(UDMA_InitStruct->UDMA_Priority));
    assert_param(IS_DMA_TRANSMODE(UDMA_InitStruct->UDMA_Mode));
    assert_param(IS_DMA_MDNA(UDMA_InitStruct->UDMA_DstInc));
    assert_param(IS_DMA_MSNA(UDMA_InitStruct->UDMA_SrcInc));
    assert_param(IS_DMA_MSWIDTH(UDMA_InitStruct->UDMA_SrcWidth));
    assert_param(IS_DMA_MDWIDTH(UDMA_InitStruct->UDMA_DstWidth));

    /*--------------------------- DMAy CHannelx  Configuration -----------------*/

    /* Configure DMAy CHannelx: data transfer, data size, priority level and mode */
    tmpreg |=  UDMA_InitStruct->UDMA_Mode |
            UDMA_InitStruct->UDMA_DstInc | UDMA_InitStruct->UDMA_SrcInc |
            UDMA_InitStruct->UDMA_DstWidth | UDMA_InitStruct->UDMA_SrcWidth |
            UDMA_InitStruct->UDMA_Priority;

    /* Write to DMAy CHannelx*/
    UDMAy_CHannelx->MCTRL = tmpreg;

    /*--------------------------- DMAy CHannelx  Configuration ---------------*/
    /* Write to DMAy CHannelx  */
    UDMAy_CHannelx->MSIZE = UDMA_InitStruct->UDMA_BufferSize;

    /*--------------------------- DMAy CHannelx CPAR Configuration ----------------*/
    /* Write to DMAy CHannelx  */

    UDMAy_CHannelx->MDSTADDR = UDMA_InitStruct->UDMA_DstBaseAddr;
    UDMAy_CHannelx->MSRCADDR = UDMA_InitStruct->UDMA_SrcBaseAddr;

    /*--------------------------- DMAy CHannelx CMAR Configuration ----------------*/
    UDMAy_CHannelx->MDRCADDR_H = UDMA_InitStruct->UDMA_DstBaseAddr_h;
    UDMAy_CHannelx->MSRCADDR_H = UDMA_InitStruct->UDMA_SrcBaseAddr_h;
}

/**
 * @brief Fill each UDMA_InitStruct member with its default value
 *
 * @param UDMA_InitStruct Pointer to the UDMA initialization structure to be initialized
 */
void udma_m2m_struct_init(UDMA_InitTypeDef *UDMA_InitStruct)
{
    /*-------------- Reset DMA init structure parameters values ------------------*/
    /* Initialize the UDMA_PeripheralBaseAddr member */
    UDMA_InitStruct->UDMA_DstBaseAddr = 0;
    UDMA_InitStruct->UDMA_DstBaseAddr_h = 0;
    /* Initialize the UDMA_MemoryBaseAddr member */
    UDMA_InitStruct->UDMA_SrcBaseAddr = 0;
    UDMA_InitStruct->UDMA_SrcBaseAddr_h = 0;
    /* Initialize the UDMA_BufferSize member */
    UDMA_InitStruct->UDMA_BufferSize = 0;
    /* Initialize the UDMA_PeripheralInc member */
    UDMA_InitStruct->UDMA_DstInc = UDMA_MDNA_DISABLE;
    /* Initialize the UDMA_MemoryInc member */
    UDMA_InitStruct->UDMA_SrcInc = UDMA_MSNA_DISABLE;
    /* Initialize the UDMA_PeripheralDataSize member */
    UDMA_InitStruct->UDMA_DstWidth = UDMA_MDWIDTH_8BIT;
    /* Initialize the UDMA_MemoryDataSize member */
    UDMA_InitStruct->UDMA_SrcWidth = UDMA_MSWIDTH_8BIT;
    /* Initialize the UDMA_Mode member */
    UDMA_InitStruct->UDMA_Mode = UDMA_MODE_NORMAL;
    /* Initialize the UDMA_Priority member */
    UDMA_InitStruct->UDMA_Priority = UDMA_PRIORITY_LOW;
}

/**
 * @brief Enable or disable the UDMA M2M transfer
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param Status         Transfer state, ENABLE or DISABLE
 */
void udma_m2m_cmd(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        UDMAy_CHannelx->MCTRL |= UDMA_TRANS_ENABLE;
    } else {
        UDMAy_CHannelx->MCTRL &= ~UDMA_TRANS_ENABLE;
    }
}

/**
 * @brief Enable or disable the UDMA outstanding control
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param Status         Outstanding state, ENABLE or DISABLE
 */
void udma_m2m_outstanding_cmd(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        UDMAy_CHannelx->MCTRL |= UDMA_MCTRL_OUTS_CTRL_ENABLE;
    } else {
        UDMAy_CHannelx->MCTRL &= ~UDMA_MCTRL_OUTS_CTRL_ENABLE;
    }
}

/**
 * @brief Check whether the specified M2M UDMA interrupt has occurred
 *
 * @param UDMAChannelx Pointer to the M2M UDMA interrupt registers
 * @param UDMA_IT      UDMA interrupt source to check
 *     @arg UDMA_FTRANS_IRQ, channel full transfer interrupt
 *     @arg UDMA_HTRANS_IRQ, channel half transfer interrupt
 *     @arg UDMA_ERR_IRQ, channel DMA access error interrupt
 *     @arg UDMA_LLA_ERR_IRQ, channel link register access error interrupt
 *     @arg UDMA_LLA_FTRANS_IRQ, channel full transfer interrupt in linked list mode
 *
 * @return SET if the specified interrupt is set, RESET otherwise
 */
FlagStatus udma_m2m_get_it_status(UDMA_CHx_IRQ_TypeDef *UDMAChannelx, uint32_t UDMA_IT)
{
    /* Check the parameters */
    assert_param(IS_UDMA_GET_IT(UDMA_IT));

    FlagStatus bitstatus = RESET;
    if (UDMAChannelx->CHX_IRQ_STAT & UDMA_IT) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    return bitstatus;
}

/**
 * @brief Clear the specified M2M UDMA interrupt source
 *
 * @param UDMAChannelx Pointer to the M2M UDMA interrupt registers
 * @param UDMA_IT      UDMA interrupt source to clear
 *     @arg UDMA_FTRANS_IRQ_CLR, clear channel full transfer interrupt status
 *     @arg UDMA_HTRANS_IRQ_CLR, clear channel half transfer interrupt status
 *     @arg UDMA_ERR_IRQ_CLR, clear channel DMA access error interrupt status
 *     @arg UDMA_LLA_ERR_IRQ_CLR, clear channel link register access error interrupt status
 *     @arg UDMA_LLA_FTRANS_IRQ_CLR, clear channel full transfer interrupt status in linked list mode
 */
void udma_m2m_clear_it_status(UDMA_CHx_IRQ_TypeDef *UDMAChannelx, uint32_t UDMA_IT)
{
    /* Check the parameters */
    assert_param(IS_UDMA_CLR_IT(UDMA_IT));

    UDMAChannelx->CHX_IRQ_CLR = UDMA_IT;
}

/**
 * @brief Enable or disable the specified M2M UDMA interrupts
 *
 * @param UDMAChannelx Pointer to the M2M UDMA interrupt registers
 * @param UDMA_IE      UDMA interrupt sources to be enabled or disabled
 *     @arg UDMA_FTRANS_IRQ, channel full transfer interrupt
 *     @arg UDMA_HTRANS_IRQ, channel half transfer interrupt
 *     @arg UDMA_ERR_IRQ, channel DMA access error interrupt
 *     @arg UDMA_LLA_ERR_IRQ, channel link register access error interrupt
 *     @arg UDMA_LLA_FTRANS_IRQ, channel full transfer interrupt in linked list mode
 * @param Status       Interrupt state, ENABLE or DISABLE
 */
void udma_m2m_it_config(UDMA_CHx_IRQ_TypeDef *UDMAChannelx, uint32_t UDMA_IE, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_UDMA_CONFIG_IE(UDMA_IE));
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        UDMAChannelx->CHX_IRQ_EN |= UDMA_IE;
    } else {
        UDMAChannelx->CHX_IRQ_EN &= ~UDMA_IE;
    }
}

/**
 * @brief Enable or disable the M2M UDMA last-iteration interrupt in repeat mode
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param Status         Repeat-mode interrupt state, ENABLE or DISABLE
 */
void udma_m2m_rpt_it_config(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        UDMAy_CHannelx->RPT |= UDMA_RPT_LAST_IRQ;
    } else {
        UDMAy_CHannelx->RPT &= ~UDMA_RPT_LAST_IRQ;
    }
}

/**
 * @brief Configure the UDMA repeat transfer mode
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param RPTLoopNum     Number of repeat loops of the DMA transfer
 * @param src_mode       Source address update mode
 *     @arg UDMA_RPT_SAUM_ADD_MODE, add RSAU to the current source address
 *     @arg UDMA_RPT_SAUM_SUB_MODE, subtract RSAU from the current source address
 * @param sau            RSAU value
 * @param dst_mode       Destination address update mode
 *     @arg UDMA_RPT_DAUM_ADD_MODE, add RDAU to the current destination address
 *     @arg UDMA_RPT_DAUM_SUB_MODE, subtract RDAU from the current destination address
 * @param dau            RDAU value
 */
void udma_m2m_rpt_config(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, uint16_t RPTLoopNum,
                         uint32_t src_mode, uint16_t sau, uint32_t dst_mode, uint16_t dau)
{
    /* Check the parameters */
    assert_param(IS_UDMA_MRPT_RPT_SAUM(src_mode));
    assert_param(IS_UDMA_MRPT_RPT_DAUM(dst_mode));

    UDMAy_CHannelx->RPT &= ~(UDMA_RPT_SAUM_SUB_MODE | UDMA_RPT_DAUM_SUB_MODE | UDMA_TRANS_RPT_MASK);
    UDMAy_CHannelx->RPT |= (src_mode | dst_mode | RPTLoopNum);

    UDMAy_CHannelx->MRAU = UDMA_CFG_MRAU_RDAU_VAL(dau) | UDMA_CFG_MRAU_RSAU_VAL(sau);
}

/**
 * @brief Configure the UDMA linked-list mode
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param addrL          Lower 32 bits of the linked-list configuration structure address
 * @param addrH          Higher 32 bits of the linked-list configuration structure address
 */
void udma_m2m_link_list_config(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, uint32_t addrL, uint32_t addrH)
{
    UDMAy_CHannelx->MLLA = addrL;
    UDMAy_CHannelx->MLLA_H = addrH;
}

/**
 * @brief Configure the UDMA burst mode
 *
 * @param UDMAy_CHannelx Pointer to the M2M UDMA channel configuration registers
 * @param Status         Burst mode state, ENABLE or DISABLE
 * @param Msbusrt        Number of source transfers in a burst,
 *                       UDMA_MSBURST_1_TRANSFER ~ UDMA_MSBURST_16_TRANSFER
 * @param Mdbusrt        Number of destination transfers in a burst,
 *                       UDMA_MDBURST_1_TRANSFER ~ UDMA_MDBURST_16_TRANSFER
 */
void udma_m2m_burst_config(UDMA_CHxCfg_TypeDef *UDMAy_CHannelx, ControlStatus Status,
                           uint32_t Msbusrt, uint32_t Mdbusrt)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(Status));
    assert_param(IS_DMA_MSBURST(Msbusrt));
    assert_param(IS_DMA_MDBURST(Mdbusrt));

    if (Status) {
        UDMAy_CHannelx->MCTRL |=  Mdbusrt;
        UDMAy_CHannelx->MCTRL |=  Msbusrt;
    } else {
        UDMAy_CHannelx->MCTRL &= ~Mdbusrt;
        UDMAy_CHannelx->MCTRL &= ~Msbusrt;
    }
}

/**
 * @brief Enable or disable the UDMA clock gating
 *
 * @param Dma    Pointer to the UDMA common configuration registers
 * @param Status Clock gating state, ENABLE or DISABLE
 */
void udma_m2m_clock_gating(UDMA_CommonCfg_TypeDef *Dma, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        Dma->CG |= UDMA_CG_PCTL;
    } else {
        Dma->CG &= ~UDMA_CG_PCTL;
    }
}

/**
 * @brief Insert a compiler memory barrier
 */
static inline void hal_compiler_barrier()
{
    __asm__ __volatile__ ("" : : : "memory");
}

/**
 * @brief Write a 32-bit value to a memory-mapped register
 *
 * @param addr  Address of the register
 * @param value Value to be written
 */
static inline void hal_write32(volatile void *addr, uint32_t value)
{
    hal_compiler_barrier();
    *(volatile uint32_t *)(volatile uint32_t)(addr) = (uint32_t)value;
    hal_compiler_barrier();
}
