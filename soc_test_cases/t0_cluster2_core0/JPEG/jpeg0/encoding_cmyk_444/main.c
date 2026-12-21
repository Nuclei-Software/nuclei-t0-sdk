/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier: Apache-2.0
  *
  * Licensed under the Apache License, Version 2.0 (the License); you may
  * not use this file except in compliance with the License.
  * You may obtain a copy of the License at
  *
  * www.apache.org/licenses/LICENSE-2.0
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an AS IS BASIS, WITHOUT
  * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  */

#include <stdio.h>
#include <string.h>
#include "main.h"
#include "encode_dma.h"
#include "image_64x64.h"

jpeg_handle_t g_jpeg_handle;
jpeg_config_t g_jpeg_info;
unsigned long g_jpeg_rgb_img_addr;
uint8_t *jpeg_file;

/**
  * @brief  On Error Handler.
  * @param  None
  * @retval None
  */
void jpeg_test_error_handler(void)
{
    printf("err cfg!");
    while(1) { ; } /* Blocking on error */
}

/**
  * @brief  This function handles JPEG interrupt request.
  * @param  None
  * @retval None
  */
void JPEG0_IRQHandler(void)
{
    jpeg_irq_handler(&g_jpeg_handle);
}

/**
  * @brief  Get the images sizes from BMP header.
  * @param  pInfo : pointer to the Info structure
  * @retval None
  */
void jpeg_test_get_rgb_info(jpeg_config_t *pInfo)
{
    /* Read Images Sizes */
    pInfo->ImageWidth         = IMAGE_WIDTH;
    pInfo->ImageHeight        = IMAGE_HEIGHT;

    /* Jpeg Encoding Setting to be setted by users */
    pInfo->ChromaSubsampling  = JPEG_CHROMA_SAMPLING;
    pInfo->ColorSpace         = JPEG_COLOR_SPACE;
    pInfo->ImageQuality       = JPEG_IMAGE_QUALITY;

    /*Check if Image Sizes meets the requirements */
    if (((pInfo->ImageWidth % 8) != 0 ) || ((pInfo->ImageHeight % 8) != 0 ) || \
        (((pInfo->ImageWidth % 16) != 0 ) && (pInfo->ColorSpace == JPEG_YCBCR_COLORSPACE) && (pInfo->ChromaSubsampling != JPEG_444_SUBSAMPLING)) || \
        (((pInfo->ImageHeight % 16) != 0 ) && (pInfo->ColorSpace == JPEG_YCBCR_COLORSPACE) && (pInfo->ChromaSubsampling == JPEG_420_SUBSAMPLING)))
    {
        jpeg_test_error_handler();
    }
}

ErrStatus jpeg_test_memory_compare(const uint8_t* src, uint32_t* dst, uint32_t length)
{
    uint32_t src_tmp = 0;
    while (length--) {
        src_tmp = (uint32_t)(*src++ | *src++<<8 | *src++<<16 | *src++<<24);
        
        if(src_tmp != *dst++) {
            printf("%0#x %0#x\n\r",src_tmp ,*dst++);
            return ERROR;
        }
    }
    return SUCCESS;
}

void main(void)
{

    #ifdef MISC_HAS_JPEG0_HAS_CLK
    jpeg0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_JPEG0_RST
    jpeg0_set_rst(DISABLE);
    jpeg0_set_rst(ENABLE);
    #endif
    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_JPEG0_CLK_DIV
    jpeg0_clk_div(0);
    #endif
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt JPEG0_IRQn */
    ECLIC_Register_IRQ(JPEG0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    JPEG0_IRQHandler);

    uint32_t encode_done = 0;

#if (JPEG_FORMAT == JPEG_ARGB8888)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_ARGB8888);
#elif(JPEG_FORMAT == JPEG_RGB888)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_RGB888);
#elif(JPEG_FORMAT == JPEG_RGB565)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_RGB565);
#elif(JPEG_FORMAT == JPEG_YCBCR)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_YCBCR);
#elif(JPEG_FORMAT == JPEG_GRAYSCALE)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_GRAYSCALE);
#elif(JPEG_FORMAT == JPEG_CMYK)
    g_jpeg_rgb_img_addr = (unsigned long)(uintptr_t)(Image_CMYK);
#endif /* JPEG_FORMAT */

    /* printf("jpeg encoding ...\n\r"); */
    /* jpeg cfg */ 
    g_jpeg_handle.Instance = JPEG0;
    jpeg_init(&g_jpeg_handle);

    jpeg_test_encode_dma(&g_jpeg_handle, g_jpeg_rgb_img_addr, IMAGE_SIZE, &jpeg_file);

    do
    {
        encode_done = jpeg_test_encode_output_handler(&g_jpeg_handle);
    } while(encode_done == 0);

    /* compare */
    if(SUCCESS != jpeg_test_memory_compare(image_jpg, (uint32_t*)jpeg_file, IMAGE_JPG_SIZE)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while(1);
}
