#ifndef _DISP_H
#define _DISP_H

#include "nuclei_sdk_hal.h"

#define RGB565_INPUT_FRAME    0         // katong
#define RGB888_INPUT_FRAME    1
#define ARGB4444_INPUT_FRAME  2         // katong
#define ARGB8888_INPUT_FRAME  3
#define ARGB1555_INPUT_FRAME  4         // lyf
#define L8_INPUT_FRAME        5         // cake
#define AL44_INPUT_FRAME      6         // lyf
#define AL88_INPUT_FRAME      7         // lyf

#define LCD_LAYER1_INPUT_FRAME_SLT           L8_INPUT_FRAME

#define NONE_NIRROR           0
#define LEFT_RIGHT_MIRROR     1
#define UP_DOWN_MIRROR        2
#define XY_MIRROR             3

#define MIRROR_MODE           NONE_NIRROR
#define FRAME_CUT_WINDOW      0

// Important LCD DISP parameter set
typedef struct
{
    uint32_t pwidth;		// LCD panel width, fixed parameter independent of display orientation; 0 means no RGB screen is connected
    uint32_t pheight;		// LCD panel height, fixed parameter independent of display orientation
    uint16_t hsw;			// Horizontal sync width
    uint16_t vsw;			// Vertical sync width
    uint16_t hbp;			// Horizontal back porch
    uint16_t vbp;			// Vertical back porch
    uint16_t hfp;			// Horizontal front porch
    uint16_t vfp;			// Vertical front porch
    uint8_t activelayer;	// Current layer index: 0/1
    uint8_t dir;			// 0: portrait; 1: landscape;
    uint16_t width;			// LCD width
    uint16_t height;		// LCD height
    uint32_t pixsize;		// Bytes per pixel
}_disp_dev;

extern _disp_dev lcddisp;		            // Parameters for managing LCD DISP
extern DISP_HandleTypeDef DISP_Handler;

#define LAYER1_SRAM      DISP0_RAM_BASE  
#define LAYER2_SRAM      (DISP0_RAM_BASE + 0x400)

// User configuration section:

// Define color pixel formats
#if (LCD_LAYER1_INPUT_FRAME_SLT == RGB565_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#elif (LCD_LAYER1_INPUT_FRAME_SLT == RGB888_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB888
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB4444_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB4444
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB8888_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB8888
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB1555_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB1555
#elif (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_L8
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL44
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL88
#else
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#endif
#define LCD_LAYER2_PIXFORMAT        DISP_L0PFCR_PF_AL88 // DISP_L0PFCR_PF_L8 //

// Brush colors in RGB565 format
#define WHITE         	 0xFFFF  // -> RGB888: 0xFFFFFF
#define BLACK         	 0x0000  // -> RGB888: 0x000000
#define BLUE         	 0x001F  // -> RGB888: 0x0000ff
#define BRED             0XF81F  // MAGENTA -> RGB888: 0xff00ff
#define GRED 			 0XFFE0  // YELLOW -> RGB888: 0xffff00
#define GBLUE			 0X07FF  // -> RGB888: 0x00ffff
#define RED           	 0xF800  // -> RGB888: 0xFF0000
#define GREEN         	 0x07E0  // -> RGB888: 0x00FF00
#define CYAN          	 0x7FFF  // -> RGB888: 0x7bffff
#define BROWN 			 0XBC40  // brown -> RGB888: 0xbd8a00
#define BRRED 			 0XFC07  // brown-red -> RGB888: 0xff8239
#define GRAY  			 0X8430  // gray -> RGB888: 0x848684
#define MID_YELLOW  	 0X8400  // -> RGB888: 0x848200

//TM 4.3 inch 480*272 new
#if 1
#define HSW    4    //MAX:-  MIN:2 TYP:4
#define VSW    4    //MAX:-  MIN:2 TYP:4
#define HBP    43   //MAX:64  MIN:30 TYP:43
#define VBP    12   //MAX:64  MIN:2 TYP:12
#define HFP    8    //MAX:64  MIN:2 TYP:8
#define VFP    8    //MAX:64 MIN:2 TYP:8
#define WIDTH  480  //
#define HEIGHT 272  //
#endif

//TM 4.3 inch 480*272 old
#if 0
#define HSW    41  //MAX:41  MIN:2 TYP:41
#define VSW    10  //MAX:11  MIN:1 TYP:10
#define HBP    2  //MAX:41  MIN:2 TYP:2
#define VBP    2  //MAX:11  MIN:1 TYP:2
#define HFP    2  //MAX:82  MIN:2 TYP:2
#define VFP    2  //MAX:227 MIN:1 TYP:2
#define WIDTH  480 
#define HEIGHT 272
#endif

#define DISP_RGB565_BUFFER  (WIDTH * HEIGHT * 2)
#define DISP_ARGB8888_BUFFER  (WIDTH * HEIGHT * 4)
#define BACK_BLUE   0xff     
#define BACK_GREEN  0xff     
#define BACK_RED    0xff     
#define CONFIG_ALPHA  0x7f
#define COLOR_KEY_MASK  (0xa55a12)

#define ONE_LAYER   0
#define TWO_LAYER   1

#define REAL_SHOW_BUFFER_ARGB8888   (WIDTH * HEIGHT * 4)
#define REAL_SHOW_BUFFER_RGB888     (WIDTH * HEIGHT * 3)
#define REAL_SHOW_BUFFER_RGB565     (WIDTH * HEIGHT * 2)
#define REAL_SHOW_BUFFER_L8         (WIDTH * HEIGHT * 1)

void LCD_Init(uint32_t layernum);
void LCD_Cut_Window(DISP_LayerCfgTypeDef *pLCfg, uint32_t x_start, uint32_t y_start, uint32_t width, uint32_t height, uint8_t layer);
void clear_sceen(uint32_t drawcolor);
void disp_number(uint32_t x_p, uint32_t y_p, uint32_t drawcolor, uint32_t backcolor, uint8_t num_val);
void subtitle_data_transfer(uint16_t drawcolor, uint16_t backcolor);
void subtitle_data_init(uint16_t drawcolor, uint16_t backcolor);
#endif
