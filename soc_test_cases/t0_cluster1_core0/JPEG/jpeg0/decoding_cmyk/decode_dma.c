
/* Includes ------------------------------------------------------------------*/
#include "decode_dma.h"
#include "image_64x64.h"

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
  uint8_t State;  
  uint8_t *DataBuffer;
  uint32_t DataBufferSize;

}jpeg_data_buffer_t;

/* Private define ------------------------------------------------------------*/

#define JPEG_CHUNK_SIZE_IN  ((uint32_t)(64 * 1024)) 
#define JPEG_CHUNK_SIZE_OUT ((uint32_t)(64 * 1024))

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

uint8_t g_jpeg_out_buffer[IMAGE_SIZE];

volatile uint32_t g_jpeg_decode_done = 0;

unsigned long g_jpeg_frame_addr;
unsigned long g_jpeg_src_addr;
uint32_t g_jpeg_input_size;
uint32_t g_jpeg_input_index;

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Decode_DMA
  * @param Jpegx: JPEG handle pointer
  * @param  FrameSourceAddress    : video buffer adress.
  * @param  DestAddress : YCbCr destination Frame Buffer Address.
  * @retval None
  */
uint32_t jpeg_test_decode_dma(jpeg_handle_t *Jpegx, unsigned long FrameSourceAddress, uint32_t FrameSize, uint8_t **ImageAddress)
{
    g_jpeg_src_addr =  FrameSourceAddress ;
    *ImageAddress = g_jpeg_out_buffer;
    g_jpeg_input_index=0;
    g_jpeg_input_size = FrameSize;

    g_jpeg_decode_done = 0;
   
    /* Start JPEG decoding with DMA method */
    jpeg_decode_dma(Jpegx ,(uint8_t *)g_jpeg_src_addr ,JPEG_CHUNK_SIZE_IN, g_jpeg_out_buffer, IMAGE_SIZE);

    return 0;
 }

/**
  * @brief  JPEG Info ready callback
  * @param Jpegx: JPEG handle pointer
  * @param pInfo: JPEG Info Struct pointer
  * @retval None
  */
void jpeg_info_ready_callback(jpeg_handle_t *Jpegx, jpeg_config_t *pInfo)
{  
}

/**
  * @brief  JPEG Get Data callback
  * @param Jpegx: JPEG handle pointer
  * @param NbDecodedData: Number of decoded (consummed) bytes from input buffer
  * @retval None
  */
void jpeg_get_data_callback(jpeg_handle_t *Jpegx, uint32_t NbDecodedData)
{
}

/**
  * @brief  JPEG Data Ready callback
  * @param Jpegx: JPEG handle pointer
  * @param pDataOut: pointer to the output data buffer
  * @param OutDataLength: length of output buffer in bytes
  * @retval None
  */
void jpeg_data_ready_callback (jpeg_handle_t *Jpegx, uint8_t *pDataOut, uint32_t OutDataLength)
{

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

/**
  * @brief  JPEG Decode complete callback
  * @param Jpegx: JPEG handle pointer
  * @retval None
  */
void jpeg_decode_cplt_callback(jpeg_handle_t *Jpegx)
{    
  g_jpeg_decode_done = 1; 
}
