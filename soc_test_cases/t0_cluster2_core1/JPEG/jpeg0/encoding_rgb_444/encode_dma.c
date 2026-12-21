/* Includes ------------------------------------------------------------------*/
#include "encode_dma.h"

/* Private define ------------------------------------------------------------*/
#if (JPEG_FORMAT == JPEG_ARGB8888)
#define JPEG_BYTES_PER_PIXEL    4
#elif (JPEG_FORMAT == JPEG_RGB888)
#define JPEG_BYTES_PER_PIXEL    3
#elif (JPEG_FORMAT == JPEG_RGB565)
#define JPEG_BYTES_PER_PIXEL    2
#endif

#define JPEG_CHUNK_SIZE_IN   ((uint32_t)(JPEG_MAX_INPUT_WIDTH * JPEG_BYTES_PER_PIXEL * JPEG_MAX_INPUT_LINES)) 
#define JPEG_CHUNK_SIZE_OUT  ((uint32_t) (4096 + 2048))

#define JPEG_BUFFER_EMPTY       0
#define JPEG_BUFFER_FULL        1

/* Private variables ---------------------------------------------------------*/

uint8_t g_jpeg_out_buffer[JPEG_CHUNK_SIZE_OUT];

uint32_t g_jpeg_encode_done         = 0;

jpeg_config_t g_jpeg_conf;

uint32_t g_jpeg_rgb_in_size;
unsigned long g_jpeg_rgb_in_addr;

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Encode_DMA
  * @param Jpegx: JPEG handle pointer
  * @param  FileName    : jpg file path for decode.
  * @param  DestAddress : ARGB destination Frame Buffer Address.
  * @retval None
  */
uint32_t jpeg_test_encode_dma(jpeg_handle_t *Jpegx, unsigned long RGBImageBufferAddress, uint32_t RGBImageSize_Bytes, uint8_t **Jpeg_file)
{
    *Jpeg_file = g_jpeg_out_buffer;
     /* Reset Global variables */
     g_jpeg_encode_done         = 0;
 
     /* Get RGB Info */
     jpeg_test_get_rgb_info(&g_jpeg_conf);
 
    /* Fill input Buffers */  
    g_jpeg_rgb_in_addr = RGBImageBufferAddress;
    g_jpeg_rgb_in_size = RGBImageSize_Bytes;

     /* Fill Encoding Params */
     jpeg_config_encoding(Jpegx, &g_jpeg_conf);
 
     /* Start JPEG encoding with DMA method */
    jpeg_encode_dma(Jpegx, ADDR8P(g_jpeg_rgb_in_addr), g_jpeg_rgb_in_size, g_jpeg_out_buffer, JPEG_CHUNK_SIZE_OUT); 
    return 0;
}

/**
  * @brief JPEG Ouput Data BackGround processing .
  * @param Jpegx: JPEG handle pointer
  * @retval 1 : if JPEG processing has finiched, 0 : if JPEG processing still ongoing
  */
uint32_t jpeg_test_encode_output_handler(jpeg_handle_t *Jpegx)
{  
    if(g_jpeg_encode_done != 0) {
        return 1;
    }

    return 0;
}

/**
  * @brief  JPEG Error callback
  * @param Jpegx: JPEG handle pointer
  * @retval None
  */
void jpeg_error_callback(jpeg_handle_t *Jpegx)
{
    jpeg_test_error_handler();
}

/*
  * @brief JPEG Decode complete callback
  * @param Jpegx: JPEG handle pointer
  * @retval None
  */
void jpeg_encode_cplt_callback(jpeg_handle_t *Jpegx)
{    
    g_jpeg_encode_done = 1;
}
