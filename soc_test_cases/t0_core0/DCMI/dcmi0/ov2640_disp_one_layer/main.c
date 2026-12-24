#include <stdio.h>
#include "dcmi.h"
#include "disp.h"
#include "ov2640.h"
#include "config.h"

volatile uint32_t lcd_data_addr = 0;
void iomux_config(void)
{
    /* DISP */
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 95,       95,       2,       0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 94,       94,       2,       0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 97,       97,       2,       0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 96,       96,       2,       0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, 105,     105,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 104,     104,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 103,     103,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 102,     102,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 101,     101,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 100,     100,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 99,     99,     2,     0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, 98,     98,     2 ,     0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN2_IOF_OVAL,   DISP0_DISP_GREEN2_PAD_SEL,   DISP0_DISP_GREEN2_HS_SEL,   0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN3_IOF_OVAL,   DISP0_DISP_GREEN3_PAD_SEL,   DISP0_DISP_GREEN3_HS_SEL,   0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN4_IOF_OVAL,   DISP0_DISP_GREEN4_PAD_SEL,   DISP0_DISP_GREEN4_HS_SEL,   0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN5_IOF_OVAL,   DISP0_DISP_GREEN5_PAD_SEL,   DISP0_DISP_GREEN5_HS_SEL,   0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN6_IOF_OVAL,   DISP0_DISP_GREEN6_PAD_SEL,   DISP0_DISP_GREEN6_HS_SEL,   0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_GREEN7_IOF_OVAL,   DISP0_DISP_GREEN7_PAD_SEL,   DISP0_DISP_GREEN7_HS_SEL,   0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE0_IOF_OVAL,    DISP0_DISP_BLUE0_PAD_SEL,    DISP0_DISP_BLUE0_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE1_IOF_OVAL,    DISP0_DISP_BLUE1_PAD_SEL,    DISP0_DISP_BLUE1_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE2_IOF_OVAL,    DISP0_DISP_BLUE2_PAD_SEL,    DISP0_DISP_BLUE2_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE3_IOF_OVAL,    DISP0_DISP_BLUE3_PAD_SEL,    DISP0_DISP_BLUE3_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE4_IOF_OVAL,    DISP0_DISP_BLUE4_PAD_SEL,    DISP0_DISP_BLUE4_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE5_IOF_OVAL,    DISP0_DISP_BLUE5_PAD_SEL,    DISP0_DISP_BLUE5_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE6_IOF_OVAL,    DISP0_DISP_BLUE6_PAD_SEL,    DISP0_DISP_BLUE6_HS_SEL,    0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, DISP0_DISP_BLUE7_IOF_OVAL,    DISP0_DISP_BLUE7_PAD_SEL,    DISP0_DISP_BLUE7_HS_SEL,    0, 0);

    /* DCMI */
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_VS_IOF_IVAL, DCMI0_DCMI_VS_PAD_SEL, DCMI0_DCMI_VS_HS_SEL, 0, 0);
    
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_HS_IOF_IVAL, DCMI0_DCMI_HS_PAD_SEL, DCMI0_DCMI_HS_HS_SEL, 0, 0);
    
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX_CLK_IOF_IVAL, DCMI0_DCMI_PIX_CLK_PAD_SEL, DCMI0_DCMI_PIX_CLK_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX8_IOF_IVAL, DCMI0_DCMI_PIX8_PAD_SEL, DCMI0_DCMI_PIX0_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX9_IOF_IVAL, DCMI0_DCMI_PIX9_PAD_SEL, DCMI0_DCMI_PIX1_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX10_IOF_IVAL, DCMI0_DCMI_PIX10_PAD_SEL, DCMI0_DCMI_PIX2_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX11_IOF_IVAL, DCMI0_DCMI_PIX11_PAD_SEL, DCMI0_DCMI_PIX3_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX12_IOF_IVAL, DCMI0_DCMI_PIX12_PAD_SEL, DCMI0_DCMI_PIX4_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX13_IOF_IVAL, DCMI0_DCMI_PIX13_PAD_SEL, DCMI0_DCMI_PIX5_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX14_IOF_IVAL, DCMI0_DCMI_PIX14_PAD_SEL, DCMI0_DCMI_PIX6_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, DCMI0_DCMI_PIX15_IOF_IVAL, DCMI0_DCMI_PIX15_PAD_SEL, DCMI0_DCMI_PIX7_HS_SEL, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, DCMI0_DCMI_CAMCLK_IOF_OVAL, DCMI0_DCMI_CAMCLK_PAD_SEL, DCMI0_DCMI_CAMCLK_HS_SEL, 0, 0);
    iomux_set_io_pull(IOMUX_BASE, DCMI0_DCMI_CAMCLK_PAD_SEL, IOMUX_PULL_UP);

    /* OV2640 */
    // RST
    LGPIO0->PAD_GRP0_POUT_MASK = 0x00100000;
    iomux_ls_iof_oval_cfg(IOMUX_BASE, LGPIO0_IO_PORT_PINS_20_IOF_OVAL, 120 , LGPIO0_IO_PORT_PINS_20_HS_SEL, 0, 0);
    // i2c2
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SCL_IOF_IVAL, 64, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SCL_IOF_OVAL, 64, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SDA_IOF_IVAL, 75, I2C2_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SDA_IOF_OVAL, 75, I2C2_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 64, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 75, I2C2_SDA_HS_SEL, 0, 0);
    iomux_set_io_pull(IOMUX_BASE, 64, IOMUX_PULL_UP);
    iomux_set_io_pull(IOMUX_BASE, 75, IOMUX_PULL_UP);
}

void gpio_config(void)
{
    /* ov2640 */
    lgpio_mode(LGPIO0, LGPIO_PinSource20, PP);
}

void DISP_IRQHandler(void) 
{
    if (__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_LIF) == DISP_ISR_LIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CLIF);
        __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
    } else if (__HAL_DISP_GET_IT_SOURCE(&DISP_Handler,DISP_ISR_RRIF) == DISP_ISR_RRIF) {
        __HAL_DISP_CLEAR_FLAG(&DISP_Handler,DISP_ICR_CRRIF);
    }
}

void DCMI_IRQHandler(void)
{ 
    uint32_t start_index = 0;
    uint32_t end_index = 0;
    // Vs synchronization interrupt means trransfer completely
    if (dcmi_get_it_status(&DCMI_Handler, DCMI_INTF_VSMF) == SET) {
        dcmi_clear_it_status(&DCMI_Handler, DCMI_INTC_VSFC);
        if (__HAL_DCMI_GET_FLAG(&DCMI_Handler, DCMI_STAT_RGB565ABEF)) {
            disp_layer0_cfb_addr_config(&DISP_Handler, (uint64_t)DCMI_OUTPUT_FRM_SIZE_IN_BYTE);
            if (!(DISP_Handler.Instance->GCR & DISP_GCR_LTDCEN_ENABLE)) {
                /* 第一帧：DISP 还没 enable，IMR 立即生效 + enable（IMR 只能在 enable 前用） */
                __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
                __HAL_DISP_ENABLE(&DISP_Handler);
            } else {
                /* 后续帧：置 VBR，硬件自动在垂直消隐期完成 reload */
                __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
            }
        } else {
            /* A channel start G2D transfer */
            disp_layer0_cfb_addr_config(&DISP_Handler, (uint64_t)0);
            if (!(DISP_Handler.Instance->GCR & DISP_GCR_LTDCEN_ENABLE)) {
                /* 第一帧：DISP 还没 enable，IMR 立即生效 + enable（IMR 只能在 enable 前用） */
                __HAL_DISP_RELOAD_IM_CONFIG(&DISP_Handler);
                __HAL_DISP_ENABLE(&DISP_Handler);
            } else {
                /* 后续帧：置 VBR，硬件自动在垂直消隐期完成 reload */
                __HAL_DISP_RELOAD_VB_CONFIG(&DISP_Handler);
            }
        }
    } else if (dcmi_get_it_status(&DCMI_Handler, DCMI_INTF_OVRMF) == SET) {
        dcmi_clear_it_status(&DCMI_Handler, DCMI_INTC_OVRFC);
        debug("FIFO overflow int \r\n");
    } else if (dcmi_get_it_status(&DCMI_Handler, DCMI_INTF_EFMF) == SET) {
        dcmi_clear_it_status(&DCMI_Handler, DCMI_INTC_EFFC);
    }
}

extern void lpddr4_init(void);
int main(void)
{
    lpddr4_init();
    
    #ifdef MISC_HAS_DCMI0_HAS_CLK
    dcmi0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_DCMI0_RST
    dcmi0_set_rst(DISABLE);
    dcmi0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_DCMI0_INTF_CLK_DIV
    dcmi0_intf_clk_div(1);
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

    #ifdef MISC_HAS_I2C2_HAS_CLK
    i2c2_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C2_RST
    i2c2_set_rst(DISABLE);
    i2c2_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_IOMUX_HAS_CLK
    iomux_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_IOMUX_RST
    iomux_set_rst(DISABLE);
    iomux_set_rst(ENABLE);
    #endif

    #ifdef MISC_HAS_LGPIO0_HAS_CLK
    lgpio0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_LGPIO0_RST
    lgpio0_set_rst(DISABLE);
    lgpio0_set_rst(ENABLE);
    #endif

    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    disp_pixel_clk_s_mux_sel(DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK);
    dcmi_pixel_clk_s_mux_sel(DISP_PIXEL_CLK_S_MUX_SEL_SYS_PLL_CLK);
    
    int32_t retVal = 0;

    DCMI0->CTL &= ~DCMI_CTL_DCMIEN_ENABLE;
    retVal = ECLIC_Register_IRQ(DCMI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                ECLIC_LEVEL_TRIGGER, 1, 1,
                                DCMI_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        return -1;
    }

    retVal = ECLIC_Register_IRQ(DISP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                ECLIC_LEVEL_TRIGGER, 1, 1,
                                DISP_IRQHandler);
    if (retVal == -1) {
        simulation_fail();
        while (1);
    }

    iomux_config();
    gpio_config();
    
    LCD_Init(ONE_LAYER);
    disp_program_line_event(&DISP_Handler, HEIGHT);

    // RGB565 in
    dcmi_config(DCMI_CTL_TO565888_ENABLE, DCMI_CTL_FMT565_GBRG, DCMI_OUTPUT_FRM_SLT, DCMI_CTL_OFMT_RGB);
    if (ov2640_config(OV2640_IN_OUY_MODE_SLT)) {
        printf("ov2640_config failed!\r\n");
        return -1;
    }
    
    delay_1ms(1000);
    /* start transfer */
    __HAL_DCMI_CAPTURE_ON(&DCMI_Handler);
    __HAL_DCMI_ENABLE(&DCMI_Handler);
    
    __enable_irq();
    while(1) {

    }
}
