#ifndef _DCMI_H
#define _DCMI_H

#include "nuclei_sdk_hal.h"
#include "disp.h"

#define DCMI_RGB565_IN_SIZE                ((WIDTH * HEIGHT) << 1)
#define DCMI_RGB888_IN_SIZE                ((WIDTH * HEIGHT) * 3)
#define DCMI_ARGB888_IN_SIZE               ((WIDTH * HEIGHT) << 2)
// DCMI output frame
#define DCMI_GET_RGB565_FRM        1 
#define DCMI_GET_ARGB8888_FRM      2
#define DCMI_GET_GREYSCALE_FRM     3
#define DCMI_GET_HISTOGRAM_FRM     4
#define DCMI_GET_JPEG_FRM          5
#define DCMI_GET_RAW_FRM           6

#define DCMI_OUTPUT_FRM_SLT        DCMI_GET_RGB565_FRM

#if (DCMI_OUTPUT_FRM_SLT == DCMI_GET_RGB565_FRM)
#define DCMI_OUTPUT_FRM_SIZE_IN_BYTE        DCMI_RGB565_IN_SIZE // DCMI_RGB888_IN_SIZE // 
#elif (DCMI_OUTPUT_FRM_SLT == DCMI_GET_ARGB8888_FRM)
#define DCMI_OUTPUT_FRM_SIZE_IN_BYTE        DCMI_ARGB888_IN_SIZE
#else
#define DCMI_OUTPUT_FRM_SIZE_IN_BYTE        DCMI_RGB565_IN_SIZE
#endif

extern DCMI_HandleTypeDef  DCMI_Handler;

extern void dcmi_config(uint8_t inputMode, uint32_t inputFrame, uint8_t outChannel, uint32_t outputFrame);
#endif
