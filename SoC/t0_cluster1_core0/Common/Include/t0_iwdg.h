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

#ifndef T0_IWDG_H
#define T0_IWDG_H

/*!
 * @file     t0_iwdg.h
 * @brief    This file contains all the function prototypes for the IWDG firmware
 *
 * The IWDG is a free running down counter clocked by an independent clock.
 * Key register write sequence : write access enable, prescaler / reload value
 * update, then counter reload.
 */

#include "t0.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---------------------------------------------- Register offset ---------------------------------------------- */
#define IWDG_KR_OFFSET                      0x0     /*!< Key register */
#define IWDG_PR_OFFSET                      0x4     /*!< Prescaler register */
#define IWDG_RLR_OFFSET                     0x8     /*!< Reload register */
#define IWDG_VER_OFFSET                     0x20    /*!< IP version register */

/* ===== IWDG KR register definition ===== */
#define IWDG_KR_KEY_MASK                    BITS(0,31)      /*!< IWDG KR: KEY Bit Mask */
#define IWDG_KR_KEY_OFS                     0U              /*!< IWDG KR: KEY Bit Offset */
#define IWDG_KR_KEY(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))   /*!< IWDG KR: KEY Bit Value */

/* ===== IWDG PR register definition ===== */
#define IWDG_PR_P_MASK                      BITS(0,2)       /*!< IWDG PR: P Bit Mask */
#define IWDG_PR_P_OFS                       0U              /*!< IWDG PR: P Bit Offset */
#define IWDG_PR_P(regval)                   (BITS(0,2) & ((uint32_t)(regval) << 0))    /*!< IWDG PR: P Bit Value */
#define IWDG_PR_P_DIVIDER_4                 IWDG_PR_P(0)    /*!< DIVIDER_4 */
#define IWDG_PR_P_DIVIDER_8                 IWDG_PR_P(1)    /*!< DIVIDER_8 */
#define IWDG_PR_P_DIVIDER_16                IWDG_PR_P(2)    /*!< DIVIDER_16 */
#define IWDG_PR_P_DIVIDER_32                IWDG_PR_P(3)    /*!< DIVIDER_32 */
#define IWDG_PR_P_DIVIDER_64                IWDG_PR_P(4)    /*!< DIVIDER_64 */
#define IWDG_PR_P_DIVIDER_128               IWDG_PR_P(5)    /*!< DIVIDER_128 */
#define IWDG_PR_P_DIVIDER_256               IWDG_PR_P(6)    /*!< DIVIDER_256 */
#define IWDG_PR_P_DIVIDER_512               IWDG_PR_P(7)    /*!< DIVIDER_512 */

/**
 * @brief  Check the IWDG prescaler divider parameter
 * @param  regval prescaler divider: IWDG_PR_P_DIVIDER_4 ~ IWDG_PR_P_DIVIDER_512
 */
#define IS_IWDG_PR_P(regval)                (((regval) == IWDG_PR_P_DIVIDER_4) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_8) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_16) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_32) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_64) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_128) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_256) || \
                                             ((regval) == IWDG_PR_P_DIVIDER_512))

/* ===== IWDG RLR register definition ===== */
#define IWDG_RLR_R_MASK                     BITS(0,31)      /*!< IWDG RLR: R Bit Mask */
#define IWDG_RLR_R_OFS                      0U              /*!< IWDG RLR: R Bit Offset */
#define IWDG_RLR_R(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))   /*!< IWDG RLR: R Bit Value */

/* ===== IWDG VER register definition ===== */
#define IWDG_VER_VERSION_NUM                BITS(0,31)      /*!< IWDG VER: VERSION Bit Mask */

/* ===== Control value ===== */
#define IWDG_WRITEACCESS_ENABLE             ((uint16_t)0x5555U)    /*!< IWDG KR: write access enable value */
#define IWDG_WRITEACCESS_DISABLE            ((uint16_t)0x0000U)    /*!< IWDG KR: write access disable value */
#define IWDG_KEY_RELOAD                     ((uint16_t)0xAAAAU)    /*!< IWDG KR: counter reload value */
#define IWDG_KEY_ENABLE                     ((uint16_t)0xCCCCU)    /*!< IWDG KR: counter enable value */

/* ===== Timeout value ===== */
#define IWDG_PSC_TIMEOUT                    ((uint32_t)0x000FFFFFU)    /*!< IWDG_PR write state flag timeout */
#define IWDG_RLD_TIMEOUT                    ((uint32_t)0x000FFFFFU)    /*!< IWDG_RLR write state flag timeout */

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Enable write access to the IWDG prescaler and reload registers
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_write_enable(IWDG_TypeDef *iwdg);

/**
 * @brief  Disable write access to the IWDG prescaler and reload registers
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_write_disable(IWDG_TypeDef *iwdg);

/**
 * @brief  Start the free watchdog timer counter
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_enable(IWDG_TypeDef *iwdg);

/**
 * @brief  Reload the counter of the IWDG
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 */
void iwdg_counter_reload(IWDG_TypeDef *iwdg);

/**
 * @brief  Configure the counter reload value and the prescaler divider
 * @param  iwdg pointer to the IWDG peripheral, e.g. IWDG0
 * @param  reload_value reload value of the counter, range [0x00000000, 0xFFFFFFFF]
 * @param  prescaler_div prescaler divider: IWDG_PR_P_DIVIDER_4 ~ IWDG_PR_P_DIVIDER_512
 * @return ErrStatus ERROR or SUCCESS
 */
ErrStatus iwdg_config(IWDG_TypeDef *iwdg, uint32_t reload_value, uint8_t prescaler_div);

#ifdef __cplusplus
}
#endif

#endif /* T0_IWDG_H */
