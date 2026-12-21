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
/*!
 * @file     t0_flt_macc.c
 * @brief    This file provides all the FLT_MACC firmware functions
 */

#include "t0.h"
#include "t0_flt_macc.h"
#include "t0_conf.h"

/**
 * @brief  Get the start bit state
 * @param  __HANDLE__ FLT_MACC handle
 * @return START bit value
 */

/* Private function prototypes -----------------------------------------------*/

static void flt_macc_write_preload_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE **pp_data,
                                                      uint8_t size);
static void flt_macc_y_write_preload_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE **pp_data,
                                                        uint8_t size);

static flt_macc_status_t flt_macc_config_filter_output_buffer_update_state(FLT_MACC_TypeDef *flt_macc,
                                                                          FLT_MACC_SIZE *p_output,
                                                                          uint16_t *p_output_size);

static void flt_macc_read_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_output,
                                             uint16_t max_size_to_read);

flt_macc_handle_t g_flt_macc_handle;

/**
 * @brief  Configure the FLT_MACC filter
 * @note   The configuration is done according to the parameters
 *         specified in the flt_macc_filter_config_t structure.
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  p_config pointer to a flt_macc_filter_config_t structure that
 *         contains the FLT_MACC configuration information
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_config(FLT_MACC_TypeDef *flt_macc, flt_macc_filter_config_t *p_config)
{
    uint32_t timeout = 0xFFFFFFFF;
    uint32_t tmpcr = 0;

    /* Check the START bit state */
    if (FLT_MACC_GET_START_BIT(flt_macc) != 0U) {
        return FLT_MACC_ERROR;
    }

    /* Indicate that there is no valid configuration done */
    uint32_t filterparam = 0U;

    /* FLT_MACC_X1BUF_CFG: Configure the input buffer within the internal memory if required */
    if (p_config->input_buffer_size != 0U) {
        uint32_t reg_val = (((uint32_t)(p_config->input_base_address) << FLT_MACC_X1BUF_CFG_BASE_OFS) &
                            FLT_MACC_X1BUF_CFG_BASE_MASK) |
                           (((uint32_t)(p_config->input_buffer_size) << FLT_MACC_X1BUF_CFG_SIZE_OFS) &
                            FLT_MACC_X1BUF_CFG_SIZE_MASK);
        flt_macc->X1BUF_CFG &= ~(FLT_MACC_X1BUF_CFG_BASE_MASK | FLT_MACC_X1BUF_CFG_SIZE_MASK);
        flt_macc->X1BUF_CFG |= reg_val;
    }

    /* FLT_MACC_X1BUF_CFG: Configure the input threshold if valid when compared to the configured X1 size */
    if (p_config->input_threshold != FLT_MACC_THRESHOLD_NO_VALUE) {
        flt_macc->X1BUF_CFG &= ~(FLT_MACC_X1BUF_CFG_FULL_WM_MASK);
        flt_macc->X1BUF_CFG |= p_config->input_threshold;
    }

    /* FLT_MACC_X2BUF_CFG: Configure the coefficient buffer within the internal memory */
    if (p_config->coeff_buffer_size != 0U) {
        uint32_t reg_val = ((((uint32_t)(p_config->coeff_base_address) << FLT_MACC_X2BUF_CFG_BASE_OFS) &
                             FLT_MACC_X2BUF_CFG_BASE_MASK) |
                            ((((uint32_t)(p_config->coeff_buffer_size)) << FLT_MACC_X2BUF_CFG_SIZE_OFS) &
                             FLT_MACC_X2BUF_CFG_SIZE_MASK));
        flt_macc->X2BUF_CFG &= ~(FLT_MACC_X2BUF_CFG_BASE_MASK | FLT_MACC_X2BUF_CFG_SIZE_MASK);
        flt_macc->X2BUF_CFG |= reg_val;
    }

    /* FLT_MACC_YBUF_CFG: Configure the output buffer within the internal memory if required */
    if (p_config->output_buffer_size != 0U) {
        uint32_t reg_val = ((((uint32_t)(p_config->output_base_address) << FLT_MACC_YBUF_CFG_BASE_OFS) &
                             FLT_MACC_YBUF_CFG_BASE_MASK) |
                            ((((uint32_t)(p_config->output_buffer_size)) << FLT_MACC_YBUF_CFG_SIZE_OFS) &
                             FLT_MACC_YBUF_CFG_SIZE_MASK));
        flt_macc->YBUF_CFG &= ~(FLT_MACC_YBUF_CFG_BASE_MASK | FLT_MACC_YBUF_CFG_SIZE_MASK);
        flt_macc->YBUF_CFG |= reg_val;
    }

    /* FLT_MACC_YBUFCFG: Configure the output threshold if valid when compared to the configured Y size */
    if (p_config->output_threshold != FLT_MACC_THRESHOLD_NO_VALUE) {
        flt_macc->YBUF_CFG &= ~(FLT_MACC_YBUF_CFG_EMPTY_WM_MASK);
        flt_macc->YBUF_CFG |= p_config->output_threshold;
    }

    /* FLT_MACC_CR: Configure the clip feature */
    tmpcr = p_config->clip & FLT_MACC_CR_CLIP;

    /* FLT_MACC_CR: If IT or DMA will be used, enable error interrupts.
     * Being more a debugging feature, FLT_MACC_CR_SATIEN isn't enabled by default.
     */
    if ((p_config->input_access == FLT_MACC_BUFFER_ACCESS_DMA) ||
        (p_config->input_access == FLT_MACC_BUFFER_ACCESS_IT) ||
        (p_config->output_access == FLT_MACC_BUFFER_ACCESS_DMA) ||
        (p_config->output_access == FLT_MACC_BUFFER_ACCESS_IT)) {
        tmpcr |= FLT_MACC_CR_UNFLI_ENABLE | FLT_MACC_CR_OVFLI_ENABLE;
    }

    /* FLT_MACC_CR: write the value */
    flt_macc->CR |= tmpcr;
    flt_macc->CFG |= FLT_MACC_CFG_FM_Q15;
    /* Save the input/output accesses in order to configure RIEN, WIEN, DMAREN and DMAWEN during filter start */

    /* Build the PARAM value that will be used when starting the filter */
    filterparam = (FLT_MACC_PARAM1_START | p_config->filter |
                   ((((uint32_t)(p_config->p)) << FLT_MACC_PARAM0_N_OFS) & FLT_MACC_PARAM0_N_MASK) |
                   ((((uint32_t)(p_config->q)) << FLT_MACC_PARAM0_M_OFS) & FLT_MACC_PARAM0_M_MASK) |
                   ((((uint32_t)(p_config->r)) << FLT_MACC_PARAM0_G_OFS) & FLT_MACC_PARAM0_G_MASK));

    /* Initialize the coefficient buffer if required (coeff_a for FIR only) */
    if ((p_config->coeff_b != NULL) && (p_config->coeff_b_size != 0U)) {
        /* Write number of values to be loaded, the data load function and start the operation */
        flt_macc->PARAM0 = (((uint32_t)(p_config->coeff_b_size) << FLT_MACC_PARAM0_N_OFS) |
                            ((uint32_t)(p_config->coeff_a_size) << FLT_MACC_PARAM0_M_OFS));
        flt_macc->PARAM1 |= (FLT_MACC_PARAM1_FUNC_LDX2 | FLT_MACC_PARAM1_START);

        /* Load the buffer into the internal memory */
        flt_macc_write_preload_data_increment_ptr(flt_macc, &(p_config->coeff_b), p_config->coeff_b_size);

        /* Load coeff_a if needed */
        if ((p_config->coeff_a != NULL) && (p_config->coeff_a_size != 0U)) {
            /* Load the buffer into the internal memory */
            flt_macc_write_preload_data_increment_ptr(flt_macc, &(p_config->coeff_a), p_config->coeff_a_size);
        }

        /* Wait for the end of the writing */
        while (flt_macc->PARAM1 & FLT_MACC_PARAM1_START) {
            if (!timeout--) {
                return FLT_MACC_TIMEOUT;
            }
        }
    }

    return FLT_MACC_OK;
}

/**
 * @brief  Preload the input (FIR, IIR) and output data (IIR) of the FLT_MACC filter
 * @note   The set(s) of data will be used by FLT_MACC as soon as flt_macc_filter_start is called.
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  p_input preloading of the first elements of the input buffer (X1).
 *         If not needed (no data available when starting), it should be set to NULL.
 * @param  input_size size of the input vector.
 *         As p_input is used for preloading data, it cannot be bigger than the input memory area.
 * @param  p_output [IIR] preloading of the first elements of the output vector (Y).
 *         If not needed, it should be set to NULL.
 * @param  output_size size of the output vector.
 *         As p_output is used for preloading data, it cannot be bigger than the output memory area.
 * @note   The input and the output buffers can be filled by calling several times flt_macc_filter_preload
 *         (each call filling partly the buffers). In case of overflow (too much data provided through
 *         all these calls), an error will be returned.
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_preload(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_input, uint8_t input_size,
                                          FLT_MACC_SIZE *p_output, uint8_t output_size)
{
    uint32_t timeout = 0xFFFFFFFF;
    flt_macc_status_t status = FLT_MACC_OK;

    /* Check the START bit state */
    if (FLT_MACC_GET_START_BIT(flt_macc) != 0U) {
        return FLT_MACC_ERROR;
    }

    /* Preload the input buffer if required */
    if ((p_input != NULL) && (input_size != 0U)) {
        /* Write number of values to be loaded, the data load function and start the operation */
        flt_macc->PARAM0 = ((uint32_t) FLT_MACC_PARAM0_N(input_size));
        flt_macc->PARAM1 = (FLT_MACC_PARAM1_FUNC_LDX1 | FLT_MACC_PARAM1_START);

        /* Load the buffer into the internal memory */
        flt_macc_write_preload_data_increment_ptr(flt_macc, &p_input, input_size);

        /* Wait for the end of the writing */
        while (flt_macc->PARAM1 & FLT_MACC_PARAM1_START) {
            if (!timeout--) {
                return FLT_MACC_TIMEOUT;
            }
        }
    }

    /* Preload the output buffer if required */
    if ((p_output != NULL) && (output_size != 0U)) {
        /* Write number of values to be loaded, the data load function and start the operation */
        flt_macc->PARAM0 = ((uint32_t)FLT_MACC_PARAM0_M(output_size));
        flt_macc->PARAM1 = (FLT_MACC_PARAM1_FUNC_LDY | FLT_MACC_PARAM1_START);

        /* Load the buffer into the internal memory */
        flt_macc_y_write_preload_data_increment_ptr(flt_macc, &p_output, output_size);

        /* Wait for the end of the writing */
        while (flt_macc->PARAM1 & FLT_MACC_PARAM1_START) {
            if (!timeout--) {
                return FLT_MACC_TIMEOUT;
            }
        }
    }

    return status;
}

/**
 * @brief  Start the FLT_MACC processing according to the existing FLT_MACC configuration
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  p_config pointer to a flt_macc_filter_config_t structure that
 *         contains the FLT_MACC configuration information
 * @param  p_output pointer to buffer where output data of FLT_MACC processing will be stored
 *         in the next steps.
 *         If it is set to NULL, the output will not be read and it will be up to
 *         an external IP to empty the output buffer.
 * @param  output_size size of the output buffer. The number of read data will be written here.
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_start(FLT_MACC_TypeDef *flt_macc, flt_macc_filter_config_t *p_config,
                                        FLT_MACC_SIZE *p_output, uint16_t output_size)
{
    uint32_t tmpcr = 0U;
    flt_macc_status_t status = FLT_MACC_OK;

    /* Check the START bit state */
    if (FLT_MACC_GET_START_BIT(flt_macc) != 0U) {
        return FLT_MACC_ERROR;
    }

    /* CR: Configure the input access (error interruptions enabled only for IT or DMA) */
    if (p_config->input_access == FLT_MACC_BUFFER_ACCESS_DMA) {
        tmpcr |= FLT_MACC_CR_DMAW_ENABLE;
    } else if (p_config->input_access == FLT_MACC_BUFFER_ACCESS_IT) {
        tmpcr |= FLT_MACC_CR_WI_ENABLE;
    } else {
        /* nothing to do */
    }

    /* CR: Configure the output access (error interruptions enabled only for IT or DMA) */
    if (p_config->output_access == FLT_MACC_BUFFER_ACCESS_DMA) {
        tmpcr |= FLT_MACC_CR_DMAR_ENABLE;
    } else if (p_config->output_access == FLT_MACC_BUFFER_ACCESS_IT) {
        tmpcr |= FLT_MACC_CR_RI_ENABLE;
    } else {
        /* nothing to do */
    }

    /* CR: Write the configuration */
    flt_macc->CR &= ~(FLT_MACC_CR_RI | FLT_MACC_CR_WI | FLT_MACC_CR_DMAR | FLT_MACC_CR_DMAW);
    flt_macc->CR |= tmpcr;

    /* Register the new output buffer, start dma */
    flt_macc_read_data_increment_ptr(flt_macc, p_output, output_size);
    if (status == FLT_MACC_OK) {
        /* PARAM: Start the filter (this can generate interrupts before the end of flt_macc_filter_start) */
        uint32_t filterparam = (((((uint32_t)(p_config->p)) << FLT_MACC_PARAM0_N_OFS) & FLT_MACC_PARAM0_N_MASK) |
                                ((((uint32_t)(p_config->q)) << FLT_MACC_PARAM0_M_OFS) & FLT_MACC_PARAM0_M_MASK) |
                                ((((uint32_t)(p_config->r)) << FLT_MACC_PARAM0_G_OFS) & FLT_MACC_PARAM0_G_MASK));
        flt_macc->PARAM0 = filterparam;
        flt_macc->PARAM1 = (FLT_MACC_PARAM1_START_ENABLE | p_config->filter);
    }

    return status;
}

/**
 * @brief  Stop the FLT_MACC processing
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_filter_stop(FLT_MACC_TypeDef *flt_macc)
{
    flt_macc_status_t status = FLT_MACC_OK;

    /* Set the START bit to 0 (stop the previously configured filter) */
    flt_macc->PARAM1 &= ~(FLT_MACC_PARAM1_START_ENABLE);

    /* Disable the interrupts in order to avoid crossing cases */
    flt_macc->CR &= ~(FLT_MACC_CR_WI_ENABLE | FLT_MACC_CR_RI_ENABLE | FLT_MACC_CR_DMAR_ENABLE |
                      FLT_MACC_CR_DMAW_ENABLE);

    /* Reset FLT_MACC unit (internal pointers) */
    status = flt_macc_reset(flt_macc);

    return status;
}

/**
 * @brief  Perform a reset of the FLT_MACC unit
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @return flt_macc_status_t FLT_MACC status
 */
flt_macc_status_t flt_macc_reset(FLT_MACC_TypeDef *flt_macc)
{
    uint32_t timeout = 0xFFFFFFFF;

    /* Perform the reset */
    flt_macc->CR |= FLT_MACC_CR_RESET_ENABLE;

    return FLT_MACC_OK;
}

/**
 * @brief  Read available output data until Y EMPTY is set
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  p_output pointer to the output data buffer
 * @param  max_size_to_read maximum number of data to read (this serves as a timeout
 *         if FLT_MACC continuously writes into the output buffer)
 */
static void flt_macc_read_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE *p_output,
                                             uint16_t max_size_to_read)
{
    uint16_t maxsize;
    uint16_t threshold;
    uint32_t tmpvalue;

    g_flt_macc_handle.output = p_output;
}

/**
 * @brief  Write data into FLT_MACC internal memory through WDATA and increment input buffer pointer
 * @note   This function is only used with preload functions.
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  pp_data pointer to pointer to the data buffer
 * @param  size size of the data buffer
 */
static void flt_macc_write_preload_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE **pp_data,
                                                      uint8_t size)
{
    uint8_t index;

    if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q7) {
        uint8_t *addr = (uint8_t *)&(flt_macc->WDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    } else if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q15) {
        uint16_t *addr = (uint16_t *)&(flt_macc->WDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    } else if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q31) {
        uint32_t *addr = (uint32_t *)&(flt_macc->WDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    }
}

/**
 * @brief  Write data into FLT_MACC internal memory through YWDATA and increment input buffer pointer
 * @note   This function is only used with preload functions.
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  pp_data pointer to pointer to the data buffer
 * @param  size size of the data buffer
 */
static void flt_macc_y_write_preload_data_increment_ptr(FLT_MACC_TypeDef *flt_macc, FLT_MACC_SIZE **pp_data,
                                                        uint8_t size)
{
    uint8_t index;

    if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q7) {
        uint8_t *addr = (uint8_t *)&(flt_macc->YWDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    } else if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q15) {
        uint16_t *addr = (uint16_t *)&(flt_macc->YWDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    } else if ((flt_macc->CFG &= FLT_MACC_CFG_FM_MASK) == FLT_MACC_CFG_FM_Q31) {
        uint32_t *addr = (uint32_t *)&(flt_macc->YWDATA);

        /* Load the buffer into the internal memory */
        for (index = size; index > 0U; index--) {
            *addr = ((*(*pp_data)) & FLT_MACC_WDATA_NUM_MASK);
            (*pp_data)++;
        }
    }
}

/**
 * @brief  Register the new output buffer, update DMA configuration if needed and change the FLT_MACC state
 * @param  flt_macc pointer to a FLT_MACC_TypeDef structure that contains
 *         the configuration information for FLT_MACC module
 * @param  p_output new output vector
 * @param  p_output_size size of the output vector (if the vector can't be entirely filled,
 *         p_output_size will be updated with the number of data read from FLT_MACC)
 * @return flt_macc_status_t status
 */
static flt_macc_status_t flt_macc_config_filter_output_buffer_update_state(FLT_MACC_TypeDef *flt_macc,
                                                                          FLT_MACC_SIZE *p_output,
                                                                          uint16_t *p_output_size)
{
    /* Handle the pointer depending on the input access */

    return FLT_MACC_OK;
}

/**
 * @brief  Reset the data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_data_pointers(flt_macc_handle_t *handle)
{
    flt_macc_reset_input_state_and_data_pointers(handle);
    flt_macc_reset_output_state_and_data_pointers(handle);
}

/**
 * @brief  Reset the input data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_input_state_and_data_pointers(flt_macc_handle_t *handle)
{
    handle->input = NULL;
    handle->input_size = NULL;
    handle->input_current_size = 0U;
}

/**
 * @brief  Reset the output data pointers of the FLT_MACC unit
 * @param  handle pointer to a flt_macc_handle_t structure
 */
void flt_macc_reset_output_state_and_data_pointers(flt_macc_handle_t *handle)
{
    handle->output = NULL;
    handle->output_size = NULL;
    handle->output_current_size = 0U;
}
