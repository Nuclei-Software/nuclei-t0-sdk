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

#ifndef T0_DAC_H
#define T0_DAC_H

/*!
 * @file     t0_dac.h
 * @brief    This file contains all the function prototypes for the DAC firmware
 *
 * The DAC IP is derived from the STM32 DAC (2 channels, one control register).
 * One dual channel register set : CR, SWTRGR, DHR (holding) and DOR (output).
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

/* ---------------------------------------------- raw register access ---------------------------------------------- */
/*! Register address is : DAC_BASE + offset */
#define DAC_REG32(p, i)         (*(volatile uint32_t *) ((p) + (i)))
#define DAC_REG(offset)         DAC_REG32(DAC_BASE, offset)

/* register offset */
#define ADDR_DAC_CR             0x000               /*!< DAC control register, ch1 in [14:0], ch2 in [30:16] */
#define ADDR_DAC_SWTRGR         0x004               /*!< DAC software trigger register */
#define ADDR_DAC_DHR12R1        0x008               /*!< DAC channel 1 12-bit right aligned data holding register */
#define ADDR_DAC_DHR12L1        0x00C               /*!< DAC channel 1 12-bit left aligned data holding register */
#define ADDR_DAC_DHR8R1         0x010               /*!< DAC channel 1 8-bit right aligned data holding register */
#define ADDR_DAC_DHR12R2        0x014               /*!< DAC channel 2 12-bit right aligned data holding register */
#define ADDR_DAC_DHR12L2        0x018               /*!< DAC channel 2 12-bit left aligned data holding register */
#define ADDR_DAC_DHR8R2         0x01C               /*!< DAC channel 2 8-bit right aligned data holding register */
#define ADDR_DAC_DHR12RD        0x020               /*!< DAC dual channel 12-bit right aligned data holding register */
#define ADDR_DAC_DHR12LD        0x024               /*!< DAC dual channel 12-bit left aligned data holding register */
#define ADDR_DAC_DHR8RD         0x028               /*!< DAC dual channel 8-bit right aligned data holding register */
#define ADDR_DAC_DOR1           0x02C               /*!< DAC channel 1 data output register */
#define ADDR_DAC_DOR2           0x030               /*!< DAC channel 2 data output register */
#define ADDR_DAC_SR             0x034               /*!< DAC status register */
#define ADDR_DAC_CCR            0x038               /*!< DAC calibration control register */
#define ADDR_DAC_MCR            0x03C               /*!< DAC mode control register */

/* ------------------------------------------- register field bit offset ------------------------------------------- */
/* CR register field offset, channel 1 */
#define DAC_CR_EN1_POS          0                   /*!< EN1 : channel 1 enable */
#define DAC_CR_TEN1_POS         1                   /*!< TEN1 : channel 1 trigger enable */
#define DAC_CR_TSEL1_POS        2                   /*!< TSEL1[5:2] : channel 1 trigger select */
#define DAC_CR_WAVE1_POS        6                   /*!< WAVE1[7:6] : channel 1 wave generation mode */
#define DAC_CR_MAMP1_POS        8                   /*!< MAMP1[11:8] : channel 1 wave amplitude */
#define DAC_CR_DMAEN1_POS       12                  /*!< DMAEN1 : channel 1 dma enable */
#define DAC_CR_DMAUDRIE1_POS    13                  /*!< DMAUDRIE1 : channel 1 dma underrun interrupt enable */
#define DAC_CR_CEN1_POS         14                  /*!< CEN1 : channel 1 calibration enable */
/* CR register field offset, channel 2 */
#define DAC_CR_EN2_POS          16                  /*!< EN2 : channel 2 enable */
#define DAC_CR_TEN2_POS         17                  /*!< TEN2 : channel 2 trigger enable */
#define DAC_CR_TSEL2_POS        18                  /*!< TSEL2[21:18] : channel 2 trigger select */
#define DAC_CR_WAVE2_POS        22                  /*!< WAVE2[23:22] : channel 2 wave generation mode */
#define DAC_CR_MAMP2_POS        24                  /*!< MAMP2[27:24] : channel 2 wave amplitude */
#define DAC_CR_DMAEN2_POS       28                  /*!< DMAEN2 : channel 2 dma enable */
#define DAC_CR_DMAUDRIE2_POS    29                  /*!< DMAUDRIE2 : channel 2 dma underrun interrupt enable */
#define DAC_CR_CEN2_POS         30                  /*!< CEN2 : channel 2 calibration enable */

/* SWTRGR register field offset */
#define DAC_SWTRGR_SWTRIG1_POS  0                   /*!< SWTRIG1 : channel 1 software trigger */
#define DAC_SWTRGR_SWTRIG2_POS  1                   /*!< SWTRIG2 : channel 2 software trigger */

/* DHR register field offset (common) */
#define DAC_DACC1DHR_0_POS      0                   /*!< DACC1DHR bit 0 */
#define DAC_DACC1DHR_4_POS      4                   /*!< DACC1DHR bit 4 */
#define DAC_DHR8RD_C1_POS       0                   /*!< DHR8RD channel 1 [7:0] */
#define DAC_DHR8RD_C2_POS       8                   /*!< DHR8RD channel 2 [15:8] */
#define DAC_DHR12LD_C1_POS      4                   /*!< DHR12LD channel 1 [15:4] */
#define DAC_DHR12LD_C2_POS      20                  /*!< DHR12LD channel 2 [31:20] */
#define DAC_DHR12RD_C1_POS      0                   /*!< DHR12RD channel 1 [11:0] */
#define DAC_DHR12RD_C2_POS      16                  /*!< DHR12RD channel 2 [27:16] */
#define DAC_SFT_TRIG_CH1_POS    0                   /*!< software trigger channel 1 value */
#define DAC_SFT_TRIG_CH2_POS    1                   /*!< software trigger channel 2 value */

/* ------------------------------ legacy aliases (kept for compatibility, deprecated) ------------------------------ */
#define EN1             DAC_CR_EN1_POS
#define TEN1            DAC_CR_TEN1_POS
#define TSEL1           DAC_CR_TSEL1_POS
#define WAVE1           DAC_CR_WAVE1_POS
#define MAMP1           DAC_CR_MAMP1_POS
#define DMAEN1          DAC_CR_DMAEN1_POS
#define DMAUDRIE1       DAC_CR_DMAUDRIE1_POS
#define CEN1            DAC_CR_CEN1_POS
#define EN2             DAC_CR_EN2_POS
#define TEN2            DAC_CR_TEN2_POS
#define TSEL2           DAC_CR_TSEL2_POS
#define WAVE2           DAC_CR_WAVE2_POS
#define MAMP2           DAC_CR_MAMP2_POS
#define DMAEN2          DAC_CR_DMAEN2_POS
#define DMAUDRIE2       DAC_CR_DMAUDRIE2_POS
#define CEN2            DAC_CR_CEN2_POS
#define SWTRIG1         DAC_SWTRGR_SWTRIG1_POS
#define SWTRIG2         DAC_SWTRGR_SWTRIG2_POS
#define DACC1DHR_0      DAC_DACC1DHR_0_POS
#define DACC1DHR_4      DAC_DACC1DHR_4_POS
#define DHR8RD_C1       DAC_DHR8RD_C1_POS
#define DHR8RD_C2       DAC_DHR8RD_C2_POS
#define DHR12LD_C1      DAC_DHR12LD_C1_POS
#define DHR12LD_C2      DAC_DHR12LD_C2_POS
#define DHR12RD_C1      DAC_DHR12RD_C1_POS
#define DHR12RD_C2      DAC_DHR12RD_C2_POS
#define SFT_TRIG_CH1    DAC_SFT_TRIG_CH1_POS
#define SFT_TRIG_CH2    DAC_SFT_TRIG_CH2_POS

/* -------------------------------------------- register field bit mask -------------------------------------------- */
/* ===== DAC CR register definition, channel 1 ===== */
#define DAC_CR_EN1              BIT(0)              /*!< EN1 : channel 1 enable */
#define DAC_CR_TEN1             BIT(1)              /*!< TEN1 : channel 1 trigger enable */
#define DAC_CR_TSEL1            BITS(2,5)           /*!< TSEL1[5:2] : channel 1 trigger select */
#define DAC_CR_WAVE1            BITS(6,7)           /*!< WAVE1[7:6] : channel 1 wave generation mode */
#define DAC_CR_MAMP1            BITS(8,11)          /*!< MAMP1[11:8] : channel 1 wave amplitude */
#define DAC_CR_DMAEN1           BIT(12)             /*!< DMAEN1 : channel 1 dma enable */
#define DAC_CR_DMAUDRIE1        BIT(13)             /*!< DMAUDRIE1 : channel 1 dma underrun interrupt enable */
#define DAC_CR_CEN1             BIT(14)             /*!< CEN1 : channel 1 calibration (sample&hold) enable */

/* ===== DAC CR register definition, channel 2 ===== */
#define DAC_CR_EN2              BIT(16)             /*!< EN2 : channel 2 enable */
#define DAC_CR_TEN2             BIT(17)             /*!< TEN2 : channel 2 trigger enable */
#define DAC_CR_TSEL2            BITS(18,21)         /*!< TSEL2[21:18] : channel 2 trigger select */
#define DAC_CR_WAVE2            BITS(22,23)         /*!< WAVE2[23:22] : channel 2 wave generation mode */
#define DAC_CR_MAMP2            BITS(24,27)         /*!< MAMP2[27:24] : channel 2 wave amplitude */
#define DAC_CR_DMAEN2           BIT(28)             /*!< DMAEN2 : channel 2 dma enable */
#define DAC_CR_DMAUDRIE2        BIT(29)             /*!< DMAUDRIE2 : channel 2 dma underrun interrupt enable */
#define DAC_CR_CEN2             BIT(30)             /*!< CEN2 : channel 2 calibration (sample&hold) enable */

/* ===== DAC SWTRGR register definition ===== */
#define DAC_SWTRGR_SWTRIG1      BIT(0)              /*!< SWTRIG1 : channel 1 software trigger */
#define DAC_SWTRGR_SWTRIG2      BIT(1)              /*!< SWTRIG2 : channel 2 software trigger */

/* ===== DAC DHR dual register definition ===== */
#define DAC_DHR12RD_DACC1DHR    BITS(0,11)          /*!< DACC1DHR[11:0] : channel 1 data, right aligned */
#define DAC_DHR12RD_DACC2DHR    BITS(16,27)         /*!< DACC2DHR[27:16] : channel 2 data, right aligned */
#define DAC_DHR12LD_DACC1DHR    BITS(4,15)          /*!< DACC1DHR[15:4] : channel 1 data, left aligned */
#define DAC_DHR12LD_DACC2DHR    BITS(20,31)         /*!< DACC2DHR[31:20] : channel 2 data, left aligned */
#define DAC_DHR8RD_DACC1DHR     BITS(0,7)           /*!< DACC1DHR[7:0] : channel 1 data */
#define DAC_DHR8RD_DACC2DHR     BITS(8,15)          /*!< DACC2DHR[15:8] : channel 2 data */

/* ===== DAC SR register definition ===== */
#define DAC_SR_DMAUDR1          BIT(15)             /*!< DMAUDR1 : channel 1 dma underrun flag */
#define DAC_SR_DMAUDR2          BIT(31)             /*!< DMAUDR2 : channel 2 dma underrun flag */

/* ===== DAC CCR register definition ===== */
#define DAC_CCR_OTRIM1          BITS(4,8)           /*!< OTRIM1[8:4] : channel 1 offset trim */
#define DAC_CCR_OTRIM2          BITS(16,20)         /*!< OTRIM2[20:16] : channel 2 offset trim */

/* ===== DAC MCR register definition ===== */
#define DAC_MCR_MODE1           BITS(0,1)           /*!< MODE1[1:0] : channel 1 output mode */
#define DAC_MCR_MODE2           BITS(16,17)         /*!< MODE2[17:16] : channel 2 output mode */

/* ----------------------------------------------- value definitions ----------------------------------------------- */
#define DAC_CH1                 0                   /*!< DAC channel 1 */
#define DAC_CH2                 1                   /*!< DAC channel 2 */

/* CR.TSEL trigger source select value */
#define DAC_TIM1_TRGO               0x000
#define DAC_TIM2_TRGO               0x001
#define DAC_TIM4_TRGO               0x002
#define DAC_TIM5_TRGO               0x003
#define DAC_TIM6_TRGO               0x004
#define DAC_TIM7_TRGO               0x005
#define DAC_TIM8_TRGO               0x006
#define DAC_TIM15_TRGO              0x007
#define DAC_HRTIME1_DACTRG1         0x008
#define DAC_HRTIME1_DACTRG2         0x009
#define DAC_LPTIM1_OUT              0x00A
#define DAC_LPTIM2_OUT              0x00B
#define DAC_EXTI9                   0x00C
#define DAC_SWTRIG                  0x00D

/* DHR data format */
#define DAC_B8R                 0                   /*!< dual 8 bit right aligned */
#define DAC_B12L                1                   /*!< dual 12 bit left aligned */
#define DAC_B12R                2                   /*!< dual 12 bit right aligned */

#define DAC_HARD_TRG                0
#define DAC_SFT_TRG                 1

/* CR.WAVE wave generation mode */
#define DAC_WAVE_ENABLE             1
#define DAC_WAVE_DISABLE            0

#define DAC_NO_WAVE             0                   /*!< CR.WAVE : no wave generation */
#define DAC_NOISE_WAVE          1                   /*!< CR.WAVE : noise wave generation */
#define DAC_TRIANGLE_WAVE       2                   /*!< CR.WAVE : triangle wave generation */

/* ------------------------------ legacy aliases (kept for compatibility, deprecated) ------------------------------ */
#define TIM1_TRGO               DAC_TIM1_TRGO
#define TIM2_TRGO               DAC_TIM2_TRGO
#define TIM4_TRGO               DAC_TIM4_TRGO
#define TIM5_TRGO               DAC_TIM5_TRGO
#define TIM6_TRGO               DAC_TIM6_TRGO
#define TIM7_TRGO               DAC_TIM7_TRGO
#define TIM8_TRGO               DAC_TIM8_TRGO
#define TIM15_TRGO              DAC_TIM15_TRGO
#define HRTIME1_DACTRG1         DAC_HRTIME1_DACTRG1
#define HRTIME1_DACTRG2         DAC_HRTIME1_DACTRG2
#define LPTIM1_OUT              DAC_LPTIM1_OUT
#define LPTIM2_OUT              DAC_LPTIM2_OUT
#define EXTI9                   DAC_EXTI9
#define SWTRIG                  DAC_SWTRIG
#define B8R                     DAC_B8R
#define B12L                    DAC_B12L
#define B12R                    DAC_B12R
#define HARD_TRG                DAC_HARD_TRG
#define SFT_TRG                 DAC_SFT_TRG
#define WAVE_ENABLE             DAC_WAVE_ENABLE
#define WAVE_DISABLE            DAC_WAVE_DISABLE
#define NO_WAVE                 DAC_NO_WAVE
#define NOISE_WAVE              DAC_NOISE_WAVE
#define TRIANGLE_WAVE           DAC_TRIANGLE_WAVE

#define DAC_SUCCESS             0

/**
 * @brief  Check the DAC channel id parameter
 */
#define IS_DAC_CHANNEL(CHANNEL)                 (((CHANNEL) == DAC_CH1) || ((CHANNEL) == DAC_CH2))
#define IS_DAC_DATAFORMAT(FORMAT)               (((FORMAT) == DAC_B8R) || ((FORMAT) == DAC_B12L) || \
                                                 ((FORMAT) == DAC_B12R))
#define IS_DAC_TRIGGER_SOURCE(SRC)              ((SRC) <= DAC_SWTRIG)
#define IS_DAC_WAVE_TYPE(TYPE)                  ((TYPE) <= DAC_TRIANGLE_WAVE)
#define IS_DAC_MAMP(MAMP)                       ((MAMP) <= 0xF)
#define IS_DAC_MODE(MODE)                       ((MODE) <= 0x3)

/* ---------------------------------------------- Exported functions ---------------------------------------------- */

/**
 * @brief  Load the dual channel data to the DHR register selected by the data format
 * @param  dataformat DHR register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @param  ch1_data channel 1 data, 12 bit valid
 * @param  ch2_data channel 2 data, 12 bit valid
 */
void dac_load_channel_data(uint8_t dataformat, uint32_t ch1_data, uint32_t ch2_data);

/**
 * @brief  Configure the trigger source of both channels
 * @param  trigger_source trigger source id: DAC_TIM1_TRGO ~ DAC_SWTRIG
 */
void dac_set_trigger_source(uint8_t trigger_source);

/**
 * @brief  Enable both DAC channels
 */
void dac_channel_enable(void);

/**
 * @brief  Software trigger both channels
 */
void dac_software_trigger(void);

/**
 * @brief  Configure the same wave generation on both channels
 * @param  wave_en DAC_WAVE_DISABLE or DAC_WAVE_ENABLE
 * @param  wave_type DAC_NO_WAVE, DAC_NOISE_WAVE or DAC_TRIANGLE_WAVE
 * @param  set_mamp wave amplitude select, 4 bit valid
 */
void dac_set_wave(uint8_t wave_en, uint8_t wave_type, uint8_t set_mamp);

/**
 * @brief  Configure the wave generation of one channel
 * @param  channel_id DAC channel: DAC_CH1 or DAC_CH2
 * @param  wave_type DAC_NO_WAVE, DAC_NOISE_WAVE or DAC_TRIANGLE_WAVE
 * @param  set_mamp wave amplitude select, 4 bit valid
 */
void dac_config_wave(uint8_t channel_id, uint8_t wave_type, uint8_t set_mamp);

/**
 * @brief  Configure the output mode of both channels
 * @param  mode_ch1 channel 1 mode, 2 bit valid, bit1 set means buffer mode
 * @param  mode_ch2 channel 2 mode, 2 bit valid, bit1 set means buffer mode
 */
void dac_config_mode(uint8_t mode_ch1, uint8_t mode_ch2);

/**
 * @brief  Enable the DMA request of both channels
 */
void dac_dma_enable(void);

/**
 * @brief  Read the channel output data register
 * @param  channel_id DAC channel: DAC_CH1 or DAC_CH2
 * @return value of the DOR register of the selected channel
 */
uint32_t dac_read_data(uint8_t channel_id);

/**
 * @brief  Triangle wave reference model of channel 1: the expect DOR1 value is the dhr
 *         base data plus the hardware triangle counter
 * @param  din the loaded dhr base data of channel 1
 * @param  dataformat dhr register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @return the expect DOR1 value of the next conversion
 */
int dac_triangle_cnt1(uint32_t din, uint8_t dataformat);

/**
 * @brief  Triangle wave reference model of channel 2: the expect DOR2 value is the dhr
 *         base data plus the hardware triangle counter
 * @param  din the loaded dhr base data of channel 2
 * @param  dataformat dhr register format: DAC_B8R, DAC_B12L or DAC_B12R
 * @return the expect DOR2 value of the next conversion
 */
int dac_triangle_cnt2(uint32_t din, uint8_t dataformat);

/**
 * @brief  Clear all DAC registers
 */
void dac_clear_regs(void);

#ifdef __cplusplus
}
#endif

#endif /* T0_DAC_H */
