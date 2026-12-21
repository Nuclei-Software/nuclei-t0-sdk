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
  * \file t0pwr.c
  * \brief source file for the power
  */

#include "t0_pwr.h"
#include "t0_misc.h"
#include "string.h"

/**
  * \brief       Read a PMU register.
  * \param[in]   addr_offset: PMU register offset from PMU_BASE.
  * \return      Value of the PMU register.
  */
int32_t PMU_Read(uint32_t addr_offset)
{
	uint32_t val;
	val = *(volatile uint32_t *)(PMU_BASE + addr_offset);

	return val;
}

/**
  * \brief       Write a PMU register.
  * \param[in]   addr_offset: PMU register offset from PMU_BASE.
  * \param[in]   val: value to write.
  * \return      0 on success.
  * \note        The PMU registers are unlocked by writing PMU_UNLOCK to PMUKEY before the write.
  */
int32_t PMU_Write(uint32_t addr_offset, uint32_t val)
{
	/* Unlock the PMU registers before writing */
	*(volatile uint32_t *)(PMU_BASE + PMUKEY) = PMU_UNLOCK;
    *(volatile uint32_t *)(PMU_BASE + addr_offset) = val;

    	return 0;
}

/**
  * \brief       Get the PMU wakeup cause.
  * \return      Bit mask of the wakeup sources, see PMU_xxx_WAKEUP.
  */
uint32_t PMU_GetWakeupCause()
{
	uint32_t val;
	val = PMU_Read(PMUCAUSE);
	return val;
}

/**
  * \brief       Enable wakeup interrupt sources.
  * \param[in]   wakeup_source: bit mask of the wakeup sources, see WAKEUP_xxx.
  */
void PMU_EnableWakeupIe(uint32_t wakeup_source)
{
	PMU_Write(PMUIE,  wakeup_source);
}

/**
  * \brief       Set or clear a PMU command bit in PMUOUT.
  * \param[in]   cmd: PMU command bit, see enum pmu_cmd_e.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void pmu_cmd_cfg(enum pmu_cmd_e cmd, ControlStatus Status )
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUOUT) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUOUT) &= ~(BIT(cmd));
    }
}

/**
  * \brief       Set or clear a command bit in PMUDOMAIN0 (core1 domain).
  * \param[in]   cmd: domain command bit, see enum pmu_core_cmd.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void  pmu_core_cmd_cfg(enum pmu_core_cmd cmd, ControlStatus Status)
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUDOMAIN0) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUDOMAIN0) &= ~(BIT(cmd));
    }
}

/**
  * \brief       Set or clear a command bit in PMUDOMAIN1 (cpu2 domain).
  * \param[in]   cmd: domain command bit, see enum pmu_core_cmd.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void  pmu_cpu2_cmd_cfg(enum pmu_core_cmd cmd, ControlStatus Status)
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUDOMAIN1) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUDOMAIN1) &= ~(BIT(cmd));
    }
}

/**
  * \brief       Set or clear a command bit in PMUDOMAIN3 (DDR top domain).
  * \param[in]   cmd: domain command bit, see enum pmu_core_cmd.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void  pmu_ddr_cmd_cfg(enum pmu_core_cmd cmd, ControlStatus Status)
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUDOMAIN3) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUDOMAIN3) &= ~(BIT(cmd));
    }
}

/**
  * \brief       Set or clear a command bit in PMUDOMAIN2 (USB top domain).
  * \param[in]   cmd: domain command bit, see enum pmu_core_cmd.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void  pmu_usb_cmd_cfg(enum pmu_core_cmd cmd, ControlStatus Status)
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUDOMAIN2) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUDOMAIN2) &= ~(BIT(cmd));
    }
}

/**
  * \brief       Set or clear a command bit in PMUDOMAIN4 (XEC GEN21 domain).
  * \param[in]   cmd: domain command bit, see enum pmu_core_cmd.
  * \param[in]   Status: ENABLE to set the bit, DISABLE to clear it.
  */
static void pmu_xec_gen21_cmd_cfg(enum pmu_core_cmd cmd, ControlStatus Status)
{
    REG32(PMU_BASE+PMUKEY)=PMU_UNLOCK;
    if (Status)
    {
        REG32(PMU_BASE+PMUDOMAIN4) |= BIT(cmd);
    }else{
        REG32(PMU_BASE+PMUDOMAIN4) &= ~(BIT(cmd));
    }
}


/**
  * \brief       Power down the cluster1 domain.
  * \return      0 on success.
  * \note        Disables the reset release, isolation and power bits of cluster1 in sequence.
  */
int pwr_cluster1_power_down(void)
{
    pmu_core_cmd_cfg(core1_pu_rst_n_p,DISABLE);
    pmu_core_cmd_cfg(core1_ios_off_p,DISABLE);
    pmu_core_cmd_cfg(core1_pwr_on,DISABLE);
    return 0;
}

/**
  * \brief       Enable the HSI power.
  * \return      0 on success.
  */
int pwr_hsi_pwr_en(void)
{
    pmu_cmd_cfg(hsi_pwr_on,ENABLE);
    return 0;
}

/**
  * \brief       Enable the HSE power.
  * \return      0 on success.
  */
int pwr_hse_pwr_en(void)
{
    pmu_cmd_cfg(hse_on,ENABLE);
    return 0;
}


/**
  * \brief       Power on the cluster2 (cpu2) domain.
  * \return      0 on success.
  * \note        Enables power, isolation release and reset release in sequence.
  */
int pwr_cluster2_power_on(void)
{
    pmu_cpu2_cmd_cfg(pwr_on,ENABLE);
    pmu_cpu2_cmd_cfg(ios_off_p,ENABLE);
    pmu_cpu2_cmd_cfg(pu_rst_n_p,ENABLE);
    return 0;
}

/**
  * \brief       Power on the DDR top0 domain.
  * \return      0 on success.
  * \note        Enables power, isolation release and reset release in sequence.
  */
int pwr_ddr_top0_power_on(void)
{
    pmu_ddr_cmd_cfg(pwr_on,ENABLE);
    pmu_ddr_cmd_cfg(ios_off_p,ENABLE);
    pmu_ddr_cmd_cfg(pu_rst_n_p,ENABLE);
    return 0;
}

/**
  * \brief       Power off the DDR top0 domain.
  * \return      0 on success.
  * \note        Disables reset, isolation and power in sequence.
  */
int pwr_ddr_top0_power_off(void)
{
    pmu_ddr_cmd_cfg(pu_rst_n_p,DISABLE);
    pmu_ddr_cmd_cfg(ios_off_p,DISABLE);
    pmu_ddr_cmd_cfg(pwr_on,DISABLE);
    return 0;
}

/**
  * \brief       Power on the USB top domain.
  * \return      0 on success.
  * \note        Enables power, isolation release and reset release in sequence.
  */
int pwr_usb_top_power_on(void)
{
    pmu_usb_cmd_cfg(pwr_on,ENABLE);
    pmu_usb_cmd_cfg(ios_off_p,ENABLE);
    pmu_usb_cmd_cfg(pu_rst_n_p,ENABLE);
    return 0;
}

/**
  * \brief       Power on the XEC GEN21 domain.
  * \return      0 on success.
  * \note        Enables power, isolation release and reset release in sequence.
  */
int pwr_xec_gen21_power_on(void)
{
    pmu_xec_gen21_cmd_cfg(pwr_on,ENABLE);
    pmu_xec_gen21_cmd_cfg(ios_off_p,ENABLE);
    pmu_xec_gen21_cmd_cfg(pu_rst_n_p,ENABLE);
    return 0;
}

/**
  * \brief       Enables or disables the power of the selected PLL.
  * \param[in]   pll: PLL to configure, see enum pll_e.
  * \param[in]   Status: ENABLE to power on, DISABLE to power off.
  * \return      0 on success, 1 if the PLL is invalid.
  */
int pwr_pll_pwr_en(enum pll_e pll, ControlStatus Status)
{
    switch(pll)
    {
        case SYS_PLL_CLK:
            pmu_cmd_cfg(pll0_clk_pwr_on, Status? ENABLE : DISABLE);;
            break;
        case CORE1_PLL_CLK:
            pmu_cmd_cfg(pll1_clk_pwr_on, Status? ENABLE : DISABLE);
            break;
        case XUC_PLL_CLK:
            pmu_cmd_cfg(pll2_clk_pwr_on, Status? ENABLE : DISABLE);
            break;
        default:
            return 1;
            break;
    }
    return 0;
}

/**
  * \brief       Enables or disables the clock of the selected PLL.
  * \param[in]   pll: PLL to configure, see enum pll_e.
  * \param[in]   Status: ENABLE to enable the clock, DISABLE to disable it.
  * \return      0 on success, 1 if the PLL is invalid.
  */
int pwr_pll_clk_en(enum pll_e pll, ControlStatus Status)
{
    switch(pll)
    {
        case SYS_PLL_CLK:
            pmu_cmd_cfg(pll0_clk_on, Status? ENABLE : DISABLE);;
            break;
        case CORE1_PLL_CLK:
            pmu_cmd_cfg(pll1_clk_on, Status? ENABLE : DISABLE);
            break;
        case XUC_PLL_CLK:
            pmu_cmd_cfg(pll2_clk_on, Status? ENABLE : DISABLE);
            break;
        default:
            return 1;
            break;
    }
    return 0;
}

/**
  * \brief       Enables or disables the clock gate of the selected PLL.
  * \param[in]   pll: PLL to configure, see enum pll_e.
  * \param[in]   Status: ENABLE to enable the clock gate, DISABLE to disable it.
  * \return      0 on success, 1 if the PLL is invalid.
  */
int pwr_pll_clk_cg_on_en(enum pll_e pll, ControlStatus Status)
{
    switch(pll)
    {
        case SYS_PLL_CLK:
            pmu_cmd_cfg(pll0_clk_cg_on, Status? ENABLE : DISABLE);;
            break;
        case CORE1_PLL_CLK:
            pmu_cmd_cfg(pll1_clk_cg_on, Status? ENABLE : DISABLE);
            break;
        case XUC_PLL_CLK:
            pmu_cmd_cfg(pll2_clk_cg_on, Status? ENABLE : DISABLE);
            break;
        default:
            return 1;
            break;
    }
    return 0;
}

/* Number of valid steps in each PMU wakeup/sleep command sequence */
#define STOP_WAKEUP_STEP          sizeof(ExitStopModeWakeupSeq)/sizeof(ExitStopModeWakeupSeq[0])
#define STOP_SLEEP_STEP           sizeof(EnterStopModeSleepSeq)/sizeof(EnterStopModeSleepSeq[0])
#define STANDBY_WAKEUP_STEP       sizeof(ExitStandbyModeWakeupSeq)/sizeof(ExitStandbyModeWakeupSeq[0])
#define STANDBY_SLEEP_STEP        sizeof(EnterStandbyModeSleepSeq)/sizeof(EnterStandbyModeSleepSeq[0])
/* Number of PMU sleep/wakeup sequence register slots */
#define MAX_SLEEP_STEP 19
#define MAX_WAKEUP_STEP 19

/*delay,jump_end,
pmic_pwr_on, sys_bg_on, sys_pwr_on, hsi_pll_bg_on,
hsi_pwr_on, hsi_on, hse_on,
pll0_clk_pwr_on, pll1_clk_pwr_on,pll2_clk_pwr_on,
pll0_clk_on, pll1_clk_on,pll2_clk_on,
pll0_clk_cg_on, pll1_clk_cg_on,pll2_clk_cg_on,
sys_iso_off_p,sys_pu_rst_n */
/*
 * PMU command sequences for entering stop mode (sleep steps) and
 * waking up from stop mode (wakeup steps).
 */
PMU_CmdSeq_t EnterStopModeSleepSeq[4] =
{
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,1,1,1 ,0,0,0, 1,1),/*step1:  PLL cg off*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,0,0,0 ,0,0,0, 1,1),/*step2:  PLL en off*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 0,0,0 ,0,0,0 ,0,0,0, 1,1),/*step3:  PLL pwr off*/
    __PMU_SEQ(0x00,1, 0,1,1,1, 1,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,1),/*step4:  HSI/HSE en off*/

};

PMU_CmdSeq_t ExitStopModeWakeupSeq[4] =
{
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 0,0,0 ,0,0,0 ,0,0,0, 1,1),/*step1:  HSI/HSE en on*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,0,0,0 ,0,0,0, 1,1),/*step2:  PLL pwr on*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,1,1,1 ,0,0,0, 1,1),/*step3:  PLL en on*/
    __PMU_SEQ(0x00,1, 0,1,1,1, 1,1,1, 1,1,1 ,1,1,1 ,1,1,1, 1,1),/*step4:  PLL cg on*/
};

/*
 * PMU command sequences for entering standby mode (sleep steps) and
 * waking up from standby mode (wakeup steps).
 */
PMU_CmdSeq_t EnterStandbyModeSleepSeq[8] =
{
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,1,1,1 ,1,1,1, 1,0),/*step1:  sys pu rst assert*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,1, 1,1,1 ,1,1,1 ,0,0,0, 1,0),/*step2:  PLL cg off*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,0,0, 1,1,1 ,0,0,0 ,0,0,0, 1,0),/*step3:  PLL/HSI/HSE en off*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step4:  PLL/HSI/HSE pwr off*/
    __PMU_SEQ(0x00,0, 0,1,1,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step5:  hsi_pll_bg off*/
    __PMU_SEQ(0x00,0, 0,1,1,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 0,0),/*step6:  sys iso assert*/
    __PMU_SEQ(0x00,0, 0,1,0,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 0,0),/*step7:  sys pwr off*/
    __PMU_SEQ(0x05,1, 0,0,0,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 0,0),/*step8(end):  sys bg off*/
};

PMU_CmdSeq_t ExitStandbyModeWakeupSeq[7] =
{
    __PMU_SEQ(0x05,0, 0,1,0,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 0,0),/*step1:  sys bg on*/
    __PMU_SEQ(0x00,0, 0,1,1,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 0,0),/*step2:  sys pwr on*/
    __PMU_SEQ(0x00,0, 0,1,1,0, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step3:  sys iso de-assert*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 0,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step4:  HSI_PLL bg on*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,0,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step5:  HSI pwr on*/
    __PMU_SEQ(0x00,0, 0,1,1,1, 1,1,0, 0,0,0 ,0,0,0 ,0,0,0, 1,0),/*step6:  HSI en on*/
    __PMU_SEQ(0x00,1, 0,1,1,1, 1,1,0, 0,0,0 ,0,0,0 ,0,0,0, 1,1),/*step7(end):  sys pu rst de-assert*/
};

/**
  * \brief       Enter sleep mode using WFI or WFE.
  * \param[in]   sleepmodecmd: WFI_CMD or WFE_CMD.
  */
void PMU_ToSleepMode(uint8_t sleepmodecmd)
{
    /* clear sleepdeep bit of RISC-V system control register */
    __RV_CSR_CLEAR(CSR_WFE, WFE_WFE);

    /* select WFI or WFE command to enter sleep mode */
    if(WFI_CMD == sleepmodecmd){
        __WFI();
    }else{
        __disable_irq();
    __WFE();
        __enable_irq();
    }
}

/**
  * \brief       Enter stop mode using WFI or WFE.
  * \param[in]   sleepmodecmd: WFI_CMD or WFE_CMD.
  * \note        Programs the wakeup and sleep command sequences into PMUWAKEUP0/PMUSLEEP0,
  *              sets PMUSLEEP to 0x01, sets CSR_SLEEPVALUE and executes WFI or WFE.
  */
void PMU_ToStopMode(uint8_t sleepmodecmd)
{
    int i;
    uint32_t val = 0;

    for(i=0;i<STOP_WAKEUP_STEP;i++)
    {
        memcpy(&val,&ExitStopModeWakeupSeq[i], sizeof(val));
        PMU_Write(PMUWAKEUP0 + i*4,val);
    }
    /* Clear jump_end in the last wakeup sequence slot */
    val &= ~(1<<31);
    PMU_Write(PMUWAKEUP0 + (MAX_WAKEUP_STEP-1)*4,val);
    for(i=0;i<STOP_SLEEP_STEP;i++)
    {
        memcpy(&val,&EnterStopModeSleepSeq[i], sizeof(val));;
        PMU_Write(PMUSLEEP0 + i*4, val);
    }
    /* Clear jump_end in the last sleep sequence slot */
    val &= ~(1<<31);
    PMU_Write(PMUSLEEP0 + (MAX_SLEEP_STEP-1)*4,val);
    /* Trigger the stop mode sequence */
    PMU_Write(PMUSLEEP, 0x01);

    /* set CSR_SLEEPVALUE bit of RISC-V system control register */
	__RV_CSR_SET(CSR_SLEEPVALUE, 0x01);

    /* select WFI or WFE command to enter sleep mode */
    if(WFI_CMD == sleepmodecmd){
        __WFI();
    }else{
        __disable_irq();
        __WFE();
        __enable_irq();
    }

}
/**
  * \brief       Enter standby mode using WFI.
  * \note        Programs the wakeup and sleep command sequences into PMUWAKEUP0/PMUSLEEP0,
  *              sets PMUSLEEP to 0x03, sets CSR_SLEEPVALUE and executes WFI.
  */
void PMU_ToStandbyMode()
{
    int i;
    uint32_t val = 0;

    for(i=0;i<STANDBY_WAKEUP_STEP;i++)
    {
        memcpy(&val,&ExitStandbyModeWakeupSeq[i], sizeof(val));
        PMU_Write(PMUWAKEUP0 + i*4,val);
    }
     /* Clear jump_end in the last wakeup sequence slot */
     val &= ~(1<<31);
    PMU_Write(PMUWAKEUP0 + (MAX_WAKEUP_STEP-1)*4,val);
    for(i=0;i<STANDBY_SLEEP_STEP;i++)
    {
        memcpy(&val,&EnterStandbyModeSleepSeq[i], sizeof(val));
        PMU_Write(PMUSLEEP0 + i*4,val);
    }
    /* Clear jump_end in the last sleep sequence slot */
    val &= ~(1<<31);
    PMU_Write(PMUSLEEP0 + (MAX_SLEEP_STEP-1)*4,val);
    /* Trigger the standby mode sequence */
    PMU_Write(PMUSLEEP, 0x03);

     __RV_CSR_SET(CSR_SLEEPVALUE, 0x01);
    __WFI();

}
