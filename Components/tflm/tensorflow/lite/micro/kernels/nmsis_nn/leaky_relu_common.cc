/* Copyright 2021 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

#include "tensorflow/lite/micro/kernels/internal/quantization_util.h"
#include "tensorflow/lite/micro/kernels/internal/reference/leaky_relu.h"
#include "tensorflow/lite/micro/kernels/internal/reference/process_broadcast_shapes.h"
#include "tensorflow/lite/micro/kernels/internal/types.h"
#include "tensorflow/lite/micro/kernels/kernel_util.h"
#include "tensorflow/lite/micro/kernels/nmsis_nn/leaky_relu.h"
#include "tensorflow/lite/micro/micro_common.h"

namespace tflite {
namespace micro {
// Input/output tensor index.
const int kInputTensor = 0;
const int kOutputTensor = 0;

#ifdef USE_NACC
namespace {

// Populates the int8 lookup table used by the kernel. Every entry is produced
// by the generic int8 reference implementation, so the table stays bit exact
// with the reference path, including the handling of negative alpha values.
// The table index is written explicitly, so the layout of the table does not
// depend on the order in which the values are enumerated.
void PopulateInt8LeakyReluTable(const LeakyReluOpData& data, int8_t* table) {
  LeakyReluParams op_params = {};
  op_params.input_offset = data.input_zero_point;
  op_params.output_offset = data.output_zero_point;
  op_params.output_multiplier_alpha = data.output_multiplier_alpha;
  op_params.output_shift_alpha = data.output_shift_alpha;
  op_params.output_multiplier_identity = data.output_multiplier_identity;
  op_params.output_shift_identity = data.output_shift_identity;

  const int32_t flat_size = 1;
  const RuntimeShape shape(1, &flat_size);
  for (int value = -128; value <= 127; ++value) {
    const int8_t quantized_value = static_cast<int8_t>(value);
    int8_t result = 0;
    reference_ops::QuantizeLeakyRelu<int8_t>(op_params, shape, &quantized_value,
                                             shape, &result);
    // The table is indexed by the raw byte value of the quantized input,
    // which is exactly static_cast<uint8_t>(value).
    table[static_cast<uint8_t>(quantized_value)] = result;
  }
}

}  // namespace
#endif  // USE_NACC

TfLiteStatus CalculateOpDataLeakyRelu(TfLiteContext* context,
                                      TfLiteNode* node) {
  MicroContext* micro_context = GetMicroContext(context);

  TF_LITE_ENSURE_EQ(context, NumInputs(node), 1);
  TF_LITE_ENSURE_EQ(context, NumOutputs(node), 1);
  TfLiteTensor* input =
      micro_context->AllocateTempInputTensor(node, kInputTensor);
  TF_LITE_ENSURE(context, input != nullptr);
  TfLiteTensor* output =
      micro_context->AllocateTempOutputTensor(node, kOutputTensor);
  TF_LITE_ENSURE(context, output != nullptr);
  TF_LITE_ENSURE_TYPES_EQ(context, input->type, output->type);

  if (output->type == kTfLiteInt8 || output->type == kTfLiteInt16) {
    LeakyReluOpData* data = static_cast<LeakyReluOpData*>(node->user_data);
    const auto* params =
        static_cast<TfLiteLeakyReluParams*>(node->builtin_data);

    data->input_zero_point = input->params.zero_point;
    data->output_zero_point = output->params.zero_point;

    int output_shift_alpha;
    double alpha_multiplier = static_cast<double>(input->params.scale) *
                              static_cast<double>(params->alpha) /
                              static_cast<double>(output->params.scale);
    QuantizeMultiplier(alpha_multiplier, &data->output_multiplier_alpha,
                       &output_shift_alpha);
    data->output_shift_alpha = static_cast<int32_t>(output_shift_alpha);

    int output_shift_identity;
    double identity_multiplier = static_cast<double>(input->params.scale) /
                                 static_cast<double>(output->params.scale);
    QuantizeMultiplier(identity_multiplier, &data->output_multiplier_identity,
                       &output_shift_identity);
    data->output_shift_identity = static_cast<int32_t>(output_shift_identity);

#ifdef USE_NACC
    // The int8 path is evaluated with a lookup table instead of repeating the
    // fixed point arithmetic for every single element at inference time.
    if (input->type == kTfLiteInt8) {
      PopulateInt8LeakyReluTable(*data, data->lut);
    }
#endif  // USE_NACC
  }

  micro_context->DeallocateTempTfLiteTensor(input);
  micro_context->DeallocateTempTfLiteTensor(output);

  return kTfLiteOk;
}

TfLiteStatus LeakyReluPrepare(TfLiteContext* context, TfLiteNode* node) {
  return CalculateOpDataLeakyRelu(context, node);
}

}  // namespace micro
}  // namespace tflite
