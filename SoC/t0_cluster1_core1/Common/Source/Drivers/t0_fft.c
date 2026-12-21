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
#include "t0_fft.h"

/**
 * @file     t0_fft.c
 * @brief    This file contains all the functions prototypes for the FFT firmware
 */

/**
  * @brief  Initialize FFT  operation mode configuration parameter.
  *
  * @param  FFTx the struct of fft peripheral
  * @param  init the init value struct of the FFT  operation mode configuration
  */
void fft_init(FFT_TypeDef *FFTx, FFT_InitTypedef *init)
{
    uint32_t temp = 0;

    temp |= (init->FFT_Point | init->FFT_Mode | init->FFT_EN | init->FFT_IMode |              init->FFT_DataFrom | init->FFT_Scal | init->FFT_Round | init->FFT_Shift);
    FFTx->CTRL = temp;
    
    FFTx->BUS_DES_ADDR   = init->FFT_DES_ADDR;
    
    FFTx->BUS_DES_ADDR_H = init->FFT_DES_ADDRH;

    FFTx->SRAM_SEL = init->FFT_SRAM_SEL;
}

/**
  * @brief  Set the starting address of handling data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  addr the lower 32 bits of the starting data address
  * @param  addrh the upper 32 bits of the starting data address
  */
void fft_set_src_addr(FFT_TypeDef *FFTx, uint32_t addr, uint32_t addrh)
{
    FFTx->BUS_SRC_ADDR   = addr;
    FFTx->BUS_SRC_ADDR_H = addrh;
}

/**
  * @brief  Set the starting address of output data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  addr the lower 32 bits of the starting data address
  * @param  addrh the upper 32 bits of the starting data address
  */
void fft_set_des_addr(FFT_TypeDef *FFTx, uint32_t addr, uint32_t addrh)
{
    FFTx->BUS_DES_ADDR   = addr;
    FFTx->BUS_DES_ADDR_H = addrh;
}

/**
  * @brief  Set the location of handling data
  *
  * @param  FFTx the struct of fft peripheral 
  * @param  sel Choose whether to move to rotation factor SRAM or data SRAM
  *     @arg FFT_SRAM_SEL_TF_DATA_IN_TF: select transfer factor SRAM
  *     @arg FFT_SRAM_SEL_TF_DATA_IN_DATA: select data SRAM
  */
void fft_set_sramsel(FFT_TypeDef *FFTx, uint32_t sel)
{
    FFTx->SRAM_SEL = sel;
}

/**
  * @brief  Enable FFT to move input or TF data
  *
  * @param  FFTx the struct of fft peripheral
  * @param  enable 
  *     @arg FFT_CFG_DONE_STATUS
  */
void fft_cmd(FFT_TypeDef *FFTx, uint32_t enable)
{
    FFTx->CFG_DONE = enable;
}

/**
  * @brief  Enables or disables the specified FFT interrupts.
  *
  * @param  FFTx the struct of fft peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  * @param  FFT_IT specifies the FFT interrupt source to be enabled or disabled.
  *           This parameter can be: 
  *     @arg FFT_INT_CTRL_BUS_WR_ERR_INTR_MASK : Bus write error interrupt mask. 
  *     @arg FFT_INT_CTRL_BUS_RD_ERR_INTR_MASK : Bus read error interrupt mask. 
  *     @arg FFT_INT_CTRL_DONE_INTR_MASK : FFT calculate done interrupt mask. 
  *     @arg FFT_INT_CTRL_WORK_INTR_MASK : FFT in working interrupt mask. 
  *     @arg FFT_INT_CTRL_TF_DONE_INTR_MASK : TF loading done interrupt mask.
  *     @arg FFT_INT_CTRL_EXTER_DONE_INTR_MASK : FFt exter fcn calculate done interrupt mask. 
  */
void fft_it_config(FFT_TypeDef *FFTx, ControlStatus NewState, uint32_t FFT_IT)
{
    if (NewState != DISABLE) {
        /* Enable the FFT interrupt */
        FFTx->INT_CTRL |= FFT_IT;
    } else {
        /* Mask the FFT interrupt */
        FFTx->INT_CTRL &= ~FFT_IT;
    }
}

/**
  * @brief  Clear the interrupt statue bit.	
  *
  * @param  FFTx the struct of fft peripheral		
  * @param  FFT_IT specifies the FFT interrupt source to be cleared.
  *           This parameter can be: 
  *     @arg FFT_INT_STATUS_BUS_WR_ERR_INTR : Bus write error interrupt status. 
  *     @arg FFT_INT_STATUS_BUS_RD_ERR_INTR : Bus read error interrupt status. 
  *     @arg FFT_INT_STATUS_DONE_INTR : FFT calculate done interrupt status. 
  *     @arg FFT_INT_STATUS_WORK_INTR : FFT in working interrupt status. 
  *     @arg FFT_INT_STATUS_TF_DONE_INTR : TF loading done interrupt status.
  *     @arg FFT_INT_STATUS_EXTER_DONE_INTR : FFt exter fcn calculate done interrupt status. 
  */
void fft_clear_it_pending_bit(FFT_TypeDef *FFTx, uint32_t FFT_IT)
{
    /* write 0 to clear */
    FFTx->INT_STATUS &= ~FFT_IT;
}

/**
  * @brief  Get the interrupt statue bit.	
  *
  * @param  FFTx the struct of fft peripheral		
  * @param  FFT_IT This parameter can be: 
  *     @arg FFT_INT_STATUS_BUS_WR_ERR_INTR : Bus write error interrupt status. 
  *     @arg FFT_INT_STATUS_BUS_RD_ERR_INTR : Bus read error interrupt status. 
  *     @arg FFT_INT_STATUS_DONE_INTR : FFT calculate done interrupt status. 
  *     @arg FFT_INT_STATUS_WORK_INTR : FFT in working interrupt status. 
  *     @arg FFT_INT_STATUS_TF_DONE_INTR : TF loading done interrupt status.
  *     @arg FFT_INT_STATUS_EXTER_DONE_INTR : FFt exter fcn calculate done interrupt status.   
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
FlagStatus fft_get_it_status(FFT_TypeDef *FFTx, uint32_t FFT_IT)
{
    FlagStatus bitstatus = RESET;
    /* Check the status of interrupt */
    if ((FFTx->INT_STATUS & FFT_IT) != (uint8_t)RESET) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    /* Return the FFT_IT status */
    return bitstatus;
}

/**
  * @brief  Get FFT IP Version
  *
  * @param  FFTx the struct of fft peripheral
  * @return  the version of FFT IP
  */
uint32_t fft_get_ip_version(FFT_TypeDef *FFTx)
{
    return FFTx->IP_VER;
}

/**
  * @brief  Set the starting address of imaginary data
  *
  * @param  FFTx the struct of fft peripheral 
  * @param  addr the 32 bits of the starting data address
  */
void fft_set_img_addr(FFT_TypeDef *FFTx, uint32_t addr)
{
    FFTx->BUS_SRC_IMAGE_ADDR = addr;
}
