#include "disp.h"

#if (LCD_LAYER1_INPUT_FRAME_SLT == RGB565_INPUT_FRAME)
#include "rgb565_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == RGB888_INPUT_FRAME)
#include "rgb888_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB4444_INPUT_FRAME)
#include "argb4444_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB8888_INPUT_FRAME)
#include "argb8888_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB1555_INPUT_FRAME)
#include "argb1555_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME)
#include "l8_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME)
#include "al44_input_pic_data.h"
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)
#include "al88_input_pic_data.h"
#else
#include "rgb565_input_pic_data.h"
#endif

DISP_HandleTypeDef  DISP_Handler;         // DISP handle
DISP_LayerCfgTypeDef pLayerCfg;
_disp_dev lcddisp;                                  // Important parameters for managing LCD DISP

/* Palette of exactly 256 RGB888 colors (0x00RRGGBB format) */
const uint32_t palette_256_rgb888[256] = {
    /* 0-31: basic and system colors */
    0x000000, 0x0000FF, 0x00FF00, 0x00FFFF, 0xFF0000, 0xFF00FF, 0xFFFF00, 0xFFFFFF,
    0xC0C0C0, 0x808080, 0x800000, 0x808000, 0x008000, 0x800080, 0x008080, 0x000080,
    0x333333, 0x666666, 0x999999, 0xCCCCCC, 0x330000, 0x660000, 0x990000, 0xCC0000,
    0x003300, 0x006600, 0x009900, 0x00CC00, 0x000033, 0x000066, 0x000099, 0x0000CC,
    
    /* 32-63: extended red tones */
    0x330033, 0x660033, 0x990033, 0xCC0033, 0x003333, 0x006633, 0x009933, 0x00CC33,
    0x000033, 0x330066, 0x660066, 0x990066, 0xCC0066, 0x003366, 0x006666, 0x009966,
    0x00CC66, 0x000066, 0x330099, 0x660099, 0x990099, 0xCC0099, 0x003399, 0x006699,
    0x009999, 0x00CC99, 0x000099, 0x3300CC, 0x6600CC, 0x9900CC, 0xCC00CC, 0x0033CC,
    
    /* 64-95: red/orange gradient */
    0xCC3300, 0xCC6600, 0xCC9900, 0xCCCC00, 0x99CC00, 0x66CC00, 0x33CC00, 0x00CC00,
    0xFF3300, 0xFF6600, 0xFF9900, 0xFFCC00, 0xFFFF00, 0xCCFF00, 0x99FF00, 0x66FF00,
    0x33FF00, 0x00FF00, 0xFF0033, 0xFF0066, 0xFF0099, 0xFF00CC, 0xFF00FF, 0xCC00FF,
    0x9900FF, 0x6600FF, 0x3300FF, 0x0000FF, 0x330033, 0x663333, 0x996633, 0xCC9933,
    
    /* 96-127: green/cyan tones */
    0xFFCC66, 0xFFFF99, 0xCCFFCC, 0x99FFFF, 0x66CCFF, 0x3399FF, 0x0066FF, 0x0033CC,
    0x33FF33, 0x66FF66, 0x99FF99, 0xCCFFCC, 0xFFFFFF, 0xCCFFFF, 0x99FFFF, 0x66FFFF,
    0x33FFFF, 0x00FFFF, 0x33CCCC, 0x66CCCC, 0x99CCCC, 0xCCCCCC, 0xFFCCCC, 0xFF99CC,
    0xFF66CC, 0xFF33CC, 0xFF00CC, 0xCC00CC, 0x9900CC, 0x6600CC, 0x3300CC, 0x0000CC,
    
    /* 128-159: blue/purple tones */
    0x330099, 0x660099, 0x990099, 0xCC0099, 0xFF0099, 0xFF3399, 0xFF6699, 0xFF9999,
    0xFFCC99, 0xFFFF99, 0xCCFF99, 0x99FF99, 0x66FF99, 0x33FF99, 0x00FF99, 0x00CC99,
    0x009999, 0x006699, 0x003399, 0x000099, 0x330066, 0x660066, 0x990066, 0xCC0066,
    0xFF0066, 0xFF3366, 0xFF6666, 0xFF9966, 0xFFCC66, 0xFFFF66, 0xCCFF66, 0x99FF66,
    
    /* 160-191: full rainbow gradient */
    /* red to orange: 160-167 */
    0xFF0000, 0xFF2000, 0xFF4000, 0xFF6000, 0xFF8000, 0xFFA000, 0xFFC000, 0xFFE000,
    /* orange to yellow: 168-175 */
    0xFFF000, 0xFFFF00, 0xE0FF00, 0xC0FF00, 0xA0FF00, 0x80FF00, 0x60FF00, 0x40FF00,
    /* yellow to green: 176-183 */
    0x20FF00, 0x00FF00, 0x00FF20, 0x00FF40, 0x00FF60, 0x00FF80, 0x00FFA0, 0x00FFC0,
    /* green to cyan: 184-191 */
    0x00FFE0, 0x00FFFF, 0x00E0FF, 0x00C0FF, 0x00A0FF, 0x0080FF, 0x0060FF, 0x0040FF,
    
    /* 192-223: continuation of rainbow gradient and grayscale */
    /* cyan to blue: 192-199 */
    0x0020FF, 0x0000FF, 0x2000FF, 0x4000FF, 0x6000FF, 0x8000FF, 0xA000FF, 0xC000FF,
    /* blue to purple: 200-207 */
    0xE000FF, 0xFF00FF, 0xFF00E0, 0xFF00C0, 0xFF00A0, 0xFF0080, 0xFF0060, 0xFF0040,
    /* purple to red: 208-215 */
    0xFF0020, 0xFF0000, 0xFF1010, 0xFF2020, 0xFF3030, 0xFF4040, 0xFF5050, 0xFF6060,
    /* grayscale gradient: 216-223 */
    0x101010, 0x202020, 0x303030, 0x404040, 0x505050, 0x606060, 0x707070, 0x808080,
    
    /* 224-255: more grayscale and soft colors */
    /* continued grayscale: 224-231 */
    0x909090, 0xA0A0A0, 0xB0B0B0, 0xC0C0C0, 0xD0D0D0, 0xE0E0E0, 0xF0F0F0, 0xFFFFFF,
    /* soft red: 232-239 */
    0xFFE0E0, 0xFFC0C0, 0xFFA0A0, 0xFF8080, 0xFF6060, 0xFF4040, 0xFF2020, 0xFF0000,
    /* soft green: 240-247 */
    0xE0FFE0, 0xC0FFC0, 0xA0FFA0, 0x80FF80, 0x60FF60, 0x40FF40, 0x20FF20, 0x00FF00,
    /* soft blue: 248-255 */
    0xE0E0FF, 0xC0C0FF, 0xA0A0FF, 0x8080FF, 0x6060FF, 0x4040FF, 0x2020FF, 0x0000FF
};

/* Palette of 256 RGB888 colors for the proprietary image "lyf" (0x00RRGGBB format) */
const uint32_t lyf_palette_256_rgb888_for_l8[256] = {
0X000000,  0X000055,  0X0000AA,  0X0000FF,
0X002400,  0X002455,  0X0024AA,  0X0024FF,
0X004800,  0X004855,  0X0048AA,  0X0048FF,
0X006D00,  0X006D55,  0X006DAA,  0X006DFF,
0X009100,  0X009155,  0X0091AA,  0X0091FF,
0X00B600,  0X00B655,  0X00B6AA,  0X00B6FF,
0X00DA00,  0X00DA55,  0X00DAAA,  0X00DAFF,
0X00FF00,  0X00FF55,  0X00FFAA,  0X00FFFF,
0X240000,  0X240055,  0X2400AA,  0X2400FF,
0X242400,  0X242455,  0X2424AA,  0X2424FF,
0X244800,  0X244855,  0X2448AA,  0X2448FF,
0X246D00,  0X246D55,  0X246DAA,  0X246DFF,
0X249100,  0X249155,  0X2491AA,  0X2491FF,
0X24B600,  0X24B655,  0X24B6AA,  0X24B6FF,
0X24DA00,  0X24DA55,  0X24DAAA,  0X24DAFF,
0X24FF00,  0X24FF55,  0X24FFAA,  0X24FFFF,
0X480000,  0X480055,  0X4800AA,  0X4800FF,
0X482400,  0X482455,  0X4824AA,  0X4824FF,
0X484800,  0X484855,  0X4848AA,  0X4848FF,
0X486D00,  0X486D55,  0X486DAA,  0X486DFF,
0X489100,  0X489155,  0X4891AA,  0X4891FF,
0X48B600,  0X48B655,  0X48B6AA,  0X48B6FF,
0X48DA00,  0X48DA55,  0X48DAAA,  0X48DAFF,
0X48FF00,  0X48FF55,  0X48FFAA,  0X48FFFF,
0X6D0000,  0X6D0055,  0X6D00AA,  0X6D00FF,
0X6D2400,  0X6D2455,  0X6D24AA,  0X6D24FF,
0X6D4800,  0X6D4855,  0X6D48AA,  0X6D48FF,
0X6D6D00,  0X6D6D55,  0X6D6DAA,  0X6D6DFF,
0X6D9100,  0X6D9155,  0X6D91AA,  0X6D91FF,
0X6DB600,  0X6DB655,  0X6DB6AA,  0X6DB6FF,
0X6DDA00,  0X6DDA55,  0X6DDAAA,  0X6DDAFF,
0X6DFF00,  0X6DFF55,  0X6DFFAA,  0X6DFFFF,
0X910000,  0X910055,  0X9100AA,  0X9100FF,
0X912400,  0X912455,  0X9124AA,  0X9124FF,
0X914800,  0X914855,  0X9148AA,  0X9148FF,
0X916D00,  0X916D55,  0X916DAA,  0X916DFF,
0X919100,  0X919155,  0X9191AA,  0X9191FF,
0X91B600,  0X91B655,  0X91B6AA,  0X91B6FF,
0X91DA00,  0X91DA55,  0X91DAAA,  0X91DAFF,
0X91FF00,  0X91FF55,  0X91FFAA,  0X91FFFF,
0XB60000,  0XB60055,  0XB600AA,  0XB600FF,
0XB62400,  0XB62455,  0XB624AA,  0XB624FF,
0XB64800,  0XB64855,  0XB648AA,  0XB648FF,
0XB66D00,  0XB66D55,  0XB66DAA,  0XB66DFF,
0XB69100,  0XB69155,  0XB691AA,  0XB691FF,
0XB6B600,  0XB6B655,  0XB6B6AA,  0XB6B6FF,
0XB6DA00,  0XB6DA55,  0XB6DAAA,  0XB6DAFF,
0XB6FF00,  0XB6FF55,  0XB6FFAA,  0XB6FFFF,
0XDA0000,  0XDA0055,  0XDA00AA,  0XDA00FF,
0XDA2400,  0XDA2455,  0XDA24AA,  0XDA24FF,
0XDA4800,  0XDA4855,  0XDA48AA,  0XDA48FF,
0XDA6D00,  0XDA6D55,  0XDA6DAA,  0XDA6DFF,
0XDA9100,  0XDA9155,  0XDA91AA,  0XDA91FF,
0XDAB600,  0XDAB655,  0XDAB6AA,  0XDAB6FF,
0XDADA00,  0XDADA55,  0XDADAAA,  0XDADAFF,
0XDAFF00,  0XDAFF55,  0XDAFFAA,  0XDAFFFF,
0XFF0000,  0XFF0055,  0XFF00AA,  0XFF00FF,
0XFF2400,  0XFF2455,  0XFF24AA,  0XFF24FF,
0XFF4800,  0XFF4855,  0XFF48AA,  0XFF48FF,
0XFF6D00,  0XFF6D55,  0XFF6DAA,  0XFF6DFF,
0XFF9100,  0XFF9155,  0XFF91AA,  0XFF91FF,
0XFFB600,  0XFFB655,  0XFFB6AA,  0XFFB6FF,
0XFFDA00,  0XFFDA55,  0XFFDAAA,  0XFFDAFF,
0XFFFF00,  0XFFFF55,  0XFFFFAA,  0XFFFFFF,
};

/* Palette of 256 RGB888 colors for the proprietary image "katong" (0x00RRGGBB format) */
const uint32_t katong_palette_256_rgb888_for_l8[256] = {
0x00070608, 0x000A0A10, 0x000F0C12, 0x00110F14,
    0x00121018, 0x00151319, 0x0014131F, 0x0018161E,
    0x001C171E, 0x001C1921, 0x001D1B25, 0x00201F28,
    0x00241F26, 0x0025232C, 0x0029252C, 0x003D2A29,
    0x00282838, 0x00322E38, 0x003A353D, 0x005C4241,
    0x00464659, 0x00515A82, 0x00746264, 0x00717A9E,
    0x00956856, 0x009E786A, 0x00987F7A, 0x00AD897B,
    0x008F8B95, 0x00AA918C, 0x00A99A96, 0x00A9A3A8,
    0x00BC8A73, 0x00C0937F, 0x00BB9586, 0x00C99B86,
    0x00BB998E, 0x00BF9F90, 0x00CB9F8E, 0x00D1A690,
    0x00B8A09A, 0x00C3A298, 0x00C1A89C, 0x00C9A99B,
    0x00CEA99B, 0x00D5A999, 0x00D2AF9E, 0x00DAB09C,
    0x00BBA9A6, 0x00BDAFAD, 0x00CBADA3, 0x00C9AFA9,
    0x00C3B4B1, 0x00CBB6AD, 0x00D0B5A8, 0x00CFB9B1,
    0x00D6B1A3, 0x00D8B5A5, 0x00D8B6A9, 0x00D6B7AE,
    0x00D9BBAB, 0x00D8BCAF, 0x00D5BDB3, 0x00DBBFB4,
    0x00808DC5, 0x0092A1CF, 0x00A6AAC8, 0x00A2AFDE,
    0x00B1B9D8, 0x00B1BDE4, 0x00B0BEEB, 0x00B6C6EF,
    0x00C2B8BA, 0x00C7BFBF, 0x00C8C5C7, 0x00C4C6D5,
    0x00BCC7EB, 0x00C2CBEC, 0x00BDCBF2, 0x00C3CDF1,
    0x00CFBEBB, 0x00D7BFB9, 0x00D1C2BE, 0x00D9C3BB,
    0x00D5C6BF, 0x00D3C7C4, 0x00DAC7BD, 0x00DBC9C3,
    0x00CFC7C8, 0x00CECBCB, 0x00D6C8C8, 0x00D9CDC8,
    0x00CECDCD, 0x00D4CBCC, 0x00D5CDCE, 0x00D6CDD1,
    0x00D1D0CF, 0x00D2D2D2, 0x00D6D1D0, 0x00D7D3D3,
    0x00DBD2CD, 0x00DAD2D2, 0x00DAD2D4, 0x00DBD5D4,
    0x00D6D6D6, 0x00D8D8D8, 0x00D9D9D9, 0x00D9DADA,
    0x00DCD5D6, 0x00DCD8D9, 0x00DBDBDB, 0x00DCDCDC,
    0x00C5D1F0, 0x00C6D2F3, 0x00CED6EE, 0x00CED7F4,
    0x00C6D4F7, 0x00CCD7F7, 0x00D0D8F7, 0x00D2DDF9,
    0x00DCDCDC, 0x00DDDDDD, 0x00DDDEDD, 0x00DEDEDD,
    0x00DEDEDE, 0x00DEDEDE, 0x00DDDEDE, 0x00DCDFE2,
    0x00E1B49E, 0x00E2BAA7, 0x00E1BAAC, 0x00E4C0AD,
    0x00E0BEB3, 0x00E0C3B5, 0x00E4C2B4, 0x00EAC5B4,
    0x00E1C5BB, 0x00E0C7C0, 0x00E1CBC0, 0x00E0CDC5,
    0x00E6C7BD, 0x00E6CDC1, 0x00EBCABE, 0x00EED1C2,
    0x00E1CEC9, 0x00E1D2CB, 0x00E1D2D1, 0x00DFD6D7,
    0x00E7D1C9, 0x00EDD3C9, 0x00E6D4D0, 0x00ECD5CF,
    0x00DFD8D7, 0x00E4DAD7, 0x00E0D9DA, 0x00E4DBDB,
    0x00ECDAD3, 0x00ECDDD9, 0x00F3DCD2, 0x00F7E2D8,
    0x00DEDEDE, 0x00DFDFDF, 0x00DFDFDF, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0DF,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E4DCDD, 0x00E0DFDF, 0x00E7DEDE, 0x00F3E3DD,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00DFDFE0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0,
    0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E0, 0x00E0E0E1,
    0x00E1E1E1, 0x00E1E1E1, 0x00E3E0E1, 0x00E8DFE1,
    0x00E1E2E1, 0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2,
    0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2,
    0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2,
    0x00E2E2E2, 0x00E2E2E2, 0x00E2E2E2, 0x00E1E3E4,
    0x00E3E3E3, 0x00E4E4E3, 0x00E4E4E4, 0x00EAE3E2,
    0x00E4E4E4, 0x00EAE4E4, 0x00EAE5E6, 0x00EFE7E8,
    0x00F2E8E6, 0x00F7E8E3, 0x00F4EBE8, 0x00FCEEE6,
    0x00F4ECED, 0x00F5F0EF, 0x00F9EFED, 0x00FAF2EF
};

/* 
 * 256-level grayscale palette - 0x00RRGGBB format (RGB888)
 * Index 0-255 maps to grayscale value 0-255
 * Each color: R=G=B=grayscale value, Alpha=00
 */
const uint32_t palette_gray_256_rgb[256] = {
    /* Index 0-15: darkest 16 levels */
    0x000000, 0x010101, 0x020202, 0x030303, 0x040404, 0x050505, 0x060606, 0x070707,
    0x080808, 0x090909, 0x0A0A0A, 0x0B0B0B, 0x0C0C0C, 0x0D0D0D, 0x0E0E0E, 0x0F0F0F,
    
    /* Index 16-31 */
    0x101010, 0x111111, 0x121212, 0x131313, 0x141414, 0x151515, 0x161616, 0x171717,
    0x181818, 0x191919, 0x1A1A1A, 0x1B1B1B, 0x1C1C1C, 0x1D1D1D, 0x1E1E1E, 0x1F1F1F,
    
    /* Index 32-47 */
    0x202020, 0x212121, 0x222222, 0x232323, 0x242424, 0x252525, 0x262626, 0x272727,
    0x282828, 0x292929, 0x2A2A2A, 0x2B2B2B, 0x2C2C2C, 0x2D2D2D, 0x2E2E2E, 0x2F2F2F,
    
    /* Index 48-63 */
    0x303030, 0x313131, 0x323232, 0x333333, 0x343434, 0x353535, 0x363636, 0x373737,
    0x383838, 0x393939, 0x3A3A3A, 0x3B3B3B, 0x3C3C3C, 0x3D3D3D, 0x3E3E3E, 0x3F3F3F,
    
    /* Index 64-79 */
    0x404040, 0x414141, 0x424242, 0x434343, 0x444444, 0x454545, 0x464646, 0x474747,
    0x484848, 0x494949, 0x4A4A4A, 0x4B4B4B, 0x4C4C4C, 0x4D4D4D, 0x4E4E4E, 0x4F4F4F,
    
    /* Index 80-95 */
    0x505050, 0x515151, 0x525252, 0x535353, 0x545454, 0x555555, 0x565656, 0x575575,
    0x585858, 0x595959, 0x5A5A5A, 0x5B5B5B, 0x5C5C5C, 0x5D5D5D, 0x5E5E5E, 0x5F5F5F,
    
    /* Index 96-111 */
    0x606060, 0x616161, 0x626262, 0x636363, 0x646464, 0x656565, 0x666666, 0x676767,
    0x686868, 0x696969, 0x6A6A6A, 0x6B6B6B, 0x6C6C6C, 0x6D6D6D, 0x6E6E6E, 0x6F6F6F,
    
    /* Index 112-127 */
    0x707070, 0x717171, 0x727272, 0x737373, 0x747474, 0x757575, 0x767676, 0x777777,
    0x787878, 0x797979, 0x7A7A7A, 0x7B7B7B, 0x7C7C7C, 0x7D7D7D, 0x7E7E7E, 0x7F7F7F,
    
    /* Index 128-143: mid grayscale */
    0x808080, 0x818181, 0x828282, 0x838383, 0x848484, 0x858585, 0x868686, 0x878787,
    0x888888, 0x898989, 0x8A8A8A, 0x8B8B8B, 0x8C8C8C, 0x8D8D8D, 0x8E8E8E, 0x8F8F8F,
    
    /* Index 144-159 */
    0x909090, 0x919191, 0x929292, 0x939393, 0x949494, 0x959595, 0x969696, 0x979797,
    0x989898, 0x999999, 0x9A9A9A, 0x9B9B9B, 0x9C9C9C, 0x9D9D9D, 0x9E9E9E, 0x9F9F9F,
    
    /* Index 160-175 */
    0xA0A0A0, 0xA1A1A1, 0xA2A2A2, 0xA3A3A3, 0xA4A4A4, 0xA5A5A5, 0xA6A6A6, 0xA7A7A7,
    0xA8A8A8, 0xA9A9A9, 0xAAAAAA, 0xABABAB, 0xACACAC, 0xADADAD, 0xAEAEAE, 0xAFAFAF,
    
    /* Index 176-191 */
    0xB0B0B0, 0xB1B1B1, 0xB2B2B2, 0xB3B3B3, 0xB4B4B4, 0xB5B5B5, 0xB6B6B6, 0xB7B7B7,
    0xB8B8B8, 0xB9B9B9, 0xBABABA, 0xBBBBBB, 0xBCBCBC, 0xBDBDBD, 0xBEBEBE, 0xBFBFBF,
    
    /* Index 192-207 */
    0xC0C0C0, 0xC1C1C1, 0xC2C2C2, 0xC3C3C3, 0xC4C4C4, 0xC5C5C5, 0xC6C6C6, 0xC7C7C7,
    0xC8C8C8, 0xC9C9C9, 0xCACACA, 0xCBCBCB, 0xCCCCCC, 0xCDCDCD, 0xCECECE, 0xCFCFCF,
    
    /* Index 208-223 */
    0xD0D0D0, 0xD1D1D1, 0xD2D2D2, 0xD3D3D3, 0xD4D4D4, 0xD5D5D5, 0xD6D6D6, 0xD7D7D7,
    0xD8D8D8, 0xD9D9D9, 0xDADADA, 0xDBDBDB, 0xDCDCDC, 0xDDDDDD, 0xDEDEDE, 0xDFDFDF,
    
    /* Index 224-239 */
    0xE0E0E0, 0xE1E1E1, 0xE2E2E2, 0xE3E3E3, 0xE4E4E4, 0xE5E5E5, 0xE6E6E6, 0xE7E7E7,
    0xE8E8E8, 0xE9E9E9, 0xEAEAEA, 0xEBEBEB, 0xECECEC, 0xEDEDED, 0xEEEEEE, 0xEFEFEF,
    
    /* Index 240-255: brightest 16 levels */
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
 * 16-level grayscale palette - 0x00RRGGBB format (RGB888)
 * Index 0-15 maps from black to white
 * Each color: R=G=B=grayscale value, Alpha=00
 */
const uint32_t palette_gray_16_rgb[16] = {
    0xFFFFFFFF, 0xEEEEEEEE, 0xDDDDDDDD, 0xCCCCCCCC,
    0xBBBBBBBB, 0xAAAAAAAA, 0x99999999, 0x88888888,
    0x77777777, 0x66666666, 0x55555555, 0x44444444,
    0x33333333, 0x22222222, 0x11111111, 0x00000000
};
// LCD initialization function
void LCD_Init(uint32_t layernum)
{  
    uint8_t pixel_bytes_len = 2;
    
    // L8、AL88、AL44 need config CLUT  
    #if ((LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME))
    
    uint32_t *lut_buffer_layer1 = (uint32_t *)LAYER1_SRAM;
    for (uint32_t i = 0;i < 256;i += 0x11) {
        lut_buffer_layer1[i] = palette_256_rgb888[i/0x11];
    }
    #elif ((LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)    \
      ||   (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME))

    uint32_t *lut_buffer_layer1 = (uint32_t *)LAYER1_SRAM;
    for (uint32_t i = 0;i < 256;i++) {
      lut_buffer_layer1[i] = lyf_palette_256_rgb888_for_l8[i];
    }
    #endif

    lcddisp.pwidth = WIDTH;                    // Panel width in pixels
    lcddisp.pheight = HEIGHT;                  // Panel height in pixels
    lcddisp.hsw = HSW;                         // Horizontal sync width
    lcddisp.vsw = VSW;                         // Vertical sync width
    lcddisp.hbp = HBP;                         // Horizontal back porch
    lcddisp.vbp = VBP;                         // Vertical back porch
    lcddisp.hfp = HFP;                         // Horizontal front porch
    lcddisp.vfp = VFP;                         // Vertical front porch

    /*disp basic configure*/
    DISP_Handler.Instance = DISP0;
    DISP_Handler.Init.HSPolarity = DISP_GCR_HSPOL_ACTIVE_LOW;         // Horizontal sync polarity
    DISP_Handler.Init.VSPolarity = DISP_GCR_VSPOL_ACTIVE_LOW;         // Vertical sync polarity
    DISP_Handler.Init.DEPolarity = DISP_GCR_DEPOL_ACTIVE_HIGH;         // Data enable polarity
    DISP_Handler.Init.PCPolarity = DISP_GCR_PCPOL_ACTIVE_HIGH;        // Pixel clock polarity
    DISP_Handler.Init.HorizontalSync = lcddisp.hsw - 1;        // Horizontal sync width
    DISP_Handler.Init.VerticalSync = lcddisp.vsw - 1;          // Vertical sync width
    DISP_Handler.Init.AccumulatedHBP = lcddisp.hsw + lcddisp.hbp - 1; // Horizontal sync back porch width
    DISP_Handler.Init.AccumulatedVBP = lcddisp.vsw + lcddisp.vbp - 1; // Vertical sync back porch height
    DISP_Handler.Init.AccumulatedActiveW = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth - 1;// Active width
    DISP_Handler.Init.AccumulatedActiveH = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight - 1;// Active height
    DISP_Handler.Init.TotalWidth = lcddisp.hsw + lcddisp.hbp + lcddisp.pwidth + lcddisp.hfp - 1;   // Total width
    DISP_Handler.Init.TotalHeigh = lcddisp.vsw + lcddisp.vbp + lcddisp.pheight + lcddisp.vfp - 1;  // Total height
    DISP_Handler.Init.Backcolor.Red = BACK_RED;           // Screen background red component
    DISP_Handler.Init.Backcolor.Green = BACK_GREEN;       // Screen background green component
    DISP_Handler.Init.Backcolor.Blue = BACK_BLUE;         // Screen background blue component
    disp_init(&DISP_Handler);
    
    // layer configure
    pLayerCfg.WindowX0 = 0;                       // Window start X coordinate
    pLayerCfg.WindowY0 = 0;                       // Window start Y coordinate
    pLayerCfg.WindowX1 = lcddisp.pwidth;          // Window end X coordinate
    pLayerCfg.WindowY1 = lcddisp.pheight;         // Window end Y coordinate
    pLayerCfg.PixelFormat = LCD_LAYER1_PIXFORMAT; // Pixel format
    pLayerCfg.Alpha = 255;                        // Alpha value setting, 0~255; 255 is fully opaque
    pLayerCfg.Alpha0 = 0x0;                         // Default alpha value
    pLayerCfg.AlphaConfig = CONFIG_ALPHA;           
    pLayerCfg.BlendingFactor1 = 4 << 8;           // Set input layer blending factor   
    pLayerCfg.BlendingFactor2 = 5;                // Set back layer blending factor
    #if (LCD_LAYER1_INPUT_FRAME_SLT == RGB565_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_rgb565_input_pic_data));
    pixel_bytes_len = 2;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == RGB888_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_rgb888_input_pic_data));
    pixel_bytes_len = 3;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB4444_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_argb4444_input_pic_data));
    pixel_bytes_len = 2;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB8888_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_argb8888_input_pic_data));
    pixel_bytes_len = 4;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB1555_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_argb1555_input_pic_data));
    pixel_bytes_len = 2;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_l8_input_pic_data));
    pixel_bytes_len = 1;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_al88_input_pic_data));
    pixel_bytes_len = 2;
    #elif (LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME)
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_al44_input_pic_data));
    pixel_bytes_len = 1;
    #else
    pLayerCfg.FBStartAddress = (uint32_t)(CAL_ADDR((uint32_t)gImage_rgb565_input_pic_data));
    pixel_bytes_len = 2;
    #endif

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
#if (LCD_LAYER1_INPUT_FRAME_SLT == RGB565_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_rgb565_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == RGB888_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_rgb888_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB4444_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_argb4444_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB8888_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_argb8888_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == ARGB1555_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_argb1555_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == L8_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_l8_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL88_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_al88_input_pic_data);
#elif (LCD_LAYER1_INPUT_FRAME_SLT == AL44_INPUT_FRAME)
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_al44_input_pic_data);
#else
    pLayerCfg.FBHighAddr = CAL_ADDR_HI(gImage_rgb565_input_pic_data);
#endif
#else
    pLayerCfg.FBHighAddr = 0;
#endif
    pLayerCfg.ImageWidth = lcddisp.pwidth;        // Set color frame buffer width
    pLayerCfg.ImageHeight = lcddisp.pheight;      // Set color frame buffer height
    pLayerCfg.Backcolor.Red = 0x3f;
    pLayerCfg.Backcolor.Green = 0x3f;
    pLayerCfg.Backcolor.Blue = 0x3f;

    //configure layer 1
    disp_layer0_window_config(&DISP_Handler, &pLayerCfg);
}

void LCD_Cut_Window(uint32_t x_start, uint32_t y_start, uint32_t width, uint32_t height)
{
    pLayerCfg.WindowX0 = x_start ;
    pLayerCfg.WindowY0 = y_start ;                      
    pLayerCfg.WindowX1 = x_start + width;         
    pLayerCfg.WindowY1 = y_start + height;
    disp_layer0_window_config(&DISP_Handler, &pLayerCfg);
}

