#ifndef _DISP_H
#define _DISP_H

#include "nuclei_sdk_hal.h"

#define RGB565_INPUT_FRAME    0         // katong
#define RGB888_INPUT_FRAME    1
#define ARGB4444_INPUT_FRAME  2         // katong
#define ARGB8888_INPUT_FRAME  3
#define ARGB1555_INPUT_FRAME  4         // lyf
#define L8_INPUT_FRAME        5         // lyf
#define AL44_INPUT_FRAME      6
#define AL88_INPUT_FRAME      7         // lyf

#define INPUT_FRAME           RGB565_INPUT_FRAME

#define NONE_NIRROR           0
#define LEFT_RIGHT_MIRROR     1
#define UP_DOWN_MIRROR        2
#define XY_MIRROR             3

#define MIRROR_MODE           NONE_NIRROR
#define FRAME_CUT_WINDOW      0

//LCD DISP重要参数集
typedef struct
{
    uint32_t pwidth;		//LCD面板的宽度,固定参数,不随显示方向改变,如果为0,说明没有任何RGB屏接入
    uint32_t pheight;		//LCD面板的高度,固定参数,不随显示方向改变
    uint16_t hsw;			//水平同步宽度
    uint16_t vsw;			//垂直同步宽度
    uint16_t hbp;			//水平后廊
    uint16_t vbp;			//垂直后廊
    uint16_t hfp;			//水平前廊
    uint16_t vfp;			//垂直前廊
    uint8_t activelayer;	//当前层编号:0/1
    uint8_t dir;			//0,竖屏;1,横屏;
    uint16_t width;			//LCD宽度
    uint16_t height;		//LCD高度
    uint32_t pixsize;		//每个像素所占字节数
}_disp_dev;

extern _disp_dev lcddisp;		            //管理LCD DISP参数
extern DISP_HandleTypeDef DISP_Handler;

#define LAYER1_SRAM      DISP0_RAM_BASE  
#define LAYER2_SRAM      (DISP0_RAM_BASE + 0x400)

//用户修改配置部分:

//定义颜色像素格式
#if (INPUT_FRAME == RGB565_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#elif (INPUT_FRAME == RGB888_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB888
#elif (INPUT_FRAME == ARGB4444_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB4444
#elif (INPUT_FRAME == ARGB8888_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB8888
#elif (INPUT_FRAME == ARGB1555_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_ARGB1555
#elif (INPUT_FRAME == L8_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_L8
#elif (INPUT_FRAME == AL44_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL44
#elif (INPUT_FRAME == AL88_INPUT_FRAME)
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_AL88
#else
#define LCD_LAYER1_PIXFORMAT        DISP_L0PFCR_PF_RGB565
#endif

#define LCD_LAYER2_PIXFORMAT        DISP_L0PFCR_PF_L8

//TM 4.3 inch 480*272 new
#if 1
#define HSW    4  //MAX:-  MIN:2 TYP:4
#define VSW    4  //MAX:-  MIN:2 TYP:4
#define HBP    43 //MAX:64  MIN:30 TYP:43
#define VBP    12 //MAX:64  MIN:2 TYP:12
#define HFP    8  //MAX:64  MIN:2 TYP:8
#define VFP    8  //MAX:64 MIN:2 TYP:8
#define WIDTH  480 
#define HEIGHT 272
//TM 4.3 inch 480*272 old
#elif 0
#define HSW    41  //MAX:41  MIN:2 TYP:41
#define VSW    10  //MAX:11  MIN:1 TYP:10
#define HBP    2  //MAX:41  MIN:2 TYP:2
#define VBP    2  //MAX:11  MIN:1 TYP:2
#define HFP    2  //MAX:82  MIN:2 TYP:2
#define VFP    2  //MAX:227 MIN:1 TYP:2
#define WIDTH  480 
#define HEIGHT 272
//TM 5 inch 800*480
#elif 0
#define HSW    2
#define VSW    2
#define HBP    200
#define VBP    10
#define HFP    150
#define VFP    10
#define WIDTH  800 
#define HEIGHT 480
#elif 1
//TM 5 inch 800*480
#define HSW    40
#define VSW    8
#define HBP    40
#define VBP    8
#define HFP    80
#define VFP    20
#define WIDTH  800 
#define HEIGHT 480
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

#define REAL_SHOW_BUFFER_RGB888 (WIDTH * HEIGHT * 3)
#define REAL_SHOW_BUFFER_RGB565 (WIDTH * HEIGHT * 2)

void LCD_Init(uint32_t layernum);
void LCD_Cut_Window(uint32_t x_start, uint32_t y_start, uint32_t width, uint32_t height);

#endif
