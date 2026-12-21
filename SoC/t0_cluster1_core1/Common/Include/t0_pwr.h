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

#ifndef _T0_POWER_H
#define _T0_POWER_H

#include  "t0_misc.h"
/*! @brief  pll reference clock */
enum pll_e{
    CORE1_PLL_CLK,
    SYS_PLL_CLK,
    XUC_PLL_CLK,
    SYSCTL_PLL_MAX
};

 #define WAKEUP_RTC0_SEC    (1<<0)
 #define WAKEUP_RTC0_OW    (1<<1)
 #define WAKEUP_RTC0_ALR    (1<<2)
 #define WAKEUP_RTC0_TAMP    (1<<3)
 #define WAKEUP_RTC0_TS    (1<<4)
 #define WAKEUP_IWDG0_IWDG_RST_TO_PMU    (1<<5)
 #define WAKEUP_IOMUX_AOND_WAKEUP_PMU_O    (1<<6)
 #define WAKEUP_NRST_AWAKE    (1<<7)
 #define WAKEUP_SYS_WAKEUP    (1<<8)

/*pmu reg addr ref*/
#define PMUWAKEUP0 0x00
#define PMUSLEEP0  0x100
#define PMUIE	   0x200
#define PMUCAUSE   0x204
#define PMUSLEEP   0x208
#define	PMUKEY     0x20C
#define PMUOUT     0x218
#define PMUDOMAIN0 0x21C   //cpu1
#define PMUDOMAIN1 0x220   //cpu2
#define PMUDOMAIN2 0x224   // usb
#define PMUDOMAIN3 0x228   // ddr top
#define PMUDOMAIN4 0x22c   // xec_gen21
#define PMU_UNLOCK 0xCEAD9527
/*wakeup cause */
#define PMU_RTC_SEC_WAKEUP	   (1 << 0)
#define PMU_RTC_OW_WAKEUP      (1 << 1)
#define PMU_RTC_ALR_WAKEUP     (1 << 2)
#define PMU_RTC_TAMP_WAKEUP    (1 << 3)
#define PMU_RTC_TS_WAKEUP      (1 << 4)
#define PMU_IWDG_WAKEUP        (1 << 5)
#define PMU_IOMUX_AOND_WAKEUP  (1 << 6)
#define PMU_NRST_WAKEUP        (1 << 7)
#define PMU_SYS_WAKEUP         (1 << 8)
/* other ip name ,int name */
#define RTC_NAME         RTC0
#define IWDG_NAME        IWDG0
#define LGPIO_NAME       LGPIO0

#define RTC_IRQ_NUM      RTC0_IRQn
#define LGPIO_IRQ_NUM    LGPIO0_IRQn
/* PMU command constants definitions */
#define WFI_CMD                       ((uint8_t)0x00U)         /*!< use WFI command */
#define WFE_CMD                       ((uint8_t)0x01U)         /*!< use WFE command */

/*
    delay, sys_pu_rst_n, sys_iso_off,
    pll0_clk_cg, pll1_clk_cg, pll2_clk_cg,
    pll0_clk_en,pll1_clk_en,pll2_clk_en,
    pll0_clk_pwr_en, pll1_clk_pwr_en, pll2_clk_pwr_en,
    hsi_en, hse_en,
    hsi_pwr_en,
    sys_pwr_en
*/
#define __PMU_SEQ(delay_v,jump_end_v, pmic_pwr_on_v, sys_bg_on_v,                              sys_pwr_on_v, hsi_pll_bg_on_v, hsi_pwr_on_v,                     hsi_on_v, hse_on_v,                                            pll0_clk_pwr_on_v, pll1_clk_pwr_on_v,pll2_clk_pwr_on_v, pll0_clk_on_v, pll1_clk_on_v,pll2_clk_on_v, pll0_clk_cg_on_v, pll1_clk_cg_on_v,pll2_clk_cg_on_v, sys_iso_off_p_v,                                       sys_pu_rst_n_v                    )                                 {                               .delay=delay_v,                             .jump_end=jump_end_v,                             .pmic_pwr_on=pmic_pwr_on_v,                      .sys_bg_on=sys_bg_on_v,                            .sys_pwr_on=sys_pwr_on_v,                              .hsi_pll_bg_on=hsi_pll_bg_on_v,  .hsi_pwr_on=hsi_pwr_on_v,               .hsi_on=hsi_on_v, .hse_on=hse_on_v,                                     .pll0_clk_pwr_on=pll0_clk_pwr_on_v,  .pll0_clk_on =pll0_clk_on_v, .pll0_clk_cg_on = pll0_clk_cg_on_v,      .pll1_clk_pwr_on=pll1_clk_pwr_on_v,  .pll1_clk_on =pll1_clk_on_v, .pll1_clk_cg_on = pll1_clk_cg_on_v,       .pll2_clk_pwr_on=pll2_clk_pwr_on_v,  .pll2_clk_on =pll2_clk_on_v, .pll2_clk_cg_on= pll2_clk_cg_on_v,       .sys_iso_off_p = sys_iso_off_p_v,                                                      .sys_pu_rst_n = sys_pu_rst_n_v                  }
typedef struct
{
    uint32_t delay:4;              /*bit[0:3]:The delay field, which is the number of clock cycles required to jump to the next instruction*/
    /*bit[4:20]  are control bits, which control the power, reset, and isolation of the domain to turn off and on*/
    uint32_t pmic_pwr_on:1;
    uint32_t sys_bg_on:1;
    uint32_t sys_pwr_on:1;
    uint32_t sys_iso_off_p:1;
    uint32_t hsi_pll_bg_on:1;
    uint32_t hsi_pwr_on:1;
    uint32_t hsi_on:1;
    uint32_t hse_on :1;
    uint32_t pll0_clk_pwr_on:1;
    uint32_t pll0_clk_on:1;
    uint32_t pll0_clk_cg_on:1;
    uint32_t pll1_clk_pwr_on:1;
    uint32_t pll1_clk_on:1;
    uint32_t pll1_clk_cg_on:1;
    uint32_t pll2_clk_pwr_on:1;
    uint32_t pll2_clk_on:1;
    uint32_t pll2_clk_cg_on:1;
    uint32_t sys_pu_rst_n:1;
    uint32_t reserved:9;
    uint32_t jump_end:1;
}PMU_CmdSeq_t;

enum pmu_cmd_e{
     pmic_pwr_on      =4,
     sys_bg_on        =5,
     sys_pwr_on       =6,
     sys_iso_off_p    =7,
     hsi_pll_bg_on    =8,
     hsi_pwr_on       =9,
     hsi_on           =10,
     hse_on           =11,
     pll0_clk_pwr_on  =12,
     pll0_clk_on      =13,
     pll0_clk_cg_on   =14,
     pll1_clk_pwr_on  =15,
     pll1_clk_on      =16,
     pll1_clk_cg_on   =17,
     pll2_clk_pwr_on  =18,
     pll2_clk_on      =19,
     pll2_clk_cg_on   =20,
     sys_pu_rst_n     =21,
};

enum pmu_core_cmd{
    core1_pu_rst_n_p=0,
    core1_ios_off_p=1,
    core1_pwr_on=2,
};

enum pmu_core2_cmd{
    core2_pu_rst_n_p=0,
    core2_ios_off_p=1,
    core2_pwr_on=2,
};

enum pmu_pu_cmd{
    pu_rst_n_p=0,
    ios_off_p=1,
    pwr_on=2,
    pd_n=3,
};

int pwr_pll_clk_cg_on_en(enum pll_e pll, ControlStatus Status);
int pwr_pll_clk_en(enum pll_e pll, ControlStatus Status);
int pwr_pll_pwr_en(enum pll_e pll, ControlStatus Status);
int pwr_cluster1_power_down(void);
int pwr_hsi_pwr_en(void);
int pwr_hse_pwr_en(void);

int pwr_cluster2_power_on(void);
int pwr_ddr_top0_power_on(void);
int pwr_usb_top_power_on(void);
int pwr_xec_gen21_power_on(void);
int pwr_ddr_top0_power_off(void);
/*pmu*/
int32_t PMU_Read(uint32_t addr_offset);
int32_t PMU_Write(uint32_t addr_offset, uint32_t val);
uint32_t PMU_GetWakeupCause();
void PMU_ToSleepMode(uint8_t sleepmodecmd);
void PMU_ToStopMode(uint8_t sleepmodecmd);
void PMU_ToStandbyMode();
void PMU_EnableWakeupIe(uint32_t wakeup_source);

#endif
