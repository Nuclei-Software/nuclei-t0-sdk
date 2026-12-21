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
 * @brief Run the FLT_MACC IIR_TEST test.
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"
#define FLT_MACC_ARRAY_SIZE 169

/* Size of the preloaded input data array (size <= INPUT_BUFFER_SIZE) */
#define FLT_MACC_OUTPUT_ARRAY_1_SIZE 169

#define FLT_MACC_INPUT_ARRAY_1_SIZE 121

/* Throughput parameter: extra space in the input buffer (minimum: 0) */
#define FLT_MACC_MEMORY_PARAMETER_D1 114

/* Throughput parameter: extra space in the output buffer (minimum: 1) */
#define FLT_MACC_MEMORY_PARAMETER_D2 115

#define FLT_MACC_COEFF_VECTOR_A_SIZE 6
#define FLT_MACC_COEFF_VECTOR_B_SIZE 7

/* Filter parameter Q: not used */
#define FLT_MACC_FILTER_PARAM_Q_NOT_USED 0
/* Filter parameter R: gain in the range [0:7] */
#define FLT_MACC_GAIN 0

/* FLT_MACC internal memory configuration: base address of the coefficient buffer */
#define FLT_MACC_COEFFICIENT_BUFFER_BASE 1024

/* FLT_MACC internal memory configuration: size of the two coefficient buffers */
#define FLT_MACC_COEFFICIENT_BUFFER_SIZE FLT_MACC_COEFF_VECTOR_B_SIZE + FLT_MACC_COEFF_VECTOR_A_SIZE

/* FLT_MACC internal memory configuration: base address of the input buffer */
#define FLT_MACC_INPUT_BUFFER_BASE 0

/* FLT_MACC internal memory configuration: size of the input buffer */
#define FLT_MACC_INPUT_BUFFER_SIZE FLT_MACC_COEFF_VECTOR_B_SIZE + FLT_MACC_MEMORY_PARAMETER_D1

/* FLT_MACC internal memory configuration: base address of the output buffer */
#define FLT_MACC_OUTPUT_BUFFER_BASE 2048

/* FLT_MACC internal memory configuration: size of the output buffer */
#define FLT_MACC_OUTPUT_BUFFER_SIZE 20
/* Throughput parameter: watermark threshold for the input buffer */
#define FLT_MACC_INPUT_THRESHOLD FLT_MACC_X1BUF_CFG_FULL_WM_1
/* Throughput parameter: watermark threshold for the output buffer (inferior or equal to MEMORY_PARAMETER_D1) */
#define FLT_MACC_OUTPUT_THRESHOLD FLT_MACC_YBUF_CFG_EMPTY_WM_1
/* Buffer locations and sizes are defined by the configuration macros above. */
/* Auxiliary counter */
uint32_t g_flt_macc_index;
/* Private function prototypes -----------------------------------------------*/
static void flt_macc_system_config(void);
static flt_macc_status_t flt_macc_init(void);
extern flt_macc_handle_t g_flt_macc_handle;
flt_macc_filter_config_t g_flt_macc_s_flt_macc_config;

uint16_t g_flt_macc_data_size = FLT_MACC_OUTPUT_ARRAY_1_SIZE;
static FLT_MACC_SIZE s_flt_macc_a_calculated_filtered_data1[FLT_MACC_OUTPUT_ARRAY_1_SIZE];
/* Array of filter coefficients A (feedback coefficients) in Q1.15 format */
static FLT_MACC_SIZE s_flt_macc_a_filter_coeff_a[FLT_MACC_COEFF_VECTOR_A_SIZE] = {19448, -29793, 9645, -4884, 671, -81};

/* Array of filter coefficients B (feed-forward taps) in Q1.15 format */
static FLT_MACC_SIZE s_flt_macc_a_filter_coeff_b[FLT_MACC_COEFF_VECTOR_B_SIZE] = {590, 3540, 8851, 11801,
                                                                                  8851, 3540, 590};

/* Array of input values in Q1.15 format (in three parts in order to write new data during the calculation) */
static FLT_MACC_SIZE s_flt_macc_a_input_values1[FLT_MACC_INPUT_ARRAY_1_SIZE] = {
    0,      5276,   -1548,  13844,  7,      17551,  5802,   16142,  14198,  12009,  21624,  8678,   24576,  8672,
    21611,  11990,  14172,  16111,  5765,   17510,  -37,    13797,  -1598,  5225,   -51,    -5327,  1498,   -13892,
    -52,    -17592, -5838,  -16174, -14223, -12029, -21637, -8685,  -24576, -8665,  -21597, -11970, -14146, -16080,
    -5729,  -17469, 82,     -13749, 1647,   -5174,  103,    5378,   -1449,  13939,  96,     17632,  5874,   16205,
    14249,  12048,  21650,  8691,   24575,  8658,   21583,  11950,  14120,  16048,  5692,   17428,  -127,   13701,
    -1697,  5122,   -154,   -5429,  1399,   -13987, -141,   -17673, -5910,  -16236, -14274, -12068, -21663, -8698,
    -24575, -8651,  -21570, -11930, -14094, -16016, -5655,  -17387, 171,    -13654, 1747,   -5071,  206,    5480,
    -1349,  14034,  185,    17713,  5946,   16267,  14299,  12087,  21676,  8704,   24574,  8643,   21556,  11909,
    14067,  15984,  5618,   17346,  -216,   13606,  -1797,  5020,   -257};

/* Array of reference filtered data for IIR "7 feed-forward taps, 6 feedback coefficients, gain = 1" in Q1.15 format */
static const FLT_MACC_SIZE s_flt_macc_a_ref_filtered_data[FLT_MACC_ARRAY_SIZE] = {
    0x1be4, 0x34fd, 0x3274, 0x2980, 0x3001, 0x3d60, 0x41cb, 0x3E72, 0x3d14, 0x3f62, 0x3ff8, 0x3c80, 0x37a1,
    0x3377, 0x2f0d, 0x2901, 0x21ad, 0x1a1c, 0x1287, 0x0a89, 0x0215, 0xf994, 0xf158, 0xe969, 0xe1c8, 0xdaa0,
    0xd425, 0xce74, 0xc999, 0xc5a6, 0xc2b4, 0xc0d3, 0xc008, 0xC053, 0xc1b5, 0xc429, 0xc7a5, 0xcc18, 0xd16d,
    0xd790, 0xde65, 0xe5cd, 0xeda6, 0xf5d1, 0xfe2a, 0x068a, 0x0ecd, 0x16cf, 0x1e6d, 0x2585, 0x2bf9, 0x31ac,
    0x3685, 0x3a6f, 0x3d58, 0x3f33, 0x3ff9, 0x3fa8, 0x3e3e, 0x3bc3, 0x3842, 0x33ca, 0x2e6e, 0x2846, 0x216f,
    0x1a04, 0x1227, 0x09fa, 0x01a2, 0xf943, 0xf100, 0xe8ff, 0xe164, 0xda50, 0xd3e0, 0xce32, 0xc95f, 0xc57c,
    0xc299, 0xc0c3, 0xc004, 0xc05d, 0xc1cd, 0xC44e, 0xc7d6, 0xcc54, 0xd1b4, 0xd7e0, 0xdebc, 0xe62a, 0xee09,
    0xf638, 0xfe91, 0x06f0, 0x0f31, 0x172f, 0x1ec8, 0x25d9, 0x2c44, 0x31ed, 0x36bb, 0x3a99, 0x3d75, 0x3f43,
    0x3ffc, 0x3f9d, 0x3e26, 0x3b9e, 0x3810, 0x338c, 0x2e27, 0x27f7, 0x2117, 0x19a6, 0x11c5};

uint32_t g_flt_macc_state0 = 1;

static FLT_MACC_SIZE s_flt_macc_a_output_data_to_preload[FLT_MACC_COEFF_VECTOR_A_SIZE] = {0x0000, 0x0000, 0x0000,
                                                                                  0x0000, 0x0000, 0x0000};

/**
 * @brief Handle the FLT MACC0 interrupt.
 */
void flt_macc0_irq_handler(void)
{
    uint32_t itsource;
    uint32_t itsource1;

    uint16_t tmpvalue;
    uint16_t i = 0;
    /* Check if the read interrupt is enabled and if Y buffer empty flag isn't set */
    itsource = FLT_MACC_GET_IT_SOURCE(FLT_MACC0, FLT_MACC_CR_RI_ENABLE);
    if ((FLT_MACC_GET_FLAG(FLT_MACC0, FLT_MACC_SR_YEMPTY) == 0U) && (itsource != 0U)) {
        if (g_flt_macc_handle.output != NULL) {
            do {
                /* Read the available data */
                tmpvalue = (((FLT_MACC0->RDATA) & FLT_MACC_RDATA_NUM));
                *(g_flt_macc_handle.output) = (FLT_MACC_SIZE)tmpvalue;
                g_flt_macc_handle.output++;
                g_flt_macc_handle.output_current_size++;
                if ((g_flt_macc_handle.output_current_size >= FLT_MACC_ARRAY_SIZE)) {
                    g_flt_macc_state0 = 0;
                    flt_macc_reset(FLT_MACC0);
                    return;
                }
                /* If there is no more room, return */
            } while (((FLT_MACC0->SR) & FLT_MACC_SR_YEMPTY) == 0U);
        }
    }

    itsource1 = FLT_MACC_GET_IT_SOURCE(FLT_MACC0, FLT_MACC_CR_WI_ENABLE);
    if ((FLT_MACC_GET_FLAG(FLT_MACC0, FLT_MACC_SR_YEMPTY) == 0U) && (itsource1 != 0U)) {
        if (g_flt_macc_handle.output != NULL) {
            do {
                /* Read the available data */
                tmpvalue = (((FLT_MACC0->RDATA) & FLT_MACC_RDATA_NUM));
                *(g_flt_macc_handle.output) = (FLT_MACC_SIZE)tmpvalue;
                g_flt_macc_handle.output++;
                g_flt_macc_handle.output_current_size++;
                if ((g_flt_macc_handle.output_current_size >= 115)) {
                    g_flt_macc_state0 = 0;
                    flt_macc_reset(FLT_MACC0);
                    return;
                }
                /* If there is no more room, return */
            } while (((FLT_MACC0->SR) & FLT_MACC_SR_YEMPTY) == 0U);
        }
    }
}


/**
 * @brief Run the FLT_MACC IIR_TEST test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
#ifdef MISC_HAS_FLT_MACC0_HAS_CLK
    flt_macc0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_FLT_MACC0_RST
    flt_macc0_set_rst(DISABLE);
    flt_macc0_set_rst(ENABLE);
#endif

    int state = 0;
    flt_macc_status_t status = FLT_MACC_OK;
    printf("test start\n\r");

    status = flt_macc_init();
    if (status != FLT_MACC_OK) {
        printf("FLT_MACC cfg error %d\n", status);
    }
    __enable_irq();

    ECLIC_Register_IRQ(FLT_MACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, flt_macc0_irq_handler);
    /* preload X1 array */
    flt_macc_filter_preload(FLT_MACC0, s_flt_macc_a_input_values1, FLT_MACC_INPUT_ARRAY_1_SIZE,
                           s_flt_macc_a_output_data_to_preload, FLT_MACC_COEFF_VECTOR_A_SIZE);

    /* start */
    flt_macc_filter_start(FLT_MACC0, &g_flt_macc_s_flt_macc_config, s_flt_macc_a_calculated_filtered_data1,
                         g_flt_macc_data_size);
    while (g_flt_macc_state0) {
    }
    /* stop */
    flt_macc_filter_stop(FLT_MACC0);

    for (int index = 0; index < 116; index++) {
        if (s_flt_macc_a_calculated_filtered_data1[index] !=
            s_flt_macc_a_ref_filtered_data[index]) {
            printf("num%d=%x|%x\r\n", index, s_flt_macc_a_calculated_filtered_data1[index],
                   s_flt_macc_a_ref_filtered_data[index]);
            state = 1;
        }
    }
    if (state) {
        simulation_fail();
    } else {
        simulation_pass();
    }
    while (1) {
    }
}


/**
 * @brief Configure the FLT_MACC filter.
 *
 * @return Status returned by flt_macc_filter_config().
 */
static flt_macc_status_t flt_macc_init(void)
{
    flt_macc_status_t status = FLT_MACC_OK;
    /*## Configure the FLT_MACC peripheral #########################################*/
    g_flt_macc_s_flt_macc_config.input_base_address = FLT_MACC_INPUT_BUFFER_BASE;
    g_flt_macc_s_flt_macc_config.input_buffer_size = FLT_MACC_INPUT_BUFFER_SIZE;
    g_flt_macc_s_flt_macc_config.input_threshold = FLT_MACC_INPUT_THRESHOLD;
    g_flt_macc_s_flt_macc_config.coeff_base_address = FLT_MACC_COEFFICIENT_BUFFER_BASE;
    g_flt_macc_s_flt_macc_config.coeff_buffer_size = FLT_MACC_COEFFICIENT_BUFFER_SIZE;
    g_flt_macc_s_flt_macc_config.output_base_address = FLT_MACC_OUTPUT_BUFFER_BASE;
    g_flt_macc_s_flt_macc_config.output_buffer_size = FLT_MACC_OUTPUT_BUFFER_SIZE;
    g_flt_macc_s_flt_macc_config.output_threshold = FLT_MACC_OUTPUT_THRESHOLD;
    g_flt_macc_s_flt_macc_config.coeff_a = s_flt_macc_a_filter_coeff_a;
    g_flt_macc_s_flt_macc_config.coeff_a_size = FLT_MACC_COEFF_VECTOR_A_SIZE;
    g_flt_macc_s_flt_macc_config.coeff_b = s_flt_macc_a_filter_coeff_b;
    g_flt_macc_s_flt_macc_config.coeff_b_size = FLT_MACC_COEFF_VECTOR_B_SIZE;
    g_flt_macc_s_flt_macc_config.filter = FLT_MACC_PARAM1_FUNC_IIR;
    g_flt_macc_s_flt_macc_config.input_access = FLT_MACC_BUFFER_ACCESS_IT;
    g_flt_macc_s_flt_macc_config.output_access = FLT_MACC_BUFFER_ACCESS_POLLING;
#if defined(CLIP_ENABLED)
    g_flt_macc_s_flt_macc_config.clip = FLT_MACC_CR_CLIP_ENABLE;
#else
    g_flt_macc_s_flt_macc_config.clip = FLT_MACC_CR_CLIP_DISABLE;
#endif
    g_flt_macc_s_flt_macc_config.p = FLT_MACC_COEFF_VECTOR_B_SIZE;
    g_flt_macc_s_flt_macc_config.q = FLT_MACC_COEFF_VECTOR_A_SIZE;
    g_flt_macc_s_flt_macc_config.r = FLT_MACC_GAIN;

    status = flt_macc_filter_config(FLT_MACC0, &g_flt_macc_s_flt_macc_config);

    return status;
}
