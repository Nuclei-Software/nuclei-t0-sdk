/*
 * Licensed under the Apache License, Version 2.0 (the "License");
 */
#ifndef TENSORFLOW_LITE_MICRO_KERNELS_FUSED_PAD_POOLING_H_
#define TENSORFLOW_LITE_MICRO_KERNELS_FUSED_PAD_POOLING_H_

#include "tensorflow/lite/micro/builtin_op_data.h"
#include "tensorflow/lite/micro/kernels/internal/types.h"
#include "tensorflow/lite/micro/micro_common.h"

namespace tflite {
namespace micro {
TFLMRegistration* Register_PAD_MAX_POOL_2D();
TFLMRegistration* Register_PAD_AVERAGE_POOL_2D();
}  // namespace micro
}  // namespace tflite
#endif  // TENSORFLOW_LITE_MICRO_KERNELS_FUSED_PAD_POOLING_H_
