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
 * @brief CORDIC0 hcos test case
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"
#include <math.h>
#include <limits.h>
#include <stdint.h>

#include "dsp/support_functions.h"
#include "dsp/fast_math_functions.h"

/* Number of data words in each test array. */
#define CORDIC_ARRAY_SIZE 23U
/* Q1.31 residual-error threshold. */
#define CORDIC_DELTA (int32_t)0x00002000

/* Initial Float values from -0.559 to 0.559 */
static const float s_cordic_ref_values[CORDIC_ARRAY_SIZE] = {
    -0.559f, -0.5f, -0.45f, -0.4f, -0.35f, -0.3f, -0.25f, -0.2f, -0.15f, -0.1f, -0.05f, 0.0f,
    0.05f,   0.1f,  0.15f,  0.2f,  0.25f,  0.3f,  0.35f,  0.4f,  0.45f,  0.5f,  0.559f};

/* Reference float values converted in q1.31 format */
static q31_t s_cordic_ref_values_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* CosH & SinH values calculated by CORDIC in q1.31 format */
static q31_t s_cordic_calculated_values_q1_31[2 * CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated CosH & SinH in float format */
static float s_cordic_calculated_values_float[2 * CORDIC_ARRAY_SIZE];

uint32_t g_cordic_state = 0;
/** Set after all result words have been received. */
uint32_t g_cordic_calculate_complete = 0;
/** Index of the next result word received by the interrupt handler. */
uint32_t g_cordic_result_index = 0;

/**
 * @brief Handle CORDIC0 result-ready interrupt
 */
void CORDIC0_IRQHandler(void)
{
    if (cordic_get_intr_status(CORDIC0) == SET) {
        s_cordic_calculated_values_q1_31[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        s_cordic_calculated_values_q1_31[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        if (g_cordic_result_index == CORDIC_ARRAY_SIZE * 2) {
            g_cordic_calculate_complete = 1;
        }
    }
}


/**
 * @brief Run the CORDIC0 hcos test case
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

    /* Convert initial float values to q1.31 format */
    riscv_float_to_q31(s_cordic_ref_values, s_cordic_ref_values_q1_31, CORDIC_ARRAY_SIZE);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_COSH;           /* Hyperbolic cosine function. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER24); /* Iteration count selected for this test. */
    cordic_config.Scale = CORDIC_CSR_SCALE(1);               /* Scale setting 1. */
    /* One input word per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_ONE;
    cordic_config.NbRead = CORDIC_CSR_NRES_TWO;       /* Two output words per calculation. */
    cordic_config.InSize = CORDIC_CSR_ARGSIZE_32BIT;  /* q1.31 format for input data */
    cordic_config.OutSize = CORDIC_CSR_RESSIZE_32BIT; /* q1.31 format for output data */

    cordic_intr_config(CORDIC0, ENABLE);

    cordic_init(CORDIC0, &cordic_config);
    /* Send inputs; collect results in the interrupt handler. */

    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        cordic_send_data(CORDIC0, s_cordic_ref_values_q1_31[input_index]);

        delay_1ms(1);
    }

    /* Wait the end of CORDIC process */
    while (g_cordic_calculate_complete == 0) {
    }

    /* Convert Q1.31 results to floating-point format. */
    riscv_q31_to_float(s_cordic_calculated_values_q1_31, s_cordic_calculated_values_float, 2 * CORDIC_ARRAY_SIZE);

    /* Compare CORDIC results with the reference values. */
    float *results = s_cordic_calculated_values_float;
    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        /* Compute the Referential Exponential value with "Expf" 'C' function */
        float ref_exp = expf(s_cordic_ref_values[i] * 2.0f);

        /* Compute the CORDIC Exponential value with the sum of hyperbolic cosine & hyperbolic sine */
        float calculated_cosh = *results;
        results++;
        float calculated_sinh = *results;
        results++;
        float cordic_exp = 2.0f * (calculated_cosh + calculated_sinh);

        /* Check the result */
        if (cordic_check_residual_float_error(ref_exp, cordic_exp, 0.00001f) == RESET) {
            simulation_fail();
        }
    }

    simulation_pass();
    
    while (1) {
    }
}
