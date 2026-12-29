/* Copyright 2025 The TensorFlow Authors. All Rights Reserved.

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

#include "tensorflow/lite/micro/kernels/sub.h"

#include "riscv_nnfunctions.h"
#include "tensorflow/lite/micro/builtin_op_data.h"
#include "tensorflow/lite/micro/compatibility.h"
#include "tensorflow/lite/micro/kernels/internal/common.h"
#include "tensorflow/lite/micro/kernels/internal/quantization_util.h"
#include "tensorflow/lite/micro/kernels/internal/reference/add.h"
#include "tensorflow/lite/micro/kernels/internal/reference/process_broadcast_shapes.h"
#include "tensorflow/lite/micro/kernels/internal/reference/sub.h"
#include "tensorflow/lite/micro/kernels/internal/tensor_ctypes.h"
#include "tensorflow/lite/micro/kernels/internal/types.h"
#include "tensorflow/lite/micro/kernels/kernel_util.h"
#include "tensorflow/lite/micro/micro_common.h"
#include "tensorflow/lite/micro/micro_log.h"

namespace tflite {
namespace micro {
void* SubInit(TfLiteContext* context, const char* buffer, size_t length) {
  return context->AllocatePersistentBuffer(context, sizeof(OpDataSub));
}

TfLiteStatus EvalSub(TfLiteContext* context, TfLiteNode* node,
                     TfLiteSubParams* params, const OpDataSub* data,
                     const TfLiteEvalTensor* input1,
                     const TfLiteEvalTensor* input2, TfLiteEvalTensor* output) {
  switch (output->type) {
    case kTfLiteFloat32: {
      float output_activation_min, output_activation_max;
      CalculateActivationRange(params->activation, &output_activation_min,
                               &output_activation_max);
      tflite::micro::ArithmeticParams op_params;
      SetActivationParams(output_activation_min, output_activation_max,
                          &op_params);
      if (data->requires_broadcast) {
        tflite::micro::reference_ops::BroadcastSubSlow(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<float>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<float>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<float>(output));
      } else {
        tflite::micro::reference_ops::SubWithActivation(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<float>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<float>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<float>(output));
      }
    } break;
    case kTfLiteInt32: {
      int32_t output_activation_min, output_activation_max;
      CalculateActivationRange(params->activation, &output_activation_min,
                               &output_activation_max);
      tflite::micro::ArithmeticParams op_params;
      SetActivationParams(output_activation_min, output_activation_max,
                          &op_params);
      if (data->requires_broadcast) {
        tflite::micro::reference_ops::BroadcastSubSlow(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<int32_t>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<int32_t>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<int32_t>(output));
      } else {
        tflite::micro::reference_ops::SubWithActivation(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<int32_t>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<int32_t>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<int32_t>(output));
      }
    } break;
    default:
      MicroPrintf("Type %s (%d) not supported.",
                  TfLiteTypeGetName(output->type), output->type);
      return kTfLiteError;
  }

  return kTfLiteOk;
}

void EvalSubQuantizedReferenceInt8(const ArithmeticParams& op_params,
                                   bool need_broadcast,
                                   const TfLiteEvalTensor* input1,
                                   const TfLiteEvalTensor* input2,
                                   TfLiteEvalTensor* output) {
  if (need_broadcast) {
    reference_ops::BroadcastQuantSubSlow(
        op_params, tflite::micro::GetTensorShape(input1),
        tflite::micro::GetTensorData<int8_t>(input1),
        tflite::micro::GetTensorShape(input2),
        tflite::micro::GetTensorData<int8_t>(input2),
        tflite::micro::GetTensorShape(output),
        tflite::micro::GetTensorData<int8_t>(output));
  } else {
    reference_ops::Sub(
        op_params, tflite::micro::GetTensorShape(input1),
        tflite::micro::GetTensorData<int8_t>(input1),
        tflite::micro::GetTensorShape(input2),
        tflite::micro::GetTensorData<int8_t>(input2),
        tflite::micro::GetTensorShape(output),
        tflite::micro::GetTensorData<int8_t>(output));
  }
}

TfLiteStatus EvalSubQuantized(TfLiteContext* context, TfLiteNode* node,
                              TfLiteSubParams* params, const OpDataSub* data,
                              const TfLiteEvalTensor* input1,
                              const TfLiteEvalTensor* input2,
                              TfLiteEvalTensor* output) {
  tflite::micro::ArithmeticParams op_params = {};
  op_params.left_shift = data->left_shift;
  op_params.input1_offset = data->input1_offset;
  op_params.input1_multiplier = data->input1_multiplier;
  op_params.input1_shift = data->input1_shift;
  op_params.input2_offset = data->input2_offset;
  op_params.input2_multiplier = data->input2_multiplier;
  op_params.input2_shift = data->input2_shift;
  op_params.output_offset = data->output_offset;
  op_params.output_multiplier = data->output_multiplier;
  op_params.output_shift = data->output_shift;
  SetActivationParams(data->output_activation_min, data->output_activation_max,
                      &op_params);
  bool need_broadcast = reference_ops::ProcessBroadcastShapes(
      tflite::micro::GetTensorShape(input1),
      tflite::micro::GetTensorShape(input2), &op_params);

  switch (output->type) {
    case kTfLiteInt8: {
#ifdef USE_NACC
      constexpr int kDimsCount = 4; // [n, h, w, c]
      RuntimeShape shape0 = tflite::micro::GetTensorShape(input1);
      RuntimeShape shape1 = tflite::micro::GetTensorShape(input2);
      if (shape0.DimensionsCount() > kDimsCount ||
          shape1.DimensionsCount() > kDimsCount) {
        EvalSubQuantizedReferenceInt8(op_params, need_broadcast, input1, input2,
                                      output);
        break;
      }

      auto extended_shape0 = RuntimeShape::ExtendedShape(kDimsCount, shape0);
      auto extended_shape1 = RuntimeShape::ExtendedShape(kDimsCount, shape1);

      // [n, h, w, c]
      int32_t input1_dims[kDimsCount];
      int32_t input2_dims[kDimsCount];
      for (int i = 0; i < kDimsCount; ++i) {
        input1_dims[i] = extended_shape0.Dims(i);
        input2_dims[i] = extended_shape1.Dims(i);
      }

      /*
       * broadcast_flag = -2 : broadcast but not match any pattern
       * broadcast_flag = -1 : no broadcast
       * broadcast_flag = 0 : broadcast_fm_ch    (eg: in1_dims = (28, 28, 32), in2_dims = (1, 1, 32))
       * broadcast_flag = 1 : broadcast_fm_w_ch  (eg: in1_dims = (28, 28, 32), in2_dims = (1, 28, 32)
       * broadcast_flag = 2 : broadcast_fm_h_ch  (eg: in1_dims = (28, 28, 32), in2_dims = (28, 1, 32)
       * broadcast_flag = 3 : broadcast_fix_data (eg: in1_dims = (28, 28, 32), in2_dims = (1, 1, 1)
       * broadcast_flag = 4 : broadcast_fm_w     (eg: in1_dims = (28, 28, 32), in2_dims = (1, 28, 1)
       * broadcast_flag = 5 : broadcast_fm_h     (eg: in1_dims = (28, 28, 32), in2_dims = (28, 1, 1)
       * broadcast_flag = 6 : broadcast_fm_w_h   (eg: in1_dims = (28, 28, 32), in2_dims = (28, 28, 1)
       */
      int32_t broadcast_flag = -1; // no broadcast
      if (need_broadcast) {
        int32_t input1_h = input1_dims[1];
        int32_t input1_w = input1_dims[2];
        int32_t input1_c = input1_dims[3];

        int32_t input2_h = input2_dims[1];
        int32_t input2_w = input2_dims[2];
        int32_t input2_c = input2_dims[3];

        if (input2_h == 1 && input2_w == 1 && input2_c == input1_c) {
          broadcast_flag = 0;   // broadcast_fm_ch
        } else if (input2_h == 1 && input2_w == input1_w && input2_c == input1_c) {
          broadcast_flag = 1;   // broadcast_fm_w_ch
        } else if (input2_h == input1_h && input2_w == 1 && input2_c == input1_c) {
          broadcast_flag = 2;   // broadcast_fm_h_ch
        } else if (input2_h == 1 && input2_w == 1 && input2_c == 1) {
          broadcast_flag = 3;   // broadcast_fix_data
        } else if (input2_h == 1 && input2_w == input1_w && input2_c == 1) {
          broadcast_flag = 4;   // broadcast_fm_w
        } else if (input2_h == input1_h && input2_w == 1 && input2_c == 1) {
          broadcast_flag = 5;   // broadcast_fm_h
        } else if (input2_h == input1_h && input2_w == input1_w && input2_c == 1) {
          broadcast_flag = 6;   // broadcast_fm_w_h
        } else {
          broadcast_flag = -2;  // others
        }
      }

      /* Back to generic and slow way */
      if (op_params.broadcast_category == BroadcastableOpCategory::kGenericBroadcast ||
          op_params.broadcast_category == BroadcastableOpCategory::kFirstInputBroadcastsFast ||
          broadcast_flag == -2) {
        EvalSubQuantizedReferenceInt8(op_params, need_broadcast, input1, input2,
                                      output);
      } else {
        riscv_elementwise_sub_s8(
            tflite::micro::GetTensorData<int8_t>(input1),
            tflite::micro::GetTensorData<int8_t>(input2), op_params.input1_offset,
            op_params.input1_multiplier, op_params.input1_shift,
            op_params.input2_offset, op_params.input2_multiplier,
            op_params.input2_shift, op_params.left_shift,
            tflite::micro::GetTensorData<int8_t>(output), op_params.output_offset,
            op_params.output_multiplier, op_params.output_shift,
            op_params.quantized_activation_min, op_params.quantized_activation_max,
            extended_shape0.DimensionsCount(),
            input1_dims,
            input2_dims,
            broadcast_flag
        );
      }
#else
      EvalSubQuantizedReferenceInt8(op_params, need_broadcast, input1, input2,
                                    output);
#endif
      break;
    }
    case kTfLiteInt16: {
      if (need_broadcast) {
        tflite::micro::reference_ops::BroadcastQuantSubSlow(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<int16_t>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<int16_t>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<int16_t>(output));
      } else {
#ifdef USE_NACC
        riscv_elementwise_sub_s16(
            tflite::micro::GetTensorData<int16_t>(input1),
            tflite::micro::GetTensorData<int16_t>(input2),
            op_params.input1_offset, op_params.input1_multiplier,
            op_params.input1_shift, op_params.input2_offset,
            op_params.input2_multiplier, op_params.input2_shift,
            op_params.left_shift,
            tflite::micro::GetTensorData<int16_t>(output),
            op_params.output_offset, op_params.output_multiplier,
            op_params.output_shift, op_params.quantized_activation_min,
            op_params.quantized_activation_max,
            MatchingElementsSize(tflite::micro::GetTensorShape(input1),
                                 tflite::micro::GetTensorShape(input2),
                                 tflite::micro::GetTensorShape(output)));
#else
        tflite::micro::reference_ops::Sub(
            op_params, tflite::micro::GetTensorShape(input1),
            tflite::micro::GetTensorData<int16_t>(input1),
            tflite::micro::GetTensorShape(input2),
            tflite::micro::GetTensorData<int16_t>(input2),
            tflite::micro::GetTensorShape(output),
            tflite::micro::GetTensorData<int16_t>(output));
#endif
      }
      break;
    }
    default:
      MicroPrintf("Quantized type %s not currently supported.",
                  TfLiteTypeGetName(output->type));
      return kTfLiteError;
  }
  return kTfLiteOk;
}

TfLiteStatus SubEval(TfLiteContext* context, TfLiteNode* node) {
  auto* params = reinterpret_cast<TfLiteSubParams*>(node->builtin_data);

  const TfLiteEvalTensor* input1 =
      tflite::micro::GetEvalInput(context, node, kSubInputTensor1);
  const TfLiteEvalTensor* input2 =
      tflite::micro::GetEvalInput(context, node, kSubInputTensor2);
  TfLiteEvalTensor* output =
      tflite::micro::GetEvalOutput(context, node, kSubOutputTensor);

  TFLITE_DCHECK(node->user_data != nullptr);
  const OpDataSub& data = *(static_cast<const OpDataSub*>(node->user_data));

  if (output->type == kTfLiteFloat32 || output->type == kTfLiteInt32) {
    TF_LITE_ENSURE_OK(
        context, EvalSub(context, node, params, &data, input1, input2, output));
  } else if (output->type == kTfLiteInt8 || output->type == kTfLiteInt16) {
    TF_LITE_ENSURE_OK(context, EvalSubQuantized(context, node, params, &data,
                                                input1, input2, output));
  } else {
    MicroPrintf("Type %s (%d) not supported.", TfLiteTypeGetName(output->type),
                output->type);
    return kTfLiteError;
  }

  return kTfLiteOk;
}

TFLMRegistration Register_SUB() {
  return tflite::micro::RegisterOp(SubInit, SubPrepare, SubEval);
}

}  // namespace micro
}  // namespace tflite
