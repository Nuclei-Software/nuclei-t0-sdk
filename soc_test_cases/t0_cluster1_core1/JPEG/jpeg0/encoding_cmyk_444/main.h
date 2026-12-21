/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

/* Includes ------------------------------------------------------------------*/
#include "t0_sdk_hal.h"
#include "jpeg_utils_conf.h"
/* FatFs includes component */

/* Exported variables --------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define JPEG_CHROMA_SAMPLING     JPEG_444_SUBSAMPLING   /* Select Chroma Sampling: JPEG_420_SUBSAMPLING, JPEG_422_SUBSAMPLING, JPEG_444_SUBSAMPLING   */
#define JPEG_COLOR_SPACE         JPEG_CMYK_COLORSPACE  /* Select Color Space: JPEG_RGB_COLORSPACE, JPEG_YCBCR_COLORSPACE, JPEG_GRAYSCALE_COLORSPACE, JPEG_CMYK_COLORSPACE */
#define JPEG_IMAGE_QUALITY       50                     /* Set Image Quality for Jpeg Encoding */
#define JPEG_MAX_INPUT_WIDTH          800                    /* Set the Maximum of BMP images Width to be tested */
#define JPEG_MAX_INPUT_LINES          16                     /* Set Input buffer lines to 16 for YCbCr420, and 8 for YCbCr422 and YCbCr444 (to save RAM space) */

/* Exported macro ------------------------------------------------------------*/
#define JPEG_FORMAT    JPEG_CMYK
#define IMAGE_JPG_SIZE (sizeof(image_jpg)/sizeof(image_jpg[0])/4)
/* Exported functions ------------------------------------------------------- */
void jpeg_test_error_handler(void);
void jpeg_test_get_rgb_info(jpeg_config_t *pInfo);

#endif /* __MAIN_H */
