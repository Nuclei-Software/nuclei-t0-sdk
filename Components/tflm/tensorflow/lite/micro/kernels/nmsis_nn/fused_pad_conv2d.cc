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

#include "tensorflow/lite/micro/kernels/nmsis_nn/fused_pad_conv2d.h"

namespace tflite {
namespace micro {
namespace {


constexpr const char kFusedOpName[] = "PAD_CONV_2D";

const int kConvInputTensor = 0;
const int kConvWeightsTensor = 1;
const int kConvBiasTensor = 2;
const int kConvOutputTensor = 0;

// Conv is quantized along dimension 0:
// https://www.tensorflow.org/lite/performance/quantization_spec
const int kConvQuantizedDimension = 0;

/*
 * Pack padding values and Conv2D options into a binary blob for customOptions.
 *
 * Format (all little-endian):
 *       pad_top, pad_bottom, pad_left, pad_right: 4 x int32
 *       strideH, strideW: 2 x int32
 *       fusedActivationFunction: 1 x int32
 *       dilationHFactor, dilationWFactor: 2 x int32
 *       quantizedBiasType: 1 x int32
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

  TfLiteQuantizationType quant_bias_type;

} FusedPadConvBinParam;

struct OpData {
  OpDataConv reference_op_data;
  FusedPadConvBinParam fused_params;

  // Conv
  int32_t conv_in_zp;
  int32_t conv_out_zp;
  double conv_out_scale;

  int32_t scratch_buf_idx;
};

TfLiteStatus CalculateOpDatafusedConv(TfLiteContext* context, TfLiteNode* node,
                                 const TfLiteConvParams& params, int width,
                                 int height, int filter_width,
                                 int filter_height, int out_width,
                                 int out_height, const TfLiteType data_type,
                                 OpDataConv* data) {
  bool has_bias = node->inputs->size == 3; // need 3 inputs
  // Check number of inputs/outputs
  TF_LITE_ENSURE(context, has_bias);
  TF_LITE_ENSURE_EQ(context, node->outputs->size, 1);

  // Matching GetWindowedOutputSize in TensorFlow.
  auto padding = params.padding;
  data->padding = ComputePaddingHeightWidth(
      params.stride_height, params.stride_width, params.dilation_height_factor,
      params.dilation_width_factor, height, width, filter_height, filter_width,
      padding, &out_height, &out_width);

  MicroContext* micro_context = GetMicroContext(context);

  TfLiteTensor* input =
      micro_context->AllocateTempInputTensor(node, kConvInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* filter =
      micro_context->AllocateTempInputTensor(node, kConvWeightsTensor);
  TF_LITE_ENSURE(context, filter != nullptr);
  TfLiteTensor* bias =
      micro_context->AllocateTempInputTensor(node, kConvBiasTensor);
  TfLiteTensor* output =
      micro_context->AllocateTempOutputTensor(node, kConvOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);

  // Note that quantized inference requires that all tensors have their
  // parameters set. This is usually done during quantized training.
  if (data_type != kTfLiteFloat32) {
    int output_channels = filter->dims->data[kConvQuantizedDimension];

    TF_LITE_ENSURE_STATUS(tflite::PopulateConvolutionQuantizationParams(
        context, input, filter, bias, output, params.activation,
        &data->output_multiplier, &data->output_shift,
        &data->output_activation_min, &data->output_activation_max,
        data->per_channel_output_multiplier, data->per_channel_output_shift,
        output_channels));
  }

  data->input_zero_point = input->params.zero_point;
  data->filter_zero_point = filter->params.zero_point;
  data->output_zero_point = output->params.zero_point;

  micro_context->DeallocateTempTfLiteTensor(output);
  micro_context->DeallocateTempTfLiteTensor(input);
  micro_context->DeallocateTempTfLiteTensor(filter);
  if (bias != nullptr) {
    micro_context->DeallocateTempTfLiteTensor(bias);
  }

  return kTfLiteOk;
}

TfLiteStatus ParseCustomParams(const uint8_t* custom_bin, size_t bin_len,
                               FusedPadConvBinParam* out_params) {
  if (bin_len != 40) {
    MicroPrintf("FusedPadConv Error: custom size %zu, expect 40", bin_len);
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

  out_params->quant_bias_type = static_cast<TfLiteQuantizationType>(
        *(reinterpret_cast<const int32_t*>(custom_bin + offset))); offset += 4;

  return kTfLiteOk;
}
// Init
void* Init(TfLiteContext* context, const char* buffer, size_t length) {
  TFLITE_DCHECK(context->AllocatePersistentBuffer != nullptr);
  return context->AllocatePersistentBuffer(context, sizeof(OpData));
}

TfLiteStatus Prepare(TfLiteContext* context, TfLiteNode* node) {
  TFLITE_DCHECK(node->user_data != nullptr);
  OpData* data = static_cast<OpData*>(node->user_data);
  MicroContext* micro_context = GetMicroContext(context);

  const uint8_t* custom_bin = reinterpret_cast<const uint8_t*>(node->custom_initial_data);
  size_t bin_len = node->custom_initial_data_size;
  TF_LITE_ENSURE_STATUS(ParseCustomParams(custom_bin, bin_len, &data->fused_params));
  TfLiteTensor* input = micro_context->AllocateTempInputTensor(node, kConvInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* filter = micro_context->AllocateTempInputTensor(node, kConvWeightsTensor);
  TF_LITE_ENSURE(context, filter != nullptr);
  TfLiteTensor* bias = micro_context->AllocateTempInputTensor(node, kConvBiasTensor);
  TF_LITE_ENSURE(context, bias != nullptr);
  TfLiteTensor* output = micro_context->AllocateTempOutputTensor(node, kConvOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);

  TF_LITE_ENSURE_EQ(context, input->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, output->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, filter->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, bias->type, kTfLiteInt32);


  TfLiteConvParams params{};
  params.stride_height = data->fused_params.stride_height;
  params.stride_width = data->fused_params.stride_width;
  params.dilation_height_factor = data->fused_params.dilation_height_factor;
  params.dilation_width_factor = data->fused_params.dilation_width_factor;
  params.activation =  data->fused_params.activation;


  const int num_channels = filter->dims->data[kConvQuantizedDimension];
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
      data->reference_op_data.per_channel_output_shift,
      num_channels));

  data->conv_in_zp = input->params.zero_point;
  data->conv_out_zp = output->params.zero_point;
  data->conv_out_scale = static_cast<double>(output->params.scale);

  data->reference_op_data.input_zero_point = input->params.zero_point;
  data->reference_op_data.filter_zero_point = filter->params.zero_point;
  data->reference_op_data.output_zero_point = output->params.zero_point;
  data->reference_op_data.padding.height = data->fused_params.pad_top;
  data->reference_op_data.padding.width  = data->fused_params.pad_left;
  nmsis_nn_dims in_dims{input->dims->data[0], input->dims->data[1],
                        input->dims->data[2], input->dims->data[3]};
  nmsis_nn_dims w_dims{1, filter->dims->data[1], filter->dims->data[2],
                       filter->dims->data[3]};
  nmsis_nn_dims out_dims{output->dims->data[0], output->dims->data[1],
                         output->dims->data[2], output->dims->data[3]};

  nmsis_nn_conv_params conv_params;
  conv_params.input_offset = -input->params.zero_point;
  conv_params.output_offset = output->params.zero_point;
  conv_params.stride.h = params.stride_height;
  conv_params.stride.w = params.stride_width;
  conv_params.dilation.h = params.dilation_height_factor;
  conv_params.dilation.w = params.dilation_width_factor;
  conv_params.padding.h = data->reference_op_data.padding.height;
  conv_params.padding.w = data->reference_op_data.padding.width;
  conv_params.activation.min = data->reference_op_data.output_activation_min;
  conv_params.activation.max = data->reference_op_data.output_activation_max;

  int32_t scratch_size = riscv_convolve_wrapper_s8_get_buffer_size(
      &conv_params, &in_dims, &w_dims, &out_dims);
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
      tflite::micro::GetEvalInput(context, node, kConvInputTensor);
  const TfLiteEvalTensor* filter =
      tflite::micro::GetEvalInput(context, node, kConvWeightsTensor);
  const TfLiteEvalTensor* bias =
      tflite::micro::GetEvalInput(context, node, kConvBiasTensor);
  TfLiteEvalTensor* output =
      tflite::micro::GetEvalOutput(context, node, kConvOutputTensor);

  void* scratch_buf = (data->scratch_buf_idx >= 0)
                          ? context->GetScratchBuffer(context, data->scratch_buf_idx)
                          : nullptr;
  nmsis_nn_context riscv_ctx{scratch_buf, 0};

  nmsis_nn_conv_params conv_params;
  conv_params.input_offset = -data->reference_op_data.input_zero_point;
  conv_params.output_offset = data->reference_op_data.output_zero_point;
  conv_params.stride.h = data->fused_params.stride_height;
  conv_params.stride.w = data->fused_params.stride_width;
  conv_params.dilation.h = data->fused_params.dilation_height_factor;
  conv_params.dilation.w = data->fused_params.dilation_width_factor;
  conv_params.padding.h = data->reference_op_data.padding.height;
  conv_params.padding.w = data->reference_op_data.padding.width;
  conv_params.activation.min = data->reference_op_data.output_activation_min;
  conv_params.activation.max = data->reference_op_data.output_activation_max;

  nmsis_nn_per_channel_quant_params quant_p;
  quant_p.multiplier = const_cast<int32_t*>(
      data->reference_op_data.per_channel_output_multiplier);
  quant_p.shift = const_cast<int32_t*>(
      data->reference_op_data.per_channel_output_shift);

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
      riscv_convolve_wrapper_s8(&riscv_ctx, &conv_params, &quant_p, &in_dims,
                                in_data, &w_dims, w_data, &bias_dims, b_data,
                                &out_dims, out_data),
      RISCV_NMSIS_NN_SUCCESS);

  return kTfLiteOk;
}

}  // namespace

TFLMRegistration* Register_PAD_CONV_2D() {
  static TFLMRegistration reg = tflite::micro::RegisterOp(Init, Prepare, &Eval);
  return &reg;
}

}  // namespace micro
}  // namespace tflite