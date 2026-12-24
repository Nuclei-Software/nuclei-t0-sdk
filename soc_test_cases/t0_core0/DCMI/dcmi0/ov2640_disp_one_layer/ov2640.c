#include "ov2640.h"
#include "ov2640cfg.h"
#include "config.h"
#include "dcmi.h"
#include "disp.h"

/**
  * \brief cofigure the I2C2 interfaces
  */
void I2C_Config(void)
{
    debug("I2C config start\r\n");

    /* I2C2 功能时钟 = sys_intf_clk / div，sys_init 默认 div=10 → 200MHz/10 = 20MHz，
       与驱动定时表(8/16/48/100MHz)不匹配，改成 /24 ≈ 8.33MHz，对应 I2C_SYS_CLK_8M */
    i2c2_intf_clk_div(24);

    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.ker_clk = I2C_SYS_CLK_8M;
    init.time_cfg = ENABLE;             /* 必须 ENABLE，否则 speed 不生效 */
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C2, &init);

    debug("I2C config end\r\n");
}


/**
  * \brief wait until the status bit reaches the expected state
  * \param flag status bit to poll
  * \param expect expected state of the status bit
  * \retval 0 success, -1 timeout
  */
static int ov2640_wait_status(uint32_t flag, FlagStatus expect)
{
    uint32_t timeout = I2C_TIMEOUT_VAL;

    while (i2c_get_status(I2C2, flag) != expect) {
        if (timeout-- == 0U) {
            return -1;
        }
    }
    return 0;
}

/**
  * \brief send a stop condition and clear the status after an error
  * \retval error code to report to the caller
  */
static uint8_t ov2640_release_bus(void)
{
    i2c_stop(I2C2);
    i2c_wait_stop_over(I2C2);
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH | I2C_STATUS_EOT | I2C_STATUS_TIME_OUT);
    return 0xFF;
}

uint8_t OV2640_Read_Reg(uint8_t reg)
{
    uint32_t timeout = I2C_TIMEOUT_VAL;
    uint8_t dat = 0;

    i2c_ack(I2C2, DISABLE);
    i2c_send_slave_addr(I2C2, OV2640_DEVICE_7BIT_ADDR, I2C_DIR_WRITE, timeout);
    /* wait until I2C recv ack */
    if (0 != ov2640_wait_status(I2C_STATUS_ADDR_MATCH, SET)) {
        return ov2640_release_bus();
    }
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);
    if (I2C_OK != i2c_write_done(I2C2, reg, timeout)) {
        return ov2640_release_bus();
    }
    if (0 != ov2640_wait_status(I2C_STATUS_NACK, RESET)) {
        return ov2640_release_bus();
    }

    /* repeated start and slave address with the read bit */
    i2c_restart_cmd();
    i2c_send_slave_addr(I2C2, OV2640_DEVICE_7BIT_ADDR, I2C_DIR_READ, timeout);
    /* wait until I2C recv ack */
    if (0 != ov2640_wait_status(I2C_STATUS_ADDR_MATCH, SET)) {
        return ov2640_release_bus();
    }
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);
    i2c_ack(I2C2, ENABLE);
    i2c_read_en(I2C2);

    /* single byte read: nack and stop after the controller exits the ack stage */
    while (I2C_CHECK_MST_STATE(I2C2, I2C_STATUS_MASTER_STATE_ACK)) {
        if (timeout-- == 0U) {
            return ov2640_release_bus();
        }
    }
    i2c_ack(I2C2, DISABLE);
    i2c_stop(I2C2);
    if (I2C_OK != i2c_read(I2C2, &dat, I2C_TIMEOUT_VAL)) {
        return ov2640_release_bus();
    }
    /* wait for stop_cmd send over */
    if (I2C_OK != i2c_wait_stop_over(I2C2)) {
        return 0xFF;
    }
    return dat;
}

uint8_t OV2640_Write_Reg(uint8_t reg,uint8_t data)
{
    uint32_t timeout = I2C_TIMEOUT_VAL;

    i2c_ack(I2C2, DISABLE);
    if (i2c_send_slave_addr(I2C2, OV2640_DEVICE_7BIT_ADDR, I2C_DIR_WRITE, timeout) != I2C_OK) {
        debug("i2c_send_slave_addr error!\r\n");
        return ov2640_release_bus();
    }
    /* wait until I2C recv ack */
    if (0 != ov2640_wait_status(I2C_STATUS_ADDR_MATCH, SET)) {
        return ov2640_release_bus();
    }
    i2c_clear_status(I2C2, I2C_STATUS_ADDR_MATCH);
    if (I2C_OK != i2c_write_done(I2C2, reg, timeout)) {
        return ov2640_release_bus();
    }
    if (0 != ov2640_wait_status(I2C_STATUS_NACK, RESET)) {
        return ov2640_release_bus();
    }

    /* set tx data num for enhance i2c efficiency(continuous data transmission) */
    i2c_set_tx_size(I2C2, 1);
    if (I2C_OK != i2c_write(I2C2, data, timeout)) {
        return ov2640_release_bus();
    }
    /* wait until I2C recv ack */
    if (0 != ov2640_wait_status(I2C_STATUS_NACK, RESET)) {
        return ov2640_release_bus();
    }
    /* wait unit end of transmit */
    if (0 != ov2640_wait_status(I2C_STATUS_EOT, SET)) {
        return ov2640_release_bus();
    }
    i2c_stop(I2C2);
    i2c_clear_status(I2C2, I2C_STATUS_EOT);
    return (I2C_OK == i2c_wait_stop_over(I2C2)) ? 0 : 0xFF;
}

/**
  * @brief  Resets the OV2640 camera.
  * @param  None
  * @retval None
  */
void OV2640_Reset(void)
{
	/*OV2640有两组寄存器，设置0xFF寄存器的值为0或为1时可选择使用不同组的寄存器*/
  OV2640_Write_Reg(OV2640_DSP_RA_DLMT, 0x01);
  OV2640_Write_Reg(OV2640_SENSOR_COM7, 0x80);
}

uint32_t OV2640_ReadChipID(void)
{
    uint8_t val;

    OV2640_Write_Reg(OV2640_DSP_RA_DLMT, 0x01);
    debug("OV2640_ReadChipID Start!\r\n");
    val = OV2640_Read_Reg(OV2640_SENSOR_PIDH);  // PIDH
    if (val != 0x26) {
        debug("PIDH: 0x%x\r\n",val);
        return 1;
    } else {
        debug("PIDH: 0x%x\r\n",val);
    }
    val = OV2640_Read_Reg(OV2640_SENSOR_PIDL); // PIDL
    if ((val != 0x41) && (val != 0x42)) {
        debug("PIDL 0x%x\r\n",val);
        return 1;
    } else {
        debug("PIDL 0x%x\r\n",val);
    }
    
    val = OV2640_Read_Reg(OV2640_SENSOR_MIDH); // MIDH
    if (val != 0x7F) {
        debug("MIDH 0x%x\r\n",val);
        return 1;
    } else {
        debug("MIDH 0x%x\r\n",val);
    }
    
    val = OV2640_Read_Reg(OV2640_SENSOR_MIDL); // MIDL
    if (val != 0xA2) {
        debug("MIDL 0x%x\r\n",val);
        return 1;
    } else {
        debug("MIDL 0x%x\r\n",val);
        debug("OV2640_ReadChipID OK!\r\n");
    }
    return 0;
}

/**未测试*/
/**
  * @brief  设置图像尺寸大小,也就是所选格式的输出分辨率
  * @param  width,height:图像宽度和图像高度
  * @retval 0,设置成功，其他,设置失败
  */
uint8_t OV2640_ImageSize_Set(uint16_t width,uint16_t height)
{
    uint8_t temp;
    OV2640_Write_Reg(0XFF,0X00);
    OV2640_Write_Reg(0XE0,0X04);
    OV2640_Write_Reg(0XC0,(width)>>3&0XFF);		//设置HSIZE的10:3位
    OV2640_Write_Reg(0XC1,(height)>>3&0XFF);		//设置VSIZE的10:3位
    temp=(width&0X07)<<3;
    temp|=height&0X07;
    temp|=(width>>4)&0X80;
    OV2640_Write_Reg(0X8C,temp);
    OV2640_Write_Reg(0XE0,0X00);
    return 0;
}

/**
  * @brief  设置图像输出大小，OV2640输出图像的大小(分辨率),完全由该函数确定
  * @param  width,height:宽度(对应:horizontal)和高度(对应:vertical),width和height必须是4的倍数
  * @retval 0,设置成功，其他,设置失败
  */
uint8_t OV2640_OutSize_Set(uint16_t width, uint16_t height)
{
    uint16_t outh;
    uint16_t outw;
    uint8_t temp; 
    if(width%4)return 1;
    if(height%4)return 2;
    outw=width/4;
    outh=height/4; 
    OV2640_Write_Reg(0XFF,0X00);	
    OV2640_Write_Reg(0XE0,0X04);  // bit2-BVP
    OV2640_Write_Reg(0X50,outw&0X00);		//配置v_divider hdivider
    OV2640_Write_Reg(0X5A,outw&0XFF);		//设置OUTW的低八位
    OV2640_Write_Reg(0X5B,outh&0XFF);		//设置OUTH的低八位
    temp=(outw>>8)&0X03;
    temp|=(outh>>8)&0X04;
    OV2640_Write_Reg(0X5C,temp);				//设置OUTH/OUTW的高位 
    OV2640_Write_Reg(0XE0,0X00);	
	  return 0;
}

/**未测试*/
/**
  * @brief  设置图像输出窗口
  * @param  sx,sy,起始地址
						width,height:宽度(对应:horizontal)和高度(对应:vertical)
  * @retval 0,设置成功， 其他,设置失败
  */
void OV2640_Window_Set(uint16_t sx,uint16_t sy,uint16_t width,uint16_t height)
{
    uint16_t endx;
    uint16_t endy;
    uint8_t temp;
    endx=sx+width/2;	//V*2
    endy=sy+height/2;

    OV2640_Write_Reg(0XFF,0X01);
    temp = OV2640_Read_Reg(0X03);				//读取Vref之前的值
    temp&=0XF0;
    temp|=((endy&0X03)<<2)|(sy&0X03);
    OV2640_Write_Reg(0X03,temp);				//设置Vref的start和end的最低2位
    OV2640_Write_Reg(0X19,sy>>2);			//设置Vref的start高8位
    OV2640_Write_Reg(0X1A,endy>>2);			//设置Vref的end的高8位

    temp = OV2640_Read_Reg(0X32);				//读取Href之前的值
    temp&=0XC0;
    temp|=((endx&0X07)<<3)|(sx&0X07);
    OV2640_Write_Reg(0X32,temp);				//设置Href的start和end的最低3位
    OV2640_Write_Reg(0X17,sx>>3);			//设置Href的start高8位
    OV2640_Write_Reg(0X18,endx>>3);			//设置Href的end的高8位
}

uint8_t ov2640_config(uint8_t mode)
{
    uint8_t reg_val = 0;

    I2C_Config();
    delay_1ms(10);
    // OV2640 RST set 0 to reset
    OV2640_RST_CLR
    delay_1ms(40);
    // OV2640 RST set 1 to terminate reset
    OV2640_RST_SET
    delay_1ms(40);

    debug("read ov2640 id\r\n");

    if(OV2640_ReadChipID() == 1) {
        return 1;
    }
    debug("read ov2640 done\r\n");
    /* 摄像头复位 */
    OV2640_Reset();
    delay_1ms(100);

    /* 配置OV2640为UXGA模式，并设置输出图像大小 */
    /* 进行三次寄存器写入，确保配置写入正常 (在使用摄像头长排线时，IIC数据线干扰较大，必须多次写入来保证正常) */
    /* 写入寄存器配置 */
    for (uint32_t i = 0; i < (sizeof(OV2640_UXGA)/2); i++) {
        OV2640_Write_Reg(OV2640_UXGA[i][0], OV2640_UXGA[i][1]);
    }
    /* Initialize OV2640 */
    for (uint32_t i = 0; i < (sizeof(OV2640_UXGA)/2); i++) {
        OV2640_Write_Reg(OV2640_UXGA[i][0], OV2640_UXGA[i][1]);
    }
    /* Initialize OV2640 */
    for (uint32_t i = 0; i < (sizeof(OV2640_UXGA)/2); i++) {
        OV2640_Write_Reg(OV2640_UXGA[i][0], OV2640_UXGA[i][1]);
    }

    // RGB565 output
    if ((mode >= OV2640_RGB565_IN_GBRG_NORMAL_OUTPUT_RGB_MODE) && (mode <= OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_BGR_MODE)) {
        OV2640_Write_Reg(0xff, 0x00);
        OV2640_Write_Reg(0xc2, 0x0E);  // bit2 = 1, enable rgb module, default enable YUV422 module(also need)
        debug("OV2640 RGB565 output!\r\n");
    // YUV422 output
    } else if ((mode >= OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_RGB_MODE) && (mode <= OV2640_YUV_COLOR_BAR_IN_VYUY_OUTPUT_BGR_OUTPUT_MODE)) {
        for (uint32_t i = 0; i < (sizeof(OV2640_YUV422)/2); i++) {
            OV2640_Write_Reg(OV2640_YUV422[i][0], OV2640_YUV422[i][1]);
        }
        debug("OV2640 YUV422 output!\r\n");
    } else if ((mode == OV2640_JPEG_NORMAL_OUTPUT_MODE) || (mode == OV2640_JPEG_COLOR_BAR_OUTPUT_MODE)) {
        for (uint32_t i = 0; i < (sizeof(OV2640_JPEG)/2); i++) {
            OV2640_Write_Reg(OV2640_JPEG[i][0], OV2640_JPEG[i][1]);
        }
        debug("OV2640 JPEG output!\r\n");
    } else if ((mode == OV2640_RAW10_NORMAL_OUTPUT_MODE) || (mode == OV2640_RAW10_COLOR_BAR_OUTPUT_MODE)) {
        for (uint32_t i = 0; i < (sizeof(OV2640_RAW)/2); i++) {
            OV2640_Write_Reg(OV2640_RAW[i][0], OV2640_RAW[i][1]);
        }
        debug("OV2640 RAW output!\r\n");
    }

    // RGB565 output sequence，default otuput GBRG
    if ((mode == OV2640_RGB565_IN_RGGB_NORMAL_OUTPUT_RGB_MODE)
     || (mode == OV2640_RGB565_IN_RGGB_NORMAL_OUTPUT_BGR_MODE)
     || (mode == OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_RGB_MODE)
     || (mode == OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_BGR_MODE)) {
        OV2640_Write_Reg(0xff, 0x00);
        reg_val = OV2640_Read_Reg(0xda);
        reg_val &= ~BIT(0);
        OV2640_Write_Reg(0xda, reg_val);
        debug("RGGB sequence!\r\n");
    } else if ((mode >= OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_RGB_MODE) && (mode <= OV2640_YUV_COLOR_BAR_IN_VYUY_OUTPUT_BGR_OUTPUT_MODE)) {
        // YUYV
        if ((mode == OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_RGB_MODE) || (mode == OV2640_YUV_NORMAL_IN_YUYV_OUTPUT_BGR_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_YUYV_OUTPUT_RGB_OUTPUT_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_YUYV_OUTPUT_BGR_OUTPUT_MODE)) {
            OV2640_Write_Reg(0xff, 0x00);
            reg_val = OV2640_Read_Reg(0xc2);
            reg_val &= ~BIT(3);
            reg_val |= BIT(4);
            OV2640_Write_Reg(0xc2, reg_val);

            reg_val = OV2640_Read_Reg(0xda);
            reg_val &= ~BIT(0);
            OV2640_Write_Reg(0xda, reg_val);

            reg_val = OV2640_Read_Reg(0xc2);
            printf("0xc2: %x\r\n", reg_val);
            debug("YUYV sequence!\r\n");
        } else if ((mode == OV2640_YUV_NORMAL_IN_YVYU_OUTPUT_RGB_MODE) || (mode == OV2640_YUV_NORMAL_IN_YVYU_OUTPUT_BGR_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_YVYU_OUTPUT_RGB_OUTPUT_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_YVYU_OUTPUT_BGR_OUTPUT_MODE)) {
            OV2640_Write_Reg(0xff, 0x00);
            reg_val = OV2640_Read_Reg(0xc2);
            reg_val |= BIT(3);
            OV2640_Write_Reg(0xc2, reg_val);

            OV2640_Write_Reg(0xff, 0x00);
            reg_val = OV2640_Read_Reg(0xda);
            reg_val &= ~BIT(0);
            OV2640_Write_Reg(0xda, reg_val);
            debug("YVYU sequence!\r\n");
        } else if ((mode == OV2640_YUV_NORMAL_IN_UYVY_OUTPUT_RGB_MODE) || (mode == OV2640_YUV_NORMAL_IN_UYVY_OUTPUT_BGR_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_UYVY_OUTPUT_RGB_OUTPUT_MODE) || (mode == OV2640_YUV_COLOR_BAR_IN_UYVY_OUTPUT_BGR_OUTPUT_MODE)) {
            OV2640_Write_Reg(0xff, 0x00);
            reg_val = OV2640_Read_Reg(0xc2);
            reg_val &= ~BIT(3);
            reg_val |= BIT(4);
            OV2640_Write_Reg(0xc2, reg_val);

            reg_val = OV2640_Read_Reg(0xda);
            reg_val |= BIT(0);
            OV2640_Write_Reg(0xda, reg_val);
            debug("UYVY sequence!\r\n");
        } else {
            OV2640_Write_Reg(0xff, 0x00);
            reg_val = OV2640_Read_Reg(0xda);
            reg_val |= BIT(0);
            OV2640_Write_Reg(0xda, reg_val);

            reg_val = OV2640_Read_Reg(0xc2);
            reg_val |= BIT(3);
            OV2640_Write_Reg(0xc2, reg_val);
            debug("VYUY sequence!\r\n");
        }
     } else if ((mode == OV2640_JPEG_NORMAL_OUTPUT_MODE) || (mode == OV2640_JPEG_COLOR_BAR_OUTPUT_MODE)) {
        debug("JPEG\r\n");
     } else if ((mode == OV2640_RAW10_NORMAL_OUTPUT_MODE) || (mode == OV2640_RAW10_COLOR_BAR_OUTPUT_MODE)) {
        debug("RAW10\r\n");
     } else {
        debug("default RGB565-GBRG sequence!\r\n");
     }
    
    if (((mode >= OV2640_RGB565_COLOR_BAR_IN_GBRG_OUTPUT_RGB_MODE) && (mode <= OV2640_RGB565_COLOR_BAR_IN_RGGB_OUTPUT_BGR_MODE))
     || ((mode >= OV2640_YUV_COLOR_BAR_IN_YUYV_OUTPUT_RGB_OUTPUT_MODE) && (mode <= OV2640_YUV_COLOR_BAR_IN_VYUY_OUTPUT_BGR_OUTPUT_MODE))
     || (mode == OV2640_JPEG_COLOR_BAR_OUTPUT_MODE)
     || (mode == OV2640_RAW10_COLOR_BAR_OUTPUT_MODE)) {
        OV2640_Test_Pattern(0);
        debug("color bar test!\r\n");
    } else {
        /* 设置输出的图像大小 */
        OV2640_OutSize_Set(WIDTH, HEIGHT);
        debug("video!\r\n");
    }
    OV2640_OutSize_Set(WIDTH, HEIGHT);
    // UXGA标准开窗 (1600×1200)
    OV2640_Write_Reg(0xff, 0x01);
    OV2640_Write_Reg(0x17, 0x11);
    OV2640_Write_Reg(0x18, 0x75);
    OV2640_Write_Reg(0x19, 0x01);
    OV2640_Write_Reg(0x1a, 0x97);
    OV2640_Write_Reg(0x32, 0x36);

    // DSP 裁剪 1600 * 1200
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x51, 0x90);
    OV2640_Write_Reg(0x52, 0x2c);
    OV2640_Write_Reg(0x53, 0);
    OV2640_Write_Reg(0x54, 0);
    OV2640_Write_Reg(0x55, 0x88);
    // DSP 输出 WIDTH * HEIGHT
    OV2640_Write_Reg(0x5A, WIDTH/4);
    OV2640_Write_Reg(0x5B, HEIGHT/4);
    OV2640_Write_Reg(0x5C, 0x00);  // zoom speed 5
    
    OV2640_Write_Reg(0xff, 0x01);

    /* 等待 AWB/AEC 稳定 */
    delay_1ms(100);

    /* 应用默认图像优化 (饱和度、锐度、对比度) */
    OV2640_DefaultImageTuning();

    debug("OV2640 image tuning applied!\r\n");
    return 0;
}

/**
  * @brief  配置光线模式
  * @param  参数用于选择光线模式
  *         0x00 Auto     自动
  *         0x01 Sunny    光照
  *         0x02 Cloudy   阴天
  *         0x03 Office   办公室
  *         0x04 Home     家里

  * @retval None
  */
void OV2640_LightMode(uint8_t mode)
{
  switch(mode)
  {
    
    case 0:     //Auto
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x00); //AWB on
    break;
    
    case 1:     //Sunny
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x40); //AWB off
    OV2640_Write_Reg(0xcc, 0x5e);
    OV2640_Write_Reg(0xcd, 0x41);
    OV2640_Write_Reg(0xce, 0x54);
    
    break;
    
    case 2:    //Cloudy 
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x40); //AWB off
    OV2640_Write_Reg(0xcc, 0x65);
    OV2640_Write_Reg(0xcd, 0x41);
    OV2640_Write_Reg(0xce, 0x4f);
    break;
    
    case 3:   //Office
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x40); //AWB off
    OV2640_Write_Reg(0xcc, 0x52);
    OV2640_Write_Reg(0xcd, 0x41);
    OV2640_Write_Reg(0xce, 0x66);
    break;
    
    case 4:   //Home
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x40); //AWB off
    OV2640_Write_Reg(0xcc, 0x42);
    OV2640_Write_Reg(0xcd, 0x3f);
    OV2640_Write_Reg(0xce, 0x71);
    break;

  }
}

/**
  * @brief  特殊效果
  * @param  参数用于选择光线模式
  *         0x00 Antique   复古  
  *         0x01 Bluish    偏蓝
  *         0x02 Greenish  偏绿 
  *         0x03 Reddish   偏红
  *         0x04 B&W       黑白
  *         0x05 Negative  反相
  *         0x06 B&W negative  黑白反相
  *         0x07 Normal     正常 

  * @retval None
  */
void OV2640_SpecialEffects(uint8_t mode)
{
  switch(mode)
  {
    case 0:
   // Antique
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x40);
    OV2640_Write_Reg(0x7d, 0xa6);
    break;
    
    case 1:    
    //Bluish
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c,0x05);
    OV2640_Write_Reg(0x7d, 0xa0);
    OV2640_Write_Reg(0x7d, 0x40);
    
    break;
    
    case 2:
    //Greenish
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x40);
    OV2640_Write_Reg(0x7d, 0x40);
    break;
    
    case 3:
   // Reddish
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x40);
    OV2640_Write_Reg(0x7d, 0xc0);
    break;
    
    case 4:
   // B&W
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x80);
    OV2640_Write_Reg(0x7d, 0x80);
    break;
    
    case 5:
    //Negative
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x40);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x80);
    OV2640_Write_Reg(0x7d, 0x80);
    
    break;
    
    case 6:
    //B&W negative
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x58);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x80);
    OV2640_Write_Reg(0x7d, 0x80);
    
    break;
    
    case 7:
    //Normal
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x00);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x80);
    OV2640_Write_Reg(0x7d, 0x80);
    
    break;

  }
}


/**
  * @brief  Configures the OV2640 camera brightness.
  * @param  Brightness: Brightness value, where Brightness can be: 
  *         0x40 for Brightness +2,
  *         0x30 for Brightness +1,
  *         0x20 for Brightness 0,
  *         0x10 for Brightness -1,
  *         0x00 for Brightness -2,
  * @retval None
  */
void OV2640_BrightnessConfig(uint8_t Brightness)
{
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x04);
    OV2640_Write_Reg(0x7c, 0x09);
    OV2640_Write_Reg(0x7d, Brightness);
    OV2640_Write_Reg(0x7d, 0x00);
}

/**
  * @brief  Configures the OV2640 camera Black and white mode.
  * @param  BlackWhite: BlackWhite value, where BlackWhite can be: 
  *         0x18 for B&W,
  *         0x40 for Negative,
  *         0x58 for B&W negative,
  *         0x00 for Normal,
  * @retval None
  */
void OV2640_BandWConfig(uint8_t BlackWhite)
{
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, BlackWhite);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, 0x80);
    OV2640_Write_Reg(0x7d, 0x80);
}

/**
  * @brief  Configures the OV2640 camera color effects.
  * @param  value1: Color effects value1
  * @param  value2: Color effects value2
  *         where value1 and value2 can be: 
  *         value1 = 0x40, value2 = 0xa6 for Antique,
  *         value1 = 0xa0, value2 = 0x40 for Bluish,
  *         value1 = 0x40, value2 = 0x40 for Greenish,
  *         value1 = 0x40, value2 = 0xc0 for Reddish,
  * @retval None
  */
void OV2640_ColorEffectsConfig(uint8_t value1, uint8_t value2)
{
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x18);
    OV2640_Write_Reg(0x7c, 0x05);
    OV2640_Write_Reg(0x7d, value1);
    OV2640_Write_Reg(0x7d, value2);
}

/**
  * @brief  Configures the OV2640 camera contrast.
  * @param  value1: Contrast value1
  * @param  value2: Contrast value2
  *         where value1 and value2 can be: 
  *         value1 = 0x28, value2 = 0x0c for Contrast +2,
  *         value1 = 0x24, value2 = 0x16 for Contrast +1,
  *         value1 = 0x20, value2 = 0x20 for Contrast 0,
  *         value1 = 0x1c, value2 = 0x2a for Contrast -1,
  *         value1 = 0x18, value2 = 0x34 for Contrast -2,
  * @retval None
  */
void OV2640_ContrastConfig(uint8_t value1, uint8_t value2)
{
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0x7c, 0x00);
    OV2640_Write_Reg(0x7d, 0x04);
    OV2640_Write_Reg(0x7c, 0x07);
    OV2640_Write_Reg(0x7d, 0x20);
    OV2640_Write_Reg(0x7d, value1);
    OV2640_Write_Reg(0x7d, value2);
    OV2640_Write_Reg(0x7d, 0x06);
}

// 测试序列: 彩条 
void OV2640_Test_Pattern(uint8_t mode)
{
	// enable
    OV2640_Write_Reg(0xff, 0x01);

    uint8_t com7 = OV2640_Read_Reg(0x12);  // 读取当前COM7值
    OV2640_Write_Reg(0x12, com7 | 0x02);   // color bar test pattern enable
    // OV2640_Write_Reg(0x42, 0x10);          // bit4-水平镜像；bit5-垂直镜像
    OV2640_Write_Reg(0xff, 0x00);
}

/**
  * @brief  OV2640 DSP 间接寄存器写入 (通过 0x7c/0x7d 端口)
  * @param  addr: DSP 间接寄存器地址
  * @param  data: DSP 间接寄存器数据
  * @retval None
  */
static void OV2640_DSP_WriteIndirect(uint8_t addr, uint8_t data)
{
    OV2640_Write_Reg(0xff, 0x00);  // 切到 DSP bank
    OV2640_Write_Reg(0x7c, addr);
    OV2640_Write_Reg(0x7d, data);
}

/**
  * @brief  配置 OV2640 锐度 (Edge Enhancement)
  *         OV2640 DSP 通过 0x7c/0x7d 访问:
  *         0x00 = Edge threshold, 0x01 = Edge factor
  * @param  threshold: 锐度阈值, 推荐 0x00 ~ 0x10 (值越小越灵敏)
  * @param  factor:   锐度系数, 推荐 0x20 ~ 0x60 (值越大边缘越清晰)
  * @retval None
  */
void OV2640_SharpnessConfig(uint8_t threshold, uint8_t factor)
{
    OV2640_DSP_WriteIndirect(0x00, threshold);  // Edge threshold
    OV2640_DSP_WriteIndirect(0x01, factor);     // Edge factor
}

/**
  * @brief  配置 OV2640 饱和度
  *         0x05 = Saturation(U), 0x06 = Saturation(V)
  * @param  u_sat: U 通道饱和度, 推荐 0x80 (默认) ~ 0xB0 (增强)
  * @param  v_sat: V 通道饱和度, 推荐 0x80 (默认) ~ 0xB0 (增强)
  * @retval None
  */
void OV2640_SaturationConfig(uint8_t u_sat, uint8_t v_sat)
{
    OV2640_DSP_WriteIndirect(0x05, u_sat);
    OV2640_DSP_WriteIndirect(0x06, v_sat);
}

/**
  * @brief  配置 OV2640 对比度
  *         0x07 = Contrast, 0x08 = Contrast center
  * @param  contrast: 对比度值, 推荐 0x18 ~ 0x30 (0x20 为默认)
  * @param  center:   对比度中心, 推荐 0x20
  * @retval None
  */
void OV2640_ContrastExConfig(uint8_t contrast, uint8_t center)
{
    OV2640_DSP_WriteIndirect(0x07, contrast);
    OV2640_DSP_WriteIndirect(0x08, center);
}

/**
  * @brief  配置 OV2640 AWB 白平衡增益
  *         0x02 = AWB Blue gain, 0x03 = AWB Red gain
  *         用于手动微调偏色
  * @param  blue_gain: 蓝色增益, 0x40 为默认, 值越大画面越偏蓝
  * @param  red_gain:  红色增益, 0x40 为默认, 值越大画面越偏红
  * @retval None
  */
void OV2640_AWB_GainConfig(uint8_t blue_gain, uint8_t red_gain)
{
    OV2640_DSP_WriteIndirect(0x02, blue_gain);
    OV2640_DSP_WriteIndirect(0x03, red_gain);
}

/**
  * @brief  应用默认图像优化参数
  *         增强色彩饱和度、锐度和对比度, 让画面更鲜明
  * @retval None
  */
void OV2640_DefaultImageTuning(void)
{
    /* 增强锐度 — 让边缘更清晰 */
    OV2640_SharpnessConfig(0x02, 0x3a);
    
    /* 增强饱和度 — 让色彩更鲜明 (默认0x80, 增到0xA0) */
    OV2640_SaturationConfig(0xA0, 0xA0);
    
    /* 轻微增强对比度 */
    OV2640_ContrastExConfig(0x24, 0x20);
    
    /* 保持 AWB 自动 (寄存器 0xc7 bit7=0 使能 AWB) */
    OV2640_Write_Reg(0xff, 0x00);
    OV2640_Write_Reg(0xc7, 0x00);
}

/* ============================================================
 * 以下是预设档位 + 自动轮播 + 寄存器 Dump
 * 原理: 所有调参都通过 OV2640 DSP 的 0x7c/0x7d 间接寄存器访问
 * 这些寄存器属于 DSP bank (0xFF=0x00)
 * ============================================================ */

/* DSP 间接寄存器地址表 (0x7c=addr, 0x7d=data)
 * 0x00 = Edge threshold      锐度阈值 (默认 0x00)
 * 0x01 = Edge factor         锐度系数 (默认 0x20)
 * 0x02 = AWB Blue gain       AWB 蓝色增益 (默认 0x40)
 * 0x03 = AWB Red gain        AWB 红色增益 (默认 0x40)
 * 0x04 = Brightness          亮度 (默认 0x20)
 * 0x05 = Saturation (U)      饱和度 U (默认 0x80)
 * 0x06 = Saturation (V)      饱和度 V (默认 0x80)
 * 0x07 = Contrast            对比度 (默认 0x20)
 * 0x08 = Contrast center     对比度中心 (默认 0x20)
 */

/* DSP 间接寄存器地址表 (0x7c=addr, 0x7d=data)
 * 0x00 = Edge threshold      锐度阈值 (默认 0x00)
 * 0x01 = Edge factor         锐度系数 (默认 0x20)
 * 0x04 = Brightness          亮度 (默认 0x20)
 * 0x05 = Saturation (U)      饱和度 U (默认 0x80)
 * 0x06 = Saturation (V)      饱和度 V (默认 0x80)
 * 0x07 = Contrast            对比度 (默认 0x20)
 * 0x08 = Contrast center     对比度中心 (默认 0x20)
 *
 * ⚠️ AWB 相关: 不要写 DSP 间接寄存器 0x02/0x03 !
 *    AWB 白平衡完全由 sensor 层算法自动计算 (寄存器 0xC7/0xC8/0xC9),
 *    DSP 间接寄存器 0x02/0x03 属于 DSP 处理链的另一层, 不是 AWB 算法的 gain,
 *    静态写值会导致色彩打架/色差严重.
 */

typedef struct {
    const char *name;                       /* 档位名 */
    uint8_t edge_th;                        /* 0x00 锐度阈值, 0=默认 */
    uint8_t edge_fac;                       /* 0x01 锐度系数, 0=默认 */
    uint8_t brightness;                      /* 0x04 亮度, 0=默认 */
    uint8_t sat_u;                          /* 0x05 饱和度U, 0=默认 */
    uint8_t sat_v;                          /* 0x06 饱和度V, 0=默认 */
    uint8_t contrast;                       /* 0x07 对比度, 0=默认 */
    uint8_t awb_manual;                      /* 0=AWB自动, 1=AWB手动(诊断用) */
    uint8_t awb_blue_fix;                   /* 手动AWB时的蓝gain (sensor 0xC8) */
    uint8_t awb_red_fix;                    /* 手动AWB时的红gain (sensor 0xC9) */
} ov2640_tune_preset_t;

/* ===== 7 个预设档位 =====
 * 设计原则: 每个档位只改 1~2 个维度, 方便你对比出哪个参数导致色差
 * 默认 baseline = edge_th 0x00, edge_fac 0x20, brightness 0x20,
 *               sat 0x80/0x80, contrast 0x20
 */
static const ov2640_tune_preset_t g_presets[] = {
    /* ---- 0: BASELINE ---- 基线, 什么都不动 ---- */
    {
        .name       = "0-BASELINE",
        .edge_th    = 0x00, .edge_fac = 0x20,
        .brightness = 0x20,
        .sat_u      = 0x80, .sat_v    = 0x80,
        .contrast   = 0x20,
        .awb_manual = 0,
    },
    /* ---- 1: EDGE+ ---- 只加强锐度, 看清晰度变化 ---- */
    {
        .name       = "1-EDGE_PLUS",
        .edge_th    = 0x01, .edge_fac = 0x45,   /* 强锐度 */
        .brightness = 0x20,
        .sat_u      = 0x80, .sat_v    = 0x80,
        .contrast   = 0x20,
        .awb_manual = 0,
    },
    /* ---- 2: SAT+ ---- 只加强饱和度, 看色彩鲜艳度变化 ---- */
    {
        .name       = "2-SAT_PLUS",
        .edge_th    = 0x00, .edge_fac = 0x20,
        .brightness = 0x20,
        .sat_u      = 0xB0, .sat_v    = 0xB0,   /* 强饱和 */
        .contrast   = 0x20,
        .awb_manual = 0,
    },
    /* ---- 3: CONTRAST+ ---- 只加强对比度 ---- */
    {
        .name       = "3-CONTRAST_PLUS",
        .edge_th    = 0x00, .edge_fac = 0x20,
        .brightness = 0x20,
        .sat_u      = 0x80, .sat_v    = 0x80,
        .contrast   = 0x30,                      /* 强对比 */
        .awb_manual = 0,
    },
    /* ---- 4: BRIGHT ---- 只加强亮度, 看过曝/欠曝 ---- */
    {
        .name       = "4-BRIGHT_PLUS",
        .edge_th    = 0x00, .edge_fac = 0x20,
        .brightness = 0x30,                      /* 亮 */
        .sat_u      = 0x80, .sat_v    = 0x80,
        .contrast   = 0x20,
        .awb_manual = 0,
    },
    /* ---- 5: VIVID_ALL ---- 综合: 锐+饱+对 一起加 ---- */
    {
        .name       = "5-VIVID_ALL",
        .edge_th    = 0x01, .edge_fac = 0x3C,
        .brightness = 0x22,
        .sat_u      = 0xA8, .sat_v    = 0xA8,
        .contrast   = 0x28,
        .awb_manual = 0,
    },
    /* ---- 6: DIAG_AWB_FIXED ---- AWB 关! 手动固定蓝/红 gain (诊断色差用) ---- */
    {
        .name       = "6-DIAG_AWB_FIXED",
        .edge_th    = 0x00, .edge_fac = 0x20,
        .brightness = 0x20,
        .sat_u      = 0x80, .sat_v    = 0x80,
        .contrast   = 0x20,
        .awb_manual   = 1,
        .awb_blue_fix = 0x08,  /* sensor 默认 */
        .awb_red_fix  = 0x80,
    },
};
#define NUM_PRESETS (sizeof(g_presets) / sizeof(g_presets[0]))

/**
  * @brief  应用一个预设调参档位
  * @param  idx: 0 ~ NUM_PRESETS-1
  * @retval 0=成功, 其他=失败
  */
int OV2640_ApplyPreset(int idx)
{
    if (idx < 0 || idx >= (int)NUM_PRESETS) return -1;
    const ov2640_tune_preset_t *p = &g_presets[idx];

    /* === 第一步: DSP间接寄存器 — 锐度/亮度/饱和度/对比度 === */
    OV2640_Write_Reg(0xff, 0x00);  /* 切 DSP bank */

    OV2640_Write_Reg(0x7c, 0x00); OV2640_Write_Reg(0x7d, p->edge_th);
    OV2640_Write_Reg(0x7c, 0x01); OV2640_Write_Reg(0x7d, p->edge_fac);
    /* ⚠️ 不写 0x7C=0x02/0x03 (AWB gain), 留给 sensor AWB 算法 */
    OV2640_Write_Reg(0x7c, 0x04); OV2640_Write_Reg(0x7d, p->brightness);
    OV2640_Write_Reg(0x7c, 0x05); OV2640_Write_Reg(0x7d, p->sat_u);
    OV2640_Write_Reg(0x7c, 0x06); OV2640_Write_Reg(0x7d, p->sat_v);
    OV2640_Write_Reg(0x7c, 0x07); OV2640_Write_Reg(0x7d, p->contrast);
    OV2640_Write_Reg(0x7c, 0x08); OV2640_Write_Reg(0x7d, 0x20);   /* 对比度中心保持默认 */

    /* === 第二步: AWB 模式 === */
    if (p->awb_manual) {
        /* AWB OFF — 手动写 gain 到 sensor 的 0xC8/0xC9 */
        OV2640_Write_Reg(0xff, 0x00);
        OV2640_Write_Reg(0xc7, 0x80);                    /* bit7=1 关 AWB */
        OV2640_Write_Reg(0xc8, p->awb_blue_fix);         /* 手动蓝 gain */
        OV2640_Write_Reg(0xc9, p->awb_red_fix);          /* 手动红 gain */
        printf("  [AWB MANUAL] blue=0x%02X red=0x%02X\n", p->awb_blue_fix, p->awb_red_fix);
    } else {
        /* AWB ON — 让 sensor 算法自己算 gain */
        OV2640_Write_Reg(0xff, 0x00);
        uint8_t c7 = OV2640_Read_Reg(0xc7);
        OV2640_Write_Reg(0xc7, c7 & ~0x80);              /* bit7=0 开 AWB */
        printf("  [AWB AUTO]\n");
    }

    /* 等 AWB/AEC 稳定 */
    delay_1ms(150);

    return 0;
}

/**
  * @brief  打印当前所有关键 OV2640 寄存器 + DSP 间接寄存器读回值
  *         切 bank 前先保存, 打印完恢复
  */
void OV2640_PrintAllRegs(void)
{
    uint8_t tmp;
    printf("\n========== OV2640 FULL REG DUMP ==========\n");

    /* === Bank 1: Sensor (0xFF=0x01) === */
    OV2640_Write_Reg(0xff, 0x01);
    printf("[Sensor Bank (0xFF=0x01)]\n");
    printf("  GAIN   (0x00) = 0x%02x  AGC gain\n", OV2640_Read_Reg(0x00));
    printf("  COM1   (0x03) = 0x%02x  Vref start/end low bits\n", OV2640_Read_Reg(0x03));
    printf("  COM7   (0x12) = 0x%02x  bit[6:4]=res  bit1=colorbar\n", OV2640_Read_Reg(0x12));
    printf("  COM8   (0x13) = 0x%02x  bit[7]=AEC  bit[6]=AGC\n", OV2640_Read_Reg(0x13));
    printf("  COM9   (0x14) = 0x%02x  AGC max\n", OV2640_Read_Reg(0x14));
    printf("  CLKRC  (0x11) = 0x%02x  bit7=pll  bit5=div\n", OV2640_Read_Reg(0x11));
    printf("  HREFST (0x17) = 0x%02x  H start high\n", OV2640_Read_Reg(0x17));
    printf("  HREFEN (0x18) = 0x%02x  H end high\n", OV2640_Read_Reg(0x18));
    printf("  VSTART (0x19) = 0x%02x  V start high\n", OV2640_Read_Reg(0x19));
    printf("  VEND   (0x1A) = 0x%02x  V end high\n", OV2640_Read_Reg(0x1A));
    printf("  HREF   (0x32) = 0x%02x  Href low bits\n", OV2640_Read_Reg(0x32));
    printf("  AEW    (0x24) = 0x%02x  AEC window upper\n", OV2640_Read_Reg(0x24));
    printf("  AEB    (0x25) = 0x%02x  AEC window lower\n", OV2640_Read_Reg(0x25));

    /* AWB 相关寄存器 */
    tmp = OV2640_Read_Reg(0x33);
    printf("  REG33  (0x33) = 0x%02x  AWB accumulator\n", tmp);
    printf("  REG3B  (0x3B) = 0x%02x  AWB output\n", OV2640_Read_Reg(0x3B));
    printf("  REG3D  (0x3D) = 0x%02x  AWB result\n", OV2640_Read_Reg(0x3D));
    printf("  REG3E  (0x3E) = 0x%02x  AWB G limit\n", OV2640_Read_Reg(0x3E));
    printf("  REG3F  (0x3F) = 0x%02x  AWB R limit\n", OV2640_Read_Reg(0x3F));

    /* === Bank 0: DSP (0xFF=0x00) === */
    OV2640_Write_Reg(0xff, 0x00);
    printf("\n[DSP Bank (0xFF=0x00)]\n");
    printf("  dsp_RST (0xE0)= 0x%02x\n", OV2640_Read_Reg(0xE0));
    printf("  c7 AWB  (0xC7)= 0x%02x  bit7=0:AWB_ON  bit7=1:AWB_OFF\n", OV2640_Read_Reg(0xC7));
    printf("  c8 AWBG (0xC8)= 0x%02x  AWB blue gain\n", OV2640_Read_Reg(0xC8));
    printf("  c9 AWGR (0xC9)= 0x%02x  AWB red gain\n", OV2640_Read_Reg(0xC9));
    printf("  d3 PCLK (0xD3)= 0x%02x  bit[3:0]:pclk_div\n", OV2640_Read_Reg(0xD3));
    printf("  da MODE (0xDA)= 0x%02x  bit3=RGB565  bit4=JPEG\n", OV2640_Read_Reg(0xDA));
    printf("  c2 RGBEN(0xC2)= 0x%02x  bit3=YUV  bit2=RGB\n", OV2640_Read_Reg(0xC2));
    printf("  50 DIV  (0x50)= 0x%02x  H/V divider\n", OV2640_Read_Reg(0x50));
    printf("  51 HSIZE(0x51)= 0x%02x  DSP H crop (px/4)\n", OV2640_Read_Reg(0x51));
    printf("  52 VSIZE(0x52)= 0x%02x  DSP V crop (px/4)\n", OV2640_Read_Reg(0x52));
    printf("  55 HSIGH(0x55)= 0x%02x  H/V size high bits\n", OV2640_Read_Reg(0x55));
    printf("  5a OUTW (0x5A)= 0x%02x  DSP OUT width/4 = %u px\n",
           OV2640_Read_Reg(0x5A), OV2640_Read_Reg(0x5A)*4);
    printf("  5b OUTH (0x5B)= 0x%02x  DSP OUT height/4 = %u px\n",
           OV2640_Read_Reg(0x5B), OV2640_Read_Reg(0x5B)*4);

    /* === DSP 间接寄存器读回 (先写 0x7c=addr, 再读 0x7d) === */
    printf("\n[DSP Indirect Registers (via 0x7C/0x7D)]\n");
    const uint8_t indirect_addrs[] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
    const char   *indirect_names[] = {
        "Edge th ", "Edge fac", "AWB blue", "AWB red ",
        "Bright  ", "Sat U   ", "Sat V   ", "Contrast", "Ctr cen "
    };
    for (int i = 0; i < 9; i++) {
        OV2640_Write_Reg(0x7C, indirect_addrs[i]);
        uint8_t val = OV2640_Read_Reg(0x7D);
        printf("  DSP[%02X] %s = 0x%02x\n", indirect_addrs[i], indirect_names[i], val);
    }

    /* AWB 状态: 读 DSP accumulator 寄存器 0x33 */
    printf("\n[AWB Status]\n");
    printf("  AWB accum (0x33, bank1) = 0x%02x\n", OV2640_Read_Reg(0x33));
    printf("  AWB out   (0x3B, bank1) = 0x%02x\n", OV2640_Read_Reg(0x3B));

    printf("==========================================\n\n");
}

/**
  * @brief  打印所有可选预设档位及其参数
  */
void OV2640_PrintPresetList(void)
{
    printf("\n===== OV2640 Tune Preset List (共 %d 个, 每 5 秒自动切一档) =====\n", (int)NUM_PRESETS);
    printf("Note: AWB 色彩平衡全部交给 sensor AWB 算法自动计算, 预设只调 DSP 参数\n\n");
    printf("idx name              edge_th/fac bright satU/V  contrast  AWB\n");
    printf("--- -----------------  ----------- ------ ------- --------  -----\n");
    for (int i = 0; i < (int)NUM_PRESETS; i++) {
        const ov2640_tune_preset_t *p = &g_presets[i];
        printf("%3d %-18s  %02X/%02X      %02X    %02X/%02X   %02X      %s\n",
               i, p->name, p->edge_th, p->edge_fac,
               p->brightness, p->sat_u, p->sat_v, p->contrast,
               p->awb_manual ? "MANUAL!" : "AUTO");
    }
    printf("----------------------------------------------------------------\n\n");
}

/**
  * @brief  获取预设档位总数
  */
int OV2640_GetNumPresets(void) { return (int)NUM_PRESETS; }

