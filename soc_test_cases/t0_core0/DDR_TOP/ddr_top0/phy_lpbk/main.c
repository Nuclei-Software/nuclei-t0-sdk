#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_soc.h"
#include "ddr4_1600_basic.h"

// #define SW_HALF_CLK_MODE
#define DDR4_LPBK_EN

#define dll_on_bit_ofst                               0
#define dev_drv_bit_ofst                              1
#define rtt_nom_bit_ofst                              8
#define rtt_wr_bit_ofst                               9
#define rtt_park_bit_ofst                             6
#define dq_vref_init_val_bit_ofst                     0

void main(void)
{
#if DDR_DBG_EN == 1
    #ifdef MISC_HAS_SYS_UDMA_HAS_CLK
    sys_udma_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_SYS_UDMA_RST
    sys_udma_set_rst(DISABLE);
    sys_udma_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_SYS_UDMA_CLK_DIV
    sys_udma_clk_div(0);
    #endif
    #if defined(__CCM_PRESENT) && __CCM_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
#endif

    uint32_t ddr_pll_freq_val = 300;
    uint32_t ddr_pll_freq;
    if (ddr_pll_freq_val > 1550)
    {
        ddr_pll_freq_val = 1600;
        ddr_pll_freq = DDR_PLL_1600MHZ;
    }
    else if (ddr_pll_freq_val > 1450)
    {
        ddr_pll_freq_val = 1504;
        ddr_pll_freq = DDR_PLL_1504MHZ;
    }
    else if (ddr_pll_freq_val > 1350)
    {
        ddr_pll_freq_val = 1400;
        ddr_pll_freq = DDR_PLL_1400MHZ;
    }
    else if (ddr_pll_freq_val > 1250)
    {
        ddr_pll_freq_val = 1304;
        ddr_pll_freq = DDR_PLL_1304MHZ;
    }
    else if (ddr_pll_freq_val > 1150)
    {
        ddr_pll_freq_val = 1200;
        ddr_pll_freq = DDR_PLL_1200MHZ;
    }
    else if (ddr_pll_freq_val > 1050)
    {
        ddr_pll_freq_val = 1104;
        ddr_pll_freq = DDR_PLL_1104MHZ;
    }
    else if (ddr_pll_freq_val > 950)
    {
        ddr_pll_freq_val = 1000;
        ddr_pll_freq = DDR_PLL_1000MHZ;
    }
    else if (ddr_pll_freq_val > 850)
    {
        ddr_pll_freq_val = 900;
        ddr_pll_freq = DDR_PLL_900MHZ;
    }
    else if (ddr_pll_freq_val > 750)
    {
        ddr_pll_freq_val = 800;
        ddr_pll_freq = DDR_PLL_800MHZ;
    }
    else if (ddr_pll_freq_val > 650)
    {
        ddr_pll_freq_val = 700;
        ddr_pll_freq = DDR_PLL_700MHZ;
    }
    else if (ddr_pll_freq_val > 550)
    {
        ddr_pll_freq_val = 600;
        ddr_pll_freq = DDR_PLL_600MHZ;
    }
    else if (ddr_pll_freq_val > 450)
    {
        ddr_pll_freq_val = 500;
        ddr_pll_freq = DDR_PLL_500MHZ;
    }
    else if (ddr_pll_freq_val > 350)
    {
        ddr_pll_freq_val = 400;
        ddr_pll_freq = DDR_PLL_400MHZ;
    }
    else {
        ddr_pll_freq_val = 300;
        ddr_pll_freq = DDR_PLL_300MHZ;
    }

    uint32_t cs_map = 0x1;
    uint32_t train_dbg_mode = 0;
    uint32_t wrlvl_en = 1;
    uint32_t gtlvl_en = 1;
    uint32_t rdlvl_en = 1;
    uint32_t wdqlvl_en = 1;

#ifndef CFG_SIMULATION
    uint32_t dev_srf_en = 1;
    uint32_t dev_pwd_en = 0;
#else
    uint32_t dev_srf_en = 1;
    uint32_t dev_pwd_en = 0;
#endif
    uint32_t dev_srf_gap = 0x80;
    uint32_t dev_pwd_gap = 0x40;

    uint32_t dll_on = 1;
    uint32_t dev_drv = 0;
    uint32_t rtt_nom = 0;
    uint32_t rtt_wr = ddr_pll_freq_val > 800 ? 0x4 : 0x0;
    uint32_t rtt_park = 0;
    uint32_t dq_vref_init_val = 0x8;
#ifndef CFG_SIMULATION
    uint32_t dq_vref_st = rtt_wr == 0 ? 0x40 : 0x0;
    uint32_t dq_vref_ed = rtt_wr == 0 ? 0x72 : 0x32;
    uint32_t dq_vref_step= 0x4;
#else
    uint32_t dq_vref_st = 0x4c;
    uint32_t dq_vref_ed = 0x50;
    uint32_t dq_vref_step= 0x7;
#endif
    uint32_t dq_vref_win_wght = 1;
    uint32_t dq_vref_best_wght = 63;

    uint32_t slewp = 0x0;
    uint32_t slewn = 0x0;
    uint32_t ac_vref_en = 1;
    uint32_t ac_vrefsel = 0x80;
    uint32_t ac_enslicep = 0x8;
    uint32_t ac_enslicen = 0x8;
    uint32_t wr_enslicep = 0x8;
    uint32_t wr_enslicen = 0x8;
    uint32_t rd_enslicep = 0x1;
    uint32_t rd_enslicen = 0x1;
    uint32_t rd_tsel_en = 0;//ddr_pll_freq_val > 800 ? 1 : 0;
#ifndef CFG_SIMULATION
    uint32_t vrefsel = 0x8080;
#else
    uint32_t vrefsel = 0x7878;
#endif
    uint32_t vref_stb_time = (uint32_t)(4000.0 / (1000.0 / ((float)ddr_pll_freq_val / 4.0)));
    uint32_t t_refi_val_x32 = (uint32_t)(7800.0 / (1000.0 / ((float)ddr_pll_freq_val / 4.0)) / 32.0);

    uint32_t wrlvl_all_dq_en = 1;
    uint32_t wrlvl_capt_cnt = 2;
    uint32_t wrlvl_dly_step = 0x4;
    uint32_t wrlvl_eval = 0x000;

    uint32_t gtlvl_start = 0x0;
    uint32_t gtlvl_dly = 0x1803;
    uint32_t gtlvl_capt_cnt = 2;
    uint32_t gtlvl_dly_step = 0x4;

    uint32_t rddq_dly_enc = 0x0;
    uint32_t rddqs_r_dly = 0x80;
    uint32_t rddqs_f_dly = 0x80;
    uint32_t rdlvl_capt_cnt = 2;
    uint32_t rdlvl_dly_step = 0x4;
    uint32_t rdlvl_bit_mask = 0x100;
    uint32_t rdlvl_dq_deskew_en = 1;
    uint32_t rdlvl_vref_train_en = 1;

    uint32_t wdqlvl_win_siz_thr = 0x40;
    uint32_t wdqlvl_fdly_step = 0x4;
    uint32_t wdqlvl_cdly_step = 0x8;
    uint32_t wdqlvl_bit_mask = 0x100;
    uint32_t wdqlvl_slv_dly_start = 0x200;
    uint32_t wdqlvl_left_abrt_thr = 0x500;
    uint32_t wdqlvl_te_jump_step = 0x40;
    uint32_t wdqlvl_bst_len = 3;

    uint32_t dis_srx_zqcl = 1;
    uint32_t dis_auto_zq = 1;
    uint32_t dis_srx_ctrlupd = 1;
    uint32_t dis_auto_ctrlupd = 1;
    uint32_t phyupd_en = 0;
    uint32_t fc_retrain_en = 0;

#ifndef CFG_SIMULATION
    uint32_t init_pad_cal_en = 1;
#else
    uint32_t init_pad_cal_en = 0;
#endif
    uint32_t intrvl_pad_cal_en = 0;
    uint32_t pvt_cal_intrvl = 0x12;
    uint32_t pad_cal_wait_cyc = 0x80;
    uint32_t pvt_code = 0x0f0f;


    pwr_ddr_top0_power_on();
    ddr_top0_clk_en(ENABLE);
    ddr_top0_set_rst(DISABLE);
    ddr_top0_set_rst(ENABLE);
    ddr_pll_cfg(ddr_pll_freq);

    REG32(DDR_CTRL_BASE+XDC_MODE_CFG_OFFSET) =
            XDC_MODE_CFG_RANK_MAP(cs_map) |
            XDC_MODE_CFG_DEV_TYPE(0x1) |
            XDC_MODE_CFG_DDR_BST_LEN(0x4) |
            XDC_MODE_CFG_GRD_EN_VAL(0) |
            XDC_MODE_CFG_DLL_OFF_VAL(0) |
            XDC_MODE_CFG_BC_EN_VAL(0) |
            XDC_MODE_CFG_DDR_TYPE(0x1) |
            XDC_MODE_CFG_INIT_STATE(0x3);

    REG32(DDR_CTRL_BASE+XDC_ZQC_CTRL_OFFSET) =
            XDC_ZQC_CTRL_DIS_SRX_ZQCL_VAL(dis_srx_zqcl) |
            XDC_ZQC_CTRL_DIS_AUTO_ZQ_VAL(dis_auto_zq);

    REG32(DDR_CTRL_BASE+XDC_DFI_LP_CTRL_OFFSET) =
            XDC_DFI_LP_CTRL_MPS_DFI_LP_EN_VAL(0) |
            XDC_DFI_LP_CTRL_PWD_DFI_LP_EN_VAL(0) |
            XDC_DFI_LP_CTRL_SRF_DFI_LP_EN_VAL(0);

    REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET) =
            XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MAX(0xf) |
            XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MIN(4) |
            XDC_DFI_CTRLUPD0_DIS_SRX_CTRLUPD_VAL(dis_srx_ctrlupd) |
            XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_VAL(dis_auto_ctrlupd);

    REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD1_OFFSET) =
            XDC_DFI_CTRLUPD1_MIN_CTRLUPD_INTRVL(0x20) |
            XDC_DFI_CTRLUPD1_MAX_CTRLUPD_INTRVL(0x40);

    REG32(DDR_CTRL_BASE+XDC_DFI_PHYUPD_OFFSET) = XDC_DFI_PHYUPD_EN_DFI_PHYUPD_VAL(phyupd_en);

    REG32(DDR_CTRL_BASE+XDC_DFI_PHYMSTR_OFFSET) = XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_VAL(0);

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG0_F0_OFFSET) =
            XDC_DDR_TMG0_F0_T_FAW(ddrc_tFAW) |
            XDC_DDR_TMG0_F0_T_RAS_MIN(ddrc_tRAS_min) |
            XDC_DDR_TMG0_F0_T_RAS_MAX(ddrc_tRAS_max) |
            XDC_DDR_TMG0_F0_T_WR2PRE(ddrc_tWR2PRE) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG1_F0_OFFSET) =
            XDC_DDR_TMG1_F0_T_XP(ddrc_tXP) |
            XDC_DDR_TMG1_F0_T_RC(ddrc_tRC) |
            XDC_DDR_TMG1_F0_T_RD2PRE(ddrc_tRD2PRE) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG2_F0_OFFSET) =
            XDC_DDR_TMG2_F0_T_WR2RD(ddrc_tWR2RD_L) |
            XDC_DDR_TMG2_F0_T_WR_LAT(ddrc_tWRLAT) |
            XDC_DDR_TMG2_F0_T_RD2WR(ddrc_tRD2WR) |
            XDC_DDR_TMG2_F0_T_RD_LAT(ddrc_tRDLAT) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG3_F0_OFFSET) =
            XDC_DDR_TMG3_F0_T_MRD(ddrc_tMRD) |
            XDC_DDR_TMG3_F0_T_MOD(ddrc_tMOD) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG4_F0_OFFSET) =
            XDC_DDR_TMG4_F0_T_RRD(ddrc_tRRD_L) |
            XDC_DDR_TMG4_F0_T_RCD(ddrc_tRCD) |
            XDC_DDR_TMG4_F0_T_RP(ddrc_tRP) |
            XDC_DDR_TMG4_F0_T_CCD(ddrc_tCCD_L) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG5_F0_OFFSET) =
            XDC_DDR_TMG5_F0_T_CKE(ddrc_tCKE) |
            XDC_DDR_TMG5_F0_T_CKESR(ddrc_tCKESR) |
            XDC_DDR_TMG5_F0_T_CKSRE(ddrc_tCKSRE) |
            XDC_DDR_TMG5_F0_T_CKSRX(ddrc_tCKSRX) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG6_F0_OFFSET) =
            XDC_DDR_TMG6_F0_T_XS(ddrc_tXS) |
            XDC_DDR_TMG6_F0_T_XS_ABORT(ddrc_tXS_ABORT) |
            XDC_DDR_TMG6_F0_T_XS_FAST(ddrc_tXS_FAST) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG7_F0_OFFSET) =
            XDC_DDR_TMG7_F0_T_WR_MPR(ddrc_tWR_MPR) |
            XDC_DDR_TMG7_F0_T_MRD_PDA(ddrc_tMRD_PDA) |
            XDC_DDR_TMG7_F0_T_XS_DLL(ddrc_tXSDLL) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG8_F0_OFFSET) =
            XDC_DDR_TMG8_F0_T_RRD_S(ddrc_tRRD_S) |
            XDC_DDR_TMG8_F0_T_CCD_S(ddrc_tCCD_S) |
            XDC_DDR_TMG8_F0_T_WR2RD_S(ddrc_tWR2RD_S) |
            XDC_DDR_TMG8_F0_WR_PRE_VAL(phy_db_f_tmg__wr_preamble) ;

    REG32(DDR_CTRL_BASE+XDC_DDR_TMG10_F0_OFFSET) =
            XDC_DDR_TMG10_F0_T_CKMPE(ddrc_tCKMPE) |
            XDC_DDR_TMG10_F0_T_MPX_S(ddrc_tMPX_S) |
            XDC_DDR_TMG10_F0_T_MPX_LH(ddrc_tMPX_LH) |
            XDC_DDR_TMG10_F0_T_XMP_DLL(ddrc_tXMPDLL) ;

    REG32(DDR_CTRL_BASE+XDC_ZQC_TMG0_F0_OFFSET) =
            XDC_ZQC_TMG0_F0_T_ZQCS(ddrc_tZQCS) |
            XDC_ZQC_TMG0_F0_T_ZQOPER(ddrc_tZQOPER) ;

    REG32(DDR_CTRL_BASE+XDC_ZQC_TMG1_F0_OFFSET) =
            XDC_ZQC_TMG1_F0_T_ZQCS_INT(0x10000) ;

    REG32(DDR_CTRL_BASE+XDC_DFI_TMG0_F0_OFFSET) =
            XDC_DFI_TMG0_F0_DFI_TPHY_WRLAT(ddrc_t_phy_wrlat) |
            XDC_DFI_TMG0_F0_DFI_TPHY_WRDATA(ddrc_t_phy_wrdata) |
            XDC_DFI_TMG0_F0_DFI_T_RDDATA_EN(ddrc_t_rdata_en) |
            XDC_DFI_TMG0_F0_DFI_T_CTRL_DELAY(ddrc_t_ctrl_delay) |
            XDC_DFI_TMG0_F0_DFI_T_CMD_LAT(ddrc_t_cmd_lat) ;

    REG32(DDR_CTRL_BASE+XDC_DFI_TMG1_F0_OFFSET) =
            XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_ENABLE(0x4) |
            XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_DISABLE(0x4) |
            XDC_DFI_TMG1_F0_DFI_T_WRDATA_DELAY(ddrc_t_wrdata_delay) |
            XDC_DFI_TMG1_F0_DFI_T_PARIN_LAT(0x0) ;

    REG32(DDR_CTRL_BASE+XDC_DFI_TMG2_F0_OFFSET) =
            XDC_DFI_TMG2_F0_DFI_TPHY_WRCSLAT(ddrc_t_phy_wrcslat) |
            XDC_DFI_TMG2_F0_DFI_TPHY_RDCSLAT(ddrc_t_phy_rdcslat) ;

    REG32(DDR_CTRL_BASE+XDC_REF_TMG0_F0_OFFSET) =
            XDC_REF_TMG0_F0_REF_BURST(0x4) |
            XDC_REF_TMG0_F0_REF_GAP(0x10) |
            XDC_REF_TMG0_F0_REF_THR(0x2) |
            XDC_REF_TMG0_F0_FGR_MODE(0) ;

    REG32(DDR_CTRL_BASE+XDC_REF_TMG1_F0_OFFSET) =
            XDC_REF_TMG1_F0_T_RFC_MIN(ddrc_tRFC) |
            XDC_REF_TMG1_F0_T_REFI_X1_SEL_VAL(0x0) |
            XDC_REF_TMG1_F0_T_REFI_VAL(t_refi_val_x32) ;

    REG32(DDR_CTRL_BASE+XDC_RANK_TMG0_F0_OFFSET) =
            XDC_RANK_TMG0_F0_DIFF_RANK_RD_GAP(ddrc_t_phy_rdcsgap) |
            XDC_RANK_TMG0_F0_DIFF_RANK_WR_GAP(ddrc_t_phy_wrcsgap) |
            XDC_RANK_TMG0_F0_DIFF_RANK_T_WR2RD(ddrc_tWR2RD_DR) ;

    REG32(DDR_CTRL_BASE+XDC_ODT_TMG_F0_OFFSET) =
            XDC_ODT_TMG_F0_RD_ODT_DELAY(ddrc_rd_odt_delay) |
            XDC_ODT_TMG_F0_RD_ODT_HOLD(ddrc_rd_odt_hold) |
            XDC_ODT_TMG_F0_WR_ODT_DELAY(ddrc_wr_odt_delay) |
            XDC_ODT_TMG_F0_WR_ODT_HOLD(ddrc_wr_odt_hold) ;

    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP0_OFFSET)  = DDRC_CIF2DEV_AMAP0_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP1_OFFSET)  = DDRC_CIF2DEV_AMAP1_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP2_OFFSET)  = DDRC_CIF2DEV_AMAP2_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP3_OFFSET)  = DDRC_CIF2DEV_AMAP3_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP4_OFFSET)  = DDRC_CIF2DEV_AMAP4_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP5_OFFSET)  = DDRC_CIF2DEV_AMAP5_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP6_OFFSET)  = DDRC_CIF2DEV_AMAP6_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP7_OFFSET)  = DDRC_CIF2DEV_AMAP7_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP8_OFFSET)  = DDRC_CIF2DEV_AMAP8_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP9_OFFSET)  = DDRC_CIF2DEV_AMAP9_VAL;
    REG32(DDR_CTRL_BASE+XDC_CIF2DEV_AMAP10_OFFSET) = DDRC_CIF2DEV_AMAP10_VAL;

    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) =
            XDC_DDR_LP_CTRL_SPD_EN_VAL(0) |
            XDC_DDR_LP_CTRL_SRF_GAP(dev_srf_gap) |
            XDC_DDR_LP_CTRL_PWD_GAP(dev_pwd_gap) |
            XDC_DDR_LP_CTRL_SRF_TRG_VAL(1) |
            XDC_DDR_LP_CTRL_DRAM_CLK_DIS_VAL(0) |
            XDC_DDR_LP_CTRL_PWD_EN_VAL(dev_pwd_en) |
            XDC_DDR_LP_CTRL_SRF_EN_VAL(dev_srf_en);

    REG32(DDR_CTRL_BASE+XDC_REF_CTRL_OFFSET) =
            XDC_REF_CTRL_SRX_REF_NUM(0x1);

    REG32(DDR_CTRL_BASE+XDC_DBI_CTRL_OFFSET) =
            XDC_DBI_CTRL_DM_EN_VAL(1) |
            XDC_DBI_CTRL_DBI_MODE_VAL(0x0) |
            XDC_DBI_CTRL_WR_DBI_EN_VAL(0) |
            XDC_DBI_CTRL_RD_DBI_EN_VAL(0) ;

    REG32(DDR_CTRL_BASE+XDC_SCHD_CTRL_OFFSET) =
            XDC_SCHD_CTRL_PGC_TIME(0x20) |
            XDC_SCHD_CTRL_RW_SWITCH_GAP(0x10) |
            XDC_SCHD_CTRL_PGC_EN_VAL(0) |
            XDC_SCHD_CTRL_PRF_WR_VAL(0);

    REG32(DDR_CTRL_BASE+XDC_RDCAM_CTRL_OFFSET) =
            XDC_RDCAM_CTRL_RD_RUN_LEN(0x20) |
            XDC_RDCAM_CTRL_RD_MAX_STR(0x40);

    REG32(DDR_CTRL_BASE+XDC_WRCAM_CTRL_OFFSET) =
            XDC_WRCAM_CTRL_WR_RUN_LEN(0x20) |
            XDC_WRCAM_CTRL_WR_MAX_STR(0x40);

    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) =
            XDC_DFI_INIT_DFI_FREQUENCY(0x0) |
            XDC_DFI_INIT_DFI_DATA_CS_POLARITY_VAL(0) |
            XDC_DFI_INIT_START_VAL(0) |
            XDC_DFI_INIT_TRG_DDR_INIT_VAL(0);

    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) =
            XDC_MISC_CTRL0_CAM_OOO_EN_VAL(1) |
            XDC_MISC_CTRL0_REG_INIT_DONE_VAL(1);

    REG32(DDR_PHY_BASE+TOP_GNRL_DDR_TYPE_OFFSET) =
#if 1 // TODO #ifdef DDR4_LPBK_EN
            TOP_GNRL_DDR_TYPE_DDR4_VAL(1);
#else
            TOP_GNRL_DDR_TYPE_LP4_VAL(1);
#endif

    REG32(DDR_PHY_BASE+TOP_GNRL_HM_DIS_CFG_OFFSET) =
            TOP_GNRL_HM_DIS_CFG_AC_DISABLE(0x0) |
            TOP_GNRL_HM_DIS_CFG_DB_DISABLE(0x0);

    REG32(DDR_PHY_BASE+TOP_GNRL_MISC_CFG_OFFSET) =
            TOP_GNRL_MISC_CFG_DS_LS_THR(8) |
            TOP_GNRL_MISC_CFG_DATA_CS_POLRTY_INV_VAL(1);

    REG32(DDR_PHY_BASE+TOP_GNRL_PAD_CAL_CFG_OFFSET) =
            TOP_GNRL_PAD_CAL_CFG_WAIT_CYC(pad_cal_wait_cyc) |
            TOP_GNRL_PAD_CAL_CFG_INTRVL_CAL_EN_VAL(intrvl_pad_cal_en) |
            TOP_GNRL_PAD_CAL_CFG_INIT_CAL_EN_VAL(init_pad_cal_en);

    if (init_pad_cal_en == 0)
    {
        REG32(DDR_PHY_BASE+TOP_GNRL_NXT_IO_PVT_CODE_OFFSET) = pvt_code;
        REG32(DDR_PHY_BASE+TOP_GNRL_CUR_IO_PVT_CODE_OFFSET) = pvt_code;
    }

    REG32(DDR_PHY_BASE+TOP_PAD_FUNC_SLEW_CFG_OFFSET) =
            TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_N(slewn) |
            TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_P(slewp) |
            TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_N(slewn) |
            TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_P(slewp) |
            TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_N(slewn) |
            TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_P(slewp);

    REG32(DDR_PHY_BASE+TOP_PAD_FUNC_TSEL_CFG_OFFSET) =
            TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_N(ac_enslicen) |
            TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_P(ac_enslicep);

    REG32(DDR_PHY_BASE+TOP_PAD_FUNC_MISC_PAD_CFG_OFFSET) =
            TOP_PAD_FUNC_MISC_PAD_CFG_DB_VREF_GEN_EN_VAL(1) |
            TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREFSEL(ac_vrefsel) |
            TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREF_GEN_EN_VAL(ac_vref_en);

    REG32(DDR_PHY_BASE+TOP_GNRL_TOP_F0_TMG_OFFSET) =
            TOP_GNRL_TOP_F0_TMG_PER_RANK_DIS_VAL(0) |
            TOP_GNRL_TOP_F0_TMG_CAL_INTRVL(pvt_cal_intrvl) |
            TOP_GNRL_TOP_F0_TMG_CAL_CLK_DIV_SEL(phy_top_f_tmg__cal_clk_div_sel) |
            TOP_GNRL_TOP_F0_TMG_T_CKSRE(phy_top_f_tmg__t_cksre);

    REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*5+ACS4_AF_AC_GNRL_CFG_OFFSET) = 0x8;

    REG32(DDR_PHY_ACS4_ALL_BASE+ACS4_AF_AC_PAD_TSEL_OFFSET) =
            ACS4_AF_AC_PAD_TSEL_TSEL_P(ac_enslicep) |
            ACS4_AF_AC_PAD_TSEL_TSEL_N(ac_enslicen);

#ifdef SW_HALF_CLK_MODE
    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_SW_CTRL_CFG_OFFSET) =
            DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_HALF_CLK_MODE_VAL(1);
#endif

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_GNRL_CFG_OFFSET) =
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQ_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_GT_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQ_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQS_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_CS_MAP(cs_map) |
#ifdef DDR4_LPBK_EN
            DBYTE_AF_DB_GNRL_CFG_DDR4_VAL(1) |
#else
            DBYTE_AF_DB_GNRL_CFG_LP4_VAL(1) |
#endif
            DBYTE_AF_DB_GNRL_CFG_BIT_MASK(0x0);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_LVL_COM_CFG_OFFSET) =
            DBYTE_AF_DB_LVL_COM_CFG_DBG_MODE_VAL(train_dbg_mode) |
            DBYTE_AF_DB_LVL_COM_CFG_UPDT_WAIT_CYC(4);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_WRLVL_CFG_OFFSET) =
            DBYTE_AF_DB_WRLVL_CFG_ALL_DQ_VAL(wrlvl_all_dq_en) |
            DBYTE_AF_DB_WRLVL_CFG_DLY_STEP(wrlvl_dly_step) |
            DBYTE_AF_DB_WRLVL_CFG_CAPT_CNT(wrlvl_capt_cnt);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_GTLVL_CFG_OFFSET) =
            DBYTE_AF_DB_GTLVL_CFG_RESP_WAIT_CYC(0xf) |
            DBYTE_AF_DB_GTLVL_CFG_DLY_STEP(gtlvl_dly_step) |
            DBYTE_AF_DB_GTLVL_CFG_CAPT_CNT(gtlvl_capt_cnt);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_RDLVL_CFG0_OFFSET) =
            DBYTE_AF_DB_RDLVL_CFG0_MAX_DQS_DLY(0x1ff) |
            DBYTE_AF_DB_RDLVL_CFG0_VREF_PER_FREQ_EN_VAL(1) |
            DBYTE_AF_DB_RDLVL_CFG0_DQ_DESKEW_EN_VAL(rdlvl_dq_deskew_en) |
            DBYTE_AF_DB_RDLVL_CFG0_RDLVL_BIT_MASK(rdlvl_bit_mask) |
            DBYTE_AF_DB_RDLVL_CFG0_DLY_STEP(rdlvl_dly_step) |
            DBYTE_AF_DB_RDLVL_CFG0_CAPT_CNT(rdlvl_capt_cnt);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_WDQLVL_CFG0_OFFSET) =
            DBYTE_AF_DB_WDQLVL_CFG0_WIN_SIZ_THR(wdqlvl_win_siz_thr) |
            DBYTE_AF_DB_WDQLVL_CFG0_FDLY_STEP(wdqlvl_fdly_step) |
            DBYTE_AF_DB_WDQLVL_CFG0_CDLY_STEP(wdqlvl_cdly_step) |
            DBYTE_AF_DB_WDQLVL_CFG0_WDQLVL_BIT_MASK(wdqlvl_bit_mask) |
            DBYTE_AF_DB_WDQLVL_CFG0_WRDQ_TRAIN_EN_VAL(1);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_WDQLVL_CFG1_OFFSET) =
            DBYTE_AF_DB_WDQLVL_CFG1_TE_JUMP_STEP(wdqlvl_te_jump_step) |
            DBYTE_AF_DB_WDQLVL_CFG1_LEFT_ABRT_THR(wdqlvl_left_abrt_thr) |
            DBYTE_AF_DB_WDQLVL_CFG1_SLV_DLY_START(wdqlvl_slv_dly_start);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_TSEL_CFG_OFFSET) =
            DBYTE_AF_DB_TSEL_CFG_WR_TSEL_VAL((wr_enslicen << 4) | wr_enslicep) |
            DBYTE_AF_DB_TSEL_CFG_RD_TSEL_VAL((rd_enslicen << 4) | rd_enslicep) |
            DBYTE_AF_DB_TSEL_CFG_RD_TSEL_EN_VAL(rd_tsel_en);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_DB_F0_TMG_OFFSET) =
            DBYTE_FX_DB_F0_TMG_WRLVL_RESP_WAIT_CYC(0x20) |
            DBYTE_FX_DB_F0_TMG_RD_POSTAMBLE_VAL(phy_db_f_tmg__rd_postamble) |
            DBYTE_FX_DB_F0_TMG_RD_PREAMBLE_VAL(phy_db_f_tmg__rd_preamble) |
            DBYTE_FX_DB_F0_TMG_WR_POSTAMBLE_VAL(phy_db_f_tmg__wr_postamble) |
            DBYTE_FX_DB_F0_TMG_WR_PREAMBLE_VAL(phy_db_f_tmg__wr_preamble) |
            DBYTE_FX_DB_F0_TMG_RD_FIFO_DLY(phy_db_f_tmg__rd_fifo_dly) |
            DBYTE_FX_DB_F0_TMG_TSEL_DLY(phy_db_f_tmg__tsel_dly) |
            DBYTE_FX_DB_F0_TMG_IE_DLY(phy_db_f_tmg__ie_dly);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_DB_F0_TMG1_OFFSET) =
            DBYTE_FX_DB_F0_TMG1_RD_TSEL_TMG(phy_db_f_tmg1__rd_tsel_tmg) |
            DBYTE_FX_DB_F0_TMG1_IE_TMG(phy_db_f_tmg1__ie_tmg) |
            DBYTE_FX_DB_F0_TMG1_DQS_OE_TMG(phy_db_f_tmg1__dqs_oe_tmg) |
            DBYTE_FX_DB_F0_TMG1_OE_TMG(phy_db_f_tmg1__oe_tmg);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_DB_F0_VREF_CFG_OFFSET) =
            DBYTE_FX_DB_F0_VREF_CFG_VREF_STABLE_TIME(vref_stb_time) |
#ifndef CFG_SIMULATION
            DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ST_PT(0x0) |
            DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ED_PT(0x9f) |
#else
            DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ST_PT(0x78) |
            DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ED_PT(0x80) |
#endif
    DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_EN_VAL(rdlvl_vref_train_en);

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_DB_F0_VREFSEL_CFG_OFFSET) = vrefsel;

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_OFFSET) = wrlvl_eval;
    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_OFFSET) = gtlvl_start;
    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_OFFSET) = gtlvl_dly;

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_OFFSET) = wrlvl_eval;
    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_OFFSET) = gtlvl_start;
    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_OFFSET) = gtlvl_dly;

    REG32(DDR_PHY_IDT_BASE+IDT_GNRL_GNRL_CFG_OFFSET) =
            IDT_GNRL_GNRL_CFG_SKIP_INITIAL_TRAIN_VAL(0) |
            IDT_GNRL_GNRL_CFG_CHG_CS_DR_LVL_VAL(1) |
            IDT_GNRL_GNRL_CFG_POSTPONE_REF(4) |
            IDT_GNRL_GNRL_CFG_INIT_STATE_VAL(1) |
            IDT_GNRL_GNRL_CFG_FREQ_MAP(1) |
            IDT_GNRL_GNRL_CFG_CS_MAP(cs_map);

    REG32(DDR_PHY_IDT_BASE+IDT_GNRL_TRAIN_STEP_CFG_OFFSET) =
            IDT_GNRL_TRAIN_STEP_CFG_F0_WDQLVL_EN_VAL(wdqlvl_en) |
            IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_EN_VAL(rdlvl_en) |
            IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_GATE_EN_VAL(gtlvl_en) |
            IDT_GNRL_TRAIN_STEP_CFG_F0_WRLVL_EN_VAL(wrlvl_en);

    REG32(DDR_PHY_IDT_BASE+IDT_GNRL_TRAIN_MISC_CFG_OFFSET) =
            IDT_GNRL_TRAIN_MISC_CFG_LVL_MAX_TMR_EN_VAL(1) |
            IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MODE_VAL(0) |
            IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MAP(0x0) |
            IDT_GNRL_TRAIN_MISC_CFG_QOFF_B4_WRLVL_VAL(1) |
            IDT_GNRL_TRAIN_MISC_CFG_DDR4_VREF_INIT_EN_VAL(1) |
            IDT_GNRL_TRAIN_MISC_CFG_WDQLVL_BST(wdqlvl_bst_len) |
            IDT_GNRL_TRAIN_MISC_CFG_WRLVL_STRB_LEN(1) |
            IDT_GNRL_TRAIN_MISC_CFG_LVL_PAT(0) |
            IDT_GNRL_TRAIN_MISC_CFG_POI_EN_VAL(0);

    REG32(DDR_PHY_IDT_BASE+IDT_GNRL_DQ_VREF_CFG_OFFSET) =
            IDT_GNRL_DQ_VREF_CFG_WIN_WGHT(dq_vref_win_wght) |
            IDT_GNRL_DQ_VREF_CFG_BEST_WGHT(dq_vref_best_wght) |
            IDT_GNRL_DQ_VREF_CFG_STEP(dq_vref_step);

    REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_MR_CFG0_OFFSET) =
            IDT_FX_MR_F0_MR_CFG0_MR0(phy_init_mr0) |
            IDT_FX_MR_F0_MR_CFG0_MR1((phy_init_mr1 &
                                      ~(0x1 << dll_on_bit_ofst) &
                                      ~(0x1 << dev_drv_bit_ofst) &
                                      ~(0x7 << rtt_nom_bit_ofst)
                                     ) |
                                     ((dll_on & 0x1) << dll_on_bit_ofst) |
                                     ((dev_drv & 0x1) << dev_drv_bit_ofst) |
                                     ((rtt_nom & 0x7) << rtt_nom_bit_ofst)
                                    );

    REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_MR_CFG1_OFFSET) =
            IDT_FX_MR_F0_MR_CFG1_MR2((phy_init_mr2 &
                                      ~(0x7 << rtt_wr_bit_ofst)
                                     ) |
                                     ((rtt_wr & 0x7) << rtt_wr_bit_ofst)
                                    ) |
            IDT_FX_MR_F0_MR_CFG1_MR3(phy_init_mr3);

    REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_MR_CFG2_OFFSET) =
            IDT_FX_MR_F0_MR_CFG2_MR4(phy_init_mr4) |
            IDT_FX_MR_F0_MR_CFG2_MR5((phy_init_mr5 &
                                      ~(0x7 << rtt_park_bit_ofst)
                                     ) |
                                     ((rtt_park & 0x7) << rtt_park_bit_ofst)
                                    );

    REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_MR_CFG3_OFFSET) =
            IDT_FX_MR_F0_MR_CFG3_MR6((phy_init_mr6 &
                                      ~(0x7f << dq_vref_init_val_bit_ofst)
                                     ) |
                                     ((dq_vref_init_val & 0x7f) << dq_vref_init_val_bit_ofst)
                                    );

    REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_D34_R1_MR_CFG_OFFSET) =
            (rtt_park << 8) | (rtt_wr << 4) | rtt_nom;

#ifndef CFG_SIMULATION
   REG32(DDR_PHY_IDT_BASE+IDT_AF_TMG_AF_DDR_TMG0_OFFSET) =
           IDT_AF_TMG_AF_DDR_TMG0_T_RST_N_X1024(phy_af_ddr_tmg0__t_rst_n_x1024) |
           IDT_AF_TMG_AF_DDR_TMG0_T_ZQINIT_X32(phy_af_ddr_tmg0__t_zq_init_x32);

   REG32(DDR_PHY_IDT_BASE+IDT_AF_TMG_AF_DDR_TMG1_OFFSET) =
           IDT_AF_TMG_AF_DDR_TMG1_T_PRE_CKE_X1024(phy_af_ddr_tmg1__t_pre_cke_x1024) |
           IDT_AF_TMG_AF_DDR_TMG1_T_POST_CKE_X1024(phy_af_ddr_tmg1__t_post_cke_x1024);
#else
    REG32(DDR_PHY_IDT_BASE+IDT_AF_TMG_AF_DDR_TMG0_OFFSET) =
            IDT_AF_TMG_AF_DDR_TMG0_T_RST_N_X1024(0x1) |
            IDT_AF_TMG_AF_DDR_TMG0_T_ZQINIT_X32(0x10) |
            IDT_AF_TMG_AF_DDR_TMG0_T_ZQLAT(0x30);

    REG32(DDR_PHY_IDT_BASE+IDT_AF_TMG_AF_DDR_TMG1_OFFSET) =
            IDT_AF_TMG_AF_DDR_TMG1_T_PRE_CKE_X1024(0x1) |
            IDT_AF_TMG_AF_DDR_TMG1_T_POST_CKE_X1024(0x1);
#endif
    REG32(DDR_PHY_IDT_BASE+IDT_GNRL_F0_VREF_RANGE_CFG_OFFSET) =
            IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ST_PT(dq_vref_st) |
            IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ED_PT(dq_vref_ed) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG0_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG0_T_MRD(phy_f_ddr_tmg0__t_mrd) |
            IDT_FX_TMG_F0_DDR_TMG0_T_MOD(phy_f_ddr_tmg0__t_mod) |
            IDT_FX_TMG_F0_DDR_TMG0_T_RRD(phy_f_ddr_tmg0__t_rrd) |
            IDT_FX_TMG_F0_DDR_TMG0_T_RCD(phy_f_ddr_tmg0__t_rcd) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG1_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG1_T_RTP(phy_f_ddr_tmg1__t_rtp) |
            IDT_FX_TMG_F0_DDR_TMG1_T_RP(phy_f_ddr_tmg1__t_rp) |
            IDT_FX_TMG_F0_DDR_TMG1_T_CCD(phy_f_ddr_tmg1__t_ccd) |
            IDT_FX_TMG_F0_DDR_TMG1_T_CCD_L(phy_f_ddr_tmg1__t_ccd_l) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG2_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG2_T_ODT_OFF_TO_MRW(phy_f_ddr_tmg2__t_odt_off_to_mrw) |
            IDT_FX_TMG_F0_DDR_TMG2_T_XS(phy_f_ddr_tmg2__t_xs) |
            IDT_FX_TMG_F0_DDR_TMG2_T_DLLK(phy_f_ddr_tmg2__t_dllk) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG3_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG3_T_VREF_ENT(phy_f_ddr_tmg3__t_vref_ent) |
            IDT_FX_TMG_F0_DDR_TMG3_T_VREF_EXIT(phy_f_ddr_tmg3__t_vref_exit) |
            IDT_FX_TMG_F0_DDR_TMG3_T_VREF_DQ(phy_f_ddr_tmg3__t_vref_dq) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG4_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG4_T_WR2RD(phy_f_ddr_tmg4__t_wr2rd) |
            IDT_FX_TMG_F0_DDR_TMG4_T_WR2PRE(phy_f_ddr_tmg4__t_wr2pre) |
            IDT_FX_TMG_F0_DDR_TMG4_T_RD2WR(phy_f_ddr_tmg4__t_rd2wr) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DDR_TMG5_OFFSET) =
            IDT_FX_TMG_F0_DDR_TMG5_T_REFI_X32(t_refi_val_x32) |
            IDT_FX_TMG_F0_DDR_TMG5_T_RFC(phy_f_ddr_tmg5__t_rfc) |
            IDT_FX_TMG_F0_DDR_TMG5_T_REF_MARGIN(0x50) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DFI_TMG0_OFFSET) =
            IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_EN(0x70) |
            IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_WW(0x50) |
            IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_MAX(0xf) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DFI_TMG1_OFFSET) =
            IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_EN(0x70) |
            IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_RR(0x50) |
            IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_MAX(0xf) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DFI_TMG2_OFFSET) =
            IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_EN(0x70) |
            IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_RW(0x50) |
            IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_MAX(0xf) ;

    REG32(DDR_PHY_IDT_BASE+IDT_FX_TMG_F0_DFI_TMG3_OFFSET) =
            IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRLAT(phy_f_dfi_tmg3__t_phy_wrlat) |
            IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRDATA(phy_f_dfi_tmg3__t_phy_wrdata) |
            IDT_FX_TMG_F0_DFI_TMG3_T_RDDATA_EN(phy_f_dfi_tmg3__t_rddata_en) |
            IDT_FX_TMG_F0_DFI_TMG3_T_RD2VLD_END(0x20) ;

    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) =
            XDC_DFI_INIT_DFI_FREQUENCY(0x0) |
            XDC_DFI_INIT_DFI_DATA_CS_POLARITY_VAL(0) |
            XDC_DFI_INIT_START_VAL(1) |
            XDC_DFI_INIT_TRG_DDR_INIT_VAL(0);

    uint32_t phy_init_done= 0;
    uint32_t status;
    uint32_t train_timout_cnt = 0;

    while(phy_init_done == 0)
    {
#ifndef CFG_SIMULATION
        train_timout_cnt++;
        if (train_timout_cnt == 10)
        {
            DDR_DBG_INFO("================================\n");
            DDR_DBG_INFO("DDR PHY training timeout!!!\n");
            DDR_DBG_INFO("================================\n");
            return;
        }
        DDR_DLY_1MS(100);
#endif
#if 0
        parse_rdlvl_ctrl_obs();
        parse_mstr_obs(0x0);
        if (wrlvl_en)
        {
            parse_wrlvl_obs(0x0);
            parse_wrlvl_obs(0x1);
        }

        parse_gtlvl_obs(0x0);
        parse_gtlvl_obs(0x1);

        DDR_DBG_INFO("db0_wrdqs_dly:%x\n", REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*0+DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET));
        DDR_DBG_INFO("db1_wrdqs_dly:%x\n", REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*1+DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET));
        DDR_DBG_INFO("db0_gt_dly:%x\n", REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*0+DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_OFFSET));
        DDR_DBG_INFO("db1_gt_dly:%x\n", REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*1+DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_OFFSET));

        status = REG32(DDR_PHY_IDT_BASE+IDT_GNRL_IDT_LVL_STATUS_OFFSET);
        DDR_DBG_INFO("idt_lvl_status:%x (r0_wrlvl_err=%1x, r0_gtlvl_err=%1x, r0_rdlvl_err=%1x, r0_wdqlvl_err=%1x)\n",
                    status,
                    (status & 0x1),
                    (status & 0x2) >> 1,
                    (status & 0x4) >> 2,
                    (status & 0x8) >> 3);
        if (cs_map & 0x2)
        {
            DDR_DBG_INFO("idt_lvl_status:%x (r1_wrlvl_err=%1x, r1_gtlvl_err=%1x, r1_rdlvl_err=%1x, r1_wdqlvl_err=%1x)\n",
                    status,
                    (status & 0x100) >> 8,
                    (status & 0x200) >> 9,
                    (status & 0x400) >> 10,
                    (status & 0x800) >> 11);
        }
        if (status !=0)
        {
            break;
        }
#endif
        phy_init_done = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET) & XDC_DFI_STATUS_DFI_INIT_COMPLETE;
    };

    DDR_DBG_INFO("================================\n");
    DDR_DBG_INFO("PLL freq:%dMHZ, active rank:%x\n", ddr_pll_freq_val, cs_map);
    DDR_DBG_INFO("================================\n");

#if DDR_DBG_EN == 1
    DDR_DBG_INFO("phy_init_vref=0x%x, rd_tsel_en=%x, pvt_code=0x%x\n", vrefsel, rd_tsel_en, REG32(DDR_PHY_BASE+TOP_GNRL_CUR_IO_PVT_CODE_OFFSET));
    // if (rdlvl_en == 1 && rdlvl_vref_train_en == 1)
    // {
    //     for (uint32_t db_idx=0; db_idx<2; db_idx++) {
    //       DDR_DBG_INFO("trained db%d_vref=0x%x\n", REG32(DDR_PHY_DBYTE_BASE+db_idx*DDR_PHY_HM_ADDR_SIZE+DBYTE_FX_DB_F0_VREFSEL_CFG_OFFSET));
    //     }
    // }
    // DDR_DBG_INFO("rtt_wr=0x%x, dq_vref(read phy reg)=0x%x\n", rtt_wr, REG32(DDR_PHY_IDT_BASE+IDT_FX_MR_F0_MR_CFG3_OFFSET) & 0xff);

    parse_mstr_obs(0);
    parse_mstr_obs(1);
#endif

    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) =
            XDC_DFI_INIT_DFI_FREQUENCY(0x0) |
            XDC_DFI_INIT_DFI_DATA_CS_POLARITY_VAL(0) |
            XDC_DFI_INIT_START_VAL(0) |
            XDC_DFI_INIT_TRG_DDR_INIT_VAL(0);

    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) =
            XDC_DFI_INIT_DFI_FREQUENCY(0x0) |
            XDC_DFI_INIT_DFI_DATA_CS_POLARITY_VAL(0) |
            XDC_DFI_INIT_START_VAL(0) |
            XDC_DFI_INIT_TRG_DDR_INIT_VAL(1);

    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) =
            XDC_DDR_LP_CTRL_SPD_EN_VAL(0) |
            XDC_DDR_LP_CTRL_SRF_GAP(dev_srf_gap) |
            XDC_DDR_LP_CTRL_PWD_GAP(dev_pwd_gap) |
            XDC_DDR_LP_CTRL_SRF_TRG_VAL(0) |
            XDC_DDR_LP_CTRL_DRAM_CLK_DIS_VAL(0) |
            XDC_DDR_LP_CTRL_PWD_EN_VAL(dev_pwd_en) |
            XDC_DDR_LP_CTRL_SRF_EN_VAL(dev_srf_en);

    status = 0x0;
    while(status == 0){
        status = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET) & XDC_FSM_STATUS_GFSM_MODE;
    };

    REG32(DDR_CTRL_BASE+XDC_ZQC_CTRL_OFFSET) =
            XDC_ZQC_CTRL_DIS_SRX_ZQCL_VAL(1) |
            XDC_ZQC_CTRL_DIS_AUTO_ZQ_VAL(1);
    REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET) =
            XDC_DFI_CTRLUPD0_DIS_SRX_CTRLUPD_VAL(1) |
            XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_VAL(1);
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYUPD_OFFSET) = XDC_DFI_PHYUPD_EN_DFI_PHYUPD_VAL(0);
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYMSTR_OFFSET) = XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_VAL(0);
    REG32(ddr_top0_BASE+XDC_DDR_LP_CTRL_OFFSET) = 0x0;
    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) =
            XDC_MISC_CTRL0_CAM_OOO_EN_VAL(1) |
            XDC_MISC_CTRL0_REG_INIT_DONE_VAL(1) |
            XDC_MISC_CTRL0_DIS_CIF_VAL(1) |
            XDC_MISC_CTRL0_DIS_DQ_VAL(1);

    uint32_t lpbk_ext_mode = 1;
    uint32_t lpbk_lfsr_pat = 1;
    uint32_t lpbk_samp_cnt_sel = 3;
    uint32_t lpbk_dbyte_bit_mask = 0x00;

    if (lpbk_ext_mode)
    {
        if (lpbk_lfsr_pat)
            DDR_DBG_INFO("run external loopback, use LFSR pattern, dbyte bit_mask=0x%x\n", lpbk_dbyte_bit_mask);

        else
            DDR_DBG_INFO("run external loopback, use 0101 pattern, dbyte bit_mask=0x%x\n", lpbk_dbyte_bit_mask);
    }
    else
    {
        // REG32(DDR_PHY_BASE+TOP_PAD_FUNC_AC_PD_CFG0_OFFSET) = 0xffffffff;
        // REG32(DDR_PHY_BASE+TOP_PAD_FUNC_MISC_PD_CFG_OFFSET) = 0xffffffff;
        // REG32(DDR_PHY_BASE+TOP_PAD_FUNC_DB_PD_CFG_OFFSET) = 0xf; // very important for t0 dbyte0!!!
        // DDR_DBG_INFO("set IO PD to 1\n");
        if (lpbk_lfsr_pat)
            DDR_DBG_INFO("run internal loopback, use LFSR pattern, dbyte bit_mask=0x%x\n", lpbk_dbyte_bit_mask);
        else
            DDR_DBG_INFO("run internal loopback, use 0101 pattern, dbyte bit_mask=0x%x\n", lpbk_dbyte_bit_mask);
    }

    ErrStatus lpbk_test_status = SUCCESS;

    if (mcb_lpbk_test(lpbk_ext_mode, lpbk_samp_cnt_sel) == ERROR) {
        lpbk_test_status = ERROR;
    }

// #ifndef CFG_SIMULATION
//     for (uint32_t ac_idx=0; ac_idx<DDR_PHY_ACS4_NUM; ac_idx++)
// #else
//     for (uint32_t ac_idx=0; ac_idx<1; ac_idx++)
// #endif
//     {
//         if (acs4_lpbk_test(ac_idx, lpbk_ext_mode, lpbk_samp_cnt_sel, lpbk_lfsr_pat) == ERROR)
//         {
//             lpbk_test_status = ERROR;
//         }
//     }

    REG32(DDR_PHY_DBYTE_ALL_BASE+DBYTE_AF_DB_GNRL_CFG_OFFSET) =
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQ_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_GT_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQ_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQS_VAL(1) |
            DBYTE_AF_DB_GNRL_CFG_CS_MAP(cs_map) |
#ifdef DDR4_LPBK_EN
            DBYTE_AF_DB_GNRL_CFG_DDR4_VAL(1) |
#else
            DBYTE_AF_DB_GNRL_CFG_LP4_VAL(1) |
#endif
            DBYTE_AF_DB_GNRL_CFG_BIT_MASK(lpbk_dbyte_bit_mask);

#ifndef CFG_SIMULATION
    for (uint32_t db_idx=0; db_idx<DDR_PHY_DBYTE_NUM; db_idx++)
#else
    for (uint32_t db_idx=0; db_idx<1; db_idx++)
#endif
    {
        if (dbyte_lpbk_test(db_idx, lpbk_ext_mode, lpbk_samp_cnt_sel, lpbk_lfsr_pat) == ERROR)
        {
            lpbk_test_status = ERROR;
        }
    }

#ifndef CFG_SIMULATION
    while (lpbk_samp_cnt_sel == 0)
    {
        DDR_DBG_INFO("mcb_lpbk_status = 0x%x\n", REG32(DDR_PHY_BASE+TOP_GNRL_MCB0_LPBK_STATUS_OFFSET));

        // for (uint32_t ac_idx=0; ac_idx<8; ac_idx++)
        // {
        //     DDR_DBG_INFO("ac%d_lpbk_status = 0x%x\n", ac_idx, REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_STATUS_OFFSET));
        // }

        for (uint32_t db_idx=0; db_idx<DDR_PHY_DBYTE_NUM; db_idx++)
        {
            DDR_DBG_INFO("db%d_lpbk_status = 0x%x\n", db_idx, REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_STATUS_OFFSET));
        }

        DDR_DLY_1MS(1000);
    }
#endif

#ifdef CFG_SIMULATION
    if (lpbk_test_status == SUCCESS)
        simulation_pass();
    else
        simulation_fail();
    while (1);
#endif

    return;
}
