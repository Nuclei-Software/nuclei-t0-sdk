/*
 * SPDX-FileCopyrightText: Copyright 2021 The TensorFlow Authors. All Rights Reserved.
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

/* ----------------------------------------------------------------------
 * Project:      NMSIS NN Library
 * Title:        riscv_logistic_s16.c
 * Description:  int16 logistic (sigmoid) using the 256-entry look-up table
 *               with linear interpolation.
 *
 *               This is the C port of reference_integer_ops::Logistic(
 *               input_multiplier, input_left_shift, input_size,
 *               const int16_t*, int16_t*) from
 *               tensorflow/lite/micro/kernels/internal/reference/integer_ops/
 *               logistic.h, so the results are bit-exact with the TFLM
 *               reference kernel.
 *
 * Target Processor: RISC-V Cores
 * -------------------------------------------------------------------- */

/**
 *  @ingroup Public
 */

/**
 * @addtogroup NNBasicMath
 * @{
 */
#ifdef USE_NACC

#include <stdint.h>

#include "riscv_nnfunctions.h"

/*
 * Table of sigmoid(i/24) in 0.16 format - 256 elements.
 *
 * Combined sigmoid and tanh look-up table, since
 *     tanh(x) = 2 * sigmoid(2 * x) - 1
 * Both functions are symmetric, so only the table for the absolute value of
 * the input is needed.
 *
 * NOTE: keep in sync with sigmoid_table_uint16[] in
 *       tensorflow/lite/micro/kernels/internal/common.h
 */
#define LOGISTIC_S16_LUT_SIZE 256

static const uint16_t sigmoid_table_uint16[LOGISTIC_S16_LUT_SIZE] = {
    32768, 33451, 34133, 34813, 35493, 36169, 36843, 37513, 38180, 38841, 39498, 40149,
    40794, 41432, 42064, 42688, 43304, 43912, 44511, 45102, 45683, 46255, 46817, 47369,
    47911, 48443, 48964, 49475, 49975, 50464, 50942, 51409, 51865, 52311, 52745, 53169,
    53581, 53983, 54374, 54755, 55125, 55485, 55834, 56174, 56503, 56823, 57133, 57433,
    57724, 58007, 58280, 58544, 58800, 59048, 59288, 59519, 59743, 59959, 60168, 60370,
    60565, 60753, 60935, 61110, 61279, 61441, 61599, 61750, 61896, 62036, 62172, 62302,
    62428, 62549, 62666, 62778, 62886, 62990, 63090, 63186, 63279, 63368, 63454, 63536,
    63615, 63691, 63765, 63835, 63903, 63968, 64030, 64090, 64148, 64204, 64257, 64308,
    64357, 64405, 64450, 64494, 64536, 64576, 64614, 64652, 64687, 64721, 64754, 64786,
    64816, 64845, 64873, 64900, 64926, 64950, 64974, 64997, 65019, 65039, 65060, 65079,
    65097, 65115, 65132, 65149, 65164, 65179, 65194, 65208, 65221, 65234, 65246, 65258,
    65269, 65280, 65291, 65301, 65310, 65319, 65328, 65337, 65345, 65352, 65360, 65367,
    65374, 65381, 65387, 65393, 65399, 65404, 65410, 65415, 65420, 65425, 65429, 65433,
    65438, 65442, 65445, 65449, 65453, 65456, 65459, 65462, 65465, 65468, 65471, 65474,
    65476, 65479, 65481, 65483, 65485, 65488, 65489, 65491, 65493, 65495, 65497, 65498,
    65500, 65501, 65503, 65504, 65505, 65507, 65508, 65509, 65510, 65511, 65512, 65513,
    65514, 65515, 65516, 65517, 65517, 65518, 65519, 65520, 65520, 65521, 65522, 65522,
    65523, 65523, 65524, 65524, 65525, 65525, 65526, 65526, 65526, 65527, 65527, 65528,
    65528, 65528, 65529, 65529, 65529, 65529, 65530, 65530, 65530, 65530, 65531, 65531,
    65531, 65531, 65531, 65532, 65532, 65532, 65532, 65532, 65532, 65533, 65533, 65533,
    65533, 65533, 65533, 65533, 65533, 65534, 65534, 65534, 65534, 65534, 65534, 65534,
    65534, 65534, 65534, 65535,
};

/*
 * int16 logistic using the look-up table above.
 *
 * The input is first scaled by (input_multiplier, input_left_shift) into a
 * Q7.9-ish value, then split into an 8-bit table index (upper bits) and a
 * 9-bit fractional part used for linear interpolation.
 *
 * input_multiplier == 0 is the "power of two" case: the multiplier is 3 and
 * the whole scaling is folded into the shift.
 */
riscv_nmsis_nn_status riscv_logistic_s16(int32_t input_multiplier,
                                         int32_t input_left_shift,
                                         int32_t input_size,
                                         const int16_t *input_data,
                                         int16_t *output_data)
{
    if (input_multiplier == 0) {
        /* power of two case: scale by 3 and use shift 0 */
        input_multiplier = 3 << input_left_shift;
        input_left_shift = 0;
    }

    const int32_t round = (input_left_shift > 0) ?
                          (1 << (input_left_shift - 1)) : 0;

    for (int32_t i = 0; i < input_size; ++i) {
        const int32_t x =
            ((int32_t)input_data[i] * input_multiplier + round) >>
            input_left_shift;

        const uint32_t abs_x = (x < 0) ? (uint32_t)(-(uint32_t)x) : (uint32_t)x;

        const uint32_t uh = abs_x >> 9;
        uint32_t result;

        if (uh >= (LOGISTIC_S16_LUT_SIZE - 1)) {
            /* saturate to the maximum */
            result = 0x7FFF << 10;
        } else {
            const uint32_t ua = sigmoid_table_uint16[uh];
            const uint32_t ub = sigmoid_table_uint16[uh + 1];
            const uint32_t ut = abs_x & 0x1FF;
            /* interpolation using the fractional bits */
            result = (ua << 9) + ut * (ub - ua);
        }

        result = (x >= 0) ? (result + (1 << 9))
                          : ((1 << (16 + 9)) - result + (1 << 9) - 1);

        /* back to 16-bit */
        output_data[i] = (int16_t)(result >> 10);
    }

    return RISCV_NMSIS_NN_SUCCESS;
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of NNBasicMath group
 */
