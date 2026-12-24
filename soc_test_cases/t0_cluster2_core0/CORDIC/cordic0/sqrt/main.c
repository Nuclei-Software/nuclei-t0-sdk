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
 * @brief CORDIC0 sqrt test case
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
#define CORDIC_ARRAY_SIZE 15U
/* Maximum residual error for square-root comparison. */
#define CORDIC_DELTA (int32_t)0x00001000

/* Initial Float values from range [0.027, 0.75[ for scale factor SCALE0 */
static float s_cordic_ref_arg_float[CORDIC_ARRAY_SIZE] = {0.027f, 0.078f, 0.131f, 0.183f, 0.235f,
                                                          0.287f, 0.339f, 0.391f, 0.443f, 0.495f,
                                                          0.547f, 0.599f, 0.651f, 0.703f, 0.749f};

/* Initial Float values converted to q1.31 format */
int32_t g_cordic_sqrt_arg_scale0_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated sqrt in q1.31 format */
q31_t g_cordic_calculated_sqrt[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated sqrt in float format with 'C' sqrt function */
static float s_cordic_ref_sqrt[CORDIC_ARRAY_SIZE];

/* Square-root reference results in Q1.31 format. */
static q31_t s_cordic_ref_sqrt_q1_31[CORDIC_ARRAY_SIZE];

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
        g_cordic_calculated_sqrt[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;

        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculate_complete = 1;
        }
    }
}


/**
 * @brief Run the CORDIC0 sqrt test case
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

    riscv_float_to_q31(s_cordic_ref_arg_float, g_cordic_sqrt_arg_scale0_q1_31, CORDIC_ARRAY_SIZE);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_SQRT;           /* Square root function. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER12); /* Iteration count selected for this test. */
    cordic_config.Scale = CORDIC_CSR_SCALE(0);               /* Scale setting 0. */
    /* One input word per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_ONE;
    cordic_config.NbRead = CORDIC_CSR_NRES_ONE;       /* One output word per calculation. */
    cordic_config.InSize = CORDIC_CSR_ARGSIZE_32BIT;  /* q1.31 format for input data */
    cordic_config.OutSize = CORDIC_CSR_RESSIZE_32BIT; /* q1.31 format for output data */

    cordic_intr_config(CORDIC0, ENABLE);

    cordic_init(CORDIC0, &cordic_config);
    /* Send inputs; collect results in the interrupt handler. */

    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        cordic_send_data(CORDIC0, g_cordic_sqrt_arg_scale0_q1_31[input_index]);

        delay_1ms(1);
    }

    /* Wait the end of CORDIC process */
    while (g_cordic_calculate_complete == 0) {
    }
    for (uint32_t index = 0; index < CORDIC_ARRAY_SIZE; index++) {
        s_cordic_ref_sqrt[index] = sqrt(s_cordic_ref_arg_float[index]);
    }

    /* Convert floating-point reference results to Q1.31. */
    riscv_float_to_q31(s_cordic_ref_sqrt, s_cordic_ref_sqrt_q1_31, CORDIC_ARRAY_SIZE);

    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        if (cordic_check_residual_float_error(g_cordic_calculated_sqrt[i], s_cordic_ref_sqrt_q1_31[i], CORDIC_DELTA) ==
            RESET) {
            simulation_fail();
        }
    }
    simulation_pass();
    
    while (1) {
    }
}
