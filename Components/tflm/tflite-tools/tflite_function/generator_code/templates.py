"""

SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD

SPDX-License-Identifier: Apache-2.0

"""

from string import Template

_LICENSE = """/* Copyright 2023 The TensorFlow Authors. All Rights Reserved.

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
"""

# Makefile for the nuclei-sdk TFLM example build system.
makefile_template = Template(
    """TARGET = ${model_name}

NUCLEI_SDK_ROOT ?= ../../../../../

# set REBUILD_TFLM = 0 means use tflm static library, now just support rv32
# set REBUILD_TFLM = 1 means compile tflm by source which will cost a lot of time
REBUILD_TFLM ?= 1

# if USE_NACC_ALT = 1, means use NACC accelerate, else use NMSIS(CPU)
USE_NACC_ALT ?= 1
SOC ?= ns_core0
CORE ?= n300f

ARCH_EXT ?=

DOWNLOAD ?= ddr

SRCDIRS = .

INCDIRS = .

NMSIS_LIB := nmsis_nn

STDCLIB ?= newlib_small

COMMON_FLAGS := -O3

include $$(NUCLEI_SDK_ROOT)/Components/tflm/Makefile.common
"""
)

# Main inference test program.
test_template = Template(
    _LICENSE
    + """
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "tensorflow/lite/micro/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/micro/schema/schema_generated.h"

#include "${model_name}_model_data.h"
#include "nmsis_bench.h"
${extra_includes}
BENCH_DECLARE_VAR()

namespace {
const tflite::Model* model = nullptr;
tflite::MicroInterpreter* interpreter = nullptr;
TfLiteTensor* input = nullptr;

// Adjust this size to fit your model's memory requirements.
constexpr int kTensorArenaSize = 4 * 1024 * 1024;
static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace

void setup() {
  tflite::InitializeTarget();

  // Map the model into a usable data structure. This doesn't involve any
  // copying or parsing, it's a very lightweight operation.
  model = tflite::GetModel(${array_name});
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf(
        "Model provided is schema version %d not equal "
        "to supported version %d.\\n",
        model->version(), TFLITE_SCHEMA_VERSION);
  }

  static tflite::MicroMutableOpResolver<${num_ops}> op_resolver;
${add_calls}

  // Build an interpreter to run the model with.
  static tflite::MicroInterpreter static_interpreter(
      model, op_resolver, tensor_arena, kTensorArenaSize);
  interpreter = &static_interpreter;

  // Allocate memory from the tensor_arena for the model's tensors.
  TfLiteStatus allocate_status = interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  input = interpreter->input(0);
}

// Fill the input tensor with random values. The model input shape is
// [${input_shape}].
void fill_input_random() {
  constexpr int kInputElements = ${input_elements};
  // Seed with the CPU cycle counter so the input differs between runs.
  srand(static_cast<unsigned int>(47));
  for (int i = 0; i < kInputElements; ++i) {
    input->data.${input_field}[i] = ${input_value_expr};
  }
}

int main(int argc, char* argv[]) {
  BENCH_INIT();

  setup();

  fill_input_random();

  BENCH_START(${model_name});
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
    return -1;
  }
  BENCH_END(${model_name});

  TfLiteTensor* output = interpreter->output(0);

${output_block}

  return kTfLiteOk;
}
"""
)
