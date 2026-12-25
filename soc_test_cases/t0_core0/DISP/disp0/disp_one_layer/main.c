#include <stdio.h>
#include "disp.h"

extern _disp_dev lcddisp;
extern DISP_HandleTypeDef  DISP_Handler;
extern DISP_LayerCfgTypeDef pLayerCfg;
extern uint32_t subtitle_roll_cnt;

#define SUBTITLE_CHINES_COLOR       0xFF03     // for AL88
#define SUBTITLE_NUM_COLOR          0xFF01     // for AL88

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

extern void lpddr4_init(void);
void main(void)
{
    lpddr4_init();
    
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
    uint32_t i = 0;

    /* Turn off the display first so nothing is shown during configuration */
    DISP0->GCR &= ~DISP_GCR_LTDCEN_ENABLE;


    board_disp0_init_v2();
    clear_sceen(0);                                 // AL88, A=0 fully transparent
    subtitle_data_init(SUBTITLE_CHINES_COLOR, 0x0);        // AL88, background must be fully transparent, value 0
    delay_1ms(1000);
    __enable_irq();

    ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 1,
                                    DISP0_IRQHandler);

    printf("DISP register Start!\r\n");
    LCD_Init(ONE_LAYER);
#if (MIRROR_MODE == LEFT_RIGHT_MIRROR)
    /* enable left and right mirror, color frame buffer start address must be the last pixel lower byte of first line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_LRMR, ENABLE);
    DISP_Layer1MirrorConfig(&DISP_Handler, DISP_L1MIR_LRMR, ENABLE);
#elif (MIRROR_MODE == UP_DOWN_MIRROR)
    /* enable left and right mirror, color frame buffer start address must be the last pixel lower byte of first line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_UDMR, ENABLE);
    DISP_Layer1MirrorConfig(&DISP_Handler, DISP_L1MIR_UDMR, ENABLE);
    // printf("GCR: %x\r\n", REG32(0x9c410000 + 0x18));
#elif (MIRROR_MODE == XY_MIRROR)
    /* color frame buffer start address must be the last pixel lower byte of last line*/
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_LRMR, ENABLE);
    DISP_Layer0MirrorConfig(&DISP_Handler, DISP_L0MIR_UDMR, ENABLE); 
    DISP_Layer1MirrorConfig(&DISP_Handler, DISP_L1MIR_LRMR, ENABLE);
    DISP_Layer1MirrorConfig(&DISP_Handler, DISP_L1MIR_UDMR, ENABLE); 
#endif
    disp_program_line_event(&DISP_Handler, HEIGHT);          // set line interrupt
    
    printf("enable disp \r\n");
    /* reload register immediately and enable DISP */
    __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
    __HAL_DISP_ENABLE(&DISP_Handler);
    while(1) {
        #if 1
	    delay_1ms(200);
#if (LCD_LAYER1_INPUT_FRAME_SLT == RGB565_INPUT_FRAME)
        disp_number(0, 0, RED, BLUE, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == RGB888_INPUT_FRAME)
        disp_number(420, 100, RED, BLUE, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB4444_INPUT_FRAME)
        disp_number(420, 100, RED, BLUE, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB8888_INPUT_FRAME)
        disp_number(420, 100, RED, BLUE, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB1555_INPUT_FRAME)
        disp_number(420, 100, RED, BLUE, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME)
        disp_number(420, 100, SUBTITLE_NUM_COLOR, 0x0, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME)
        disp_number(420, 100, SUBTITLE_NUM_COLOR, 0x0, i++);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)
        disp_number(420, 100, SUBTITLE_NUM_COLOR, 0x0, i++);
#else
        disp_number(420, 100, RED, BLUE, i++);
#endif
        if ((++subtitle_roll_cnt) >= HEIGHT) { 
            subtitle_roll_cnt = 0;
        }
        subtitle_data_transfer(SUBTITLE_CHINES_COLOR, 0x00);
        if (i > 9) {
            i = 0;
        }
        #endif
    }
}
