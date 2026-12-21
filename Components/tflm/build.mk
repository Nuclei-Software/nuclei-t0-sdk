MIDDLEWARE_TFLM := $(NUCLEI_SDK_MIDDLEWARE)/tflm

TFLM_THIRD_PARTY := $(MIDDLEWARE_TFLM)/third_party


INCDIRS += $(MIDDLEWARE_TFLM) \
  $(TFLM_THIRD_PARTY)/flatbuffers/include \
  $(TFLM_THIRD_PARTY)/kissfft

CXX_SRCDIRS += \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/models \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/schema \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/arena_allocator \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/kernels \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/kernels/nmsis_nn \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/kernels/internal \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/kernels/internal/reference \
  $(MIDDLEWARE_TFLM)/tensorflow/lite/micro/memory_planner \
  $(MIDDLEWARE_TFLM)/signal/micro/kernels \
  $(MIDDLEWARE_TFLM)/signal/src \
  $(MIDDLEWARE_TFLM)/signal/src/kiss_fft_wrappers

C_SRCDIRS += \
  $(TFLM_THIRD_PARTY)/kissfft

ADDITIONAL_DEFINES := \
  -DNMSIS_NN

CC_WARNINGS := \
  -Wdouble-promotion \
  -Wunused-variable \
  -Wunused-function \
  -Wswitch \
  -Wvla \
  -Wall \
  -Wextra \
  -Wmissing-field-initializers \
  -Wstrict-aliasing \
  -Wno-unused-parameter

TFLM_COMMON_FLAGS = \
  -fno-unwind-tables \
  -fno-asynchronous-unwind-tables \
  -ffunction-sections \
  -fdata-sections \
  -fmessage-length=0 \
  -DTFLM_REMOVE_VIRTUAL_DELETE \
  -DTF_LITE_DISABLE_X86_NEON \
  -DFLATBUFFERS_LOCALE_INDEPENDENT=0 \
  -DFLATBUFFERS_PREFER_PRINTF=1 \
  $(CC_WARNINGS) \
  $(ADDITIONAL_DEFINES) \
  -Wno-unused-function

CXXFLAGS += $(TFLM_COMMON_FLAGS) \
  -std=c++17 \
  -fno-rtti \
  -fno-exceptions \
  -fno-threadsafe-statics \
  -Wnon-virtual-dtor \
  -fpermissive \
  -fno-use-cxa-atexit \
  -DTF_LITE_USE_GLOBAL_MIN \
  -DTF_LITE_USE_GLOBAL_MAX

CFLAGS += $(TFLM_COMMON_FLAGS) \
          -Wno-int-conversion

LDFLAGS += \
  -lstdc++ \
  -lm
