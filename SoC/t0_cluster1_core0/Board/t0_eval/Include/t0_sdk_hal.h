
#ifndef _T0_SDK_HAL_H
#define _T0_SDK_HAL_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0_eval.h"

#ifndef DISABLE_NSDK_DEBUG
#define NSDK_DEBUG(fmt, ...)    printf(fmt, ##__VA_ARGS__)
#else
#define NSDK_DEBUG(fmt, ...)
#endif

#define SOC_DEBUG_USART USART0
#define SOC_DEBUG_UART SOC_DEBUG_USART

#ifndef NUCLEI_BANNER
#define NUCLEI_BANNER       1
#endif

#ifdef __cplusplus
}
#endif
#endif
