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
 * @brief CORDIC0 arctnh test case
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
/* Maximum absolute error for inverse hyperbolic tangent comparison. */
#define CORDIC_DELTA_FLOAT (float)(1.0f / pow(2.0f, 10))

/* Scaled inputs; reconstruct reference inputs by multiplying by two. */
static float s_cordic_ref_x_float[CORDIC_ARRAY_SIZE] = {-0.403f, -0.35f, -0.3f, -0.25f, -0.2f, -0.15f, -0.1f, -0.05f,
                                                        0.0f,    0.05f,  0.1f,  0.15f,  0.2f,  0.25f,  0.403f};
/* x values in q1.31 format */
int32_t g_cordic_arctanh_arg_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Inverse hyperbolic tangent results in Q1.31 format. */
q31_t g_cordic_calculated_arctanh[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Reference results calculated by the C math library. */
static float s_cordic_ref_arctanh[CORDIC_ARRAY_SIZE];

/* Reference results in Q1.31 format. */
static q31_t s_cordic_ref_arctanh_q1_31[CORDIC_ARRAY_SIZE];

static float s_cordic_calculated_arctanh_float[CORDIC_ARRAY_SIZE];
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
        g_cordic_calculated_arctanh[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;

        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculate_complete = 1;
        }
    }
}


/**
 * @brief Run the CORDIC0 arctnh test case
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

    riscv_float_to_q31(s_cordic_ref_x_float, g_cordic_arctanh_arg_q1_31, CORDIC_ARRAY_SIZE);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_ATANH;          /* Inverse hyperbolic tangent function. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER12); /* Iteration count selected for this test. */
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
        cordic_send_data(CORDIC0, g_cordic_arctanh_arg_q1_31[input_index]);

        delay_1ms(1);
    }

    /* Wait the end of CORDIC process */
    while (g_cordic_calculate_complete == 0) {
    }

    for (uint32_t index = 0; index < CORDIC_ARRAY_SIZE; index++) {
        float x; /* Original input before scaling */
        float atanh_val;

        /* Reconstruct original x: x = (x·2⁻¹) * 2¹ = aRefX_float[index] * 2.0f */
        x = s_cordic_ref_x_float[index] * 2.0f;
        atanh_val = atanhf(x); /* atanh(x) */

        /* Apply output scaling: 2⁻¹·atanh(x) */
        s_cordic_ref_arctanh[index] = atanh_val * 0.5f;
    }

    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        // printf("%x\n", aCalculatedNaturalLog_q1_31[Index]);
        printf("%x,p0=%0.6f\r\n", input_index, s_cordic_ref_arctanh[input_index]);
    }
    /* Convert Q1.31 results to floating-point format. */
    riscv_q31_to_float(g_cordic_calculated_arctanh, s_cordic_calculated_arctanh_float, CORDIC_ARRAY_SIZE);

    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        // printf("%x\n", aCalculatedNaturalLog_q1_31[Index]);
        printf("%x,p=%0.6f\r\n", input_index, s_cordic_calculated_arctanh_float[input_index]);
    }
    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i++) {
        if (cordic_check_residual_float_error(s_cordic_calculated_arctanh_float[i], s_cordic_ref_arctanh[i],
                                       CORDIC_DELTA_FLOAT) == RESET) {
            simulation_fail();
        }
    }

    simulation_pass();
    
    while (1) {
    }
}
