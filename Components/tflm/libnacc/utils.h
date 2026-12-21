/**
 *  @ingroup Public
 */
#ifndef _TF_LIBNACC_UTILS_H_
#define _TF_LIBNACC_UTILS_H_

#ifdef USE_NACC
#include "nuclei_sdk_hal.h"
#include "riscv_nnfunctions.h"
#include "riscv_nnsupportfunctions.h"

#define MAX_CHANEL_S8  2048
#define MAX_CHANEL_S16 1024
/*
 * @Brief: Search for positive integers A, B, and C that satisfy A * B * C = N.
 *  Here, A = B, and C <= max_chanel.
 *
 * @param N          The length of total elements.
 * @param A          Output pointer to store the found value of A (same as B).
 * @param B          Output pointer to store the found value of B (same as A).
 * @param C          Output pointer to store the found value of C.
 * @param max_chanel Maximum allowed value for C.
 *
 * @return 0  if a valid triplet (A, B, C) is found and assigned to outputs.
 * @return -1 if no such triplet exists within the given constraints.
 * 
 */
#ifdef __cplusplus
extern "C" {
#endif
extern int8_t split_1D_into_3D(int N, int *A, int *B, int *C, int max_chanel);

extern int8_t split_1D_into_2D(int N, int *B, int *C, int max_chanel);

extern int32_t MultiplyByQuantizedMultiplier(int32_t x, int32_t quantized_multiplier, int shift);

#ifdef __cplusplus
}
#endif

#endif /* #ifdef USE_NACC */

#ifdef __cplusplus
#ifdef DEBUG_LAYER_BY_LAYER
#include "tensorflow/lite/micro/c/c_api_types.h"

namespace tflite {

// TFLM declares MicroInterpreter in tflite::micro and re-exports it into
// tflite with `using micro::MicroInterpreter;`. Forward-declaring
// tflite::MicroInterpreter here would conflict with that using-declaration,
// so declare it in the micro namespace instead.
namespace micro {
class MicroInterpreter;
}  // namespace micro

class Model;

TfLiteStatus DumpLayerByLayerData(
    micro::MicroInterpreter& interpreter,
    const Model* model,
    const char* output_file_name);

}  // namespace tflite
#endif  // DEBUG_LAYER_BY_LAYER
#endif  // __cplusplus

#endif /* _TF_LIBNACC_UTILS_H_ */


