/**
 *  @ingroup Public
 */

/**
 * @addtogroup Utils
 * @{
 */
#ifdef USE_NACC

#include "utils.h"
#ifdef __cplusplus
extern "C" {
#endif
  /**
   * @brief Find positive integers A, B, C with A*B*C=N, C<=max_val.
   *        Prioritizes largest C, then balances A and B.
   * @param N Total elements.
   * @param A Output factor (usually larger).
   * @param B Output factor (usually smaller).
   * @param C Output factor (largest possible <= max_val).
   * @param max_val Upper bound for C.
   * @return 0 on success (always if N>0 and max_val>0).
   */
  int8_t split_1D_into_3D(int N, int *A, int *B, int *C, int max_val)
  {
      int best_A = 1;
      int best_B = 1;
      int best_C = 1;
  
      int limit = (N < max_val) ? N : max_val;
      for (best_C = limit; best_C >= 1; best_C--) {
          if (N % best_C == 0)
              break;
      }
  
      int rem = N / best_C;
      int max_B = (int)sqrtf(((float32_t)rem));
      for (best_B = max_B; best_B >= 1; best_B--) {
          if (rem % best_B == 0)
              break;
      }
      best_A = rem / best_B;
  
      *A = best_A;
      *B = best_B;
      *C = best_C;
  
      return 0;
  }
  
  /**
   * @brief Find positive integers B, C with B*C=N and C <= max_val.
   *        Chooses the largest possible C (hence smallest B) among divisors.
   * @param N        Product to factorize.
   * @param B        Output factor (N / C).
   * @param C        Output factor (largest divisor <= max_val).
   * @param max_val  Upper bound for C.
   * @return 0       Always succeeds (since C=1 always divides N).
   */
  int8_t split_1D_into_2D(int N, int *B, int *C, int max_val)
  {
      int best_B = 1;
      int best_C = 1;
  
      int limit = (N < max_val) ? N : max_val;
      for (best_C = limit; best_C >= 1; best_C--) {
          if (N % best_C == 0)
              break;
      }
  
      best_B = N / best_C;
  
      *B = best_B;
      *C = best_C;
  
      return 0;
  }

  int32_t MultiplyByQuantizedMultiplier(int32_t x, int32_t quantized_multiplier, int shift) {
    int left_shift = (shift > 0) ? shift : 0;
    int right_shift = (shift > 0) ? 0 : -shift;

    int32_t mul_result = MUL_SAT((int32_t)(x * (1 << left_shift)), quantized_multiplier);

    return DIV_POW2(mul_result, right_shift);
  }

#ifdef __cplusplus
}
#endif

#endif /* #ifdef USE_NACC */


#ifdef DEBUG_LAYER_BY_LAYER
  #include <algorithm>
  #include <cstdint>
  #include <cstdlib>
  #include <cstring>
  #include <fstream>
  #include <iterator>
  #include <limits>
  #include <memory>
  #include <string>
  #include <type_traits>
  #include <utility>
  #include <vector>

  #include "flatbuffers/flatbuffers.h"
  #include "tensorflow/lite/micro/c/c_api_types.h"
  #include "tensorflow/lite/micro/micro_interpreter.h"
  #include "tensorflow/lite/micro/micro_log.h"
  #include "tensorflow/lite/micro/micro_utils.h"
  #include "tensorflow/lite/micro/kernels/kernel_util.h"
#endif

namespace tflite {


#ifdef DEBUG_LAYER_BY_LAYER
  #include "tensorflow/lite/micro/tools/layer_by_layer_schema_generated.h"
  
#ifdef __cplusplus
extern "C" {
#endif
      void* __dso_handle = &__dso_handle;
#ifdef __cplusplus
}
#endif
  
  bool SaveFile(const char* name, const char* buf, size_t len) {
    std::ofstream ofs(name, std::ofstream::binary);
    if (!ofs.is_open()) return false;
    // ofs.write(buf, len);
    // return !ofs.bad();

    // Write in chunks and print a progress bar every 10%.
    constexpr size_t kChunkSize = 64 * 1024;
    size_t written = 0;
    size_t last_pct = 0;

    while (written < len) {
      size_t chunk = (len - written < kChunkSize) ? (len - written) : kChunkSize;
      ofs.write(buf + written, chunk);
      if (ofs.bad()) return false;
      written += chunk;

      size_t pct = (written * 100ULL) / len;
      if (pct - last_pct >= 10 || written == len) {
        last_pct = pct;
        char bar[21];
        size_t filled = pct / 5;  // 20 segments
        for (size_t i = 0; i < 20; ++i) bar[i] = (i < filled) ? '=' : '-';
        bar[20] = '\0';
        MicroPrintf("    [%s] %3zu%% (%zu/%zu bytes)", bar, pct, written, len);
      }
    }
    return true;
  }

  // Skip dumping tensors larger than this many bytes
  constexpr size_t kMaxDumpTensorBytes = 4 * 1024 * 1024;

  // Upper bound for the heap probe below. Not a dump limit — the actual
  // capacity is whatever the heap can provide, discovered at runtime.
  constexpr size_t kProbeMaxBytes = 64 * 1024 * 1024;

  // Estimated flatbuffer overhead (shape vectors, tables, offset vectors).
  constexpr size_t kBuilderOverheadMargin = 64 * 1024;

  // Probe the largest contiguous heap block available for the builder.
  size_t ProbeMaxAllocBytes() {
    for (size_t size = kProbeMaxBytes; size >= 1024 * 1024; size -= 1024 * 1024) {
      void* p = malloc(size);
      if (p != nullptr) {
        free(p);
        return size;
      }
    }
    return 1024 * 1024;
  }
  
  TfLiteStatus ConvertTensorType(TfLiteType type, TensorTypes& tensor_type) {
    switch (type) {
      case kTfLiteFloat16:
        tensor_type = TensorTypes_FLOAT16;
        return kTfLiteOk;
      case kTfLiteBFloat16:
        tensor_type = TensorTypes_BFLOAT16;
        return kTfLiteOk;
      case kTfLiteFloat32:
        tensor_type = TensorTypes_FLOAT32;
        return kTfLiteOk;
      case kTfLiteFloat64:
        tensor_type = TensorTypes_FLOAT64;
        return kTfLiteOk;
      case kTfLiteInt16:
        tensor_type = TensorTypes_INT16;
        return kTfLiteOk;
      case kTfLiteUInt16:
        tensor_type = TensorTypes_UINT16;
        return kTfLiteOk;
      case kTfLiteInt32:
        tensor_type = TensorTypes_INT32;
        return kTfLiteOk;
      case kTfLiteUInt32:
        tensor_type = TensorTypes_UINT32;
        return kTfLiteOk;
      case kTfLiteUInt8:
        tensor_type = TensorTypes_UINT8;
        return kTfLiteOk;
      case kTfLiteInt8:
        tensor_type = TensorTypes_INT8;
        return kTfLiteOk;
      case kTfLiteInt64:
        tensor_type = TensorTypes_INT64;
        return kTfLiteOk;
      case kTfLiteUInt64:
        tensor_type = TensorTypes_UINT64;
        return kTfLiteOk;
      case kTfLiteString:
        tensor_type = TensorTypes_STRING;
        return kTfLiteOk;
      case kTfLiteBool:
        tensor_type = TensorTypes_BOOL;
        return kTfLiteOk;
      case kTfLiteComplex64:
        tensor_type = TensorTypes_COMPLEX64;
        return kTfLiteOk;
      case kTfLiteComplex128:
        tensor_type = TensorTypes_COMPLEX128;
        return kTfLiteOk;
      case kTfLiteResource:
        tensor_type = TensorTypes_RESOURCE;
        return kTfLiteOk;
      case kTfLiteVariant:
        tensor_type = TensorTypes_VARIANT;
        return kTfLiteOk;
      case kTfLiteNoType:
        MicroPrintf("Unsupported data type %d in tensor\n", tensor_type);
        return kTfLiteError;
    }
    return kTfLiteOk;
  }
  
  // Serializes each layer's tensor data directly into the flatbuffer builder,
  // avoiding the intermediate ModelTestDataT copy (single copy in memory).
  TfLiteStatus StoreLayerByLayerData(MicroInterpreter& interpreter,
                                     const ModelT& tflite_model,
                                     flatbuffers::FlatBufferBuilder& fbb,
                                     size_t builder_capacity) {
    size_t total_dumped_bytes = 0;
    bool stop_dumping = false;
    std::vector<flatbuffers::Offset<SubgraphData>> subgraph_offsets;

    for (size_t i = 0; i < tflite_model.subgraphs.size() && !stop_dumping; ++i) {
      std::vector<flatbuffers::Offset<TensorData>> tensor_offsets;

      size_t num_operators = tflite_model.subgraphs[i]->operators.size();
      size_t num_tensors = tflite_model.subgraphs[i]->tensors.size();

      MicroPrintf("=== Subgraph %zu ===, total operators: %zu", i, num_operators);

      size_t start_operator = 0;
      size_t end_operator = num_operators;
      for (size_t j = start_operator; j < end_operator && !stop_dumping; ++j) {
        // Print operator (layer) name
        const auto& op_t = tflite_model.subgraphs[i]->operators[j];
        uint32_t opcode_idx = op_t->opcode_index;
        const auto& opcode = tflite_model.operator_codes[opcode_idx];
        const char* op_name = opcode->custom_code.empty()
            ? EnumNameBuiltinOperator(
                  static_cast<BuiltinOperator>(opcode->builtin_code))
            : opcode->custom_code.c_str();
        MicroPrintf("  Layer %zu: %s", j, op_name);

        // Helper to serialize one tensor (input or output) into the builder.
        auto record_tensor = [&](int32_t tensor_idx, int32_t input_slot) {
          if (tensor_idx < 0 ||
              static_cast<size_t>(tensor_idx) >= num_tensors) {
            MicroPrintf("  tensor index %d out of range (num_tensors=%zu), skip",
                        tensor_idx, num_tensors);
            return;
          }

          TfLiteEvalTensor* eval_tensor =
              interpreter.GetTensor(tensor_idx, static_cast<int>(i));
          if (eval_tensor == nullptr) {
            MicroPrintf("  GetTensor null for index %d, skip", tensor_idx);
            return;
          }
          if (eval_tensor->dims == nullptr) {
            MicroPrintf("  tensor %d dims null (type=%d), skip",
                        tensor_idx, eval_tensor->type);
            return;
          }

          const size_t num_bytes = EvalTensorBytes(eval_tensor);
          if (num_bytes > kMaxDumpTensorBytes) {
            MicroPrintf("  tensor %d size %u > %u bytes, skip",
                        tensor_idx, (unsigned)num_bytes,
                        (unsigned)kMaxDumpTensorBytes);
            return;
          }
          if (total_dumped_bytes + num_bytes + kBuilderOverheadMargin >
              builder_capacity) {
            MicroPrintf("  total dumped %u bytes + %u > capacity %u,"
                        " stop dumping (skip tensor %d), keep first %zu operators",
                        (unsigned)total_dumped_bytes, (unsigned)num_bytes,
                        (unsigned)builder_capacity, tensor_idx, j);
            stop_dumping = true;
            return;
          }

          uint8_t* vals = micro::GetTensorData<uint8_t>(eval_tensor);
          if (vals == nullptr) {
            MicroPrintf("  tensor %d data null (type=%d), skip",
                        tensor_idx, eval_tensor->type);
            return;
          }

          TensorTypes dtype;
          ConvertTensorType(eval_tensor->type, dtype);

          // Copy directly into the flatbuffer builder (the only copy).
          auto shape_off = fbb.CreateVector<int32_t>(
              reinterpret_cast<const int32_t*>(eval_tensor->dims->data),
              static_cast<size_t>(eval_tensor->dims->size));
          auto data_off = fbb.CreateVector<uint8_t>(vals, num_bytes);
          tensor_offsets.push_back(CreateTensorData(
              fbb, static_cast<uint32_t>(input_slot),
              static_cast<uint32_t>(tensor_idx), shape_off, dtype, data_off,
              static_cast<uint32_t>(num_bytes), static_cast<uint32_t>(j)));
          total_dumped_bytes += num_bytes;
        };

  #ifdef DEBUG_LAYER_BY_LAYER_INPUTS
        // ── inputs ──
        for (size_t k = 0;
             k < op_t->inputs.size() && !stop_dumping; ++k) {
          int32_t tensor_idx = op_t->inputs[k];
          MicroPrintf("    input[%zu] tensor=%d", k, tensor_idx);
          record_tensor(tensor_idx, static_cast<int32_t>(k));
        }
  #endif

        // ── outputs ──
        for (size_t k = 0; k < op_t->outputs.size() && !stop_dumping; ++k) {
          int32_t tensor_idx = op_t->outputs[k];
          MicroPrintf("    output tensor=%d", tensor_idx);
          record_tensor(tensor_idx, -1);
        }
      }

      auto outputs_off = fbb.CreateVector(tensor_offsets);
      subgraph_offsets.push_back(
          CreateSubgraphData(fbb, outputs_off, static_cast<uint32_t>(i)));
    }

    auto subgraph_vec = fbb.CreateVector(subgraph_offsets);
    fbb.Finish(CreateModelTestData(fbb, 0, subgraph_vec));
    MicroPrintf("StoreLayerByLayerData done, flatbuffer size %zu bytes",
                fbb.GetSize());
    return kTfLiteOk;
  }

  TfLiteStatus DumpLayerByLayerData(
    MicroInterpreter& interpreter,
    const Model* model,
    const char* output_file_name) {
    const ModelT unpacked_model = *model->UnPack();

    // Probe the largest heap block and pre-allocate the builder once, so it
    // never reallocs (which would need old+new buffers at once). Dump as much
    // as the heap allows; StoreLayerByLayerData stops when capacity is reached.
    const size_t builder_capacity = ProbeMaxAllocBytes();
    flatbuffers::DefaultAllocator allocator;
    flatbuffers::FlatBufferBuilder fbb{builder_capacity, &allocator};
    MicroPrintf("Builder capacity: %u bytes", (unsigned)builder_capacity);

    TF_LITE_ENSURE_STATUS(
      StoreLayerByLayerData(interpreter, unpacked_model, fbb,
                            builder_capacity));
    MicroPrintf("Writing %zu bytes to %s", fbb.GetSize(), output_file_name);
    if (!SaveFile(output_file_name,
                  reinterpret_cast<const char*>(fbb.GetBufferPointer()),
                  fbb.GetSize())) {
      MicroPrintf("Could not write to %s", output_file_name);
      return kTfLiteError;
    }
    MicroPrintf("Wrote %s successfully", output_file_name);
    return kTfLiteOk;
  }
#endif

}


/**
 * @} end of Utils group
 */

