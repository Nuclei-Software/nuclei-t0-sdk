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

#include "tensorflow/lite/micro/kernels/internal/reference/pooling.h"
#include "tensorflow/lite/micro/kernels/pooling.h"
#include "tensorflow/lite/micro/kernels/nmsis_nn/fused_pad_pooling.h"

namespace tflite {
namespace micro {
namespace {

const int kPoolingInputTensor = 0;
const int kPoolingOutputTensor = 0;

/*
 * Pack padding values and Pool2D options into a binary blob for customOptions.
 *
 * Format (all little-endian):
 *       pad_top, pad_bottom, pad_left, pad_right: 4 x int32
 *       strideH, strideW: 2 x int32
 *       fusedActivationFunction: 1 x int32
 *       filterHeight, filterWidth: 2 x int32
 */
typedef struct {
  int32_t pad_top;
  int32_t pad_bottom;
  int32_t pad_left;
  int32_t pad_right;

  int32_t stride_height;
  int32_t stride_width;

  TfLiteFusedActivation activation;
  int32_t filter_height;
  int32_t filter_width;

} FusedPadPoolBinParam;

struct OpData {
  OpDataPooling reference_op_data;
  FusedPadPoolBinParam fused_params;

  // Index to buffer for optimizations if applicable.
  int buffer_idx;
};

TfLiteStatus ParseCustomParams(const uint8_t* custom_bin, size_t bin_len,
                               FusedPadPoolBinParam* out_params) {
  if (bin_len != 36) {
    MicroPrintf("FusedPadPool Error: custom size %zu, expect 36", bin_len);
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

  out_params->filter_height = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;
  out_params->filter_width  = *(reinterpret_cast<const int32_t*>(custom_bin + offset)); offset += 4;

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
      micro_context->AllocateTempInputTensor(node, kPoolingInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* output =
      micro_context->AllocateTempOutputTensor(node, kPoolingOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);

  TF_LITE_ENSURE_EQ(context, input->type, kTfLiteInt8);
  TF_LITE_ENSURE_EQ(context, output->type, kTfLiteInt8);

  data->reference_op_data.padding.height = data->fused_params.pad_top;
  data->reference_op_data.padding.width = data->fused_params.pad_left;

  TF_LITE_ENSURE_STATUS(CalculateActivationRangeQuantized(
      context, data->fused_params.activation, output,
      &data->reference_op_data.activation_min,
      &data->reference_op_data.activation_max));

  data->buffer_idx = -1;

  micro_context->DeallocateTempTfLiteTensor(input);
  micro_context->DeallocateTempTfLiteTensor(output);

  return kTfLiteOk;
}

TfLiteStatus AveragePrepare(TfLiteContext* context, TfLiteNode* node) {
  TF_LITE_ENSURE_STATUS(Prepare(context, node));

  MicroContext* micro_context = GetMicroContext(context);

  TfLiteTensor* input =
      micro_context->AllocateTempInputTensor(node, kPoolingInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* output =
      micro_context->AllocateTempOutputTensor(node, kPoolingOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);

  RuntimeShape input_shape = GetTensorShape(input);
  TFLITE_DCHECK_EQ(input_shape.DimensionsCount(), 4);

  RuntimeShape output_shape = GetTensorShape(output);
  TFLITE_DCHECK_EQ(output_shape.DimensionsCount(), 4);

  const int depth = MatchingDim(input_shape, 3, output_shape, 3);
  const int output_width = output_shape.Dims(2);

  const int32_t buffer_size = riscv_avgpool_s8_get_buffer_size(output_width,
                                                               depth);

  auto* data = static_cast<OpData*>(node->user_data);
  if (buffer_size > 0) {
    TF_LITE_ENSURE_STATUS(context->RequestScratchBufferInArena(
        context, buffer_size, &data->buffer_idx));
  } else {
    data->buffer_idx = -1;
  }

  micro_context->DeallocateTempTfLiteTensor(input);
  micro_context->DeallocateTempTfLiteTensor(output);

  return kTfLiteOk;
}

void PopulateCommonParams(
    TfLiteContext* const context, nmsis_nn_dims* const input_dims,
    nmsis_nn_dims* const output_dims, nmsis_nn_pool_params* const pool_params,
    nmsis_nn_context* const ctx, nmsis_nn_dims* const filter_dims,
    const OpData& data, const RuntimeShape& input_shape,
    const RuntimeShape& output_shape) {
  const int depth = MatchingDim(input_shape, 3, output_shape, 3);

  input_dims->n = 1;
  input_dims->h = input_shape.Dims(1);
  input_dims->w = input_shape.Dims(2);
  input_dims->c = depth;

  output_dims->n = 1;
  output_dims->h = output_shape.Dims(1);
  output_dims->w = output_shape.Dims(2);
  output_dims->c = depth;

  pool_params->stride.h = data.fused_params.stride_height;
  pool_params->stride.w = data.fused_params.stride_width;
  pool_params->padding.h = data.reference_op_data.padding.height;
  pool_params->padding.w = data.reference_op_data.padding.width;
  pool_params->activation.min = data.reference_op_data.activation_min;
  pool_params->activation.max = data.reference_op_data.activation_max;

  filter_dims->n = 1;
  filter_dims->h = data.fused_params.filter_height;
  filter_dims->w = data.fused_params.filter_width;
  filter_dims->c = 1;
  ctx->buf = nullptr;
  ctx->size = 0;
  if (data.buffer_idx > -1) {
    ctx->buf = context->GetScratchBuffer(context, data.buffer_idx);
  }
}

TfLiteStatus AverageEval(TfLiteContext* context, TfLiteNode* node) {
  TFLITE_DCHECK(node->user_data != nullptr);
  const OpData& data = *(static_cast<const OpData*>(node->user_data));

  const TfLiteEvalTensor* input =
      micro::GetEvalInput(context, node, kPoolingInputTensor);
  TfLiteEvalTensor* output =
      micro::GetEvalOutput(context, node, kPoolingOutputTensor);

  RuntimeShape input_shape = micro::GetTensorShape(input);
  TFLITE_DCHECK_EQ(input_shape.DimensionsCount(), 4);

  RuntimeShape output_shape = micro::GetTensorShape(output);
  TFLITE_DCHECK_EQ(output_shape.DimensionsCount(), 4);

  nmsis_nn_dims input_dims;
  nmsis_nn_dims output_dims;
  nmsis_nn_pool_params pool_params;
  nmsis_nn_dims filter_dims;
  nmsis_nn_context ctx;

  PopulateCommonParams(context, &input_dims, &output_dims, &pool_params, &ctx,
                       &filter_dims, data, input_shape, output_shape);

  TFLITE_DCHECK_EQ(
      riscv_avgpool_s8(&ctx, &pool_params, &input_dims,
                       micro::GetTensorData<int8_t>(input), &filter_dims,
                       &output_dims, micro::GetTensorData<int8_t>(output)),
      RISCV_NMSIS_NN_SUCCESS);

  return kTfLiteOk;
}

TfLiteStatus MaxEval(TfLiteContext* context, TfLiteNode* node) {
  TFLITE_DCHECK(node->user_data != nullptr);
  const OpData& data = *(static_cast<const OpData*>(node->user_data));

  const TfLiteEvalTensor* input =
      micro::GetEvalInput(context, node, kPoolingInputTensor);
  TfLiteEvalTensor* output =
      micro::GetEvalOutput(context, node, kPoolingOutputTensor);

  RuntimeShape input_shape = micro::GetTensorShape(input);
  TFLITE_DCHECK_EQ(input_shape.DimensionsCount(), 4);

  RuntimeShape output_shape = micro::GetTensorShape(output);
  TFLITE_DCHECK_EQ(output_shape.DimensionsCount(), 4);

  nmsis_nn_dims input_dims;
  nmsis_nn_dims output_dims;
  nmsis_nn_pool_params pool_params;
  nmsis_nn_dims filter_dims;
  nmsis_nn_context ctx;

  PopulateCommonParams(context, &input_dims, &output_dims, &pool_params, &ctx,
                       &filter_dims, data, input_shape, output_shape);

  TFLITE_DCHECK_EQ(
      riscv_max_pool_s8(&ctx, &pool_params, &input_dims,
                        micro::GetTensorData<int8_t>(input), &filter_dims,
                        &output_dims, micro::GetTensorData<int8_t>(output)),
      RISCV_NMSIS_NN_SUCCESS);

  return kTfLiteOk;
}

}  // namespace

TFLMRegistration* Register_PAD_MAX_POOL_2D() {
  static TFLMRegistration reg = tflite::micro::RegisterOp(Init, Prepare, MaxEval);
  return &reg;
}

TFLMRegistration* Register_PAD_AVERAGE_POOL_2D() {
  static TFLMRegistration reg =
      tflite::micro::RegisterOp(Init, AveragePrepare, AverageEval);
  return &reg;
}
}  // namespace micro
}  // namespace tflite
