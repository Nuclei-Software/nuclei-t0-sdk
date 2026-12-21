#include "riscv_nnfunctions.h"
#include "tensorflow/lite/micro/kernels/conv.h"
#include "tensorflow/lite/micro/builtin_op_data.h"
#include "tensorflow/lite/micro/kernels/internal/common.h"
#include "tensorflow/lite/micro/kernels/internal/quantization_util.h"
#include "tensorflow/lite/micro/kernels/internal/reference/conv.h"
#include "tensorflow/lite/micro/kernels/internal/tensor_ctypes.h"
#include "tensorflow/lite/micro/kernels/kernel_util.h"
#include "tensorflow/lite/micro/kernels/padding.h"
#include "tensorflow/lite/micro/micro_common.h"
#include "tensorflow/lite/micro/micro_log.h"

#include "tensorflow/lite/micro/kernels/nmsis_nn/fused_pad_depthwise_conv.h"

namespace tflite {
namespace micro {
namespace {

const int kDepthwiseConvInputTensor = 0;
const int kDepthwiseConvWeightsTensor = 1;
const int kDepthwiseConvBiasTensor = 2;
const int kDepthwiseConvOutputTensor = 0;

// DepthwiseConv is quantized along dimension 3:
// https://www.tensorflow.org/lite/performance/quantization_spec
const int kDepthwiseConvQuantizedDimension = 3;

/*
 * Pack padding values and DepthwiseConv2D options into a binary blob for
 * customOptions.
 *
 * Format (all little-endian):
 *       pad_top, pad_bottom, pad_left, pad_right: 4 x int32
 *       strideH, strideW: 2 x int32
 *       fusedActivationFunction: 1 x int32
 *       dilationHFactor, dilationWFactor: 2 x int32
 *       depthMultiplier: 1 x int32
 */
typedef struct {
  int32_t pad_top;
  int32_t pad_bottom;
  int32_t pad_left;
  int32_t pad_right;

  int32_t stride_height;
  int32_t stride_width;

  TfLiteFusedActivation activation;
  int32_t dilation_height_factor;
  int32_t dilation_width_factor;

  int32_t depth_multiplier;

} FusedPadDepthwiseConvBinParam;

struct OpData {
  OpDataConv reference_op_data;
  FusedPadDepthwiseConvBinParam fused_params;

  int scratch_buf_idx;
};

TfLiteStatus ParseCustomParams(const uint8_t* custom_bin, size_t bin_len,
                               FusedPadDepthwiseConvBinParam* out_params) {
  if (bin_len != 40) {
    MicroPrintf("FusedPadDepthwiseConv Error: custom size %zu, expect 40",
                bin_len);
    return kTfLiteError;
  }
  size_t offset = 0;

  out_params->pad_top    = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->pad_bottom = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->pad_left   = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->pad_right  = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;

  out_params->stride_height = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->stride_width  = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;

  out_params->activation = static_cast<TfLiteFusedActivation>(
        *(reinterpret_cast<const int32_t*>(custom_bin + offset))); offset += 4;

  out_params->dilation_height_factor = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->dilation_width_factor  = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;

  out_params->depth_multiplier = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;

  return kTfLiteOk;
}

void* Init(TfLiteContext* context, const char* buffer, size_t length) {
  TFLITE_DCHECK(context->AllocatePersistentBuffer != nullptr);
  return context->AllocatePersistentBuffer(context, sizeof(OpData));
}

TfLiteStatus Prepare(TfLiteContext* context, TfLiteNode* node) {
  TFLITE_DCHECK(node->user_data != nullptr);
  OpData* data = static_cast<OpData*>(node->user_data);
  MicroContext* micro_context = GetMicroContext(context);

  const uint8_t* custom_bin =
      reinterpret_cast<const uint8_t*>(node->custom_initial_data);
  size_t bin_len = node->custom_initial_data_size;
  TF_LITE_ENSURE_STATUS(
      ParseCustomParams(custom_bin, bin_len, &data->fused_params));

  TfLiteTensor* input =
      micro_context->AllocateTempInputTensor(node, kDepthwiseConvInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* filter =
      micro_context->AllocateTempInputTensor(node, kDepthwiseConvWeightsTensor);
  TF_LITE_ENSURE(context, filter != nullptr);
  TfLiteTensor* bias =
      micro_context->AllocateTempInputTensor(node, kDepthwiseConvBiasTensor);
  TF_LITE_ENSURE(context, bias != nullptr);
  TfLiteTensor* output =
      micro_context->AllocateTempOutputTensor(node, kDepthwiseConvOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);

  TF_LITE_ENSURE_EQ(context, input->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, output->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, filter->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, bias->type, kTfLiteInt32);

  TfLiteDepthwiseConvParams params{};
  params.stride_height = data->fused_params.stride_height;
  params.stride_width = data->fused_params.stride_width;
  params.dilation_height_factor = data->fused_params.dilation_height_factor;
  params.dilation_width_factor = data->fused_params.dilation_width_factor;
  params.activation = data->fused_params.activation;
  params.depth_multiplier = data->fused_params.depth_multiplier;

  const int num_channels = filter->dims->data[kDepthwiseConvQuantizedDimension];
  data->reference_op_data.per_channel_output_multiplier =
      static_cast<int32_t*>(context->AllocatePersistentBuffer(
          context, num_channels * sizeof(int32_t)));
  data->reference_op_data.per_channel_output_shift =
      static_cast<int32_t*>(context->AllocatePersistentBuffer(
          context, num_channels * sizeof(int32_t)));

  TF_LITE_ENSURE_STATUS(tflite::PopulateConvolutionQuantizationParams(
      context, input, filter, bias, output, params.activation,
      &data->reference_op_data.output_multiplier,
      &data->reference_op_data.output_shift,
      &data->reference_op_data.output_activation_min,
      &data->reference_op_data.output_activation_max,
      data->reference_op_data.per_channel_output_multiplier,
      data->reference_op_data.per_channel_output_shift, num_channels));

  data->reference_op_data.input_zero_point = input->params.zero_point;
  data->reference_op_data.filter_zero_point = filter->params.zero_point;
  data->reference_op_data.output_zero_point = output->params.zero_point;
  data->reference_op_data.padding.height = data->fused_params.pad_top;
  data->reference_op_data.padding.width = data->fused_params.pad_left;

  nmsis_nn_dims in_dims{input->dims->data[0], input->dims->data[1],
                        input->dims->data[2], input->dims->data[3]};
  nmsis_nn_dims w_dims{1, filter->dims->data[1], filter->dims->data[2],
                       filter->dims->data[3]};
  nmsis_nn_dims out_dims{output->dims->data[0], output->dims->data[1],
                         output->dims->data[2], output->dims->data[3]};

  nmsis_nn_dw_conv_params dw_conv_params;
  dw_conv_params.input_offset = -input->params.zero_point;
  dw_conv_params.output_offset = output->params.zero_point;
  dw_conv_params.ch_mult = params.depth_multiplier;
  dw_conv_params.stride.h = params.stride_height;
  dw_conv_params.stride.w = params.stride_width;
  dw_conv_params.dilation.h = params.dilation_height_factor;
  dw_conv_params.dilation.w = params.dilation_width_factor;
  dw_conv_params.padding.h = data->reference_op_data.padding.height;
  dw_conv_params.padding.w = data->reference_op_data.padding.width;
  dw_conv_params.activation.min = data->reference_op_data.output_activation_min;
  dw_conv_params.activation.max = data->reference_op_data.output_activation_max;

  int32_t scratch_size = riscv_depthwise_conv_wrapper_s8_get_buffer_size(
      &dw_conv_params, &in_dims, &w_dims, &out_dims);
  data->scratch_buf_idx = -1;
  if (scratch_size > 0) {
    TF_LITE_ENSURE_STATUS(context->RequestScratchBufferInArena(
        context, scratch_size, &data->scratch_buf_idx));
  }

  micro_context->DeallocateTempTfLiteTensor(input);
  micro_context->DeallocateTempTfLiteTensor(filter);
  micro_context->DeallocateTempTfLiteTensor(bias);
  micro_context->DeallocateTempTfLiteTensor(output);

  return kTfLiteOk;
}

TfLiteStatus Eval(TfLiteContext* context, TfLiteNode* node) {
  TFLITE_DCHECK(node->user_data != nullptr);
  const OpData* data = static_cast<const OpData*>(node->user_data);

  const TfLiteEvalTensor* input =
      tflite::micro::GetEvalInput(context, node, kDepthwiseConvInputTensor);
  const TfLiteEvalTensor* filter =
      tflite::micro::GetEvalInput(context, node, kDepthwiseConvWeightsTensor);
  const TfLiteEvalTensor* bias =
      tflite::micro::GetEvalInput(context, node, kDepthwiseConvBiasTensor);
  TfLiteEvalTensor* output =
      tflite::micro::GetEvalOutput(context, node, kDepthwiseConvOutputTensor);

  void* scratch_buf =
      (data->scratch_buf_idx >= 0)
          ? context->GetScratchBuffer(context, data->scratch_buf_idx)
          : nullptr;
  nmsis_nn_context riscv_ctx{scratch_buf, 0};

  nmsis_nn_dw_conv_params dw_conv_params;
  dw_conv_params.input_offset = -data->reference_op_data.input_zero_point;
  dw_conv_params.output_offset = data->reference_op_data.output_zero_point;
  dw_conv_params.ch_mult = data->fused_params.depth_multiplier;
  dw_conv_params.stride.h = data->fused_params.stride_height;
  dw_conv_params.stride.w = data->fused_params.stride_width;
  dw_conv_params.dilation.h = data->fused_params.dilation_height_factor;
  dw_conv_params.dilation.w = data->fused_params.dilation_width_factor;
  dw_conv_params.padding.h = data->reference_op_data.padding.height;
  dw_conv_params.padding.w = data->reference_op_data.padding.width;
  dw_conv_params.activation.min = data->reference_op_data.output_activation_min;
  dw_conv_params.activation.max = data->reference_op_data.output_activation_max;

  nmsis_nn_per_channel_quant_params quant_p;
  quant_p.multiplier =
      const_cast<int32_t*>(data->reference_op_data.per_channel_output_multiplier);
  quant_p.shift =
      const_cast<int32_t*>(data->reference_op_data.per_channel_output_shift);

  nmsis_nn_dims in_dims{input->dims->data[0], input->dims->data[1],
                        input->dims->data[2], input->dims->data[3]};
  nmsis_nn_dims w_dims{1, filter->dims->data[1], filter->dims->data[2],
                       filter->dims->data[3]};
  nmsis_nn_dims bias_dims{1, 1, 1, filter->dims->data[3]};
  nmsis_nn_dims out_dims{output->dims->data[0], output->dims->data[1],
                         output->dims->data[2], output->dims->data[3]};

  const int8_t* in_data = tflite::micro::GetTensorData<int8_t>(input);
  const int8_t* w_data = tflite::micro::GetTensorData<int8_t>(filter);
  const int32_t* b_data = tflite::micro::GetOptionalTensorData<int32_t>(bias);
  int8_t* out_data = tflite::micro::GetTensorData<int8_t>(output);

  TFLITE_DCHECK_EQ(
      riscv_depthwise_conv_wrapper_s8(&riscv_ctx, &dw_conv_params, &quant_p,
                                      &in_dims, in_data, &w_dims, w_data,
                                      &bias_dims, b_data, &out_dims, out_data),
      RISCV_NMSIS_NN_SUCCESS);

  return kTfLiteOk;
}

}  // namespace

TFLMRegistration* Register_PAD_DEPTHWISE_CONV_2D() {
  static TFLMRegistration reg = tflite::micro::RegisterOp(Init, Prepare, &Eval);
  return &reg;
}

}  // namespace micro
}  // namespace tflite
