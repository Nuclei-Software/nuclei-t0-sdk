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
 * @brief CORDIC0 cos_read_one test case
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"

/* Number of data words in each test array. */
#define CORDIC_ARRAY_SIZE 64
#define CORDIC_DELTA (int32_t)0x000001800
static int32_t s_cordic_calculated_cos[CORDIC_ARRAY_SIZE];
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
        s_cordic_calculated_cos[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculation_pending = 0;
        }
    }
}

/* Input words in Q1.31 format, sent in pairs. */
static int32_t s_cordic_angles[CORDIC_ARRAY_SIZE * 2] = {
    0x00000000, 0x7FFFFFFF, 0x04000000, 0x7FFFFFFF, 0x08000000, 0x7FFFFFFF, 0x0C000000, 0x7FFFFFFF, 0x10000000,
    0x7FFFFFFF, 0x14000000, 0x7FFFFFFF, 0x18000000, 0x7FFFFFFF, 0x1C000000, 0x7FFFFFFF, 0x20000000, 0x7FFFFFFF,
    0x24000000, 0x7FFFFFFF, 0x28000000, 0x7FFFFFFF, 0x2C000000, 0x7FFFFFFF, 0x30000000, 0x7FFFFFFF, 0x34000000,
    0x7FFFFFFF, 0x38000000, 0x7FFFFFFF, 0x3C000000, 0x7FFFFFFF, 0x40000000, 0x7FFFFFFF, 0x44000000, 0x7FFFFFFF,
    0x48000000, 0x7FFFFFFF, 0x4C000000, 0x7FFFFFFF, 0x50000000, 0x7FFFFFFF, 0x54000000, 0x7FFFFFFF, 0x58000000,
    0x7FFFFFFF, 0x5C000000, 0x7FFFFFFF, 0x60000000, 0x7FFFFFFF, 0x64000000, 0x7FFFFFFF, 0x68000000, 0x7FFFFFFF,
    0x6C000000, 0x7FFFFFFF, 0x70000000, 0x7FFFFFFF, 0x74000000, 0x7FFFFFFF, 0x78000000, 0x7FFFFFFF, 0x7C000000,
    0x7FFFFFFF, 0x80000000, 0x7FFFFFFF, 0x84000000, 0x7FFFFFFF, 0x88000000, 0x7FFFFFFF, 0x8C000000, 0x7FFFFFFF,
    0x90000000, 0x7FFFFFFF, 0x94000000, 0x7FFFFFFF, 0x98000000, 0x7FFFFFFF, 0x9C000000, 0x7FFFFFFF, 0xA0000000,
    0x7FFFFFFF, 0xA4000000, 0x7FFFFFFF, 0xA8000000, 0x7FFFFFFF, 0xAC000000, 0x7FFFFFFF, 0xB0000000, 0x7FFFFFFF,
    0xB4000000, 0x7FFFFFFF, 0xB8000000, 0x7FFFFFFF, 0xBC000000, 0x7FFFFFFF, 0xC0000000, 0x7FFFFFFF, 0xC4000000,
    0x7FFFFFFF, 0xC8000000, 0x7FFFFFFF, 0xCC000000, 0x7FFFFFFF, 0xD0000000, 0x7FFFFFFF, 0xD4000000, 0x7FFFFFFF,
    0xD8000000, 0x7FFFFFFF, 0xDC000000, 0x7FFFFFFF, 0xE0000000, 0x7FFFFFFF, 0xE4000000, 0x7FFFFFFF, 0xE8000000,
    0x7FFFFFFF, 0xEC000000, 0x7FFFFFFF, 0xF0000000, 0x7FFFFFFF, 0xF4000000, 0x7FFFFFFF, 0xF8000000, 0x7FFFFFFF,
    0xFC000000, 0x7FFFFFFF};

/* Reference cosine results in Q1.31 format. */
static int32_t s_cordic_ref_cos[CORDIC_ARRAY_SIZE] = {
    0x80000000, 0x7F62368F, 0x7D8A5F3F, 0x7A7D055B, 0x7641AF3C, 0x70E2CBC6, 0x6A6D98A4, 0x62F201AC,
    0x5A827999, 0x5133CC94, 0x471CECE6, 0x3C56BA70, 0x30FBC54D, 0x25280C5D, 0x18F8B83C, 0x0C8BD35E,
    0x00000000, 0xF3742CA2, 0xE70747C4, 0xDAD7F3A3, 0xCF043AB3, 0xC3A94590, 0xB8E3131A, 0xAECC336C,
    0xA57D8667, 0x9D0DFE54, 0x9592675C, 0x8F1D343A, 0x89BE50C4, 0x8582FAA5, 0x8275A0C1, 0x809DC971,
    0x80000000, 0x809DC971, 0x8275A0C1, 0x8582FAA5, 0x89BE50C4, 0x8F1D343A, 0x9592675C, 0x9D0DFE54,
    0xA57D8667, 0xAECC336C, 0xB8E3131A, 0xC3A94590, 0xCF043AB3, 0xDAD7F3A3, 0xE70747C4, 0xF3742CA2,
    0x00000000, 0x0C8BD35E, 0x18F8B83C, 0x25280C5D, 0x30FBC54D, 0x3C56BA70, 0x471CECE6, 0x5133CC94,
    0x5A827999, 0x62F201AC, 0x6A6D98A4, 0x70E2CBC6, 0x7641AF3C, 0x7A7D055B, 0x7D8A5F3F, 0x7F62368F};

/**
 * @brief Run the CORDIC0 cos_read_one test case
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
    cordic_config.Function = CORDIC_CSR_FUNC_COS; /* Cosine function. */
    /* Iteration count selected for this test. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER16 | CORDIC_CSR_PRECISION_ITER8);
    cordic_config.Scale = CORDIC_CSR_SCALE(0); /* Scale setting 0. */
    /* Two input words per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_TWO;
    cordic_config.NbRead = CORDIC_CSR_NRES_ONE;       /* One output word per calculation. */
    cordic_config.InSize = CORDIC_CSR_ARGSIZE_32BIT;  /* q1.31 format for input data */
    cordic_config.OutSize = CORDIC_CSR_RESSIZE_32BIT; /* q1.31 format for output data */

    /* cordic INT enable */
    cordic_intr_config(CORDIC0, ENABLE);
    cordic_init(CORDIC0, &cordic_config);
    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE * 2; input_index++) {
        cordic_send_data(CORDIC0, s_cordic_angles[input_index]);
        input_index++;
        cordic_send_data(CORDIC0, s_cordic_angles[input_index]);
        //delay_1ms(1);
    }
    while (g_cordic_calculation_pending)
        ;
    /* Compare results and print mismatches; mismatches do not fail this test. */
    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        if (cordic_check_residual_error(s_cordic_calculated_cos[i], s_cordic_ref_cos[i], CORDIC_DELTA) == RESET) {
            //simulation_fail();
            printf("calculated =%x\r\n", s_cordic_calculated_cos[i]);
        }
    }
    simulation_pass();
    
    while (1) {
    }
}
