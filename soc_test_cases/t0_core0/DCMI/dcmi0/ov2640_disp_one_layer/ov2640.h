#ifndef _OV2640_H
#define _OV2640_H

#include <stdio.h>
#include "nuclei_sdk_hal.h"

// OV2640 模式选择
#define OV2640_RGB565_IN_GBRG_NORMAL_OUTPUT_RGB_MODE                0
#define OV2640_RGB565_IN_RGGB_NORMAL_OUTPUT_RGB_MODE                1
#define OV2640_RGB565_IN_GBRG_NORMAL_OUTPUT_BGR_MODE                2
#define OV2640_RGB565_IN_RGGB_NORMAL_OUTPUT_BGR_MODE                3
#define OV2640_RGB565_COLOR_BAR_IN_GBRG_OUTPUT_RGB_MODE             4
#define OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_RGB_MODE             5
#define OV2640_RGB565_COLOR_BAR_IN_GBRG_OUTPUT_BGR_MODE             6
#define OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_BGR_MODE             7
#define OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_RGB_MODE                   8
#define OV2640_YUV_NORMAL_IN_YVYU_OUTPUT_RGB_MODE                   9
#define OV2640_YUV_NORMAL_IN_UYVY_OUTPUT_RGB_MODE                   10
#define OV2640_YUV_NORMAL_IN_VYUY_OUTPUT_RGB_MODE                   11
#define OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_BGR_MODE                   12
#define OV2640_YUV_NORMAL_IN_YVYU_OUTPUT_BGR_MODE                   13
#define OV2640_YUV_NORMAL_IN_UYVY_OUTPUT_BGR_MODE                   14
#define OV2640_YUV_NORMAL_IN_VYUY_OUTPUT_BGR_MODE                   15
#define OV2640_YUV_COLOR_BAR_IN_YUYV_OUTPUT_RGB_OUTPUT_MODE         16
#define OV2640_YUV_COLOR_BAR_IN_YVYU_OUTPUT_RGB_OUTPUT_MODE         17
#define OV2640_YUV_COLOR_BAR_IN_UYVY_OUTPUT_RGB_OUTPUT_MODE         18
#define OV2640_YUV_COLOR_BAR_IN_VYUY_OUTPUT_RGB_OUTPUT_MODE         19
#define OV2640_YUV_COLOR_BAR_IN_YUYV_OUTPUT_BGR_OUTPUT_MODE         20
#define OV2640_YUV_COLOR_BAR_IN_YVYU_OUTPUT_BGR_OUTPUT_MODE         21
#define OV2640_YUV_COLOR_BAR_IN_UYVY_OUTPUT_BGR_OUTPUT_MODE         22
#define OV2640_YUV_COLOR_BAR_IN_VYUY_OUTPUT_BGR_OUTPUT_MODE         23
#define OV2640_JPEG_NORMAL_OUTPUT_MODE                              24
#define OV2640_JPEG_COLOR_BAR_OUTPUT_MODE                           25
#define OV2640_RAW10_NORMAL_OUTPUT_MODE                             26
#define OV2640_RAW10_COLOR_BAR_OUTPUT_MODE                          27
#define OV2640_IN_OUY_MODE_SLT                                      OV2640_RGB565_IN_GBRG_NORMAL_OUTPUT_RGB_MODE

// OV2640 ctrl
#define	OV2640_RST_SET  	lgpio_write_bit(LGPIO0, LGPIO_PinSource20, 1);
#define	OV2640_RST_CLR  	lgpio_write_bit(LGPIO0, LGPIO_PinSource20, 0);

// OV2640相关寄存器定义
#define OV2640_DEVICE_7BIT_ADDR         0x30

/* OV2640 Registers definition when DSP bank selected (0xFF = 0x00) */
#define OV2640_DSP_R_BYPASS     0x05
#define OV2640_DSP_Qs           0x44
#define OV2640_DSP_CTRL         0x50
#define OV2640_DSP_HSIZE1       0x51
#define OV2640_DSP_VSIZE1       0x52
#define OV2640_DSP_XOFFL        0x53
#define OV2640_DSP_YOFFL        0x54
#define OV2640_DSP_VHYX         0x55
#define OV2640_DSP_DPRP         0x56
#define OV2640_DSP_TEST         0x57
#define OV2640_DSP_ZMOW         0x5A
#define OV2640_DSP_ZMOH         0x5B
#define OV2640_DSP_ZMHH         0x5C
#define OV2640_DSP_BPADDR       0x7C
#define OV2640_DSP_BPDATA       0x7D
#define OV2640_DSP_CTRL2        0x86
#define OV2640_DSP_CTRL3        0x87
#define OV2640_DSP_SIZEL        0x8C
#define OV2640_DSP_HSIZE2       0xC0
#define OV2640_DSP_VSIZE2       0xC1
#define OV2640_DSP_CTRL0        0xC2
#define OV2640_DSP_CTRL1        0xC3
#define OV2640_DSP_R_DVP_SP     0xD3
#define OV2640_DSP_IMAGE_MODE   0xDA
#define OV2640_DSP_RESET        0xE0
#define OV2640_DSP_MS_SP        0xF0
#define OV2640_DSP_SS_ID        0x7F
#define OV2640_DSP_SS_CTRL      0xF8
#define OV2640_DSP_MC_BIST      0xF9
#define OV2640_DSP_MC_AL        0xFA
#define OV2640_DSP_MC_AH        0xFB
#define OV2640_DSP_MC_D         0xFC
#define OV2640_DSP_P_STATUS     0xFE
#define OV2640_DSP_RA_DLMT      0xFF

/* OV2640 Registers definition when sensor bank selected (0xFF = 0x01) */
#define OV2640_SENSOR_GAIN       0x00
#define OV2640_SENSOR_COM1       0x03
#define OV2640_SENSOR_REG04      0x04
#define OV2640_SENSOR_REG08      0x08
#define OV2640_SENSOR_COM2       0x09
#define OV2640_SENSOR_PIDH       0x0A
#define OV2640_SENSOR_PIDL       0x0B
#define OV2640_SENSOR_COM3       0x0C
#define OV2640_SENSOR_COM4       0x0D
#define OV2640_SENSOR_AEC        0x10
#define OV2640_SENSOR_CLKRC      0x11
#define OV2640_SENSOR_COM7       0x12
#define OV2640_SENSOR_COM8       0x13
#define OV2640_SENSOR_COM9       0x14
#define OV2640_SENSOR_COM10      0x15
#define OV2640_SENSOR_HREFST     0x17
#define OV2640_SENSOR_HREFEND    0x18
#define OV2640_SENSOR_VSTART     0x19
#define OV2640_SENSOR_VEND       0x1A
#define OV2640_SENSOR_MIDH       0x1C
#define OV2640_SENSOR_MIDL       0x1D
#define OV2640_SENSOR_AEW        0x24
#define OV2640_SENSOR_AEB        0x25
#define OV2640_SENSOR_W          0x26
#define OV2640_SENSOR_REG2A      0x2A
#define OV2640_SENSOR_FRARL      0x2B
#define OV2640_SENSOR_ADDVSL     0x2D
#define OV2640_SENSOR_ADDVHS     0x2E
#define OV2640_SENSOR_YAVG       0x2F
#define OV2640_SENSOR_REG32      0x32
#define OV2640_SENSOR_ARCOM2     0x34
#define OV2640_SENSOR_REG45      0x45
#define OV2640_SENSOR_FLL        0x46
#define OV2640_SENSOR_FLH        0x47
#define OV2640_SENSOR_COM19      0x48
#define OV2640_SENSOR_ZOOMS      0x49
#define OV2640_SENSOR_COM22      0x4B
#define OV2640_SENSOR_COM25      0x4E
#define OV2640_SENSOR_BD50       0x4F
#define OV2640_SENSOR_BD60       0x50
#define OV2640_SENSOR_REG5D      0x5D
#define OV2640_SENSOR_REG5E      0x5E
#define OV2640_SENSOR_REG5F      0x5F
#define OV2640_SENSOR_REG60      0x60
#define OV2640_SENSOR_HISTO_LOW  0x61
#define OV2640_SENSOR_HISTO_HIGH 0x62


/* Image Sizes enumeration */
typedef enum   
{
    BMP_QQVGA             =   0x00,	    /* BMP Image QQVGA 160x120 Size */
    BMP_QVGA              =   0x01,      /* BMP Image VGA 800*480 Size */
    JPEG_160x120          =   0x02,	    /* JPEG Image 160x120 Size */
    JPEG_176x144          =   0x03,	    /* JPEG Image 176x144 Size */
    JPEG_320x240          =   0x04,	    /* JPEG Image 320x240 Size */
    JPEG_352x288          =   0x05	    /* JPEG Image 352x288 Size */
} ImageFormat_TypeDef;

uint8_t OV2640_Read_Reg(uint8_t reg);
uint8_t OV2640_Write_Reg(uint8_t reg,uint8_t data);
uint32_t OV2640_ReadChipID(void);
void OV2640_Reset(void);
uint8_t OV2640_OutSize_Set(uint16_t width, uint16_t height);
void OV2640_Test_Pattern(uint8_t mode);
uint8_t ov2640_config(uint8_t mode);

/* 图像优化函数 */
void OV2640_SharpnessConfig(uint8_t threshold, uint8_t factor);
void OV2640_SaturationConfig(uint8_t u_sat, uint8_t v_sat);
void OV2640_ContrastExConfig(uint8_t contrast, uint8_t center);
void OV2640_AWB_GainConfig(uint8_t blue_gain, uint8_t red_gain);
void OV2640_DefaultImageTuning(void);

/* 预设调参 + 寄存器 Dump */
int  OV2640_ApplyPreset(int idx);
void OV2640_PrintAllRegs(void);
void OV2640_PrintPresetList(void);
int  OV2640_GetNumPresets(void);

#endif
