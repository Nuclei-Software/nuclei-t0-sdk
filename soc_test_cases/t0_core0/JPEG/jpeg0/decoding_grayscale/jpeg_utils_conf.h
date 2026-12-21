/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef  __JPEG_UTILS_CONF_H__
#define  __JPEG_UTILS_CONF_H__

/* Includes ------------------------------------------------------------------*/

#include "t0_sdk_hal.h"

/* Private define ------------------------------------------------------------*/
/** @addtogroup JPEG_Private_Defines
  * @{
  */

/* JPEG Color format definition for JPEG encoding/Decoding : Should not be modified*/
#define JPEG_ARGB8888            0  /* ARGB8888 Color Format */
#define JPEG_RGB888              1  /* RGB888 Color Format   */
#define JPEG_RGB565              2  /* RGB565 Color Format   */
#define JPEG_YCBCR               3  /* YCBCR Format */
#define JPEG_GRAYSCALE           4  /* GRAYSCALE Format */
#define JPEG_CMYK                5  /* CMYK Format */

#endif /* __JPEG_UTILS_CONF_H__ */
