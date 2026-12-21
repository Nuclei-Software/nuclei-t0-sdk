
#ifndef _NUCLEI_SDK_HAL_H
#define _NUCLEI_SDK_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "t0_sdk_hal.h"

#ifndef DISABLE_NSDK_DEBUG
#define NSDK_DEBUG(fmt, ...)    printf(fmt, ##__VA_ARGS__)
#else
#define NSDK_DEBUG(fmt, ...)
#endif

#ifdef __cplusplus
}
#endif
#endif
