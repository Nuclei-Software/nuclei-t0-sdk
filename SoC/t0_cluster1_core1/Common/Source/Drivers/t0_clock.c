/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
  * \file t0clock.c
  * \brief source file for the clock
  */

#include "t0_clock.h"
#include "t0_misc.h"

/**
  * \brief      clock mux select clock source.
  * \param[in]  clk_mux: specifies the clock mux to set.
  *  This parameter can be one of the following values:
  *  \arg     AOND_SYS_CLK_S,
  *  \arg     BKDR_EFUSE_CLK_S,
  *  \arg     CLK_TMR_TOGGLE_S,
  *  \arg     CLUSTER1_CLK,
  *  \arg     CLUSTER2_CLK,
  *  \arg     CORE1_PLL_CLK_S,
  *  \arg     CTC0_CLK_S,
  *  \arg     DCMI_PIXEL_CLK_S,
  *  \arg     DISP_PIXEL_CLK_S,
  *  \arg     NACC0_CLK_S,
  *  \arg     RTC_CLK_S,
  *  \arg     SAI0_S0_CLK_S,
  *  \arg     SAI0_S1_CLK_S,
  *  \arg     SAI0_S2_CLK_S,
  *  \arg     SAI0_S3_CLK_S,
  *  \arg     SPDIFRX0_CLK_S,
  *  \arg     SYS_CLK,
  *  \arg     SYS_INTF_CLK,
  *  \arg     SYS_PLL_CLK_S,
  *  \arg     USB_TOP_EXTREFCLK_I,
  *  \arg     XEC_RMII_CLK_S,
  *  \arg     XEC_SYS_CLK_S,
  *  \arg     XUC_CLK_S,
  *  \arg     XUC_PLL_CLK_S,
  * \param[in]  src: specifies the clock source to select
  */
int clock_set_mux_select(enum clock_mux_e clk_mux,uint8_t src)
{
	if (clk_mux >= CLOCK_MUX_MAX)
		return 0;
    switch(clk_mux)
    {
        case AOND_SYS_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL1_AOND_SYS_CLK_S_OFS)=src;
            break;
        case BKDR_EFUSE_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL19_BKDR_EFUSE_CLK_S_OFS)=src;
            break;
        case CLK_TMR_TOGGLE_S:
            REG32(SYS_MISC_BASE+CLK_CTRL4_CLK_TMR_TOGGLE_S_OFS)=src;
            break;
        case CLUSTER1_CLK:
            REG32(SYS_MISC_BASE+CLK_CTRL6_CLUSTER1_CLK_OFS)=src;
            break;
        case CLUSTER2_CLK:
            REG32(SYS_MISC_BASE+CLK_CTRL7_CLUSTER2_CLK_OFS)=src;
            break;
        case CORE1_PLL_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL2_CORE1_PLL_CLK_S_OFS)=src;
            break;
        case CTC0_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL20_CTC0_CLK_S_OFS)=src;
            break;
        case DCMI_PIXEL_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL15_DCMI_PIXEL_CLK_S_OFS)=src;
            break;
        case DISP_PIXEL_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL14_DISP_PIXEL_CLK_S_OFS)=src;
            break;
        case NACC0_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL8_NACC0_CLK_S_OFS)=src;
            break;
        case RTC_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL3_RTC_CLK_S_OFS)=src;
            break;
        case SAI0_S0_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL9_SAI0_S0_CLK_S_OFS)=src;
            break;
        case SAI0_S1_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL10_SAI0_S1_CLK_S_OFS)=src;
            break;
        case SAI0_S2_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL11_SAI0_S2_CLK_S_OFS)=src;
            break;
        case SAI0_S3_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL12_SAI0_S3_CLK_S_OFS)=src;
            break;
        case SPDIFRX0_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL13_SPDIFRX0_CLK_S_OFS)=src;
            break;
        case SYS_CLK:
            REG32(SYS_MISC_BASE+CLK_CTRL4_SYS_CLK_OFS)=src;
            break;
        case SYS_INTF_CLK:
            REG32(SYS_MISC_BASE+CLK_CTRL5_SYSTF_CLK_OFS)=src;
            break;
        case SYS_PLL_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL0_SYS_PLL_CLK_S_OFS)=src;
            break;
        case USB_TOP_EXTREFCLK_I:
            REG32(SYS_MISC_BASE+CLK_CTRL134_USB_TOP_EXTREFCLK_OFS)=src;
            break;
        case XEC_RMII_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL17_XEC_RMII_CLK_S_OFS)=src;
            break;
        case XEC_SYS_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL16_XEC_SYS_CLK_S_OFS)=src;
            break;
        case XUC_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL18_XUC_CLK_S_OFS)=src;
            break;
        case XUC_PLL_CLK_S:
            REG32(SYS_MISC_BASE+CLK_CTRL3_XUC_PLL_CLK_S_OFS)=src;
            break;
        defult:
            break;
    }
}

/*!
 * @brief enable pll power.
 */
 int clock_pll_pwr_en(enum pll_e pll, ControlStatus Status)
{

    pwr_pll_pwr_en(pll,Status);
    return 0;

}

/*!
 * @brief enable pll clock gate.
 */
 int clock_pll_cg_en(enum pll_e pll, ControlStatus Status)
{
    pwr_pll_clk_cg_on_en(pll,Status);
    return 0;
}

/*!
 * @brief enable pll clock.
 */
int clock_pll_clk_en(enum pll_e pll, ControlStatus Status)
{

    pwr_pll_clk_en(pll,Status);
    return 0;

}

/*!
 * @brief enable pll clock.
  * \param[in]  pll specifies the clock mux to set.
  *  This parameter can be one of the following values:
  * \param[in]  Status specifies the pll to select
  */
 int clock_pll_bp(enum pll_e pll, ControlStatus Status)
{
    switch(pll)
    {
        case SYS_PLL_CLK:
            pll_ctrl0_sys_pll_clk_bp(Status);
            break;
        case CORE1_PLL_CLK:
            pll_ctrl1_core1_pll_clk_bp(Status);
            break;
        case XUC_PLL_CLK:
            pll_ctrl2_xuc_pll_clk_bp(Status);
            break;

        default:
            return 1;
            break;

    }
    return 0;
}

 int clock_pll_select_clk_src(enum pll_e pll, uint32_t src)
{
    switch(pll)
    {
        case SYS_PLL_CLK:
            sys_pll_clk_s_mux_sel(src);
            break;
        case CORE1_PLL_CLK:
            core1_pll_clk_s_mux_sel(src);
            break;
        case XUC_PLL_CLK:
            xuc_pll_clk_s_mux_sel(src);
            break;

        default:
            return 1;
            break;

    }
    return 0;
}

/*!
 * @brief set pll clock freq.
  * \param[in]  pll specifies the clock mux to set.
  *  This parameter can be one of the following values:
  * \param[in]  Status specifies the pll to select
  */
 int clock_pll_set_freq(enum pll_e pll, uint32_t freq)
{
    uint32_t tmp;
    switch(pll)
    {
        case SYS_PLL_CLK:
            tmp= REG32(SYS_MISC_BASE+PLL_CTRL0_SYS_PLL_CLK_OFS) ;
            tmp &=~BITS(0,23);
            tmp=tmp|freq;
            REG32(SYS_MISC_BASE+PLL_CTRL0_SYS_PLL_CLK_OFS)=tmp;
            break;
        case CORE1_PLL_CLK:
            tmp= REG32(SYS_MISC_BASE+PLL_CTRL1_CORE1_PLL_CLK_OFS) ;
            tmp &=~BITS(0,23);
            tmp=tmp|freq;
            REG32(SYS_MISC_BASE+PLL_CTRL1_CORE1_PLL_CLK_OFS)=tmp ;
            break;
        case XUC_PLL_CLK:
            tmp= REG32(SYS_MISC_BASE+PLL_CTRL2_XUC_PLL_CLK_OFS) ;
            tmp &=~BITS(0,23);
            tmp=tmp|freq;
            REG32(SYS_MISC_BASE+PLL_CTRL2_XUC_PLL_CLK_OFS) =tmp ;
            break;

        default:
            /*error */
            return 1;
            break;

    }
    return 0;
}

/*!
 * @brief Get state of  clock locked.
  * \param[in]  pll specifies the clock mux to set.
  *  This parameter can be one of the following values:
  * \param[in]  Status specifies the pll to select
  */
int clock_pll_is_locked(enum pll_e pll)
{
    uint32_t tmp;
    switch(pll)
    {
        case SYS_PLL_CLK:
            tmp = pll_ctrl0_sys_pll_clk_lock();
            break;
        case CORE1_PLL_CLK:
            tmp = pll_ctrl1_core1_pll_clk_lock();
            break;
        case XUC_PLL_CLK:
            tmp = pll_ctrl2_xuc_pll_clk_lock();
            break;

        default:
            tmp=0xFFFFFFFF;
            break;

    }
    return tmp;
}

/*!
 * @brief pll clock set.
  * \param[in]  pll specifies the clock mux to set.
  *  This parameter can be one of the following values:
  * \param[in]  Status specifies the pll to select
  */
int clock_pll_cfg(enum pll_e pll,uint8_t src, uint32_t freq)
{
    clock_pll_pwr_en( pll, ENABLE);

    clock_pll_set_freq(pll, freq);

    clock_pll_clk_en( pll, ENABLE);

    clock_pll_select_clk_src(pll, src);

    clock_pll_bp(pll, DISABLE);

    while(!clock_pll_is_locked(pll));

    clock_pll_cg_en( pll, ENABLE);

    return 0;
}

int clock_pll_disbale(enum pll_e pll)
{

    clock_pll_bp(pll, ENABLE);

    clock_pll_cg_en( pll, DISABLE);

    clock_pll_clk_en( pll, DISABLE);

    clock_pll_set_freq(pll, PLL_MUL_DEFAULT);

    clock_pll_select_clk_src(pll, 0);

    clock_pll_pwr_en( pll, DISABLE);
    return 0;
}

/*!
 * @brief Init OSC clock.
 */
void osc_init(void)
{
    pwr_hsi_pwr_en();
}

/*!
 * @brief Wait for clock to stabilize
 */
int sys_clk_switch_status_get(void)
{
    return 0;
}

/*!
 * @brief sys clock select default clk,not pll.
 */
int sys_clk_mux_sel_defult(void)
{
    return 0;
}

/*!
 * @brief set sys clock mux.
 */
int sys_clk_sel_mux(void)
{
    return 0;
}

void sys_clk_init()
{
}

void xec_clk_init()
{
}

void sai_clk_init()
{
}

void ddr_top_clk_init()
{

}

void sdio_clk_init()
{

}

void sys_clock_init()
{
    osc_init();
    sys_clk_mux_sel(SYS_CLK_MUX_SEL_HSI);
    pwr_hse_pwr_en();
    // clock_pll_cfg(SYS_PLL_CLK, SYS_PLL_CLK_S_MUX_SEL_HSE, NGBS_PLL_SRC_16M_OUT_400M);
    clock_pll_cfg(SYS_PLL_CLK, SYS_PLL_CLK_S_MUX_SEL_HSE, NGBS_PLL_SRC_20M_OUT_400M);

    sys_clk_mux_sel(SYS_CLK_MUX_SEL_SYS_PLL_CLK_DIV2);
    sys_intf_clk_mux_sel(SYS_INTF_CLK_MUX_SEL_SYS_PLL_CLK_DIV2);


    sai0_s0_clk_s_mux_sel(SAI0_S0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2);
    spdifrx0_clk_s_mux_sel(SPDIFRX0_CLK_S_MUX_SEL_SYS_PLL_CLK_DIV2);

    cluster1_clk_mux_sel(CLUSTER1_CLK_MUX_SEL_SYS_PLL_CLK);
    cluster2_clk_mux_sel(CLUSTER2_CLK_MUX_SEL_SYS_PLL_CLK);

    clock_pll_cfg(CORE1_PLL_CLK, CORE1_PLL_CLK_S_MUX_SEL_HSE, NGBS_PLL_SRC_20M_OUT_500M);
    xec_sys_clk_s_mux_sel(XEC_SYS_CLK_S_MUX_SEL_CORE1_PLL_CLK);
    xec_rmii_clk_s_mux_sel(XEC_RMII_CLK_S_MUX_SEL_CORE1_PLL_CLK);

    clock_pll_cfg(XUC_PLL_CLK, XUC_PLL_CLK_S_MUX_SEL_HSE, NGBS_PLL_SRC_20M_OUT_480M);
    xuc_clk_s_mux_sel(XUC_CLK_S_MUX_SEL_XUC_PLL_CLK);
    xuc0_clk_div(3);
    usb_top0_clk_div(2);

    i2c0_intf_clk_div(10);
    i2c1_intf_clk_div(10);
    i2c2_intf_clk_div(10);
    i2c3_intf_clk_div(10);
    i3c0_intf_clk_div(10);


}

void xuc_clk_init()
{
    clock_pll_cfg(XUC_PLL_CLK, XUC_PLL_CLK_S_MUX_SEL_HSE, PLL_MUL_480MHZ);
}

void usb_top_clk_init()
{
    #ifdef MISC_HAS_USB_TOP0_CLK_DIV
    usb_top0_clk_div(1);
    #endif
    #ifdef MISC_HAS_USB_TOP0_CLKCORE_DIV
    usb_top_clkcore_div(19);
    #endif

    clock_pll_cfg(XUC_PLL_CLK, XUC_PLL_CLK_S_MUX_SEL_HSE, PLL_MUL_480MHZ);

}
