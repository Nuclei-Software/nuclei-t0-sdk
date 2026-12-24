#include "disp.h"

DISP_HandleTypeDef  DISP_Handler;         //DISP句柄
DISP_LayerCfgTypeDef pLayerCfg;
_disp_dev lcddisp;                                  //管理LCD DISP的重要参数
extern volatile uint32_t lcd_data_addr;

/* 精确256个RGB888颜色值的调色板 (0x00RRGGBB格式) */
const uint32_t palette_256_rgb888[256] = {
    /* 0-31: 基本颜色和系统颜色 */
    0x000000, 0x0000FF, 0x00FF00, 0x00FFFF, 0xFF0000, 0xFF00FF, 0xFFFF00, 0xFFFFFF,
    0xC0C0C0, 0x808080, 0x800000, 0x808000, 0x008000, 0x800080, 0x008080, 0x000080,
    0x333333, 0x666666, 0x999999, 0xCCCCCC, 0x330000, 0x660000, 0x990000, 0xCC0000,
    0x003300, 0x006600, 0x009900, 0x00CC00, 0x000033, 0x000066, 0x000099, 0x0000CC,
    
    /* 32-63: 扩展红色系 */
    0x330033, 0x660033, 0x990033, 0xCC0033, 0x003333, 0x006633, 0x009933, 0x00CC33,
    0x000033, 0x330066, 0x660066, 0x990066, 0xCC0066, 0x003366, 0x006666, 0x009966,
    0x00CC66, 0x000066, 0x330099, 0x660099, 0x990099, 0xCC0099, 0x003399, 0x006699,
    0x009999, 0x00CC99, 0x000099, 0x3300CC, 0x6600CC, 0x9900CC, 0xCC00CC, 0x0033CC,
    
    /* 64-95: 红色/橙色渐变 */
    0xCC3300, 0xCC6600, 0xCC9900, 0xCCCC00, 0x99CC00, 0x66CC00, 0x33CC00, 0x00CC00,
    0xFF3300, 0xFF6600, 0xFF9900, 0xFFCC00, 0xFFFF00, 0xCCFF00, 0x99FF00, 0x66FF00,
    0x33FF00, 0x00FF00, 0xFF0033, 0xFF0066, 0xFF0099, 0xFF00CC, 0xFF00FF, 0xCC00FF,
    0x9900FF, 0x6600FF, 0x3300FF, 0x0000FF, 0x330033, 0x663333, 0x996633, 0xCC9933,
    
    /* 96-127: 绿色/青色系 */
    0xFFCC66, 0xFFFF99, 0xCCFFCC, 0x99FFFF, 0x66CCFF, 0x3399FF, 0x0066FF, 0x0033CC,
    0x33FF33, 0x66FF66, 0x99FF99, 0xCCFFCC, 0xFFFFFF, 0xCCFFFF, 0x99FFFF, 0x66FFFF,
    0x33FFFF, 0x00FFFF, 0x33CCCC, 0x66CCCC, 0x99CCCC, 0xCCCCCC, 0xFFCCCC, 0xFF99CC,
    0xFF66CC, 0xFF33CC, 0xFF00CC, 0xCC00CC, 0x9900CC, 0x6600CC, 0x3300CC, 0x0000CC,
    
    /* 128-159: 蓝色/紫色系 */
    0x330099, 0x660099, 0x990099, 0xCC0099, 0xFF0099, 0xFF3399, 0xFF6699, 0xFF9999,
    0xFFCC99, 0xFFFF99, 0xCCFF99, 0x99FF99, 0x66FF99, 0x33FF99, 0x00FF99, 0x00CC99,
    0x009999, 0x006699, 0x003399, 0x000099, 0x330066, 0x660066, 0x990066, 0xCC0066,
    0xFF0066, 0xFF3366, 0xFF6666, 0xFF9966, 0xFFCC66, 0xFFFF66, 0xCCFF66, 0x99FF66,
    
    /* 160-191: 完整彩虹渐变 */
    /* 红到橙: 160-167 */
    0xFF0000, 0xFF2000, 0xFF4000, 0xFF6000, 0xFF8000, 0xFFA000, 0xFFC000, 0xFFE000,
    /* 橙到黄: 168-175 */
    0xFFF000, 0xFFFF00, 0xE0FF00, 0xC0FF00, 0xA0FF00, 0x80FF00, 0x60FF00, 0x40FF00,
    /* 黄到绿: 176-183 */
    0x20FF00, 0x00FF00, 0x00FF20, 0x00FF40, 0x00FF60, 0x00FF80, 0x00FFA0, 0x00FFC0,
    /* 绿到青: 184-191 */
    0x00FFE0, 0x00FFFF, 0x00E0FF, 0x00C0FF, 0x00A0FF, 0x0080FF, 0x0060FF, 0x0040FF,
    
    /* 192-223: 继续彩虹渐变和灰度 */
    /* 青到蓝: 192-199 */
    0x0020FF, 0x0000FF, 0x2000FF, 0x4000FF, 0x6000FF, 0x8000FF, 0xA000FF, 0xC000FF,
    /* 蓝到紫: 200-207 */
    0xE000FF, 0xFF00FF, 0xFF00E0, 0xFF00C0, 0xFF00A0, 0xFF0080, 0xFF0060, 0xFF0040,
    /* 紫到红: 208-215 */
    0xFF0020, 0xFF0000, 0xFF1010, 0xFF2020, 0xFF3030, 0xFF4040, 0xFF5050, 0xFF6060,
    /* 灰度渐变: 216-223 */
    0x101010, 0x202020, 0x303030, 0x404040, 0x505050, 0x606060, 0x707070, 0x808080,
    
    /* 224-255: 更多灰度和柔和色彩 */
    /* 继续灰度: 224-231 */
    0x909090, 0xA0A0A0, 0xB0B0B0, 0xC0C0C0, 0xD0D0D0, 0xE0E0E0, 0xF0F0F0, 0xFFFFFF,
    /* 柔和红色: 232-239 */
    0xFFE0E0, 0xFFC0C0, 0xFFA0A0, 0xFF8080, 0xFF6060, 0xFF4040, 0xFF2020, 0xFF0000,
    /* 柔和绿色: 240-247 */
    0xE0FFE0, 0xC0FFC0, 0xA0FFA0, 0x80FF80, 0x60FF60, 0x40FF40, 0x20FF20, 0x00FF00,
    /* 柔和蓝色: 248-255 */
    0xE0E0FF, 0xC0C0FF, 0xA0A0FF, 0x8080FF, 0x6060FF, 0x4040FF, 0x2020FF, 0x0000FF
};

/* 
 * 256级灰度调色板 - 0x00RRGGBB 格式 (RGB888)
 * 索引0-255对应灰度值0-255
 * 每个颜色: R=G=B=灰度值, Alpha=00
 */
const uint32_t palette_gray_256_rgb[256] = {
    /* 索引 0-15: 最暗的16级 */
    0x000000, 0x010101, 0x020202, 0x030303, 0x040404, 0x050505, 0x060606, 0x070707,
    0x080808, 0x090909, 0x0A0A0A, 0x0B0B0B, 0x0C0C0C, 0x0D0D0D, 0x0E0E0E, 0x0F0F0F,
    
    /* 索引 16-31 */
    0x101010, 0x111111, 0x121212, 0x131313, 0x141414, 0x151515, 0x161616, 0x171717,
    0x181818, 0x191919, 0x1A1A1A, 0x1B1B1B, 0x1C1C1C, 0x1D1D1D, 0x1E1E1E, 0x1F1F1F,
    
    /* 索引 32-47 */
    0x202020, 0x212121, 0x222222, 0x232323, 0x242424, 0x252525, 0x262626, 0x272727,
    0x282828, 0x292929, 0x2A2A2A, 0x2B2B2B, 0x2C2C2C, 0x2D2D2D, 0x2E2E2E, 0x2F2F2F,
    
    /* 索引 48-63 */
    0x303030, 0x313131, 0x323232, 0x333333, 0x343434, 0x353535, 0x363636, 0x373737,
    0x383838, 0x393939, 0x3A3A3A, 0x3B3B3B, 0x3C3C3C, 0x3D3D3D, 0x3E3E3E, 0x3F3F3F,
    
    /* 索引 64-79 */
    0x404040, 0x414141, 0x424242, 0x434343, 0x444444, 0x454545, 0x464646, 0x474747,
    0x484848, 0x494949, 0x4A4A4A, 0x4B4B4B, 0x4C4C4C, 0x4D4D4D, 0x4E4E4E, 0x4F4F4F,
    
    /* 索引 80-95 */
    0x505050, 0x515151, 0x525252, 0x535353, 0x545454, 0x555555, 0x565656, 0x575575,
    0x585858, 0x595959, 0x5A5A5A, 0x5B5B5B, 0x5C5C5C, 0x5D5D5D, 0x5E5E5E, 0x5F5F5F,
    
    /* 索引 96-111 */
    0x606060, 0x616161, 0x626262, 0x636363, 0x646464, 0x656565, 0x666666, 0x676767,
    0x686868, 0x696969, 0x6A6A6A, 0x6B6B6B, 0x6C6C6C, 0x6D6D6D, 0x6E6E6E, 0x6F6F6F,
    
    /* 索引 112-127 */
    0x707070, 0x717171, 0x727272, 0x737373, 0x747474, 0x757575, 0x767676, 0x777777,
    0x787878, 0x797979, 0x7A7A7A, 0x7B7B7B, 0x7C7C7C, 0x7D7D7D, 0x7E7E7E, 0x7F7F7F,
    
    /* 索引 128-143: 中间灰度 */
    0x808080, 0x818181, 0x828282, 0x838383, 0x848484, 0x858585, 0x868686, 0x878787,
    0x888888, 0x898989, 0x8A8A8A, 0x8B8B8B, 0x8C8C8C, 0x8D8D8D, 0x8E8E8E, 0x8F8F8F,
    
    /* 索引 144-159 */
    0x909090, 0x919191, 0x929292, 0x939393, 0x949494, 0x959595, 0x969696, 0x979797,
    0x989898, 0x999999, 0x9A9A9A, 0x9B9B9B, 0x9C9C9C, 0x9D9D9D, 0x9E9E9E, 0x9F9F9F,
    
    /* 索引 160-175 */
    0xA0A0A0, 0xA1A1A1, 0xA2A2A2, 0xA3A3A3, 0xA4A4A4, 0xA5A5A5, 0xA6A6A6, 0xA7A7A7,
    0xA8A8A8, 0xA9A9A9, 0xAAAAAA, 0xABABAB, 0xACACAC, 0xADADAD, 0xAEAEAE, 0xAFAFAF,
    
    /* 索引 176-191 */
    0xB0B0B0, 0xB1B1B1, 0xB2B2B2, 0xB3B3B3, 0xB4B4B4, 0xB5B5B5, 0xB6B6B6, 0xB7B7B7,
    0xB8B8B8, 0xB9B9B9, 0xBABABA, 0xBBBBBB, 0xBCBCBC, 0xBDBDBD, 0xBEBEBE, 0xBFBFBF,
    
    /* 索引 192-207 */
    0xC0C0C0, 0xC1C1C1, 0xC2C2C2, 0xC3C3C3, 0xC4C4C4, 0xC5C5C5, 0xC6C6C6, 0xC7C7C7,
    0xC8C8C8, 0xC9C9C9, 0xCACACA, 0xCBCBCB, 0xCCCCCC, 0xCDCDCD, 0xCECECE, 0xCFCFCF,
    
    /* 索引 208-223 */
    0xD0D0D0, 0xD1D1D1, 0xD2D2D2, 0xD3D3D3, 0xD4D4D4, 0xD5D5D5, 0xD6D6D6, 0xD7D7D7,
    0xD8D8D8, 0xD9D9D9, 0xDADADA, 0xDBDBDB, 0xDCDCDC, 0xDDDDDD, 0xDEDEDE, 0xDFDFDF,
    
    /* 索引 224-239 */
    0xE0E0E0, 0xE1E1E1, 0xE2E2E2, 0xE3E3E3, 0xE4E4E4, 0xE5E5E5, 0xE6E6E6, 0xE7E7E7,
    0xE8E8E8, 0xE9E9E9, 0xEAEAEA, 0xEBEBEB, 0xECECEC, 0xEDEDED, 0xEEEEEE, 0xEFEFEF,
    
    /* 索引 240-255: 最亮的16级 */
    0xF0F0F0, 0xF1F1F1, 0xF2F2F2, 0xF3F3F3, 0xF4F4F4, 0xF5F5F5, 0xF6F6F6, 0xF7F7F7,
    0xF8F8F8, 0xF9F9F9, 0xFAFAFA, 0xFBFBFB, 0xFCFCFC, 0xFDFDFD, 0xFEFEFE, 0xFFFFFF
};

const uint32_t al4_palette[16] = {
    0x001B171E, 0x0077696E, 0x00C7A191, 0x00CFB5AB,
    0x00B3BBDA, 0x00D4C7C5, 0x00D9D5D5, 0x00D4DAE9,
    0x00E4C4B7, 0x00E7D7D2, 0x00DFDFDF, 0x00E1DFDF,
    0x00DFDFE0, 0x00E0E0E0, 0x00E1E2E2, 0x00EFE8E7
};
/* 
 * 16级灰度调色板 - 0x00RRGGBB 格式 (RGB888)
 * 索引0-15对应黑~白
 * 每个颜色: R=G=B=灰度值, Alpha=00
 */
const uint32_t palette_gray_16_rgb[16] = {
    0xFFFFFFFF, 0xEEEEEEEE, 0xDDDDDDDD, 0xCCCCCCCC,
    0xBBBBBBBB, 0xAAAAAAAA, 0x99999999, 0x88888888,
    0x77777777, 0x66666666, 0x55555555, 0x44444444,
    0x33333333, 0x22222222, 0x11111111, 0x00000000
};
//LCD初始化函数
void LCD_Init(uint32_t layernum)
{  
    uint8_t pixel_bytes_len = 2;
    
    // L8、AL88、AL44 need config CLUT  
    #if ((INPUT_FRAME == AL44_INPUT_FRAME))
    
    uint32_t *lut_buffer_layer1 = (uint32_t *)LAYER1_SRAM;
    for (uint32_t i = 0;i < 256;i += 0x11) {
        lut_buffer_layer1[i] = palette_gray_16_rgb[i/0x11];//palette_256_rgb888[i/0x11];//
    }
    #elif ((INPUT_FRAME == AL88_INPUT_FRAME)    \
      ||   (INPUT_FRAME == L8_INPUT_FRAME))

    uint32_t *lut_buffer_layer1 = (uint32_t *)LAYER1_SRAM;
    for (uint32_t i = 0;i < 256;i++) {
      lut_buffer_layer1[i] = lyf_palette_256_rgb888_for_l8[i];
    }
    #endif

    lcddisp.pwidth = WIDTH;                    //面板宽度,单位:像素
    lcddisp.pheight = HEIGHT;                  //面板高度,单位:像素
    lcddisp.hsw = HSW;                         //水平同步宽度
    lcddisp.vsw = VSW;                         //垂直同步宽度
    lcddisp.hbp = HBP;                         //水平后廊
    lcddisp.vbp = VBP;                         //垂直后廊
    lcddisp.hfp = HFP;                         //水平前廊
    lcddisp.vfp = VFP;                         //垂直前廊

    /*disp basic configure*/
    DISP_Handler.Instance = DISP0;
    DISP_Handler.Init.HSPolarity = DISP_GCR_HSPOL_ACTIVE_LOW;         //水平同步极性
    DISP_Handler.Init.VSPolarity = DISP_GCR_VSPOL_ACTIVE_LOW;         //垂直同步极性
    DISP_Handler.Init.DEPolarity = DISP_GCR_DEPOL_ACTIVE_HIGH;         //数据使能极性
    DISP_Handler.Init.PCPolarity = DISP_GCR_PCPOL_ACTIVE_HIGH;        //像素时钟极性
    DISP_Handler.Init.HorizontalSync = lcddisp.hsw - 1;        //水平同步宽度
    DISP_Handler.Init.VerticalSync = lcddisp.vsw - 1;          //垂直同步宽度
    DISP_Handler.Init.AccumulatedHBP = lcddisp.hsw + lcddisp.hbp - 1; //水平同步后沿宽度
    DISP_Handler.Init.AccumulatedVBP = lcddisp.vsw + lcddisp.vbp - 1; //垂直同步后沿高度
    DISP_Handler.Init.AccumulatedActiveW = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth - 1;//有效宽度
    DISP_Handler.Init.AccumulatedActiveH = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight - 1;//有效高度
    DISP_Handler.Init.TotalWidth = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth + lcddisp.hfp - 1;   //总宽度
    DISP_Handler.Init.TotalHeigh = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight + lcddisp.vfp - 1;  //总高度
    DISP_Handler.Init.Backcolor.Red = BACK_RED;           //屏幕背景层红色部分
    DISP_Handler.Init.Backcolor.Green = BACK_GREEN;       //屏幕背景层绿色部分
    DISP_Handler.Init.Backcolor.Blue = BACK_BLUE;         //屏幕背景色蓝色部分
    disp_init(&DISP_Handler);
    // layer configure
    pLayerCfg.WindowX0 = 0;                       //窗口起始X坐标
    pLayerCfg.WindowY0 = 0;                       //窗口起始Y坐标
    pLayerCfg.WindowX1 = lcddisp.pwidth;          //窗口终止X坐标
    pLayerCfg.WindowY1 = lcddisp.pheight;         //窗口终止Y坐标
    pLayerCfg.PixelFormat = LCD_LAYER1_PIXFORMAT; //像素格式
    pLayerCfg.Alpha = 255;                        //Alpha值设置，0~255,255为完全不透明
    pLayerCfg.Alpha0 = 0x0;                         //默认Alpha值
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;           
    pLayerCfg.BlendingFactor1 = 4 << 8;           //设置input层混合系数   
    pLayerCfg.BlendingFactor2 = 5;                //设置back层混合系数

    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR(lcd_data_addr));
    pixel_bytes_len = 3;

#if (MIRROR_MODE == LEFT_RIGHT_MIRROR)
    // left right mirror
    pLayerCfg.FBStartAddress += ((lcddisp.pwidth - 0) * pixel_bytes_len - 1);
#elif (MIRROR_MODE == UP_DOWN_MIRROR)
    // up down mirror
    pLayerCfg.FBStartAddress += (lcddisp.pwidth * (lcddisp.pheight - 1) * pixel_bytes_len);
#elif (MIRROR_MODE == XY_MIRROR)
    // xy mirror
    pLayerCfg.FBStartAddress += ((lcddisp.pwidth * lcddisp.pheight - 0) * pixel_bytes_len - 1);
#endif


#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(lcd_data_addr);
#else
    pLayerCfg.FBHighAddr = 0;
#endif
    pLayerCfg.ImageWidth = lcddisp.pwidth;        //设置颜色帧缓冲区的宽度
    pLayerCfg.ImageHeight = lcddisp.pheight;      //设置颜色帧缓冲区的高度
    pLayerCfg.Backcolor.Red = 0x3f;
    pLayerCfg.Backcolor.Green = 0x3f;
    pLayerCfg.Backcolor.Blue = 0x3f;

    //configure layer 1
    disp_layer0_window_config(&DISP_Handler,&pLayerCfg);   //层窗口配置,以LCD面板坐标系为基准,不要随便修改!      ///配置层0

    // __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
    // __HAL_DISP_ENABLE(&DISP_Handler);
}

void LCD_Cut_Window(uint32_t x_start, uint32_t y_start, uint32_t width, uint32_t height)
{
    pLayerCfg.WindowX0 = x_start ;
    pLayerCfg.WindowY0 = y_start ;                      
    pLayerCfg.WindowX1 = x_start + width;         
    pLayerCfg.WindowY1 = y_start + height;
    disp_layer0_window_config(&DISP_Handler, &pLayerCfg);
}

