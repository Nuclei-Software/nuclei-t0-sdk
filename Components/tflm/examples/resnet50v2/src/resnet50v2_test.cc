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
#include "resnet50_v2_224_int8.h"

#include "nmsis_bench.h"

#ifdef DEBUG_LAYER_BY_LAYER
#include "utils.h"
#endif

BENCH_DECLARE_VAR()

namespace resnet50 {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 3 * 1024 * 1024;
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
  resnet50::model = tflite::GetModel(___pretrained_models_resnet50_v2_224_int8_tflite);
  if (resnet50::model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\n",
        resnet50::model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<10>  op_resolver;
  TF_LITE_ASSERT(op_resolver.AddQuantize() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddPad() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddConv2D() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMaxPool2D() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMul() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddAdd() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddMean() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddFullyConnected() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddSoftmax() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddDequantize() == kTfLiteOk);

  // Build an interpreter to run the model with.
#ifdef DEBUG_CYCLE
  tflite::MicroProfilerInterface* profiler = &resnet50::profiler;
#else
  tflite::MicroProfilerInterface* profiler = nullptr;
#endif
#ifdef DEBUG_LAYER_BY_LAYER
  constexpr bool kPreserveAllTensors = true;
#else
  constexpr bool kPreserveAllTensors = false;
#endif
  static tflite::MicroInterpreter static_interpreter(
      resnet50::model, op_resolver, resnet50::tensor_arena, resnet50::kTensorArenaSize,
      nullptr, profiler, kPreserveAllTensors);
  resnet50::interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = resnet50::interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Obtain a pointer to the model's input tensor
  resnet50::input = resnet50::interpreter->input(0);

  // Make sure the input has the properties we expect
  if (resnet50::input == nullptr) {
    MicroPrintf("Input tensor is null.");
    return;
  }
}

extern const char *class_names[1000];

// 定义一个结构体来存储数组元素及其原始索引
typedef struct {
    float precision; // 数组元素的值
    int index; // 原始索引
} Element;

// 比较函数，用于qsort，注意这里是针对浮点数的比较
int compare(const void *a, const void *b) {
    float diff = ((Element *)b)->precision - ((Element *)a)->precision;
    if (diff > 0) return 1;
    else if (diff < 0) return -1;
    else return 0;
}

void findTopK(float array[], int n, int k, Element topk[]) {
    // 创建并初始化结构体数组
    Element elements[n];
    for (int i = 0; i < n; ++i) {
        elements[i].precision = array[i];
        elements[i].index = i;
    }

    // 使用qsort对结构体数组按value字段降序排序
    qsort(elements, n, sizeof(Element), compare);

    // 复制前k个元素到topk数组
    for (int i = 0; i < k; ++i) {
        topk[i].precision = elements[i].precision;
        topk[i].index = elements[i].index;
    }
}

int main(int argc, char* argv[]) {
  BENCH_INIT();

  setup();
 
  // Get image from provider.
  if (kTfLiteOk != GetImage(224, 224, 3, resnet50::input->data.uint8)) {
    MicroPrintf("Image capture failed.");
  }
  BENCH_START(resnet50v2);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != resnet50::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(resnet50v2);
#ifdef DEBUG_CYCLE
  resnet50::profiler.LogTicksPerTagCsv();
#endif
#ifdef DEBUG_LAYER_BY_LAYER
  TF_LITE_ENSURE_STATUS(
    tflite::DumpLayerByLayerData(*resnet50::interpreter, resnet50::model, "resnet50v2_test_data.bin"));
#endif

  TfLiteTensor* output = resnet50::interpreter->output(0);

  // Process the inference results.
  float *output_array = output->data.f;
  int output_array_len = 1000;
  int k = 3; // Top-K的K值

  Element topk[k];
  findTopK(output_array, output_array_len, k, topk);

  // 输出Top-K的值和它们的原始索引
  for (int i = 0; i < k; ++i) {
      printf("Top%d is %s, precision: %f\n", i, class_names[topk[i].index], topk[i].precision);
  }

  /* Check Result, Only check Top0 */
  if (strcmp(class_names[topk[0].index], "burrito") != 0 || fabs(topk[0].precision - 0.83) > 0.01) {
    printf("Result Error!\r\n");
  } else {
    printf("Compare Pass\r\n");
  }

  return kTfLiteOk;
}
