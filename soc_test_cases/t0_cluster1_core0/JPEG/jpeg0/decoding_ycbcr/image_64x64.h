/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __IMAGE_64x64_H
#define __IMAGE_64x64_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

#include "main.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define IMAGE_WIDTH  ((uint32_t)64)
#define IMAGE_HEIGHT ((uint32_t)64)

#if (JPEG_FORMAT == JPEG_ARGB8888)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 4)
  extern const uint8_t Image_ARGB8888[IMAGE_SIZE];

#elif(JPEG_FORMAT == JPEG_RGB888)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 3)
  extern const uint8_t Image_RGB888[IMAGE_SIZE];
  extern const uint8_t image_jpg[2080];
  extern const uint8_t Image_RGB_REDECODE[IMAGE_SIZE];
#elif(JPEG_FORMAT == JPEG_RGB565)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 2)
  extern const uint8_t Image_RGB565[IMAGE_SIZE];
#elif(JPEG_FORMAT == JPEG_YCBCR)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 3)
  extern const uint8_t Image_YCBCR[IMAGE_SIZE];
  extern const uint8_t image_jpg[2080];
  extern const uint8_t Image_YCBCR_REDECODE[IMAGE_SIZE];
#elif(JPEG_FORMAT == JPEG_GRAYSCALE)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 1)
  extern const uint8_t Image_GRAYSCALE[IMAGE_SIZE];
  extern const uint8_t image_jpg[1224];
  extern const uint8_t Image_GRAYSCALE_REDECODE[IMAGE_SIZE];
#elif(JPEG_FORMAT == JPEG_CMYK)
  #define IMAGE_SIZE  ((uint32_t)IMAGE_HEIGHT * IMAGE_WIDTH * 4)
  extern const uint8_t Image_CMYK[IMAGE_SIZE];
  extern const uint8_t image_jpg[3532];
  extern const uint8_t Image_CMYK_REDECODE[IMAGE_SIZE];
#else
  #error "unknown JPEG_FORMAT "
#endif /* JPEG_FORMAT */
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

#ifdef __cplusplus
}
#endif

#endif /* __IMAGE_64x64_H */
/*************************** End of file ****************************/
