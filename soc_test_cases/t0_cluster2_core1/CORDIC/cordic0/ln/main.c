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
 * @brief CORDIC0 ln test case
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
#define CORDIC_ARRAY_SIZE 46U
/* Input scaling exponent. */
#define CORDIC_SCALE_FACTOR 1U
/* Maximum absolute error for the natural-logarithm comparison. */
#define CORDIC_DELTA_FLOAT (float)(1.0f / pow(2.0f, 18))

/* Float values from range [0.107, 1.0[ for Scale factor 1 */
static const float s_cordic_ref_values[CORDIC_ARRAY_SIZE] = {
    0.107f, 0.12f, 0.14f, 0.16f, 0.18f, 0.20f, 0.22f, 0.24f, 0.26f, 0.28f, 0.30f, 0.32f, 0.34f, 0.36f, 0.38f, 0.40f,
    0.42f,  0.44f, 0.46f, 0.48f, 0.50f, 0.52f, 0.54f, 0.56f, 0.58f, 0.60f, 0.62f, 0.64f, 0.66f, 0.68f, 0.70f, 0.72f,
    0.74f,  0.76f, 0.78f, 0.80f, 0.82f, 0.84f, 0.86f, 0.88f, 0.90f, 0.92f, 0.94f, 0.96f, 0.98f, 0.999f};
static float s_cordic_ref_values_scaled[CORDIC_ARRAY_SIZE];

/* Reference float scaled values converted in q1.31 format */
static q31_t s_cordic_ref_values_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Natural Logarithm values calculated by CORDIC in q1.31 format */
static q31_t s_cordic_calculated_natural_log_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated Natural Logarithm in float format */
static float s_cordic_calculated_natural_log_float[CORDIC_ARRAY_SIZE];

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
        s_cordic_calculated_natural_log_q1_31[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;

        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculate_complete = 1;
        }
    }
}


/**
 * @brief Run the CORDIC0 ln test case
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

    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        s_cordic_ref_values_scaled[i] = s_cordic_ref_values[i] / pow(2.0f, CORDIC_SCALE_FACTOR);
    }
    riscv_float_to_q31(s_cordic_ref_values_scaled, s_cordic_ref_values_q1_31, CORDIC_ARRAY_SIZE);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_LN;             /* Natural logarithm function. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER24); /* Iteration count selected for this test. */
    cordic_config.Scale = CORDIC_CSR_SCALE(1);               /* Scale setting 1. */
    /* One input word per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_ONE;
    cordic_config.NbRead = CORDIC_CSR_NRES_ONE;       /* One output word per calculation. */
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
    riscv_q31_to_float(s_cordic_calculated_natural_log_q1_31, s_cordic_calculated_natural_log_float, CORDIC_ARRAY_SIZE);

    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        // printf("%x\n", aCalculatedNaturalLog_q1_31[Index]);
        printf("%x,p=%0.6f\r\n", input_index, s_cordic_calculated_natural_log_float[input_index]);
    }

    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        /* Compute the Referential Natural Logarithm value with "logf" 'C' function */
        /* Instead of multiple CORDIC result by 2^(factor + 1), the 'logf' result is divided to simplify
       the check with residual error */
        float ref_log = logf(s_cordic_ref_values[i]) / pow(2.0f, CORDIC_SCALE_FACTOR + 1);

        if (cordic_check_residual_float_error(ref_log, s_cordic_calculated_natural_log_float[i], CORDIC_DELTA_FLOAT) ==
            RESET) {
            simulation_fail();
        }
    }
    simulation_pass();
    
    while (1) {
    }
}
