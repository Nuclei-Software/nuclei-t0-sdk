/**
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
 * @file main.c
 * @brief CORDIC0 sin test case
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"

/* Number of data words in each test array. */
#define CORDIC_ARRAY_SIZE 64
#define CORDIC_DELTA (int32_t)0x000001800
static int32_t s_cordic_calculated_sin[CORDIC_ARRAY_SIZE];
uint32_t g_cordic_state = 0;
/** Cleared after all result words have been received. */
uint32_t g_cordic_calculation_pending = 1;
/** Index of the next result word received by the interrupt handler. */
uint32_t g_cordic_result_index = 0;

/**
 * @brief Handle CORDIC0 result-ready interrupt
 */
void CORDIC0_IRQHandler(void)
{
    if (cordic_get_intr_status(CORDIC0) == SET) {
        s_cordic_calculated_sin[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculation_pending = 0;
        }
    }
}

/* Input words in Q1.31 format, sent in pairs. */
static int32_t s_cordic_angles[CORDIC_ARRAY_SIZE] = {
    0x00000000, 0x04000000, 0x08000000, 0x0C000000, 0x10000000, 0x14000000, 0x18000000, 0x1C000000,
    0x20000000, 0x24000000, 0x28000000, 0x2C000000, 0x30000000, 0x34000000, 0x38000000, 0x3C000000,
    0x40000000, 0x44000000, 0x48000000, 0x4C000000, 0x50000000, 0x54000000, 0x58000000, 0x5C000000,
    0x60000000, 0x64000000, 0x68000000, 0x6C000000, 0x70000000, 0x74000000, 0x78000000, 0x7C000000,

    0x0C000000, 0x08000000, 0x04000000, 0x00000000, 0x1C000000, 0x18000000, 0x14000000, 0x10000000,
    0x2C000000, 0x28000000, 0x24000000, 0x20000000, 0x3C000000, 0x38000000, 0x34000000, 0x30000000,
    0x4C000000, 0x48000000, 0x44000000, 0x40000000, 0x5C000000, 0x58000000, 0x54000000, 0x50000000,
    0x6C000000, 0x68000000, 0x64000000, 0x60000000, 0x7C000000, 0x78000000, 0x74000000, 0x70000000};

/* Array of reference sines in Q1.31 format */
static int32_t s_cordic_ref_sin[CORDIC_ARRAY_SIZE] = {
    0x00000200, 0x04000100, 0x02575000, 0x0BC4F800, 0x07A75A00, 0x127A4200, 0x0F8E5200, 0x1747FA00,
    0x1974AF00, 0x1974B300, 0x2495AD00, 0x1871F000, 0x300AAE00, 0x13E64800, 0x3AD8DB00, 0x0BB49600,
    0x44000300, 0x00000000, 0x4A8A2600, 0xF12C5300, 0x4D9B1600, 0XDFDACA00, 0x4C7EC300, 0xCCE33400,
    0x46B5EE00, 0xB94A0E0D, 0x3C006700, 0xA6338900, 0x2C642800, 0x94D47F00, 0x1830F100, 0x8661F500,

    0x02527D00, 0x07A7D400, 0x00000000, 0x00000000, 0x0F39B200, 0x128D6600, 0x078AD500, 0x0E1C5800,
    0x2346E000, 0x12DB1800, 0x18BC8400, 0x144CED00, 0x37BAF700, 0x057D2C00, 0x2DEEE600, 0X0DEEFE00,
    0x44E65600, 0xEB197600, 0x3FB11B00, 0xF9BA1500, 0x44066600, 0xC82C5E00, 0x468DBE00, 0xDA49CD00,
    0x31067400, 0xA447BD00, 0x3CE6D100, 0xB5CA8200, 0x0BC31600, 0x8893EF00, 0x20830600, 0x94D2A100};

/**
 * @brief Run the CORDIC0 sin test case
 */
void main(void)
{
#ifdef MISC_HAS_CORDIC0_HAS_CLK
    cordic0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_CORDIC0_RST
    cordic0_set_rst(DISABLE);
    cordic0_set_rst(ENABLE);
#endif
    __enable_irq();
    ECLIC_Register_IRQ(CORDIC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, CORDIC0_IRQHandler);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_SIN; /* Sine function. */
    /* Iteration count selected for this test. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER16 | CORDIC_CSR_PRECISION_ITER8);
    cordic_config.Scale = CORDIC_CSR_SCALE(0); /* Scale setting 0. */
    /* Two input words per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_TWO;
    cordic_config.NbRead = CORDIC_CSR_NRES_TWO;       /* Two output words per calculation. */
    cordic_config.InSize = CORDIC_CSR_ARGSIZE_32BIT;  /* q1.31 format for input data */
    cordic_config.OutSize = CORDIC_CSR_RESSIZE_32BIT; /* q1.31 format for output data */

    /* cordic INT enable */
    cordic_intr_config(CORDIC0, ENABLE);
    cordic_init(CORDIC0, &cordic_config);
    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        cordic_send_data(CORDIC0, s_cordic_angles[input_index]);
        input_index++;
        cordic_send_data(CORDIC0, s_cordic_angles[input_index]);
        delay_1ms(1);
    }
    while (g_cordic_calculation_pending)
        ;
    /* Compare CORDIC results to the reference values */
    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        if (cordic_check_residual_error(s_cordic_calculated_sin[i], s_cordic_ref_sin[i], CORDIC_DELTA) == RESET) {
            simulation_fail();
        }
    }
    simulation_pass();
    
    while (1) {
    }
}
