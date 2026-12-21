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

#ifndef T0_OPAMP_H
#define T0_OPAMP_H

/*!
 * @file     t0_opamp.h
 * @brief    This file contains all the function prototypes for the OPAMP firmware
 *
 * The OPAMP IP provides 2 operational amplifiers, each with CSR / OTR / HSOTR
 * registers. Modes : standalone, PGA (programmable gain), follower.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "t0.h"

/* ---------------------------------------------- Raw register access ---------------------------------------------- */
/*! Register address is : OPAMP_BASE + offset */
#define OPAMP_REG32(p, i)                       (*(volatile uint32_t *) ((p) + (i)))
#define OPAMP_REG(offset)                       OPAMP_REG32(OPAMP_BASE, offset)

/* register offset */
#define OPAMP1_CSR                              0x00    /*!< OPAMP 1 control/status register */
#define OPAMP1_OTR                              0x04    /*!< OPAMP 1 offset trimming register, normal power mode */
#define OPAMP1_HSOTR                            0x08    /*!< OPAMP 1 offset trimming register, high speed mode */
#define OPAMP_OR                                0x0C    /*!< OPAMP output routing register, read only */
#define OPAMP2_CSR                              0x10    /*!< OPAMP 2 control/status register */
#define OPAMP2_OTR                              0x14    /*!< OPAMP 2 offset trimming register, normal power mode */
#define OPAMP2_HSOTR                            0x18    /*!< OPAMP 2 offset trimming register, high speed mode */
#define OPAMP1_VP                               0x1C    /*!< OPAMP 1 positive input select register */

/* ===== Register field bit mask ===== */
/* ===== OPAMP CSR register definition ===== */
#define OPAMP_CSR_TRIMOFF                       BIT(31)         /*!< TRIMOFF : trimming off */
#define OPAMP_CSR_CALOUT                        BIT(30)         /*!< CALOUT : calibration output status flag */
#define OPAMP_CSR_TSTREF                        BIT(29)         /*!< TSTREF : test reference voltage enable */
#define OPAMP_CSR_USERTRIM                      BIT(18)         /*!< USERTRIM : user trimming mode enable */
#define OPAMP_CSR_PGA_GAIN                      BITS(14,17)     /*!< PGA_GAIN[17:14] : programmable gain setting */
#define OPAMP_CSR_CALSEL                        BITS(12,13)     /*!< CALSEL[13:12] : calibration input source select */
#define OPAMP_CSR_CALON                         BIT(11)         /*!< CALON : calibration mode enable */
#define OPAMP_CSR_OPAHSM                        BIT(8)          /*!< OPAHSM : high speed mode enable */
#define OPAMP_CSR_VM_SEL                        BITS(5,6)       /*!< VM_SEL[6:5] : inverting input source select */
#define OPAMP_CSR_VP_SEL                        BITS(2,3)       /*!< VP_SEL[3:2] : non-inverting input source select */
#define OPAMP_CSR_FORCE_VP                      BIT(1)          /*!< FORCE_VP : force internal reference on vp */
#define OPAMP_CSR_OPAEN                         BIT(0)          /*!< OPAEN : opamp enable */

/* ===== OPAMP OTR / HSOTR register definition ===== */
#define OPAMP_OTR_TRIMOFFSETP                   BITS(8,13)      /*!< TRIMOFFSETP[13:8] : offset trim for p mosfets */
#define OPAMP_OTR_TRIMOFFSETN                   BITS(0,5)       /*!< TRIMOFFSETN[5:0] : offset trim for n mosfets */

/* ===== OPAMP VP register definition ===== */
#define OPAMP_VP_SEL                            BIT(0)          /*!< SEL : positive input mux select */

/* ---------------------------------------------- Value definitions ---------------------------------------------- */
#define OPAMP_CH1                               0               /*!< OPAMP channel 1, registers CSR/OTR/HSOTR @ 0x00 */
#define OPAMP_CH2                               1               /*!< OPAMP channel 2, registers CSR/OTR/HSOTR @ 0x10 */

/* CSR.VM_SEL inverting input source select value */
#define OPAMP_VMSEL_STANDALONE                  0               /*!< VM_SEL : standalone mode, external vm pad */
#define OPAMP_VMSEL_PGA                         2               /*!< VM_SEL : PGA mode, internal feedback network */
#define OPAMP_VMSEL_FOLLOWER                    3               /*!< VM_SEL : follower mode, vm connected to output */

/**
 * @brief  Check the OPAMP channel id parameter
 */
#define IS_OPAMP_CHANNEL(CHANNEL)               (((CHANNEL) == OPAMP_CH1) || ((CHANNEL) == OPAMP_CH2))
#define IS_OPAMP_VMSEL(VMSEL)                   (((VMSEL) == OPAMP_VMSEL_STANDALONE) || \
                                                 ((VMSEL) == OPAMP_VMSEL_PGA) || ((VMSEL) == OPAMP_VMSEL_FOLLOWER))
#define IS_OPAMP_VPSEL(VPSEL)                   ((VPSEL) <= 0x3)
#define IS_OPAMP_GAIN(GAIN)                     ((GAIN) <= 0xF)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Config the opamp mode, inputs and programmable gain
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @param  vm_sel CSR.VM_SEL inverting input source select:
 *         OPAMP_VMSEL_STANDALONE, OPAMP_VMSEL_PGA or OPAMP_VMSEL_FOLLOWER
 * @param  vp_sel CSR.VP_SEL non-inverting input source select, range [0, 3]
 * @param  gain CSR.PGA_GAIN programmable gain setting, range [0, 15]
 */
void opamp_config(uint8_t opamp_id, uint8_t vm_sel, uint8_t vp_sel, uint8_t gain);

/**
 * @brief  Config the positive input mux of opamp 1
 * @param  sel OPAMP1_VP.SEL positive input select
 */
void opamp_set_vp_select(uint8_t sel);

/**
 * @brief  Enable the opamp, set CSR.OPAEN
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 */
void opamp_enable(uint8_t opamp_id);

/**
 * @brief  Disable the opamp, clear CSR.OPAEN
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 */
void opamp_disable(uint8_t opamp_id);

/**
 * @brief  Self calibration of the opamp: dichotomy sweep on the n and p mosfet offset
 *         trim fields, the trim result is stored in the OTR register with user trim mode enabled
 * @param  opamp_id opamp channel: OPAMP_CH1 or OPAMP_CH2
 * @return the final OTR register value, TRIMOFFSETP[13:8] and TRIMOFFSETN[5:0]
 */
uint32_t opamp_calibration_config(uint8_t opamp_id);

#ifdef __cplusplus
}
#endif

#endif /* T0_OPAMP_H */
