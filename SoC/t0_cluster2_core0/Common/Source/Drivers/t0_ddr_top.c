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

#include "t0.h"
#include "t0_ddr_top.h"
#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_soc.h"

#if DDR_DBG_EN == 1
void parse_ecc_status(void)
{
    DDR_DBG_INFO("ecc_corr_err_cnt     =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_ERR_CNT_OFFSET) & 0xffff);
    DDR_DBG_INFO("ecc_uncorr_err_cnt   =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_ERR_CNT_OFFSET) >> 16);
    DDR_DBG_INFO("ecc_corr_data_flag0  =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_CORR_DATA_FLAG0_OFFSET));
    DDR_DBG_INFO("ecc_corr_data_flag1  =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_CORR_DATA_FLAG1_OFFSET));
    DDR_DBG_INFO("ecc_corr_parity_flag =0x%02x\n", REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ECC_FLAG_OFFSET));
    DDR_DBG_INFO("ecc_error_data31to0  =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_ERR_DATA0_OFFSET));
    DDR_DBG_INFO("ecc_error_data63to32 =0x%08x\n", REG32(DDR_CTRL_BASE+XDC_ECC_ERR_DATA1_OFFSET));
    DDR_DBG_INFO("ecc_error_parity     =0x%02x\n", REG32(DDR_CTRL_BASE+XDC_ECC_ERR_PARITY_OFFSET));
    DDR_DBG_INFO("ecc_corr_addr:   rank=0x%x, bgbk=0x%x, row=0x%05x, col=0x%03x\n",
        REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) & 0xf,
        (REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) >> 4) & 0xf,
        (REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR0_OFFSET) >> 12),
        REG32(DDR_CTRL_BASE+XDC_ECC_CORR_ADDR1_OFFSET)
    );
    DDR_DBG_INFO("ecc_uncorr_addr: rank=0x%x, bgbk=0x%x, row=0x%05x, col=0x%03x\n",
        REG32(DDR_CTRL_BASE+XDC_ECC_UNCORR_ADDR0_OFFSET) & 0xf,
        (REG32(DDR_CTRL_BASE+XDC_ECC_UNCORR_ADDR0_OFFSET) >> 4) & 0xf,
        (REG32(DDR_CTRL_BASE+XDC_ECC_UNCORR_ADDR0_OFFSET) >> 12),
        REG32(DDR_CTRL_BASE+XDC_ECC_UNCORR_ADDR1_OFFSET)
    );
}

void parse_mstr_obs(uint32_t db_idx)
{
    uint32_t obs_0, obs_1;
    REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_OBS_CFG_OFFSET) = DBYTE_OBS_DB_OBS_CFG_MSTR_OBS_SEL(0x1);
    obs_0 = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_MSTR_OBS_OFFSET);
    REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_OBS_CFG_OFFSET) = DBYTE_OBS_DB_OBS_CFG_MSTR_OBS_SEL(0x2);
    obs_1 = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_MSTR_OBS_OFFSET);
    DDR_DBG_INFO("db%1x_mstr_obs: byp_mode=%1x, half_clk_mode=%1x, dly_enc_avg=0x%x\n",
        db_idx, ((obs_0 >> 21) & 0x1), ((obs_0 >> 20) & 0x1), ((obs_1 >> 10) & 0x3ff));
}

void parse_rdlvl_ctrl_obs()
{
    uint64_t obs_0, obs_1, obs_01;

    REG32(DDR_PHY_IDT_BASE+IDT_OBS_CFG_OFFSET) = 0x0 << 3;
    obs_0 = REG32(DDR_PHY_IDT_BASE+IDT_OBS_RDLVL_CTRL_OBS_OFFSET);

    REG32(DDR_PHY_IDT_BASE+IDT_OBS_CFG_OFFSET) = 0x1 << 3;
    obs_1 = REG32(DDR_PHY_IDT_BASE+IDT_OBS_RDLVL_CTRL_OBS_OFFSET);
    obs_01 = (obs_1 << 32) | obs_0;
    DDR_DBG_INFO("rdlvl_ctrl_obs: fsm_state=%x, cs=%x, gtlvl_en=%1x, rdlvl_en=%1x\n",
            ((obs_01 >> 35) & 0xf),
            ((obs_01 >> 32) & 0x3),
            ((obs_01 >> 31) & 0x1),
            ((obs_01 >> 30) & 0x1)
    );
}

void parse_pmi_ctrl_obs()
{
    uint64_t obs_0, obs_1, obs_01;

    REG32(DDR_PHY_IDT_BASE+IDT_OBS_CFG_OFFSET) = 0x0 << 16;
    obs_0 = REG32(DDR_PHY_IDT_BASE+IDT_OBS_PMI_CTRL_OBS_OFFSET);

    REG32(DDR_PHY_IDT_BASE+IDT_OBS_CFG_OFFSET) = 0x1 << 16;
    obs_1 = REG32(DDR_PHY_IDT_BASE+IDT_OBS_PMI_CTRL_OBS_OFFSET);
    obs_01 = (obs_1 << 32) | obs_0;
    DDR_DBG_INFO("pmi_ctrl_obs: fsm_state=%x, intrvl_cnt0=%x, intrvl_cnt0_carry=%1x, intrvl_cnt0_match=%1x\n",
            ((obs_01 >> 45) & 0x7),
            ((obs_01 >> 32) & 0x1fff),
            ((obs_01 >> 31) & 0x1),
            ((obs_01 >> 30) & 0x1)
    );
    DDR_DBG_INFO("pmi_ctrl_obs: intrvl_cnt1=%x, intrvl_cnt1_carry=%1x, intrvl_cnt1_match=%1x\n",
            ((obs_01 >> 17) & 0x1fff),
            ((obs_01 >> 16) & 0x1),
            ((obs_01 >> 15) & 0x1)
    );
    DDR_DBG_INFO("pmi_ctrl_obs: intrvl_cnt2=%x, intrvl_cnt2_match=%1x, phymstr_req=%1x\n",
            ((obs_01 >> 2) & 0x1fff),
            ((obs_01 >> 1) & 0x1),
            ((obs_01 >> 0) & 0x1)
    );
}

void parse_wrlvl_obs(uint32_t db_idx)
{
    uint32_t obs, obs_dly;
    obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_WRLVL_MISC_OBS_OFFSET);
    obs_dly = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_WRLVL_OBS_OFFSET);
    DDR_DBG_INFO("db%1x_wrlvl_obs: fsm_state=%1x, hard0=%1x, hard1=%1x, hard0_fnd=%1x, vldt=%1x, retry=%1x, hard0_dly=%x, hard1_dly=%x\n",
            db_idx,
            (obs & 0x7),
            ((obs >> 11) & 0x1), ((obs >> 10) & 0x1), ((obs >> 9) & 0x1),
            ((obs >> 8) & 0x1), ((obs >> 7) & 0x1),
            (obs_dly & 0xffff),
            (obs_dly >> 16)
            );
}

void parse_gtlvl_obs(uint32_t db_idx)
{
    uint32_t obs, obs_dly;
    obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_GTLVL_MISC_OBS_OFFSET);
    obs_dly = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_WRLVL_OBS_OFFSET);
    DDR_DBG_INFO("db%1x_gtlvl_obs: fsm_state=%1x, hard0=%1x, hard1=%1x, hard0_fnd=%1x, vldt=%1x, retry=%1x, hard0_dly=%x, hard1_dly=%x\n",
            db_idx,
            (obs & 0x7),
            ((obs >> 11) & 0x1), ((obs >> 10) & 0x1), ((obs >> 9) & 0x1),
            ((obs >> 8) & 0x1), ((obs >> 7) & 0x1),
            (obs_dly & 0xffff),
            (obs_dly >> 16)
            );
}

void read_cbt_ca_obs_dly(void)
{
    uint32_t obs;
    uint32_t obs_h;
    for(uint32_t i=0; i<6; i++)
    {

        REG32(DDR_PHY_BASE+TOP_OBS_CFG_OFFSET) = TOP_OBS_CFG_CBT_CA_BIT_OBS_SEL(i);
        obs = REG32(DDR_PHY_BASE+TOP_OBS_CBT_CA_GRP0_LE_OBS_OFFSET);
        obs_h = REG32(DDR_PHY_BASE+TOP_OBS_CBT_CA_GRP0_TE_OBS_OFFSET);
        DDR_DBG_INFO("ca[%1d] obs: le_dly=%3x, te_dly=%3x\n", i, (obs & 0x7ff), (obs_h & 0x7ff));
    }
    REG32(DDR_PHY_BASE+TOP_OBS_CFG_OFFSET) = TOP_OBS_CFG_CBT_MISC_OBS_SEL(0);
    obs = REG32(DDR_PHY_BASE+TOP_OBS_CBT_MISC_OBS_OFFSET);
    REG32(DDR_PHY_BASE+TOP_OBS_CFG_OFFSET) = TOP_OBS_CFG_CBT_MISC_OBS_SEL(1);
    obs_h = REG32(DDR_PHY_BASE+TOP_OBS_CBT_MISC_OBS_OFFSET);
    DDR_DBG_INFO("cs    obs: le_dly=%3x, le_dly=%3x\n", ((obs >> 29) & 0x7) | ((obs_h & 0xff) << 3), (obs >> 17) & 0x7ff);
}

void read_wrlvl_obs_dly(uint32_t db_idx)
{
    uint32_t obs;
    obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_WRLVL_OBS_OFFSET);
    DDR_DBG_INFO("db%1d_wrlvl_obs hard1_dly:%x hard0_dly:%x\n", db_idx, (obs >> 16), (obs & 0xffff));
}

void read_gtlvl_obs_dly(uint32_t db_idx)
{
    uint32_t obs;
    obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_GTLVL_OBS_OFFSET);
    DDR_DBG_INFO("db%1d_gtlvl_obs hard1_dly:%x hard0_dly:%x\n", db_idx, (obs >> 16), (obs & 0xffff));
}

void read_rdlvl_obs_dly(uint32_t db_idx)
{
    uint32_t obs;
    for(uint32_t i=0; i<DDR_DBG_DQ_NUM; i++)
    {
        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_OBS_CFG_OFFSET) = DBYTE_OBS_DB_OBS_CFG_RDLVL_BIT_OBS_SEL(i);
        obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_RDLVL_DQS_R_OBS_OFFSET);
        DDR_DBG_INFO("db%1d_rdlvl_obs_dq%1d_dqs_rise_dly: le_dly=%3x, te_dly=%3x, win_size=%3x\n", db_idx, i, (obs & 0xffff), (obs >> 16), (obs >> 16)-(obs & 0xffff));
        obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_RDLVL_DQS_F_OBS_OFFSET);
        DDR_DBG_INFO("db%1d_rdlvl_obs_dq%1d_dqs_fall_dly: le_dly=%3x, te_dly=%3x, win_size=%3x\n", db_idx, i, (obs & 0xffff), (obs >> 16), (obs >> 16)-(obs & 0xffff));
    }
}

void read_wdqlvl_obs_dly(uint32_t db_idx)
{
    uint32_t obs;
    for(uint32_t i=0; i<DDR_DBG_DQ_NUM; i++)
    {
        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_OBS_CFG_OFFSET) = DBYTE_OBS_DB_OBS_CFG_WDQLVL_BIT_OBS_SEL(i);
        obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_WDQLVL_OBS_OFFSET);
        DDR_DBG_INFO("db%1d_wdqlvl_obs_dq%1d_dly: le_dly=%3x, te_dly=%3x, win_size=%3x\n", db_idx, i, (obs & 0xffff), (obs >> 16), (obs >> 16)-(obs & 0xffff));
    }
}

void parse_rd_path_obs(void)
{
    uint32_t obs;
    for(uint32_t db_idx=0; db_idx<2; db_idx++)
    {
        for(uint32_t i=0; i<DDR_DBG_DQ_NUM; i++)
        {
            REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_OBS_CFG_OFFSET) = DBYTE_OBS_DB_OBS_CFG_RD_FIFO_BIT_OBS_SEL(i);
            obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_RD_FIFO_OBS_OFFSET);

            if (i == 0 || obs != 0x010101)
            {
                DDR_DBG_INFO("db%1d_rd_fifo_obs_%1d: rptr=%x, rise_wptr=%x, fall_wptr=%x\n",
                    db_idx, i, (obs & 0xff), (obs >> 8) & 0xff, (obs >> 16) & 0xff);
            }
        }
    }
}

void read_dbyte_trained_dly(uint32_t db_idx, uint32_t rank_idx)
{
    uint32_t rdata;

    rdata = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+0x100*rank_idx+DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET);
    DDR_DBG_INFO("f0_rank%1d_db%1d_wrdqs_dly: cyc_lat=%x, slv_dly=%x\n", rank_idx, db_idx, rdata & 0xf, rdata >> 8);
    rdata = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+0x100*rank_idx+DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_OFFSET);
    DDR_DBG_INFO("f0_rank%1d_db%1d_gt_dly: cyc_lat=%x, slv_dly=%x\n", rank_idx, db_idx, rdata & 0xf, rdata >> 8);

#if DDR_DBG_RDLVL_RESULT == 1
    for(uint32_t i=0; i<DDR_DBG_DQ_NUM; i++)
    {
        rdata = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+0x100*rank_idx+
                DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_OFFSET+i*4);
        DDR_DBG_INFO("f0_rank%1d_db%1d_rdlvl_dly: dq%1d_dly_enc=%x, dq%1d_rddqs_r_dly=%x, dq%1d_rddqs_f_dly=%x\n",
                rank_idx, db_idx,
                i, rdata & 0xf,
                i, (rdata >> 8) & 0xfff,
                i, (rdata >> 20) & 0xfff);
    }
#endif

#if DDR_DBG_WDQLVL_RESULT == 1
    for(uint32_t i=0; i<DDR_DBG_DQ_NUM; i++)
    {
        DDR_DBG_INFO("f0_rank%1d_db%1d_wrdq%1d_dly:%x\n", rank_idx, db_idx, i,
            REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+0x100*rank_idx+
                DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_OFFSET+i*4));
    }
#endif
}

void read_acs4_trained_dly(uint32_t ac_idx)
{
    for(uint32_t i=0; i<4; i++)
    {
        DDR_DBG_INFO("f0_ac%1d_bit%1d_dly:%x\n", ac_idx, i, REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_FX_AC_F0_BIT0_CFG_OFFSET+i*4));
    }
}

ErrStatus mcb_lpbk_test(uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt)
{
    ErrStatus status = SUCCESS;
    REG32(DDR_PHY_BASE+TOP_GNRL_MCB_LPBK_CFG_OFFSET) =
        TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
        TOP_GNRL_MCB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
        TOP_GNRL_MCB_LPBK_CFG_GO_VAL(0) |
        TOP_GNRL_MCB_LPBK_CFG_EN_VAL(0);
    REG32(DDR_PHY_BASE+TOP_GNRL_MCB_LPBK_CFG_OFFSET) =
        TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
        TOP_GNRL_MCB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
        TOP_GNRL_MCB_LPBK_CFG_GO_VAL(0) |
        TOP_GNRL_MCB_LPBK_CFG_EN_VAL(1);
    DDR_DLY_1MS(1);
    REG32(DDR_PHY_BASE+TOP_GNRL_MCB_LPBK_CFG_OFFSET) =
        TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
        TOP_GNRL_MCB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
        TOP_GNRL_MCB_LPBK_CFG_GO_VAL(1) |
        TOP_GNRL_MCB_LPBK_CFG_EN_VAL(1);

    uint32_t lpbk_status = 0x0;
    while(lpbk_samp_cnt != 0 && (lpbk_status & 0x1) == 0){
        lpbk_status = REG32(DDR_PHY_BASE+TOP_GNRL_MCB0_LPBK_STATUS_OFFSET);
        DDR_DBG_INFO("mcb_lpbk_status=%x\n", lpbk_status);
        DDR_DLY_1MS(1000);
    };

    if (lpbk_samp_cnt == 0)
    {
        DDR_DBG_INFO("mcb_lpbk_free_run\n");
    }
    else if (lpbk_status & 0x2)
    {
        DDR_DBG_INFO("mcb_lpbk is failed\n");
        status = ERROR;
    }
    else
    {
        DDR_DBG_INFO("mcb_lpbk is passed\n");
    }

    REG32(DDR_PHY_BASE+TOP_GNRL_MCB_LPBK_CFG_OFFSET) = TOP_GNRL_MCB_LPBK_CFG_CLR_VAL(1);
    return status;
}

ErrStatus acs4_lpbk_test(uint32_t ac_idx, uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt, uint32_t lpbk_pat)
{
    ErrStatus status = SUCCESS;
    uint8_t lpbk_pass_cnt = 0;
#ifndef CFG_SIMULATION
    uint8_t lpbk_run_time = lpbk_samp_cnt == 0 ? 1 : 16;
#else
    uint8_t lpbk_run_time = 1;
#endif
    for (uint32_t i=0; i<lpbk_run_time; i++) {
        uint32_t ac_slv_dly = 0x20*i;

        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_FX_AC_F0_BIT0_CFG_OFFSET) = ac_slv_dly;
        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_FX_AC_F0_BIT1_CFG_OFFSET) = ac_slv_dly;
        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_FX_AC_F0_BIT2_CFG_OFFSET) = ac_slv_dly;
        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_FX_AC_F0_BIT3_CFG_OFFSET) = ac_slv_dly;

        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_CFG_OFFSET) =
            ACS4_AF_AC_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            ACS4_AF_AC_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            ACS4_AF_AC_LPBK_CFG_PAT_VAL(lpbk_pat);
        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_CFG_OFFSET) =
            ACS4_AF_AC_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            ACS4_AF_AC_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            ACS4_AF_AC_LPBK_CFG_PAT_VAL(lpbk_pat) |
            ACS4_AF_AC_LPBK_CFG_EN_VAL(0x1);
        DDR_DLY_1MS(1);
        REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_CFG_OFFSET) =
            ACS4_AF_AC_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            ACS4_AF_AC_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            ACS4_AF_AC_LPBK_CFG_PAT_VAL(lpbk_pat) |
            ACS4_AF_AC_LPBK_CFG_EN_VAL(0x1) |
            ACS4_AF_AC_LPBK_CFG_GO_VAL(0x1);
        uint32_t lpbk_status = 0x0;
        uint32_t lpbk_obs = 0x0;
        uint32_t timeout_cnt = 0;
        while(lpbk_samp_cnt != 0 && (lpbk_status & 0x1) == 0){
            lpbk_status = REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_STATUS_OFFSET);
            if (lpbk_run_time == 1)
            {
                DDR_DBG_INFO("ac%1d_lpbk_status=%x\n", ac_idx, lpbk_status);
                lpbk_obs = REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_OBS_AC_OBS_CFG_OFFSET);
                DDR_DBG_INFO("ac%1d_lpbk_obs=%x\n", ac_idx, lpbk_obs);
            }
            DDR_DLY_1MS(10);
#ifndef CFG_SIMULATION
            timeout_cnt++;
            if (timeout_cnt == 100)
            {
                DDR_DBG_INFO("ac%1d_lpbk timeout\n", ac_idx);
                break;
            }
#endif
        };

        if (lpbk_samp_cnt != 0 && (lpbk_status & 0x3) == 3)
        {
            DDR_DBG_INFO("ac%1d_lpbk is failed with ac_slv_dly 0x%x\n", ac_idx, ac_slv_dly);
            status = ERROR;
        }
        else if (lpbk_samp_cnt != 0 && (lpbk_status & 0x3) == 1)
        {
            lpbk_pass_cnt++;
            DDR_DBG_INFO("ac%1d_lpbk is passed with ac_slv_dly 0x%x\n", ac_idx, ac_slv_dly);
        }

        if (lpbk_samp_cnt != 0)
        {
            REG32(DDR_PHY_ACS4_BASE+DDR_PHY_HM_ADDR_SIZE*ac_idx+ACS4_AF_AC_LPBK_CFG_OFFSET) = ACS4_AF_AC_LPBK_CFG_CLR_VAL(0x1);
        }
    }

    if (lpbk_samp_cnt != 0)
    {
        DDR_DBG_INFO("ac%1d_lpbk_pass_cnt: %d\n", ac_idx, lpbk_pass_cnt);
    }
    else
    {
        DDR_DBG_INFO("ac%1d_lpbk_free_run\n", ac_idx);
    }

    return status;
}

ErrStatus dbyte_lpbk_test(uint32_t db_idx, uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt, uint32_t lpbk_pat)
{
    ErrStatus status = SUCCESS;
    uint8_t lpbk_pass_cnt = 0;
#ifndef CFG_SIMULATION
    uint8_t lpbk_run_time = lpbk_samp_cnt == 0 ? 1 : 32;
#else
    uint8_t lpbk_run_time = 1;
#endif

    DDR_DBG_INFO("db%1d_wrdqs_dly: cyc_lat=%x, slv_dly=%x\n", db_idx,
        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET) & 0xf, REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET) >> 8);

    for (uint32_t i=0; i<lpbk_run_time; i++) {
        uint32_t db_rddqs_slv_dly = 0x80;//lpbk_samp_cnt == 0 ? 0x80 : 0x0+0x8*i;
        uint32_t db_wrdq_slv_dly = lpbk_samp_cnt == 0 ? 0x400 : 0x380+0x8*i;//0x400;
        // uint32_t db_wrdq_slv_dly = lpbk_samp_cnt == 0 ? 0x400 : 0x3c0+0x4*i;//0x400;
        // uint32_t db_wrdq_slv_dly = lpbk_samp_cnt == 0 ? 0x400 : 0x3e8+0x1*i;//0x400;

        for (uint32_t i=0; i<9; i++)
        {
            REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_OFFSET+i*4) =
                    DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_F_DLY(db_rddqs_slv_dly) |
                    DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_R_DLY(db_rddqs_slv_dly) |
                    DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC(0x0);
        }

        for (uint32_t dq_idx=0; dq_idx<9; dq_idx++)
        {
            REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_OFFSET+dq_idx*4) = db_wrdq_slv_dly;
        }

        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_CFG_OFFSET) =
            DBYTE_AF_DB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            DBYTE_AF_DB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            DBYTE_AF_DB_LPBK_CFG_PAT_VAL(lpbk_pat) |
            DBYTE_AF_DB_LPBK_CFG_GO_VAL(0) |
            DBYTE_AF_DB_LPBK_CFG_EN_VAL(0);
        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_CFG_OFFSET) =
            DBYTE_AF_DB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            DBYTE_AF_DB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            DBYTE_AF_DB_LPBK_CFG_PAT_VAL(lpbk_pat) |
            DBYTE_AF_DB_LPBK_CFG_GO_VAL(0) |
            DBYTE_AF_DB_LPBK_CFG_EN_VAL(1);
        DDR_DLY_1MS(1);
        REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_CFG_OFFSET) =
            DBYTE_AF_DB_LPBK_CFG_SAMP_CNT(lpbk_samp_cnt) |
            DBYTE_AF_DB_LPBK_CFG_EXT_VAL(lpbk_ext_mode) |
            DBYTE_AF_DB_LPBK_CFG_PAT_VAL(lpbk_pat) |
            DBYTE_AF_DB_LPBK_CFG_GO_VAL(1) |
            DBYTE_AF_DB_LPBK_CFG_EN_VAL(1);

        uint32_t lpbk_status = 0x0;
        uint32_t lpbk_obs = 0x0;
        uint32_t timeout_cnt = 0;
        while(lpbk_samp_cnt != 0 && (lpbk_status & 0x1) == 0){
            lpbk_status = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_STATUS_OFFSET);
            if (lpbk_run_time == 1)
            {
                DDR_DBG_INFO("db%1d_lpbk_status=%x\n", db_idx, lpbk_status);
                lpbk_obs = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_OBS_DB_LPBK_OBS_OFFSET);
                DDR_DBG_INFO("db%1d_lpbk_obs=%x\n", db_idx, lpbk_obs);
            }
            DDR_DLY_1MS(10);
#ifndef CFG_SIMULATION
            timeout_cnt++;
            if (timeout_cnt == 100)
            {
                DDR_DBG_INFO("db%1d_lpbk timeout\n", db_idx);
                break;
            }
#endif
        };

        if (lpbk_samp_cnt != 0 && (lpbk_status & 0x3) == 3)
        {
            DDR_DBG_INFO("db%1d_lpbk is failed with rddqs_slv_dly 0x%x and wrdq_slv_dly 0x%x\n", db_idx, db_rddqs_slv_dly, db_wrdq_slv_dly);
            status = ERROR;
        }
        else if (lpbk_samp_cnt != 0 && (lpbk_status & 0x3) == 1)
        {
            lpbk_pass_cnt++;
            DDR_DBG_INFO("db%1d_lpbk is passed with rddqs_slv_dly 0x%x and wrdq_slv_dly 0x%x\n", db_idx, db_rddqs_slv_dly, db_wrdq_slv_dly);
        }

        if (lpbk_samp_cnt != 0)
        {
            REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*db_idx+DBYTE_AF_DB_LPBK_CFG_OFFSET) = DBYTE_AF_DB_LPBK_CFG_CLR_VAL(1);
        }
    }

    if (lpbk_samp_cnt != 0)
    {
        DDR_DBG_INFO("db%1d_lpbk_pass_cnt: %d\n", db_idx, lpbk_pass_cnt);
    }
    else
    {
        DDR_DBG_INFO("db%1d_lpbk_free_run\n", db_idx);
    }

    return status;
}

void dma_init_ddr(uint64_t ddr_addr, uint32_t dma_trans_byte_num, uint32_t repeat_num)
{
    uint64_t *src_buffer_ptr;
    uint64_t dst_addr;

    UDMA_InitTypeDef UDMA_InitStruct;
    udma_m2m_struct_init(&UDMA_InitStruct);
    UDMA_InitStruct.UDMA_BufferSize = dma_trans_byte_num;
    UDMA_InitStruct.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    UDMA_InitStruct.UDMA_DstInc = UDMA_MDNA_ENABLE;
    UDMA_InitStruct.UDMA_Mode = UDMA_MODE_NORMAL;
    UDMA_InitStruct.UDMA_Priority = UDMA_PRIORITY_HIGH;
    UDMA_InitStruct.UDMA_SrcWidth = UDMA_MSWIDTH_128BIT;
    UDMA_InitStruct.UDMA_DstWidth = UDMA_MDWIDTH_128BIT;

    // DDR_DBG_INFO("init sram\n");
    src_buffer_ptr = (uint64_t *)(DDR_TEST_SRAM_SRC_ADDR);
    for (uint32_t i=0; i<(dma_trans_byte_num/8); i++)
    {
#if 1
        *src_buffer_ptr++ = ((uint64_t)random())
                          | ((uint64_t)random() << 32);
#else
        *src_buffer_ptr++ = 0x5555aaaa5555aaaa;
#endif
    }

    for (uint32_t repeat_cnt = 0; repeat_cnt < repeat_num; repeat_cnt++)
    {
        dst_addr = ddr_addr + dma_trans_byte_num * repeat_cnt;
        UDMA_InitStruct.UDMA_SrcBaseAddr   = (uint32_t)(DDR_TEST_SRAM_SRC_ADDR & 0xffffffff);
        UDMA_InitStruct.UDMA_SrcBaseAddr_h = (uint32_t)(DDR_TEST_SRAM_SRC_ADDR >> 32);
        UDMA_InitStruct.UDMA_DstBaseAddr   = (uint32_t)(dst_addr & 0xffffffff);
        UDMA_InitStruct.UDMA_DstBaseAddr_h = (uint32_t)(dst_addr >> 32);
        udma_m2m_init(SYS_UDMA_M2M_CH0, &UDMA_InitStruct);
        udma_m2m_burst_config(SYS_UDMA_M2M_CH0, ENABLE, UDMA_MSBURST_4_TRANSFER, UDMA_MDBURST_4_TRANSFER);
        udma_m2m_it_config(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
        udma_m2m_outstanding_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        udma_m2m_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        while (udma_m2m_get_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
        udma_m2m_clear_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ);
    }
}

void dma_ddr2ddr(uint64_t addr_ofst_0, uint64_t addr_ofst_1, uint32_t dma_trans_byte_num, uint32_t repeat_num)
{
    uint64_t src_addr;
    uint64_t dst_addr;

    UDMA_InitTypeDef UDMA_InitStruct;
    udma_m2m_struct_init(&UDMA_InitStruct);
    UDMA_InitStruct.UDMA_BufferSize = dma_trans_byte_num;
    UDMA_InitStruct.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    UDMA_InitStruct.UDMA_DstInc = UDMA_MDNA_ENABLE;
    UDMA_InitStruct.UDMA_Mode = UDMA_MODE_NORMAL;
    UDMA_InitStruct.UDMA_Priority = UDMA_PRIORITY_HIGH;
    UDMA_InitStruct.UDMA_SrcWidth = UDMA_MSWIDTH_128BIT;
    UDMA_InitStruct.UDMA_DstWidth = UDMA_MDWIDTH_128BIT;

    for (uint32_t repeat_cnt = 0; repeat_cnt < repeat_num; repeat_cnt++)
    {
        src_addr = addr_ofst_0 + repeat_cnt * dma_trans_byte_num;
        dst_addr = addr_ofst_1 + repeat_cnt * dma_trans_byte_num;
        UDMA_InitStruct.UDMA_SrcBaseAddr   = (uint32_t)(src_addr & 0xffffffff);
        UDMA_InitStruct.UDMA_SrcBaseAddr_h = (uint32_t)(src_addr >> 32);
        UDMA_InitStruct.UDMA_DstBaseAddr   = (uint32_t)(dst_addr & 0xffffffff);
        UDMA_InitStruct.UDMA_DstBaseAddr_h = (uint32_t)(dst_addr >> 32);
        // if (repeat_cnt == repeat_num - 1)
        // {
        //     DDR_DBG_INFO("last dma trans: src_addr=0x%08x%08x, dst_addr=0x%08x%08x\n",
        //         (uint32_t)(src_addr >> 32),
        //         (uint32_t)(src_addr & 0xffffffff),
        //         (uint32_t)(dst_addr >> 32),
        //         (uint32_t)(dst_addr & 0xffffffff)
        //     );
        // }
        udma_m2m_init(SYS_UDMA_M2M_CH0, &UDMA_InitStruct);
        udma_m2m_burst_config(SYS_UDMA_M2M_CH0, ENABLE, UDMA_MSBURST_4_TRANSFER, UDMA_MDBURST_4_TRANSFER);
        udma_m2m_it_config(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
        udma_m2m_outstanding_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        udma_m2m_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        while (udma_m2m_get_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
        udma_m2m_clear_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ);

        if (repeat_cnt != repeat_num - 1)
        {
            src_addr = addr_ofst_1 + repeat_cnt * dma_trans_byte_num;
            dst_addr = addr_ofst_0 + repeat_cnt * dma_trans_byte_num + dma_trans_byte_num;
            UDMA_InitStruct.UDMA_SrcBaseAddr   = (uint32_t)(src_addr & 0xffffffff);
            UDMA_InitStruct.UDMA_SrcBaseAddr_h = (uint32_t)(src_addr >> 32);
            UDMA_InitStruct.UDMA_DstBaseAddr   = (uint32_t)(dst_addr & 0xffffffff);
            UDMA_InitStruct.UDMA_DstBaseAddr_h = (uint32_t)(dst_addr >> 32);
            // DDR_DBG_INFO("src_addr=0x%08x%08x, dst_addr=0x%08x%08x\n",
            //     (uint32_t)(src_addr >> 32),
            //     (uint32_t)(src_addr & 0xffffffff),
            //     (uint32_t)(dst_addr >> 32),
            //     (uint32_t)(dst_addr & 0xffffffff)
            // );
            udma_m2m_init(SYS_UDMA_M2M_CH0, &UDMA_InitStruct);
            udma_m2m_burst_config(SYS_UDMA_M2M_CH0, ENABLE, UDMA_MSBURST_4_TRANSFER, UDMA_MDBURST_4_TRANSFER);
            udma_m2m_it_config(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
            udma_m2m_outstanding_cmd(SYS_UDMA_M2M_CH0, ENABLE);
            udma_m2m_cmd(SYS_UDMA_M2M_CH0, ENABLE);
            while (udma_m2m_get_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
            udma_m2m_clear_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ);
        }
    }
}

ErrStatus dma_check_ddr(uint64_t ddr_addr, uint32_t dma_trans_byte_num, uint32_t repeat_num, BOOL print_err_data_en)
{
    uint64_t *src_buffer_ptr;
    uint64_t *dst_buffer_ptr;
    uint64_t src_addr;
    uint32_t src_data_ldw;
    uint32_t src_data_hdw;
    uint32_t dst_data_ldw;
    uint32_t dst_data_hdw;
    uint32_t ddr_addr_ldw;
    uint32_t ddr_addr_hdw;
    uint32_t cmp_err = 0;

    UDMA_InitTypeDef UDMA_InitStruct;
    udma_m2m_struct_init(&UDMA_InitStruct);
    UDMA_InitStruct.UDMA_BufferSize = dma_trans_byte_num;
    UDMA_InitStruct.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    UDMA_InitStruct.UDMA_DstInc = UDMA_MDNA_ENABLE;
    UDMA_InitStruct.UDMA_Mode = UDMA_MODE_NORMAL;
    UDMA_InitStruct.UDMA_Priority = UDMA_PRIORITY_HIGH;
    UDMA_InitStruct.UDMA_SrcWidth = UDMA_MSWIDTH_128BIT;
    UDMA_InitStruct.UDMA_DstWidth = UDMA_MDWIDTH_128BIT;

    for (uint32_t repeat_cnt = 0; repeat_cnt < repeat_num; repeat_cnt++)
    {
        src_addr = ddr_addr + dma_trans_byte_num * repeat_cnt;
        UDMA_InitStruct.UDMA_SrcBaseAddr   = (uint32_t)(src_addr & 0xffffffff);
        UDMA_InitStruct.UDMA_SrcBaseAddr_h = (uint32_t)(src_addr >> 32);
        UDMA_InitStruct.UDMA_DstBaseAddr   = (uint32_t)(DDR_TEST_SRAM_DST_ADDR & 0xffffffff);
        UDMA_InitStruct.UDMA_DstBaseAddr_h = (uint32_t)(DDR_TEST_SRAM_DST_ADDR >> 32);

        udma_m2m_init(SYS_UDMA_M2M_CH0, &UDMA_InitStruct);
        udma_m2m_burst_config(SYS_UDMA_M2M_CH0, ENABLE, UDMA_MSBURST_4_TRANSFER, UDMA_MDBURST_4_TRANSFER);
        udma_m2m_it_config(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
        udma_m2m_outstanding_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        udma_m2m_cmd(SYS_UDMA_M2M_CH0, ENABLE);
        while (udma_m2m_get_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == RESET);
        udma_m2m_clear_it_status(SYS_UDMA_CH0_M2M_IRQ, UDMA_FTRANS_IRQ);

        // DDR_DBG_INFO("check src_addr=0x%08x%08x\n",
        //                 (uint32_t)(src_addr >> 32),
        //                 (uint32_t)(src_addr & 0xffffffff)
        //             );
        src_buffer_ptr = (uint64_t *)(DDR_TEST_SRAM_SRC_ADDR);
        dst_buffer_ptr = (uint64_t *)(DDR_TEST_SRAM_DST_ADDR);
        for (uint64_t kk = 0; kk < (dma_trans_byte_num/8); kk++)
        {
            src_data_ldw = (uint32_t)((*src_buffer_ptr) & 0xffffffff);
            src_data_hdw = (uint32_t)((*src_buffer_ptr) >> 32);
            dst_data_ldw = (uint32_t)((*dst_buffer_ptr) & 0xffffffff);
            dst_data_hdw = (uint32_t)((*dst_buffer_ptr) >> 32);
            ddr_addr_ldw = (uint32_t)((src_addr+8*kk) & 0xffffffff);
            ddr_addr_hdw = (uint32_t)((src_addr+8*kk) >> 32);
            if (src_data_ldw != dst_data_ldw || src_data_hdw != dst_data_hdw)
            {
                cmp_err = 1;
#ifndef CFG_SIMULATION
                if (print_err_data_en)
                {
                    DDR_DBG_INFO("data error addr: 0x%08x%08x, exp data: 0x%08x 0x%08x, read data: 0x%08x 0x%08x\n",
                        ddr_addr_hdw, ddr_addr_ldw,
                        src_data_hdw, src_data_ldw,
                        dst_data_hdw, dst_data_ldw);
                    // for (uint32_t i=0; i<4; i++)
                    // {
                    //     if (((dst_data >> (i*16)) & 0xffff) != ((src_data >> (i*16)) & 0xffff))
                    //         DDR_DBG_INFO("beat %d error, exp_rdata=%x, act_rdata=%x\n",
                    //                     i, ((src_data >> (i*16)) & 0xffff), ((dst_data >> (i*16)) & 0xffff));
                    // }
                    for(uint32_t ii=0; ii<5; ii++)
                    {
                        DDR_DBG_INFO("retry read addr: 0x%08x%08x, exp data: 0x%08x 0x%08x, read data: 0x%08x 0x%08x\n",
                            ddr_addr_hdw, ddr_addr_ldw,
                            src_data_hdw, src_data_ldw,
                            (uint32_t)(REG64(src_addr+8*kk) >> 32), (uint32_t)(REG64(src_addr+8*kk) & 0xffffffff));
                    }
                    DDR_DBG_INFO("\n");
                }
#endif
                break;
            }
            src_buffer_ptr++;
            dst_buffer_ptr++;
        }
    }

    if (cmp_err)
    {
        return ERROR;
    }
    else
    {
        return SUCCESS;
    }
}

uint32_t ddr4_mpr_read(uint32_t mpr_page_sel, uint32_t mpr_loc)
{
    uint32_t rank = 0x1;
    uint32_t reg_rdata;
    uint32_t mpr_read_result;

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) = reg_rdata | XDC_MISC_CTRL0_DIS_DQ_VAL(1);

    while (1)
    {
        DDR_DLY_1MS(100);
        DDR_DBG_INFO("polling buf_empty\n");
        if (((REG32(DDR_CTRL_BASE+XDC_MISC_STATUS_OFFSET) >> 4) & 0x3) == 0x3)
            break;
    }

    ddr4_mrs(rank, 0x3, ((0x1 << 11) | (0x1 << 2) | mpr_page_sel));

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) =
                                        XDC_MR_CTRL0_MR_OP_TYPE_VAL(1) |
                                        XDC_MR_CTRL0_MPR_EN_VAL(1) |
                                        XDC_MR_CTRL0_MR_RANK(rank & 0x3) |
                                        XDC_MR_CTRL0_MR_ADDR(mpr_loc & 0xf);
    REG32(DDR_CTRL_BASE+XDC_MR_CTRL1_OFFSET) =
                                        XDC_MR_CTRL1_MR_DATA(0x0);

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) =
                                        XDC_MR_CTRL0_MR_OP_TYPE_VAL(1) |
                                        XDC_MR_CTRL0_MPR_EN_VAL(1) |
                                        XDC_MR_CTRL0_MR_RANK(rank & 0x3) |
                                        XDC_MR_CTRL0_MR_ADDR(mpr_loc & 0xf) |
                                        XDC_MR_CTRL0_MR_OP_START_VAL(1);

    while (1)
    {
        DDR_DLY_1MS(100);
        DDR_DBG_INFO("polling mr_wr_busy\n");
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }

    while (1)
    {
        DDR_DLY_1MS(100);
        DDR_DBG_INFO("polling mrr_data_rdy\n");
        if (((REG32(DDR_CTRL_BASE+XDC_MISC_STATUS_OFFSET) >> 12) & 0x1) == 0x1)
            break;
    }
    mpr_read_result = (REG32(DDR_CTRL_BASE+XDC_MR_RDATA0_OFFSET));

    ddr4_mrs(rank, 0x3, 0x0);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) = reg_rdata & (~XDC_MISC_CTRL0_DIS_DQ_VAL(1));

    return mpr_read_result;
}

void lp4_mrw(uint32_t rank, uint32_t mr_addr, uint32_t mr_data)
{
    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) = XDC_MR_CTRL0_MR_RANK(rank);
    REG32(DDR_CTRL_BASE+XDC_MR_CTRL1_OFFSET) = ((mr_addr & 0xff) << 8) | (mr_data & 0xff);

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) = XDC_MR_CTRL0_MR_RANK(rank) | XDC_MR_CTRL0_MR_OP_START_VAL(1);

    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }
}

uint32_t lp4_mrr(uint32_t rank, uint32_t mr_addr)
{
    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) = XDC_MR_CTRL0_MR_RANK(rank) | XDC_MR_CTRL0_MR_OP_TYPE_VAL(1);
    REG32(DDR_CTRL_BASE+XDC_MR_CTRL1_OFFSET) = (mr_addr & 0xff) << 8;

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) = XDC_MR_CTRL0_MR_RANK(rank) | XDC_MR_CTRL0_MR_OP_TYPE_VAL(1) | XDC_MR_CTRL0_MR_OP_START_VAL(1);

    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }

    DDR_DLY_1MS(1);
    return (REG32(DDR_CTRL_BASE+XDC_MR_RDATA0_OFFSET));
}

void lp4_freq_switch(uint32_t phyupd_en,uint32_t phymstr_en,uint32_t freq_id)
{
    uint32_t reg_rdata = 0;
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYUPD_OFFSET) = XDC_DFI_PHYUPD_EN_DFI_PHYUPD_VAL(phyupd_en);
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYMSTR_OFFSET) = XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_VAL(0);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) = reg_rdata | XDC_MISC_CTRL0_DIS_CIF_VAL(1) | XDC_MISC_CTRL0_DIS_DQ_VAL(1);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_STATUS_OFFSET);
    while (((reg_rdata >> 2) & 0xf) != 0xf)
    {
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_STATUS_OFFSET);
    }

    uint32_t lp_ctrl_reg_bak = REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) =
                        lp_ctrl_reg_bak &
                        ~XDC_DDR_LP_CTRL_SPD_EN_VAL(1) &
                        ~XDC_DDR_LP_CTRL_PWD_EN_VAL(1) &
                        ~XDC_DDR_LP_CTRL_SRF_EN_VAL(1);
    uint32_t dfi_ctrl0_reg_bak = REG32(DDR_CTRL_BASE+XDC_DFI_LP_CTRL_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DFI_LP_CTRL_OFFSET) =
                        dfi_ctrl0_reg_bak &
                        ~XDC_DFI_LP_CTRL_SRF_DFI_LP_EN_VAL(1);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    while (((reg_rdata >> 1) & 0x1) != 0)
    {
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    while((reg_rdata & XDC_FSM_STATUS_GFSM_MODE) == 0x3){
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    };

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) = reg_rdata | XDC_DDR_LP_CTRL_SRF_TRG_VAL(1);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    while((reg_rdata & XDC_FSM_STATUS_GFSM_MODE) != 0x3){
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    };

    if (freq_id == 1)
    {
        lp4_mrw(0xf, 13, 0x08);
    }
    else
    {
        lp4_mrw(0xf, 13, 0xc8);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET);
    if (freq_id == 1)
    {
        REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) = (reg_rdata & XDC_DFI_INIT_DFI_FREQUENCY(0))
                                                    | XDC_DFI_INIT_DFI_FREQUENCY(0x2);
    }
    else
    {
        REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) = (reg_rdata & XDC_DFI_INIT_DFI_FREQUENCY(0))
                                                    | XDC_DFI_INIT_DFI_FREQUENCY(0x1);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET) = reg_rdata | XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_VAL(1);
    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) = reg_rdata | XDC_DFI_INIT_START_VAL(1);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    while ((reg_rdata & 0x1) != 0)
    {
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    }

    if (freq_id == 1)
    {

    }
    else
    {

    }

    if (freq_id == 1)
    {
        REG32(DDR_CTRL_BASE+XDC_MODE_CFG_OFFSET) =
                        XDC_MODE_CFG_FREQ_IDX(0x1) |
                        XDC_MODE_CFG_RANK_MAP(0x3) |
                        XDC_MODE_CFG_DEV_TYPE(0x2) |
                        XDC_MODE_CFG_DDR_BST_LEN(0x8) |
                        XDC_MODE_CFG_DDR_TYPE(0x3);
        REG32(DDR_CTRL_BASE+XDC_MODE_CFG_OFFSET) =
                        XDC_MODE_CFG_FREQ_UPD_VAL(0x1) |
                        XDC_MODE_CFG_FREQ_IDX(0x1) |
                        XDC_MODE_CFG_RANK_MAP(0x3) |
                        XDC_MODE_CFG_DEV_TYPE(0x2) |
                        XDC_MODE_CFG_DDR_BST_LEN(0x8) |
                        XDC_MODE_CFG_DDR_TYPE(0x3);
    }
    else
    {
        REG32(DDR_CTRL_BASE+XDC_MODE_CFG_OFFSET) =
                        XDC_MODE_CFG_FREQ_IDX(0x0) |
                        XDC_MODE_CFG_RANK_MAP(0x3) |
                        XDC_MODE_CFG_DEV_TYPE(0x2) |
                        XDC_MODE_CFG_DDR_BST_LEN(0x8) |
                        XDC_MODE_CFG_DDR_TYPE(0x3);
        REG32(DDR_CTRL_BASE+XDC_MODE_CFG_OFFSET) =
                        XDC_MODE_CFG_FREQ_UPD_VAL(0x1) |
                        XDC_MODE_CFG_FREQ_IDX(0x0) |
                        XDC_MODE_CFG_RANK_MAP(0x3) |
                        XDC_MODE_CFG_DEV_TYPE(0x2) |
                        XDC_MODE_CFG_DDR_BST_LEN(0x8) |
                        XDC_MODE_CFG_DDR_TYPE(0x3);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_REF_CTRL_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_REF_CTRL_OFFSET) = reg_rdata | XDC_REF_CTRL_REF_UPD_VAL(0x1);
    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DFI_INIT_OFFSET) = reg_rdata & ~XDC_DFI_INIT_START_VAL(1);

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    while ((reg_rdata & 0x1) == 0)
    {
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_STATUS_OFFSET);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DFI_CTRLUPD0_OFFSET) = reg_rdata & ~XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_VAL(1);
    if (freq_id == 1)
    {
        lp4_mrw(0xf, 13, 0x00);
    }
    else
    {
        lp4_mrw(0xf, 13, 0xc0);
    }

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) = reg_rdata & ~XDC_DDR_LP_CTRL_SRF_TRG_VAL(1);
    reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    while((reg_rdata & XDC_FSM_STATUS_GFSM_MODE) == 0x3){
        reg_rdata = REG32(DDR_CTRL_BASE+XDC_FSM_STATUS_OFFSET);
    };
    REG32(DDR_CTRL_BASE+XDC_DDR_LP_CTRL_OFFSET) = lp_ctrl_reg_bak;
    REG32(DDR_CTRL_BASE+XDC_DFI_LP_CTRL_OFFSET) = dfi_ctrl0_reg_bak;

    reg_rdata = REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET);
    REG32(DDR_CTRL_BASE+XDC_MISC_CTRL0_OFFSET) = reg_rdata & ~XDC_MISC_CTRL0_DIS_CIF_VAL(1) & ~XDC_MISC_CTRL0_DIS_DQ_VAL(1);
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYUPD_OFFSET) = XDC_DFI_PHYUPD_EN_DFI_PHYUPD_VAL(phyupd_en);
    REG32(DDR_CTRL_BASE+XDC_DFI_PHYMSTR_OFFSET) = XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_VAL(phymstr_en);
    DDR_DBG_INFO("\n\n*********************has done the frequency test! freq is switch to:%x************\n",freq_id);

    if (check_train_status(0x3) == SUCCESS)
        DDR_DBG_INFO("=====fc retrain is passed=====\n");
    else
        DDR_DBG_INFO("=====fc retrain is failed=====\n");
}
#endif

void ddr4_mrs(uint32_t rank, uint32_t mr_addr, uint32_t mr_data)
{
    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) =
                                        XDC_MR_CTRL0_MR_RANK(rank & 0x3) |
                                        XDC_MR_CTRL0_MR_ADDR(mr_addr & 0xf);
    REG32(DDR_CTRL_BASE+XDC_MR_CTRL1_OFFSET) =
                                        XDC_MR_CTRL1_MR_DATA(mr_data);

    REG32(DDR_CTRL_BASE+XDC_MR_CTRL0_OFFSET) =
                                        XDC_MR_CTRL0_MR_RANK(rank & 0x3) |
                                        XDC_MR_CTRL0_MR_ADDR(mr_addr & 0xf) |
                                        XDC_MR_CTRL0_MR_OP_START_VAL(1);

    while (1)
    {
        DDR_DLY_1MS(1);
        if ((REG32(DDR_CTRL_BASE+XDC_MR_STATUS_OFFSET) & XDC_MR_STATUS_MR_OP_BUSY) == 0)
            break;
    }
}

ErrStatus check_train_status(uint32_t cs_map)
{
    uint32_t status;
    uint32_t train_err = 0;

#ifndef CFG_SIMULATION
    DDR_DBG_INFO("\n/*****trained delay registers:*****/\n");
#if DDR_DBG_CALVL_RESULT == 1
    read_acs4_trained_dly(0x0);
    read_acs4_trained_dly(0x1);
    read_acs4_trained_dly(0x2);
    read_acs4_trained_dly(0x3);
    read_acs4_trained_dly(0x4);
    read_acs4_trained_dly(0x5);
#endif
    read_dbyte_trained_dly(0x0, 0x0);
    read_dbyte_trained_dly(0x1, 0x0);
    if (cs_map & 0x2)
    {
        read_dbyte_trained_dly(0x0, 0x1);
        read_dbyte_trained_dly(0x1, 0x1);
    }

    DDR_DBG_INFO("\n/*****trained obs dly:*****/\n");

#if DDR_DBG_CALVL_RESULT == 1
    read_cbt_ca_obs_dly();
#endif
#if DDR_DBG_RDLVL_RESULT == 1
    read_rdlvl_obs_dly(0x0);
#endif
#if DDR_DBG_WDQLVL_RESULT == 1
    read_wdqlvl_obs_dly(0x0);
#endif

#if DDR_DBG_RDLVL_RESULT == 1
    read_rdlvl_obs_dly(0x1);
#endif
#if DDR_DBG_WDQLVL_RESULT == 1
    read_wdqlvl_obs_dly(0x1);
#endif

    DDR_DBG_INFO("\n/*****training status:*****/\n");
    parse_mstr_obs(0);
    parse_mstr_obs(1);
#endif

    status = REG32(DDR_PHY_BASE+TOP_GNRL_CBT_STATUS_OFFSET);
    train_err = train_err | status;
#if DDR_DBG_EN == 1
    DDR_DBG_INFO("cbt_status:%x (r0_grp0_cslvl_err=%1x, r0_grp0_calvl_err=%1x)\n",
                status,
                (status & 0x1),
                (status & 0x2) >> 1);
    if (cs_map & 0x2)
    {
        DDR_DBG_INFO("cbt_status:%x (r1_grp0_cslvl_err=%1x, r1_grp0_calvl_err=%1x)\n",
                status,
                (status & 0x4) >> 2,
                (status & 0x8) >> 3);
    }
#endif

    for (uint32_t i=0; i<DDR_PHY_DBYTE_NUM; i++)
    {
        status = REG32(DDR_PHY_DBYTE_BASE+DDR_PHY_HM_ADDR_SIZE*i+DBYTE_AF_DB_LVL_STATUS_OFFSET);
        train_err = train_err | status;
#if DDR_DBG_EN == 1
        DDR_DBG_INFO("db%d_lvl_status=%x (r0_wrlvl_err=%1x, r0_gtlvl_err=%1x, r0_rdlvl_err=%1x, r0_wdqlvl_err=%1x)\n",
                i, status,
                (status & 0x1),
                (status & 0x4) >> 2,
                (status & 0x30) >> 4,
                (status & 0xc0) >> 6);
        if (cs_map & 0x2)
        {
            DDR_DBG_INFO("db%d_lvl_status=%x (r1_wrlvl_err=%1x, r1_gtlvl_err=%1x, r1_rdlvl_err=%1x, r1_wdqlvl_err=%1x)\n",
                i, status,
                (status & 0x100) >> 8,
                (status & 0x400) >> 10,
                (status & 0x3000) >> 12,
                (status & 0xc000) >> 14);
        }
#endif
    }

    status = REG32(DDR_PHY_IDT_BASE+IDT_GNRL_IDT_LVL_STATUS_OFFSET);
    train_err = train_err | status;
#if DDR_DBG_EN == 1
    DDR_DBG_INFO("idt_lvl_status:%x (r0_wrlvl_err=%1x, r0_gtlvl_err=%1x, r0_rdlvl_err=%1x, r0_wdqlvl_err=%1x, r0_calvl_err=%1x)\n",
                status,
                ((status >> 0) & 0x1),
                ((status >> 1) & 0x1),
                ((status >> 2) & 0x1),
                ((status >> 3) & 0x3),
                ((status >> 5) & 0x3));
    if (cs_map & 0x2)
    {
        DDR_DBG_INFO("idt_lvl_status:%x (r1_wrlvl_err=%1x, r1_gtlvl_err=%1x, r1_rdlvl_err=%1x, r1_wdqlvl_err=%1x, r1_calvl_err=%1x)\n",
                status,
                ((status >> 8) & 0x1),
                ((status >> 9) & 0x1),
                ((status >> 10) & 0x1),
                ((status >> 11) & 0x3),
                ((status >> 13) & 0x3));
    }
#endif

    if (train_err == 0)
        return SUCCESS;
    else
        return ERROR;
}

int get_ddr_dfs_req(void)
{
    return (REG32(DDR_PLL_BASE+DDR_TOP_DFS_STATUS_OFFSET) & 0x1);
}

int get_ddr_dfs_freq(void)
{
    return (REG32(DDR_PLL_BASE+DDR_TOP_DFS_STATUS_OFFSET) >> 4);
}

void gen_ddr_dfs_ack_pulse(void)
{
    REG32(DDR_PLL_BASE+DDR_TOP_DFS_CTRL_OFFSET) = DDR_TOP_DFS_CTRL_DFS_ACK_VAL(1);
    while (get_ddr_dfs_req());
    REG32(DDR_PLL_BASE+DDR_TOP_DFS_CTRL_OFFSET) = DDR_TOP_DFS_CTRL_DFS_ACK_VAL(0);
}

void ddr_pll_cfg(uint32_t freq)
{
    uint32_t reg_rdata;
    uint32_t pll_lock = 0x0;

    reg_rdata = REG32(DDR_PLL_BASE+DDR_TOP_PLL_CTRL_OFFSET);
    REG32(DDR_PLL_BASE+DDR_TOP_PLL_CTRL_OFFSET) =
                reg_rdata |
                DDR_TOP_PLL_CTRL_PLL_PDRST_VAL(1);
    REG32(DDR_PLL_BASE+DDR_TOP_PLL_CTRL_OFFSET) =
                freq |
                DDR_TOP_PLL_CTRL_PLL_PDRST_VAL(1);
    REG32(DDR_PLL_BASE+DDR_TOP_PLL_CTRL_OFFSET) =
                freq |
                DDR_TOP_PLL_CTRL_PLL_PDRST_VAL(0);

    while((pll_lock & 0x1) == 0)
    {
        pll_lock = REG32(DDR_PLL_BASE+DDR_TOP_PLL_STATUS_OFFSET);
    };

    REG32(DDR_PLL_BASE+DDR_TOP_PLL_CTRL_OFFSET) =
                freq |
                DDR_TOP_PLL_CTRL_PLL_PDRST_VAL(0) |
                DDR_TOP_PLL_CTRL_PLL_CG_EN_VAL(1);

    REG32(DDR_PLL_BASE+DDR_TOP_CLKMUX_CTRL_OFFSET) = 0x1;
}
