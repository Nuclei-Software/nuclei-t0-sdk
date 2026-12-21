#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "g2d_algo.h"

/* the color format of the foreground image */
#define FORE_SRC_FORM       G2D_FPCTL_FPF_RGB565
#define DES_BUFFER          G2D_RGB565_OUT_BUFFER

#define G2D_LUT_BUF_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x600)
#define G2D_IN_BUF_ACC_ADDR_BASE            (0xf88000000 + 65536 - 0x200)
#define G2D_OUT_BUF_ACC_ADDR_BASE           (0xf88000000 + 65536 - 0x100)

static void memory_init(uint8_t *buf, uint32_t len)
{
    for (int i = 0; i<len; i++) {
        REG8(CAL_ADDR(G2D_IN_BUF_ACC_ADDR_BASE + i)) = buf[i];
    }
}

void main(void)
{
    #ifdef MISC_HAS_G2D0_HAS_CLK
    g2d0_clk_en(ENABLE);
    #endif

    #ifdef MISC_HAS_G2D0_RST
    g2d0_set_rst(DISABLE);
    g2d0_set_rst(ENABLE);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif

    G2D_HandleTypeDef hg2d = {0};
    G2D_CLUTCfgTypeDef g2dClut = {0};
    G2D_LayerCfgTypeDef g2dLayerCfg = {0};
    uint32_t fore_src_mode = FORE_SRC_FORM;
    uint8_t src_buffer_8[G2D_BUFFER] = {0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,
                                    0x12, 0x23, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x87, 0x65, 0x43, 0x21, 0x12, 0x23, 0x56, 0x78,};

    uint8_t dst_buffer_8[G2D_BUFFER] = {0};
    uint8_t state0 = 1;

    memory_init(src_buffer_8, G2D_BUFFER);

    /* initial parameters configure */
    hg2d.Instance = G2D0;
    /* Memory-to memory mode of pixel format conversion */
    hg2d.Init.Mode = G2D_CTL_PFCM_M2M;
    /* define the color format of the output image: default is ARGB8888 */
    hg2d.Init.ColorMode = G2D_DPCTL_DPF_ARGB8888;
    /* Line offset used for the output: default is none offset */
    hg2d.Init.OutputOffset = 0;

    /* make sure not trigger configure or clut access err, need to not enable G2D, or wait foreground, background CLUT automatic loading completely */
    while(__HAL_G2D_GET_IT_SOURCE(&hg2d, G2D_CTL_TEN_ENABLE) || (hg2d.Instance->FPCTL & G2D_FPCTL_FLLEN) || (hg2d.Instance->BPCTL & G2D_BPCTL_BLLEN)) {}
#ifndef CFG_SIMULATION
    printf("G2D transfer start!\r\n");
#endif

    /* Transfer error interrupt enable */
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_TAEIE_ENABLE); 
    /* Config error interrupt enable */ 
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_WCFIE_ENABLE);
    /* CLUT access error interrupt enable */
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LACIE_ENABLE);
    /* CLUT transfer complete interrupt enable */
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_LLFIE_ENABLE);
    /* Transfer complete interrupt enable */
    __HAL_G2D_ENABLE_IT(&hg2d, G2D_CTL_FTFIE_ENABLE);

    /* initial g2d */
    g2d_init(&hg2d);

    /* G2D layer0 configure */
    /* define a fixed alpha channel value: default is 0 */ 
    hg2d.LayerCfg[G2D_FORE].InputAlpha = G2D_FPCTL_FPDAV(0);
    /* select the alpha channel value to be used for the foreground image: default is no modify */
    hg2d.LayerCfg[G2D_FORE].AlphaMode = G2D_FPCTL_FAVCA_NO_MODIF_ALPHA;
    /* Line offset */
    hg2d.LayerCfg[G2D_FORE].InputOffset = 0;
    /* define the color format of the foreground image*/
    hg2d.LayerCfg[G2D_FORE].InputColorMode = fore_src_mode;
    g2d_config_layer(&hg2d, G2D_FORE);

    /* set line mark to generate Transfer Watermark interrupt if enabled */
    g2d_set_line_mark(&hg2d, 3);

    /* start G2D transfer */
    g2d_start(&hg2d, (uint64_t)(CAL_ADDR(G2D_IN_BUF_ACC_ADDR_BASE)), (uint64_t)(CAL_ADDR(G2D_OUT_BUF_ACC_ADDR_BASE)), G2D_WIDTH, G2D_HEIGHT);

    /* wait transfer completely */
    while(__HAL_G2D_GET_FLAG(&hg2d, G2D_INTF_FTFIF) == RESET) {}
#ifndef CFG_SIMULATION
    printf("G2D Transfer Complete!\r\n");
#endif

    /* clear interrupt flg */
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_TLMIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);
    __HAL_G2D_CLEAR_FLAG(&hg2d, G2D_INTC_FTFIFC);

    /* compare the data to verify whether the M2M mode runs normally or not */
    for (int i = 0;i < DES_BUFFER;i++) {
        if(((uint8_t*)(CAL_ADDR(G2D_IN_BUF_ACC_ADDR_BASE)))[i] != ((uint8_t*)(CAL_ADDR(G2D_OUT_BUF_ACC_ADDR_BASE)))[i]) {
            state0 = 0;
            break;
        }
    }

    if (state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while(1);
}
