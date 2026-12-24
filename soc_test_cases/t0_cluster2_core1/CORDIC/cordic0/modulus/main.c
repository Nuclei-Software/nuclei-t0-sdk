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
 * @brief CORDIC0 modulus test case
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
#define CORDIC_ARRAY_SIZE 48
#define CORDIC_NUM_CALCULATIONS (CORDIC_ARRAY_SIZE / 2)
#define CORDIC_DELTA (int32_t)0x000001800

#define CORDIC_DELTA_FLOAT (float)(1.0f / pow(2.0f, 15))

uint32_t g_cordic_state = 0;
/** Set after all result words have been received. */
uint32_t g_cordic_calculate_complete = 0;
/** Index of the next result word received by the interrupt handler. */
uint32_t g_cordic_result_index = 0;
/* Reference float values converted in q1.31 format */
static q31_t s_cordic_ref_values_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Phase & Modulus values calculated by CORDIC in q1.31 format */
static q31_t s_cordic_calculated_modulus_phase_q1_31[CORDIC_ARRAY_SIZE] NOCACHE_RAM_SECTION;

/* Array of calculated Phase & Modulus in float format */
static float s_cordic_calculated_modulus_phase_float[CORDIC_ARRAY_SIZE];

static const float s_cordic_ref_vector_float[CORDIC_ARRAY_SIZE] = {
    /* Reference positions on the Trigonometric circle. For each vector(x,y), the modulus is 1.0f */
    1.0f, 0.0f,               /* (1, 0) => Phase = 0 deg */
    0.8660254f, 0.5f,         /* (sqrt(3)/2, 0.5f) => Phase = 30 deg */
    0.7071067f, 0.7071067f,   /* (sqrt(2)/2, sqrt(2)/2 => Phase = 45 deg */
    0.5f, 0.8660254f,         /* (0.5f, sqrt(3)/2) => Phase = 60 deg */
    0.0f, 1.0f,               /* (0, 1) => Phase = 90 deg */
    -0.5f, 0.8660254f,        /* (-0.5f, sqrt(3)/2) => Phase = 120 deg */
    -0.7071067f, 0.7071067f,  /* (-sqrt(2)/2, sqrt(2)/2) => Phase = 135 deg */
    -0.8660254f, 0.5f,        /* (-sqrt(3)/2, 0.5f) => Phase = 150 deg */
    -1.0f, 0.0f,              /* (-1, 0) => Phase = 180 deg */
    -0.8660254f, -0.5f,       /* (-sqrt(3)/2, -0.5f) => Phase = 210 deg */
    -0.7071067f, -0.7071067f, /* (-sqrt(2)/2, -sqrt(2)/2) => Phase = 225 deg */
    -0.5f, -0.8660254f,       /* (-0.5f, -sqrt(3)/2) => Phase = 240 deg */
    0.0f, -1.0f,              /* (0, -1) => Phase = 270 deg */
    0.5f, -0.8660254f,        /* (0.5, -sqrt(3)/2) => Phase = 300 deg */
    0.7071067f, -0.7071067f,  /* (sqrt(2)/2, -sqrt(2)/2) => Phase = 315 deg */
    0.8660254f, -0.5f,        /* (sqrt(3)/2, -0.5f => Phase = 330 deg */

    /* Positions inside the Trigonometric circle. For each present vector(x,y), the modulus is sqrt(2)/2 */
    0.5f, 0.5f,   /* Phase = 45 deg  */
    -0.5f, 0.5f,  /* Phase = 135 deg */
    -0.5f, -0.5f, /* Phase = 225 deg */
    0.5f, -0.5f,  /* Phase = 315 deg */

    /* Corner Positions of the square where the Trigonometric circle is inscribed. */
    /* For each vector(x, y), the modulus, is sqrt(2) */
    1.0f, 1.0f,   /* Phase = 45 deg  */
    -1.0f, 1.0f,  /* Phase = 135 deg */
    -1.0f, -1.0f, /* Phase = 225 deg */
    1.0f, -1.0f,  /* Phase = 315 deg */
};

/**
 * @brief Handle CORDIC0 result-ready interrupt
 */
void CORDIC0_IRQHandler(void)
{
    if (cordic_get_intr_status(CORDIC0) == SET) {
        s_cordic_calculated_modulus_phase_q1_31[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        s_cordic_calculated_modulus_phase_q1_31[g_cordic_result_index] = cordic_receive_data(CORDIC0);
        g_cordic_result_index++;
        if (g_cordic_result_index == CORDIC_ARRAY_SIZE) {
            g_cordic_calculate_complete = 1;
        }
    }
}


/**
 * @brief Run the CORDIC0 modulus test case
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
    riscv_float_to_q31(s_cordic_ref_vector_float, s_cordic_ref_values_q1_31, CORDIC_ARRAY_SIZE);

    CORDIC_InitTypeDef cordic_config = {0};

    /*** Configure the CORDIC peripheral ***/
    cordic_config.Function = CORDIC_CSR_FUNC_MOD;            /* Modulus function. */
    cordic_config.Precision = (CORDIC_CSR_PRECISION_ITER16); /* Iteration count selected for this test. */
    cordic_config.Scale = CORDIC_CSR_SCALE(0);               /* Scale setting 0. */
    /* Two input words per calculation. */
    cordic_config.NbWrite = CORDIC_CSR_NARGS_TWO;
    cordic_config.NbRead = CORDIC_CSR_NRES_TWO;       /* Two output words per calculation. */
    cordic_config.InSize = CORDIC_CSR_ARGSIZE_32BIT;  /* q1.31 format for input data */
    cordic_config.OutSize = CORDIC_CSR_RESSIZE_32BIT; /* q1.31 format for output data */

    cordic_intr_config(CORDIC0, ENABLE);

    cordic_init(CORDIC0, &cordic_config);
    /* Send inputs; collect results in the interrupt handler. */

    // for(uint32_t Index = 0; Index < ARRAY_SIZE; Index++)
    // {
    //    printf("%x\n", aRefValues_q1_31[Index]);
    // }
    for (uint32_t input_index = 0; input_index < CORDIC_ARRAY_SIZE; input_index++) {
        cordic_send_data(CORDIC0, s_cordic_ref_values_q1_31[input_index]);
        input_index++;
        cordic_send_data(CORDIC0, s_cordic_ref_values_q1_31[input_index]);
        delay_1ms(1);
    }

    /* Wait the end of CORDIC process */
    while (g_cordic_calculate_complete == 0) {
    }

    /* Convert Q1.31 results to floating-point format. */
    riscv_q31_to_float(s_cordic_calculated_modulus_phase_q1_31, s_cordic_calculated_modulus_phase_float,
                       CORDIC_ARRAY_SIZE);

    //   for(uint32_t Index = 0; Index < ARRAY_SIZE; Index++)
    // {
    //    printf("%d,%x\n", Index,aCalculatedPhase_q1_31[Index]);
    // }
    // /*## Compare CORDIC results to the reference values ########################*/
    for (uint32_t i = 0; i < CORDIC_ARRAY_SIZE; i += 2) {
        /* Check Modulus result */
        float modulus_expected = sqrt((s_cordic_ref_vector_float[i] * s_cordic_ref_vector_float[i]) +
                                      (s_cordic_ref_vector_float[i + 1] * s_cordic_ref_vector_float[i + 1]));

        /* If modulus > 1, the CORDIC modulus result is saturated to 1 */
        if (modulus_expected > 1.0f) {
            modulus_expected = 1.0f;
        }
        // printf("m=%0.6f\r\n", modulus_expected);
        if (cordic_check_residual_float_error(s_cordic_calculated_modulus_phase_float[i], modulus_expected,
                                       CORDIC_DELTA_FLOAT) == RESET) {
            // printf("m=%0.6f\r\n", modulus_expected);
            simulation_fail();
        }

        /* Check Phase result */
        float c_phase_expected = atan2(s_cordic_ref_vector_float[i + 1], s_cordic_ref_vector_float[i]) / PI;
        //  printf("p=%0.6f\r\n",c_phase_expected);
        if (cordic_check_residual_float_error(s_cordic_calculated_modulus_phase_float[i + 1], c_phase_expected,
                                       CORDIC_DELTA_FLOAT) == RESET) {
            //  printf("p=%0.6f\r\n",aCalculatedPhase_float[i]);
            printf("%x,p=%0.6f\r\n", i, c_phase_expected);
            printf("%x,p=%0.6f\r\n", i, s_cordic_calculated_modulus_phase_float[i]);
            simulation_fail();
        }
    }

    simulation_pass();
    
    while (1) {
    }
}
