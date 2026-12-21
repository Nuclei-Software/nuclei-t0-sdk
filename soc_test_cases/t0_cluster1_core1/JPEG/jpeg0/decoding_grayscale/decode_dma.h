
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __DECODE_DMA_H
#define __DECODE_DMA_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported variables --------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
uint32_t jpeg_test_decode_dma(jpeg_handle_t *Jpegx, unsigned long FrameSourceAddress ,uint32_t FrameSize, uint8_t **ImageAddress);
#endif /* __DECODE_DMA_H */
