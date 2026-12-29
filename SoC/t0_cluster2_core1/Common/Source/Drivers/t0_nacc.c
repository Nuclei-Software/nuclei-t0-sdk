/*
 * Copyright (c) 2023 Nuclei Limited. All rights reserved.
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
#include "t0_nacc.h"
#include "nuclei_sdk_hal.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// div for round up
#define DIV_RU(n, d)  (((n) + (d) - 1) / (d))

/**
  * @brief  Initialize NACC.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
int8_t nacc_init(NACC_HandleTypeDef *hnacc)
{
    /* Set default config */
    nacc_set_default_config(hnacc);
    /* Input/Output */
    nacc_in_out_feature_image_config(hnacc);
    /* Kernel */
    nacc_conv_kernel_config(hnacc);
    /* Bias */
    nacc_bias_config(hnacc);
    /* Conv Para */
    nacc_conv_paras_config(hnacc);
    /* Quant */
    nacc_quant_config(hnacc);
    /* DMA Param */
    int8_t ret = nacc_dma_params_init(hnacc);
    return ret;
}

/**
  * @brief  Enable the NACC functions.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_fcn_start(NACC_HandleTypeDef *hnacc)
{
    NACC_FcnOpsTypedef ops = hnacc->FcnOps;
    if (hnacc->Broadcast.data_in_type == 1) {
       hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_DATA_FORM_INT16;
    } else {
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_DATA_FORM_INT16;
    }
    if (hnacc->Broadcast.data_out_type == 1) {
       hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_DATA_OUT_FORM_S16;
    } else {
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_DATA_OUT_FORM_S16;
    }
    switch (ops) {
    case NACC_CONVOLUTION:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_CONV;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_K_UPD_ENABLE;
        break;

    case NACC_DEPTHWISE_CONV:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_DEPWISE_CONV;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_K_UPD_ENABLE;
        break;
    case NACC_RESHAPE:    /* fall through */
    case NACC_POOLING_MAX:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_POOL_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_POOL_MODE_MAX;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        break;
    case NACC_POOLING_AVG:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_POOL_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_POOL_MODE_AVG;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        break;
    case NACC_FULLYCONNECT:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_FULL_CONNECT;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_K_UPD_ENABLE;
        break;
    case NACC_ELEMENT_SUB:  /* fall through */
    case NACC_ELEMENT_ADD:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_NONE;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_K_UPD_ENABLE;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ELEMENT_EN_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ELEMENT_INPUT_QUANT_EN_ENABLE;
        if (hnacc->ConParams.element.element_mode == ELEMENT_MODE_SUB) {
            hnacc->reg->NACC_ELEMENTWISE |= NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_SUB;
        } else {
            hnacc->reg->NACC_ELEMENTWISE |= NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_ADD;
        }
        break;
    case NACC_ELEMENT_MUL:
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_NONE;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FM_UPD_ENABLE;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_K_UPD_ENABLE;

        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ELEMENT_EN_ENABLE;
        if (hnacc->ConParams.element.element_mode == ELEMENT_MODE_MUL_S16_S8) {
            hnacc->reg->NACC_ELEMENTWISE |= NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL_S16_S8;
        } else {
            hnacc->reg->NACC_ELEMENTWISE |= NACC_REG_NACC_ELEMENTWISE_ELEMENTWISE_MODE_MUL;
        }
        break;
    default:
        break;
    }
    /* Enable func */
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_START_ENABLE;
}

/**
  * @brief  Disable the NACC functions.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_fcn_stop(NACC_HandleTypeDef *hnacc)
{
  hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_START_ENABLE;
}

/**
  * @brief  Set Default Config for NACC.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_set_default_config(NACC_HandleTypeDef *hnacc)
{
    /* Set NACC_CTRL to 0 */
    hnacc->reg->NACC_CTRL = 0;

    /* Conv mode set None */
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_MODE_NONE;
    /* Pool mode set None */
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_POOL_MODE_NONE;
    /* Act mode set None */
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ACT_MODE_NONE;

    /* Set NACC_ELEMENTWISE to 0 */
    hnacc->reg->NACC_ELEMENTWISE = 0;
    /* Set NACC_BROADCAST_CTRL to 0 */
    hnacc->reg->NACC_BROADCAST_CTRL = 0;
    /* Set NACC_ACT_PARA to 0 */
    hnacc->reg->NACC_ACT_PARA = 0;
}

/**
  * @brief  Calculate and return the batch size.
  *
  * @param  dividend channel number
  * @param  mem_max_value maximum batch size
  * @param  val limited value
  *
  * @return the batch size
  */
static int nacc_max_divisors(int dividend, int mem_max_value, int val)
{
    int limit = MIN(mem_max_value, MIN(val, dividend));

    for (int i = limit; i >= 1; i--) {
        if (dividend % i == 0) {
            return i;
        }
    }

    return 0;
}

/**
  * @brief  Calculate and return depthwise convolution channel mult.
  *
  * @param  x is 2 raised to the power of n (2^n, n = 0, 1, 2, 3)
  *
  * @return the exponent(n)
  */
static int get_exponent_uint32(uint32_t x)
{
    return 31 - __builtin_clz(x);
}

/**
  * @brief  Calculate and return the broadcast split overflow enbale value.
  *
  * @param  broadcast_num support max bit field(0, 1, 3, 7, 15, 31)
  * @param  para the value to set
  *
  * @retval enable the bit data from bit0
  */
static int nacc_broadcast_over_en(int broadcast_num, int para)
{
    // x % (2 ^ n)  ==  x & (2 ^ n - 1)
    int para_bit_val = para & broadcast_num;
    return (int)((1U << para_bit_val) - 1);
}

/**
  * @brief  Initialize NACC dependent parameters.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
int8_t nacc_dma_params_init(NACC_HandleTypeDef *hnacc)
{
    int32_t k_one_batch_size = 0;
    int32_t k_one_batch_size_max = 0;
    int32_t k_batch_size = 0;
    int32_t k_trans_len = 0;
    int32_t k_trans_end_size = 0;
    int32_t k_trans_offset = 0;
    int32_t k_size_x = 0, k_size_y = 0;
    int32_t k_stride_x = 0, k_stride_y = 0;
    int32_t padding_x = 0, padding_y = 0;
    int32_t fm_trans_len = 0;
    int32_t fm_trans_offset = 0;
    int32_t in_ch_batch_size = 0;
    int32_t in_fm_ch = 0;
    int32_t in_fm_width = 0;
    int32_t in_fm_height = 0;
    int32_t out_fm_ch = 0;
    int32_t out_fm_width = 0;
    int32_t out_fm_height = 0;
    int32_t ifm_trans_end_size = 0;
    int32_t ofm_trans_end_size = 0;
    int32_t dma_out_trans_len = 0;
    int32_t in_dma_offset = 0;
    int32_t dma_in_row_offset = 0;
    int32_t out_dma_offset = 0;
    int32_t temp_res_batch_size = 0;
    int32_t dw_ch_mult_exponent = 0;
    int32_t ifm_mem_base = 0;
    int32_t k_mem_base = 0;
    int32_t core_delay_cycle = 8;

    int32_t bias_mem_base = 0;
    int32_t quant_mult_mem_base = 0;
    int32_t quant_shift_mem_base = 0;

    int32_t out_fm_split_bit = 0;
    int32_t in_fm_split_width = 0;
    int32_t in_fm_split_left_width = 0;
    int32_t in_fm_split_left_len = 0;
    int32_t in_fm_start_split_w_offset = 0;
    int32_t in_fm_mid_split_w_offset = 0;

    int32_t out_fm_split_size = 0;
    int32_t out_fm_split_width = 0;
    int32_t out_fm_split_left_width = 0;
    int32_t out_fm_split_len = 0;
    int32_t out_fm_split_left_len = 0;

    int32_t broadcast_over_en = 0;
    int32_t broadcast_num = 0;
    int32_t broadcast_mode = 0;
    int32_t in_dma_unicast_ov_offset = 0;
    int32_t in_dma_unicast_avg_offset = 0;
    int32_t eu_bias_start_offset = 0;
    int32_t in_fm_start_split_h_offset = 0;
    int32_t in_fm_mid_split_h_ov_offset = 0;
    int32_t in_fm_mid_split_h_avg_offset = 0;
    int32_t out_fm_start_split_h_offset = 0;
    int32_t out_fm_mid_split_h_offset = 0;
    int32_t out_fm_split_ov_height = 0;
    int32_t out_fm_split_avg_height = 0;
    int32_t in_fm_split_width_max = 0;
    int32_t fast_rgb_en = 0;

    int32_t val;

    NACC_FcnOpsTypedef ops = hnacc->FcnOps;

    k_size_x = hnacc->Kernel.dims.w;
    k_size_y = hnacc->Kernel.dims.h;
    k_stride_x = hnacc->Kernel.stride.w;
    k_stride_y = hnacc->Kernel.stride.h;
    padding_x = hnacc->ConParams.padding.w;
    padding_y = hnacc->ConParams.padding.h;

    in_fm_ch = hnacc->InFm.dims.c;
    in_fm_width = hnacc->InFm.dims.w;
    in_fm_height = hnacc->InFm.dims.h;
    out_fm_ch = hnacc->OutFm.dims.c;

    out_fm_width = hnacc->OutFm.dims.w;
    out_fm_height = hnacc->OutFm.dims.h;

    /* nacc_num = 0, 1, 3, 7, 15, 31, nacc_mode = 0, 1, 2 */
    broadcast_num  = hnacc->Broadcast.nacc_num;
    broadcast_mode = hnacc->Broadcast.nacc_mode;
    if ((broadcast_num != 0 && broadcast_num != 1 && broadcast_num != 3 &&
         broadcast_num != 7 && broadcast_num != 15 && broadcast_num != 31)) {
        NSDK_DEBUG("Line[%d] Constraint: broadcast_num should be 0 1 3 7 15 31, actual num is (broadcast_num + 1) = %d!!\r\n", __LINE__, broadcast_num + 1);
        return -1;
    }

    if (broadcast_num == 0 || broadcast_mode > 2) {
      broadcast_mode = 0;
      broadcast_over_en = 0;
    }
    if (broadcast_mode == 0) {
      broadcast_num = 0;
      broadcast_over_en = 0;
    }

    /*
     * see: https://mmuratarat.github.io/2019-01-17/implementing-padding-schemes-of-tensorflow-in-python
     * Note that the division by 2 means that there might be cases when the padding on both sides (top vs bottom, right vs left) are off by one.
     * In this case, the bottom and right sides always get the one additional padded pixel
     *
     * conv_ceil_val = 0, means calculate size matching
     * conv_ceil_val = 1, means should pad one additional padded pixel
     * conv_ceil_val = -1, means should ignore one additional padded pixel
     */
    int32_t conv_ceil_val_x = (out_fm_width - 1) * k_stride_x - (in_fm_width + 2 * padding_x - k_size_x);
    int32_t conv_ceil_val_y = (out_fm_height - 1) * k_stride_y - (in_fm_height + 2 * padding_y - k_size_y);

    int32_t origin_out_fm_ch = out_fm_ch;
    int32_t origin_in_fm_ch = in_fm_ch;

    in_fm_split_width_max = 20;
    if (hnacc->Broadcast.data_in_type == 1) {
      in_fm_ch *= 2;
      in_fm_split_width_max = 10;
    }
    if (hnacc->Broadcast.data_out_type == 1) {
      out_fm_ch *= 2;
    }

    /* NACC memory base configuration */
    bias_mem_base = 511 - DIV_RU(out_fm_ch, 16);  // int8: bias data type is int32, int16: bias data type is  int64
    quant_shift_mem_base = bias_mem_base - DIV_RU(origin_out_fm_ch, 16);
    quant_mult_mem_base = quant_shift_mem_base - DIV_RU(origin_out_fm_ch, 16);

    switch (ops) {
      /* conv */
    case NACC_CONVOLUTION:
        int32_t k_one_batch_size_max_temp = 0;
        in_ch_batch_size = DIV_RU(in_fm_ch, 64);
        for (out_fm_split_bit = 64; out_fm_split_bit > 0; out_fm_split_bit -= 1) {
            if (in_fm_width <= out_fm_split_bit || out_fm_width <= out_fm_split_bit) {
                out_fm_split_size = 0;
                out_fm_split_width = out_fm_width;
                out_fm_split_left_width = out_fm_width;
                out_fm_split_left_len = 0;
            } else {
                out_fm_split_size = DIV_RU(out_fm_width, out_fm_split_bit) - 1;
                out_fm_split_width = out_fm_split_bit;
                if (out_fm_width % out_fm_split_bit == 0) {
                    out_fm_split_left_width = out_fm_split_bit;
                } else {
                    out_fm_split_left_width = out_fm_width % out_fm_split_bit;
                }
                out_fm_split_left_len = out_fm_split_left_width * out_fm_ch;
            }

            if (out_fm_split_size == 0) {
              in_fm_split_width = in_fm_width;
              in_fm_split_left_width = in_fm_width;
            } else {
              in_fm_split_width = (out_fm_split_width - 1) * k_stride_x + k_size_x;
              in_fm_split_left_width = (out_fm_split_left_width - 1) * k_stride_x + k_size_x - padding_x - conv_ceil_val_x;
            }

            ifm_mem_base = 0;
            k_mem_base = MAX(in_fm_split_width, in_fm_split_left_width) * k_size_y; // max is for ceil
            k_one_batch_size_max_temp = (quant_mult_mem_base - k_mem_base) / (k_size_x * k_size_y * in_ch_batch_size);

            if (k_one_batch_size_max_temp <= 0) {
                continue;
            }

            if (broadcast_mode == 1) {
                k_one_batch_size_max = k_one_batch_size_max_temp * (broadcast_num + 1);
                k_one_batch_size = nacc_max_divisors(origin_out_fm_ch, k_one_batch_size_max, 128 * (broadcast_num + 1));
            } else {
                k_one_batch_size_max = k_one_batch_size_max_temp;
                k_one_batch_size = nacc_max_divisors(origin_out_fm_ch, k_one_batch_size_max, 128);
            }

            if (broadcast_mode == 1) {
                eu_bias_start_offset = k_one_batch_size / (broadcast_num + 1);
            } else {
                eu_bias_start_offset = k_one_batch_size;
            }
            if (hnacc->Broadcast.data_in_type == 1) {
                temp_res_batch_size = DIV_RU(eu_bias_start_offset, 8);
            } else {
                temp_res_batch_size = DIV_RU(eu_bias_start_offset, 16);
            }
            k_batch_size = origin_out_fm_ch / k_one_batch_size;
            if (k_one_batch_size <= 0 || k_batch_size >= 1024)
                continue;
            if (origin_in_fm_ch != 3) {
                if ((out_fm_width % out_fm_split_bit >= padding_x) &&
                    (out_fm_split_width * temp_res_batch_size <= 256))
                    break;
            } else {
                if ((out_fm_width % out_fm_split_bit >= padding_x) &&
                    (in_fm_split_width <= in_fm_split_width_max) &&
                    (out_fm_split_size > 0) &&
                    (out_fm_split_width * temp_res_batch_size <= 256))
                    break;
            }
        }
#if 0
        NSDK_DEBUG("out_fm_split_bit = %d k_one_batch_size_max = %d k_one_batch_size = %d k_size_y = %d in_fm_split_width = %d out_fm_split_width = %d k_size_x = %d k_size_y = %d in_ch_batch_size = %d\r\n",
                out_fm_split_bit, k_one_batch_size_max, k_one_batch_size, k_size_y, in_fm_split_width, out_fm_split_width, k_size_x, k_size_y, in_ch_batch_size);
#endif
        if (out_fm_split_bit == 0) {
          NSDK_DEBUG("Line[%d] ops = %d, Constraint: k_one_batch_size_max = %d out_fm_width = %d out_fm_split_bit = %d padding_x = %d!!\r\n", __LINE__, ops, k_one_batch_size_max, out_fm_width, out_fm_split_bit, padding_x);
          return -1;
        }
        /*
         * When input_ch = 3, the fast rgb mode can be used, which offers slightly better performance.
         * However, the fast rgb mode requires certain conditions to be met.
         * If these conditions are not met, it can be switched to the normal conv mode.
         */
        if ((origin_in_fm_ch == 3) &&
            ((k_size_x != k_size_y) ||
            !(k_size_x == 1 || k_size_x == 3 || k_size_x == 7 || k_size_x == 11) ||
            (padding_x != 0 || padding_y != 0))) {
           NSDK_DEBUG("fast rgb disable\r\n");
           fast_rgb_en = 0;
           hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_FAST_RGB_EN;
           hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FAST_RGB_EN_DISABLE;
        } else if (origin_in_fm_ch == 3) {
           fast_rgb_en = 1;
           hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_FAST_RGB_EN_ENABLE;
        }

        if (broadcast_mode == 1) {
          if (fast_rgb_en == 0) {
            in_dma_unicast_ov_offset  = k_mem_base - 1 + k_size_x * k_size_y * (eu_bias_start_offset + 1) * DIV_RU(in_fm_ch, 64);
            in_dma_unicast_avg_offset = k_mem_base - 1 + k_size_x * k_size_y * eu_bias_start_offset * DIV_RU(in_fm_ch, 64);
          } else {
            in_dma_unicast_ov_offset  = k_mem_base - 1 + k_size_y * (eu_bias_start_offset + 1) * DIV_RU(in_fm_ch, 64);
            in_dma_unicast_avg_offset = k_mem_base - 1 + k_size_y * eu_bias_start_offset * DIV_RU(in_fm_ch, 64);
          }
        } else {
            in_dma_unicast_ov_offset  = 0;
            in_dma_unicast_avg_offset = 0;
        }

        k_trans_len = k_size_x * k_size_y * origin_in_fm_ch * k_one_batch_size;
        k_trans_end_size = 1;

        if (in_fm_ch <= 64) {
            if (out_fm_split_size == 0) {
                fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
                ifm_trans_end_size = 1;
            } else {
                fm_trans_len = in_fm_split_width * in_fm_ch;
                ifm_trans_end_size = 1;
            }
        } else {
            fm_trans_len = 64;
            if (out_fm_split_size == 0) {
                ifm_trans_end_size = k_size_y * in_fm_width;
            } else {
                ifm_trans_end_size = in_fm_split_width;
            }
        }

        if (broadcast_mode == 2) {
            out_fm_split_ov_height  = DIV_RU(out_fm_height, (broadcast_num + 1));
            out_fm_split_avg_height = (out_fm_height / (broadcast_num + 1));
        } else {
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if ((out_fm_split_ov_height * k_stride_y) >= padding_y) {
            in_fm_start_split_h_offset = in_fm_ch * ((out_fm_split_ov_height * k_stride_y) - padding_y) * in_fm_width;
        } else {
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch * (out_fm_split_ov_height * k_stride_y) * in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch * (out_fm_split_avg_height * k_stride_y) * in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch * out_fm_split_ov_height * out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch * out_fm_split_avg_height * out_fm_width;
  
       if ((k_one_batch_size == origin_out_fm_ch) &&
           ((eu_bias_start_offset % NACC_DB_WIDTH_IN_BYTE) == 0) &&
           ((k_one_batch_size & broadcast_num) == 0)) {
            ofm_trans_end_size = 1;
            dma_out_trans_len = out_fm_split_width * out_fm_ch;
        } else {
            if (out_fm_split_size == 0) {
                ofm_trans_end_size = out_fm_width;
            } else {
                ofm_trans_end_size = out_fm_split_width;
            }
            if ((broadcast_mode == 1) &&
                (((eu_bias_start_offset % NACC_DB_WIDTH_IN_BYTE) != 0) || ((k_one_batch_size & broadcast_num) != 0))) {
                if (hnacc->Broadcast.data_in_type == 1) {
                    dma_out_trans_len = eu_bias_start_offset * 2;
                } else {
                    dma_out_trans_len = eu_bias_start_offset;
                }
            } else {
                if (hnacc->Broadcast.data_in_type == 1) {
                    dma_out_trans_len = k_one_batch_size * 2;
                } else {
                    dma_out_trans_len = k_one_batch_size;
                }
            }
        }

        fm_trans_offset = in_fm_ch;
        k_trans_offset = origin_in_fm_ch * k_one_batch_size;

        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;

        in_fm_start_split_w_offset =  in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x) - padding_x);
        in_fm_mid_split_w_offset = in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x));
        if (in_fm_ch <= 64) {
            in_fm_split_left_len = in_fm_ch * in_fm_split_left_width;
        } else {
            in_fm_split_left_len = 64;
        }

        break;
    /* depthwise conv */
    case NACC_DEPTHWISE_CONV:
        k_one_batch_size = out_fm_ch / in_fm_ch;
        in_ch_batch_size = DIV_RU(in_fm_ch, 64);
        dw_ch_mult_exponent = get_exponent_uint32(k_one_batch_size);
        int32_t dw_ch_mult = (1 << dw_ch_mult_exponent);
        if (dw_ch_mult_exponent > 3 ||
           k_one_batch_size != dw_ch_mult ||
           (in_fm_ch & (k_one_batch_size - 1)) != 0) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: dw_ch_mult_exponent(%d) should <=3, and in_fm_ch(%d) should be divisible by dw_ch_mult(%d)!!\r\n",
            __LINE__, ops, dw_ch_mult_exponent, in_fm_ch, dw_ch_mult);
            return -1;
        }

        bias_mem_base = 511 - (DIV_RU(in_fm_ch, 16) * dw_ch_mult);
        quant_shift_mem_base = bias_mem_base - (DIV_RU(origin_in_fm_ch, 16) * dw_ch_mult);
        quant_mult_mem_base = quant_shift_mem_base - (DIV_RU(origin_in_fm_ch, 16) * dw_ch_mult);
        for (out_fm_split_bit = 64; out_fm_split_bit > 0; out_fm_split_bit -= 1) {    
            if (in_fm_width <= out_fm_split_bit || out_fm_width <= out_fm_split_bit) {
                out_fm_split_size = 0;
                out_fm_split_width = out_fm_width;
                out_fm_split_left_width = out_fm_width;
            } else {
                out_fm_split_size = DIV_RU(out_fm_width, out_fm_split_bit) - 1;
                out_fm_split_width = out_fm_split_bit;
                if (out_fm_width % out_fm_split_bit == 0) {
                    out_fm_split_left_width = out_fm_split_bit;
                } else {
                    out_fm_split_left_width = out_fm_width % out_fm_split_bit;
                }
            }
            if (out_fm_split_size == 0) {
                in_fm_split_width = in_fm_width;
                in_fm_split_left_width = in_fm_width;
            } else {
                in_fm_split_width = (out_fm_split_width - 1) * k_stride_x + k_size_x;
                in_fm_split_left_width = (out_fm_split_left_width - 1) * k_stride_x + k_size_x - padding_x - conv_ceil_val_x;
            }
            /* NACC memory base configuration */
            ifm_mem_base = 0;
            k_mem_base = MAX(in_fm_split_width, in_fm_split_left_width) * k_size_y; // max is for ceil
            if ((k_mem_base + k_size_x * k_size_y * k_one_batch_size * in_ch_batch_size < quant_mult_mem_base) &&
               (out_fm_width % out_fm_split_bit >= padding_x) &&
               (out_fm_split_width * k_one_batch_size < 256))
                break;
        }

        if (out_fm_split_bit == 0) {
            NSDK_DEBUG("Line[%d] ops = %d Constraint: memory overflow!!\r\n", __LINE__, ops);
            return -1;
        }

        if (out_fm_ch == 64 && k_one_batch_size == 1) {
            dma_out_trans_len = out_fm_split_width * out_fm_ch;
        } else {
            dma_out_trans_len = out_fm_ch;
        }

        if (out_fm_ch == 64 && k_one_batch_size == 1) {
            ofm_trans_end_size = 1;
        } else {
            ofm_trans_end_size = out_fm_split_width;
        }

        k_batch_size = 1;
        k_trans_len = k_size_x * k_size_y * origin_in_fm_ch * k_one_batch_size;
        if (in_fm_ch <= 64) {
            if (out_fm_split_size == 0) {
                fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
                ifm_trans_end_size = 1;
            } else {
                fm_trans_len = in_fm_split_width * in_fm_ch;
                ifm_trans_end_size = 1;
            }
        } else {
            if (out_fm_split_size == 0) {
                ifm_trans_end_size = k_size_y * in_fm_width;
            } else {
                ifm_trans_end_size = in_fm_split_width;
            }
            fm_trans_len = 64;
        }

        if (out_fm_split_size == 0) {
            out_fm_split_len = 0;
            out_fm_split_left_len = 0;
        } else {
            out_fm_split_len = out_fm_split_width * out_fm_ch;
            out_fm_split_left_len = out_fm_split_left_width * out_fm_ch;
        }

        k_trans_end_size = 1;

        fm_trans_offset = in_fm_ch;
        k_trans_offset = origin_in_fm_ch * k_one_batch_size;
        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;

        in_fm_start_split_w_offset =  in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x) - padding_x);
        in_fm_mid_split_w_offset = in_fm_ch * (in_fm_split_width - (k_size_x - k_stride_x));
        if (in_fm_ch <= 64) {
            in_fm_split_left_len = in_fm_ch * in_fm_split_left_width;
        } else {
            in_fm_split_left_len = 64;
        }
  
        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if (broadcast_mode == 2) {
            out_fm_split_ov_height  = DIV_RU(out_fm_height, (broadcast_num + 1));
            out_fm_split_avg_height = (out_fm_height / (broadcast_num + 1));
        } else {
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if ((out_fm_split_ov_height * k_stride_y) >= padding_y) {
            in_fm_start_split_h_offset = in_fm_ch * ((out_fm_split_ov_height * k_stride_y) - padding_y) * in_fm_width;
        } else {
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch * (out_fm_split_ov_height * k_stride_y) * in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch * (out_fm_split_avg_height * k_stride_y) * in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch * out_fm_split_ov_height * out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch * out_fm_split_avg_height * out_fm_width;

        break;
    /* pool */
    case NACC_RESHAPE:     /* fall through */
    case NACC_POOLING_MAX: /* fall through */
    case NACC_POOLING_AVG:
        k_one_batch_size = 1;
        k_batch_size = 1;

        if (out_fm_ch != in_fm_ch) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: out_fm_ch(%d) should equal in_fm_ch(%d)!!\r\n", __LINE__, ops, out_fm_ch, in_fm_ch);
            return -1;
        }

        if (!((k_size_x > padding_x) && (k_size_y > padding_y))) {
          NSDK_DEBUG("Line[%d] ops = %d, Constraint: Not support k_size_x(%d) > padding_x(%d), k_size_y(%d) should greater than padding_y(%d)\r\n", __LINE__, ops, k_size_x, padding_x, k_size_y, padding_y);
          return -1;
        }
        if (in_fm_ch == 64) {
            ofm_trans_end_size = 1;
            dma_out_trans_len = out_fm_width * in_fm_ch;
        } else {
            ofm_trans_end_size = out_fm_width;
            dma_out_trans_len = in_fm_ch;
        }
        if (in_fm_ch <= 64) {
            fm_trans_len = k_size_y * in_fm_width * in_fm_ch;
        } else {
            fm_trans_len = 64;
        }
        in_ch_batch_size = DIV_RU(in_fm_ch, 64);
        fm_trans_offset = in_fm_ch;
        out_dma_offset = out_fm_ch * out_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        in_dma_offset = in_fm_ch * k_stride_y * in_fm_width;
        if (in_fm_ch <= 64) {
            ifm_trans_end_size = 1;
        } else {
            ifm_trans_end_size = k_size_y * in_fm_width;
        }
        in_fm_split_width = in_fm_width;
        in_fm_split_left_width = in_fm_width;      
        out_fm_split_size = 0;
        out_fm_split_left_width = out_fm_width;   
        out_fm_split_width = out_fm_width; 

        /* NACC memory base configuration */
        ifm_mem_base = 0;
        k_mem_base = k_size_y * in_fm_width;
        bias_mem_base = 511;
        quant_shift_mem_base = bias_mem_base;
        quant_mult_mem_base = quant_shift_mem_base;
        if (k_mem_base > quant_mult_mem_base) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: memory overflow! in_fm_width(%d) * k_size_y(%d) > quant_mult_mem_base(%d)\r\n", __LINE__, ops, in_fm_width, k_size_y, quant_mult_mem_base);
            return -1;
        }

        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if (broadcast_mode == 2) {
            out_fm_split_ov_height  = DIV_RU(out_fm_height, (broadcast_num + 1));
            out_fm_split_avg_height = (out_fm_height / (broadcast_num + 1));
        } else {
            out_fm_split_ov_height  = out_fm_height; 
            out_fm_split_avg_height = out_fm_height;
        } 
  
        if ((out_fm_split_ov_height * k_stride_y) >= padding_y) {
            in_fm_start_split_h_offset = in_fm_ch * ((out_fm_split_ov_height * k_stride_y) - padding_y) * in_fm_width;
        } else {
            in_fm_start_split_h_offset = 0;
        }
        in_fm_mid_split_h_ov_offset  = in_fm_ch * (out_fm_split_ov_height * k_stride_y) * in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch * (out_fm_split_avg_height * k_stride_y) * in_fm_width;
        out_fm_start_split_h_offset  = out_fm_ch * out_fm_split_ov_height * out_fm_width;
        out_fm_mid_split_h_offset    = out_fm_ch * out_fm_split_avg_height * out_fm_width;
  
        break;
    /* fully connect */
    case NACC_FULLYCONNECT:
        in_fm_split_width = in_fm_width;
        in_fm_split_left_width = in_fm_width;
        out_fm_split_size = 0;
        out_fm_split_left_width = out_fm_width;   
        out_fm_split_width = out_fm_width;       
        
        int32_t full_ker_size = in_fm_width * DIV_RU(in_fm_ch, 64) - 1;
        val = NACC_REG_NACC_FULL_CONV_PARA_FULL_KER_SIZE(full_ker_size);
        hnacc->reg->NACC_FULL_CONV_PARA = val;
  
        k_trans_len = in_fm_width * origin_in_fm_ch;
        fm_trans_len = in_fm_width * in_fm_ch;
        /* NACC memory base configuration */
        bias_mem_base = 511 - DIV_RU(out_fm_ch, 16);
        quant_shift_mem_base = bias_mem_base;
        quant_mult_mem_base = quant_shift_mem_base;
        ifm_mem_base = 0;
        k_mem_base   = in_fm_width * DIV_RU(in_fm_ch, 64);
        k_one_batch_size_max = quant_mult_mem_base / k_mem_base - 1;
        if (k_one_batch_size_max <= 0) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: memory overflow k_one_batch_size_max = %d k_mem_base = %d quant_mult_mem_base = %d!!\r\n", __LINE__, ops, k_one_batch_size_max, k_mem_base, quant_mult_mem_base);
            return -1;
        }
        if (broadcast_mode == 1) {
            k_one_batch_size_max *= (broadcast_num + 1);
            k_one_batch_size = nacc_max_divisors(origin_out_fm_ch, k_one_batch_size_max, 128 * (broadcast_num + 1));
        } else {
            k_one_batch_size = nacc_max_divisors(origin_out_fm_ch, k_one_batch_size_max, 128);
        }

        k_batch_size = origin_out_fm_ch / k_one_batch_size;
        if (k_one_batch_size <= 0 || k_batch_size >= 1024)
            return -1;
        k_trans_end_size = k_one_batch_size;
        ifm_trans_end_size = 1;
        ofm_trans_end_size = 1;
  
        k_trans_offset = in_fm_width * in_fm_height * origin_in_fm_ch;
        if (in_fm_ch % 64 == 0) {
            fm_trans_offset = 64;
        } else {
            fm_trans_offset = in_fm_ch & 0x3f;
        }

        in_dma_offset = in_fm_ch * in_fm_width;
        out_dma_offset = 0;

        if (hnacc->Broadcast.data_in_type == 1) {
          temp_res_batch_size = DIV_RU(k_one_batch_size, 8);
        } else {
          temp_res_batch_size = DIV_RU(k_one_batch_size, 16);
        }
        in_ch_batch_size = 1;

        if (broadcast_mode == 0) {
            eu_bias_start_offset = k_one_batch_size;
        } else {
            eu_bias_start_offset = k_one_batch_size / (broadcast_num + 1);
        }

        in_dma_unicast_ov_offset  = k_mem_base - 1 + (full_ker_size + 1) * (eu_bias_start_offset + 1);
        in_dma_unicast_avg_offset = k_mem_base - 1 + (full_ker_size + 1) * eu_bias_start_offset;

        out_fm_split_ov_height  = out_fm_height;
        out_fm_split_avg_height = out_fm_height;
  
        in_fm_start_split_h_offset   = 0;
        in_fm_mid_split_h_ov_offset  = 0;
        in_fm_mid_split_h_avg_offset = 0;
        out_fm_start_split_h_offset  = 0;
        out_fm_mid_split_h_offset    = 0;

        if (hnacc->Broadcast.data_out_type == 1) {
            dma_out_trans_len = eu_bias_start_offset * 2;
        } else {
            dma_out_trans_len = eu_bias_start_offset;
        }

        break;

    case NACC_ELEMENT_MUL:    /* fall through */
    case NACC_ELEMENT_SUB:    /* fall through */
    case NACC_ELEMENT_ADD:
        for (out_fm_split_bit = 250; out_fm_split_bit > 0; out_fm_split_bit -= 1) {
            if (in_fm_width <= out_fm_split_bit  || out_fm_width <= out_fm_split_bit) {
                out_fm_split_size = 0;
                out_fm_split_width = out_fm_width;
                out_fm_split_left_width = out_fm_width;
                out_fm_split_len   = 0;
            } else {
                out_fm_split_size = DIV_RU(out_fm_width, out_fm_split_bit) - 1;
                out_fm_split_width = out_fm_split_bit;
                if (out_fm_width % out_fm_split_bit == 0) {
                    out_fm_split_left_width = out_fm_split_bit;
                } else {
                    out_fm_split_left_width = out_fm_width % out_fm_split_bit;
                }
                out_fm_split_len = out_fm_split_width * out_fm_ch;
            }
            out_fm_split_left_len = out_fm_split_left_width * out_fm_ch;
            if (out_fm_split_size != 0 || out_fm_split_left_len >= 65535) {
                NSDK_DEBUG("Line[%d] ops = %d, Constraint: in_fm_width(%d), out_fm_split_left_len(%d)!!\r\n", __LINE__, ops, in_fm_width, out_fm_split_left_len);
                return -1;
            }
            if (out_fm_split_size == 0) {
                in_fm_split_width = in_fm_width;
                in_fm_split_left_width = in_fm_width;
            } else {
                in_fm_split_width = out_fm_split_width;
                in_fm_split_left_width = out_fm_split_left_width;
            }
            /* NACC memory base configuration */
            ifm_mem_base = 0;
            k_mem_base = in_fm_split_width;
            bias_mem_base = 511;
            quant_shift_mem_base = bias_mem_base;
            quant_mult_mem_base = quant_shift_mem_base;
            if (k_mem_base * 2 < quant_mult_mem_base)
                break;
        }
        if (out_fm_split_bit <= 0) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: memory overflow!!\r\n", __LINE__, ops);
            return -1;
        }

        in_dma_unicast_ov_offset  = 0;
        in_dma_unicast_avg_offset = 0;
        eu_bias_start_offset      = 0;
  
        if (broadcast_mode == 2) {
            out_fm_split_ov_height  = DIV_RU(out_fm_height, (broadcast_num + 1));
            out_fm_split_avg_height = (out_fm_height / (broadcast_num + 1));
        } else {
            out_fm_split_ov_height  = out_fm_height;
            out_fm_split_avg_height = out_fm_height;
        }

        in_fm_start_split_h_offset  = in_fm_ch * out_fm_split_ov_height * in_fm_width;
        in_fm_mid_split_h_ov_offset = in_fm_ch * out_fm_split_ov_height * in_fm_width;
        in_fm_mid_split_h_avg_offset = in_fm_ch * out_fm_split_avg_height * in_fm_width;
        out_fm_start_split_h_offset = out_fm_ch * out_fm_split_ov_height * out_fm_width;
        out_fm_mid_split_h_offset   = out_fm_ch * out_fm_split_avg_height * out_fm_width;

        if (in_fm_ch <= 64) {
            k_trans_end_size = 1;
            ifm_trans_end_size = 1;
            k_trans_len = in_fm_split_width * in_fm_ch;
            fm_trans_len = in_fm_split_width * in_fm_ch;
            in_fm_split_left_len  = in_fm_ch * in_fm_split_left_width;
        } else {
            k_trans_end_size = in_fm_split_width;
            ifm_trans_end_size = in_fm_split_width;
            k_trans_len = 64;
            fm_trans_len = 64;
            in_fm_split_left_len  = 64;
        }

        /*
        * broadcast(nhwc)
        * element_broadcast_mode = -1, means no broadcast
        * element_broadcast_mode = 0, means broadcast_fm_ch   (eg: in1_dims = (28, 28, 32), in2_dims = (1, 1, 32))
        * element_broadcast_mode = 1, means broadcast_fm_w_ch (eg: in1_dims = (28, 28, 32), in2_dims = (1, 28, 32)
        * element_broadcast_mode = 2, means broadcast_fm_h_ch (eg: in1_dims = (28, 28, 32), in2_dims = (28, 1, 32)
        * element_broadcast_mode = 3, means broadcast_fix_data(eg: in1_dims = (28, 28, 32), in2_dims = (1, 1, 1)
        * //element_broadcast_mode = 4, means broadcast_fm_w    (eg: in1_dims = (28, 28, 32), in2_dims = (1, 28, 1)
        * //element_broadcast_mode = 5, means broadcast_fm_h    (eg: in1_dims = (28, 28, 32), in2_dims = (28, 1, 1)
        * //element_broadcast_mode = 6, means broadcast_fm_w_h  (eg: in1_dims = (28, 28, 32), in2_dims = (28, 28, 1)
        */
        int32_t element_broadcast_mode = hnacc->ConParams.element.element_broadcast_mode;
        if (element_broadcast_mode != -1) {
           hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_BROADCAST_ELEMENT_ENABLE;
           hnacc->reg->NACC_BROADCAST_CTRL |= NACC_REG_NACC_BROADCAST_CTRL_ELEMENT_BROADCAST_MODE(element_broadcast_mode);

           if (element_broadcast_mode == 0 || element_broadcast_mode == 3) {
              k_trans_end_size = 1;
              k_trans_len = in_fm_ch;
           } else if (element_broadcast_mode == 2) {
              k_trans_end_size = 1;
              k_trans_len = 64;
           } else if (element_broadcast_mode >= 4) {
              /* Note:  element_broadcast_mode = 4,5,6 currently not supported */
              NSDK_DEBUG("Line[%d] ops = %d, Constraint: ELEMENT BROADCAST_MODE = %d, currently not supported!\r\n", __LINE__, ops, element_broadcast_mode);
              return -1;
           }
           /* only no broadcast/broadcast_fm_ch/broadcast_fix_data support split mode */
           if (out_fm_split_size != 0 && !(element_broadcast_mode == 0 || element_broadcast_mode == 3)) {
              NSDK_DEBUG("Line[%d] ops = %d, Constraint: element_broadcast_mode = %d, not support split mode!\r\n", __LINE__, ops, element_broadcast_mode);
              return -1;
           }
        }

        k_trans_offset = in_fm_ch;
        fm_trans_offset = in_fm_ch;
  
        if ((in_fm_ch == 64) && (hnacc->ConParams.element.element_mode != ELEMENT_MODE_MUL_S16_S8)) {
          ofm_trans_end_size = 1;
          if ((hnacc->Broadcast.data_in_type == 1) && (hnacc->Broadcast.data_out_type == 0)) {
             dma_out_trans_len = out_fm_split_width * 32;
          } else {
             dma_out_trans_len = out_fm_split_width * 64;
          }

        } else {
          ofm_trans_end_size = out_fm_split_width;
          if ((hnacc->Broadcast.data_in_type == 1) && (hnacc->Broadcast.data_out_type == 0)) {
             dma_out_trans_len = 32;
          } else {
             dma_out_trans_len = 64;
          }
        }

        in_dma_offset = in_fm_ch * in_fm_width;
        out_dma_offset = out_fm_ch * out_fm_width;
        dma_in_row_offset = in_fm_ch * in_fm_width;
        in_fm_start_split_w_offset = in_fm_ch * in_fm_split_width;
        in_fm_mid_split_w_offset = in_fm_ch * in_fm_split_left_width;

        k_one_batch_size = 1;
        temp_res_batch_size = 1;
        in_ch_batch_size = DIV_RU(in_fm_ch, 64);
        k_batch_size = 1;

        break;
    /* mat mult */
    case NACC_MAT_MULT:
        NSDK_DEBUG("Line[%d] NACC_MAT_MULT mode is not implemented!!\r\n", __LINE__);
        return -1;
    default:
        break;
    }

    if (ops == NACC_CONVOLUTION ||
        ops == NACC_DEPTHWISE_CONV) {
        /*
        * Usually, nacc support the situation where the values of out_fm_height and out_fm_weight are exactly the same as the calculated values.
        * However, nacc also support the case where both the height and width should be filled one additional padded pixel or ignore one more pixel, even though in this case the pad parameter is 0.
        * In all other cases, it is not supported.
        */
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_CONV_CEIL_EN_ENABLE;
        if (conv_ceil_val_x > 1 || conv_ceil_val_y > 1 ||
            k_stride_x > 3 || k_stride_y > 3) {
            NSDK_DEBUG("Line[%d] ops = %d, Constraint: the conv_ceil_val(%d, %d), stride(%d, %d) \r\n", __LINE__, ops,
                    conv_ceil_val_x, conv_ceil_val_y, k_stride_x, k_stride_y);
            return -1;
        }

        if (fast_rgb_en == 1) {
            if (((conv_ceil_val_x == 1) && (conv_ceil_val_y == 1) && (k_size_x == 3 && k_size_y == 3) && (k_stride_x == 2 && k_stride_y == 2))) {
                hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_CONV_CEIL_EN_ENABLE;
            }
        }
    }

    if (broadcast_mode != 0) {
        int32_t broadcast_batches = 0;
        if (broadcast_mode == 1) {
            broadcast_batches = k_one_batch_size;
        } else if (broadcast_mode == 2) {
            broadcast_batches = out_fm_height;
        }
        if (broadcast_batches < (broadcast_num + 1)) {
            // NSDK_DEBUG("Line[%d] ops = %d, Constraint: broadcast_mode: %d, broadcast_batches(%d) should >= (broadcast_num + 1)(%d)!!\r\n", __LINE__, ops, broadcast_mode, broadcast_batches, broadcast_num + 1);
            broadcast_num = 0;
            broadcast_mode = 0;
            broadcast_over_en = 0;
            /*
            * If the constraints are not met, we can adopt the single-core mode,
            * and then the relevant parameters need to be recalculated.
            */
            hnacc->Broadcast.nacc_num = 0;
            hnacc->Broadcast.nacc_mode = 0;
            return nacc_dma_params_init(hnacc);
        }
        /* broadcast_num = 0, 1, 3, 7, 15, 31 */
        broadcast_over_en = nacc_broadcast_over_en(broadcast_num, broadcast_batches);
    }

    val = NACC_REG_NACC_CONV_K_TRANS_LEN_K_TRANS_LEN(k_trans_len);
    hnacc->reg->NACC_CONV_K_TRANS_LEN = val;

    val = NACC_REG_NACC_CONV_FM_TRANS_LEN_FM_TRANS_LEN(fm_trans_len);
    hnacc->reg->NACC_CONV_FM_TRANS_LEN = val;

    val = NACC_REG_NACC_DMA_OUT_TRANS_LEN_DMA_OUT_TRANS_LEN(dma_out_trans_len);
    hnacc->reg->NACC_DMA_OUT_TRANS_LEN = val;

    val = NACC_REG_NACC_DMA_OFFSET_IN_DMA_OFFSET(in_dma_offset);
    hnacc->reg->NACC_DMA_OFFSET = val;

    val = NACC_REG_NACC_DMA_OFFSET2_OUT_DMA_OFFSET(out_dma_offset);
    hnacc->reg->NACC_DMA_OFFSET2 = val;

    val = NACC_REG_NACC_DMA_OFFSET1_IN_DMA_ROW_OFFSET(dma_in_row_offset);
    hnacc->reg->NACC_DMA_OFFSET1 = val;

    val = NACC_REG_NACC_DMA_PARA1_IFM_TRANS_END_SIZE(ifm_trans_end_size) |
          NACC_REG_NACC_DMA_PARA1_K_TRANS_END_SIZE(k_trans_end_size);
    hnacc->reg->NACC_DMA_PARA1 = val;

    val = NACC_REG_NACC_DMA_PARA2_FM_TRANS_OFFSET(fm_trans_offset);
    hnacc->reg->NACC_DMA_PARA2 = val;

    val = NACC_REG_NACC_DMA_PARA4_K_TRANS_OFFSET(k_trans_offset);
    hnacc->reg->NACC_DMA_PARA4 = val;

    val = NACC_REG_NACC_DMA_PARA3_OFM_TRANS_END_SIZE(ofm_trans_end_size) |
          NACC_REG_NACC_DMA_PARA3_DW_CH_MULT(dw_ch_mult_exponent);
    hnacc->reg->NACC_DMA_PARA3 = val;

    val = NACC_REG_NACC_BATCH_SIZE_IN_CH_BATCH_SIZE(in_ch_batch_size) |
          NACC_REG_NACC_BATCH_SIZE_K_ONE_BATCH_SIZE(k_one_batch_size) |
          NACC_REG_NACC_BATCH_SIZE_TEMP_RES_BATCH_SIZE(temp_res_batch_size);

    hnacc->reg->NACC_BATCH_SIZE = val;

    /* NACC memory base configuration */
    val = NACC_REG_NACC_MEM_RANGE_IFM_MEM_BASE(ifm_mem_base) |
          NACC_REG_NACC_MEM_RANGE_K_MEM_BASE(k_mem_base) |
          NACC_REG_NACC_MEM_RANGE_CORE_DELAY_CYCLE(core_delay_cycle) |
          NACC_REG_NACC_MEM_RANGE_K_BATCH_SIZE(k_batch_size);
    hnacc->reg->NACC_MEM_RANGE = val;

    val = NACC_REG_NACC_PARA_MEM_RANGE_QUANT_MULT_MEM_BASE(quant_mult_mem_base) |
          NACC_REG_NACC_PARA_MEM_RANGE_QUANT_SHIFT_MEM_BASE(quant_shift_mem_base) |
          NACC_REG_NACC_PARA_MEM_RANGE_BIAS_MEM_BASE(bias_mem_base);
    hnacc->reg->NACC_PARA_MEM_RANGE = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_WIDTH(in_fm_split_width) |
          NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_WIDTH(in_fm_split_left_width) |
          NACC_REG_NACC_IN_FM_SPLIT_IN_FM_SPLIT_LEFT_LEN(in_fm_split_left_len);
    hnacc->reg->NACC_IN_FM_SPLIT = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET_IN_FM_START_SPLIT_W_OFFSET(in_fm_start_split_w_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_W_OFFSET = val;

    val = NACC_REG_NACC_IN_FM_SPLIT_W_OFFSET1_IN_FM_MID_SPLIT_W_OFFSET(in_fm_mid_split_w_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_W_OFFSET1 = val;

    val = NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_SIZE(out_fm_split_size) |
          NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_WIDTH(out_fm_split_width) |
          NACC_REG_NACC_OUT_FM_SPLIT_OUT_FM_SPLIT_LEFT_WIDTH(out_fm_split_left_width);
    hnacc->reg->NACC_OUT_FM_SPLIT = val;

    val = NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEN(out_fm_split_len) |
          NACC_REG_NACC_OUT_FM_SPLIT_LEN_OUT_FM_SPLIT_LEFT_LEN(out_fm_split_left_len);
    hnacc->reg->NACC_OUT_FM_SPLIT_LEN = val;

    val = NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_OV_OFFSET (in_dma_unicast_ov_offset)  |
          NACC_REG_NACC_BROADCAST_DMA_IN_DMA_UNICAST_AVG_OFFSET(in_dma_unicast_avg_offset) |
          NACC_REG_NACC_BROADCAST_DMA_EU_BIAS_START_OFFSET(eu_bias_start_offset);
    hnacc->reg->NACC_BROADCAST_DMA = val; 
    val = NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_MODE(broadcast_mode) |
          NACC_REG_NACC_BROADCAST_CTRL_BROADCAST_NUM(broadcast_num);
    hnacc->reg->NACC_BROADCAST_CTRL |= val;
    val = NACC_REG_NACC_BROADCAST_CTRL1_BROADCAST_OVER_EN (broadcast_over_en);
    hnacc->reg->NACC_BROADCAST_CTRL1 = val; 
    val = NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_OV_HEIGHT  (out_fm_split_ov_height) |
          NACC_REG_NACC_BROADCAST_SPLIT_OUT_FM_SPLIT_AVG_HEIGHT (out_fm_split_avg_height);
    hnacc->reg->NACC_BROADCAST_SPLIT = val;       
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET_IN_FM_START_SPLIT_H_OFFSET(in_fm_start_split_h_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET = val;   
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET1_IN_FM_MID_SPLIT_H_OV_OFFSET(in_fm_mid_split_h_ov_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET1 = val; 
    val = NACC_REG_NACC_IN_FM_SPLIT_H_OFFSET2_IN_FM_MID_SPLIT_H_AVG_OFFSET(in_fm_mid_split_h_avg_offset);
    hnacc->reg->NACC_IN_FM_SPLIT_H_OFFSET2 = val;      
    val = NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET_OUT_FM_START_SPLIT_H_OFFSET(out_fm_start_split_h_offset);
    hnacc->reg->NACC_OUT_FM_SPLIT_H_OFFSET = val; 
    val = NACC_REG_NACC_OUT_FM_SPLIT_H_OFFSET1_OUT_FM_MID_SPLIT_H_OFFSET(out_fm_mid_split_h_offset);
    hnacc->reg->NACC_OUT_FM_SPLIT_H_OFFSET1 = val; 

    return 0;
}

/**
  * @brief  Set the starting address of Bias data
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  addrL the starting address low 32bits of Bias data
  * @param  addrH the starting address high 32bits of Bias data
  */
void nacc_set_bias_start_addr(NACC_HandleTypeDef *hnacc, uint32_t addrL, uint32_t addrH)
{
    hnacc->reg->NACC_BIAS_DMA_ADDR = addrL;
    hnacc->reg->NACC_BIAS_DMA_ADDR_H = addrH;
}

/**
  * @brief  Bias Configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_bias_config(NACC_HandleTypeDef *hnacc)
{
    if (hnacc->Bias.bias_en == NACC_REG_NACC_CTRL_BIAS_EN_DISABLE) {
        return;
    }

    nacc_set_bias_start_addr(hnacc, hnacc->Bias.addrL, hnacc->Bias.addrH);
    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_BIAS_EN_ENABLE;
}

/**
  * @brief  Quant params Configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_quant_config(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    if (hnacc->QuantParams.quant_en == NACC_REG_NACC_CTRL_QUANT_EN_DISABLE)
        return;

    val = NACC_REG_NACC_ELEMENT_QUANT1_MULT_IN_ELEMENT_MULT1(hnacc->ConParams.element.input_1_mult);
    hnacc->reg->NACC_ELEMENT_QUANT1_MULT = val;
    val = NACC_REG_NACC_ELEMENT_QUANT1_SHIFT_IN_ELEMENT_SHIFT1(hnacc->ConParams.element.input_1_shift);
    hnacc->reg->NACC_ELEMENT_QUANT1_SHIFT = val;
    val = NACC_REG_NACC_ELEMENT_QUANT2_MULT_IN_ELEMENT_MULT2(hnacc->ConParams.element.input_2_mult);
    hnacc->reg->NACC_ELEMENT_QUANT2_MULT = val;
    val = NACC_REG_NACC_ELEMENT_QUANT2_SHIFT_IN_ELEMENT_SHIFT2(hnacc->ConParams.element.input_2_shift);
    hnacc->reg->NACC_ELEMENT_QUANT2_SHIFT = val;

    hnacc->reg->NACC_QUANT_MUL_DMA_ADDR = hnacc->QuantParams.mult_addrL;
	hnacc->reg->NACC_QUANT_MUL_DMA_ADDR_H = hnacc->QuantParams.mult_addrH;
    hnacc->reg->NACC_QUANT_SHIFT_DMA_ADDR = hnacc->QuantParams.shift_addrL;
	hnacc->reg->NACC_QUANT_SHIFT_DMA_ADDR_H = hnacc->QuantParams.shift_addrH;
    hnacc->reg->NACC_FIX_QUANT_MULT = hnacc->QuantParams.mult_val;
    hnacc->reg->NACC_FIX_QUANT_SHIFT = hnacc->QuantParams.shift_val;

    hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_QUANT_EN_ENABLE;
}

/**
  * @brief  Set the starting address of feature Image data
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  addrL the starting address low 32bits of feature image data
  * @param  addrH the starting address high 32bits of feature image data
  */
void nacc_set_in_feature_image_start_addr(NACC_HandleTypeDef *hnacc, uint32_t addrL, uint32_t addrH)
{
    hnacc->reg->NACC_IN_FM_DMA_ADDR = addrL;
    hnacc->reg->NACC_IN_FM_DMA_ADDR_H = addrH;
}

/**
  * @brief  Set the starting address of calculation result data
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  addrL the starting address low 32bits of calculation result data
  * @param  addrH the starting address high 32bits of calculation result data
  */
void nacc_set_out_feature_image_start_addr(NACC_HandleTypeDef *hnacc, uint32_t addrL, uint32_t addrH)
{
    hnacc->reg->NACC_OUT_DMA_ADDR = addrL;
    hnacc->reg->NACC_OUT_DMA_ADDR_H = addrH;
}

/**
  * @brief  Input/Output feature image configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_in_out_feature_image_config(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    nacc_set_in_feature_image_start_addr(hnacc, hnacc->InFm.addrL, hnacc->InFm.addrH);
    val = NACC_REG_NACC_IN_FM_IN_FM_WIDTH(hnacc->InFm.dims.w) |
          NACC_REG_NACC_IN_FM_IN_FM_HEIGHT(hnacc->InFm.dims.h);
    hnacc->reg->NACC_IN_FM = val;

    nacc_set_out_feature_image_start_addr(hnacc, hnacc->OutFm.addrL, hnacc->OutFm.addrH);
    val = NACC_REG_NACC_OUT_FM_OUT_FM_WIDTH(hnacc->OutFm.dims.w) |
          NACC_REG_NACC_OUT_FM_OUT_FM_HEIGHT(hnacc->OutFm.dims.h);
    hnacc->reg->NACC_OUT_FM = val;

    val = NACC_REG_NACC_FM_CH_IN_FM_CH(hnacc->InFm.dims.c) |
          NACC_REG_NACC_FM_CH_OUT_FM_CH(hnacc->OutFm.dims.c);
    hnacc->reg->NACC_FM_CH = val;
}

/**
  * @brief  Set the starting address of kernel data
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  addrL the starting address low 32bits of kernel data
  * @param  addrH the starting address high 32bits of kernel data
  */
void nacc_set_conv_kernel_start_addr(NACC_HandleTypeDef *hnacc, uint32_t addrL, uint32_t addrH)
{
    hnacc->reg->NACC_IN_K_DMA_ADDR = addrL;
    hnacc->reg->NACC_IN_K_DMA_ADDR_H = addrH;
}
/**
  * @brief  Convolution kernel configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_conv_kernel_config(NACC_HandleTypeDef *hnacc)
{
    nacc_set_conv_kernel_start_addr(hnacc, hnacc->Kernel.addrL, hnacc->Kernel.addrH);
    uint32_t k_size_xy = (hnacc->Kernel.dims.w) * (hnacc->Kernel.dims.h) - 1;

    uint32_t val = NACC_REG_NACC_KERNEL_K_SIZE_X(hnacc->Kernel.dims.w) |
                   NACC_REG_NACC_KERNEL_K_SIZE_Y(hnacc->Kernel.dims.h) |
                   NACC_REG_NACC_KERNEL_K_SIZE_XY(k_size_xy) |
                   NACC_REG_NACC_KERNEL_K_STRIDE_X(hnacc->Kernel.stride.w) |
                   NACC_REG_NACC_KERNEL_K_STRIDE_Y(hnacc->Kernel.stride.h) |
                   NACC_REG_NACC_KERNEL_K_DILATION_X(hnacc->Kernel.dilation.w) |
                   NACC_REG_NACC_KERNEL_K_DILATION_Y(hnacc->Kernel.dilation.h);
    hnacc->reg->NACC_KERNEL = val;
}

/**
  * @brief  Set the starting address of activate function lookup table data
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  addrL the starting address low 32bits of activate function lookup table data
  * @param  addrH the starting address high 32bits of activate function lookup table data
  */
void nacc_set_act_fcn_lut_start_addr(NACC_HandleTypeDef *hnacc, uint32_t addrL, uint32_t addrH)
{
    hnacc->reg->NACC_IN_ACT_DMA_ADDR = addrL;
    hnacc->reg->NACC_IN_ACT_DMA_ADDR_H = addrH;
}

/**
  * @brief  Active function configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_active_fcn_config(NACC_HandleTypeDef *hnacc)
{
    NACC_ActModeTypedef mode;

    mode = hnacc->ConParams.actmode.mode;

    if (mode != ACT_MODE_NONE) {
        nacc_set_act_fcn_lut_start_addr(hnacc, hnacc->ConParams.actmode.lut_addrL, hnacc->ConParams.actmode.lut_addrH);
        /* Set act mode */
        hnacc->reg->NACC_CTRL &= ~NACC_REG_NACC_CTRL_ACT_MODE_MASK;
        hnacc->reg->NACC_CTRL |= NACC_REG_NACC_CTRL_ACT_MODE(mode);
    }

    hnacc->reg->NACC_ACT_PARA |= NACC_REG_NACC_ACT_PARA_ACT_INT_W(hnacc->ConParams.actmode.para);
}

/**
  * @brief  Convolution parameters configuration
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  */
void nacc_conv_paras_config(NACC_HandleTypeDef *hnacc)
{
    uint32_t val;

    val = NACC_REG_NACC_FM_OFFSET_IN_FM_OFFSET(hnacc->ConParams.input_offset) |
          NACC_REG_NACC_FM_OFFSET_OUT_FM_OFFSET(hnacc->ConParams.output_offset);
    hnacc->reg->NACC_FM_OFFSET = val;

    hnacc->reg->NACC_ACT_MIN = hnacc->ConParams.out_act.min;
    hnacc->reg->NACC_ACT_MAX = hnacc->ConParams.out_act.max;

    val = NACC_REG_NACC_PADDING_PAD_X(hnacc->ConParams.padding.w) |
          NACC_REG_NACC_PADDING_PAD_Y(hnacc->ConParams.padding.h);
    hnacc->reg->NACC_PADDING = val;

    val = NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET1(hnacc->ConParams.element.input_1_offset) |
          NACC_REG_NACC_ELEMENTWISE_IN_ELEMENT_OFFSET2(hnacc->ConParams.element.input_2_offset) |
          NACC_REG_NACC_ELEMENTWISE_LEFT_SHIFT(hnacc->ConParams.element.left_shift);
    hnacc->reg->NACC_ELEMENTWISE |= val;

    nacc_active_fcn_config(hnacc);
}

/**
  * @brief  Clear the specified NACC interrupt status.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  NACC_IT specifies the NACC interrupt source to clear.
  *          This parameter can be combine of the following values:
  *            @arg NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR: Dma bus write error interrupt flag status.
  *            @arg NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR: Dma bus read error interrupt flag status.
  *            @arg NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR: Calculation done interrupt flag status.
  */
void nacc_clear_it_pending_bit(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT)
{
    /* write 0 to clear */
    hnacc->reg->NACC_INT_STATUS &= ~NACC_IT;
}

/**
  * @brief  Enable or disable the specified NACC interrupts.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  NewState new state of the specified NACC interrupt.
  *            @arg ENABLE: Enable the specified interrupt.
  *            @arg DISABLE: Disable the specified interrupt.
  * @param  NACC_IT specifies the NACC interrupt source to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            @arg NACC_INT_EN_BUS_WR_ERR_INT: Dma bus write error interrupt.
  *            @arg NACC_INT_EN_BUS_RD_ERR_INT: Dma bus read error interrupt.
  *            @arg NACC_INT_EN_FULL_TRANS_DONE_INT: Calculation done interrupt.
  */
void nacc_it_config(NACC_HandleTypeDef *hnacc, ControlStatus NewState, uint32_t NACC_IT)
{
    if (NewState != DISABLE) {
        /* Enable the NACC interrupt */
        hnacc->reg->NACC_INT_EN |= NACC_IT;
    } else {
        /* Mask the NACC interrupt */
        hnacc->reg->NACC_INT_EN &= ~NACC_IT;
    }
}

/**
  * @brief  Checks whether the specified NACC interrupt has occurred or not.
  *
  * @param  hnacc pointer to a NACC_HandleTypeDef structure that contains
  *         the configuration information for NACC
  * @param  NACC_IT specifies the NACC interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR: Dma bus write error interrupt flag status.
  *            @arg NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR: Dma bus read error interrupt flag status.
  *            @arg NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR: Calculation done interrupt flag status.
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
FlagStatus nacc_get_it_status(NACC_HandleTypeDef *hnacc, uint32_t NACC_IT)
{
    FlagStatus bitstatus = RESET;
    uint32_t int_status = hnacc->reg->NACC_INT_STATUS;

    /* Check the status of interrupt */
    if ((int_status & NACC_IT) != (uint8_t)RESET) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    /* Return the NACC_IT status */
    return bitstatus;
}

/* ---------------------------------------------------------------------------
 * Shared NACC transfer instance and completion helpers
 * ------------------------------------------------------------------------- */

NACC_HandleTypeDef nacc_hdl;

#ifdef NACC_USE_INTERRUPT_MODE

static volatile uint8_t full_trans_done_flg = 0;

__WEAK void NACC0_IRQHandler(void)
{
    /* NACC calculates finish interrupt */
    if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == SET) {
        nacc_clear_it_pending_bit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
        full_trans_done_flg = 1;
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_WR_ERR_INTR) == SET) {
        NSDK_DEBUG("Error: BUS_WR_ERR happened!\r\n");
    } else if (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_BUS_RD_ERR_INTR) == SET) {
        NSDK_DEBUG("Error: BUS_RD_ERR happened!\r\n");
    }
}

/* register irq handler for nacc */
void register_nacc_irq(void)
{
    /* enable global interrupt */
    __enable_irq();
    /* register interrupt NACC_IRQn */
    ECLIC_Register_IRQ(NACC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                       ECLIC_LEVEL_TRIGGER, 1, 1,
                       NACC0_IRQHandler);
}

#endif /* NACC_USE_INTERRUPT_MODE */

void nacc_waiting_full_trans_done(void)
{
#ifndef NACC_USE_INTERRUPT_MODE
    while (nacc_get_it_status(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR) == RESET);
    nacc_clear_it_pending_bit(&nacc_hdl, NACC_REG_NACC_INT_STATUS_FULL_TRANS_DONE_INTR);
#else
    while (!full_trans_done_flg);
    full_trans_done_flg = 0;
#endif
}
