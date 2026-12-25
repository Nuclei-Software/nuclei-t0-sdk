#include <stdio.h>
#include "disp.h"

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;

void DISP0_IRQHandler(void) {
    if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_TERRIF) == DISP_ISR_TERRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CTERRIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_FUIF) == DISP_ISR_FUIF) {
        printf("undefflow!\r\n");
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CFUIF);
    }else if(__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
    }
}

void main(void)
{
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    
    #ifdef MISC_HAS_DISP0_HAS_CLK
    disp0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_DISP0_RST
    disp0_set_rst(DISABLE);
    disp0_set_rst(ENABLE);
    #endif

    /* pix_clk */
    #ifdef MISC_HAS_DISP0_INTF_CLK_DIV
    disp0_intf_clk_div(9);
    #endif
    disp0_clk_div(3);
    
    disp_pixel_clk_s_mux_sel(DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK);

    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;

    board_disp0_init_v2();

    __enable_irq();

    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);

    printf("DISP register Start!\r\n");
    LCD_Init(ONE_LAYER);

#if (FRAME_CUT_WINDOW == 1)
    LCD_Cut_Window(50, 100, 400, 120);
#endif

#if (MIRROR_MODE == LEFT_RIGHT_MIRROR)
    /* enable left and right mirror, color frame buffer start address must be the last pixel lower byte of first line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_LRMR, ENABLE);
#elif (MIRROR_MODE == UP_DOWN_MIRROR)
    /* enable left and right mirror, color frame buffer start address must be the last pixel lower byte of first line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_UDMR, ENABLE);    
#elif (MIRROR_MODE == XY_MIRROR)
    /* color frame buffer start address must be the last pixel lower byte of last line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_LRMR, ENABLE);
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_UDMR, ENABLE);  
#endif
    disp_program_line_event(&DISP_Handler, HEIGHT);          // set line interrupt
    __HAL_DISP_ENABLE_IT(&DISP_Handler, DISP_IER_FUIE_ENABLE);
    printf("enable disp \r\n");
    /* reload register immediately and enable DISP */
    __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
    __HAL_DISP_ENABLE(&DISP_Handler);
    while(1) {
    }
}
