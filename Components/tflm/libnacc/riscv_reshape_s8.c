/*
 * SPDX-FileCopyrightText: Copyright 2010-2022 Arm Limited and/or its affiliates <open-source-office@arm.com>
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
 * Title:        riscv_max_pool_s8.c
 * Description:  Pooling function implementations
 *
 * $Date:        26 October 2022
 * $Revision:    V.3.0.2
 *
 * Target Processor: RISC-V Cores
 *
 * -------------------------------------------------------------------- */

/**
 *  @ingroup Public
 */

/**
 * @addtogroup Pooling
 * @{
 */
#ifdef USE_NACC

#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"
#include "utils.h"

#define DEBUG 0
#define LAYER_NUM 0

int32_t reshape_layer_num = 0;

/*
 * Optimized s8 max pooling function
 *
 * Refer to header file for details.
 *
 */
void riscv_reshape_s8(const int8_t *input, int8_t *output, const uint32_t total_size)
{

  reshape_layer_num++;
#ifdef NACC_RESHAPE_ALT
  extern NACC_HandleTypeDef nacc_hdl;
  extern void nacc_waiting_full_trans_done(void);
  extern void nacc_clk_en_and_rst(void);

  if (reshape_layer_num >= 0) {
    nacc_clk_en_and_rst();

    int8_t ret;
    int H, W, C;

    ret = split_1D_into_3D(total_size, &H, &W, &C, MAX_CHANEL_S8);
    if (ret != 0) {
        NSDK_DEBUG("requantize fall back to scalar!\r\n");
        goto scalar_handler;
    }

    /* Register base address */
    nacc_hdl.reg = NACC0;
    nacc_hdl.FcnOps = NACC_RESHAPE;
    /* Input feature image configuration */
    nacc_hdl.InFm.addrL = ADDR32(input);
    nacc_hdl.InFm.dims.h = H;
    nacc_hdl.InFm.dims.w = W;
    nacc_hdl.InFm.dims.c = C;
    /* Output feature image configuration */
    nacc_hdl.OutFm.addrL = ADDR32(output);
    nacc_hdl.OutFm.dims.h = H;
    nacc_hdl.OutFm.dims.w = W;
    nacc_hdl.OutFm.dims.c = C;
    /* Kernel configuration */
    nacc_hdl.Kernel.dims.h = 1;
    nacc_hdl.Kernel.dims.w = 1;
    nacc_hdl.Kernel.stride.h = 1;
    nacc_hdl.Kernel.stride.w = 1;
    nacc_hdl.Kernel.dilation.h = 1;
    nacc_hdl.Kernel.dilation.w = 1;

    /* Conv params configuration */
    nacc_hdl.ConParams.input_offset = 0;
    nacc_hdl.ConParams.output_offset = 0;
    nacc_hdl.ConParams.padding.h = 0;
    nacc_hdl.ConParams.padding.w = 0;

    nacc_hdl.ConParams.out_act.min = INT8_MIN;
    nacc_hdl.ConParams.out_act.max = INT8_MAX;

    /* Convolution parameters configuration */
    nacc_hdl.Broadcast.nacc_num = BASIC_BROADCAST_NUM;
    nacc_hdl.Broadcast.nacc_mode = 0;

    nacc_hdl.Broadcast.data_in_type = 0;
    nacc_hdl.Broadcast.data_out_type = 0;

    nacc_hdl.ConParams.actmode.mode = ACT_MODE_NONE;
    nacc_hdl.ConParams.actmode.para = 0;

    nacc_hdl.Bias.bias_en = NACC_REG_NACC_CTRL_BIAS_EN_DISABLE;

    nacc_hdl.QuantParams.quant_en = NACC_REG_NACC_CTRL_QUANT_EN_DISABLE;

    ret = nacc_init(&nacc_hdl);
    if (ret != 0) {
        NSDK_DEBUG("reshape fall back to scalar!\r\n");
        goto scalar_handler;
    }
    /* Enable calculation done interrupt */
    nacc_it_config(&nacc_hdl, ENABLE, NACC_REG_NACC_INT_EN_FULL_TRANS_DONE_INTR_EN);

    MFlushInvalDCache();
    DisableDCache();
    /* Update kernel & feature imgae data, and enable NACC */
    nacc_fcn_start(&nacc_hdl);

    nacc_waiting_full_trans_done();

    EnableDCache();
#if DEBUG

    if (reshape_layer_num == LAYER_NUM) {

        printf("nacc reshape layer = %d\r\n", reshape_layer_num);
        printf("basic_input(%dx%dx%d):\n", H, W, C);
        printf("output_dims = %dx%dx%d\r\n", H, W, C);

        printf("input(%dx%dx%d):\n", H, W, C);
        for (int i = 0; i < H * W * C; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
        }
        printf("\r\n");
        printf("output(%dx%dx%d):\n", H, W, C);
        for (int i = 0; i < H * W * C; i++) {
            printf("0x%x,\n", (uint8_t)output[i]);
        }
        printf("\r\n");
        printf("Nacc regs:\r\n");
        for (int i = 0; i < 0xFF; i += 4) {
            printf("reg_addr = %x, reg = %x\r\n", i, *(uint32_t *)(NACC0_BASE + i));
        }
    }
#endif

 } else
#endif
  {
scalar_handler:
    riscv_memcpy_s8(output, input, total_size);
#if DEBUG
    if (reshape_layer_num == LAYER_NUM) {
        printf("c reshape layer = %d\r\n", reshape_layer_num);
        printf("basic_input(%d):\n", total_size);
        printf("output_dims = %d\r\n", total_size);

        printf("input(%d):\n", total_size);
        for (int i = 0; i < total_size; i++) {
            printf("0x%x,\n", (uint8_t)input[i]);
        }
        printf("\r\n");
        printf("output(%d):\n", total_size);
        for (int i = 0; i < total_size; i++) {
            printf("0x%x,\n", (uint8_t)output[i]);
        }
        printf("\r\n");
    }
#endif
  }
}

#endif /* #ifdef USE_NACC */
/**
 * @} end of Pooling group
 */
