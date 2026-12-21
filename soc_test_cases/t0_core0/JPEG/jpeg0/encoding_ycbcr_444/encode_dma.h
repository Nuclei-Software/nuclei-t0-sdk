/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ENCODE_DMA_H
#define __ENCODE_DMA_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported variables --------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
uint32_t jpeg_test_encode_dma(jpeg_handle_t *Jpegx, unsigned long RGBImageBufferAddress, uint32_t RGBImageSize_Bytes, uint8_t **Jpeg_file);
uint32_t jpeg_test_encode_output_handler(jpeg_handle_t *Jpegx);
void jpeg_test_encode_input_handler(jpeg_handle_t *Jpegx);

#endif /* __ENCODE_DMA_H */
