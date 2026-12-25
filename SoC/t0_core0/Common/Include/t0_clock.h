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

#ifndef _T0_CLOCK_H
#define _T0_CLOCK_H

#include "t0.h"
#include "t0_pwr.h"

/**
 * @brief      aond_sys_clk_s reference clock select
 */
enum clock_aond_sys_clk_s_mxu_e
{
    AOND_SYS_CLK_S_HSI,
    AOND_SYS_CLK_S_HSE,
    AOND_SYS_CLK_S_MAX
};

/**
 * @brief      bkdr_efuse_clk_s reference clock select
 */
enum clock_bkdr_efuse_clk_s_mxu_e
{
    BKDR_EFUSE_CLK_S_HSI,
    BKDR_EFUSE_CLK_S_HSE,
    BKDR_EFUSE_CLK_S_CLK_IN1,
    BKDR_EFUSE_CLK_S_CLK_IN2,
    BKDR_EFUSE_CLK_S_MAX
};

/**
 * @brief      clk_tmr_toggle_s reference clock select
 */
enum clock_clk_tmr_toggle_s_mxu_e
{
    CLK_TMR_TOGGLE_S_LSI,
    CLK_TMR_TOGGLE_S_LSE,
    CLK_TMR_TOGGLE_S_AOND_SYS_CLK,
    CLK_TMR_TOGGLE_S_MAX
};

/**
 * @brief      cluster1_clk reference clock select
 */
enum clock_cluster1_clk_mxu_e
{
    CLUSTER1_CLK_HSI,
    CLUSTER1_CLK_HSE,
    CLUSTER1_CLK_SYS_PLL_CLK,
    CLUSTER1_CLK_CORE1_PLL_CLK,
    CLUSTER1_CLK_XUC_PLL_CLK,
    CLUSTER1_CLK_MAX
};

/**
 * @brief      cluster2_clk reference clock select
 */
enum clock_cluster2_clk_mxu_e
{
    CLUSTER2_CLK_HSI,
    CLUSTER2_CLK_HSE,
    CLUSTER2_CLK_SYS_PLL_CLK,
    CLUSTER2_CLK_CORE1_PLL_CLK,
    CLUSTER2_CLK_XUC_PLL_CLK,
    CLUSTER2_CLK_MAX
};

/**
 * @brief      core1_pll_clk_s reference clock select
 */
enum clock_core1_pll_clk_s_mxu_e
{
    CORE1_PLL_CLK_S_HSI,
    CORE1_PLL_CLK_S_HSE,
    CORE1_PLL_CLK_S_CLK_IN1,
    CORE1_PLL_CLK_S_CLK_IN2,
    CORE1_PLL_CLK_S_MAX
};

/**
 * @brief      ctc0_clk_s reference clock select
 */
enum clock_ctc0_clk_s_mxu_e
{
    CTC0_CLK_S_LSI,
    CTC0_CLK_S_LSE,
    CTC0_CLK_S_HSI,
    CTC0_CLK_S_HSE,
    CTC0_CLK_S_SYS_PLL_CLK,
    CTC0_CLK_S_CORE1_PLL_CLK,
    CTC0_CLK_S_XUC_PLL_CLK,
    CTC0_CLK_S_CLK_IN1,
    CTC0_CLK_S_CLK_IN2,
    CTC0_CLK_S_CLK_IN3,
    CTC0_CLK_S_CLK_IN4,
    CTC0_CLK_S_MAX
};

/**
 * @brief      dcmi_pixel_clk_s reference clock select
 */
enum clock_dcmi_pixel_clk_s_mxu_e
{
    DCMI_PIXEL_CLK_S_HSI,
    DCMI_PIXEL_CLK_S_SYS_PLL_CLK,
    DCMI_PIXEL_CLK_S_SYS_PLL_CLK_DIV2,
    DCMI_PIXEL_CLK_S_CORE1_PLL_CLK,
    DCMI_PIXEL_CLK_S_XUC_PLL_CLK,
    DCMI_PIXEL_CLK_S_CLK_IN1,
    DCMI_PIXEL_CLK_S_CLK_IN2,
    DCMI_PIXEL_CLK_S_MAX
};

/**
 * @brief      disp_pixel_clk_s reference clock select
 */
enum clock_disp_pixel_clk_s_mxu_e
{
    DISP_PIXEL_CLK_S_HSI,
    DISP_PIXEL_CLK_S_SYS_PLL_CLK,
    DISP_PIXEL_CLK_S_SYS_PLL_CLK_DIV2,
    DISP_PIXEL_CLK_S_CORE1_PLL_CLK,
    DISP_PIXEL_CLK_S_XUC_PLL_CLK,
    DISP_PIXEL_CLK_S_CLK_IN1,
    DISP_PIXEL_CLK_S_CLK_IN2,
    DISP_PIXEL_CLK_S_MAX
};

/**
 * @brief      nacc0_clk_s reference clock select
 */
enum clock_nacc0_clk_s_mxu_e
{
    NACC0_CLK_S_HSI,
    NACC0_CLK_S_HSE,
    NACC0_CLK_S_SYS_PLL_CLK,
    NACC0_CLK_S_CORE1_PLL_CLK,
    NACC0_CLK_S_XUC_PLL_CLK,
    NACC0_CLK_S_MAX
};

/**
 * @brief      rtc_clk_s reference clock select
 */
enum clock_rtc_clk_s_mxu_e
{
    RTC_CLK_S_LSI,
    RTC_CLK_S_LSE,
    RTC_CLK_S_HSE_DIV_512_CLK_D,
    RTC_CLK_S_MAX
};

/**
 * @brief      sai0_s0_clk_s reference clock select
 */
enum clock_sai0_s0_clk_s_mxu_e
{
    SAI0_S0_CLK_S_HSI,
    SAI0_S0_CLK_S_SYS_PLL_CLK,
    SAI0_S0_CLK_S_SYS_PLL_CLK_DIV2,
    SAI0_S0_CLK_S_CORE1_PLL_CLK,
    SAI0_S0_CLK_S_XUC_PLL_CLK,
    SAI0_S0_CLK_S_CLK_IN1,
    SAI0_S0_CLK_S_CLK_IN2,
    SAI0_S0_CLK_S_CLK_IN3,
    SAI0_S0_CLK_S_CLK_IN4,
    SAI0_S0_CLK_S_MAX
};

/**
 * @brief      sai0_s1_clk_s reference clock select
 */
enum clock_sai0_s1_clk_s_mxu_e
{
    SAI0_S1_CLK_S_HSI,
    SAI0_S1_CLK_S_SYS_PLL_CLK,
    SAI0_S1_CLK_S_SYS_PLL_CLK_DIV2,
    SAI0_S1_CLK_S_CORE1_PLL_CLK,
    SAI0_S1_CLK_S_XUC_PLL_CLK,
    SAI0_S1_CLK_S_CLK_IN1,
    SAI0_S1_CLK_S_CLK_IN2,
    SAI0_S1_CLK_S_CLK_IN3,
    SAI0_S1_CLK_S_CLK_IN4,
    SAI0_S1_CLK_S_MAX
};

/**
 * @brief      sai0_s2_clk_s reference clock select
 */
enum clock_sai0_s2_clk_s_mxu_e
{
    SAI0_S2_CLK_S_HSI,
    SAI0_S2_CLK_S_SYS_PLL_CLK,
    SAI0_S2_CLK_S_SYS_PLL_CLK_DIV2,
    SAI0_S2_CLK_S_CORE1_PLL_CLK,
    SAI0_S2_CLK_S_XUC_PLL_CLK,
    SAI0_S2_CLK_S_CLK_IN1,
    SAI0_S2_CLK_S_CLK_IN2,
    SAI0_S2_CLK_S_CLK_IN3,
    SAI0_S2_CLK_S_CLK_IN4,
    SAI0_S2_CLK_S_MAX
};

/**
 * @brief      sai0_s3_clk_s reference clock select
 */
enum clock_sai0_s3_clk_s_mxu_e
{
    SAI0_S3_CLK_S_HSI,
    SAI0_S3_CLK_S_SYS_PLL_CLK,
    SAI0_S3_CLK_S_SYS_PLL_CLK_DIV2,
    SAI0_S3_CLK_S_CORE1_PLL_CLK,
    SAI0_S3_CLK_S_XUC_PLL_CLK,
    SAI0_S3_CLK_S_CLK_IN1,
    SAI0_S3_CLK_S_CLK_IN2,
    SAI0_S3_CLK_S_CLK_IN3,
    SAI0_S3_CLK_S_CLK_IN4,
    SAI0_S3_CLK_S_MAX
};

/**
 * @brief      spdifrx0_clk_s reference clock select
 */
enum clock_spdifrx0_clk_s_mxu_e
{
    SPDIFRX0_CLK_S_HSI,
    SPDIFRX0_CLK_S_SYS_PLL_CLK,
    SPDIFRX0_CLK_S_SYS_PLL_CLK_DIV2,
    SPDIFRX0_CLK_S_CORE1_PLL_CLK,
    SPDIFRX0_CLK_S_XUC_PLL_CLK,
    SPDIFRX0_CLK_S_CLK_IN1,
    SPDIFRX0_CLK_S_CLK_IN2,
    SPDIFRX0_CLK_S_CLK_IN3,
    SPDIFRX0_CLK_S_CLK_IN4,
    SPDIFRX0_CLK_S_MAX
};

/**
 * @brief      sys_clk reference clock select
 */
enum clock_sys_clk_mxu_e
{
    SYS_CLK_HSI,
    SYS_CLK_HSE,
    SYS_CLK_SYS_PLL_CLK,
    SYS_CLK_SYS_PLL_CLK_DIV2,
    SYS_CLK_CORE1_PLL_CLK,
    SYS_CLK_XUC_PLL_CLK,
    SYS_CLK_MAX
};

/**
 * @brief      sys_intf_clk reference clock select
 */
enum clock_sys_intf_clk_mxu_e
{
    SYS_INTF_CLK_HSI,
    SYS_INTF_CLK_HSE,
    SYS_INTF_CLK_SYS_PLL_CLK,
    SYS_INTF_CLK_SYS_PLL_CLK_DIV2,
    SYS_INTF_CLK_CORE1_PLL_CLK,
    SYS_INTF_CLK_XUC_PLL_CLK,
    SYS_INTF_CLK_MAX
};

/**
 * @brief      sys_pll_clk_s reference clock select
 */
enum clock_sys_pll_clk_s_mxu_e
{
    SYS_PLL_CLK_S_HSI,
    SYS_PLL_CLK_S_HSE,
    SYS_PLL_CLK_S_CLK_IN1,
    SYS_PLL_CLK_S_CLK_IN2,
    SYS_PLL_CLK_S_MAX
};

/**
 * @brief      usb_top_extrefclk_i reference clock select
 */
enum clock_usb_top_extrefclk_i_mxu_e
{
    USB_TOP_EXTREFCLK_I_HSE,
    USB_TOP_EXTREFCLK_I_XUC_PLL_CLK,
    USB_TOP_EXTREFCLK_I_CLK_IN1,
    USB_TOP_EXTREFCLK_I_CLK_IN2,
    USB_TOP_EXTREFCLK_I_CLK_IN3,
    USB_TOP_EXTREFCLK_I_CLK_IN4,
    USB_TOP_EXTREFCLK_I_MAX
};

/**
 * @brief      xec_rmii_clk_s reference clock select
 */
enum clock_xec_rmii_clk_s_mxu_e
{
    XEC_RMII_CLK_S_HSI,
    XEC_RMII_CLK_S_SYS_PLL_CLK,
    XEC_RMII_CLK_S_SYS_PLL_CLK_DIV2,
    XEC_RMII_CLK_S_CORE1_PLL_CLK,
    XEC_RMII_CLK_S_XUC_PLL_CLK,
    XEC_RMII_CLK_S_CLK_IN1,
    XEC_RMII_CLK_S_CLK_IN2,
    XEC_RMII_CLK_S_MAX
};

/**
 * @brief      xec_sys_clk_s reference clock select
 */
enum clock_xec_sys_clk_s_mxu_e
{
    XEC_SYS_CLK_S_HSI,
    XEC_SYS_CLK_S_SYS_PLL_CLK,
    XEC_SYS_CLK_S_SYS_PLL_CLK_DIV2,
    XEC_SYS_CLK_S_CORE1_PLL_CLK,
    XEC_SYS_CLK_S_XUC_PLL_CLK,
    XEC_SYS_CLK_S_CLK_IN1,
    XEC_SYS_CLK_S_CLK_IN2,
    XEC_SYS_CLK_S_MAX
};

/**
 * @brief      xuc_clk_s reference clock select
 */
enum clock_xuc_clk_s_mxu_e
{
    XUC_CLK_S_HSI,
    XUC_CLK_S_SYS_PLL_CLK,
    XUC_CLK_S_SYS_PLL_CLK_DIV2,
    XUC_CLK_S_CORE1_PLL_CLK,
    XUC_CLK_S_XUC_PLL_CLK,
    XUC_CLK_S_CLK_IN1,
    XUC_CLK_S_CLK_IN2,
    XUC_CLK_S_MAX
};

/**
 * @brief      xuc_pll_clk_s reference clock select
 */
enum clock_xuc_pll_clk_s_mxu_e
{
    XUC_PLL_CLK_S_HSI,
    XUC_PLL_CLK_S_HSE,
    XUC_PLL_CLK_S_CLK_IN1,
    XUC_PLL_CLK_S_CLK_IN2,
    XUC_PLL_CLK_S_MAX
};

/**
 * @brief   All clock mux
 */
enum clock_mux_e
{
    AOND_SYS_CLK_S,
    BKDR_EFUSE_CLK_S,
    CLK_TMR_TOGGLE_S,
    CLUSTER1_CLK,
    CLUSTER2_CLK,
    CORE1_PLL_CLK_S,
    CTC0_CLK_S,
    DCMI_PIXEL_CLK_S,
    DISP_PIXEL_CLK_S,
    NACC0_CLK_S,
    RTC_CLK_S,
    SAI0_S0_CLK_S,
    SAI0_S1_CLK_S,
    SAI0_S2_CLK_S,
    SAI0_S3_CLK_S,
    SPDIFRX0_CLK_S,
    SYS_CLK,
    SYS_INTF_CLK,
    SYS_PLL_CLK_S,
    USB_TOP_EXTREFCLK_I,
    XEC_RMII_CLK_S,
    XEC_SYS_CLK_S,
    XUC_CLK_S,
    XUC_PLL_CLK_S,
    CLOCK_MUX_MAX
};

#define HSM_MISC_BASE 0xf89010000
#define SYS_MISC_BASE 0xf9c880000
#define AOND_MISC_BASE 0xf9c100000
#define USB_TOP0_MISC_BASE 0xf9c890000
#define ddr_top0_MISC_BASE 0xf9c4a0000
#define XEC_GEN21_MISC_BASE 0xf9cdb0000

#ifdef HSE_16M
#define PLL_MUL_DEFAULT ((2<<0)|(200<<8)|(1<<18))
#define PLL_MUL_100MHZ ((4<<0)|(200<<8)|(3<<18))
#define PLL_MUL_200MHZ ((4<<0)|(200<<8)|(2<<18))
#define PLL_MUL_400MHZ ((4<<0)|(200<<8)|(1<<18))
#define PLL_MUL_600MHZ ((2<<0)|(150<<8)|(1<<18))
#define PLL_MUL_480MHZ ((1<<0)|(60<<8)|(1<<18))
#define PLL_BACKUP_MUL_1600MHZ ((2<<0)|(200<<8)|(0<<18))
#else
#define PLL_MUL_DEFAULT ((2<<0)|(80<<8)|(1<<18))
#define PLL_MUL_400MHZ ((2<<0)|(80<<8)|(1<<18))
#define PLL_MUL_600MHZ ((2<<0)|(120<<8)|(1<<18))
#define PLL_MUL_480MHZ ((2<<0)|(96<<8)|(1<<18))
#define PLL_BACKUP_MUL_1600MHZ ((2<<0)|(160<<8)|(0<<18))
#endif

#define PLL_CFG(n, m , od)      ((n<<0) | (m<<8) | ( od <<18))
#define  NGBS_PLL_SRC_16M_OUT_480M    PLL_CFG(1,60,1)
#define  NGBS_PLL_SRC_16M_OUT_500M    PLL_CFG(2,125,1)
#define  NGBS_PLL_SRC_16M_OUT_400M    PLL_CFG(1,100,2)
#define  NGBS_PLL_SRC_16M_OUT_250M    PLL_CFG(2,125,2)

#define  NGBS_PLL_SRC_20M_OUT_480M    PLL_CFG(2,96,1)
#define  NGBS_PLL_SRC_20M_OUT_400M    PLL_CFG(2,80,1)
#define  NGBS_PLL_SRC_20M_OUT_500M    PLL_CFG(2,100,1)
#define  NGBS_PLL_SRC_20M_OUT_600M    PLL_CFG(2,120,1)


#define  NGBS_PLL_SRC_20M_OUT_500M    PLL_CFG(2,100,1)

#define PLL_BACKUP_SRC_20M_OUT_1600M ((2<<0)|(160<<8)|(0<<18))

#define PLL_BACKUP_SRC_20M_OUT_1000M ((2<<0)|(100<<8)|(0<<18))


int clock_pll_pwr_en(enum pll_e pll, ControlStatus Status);
int clock_pll_cg_en(enum pll_e pll, ControlStatus Status);
int clock_pll_clk_en(enum pll_e pll, ControlStatus Status);
int clock_pll_is_locked(enum pll_e pll);
int clock_pll_is_locked(enum pll_e pll);
int clock_pll_select_clk_src(enum pll_e pll, uint32_t src);
int pll_enable(enum pll_e pll);
int clock_pll_disable(enum pll_e pll);
int clock_pll_cfg(enum pll_e pll,uint8_t src, uint32_t freq);
void osc_init(void);
int sys_clk_switch_status_get(void);
int sys_clk_mux_sel_defult(void);
void sys_clk_init(void);
void xec_clk_init(void);
void sai_clk_init(void);
void xuc_clk_init(void);
void xuc_clk_deinit(void);
void usb_top_clk_init(void);
void ddr_top_clk_init(void);
void sdio_clk_init(void);
void sys_clock_init(void);

int clock_set_mux_select(enum clock_mux_e clk_mux,uint8_t src);
#endif
