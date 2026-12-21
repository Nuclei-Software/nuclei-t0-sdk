/* Copyright 2023 The TensorFlow Authors. All Rights Reserved.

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
#include <math.h>

#include "tensorflow/lite/micro/micro_common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_profiler.h"
#include "tensorflow/lite/micro/recording_micro_interpreter.h"
#include "tensorflow/lite/micro/system_setup.h"

#include "image_provider.h"
#include "efficientnet_lc_v1_128_tfs_int8.h"
#include "nmsis_bench.h"

#ifdef DEBUG_LAYER_BY_LAYER
#include "utils.h"
#endif

BENCH_DECLARE_VAR()

namespace efficientnet {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 600 * 1024;
  static uint8_t tensor_arena[kTensorArenaSize];
#ifdef DEBUG_CYCLE
  tflite::MicroProfiler profiler;
#endif
}  // namespace

// The name of this function is important for Arduino compatibility.
void setup() {
  tflite::InitializeTarget();
  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  efficientnet::model = tflite::GetModel(___pretrained_models_st_efficientnet_lc_v1_128_tfs_int8_tflite);
  if (efficientnet::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        efficientnet::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<16>  op_resolver;
  TF_LITE_ASSERT(op_resolver.AddQuantize() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddConv2D() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddDepthwiseConv2D() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMean() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddShape() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddStridedSlice() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddPack() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddReshape() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMinimum() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMaximum() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddLogistic() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMul() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddAdd() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddFullyConnected() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddSoftmax() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddDequantize() == kTfLiteOk);

  // Build an interpreter to run the model with.
#ifdef DEBUG_CYCLE
  tflite::MicroProfilerInterface* profiler = &efficientnet::profiler;
#else
  tflite::MicroProfilerInterface* profiler = nullptr;
#endif
#ifdef DEBUG_LAYER_BY_LAYER
  constexpr bool kPreserveAllTensors = true;
#else
  constexpr bool kPreserveAllTensors = false;
#endif
  static tflite::MicroInterpreter static_interpreter(
      efficientnet::model, op_resolver, efficientnet::tensor_arena, efficientnet::kTensorArenaSize,
      nullptr, profiler, kPreserveAllTensors);
  efficientnet::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = efficientnet::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  efficientnet::input = efficientnet::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (efficientnet::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}

const unsigned char *class_names[5] = {"daisy", "dandelion", "roses", "sunflowers", "tulips"};
int main(int argc, char* argv[]) {

  setup();

  // Get image from provider.
  if (kTfLiteOk != GetImage(128, 128, 3, efficientnet::input->data.uint8)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(efficientnet);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != efficientnet::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(efficientnet);
#ifdef DEBUG_CYCLE
  efficientnet::profiler.LogTicksPerTagCsv();
#endif
#ifdef DEBUG_LAYER_BY_LAYER
  TF_LITE_ENSURE_STATUS(
    tflite::DumpLayerByLayerData(*efficientnet::interpreter, efficientnet::model, "efficientnet_test_data.bin"));
#endif
  TfLiteTensor* output = efficientnet::interpreter->output(0);

 // Process the inference results.
  float max = output->data.f[0];
  float score, precision = 0.0f;
  int32_t index = 0;
  for (int i = 0; i < sizeof(class_names); i++) {
    score = output->data.f[i];
    if (max < score) {
      max = score;
      index = i;
      precision = score;
    }
  }
  printf("Predict result is %s, precision: %f\r\n", class_names[index], precision);

  /* Check Result */
  if (strcmp(class_names[index], "roses") != 0 || fabs(precision - 0.99) > 0.01) {
    printf("Result Error!\r\n");
  } else {
    printf("Compare Pass\r\n");
  }

  return kTfLiteOk;
}
