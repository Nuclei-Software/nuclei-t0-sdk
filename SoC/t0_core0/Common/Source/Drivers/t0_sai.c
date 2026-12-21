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
/*!
 * @file     t0_sai.c
 * @brief    This file provides all the SAI firmware functions
 */

#include "t0.h"
#include "t0_sai.h"
#include "t0_conf.h"

/**
 * @brief  Initialize a SAI sub-block
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  init block configuration, see @ref sai_init_t
 * @param  frame_init frame synchronization configuration, see @ref sai_frame_init_t
 * @param  slot_init slot configuration, see @ref sai_slot_init_t
 */
void sai_init(SAI_TypeDef *sai, sai_init_t *init, sai_frame_init_t *frame_init, sai_slot_init_t *slot_init)
{
    uint32_t reg = 0;

    /* Configure the AUDIOCTRL register */
    reg = sai->AUDIOCTRL;
    reg &= ~(SAI_AUDIOCTRL_CKPOL | SAI_AUDIOCTRL_PORTN_MASK | SAI_AUDIOCTRL_PRTCFG_MASK |
             SAI_AUDIOCTRL_MODE_MASK | SAI_AUDIOCTRL_SYNCEN_MASK | SAI_AUDIOCTRL_SYNCIN_MASK |
             SAI_AUDIOCTRL_SYNCOUT | SAI_AUDIOCTRL_REST_OF_FRL_MASK | SAI_AUDIOCTRL_MONO);
    reg |= (uint32_t)(init->audio_mode | init->synchro | init->clock_polarity | init->port_num |
                      init->protocol | init->sync_in | init->sync_out | init->rest_of_frl |
                      init->mono_stereo_mode);
    sai->AUDIOCTRL = reg;

    /* Configure the GEN_CFG0 register, bit clock and mute fields */
    reg = sai->GEN_CFG0;
    reg &= ~(SAI_GEN_CFG0_LSBFIRST | SAI_GEN_CFG0_CKSTR | SAI_GEN_CFG0_TRIS |
             SAI_GEN_CFG0_MUTECNT_MASK | SAI_GEN_CFG0_MUTE);
    reg |= (uint32_t)(init->first_bit | init->clock_strobing_edge | init->tri_state |
                      init->mute_cnt | init->mute_en);
    sai->GEN_CFG0 = reg;

    /* Configure the GEN_CFG0 register, frame synchronization fields */
    reg = sai->GEN_CFG0;
    reg &= ~(SAI_GEN_CFG0_FSOFF | SAI_GEN_CFG0_FSPOL | SAI_GEN_CFG0_FSDEF |
             SAI_GEN_CFG0_FSALL_MASK | SAI_GEN_CFG0_FRL_MASK);
    reg |= (uint32_t)(frame_init->frame_length | frame_init->active_frame_length |
                      frame_init->fs_definition | frame_init->fs_polarity | frame_init->fs_offset);
    sai->GEN_CFG0 = reg;

    /* Configure the GEN_CFG1 register */
    reg = sai->GEN_CFG1;
    reg &= ~(SAI_GEN_CFG1_SLOTEN_MASK | SAI_GEN_CFG1_SLOTSZ_MASK | SAI_GEN_CFG1_NBSLOT_MASK |
             SAI_GEN_CFG1_FBOFF_MASK | SAI_GEN_CFG1_DS_MASK | SAI_GEN_CFG1_FRL_GT);
    reg |= (uint32_t)(slot_init->first_bit_offset | slot_init->slot_size | slot_init->slot_number |
                      slot_init->frl_gt | slot_init->slot_active | slot_init->data_size);
    sai->GEN_CFG1 = reg;

    /* Configure the FIFOCTRL register */
    reg = sai->FIFOCTRL;
    reg &= ~(SAI_FIFOCTRL_FTH_MASK | SAI_FIFOCTRL_DMAEN);
    reg |= (uint32_t)(slot_init->restore_size | slot_init->dma_state);
    sai->FIFOCTRL = reg;
}

/**
 * @brief  Configure the SAI master clock
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  clock_init master clock configuration, see @ref sai_clock_init_t
 */
void sai_clock_init(SAI_TypeDef *sai, sai_clock_init_t *clock_init)
{
    uint32_t reg = 0;

    /* Configure the CKCFG register */
    reg = sai->CKCFG;
    reg &= ~(SAI_CKCFG_OSR | SAI_CKCFG_NOMCK | SAI_CKCFG_MCKDIV_MASK);
    reg |= (uint32_t)(clock_init->over_sampling_ratio | clock_init->no_divider | clock_init->mck_div);
    sai->CKCFG = reg;
}

/**
 * @brief  Update the SAI clock generation
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  status ENABLE or DISABLE
 * @note   The clock divider written by @ref sai_clock_init takes effect immediately
 *         on the current IP, so this function performs no register access.
 */
void sai_clock_config(SAI_TypeDef *sai, ControlStatus status)
{
}

/**
 * @brief  Enable or disable the SAI sub-block
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  status ENABLE or DISABLE
 */
void sai_config(SAI_TypeDef *sai, ControlStatus status)
{
    if (status) {
        sai->AUDIOCTRL |= SAI_AUDIOCTRL_SAIEN_ENABLE;
    } else {
        sai->AUDIOCTRL &= ~SAI_AUDIOCTRL_SAIEN_ENABLE;
    }
}

/**
 * @brief  Enable or disable the specified SAI interrupts
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  interrupt interrupt mask, e.g. SAI_INTR_ENB_FREQIE_ENABLE
 * @param  status ENABLE or DISABLE
 */
void sai_it_config(SAI_TypeDef *sai, uint32_t interrupt, ControlStatus status)
{
    if (status) {
        sai->INTR_ENB |= interrupt;
    } else {
        sai->INTR_ENB &= ~interrupt;
    }
}

/**
 * @brief  Check whether the specified SAI interrupt is masked
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  interrupt interrupt mask to be tested, e.g. SAI_MSK_FREQINTMSK
 * @return SET when the interrupt is masked, RESET otherwise
 */
FlagStatus sai_get_it_status(SAI_TypeDef *sai, uint32_t interrupt)
{
    if (sai->MSK & interrupt) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Check whether the specified SAI flag is set
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  flag flag mask to be tested, e.g. SAI_INT_STATUS_FREQ
 * @return SET when the flag is set, RESET otherwise
 */
FlagStatus sai_get_flag(SAI_TypeDef *sai, uint32_t flag)
{
    if (sai->INT_STATUS & flag) {
        return SET;
    } else {
        return RESET;
    }
}

/**
 * @brief  Clear the specified SAI interrupt flag
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  interrupt clear mask, e.g. SAI_CLR_COVRUDR
 */
void sai_clear_it_status(SAI_TypeDef *sai, uint32_t interrupt)
{
    sai->INT_CLR |= interrupt;
}

/**
 * @brief  Write one word into the SAI FIFO
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @param  data 32-bit sample written into the FIFO
 * @note   Blocks until the FIFO requests data.
 */
void sai_send_data(SAI_TypeDef *sai, uint32_t data)
{
    while ((sai->INT_STATUS & SAI_INT_STATUS_FREQ) != SAI_INT_STATUS_FREQ) {
    }

    sai->FIFO_RDAT = data & 0xFFFFFFFF;
}

/**
 * @brief  Read one word from the SAI FIFO
 * @param  sai pointer to the SAI sub-block, e.g. SAI0_S0_CFG_A
 * @return 32-bit sample read from the FIFO
 * @note   Blocks until the FIFO holds data.
 */
uint32_t sai_receive_data(SAI_TypeDef *sai)
{
    while ((sai->INT_STATUS & SAI_INT_STATUS_FREQ) != SAI_INT_STATUS_FREQ) {
    }

    return (uint32_t)((sai->FIFO_RDAT) & 0xFFFFFFFF);
}
