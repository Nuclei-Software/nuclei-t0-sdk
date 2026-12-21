/**
 * @file main.c
 * @brief CAPC0 keystroketest_big test case
 */

#include <stdio.h>
#include <string.h>
#include "t0_sdk_hal.h"

/** Accumulated sequence value updated by the CAPC interrupt handler. */
uint16_t g_capc_order = 0;

/**
 * @brief Configure IOMUX pin function for CAPC0
 */
void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE, CAPC0_CH4_IOF_IVAL, 151, CAPC0_CH0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 151, 0, 0, 0);
}


/**
 * @brief Handle CAPC0 keystroke interrupt
 */
void CAPC0_IRQHandler(void)
{
    if ((capc_get_flag(CAPC0, CAPC_CH4_ISR_ABSTF0, CAPC_CH4) == SET) & (g_capc_order == 0)) {
        capc_clear_int_status(CAPC0, CAPC_CH4_ICR_ABSTFCR0, CAPC_CH4);
        g_capc_order = g_capc_order + 1;
        printf("000\r\n");
    }
    if ((capc_get_flag(CAPC0, CAPC_CH4_ISR_ABSTF1, CAPC_CH4) == SET) & (g_capc_order == 1)) {
        capc_clear_int_status(CAPC0, CAPC_CH4_ICR_ABSTFCR1, CAPC_CH4);
        g_capc_order = g_capc_order + 2;
        printf("111\r\n");
    }
    if ((capc_get_flag(CAPC0, CAPC_CH4_ISR_ABSTF2, CAPC_CH4) == SET) & (g_capc_order == 3)) {
        capc_clear_int_status(CAPC0, CAPC_CH4_ICR_ABSTFCR2, CAPC_CH4);
        g_capc_order = g_capc_order + 3;
        printf("222\r\n");
    }
    if ((capc_get_flag(CAPC0, CAPC_CH4_ISR_ABSTF3, CAPC_CH4) == SET) & (g_capc_order == 6)) {
        capc_clear_int_status(CAPC0, CAPC_CH4_ICR_ABSTFCR3, CAPC_CH4);
        g_capc_order = g_capc_order + 4;
        g_capc_order = 0;
        printf("333\r\n");
    }
}


/**
 * @brief Run the CAPC0 keystroketest_big test case
 */
void main(void)
{
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
#ifdef MISC_HAS_CAPC0_HAS_CLK
    capc0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_CAPC0_RST
    capc0_set_rst(DISABLE);
    capc0_set_rst(ENABLE);
#endif
#ifdef MISC_HAS_DFSDM0_INTF_CLK_DIV
    capc0_intf_clk_div(1);
#endif
    iomux_config();

    /* Enable global interrupts. */
    __enable_irq();

    uint32_t hart_id = __RV_CSR_READ(CSR_MHARTID);
    if (hart_id == 0) {
        ECLIC_Register_IRQ(CAPC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 3, 3, CAPC0_IRQHandler);

        capc_init_t channel_config = {0};
        capc_cfg_t sample_config = {0};
        channel_config.ABS_CNT0 = CAPC_CH4_ABS_CNT0_THRD(15000);
        channel_config.ABS_CNT1 = CAPC_CH4_ABS_CNT1_THRD(22000);
        channel_config.ABS_CNT2 = CAPC_CH4_ABS_CNT2_THRD(29000);
        channel_config.ABS_CNT3 = CAPC_CH4_ABS_CNT3_THRD(32000);
        channel_config.REL_CNT0 = CAPC_CH4_REL_CNT0_THRD(0);
        channel_config.REL_CNT1 = CAPC_CH4_REL_CNT0_THRD(0);
        channel_config.REL_CNT2 = CAPC_CH4_REL_CNT0_THRD(0);
        channel_config.REL_CNT3 = CAPC_CH4_REL_CNT0_THRD(0);
        channel_config.ABS_DCNT0 = CAPC_CH4_ABS_DCNT0_THRD(0);
        channel_config.ABS_DCNT1 = CAPC_CH4_ABS_DCNT0_THRD(0);
        channel_config.ABS_DCNT2 = CAPC_CH4_ABS_DCNT0_THRD(0);
        channel_config.ABS_DCNT3 = CAPC_CH4_ABS_DCNT0_THRD(0);
        capc_init(CAPC0, &channel_config, CAPC_CH4);

        sample_config.SW = CAPC_CH4_SMP_CFG_SW(256);
        sample_config.MWN = CAPC_CH4_SMP_CFG_MWN(0);
        sample_config.REFSEL = CAPC_CH4_SMP_CFG_REFSEL_VAL(1);
        sample_config.GAIN = CAPC_CH4_FLT_CFG_GAIN(0);
        sample_config.SHIFT = CAPC_CH4_FLT_CFG_SHIFT(0);
        sample_config.BYP = CAPC_CH4_FLT_CFG_BYP_VAL(1);
        capc_config(CAPC0, &sample_config, CAPC_CH4);

        capc_int_config(CAPC0, CAPC_CH4_IE_ABSTIE0 | CAPC_CH4_IE_ABSTIE1 | CAPC_CH4_IE_ABSTIE2 | CAPC_CH4_IE_ABSTIE3,
                      ENABLE, CAPC_CH4);
        capc_enable(CAPC0, ENABLE);
        while (g_capc_order != 10) {
        }

        if (g_capc_order == 10) {
            simulation_pass();
        } else {
            simulation_fail();
        }
    } else {
        simulation_pass();
    }

    while (1) {
    }
}
