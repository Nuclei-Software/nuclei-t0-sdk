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
#include "t0.h"
#include "t0_cordic.h"
#include "t0_conf.h"

/**
  * @brief  Configure the CORDIC processing according to the specified
            parameters in the CORDIC_ConfigTypeDef structure.
  * @param  cordicx pointer to a CORDIC_HandleTypeDef structure that contains
  *         the configuration information for CORDIC module
  * @param  sConfig pointer to a CORDIC_ConfigTypeDef structure that
  *         contains the CORDIC configuration information.
  * @retval HAL status
  */
void cordic_init(CORDIC_TypeDef *cordicx,CORDIC_InitTypeDef *CordicInitStruct)
{

  /* Check the parameters */
    assert_param(IS_CORDIC_FUNCTION(CordicInitStruct->Function));
    assert_param(IS_CORDIC_PRECISION(CordicInitStruct->Precision));
    assert_param(IS_CORDIC_SCALE(CordicInitStruct->Scale));
    assert_param(IS_CORDIC_NBWRITE(CordicInitStruct->NbWrite));
    assert_param(IS_CORDIC_NBREAD(CordicInitStruct->NbRead));
    assert_param(IS_CORDIC_INSIZE(CordicInitStruct->InSize));
    assert_param(IS_CORDIC_OUTSIZE(CordicInitStruct->OutSize));
    uint32_t reg = 0U;

    reg = 0;
    reg = cordicx->CSR;
    reg &= ~(CORDIC_CSR_FUNC_MASK | CORDIC_CSR_PRECISION_MASK | CORDIC_CSR_SCALE_MASK |CORDIC_CSR_NARGS | CORDIC_CSR_NRES | CORDIC_CSR_ARGSIZE | CORDIC_CSR_RESSIZE|CORDIC_CSR_DMAREN|CORDIC_CSR_DMAWEN);
    reg |= (uint32_t)(CordicInitStruct->Function | CordicInitStruct->Precision | CordicInitStruct->Scale |CordicInitStruct->NbWrite |
    CordicInitStruct->NbRead | CordicInitStruct->InSize | CordicInitStruct->OutSize| CordicInitStruct->dmaren | CordicInitStruct->dmawen);
    cordicx->CSR = reg;
}

/**
  * @brief  Return the CORDIC handle state.
  * @param  cordicx pointer to a CORDIC_TypeDef structure that contains
  *         the configuration information for CORDIC module
  * @retval state
  */
uint32_t cordic_get_state(CORDIC_TypeDef *cordicx)
{
  uint32_t status = 0;
  status = cordicx->CSR & CORDIC_CSR_RRDY;
  /* Return CORDIC handle state */
  return status;
}

/**
  * @brief  NONE
  * @param  cordicx pointer to a CORDIC_TypeDef structure that contains
  *         the configuration information for CORDIC module
  * @retval HAL state
  */
void cordic_intr_config(CORDIC_TypeDef *cordicx,ControlStatus Status){

  if (Status) {
      cordicx->CSR |= (CORDIC_CSR_IEN_ENABLED);
  } else {
      cordicx->CSR &= ~(CORDIC_CSR_IEN_ENABLED);
  }
}

/**
  * @brief  NONE
  * @param  cordicx pointer to a CORDIC_TypeDef structure that contains
  *         the configuration information for CORDIC module
  * @retval HAL state
  */
FlagStatus cordic_get_intr_status(CORDIC_TypeDef *cordicx)
{
    if (cordicx->CSR & CORDIC_CSR_RRDY) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief  Transmits single data through the cordicx peripheral.
  * @param  cordicx: where x can be 0, 1 to select the CORDIC peripheral.
  * @param  Data: the data to transmit.
  */
void cordic_send_data(CORDIC_TypeDef *cordicx, int32_t Data)
{
    while ((cordicx->CSR & CORDIC_CSR_RRDY) == CORDIC_CSR_RRDY);
    cordicx->WDATA = Data & 0xFFFFFFFF;
}

/**
  * @brief  Returns the most recent received data by the cordicx peripheral.
  * @param  cordicx: where x can be 0, 1 to select the CORDIC peripheral.
  * @return the received data.
  */
int32_t cordic_receive_data(CORDIC_TypeDef *cordicx)
{
    return (uint32_t)((cordicx->RDATA) & 0xFFFFFFFF);
}
/**
  * @brief  Check delta between two values is below threshold
  * @param  VarA First input variable
  * @param  VarB Second input variable
  * @param  MaxError Maximum delta allowed between VarA and VarB
  * @retval Status
  *           PASS: Delta is below threshold
  *           FAIL: Delta is above threshold
  */
uint32_t cordic_check_residual_error(int32_t VarA, int32_t VarB, uint32_t MaxError)
{
  uint32_t status = SET;

  if ((VarA - VarB) >= 0)
  {
    if ((VarA - VarB) > MaxError)
    {
      status = RESET;
    }
  }
  else
  {
    if ((VarB - VarA) > MaxError)
    {
      status = RESET;
    }
  }

  return status;
}
uint32_t cordic_check_residual_float_error(float VarA, float VarB, float MaxError)
{
  uint32_t status = SET;

  if ((VarA - VarB) >= 0)
  {
    if ((VarA - VarB) > MaxError)
    {
      status = RESET;
    }
  }
  else
  {
    if ((VarB - VarA) > MaxError)
    {
      status = RESET;
    }
  }

  return status;
}