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
 * @brief Run the FLT_MACC FIR_TEST test.
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define FLT_MACC_ARRAY_SIZE 96
#define FLT_MACC_INPUT_ARRAY_SIZE 100
#define FLT_MACC_OUTPUT_ARRAY_SIZE 96
#define FLT_MACC_COEFF_VECTOR_SIZE 5

/* Filter parameter Q: not used */
#define FLT_MACC_FILTER_PARAM_Q_NOT_USED 0
/* Filter parameter R: gain in the range [0:7] */
#define FLT_MACC_GAIN 1

/* Throughput parameter: watermark threshold for the input buffer */
#define FLT_MACC_INPUT_THRESHOLD FLT_MACC_X1BUF_CFG_FULL_WM_1
/* Throughput parameter: watermark threshold for the output buffer (inferior or equal to MEMORY_PARAMETER_D1) */
#define FLT_MACC_OUTPUT_THRESHOLD FLT_MACC_YBUF_CFG_EMPTY_WM_1
/* FLT_MACC internal memory configuration: base address of the coefficient buffer */
#define FLT_MACC_COEFFICIENT_BUFFER_BASE 0
/* FLT_MACC internal memory configuration: size of the coefficient buffer */
#define FLT_MACC_COEFFICIENT_BUFFER_SIZE FLT_MACC_COEFF_VECTOR_SIZE
/* FLT_MACC internal memory configuration: base address of the input buffer */
#define FLT_MACC_INPUT_BUFFER_BASE FLT_MACC_COEFFICIENT_BUFFER_SIZE
/* FLT_MACC internal memory configuration: size of the input buffer */
#define FLT_MACC_INPUT_BUFFER_SIZE FLT_MACC_COEFF_VECTOR_SIZE + FLT_MACC_INPUT_ARRAY_SIZE
/* FLT_MACC internal memory configuration: base address of the output buffer */
#define FLT_MACC_OUTPUT_BUFFER_BASE FLT_MACC_COEFFICIENT_BUFFER_SIZE + FLT_MACC_INPUT_BUFFER_SIZE
/* FLT_MACC internal memory configuration: size of the output buffer */
#define FLT_MACC_OUTPUT_BUFFER_SIZE FLT_MACC_OUTPUT_ARRAY_SIZE

/* Buffer locations and sizes are defined by the configuration macros above. */

uint16_t g_flt_macc_data_size = FLT_MACC_OUTPUT_ARRAY_SIZE;
/* Declare an array to hold the filter coefficients */
static FLT_MACC_SIZE s_flt_macc_a_filter_coeff_b[FLT_MACC_COEFF_VECTOR_SIZE] = {2212, 8848, 13272, 8848, 2212};

/* declare a filter configuration structure */
flt_macc_filter_config_t g_flt_macc_s_flt_macc_config;
/* Array of input values in Q1.15 format (in four parts in order to write new data during the calculation) */
static FLT_MACC_SIZE s_flt_macc_a_input_values1[FLT_MACC_INPUT_ARRAY_SIZE] = {
    0,      5276,   -1548,  13844,  7,      17551,  5802,   16142,  14198,  12009,  21624,  8678,   24576,
    8672,   21611,  11990,  14172,  16111,  5765,   17510,  -37,    13797,  -1598,  5225,   -51,    -5327,
    1498,   -13892, -52,    -17592, -5838,  -16174, -14223, -12029, -21637, -8685,  -24576, -8665,  -21597,
    -11970, -14146, -16080, -5729,  -17469, 82,     -13749, 1647,   -5174,  103,    5378,   -1449,  13939,
    96,     17632,  5874,   16205,  14249,  12048,  21650,  8691,   24575,  8658,   21583,  11950,  14120,
    16048,  5692,   17428,  -127,   13701,  -1697,  5122,   -154,   -5429,  1399,   -13987, -141,   -17673,
    -5910,  -16236, -14274, -12068, -21663, -8698,  -24575, -8651,  -21570, -11930, -14094, -16016, -5655,
    -17387, 171,    -13654, 1747,   -5071,  206,    5480,   -1349,  14034,
};

static FLT_MACC_SIZE s_flt_macc_a_calculated_filtered_data1[FLT_MACC_OUTPUT_ARRAY_SIZE];

static const FLT_MACC_SIZE s_flt_macc_a_ref_filtered_data[FLT_MACC_ARRAY_SIZE] = {
    0x2370, 0x3498, 0x447e, 0x539a, 0x60ed, 0x6cdb, 0x76c6, 0x7ea8, 0x8483, 0x87d3, 0x892a, 0x87c5, 0x8467, 0x7e7e,
    0x768f, 0x6c98, 0x609f, 0x5343, 0x441f, 0x3432, 0x2306, 0x1185, 0xff92, 0xeda0, 0xdc24, 0xcb01, 0xbb21, 0xac0d,
    0x9ec4, 0x92e1, 0x8902, 0x812d, 0x7b60, 0x781d, 0x76d5, 0x7848, 0x7bb5, 0x81ac, 0x89a7, 0x93aa, 0x9fae, 0xad14,
    0xbc40, 0xcc33, 0xdd63, 0xeee7, 0x00dc, 0x12cc, 0x2445, 0x3563, 0x453C, 0x5448, 0x6188, 0x6d61, 0x7734, 0x7efb,
    0x84bb, 0x87ef, 0x8929, 0x87a7, 0x842c, 0x7e28, 0x7620, 0x6c11, 0x6002, 0x5293, 0x435f, 0x3366, 0x2230, 0x10aa,
    0xfeb5, 0xecc5, 0xdb50, 0xca36, 0xba63, 0xab5f, 0x9e2a, 0x925c, 0x8895, 0x80da, 0x7b28, 0x7802, 0x76d6, 0x7867,
    0x7bef, 0x8201, 0x8a17, 0x9432, 0xa04c, 0xadc4, 0xbcff, 0xccff, 0xde39, 0xefc3, 0x01b9, 0x13a7,
};

uint32_t g_flt_macc_state0 = 1;

/* Auxiliary counter */
uint32_t g_flt_macc_index;
/* Private function prototypes -----------------------------------------------*/
static void flt_macc_system_config(void);
static flt_macc_status_t flt_macc_init(void);
extern flt_macc_handle_t g_flt_macc_handle;

/**
 * @brief Handle the FLT MACC0 interrupt.
 */
void flt_macc0_irq_handler(void)
{
    uint32_t itsource;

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
                if ((g_flt_macc_handle.output_current_size >= 96)) {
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
 * @brief Run the FLT_MACC FIR_TEST test.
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
    flt_macc_filter_preload(FLT_MACC0, s_flt_macc_a_input_values1, FLT_MACC_INPUT_ARRAY_SIZE, NULL, 0);

    /* start */
    flt_macc_filter_start(FLT_MACC0, &g_flt_macc_s_flt_macc_config, s_flt_macc_a_calculated_filtered_data1,
                         g_flt_macc_data_size);
    while (g_flt_macc_state0) {
    }
    /* stop */
    flt_macc_filter_stop(FLT_MACC0);
    /*## Compare FLT_MACC results to the reference values ##########################*/
    for (int index = 0; index < FLT_MACC_ARRAY_SIZE; index++) {
        if (s_flt_macc_a_calculated_filtered_data1[index] !=
            s_flt_macc_a_ref_filtered_data[index]) {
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
    g_flt_macc_s_flt_macc_config.coeff_a = NULL;
    g_flt_macc_s_flt_macc_config.coeff_a_size = 0;
    g_flt_macc_s_flt_macc_config.coeff_b = s_flt_macc_a_filter_coeff_b;
    g_flt_macc_s_flt_macc_config.coeff_b_size = FLT_MACC_COEFF_VECTOR_SIZE;
    g_flt_macc_s_flt_macc_config.filter = FLT_MACC_PARAM1_FUNC_FIR;
    g_flt_macc_s_flt_macc_config.input_access = FLT_MACC_BUFFER_ACCESS_POLLING;
    g_flt_macc_s_flt_macc_config.output_access = FLT_MACC_BUFFER_ACCESS_IT;
#if defined(CLIP_ENABLED)
    g_flt_macc_s_flt_macc_config.clip = FLT_MACC_CR_CLIP_ENABLE;
#else
    g_flt_macc_s_flt_macc_config.clip = FLT_MACC_CR_CLIP_DISABLE;
#endif
    g_flt_macc_s_flt_macc_config.p = FLT_MACC_COEFF_VECTOR_SIZE;
    g_flt_macc_s_flt_macc_config.q = FLT_MACC_FILTER_PARAM_Q_NOT_USED;
    g_flt_macc_s_flt_macc_config.r = FLT_MACC_GAIN;

    status = flt_macc_filter_config(FLT_MACC0, &g_flt_macc_s_flt_macc_config);

    return status;
}
