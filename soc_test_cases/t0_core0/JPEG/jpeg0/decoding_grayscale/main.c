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
#include "decode_dma.h"
#include "image_64x64.h"

extern volatile uint32_t g_jpeg_decode_done;

jpeg_handle_t    g_jpeg_handle;
static jpeg_config_t       g_jpeg_info;
uint8_t *image_file;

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

/* Private functions ---------------------------------------------------------*/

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

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
int main(void)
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

    /*##-1- JPEG Initialization ################################################*/   
    /* Init the HAL JPEG driver */
    /* printf("jpeg decoding ...\n\r"); */
    /* jpeg cfg */ 
    g_jpeg_handle.Instance = JPEG0;
    jpeg_init(&g_jpeg_handle); 
  
    jpeg_test_decode_dma(&g_jpeg_handle, (unsigned long)(uintptr_t)image_jpg, IMAGE_JPG_SIZE , &image_file);
    
    /*##-4- Wait till end of JPEG decoding #*/
    while(g_jpeg_decode_done == 0) {}
    
    /*##-5- Get JPEG Info  ###############################################*/
    g_jpeg_info = g_jpeg_handle.Conf;
    
    /* compare */
    if(SUCCESS != jpeg_test_memory_compare(Image_GRAYSCALE_REDECODE, (uint32_t*)image_file, IMAGE_SIZE/4)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    /* Infinite loop */
    while (1){}
}
