/*
 * Copyright (c) 2022 Nuclei Limited. All rights reserved.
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
#include "t0_filter.h"

/*!
 * @file     t0_filter.c
 * @brief    This file contains all the functions prototypes for the FILTER firmware
  */

/**
  * @brief  Initialize Filter TX CHX parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Tx Channel
  */
void filter_txc_hx_init(FILTER_TypeDef *Filter, FilterTXCHxTypeDef *Init)
{
    if (Init->NTXCHX == TX_CH0) {
        Filter->TX_CH0_ADD = ADDR32(Init->TX_Channel_address);
        Filter->TX_CH0_ADDH = (uint64_t)(Init->TX_Channel_address) >> 32;
        Filter->TX_CH0_CFG = Init->TX_Channel_DataSize | Init-> TX_Channel_Mode;
        Filter->TX_CH0_KERNEL_LEN = Init->TX_Channel_Kernel_Len;
        Filter->TX_CH0_PACKAGE_LEN = Init->TX_Channel_Package_Len;
        Filter->TX_CH0_DISTANCE_LEN = Init->TX_Channel_Distance_Len;
    } else {
        Filter->TX_CH1_ADD = ADDR32(Init->TX_Channel_address);
        Filter->TX_CH1_ADDH = (uint64_t)(Init->TX_Channel_address) >> 32;
        Filter->TX_CH1_CFG = Init->TX_Channel_DataSize | Init-> TX_Channel_Mode;
        Filter->TX_CH1_KERNEL_LEN = Init->TX_Channel_Kernel_Len;
        Filter->TX_CH1_PACKAGE_LEN = Init->TX_Channel_Package_Len;
        Filter->TX_CH1_DISTANCE_LEN = Init->TX_Channel_Distance_Len;
    }

}

/**
  * @brief  Initialize Filter RX channel parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Rx Channel
  */
void filter_rxch_init(FILTER_TypeDef *Filter, FilterRXTypeDef* Init)
{
    Filter->RX_ADD = ADDR32(Init->RX_address);
    Filter->RX_ADDH = (uint64_t)(Init->RX_address) >> 32;
    Filter->RX_CFG = Init->RX_DataSize | Init-> RX_Mode;
    Filter->RX_KERNEL_LEN = Init->RX_Kernel_Len;
    Filter->RX_PACKAGE_LEN = Init->RX_Package_Len;
    Filter->RX_DISTANCE_LEN = Init->RX_Distance_Len;
}

/**
  * @brief  Initialize Filter arithmetic unit  parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the Arithmetic unit
  */
void filter_au_init(FILTER_TypeDef *Filter, FilterAUTypeDef* Init)
{
    Filter->AU_CFG =  Init->AU_Cfg_Signed | Init->AU_Cfg_ByPass | Init->AU_Cfg_Mode;
    Filter->AU_REG0 = Init->AU_REG0;
    Filter->AU_REG1 = Init->AU_REG1;
}

/**
  * @brief  Q format configuration.
  *
  * @param  Filter the struct of filter peripheral
  * @param  cfg FilterQFormatTypeDef structure pointer containing configure informations about Q format
  */
void filter_q_format_config(FILTER_TypeDef *Filter, FilterQFormatTypeDef* cfg)
{
    Filter->Q_CFG = cfg->Q_Format | cfg->Q_Clipen | cfg->Q_Round_mode;
}

/**
  * @brief  Initialize Filter binarization  parameter.
  *
  * @param  Filter the struct of filter peripheral
  * @param  Init the init value struct of the binarization
  */
void filter_bincu_init(FILTER_TypeDef *Filter, FilterBINCUTypeDef* Init)
{
    Filter->BINCU_TH = Init->BINCU_TH;
    Filter->BINCU_CNT = Init->BINCU_En_Counter | Init->BINCU_Cnt_Counter;
}

/**
  * @brief  Read Binarization result count
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return the number of data rececived by bincu that is greater than the 'th' filed in BINCU_TH reg
  */
uint16_t filter_read_i_counter(FILTER_TypeDef *Filter)
{
    return Filter->BINCU_I_CNT;
}

/**
  * @brief  Enable the last Continue
  *
  * @param  Filter the struct of filter peripheral
  * @param  CHx the Specifies TX channel
  *     @arg TX_CH0: TX channle 0
  *     @arg TX_CH1: TX channle 1
  * @param  Status: enable or not the last continue
  *                 This parameter can be: ENABLE or DISABLE.
  */
void filter_enable_last_continue(FILTER_TypeDef *Filter, uint8_t CHx, ControlStatus Status)
{
    if (Status) {
        if (CHx == TX_CH0) {
            Filter->LAST_CONTINUE |= FILTER_LAST_CONTINUE_A_EN_ENABLE;
        } else {
            Filter->LAST_CONTINUE |= FILTER_LAST_CONTINUE_B_EN_ENABLE;
        }
    } else {
        if (CHx == TX_CH0) {
            Filter->LAST_CONTINUE &= ~FILTER_LAST_CONTINUE_A_EN_ENABLE;
        } else {
            Filter->LAST_CONTINUE &= ~FILTER_LAST_CONTINUE_B_EN_ENABLE;
        }
    }
}

/**
  * @brief  Set the control mode
  *
  * @param  Filter the struct of filter peripheral
  * @param  mode Specifies the filter control mode
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_OUT: Operand A & B from memory, Output enable and data from ALU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_OUT: Operand A from stream in, B from memory, Output data from ALU
  *     @arg FILTER_MODE_MODE_MA_ALU_OUT: Operand A from memory, B disable, Output data from ALU
  *     @arg FILTER_MODE_MODE_SA_ALU_OUT: Operand A from stream in, B disable, Output data from ALU
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_BINCU: Operand A & B from memory, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_BINCU: Operand A from stream in, B from memory, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_MA_ALU_BINCU: Operand A from memory, B disable, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_SA_ALU_BINCU: Operand A from stream in, B disable, Binarization enable and the data from ALU
  *     @arg FILTER_MODE_MODE_MA_MB_ALU_BINCU_OUT: Operand A & B from memory, Binarization enable and the data from ALU, 
  *                                           Output data from BINCU
  *     @arg FILTER_MODE_MODE_SA_MB_ALU_BINCU_OUT: Operand A from stream in, B from memory, Binarization enable and the data 
  *                                           from ALU, Output data from BINCU
  *     @arg FILTER_MODE_MODE_MA_ALU_BINCU_OUT: Operand A from memory, B disable, Binarization enable and the data from ALU, 
  *                                        Output data from BINCU
  *     @arg FILTER_MODE_MODE_SA_ALU_BINCU_OUT: Operand A from stream in, B disable, Binarization enable and the data from ALU, 
  *                                        Output data from BINCU
  *     @arg FILTER_MODE_MODE_STREAM_ALU_BINCU: Operand A & B disable, Binarization enable and the data from stream in
  *     @arg FILTER_MODE_MODE_STREAM_ALU_BINCU_OUT: Operand A & B disable, Binarization enable and the data from stream in, 
  *                                           Output data from BINCU
  */
void filter_set_control_mode(FILTER_TypeDef *Filter, uint32_t mode)
{
    Filter->MODE = mode;
}

/**
  * @brief  Start the Filter
  *
  * @param  Filter the struct of filter peripheral
  * @param  Status enable or not the filter
  *                 This parameter can be: ENABLE or DISABLE.
  */
void filter_start(FILTER_TypeDef *Filter, ControlStatus Status)
{
    if (Status) {
        Filter->CMD |= FILTER_CMD_START_ENABLE;    
    } else {
        Filter->CMD &= ~FILTER_CMD_START_ENABLE;
    }
    
}

/**
  * @brief  Clear Filter state
  *
  * @param  Filter the struct of filter peripheral
  * @param  Filter_FLAG you want to clear that state, can be the combination below
  *     @arg FILTER_STATUS_DONE: Transfer done status flag
  *     @arg FILTER_STATUS_ACT_EVENT: the number of bincu receives data greater than the threshold is greater 
  *                                         the counter status flag 
  *     @arg FILTER_STATUS_TX0_ERR: Tx channel0 bus response err status flag
  *     @arg FILTER_STATUS_TX1_ERR: Tx channel1 bus response err status flag
  *     @arg FILTER_STATUS_RX_ERR: Rx channel bus response err status flag
  *     @arg FILTER_STATUS_CAL_ERR: calculate error status flag
  *     @arg FILTER_STATUS_CFG_ERR: configure error status flag
  *     @arg FILTER_STATUS_SAT: saturation status flag
  */
void filter_clear_flag(FILTER_TypeDef *Filter, uint32_t Filter_FLAG)
{
    Filter->STATUS &= ~Filter_FLAG;
}

/**
  * @brief  Enables or disables the specified Filter interrupts.
  *
  * @param  Filter the struct of filter peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  * @param  Filter_IT specifies the Filter interrupt source to be enabled or disabled.
  *           This parameter can be: 
  *     @arg FILTER_INTR_EN_DONE: Transfer done interrupt enable
  *     @arg FILTER_INTR_EN_ACT_EVENT: ACT event interrupt enable 
  *     @arg FILTER_INTR_EN_TX0_ERR: Tx channel0 bus response err interrupt enable
  *     @arg FILTER_INTR_EN_TX1_ERR: Tx channel1 bus response err interrupt enable
  *     @arg FILTER_INTR_EN_RX_ERR: Rx channel bus response err interrupt enable
  *     @arg FILTER_INTR_EN_CAL_ERR: calculate error interrupt enable
  *     @arg FILTER_INTR_EN_CFG_ERR: configure error interrupt enable 
  *     @arg FILTER_INTR_EN_SAT: saturation interrupt enable 
  */
void filter_it_config(FILTER_TypeDef *Filter, ControlStatus NewState, uint32_t Filter_IT)
{
    if (NewState != DISABLE) {
        /* Enable the Filter interrupt */
        Filter->INTR_EN |= Filter_IT;
    } else {
        /* Mask the Filter interrupt */
        Filter->INTR_EN &= ~Filter_IT;
    }
}

/**
  * @brief  Read State of the filter peripheral
  *
  * @param  Filter the struct of filter peripheral
  * @param  Filter_FLAG you want to read that state, can be one of the following
  *     @arg FILTER_STATUS_DONE: Transfer done status flag
  *     @arg FILTER_STATUS_ACT_EVENT: the number of bincu receives data greater than the threshold is greater 
  *                                         the counter status flag 
  *     @arg FILTER_STATUS_TX0_ERR: Tx channel0 bus response err status flag
  *     @arg FILTER_STATUS_TX1_ERR: Tx channel1 bus response err status flag
  *     @arg FILTER_STATUS_RX_ERR: Rx channel bus response err status flag
  *     @arg FILTER_STATUS_CAL_ERR: calculate error status flag
  *     @arg FILTER_STATUS_CFG_ERR: configure error status flag
  *     @arg FILTER_STATUS_SAT: saturation status flag
  *
  * @retval SET the status of specified flag is setted
  * @retval RESET the status of specified flag is cleared
  */
FlagStatus filter_get_flag(FILTER_TypeDef *Filter, uint32_t Filter_FLAG)
{
    if (Filter->STATUS & Filter_FLAG) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief  Read Tx channel0 last continue address 
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel0 last continue address
  */
uint64_t filter_read_last_tx0_continue_addr(FILTER_TypeDef *Filter)
{ 
    return (((uint64_t)Filter->LAST_CONTINUE_A_ADDRH) << 32) + Filter->LAST_CONTINUE_A_ADDR;
}

/**
  * @brief  Read Tx channel1 last continue address
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel1 last continue address
  */
uint64_t filter_read_last_tx1_continue_addr(FILTER_TypeDef *Filter)
{
    return (((uint64_t)Filter->LAST_CONTINUE_B_ADDRH) << 32) + Filter->LAST_CONTINUE_B_ADDR;
}

/**
  * @brief  Read Tx channel0 left data number in last transfer
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel0 left data number in last transfer
  */
uint32_t filter_read_last_tx0_left_data(FILTER_TypeDef *Filter)
{
    return Filter->LAST_CONTINUE_A_LEFT_DAT;
}

/**
  * @brief  Read Tx channel1 left data number in last transfer
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return Tx channel1 left data number in last transfer
  */
uint32_t filter_read_last_tx1_left_data(FILTER_TypeDef *Filter)
{
    return Filter->LAST_CONTINUE_B_LEFT_DAT;
}

/**
  * @brief  Get Filter RTL version
  *
  * @param  Filter the struct of filter peripheral
  *
  * @return the version of the filter
  */
uint32_t  filter_get_version(FILTER_TypeDef *Filter)
{
    return Filter->VERSION;
}
