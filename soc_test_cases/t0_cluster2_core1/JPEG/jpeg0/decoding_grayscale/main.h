/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

/* Includes ------------------------------------------------------------------*/
#include "t0_sdk_hal.h"
#include "jpeg_utils_conf.h"

#define JPEG_FORMAT    JPEG_GRAYSCALE
#define IMAGE_JPG_SIZE (sizeof(image_jpg)/sizeof(image_jpg[0]))

#define JPEG_OUTPUT_DATA_BUFFER     (0xf88000000 + 65536 - IMAGE_SIZE)
#define JPEG_INPUT_DATA_BUFFER      (0xf88000000 + 65536 - 2*IMAGE_SIZE)

/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void jpeg_test_error_handler(void);

#endif /* __MAIN_H */
