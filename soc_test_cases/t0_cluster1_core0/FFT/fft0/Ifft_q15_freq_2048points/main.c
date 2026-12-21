#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "tf.h"

#define FFT_SRC_ADDR_BASE            (0xf88000000 + 65536 - 2048 * 4)
#define FFT_DES_ADDR_BASE            (0xf88000000 + 65536 - 2048 * 8)
#define FFT_TF_ADDR_BASE             (0xf88000000 + 65536 - 2048 * 8 - sizeof(TF))

void memory_init(uint16_t *tf, uint32_t tf_len)
{
    for (uint32_t i = 0; i < tf_len; i++) {
        REG16(CAL_ADDR(FFT_TF_ADDR_BASE + i * 2)) = tf[i];  
    }
}

void main(void)
{
    #ifdef MISC_HAS_FFT0_HAS_CLK
    fft0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_FFT0_RST
    fft0_set_rst(DISABLE);
    fft0_set_rst(ENABLE);
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    uint8_t state0 = 1;
    /* FFT Init */
    FFT_InitTypedef FFT_InitStruct;
    FFT_InitStruct.FFT_Point       = FFT_CTRL_POINT_2048;            /* 2048 points */
    FFT_InitStruct.FFT_Mode        = FFT_CTRL_CAL_MODE_FREQ_IFFT;             /* IFFT transform based on timer domain */
    FFT_InitStruct.FFT_EN          = FFT_CTRL_EN_ENABLE;                /* Enable FFT Operation */
    FFT_InitStruct.FFT_IMode       = FFT_CTRL_INPUT_MODE_RIRI;            /* the data input format is RIRI arrangement */    
    FFT_InitStruct.FFT_DataFrom    = FFT_CTRL_DATA_FORM_Q15;          /* Set the data bit width to 16bit */
    FFT_InitStruct.FFT_Scal        = FFT_CTRL_SCAL_EN_ENABLE;           /* Enable scaling */
    FFT_InitStruct.FFT_Round       = FFT_CTRL_ROUND_EN_DISABLE;          /* Disable rounding */
    FFT_InitStruct.FFT_Shift       = FFT_CTRL_SHIFT_OFS_ENABLE;          /* enable data shift control */
    FFT_InitStruct.FFT_DES_ADDR    = CAL_ADDR_LO(FFT_DES_ADDR_BASE);           /* Set the address of FFT data output */  
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1 
    FFT_InitStruct.FFT_DES_ADDRH   = CAL_ADDR_HI(FFT_DES_ADDR_BASE);
#else
    FFT_InitStruct.FFT_DES_ADDRH   = 0;
#endif 
    fft_init(FFT0, &FFT_InitStruct);

    memory_init((uint16_t*)TF, sizeof(TF)/2);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    fft_set_src_addr(FFT0, CAL_ADDR_LO(FFT_TF_ADDR_BASE), CAL_ADDR_HI(FFT_TF_ADDR_BASE));          /* Set the address of TF data input */
#else
    fft_set_src_addr(FFT0, CAL_ADDR_LO(FFT_TF_ADDR_BASE), 0);
#endif
    fft_set_sramsel(FFT0, FFT_SRAM_SEL_TF_DATA_IN_TF);               /* Set the handling data as the rotation factor */   
    fft_cmd(FFT0, FFT_CFG_DONE_STATUS);                            /* Start handling */
    while (RESET == fft_get_it_status(FFT0, FFT_INT_STATUS_TF_DONE_INTR));/* Waiting for handling to complete */

    for (uint32_t i = 0; i < 2048; i++) {
        ((uint16_t*)(CAL_ADDR(FFT_SRC_ADDR_BASE)))[i * 2] = i * 2 + 0x1212;
        ((uint16_t*)(CAL_ADDR(FFT_SRC_ADDR_BASE)))[i * 2 + 1] = i * 2 + 0x0405;
    }
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    fft_set_src_addr(FFT0, CAL_ADDR_LO(FFT_SRC_ADDR_BASE), CAL_ADDR_HI(FFT_SRC_ADDR_BASE));          /* Set the address of  data input */
#else
    fft_set_src_addr(FFT0, CAL_ADDR_LO(FFT_SRC_ADDR_BASE), 0);
#endif

    fft_set_sramsel(FFT0, FFT_SRAM_SEL_TF_DATA_IN_DATA);             /* Set the handling data as the data */   
    fft_cmd(FFT0, FFT_CFG_DONE_STATUS);                            /* Start handling */
    while (RESET == fft_get_it_status(FFT0, FFT_INT_STATUS_DONE_INTR));/* Waiting for calculating completely */

    /* compare the hardware result with the golden data calculated by software */
    /* only compare the half result */
    for (uint32_t i = 0; i < 2048; i += 2) {
        if ((fft_soft[i] != ((uint16_t*)(CAL_ADDR(FFT_DES_ADDR_BASE)))[i*2]) || (fft_soft[i + 1] != ((uint16_t*)(CAL_ADDR(FFT_DES_ADDR_BASE)))[i * 2 + 1])) {
            state0 = 0;
            break;
        }
    }

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1);
}
