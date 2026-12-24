
#include "dcmi.h"
#include "config.h"


DCMI_HandleTypeDef  DCMI_Handler = {0};

void dcmi_config(uint8_t inputMode, uint32_t inputFrame, uint8_t outChannel, uint32_t outputFrame)
{   
    DCMI_Handler.Instance = DCMI0;	
    DCMI_Handler.Instance->CAMDIV = 6;
    DCMI_Handler.Init.SynchroMode = DCMI_CTL_ESM_DISABLE;   
    DCMI_Handler.Init.PCKPolarity = DCMI_CTL_CKS_RISING_EDGE_ACTIVE;   
    DCMI_Handler.Init.CaptureRate = DCMI_CTL_FR_ALL_FRAME;   
    DCMI_Handler.Init.VSPolarity = DCMI_CTL_VPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.HSPolarity = DCMI_CTL_HPS_ACTIVE_HIGH;    
    DCMI_Handler.Init.ExtendedDataMode = DCMI_CTL_DCMIF_CAP_8BITS;
    DCMI_Handler.Init.InputMode = inputMode;
    DCMI_Handler.Init.InputFmt = inputFrame;    
    DCMI_Handler.Init.OutputFmt = outputFrame;

    if (outChannel == DCMI_GET_RGB565_FRM) {
        DCMI_Handler.OutCrl.RGB565EN = DCMI_OUT_CTL_RGB565EN_ENABLE;
        DCMI_Handler.OutCrl.RGB565ABEN = DCMI_OUT_CTL_RGB565ABEN_ENABLE;   
        DCMI_Handler.OutLowAddr.RGB565LowAAddr = (uint32_t)(0);
        DCMI_Handler.OutLowAddr.RGB565LowBAddr = (uint32_t)(DCMI_OUTPUT_FRM_SIZE_IN_BYTE);
        DCMI_Handler.OutHighAddr.RGB565HighAAddr = 0;
        DCMI_Handler.OutHighAddr.RGB565HighBAddr = 0;
        debug("DCMI RGB565 Double-Channel Output!\r\n");
    } else if (outChannel == DCMI_GET_ARGB8888_FRM) {
        DCMI_Handler.OutCrl.RGB888EN = DCMI_OUT_CTL_RGB888EN_ENABLE;
        DCMI_Handler.OutCrl.RGB888ABEN = DCMI_OUT_CTL_RGB888ABEN_ENABLE;   
        DCMI_Handler.OutLowAddr.ARGBLowAAddr = (uint32_t)(0);
        DCMI_Handler.OutLowAddr.ARGBLowBAddr = (uint32_t)(DCMI_ARGB888_IN_SIZE);
        DCMI_Handler.OutHighAddr.ARGBHighAAddr = 0;
        DCMI_Handler.OutHighAddr.ARGBHighBAddr = 0;
        debug("DCMI ARGB8888 Double-Channel Output!\r\n");
    } else if (outChannel == DCMI_GET_JPEG_FRM) {
        DCMI_Handler.OutCrl.JpgEN = DCMI_OUT_CTL_JEGEN_ENABLE;
        DCMI_Handler.OutCrl.JpgABEN = DCMI_OUT_CTL_JEGABEN_ENABLE;   
        DCMI_Handler.OutLowAddr.JpgLowAAddr = (uint32_t)(0);
        DCMI_Handler.OutLowAddr.JpgLowBAddr = (uint32_t)(DCMI_RGB565_IN_SIZE);
        DCMI_Handler.OutHighAddr.JpgHighAAddr = 0;
        DCMI_Handler.OutHighAddr.JpgHighBAddr = 0;
        debug("DCMI JPEG Double-Channel Output!\r\n");
    } else if (outChannel == DCMI_GET_RAW_FRM) {
        DCMI_Handler.OutCrl.RawEN = DCMI_OUT_CTL_RAWEN_ENABLE;
        DCMI_Handler.OutCrl.RawABEN = DCMI_OUT_CTL_RAWABEN_ENABLE;   
        DCMI_Handler.OutLowAddr.RawLowAAddr = (uint32_t)(0);
        DCMI_Handler.OutLowAddr.RawLowBAddr = (uint32_t)(DCMI_RGB565_IN_SIZE);
        DCMI_Handler.OutHighAddr.RawHighAAddr = 0;
        DCMI_Handler.OutHighAddr.RawHighBAddr = 0;
        debug("DCMI RAW Double-Channel Output!\r\n");
    } else {
        printf("outChannel: %d\r\n", outChannel);
    }
    dcmi_init(&DCMI_Handler);
    dcmi_xclk_config(&DCMI_Handler, ENABLE);  // Camera clk output enable
    dcmi_it_config(&DCMI_Handler, DCMI_INTEN_VSIE | DCMI_INTEN_OVRIE, ENABLE);

    if (inputMode == DCMI_CTL_TO565888_ENABLE) {
        debug("DCMI RGB in!\r\n");
        if (inputFrame == DCMI_CTL_FMT565_GBRG) {
            debug("DCMI GBRG sequence!\r\n");
        } else if (inputFrame == DCMI_CTL_FMT565_RGGB) {
            debug("DCMI RGGB sequence!\r\n");
        } else {
            debug("DCMI BGGR sequence!\r\n");
        }
    } else if (inputMode == DCMI_CTL_TO422888_ENABLE) {
        debug("DCMI YUV in!\r\n");
        if (inputFrame == DCMI_CTL_FMT422_YUYV) {
            debug("DCMI YUYV sequence!\r\n");
        } else if (inputFrame == DCMI_CTL_FMT422_YVYU) {
            debug("DCMI YVYU sequence!\r\n");
        } else if (inputFrame == DCMI_CTL_FMT422_UYVY) {
            debug("DCMI UYVY sequence!\r\n");
        } else {
            debug("DCMI VYUY sequence!\r\n");
        }
    } else if (inputMode == DCMI_CTL_JM_ENABLE) {
        debug("DCMI JPEG in!\r\n");
    } else if (inputMode == DCMI_CTL_RAWM_ENABLE) {
        debug("DCMI RAW in!\r\n");
    }

    if ((outChannel != DCMI_GET_JPEG_FRM) && (outChannel != DCMI_GET_RAW_FRM)) {
        if (outputFrame == DCMI_CTL_OFMT_RGB) {
            debug("DCMI RGB output!\r\n");
        } else {
            debug("DCMI BGR output!\r\n");
        }
    }
    debug("DCMI0->CTL: %x\r\n", DCMI0->CTL);
}

