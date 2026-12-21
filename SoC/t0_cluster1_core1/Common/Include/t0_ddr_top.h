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

#ifndef _T0_DDR_H_
#define _T0_DDR_H_
/*!
 * \file     t0_ddr.h
 * \brief    This file contains all the functions prototypes for the DDR firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#ifndef CFG_SIMULATION
#define DDR_DBG_INFO(format, ...) printf(format, ##__VA_ARGS__)
#define DDR_DLY_1MS(format)       delay_1ms(format)
#else
#define DDR_DBG_INFO(format, ...)
#define DDR_DLY_1MS(format)
#endif

#define DDR_DBG_EN              1
#define DDR_DBG_DQ_NUM          9
#define DDR_DBG_CALVL_RESULT    1
#define DDR_DBG_RDLVL_RESULT    1
#define DDR_DBG_WDQLVL_RESULT   1

#define DDR_SYS_CACHE_SRC_ADDR  0xf9a010000
#define DDR_SYS_CACHE_DST_ADDR  (DDR_SYS_CACHE_SRC_ADDR+0x8000)
#define DDR_TEST_SRAM_SRC_ADDR  DDR_SYS_CACHE_SRC_ADDR
#define DDR_TEST_SRAM_DST_ADDR  DDR_SYS_CACHE_DST_ADDR
#define DDR_ADDR_OFST           0x0
#define DDR4_RANK_ADDR_SIZE     0x100000000
#define DDR4_CROSS_BANK_OFST    0x2000
#define LPDDR4_RANK_ADDR_SIZE   0x040000000
#define LPDDR4_CROSS_BANK_OFST  0x2000

#define DDR_PLL_300MHZ          ((2<<0)|(150<<4)|(2<<12))
#define DDR_PLL_400MHZ          ((2<<0)|(200<<4)|(2<<12))
#define DDR_PLL_500MHZ          ((2<<0)|(250<<4)|(2<<12))
#define DDR_PLL_600MHZ          ((2<<0)|(150<<4)|(1<<12))
#define DDR_PLL_700MHZ          ((2<<0)|(175<<4)|(1<<12))
#define DDR_PLL_800MHZ          ((2<<0)|(200<<4)|(1<<12))
#define DDR_PLL_900MHZ          ((2<<0)|(225<<4)|(1<<12))
#define DDR_PLL_1000MHZ         ((2<<0)|(125<<4)|(0<<12))
#define DDR_PLL_1104MHZ         ((2<<0)|(138<<4)|(0<<12))
#define DDR_PLL_1200MHZ         ((2<<0)|(150<<4)|(0<<12))
#define DDR_PLL_1304MHZ         ((2<<0)|(163<<4)|(0<<12))
#define DDR_PLL_1400MHZ         ((2<<0)|(175<<4)|(0<<12))
#define DDR_PLL_1504MHZ         ((2<<0)|(188<<4)|(0<<12))
#define DDR_PLL_1584MHZ         ((2<<0)|(198<<4)|(0<<12))
#define DDR_PLL_1600MHZ         ((2<<0)|(200<<4)|(0<<12))

ErrStatus check_train_status(uint32_t cs_map);
void ddr4_mrs(uint32_t rank, uint32_t mr_addr, uint32_t mr_data);
int get_ddr_dfs_req(void);
int get_ddr_dfs_freq(void);
void gen_ddr_dfs_ack_pulse(void);
void ddr_pll_cfg(uint32_t freq);

#if DDR_DBG_EN == 1
void dma_init_ddr(uint64_t ddr_addr, uint32_t dma_trans_byte_num, uint32_t repeat_num);
void dma_ddr2ddr(uint64_t addr_ofst_0, uint64_t addr_ofst_1, uint32_t dma_trans_byte_num, uint32_t repeat_num);
ErrStatus dma_check_ddr(uint64_t ddr_addr, uint32_t dma_trans_byte_num, uint32_t repeat_num, BOOL print_err_data_en);
uint32_t ddr4_mpr_read(uint32_t mpr_page_sel, uint32_t mpr_loc);
void lp4_mrw(uint32_t rank, uint32_t mr_addr, uint32_t mr_data);
uint32_t lp4_mrr(uint32_t rank, uint32_t mr_addr);
void lp4_freq_switch(uint32_t phyupd_en,uint32_t phymstr_en,uint32_t freq_id);
void parse_ecc_status(void);
void parse_mstr_obs(uint32_t db_idx);
void parse_rdlvl_ctrl_obs();
void parse_pmi_ctrl_obs();
void parse_wrlvl_obs(uint32_t db_idx);
void parse_gtlvl_obs(uint32_t db_idx);
void parse_rd_path_obs(void);
void read_cbt_ca_obs_dly(void);
void read_wrlvl_obs_dly(uint32_t db_idx);
void read_gtlvl_obs_dly(uint32_t db_idx);
void read_rdlvl_obs_dly(uint32_t db_idx);
void read_wdqlvl_obs_dly(uint32_t db_idx);
void read_dbyte_trained_dly(uint32_t db_idx, uint32_t rank_idx);
void read_acs4_trained_dly(uint32_t ac_idx);
ErrStatus mcb_lpbk_test(uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt);
ErrStatus acs4_lpbk_test(uint32_t ac_idx, uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt, uint32_t lpbk_pat);
ErrStatus dbyte_lpbk_test(uint32_t db_idx, uint32_t lpbk_ext_mode, uint32_t lpbk_samp_cnt, uint32_t lpbk_pat);
#endif

#define DDR_PHY_BASE          (ddr_top0_BASE+0x0)
#define DDR_PHY_ACS4_BASE     (ddr_top0_BASE+0x020000)
#define DDR_PHY_DBYTE_BASE    (ddr_top0_BASE+0x040000)
#define DDR_PHY_IDT_BASE      (ddr_top0_BASE+0x060000)
#define DDR_CTRL_BASE         (ddr_top0_BASE+0x100000)
#define DDR_PLL_BASE          (ddr_top0_BASE+0x180000)

#define DDR_PHY_ACS4_ALL_BASE                         (DDR_PHY_ACS4_BASE+(0xf<<13))
#define DDR_PHY_DBYTE_ALL_BASE                        (DDR_PHY_DBYTE_BASE+(0xf<<13))

#define DDR_PHY_HM_ADDR_SIZE                          0x2000 // hard macro address size

#define DDR_PHY_ACS4_NUM                              8
#define DDR_PHY_DBYTE_NUM                             2

#define DDR_TOP_PLL_CTRL_OFFSET                                           0x0 /*!< PLL_CTRL */
#define DDR_TOP_PLL_STATUS_OFFSET                                         0x4 /*!< PLL_STATUS */
#define DDR_TOP_DFS_CTRL_OFFSET                                           0x8 /*!< DFS_CTRL */
#define DDR_TOP_DFS_STATUS_OFFSET                                         0xc /*!< DFS_STATUS */
#define DDR_TOP_CLKMUX_CTRL_OFFSET                                        0x10 /*!< CLKMUX_CTRL */

 /* ===== DDR TOP PLL_CTRL Register definition ===== */
#define DDR_TOP_PLL_CTRL_PLL_N_MASK                   BITS(0,3)                                   /*!< DDR TOP PLL CTRL: PLL_N Bit Mask */
#define DDR_TOP_PLL_CTRL_PLL_N_OFS                    0U                                          /*!< DDR TOP PLL CTRL: PLL_N Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_N(regval)                (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DDR TOP PLL CTRL: PLL_N Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_M_MASK                   BITS(4,11)                                   /*!< DDR TOP PLL CTRL: PLL_M Bit Mask */
#define DDR_TOP_PLL_CTRL_PLL_M_OFS                    4U                                          /*!< DDR TOP PLL CTRL: PLL_M Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_M(regval)                (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< DDR TOP PLL CTRL: PLL_M Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_OD_MASK                  BITS(12,14)                                   /*!< DDR TOP PLL CTRL: PLL_OD Bit Mask */
#define DDR_TOP_PLL_CTRL_PLL_OD_OFS                   12U                                          /*!< DDR TOP PLL CTRL: PLL_OD Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_OD(regval)               (BITS(12,14) & ((uint32_t)(regval) << 12))        /*!< DDR TOP PLL CTRL: PLL_OD Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_PDRST                    BIT(16)                                      /*!< N/A */
#define DDR_TOP_PLL_CTRL_PLL_PDRST_OFS                16U                                          /*!< DDR TOP PLL CTRL: PLL_PDRST Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_PDRST_VAL(regval)            (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DDR TOP PLL CTRL: PLL_PDRST Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_FORCE_LOCK               BIT(17)                                      /*!< N/A */
#define DDR_TOP_PLL_CTRL_PLL_FORCE_LOCK_OFS           17U                                          /*!< DDR TOP PLL CTRL: PLL_FORCE_LOCK Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_FORCE_LOCK_VAL(regval)       (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DDR TOP PLL CTRL: PLL_FORCE_LOCK Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_BP                       BIT(18)                                      /*!< N/A */
#define DDR_TOP_PLL_CTRL_PLL_BP_OFS                   18U                                          /*!< DDR TOP PLL CTRL: PLL_BP Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_BP_VAL(regval)               (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DDR TOP PLL CTRL: PLL_BP Bit Value */
#define DDR_TOP_PLL_CTRL_PLL_CG_EN                    BIT(20)                                      /*!< N/A */
#define DDR_TOP_PLL_CTRL_PLL_CG_EN_OFS                20U                                          /*!< DDR TOP PLL CTRL: PLL_CG_EN Bit Offset */
#define DDR_TOP_PLL_CTRL_PLL_CG_EN_VAL(regval)            (BIT(20) & ((uint32_t)(regval) << 20))        /*!< DDR TOP PLL CTRL: PLL_CG_EN Bit Value */

 /* ===== DDR TOP PLL_STATUS Register definition ===== */
#define DDR_TOP_PLL_STATUS_PLL_LOCK                     BIT(0)                                      /*!< N/A */

 /* ===== DDR TOP DFS_CTRL Register definition ===== */
#define DDR_TOP_DFS_CTRL_DFS_ACK                      BIT(0)                                      /*!< N/A */
#define DDR_TOP_DFS_CTRL_DFS_ACK_OFS                  0U                                          /*!< DDR TOP DFS CTRL: DFS_ACK Bit Offset */
#define DDR_TOP_DFS_CTRL_DFS_ACK_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DDR TOP DFS CTRL: DFS_ACK Bit Value */

 /* ===== DDR TOP DFS_STATUS Register definition ===== */
#define DDR_TOP_DFS_STATUS_DFS_REQ                      BIT(0)                                      /*!< N/A */
#define DDR_TOP_DFS_STATUS_DFS_BOOT_MODE                BIT(1)                                      /*!< N/A */
#define DDR_TOP_DFS_STATUS_DFS_FREQ                     BIT(4)                                      /*!< N/A */

 /* ===== DDR TOP CLKMUX_CTRL Register definition ===== */
#define DDR_TOP_CLKMUX_CTRL_SEL_PLL                      BIT(0)                                      /*!< N/A */
#define DDR_TOP_CLKMUX_CTRL_SEL_PLL_OFS                  0U                                          /*!< DDR TOP CLKMUX CTRL: SEL_PLL Bit Offset */
#define DDR_TOP_CLKMUX_CTRL_SEL_PLL_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DDR TOP CLKMUX CTRL: SEL_PLL Bit Value */

#define XDC_VERSION_OFFSET                                            0x0 /*!< DDRC version */
#define XDC_MODE_CFG_OFFSET                                           0x4 /*!< MODE configuration */
#define XDC_ZQC_CTRL_OFFSET                                           0x8 /*!< ZQC_CTRL */
#define XDC_DFI_LP_CTRL_OFFSET                                        0xc /*!< DFI_LP_CTRL */
#define XDC_DFI_CTRLUPD0_OFFSET                                       0x10 /*!< DFI_CTRLUPD0 */
#define XDC_DFI_CTRLUPD1_OFFSET                                       0x14 /*!< DFI_CTRLUPD1 */
#define XDC_DFI_PHYUPD_OFFSET                                         0x18 /*!< DFI_PHYUPD */
#define XDC_DFI_PHYMSTR_OFFSET                                        0x1c /*!< DFI_PHYMSTR */
#define XDC_DFI_INIT_OFFSET                                           0x20 /*!< DFI_INIT */
#define XDC_DFI_STATUS_OFFSET                                         0x24 /*!< DFI_STATUS */
#define XDC_DDR_LP_CTRL_OFFSET                                        0x28 /*!< LP_CTRL */
#define XDC_REF_CTRL_OFFSET                                           0x2c /*!< REF_CTRL */
#define XDC_REF_TIMER0_OFFSET                                         0x30 /*!< REF_TIMER0 */
#define XDC_ODT_CTRL_OFFSET                                           0x3c /*!< ODT_CTRL */
#define XDC_MR_CTRL0_OFFSET                                           0x40 /*!< MRL0 */
#define XDC_MR_CTRL1_OFFSET                                           0x44 /*!< MRL1 */
#define XDC_MR_CTRL2_OFFSET                                           0x48 /*!< MRL2 */
#define XDC_MR_STATUS_OFFSET                                          0x4c /*!< MRL3 */
#define XDC_MR_RDATA0_OFFSET                                          0x50 /*!< MR_RDATA0 */
#define XDC_DBI_CTRL_OFFSET                                           0x60 /*!< DBI_CTRL */
#define XDC_PARITY_CTRL_OFFSET                                        0x68 /*!< PARITY_CTRL */
#define XDC_ALERT_CTRL_OFFSET                                         0x6c /*!< ALERT_CTRL */
#define XDC_ALERT_STATUS_OFFSET                                       0x70 /*!< ALERT_STATUS */
#define XDC_DERATE_CTRL_OFFSET                                        0x74 /*!< DERATE_CTRL */
#define XDC_DERATE_STATUS_OFFSET                                      0x78 /*!< DERATE_STATUS */
#define XDC_DIMM_CTRL_OFFSET                                          0x7c /*!< DIMM_CTRL */
#define XDC_ECC_CTRL0_OFFSET                                          0x80 /*!< ECC_CTRL0 */
#define XDC_ECC_CTRL1_OFFSET                                          0x84 /*!< ECC_CTRL1 */
#define XDC_ECC_RPT_CTRL_OFFSET                                       0x88 /*!< ECC_RPT_CTRL */
#define XDC_ECC_STATUS_OFFSET                                         0x8c /*!< ECC_STATUS */
#define XDC_ECC_ERR_CNT_OFFSET                                        0x90 /*!< ECC_ERR_CNT */
#define XDC_ECC_CORR_ADDR0_OFFSET                                     0x94 /*!< ECC_CORR_ADDR0 */
#define XDC_ECC_CORR_ADDR1_OFFSET                                     0x98 /*!< ECC_CORR_ADDR1 */
#define XDC_ECC_CORR_DATA_FLAG0_OFFSET                                0x9c /*!< ECC_CORR_DATA_FLAG0 */
#define XDC_ECC_CORR_DATA_FLAG1_OFFSET                                0xa0 /*!< ECC_CORR_DATA_FLAG1 */
#define XDC_ECC_CORR_ECC_FLAG_OFFSET                                  0xa4 /*!< ECC_CORR_ECC_FLAG */
#define XDC_ECC_UNCORR_ADDR0_OFFSET                                   0xa8 /*!< ECC_UNCORR_ADDR0 */
#define XDC_ECC_UNCORR_ADDR1_OFFSET                                   0xac /*!< ECC_UNCORR_ADDR1 */
#define XDC_ECC_ERR_DATA0_OFFSET                                      0xb0 /*!< ECC_ERR_DATA0 */
#define XDC_ECC_ERR_DATA1_OFFSET                                      0xb4 /*!< ECC_ERR_DATA1 */
#define XDC_ECC_ERR_PARITY_OFFSET                                     0xb8 /*!< ECC_ERR_PARITY */
#define XDC_ECC_SCRB_CTRL_OFFSET                                      0xd0 /*!< ECC_SCRB_CTRL */
#define XDC_ECC_SCRB_STATUS_OFFSET                                    0xd4 /*!< ECC_SCRB_STATUS */
#define XDC_ECC_SCRB_ADDR0_OFFSET                                     0xd8 /*!< ECC_SCRB_ADDR0 */
#define XDC_ECC_SCRB_ADDR1_OFFSET                                     0xdc /*!< ECC_SCRB_ADDR1 */
#define XDC_ECC_SCRB_ADDR2_OFFSET                                     0xe0 /*!< ECC_SCRB_ADDR2 */
#define XDC_ECC_SCRB_ADDR3_OFFSET                                     0xe4 /*!< ECC_SCRB_ADDR3 */
#define XDC_ECC_SCRB_WDATA0_OFFSET                                    0xe8 /*!< ECC_SCRB_WDATA0 */
#define XDC_BIST_ERR_DATA_OFFSET                                      0xf0 /*!< BIST_ERR_DATA */
#define XDC_BIST_EXP_DATA_OFFSET                                      0xf4 /*!< BIST_EXP_DATA */
#define XDC_SCHD_CTRL_OFFSET                                          0x100 /*!< SCHD_CTRL */
#define XDC_RDCAM_CTRL_OFFSET                                         0x104 /*!< RDCAM_CTRL */
#define XDC_WRCAM_CTRL_OFFSET                                         0x108 /*!< WRCAM_CTRL */
#define XDC_FSM_STATUS_OFFSET                                         0x10c /*!< FSM_STATUS */
#define XDC_MISC_CTRL0_OFFSET                                         0x110 /*!< MISC_CTRL0 */
#define XDC_MISC_CTRL1_OFFSET                                         0x114 /*!< MISC_CTRL1 */
#define XDC_MISC_STATUS_OFFSET                                        0x118 /*!< MISC_STATUS */
#define XDC_INIT_TMG0_OFFSET                                          0x180 /*!< INIT_TMG0 */
#define XDC_INIT_TMG1_OFFSET                                          0x184 /*!< INIT_TMG1 */
#define XDC_DDR_TMG0_F0_OFFSET                                        0x200 /*!< DDR_TMG0_F0 */
#define XDC_DDR_TMG1_F0_OFFSET                                        0x204 /*!< DDR_TMG1_F0 */
#define XDC_DDR_TMG2_F0_OFFSET                                        0x208 /*!< DDR_TMG2_F0 */
#define XDC_DDR_TMG3_F0_OFFSET                                        0x20c /*!< DDR_TMG3_F0 */
#define XDC_DDR_TMG4_F0_OFFSET                                        0x210 /*!< DDR_TMG4_F0 */
#define XDC_DDR_TMG5_F0_OFFSET                                        0x214 /*!< DDR_TMG5_F0 */
#define XDC_DDR_TMG6_F0_OFFSET                                        0x218 /*!< DDR_TMG6_F0 */
#define XDC_DDR_TMG7_F0_OFFSET                                        0x21c /*!< DDR_TMG7_F0 */
#define XDC_DDR_TMG8_F0_OFFSET                                        0x220 /*!< DDR_TMG8_F0 */
#define XDC_DDR_TMG9_F0_OFFSET                                        0x224 /*!< DDR_TMG9_F0 */
#define XDC_DDR_TMG10_F0_OFFSET                                       0x228 /*!< DDR_TMG10_F0 */
#define XDC_DDR_TMG11_F0_OFFSET                                       0x22c /*!< DDR_TMG11_F0 */
#define XDC_DDR_TMG12_F0_OFFSET                                       0x230 /*!< DDR_TMG12_F0 */
#define XDC_ZQC_TMG0_F0_OFFSET                                        0x240 /*!< ZQC_TMG0_F0 */
#define XDC_ZQC_TMG1_F0_OFFSET                                        0x244 /*!< ZQC_TMG1_F0 */
#define XDC_DFI_TMG0_F0_OFFSET                                        0x250 /*!< DFI_TMG0_F0 */
#define XDC_DFI_TMG1_F0_OFFSET                                        0x254 /*!< DFI_TMG1_F0 */
#define XDC_DFI_TMG2_F0_OFFSET                                        0x258 /*!< DFI_TMG2_F0 */
#define XDC_DFI_TMG3_F0_OFFSET                                        0x25c /*!< DFI_TMG3_F0 */
#define XDC_REF_TMG0_F0_OFFSET                                        0x270 /*!< REF_TMG0_F0 */
#define XDC_REF_TMG1_F0_OFFSET                                        0x274 /*!< REF_TMG1_F0 */
#define XDC_MR_VAL0_F0_OFFSET                                         0x280 /*!< MR_VAL0_F0 */
#define XDC_MR_VAL1_F0_OFFSET                                         0x284 /*!< MR_VAL1_F0 */
#define XDC_MR_VAL2_F0_OFFSET                                         0x288 /*!< MR_VAL2_F0 */
#define XDC_MR_VAL3_F0_OFFSET                                         0x28c /*!< MR_VAL3_F0 */
#define XDC_RANK_TMG0_F0_OFFSET                                       0x2a0 /*!< RANK_TMG0_F0 */
#define XDC_DERATE_TMG_F0_OFFSET                                      0x2b0 /*!< DERATE_TMG_F0 */
#define XDC_ODT_TMG_F0_OFFSET                                         0x2c0 /*!< ODT_TMG_F0 */
#define XDC_DDR_TMG0_F1_OFFSET                                        0x300 /*!< DDR_TMG0_F1 */
#define XDC_DDR_TMG1_F1_OFFSET                                        0x304 /*!< DDR_TMG1_F1 */
#define XDC_DDR_TMG2_F1_OFFSET                                        0x308 /*!< DDR_TMG2_F1 */
#define XDC_DDR_TMG3_F1_OFFSET                                        0x30c /*!< DDR_TMG3_F1 */
#define XDC_DDR_TMG4_F1_OFFSET                                        0x310 /*!< DDR_TMG4_F1 */
#define XDC_DDR_TMG5_F1_OFFSET                                        0x314 /*!< DDR_TMG5_F1 */
#define XDC_DDR_TMG6_F1_OFFSET                                        0x318 /*!< DDR_TMG6_F1 */
#define XDC_DDR_TMG7_F1_OFFSET                                        0x31c /*!< DDR_TMG7_F1 */
#define XDC_DDR_TMG8_F1_OFFSET                                        0x320 /*!< DDR_TMG8_F1 */
#define XDC_DDR_TMG9_F1_OFFSET                                        0x324 /*!< DDR_TMG9_F1 */
#define XDC_DDR_TMG10_F1_OFFSET                                       0x328 /*!< DDR_TMG10_F1 */
#define XDC_DDR_TMG11_F1_OFFSET                                       0x32c /*!< DDR_TMG11_F1 */
#define XDC_DDR_TMG12_F1_OFFSET                                       0x330 /*!< DDR_TMG12_F1 */
#define XDC_ZQC_TMG0_F1_OFFSET                                        0x340 /*!< ZQC_TMG0_F1 */
#define XDC_ZQC_TMG1_F1_OFFSET                                        0x344 /*!< ZQC_TMG1_F1 */
#define XDC_DFI_TMG0_F1_OFFSET                                        0x350 /*!< DFI_TMG0_F1 */
#define XDC_DFI_TMG1_F1_OFFSET                                        0x354 /*!< DFI_TMG1_F1 */
#define XDC_DFI_TMG2_F1_OFFSET                                        0x358 /*!< DFI_TMG2_F1 */
#define XDC_DFI_TMG3_F1_OFFSET                                        0x35c /*!< DFI_TMG3_F1 */
#define XDC_REF_TMG0_F1_OFFSET                                        0x370 /*!< REF_TMG0_F1 */
#define XDC_REF_TMG1_F1_OFFSET                                        0x374 /*!< REF_TMG1_F1 */
#define XDC_MR_VAL0_F1_OFFSET                                         0x380 /*!< MR_VAL0_F1 */
#define XDC_MR_VAL1_F1_OFFSET                                         0x384 /*!< MR_VAL1_F1 */
#define XDC_MR_VAL2_F1_OFFSET                                         0x388 /*!< MR_VAL2_F1 */
#define XDC_MR_VAL3_F1_OFFSET                                         0x38c /*!< MR_VAL3_F1 */
#define XDC_RANK_TMG0_F1_OFFSET                                       0x3a0 /*!< RANK_TMG0_F1 */
#define XDC_DERATE_TMG_F1_OFFSET                                      0x3b0 /*!< DERATE_TMG_F1 */
#define XDC_ODT_TMG_F1_OFFSET                                         0x3c0 /*!< ODT_TMG_F1 */
#define XDC_AXI_WR_CFG_P0_OFFSET                                      0x600 /*!< AXI_WR_CFG_P0 */
#define XDC_AXI_RD_CFG_P0_OFFSET                                      0x604 /*!< AXI_RD_CFG_P0 */
#define XDC_SCRB_WR_CFG_OFFSET                                        0x6f0 /*!< SCRB_WR_CFG */
#define XDC_SCRB_RD_CFG_OFFSET                                        0x6f4 /*!< SCRB_RD_CFG */
#define XDC_CIF2DEV_AMAP0_OFFSET                                      0x700 /*!< CIF2DEV_AMAP0 */
#define XDC_CIF2DEV_AMAP1_OFFSET                                      0x704 /*!< CIF2DEV_AMAP1 */
#define XDC_CIF2DEV_AMAP2_OFFSET                                      0x708 /*!< CIF2DEV_AMAP2 */
#define XDC_CIF2DEV_AMAP3_OFFSET                                      0x70c /*!< CIF2DEV_AMAP3 */
#define XDC_CIF2DEV_AMAP4_OFFSET                                      0x710 /*!< CIF2DEV_AMAP4 */
#define XDC_CIF2DEV_AMAP5_OFFSET                                      0x714 /*!< CIF2DEV_AMAP5 */
#define XDC_CIF2DEV_AMAP6_OFFSET                                      0x718 /*!< CIF2DEV_AMAP6 */
#define XDC_CIF2DEV_AMAP7_OFFSET                                      0x71c /*!< CIF2DEV_AMAP7 */
#define XDC_CIF2DEV_AMAP8_OFFSET                                      0x720 /*!< CIF2DEV_AMAP8 */
#define XDC_CIF2DEV_AMAP9_OFFSET                                      0x724 /*!< CIF2DEV_AMAP9 */
#define XDC_CIF2DEV_AMAP10_OFFSET                                     0x728 /*!< CIF2DEV_AMAP10 */
#define XDC_DBG_CTRL_OFFSET                                           0x780 /*!< DBG_CTRL */
#define XDC_DBG_BUS0_OFFSET                                           0x784 /*!< DBG_BUS0 */
#define XDC_DBG_BUS1_OFFSET                                           0x788 /*!< DBG_BUS1 */
#define XDC_DBG_BUS2_OFFSET                                           0x78c /*!< DBG_BUS2 */
#define XDC_DBG_BUS3_OFFSET                                           0x790 /*!< DBG_BUS3 */
#define XDC_DBG_BUS4_OFFSET                                           0x794 /*!< DBG_BUS4 */
#define XDC_DBG_BUS5_OFFSET                                           0x798 /*!< DBG_BUS5 */
#define XDC_DBG_BUS6_OFFSET                                           0x79c /*!< DBG_BUS6 */

 /* ===== XDC VERSION Register definition ===== */
#define XDC_VERSION_ID                           BITS(0,31)

 /* ===== XDC MODE_CFG Register definition ===== */
#define XDC_MODE_CFG_DDR_TYPE_MASK                BITS(0,1)                                   /*!< XDC MODE CFG: DDR_TYPE Bit Mask */
#define XDC_MODE_CFG_DDR_TYPE_OFS                 0U                                          /*!< XDC MODE CFG: DDR_TYPE Bit Offset */
#define XDC_MODE_CFG_DDR_TYPE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC MODE CFG: DDR_TYPE Bit Value */
#define XDC_MODE_CFG_DDR_BST_LEN_MASK             BITS(4,7)                                   /*!< XDC MODE CFG: DDR_BST_LEN Bit Mask */
#define XDC_MODE_CFG_DDR_BST_LEN_OFS              4U                                          /*!< XDC MODE CFG: DDR_BST_LEN Bit Offset */
#define XDC_MODE_CFG_DDR_BST_LEN(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC MODE CFG: DDR_BST_LEN Bit Value */
#define XDC_MODE_CFG_INIT_STATE_MASK              BITS(8,9)                                   /*!< XDC MODE CFG: INIT_STATE Bit Mask */
#define XDC_MODE_CFG_INIT_STATE_OFS               8U                                          /*!< XDC MODE CFG: INIT_STATE Bit Offset */
#define XDC_MODE_CFG_INIT_STATE(regval)           (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< XDC MODE CFG: INIT_STATE Bit Value */
#define XDC_MODE_CFG_DEV_TYPE_MASK                BITS(10,11)                                   /*!< XDC MODE CFG: DEV_TYPE Bit Mask */
#define XDC_MODE_CFG_DEV_TYPE_OFS                 10U                                          /*!< XDC MODE CFG: DEV_TYPE Bit Offset */
#define XDC_MODE_CFG_DEV_TYPE(regval)             (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< XDC MODE CFG: DEV_TYPE Bit Value */
#define XDC_MODE_CFG_BUS_WIDTH_MASK               BITS(12,13)                                   /*!< XDC MODE CFG: BUS_WIDTH Bit Mask */
#define XDC_MODE_CFG_BUS_WIDTH_OFS                12U                                          /*!< XDC MODE CFG: BUS_WIDTH Bit Offset */
#define XDC_MODE_CFG_BUS_WIDTH(regval)            (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< XDC MODE CFG: BUS_WIDTH Bit Value */
#define XDC_MODE_CFG_RANK_MAP_MASK                BITS(16,19)                                   /*!< XDC MODE CFG: RANK_MAP Bit Mask */
#define XDC_MODE_CFG_RANK_MAP_OFS                 16U                                          /*!< XDC MODE CFG: RANK_MAP Bit Offset */
#define XDC_MODE_CFG_RANK_MAP(regval)             (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< XDC MODE CFG: RANK_MAP Bit Value */
#define XDC_MODE_CFG_BC_EN                        BIT(20)                                      /*!< 0 - Disable burst chop 1 - Enable burst chop */
#define XDC_MODE_CFG_BC_EN_OFS                    20U                                          /*!< XDC MODE CFG: BC_EN Bit Offset */
#define XDC_MODE_CFG_BC_EN_VAL(regval)                (BIT(20) & ((uint32_t)(regval) << 20))        /*!< XDC MODE CFG: BC_EN Bit Value */
#define XDC_MODE_CFG_DLL_OFF                      BIT(21)                                      /*!< 0 - Disable dll off mode 1 - Enable dll off mode */
#define XDC_MODE_CFG_DLL_OFF_OFS                  21U                                          /*!< XDC MODE CFG: DLL_OFF Bit Offset */
#define XDC_MODE_CFG_DLL_OFF_VAL(regval)              (BIT(21) & ((uint32_t)(regval) << 21))        /*!< XDC MODE CFG: DLL_OFF Bit Value */
#define XDC_MODE_CFG_GRD_EN                       BIT(22)                                      /*!< 0 - Disable geardown mode 1 - Enable geardown mode */
#define XDC_MODE_CFG_GRD_EN_OFS                   22U                                          /*!< XDC MODE CFG: GRD_EN Bit Offset */
#define XDC_MODE_CFG_GRD_EN_VAL(regval)               (BIT(22) & ((uint32_t)(regval) << 22))        /*!< XDC MODE CFG: GRD_EN Bit Value */
#define XDC_MODE_CFG_FREQ_IDX_MASK                BITS(24,25)                                   /*!< XDC MODE CFG: FREQ_IDX Bit Mask */
#define XDC_MODE_CFG_FREQ_IDX_OFS                 24U                                          /*!< XDC MODE CFG: FREQ_IDX Bit Offset */
#define XDC_MODE_CFG_FREQ_IDX(regval)             (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< XDC MODE CFG: FREQ_IDX Bit Value */
#define XDC_MODE_CFG_FREQ_UPD                     BIT(28)                                      /*!< frequency update. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MODE_CFG_FREQ_UPD_OFS                 28U                                          /*!< XDC MODE CFG: FREQ_UPD Bit Offset */
#define XDC_MODE_CFG_FREQ_UPD_VAL(regval)             (BIT(28) & ((uint32_t)(regval) << 28))        /*!< XDC MODE CFG: FREQ_UPD Bit Value */

 /* ===== XDC ZQC_CTRL Register definition ===== */
#define XDC_ZQC_CTRL_DIS_AUTO_ZQ                  BIT(0)                                      /*!< 0 - Enable automatically ZQ calibration 1 - Disable automatically ZQ calibration */
#define XDC_ZQC_CTRL_DIS_AUTO_ZQ_OFS              0U                                          /*!< XDC ZQC CTRL: DIS_AUTO_ZQ Bit Offset */
#define XDC_ZQC_CTRL_DIS_AUTO_ZQ_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ZQC CTRL: DIS_AUTO_ZQ Bit Value */
#define XDC_ZQC_CTRL_DIS_SRX_ZQCL                 BIT(1)                                      /*!< 0 - Enable send ZQCL when exiting self-refresh 1 - Disable send ZQCL when exiting self-refresh */
#define XDC_ZQC_CTRL_DIS_SRX_ZQCL_OFS             1U                                          /*!< XDC ZQC CTRL: DIS_SRX_ZQCL Bit Offset */
#define XDC_ZQC_CTRL_DIS_SRX_ZQCL_VAL(regval)         (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ZQC CTRL: DIS_SRX_ZQCL Bit Value */
#define XDC_ZQC_CTRL_DIS_MPX_ZQCL                 BIT(2)                                      /*!< 0 - enable sending ZQCL command at MPSM mode exit. 1 - disable sending ZQCL command at MPSM mode exit. */
#define XDC_ZQC_CTRL_DIS_MPX_ZQCL_OFS             2U                                          /*!< XDC ZQC CTRL: DIS_MPX_ZQCL Bit Offset */
#define XDC_ZQC_CTRL_DIS_MPX_ZQCL_VAL(regval)         (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC ZQC CTRL: DIS_MPX_ZQCL Bit Value */
#define XDC_ZQC_CTRL_SHR_ZQ_RES                   BIT(3)                                      /*!< 0 - ZQ resistor is not shared between ranks. 1 - ZQ resistor is shared between ranks. */
#define XDC_ZQC_CTRL_SHR_ZQ_RES_OFS               3U                                          /*!< XDC ZQC CTRL: SHR_ZQ_RES Bit Offset */
#define XDC_ZQC_CTRL_SHR_ZQ_RES_VAL(regval)           (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC ZQC CTRL: SHR_ZQ_RES Bit Value */

 /* ===== XDC DFI_LP_CTRL Register definition ===== */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_EN                BIT(0)                                      /*!< Enables DFI Low Power interface handshaking during self-refresh Entry/Exit. */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_EN_OFS            0U                                          /*!< XDC DFI LP CTRL: SRF_DFI_LP_EN Bit Offset */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_EN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DFI LP CTRL: SRF_DFI_LP_EN Bit Value */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_EN                BIT(1)                                      /*!< Enables DFI Low Power interface handshaking during power-down Entry/Exit. */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_EN_OFS            1U                                          /*!< XDC DFI LP CTRL: PWD_DFI_LP_EN Bit Offset */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_EN_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DFI LP CTRL: PWD_DFI_LP_EN Bit Value */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_EN                BIT(2)                                      /*!< Enables DFI Low Power interface handshaking during MPSM Entry/Exit. */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_EN_OFS            2U                                          /*!< XDC DFI LP CTRL: MPS_DFI_LP_EN Bit Offset */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_EN_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC DFI LP CTRL: MPS_DFI_LP_EN Bit Value */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_WAKEUP_MASK       BITS(4,7)                                   /*!< XDC DFI LP CTRL: SRF_DFI_LP_WAKEUP Bit Mask */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_WAKEUP_OFS        4U                                          /*!< XDC DFI LP CTRL: SRF_DFI_LP_WAKEUP Bit Offset */
#define XDC_DFI_LP_CTRL_SRF_DFI_LP_WAKEUP(regval)    (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC DFI LP CTRL: SRF_DFI_LP_WAKEUP Bit Value */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_WAKEUP_MASK       BITS(8,11)                                   /*!< XDC DFI LP CTRL: PWD_DFI_LP_WAKEUP Bit Mask */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_WAKEUP_OFS        8U                                          /*!< XDC DFI LP CTRL: PWD_DFI_LP_WAKEUP Bit Offset */
#define XDC_DFI_LP_CTRL_PWD_DFI_LP_WAKEUP(regval)    (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC DFI LP CTRL: PWD_DFI_LP_WAKEUP Bit Value */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_WAKEUP_MASK       BITS(12,15)                                   /*!< XDC DFI LP CTRL: MPS_DFI_LP_WAKEUP Bit Mask */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_WAKEUP_OFS        12U                                          /*!< XDC DFI LP CTRL: MPS_DFI_LP_WAKEUP Bit Offset */
#define XDC_DFI_LP_CTRL_MPS_DFI_LP_WAKEUP(regval)    (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC DFI LP CTRL: MPS_DFI_LP_WAKEUP Bit Value */
#define XDC_DFI_LP_CTRL_DFI_T_LP_RESP_MASK           BITS(24,28)                                   /*!< XDC DFI LP CTRL: DFI_T_LP_RESP Bit Mask */
#define XDC_DFI_LP_CTRL_DFI_T_LP_RESP_OFS            24U                                          /*!< XDC DFI LP CTRL: DFI_T_LP_RESP Bit Offset */
#define XDC_DFI_LP_CTRL_DFI_T_LP_RESP(regval)        (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< XDC DFI LP CTRL: DFI_T_LP_RESP Bit Value */

 /* ===== XDC DFI_CTRLUPD0 Register definition ===== */
#define XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD             BIT(0)                                      /*!< 0 - Enable periodically controller-initialized update 1 - Disable periodically controller-initialized update */
#define XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_OFS         0U                                          /*!< XDC DFI CTRLUPD0: DIS_AUTO_CTRLUPD Bit Offset */
#define XDC_DFI_CTRLUPD0_DIS_AUTO_CTRLUPD_VAL(regval)     (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DFI CTRLUPD0: DIS_AUTO_CTRLUPD Bit Value */
#define XDC_DFI_CTRLUPD0_DIS_SRX_CTRLUPD              BIT(1)                                      /*!< 0 - Enable automatically controller-initialized update when exiting self-refresh 1 - Disable automatically controller-initialized update when exiting self-refresh */
#define XDC_DFI_CTRLUPD0_DIS_SRX_CTRLUPD_OFS          1U                                          /*!< XDC DFI CTRLUPD0: DIS_SRX_CTRLUPD Bit Offset */
#define XDC_DFI_CTRLUPD0_DIS_SRX_CTRLUPD_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DFI CTRLUPD0: DIS_SRX_CTRLUPD Bit Value */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MIN_MASK        BITS(8,17)                                   /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MIN Bit Mask */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MIN_OFS         8U                                          /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MIN Bit Offset */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MIN(regval)     (BITS(8,17) & ((uint32_t)(regval) << 8))        /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MIN Bit Value */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MAX_MASK        BITS(20,29)                                   /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MAX Bit Mask */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MAX_OFS         20U                                          /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MAX Bit Offset */
#define XDC_DFI_CTRLUPD0_DFI_T_CTRLUP_MAX(regval)     (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< XDC DFI CTRLUPD0: DFI_T_CTRLUP_MAX Bit Value */

 /* ===== XDC DFI_CTRLUPD1 Register definition ===== */
#define XDC_DFI_CTRLUPD1_MAX_CTRLUPD_INTRVL_MASK      BITS(0,7)                                   /*!< XDC DFI CTRLUPD1: MAX_CTRLUPD_INTRVL Bit Mask */
#define XDC_DFI_CTRLUPD1_MAX_CTRLUPD_INTRVL_OFS       0U                                          /*!< XDC DFI CTRLUPD1: MAX_CTRLUPD_INTRVL Bit Offset */
#define XDC_DFI_CTRLUPD1_MAX_CTRLUPD_INTRVL(regval)   (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< XDC DFI CTRLUPD1: MAX_CTRLUPD_INTRVL Bit Value */
#define XDC_DFI_CTRLUPD1_MIN_CTRLUPD_INTRVL_MASK      BITS(8,15)                                   /*!< XDC DFI CTRLUPD1: MIN_CTRLUPD_INTRVL Bit Mask */
#define XDC_DFI_CTRLUPD1_MIN_CTRLUPD_INTRVL_OFS       8U                                          /*!< XDC DFI CTRLUPD1: MIN_CTRLUPD_INTRVL Bit Offset */
#define XDC_DFI_CTRLUPD1_MIN_CTRLUPD_INTRVL(regval)   (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< XDC DFI CTRLUPD1: MIN_CTRLUPD_INTRVL Bit Value */

 /* ===== XDC DFI_PHYUPD Register definition ===== */
#define XDC_DFI_PHYUPD_EN_DFI_PHYUPD                BIT(0)                                      /*!< 0 - Disable phy-initialized update 1 - Enable phy-initialized update */
#define XDC_DFI_PHYUPD_EN_DFI_PHYUPD_OFS            0U                                          /*!< XDC DFI PHYUPD: EN_DFI_PHYUPD Bit Offset */
#define XDC_DFI_PHYUPD_EN_DFI_PHYUPD_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DFI PHYUPD: EN_DFI_PHYUPD Bit Value */

 /* ===== XDC DFI_PHYMSTR Register definition ===== */
#define XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR               BIT(0)                                      /*!< 0 - Disable the PHY Master Interface 1 - Enable the PHY Master Interface */
#define XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_OFS           0U                                          /*!< XDC DFI PHYMSTR: EN_DFI_PHYMSTR Bit Offset */
#define XDC_DFI_PHYMSTR_EN_DFI_PHYMSTR_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DFI PHYMSTR: EN_DFI_PHYMSTR Bit Value */

 /* ===== XDC DFI_INIT Register definition ===== */
#define XDC_DFI_INIT_START                        BIT(0)                                      /*!< Set it to trigger the phy init start request. */
#define XDC_DFI_INIT_START_OFS                    0U                                          /*!< XDC DFI INIT: START Bit Offset */
#define XDC_DFI_INIT_START_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DFI INIT: START Bit Value */
#define XDC_DFI_INIT_TRG_DDR_INIT                 BIT(1)                                      /*!< use dfi_init_complete to trigger SDRAM initialization. */
#define XDC_DFI_INIT_TRG_DDR_INIT_OFS             1U                                          /*!< XDC DFI INIT: TRG_DDR_INIT Bit Offset */
#define XDC_DFI_INIT_TRG_DDR_INIT_VAL(regval)         (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DFI INIT: TRG_DDR_INIT Bit Value */
#define XDC_DFI_INIT_DFI_DATA_CS_POLARITY         BIT(2)                                      /*!< set the polarity of dfi_wrdata_cs and dfi_rddata_cs: 0 - active low 1 - active high */
#define XDC_DFI_INIT_DFI_DATA_CS_POLARITY_OFS     2U                                          /*!< XDC DFI INIT: DFI_DATA_CS_POLARITY Bit Offset */
#define XDC_DFI_INIT_DFI_DATA_CS_POLARITY_VAL(regval) (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC DFI INIT: DFI_DATA_CS_POLARITY Bit Value */
#define XDC_DFI_INIT_DFI_FREQUENCY_MASK           BITS(4,8)                                   /*!< XDC DFI INIT: DFI_FREQUENCY Bit Mask */
#define XDC_DFI_INIT_DFI_FREQUENCY_OFS            4U                                          /*!< XDC DFI INIT: DFI_FREQUENCY Bit Offset */
#define XDC_DFI_INIT_DFI_FREQUENCY(regval)        (BITS(4,8) & ((uint32_t)(regval) << 4))        /*!< XDC DFI INIT: DFI_FREQUENCY Bit Value */

 /* ===== XDC DFI_STATUS Register definition ===== */
#define XDC_DFI_STATUS_DFI_INIT_COMPLETE            BIT(0)                                      /*!< Indicate the returned value of the dfi_init_complete on DFI interface. */
#define XDC_DFI_STATUS_DFI_LP_ACK                   BIT(1)                                      /*!< Indicate the returned value of the dfi_lp_ack on DFI interface. */

 /* ===== XDC DDR_LP_CTRL Register definition ===== */
#define XDC_DDR_LP_CTRL_SRF_EN                       BIT(0)                                      /*!< XDC automatically put sdram into self-refresh state when XDC stay in idle state beyond a programmable clock cycles. */
#define XDC_DDR_LP_CTRL_SRF_EN_OFS                   0U                                          /*!< XDC DDR LP CTRL: SRF_EN Bit Offset */
#define XDC_DDR_LP_CTRL_SRF_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DDR LP CTRL: SRF_EN Bit Value */
#define XDC_DDR_LP_CTRL_PWD_EN                       BIT(1)                                      /*!< XDC automatically put sdram into power-down state when XDC stay in idle state beyond a programmable clock cycles. */
#define XDC_DDR_LP_CTRL_PWD_EN_OFS                   1U                                          /*!< XDC DDR LP CTRL: PWD_EN Bit Offset */
#define XDC_DDR_LP_CTRL_PWD_EN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DDR LP CTRL: PWD_EN Bit Value */
#define XDC_DDR_LP_CTRL_MPS_EN                       BIT(2)                                      /*!< Active high, set it to put sdram into MPSM mode. */
#define XDC_DDR_LP_CTRL_MPS_EN_OFS                   2U                                          /*!< XDC DDR LP CTRL: MPS_EN Bit Offset */
#define XDC_DDR_LP_CTRL_MPS_EN_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC DDR LP CTRL: MPS_EN Bit Value */
#define XDC_DDR_LP_CTRL_SPD_EN                       BIT(3)                                      /*!< XDC automatically put LPDDR4 sdram into self-refresh power down state. LP_CTRL.srf_en must also be set to 1 to enable this feature. */
#define XDC_DDR_LP_CTRL_SPD_EN_OFS                   3U                                          /*!< XDC DDR LP CTRL: SPD_EN Bit Offset */
#define XDC_DDR_LP_CTRL_SPD_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC DDR LP CTRL: SPD_EN Bit Value */
#define XDC_DDR_LP_CTRL_DRAM_CLK_DIS                 BIT(4)                                      /*!< Enable to assert dfi_dram_clk_disable when XDC is in low power state. */
#define XDC_DDR_LP_CTRL_DRAM_CLK_DIS_OFS             4U                                          /*!< XDC DDR LP CTRL: DRAM_CLK_DIS Bit Offset */
#define XDC_DDR_LP_CTRL_DRAM_CLK_DIS_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC DDR LP CTRL: DRAM_CLK_DIS Bit Value */
#define XDC_DDR_LP_CTRL_SRF_TRG                      BIT(5)                                      /*!< 0 - Trigger Exit to self-refresh 1 - Trigger Entry to self-refresh */
#define XDC_DDR_LP_CTRL_SRF_TRG_OFS                  5U                                          /*!< XDC DDR LP CTRL: SRF_TRG Bit Offset */
#define XDC_DDR_LP_CTRL_SRF_TRG_VAL(regval)              (BIT(5) & ((uint32_t)(regval) << 5))        /*!< XDC DDR LP CTRL: SRF_TRG Bit Value */
#define XDC_DDR_LP_CTRL_PWD_GAP_MASK                 BITS(8,12)                                   /*!< XDC DDR LP CTRL: PWD_GAP Bit Mask */
#define XDC_DDR_LP_CTRL_PWD_GAP_OFS                  8U                                          /*!< XDC DDR LP CTRL: PWD_GAP Bit Offset */
#define XDC_DDR_LP_CTRL_PWD_GAP(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR LP CTRL: PWD_GAP Bit Value */
#define XDC_DDR_LP_CTRL_SRF_GAP_MASK                 BITS(16,23)                                   /*!< XDC DDR LP CTRL: SRF_GAP Bit Mask */
#define XDC_DDR_LP_CTRL_SRF_GAP_OFS                  16U                                          /*!< XDC DDR LP CTRL: SRF_GAP Bit Offset */
#define XDC_DDR_LP_CTRL_SRF_GAP(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< XDC DDR LP CTRL: SRF_GAP Bit Value */

 /* ===== XDC REF_CTRL Register definition ===== */
#define XDC_REF_CTRL_REF_UPD                      BIT(0)                                      /*!< Set this bit to update all refresh related configurations. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_REF_CTRL_REF_UPD_OFS                  0U                                          /*!< XDC REF CTRL: REF_UPD Bit Offset */
#define XDC_REF_CTRL_REF_UPD_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC REF CTRL: REF_UPD Bit Value */
#define XDC_REF_CTRL_DIS_AUTO_REF                 BIT(1)                                      /*!< 0 - Enable auto-refresh 1 - Disable auto-refresh */
#define XDC_REF_CTRL_DIS_AUTO_REF_OFS             1U                                          /*!< XDC REF CTRL: DIS_AUTO_REF Bit Offset */
#define XDC_REF_CTRL_DIS_AUTO_REF_VAL(regval)         (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC REF CTRL: DIS_AUTO_REF Bit Value */
#define XDC_REF_CTRL_DIS_SPEC_REF                 BIT(2)                                      /*!< 0 - Enable speculative-refresh 1 - Disable speculative-refresh */
#define XDC_REF_CTRL_DIS_SPEC_REF_OFS             2U                                          /*!< XDC REF CTRL: DIS_SPEC_REF Bit Offset */
#define XDC_REF_CTRL_DIS_SPEC_REF_VAL(regval)         (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC REF CTRL: DIS_SPEC_REF Bit Value */
#define XDC_REF_CTRL_PB_REF_EN                    BIT(3)                                      /*!< 0 - Enable LPDDR4 per bank refresh 1 - Disable LPDDR4 per bank refresh */
#define XDC_REF_CTRL_PB_REF_EN_OFS                3U                                          /*!< XDC REF CTRL: PB_REF_EN Bit Offset */
#define XDC_REF_CTRL_PB_REF_EN_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC REF CTRL: PB_REF_EN Bit Value */
#define XDC_REF_CTRL_DERATE_EN                    BIT(4)                                      /*!< If set this field to 1, XDC will derate the refresh rate and certain timing parameters for different temperature. For LPDDR4, XDC will automatically read the MR4. For DDR4, XDC will automatically read the MPR page2 (location 01). */
#define XDC_REF_CTRL_DERATE_EN_OFS                4U                                          /*!< XDC REF CTRL: DERATE_EN Bit Offset */
#define XDC_REF_CTRL_DERATE_EN_VAL(regval)            (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC REF CTRL: DERATE_EN Bit Value */
#define XDC_REF_CTRL_TS_AUTO_RD_PAUSE             BIT(5)                                      /*!< If set this field to 1, the autonomous temperature sensor read will be paused. This field must be set to 1 before changing frequency. */
#define XDC_REF_CTRL_TS_AUTO_RD_PAUSE_OFS         5U                                          /*!< XDC REF CTRL: TS_AUTO_RD_PAUSE Bit Offset */
#define XDC_REF_CTRL_TS_AUTO_RD_PAUSE_VAL(regval)     (BIT(5) & ((uint32_t)(regval) << 5))        /*!< XDC REF CTRL: TS_AUTO_RD_PAUSE Bit Value */
#define XDC_REF_CTRL_DERATE_DOM_BYTE_MASK         BITS(8,11)                                   /*!< XDC REF CTRL: DERATE_DOM_BYTE Bit Mask */
#define XDC_REF_CTRL_DERATE_DOM_BYTE_OFS          8U                                          /*!< XDC REF CTRL: DERATE_DOM_BYTE Bit Offset */
#define XDC_REF_CTRL_DERATE_DOM_BYTE(regval)      (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC REF CTRL: DERATE_DOM_BYTE Bit Value */
#define XDC_REF_CTRL_DERATE_REFI_SW_MODE          BIT(12)                                      /*!< Reserved */
#define XDC_REF_CTRL_DERATE_REFI_SW_MODE_OFS      12U                                          /*!< XDC REF CTRL: DERATE_REFI_SW_MODE Bit Offset */
#define XDC_REF_CTRL_DERATE_REFI_SW_MODE_VAL(regval)  (BIT(12) & ((uint32_t)(regval) << 12))        /*!< XDC REF CTRL: DERATE_REFI_SW_MODE Bit Value */
#define XDC_REF_CTRL_DERATE_REFI_VAL_MASK         BITS(16,18)                                   /*!< XDC REF CTRL: DERATE_REFI_VAL Bit Mask */
#define XDC_REF_CTRL_DERATE_REFI_VAL_OFS          16U                                          /*!< XDC REF CTRL: DERATE_REFI_VAL Bit Offset */
#define XDC_REF_CTRL_DERATE_REFI_VAL(regval)      (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< XDC REF CTRL: DERATE_REFI_VAL Bit Value */
#define XDC_REF_CTRL_SRX_REF_NUM_MASK             BITS(24,25)                                   /*!< XDC REF CTRL: SRX_REF_NUM Bit Mask */
#define XDC_REF_CTRL_SRX_REF_NUM_OFS              24U                                          /*!< XDC REF CTRL: SRX_REF_NUM Bit Offset */
#define XDC_REF_CTRL_SRX_REF_NUM(regval)          (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< XDC REF CTRL: SRX_REF_NUM Bit Value */

 /* ===== XDC REF_TIMER0 Register definition ===== */
#define XDC_REF_TIMER0_VAL_MASK                     BITS(0,11)                                   /*!< XDC REF TIMER0: VAL Bit Mask */
#define XDC_REF_TIMER0_VAL_OFS                      0U                                          /*!< XDC REF TIMER0: VAL Bit Offset */
#define XDC_REF_TIMER0_VAL(regval)                  (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< XDC REF TIMER0: VAL Bit Value */
#define XDC_REF_TIMER0_REF_TIMER1_VAL_MASK          BITS(12,23)                                   /*!< XDC REF TIMER0: REF_TIMER1_VAL Bit Mask */
#define XDC_REF_TIMER0_REF_TIMER1_VAL_OFS           12U                                          /*!< XDC REF TIMER0: REF_TIMER1_VAL Bit Offset */
#define XDC_REF_TIMER0_REF_TIMER1_VAL(regval)       (BITS(12,23) & ((uint32_t)(regval) << 12))        /*!< XDC REF TIMER0: REF_TIMER1_VAL Bit Value */

 /* ===== XDC ODT_CTRL Register definition ===== */
#define XDC_ODT_CTRL_RANK0_WR_ODT_MASK            BITS(0,1)                                   /*!< XDC ODT CTRL: RANK0_WR_ODT Bit Mask */
#define XDC_ODT_CTRL_RANK0_WR_ODT_OFS             0U                                          /*!< XDC ODT CTRL: RANK0_WR_ODT Bit Offset */
#define XDC_ODT_CTRL_RANK0_WR_ODT(regval)         (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC ODT CTRL: RANK0_WR_ODT Bit Value */
#define XDC_ODT_CTRL_RANK0_RD_ODT_MASK            BITS(2,3)                                   /*!< XDC ODT CTRL: RANK0_RD_ODT Bit Mask */
#define XDC_ODT_CTRL_RANK0_RD_ODT_OFS             2U                                          /*!< XDC ODT CTRL: RANK0_RD_ODT Bit Offset */
#define XDC_ODT_CTRL_RANK0_RD_ODT(regval)         (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< XDC ODT CTRL: RANK0_RD_ODT Bit Value */
#define XDC_ODT_CTRL_RANK1_WR_ODT_MASK            BITS(4,5)                                   /*!< XDC ODT CTRL: RANK1_WR_ODT Bit Mask */
#define XDC_ODT_CTRL_RANK1_WR_ODT_OFS             4U                                          /*!< XDC ODT CTRL: RANK1_WR_ODT Bit Offset */
#define XDC_ODT_CTRL_RANK1_WR_ODT(regval)         (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< XDC ODT CTRL: RANK1_WR_ODT Bit Value */
#define XDC_ODT_CTRL_RANK1_RD_ODT_MASK            BITS(6,7)                                   /*!< XDC ODT CTRL: RANK1_RD_ODT Bit Mask */
#define XDC_ODT_CTRL_RANK1_RD_ODT_OFS             6U                                          /*!< XDC ODT CTRL: RANK1_RD_ODT Bit Offset */
#define XDC_ODT_CTRL_RANK1_RD_ODT(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< XDC ODT CTRL: RANK1_RD_ODT Bit Value */

 /* ===== XDC MR_CTRL0 Register definition ===== */
#define XDC_MR_CTRL0_MR_OP_TYPE                   BIT(0)                                      /*!< Mode register operation is read or write 0 - Write 1 - Read */
#define XDC_MR_CTRL0_MR_OP_TYPE_OFS               0U                                          /*!< XDC MR CTRL0: MR_OP_TYPE Bit Offset */
#define XDC_MR_CTRL0_MR_OP_TYPE_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC MR CTRL0: MR_OP_TYPE Bit Value */
#define XDC_MR_CTRL0_MPR_EN                       BIT(1)                                      /*!< Mode register operation is MRS or RD/WR for MPR 0 - MRS 1 - RD/WR MPR */
#define XDC_MR_CTRL0_MPR_EN_OFS                   1U                                          /*!< XDC MR CTRL0: MPR_EN Bit Offset */
#define XDC_MR_CTRL0_MPR_EN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC MR CTRL0: MPR_EN Bit Value */
#define XDC_MR_CTRL0_MPR_RD_FMT                   BIT(2)                                      /*!< MPR read format 0 - serial 1 - parallel */
#define XDC_MR_CTRL0_MPR_RD_FMT_OFS               2U                                          /*!< XDC MR CTRL0: MPR_RD_FMT Bit Offset */
#define XDC_MR_CTRL0_MPR_RD_FMT_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC MR CTRL0: MPR_RD_FMT Bit Value */
#define XDC_MR_CTRL0_PDA_EN                       BIT(3)                                      /*!< Mode register operation is MRS in normal mode or in pda mode 0 - MRS in normal mode 1 - MRS in PDA mode */
#define XDC_MR_CTRL0_PDA_EN_OFS                   3U                                          /*!< XDC MR CTRL0: PDA_EN Bit Offset */
#define XDC_MR_CTRL0_PDA_EN_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC MR CTRL0: PDA_EN Bit Value */
#define XDC_MR_CTRL0_MR_ADDR_MASK                 BITS(4,7)                                   /*!< XDC MR CTRL0: MR_ADDR Bit Mask */
#define XDC_MR_CTRL0_MR_ADDR_OFS                  4U                                          /*!< XDC MR CTRL0: MR_ADDR Bit Offset */
#define XDC_MR_CTRL0_MR_ADDR(regval)              (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC MR CTRL0: MR_ADDR Bit Value */
#define XDC_MR_CTRL0_MR_RANK_MASK                 BITS(8,11)                                   /*!< XDC MR CTRL0: MR_RANK Bit Mask */
#define XDC_MR_CTRL0_MR_RANK_OFS                  8U                                          /*!< XDC MR CTRL0: MR_RANK Bit Offset */
#define XDC_MR_CTRL0_MR_RANK(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC MR CTRL0: MR_RANK Bit Value */
#define XDC_MR_CTRL0_MR_OP_START                  BIT(28)                                      /*!< Set this bit to trigger a mode register operation. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MR_CTRL0_MR_OP_START_OFS              28U                                          /*!< XDC MR CTRL0: MR_OP_START Bit Offset */
#define XDC_MR_CTRL0_MR_OP_START_VAL(regval)          (BIT(28) & ((uint32_t)(regval) << 28))        /*!< XDC MR CTRL0: MR_OP_START Bit Value */

 /* ===== XDC MR_CTRL1 Register definition ===== */
#define XDC_MR_CTRL1_MR_DATA_MASK                 BITS(0,17)                                   /*!< XDC MR CTRL1: MR_DATA Bit Mask */
#define XDC_MR_CTRL1_MR_DATA_OFS                  0U                                          /*!< XDC MR CTRL1: MR_DATA Bit Offset */
#define XDC_MR_CTRL1_MR_DATA(regval)              (BITS(0,17) & ((uint32_t)(regval) << 0))        /*!< XDC MR CTRL1: MR_DATA Bit Value */

 /* ===== XDC MR_CTRL2 Register definition ===== */
#define XDC_MR_CTRL2_DEV_SEL_MASK                 BITS(0,15)                                   /*!< XDC MR CTRL2: DEV_SEL Bit Mask */
#define XDC_MR_CTRL2_DEV_SEL_OFS                  0U                                          /*!< XDC MR CTRL2: DEV_SEL Bit Offset */
#define XDC_MR_CTRL2_DEV_SEL(regval)              (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR CTRL2: DEV_SEL Bit Value */

 /* ===== XDC MR_STATUS Register definition ===== */
#define XDC_MR_STATUS_MR_OP_BUSY                   BIT(0)                                      /*!< Indicate that whether the mr operation is on-going. */
#define XDC_MR_STATUS_PDA_DONE                     BIT(1)                                      /*!< Active high, it assert when MRS in PDA mode has completed. */
#define XDC_MR_STATUS_MR_RDATA_RDY                 BIT(2)                                      /*!< Indicate that MRR/MPR read data is ready. */

 /* ===== XDC MR_RDATA0 Register definition ===== */
#define XDC_MR_RDATA0_MR_RDATA_BYTE0               BITS(0,7)
#define XDC_MR_RDATA0_MR_RDATA_BYTE1               BITS(8,15)

 /* ===== XDC DBI_CTRL Register definition ===== */
#define XDC_DBI_CTRL_DM_EN                        BIT(0)                                      /*!< 0 - disable DM. 1 - enable DM. */
#define XDC_DBI_CTRL_DM_EN_OFS                    0U                                          /*!< XDC DBI CTRL: DM_EN Bit Offset */
#define XDC_DBI_CTRL_DM_EN_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DBI CTRL: DM_EN Bit Value */
#define XDC_DBI_CTRL_DBI_MODE                     BIT(1)                                      /*!< 0 - ddr controller implements DBI. 1 - ddr phy implements DBI. */
#define XDC_DBI_CTRL_DBI_MODE_OFS                 1U                                          /*!< XDC DBI CTRL: DBI_MODE Bit Offset */
#define XDC_DBI_CTRL_DBI_MODE_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DBI CTRL: DBI_MODE Bit Value */
#define XDC_DBI_CTRL_WR_DBI_EN                    BIT(2)                                      /*!< 0 - disable write DBI. 1 - enable write DBI. */
#define XDC_DBI_CTRL_WR_DBI_EN_OFS                2U                                          /*!< XDC DBI CTRL: WR_DBI_EN Bit Offset */
#define XDC_DBI_CTRL_WR_DBI_EN_VAL(regval)            (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC DBI CTRL: WR_DBI_EN Bit Value */
#define XDC_DBI_CTRL_RD_DBI_EN                    BIT(3)                                      /*!< 0 - disable read DBI. 1 - enable read DBI. */
#define XDC_DBI_CTRL_RD_DBI_EN_OFS                3U                                          /*!< XDC DBI CTRL: RD_DBI_EN Bit Offset */
#define XDC_DBI_CTRL_RD_DBI_EN_VAL(regval)            (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC DBI CTRL: RD_DBI_EN Bit Value */

 /* ===== XDC PARITY_CTRL Register definition ===== */
#define XDC_PARITY_CTRL_PAR_DIS_BF_SRE               BIT(0)                                      /*!< 1 - CA parity is disabled before srf entry 0 - CA parity is not disabled before srf entry */
#define XDC_PARITY_CTRL_PAR_DIS_BF_SRE_OFS           0U                                          /*!< XDC PARITY CTRL: PAR_DIS_BF_SRE Bit Offset */
#define XDC_PARITY_CTRL_PAR_DIS_BF_SRE_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC PARITY CTRL: PAR_DIS_BF_SRE Bit Value */

 /* ===== XDC ALERT_CTRL Register definition ===== */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_EN             BIT(0)                                      /*!< Enable bit for DFI alert error interrupt, set this bit to enable error interrupt on ALERT_STA.alert_err_int. */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_EN_OFS         0U                                          /*!< XDC ALERT CTRL: ALERT_ERR_INT_EN Bit Offset */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_EN_VAL(regval)     (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ALERT CTRL: ALERT_ERR_INT_EN Bit Value */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_CLR            BIT(1)                                      /*!< Clear bit for DFI alert error interrupt, set this bit to clear error interrupt on ALERT_STA.alert_err_int. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_CLR_OFS        1U                                          /*!< XDC ALERT CTRL: ALERT_ERR_INT_CLR Bit Offset */
#define XDC_ALERT_CTRL_ALERT_ERR_INT_CLR_VAL(regval)    (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ALERT CTRL: ALERT_ERR_INT_CLR Bit Value */
#define XDC_ALERT_CTRL_ALERT_ERR_CNT_CLR            BIT(2)                                      /*!< Clear bit for DFI alert error counter, set this bit to clear error counter on ALERT_STA.alert_err_cnt. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ALERT_CTRL_ALERT_ERR_CNT_CLR_OFS        2U                                          /*!< XDC ALERT CTRL: ALERT_ERR_CNT_CLR Bit Offset */
#define XDC_ALERT_CTRL_ALERT_ERR_CNT_CLR_VAL(regval)    (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC ALERT CTRL: ALERT_ERR_CNT_CLR Bit Value */

 /* ===== XDC ALERT_STATUS Register definition ===== */
#define XDC_ALERT_STATUS_ALERT_ERR_INT                BIT(0)                                      /*!< If a parity/CRC error is detected on dfi_alert_n and ALERT_CTRL.alert_err_int_en is set, then this interrupt bit is set. It can be cleared by setting ALERT_CTRL.alert_err_int_clear. */
#define XDC_ALERT_STATUS_ALERT_ERR_CNT                BITS(1,16)

 /* ===== XDC DERATE_CTRL Register definition ===== */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_EN         BIT(0)                                      /*!< Enable bit for derate_temp_lim_int interrupt. */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_EN_OFS     0U                                          /*!< XDC DERATE CTRL: DERATE_TEMP_LIM_INT_EN Bit Offset */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_EN_VAL(regval) (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DERATE CTRL: DERATE_TEMP_LIM_INT_EN Bit Value */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_CLR         BIT(1)                                      /*!< Clear bit for derate_temp_lim_int interrupt. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_CLR_OFS     1U                                          /*!< XDC DERATE CTRL: DERATE_TEMP_LIM_INT_CLR Bit Offset */
#define XDC_DERATE_CTRL_DERATE_TEMP_LIM_INT_CLR_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DERATE CTRL: DERATE_TEMP_LIM_INT_CLR Bit Value */

 /* ===== XDC DERATE_STATUS Register definition ===== */
#define XDC_DERATE_STATUS_DERATE_TEMP_LIM_INT          BIT(0)                                      /*!< This bit can be cleared by setting DERATE_CTRL.derate_temp_lim_int_en. */

 /* ===== XDC DIMM_CTRL Register definition ===== */
#define XDC_DIMM_CTRL_ADDR_MIRR_EN                 BIT(0)                                      /*!< 0 - disable address mirror 1 - enable address mirror */
#define XDC_DIMM_CTRL_ADDR_MIRR_EN_OFS             0U                                          /*!< XDC DIMM CTRL: ADDR_MIRR_EN Bit Offset */
#define XDC_DIMM_CTRL_ADDR_MIRR_EN_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC DIMM CTRL: ADDR_MIRR_EN Bit Value */
#define XDC_DIMM_CTRL_DIS_BG_MIRR                  BIT(1)                                      /*!< 0 - enable bank groups bit mirror 1 - disable bank groups bit mirror */
#define XDC_DIMM_CTRL_DIS_BG_MIRR_OFS              1U                                          /*!< XDC DIMM CTRL: DIS_BG_MIRR Bit Offset */
#define XDC_DIMM_CTRL_DIS_BG_MIRR_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC DIMM CTRL: DIS_BG_MIRR Bit Value */

 /* ===== XDC ECC_CTRL0 Register definition ===== */
#define XDC_ECC_CTRL0_ECC_EN                       BIT(0)                                      /*!< 0 - disable ECC. 1 - enable ECC. */
#define XDC_ECC_CTRL0_ECC_EN_OFS                   0U                                          /*!< XDC ECC CTRL0: ECC_EN Bit Offset */
#define XDC_ECC_CTRL0_ECC_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC CTRL0: ECC_EN Bit Value */
#define XDC_ECC_CTRL0_ECC_TYPE                     BIT(1)                                      /*!< 0 - Select sideband ECC 1 - Select inline ECC */
#define XDC_ECC_CTRL0_ECC_TYPE_OFS                 1U                                          /*!< XDC ECC CTRL0: ECC_TYPE Bit Offset */
#define XDC_ECC_CTRL0_ECC_TYPE_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ECC CTRL0: ECC_TYPE Bit Value */
#define XDC_ECC_CTRL0_DBERR_CORRUPT_EN             BIT(4)                                      /*!< If set this field to 1 and detect an uncorrectable error, controller will perfrom 2-bit corruption to the recalculated ECC word during the subsequent write part of the normal RMW. */
#define XDC_ECC_CTRL0_DBERR_CORRUPT_EN_OFS         4U                                          /*!< XDC ECC CTRL0: DBERR_CORRUPT_EN Bit Offset */
#define XDC_ECC_CTRL0_DBERR_CORRUPT_EN_VAL(regval)     (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC ECC CTRL0: DBERR_CORRUPT_EN Bit Value */

 /* ===== XDC ECC_CTRL1 Register definition ===== */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_EN               BIT(0)                                      /*!< 0 - the parity region can not be accessed. 1 - the parity region can be accessed normally. */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_EN_OFS           0U                                          /*!< XDC ECC CTRL1: ECC_PAR_ACC_EN Bit Offset */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_EN_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC CTRL1: ECC_PAR_ACC_EN Bit Value */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_ERR_RESP_EN         BIT(1)                                      /*!< 0 - disable SLV_ERR on axi rresp for unpermitted access to parity region. 1 - enable SLV_ERR on axi rresp for unpermitted access to parity region. */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_ERR_RESP_EN_OFS     1U                                          /*!< XDC ECC CTRL1: ECC_PAR_ACC_ERR_RESP_EN Bit Offset */
#define XDC_ECC_CTRL1_ECC_PAR_ACC_ERR_RESP_EN_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ECC CTRL1: ECC_PAR_ACC_ERR_RESP_EN Bit Value */
#define XDC_ECC_CTRL1_ECC_CHNL_AUTO_REL_EN         BIT(4)                                      /*!< If enabled, ecc channel will be terminated when full block write or full block read is performed (all address within block are written or read). Reserved for debug. */
#define XDC_ECC_CTRL1_ECC_CHNL_AUTO_REL_EN_OFS     4U                                          /*!< XDC ECC CTRL1: ECC_CHNL_AUTO_REL_EN Bit Offset */
#define XDC_ECC_CTRL1_ECC_CHNL_AUTO_REL_EN_VAL(regval) (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC ECC CTRL1: ECC_CHNL_AUTO_REL_EN Bit Value */
#define XDC_ECC_CTRL1_ECC_WR_ALL_MWR_EN            BIT(5)                                      /*!< 1 - All the write ECC commands are masked write. 0 - The write ECC commands may be masked write or normal write. Reserved for debug. */
#define XDC_ECC_CTRL1_ECC_WR_ALL_MWR_EN_OFS        5U                                          /*!< XDC ECC CTRL1: ECC_WR_ALL_MWR_EN Bit Offset */
#define XDC_ECC_CTRL1_ECC_WR_ALL_MWR_EN_VAL(regval)    (BIT(5) & ((uint32_t)(regval) << 5))        /*!< XDC ECC CTRL1: ECC_WR_ALL_MWR_EN Bit Value */
#define XDC_ECC_CTRL1_ECC_RTK_EARLY_REL_EN         BIT(6)                                      /*!< 1 - ECC RTK can be released before read data is returned to CIF. 0 - ECC RTK can not be released before read data is returned to CIF. Reserved for debug. */
#define XDC_ECC_CTRL1_ECC_RTK_EARLY_REL_EN_OFS     6U                                          /*!< XDC ECC CTRL1: ECC_RTK_EARLY_REL_EN Bit Offset */
#define XDC_ECC_CTRL1_ECC_RTK_EARLY_REL_EN_VAL(regval) (BIT(6) & ((uint32_t)(regval) << 6))        /*!< XDC ECC CTRL1: ECC_RTK_EARLY_REL_EN Bit Value */
#define XDC_ECC_CTRL1_ECC_CHNL_IDLE_GAP_MASK       BITS(8,13)                                   /*!< XDC ECC CTRL1: ECC_CHNL_IDLE_GAP Bit Mask */
#define XDC_ECC_CTRL1_ECC_CHNL_IDLE_GAP_OFS        8U                                          /*!< XDC ECC CTRL1: ECC_CHNL_IDLE_GAP Bit Offset */
#define XDC_ECC_CTRL1_ECC_CHNL_IDLE_GAP(regval)    (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC ECC CTRL1: ECC_CHNL_IDLE_GAP Bit Value */
#define XDC_ECC_CTRL1_ECC_PROT_GRANU_MASK          BITS(16,17)                                   /*!< XDC ECC CTRL1: ECC_PROT_GRANU Bit Mask */
#define XDC_ECC_CTRL1_ECC_PROT_GRANU_OFS           16U                                          /*!< XDC ECC CTRL1: ECC_PROT_GRANU Bit Offset */
#define XDC_ECC_CTRL1_ECC_PROT_GRANU(regval)       (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< XDC ECC CTRL1: ECC_PROT_GRANU Bit Value */
#define XDC_ECC_CTRL1_ECC_PROT_MAP_MASK            BITS(20,27)                                   /*!< XDC ECC CTRL1: ECC_PROT_MAP Bit Mask */
#define XDC_ECC_CTRL1_ECC_PROT_MAP_OFS             20U                                          /*!< XDC ECC CTRL1: ECC_PROT_MAP Bit Offset */
#define XDC_ECC_CTRL1_ECC_PROT_MAP(regval)         (BITS(20,27) & ((uint32_t)(regval) << 20))        /*!< XDC ECC CTRL1: ECC_PROT_MAP Bit Value */
#define XDC_ECC_CTRL1_ECC_PROT_OTHER               BIT(28)                                      /*!< Indicate whether protect the region which is not covered by prot_map. 0 - Non-protected 1 - Protected */
#define XDC_ECC_CTRL1_ECC_PROT_OTHER_OFS           28U                                          /*!< XDC ECC CTRL1: ECC_PROT_OTHER Bit Offset */
#define XDC_ECC_CTRL1_ECC_PROT_OTHER_VAL(regval)       (BIT(28) & ((uint32_t)(regval) << 28))        /*!< XDC ECC CTRL1: ECC_PROT_OTHER Bit Value */

 /* ===== XDC ECC_RPT_CTRL Register definition ===== */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_EN              BIT(0)                                      /*!< 0 - disable single bit ECC error interrupt. 1 - enable single bit ECC error interrupt. */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_EN_OFS          0U                                          /*!< XDC ECC RPT CTRL: CORR_ERR_INT_EN Bit Offset */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_EN_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC RPT CTRL: CORR_ERR_INT_EN Bit Value */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_EN            BIT(1)                                      /*!< 0 - disable double bit ECC error interrupt. 1 - enable double bit ECC error interrupt. */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_EN_OFS        1U                                          /*!< XDC ECC RPT CTRL: UNCORR_ERR_INT_EN Bit Offset */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_EN_VAL(regval)    (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ECC RPT CTRL: UNCORR_ERR_INT_EN Bit Value */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_RESP_EN           BIT(2)                                      /*!< 0 - disable SLV_ERR on axi rresp for double bit ECC error. 1 - enable SLV_ERR on axi rresp for double bit ECC error. */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_RESP_EN_OFS       2U                                          /*!< XDC ECC RPT CTRL: UNCORR_ERR_RESP_EN Bit Offset */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_RESP_EN_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC ECC RPT CTRL: UNCORR_ERR_RESP_EN Bit Value */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_CLR             BIT(16)                                      /*!< Clear bit for single bit ECC error interrupt. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_CLR_OFS         16U                                          /*!< XDC ECC RPT CTRL: CORR_ERR_INT_CLR Bit Offset */
#define XDC_ECC_RPT_CTRL_CORR_ERR_INT_CLR_VAL(regval)     (BIT(16) & ((uint32_t)(regval) << 16))        /*!< XDC ECC RPT CTRL: CORR_ERR_INT_CLR Bit Value */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_CLR           BIT(17)                                      /*!< Clear bit for double bit ECC error interrupt. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_CLR_OFS       17U                                          /*!< XDC ECC RPT CTRL: UNCORR_ERR_INT_CLR Bit Offset */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_INT_CLR_VAL(regval)   (BIT(17) & ((uint32_t)(regval) << 17))        /*!< XDC ECC RPT CTRL: UNCORR_ERR_INT_CLR Bit Value */
#define XDC_ECC_RPT_CTRL_CORR_ERR_CNT_CLR             BIT(24)                                      /*!< Clear bit for single bit ECC error counter Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ECC_RPT_CTRL_CORR_ERR_CNT_CLR_OFS         24U                                          /*!< XDC ECC RPT CTRL: CORR_ERR_CNT_CLR Bit Offset */
#define XDC_ECC_RPT_CTRL_CORR_ERR_CNT_CLR_VAL(regval)     (BIT(24) & ((uint32_t)(regval) << 24))        /*!< XDC ECC RPT CTRL: CORR_ERR_CNT_CLR Bit Value */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_CNT_CLR           BIT(25)                                      /*!< Clear bit for double bit ECC error counter. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_CNT_CLR_OFS       25U                                          /*!< XDC ECC RPT CTRL: UNCORR_ERR_CNT_CLR Bit Offset */
#define XDC_ECC_RPT_CTRL_UNCORR_ERR_CNT_CLR_VAL(regval)   (BIT(25) & ((uint32_t)(regval) << 25))        /*!< XDC ECC RPT CTRL: UNCORR_ERR_CNT_CLR Bit Value */

 /* ===== XDC ECC_STATUS Register definition ===== */
#define XDC_ECC_STATUS_CORR_ERR_INT                 BIT(0)                                      /*!< Single bit error indicator. In sideband ECC mode, 1 bit per ECC lane. */
#define XDC_ECC_STATUS_UNCORR_ERR_INT               BIT(8)                                      /*!< Double bit error indicator. In sideband ECC mode, 1 bit per ECC lane. */
#define XDC_ECC_STATUS_CORR_BIT_IDX                 BITS(24,30)

 /* ===== XDC ECC_ERR_CNT Register definition ===== */
#define XDC_ECC_ERR_CNT_CORR_ERR_CNT                 BITS(0,15)
#define XDC_ECC_ERR_CNT_UNCORR_ERR_CNT               BITS(16,31)

 /* ===== XDC ECC_CORR_ADDR0 Register definition ===== */
#define XDC_ECC_CORR_ADDR0_CORR_RANK                    BIT(0)                                      /*!< Indicates the rank of the first read with single bit error. */
#define XDC_ECC_CORR_ADDR0_CORR_BGBK                    BITS(4,7)
#define XDC_ECC_CORR_ADDR0_CORR_ROW                     BITS(12,29)

 /* ===== XDC ECC_CORR_ADDR1 Register definition ===== */
#define XDC_ECC_CORR_ADDR1_CORR_COL                     BITS(0,9)

 /* ===== XDC ECC_CORR_DATA_FLAG0 Register definition ===== */
#define XDC_ECC_CORR_DATA_FLAG0_CORR_DATA_FLAG_31TO0         BITS(0,31)

 /* ===== XDC ECC_CORR_DATA_FLAG1 Register definition ===== */
#define XDC_ECC_CORR_DATA_FLAG1_CORR_DATA_FLAG_63TO32         BITS(0,31)

 /* ===== XDC ECC_CORR_ECC_FLAG Register definition ===== */
#define XDC_ECC_CORR_ECC_FLAG_CORR_PARITY_FLAG             BITS(0,7)

 /* ===== XDC ECC_UNCORR_ADDR0 Register definition ===== */
#define XDC_ECC_UNCORR_ADDR0_UNCORR_RANK                  BIT(0)                                      /*!< Indicates the rank of the first read with double bit error. */
#define XDC_ECC_UNCORR_ADDR0_UNCORR_BGBK                  BITS(4,7)
#define XDC_ECC_UNCORR_ADDR0_UNCORR_ROW                   BITS(12,29)

 /* ===== XDC ECC_UNCORR_ADDR1 Register definition ===== */
#define XDC_ECC_UNCORR_ADDR1_UNCORR_COL                   BITS(0,9)

 /* ===== XDC ECC_ERR_DATA0 Register definition ===== */
#define XDC_ECC_ERR_DATA0_ERR_DATA_31TO0               BITS(0,31)

 /* ===== XDC ECC_ERR_DATA1 Register definition ===== */
#define XDC_ECC_ERR_DATA1_ERR_DATA_63TO32              BITS(0,31)

 /* ===== XDC ECC_ERR_PARITY Register definition ===== */
#define XDC_ECC_ERR_PARITY_ERR_PARITY                   BITS(0,7)

 /* ===== XDC ECC_SCRB_CTRL Register definition ===== */
#define XDC_ECC_SCRB_CTRL_SCRB_EN                      BIT(0)                                      /*!< 0 - disable the background ECC scrubber. 1 - enable the background ECC scruber which generates read/write commands priodically. */
#define XDC_ECC_SCRB_CTRL_SCRB_EN_OFS                  0U                                          /*!< XDC ECC SCRB CTRL: SCRB_EN Bit Offset */
#define XDC_ECC_SCRB_CTRL_SCRB_EN_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB CTRL: SCRB_EN Bit Value */
#define XDC_ECC_SCRB_CTRL_SCRB_MODE                    BIT(1)                                      /*!< 0 - the background ECC scrubber generates read commands. 1 - the background ECC scrubber generates write commands. */
#define XDC_ECC_SCRB_CTRL_SCRB_MODE_OFS                1U                                          /*!< XDC ECC SCRB CTRL: SCRB_MODE Bit Offset */
#define XDC_ECC_SCRB_CTRL_SCRB_MODE_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC ECC SCRB CTRL: SCRB_MODE Bit Value */
#define XDC_ECC_SCRB_CTRL_SCRB_BURST_MASK              BITS(4,5)                                   /*!< XDC ECC SCRB CTRL: SCRB_BURST Bit Mask */
#define XDC_ECC_SCRB_CTRL_SCRB_BURST_OFS               4U                                          /*!< XDC ECC SCRB CTRL: SCRB_BURST Bit Offset */
#define XDC_ECC_SCRB_CTRL_SCRB_BURST(regval)           (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< XDC ECC SCRB CTRL: SCRB_BURST Bit Value */
#define XDC_ECC_SCRB_CTRL_SCRB_INTRVL_MASK             BITS(8,15)                                   /*!< XDC ECC SCRB CTRL: SCRB_INTRVL Bit Mask */
#define XDC_ECC_SCRB_CTRL_SCRB_INTRVL_OFS              8U                                          /*!< XDC ECC SCRB CTRL: SCRB_INTRVL Bit Offset */
#define XDC_ECC_SCRB_CTRL_SCRB_INTRVL(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< XDC ECC SCRB CTRL: SCRB_INTRVL Bit Value */
#define XDC_ECC_SCRB_CTRL_BIST_EN                      BIT(16)                                      /*!< 1 - normal scrub mode. 0 - BIST mode. */
#define XDC_ECC_SCRB_CTRL_BIST_EN_OFS                  16U                                          /*!< XDC ECC SCRB CTRL: BIST_EN Bit Offset */
#define XDC_ECC_SCRB_CTRL_BIST_EN_VAL(regval)              (BIT(16) & ((uint32_t)(regval) << 16))        /*!< XDC ECC SCRB CTRL: BIST_EN Bit Value */
#define XDC_ECC_SCRB_CTRL_BIST_MODE_MASK               BITS(20,21)                                   /*!< XDC ECC SCRB CTRL: BIST_MODE Bit Mask */
#define XDC_ECC_SCRB_CTRL_BIST_MODE_OFS                20U                                          /*!< XDC ECC SCRB CTRL: BIST_MODE Bit Offset */
#define XDC_ECC_SCRB_CTRL_BIST_MODE(regval)            (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< XDC ECC SCRB CTRL: BIST_MODE Bit Value */
#define XDC_ECC_SCRB_CTRL_BIST_4BEAT_INV               BIT(22)                                      /*!< 0 - repeat 4 beats data after 4 beats. 1 - invert 4 beats data after 4 beats. */
#define XDC_ECC_SCRB_CTRL_BIST_4BEAT_INV_OFS           22U                                          /*!< XDC ECC SCRB CTRL: BIST_4BEAT_INV Bit Offset */
#define XDC_ECC_SCRB_CTRL_BIST_4BEAT_INV_VAL(regval)       (BIT(22) & ((uint32_t)(regval) << 22))        /*!< XDC ECC SCRB CTRL: BIST_4BEAT_INV Bit Value */
#define XDC_ECC_SCRB_CTRL_BIST_BYTE_INV_MASK           BITS(24,25)                                   /*!< XDC ECC SCRB CTRL: BIST_BYTE_INV Bit Mask */
#define XDC_ECC_SCRB_CTRL_BIST_BYTE_INV_OFS            24U                                          /*!< XDC ECC SCRB CTRL: BIST_BYTE_INV Bit Offset */
#define XDC_ECC_SCRB_CTRL_BIST_BYTE_INV(regval)        (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< XDC ECC SCRB CTRL: BIST_BYTE_INV Bit Value */

 /* ===== XDC ECC_SCRB_STATUS Register definition ===== */
#define XDC_ECC_SCRB_STATUS_SCRB_DONE                    BIT(0)                                      /*!< Srubber done. If scrb_en is set to 0, this field will be cleared automatically. */
#define XDC_ECC_SCRB_STATUS_SCRB_PDI                     BIT(1)                                      /*!< Indicates whether the ECC scrubber has outstanding read commands in the FIFO. */
#define XDC_ECC_SCRB_STATUS_BIST_ERR                     BIT(4)                                      /*!< bist error status. */

 /* ===== XDC ECC_SCRB_ADDR0 Register definition ===== */
#define XDC_ECC_SCRB_ADDR0_SCRB_ADDR_START_0_MASK       BITS(0,31)                                   /*!< XDC ECC SCRB ADDR0: SCRB_ADDR_START_0 Bit Mask */
#define XDC_ECC_SCRB_ADDR0_SCRB_ADDR_START_0_OFS        0U                                          /*!< XDC ECC SCRB ADDR0: SCRB_ADDR_START_0 Bit Offset */
#define XDC_ECC_SCRB_ADDR0_SCRB_ADDR_START_0(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB ADDR0: SCRB_ADDR_START_0 Bit Value */

 /* ===== XDC ECC_SCRB_ADDR1 Register definition ===== */
#define XDC_ECC_SCRB_ADDR1_SCRB_ADDR_START_1            BIT(0)                                      /*!< Start address[x:32] for the ECC scrubber. */
#define XDC_ECC_SCRB_ADDR1_SCRB_ADDR_START_1_OFS        0U                                          /*!< XDC ECC SCRB ADDR1: SCRB_ADDR_START_1 Bit Offset */
#define XDC_ECC_SCRB_ADDR1_SCRB_ADDR_START_1_VAL(regval)    (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB ADDR1: SCRB_ADDR_START_1 Bit Value */

 /* ===== XDC ECC_SCRB_ADDR2 Register definition ===== */
#define XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0_MASK         BITS(0,31)                                   /*!< XDC ECC SCRB ADDR2: SCRB_ADDR_END_0 Bit Mask */
#define XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0_OFS          0U                                          /*!< XDC ECC SCRB ADDR2: SCRB_ADDR_END_0 Bit Offset */
#define XDC_ECC_SCRB_ADDR2_SCRB_ADDR_END_0(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB ADDR2: SCRB_ADDR_END_0 Bit Value */

 /* ===== XDC ECC_SCRB_ADDR3 Register definition ===== */
#define XDC_ECC_SCRB_ADDR3_SCRB_ADDR_END_1              BIT(0)                                      /*!< End address[x:32] for the ECC scrubber. */
#define XDC_ECC_SCRB_ADDR3_SCRB_ADDR_END_1_OFS          0U                                          /*!< XDC ECC SCRB ADDR3: SCRB_ADDR_END_1 Bit Offset */
#define XDC_ECC_SCRB_ADDR3_SCRB_ADDR_END_1_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB ADDR3: SCRB_ADDR_END_1 Bit Value */

 /* ===== XDC ECC_SCRB_WDATA0 Register definition ===== */
#define XDC_ECC_SCRB_WDATA0_SCRB_WDATA_0_MASK            BITS(0,31)                                   /*!< XDC ECC SCRB WDATA0: SCRB_WDATA_0 Bit Mask */
#define XDC_ECC_SCRB_WDATA0_SCRB_WDATA_0_OFS             0U                                          /*!< XDC ECC SCRB WDATA0: SCRB_WDATA_0 Bit Offset */
#define XDC_ECC_SCRB_WDATA0_SCRB_WDATA_0(regval)         (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< XDC ECC SCRB WDATA0: SCRB_WDATA_0 Bit Value */

 /* ===== XDC BIST_ERR_DATA Register definition ===== */
#define XDC_BIST_ERR_DATA_BIST_ERR_DATA                BITS(0,15)

 /* ===== XDC BIST_EXP_DATA Register definition ===== */
#define XDC_BIST_EXP_DATA_BIST_EXP_DATA                BITS(0,15)

 /* ===== XDC SCHD_CTRL Register definition ===== */
#define XDC_SCHD_CTRL_PRF_WR                       BIT(0)                                      /*!< Set it to make write operation has higher priority than read operation. */
#define XDC_SCHD_CTRL_PRF_WR_OFS                   0U                                          /*!< XDC SCHD CTRL: PRF_WR Bit Offset */
#define XDC_SCHD_CTRL_PRF_WR_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC SCHD CTRL: PRF_WR Bit Value */
#define XDC_SCHD_CTRL_PGC_EN                       BIT(1)                                      /*!< If set this field to 1, bank is kept open only while there are page hit wirte/read command available in the CAM to that bank. This field is reserved for future use. */
#define XDC_SCHD_CTRL_PGC_EN_OFS                   1U                                          /*!< XDC SCHD CTRL: PGC_EN Bit Offset */
#define XDC_SCHD_CTRL_PGC_EN_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC SCHD CTRL: PGC_EN Bit Value */
#define XDC_SCHD_CTRL_OPT_ACT                      BIT(2)                                      /*!< Optimize ACT scheduling for LPDDR4. This field is reserved for future use. */
#define XDC_SCHD_CTRL_OPT_ACT_OFS                  2U                                          /*!< XDC SCHD CTRL: OPT_ACT Bit Offset */
#define XDC_SCHD_CTRL_OPT_ACT_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC SCHD CTRL: OPT_ACT Bit Value */
#define XDC_SCHD_CTRL_RW_SWITCH_GAP_MASK           BITS(8,14)                                   /*!< XDC SCHD CTRL: RW_SWITCH_GAP Bit Mask */
#define XDC_SCHD_CTRL_RW_SWITCH_GAP_OFS            8U                                          /*!< XDC SCHD CTRL: RW_SWITCH_GAP Bit Offset */
#define XDC_SCHD_CTRL_RW_SWITCH_GAP(regval)        (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< XDC SCHD CTRL: RW_SWITCH_GAP Bit Value */
#define XDC_SCHD_CTRL_PGC_TIME_MASK                BITS(16,23)                                   /*!< XDC SCHD CTRL: PGC_TIME Bit Mask */
#define XDC_SCHD_CTRL_PGC_TIME_OFS                 16U                                          /*!< XDC SCHD CTRL: PGC_TIME Bit Offset */
#define XDC_SCHD_CTRL_PGC_TIME(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< XDC SCHD CTRL: PGC_TIME Bit Value */
#define XDC_SCHD_CTRL_MAX_RANK_WR_MASK             BITS(24,27)                                   /*!< XDC SCHD CTRL: MAX_RANK_WR Bit Mask */
#define XDC_SCHD_CTRL_MAX_RANK_WR_OFS              24U                                          /*!< XDC SCHD CTRL: MAX_RANK_WR Bit Offset */
#define XDC_SCHD_CTRL_MAX_RANK_WR(regval)          (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC SCHD CTRL: MAX_RANK_WR Bit Value */
#define XDC_SCHD_CTRL_MAX_RANK_RD_MASK             BITS(28,31)                                   /*!< XDC SCHD CTRL: MAX_RANK_RD Bit Mask */
#define XDC_SCHD_CTRL_MAX_RANK_RD_OFS              28U                                          /*!< XDC SCHD CTRL: MAX_RANK_RD Bit Offset */
#define XDC_SCHD_CTRL_MAX_RANK_RD(regval)          (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< XDC SCHD CTRL: MAX_RANK_RD Bit Value */

 /* ===== XDC RDCAM_CTRL Register definition ===== */
#define XDC_RDCAM_CTRL_RD_MAX_STR_MASK              BITS(0,15)                                   /*!< XDC RDCAM CTRL: RD_MAX_STR Bit Mask */
#define XDC_RDCAM_CTRL_RD_MAX_STR_OFS               0U                                          /*!< XDC RDCAM CTRL: RD_MAX_STR Bit Offset */
#define XDC_RDCAM_CTRL_RD_MAX_STR(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC RDCAM CTRL: RD_MAX_STR Bit Value */
#define XDC_RDCAM_CTRL_RD_RUN_LEN_MASK              BITS(16,23)                                   /*!< XDC RDCAM CTRL: RD_RUN_LEN Bit Mask */
#define XDC_RDCAM_CTRL_RD_RUN_LEN_OFS               16U                                          /*!< XDC RDCAM CTRL: RD_RUN_LEN Bit Offset */
#define XDC_RDCAM_CTRL_RD_RUN_LEN(regval)           (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< XDC RDCAM CTRL: RD_RUN_LEN Bit Value */

 /* ===== XDC WRCAM_CTRL Register definition ===== */
#define XDC_WRCAM_CTRL_WR_MAX_STR_MASK              BITS(0,15)                                   /*!< XDC WRCAM CTRL: WR_MAX_STR Bit Mask */
#define XDC_WRCAM_CTRL_WR_MAX_STR_OFS               0U                                          /*!< XDC WRCAM CTRL: WR_MAX_STR Bit Offset */
#define XDC_WRCAM_CTRL_WR_MAX_STR(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC WRCAM CTRL: WR_MAX_STR Bit Value */
#define XDC_WRCAM_CTRL_WR_RUN_LEN_MASK              BITS(16,23)                                   /*!< XDC WRCAM CTRL: WR_RUN_LEN Bit Mask */
#define XDC_WRCAM_CTRL_WR_RUN_LEN_OFS               16U                                          /*!< XDC WRCAM CTRL: WR_RUN_LEN Bit Offset */
#define XDC_WRCAM_CTRL_WR_RUN_LEN(regval)           (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< XDC WRCAM CTRL: WR_RUN_LEN Bit Value */

 /* ===== XDC FSM_STATUS Register definition ===== */
#define XDC_FSM_STATUS_GFSM_MODE                    BITS(0,2)
#define XDC_FSM_STATUS_SRE_FLAG                     BIT(3)                                      /*!< Reserved */
#define XDC_FSM_STATUS_SRF_STAGE                    BITS(4,5)
#define XDC_FSM_STATUS_SRF_TYPE                     BITS(6,7)

 /* ===== XDC MISC_CTRL0 Register definition ===== */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_RD              BIT(0)                                      /*!< If set, then disable optimized max_rank_rd feature. */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_RD_OFS          0U                                          /*!< XDC MISC CTRL0: DIS_MAX_RANK_RD Bit Offset */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_RD_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC MISC CTRL0: DIS_MAX_RANK_RD Bit Value */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_WR              BIT(1)                                      /*!< If set, then disable optimized max_rank_wr feature. */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_WR_OFS          1U                                          /*!< XDC MISC CTRL0: DIS_MAX_RANK_WR Bit Offset */
#define XDC_MISC_CTRL0_DIS_MAX_RANK_WR_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC MISC CTRL0: DIS_MAX_RANK_WR Bit Value */
#define XDC_MISC_CTRL0_DIS_DQ                       BIT(2)                                      /*!< If set, then there is no data will be read from CAM. */
#define XDC_MISC_CTRL0_DIS_DQ_OFS                   2U                                          /*!< XDC MISC CTRL0: DIS_DQ Bit Offset */
#define XDC_MISC_CTRL0_DIS_DQ_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< XDC MISC CTRL0: DIS_DQ Bit Value */
#define XDC_MISC_CTRL0_DIS_CIF                      BIT(3)                                      /*!< If set, then incoming data will not be received by core module. */
#define XDC_MISC_CTRL0_DIS_CIF_OFS                  3U                                          /*!< XDC MISC CTRL0: DIS_CIF Bit Offset */
#define XDC_MISC_CTRL0_DIS_CIF_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< XDC MISC CTRL0: DIS_CIF Bit Value */
#define XDC_MISC_CTRL0_CAM_OOO_EN                   BIT(4)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_CAM_OOO_EN_OFS               4U                                          /*!< XDC MISC CTRL0: CAM_OOO_EN Bit Offset */
#define XDC_MISC_CTRL0_CAM_OOO_EN_VAL(regval)           (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC MISC CTRL0: CAM_OOO_EN Bit Value */
#define XDC_MISC_CTRL0_RD_ID_OOO_EN                 BIT(5)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_RD_ID_OOO_EN_OFS             5U                                          /*!< XDC MISC CTRL0: RD_ID_OOO_EN Bit Offset */
#define XDC_MISC_CTRL0_RD_ID_OOO_EN_VAL(regval)         (BIT(5) & ((uint32_t)(regval) << 5))        /*!< XDC MISC CTRL0: RD_ID_OOO_EN Bit Value */
#define XDC_MISC_CTRL0_RD_INTRLV_EN                 BIT(6)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_RD_INTRLV_EN_OFS             6U                                          /*!< XDC MISC CTRL0: RD_INTRLV_EN Bit Offset */
#define XDC_MISC_CTRL0_RD_INTRLV_EN_VAL(regval)         (BIT(6) & ((uint32_t)(regval) << 6))        /*!< XDC MISC CTRL0: RD_INTRLV_EN Bit Value */
#define XDC_MISC_CTRL0_SRE_IGNORE_CAM               BIT(8)                                      /*!< 0 - CAM must be empty before entering self-refresh 1 - Ignore CAM state before entering self-refresh */
#define XDC_MISC_CTRL0_SRE_IGNORE_CAM_OFS           8U                                          /*!< XDC MISC CTRL0: SRE_IGNORE_CAM Bit Offset */
#define XDC_MISC_CTRL0_SRE_IGNORE_CAM_VAL(regval)       (BIT(8) & ((uint32_t)(regval) << 8))        /*!< XDC MISC CTRL0: SRE_IGNORE_CAM Bit Value */
#define XDC_MISC_CTRL0_STAY_IN_SRF                  BIT(9)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_STAY_IN_SRF_OFS              9U                                          /*!< XDC MISC CTRL0: STAY_IN_SRF Bit Offset */
#define XDC_MISC_CTRL0_STAY_IN_SRF_VAL(regval)          (BIT(9) & ((uint32_t)(regval) << 9))        /*!< XDC MISC CTRL0: STAY_IN_SRF Bit Value */
#define XDC_MISC_CTRL0_RD_TAB_RSV0                  BIT(16)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_RD_TAB_RSV0_OFS              16U                                          /*!< XDC MISC CTRL0: RD_TAB_RSV0 Bit Offset */
#define XDC_MISC_CTRL0_RD_TAB_RSV0_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< XDC MISC CTRL0: RD_TAB_RSV0 Bit Value */
#define XDC_MISC_CTRL0_WR_TAB_RSV0                  BIT(17)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_WR_TAB_RSV0_OFS              17U                                          /*!< XDC MISC CTRL0: WR_TAB_RSV0 Bit Offset */
#define XDC_MISC_CTRL0_WR_TAB_RSV0_VAL(regval)          (BIT(17) & ((uint32_t)(regval) << 17))        /*!< XDC MISC CTRL0: WR_TAB_RSV0 Bit Value */
#define XDC_MISC_CTRL0_RD_TIMEOUT_INT_CLR           BIT(20)                                      /*!< Clear bit for single bit ECC error interrupt. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MISC_CTRL0_RD_TIMEOUT_INT_CLR_OFS       20U                                          /*!< XDC MISC CTRL0: RD_TIMEOUT_INT_CLR Bit Offset */
#define XDC_MISC_CTRL0_RD_TIMEOUT_INT_CLR_VAL(regval)   (BIT(20) & ((uint32_t)(regval) << 20))        /*!< XDC MISC CTRL0: RD_TIMEOUT_INT_CLR Bit Value */
#define XDC_MISC_CTRL0_REG_INIT_DONE                BIT(31)                                      /*!< Reserved */
#define XDC_MISC_CTRL0_REG_INIT_DONE_OFS            31U                                          /*!< XDC MISC CTRL0: REG_INIT_DONE Bit Offset */
#define XDC_MISC_CTRL0_REG_INIT_DONE_VAL(regval)        (BIT(31) & ((uint32_t)(regval) << 31))        /*!< XDC MISC CTRL0: REG_INIT_DONE Bit Value */

 /* ===== XDC MISC_CTRL1 Register definition ===== */
#define XDC_MISC_CTRL1_ZQCS                         BIT(0)                                      /*!< Set this bit to request XDC to issue zqcs to DDR4 or ZQCAL/ZQLAT to LPDDR4. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MISC_CTRL1_ZQCS_OFS                     0U                                          /*!< XDC MISC CTRL1: ZQCS Bit Offset */
#define XDC_MISC_CTRL1_ZQCS_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC MISC CTRL1: ZQCS Bit Value */
#define XDC_MISC_CTRL1_CTRLUPD                      BIT(1)                                      /*!< Set this bit to request XDC to issue ctrlupd to PHY. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MISC_CTRL1_CTRLUPD_OFS                  1U                                          /*!< XDC MISC CTRL1: CTRLUPD Bit Offset */
#define XDC_MISC_CTRL1_CTRLUPD_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< XDC MISC CTRL1: CTRLUPD Bit Value */
#define XDC_MISC_CTRL1_RANK0_REF                    BIT(4)                                      /*!< Set this bit to request XDC to issue refresh to rank0. This operation can be performed only when REF_CTRL.dis_auto_ref = 1. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MISC_CTRL1_RANK0_REF_OFS                4U                                          /*!< XDC MISC CTRL1: RANK0_REF Bit Offset */
#define XDC_MISC_CTRL1_RANK0_REF_VAL(regval)            (BIT(4) & ((uint32_t)(regval) << 4))        /*!< XDC MISC CTRL1: RANK0_REF Bit Value */
#define XDC_MISC_CTRL1_RANK1_REF                    BIT(5)                                      /*!< Set this bit to request XDC to issue refresh to rank1. This operation can be performed only when REF_CTRL.dis_auto_ref = 1. Note: The hardware automatically clears this bit after it has been synchronized to XDC clock domain. */
#define XDC_MISC_CTRL1_RANK1_REF_OFS                5U                                          /*!< XDC MISC CTRL1: RANK1_REF Bit Offset */
#define XDC_MISC_CTRL1_RANK1_REF_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5))        /*!< XDC MISC CTRL1: RANK1_REF Bit Value */

 /* ===== XDC MISC_STATUS Register definition ===== */
#define XDC_MISC_STATUS_ZQCS_BUSY                    BIT(0)                                      /*!< Indicate that zqcs request has been received and has not done when it assert. */
#define XDC_MISC_STATUS_CTRLUPD_BUSY                 BIT(1)                                      /*!< Indicate that ctrlupd request has been received and has not done when it assert. */
#define XDC_MISC_STATUS_WR_QUE_EMPTY                 BIT(2)                                      /*!< Indicate the write cam and write buffer are both empty. */
#define XDC_MISC_STATUS_RD_QUE_EMPTY                 BIT(3)                                      /*!< Indicate the read cam and read buffer are both empty. */
#define XDC_MISC_STATUS_WR_BUF_EMPTY                 BIT(4)                                      /*!< Indicate the write buffer is empty. */
#define XDC_MISC_STATUS_RD_BUF_EMPTY                 BIT(5)                                      /*!< Indicate the read buffer is empty. */
#define XDC_MISC_STATUS_WR_STALL                     BIT(6)                                      /*!< Indicate that write channel has been stalled, used for debug. */
#define XDC_MISC_STATUS_RD_STALL                     BIT(7)                                      /*!< Indicate that read channel has been stalled, used for debug. */
#define XDC_MISC_STATUS_RANK0_REF_BUSY               BIT(8)                                      /*!< Indicate that refresh to rank0 has been received and has not been done when it assert. */
#define XDC_MISC_STATUS_RANK1_REF_BUSY               BIT(9)                                      /*!< Indicate that refresh to rank1 has been received and has not been done when it assert. */
#define XDC_MISC_STATUS_RD_TIMEOUT_INT               BIT(16)                                      /*!< Indicate that whether read timeout has occured. */

 /* ===== XDC INIT_TMG0 Register definition ===== */
#define XDC_INIT_TMG0_PRE_CKE_MASK                 BITS(0,11)                                   /*!< XDC INIT TMG0: PRE_CKE Bit Mask */
#define XDC_INIT_TMG0_PRE_CKE_OFS                  0U                                          /*!< XDC INIT TMG0: PRE_CKE Bit Offset */
#define XDC_INIT_TMG0_PRE_CKE(regval)              (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< XDC INIT TMG0: PRE_CKE Bit Value */
#define XDC_INIT_TMG0_POST_CKE_MASK                BITS(16,25)                                   /*!< XDC INIT TMG0: POST_CKE Bit Mask */
#define XDC_INIT_TMG0_POST_CKE_OFS                 16U                                          /*!< XDC INIT TMG0: POST_CKE Bit Offset */
#define XDC_INIT_TMG0_POST_CKE(regval)             (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< XDC INIT TMG0: POST_CKE Bit Value */

 /* ===== XDC INIT_TMG1 Register definition ===== */
#define XDC_INIT_TMG1_DRAM_RSTN_MASK               BITS(0,8)                                   /*!< XDC INIT TMG1: DRAM_RSTN Bit Mask */
#define XDC_INIT_TMG1_DRAM_RSTN_OFS                0U                                          /*!< XDC INIT TMG1: DRAM_RSTN Bit Offset */
#define XDC_INIT_TMG1_DRAM_RSTN(regval)            (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< XDC INIT TMG1: DRAM_RSTN Bit Value */
#define XDC_INIT_TMG1_ZQINIT_MASK                  BITS(16,23)                                   /*!< XDC INIT TMG1: ZQINIT Bit Mask */
#define XDC_INIT_TMG1_ZQINIT_OFS                   16U                                          /*!< XDC INIT TMG1: ZQINIT Bit Offset */
#define XDC_INIT_TMG1_ZQINIT(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< XDC INIT TMG1: ZQINIT Bit Value */

 /* ===== XDC DDR_TMG0_F0 Register definition ===== */
#define XDC_DDR_TMG0_F0_T_FAW_MASK                   BITS(0,5)                                   /*!< XDC DDR TMG0 F0: T_FAW Bit Mask */
#define XDC_DDR_TMG0_F0_T_FAW_OFS                    0U                                          /*!< XDC DDR TMG0 F0: T_FAW Bit Offset */
#define XDC_DDR_TMG0_F0_T_FAW(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG0 F0: T_FAW Bit Value */
#define XDC_DDR_TMG0_F0_T_RAS_MIN_MASK               BITS(8,13)                                   /*!< XDC DDR TMG0 F0: T_RAS_MIN Bit Mask */
#define XDC_DDR_TMG0_F0_T_RAS_MIN_OFS                8U                                          /*!< XDC DDR TMG0 F0: T_RAS_MIN Bit Offset */
#define XDC_DDR_TMG0_F0_T_RAS_MIN(regval)            (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG0 F0: T_RAS_MIN Bit Value */
#define XDC_DDR_TMG0_F0_T_RAS_MAX_MASK               BITS(16,22)                                   /*!< XDC DDR TMG0 F0: T_RAS_MAX Bit Mask */
#define XDC_DDR_TMG0_F0_T_RAS_MAX_OFS                16U                                          /*!< XDC DDR TMG0 F0: T_RAS_MAX Bit Offset */
#define XDC_DDR_TMG0_F0_T_RAS_MAX(regval)            (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG0 F0: T_RAS_MAX Bit Value */
#define XDC_DDR_TMG0_F0_T_WR2PRE_MASK                BITS(24,30)                                   /*!< XDC DDR TMG0 F0: T_WR2PRE Bit Mask */
#define XDC_DDR_TMG0_F0_T_WR2PRE_OFS                 24U                                          /*!< XDC DDR TMG0 F0: T_WR2PRE Bit Offset */
#define XDC_DDR_TMG0_F0_T_WR2PRE(regval)             (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG0 F0: T_WR2PRE Bit Value */

 /* ===== XDC DDR_TMG1_F0 Register definition ===== */
#define XDC_DDR_TMG1_F0_T_XP_MASK                    BITS(0,4)                                   /*!< XDC DDR TMG1 F0: T_XP Bit Mask */
#define XDC_DDR_TMG1_F0_T_XP_OFS                     0U                                          /*!< XDC DDR TMG1 F0: T_XP Bit Offset */
#define XDC_DDR_TMG1_F0_T_XP(regval)                 (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG1 F0: T_XP Bit Value */
#define XDC_DDR_TMG1_F0_T_RC_MASK                    BITS(8,14)                                   /*!< XDC DDR TMG1 F0: T_RC Bit Mask */
#define XDC_DDR_TMG1_F0_T_RC_OFS                     8U                                          /*!< XDC DDR TMG1 F0: T_RC Bit Offset */
#define XDC_DDR_TMG1_F0_T_RC(regval)                 (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG1 F0: T_RC Bit Value */
#define XDC_DDR_TMG1_F0_T_RD2PRE_MASK                BITS(16,21)                                   /*!< XDC DDR TMG1 F0: T_RD2PRE Bit Mask */
#define XDC_DDR_TMG1_F0_T_RD2PRE_OFS                 16U                                          /*!< XDC DDR TMG1 F0: T_RD2PRE Bit Offset */
#define XDC_DDR_TMG1_F0_T_RD2PRE(regval)             (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG1 F0: T_RD2PRE Bit Value */

 /* ===== XDC DDR_TMG2_F0 Register definition ===== */
#define XDC_DDR_TMG2_F0_T_WR2RD_MASK                 BITS(0,5)                                   /*!< XDC DDR TMG2 F0: T_WR2RD Bit Mask */
#define XDC_DDR_TMG2_F0_T_WR2RD_OFS                  0U                                          /*!< XDC DDR TMG2 F0: T_WR2RD Bit Offset */
#define XDC_DDR_TMG2_F0_T_WR2RD(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG2 F0: T_WR2RD Bit Value */
#define XDC_DDR_TMG2_F0_T_WR_LAT_MASK                BITS(8,13)                                   /*!< XDC DDR TMG2 F0: T_WR_LAT Bit Mask */
#define XDC_DDR_TMG2_F0_T_WR_LAT_OFS                 8U                                          /*!< XDC DDR TMG2 F0: T_WR_LAT Bit Offset */
#define XDC_DDR_TMG2_F0_T_WR_LAT(regval)             (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG2 F0: T_WR_LAT Bit Value */
#define XDC_DDR_TMG2_F0_T_RD2WR_MASK                 BITS(16,21)                                   /*!< XDC DDR TMG2 F0: T_RD2WR Bit Mask */
#define XDC_DDR_TMG2_F0_T_RD2WR_OFS                  16U                                          /*!< XDC DDR TMG2 F0: T_RD2WR Bit Offset */
#define XDC_DDR_TMG2_F0_T_RD2WR(regval)              (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG2 F0: T_RD2WR Bit Value */
#define XDC_DDR_TMG2_F0_T_RD_LAT_MASK                BITS(24,29)                                   /*!< XDC DDR TMG2 F0: T_RD_LAT Bit Mask */
#define XDC_DDR_TMG2_F0_T_RD_LAT_OFS                 24U                                          /*!< XDC DDR TMG2 F0: T_RD_LAT Bit Offset */
#define XDC_DDR_TMG2_F0_T_RD_LAT(regval)             (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG2 F0: T_RD_LAT Bit Value */

 /* ===== XDC DDR_TMG3_F0 Register definition ===== */
#define XDC_DDR_TMG3_F0_T_MOD_MASK                   BITS(0,9)                                   /*!< XDC DDR TMG3 F0: T_MOD Bit Mask */
#define XDC_DDR_TMG3_F0_T_MOD_OFS                    0U                                          /*!< XDC DDR TMG3 F0: T_MOD Bit Offset */
#define XDC_DDR_TMG3_F0_T_MOD(regval)                (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG3 F0: T_MOD Bit Value */
#define XDC_DDR_TMG3_F0_T_MRD_MASK                   BITS(16,25)                                   /*!< XDC DDR TMG3 F0: T_MRD Bit Mask */
#define XDC_DDR_TMG3_F0_T_MRD_OFS                    16U                                          /*!< XDC DDR TMG3 F0: T_MRD Bit Offset */
#define XDC_DDR_TMG3_F0_T_MRD(regval)                (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG3 F0: T_MRD Bit Value */

 /* ===== XDC DDR_TMG4_F0 Register definition ===== */
#define XDC_DDR_TMG4_F0_T_RRD_MASK                   BITS(0,4)                                   /*!< XDC DDR TMG4 F0: T_RRD Bit Mask */
#define XDC_DDR_TMG4_F0_T_RRD_OFS                    0U                                          /*!< XDC DDR TMG4 F0: T_RRD Bit Offset */
#define XDC_DDR_TMG4_F0_T_RRD(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG4 F0: T_RRD Bit Value */
#define XDC_DDR_TMG4_F0_T_RCD_MASK                   BITS(8,12)                                   /*!< XDC DDR TMG4 F0: T_RCD Bit Mask */
#define XDC_DDR_TMG4_F0_T_RCD_OFS                    8U                                          /*!< XDC DDR TMG4 F0: T_RCD Bit Offset */
#define XDC_DDR_TMG4_F0_T_RCD(regval)                (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG4 F0: T_RCD Bit Value */
#define XDC_DDR_TMG4_F0_T_RP_MASK                    BITS(16,20)                                   /*!< XDC DDR TMG4 F0: T_RP Bit Mask */
#define XDC_DDR_TMG4_F0_T_RP_OFS                     16U                                          /*!< XDC DDR TMG4 F0: T_RP Bit Offset */
#define XDC_DDR_TMG4_F0_T_RP(regval)                 (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG4 F0: T_RP Bit Value */
#define XDC_DDR_TMG4_F0_T_CCD_MASK                   BITS(24,27)                                   /*!< XDC DDR TMG4 F0: T_CCD Bit Mask */
#define XDC_DDR_TMG4_F0_T_CCD_OFS                    24U                                          /*!< XDC DDR TMG4 F0: T_CCD Bit Offset */
#define XDC_DDR_TMG4_F0_T_CCD(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG4 F0: T_CCD Bit Value */

 /* ===== XDC DDR_TMG5_F0 Register definition ===== */
#define XDC_DDR_TMG5_F0_T_CKE_MASK                   BITS(0,4)                                   /*!< XDC DDR TMG5 F0: T_CKE Bit Mask */
#define XDC_DDR_TMG5_F0_T_CKE_OFS                    0U                                          /*!< XDC DDR TMG5 F0: T_CKE Bit Offset */
#define XDC_DDR_TMG5_F0_T_CKE(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG5 F0: T_CKE Bit Value */
#define XDC_DDR_TMG5_F0_T_CKESR_MASK                 BITS(8,13)                                   /*!< XDC DDR TMG5 F0: T_CKESR Bit Mask */
#define XDC_DDR_TMG5_F0_T_CKESR_OFS                  8U                                          /*!< XDC DDR TMG5 F0: T_CKESR Bit Offset */
#define XDC_DDR_TMG5_F0_T_CKESR(regval)              (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG5 F0: T_CKESR Bit Value */
#define XDC_DDR_TMG5_F0_T_CKSRE_MASK                 BITS(16,22)                                   /*!< XDC DDR TMG5 F0: T_CKSRE Bit Mask */
#define XDC_DDR_TMG5_F0_T_CKSRE_OFS                  16U                                          /*!< XDC DDR TMG5 F0: T_CKSRE Bit Offset */
#define XDC_DDR_TMG5_F0_T_CKSRE(regval)              (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG5 F0: T_CKSRE Bit Value */
#define XDC_DDR_TMG5_F0_T_CKSRX_MASK                 BITS(24,27)                                   /*!< XDC DDR TMG5 F0: T_CKSRX Bit Mask */
#define XDC_DDR_TMG5_F0_T_CKSRX_OFS                  24U                                          /*!< XDC DDR TMG5 F0: T_CKSRX Bit Offset */
#define XDC_DDR_TMG5_F0_T_CKSRX(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG5 F0: T_CKSRX Bit Value */

 /* ===== XDC DDR_TMG6_F0 Register definition ===== */
#define XDC_DDR_TMG6_F0_T_XS_MASK                    BITS(0,9)                                   /*!< XDC DDR TMG6 F0: T_XS Bit Mask */
#define XDC_DDR_TMG6_F0_T_XS_OFS                     0U                                          /*!< XDC DDR TMG6 F0: T_XS Bit Offset */
#define XDC_DDR_TMG6_F0_T_XS(regval)                 (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG6 F0: T_XS Bit Value */
#define XDC_DDR_TMG6_F0_T_XS_ABORT_MASK              BITS(10,19)                                   /*!< XDC DDR TMG6 F0: T_XS_ABORT Bit Mask */
#define XDC_DDR_TMG6_F0_T_XS_ABORT_OFS               10U                                          /*!< XDC DDR TMG6 F0: T_XS_ABORT Bit Offset */
#define XDC_DDR_TMG6_F0_T_XS_ABORT(regval)           (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< XDC DDR TMG6 F0: T_XS_ABORT Bit Value */
#define XDC_DDR_TMG6_F0_T_XS_FAST_MASK               BITS(20,29)                                   /*!< XDC DDR TMG6 F0: T_XS_FAST Bit Mask */
#define XDC_DDR_TMG6_F0_T_XS_FAST_OFS                20U                                          /*!< XDC DDR TMG6 F0: T_XS_FAST Bit Offset */
#define XDC_DDR_TMG6_F0_T_XS_FAST(regval)            (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG6 F0: T_XS_FAST Bit Value */

 /* ===== XDC DDR_TMG7_F0 Register definition ===== */
#define XDC_DDR_TMG7_F0_T_WR_MPR_MASK                BITS(0,5)                                   /*!< XDC DDR TMG7 F0: T_WR_MPR Bit Mask */
#define XDC_DDR_TMG7_F0_T_WR_MPR_OFS                 0U                                          /*!< XDC DDR TMG7 F0: T_WR_MPR Bit Offset */
#define XDC_DDR_TMG7_F0_T_WR_MPR(regval)             (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG7 F0: T_WR_MPR Bit Value */
#define XDC_DDR_TMG7_F0_T_MRD_PDA_MASK               BITS(8,12)                                   /*!< XDC DDR TMG7 F0: T_MRD_PDA Bit Mask */
#define XDC_DDR_TMG7_F0_T_MRD_PDA_OFS                8U                                          /*!< XDC DDR TMG7 F0: T_MRD_PDA Bit Offset */
#define XDC_DDR_TMG7_F0_T_MRD_PDA(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG7 F0: T_MRD_PDA Bit Value */
#define XDC_DDR_TMG7_F0_T_XS_DLL_MASK                BITS(16,27)                                   /*!< XDC DDR TMG7 F0: T_XS_DLL Bit Mask */
#define XDC_DDR_TMG7_F0_T_XS_DLL_OFS                 16U                                          /*!< XDC DDR TMG7 F0: T_XS_DLL Bit Offset */
#define XDC_DDR_TMG7_F0_T_XS_DLL(regval)             (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG7 F0: T_XS_DLL Bit Value */

 /* ===== XDC DDR_TMG8_F0 Register definition ===== */
#define XDC_DDR_TMG8_F0_T_RRD_S_MASK                 BITS(0,3)                                   /*!< XDC DDR TMG8 F0: T_RRD_S Bit Mask */
#define XDC_DDR_TMG8_F0_T_RRD_S_OFS                  0U                                          /*!< XDC DDR TMG8 F0: T_RRD_S Bit Offset */
#define XDC_DDR_TMG8_F0_T_RRD_S(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG8 F0: T_RRD_S Bit Value */
#define XDC_DDR_TMG8_F0_T_CCD_S_MASK                 BITS(8,10)                                   /*!< XDC DDR TMG8 F0: T_CCD_S Bit Mask */
#define XDC_DDR_TMG8_F0_T_CCD_S_OFS                  8U                                          /*!< XDC DDR TMG8 F0: T_CCD_S Bit Offset */
#define XDC_DDR_TMG8_F0_T_CCD_S(regval)              (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG8 F0: T_CCD_S Bit Value */
#define XDC_DDR_TMG8_F0_T_WR2RD_S_MASK               BITS(16,21)                                   /*!< XDC DDR TMG8 F0: T_WR2RD_S Bit Mask */
#define XDC_DDR_TMG8_F0_T_WR2RD_S_OFS                16U                                          /*!< XDC DDR TMG8 F0: T_WR2RD_S Bit Offset */
#define XDC_DDR_TMG8_F0_T_WR2RD_S(regval)            (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG8 F0: T_WR2RD_S Bit Value */
#define XDC_DDR_TMG8_F0_WR_PRE                       BIT(24)                                      /*!< DDR4 write preamble setting: 0 - 1tCK preamble 1 - 2tCK preamble */
#define XDC_DDR_TMG8_F0_WR_PRE_OFS                   24U                                          /*!< XDC DDR TMG8 F0: WR_PRE Bit Offset */
#define XDC_DDR_TMG8_F0_WR_PRE_VAL(regval)               (BIT(24) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG8 F0: WR_PRE Bit Value */

 /* ===== XDC DDR_TMG9_F0 Register definition ===== */
#define XDC_DDR_TMG9_F0_T_GEAR_HOLD_MASK             BITS(0,1)                                   /*!< XDC DDR TMG9 F0: T_GEAR_HOLD Bit Mask */
#define XDC_DDR_TMG9_F0_T_GEAR_HOLD_OFS              0U                                          /*!< XDC DDR TMG9 F0: T_GEAR_HOLD Bit Offset */
#define XDC_DDR_TMG9_F0_T_GEAR_HOLD(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG9 F0: T_GEAR_HOLD Bit Value */
#define XDC_DDR_TMG9_F0_T_GEAR_SETUP_MASK            BITS(4,5)                                   /*!< XDC DDR TMG9 F0: T_GEAR_SETUP Bit Mask */
#define XDC_DDR_TMG9_F0_T_GEAR_SETUP_OFS             4U                                          /*!< XDC DDR TMG9 F0: T_GEAR_SETUP Bit Offset */
#define XDC_DDR_TMG9_F0_T_GEAR_SETUP(regval)         (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< XDC DDR TMG9 F0: T_GEAR_SETUP Bit Value */
#define XDC_DDR_TMG9_F0_T_CMD_GEAR_MASK              BITS(8,12)                                   /*!< XDC DDR TMG9 F0: T_CMD_GEAR Bit Mask */
#define XDC_DDR_TMG9_F0_T_CMD_GEAR_OFS               8U                                          /*!< XDC DDR TMG9 F0: T_CMD_GEAR Bit Offset */
#define XDC_DDR_TMG9_F0_T_CMD_GEAR(regval)           (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG9 F0: T_CMD_GEAR Bit Value */
#define XDC_DDR_TMG9_F0_T_SYNC_GEAR_MASK             BITS(16,20)                                   /*!< XDC DDR TMG9 F0: T_SYNC_GEAR Bit Mask */
#define XDC_DDR_TMG9_F0_T_SYNC_GEAR_OFS              16U                                          /*!< XDC DDR TMG9 F0: T_SYNC_GEAR Bit Offset */
#define XDC_DDR_TMG9_F0_T_SYNC_GEAR(regval)          (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG9 F0: T_SYNC_GEAR Bit Value */

 /* ===== XDC DDR_TMG10_F0 Register definition ===== */
#define XDC_DDR_TMG10_F0_T_CKMPE_MASK                 BITS(0,4)                                   /*!< XDC DDR TMG10 F0: T_CKMPE Bit Mask */
#define XDC_DDR_TMG10_F0_T_CKMPE_OFS                  0U                                          /*!< XDC DDR TMG10 F0: T_CKMPE Bit Offset */
#define XDC_DDR_TMG10_F0_T_CKMPE(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG10 F0: T_CKMPE Bit Value */
#define XDC_DDR_TMG10_F0_T_MPX_S_MASK                 BITS(8,9)                                   /*!< XDC DDR TMG10 F0: T_MPX_S Bit Mask */
#define XDC_DDR_TMG10_F0_T_MPX_S_OFS                  8U                                          /*!< XDC DDR TMG10 F0: T_MPX_S Bit Offset */
#define XDC_DDR_TMG10_F0_T_MPX_S(regval)              (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG10 F0: T_MPX_S Bit Value */
#define XDC_DDR_TMG10_F0_T_MPX_LH_MASK                BITS(12,16)                                   /*!< XDC DDR TMG10 F0: T_MPX_LH Bit Mask */
#define XDC_DDR_TMG10_F0_T_MPX_LH_OFS                 12U                                          /*!< XDC DDR TMG10 F0: T_MPX_LH Bit Offset */
#define XDC_DDR_TMG10_F0_T_MPX_LH(regval)             (BITS(12,16) & ((uint32_t)(regval) << 12))        /*!< XDC DDR TMG10 F0: T_MPX_LH Bit Value */
#define XDC_DDR_TMG10_F0_T_XMP_DLL_MASK               BITS(20,31)                                   /*!< XDC DDR TMG10 F0: T_XMP_DLL Bit Mask */
#define XDC_DDR_TMG10_F0_T_XMP_DLL_OFS                20U                                          /*!< XDC DDR TMG10 F0: T_XMP_DLL Bit Offset */
#define XDC_DDR_TMG10_F0_T_XMP_DLL(regval)            (BITS(20,31) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG10 F0: T_XMP_DLL Bit Value */

 /* ===== XDC DDR_TMG11_F0 Register definition ===== */
#define XDC_DDR_TMG11_F0_T_CMDCKE_MASK                BITS(0,1)                                   /*!< XDC DDR TMG11 F0: T_CMDCKE Bit Mask */
#define XDC_DDR_TMG11_F0_T_CMDCKE_OFS                 0U                                          /*!< XDC DDR TMG11 F0: T_CMDCKE Bit Offset */
#define XDC_DDR_TMG11_F0_T_CMDCKE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG11 F0: T_CMDCKE Bit Value */
#define XDC_DDR_TMG11_F0_T_XSR_MASK                   BITS(2,13)                                   /*!< XDC DDR TMG11 F0: T_XSR Bit Mask */
#define XDC_DDR_TMG11_F0_T_XSR_OFS                    2U                                          /*!< XDC DDR TMG11 F0: T_XSR Bit Offset */
#define XDC_DDR_TMG11_F0_T_XSR(regval)                (BITS(2,13) & ((uint32_t)(regval) << 2))        /*!< XDC DDR TMG11 F0: T_XSR Bit Value */
#define XDC_DDR_TMG11_F0_T_CCD_MW_MASK                BITS(14,19)                                   /*!< XDC DDR TMG11 F0: T_CCD_MW Bit Mask */
#define XDC_DDR_TMG11_F0_T_CCD_MW_OFS                 14U                                          /*!< XDC DDR TMG11 F0: T_CCD_MW Bit Offset */
#define XDC_DDR_TMG11_F0_T_CCD_MW(regval)             (BITS(14,19) & ((uint32_t)(regval) << 14))        /*!< XDC DDR TMG11 F0: T_CCD_MW Bit Value */
#define XDC_DDR_TMG11_F0_T_ODTL_OFF_MASK              BITS(20,26)                                   /*!< XDC DDR TMG11 F0: T_ODTL_OFF Bit Mask */
#define XDC_DDR_TMG11_F0_T_ODTL_OFF_OFS               20U                                          /*!< XDC DDR TMG11 F0: T_ODTL_OFF Bit Offset */
#define XDC_DDR_TMG11_F0_T_ODTL_OFF(regval)           (BITS(20,26) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG11 F0: T_ODTL_OFF Bit Value */
#define XDC_DDR_TMG11_F0_T_PPD_MASK                   BITS(28,30)                                   /*!< XDC DDR TMG11 F0: T_PPD Bit Mask */
#define XDC_DDR_TMG11_F0_T_PPD_OFS                    28U                                          /*!< XDC DDR TMG11 F0: T_PPD Bit Offset */
#define XDC_DDR_TMG11_F0_T_PPD(regval)                (BITS(28,30) & ((uint32_t)(regval) << 28))        /*!< XDC DDR TMG11 F0: T_PPD Bit Value */

 /* ===== XDC DDR_TMG12_F0 Register definition ===== */
#define XDC_DDR_TMG12_F0_T_VRCG_EN_MASK               BITS(0,7)                                   /*!< XDC DDR TMG12 F0: T_VRCG_EN Bit Mask */
#define XDC_DDR_TMG12_F0_T_VRCG_EN_OFS                0U                                          /*!< XDC DDR TMG12 F0: T_VRCG_EN Bit Offset */
#define XDC_DDR_TMG12_F0_T_VRCG_EN(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG12 F0: T_VRCG_EN Bit Value */
#define XDC_DDR_TMG12_F0_T_VRCG_DIS_MASK              BITS(8,15)                                   /*!< XDC DDR TMG12 F0: T_VRCG_DIS Bit Mask */
#define XDC_DDR_TMG12_F0_T_VRCG_DIS_OFS               8U                                          /*!< XDC DDR TMG12 F0: T_VRCG_DIS Bit Offset */
#define XDC_DDR_TMG12_F0_T_VRCG_DIS(regval)           (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG12 F0: T_VRCG_DIS Bit Value */

 /* ===== XDC ZQC_TMG0_F0 Register definition ===== */
#define XDC_ZQC_TMG0_F0_T_ZQCS_MASK                  BITS(0,9)                                   /*!< XDC ZQC TMG0 F0: T_ZQCS Bit Mask */
#define XDC_ZQC_TMG0_F0_T_ZQCS_OFS                   0U                                          /*!< XDC ZQC TMG0 F0: T_ZQCS Bit Offset */
#define XDC_ZQC_TMG0_F0_T_ZQCS(regval)               (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC ZQC TMG0 F0: T_ZQCS Bit Value */
#define XDC_ZQC_TMG0_F0_T_ZQOPER_MASK                BITS(16,26)                                   /*!< XDC ZQC TMG0 F0: T_ZQOPER Bit Mask */
#define XDC_ZQC_TMG0_F0_T_ZQOPER_OFS                 16U                                          /*!< XDC ZQC TMG0 F0: T_ZQOPER Bit Offset */
#define XDC_ZQC_TMG0_F0_T_ZQOPER(regval)             (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< XDC ZQC TMG0 F0: T_ZQOPER Bit Value */

 /* ===== XDC ZQC_TMG1_F0 Register definition ===== */
#define XDC_ZQC_TMG1_F0_T_ZQCS_INT_MASK              BITS(0,19)                                   /*!< XDC ZQC TMG1 F0: T_ZQCS_INT Bit Mask */
#define XDC_ZQC_TMG1_F0_T_ZQCS_INT_OFS               0U                                          /*!< XDC ZQC TMG1 F0: T_ZQCS_INT Bit Offset */
#define XDC_ZQC_TMG1_F0_T_ZQCS_INT(regval)           (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< XDC ZQC TMG1 F0: T_ZQCS_INT Bit Value */

 /* ===== XDC DFI_TMG0_F0 Register definition ===== */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRLAT_MASK          BITS(0,5)                                   /*!< XDC DFI TMG0 F0: DFI_TPHY_WRLAT Bit Mask */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRLAT_OFS           0U                                          /*!< XDC DFI TMG0 F0: DFI_TPHY_WRLAT Bit Offset */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRLAT(regval)       (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG0 F0: DFI_TPHY_WRLAT Bit Value */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRDATA_MASK         BITS(8,11)                                   /*!< XDC DFI TMG0 F0: DFI_TPHY_WRDATA Bit Mask */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRDATA_OFS          8U                                          /*!< XDC DFI TMG0 F0: DFI_TPHY_WRDATA Bit Offset */
#define XDC_DFI_TMG0_F0_DFI_TPHY_WRDATA(regval)      (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG0 F0: DFI_TPHY_WRDATA Bit Value */
#define XDC_DFI_TMG0_F0_DFI_T_RDDATA_EN_MASK         BITS(12,18)                                   /*!< XDC DFI TMG0 F0: DFI_T_RDDATA_EN Bit Mask */
#define XDC_DFI_TMG0_F0_DFI_T_RDDATA_EN_OFS          12U                                          /*!< XDC DFI TMG0 F0: DFI_T_RDDATA_EN Bit Offset */
#define XDC_DFI_TMG0_F0_DFI_T_RDDATA_EN(regval)      (BITS(12,18) & ((uint32_t)(regval) << 12))        /*!< XDC DFI TMG0 F0: DFI_T_RDDATA_EN Bit Value */
#define XDC_DFI_TMG0_F0_DFI_T_CTRL_DELAY_MASK        BITS(24,27)                                   /*!< XDC DFI TMG0 F0: DFI_T_CTRL_DELAY Bit Mask */
#define XDC_DFI_TMG0_F0_DFI_T_CTRL_DELAY_OFS         24U                                          /*!< XDC DFI TMG0 F0: DFI_T_CTRL_DELAY Bit Offset */
#define XDC_DFI_TMG0_F0_DFI_T_CTRL_DELAY(regval)     (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DFI TMG0 F0: DFI_T_CTRL_DELAY Bit Value */
#define XDC_DFI_TMG0_F0_DFI_T_CMD_LAT_MASK           BITS(28,31)                                   /*!< XDC DFI TMG0 F0: DFI_T_CMD_LAT Bit Mask */
#define XDC_DFI_TMG0_F0_DFI_T_CMD_LAT_OFS            28U                                          /*!< XDC DFI TMG0 F0: DFI_T_CMD_LAT Bit Offset */
#define XDC_DFI_TMG0_F0_DFI_T_CMD_LAT(regval)        (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< XDC DFI TMG0 F0: DFI_T_CMD_LAT Bit Value */

 /* ===== XDC DFI_TMG1_F0 Register definition ===== */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_ENABLE_MASK    BITS(0,4)                                   /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_ENABLE Bit Mask */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_ENABLE_OFS     0U                                          /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_ENABLE Bit Offset */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_ENABLE(regval) (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_ENABLE Bit Value */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_DISABLE_MASK    BITS(8,12)                                   /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_DISABLE Bit Mask */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_DISABLE_OFS     8U                                          /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_DISABLE Bit Offset */
#define XDC_DFI_TMG1_F0_DFI_T_DRAM_CLK_DISABLE(regval) (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG1 F0: DFI_T_DRAM_CLK_DISABLE Bit Value */
#define XDC_DFI_TMG1_F0_DFI_T_WRDATA_DELAY_MASK      BITS(16,21)                                   /*!< XDC DFI TMG1 F0: DFI_T_WRDATA_DELAY Bit Mask */
#define XDC_DFI_TMG1_F0_DFI_T_WRDATA_DELAY_OFS       16U                                          /*!< XDC DFI TMG1 F0: DFI_T_WRDATA_DELAY Bit Offset */
#define XDC_DFI_TMG1_F0_DFI_T_WRDATA_DELAY(regval)   (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DFI TMG1 F0: DFI_T_WRDATA_DELAY Bit Value */
#define XDC_DFI_TMG1_F0_DFI_T_PARIN_LAT_MASK         BITS(24,25)                                   /*!< XDC DFI TMG1 F0: DFI_T_PARIN_LAT Bit Mask */
#define XDC_DFI_TMG1_F0_DFI_T_PARIN_LAT_OFS          24U                                          /*!< XDC DFI TMG1 F0: DFI_T_PARIN_LAT Bit Offset */
#define XDC_DFI_TMG1_F0_DFI_T_PARIN_LAT(regval)      (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< XDC DFI TMG1 F0: DFI_T_PARIN_LAT Bit Value */

 /* ===== XDC DFI_TMG2_F0 Register definition ===== */
#define XDC_DFI_TMG2_F0_DFI_TPHY_WRCSLAT_MASK        BITS(0,5)                                   /*!< XDC DFI TMG2 F0: DFI_TPHY_WRCSLAT Bit Mask */
#define XDC_DFI_TMG2_F0_DFI_TPHY_WRCSLAT_OFS         0U                                          /*!< XDC DFI TMG2 F0: DFI_TPHY_WRCSLAT Bit Offset */
#define XDC_DFI_TMG2_F0_DFI_TPHY_WRCSLAT(regval)     (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG2 F0: DFI_TPHY_WRCSLAT Bit Value */
#define XDC_DFI_TMG2_F0_DFI_TPHY_RDCSLAT_MASK        BITS(8,14)                                   /*!< XDC DFI TMG2 F0: DFI_TPHY_RDCSLAT Bit Mask */
#define XDC_DFI_TMG2_F0_DFI_TPHY_RDCSLAT_OFS         8U                                          /*!< XDC DFI TMG2 F0: DFI_TPHY_RDCSLAT Bit Offset */
#define XDC_DFI_TMG2_F0_DFI_TPHY_RDCSLAT(regval)     (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG2 F0: DFI_TPHY_RDCSLAT Bit Value */

 /* ===== XDC DFI_TMG3_F0 Register definition ===== */
#define XDC_DFI_TMG3_F0_DFI_T_GEARDOWN_DELAY_MASK    BITS(0,4)                                   /*!< XDC DFI TMG3 F0: DFI_T_GEARDOWN_DELAY Bit Mask */
#define XDC_DFI_TMG3_F0_DFI_T_GEARDOWN_DELAY_OFS     0U                                          /*!< XDC DFI TMG3 F0: DFI_T_GEARDOWN_DELAY Bit Offset */
#define XDC_DFI_TMG3_F0_DFI_T_GEARDOWN_DELAY(regval) (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG3 F0: DFI_T_GEARDOWN_DELAY Bit Value */

 /* ===== XDC REF_TMG0_F0 Register definition ===== */
#define XDC_REF_TMG0_F0_REF_BURST_MASK               BITS(0,5)                                   /*!< XDC REF TMG0 F0: REF_BURST Bit Mask */
#define XDC_REF_TMG0_F0_REF_BURST_OFS                0U                                          /*!< XDC REF TMG0 F0: REF_BURST Bit Offset */
#define XDC_REF_TMG0_F0_REF_BURST(regval)            (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC REF TMG0 F0: REF_BURST Bit Value */
#define XDC_REF_TMG0_F0_REF_GAP_MASK                 BITS(8,12)                                   /*!< XDC REF TMG0 F0: REF_GAP Bit Mask */
#define XDC_REF_TMG0_F0_REF_GAP_OFS                  8U                                          /*!< XDC REF TMG0 F0: REF_GAP Bit Offset */
#define XDC_REF_TMG0_F0_REF_GAP(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC REF TMG0 F0: REF_GAP Bit Value */
#define XDC_REF_TMG0_F0_REF_THR_MASK                 BITS(16,19)                                   /*!< XDC REF TMG0 F0: REF_THR Bit Mask */
#define XDC_REF_TMG0_F0_REF_THR_OFS                  16U                                          /*!< XDC REF TMG0 F0: REF_THR Bit Offset */
#define XDC_REF_TMG0_F0_REF_THR(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< XDC REF TMG0 F0: REF_THR Bit Value */
#define XDC_REF_TMG0_F0_FGR_MODE_MASK                BITS(24,26)                                   /*!< XDC REF TMG0 F0: FGR_MODE Bit Mask */
#define XDC_REF_TMG0_F0_FGR_MODE_OFS                 24U                                          /*!< XDC REF TMG0 F0: FGR_MODE Bit Offset */
#define XDC_REF_TMG0_F0_FGR_MODE(regval)             (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< XDC REF TMG0 F0: FGR_MODE Bit Value */

 /* ===== XDC REF_TMG1_F0 Register definition ===== */
#define XDC_REF_TMG1_F0_T_RFC_MIN_MASK               BITS(0,9)                                   /*!< XDC REF TMG1 F0: T_RFC_MIN Bit Mask */
#define XDC_REF_TMG1_F0_T_RFC_MIN_OFS                0U                                          /*!< XDC REF TMG1 F0: T_RFC_MIN Bit Offset */
#define XDC_REF_TMG1_F0_T_RFC_MIN(regval)            (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC REF TMG1 F0: T_RFC_MIN Bit Value */
#define XDC_REF_TMG1_F0_T_REFI_X1_SEL                BIT(11)                                      /*!< Indicates the time unit of t_refi_val for LPDDR4 per bank refresh mode. 0 - use x1 XDC clock cycle as time unit 1 - use x32 XDC clock cycle as time unit */
#define XDC_REF_TMG1_F0_T_REFI_X1_SEL_OFS            11U                                          /*!< XDC REF TMG1 F0: T_REFI_X1_SEL Bit Offset */
#define XDC_REF_TMG1_F0_T_REFI_X1_SEL_VAL(regval)        (BIT(11) & ((uint32_t)(regval) << 11))        /*!< XDC REF TMG1 F0: T_REFI_X1_SEL Bit Value */
#define XDC_REF_TMG1_F0_T_REFI_VAL_MASK              BITS(12,23)                                   /*!< XDC REF TMG1 F0: T_REFI_VAL Bit Mask */
#define XDC_REF_TMG1_F0_T_REFI_VAL_OFS               12U                                          /*!< XDC REF TMG1 F0: T_REFI_VAL Bit Offset */
#define XDC_REF_TMG1_F0_T_REFI_VAL(regval)           (BITS(12,23) & ((uint32_t)(regval) << 12))        /*!< XDC REF TMG1 F0: T_REFI_VAL Bit Value */
#define XDC_REF_TMG1_F0_T_PBR2PBR_MASK               BITS(24,31)                                   /*!< XDC REF TMG1 F0: T_PBR2PBR Bit Mask */
#define XDC_REF_TMG1_F0_T_PBR2PBR_OFS                24U                                          /*!< XDC REF TMG1 F0: T_PBR2PBR Bit Offset */
#define XDC_REF_TMG1_F0_T_PBR2PBR(regval)            (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< XDC REF TMG1 F0: T_PBR2PBR Bit Value */

 /* ===== XDC MR_VAL0_F0 Register definition ===== */
#define XDC_MR_VAL0_F0_MR0_MASK                     BITS(0,15)                                   /*!< XDC MR VAL0 F0: MR0 Bit Mask */
#define XDC_MR_VAL0_F0_MR0_OFS                      0U                                          /*!< XDC MR VAL0 F0: MR0 Bit Offset */
#define XDC_MR_VAL0_F0_MR0(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL0 F0: MR0 Bit Value */
#define XDC_MR_VAL0_F0_MR1_MASK                     BITS(16,31)                                   /*!< XDC MR VAL0 F0: MR1 Bit Mask */
#define XDC_MR_VAL0_F0_MR1_OFS                      16U                                          /*!< XDC MR VAL0 F0: MR1 Bit Offset */
#define XDC_MR_VAL0_F0_MR1(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL0 F0: MR1 Bit Value */

 /* ===== XDC MR_VAL1_F0 Register definition ===== */
#define XDC_MR_VAL1_F0_MR2_MASK                     BITS(0,15)                                   /*!< XDC MR VAL1 F0: MR2 Bit Mask */
#define XDC_MR_VAL1_F0_MR2_OFS                      0U                                          /*!< XDC MR VAL1 F0: MR2 Bit Offset */
#define XDC_MR_VAL1_F0_MR2(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL1 F0: MR2 Bit Value */
#define XDC_MR_VAL1_F0_MR3_MASK                     BITS(16,31)                                   /*!< XDC MR VAL1 F0: MR3 Bit Mask */
#define XDC_MR_VAL1_F0_MR3_OFS                      16U                                          /*!< XDC MR VAL1 F0: MR3 Bit Offset */
#define XDC_MR_VAL1_F0_MR3(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL1 F0: MR3 Bit Value */

 /* ===== XDC MR_VAL2_F0 Register definition ===== */
#define XDC_MR_VAL2_F0_MR4_MASK                     BITS(0,15)                                   /*!< XDC MR VAL2 F0: MR4 Bit Mask */
#define XDC_MR_VAL2_F0_MR4_OFS                      0U                                          /*!< XDC MR VAL2 F0: MR4 Bit Offset */
#define XDC_MR_VAL2_F0_MR4(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL2 F0: MR4 Bit Value */
#define XDC_MR_VAL2_F0_MR5_MASK                     BITS(16,31)                                   /*!< XDC MR VAL2 F0: MR5 Bit Mask */
#define XDC_MR_VAL2_F0_MR5_OFS                      16U                                          /*!< XDC MR VAL2 F0: MR5 Bit Offset */
#define XDC_MR_VAL2_F0_MR5(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL2 F0: MR5 Bit Value */

 /* ===== XDC MR_VAL3_F0 Register definition ===== */
#define XDC_MR_VAL3_F0_MR6_MASK                     BITS(0,15)                                   /*!< XDC MR VAL3 F0: MR6 Bit Mask */
#define XDC_MR_VAL3_F0_MR6_OFS                      0U                                          /*!< XDC MR VAL3 F0: MR6 Bit Offset */
#define XDC_MR_VAL3_F0_MR6(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL3 F0: MR6 Bit Value */

 /* ===== XDC RANK_TMG0_F0 Register definition ===== */
#define XDC_RANK_TMG0_F0_DIFF_RANK_RD_GAP_MASK        BITS(0,4)                                   /*!< XDC RANK TMG0 F0: DIFF_RANK_RD_GAP Bit Mask */
#define XDC_RANK_TMG0_F0_DIFF_RANK_RD_GAP_OFS         0U                                          /*!< XDC RANK TMG0 F0: DIFF_RANK_RD_GAP Bit Offset */
#define XDC_RANK_TMG0_F0_DIFF_RANK_RD_GAP(regval)     (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC RANK TMG0 F0: DIFF_RANK_RD_GAP Bit Value */
#define XDC_RANK_TMG0_F0_DIFF_RANK_WR_GAP_MASK        BITS(5,9)                                   /*!< XDC RANK TMG0 F0: DIFF_RANK_WR_GAP Bit Mask */
#define XDC_RANK_TMG0_F0_DIFF_RANK_WR_GAP_OFS         5U                                          /*!< XDC RANK TMG0 F0: DIFF_RANK_WR_GAP Bit Offset */
#define XDC_RANK_TMG0_F0_DIFF_RANK_WR_GAP(regval)     (BITS(5,9) & ((uint32_t)(regval) << 5))        /*!< XDC RANK TMG0 F0: DIFF_RANK_WR_GAP Bit Value */
#define XDC_RANK_TMG0_F0_DIFF_RANK_T_WR2RD_MASK       BITS(16,21)                                   /*!< XDC RANK TMG0 F0: DIFF_RANK_T_WR2RD Bit Mask */
#define XDC_RANK_TMG0_F0_DIFF_RANK_T_WR2RD_OFS        16U                                          /*!< XDC RANK TMG0 F0: DIFF_RANK_T_WR2RD Bit Offset */
#define XDC_RANK_TMG0_F0_DIFF_RANK_T_WR2RD(regval)    (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC RANK TMG0 F0: DIFF_RANK_T_WR2RD Bit Value */

 /* ===== XDC DERATE_TMG_F0 Register definition ===== */
#define XDC_DERATE_TMG_F0_DERATE_VAL_MASK              BITS(0,1)                                   /*!< XDC DERATE TMG F0: DERATE_VAL Bit Mask */
#define XDC_DERATE_TMG_F0_DERATE_VAL_OFS               0U                                          /*!< XDC DERATE TMG F0: DERATE_VAL Bit Offset */
#define XDC_DERATE_TMG_F0_DERATE_VAL(regval)           (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DERATE TMG F0: DERATE_VAL Bit Value */
#define XDC_DERATE_TMG_F0_RC_DERATE_VAL_MASK           BITS(4,6)                                   /*!< XDC DERATE TMG F0: RC_DERATE_VAL Bit Mask */
#define XDC_DERATE_TMG_F0_RC_DERATE_VAL_OFS            4U                                          /*!< XDC DERATE TMG F0: RC_DERATE_VAL Bit Offset */
#define XDC_DERATE_TMG_F0_RC_DERATE_VAL(regval)        (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< XDC DERATE TMG F0: RC_DERATE_VAL Bit Value */
#define XDC_DERATE_TMG_F0_TS_RD_INTRVL_MASK            BITS(8,31)                                   /*!< XDC DERATE TMG F0: TS_RD_INTRVL Bit Mask */
#define XDC_DERATE_TMG_F0_TS_RD_INTRVL_OFS             8U                                          /*!< XDC DERATE TMG F0: TS_RD_INTRVL Bit Offset */
#define XDC_DERATE_TMG_F0_TS_RD_INTRVL(regval)         (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< XDC DERATE TMG F0: TS_RD_INTRVL Bit Value */

 /* ===== XDC ODT_TMG_F0 Register definition ===== */
#define XDC_ODT_TMG_F0_RD_ODT_DELAY_MASK            BITS(0,4)                                   /*!< XDC ODT TMG F0: RD_ODT_DELAY Bit Mask */
#define XDC_ODT_TMG_F0_RD_ODT_DELAY_OFS             0U                                          /*!< XDC ODT TMG F0: RD_ODT_DELAY Bit Offset */
#define XDC_ODT_TMG_F0_RD_ODT_DELAY(regval)         (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC ODT TMG F0: RD_ODT_DELAY Bit Value */
#define XDC_ODT_TMG_F0_RD_ODT_HOLD_MASK             BITS(5,8)                                   /*!< XDC ODT TMG F0: RD_ODT_HOLD Bit Mask */
#define XDC_ODT_TMG_F0_RD_ODT_HOLD_OFS              5U                                          /*!< XDC ODT TMG F0: RD_ODT_HOLD Bit Offset */
#define XDC_ODT_TMG_F0_RD_ODT_HOLD(regval)          (BITS(5,8) & ((uint32_t)(regval) << 5))        /*!< XDC ODT TMG F0: RD_ODT_HOLD Bit Value */
#define XDC_ODT_TMG_F0_WR_ODT_DELAY_MASK            BITS(9,13)                                   /*!< XDC ODT TMG F0: WR_ODT_DELAY Bit Mask */
#define XDC_ODT_TMG_F0_WR_ODT_DELAY_OFS             9U                                          /*!< XDC ODT TMG F0: WR_ODT_DELAY Bit Offset */
#define XDC_ODT_TMG_F0_WR_ODT_DELAY(regval)         (BITS(9,13) & ((uint32_t)(regval) << 9))        /*!< XDC ODT TMG F0: WR_ODT_DELAY Bit Value */
#define XDC_ODT_TMG_F0_WR_ODT_HOLD_MASK             BITS(14,17)                                   /*!< XDC ODT TMG F0: WR_ODT_HOLD Bit Mask */
#define XDC_ODT_TMG_F0_WR_ODT_HOLD_OFS              14U                                          /*!< XDC ODT TMG F0: WR_ODT_HOLD Bit Offset */
#define XDC_ODT_TMG_F0_WR_ODT_HOLD(regval)          (BITS(14,17) & ((uint32_t)(regval) << 14))        /*!< XDC ODT TMG F0: WR_ODT_HOLD Bit Value */

 /* ===== XDC DDR_TMG0_F1 Register definition ===== */
#define XDC_DDR_TMG0_F1_T_FAW_MASK                   BITS(0,5)                                   /*!< XDC DDR TMG0 F1: T_FAW Bit Mask */
#define XDC_DDR_TMG0_F1_T_FAW_OFS                    0U                                          /*!< XDC DDR TMG0 F1: T_FAW Bit Offset */
#define XDC_DDR_TMG0_F1_T_FAW(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG0 F1: T_FAW Bit Value */
#define XDC_DDR_TMG0_F1_T_RAS_MIN_MASK               BITS(8,13)                                   /*!< XDC DDR TMG0 F1: T_RAS_MIN Bit Mask */
#define XDC_DDR_TMG0_F1_T_RAS_MIN_OFS                8U                                          /*!< XDC DDR TMG0 F1: T_RAS_MIN Bit Offset */
#define XDC_DDR_TMG0_F1_T_RAS_MIN(regval)            (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG0 F1: T_RAS_MIN Bit Value */
#define XDC_DDR_TMG0_F1_T_RAS_MAX_MASK               BITS(16,22)                                   /*!< XDC DDR TMG0 F1: T_RAS_MAX Bit Mask */
#define XDC_DDR_TMG0_F1_T_RAS_MAX_OFS                16U                                          /*!< XDC DDR TMG0 F1: T_RAS_MAX Bit Offset */
#define XDC_DDR_TMG0_F1_T_RAS_MAX(regval)            (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG0 F1: T_RAS_MAX Bit Value */
#define XDC_DDR_TMG0_F1_T_WR2PRE_MASK                BITS(24,30)                                   /*!< XDC DDR TMG0 F1: T_WR2PRE Bit Mask */
#define XDC_DDR_TMG0_F1_T_WR2PRE_OFS                 24U                                          /*!< XDC DDR TMG0 F1: T_WR2PRE Bit Offset */
#define XDC_DDR_TMG0_F1_T_WR2PRE(regval)             (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG0 F1: T_WR2PRE Bit Value */

 /* ===== XDC DDR_TMG1_F1 Register definition ===== */
#define XDC_DDR_TMG1_F1_T_XP_MASK                    BITS(0,4)                                   /*!< XDC DDR TMG1 F1: T_XP Bit Mask */
#define XDC_DDR_TMG1_F1_T_XP_OFS                     0U                                          /*!< XDC DDR TMG1 F1: T_XP Bit Offset */
#define XDC_DDR_TMG1_F1_T_XP(regval)                 (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG1 F1: T_XP Bit Value */
#define XDC_DDR_TMG1_F1_T_RC_MASK                    BITS(8,14)                                   /*!< XDC DDR TMG1 F1: T_RC Bit Mask */
#define XDC_DDR_TMG1_F1_T_RC_OFS                     8U                                          /*!< XDC DDR TMG1 F1: T_RC Bit Offset */
#define XDC_DDR_TMG1_F1_T_RC(regval)                 (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG1 F1: T_RC Bit Value */
#define XDC_DDR_TMG1_F1_T_RD2PRE_MASK                BITS(16,21)                                   /*!< XDC DDR TMG1 F1: T_RD2PRE Bit Mask */
#define XDC_DDR_TMG1_F1_T_RD2PRE_OFS                 16U                                          /*!< XDC DDR TMG1 F1: T_RD2PRE Bit Offset */
#define XDC_DDR_TMG1_F1_T_RD2PRE(regval)             (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG1 F1: T_RD2PRE Bit Value */

 /* ===== XDC DDR_TMG2_F1 Register definition ===== */
#define XDC_DDR_TMG2_F1_T_WR2RD_MASK                 BITS(0,5)                                   /*!< XDC DDR TMG2 F1: T_WR2RD Bit Mask */
#define XDC_DDR_TMG2_F1_T_WR2RD_OFS                  0U                                          /*!< XDC DDR TMG2 F1: T_WR2RD Bit Offset */
#define XDC_DDR_TMG2_F1_T_WR2RD(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG2 F1: T_WR2RD Bit Value */
#define XDC_DDR_TMG2_F1_T_WR_LAT_MASK                BITS(8,13)                                   /*!< XDC DDR TMG2 F1: T_WR_LAT Bit Mask */
#define XDC_DDR_TMG2_F1_T_WR_LAT_OFS                 8U                                          /*!< XDC DDR TMG2 F1: T_WR_LAT Bit Offset */
#define XDC_DDR_TMG2_F1_T_WR_LAT(regval)             (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG2 F1: T_WR_LAT Bit Value */
#define XDC_DDR_TMG2_F1_T_RD2WR_MASK                 BITS(16,21)                                   /*!< XDC DDR TMG2 F1: T_RD2WR Bit Mask */
#define XDC_DDR_TMG2_F1_T_RD2WR_OFS                  16U                                          /*!< XDC DDR TMG2 F1: T_RD2WR Bit Offset */
#define XDC_DDR_TMG2_F1_T_RD2WR(regval)              (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG2 F1: T_RD2WR Bit Value */
#define XDC_DDR_TMG2_F1_T_RD_LAT_MASK                BITS(24,29)                                   /*!< XDC DDR TMG2 F1: T_RD_LAT Bit Mask */
#define XDC_DDR_TMG2_F1_T_RD_LAT_OFS                 24U                                          /*!< XDC DDR TMG2 F1: T_RD_LAT Bit Offset */
#define XDC_DDR_TMG2_F1_T_RD_LAT(regval)             (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG2 F1: T_RD_LAT Bit Value */

 /* ===== XDC DDR_TMG3_F1 Register definition ===== */
#define XDC_DDR_TMG3_F1_T_MOD_MASK                   BITS(0,9)                                   /*!< XDC DDR TMG3 F1: T_MOD Bit Mask */
#define XDC_DDR_TMG3_F1_T_MOD_OFS                    0U                                          /*!< XDC DDR TMG3 F1: T_MOD Bit Offset */
#define XDC_DDR_TMG3_F1_T_MOD(regval)                (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG3 F1: T_MOD Bit Value */
#define XDC_DDR_TMG3_F1_T_MRD_MASK                   BITS(16,25)                                   /*!< XDC DDR TMG3 F1: T_MRD Bit Mask */
#define XDC_DDR_TMG3_F1_T_MRD_OFS                    16U                                          /*!< XDC DDR TMG3 F1: T_MRD Bit Offset */
#define XDC_DDR_TMG3_F1_T_MRD(regval)                (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG3 F1: T_MRD Bit Value */

 /* ===== XDC DDR_TMG4_F1 Register definition ===== */
#define XDC_DDR_TMG4_F1_T_RRD_MASK                   BITS(0,4)                                   /*!< XDC DDR TMG4 F1: T_RRD Bit Mask */
#define XDC_DDR_TMG4_F1_T_RRD_OFS                    0U                                          /*!< XDC DDR TMG4 F1: T_RRD Bit Offset */
#define XDC_DDR_TMG4_F1_T_RRD(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG4 F1: T_RRD Bit Value */
#define XDC_DDR_TMG4_F1_T_RCD_MASK                   BITS(8,12)                                   /*!< XDC DDR TMG4 F1: T_RCD Bit Mask */
#define XDC_DDR_TMG4_F1_T_RCD_OFS                    8U                                          /*!< XDC DDR TMG4 F1: T_RCD Bit Offset */
#define XDC_DDR_TMG4_F1_T_RCD(regval)                (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG4 F1: T_RCD Bit Value */
#define XDC_DDR_TMG4_F1_T_RP_MASK                    BITS(16,20)                                   /*!< XDC DDR TMG4 F1: T_RP Bit Mask */
#define XDC_DDR_TMG4_F1_T_RP_OFS                     16U                                          /*!< XDC DDR TMG4 F1: T_RP Bit Offset */
#define XDC_DDR_TMG4_F1_T_RP(regval)                 (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG4 F1: T_RP Bit Value */
#define XDC_DDR_TMG4_F1_T_CCD_MASK                   BITS(24,27)                                   /*!< XDC DDR TMG4 F1: T_CCD Bit Mask */
#define XDC_DDR_TMG4_F1_T_CCD_OFS                    24U                                          /*!< XDC DDR TMG4 F1: T_CCD Bit Offset */
#define XDC_DDR_TMG4_F1_T_CCD(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG4 F1: T_CCD Bit Value */

 /* ===== XDC DDR_TMG5_F1 Register definition ===== */
#define XDC_DDR_TMG5_F1_T_CKE_MASK                   BITS(0,4)                                   /*!< XDC DDR TMG5 F1: T_CKE Bit Mask */
#define XDC_DDR_TMG5_F1_T_CKE_OFS                    0U                                          /*!< XDC DDR TMG5 F1: T_CKE Bit Offset */
#define XDC_DDR_TMG5_F1_T_CKE(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG5 F1: T_CKE Bit Value */
#define XDC_DDR_TMG5_F1_T_CKESR_MASK                 BITS(8,13)                                   /*!< XDC DDR TMG5 F1: T_CKESR Bit Mask */
#define XDC_DDR_TMG5_F1_T_CKESR_OFS                  8U                                          /*!< XDC DDR TMG5 F1: T_CKESR Bit Offset */
#define XDC_DDR_TMG5_F1_T_CKESR(regval)              (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG5 F1: T_CKESR Bit Value */
#define XDC_DDR_TMG5_F1_T_CKSRE_MASK                 BITS(16,22)                                   /*!< XDC DDR TMG5 F1: T_CKSRE Bit Mask */
#define XDC_DDR_TMG5_F1_T_CKSRE_OFS                  16U                                          /*!< XDC DDR TMG5 F1: T_CKSRE Bit Offset */
#define XDC_DDR_TMG5_F1_T_CKSRE(regval)              (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG5 F1: T_CKSRE Bit Value */
#define XDC_DDR_TMG5_F1_T_CKSRX_MASK                 BITS(24,27)                                   /*!< XDC DDR TMG5 F1: T_CKSRX Bit Mask */
#define XDC_DDR_TMG5_F1_T_CKSRX_OFS                  24U                                          /*!< XDC DDR TMG5 F1: T_CKSRX Bit Offset */
#define XDC_DDR_TMG5_F1_T_CKSRX(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG5 F1: T_CKSRX Bit Value */

 /* ===== XDC DDR_TMG6_F1 Register definition ===== */
#define XDC_DDR_TMG6_F1_T_XS_MASK                    BITS(0,9)                                   /*!< XDC DDR TMG6 F1: T_XS Bit Mask */
#define XDC_DDR_TMG6_F1_T_XS_OFS                     0U                                          /*!< XDC DDR TMG6 F1: T_XS Bit Offset */
#define XDC_DDR_TMG6_F1_T_XS(regval)                 (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG6 F1: T_XS Bit Value */
#define XDC_DDR_TMG6_F1_T_XS_ABORT_MASK              BITS(10,19)                                   /*!< XDC DDR TMG6 F1: T_XS_ABORT Bit Mask */
#define XDC_DDR_TMG6_F1_T_XS_ABORT_OFS               10U                                          /*!< XDC DDR TMG6 F1: T_XS_ABORT Bit Offset */
#define XDC_DDR_TMG6_F1_T_XS_ABORT(regval)           (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< XDC DDR TMG6 F1: T_XS_ABORT Bit Value */
#define XDC_DDR_TMG6_F1_T_XS_FAST_MASK               BITS(20,29)                                   /*!< XDC DDR TMG6 F1: T_XS_FAST Bit Mask */
#define XDC_DDR_TMG6_F1_T_XS_FAST_OFS                20U                                          /*!< XDC DDR TMG6 F1: T_XS_FAST Bit Offset */
#define XDC_DDR_TMG6_F1_T_XS_FAST(regval)            (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG6 F1: T_XS_FAST Bit Value */

 /* ===== XDC DDR_TMG7_F1 Register definition ===== */
#define XDC_DDR_TMG7_F1_T_WR_MPR_MASK                BITS(0,5)                                   /*!< XDC DDR TMG7 F1: T_WR_MPR Bit Mask */
#define XDC_DDR_TMG7_F1_T_WR_MPR_OFS                 0U                                          /*!< XDC DDR TMG7 F1: T_WR_MPR Bit Offset */
#define XDC_DDR_TMG7_F1_T_WR_MPR(regval)             (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG7 F1: T_WR_MPR Bit Value */
#define XDC_DDR_TMG7_F1_T_MRD_PDA_MASK               BITS(8,12)                                   /*!< XDC DDR TMG7 F1: T_MRD_PDA Bit Mask */
#define XDC_DDR_TMG7_F1_T_MRD_PDA_OFS                8U                                          /*!< XDC DDR TMG7 F1: T_MRD_PDA Bit Offset */
#define XDC_DDR_TMG7_F1_T_MRD_PDA(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG7 F1: T_MRD_PDA Bit Value */
#define XDC_DDR_TMG7_F1_T_XS_DLL_MASK                BITS(16,27)                                   /*!< XDC DDR TMG7 F1: T_XS_DLL Bit Mask */
#define XDC_DDR_TMG7_F1_T_XS_DLL_OFS                 16U                                          /*!< XDC DDR TMG7 F1: T_XS_DLL Bit Offset */
#define XDC_DDR_TMG7_F1_T_XS_DLL(regval)             (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG7 F1: T_XS_DLL Bit Value */

 /* ===== XDC DDR_TMG8_F1 Register definition ===== */
#define XDC_DDR_TMG8_F1_T_RRD_S_MASK                 BITS(0,3)                                   /*!< XDC DDR TMG8 F1: T_RRD_S Bit Mask */
#define XDC_DDR_TMG8_F1_T_RRD_S_OFS                  0U                                          /*!< XDC DDR TMG8 F1: T_RRD_S Bit Offset */
#define XDC_DDR_TMG8_F1_T_RRD_S(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG8 F1: T_RRD_S Bit Value */
#define XDC_DDR_TMG8_F1_T_CCD_S_MASK                 BITS(8,10)                                   /*!< XDC DDR TMG8 F1: T_CCD_S Bit Mask */
#define XDC_DDR_TMG8_F1_T_CCD_S_OFS                  8U                                          /*!< XDC DDR TMG8 F1: T_CCD_S Bit Offset */
#define XDC_DDR_TMG8_F1_T_CCD_S(regval)              (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG8 F1: T_CCD_S Bit Value */
#define XDC_DDR_TMG8_F1_T_WR2RD_S_MASK               BITS(16,21)                                   /*!< XDC DDR TMG8 F1: T_WR2RD_S Bit Mask */
#define XDC_DDR_TMG8_F1_T_WR2RD_S_OFS                16U                                          /*!< XDC DDR TMG8 F1: T_WR2RD_S Bit Offset */
#define XDC_DDR_TMG8_F1_T_WR2RD_S(regval)            (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG8 F1: T_WR2RD_S Bit Value */
#define XDC_DDR_TMG8_F1_WR_PRE                       BIT(24)                                      /*!< DDR4 write preamble setting: 0 - 1tCK preamble 1 - 2tCK preamble */
#define XDC_DDR_TMG8_F1_WR_PRE_OFS                   24U                                          /*!< XDC DDR TMG8 F1: WR_PRE Bit Offset */
#define XDC_DDR_TMG8_F1_WR_PRE_VAL(regval)               (BIT(24) & ((uint32_t)(regval) << 24))        /*!< XDC DDR TMG8 F1: WR_PRE Bit Value */

 /* ===== XDC DDR_TMG9_F1 Register definition ===== */
#define XDC_DDR_TMG9_F1_T_GEAR_HOLD_MASK             BITS(0,1)                                   /*!< XDC DDR TMG9 F1: T_GEAR_HOLD Bit Mask */
#define XDC_DDR_TMG9_F1_T_GEAR_HOLD_OFS              0U                                          /*!< XDC DDR TMG9 F1: T_GEAR_HOLD Bit Offset */
#define XDC_DDR_TMG9_F1_T_GEAR_HOLD(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG9 F1: T_GEAR_HOLD Bit Value */
#define XDC_DDR_TMG9_F1_T_GEAR_SETUP_MASK            BITS(4,5)                                   /*!< XDC DDR TMG9 F1: T_GEAR_SETUP Bit Mask */
#define XDC_DDR_TMG9_F1_T_GEAR_SETUP_OFS             4U                                          /*!< XDC DDR TMG9 F1: T_GEAR_SETUP Bit Offset */
#define XDC_DDR_TMG9_F1_T_GEAR_SETUP(regval)         (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< XDC DDR TMG9 F1: T_GEAR_SETUP Bit Value */
#define XDC_DDR_TMG9_F1_T_CMD_GEAR_MASK              BITS(8,12)                                   /*!< XDC DDR TMG9 F1: T_CMD_GEAR Bit Mask */
#define XDC_DDR_TMG9_F1_T_CMD_GEAR_OFS               8U                                          /*!< XDC DDR TMG9 F1: T_CMD_GEAR Bit Offset */
#define XDC_DDR_TMG9_F1_T_CMD_GEAR(regval)           (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG9 F1: T_CMD_GEAR Bit Value */
#define XDC_DDR_TMG9_F1_T_SYNC_GEAR_MASK             BITS(16,20)                                   /*!< XDC DDR TMG9 F1: T_SYNC_GEAR Bit Mask */
#define XDC_DDR_TMG9_F1_T_SYNC_GEAR_OFS              16U                                          /*!< XDC DDR TMG9 F1: T_SYNC_GEAR Bit Offset */
#define XDC_DDR_TMG9_F1_T_SYNC_GEAR(regval)          (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC DDR TMG9 F1: T_SYNC_GEAR Bit Value */

 /* ===== XDC DDR_TMG10_F1 Register definition ===== */
#define XDC_DDR_TMG10_F1_T_CKMPE_MASK                 BITS(0,4)                                   /*!< XDC DDR TMG10 F1: T_CKMPE Bit Mask */
#define XDC_DDR_TMG10_F1_T_CKMPE_OFS                  0U                                          /*!< XDC DDR TMG10 F1: T_CKMPE Bit Offset */
#define XDC_DDR_TMG10_F1_T_CKMPE(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG10 F1: T_CKMPE Bit Value */
#define XDC_DDR_TMG10_F1_T_MPX_S_MASK                 BITS(8,9)                                   /*!< XDC DDR TMG10 F1: T_MPX_S Bit Mask */
#define XDC_DDR_TMG10_F1_T_MPX_S_OFS                  8U                                          /*!< XDC DDR TMG10 F1: T_MPX_S Bit Offset */
#define XDC_DDR_TMG10_F1_T_MPX_S(regval)              (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG10 F1: T_MPX_S Bit Value */
#define XDC_DDR_TMG10_F1_T_MPX_LH_MASK                BITS(12,16)                                   /*!< XDC DDR TMG10 F1: T_MPX_LH Bit Mask */
#define XDC_DDR_TMG10_F1_T_MPX_LH_OFS                 12U                                          /*!< XDC DDR TMG10 F1: T_MPX_LH Bit Offset */
#define XDC_DDR_TMG10_F1_T_MPX_LH(regval)             (BITS(12,16) & ((uint32_t)(regval) << 12))        /*!< XDC DDR TMG10 F1: T_MPX_LH Bit Value */
#define XDC_DDR_TMG10_F1_T_XMP_DLL_MASK               BITS(20,31)                                   /*!< XDC DDR TMG10 F1: T_XMP_DLL Bit Mask */
#define XDC_DDR_TMG10_F1_T_XMP_DLL_OFS                20U                                          /*!< XDC DDR TMG10 F1: T_XMP_DLL Bit Offset */
#define XDC_DDR_TMG10_F1_T_XMP_DLL(regval)            (BITS(20,31) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG10 F1: T_XMP_DLL Bit Value */

 /* ===== XDC DDR_TMG11_F1 Register definition ===== */
#define XDC_DDR_TMG11_F1_T_CMDCKE_MASK                BITS(0,1)                                   /*!< XDC DDR TMG11 F1: T_CMDCKE Bit Mask */
#define XDC_DDR_TMG11_F1_T_CMDCKE_OFS                 0U                                          /*!< XDC DDR TMG11 F1: T_CMDCKE Bit Offset */
#define XDC_DDR_TMG11_F1_T_CMDCKE(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG11 F1: T_CMDCKE Bit Value */
#define XDC_DDR_TMG11_F1_T_XSR_MASK                   BITS(2,13)                                   /*!< XDC DDR TMG11 F1: T_XSR Bit Mask */
#define XDC_DDR_TMG11_F1_T_XSR_OFS                    2U                                          /*!< XDC DDR TMG11 F1: T_XSR Bit Offset */
#define XDC_DDR_TMG11_F1_T_XSR(regval)                (BITS(2,13) & ((uint32_t)(regval) << 2))        /*!< XDC DDR TMG11 F1: T_XSR Bit Value */
#define XDC_DDR_TMG11_F1_T_CCD_MW_MASK                BITS(14,19)                                   /*!< XDC DDR TMG11 F1: T_CCD_MW Bit Mask */
#define XDC_DDR_TMG11_F1_T_CCD_MW_OFS                 14U                                          /*!< XDC DDR TMG11 F1: T_CCD_MW Bit Offset */
#define XDC_DDR_TMG11_F1_T_CCD_MW(regval)             (BITS(14,19) & ((uint32_t)(regval) << 14))        /*!< XDC DDR TMG11 F1: T_CCD_MW Bit Value */
#define XDC_DDR_TMG11_F1_T_ODTL_OFF_MASK              BITS(20,26)                                   /*!< XDC DDR TMG11 F1: T_ODTL_OFF Bit Mask */
#define XDC_DDR_TMG11_F1_T_ODTL_OFF_OFS               20U                                          /*!< XDC DDR TMG11 F1: T_ODTL_OFF Bit Offset */
#define XDC_DDR_TMG11_F1_T_ODTL_OFF(regval)           (BITS(20,26) & ((uint32_t)(regval) << 20))        /*!< XDC DDR TMG11 F1: T_ODTL_OFF Bit Value */
#define XDC_DDR_TMG11_F1_T_PPD_MASK                   BITS(28,30)                                   /*!< XDC DDR TMG11 F1: T_PPD Bit Mask */
#define XDC_DDR_TMG11_F1_T_PPD_OFS                    28U                                          /*!< XDC DDR TMG11 F1: T_PPD Bit Offset */
#define XDC_DDR_TMG11_F1_T_PPD(regval)                (BITS(28,30) & ((uint32_t)(regval) << 28))        /*!< XDC DDR TMG11 F1: T_PPD Bit Value */

 /* ===== XDC DDR_TMG12_F1 Register definition ===== */
#define XDC_DDR_TMG12_F1_T_VRCG_EN_MASK               BITS(0,7)                                   /*!< XDC DDR TMG12 F1: T_VRCG_EN Bit Mask */
#define XDC_DDR_TMG12_F1_T_VRCG_EN_OFS                0U                                          /*!< XDC DDR TMG12 F1: T_VRCG_EN Bit Offset */
#define XDC_DDR_TMG12_F1_T_VRCG_EN(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< XDC DDR TMG12 F1: T_VRCG_EN Bit Value */
#define XDC_DDR_TMG12_F1_T_VRCG_DIS_MASK              BITS(8,15)                                   /*!< XDC DDR TMG12 F1: T_VRCG_DIS Bit Mask */
#define XDC_DDR_TMG12_F1_T_VRCG_DIS_OFS               8U                                          /*!< XDC DDR TMG12 F1: T_VRCG_DIS Bit Offset */
#define XDC_DDR_TMG12_F1_T_VRCG_DIS(regval)           (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< XDC DDR TMG12 F1: T_VRCG_DIS Bit Value */

 /* ===== XDC ZQC_TMG0_F1 Register definition ===== */
#define XDC_ZQC_TMG0_F1_T_ZQCS_MASK                  BITS(0,9)                                   /*!< XDC ZQC TMG0 F1: T_ZQCS Bit Mask */
#define XDC_ZQC_TMG0_F1_T_ZQCS_OFS                   0U                                          /*!< XDC ZQC TMG0 F1: T_ZQCS Bit Offset */
#define XDC_ZQC_TMG0_F1_T_ZQCS(regval)               (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC ZQC TMG0 F1: T_ZQCS Bit Value */
#define XDC_ZQC_TMG0_F1_T_ZQOPER_MASK                BITS(16,26)                                   /*!< XDC ZQC TMG0 F1: T_ZQOPER Bit Mask */
#define XDC_ZQC_TMG0_F1_T_ZQOPER_OFS                 16U                                          /*!< XDC ZQC TMG0 F1: T_ZQOPER Bit Offset */
#define XDC_ZQC_TMG0_F1_T_ZQOPER(regval)             (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< XDC ZQC TMG0 F1: T_ZQOPER Bit Value */

 /* ===== XDC ZQC_TMG1_F1 Register definition ===== */
#define XDC_ZQC_TMG1_F1_T_ZQCS_INT_MASK              BITS(0,19)                                   /*!< XDC ZQC TMG1 F1: T_ZQCS_INT Bit Mask */
#define XDC_ZQC_TMG1_F1_T_ZQCS_INT_OFS               0U                                          /*!< XDC ZQC TMG1 F1: T_ZQCS_INT Bit Offset */
#define XDC_ZQC_TMG1_F1_T_ZQCS_INT(regval)           (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< XDC ZQC TMG1 F1: T_ZQCS_INT Bit Value */

 /* ===== XDC DFI_TMG0_F1 Register definition ===== */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRLAT_MASK          BITS(0,5)                                   /*!< XDC DFI TMG0 F1: DFI_TPHY_WRLAT Bit Mask */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRLAT_OFS           0U                                          /*!< XDC DFI TMG0 F1: DFI_TPHY_WRLAT Bit Offset */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRLAT(regval)       (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG0 F1: DFI_TPHY_WRLAT Bit Value */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRDATA_MASK         BITS(8,11)                                   /*!< XDC DFI TMG0 F1: DFI_TPHY_WRDATA Bit Mask */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRDATA_OFS          8U                                          /*!< XDC DFI TMG0 F1: DFI_TPHY_WRDATA Bit Offset */
#define XDC_DFI_TMG0_F1_DFI_TPHY_WRDATA(regval)      (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG0 F1: DFI_TPHY_WRDATA Bit Value */
#define XDC_DFI_TMG0_F1_DFI_T_RDDATA_EN_MASK         BITS(12,18)                                   /*!< XDC DFI TMG0 F1: DFI_T_RDDATA_EN Bit Mask */
#define XDC_DFI_TMG0_F1_DFI_T_RDDATA_EN_OFS          12U                                          /*!< XDC DFI TMG0 F1: DFI_T_RDDATA_EN Bit Offset */
#define XDC_DFI_TMG0_F1_DFI_T_RDDATA_EN(regval)      (BITS(12,18) & ((uint32_t)(regval) << 12))        /*!< XDC DFI TMG0 F1: DFI_T_RDDATA_EN Bit Value */
#define XDC_DFI_TMG0_F1_DFI_T_CTRL_DELAY_MASK        BITS(24,27)                                   /*!< XDC DFI TMG0 F1: DFI_T_CTRL_DELAY Bit Mask */
#define XDC_DFI_TMG0_F1_DFI_T_CTRL_DELAY_OFS         24U                                          /*!< XDC DFI TMG0 F1: DFI_T_CTRL_DELAY Bit Offset */
#define XDC_DFI_TMG0_F1_DFI_T_CTRL_DELAY(regval)     (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< XDC DFI TMG0 F1: DFI_T_CTRL_DELAY Bit Value */
#define XDC_DFI_TMG0_F1_DFI_T_CMD_LAT_MASK           BITS(28,31)                                   /*!< XDC DFI TMG0 F1: DFI_T_CMD_LAT Bit Mask */
#define XDC_DFI_TMG0_F1_DFI_T_CMD_LAT_OFS            28U                                          /*!< XDC DFI TMG0 F1: DFI_T_CMD_LAT Bit Offset */
#define XDC_DFI_TMG0_F1_DFI_T_CMD_LAT(regval)        (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< XDC DFI TMG0 F1: DFI_T_CMD_LAT Bit Value */

 /* ===== XDC DFI_TMG1_F1 Register definition ===== */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_ENABLE_MASK    BITS(0,4)                                   /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_ENABLE Bit Mask */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_ENABLE_OFS     0U                                          /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_ENABLE Bit Offset */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_ENABLE(regval) (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_ENABLE Bit Value */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_DISABLE_MASK    BITS(8,12)                                   /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_DISABLE Bit Mask */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_DISABLE_OFS     8U                                          /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_DISABLE Bit Offset */
#define XDC_DFI_TMG1_F1_DFI_T_DRAM_CLK_DISABLE(regval) (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG1 F1: DFI_T_DRAM_CLK_DISABLE Bit Value */
#define XDC_DFI_TMG1_F1_DFI_T_WRDATA_DELAY_MASK      BITS(16,21)                                   /*!< XDC DFI TMG1 F1: DFI_T_WRDATA_DELAY Bit Mask */
#define XDC_DFI_TMG1_F1_DFI_T_WRDATA_DELAY_OFS       16U                                          /*!< XDC DFI TMG1 F1: DFI_T_WRDATA_DELAY Bit Offset */
#define XDC_DFI_TMG1_F1_DFI_T_WRDATA_DELAY(regval)   (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC DFI TMG1 F1: DFI_T_WRDATA_DELAY Bit Value */
#define XDC_DFI_TMG1_F1_DFI_T_PARIN_LAT_MASK         BITS(24,25)                                   /*!< XDC DFI TMG1 F1: DFI_T_PARIN_LAT Bit Mask */
#define XDC_DFI_TMG1_F1_DFI_T_PARIN_LAT_OFS          24U                                          /*!< XDC DFI TMG1 F1: DFI_T_PARIN_LAT Bit Offset */
#define XDC_DFI_TMG1_F1_DFI_T_PARIN_LAT(regval)      (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< XDC DFI TMG1 F1: DFI_T_PARIN_LAT Bit Value */

 /* ===== XDC DFI_TMG2_F1 Register definition ===== */
#define XDC_DFI_TMG2_F1_DFI_TPHY_WRCSLAT_MASK        BITS(0,5)                                   /*!< XDC DFI TMG2 F1: DFI_TPHY_WRCSLAT Bit Mask */
#define XDC_DFI_TMG2_F1_DFI_TPHY_WRCSLAT_OFS         0U                                          /*!< XDC DFI TMG2 F1: DFI_TPHY_WRCSLAT Bit Offset */
#define XDC_DFI_TMG2_F1_DFI_TPHY_WRCSLAT(regval)     (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG2 F1: DFI_TPHY_WRCSLAT Bit Value */
#define XDC_DFI_TMG2_F1_DFI_TPHY_RDCSLAT_MASK        BITS(8,14)                                   /*!< XDC DFI TMG2 F1: DFI_TPHY_RDCSLAT Bit Mask */
#define XDC_DFI_TMG2_F1_DFI_TPHY_RDCSLAT_OFS         8U                                          /*!< XDC DFI TMG2 F1: DFI_TPHY_RDCSLAT Bit Offset */
#define XDC_DFI_TMG2_F1_DFI_TPHY_RDCSLAT(regval)     (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< XDC DFI TMG2 F1: DFI_TPHY_RDCSLAT Bit Value */

 /* ===== XDC DFI_TMG3_F1 Register definition ===== */
#define XDC_DFI_TMG3_F1_DFI_T_GEARDOWN_DELAY_MASK    BITS(0,4)                                   /*!< XDC DFI TMG3 F1: DFI_T_GEARDOWN_DELAY Bit Mask */
#define XDC_DFI_TMG3_F1_DFI_T_GEARDOWN_DELAY_OFS     0U                                          /*!< XDC DFI TMG3 F1: DFI_T_GEARDOWN_DELAY Bit Offset */
#define XDC_DFI_TMG3_F1_DFI_T_GEARDOWN_DELAY(regval) (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC DFI TMG3 F1: DFI_T_GEARDOWN_DELAY Bit Value */

 /* ===== XDC REF_TMG0_F1 Register definition ===== */
#define XDC_REF_TMG0_F1_REF_BURST_MASK               BITS(0,5)                                   /*!< XDC REF TMG0 F1: REF_BURST Bit Mask */
#define XDC_REF_TMG0_F1_REF_BURST_OFS                0U                                          /*!< XDC REF TMG0 F1: REF_BURST Bit Offset */
#define XDC_REF_TMG0_F1_REF_BURST(regval)            (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< XDC REF TMG0 F1: REF_BURST Bit Value */
#define XDC_REF_TMG0_F1_REF_GAP_MASK                 BITS(8,12)                                   /*!< XDC REF TMG0 F1: REF_GAP Bit Mask */
#define XDC_REF_TMG0_F1_REF_GAP_OFS                  8U                                          /*!< XDC REF TMG0 F1: REF_GAP Bit Offset */
#define XDC_REF_TMG0_F1_REF_GAP(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC REF TMG0 F1: REF_GAP Bit Value */
#define XDC_REF_TMG0_F1_REF_THR_MASK                 BITS(16,19)                                   /*!< XDC REF TMG0 F1: REF_THR Bit Mask */
#define XDC_REF_TMG0_F1_REF_THR_OFS                  16U                                          /*!< XDC REF TMG0 F1: REF_THR Bit Offset */
#define XDC_REF_TMG0_F1_REF_THR(regval)              (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< XDC REF TMG0 F1: REF_THR Bit Value */
#define XDC_REF_TMG0_F1_FGR_MODE_MASK                BITS(24,26)                                   /*!< XDC REF TMG0 F1: FGR_MODE Bit Mask */
#define XDC_REF_TMG0_F1_FGR_MODE_OFS                 24U                                          /*!< XDC REF TMG0 F1: FGR_MODE Bit Offset */
#define XDC_REF_TMG0_F1_FGR_MODE(regval)             (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< XDC REF TMG0 F1: FGR_MODE Bit Value */

 /* ===== XDC REF_TMG1_F1 Register definition ===== */
#define XDC_REF_TMG1_F1_T_RFC_MIN_MASK               BITS(0,9)                                   /*!< XDC REF TMG1 F1: T_RFC_MIN Bit Mask */
#define XDC_REF_TMG1_F1_T_RFC_MIN_OFS                0U                                          /*!< XDC REF TMG1 F1: T_RFC_MIN Bit Offset */
#define XDC_REF_TMG1_F1_T_RFC_MIN(regval)            (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< XDC REF TMG1 F1: T_RFC_MIN Bit Value */
#define XDC_REF_TMG1_F1_T_REFI_X1_SEL                BIT(11)                                      /*!< Indicates the time unit of t_refi_val for LPDDR4 per bank refresh mode. 0 - use x1 XDC clock cycle as time unit 1 - use x32 XDC clock cycle as time unit */
#define XDC_REF_TMG1_F1_T_REFI_X1_SEL_OFS            11U                                          /*!< XDC REF TMG1 F1: T_REFI_X1_SEL Bit Offset */
#define XDC_REF_TMG1_F1_T_REFI_X1_SEL_VAL(regval)        (BIT(11) & ((uint32_t)(regval) << 11))        /*!< XDC REF TMG1 F1: T_REFI_X1_SEL Bit Value */
#define XDC_REF_TMG1_F1_T_REFI_VAL_MASK              BITS(12,23)                                   /*!< XDC REF TMG1 F1: T_REFI_VAL Bit Mask */
#define XDC_REF_TMG1_F1_T_REFI_VAL_OFS               12U                                          /*!< XDC REF TMG1 F1: T_REFI_VAL Bit Offset */
#define XDC_REF_TMG1_F1_T_REFI_VAL(regval)           (BITS(12,23) & ((uint32_t)(regval) << 12))        /*!< XDC REF TMG1 F1: T_REFI_VAL Bit Value */
#define XDC_REF_TMG1_F1_T_PBR2PBR_MASK               BITS(24,31)                                   /*!< XDC REF TMG1 F1: T_PBR2PBR Bit Mask */
#define XDC_REF_TMG1_F1_T_PBR2PBR_OFS                24U                                          /*!< XDC REF TMG1 F1: T_PBR2PBR Bit Offset */
#define XDC_REF_TMG1_F1_T_PBR2PBR(regval)            (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< XDC REF TMG1 F1: T_PBR2PBR Bit Value */

 /* ===== XDC MR_VAL0_F1 Register definition ===== */
#define XDC_MR_VAL0_F1_MR0_MASK                     BITS(0,15)                                   /*!< XDC MR VAL0 F1: MR0 Bit Mask */
#define XDC_MR_VAL0_F1_MR0_OFS                      0U                                          /*!< XDC MR VAL0 F1: MR0 Bit Offset */
#define XDC_MR_VAL0_F1_MR0(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL0 F1: MR0 Bit Value */
#define XDC_MR_VAL0_F1_MR1_MASK                     BITS(16,31)                                   /*!< XDC MR VAL0 F1: MR1 Bit Mask */
#define XDC_MR_VAL0_F1_MR1_OFS                      16U                                          /*!< XDC MR VAL0 F1: MR1 Bit Offset */
#define XDC_MR_VAL0_F1_MR1(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL0 F1: MR1 Bit Value */

 /* ===== XDC MR_VAL1_F1 Register definition ===== */
#define XDC_MR_VAL1_F1_MR2_MASK                     BITS(0,15)                                   /*!< XDC MR VAL1 F1: MR2 Bit Mask */
#define XDC_MR_VAL1_F1_MR2_OFS                      0U                                          /*!< XDC MR VAL1 F1: MR2 Bit Offset */
#define XDC_MR_VAL1_F1_MR2(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL1 F1: MR2 Bit Value */
#define XDC_MR_VAL1_F1_MR3_MASK                     BITS(16,31)                                   /*!< XDC MR VAL1 F1: MR3 Bit Mask */
#define XDC_MR_VAL1_F1_MR3_OFS                      16U                                          /*!< XDC MR VAL1 F1: MR3 Bit Offset */
#define XDC_MR_VAL1_F1_MR3(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL1 F1: MR3 Bit Value */

 /* ===== XDC MR_VAL2_F1 Register definition ===== */
#define XDC_MR_VAL2_F1_MR4_MASK                     BITS(0,15)                                   /*!< XDC MR VAL2 F1: MR4 Bit Mask */
#define XDC_MR_VAL2_F1_MR4_OFS                      0U                                          /*!< XDC MR VAL2 F1: MR4 Bit Offset */
#define XDC_MR_VAL2_F1_MR4(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL2 F1: MR4 Bit Value */
#define XDC_MR_VAL2_F1_MR5_MASK                     BITS(16,31)                                   /*!< XDC MR VAL2 F1: MR5 Bit Mask */
#define XDC_MR_VAL2_F1_MR5_OFS                      16U                                          /*!< XDC MR VAL2 F1: MR5 Bit Offset */
#define XDC_MR_VAL2_F1_MR5(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< XDC MR VAL2 F1: MR5 Bit Value */

 /* ===== XDC MR_VAL3_F1 Register definition ===== */
#define XDC_MR_VAL3_F1_MR6_MASK                     BITS(0,15)                                   /*!< XDC MR VAL3 F1: MR6 Bit Mask */
#define XDC_MR_VAL3_F1_MR6_OFS                      0U                                          /*!< XDC MR VAL3 F1: MR6 Bit Offset */
#define XDC_MR_VAL3_F1_MR6(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< XDC MR VAL3 F1: MR6 Bit Value */

 /* ===== XDC RANK_TMG0_F1 Register definition ===== */
#define XDC_RANK_TMG0_F1_DIFF_RANK_RD_GAP_MASK        BITS(0,4)                                   /*!< XDC RANK TMG0 F1: DIFF_RANK_RD_GAP Bit Mask */
#define XDC_RANK_TMG0_F1_DIFF_RANK_RD_GAP_OFS         0U                                          /*!< XDC RANK TMG0 F1: DIFF_RANK_RD_GAP Bit Offset */
#define XDC_RANK_TMG0_F1_DIFF_RANK_RD_GAP(regval)     (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC RANK TMG0 F1: DIFF_RANK_RD_GAP Bit Value */
#define XDC_RANK_TMG0_F1_DIFF_RANK_WR_GAP_MASK        BITS(5,9)                                   /*!< XDC RANK TMG0 F1: DIFF_RANK_WR_GAP Bit Mask */
#define XDC_RANK_TMG0_F1_DIFF_RANK_WR_GAP_OFS         5U                                          /*!< XDC RANK TMG0 F1: DIFF_RANK_WR_GAP Bit Offset */
#define XDC_RANK_TMG0_F1_DIFF_RANK_WR_GAP(regval)     (BITS(5,9) & ((uint32_t)(regval) << 5))        /*!< XDC RANK TMG0 F1: DIFF_RANK_WR_GAP Bit Value */
#define XDC_RANK_TMG0_F1_DIFF_RANK_T_WR2RD_MASK       BITS(16,21)                                   /*!< XDC RANK TMG0 F1: DIFF_RANK_T_WR2RD Bit Mask */
#define XDC_RANK_TMG0_F1_DIFF_RANK_T_WR2RD_OFS        16U                                          /*!< XDC RANK TMG0 F1: DIFF_RANK_T_WR2RD Bit Offset */
#define XDC_RANK_TMG0_F1_DIFF_RANK_T_WR2RD(regval)    (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< XDC RANK TMG0 F1: DIFF_RANK_T_WR2RD Bit Value */

 /* ===== XDC DERATE_TMG_F1 Register definition ===== */
#define XDC_DERATE_TMG_F1_DERATE_VAL_MASK              BITS(0,1)                                   /*!< XDC DERATE TMG F1: DERATE_VAL Bit Mask */
#define XDC_DERATE_TMG_F1_DERATE_VAL_OFS               0U                                          /*!< XDC DERATE TMG F1: DERATE_VAL Bit Offset */
#define XDC_DERATE_TMG_F1_DERATE_VAL(regval)           (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< XDC DERATE TMG F1: DERATE_VAL Bit Value */
#define XDC_DERATE_TMG_F1_RC_DERATE_VAL_MASK           BITS(4,6)                                   /*!< XDC DERATE TMG F1: RC_DERATE_VAL Bit Mask */
#define XDC_DERATE_TMG_F1_RC_DERATE_VAL_OFS            4U                                          /*!< XDC DERATE TMG F1: RC_DERATE_VAL Bit Offset */
#define XDC_DERATE_TMG_F1_RC_DERATE_VAL(regval)        (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< XDC DERATE TMG F1: RC_DERATE_VAL Bit Value */
#define XDC_DERATE_TMG_F1_TS_RD_INTRVL_MASK            BITS(8,31)                                   /*!< XDC DERATE TMG F1: TS_RD_INTRVL Bit Mask */
#define XDC_DERATE_TMG_F1_TS_RD_INTRVL_OFS             8U                                          /*!< XDC DERATE TMG F1: TS_RD_INTRVL Bit Offset */
#define XDC_DERATE_TMG_F1_TS_RD_INTRVL(regval)         (BITS(8,31) & ((uint32_t)(regval) << 8))        /*!< XDC DERATE TMG F1: TS_RD_INTRVL Bit Value */

 /* ===== XDC ODT_TMG_F1 Register definition ===== */
#define XDC_ODT_TMG_F1_RD_ODT_DELAY_MASK            BITS(0,4)                                   /*!< XDC ODT TMG F1: RD_ODT_DELAY Bit Mask */
#define XDC_ODT_TMG_F1_RD_ODT_DELAY_OFS             0U                                          /*!< XDC ODT TMG F1: RD_ODT_DELAY Bit Offset */
#define XDC_ODT_TMG_F1_RD_ODT_DELAY(regval)         (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC ODT TMG F1: RD_ODT_DELAY Bit Value */
#define XDC_ODT_TMG_F1_RD_ODT_HOLD_MASK             BITS(5,8)                                   /*!< XDC ODT TMG F1: RD_ODT_HOLD Bit Mask */
#define XDC_ODT_TMG_F1_RD_ODT_HOLD_OFS              5U                                          /*!< XDC ODT TMG F1: RD_ODT_HOLD Bit Offset */
#define XDC_ODT_TMG_F1_RD_ODT_HOLD(regval)          (BITS(5,8) & ((uint32_t)(regval) << 5))        /*!< XDC ODT TMG F1: RD_ODT_HOLD Bit Value */
#define XDC_ODT_TMG_F1_WR_ODT_DELAY_MASK            BITS(9,13)                                   /*!< XDC ODT TMG F1: WR_ODT_DELAY Bit Mask */
#define XDC_ODT_TMG_F1_WR_ODT_DELAY_OFS             9U                                          /*!< XDC ODT TMG F1: WR_ODT_DELAY Bit Offset */
#define XDC_ODT_TMG_F1_WR_ODT_DELAY(regval)         (BITS(9,13) & ((uint32_t)(regval) << 9))        /*!< XDC ODT TMG F1: WR_ODT_DELAY Bit Value */
#define XDC_ODT_TMG_F1_WR_ODT_HOLD_MASK             BITS(14,17)                                   /*!< XDC ODT TMG F1: WR_ODT_HOLD Bit Mask */
#define XDC_ODT_TMG_F1_WR_ODT_HOLD_OFS              14U                                          /*!< XDC ODT TMG F1: WR_ODT_HOLD Bit Offset */
#define XDC_ODT_TMG_F1_WR_ODT_HOLD(regval)          (BITS(14,17) & ((uint32_t)(regval) << 14))        /*!< XDC ODT TMG F1: WR_ODT_HOLD Bit Value */

 /* ===== XDC AXI_WR_CFG_P0 Register definition ===== */
#define XDC_AXI_WR_CFG_P0_WR_AGE_EN_P0                 BIT(0)                                      /*!< Reserved */
#define XDC_AXI_WR_CFG_P0_WR_AGE_EN_P0_OFS             0U                                          /*!< XDC AXI WR CFG P0: WR_AGE_EN_P0 Bit Offset */
#define XDC_AXI_WR_CFG_P0_WR_AGE_EN_P0_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC AXI WR CFG P0: WR_AGE_EN_P0 Bit Value */
#define XDC_AXI_WR_CFG_P0_WR_PRIO_P0_MASK              BITS(1,10)                                   /*!< XDC AXI WR CFG P0: WR_PRIO_P0 Bit Mask */
#define XDC_AXI_WR_CFG_P0_WR_PRIO_P0_OFS               1U                                          /*!< XDC AXI WR CFG P0: WR_PRIO_P0 Bit Offset */
#define XDC_AXI_WR_CFG_P0_WR_PRIO_P0(regval)           (BITS(1,10) & ((uint32_t)(regval) << 1))        /*!< XDC AXI WR CFG P0: WR_PRIO_P0 Bit Value */

 /* ===== XDC AXI_RD_CFG_P0 Register definition ===== */
#define XDC_AXI_RD_CFG_P0_RD_AGE_EN_P0                 BIT(0)                                      /*!< Reserved */
#define XDC_AXI_RD_CFG_P0_RD_AGE_EN_P0_OFS             0U                                          /*!< XDC AXI RD CFG P0: RD_AGE_EN_P0 Bit Offset */
#define XDC_AXI_RD_CFG_P0_RD_AGE_EN_P0_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC AXI RD CFG P0: RD_AGE_EN_P0 Bit Value */
#define XDC_AXI_RD_CFG_P0_RD_PRIO_P0_MASK              BITS(1,10)                                   /*!< XDC AXI RD CFG P0: RD_PRIO_P0 Bit Mask */
#define XDC_AXI_RD_CFG_P0_RD_PRIO_P0_OFS               1U                                          /*!< XDC AXI RD CFG P0: RD_PRIO_P0 Bit Offset */
#define XDC_AXI_RD_CFG_P0_RD_PRIO_P0(regval)           (BITS(1,10) & ((uint32_t)(regval) << 1))        /*!< XDC AXI RD CFG P0: RD_PRIO_P0 Bit Value */

 /* ===== XDC SCRB_WR_CFG Register definition ===== */
#define XDC_SCRB_WR_CFG_WR_AGE_EN_SCRB               BIT(0)                                      /*!< Reserved */
#define XDC_SCRB_WR_CFG_WR_AGE_EN_SCRB_OFS           0U                                          /*!< XDC SCRB WR CFG: WR_AGE_EN_SCRB Bit Offset */
#define XDC_SCRB_WR_CFG_WR_AGE_EN_SCRB_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC SCRB WR CFG: WR_AGE_EN_SCRB Bit Value */
#define XDC_SCRB_WR_CFG_WR_PRIO_SCRB_MASK            BITS(1,10)                                   /*!< XDC SCRB WR CFG: WR_PRIO_SCRB Bit Mask */
#define XDC_SCRB_WR_CFG_WR_PRIO_SCRB_OFS             1U                                          /*!< XDC SCRB WR CFG: WR_PRIO_SCRB Bit Offset */
#define XDC_SCRB_WR_CFG_WR_PRIO_SCRB(regval)         (BITS(1,10) & ((uint32_t)(regval) << 1))        /*!< XDC SCRB WR CFG: WR_PRIO_SCRB Bit Value */

 /* ===== XDC SCRB_RD_CFG Register definition ===== */
#define XDC_SCRB_RD_CFG_RD_AGE_EN_SCRB               BIT(0)                                      /*!< Reserved */
#define XDC_SCRB_RD_CFG_RD_AGE_EN_SCRB_OFS           0U                                          /*!< XDC SCRB RD CFG: RD_AGE_EN_SCRB Bit Offset */
#define XDC_SCRB_RD_CFG_RD_AGE_EN_SCRB_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< XDC SCRB RD CFG: RD_AGE_EN_SCRB Bit Value */
#define XDC_SCRB_RD_CFG_RD_PRIO_SCRB_MASK            BITS(1,10)                                   /*!< XDC SCRB RD CFG: RD_PRIO_SCRB Bit Mask */
#define XDC_SCRB_RD_CFG_RD_PRIO_SCRB_OFS             1U                                          /*!< XDC SCRB RD CFG: RD_PRIO_SCRB Bit Offset */
#define XDC_SCRB_RD_CFG_RD_PRIO_SCRB(regval)         (BITS(1,10) & ((uint32_t)(regval) << 1))        /*!< XDC SCRB RD CFG: RD_PRIO_SCRB Bit Value */

 /* ===== XDC CIF2DEV_AMAP0 Register definition ===== */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B0_MASK            BITS(0,4)                                   /*!< XDC CIF2DEV AMAP0: RANK_OFST_B0 Bit Mask */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B0_OFS             0U                                          /*!< XDC CIF2DEV AMAP0: RANK_OFST_B0 Bit Offset */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B0(regval)         (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP0: RANK_OFST_B0 Bit Value */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B1_MASK            BITS(8,12)                                   /*!< XDC CIF2DEV AMAP0: RANK_OFST_B1 Bit Mask */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B1_OFS             8U                                          /*!< XDC CIF2DEV AMAP0: RANK_OFST_B1 Bit Offset */
#define XDC_CIF2DEV_AMAP0_RANK_OFST_B1(regval)         (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP0: RANK_OFST_B1 Bit Value */

 /* ===== XDC CIF2DEV_AMAP1 Register definition ===== */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B0_MASK            BITS(0,4)                                   /*!< XDC CIF2DEV AMAP1: BANK_OFST_B0 Bit Mask */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B0_OFS             0U                                          /*!< XDC CIF2DEV AMAP1: BANK_OFST_B0 Bit Offset */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B0(regval)         (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP1: BANK_OFST_B0 Bit Value */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B1_MASK            BITS(8,12)                                   /*!< XDC CIF2DEV AMAP1: BANK_OFST_B1 Bit Mask */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B1_OFS             8U                                          /*!< XDC CIF2DEV AMAP1: BANK_OFST_B1 Bit Offset */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B1(regval)         (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP1: BANK_OFST_B1 Bit Value */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B2_MASK            BITS(16,20)                                   /*!< XDC CIF2DEV AMAP1: BANK_OFST_B2 Bit Mask */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B2_OFS             16U                                          /*!< XDC CIF2DEV AMAP1: BANK_OFST_B2 Bit Offset */
#define XDC_CIF2DEV_AMAP1_BANK_OFST_B2(regval)         (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC CIF2DEV AMAP1: BANK_OFST_B2 Bit Value */

 /* ===== XDC CIF2DEV_AMAP2 Register definition ===== */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B0_MASK              BITS(0,4)                                   /*!< XDC CIF2DEV AMAP2: BG_OFST_B0 Bit Mask */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B0_OFS               0U                                          /*!< XDC CIF2DEV AMAP2: BG_OFST_B0 Bit Offset */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B0(regval)           (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP2: BG_OFST_B0 Bit Value */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B1_MASK              BITS(8,12)                                   /*!< XDC CIF2DEV AMAP2: BG_OFST_B1 Bit Mask */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B1_OFS               8U                                          /*!< XDC CIF2DEV AMAP2: BG_OFST_B1 Bit Offset */
#define XDC_CIF2DEV_AMAP2_BG_OFST_B1(regval)           (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP2: BG_OFST_B1 Bit Value */

 /* ===== XDC CIF2DEV_AMAP3 Register definition ===== */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B0_MASK             BITS(0,3)                                   /*!< XDC CIF2DEV AMAP3: COL_OFST_B0 Bit Mask */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B0_OFS              0U                                          /*!< XDC CIF2DEV AMAP3: COL_OFST_B0 Bit Offset */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B0(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP3: COL_OFST_B0 Bit Value */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B1_MASK             BITS(4,7)                                   /*!< XDC CIF2DEV AMAP3: COL_OFST_B1 Bit Mask */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B1_OFS              4U                                          /*!< XDC CIF2DEV AMAP3: COL_OFST_B1 Bit Offset */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B1(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP3: COL_OFST_B1 Bit Value */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B2_MASK             BITS(8,11)                                   /*!< XDC CIF2DEV AMAP3: COL_OFST_B2 Bit Mask */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B2_OFS              8U                                          /*!< XDC CIF2DEV AMAP3: COL_OFST_B2 Bit Offset */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B2(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP3: COL_OFST_B2 Bit Value */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B3_MASK             BITS(12,15)                                   /*!< XDC CIF2DEV AMAP3: COL_OFST_B3 Bit Mask */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B3_OFS              12U                                          /*!< XDC CIF2DEV AMAP3: COL_OFST_B3 Bit Offset */
#define XDC_CIF2DEV_AMAP3_COL_OFST_B3(regval)          (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP3: COL_OFST_B3 Bit Value */

 /* ===== XDC CIF2DEV_AMAP4 Register definition ===== */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B4_MASK             BITS(0,3)                                   /*!< XDC CIF2DEV AMAP4: COL_OFST_B4 Bit Mask */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B4_OFS              0U                                          /*!< XDC CIF2DEV AMAP4: COL_OFST_B4 Bit Offset */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B4(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP4: COL_OFST_B4 Bit Value */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B5_MASK             BITS(4,7)                                   /*!< XDC CIF2DEV AMAP4: COL_OFST_B5 Bit Mask */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B5_OFS              4U                                          /*!< XDC CIF2DEV AMAP4: COL_OFST_B5 Bit Offset */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B5(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP4: COL_OFST_B5 Bit Value */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B6_MASK             BITS(8,11)                                   /*!< XDC CIF2DEV AMAP4: COL_OFST_B6 Bit Mask */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B6_OFS              8U                                          /*!< XDC CIF2DEV AMAP4: COL_OFST_B6 Bit Offset */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B6(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP4: COL_OFST_B6 Bit Value */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B7_MASK             BITS(12,16)                                   /*!< XDC CIF2DEV AMAP4: COL_OFST_B7 Bit Mask */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B7_OFS              12U                                          /*!< XDC CIF2DEV AMAP4: COL_OFST_B7 Bit Offset */
#define XDC_CIF2DEV_AMAP4_COL_OFST_B7(regval)          (BITS(12,16) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP4: COL_OFST_B7 Bit Value */

 /* ===== XDC CIF2DEV_AMAP5 Register definition ===== */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B8_MASK             BITS(0,4)                                   /*!< XDC CIF2DEV AMAP5: COL_OFST_B8 Bit Mask */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B8_OFS              0U                                          /*!< XDC CIF2DEV AMAP5: COL_OFST_B8 Bit Offset */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B8(regval)          (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP5: COL_OFST_B8 Bit Value */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B9_MASK             BITS(8,12)                                   /*!< XDC CIF2DEV AMAP5: COL_OFST_B9 Bit Mask */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B9_OFS              8U                                          /*!< XDC CIF2DEV AMAP5: COL_OFST_B9 Bit Offset */
#define XDC_CIF2DEV_AMAP5_COL_OFST_B9(regval)          (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP5: COL_OFST_B9 Bit Value */

 /* ===== XDC CIF2DEV_AMAP6 Register definition ===== */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B0_MASK             BITS(0,3)                                   /*!< XDC CIF2DEV AMAP6: ROW_OFST_B0 Bit Mask */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B0_OFS              0U                                          /*!< XDC CIF2DEV AMAP6: ROW_OFST_B0 Bit Offset */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B0(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP6: ROW_OFST_B0 Bit Value */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B1_MASK             BITS(4,7)                                   /*!< XDC CIF2DEV AMAP6: ROW_OFST_B1 Bit Mask */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B1_OFS              4U                                          /*!< XDC CIF2DEV AMAP6: ROW_OFST_B1 Bit Offset */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B1(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP6: ROW_OFST_B1 Bit Value */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B2_MASK             BITS(8,11)                                   /*!< XDC CIF2DEV AMAP6: ROW_OFST_B2 Bit Mask */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B2_OFS              8U                                          /*!< XDC CIF2DEV AMAP6: ROW_OFST_B2 Bit Offset */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B2(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP6: ROW_OFST_B2 Bit Value */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B3_MASK             BITS(12,15)                                   /*!< XDC CIF2DEV AMAP6: ROW_OFST_B3 Bit Mask */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B3_OFS              12U                                          /*!< XDC CIF2DEV AMAP6: ROW_OFST_B3 Bit Offset */
#define XDC_CIF2DEV_AMAP6_ROW_OFST_B3(regval)          (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP6: ROW_OFST_B3 Bit Value */

 /* ===== XDC CIF2DEV_AMAP7 Register definition ===== */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B4_MASK             BITS(0,3)                                   /*!< XDC CIF2DEV AMAP7: ROW_OFST_B4 Bit Mask */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B4_OFS              0U                                          /*!< XDC CIF2DEV AMAP7: ROW_OFST_B4 Bit Offset */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B4(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP7: ROW_OFST_B4 Bit Value */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B5_MASK             BITS(4,7)                                   /*!< XDC CIF2DEV AMAP7: ROW_OFST_B5 Bit Mask */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B5_OFS              4U                                          /*!< XDC CIF2DEV AMAP7: ROW_OFST_B5 Bit Offset */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B5(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP7: ROW_OFST_B5 Bit Value */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B6_MASK             BITS(8,11)                                   /*!< XDC CIF2DEV AMAP7: ROW_OFST_B6 Bit Mask */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B6_OFS              8U                                          /*!< XDC CIF2DEV AMAP7: ROW_OFST_B6 Bit Offset */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B6(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP7: ROW_OFST_B6 Bit Value */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B7_MASK             BITS(12,15)                                   /*!< XDC CIF2DEV AMAP7: ROW_OFST_B7 Bit Mask */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B7_OFS              12U                                          /*!< XDC CIF2DEV AMAP7: ROW_OFST_B7 Bit Offset */
#define XDC_CIF2DEV_AMAP7_ROW_OFST_B7(regval)          (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP7: ROW_OFST_B7 Bit Value */

 /* ===== XDC CIF2DEV_AMAP8 Register definition ===== */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B8_MASK             BITS(0,3)                                   /*!< XDC CIF2DEV AMAP8: ROW_OFST_B8 Bit Mask */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B8_OFS              0U                                          /*!< XDC CIF2DEV AMAP8: ROW_OFST_B8 Bit Offset */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B8(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP8: ROW_OFST_B8 Bit Value */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B9_MASK             BITS(4,7)                                   /*!< XDC CIF2DEV AMAP8: ROW_OFST_B9 Bit Mask */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B9_OFS              4U                                          /*!< XDC CIF2DEV AMAP8: ROW_OFST_B9 Bit Offset */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B9(regval)          (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP8: ROW_OFST_B9 Bit Value */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B10_MASK            BITS(8,11)                                   /*!< XDC CIF2DEV AMAP8: ROW_OFST_B10 Bit Mask */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B10_OFS             8U                                          /*!< XDC CIF2DEV AMAP8: ROW_OFST_B10 Bit Offset */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B10(regval)         (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP8: ROW_OFST_B10 Bit Value */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B11_MASK            BITS(12,15)                                   /*!< XDC CIF2DEV AMAP8: ROW_OFST_B11 Bit Mask */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B11_OFS             12U                                          /*!< XDC CIF2DEV AMAP8: ROW_OFST_B11 Bit Offset */
#define XDC_CIF2DEV_AMAP8_ROW_OFST_B11(regval)         (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP8: ROW_OFST_B11 Bit Value */

 /* ===== XDC CIF2DEV_AMAP9 Register definition ===== */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B12_MASK            BITS(0,3)                                   /*!< XDC CIF2DEV AMAP9: ROW_OFST_B12 Bit Mask */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B12_OFS             0U                                          /*!< XDC CIF2DEV AMAP9: ROW_OFST_B12 Bit Offset */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B12(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP9: ROW_OFST_B12 Bit Value */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B13_MASK            BITS(4,7)                                   /*!< XDC CIF2DEV AMAP9: ROW_OFST_B13 Bit Mask */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B13_OFS             4U                                          /*!< XDC CIF2DEV AMAP9: ROW_OFST_B13 Bit Offset */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B13(regval)         (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP9: ROW_OFST_B13 Bit Value */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B14_MASK            BITS(8,11)                                   /*!< XDC CIF2DEV AMAP9: ROW_OFST_B14 Bit Mask */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B14_OFS             8U                                          /*!< XDC CIF2DEV AMAP9: ROW_OFST_B14 Bit Offset */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B14(regval)         (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC CIF2DEV AMAP9: ROW_OFST_B14 Bit Value */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B15_MASK            BITS(12,15)                                   /*!< XDC CIF2DEV AMAP9: ROW_OFST_B15 Bit Mask */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B15_OFS             12U                                          /*!< XDC CIF2DEV AMAP9: ROW_OFST_B15 Bit Offset */
#define XDC_CIF2DEV_AMAP9_ROW_OFST_B15(regval)         (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< XDC CIF2DEV AMAP9: ROW_OFST_B15 Bit Value */

 /* ===== XDC CIF2DEV_AMAP10 Register definition ===== */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B16_MASK            BITS(0,3)                                   /*!< XDC CIF2DEV AMAP10: ROW_OFST_B16 Bit Mask */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B16_OFS             0U                                          /*!< XDC CIF2DEV AMAP10: ROW_OFST_B16 Bit Offset */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B16(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< XDC CIF2DEV AMAP10: ROW_OFST_B16 Bit Value */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B17_MASK            BITS(4,7)                                   /*!< XDC CIF2DEV AMAP10: ROW_OFST_B17 Bit Mask */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B17_OFS             4U                                          /*!< XDC CIF2DEV AMAP10: ROW_OFST_B17 Bit Offset */
#define XDC_CIF2DEV_AMAP10_ROW_OFST_B17(regval)         (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< XDC CIF2DEV AMAP10: ROW_OFST_B17 Bit Value */

 /* ===== XDC DBG_CTRL Register definition ===== */
#define XDC_DBG_CTRL_CIF_DBG_SEL_MASK             BITS(0,2)                                   /*!< XDC DBG CTRL: CIF_DBG_SEL Bit Mask */
#define XDC_DBG_CTRL_CIF_DBG_SEL_OFS              0U                                          /*!< XDC DBG CTRL: CIF_DBG_SEL Bit Offset */
#define XDC_DBG_CTRL_CIF_DBG_SEL(regval)          (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< XDC DBG CTRL: CIF_DBG_SEL Bit Value */
#define XDC_DBG_CTRL_PS_DBG_SEL_MASK              BITS(8,11)                                   /*!< XDC DBG CTRL: PS_DBG_SEL Bit Mask */
#define XDC_DBG_CTRL_PS_DBG_SEL_OFS               8U                                          /*!< XDC DBG CTRL: PS_DBG_SEL Bit Offset */
#define XDC_DBG_CTRL_PS_DBG_SEL(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< XDC DBG CTRL: PS_DBG_SEL Bit Value */
#define XDC_DBG_CTRL_BM_DBG_SEL_MASK              BITS(16,20)                                   /*!< XDC DBG CTRL: BM_DBG_SEL Bit Mask */
#define XDC_DBG_CTRL_BM_DBG_SEL_OFS               16U                                          /*!< XDC DBG CTRL: BM_DBG_SEL Bit Offset */
#define XDC_DBG_CTRL_BM_DBG_SEL(regval)           (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< XDC DBG CTRL: BM_DBG_SEL Bit Value */
#define XDC_DBG_CTRL_SCRB_DBG_SEL_MASK            BITS(28,29)                                   /*!< XDC DBG CTRL: SCRB_DBG_SEL Bit Mask */
#define XDC_DBG_CTRL_SCRB_DBG_SEL_OFS             28U                                          /*!< XDC DBG CTRL: SCRB_DBG_SEL Bit Offset */
#define XDC_DBG_CTRL_SCRB_DBG_SEL(regval)         (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< XDC DBG CTRL: SCRB_DBG_SEL Bit Value */

 /* ===== XDC DBG_BUS0 Register definition ===== */
#define XDC_DBG_BUS0_CIF_DBG                      BITS(0,31)

 /* ===== XDC DBG_BUS1 Register definition ===== */
#define XDC_DBG_BUS1_FSCHD_WR_DBG                 BITS(0,31)

 /* ===== XDC DBG_BUS2 Register definition ===== */
#define XDC_DBG_BUS2_FSCHD_RD_DBG                 BITS(0,31)

 /* ===== XDC DBG_BUS3 Register definition ===== */
#define XDC_DBG_BUS3_BM_DBG                       BITS(0,31)

 /* ===== XDC DBG_BUS4 Register definition ===== */
#define XDC_DBG_BUS4_PS_DBG                       BITS(0,31)

 /* ===== XDC DBG_BUS5 Register definition ===== */
#define XDC_DBG_BUS5_FSCHD_WECC_DBG               BITS(0,31)

 /* ===== XDC DBG_BUS6 Register definition ===== */
#define XDC_DBG_BUS6_SCRB_DBG                     BITS(0,31)

#define TOP_GNRL_PHY_VER_OFFSET                                            0x0 /*!< DDR PHY version */
#define TOP_GNRL_DDR_TYPE_OFFSET                                           0x4 /*!< DDR protocol, these fields must be one hot. */
#define TOP_GNRL_HM_DIS_CFG_OFFSET                                         0x8 /*!< Hard macro disable configuration */
#define TOP_GNRL_PAD_CAL_CFG_OFFSET                                        0x10 /*!< PAD calibration configuration */
#define TOP_GNRL_PAD_CAL_CODE_OFFSET                                       0x14 /*!< PAD calibration code */
#define TOP_GNRL_NXT_IO_PVT_CODE_OFFSET                                    0x18 /*!< Next PVT code for normal IO. These values will be updated to CUR_IO_PVT_CODE when dfi ctrlupd or dfi phyupd handshake has been completed. */
#define TOP_GNRL_CUR_IO_PVT_CODE_OFFSET                                    0x1c /*!< Current PVT code for normal IO */
#define TOP_GNRL_MCB_LPBK_CFG_OFFSET                                       0x28 /*!< Loop back configuration for mem clks */
#define TOP_GNRL_MCB0_LPBK_STATUS_OFFSET                                   0x30 /*!< Loop back configuration for MCB u0 */
#define TOP_GNRL_CBT_CFG0_OFFSET                                           0x50 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG1_OFFSET                                           0x54 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG2_OFFSET                                           0x58 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG3_OFFSET                                           0x5c /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG4_OFFSET                                           0x60 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG5_OFFSET                                           0x64 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG6_OFFSET                                           0x68 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG7_OFFSET                                           0x6c /*!< Command bust training configuration */
#define TOP_GNRL_CBT_CFG8_OFFSET                                           0x70 /*!< Command bust training configuration */
#define TOP_GNRL_CBT_STATUS_OFFSET                                         0x74 /*!< Command bust training status */
#define TOP_GNRL_MISC_CFG_OFFSET                                           0x80 /*!< PHY top miscellaneous configuration */
#define TOP_GNRL_ACS4_MSTR_CFG_OFFSET                                      0x84 /*!< N/A */
#define TOP_GNRL_INTR_CFG_OFFSET                                           0x88 /*!< Interrupt configuration */
#define TOP_GNRL_INTR_STATUS_OFFSET                                        0x8c /*!< Interrupt status */
#define TOP_GNRL_TOP_F0_TMG_OFFSET                                         0x90 /*!< PHY_TOP timing configuration for frequency 0 */
#define TOP_GNRL_TOP_F1_TMG_OFFSET                                         0x94 /*!< PHY_TOP timing configuration for frequency 1 */
#define TOP_OBS_CFG_OFFSET                                                0xc0 /*!< Reserved for debug */
#define TOP_OBS_MISC_CTRL_OBS_OFFSET                                      0xc4 /*!< Reserved for debug */
#define TOP_OBS_LP_OBS_OFFSET                                             0xc8 /*!< Reserved for debug */
#define TOP_OBS_PAD_CAL_OBS_OFFSET                                        0xcc /*!< Reserved for debug */
#define TOP_OBS_CBT_MISC_OBS_OFFSET                                       0xdc /*!< Reserved for debug */
#define TOP_OBS_CBT_CA_GRP0_LE_OBS_OFFSET                                 0xe0 /*!< Reserved for debug */
#define TOP_OBS_CBT_CA_GRP0_TE_OBS_OFFSET                                 0xe4 /*!< Reserved for debug */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_OFFSET                                   0x100 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_OFFSET                                   0x104 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_OFFSET                                   0x108 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_OFFSET                                   0x10c /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_OFFSET                                   0x110 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_OFFSET                                   0x114 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_OFFSET                                   0x118 /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_OFFSET                                   0x11c /*!< DDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_OFFSET                                  0x140 /*!< LPDDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_OFFSET                                  0x144 /*!< LPDDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_OFFSET                                  0x148 /*!< LPDDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_OFFSET                                  0x14c /*!< LPDDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_OFFSET                                  0x150 /*!< LPDDR34 DFI to ACS4 PAD swap configuration */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_OFFSET                                      0x180 /*!< Swap configuration for DBYTE */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_OFFSET                                      0x184 /*!< Swap configuration for DBYTE */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_OFFSET                                      0x188 /*!< Swap configuration for DBYTE */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_OFFSET                                      0x18c /*!< Swap configuration for DBYTE */
#define TOP_PAD_FUNC_SLEW_CFG_OFFSET                                           0x200 /*!< PAD slew_p/slew_n configuration register */
#define TOP_PAD_FUNC_RX_CAL_CFG_OFFSET                                         0x204 /*!< RX offset calibration code for the address/command/CLK PADs */
#define TOP_PAD_FUNC_TSEL_CFG_OFFSET                                           0x208 /*!< Impedance configuration for the CLK/alert PADs */
#define TOP_PAD_FUNC_MISC_PAD_CFG_OFFSET                                       0x20c /*!< Miscellaneous PAD configuration */
#define TOP_PAD_FUNC_AC_PD_CFG0_OFFSET                                         0x210 /*!< PAD power down configuration */
#define TOP_PAD_FUNC_MISC_PD_CFG_OFFSET                                        0x218 /*!< PAD power down configuration */
#define TOP_PAD_FUNC_DB_PD_CFG_OFFSET                                          0x21c /*!< PAD power down configuration */
#define TOP_PAD_ATB_AC_ATB_CFG0_OFFSET                                        0x300 /*!< PAD power down configuration */
#define TOP_PAD_ATB_AC_ATB_CFG1_OFFSET                                        0x304 /*!< PAD power down configuration */
#define TOP_PAD_ATB_MISC_ATB_CFG_OFFSET                                       0x30c /*!< Reserved */
#define TOP_PAD_ATB_DB_ATB_CFG0_OFFSET                                        0x310 /*!< Reserved */
#define TOP_PAD_ATB_DB_ATB_CFG1_OFFSET                                        0x314 /*!< Reserved */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_OFFSET                                    0x340 /*!< Reserved */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_OFFSET                                    0x344 /*!< Reserved */

 /* ===== TOP GNRL PHY_VER Register definition ===== */
#define TOP_GNRL_PHY_VER_VERSION                      BITS(0,31)

 /* ===== TOP GNRL DDR_TYPE Register definition ===== */
#define TOP_GNRL_DDR_TYPE_DDR4                         BIT(1)                                      /*!< Selects DDR4 SDRAM 1 - DDR4 SDRAM device in use. 0 - non-DDR4 SDRAM device in use. */
#define TOP_GNRL_DDR_TYPE_DDR4_OFS                     1U                                          /*!< TOP GNRL DDR TYPE: DDR4 Bit Offset */
#define TOP_GNRL_DDR_TYPE_DDR4_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL DDR TYPE: DDR4 Bit Value */
#define TOP_GNRL_DDR_TYPE_LP4                          BIT(3)                                      /*!< Selects LPDDR4 SDRAM 1 - LPDDR4 SDRAM device in use. 0 - non-LPDDR4 SDRAM device in use. */
#define TOP_GNRL_DDR_TYPE_LP4_OFS                      3U                                          /*!< TOP GNRL DDR TYPE: LP4 Bit Offset */
#define TOP_GNRL_DDR_TYPE_LP4_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP GNRL DDR TYPE: LP4 Bit Value */

 /* ===== TOP GNRL HM_DIS_CFG Register definition ===== */
#define TOP_GNRL_HM_DIS_CFG_DB_DISABLE_MASK              BITS(0,1)                                   /*!< TOP GNRL HM DIS CFG: DB_DISABLE Bit Mask */
#define TOP_GNRL_HM_DIS_CFG_DB_DISABLE_OFS               0U                                          /*!< TOP GNRL HM DIS CFG: DB_DISABLE Bit Offset */
#define TOP_GNRL_HM_DIS_CFG_DB_DISABLE(regval)           (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL HM DIS CFG: DB_DISABLE Bit Value */
#define TOP_GNRL_HM_DIS_CFG_AC_DISABLE_MASK              BITS(12,19)                                   /*!< TOP GNRL HM DIS CFG: AC_DISABLE Bit Mask */
#define TOP_GNRL_HM_DIS_CFG_AC_DISABLE_OFS               12U                                          /*!< TOP GNRL HM DIS CFG: AC_DISABLE Bit Offset */
#define TOP_GNRL_HM_DIS_CFG_AC_DISABLE(regval)           (BITS(12,19) & ((uint32_t)(regval) << 12))        /*!< TOP GNRL HM DIS CFG: AC_DISABLE Bit Value */

 /* ===== TOP GNRL PAD_CAL_CFG Register definition ===== */
#define TOP_GNRL_PAD_CAL_CFG_INIT_CAL_EN                  BIT(0)                                      /*!< 1 - Enable pad calibration during first DFI init 0 - Disable pad calibration during first DFI init */
#define TOP_GNRL_PAD_CAL_CFG_INIT_CAL_EN_OFS              0U                                          /*!< TOP GNRL PAD CAL CFG: INIT_CAL_EN Bit Offset */
#define TOP_GNRL_PAD_CAL_CFG_INIT_CAL_EN_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL PAD CAL CFG: INIT_CAL_EN Bit Value */
#define TOP_GNRL_PAD_CAL_CFG_INTRVL_CAL_EN                BIT(1)                                      /*!< 1 - Enable periodically pad calibration in mission mode 0 - Disable periodically pad calibration in mission mode */
#define TOP_GNRL_PAD_CAL_CFG_INTRVL_CAL_EN_OFS            1U                                          /*!< TOP GNRL PAD CAL CFG: INTRVL_CAL_EN Bit Offset */
#define TOP_GNRL_PAD_CAL_CFG_INTRVL_CAL_EN_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL PAD CAL CFG: INTRVL_CAL_EN Bit Value */
#define TOP_GNRL_PAD_CAL_CFG_SW_TRG                       BIT(2)                                      /*!< Setting this field to 1 to trigger pad calibration. Note: The hardware automatically clears this bit at the next clock cycle. */
#define TOP_GNRL_PAD_CAL_CFG_SW_TRG_OFS                   2U                                          /*!< TOP GNRL PAD CAL CFG: SW_TRG Bit Offset */
#define TOP_GNRL_PAD_CAL_CFG_SW_TRG_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP GNRL PAD CAL CFG: SW_TRG Bit Value */
#define TOP_GNRL_PAD_CAL_CFG_WAIT_CYC_MASK                BITS(8,15)                                   /*!< TOP GNRL PAD CAL CFG: WAIT_CYC Bit Mask */
#define TOP_GNRL_PAD_CAL_CFG_WAIT_CYC_OFS                 8U                                          /*!< TOP GNRL PAD CAL CFG: WAIT_CYC Bit Offset */
#define TOP_GNRL_PAD_CAL_CFG_WAIT_CYC(regval)             (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL PAD CAL CFG: WAIT_CYC Bit Value */

 /* ===== TOP GNRL PAD_CAL_CODE Register definition ===== */
#define TOP_GNRL_PAD_CAL_CODE_PVTP_MASK                    BITS(0,5)                                   /*!< TOP GNRL PAD CAL CODE: PVTP Bit Mask */
#define TOP_GNRL_PAD_CAL_CODE_PVTP_OFS                     0U                                          /*!< TOP GNRL PAD CAL CODE: PVTP Bit Offset */
#define TOP_GNRL_PAD_CAL_CODE_PVTP(regval)                 (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL PAD CAL CODE: PVTP Bit Value */
#define TOP_GNRL_PAD_CAL_CODE_PVTN_MASK                    BITS(8,13)                                   /*!< TOP GNRL PAD CAL CODE: PVTN Bit Mask */
#define TOP_GNRL_PAD_CAL_CODE_PVTN_OFS                     8U                                          /*!< TOP GNRL PAD CAL CODE: PVTN Bit Offset */
#define TOP_GNRL_PAD_CAL_CODE_PVTN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL PAD CAL CODE: PVTN Bit Value */

 /* ===== TOP GNRL NXT_IO_PVT_CODE Register definition ===== */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTP_MASK                    BITS(0,5)                                   /*!< TOP GNRL NXT IO PVT CODE: PVTP Bit Mask */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTP_OFS                     0U                                          /*!< TOP GNRL NXT IO PVT CODE: PVTP Bit Offset */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTP(regval)                 (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL NXT IO PVT CODE: PVTP Bit Value */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTN_MASK                    BITS(8,13)                                   /*!< TOP GNRL NXT IO PVT CODE: PVTN Bit Mask */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTN_OFS                     8U                                          /*!< TOP GNRL NXT IO PVT CODE: PVTN Bit Offset */
#define TOP_GNRL_NXT_IO_PVT_CODE_PVTN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL NXT IO PVT CODE: PVTN Bit Value */

 /* ===== TOP GNRL CUR_IO_PVT_CODE Register definition ===== */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTP_MASK                    BITS(0,5)                                   /*!< TOP GNRL CUR IO PVT CODE: PVTP Bit Mask */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTP_OFS                     0U                                          /*!< TOP GNRL CUR IO PVT CODE: PVTP Bit Offset */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTP(regval)                 (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CUR IO PVT CODE: PVTP Bit Value */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTN_MASK                    BITS(8,13)                                   /*!< TOP GNRL CUR IO PVT CODE: PVTN Bit Mask */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTN_OFS                     8U                                          /*!< TOP GNRL CUR IO PVT CODE: PVTN Bit Offset */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL CUR IO PVT CODE: PVTN Bit Value */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTR_MASK                    BITS(16,20)                                   /*!< TOP GNRL CUR IO PVT CODE: PVTR Bit Mask */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTR_OFS                     16U                                          /*!< TOP GNRL CUR IO PVT CODE: PVTR Bit Offset */
#define TOP_GNRL_CUR_IO_PVT_CODE_PVTR(regval)                 (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CUR IO PVT CODE: PVTR Bit Value */

 /* ===== TOP GNRL MCB_LPBK_CFG Register definition ===== */
#define TOP_GNRL_MCB_LPBK_CFG_EN                           BIT(0)                                      /*!< 1 - Enable loop back mode for CLK PADs. 0 - Disable loop back mode for CLK PADs. */
#define TOP_GNRL_MCB_LPBK_CFG_EN_OFS                       0U                                          /*!< TOP GNRL MCB LPBK CFG: EN Bit Offset */
#define TOP_GNRL_MCB_LPBK_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL MCB LPBK CFG: EN Bit Value */
#define TOP_GNRL_MCB_LPBK_CFG_GO                           BIT(1)                                      /*!< 1 - Start loop back test 0 - Stop loop back test */
#define TOP_GNRL_MCB_LPBK_CFG_GO_OFS                       1U                                          /*!< TOP GNRL MCB LPBK CFG: GO Bit Offset */
#define TOP_GNRL_MCB_LPBK_CFG_GO_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL MCB LPBK CFG: GO Bit Value */
#define TOP_GNRL_MCB_LPBK_CFG_EXT                          BIT(3)                                      /*!< 1 - External loop back 0 - Internal loop back */
#define TOP_GNRL_MCB_LPBK_CFG_EXT_OFS                      3U                                          /*!< TOP GNRL MCB LPBK CFG: EXT Bit Offset */
#define TOP_GNRL_MCB_LPBK_CFG_EXT_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP GNRL MCB LPBK CFG: EXT Bit Value */
#define TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT_MASK                BITS(4,5)                                   /*!< TOP GNRL MCB LPBK CFG: SAMP_CNT Bit Mask */
#define TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT_OFS                 4U                                          /*!< TOP GNRL MCB LPBK CFG: SAMP_CNT Bit Offset */
#define TOP_GNRL_MCB_LPBK_CFG_SAMP_CNT(regval)             (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP GNRL MCB LPBK CFG: SAMP_CNT Bit Value */
#define TOP_GNRL_MCB_LPBK_CFG_CLR                          BIT(8)                                      /*!< Setting this field to 1 causes the loop back status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define TOP_GNRL_MCB_LPBK_CFG_CLR_OFS                      8U                                          /*!< TOP GNRL MCB LPBK CFG: CLR Bit Offset */
#define TOP_GNRL_MCB_LPBK_CFG_CLR_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL MCB LPBK CFG: CLR Bit Value */

 /* ===== TOP GNRL MCB0_LPBK_STATUS Register definition ===== */
#define TOP_GNRL_MCB0_LPBK_STATUS_DONE                         BIT(0)                                      /*!< Loopback done status */
#define TOP_GNRL_MCB0_LPBK_STATUS_ERR                          BIT(1)                                      /*!< Loopback error status */
#define TOP_GNRL_MCB0_LPBK_STATUS_CNT                          BITS(16,31)

 /* ===== TOP GNRL CBT_CFG0 Register definition ===== */
#define TOP_GNRL_CBT_CFG0_PAT_CNT_MASK                 BITS(0,2)                                   /*!< TOP GNRL CBT CFG0: PAT_CNT Bit Mask */
#define TOP_GNRL_CBT_CFG0_PAT_CNT_OFS                  0U                                          /*!< TOP GNRL CBT CFG0: PAT_CNT Bit Offset */
#define TOP_GNRL_CBT_CFG0_PAT_CNT(regval)              (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG0: PAT_CNT Bit Value */
#define TOP_GNRL_CBT_CFG0_CAPT_CNT_MASK                BITS(4,6)                                   /*!< TOP GNRL CBT CFG0: CAPT_CNT Bit Mask */
#define TOP_GNRL_CBT_CFG0_CAPT_CNT_OFS                 4U                                          /*!< TOP GNRL CBT CFG0: CAPT_CNT Bit Offset */
#define TOP_GNRL_CBT_CFG0_CAPT_CNT(regval)             (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< TOP GNRL CBT CFG0: CAPT_CNT Bit Value */
#define TOP_GNRL_CBT_CFG0_CDLY_STEP_MASK               BITS(8,11)                                   /*!< TOP GNRL CBT CFG0: CDLY_STEP Bit Mask */
#define TOP_GNRL_CBT_CFG0_CDLY_STEP_OFS                8U                                          /*!< TOP GNRL CBT CFG0: CDLY_STEP Bit Offset */
#define TOP_GNRL_CBT_CFG0_CDLY_STEP(regval)            (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL CBT CFG0: CDLY_STEP Bit Value */
#define TOP_GNRL_CBT_CFG0_FDLY_STEP_MASK               BITS(12,15)                                   /*!< TOP GNRL CBT CFG0: FDLY_STEP Bit Mask */
#define TOP_GNRL_CBT_CFG0_FDLY_STEP_OFS                12U                                          /*!< TOP GNRL CBT CFG0: FDLY_STEP Bit Offset */
#define TOP_GNRL_CBT_CFG0_FDLY_STEP(regval)            (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< TOP GNRL CBT CFG0: FDLY_STEP Bit Value */
#define TOP_GNRL_CBT_CFG0_UPDT_WAIT_CYC_MASK           BITS(16,18)                                   /*!< TOP GNRL CBT CFG0: UPDT_WAIT_CYC Bit Mask */
#define TOP_GNRL_CBT_CFG0_UPDT_WAIT_CYC_OFS            16U                                          /*!< TOP GNRL CBT CFG0: UPDT_WAIT_CYC Bit Offset */
#define TOP_GNRL_CBT_CFG0_UPDT_WAIT_CYC(regval)        (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CBT CFG0: UPDT_WAIT_CYC Bit Value */
#define TOP_GNRL_CBT_CFG0_BYTE_MODE_MASK               BITS(20,21)                                   /*!< TOP GNRL CBT CFG0: BYTE_MODE Bit Mask */
#define TOP_GNRL_CBT_CFG0_BYTE_MODE_OFS                20U                                          /*!< TOP GNRL CBT CFG0: BYTE_MODE Bit Offset */
#define TOP_GNRL_CBT_CFG0_BYTE_MODE(regval)            (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< TOP GNRL CBT CFG0: BYTE_MODE Bit Value */
#define TOP_GNRL_CBT_CFG0_DBG_MODE                     BIT(28)                                      /*!< 1 - Run training in debug mode 0 - Run training in normal mode */
#define TOP_GNRL_CBT_CFG0_DBG_MODE_OFS                 28U                                          /*!< TOP GNRL CBT CFG0: DBG_MODE Bit Offset */
#define TOP_GNRL_CBT_CFG0_DBG_MODE_VAL(regval)             (BIT(28) & ((uint32_t)(regval) << 28))        /*!< TOP GNRL CBT CFG0: DBG_MODE Bit Value */
#define TOP_GNRL_CBT_CFG0_DBG_CONT                     BIT(29)                                      /*!< 1 - Continue to run training 0 - Pause FSM at analyze state Note: The hardware automatically clears this bit at the next clock cycle. */
#define TOP_GNRL_CBT_CFG0_DBG_CONT_OFS                 29U                                          /*!< TOP GNRL CBT CFG0: DBG_CONT Bit Offset */
#define TOP_GNRL_CBT_CFG0_DBG_CONT_VAL(regval)             (BIT(29) & ((uint32_t)(regval) << 29))        /*!< TOP GNRL CBT CFG0: DBG_CONT Bit Value */
#define TOP_GNRL_CBT_CFG0_CLR                          BIT(30)                                      /*!< Setting this field to 1 causes the training status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define TOP_GNRL_CBT_CFG0_CLR_OFS                      30U                                          /*!< TOP GNRL CBT CFG0: CLR Bit Offset */
#define TOP_GNRL_CBT_CFG0_CLR_VAL(regval)                  (BIT(30) & ((uint32_t)(regval) << 30))        /*!< TOP GNRL CBT CFG0: CLR Bit Value */

 /* ===== TOP GNRL CBT_CFG1 Register definition ===== */
#define TOP_GNRL_CBT_CFG1_CS_START_MASK                BITS(0,10)                                   /*!< TOP GNRL CBT CFG1: CS_START Bit Mask */
#define TOP_GNRL_CBT_CFG1_CS_START_OFS                 0U                                          /*!< TOP GNRL CBT CFG1: CS_START Bit Offset */
#define TOP_GNRL_CBT_CFG1_CS_START(regval)             (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG1: CS_START Bit Value */
#define TOP_GNRL_CBT_CFG1_CS_END_MASK                  BITS(16,26)                                   /*!< TOP GNRL CBT CFG1: CS_END Bit Mask */
#define TOP_GNRL_CBT_CFG1_CS_END_OFS                   16U                                          /*!< TOP GNRL CBT CFG1: CS_END Bit Offset */
#define TOP_GNRL_CBT_CFG1_CS_END(regval)               (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CBT CFG1: CS_END Bit Value */

 /* ===== TOP GNRL CBT_CFG2 Register definition ===== */
#define TOP_GNRL_CBT_CFG2_CA_START_MASK                BITS(0,10)                                   /*!< TOP GNRL CBT CFG2: CA_START Bit Mask */
#define TOP_GNRL_CBT_CFG2_CA_START_OFS                 0U                                          /*!< TOP GNRL CBT CFG2: CA_START Bit Offset */
#define TOP_GNRL_CBT_CFG2_CA_START(regval)             (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG2: CA_START Bit Value */
#define TOP_GNRL_CBT_CFG2_CA_END_MASK                  BITS(16,26)                                   /*!< TOP GNRL CBT CFG2: CA_END Bit Mask */
#define TOP_GNRL_CBT_CFG2_CA_END_OFS                   16U                                          /*!< TOP GNRL CBT CFG2: CA_END Bit Offset */
#define TOP_GNRL_CBT_CFG2_CA_END(regval)               (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CBT CFG2: CA_END Bit Value */

 /* ===== TOP GNRL CBT_CFG3 Register definition ===== */
#define TOP_GNRL_CBT_CFG3_CS_MARGIN_MASK               BITS(0,7)                                   /*!< TOP GNRL CBT CFG3: CS_MARGIN Bit Mask */
#define TOP_GNRL_CBT_CFG3_CS_MARGIN_OFS                0U                                          /*!< TOP GNRL CBT CFG3: CS_MARGIN Bit Offset */
#define TOP_GNRL_CBT_CFG3_CS_MARGIN(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG3: CS_MARGIN Bit Value */
#define TOP_GNRL_CBT_CFG3_CA_MARGIN_MASK               BITS(8,15)                                   /*!< TOP GNRL CBT CFG3: CA_MARGIN Bit Mask */
#define TOP_GNRL_CBT_CFG3_CA_MARGIN_OFS                8U                                          /*!< TOP GNRL CBT CFG3: CA_MARGIN Bit Offset */
#define TOP_GNRL_CBT_CFG3_CA_MARGIN(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL CBT CFG3: CA_MARGIN Bit Value */
#define TOP_GNRL_CBT_CFG3_CS_WIN_SIZ_THR_MASK          BITS(16,23)                                   /*!< TOP GNRL CBT CFG3: CS_WIN_SIZ_THR Bit Mask */
#define TOP_GNRL_CBT_CFG3_CS_WIN_SIZ_THR_OFS           16U                                          /*!< TOP GNRL CBT CFG3: CS_WIN_SIZ_THR Bit Offset */
#define TOP_GNRL_CBT_CFG3_CS_WIN_SIZ_THR(regval)       (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CBT CFG3: CS_WIN_SIZ_THR Bit Value */
#define TOP_GNRL_CBT_CFG3_CA_WIN_SIZ_THR_MASK          BITS(24,31)                                   /*!< TOP GNRL CBT CFG3: CA_WIN_SIZ_THR Bit Mask */
#define TOP_GNRL_CBT_CFG3_CA_WIN_SIZ_THR_OFS           24U                                          /*!< TOP GNRL CBT CFG3: CA_WIN_SIZ_THR Bit Offset */
#define TOP_GNRL_CBT_CFG3_CA_WIN_SIZ_THR(regval)       (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< TOP GNRL CBT CFG3: CA_WIN_SIZ_THR Bit Value */

 /* ===== TOP GNRL CBT_CFG4 Register definition ===== */
#define TOP_GNRL_CBT_CFG4_CA_GRP_DISABLE               BIT(0)                                      /*!< One bit per CA group. For 1 CA group, LPDDR4 legal value is 1, LPDDR3 legal value is 1. For 2 CA group, LPDDR4 legal values are 1/3, LPDDR3 legal values is 1. For 4 CA group, LPDDR4 legal values are 1/3/7, LPDDR3 legal values are 1/3. */
#define TOP_GNRL_CBT_CFG4_CA_GRP_DISABLE_OFS           0U                                          /*!< TOP GNRL CBT CFG4: CA_GRP_DISABLE Bit Offset */
#define TOP_GNRL_CBT_CFG4_CA_GRP_DISABLE_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG4: CA_GRP_DISABLE Bit Value */
#define TOP_GNRL_CBT_CFG4_CS_GRP_DISABLE               BIT(4)                                      /*!< One bit per CS group. All ranks share one cs_grp_disable. For 1 CS group, LPDDR4 legal value is 1, LPDDR3 legal value is 1. For 2 CS group, LPDDR4 legal values are 1/3, LPDDR3 legal values is 1. For 4 CS group, LPDDR4 legal values are 1/3/7, LPDDR3 legal values are 1/3. */
#define TOP_GNRL_CBT_CFG4_CS_GRP_DISABLE_OFS           4U                                          /*!< TOP GNRL CBT CFG4: CS_GRP_DISABLE Bit Offset */
#define TOP_GNRL_CBT_CFG4_CS_GRP_DISABLE_VAL(regval)       (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP GNRL CBT CFG4: CS_GRP_DISABLE Bit Value */
#define TOP_GNRL_CBT_CFG4_TE_JUMP_STEP_MASK            BITS(16,23)                                   /*!< TOP GNRL CBT CFG4: TE_JUMP_STEP Bit Mask */
#define TOP_GNRL_CBT_CFG4_TE_JUMP_STEP_OFS             16U                                          /*!< TOP GNRL CBT CFG4: TE_JUMP_STEP Bit Offset */
#define TOP_GNRL_CBT_CFG4_TE_JUMP_STEP(regval)         (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL CBT CFG4: TE_JUMP_STEP Bit Value */
#define TOP_GNRL_CBT_CFG4_TE_VLD_SIZE_MASK             BITS(24,31)                                   /*!< TOP GNRL CBT CFG4: TE_VLD_SIZE Bit Mask */
#define TOP_GNRL_CBT_CFG4_TE_VLD_SIZE_OFS              24U                                          /*!< TOP GNRL CBT CFG4: TE_VLD_SIZE Bit Offset */
#define TOP_GNRL_CBT_CFG4_TE_VLD_SIZE(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< TOP GNRL CBT CFG4: TE_VLD_SIZE Bit Value */

 /* ===== TOP GNRL CBT_CFG5 Register definition ===== */
#define TOP_GNRL_CBT_CFG5_PAT0_MASK                    BITS(0,19)                                   /*!< TOP GNRL CBT CFG5: PAT0 Bit Mask */
#define TOP_GNRL_CBT_CFG5_PAT0_OFS                     0U                                          /*!< TOP GNRL CBT CFG5: PAT0 Bit Offset */
#define TOP_GNRL_CBT_CFG5_PAT0(regval)                 (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG5: PAT0 Bit Value */

 /* ===== TOP GNRL CBT_CFG6 Register definition ===== */
#define TOP_GNRL_CBT_CFG6_PAT1_MASK                    BITS(0,19)                                   /*!< TOP GNRL CBT CFG6: PAT1 Bit Mask */
#define TOP_GNRL_CBT_CFG6_PAT1_OFS                     0U                                          /*!< TOP GNRL CBT CFG6: PAT1 Bit Offset */
#define TOP_GNRL_CBT_CFG6_PAT1(regval)                 (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG6: PAT1 Bit Value */

 /* ===== TOP GNRL CBT_CFG7 Register definition ===== */
#define TOP_GNRL_CBT_CFG7_PAT2_MASK                    BITS(0,19)                                   /*!< TOP GNRL CBT CFG7: PAT2 Bit Mask */
#define TOP_GNRL_CBT_CFG7_PAT2_OFS                     0U                                          /*!< TOP GNRL CBT CFG7: PAT2 Bit Offset */
#define TOP_GNRL_CBT_CFG7_PAT2(regval)                 (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG7: PAT2 Bit Value */

 /* ===== TOP GNRL CBT_CFG8 Register definition ===== */
#define TOP_GNRL_CBT_CFG8_PAT3_MASK                    BITS(0,19)                                   /*!< TOP GNRL CBT CFG8: PAT3 Bit Mask */
#define TOP_GNRL_CBT_CFG8_PAT3_OFS                     0U                                          /*!< TOP GNRL CBT CFG8: PAT3 Bit Offset */
#define TOP_GNRL_CBT_CFG8_PAT3(regval)                 (BITS(0,19) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL CBT CFG8: PAT3 Bit Value */

 /* ===== TOP GNRL CBT_STATUS Register definition ===== */
#define TOP_GNRL_CBT_STATUS_R0_GRP0_CSLVL_ERR            BIT(0)                                      /*!< cslvl_err status for rank 0, ca group 0 */
#define TOP_GNRL_CBT_STATUS_R0_GRP0_CALVL_ERR            BIT(1)                                      /*!< calvl_err status for rank 0, ca group 0 */
#define TOP_GNRL_CBT_STATUS_R1_GRP0_CSLVL_ERR            BIT(2)                                      /*!< cslvl_err status for rank 1, ca group 0 */
#define TOP_GNRL_CBT_STATUS_R1_GRP0_CALVL_ERR            BIT(3)                                      /*!< calvl_err status for rank 1, ca group 0 */

 /* ===== TOP GNRL MISC_CFG Register definition ===== */
#define TOP_GNRL_MISC_CFG_CS_POLRTY_INV                BIT(0)                                      /*!< If the polarity of dfi_cs_P0/p1 matches the polarity of SDRAM chip select, set this bit to 0. If the polarity of dfi_cs_p0/p1 does not match the polarity of SDRAM chip select, set this bit to 1. */
#define TOP_GNRL_MISC_CFG_CS_POLRTY_INV_OFS            0U                                          /*!< TOP GNRL MISC CFG: CS_POLRTY_INV Bit Offset */
#define TOP_GNRL_MISC_CFG_CS_POLRTY_INV_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL MISC CFG: CS_POLRTY_INV Bit Value */
#define TOP_GNRL_MISC_CFG_DM_POLRTY_INV                BIT(1)                                      /*!< If the polarity of dfi_wrdata_mask_p0/p1 matches the polarity of SDRAM DM/DMI pin, set this bit to 0. If the polarity of dfi_wrdata_mask_p0/p1 does not match the polarity of SDRAM DM/DMI pin, set this bit to 1. */
#define TOP_GNRL_MISC_CFG_DM_POLRTY_INV_OFS            1U                                          /*!< TOP GNRL MISC CFG: DM_POLRTY_INV Bit Offset */
#define TOP_GNRL_MISC_CFG_DM_POLRTY_INV_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL MISC CFG: DM_POLRTY_INV Bit Value */
#define TOP_GNRL_MISC_CFG_DATA_CS_POLRTY_INV           BIT(2)                                      /*!< If dfi_wrdata_cs_p0/p1 and dfi_rddata_cs_0/1 are active high, set this bit to 0. If dfi_wrdata_cs_p0/p1 and dfi_rddata_cs_0/1 are active low, set this bit to 1. */
#define TOP_GNRL_MISC_CFG_DATA_CS_POLRTY_INV_OFS       2U                                          /*!< TOP GNRL MISC CFG: DATA_CS_POLRTY_INV Bit Offset */
#define TOP_GNRL_MISC_CFG_DATA_CS_POLRTY_INV_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP GNRL MISC CFG: DATA_CS_POLRTY_INV Bit Value */
#define TOP_GNRL_MISC_CFG_DS_LS_THR_MASK               BITS(4,7)                                   /*!< TOP GNRL MISC CFG: DS_LS_THR Bit Mask */
#define TOP_GNRL_MISC_CFG_DS_LS_THR_OFS                4U                                          /*!< TOP GNRL MISC CFG: DS_LS_THR Bit Offset */
#define TOP_GNRL_MISC_CFG_DS_LS_THR(regval)            (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TOP GNRL MISC CFG: DS_LS_THR Bit Value */

 /* ===== TOP GNRL ACS4_MSTR_CFG Register definition ===== */
#define TOP_GNRL_ACS4_MSTR_CFG_AC0_MSTR_SEL                 BIT(0)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC0_MSTR_SEL_OFS             0U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC0_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC0_MSTR_SEL_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL ACS4 MSTR CFG: AC0_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC1_MSTR_SEL                 BIT(1)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC1_MSTR_SEL_OFS             1U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC1_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC1_MSTR_SEL_VAL(regval)         (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL ACS4 MSTR CFG: AC1_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC2_MSTR_SEL                 BIT(2)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC2_MSTR_SEL_OFS             2U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC2_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC2_MSTR_SEL_VAL(regval)         (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP GNRL ACS4 MSTR CFG: AC2_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC3_MSTR_SEL                 BIT(3)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC3_MSTR_SEL_OFS             3U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC3_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC3_MSTR_SEL_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP GNRL ACS4 MSTR CFG: AC3_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC4_MSTR_SEL                 BIT(4)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC4_MSTR_SEL_OFS             4U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC4_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC4_MSTR_SEL_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP GNRL ACS4 MSTR CFG: AC4_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC5_MSTR_SEL                 BIT(5)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC5_MSTR_SEL_OFS             5U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC5_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC5_MSTR_SEL_VAL(regval)         (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TOP GNRL ACS4 MSTR CFG: AC5_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC6_MSTR_SEL                 BIT(6)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC6_MSTR_SEL_OFS             6U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC6_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC6_MSTR_SEL_VAL(regval)         (BIT(6) & ((uint32_t)(regval) << 6))        /*!< TOP GNRL ACS4 MSTR CFG: AC6_MSTR_SEL Bit Value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC7_MSTR_SEL                 BIT(7)                                      /*!< Select which DBYTE’s master delay line calculation value */
#define TOP_GNRL_ACS4_MSTR_CFG_AC7_MSTR_SEL_OFS             7U                                          /*!< TOP GNRL ACS4 MSTR CFG: AC7_MSTR_SEL Bit Offset */
#define TOP_GNRL_ACS4_MSTR_CFG_AC7_MSTR_SEL_VAL(regval)         (BIT(7) & ((uint32_t)(regval) << 7))        /*!< TOP GNRL ACS4 MSTR CFG: AC7_MSTR_SEL Bit Value */

 /* ===== TOP GNRL INTR_CFG Register definition ===== */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_EN               BIT(0)                                      /*!< 1 - Assert ddr_dqs_err_int if dqs error occurs. 0 - Do not assert ddr_dqs_err_int if dqs error occurs. */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_EN_OFS           0U                                          /*!< TOP GNRL INTR CFG: DQS_ERR_INT_EN Bit Offset */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_EN_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL INTR CFG: DQS_ERR_INT_EN Bit Value */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_CLR              BIT(1)                                      /*!< Setting this field to 1 causes the ddr_dqs_err_int and INTR_STATUS.dqs_err_int to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_CLR_OFS          1U                                          /*!< TOP GNRL INTR CFG: DQS_ERR_INT_CLR Bit Offset */
#define TOP_GNRL_INTR_CFG_DQS_ERR_INT_CLR_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP GNRL INTR CFG: DQS_ERR_INT_CLR Bit Value */

 /* ===== TOP GNRL INTR_STATUS Register definition ===== */
#define TOP_GNRL_INTR_STATUS_DQS_ERR_INT                  BITS(0,1)

 /* ===== TOP GNRL TOP_F0_TMG Register definition ===== */
#define TOP_GNRL_TOP_F0_TMG_T_CKSRE_MASK                 BITS(0,5)                                   /*!< TOP GNRL TOP F0 TMG: T_CKSRE Bit Mask */
#define TOP_GNRL_TOP_F0_TMG_T_CKSRE_OFS                  0U                                          /*!< TOP GNRL TOP F0 TMG: T_CKSRE Bit Offset */
#define TOP_GNRL_TOP_F0_TMG_T_CKSRE(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL TOP F0 TMG: T_CKSRE Bit Value */
#define TOP_GNRL_TOP_F0_TMG_T_CBT_PAT_CHG_MASK           BITS(8,12)                                   /*!< TOP GNRL TOP F0 TMG: T_CBT_PAT_CHG Bit Mask */
#define TOP_GNRL_TOP_F0_TMG_T_CBT_PAT_CHG_OFS            8U                                          /*!< TOP GNRL TOP F0 TMG: T_CBT_PAT_CHG Bit Offset */
#define TOP_GNRL_TOP_F0_TMG_T_CBT_PAT_CHG(regval)        (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL TOP F0 TMG: T_CBT_PAT_CHG Bit Value */
#define TOP_GNRL_TOP_F0_TMG_CAL_CLK_DIV_SEL_MASK         BITS(16,23)                                   /*!< TOP GNRL TOP F0 TMG: CAL_CLK_DIV_SEL Bit Mask */
#define TOP_GNRL_TOP_F0_TMG_CAL_CLK_DIV_SEL_OFS          16U                                          /*!< TOP GNRL TOP F0 TMG: CAL_CLK_DIV_SEL Bit Offset */
#define TOP_GNRL_TOP_F0_TMG_CAL_CLK_DIV_SEL(regval)      (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL TOP F0 TMG: CAL_CLK_DIV_SEL Bit Value */
#define TOP_GNRL_TOP_F0_TMG_CAL_INTRVL_MASK              BITS(24,28)                                   /*!< TOP GNRL TOP F0 TMG: CAL_INTRVL Bit Mask */
#define TOP_GNRL_TOP_F0_TMG_CAL_INTRVL_OFS               24U                                          /*!< TOP GNRL TOP F0 TMG: CAL_INTRVL Bit Offset */
#define TOP_GNRL_TOP_F0_TMG_CAL_INTRVL(regval)           (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP GNRL TOP F0 TMG: CAL_INTRVL Bit Value */
#define TOP_GNRL_TOP_F0_TMG_PER_RANK_DIS                 BIT(31)                                      /*!< 1 - Always use the timing configuration of rank 0. 0 - Use dfi_wrdata_cs_p0/p1 and dfi_rddata_cs_p0/p1 to select the timing configuration.  */
#define TOP_GNRL_TOP_F0_TMG_PER_RANK_DIS_OFS             31U                                          /*!< TOP GNRL TOP F0 TMG: PER_RANK_DIS Bit Offset */
#define TOP_GNRL_TOP_F0_TMG_PER_RANK_DIS_VAL(regval)         (BIT(31) & ((uint32_t)(regval) << 31))        /*!< TOP GNRL TOP F0 TMG: PER_RANK_DIS Bit Value */

 /* ===== TOP GNRL TOP_F1_TMG Register definition ===== */
#define TOP_GNRL_TOP_F1_TMG_T_CKSRE_MASK                 BITS(0,5)                                   /*!< TOP GNRL TOP F1 TMG: T_CKSRE Bit Mask */
#define TOP_GNRL_TOP_F1_TMG_T_CKSRE_OFS                  0U                                          /*!< TOP GNRL TOP F1 TMG: T_CKSRE Bit Offset */
#define TOP_GNRL_TOP_F1_TMG_T_CKSRE(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP GNRL TOP F1 TMG: T_CKSRE Bit Value */
#define TOP_GNRL_TOP_F1_TMG_T_CBT_PAT_CHG_MASK           BITS(8,12)                                   /*!< TOP GNRL TOP F1 TMG: T_CBT_PAT_CHG Bit Mask */
#define TOP_GNRL_TOP_F1_TMG_T_CBT_PAT_CHG_OFS            8U                                          /*!< TOP GNRL TOP F1 TMG: T_CBT_PAT_CHG Bit Offset */
#define TOP_GNRL_TOP_F1_TMG_T_CBT_PAT_CHG(regval)        (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP GNRL TOP F1 TMG: T_CBT_PAT_CHG Bit Value */
#define TOP_GNRL_TOP_F1_TMG_CAL_CLK_DIV_SEL_MASK         BITS(16,23)                                   /*!< TOP GNRL TOP F1 TMG: CAL_CLK_DIV_SEL Bit Mask */
#define TOP_GNRL_TOP_F1_TMG_CAL_CLK_DIV_SEL_OFS          16U                                          /*!< TOP GNRL TOP F1 TMG: CAL_CLK_DIV_SEL Bit Offset */
#define TOP_GNRL_TOP_F1_TMG_CAL_CLK_DIV_SEL(regval)      (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< TOP GNRL TOP F1 TMG: CAL_CLK_DIV_SEL Bit Value */
#define TOP_GNRL_TOP_F1_TMG_CAL_INTRVL_MASK              BITS(24,28)                                   /*!< TOP GNRL TOP F1 TMG: CAL_INTRVL Bit Mask */
#define TOP_GNRL_TOP_F1_TMG_CAL_INTRVL_OFS               24U                                          /*!< TOP GNRL TOP F1 TMG: CAL_INTRVL Bit Offset */
#define TOP_GNRL_TOP_F1_TMG_CAL_INTRVL(regval)           (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP GNRL TOP F1 TMG: CAL_INTRVL Bit Value */
#define TOP_GNRL_TOP_F1_TMG_PER_RANK_DIS                 BIT(31)                                      /*!< 1 - Always use the timing configuration of rank 0. 0 - Use dfi_wrdata_cs_p0/p1 and dfi_rddata_cs_p0/p1 to select the timing configuration.  */
#define TOP_GNRL_TOP_F1_TMG_PER_RANK_DIS_OFS             31U                                          /*!< TOP GNRL TOP F1 TMG: PER_RANK_DIS Bit Offset */
#define TOP_GNRL_TOP_F1_TMG_PER_RANK_DIS_VAL(regval)         (BIT(31) & ((uint32_t)(regval) << 31))        /*!< TOP GNRL TOP F1 TMG: PER_RANK_DIS Bit Value */

 /* ===== TOP OBS CFG Register definition ===== */
#define TOP_OBS_CFG_MISC_CTRL_OBS_SEL            BIT(0)                                      /*!< N/A */
#define TOP_OBS_CFG_MISC_CTRL_OBS_SEL_OFS        0U                                          /*!< TOP OBS CFG: MISC_CTRL_OBS_SEL Bit Offset */
#define TOP_OBS_CFG_MISC_CTRL_OBS_SEL_VAL(regval)    (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP OBS CFG: MISC_CTRL_OBS_SEL Bit Value */
#define TOP_OBS_CFG_PAD_CAL_OBS_SEL_MASK         BITS(4,5)                                   /*!< TOP OBS CFG: PAD_CAL_OBS_SEL Bit Mask */
#define TOP_OBS_CFG_PAD_CAL_OBS_SEL_OFS          4U                                          /*!< TOP OBS CFG: PAD_CAL_OBS_SEL Bit Offset */
#define TOP_OBS_CFG_PAD_CAL_OBS_SEL(regval)      (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP OBS CFG: PAD_CAL_OBS_SEL Bit Value */
#define TOP_OBS_CFG_CBT_CA_BIT_OBS_SEL_MASK      BITS(8,11)                                   /*!< TOP OBS CFG: CBT_CA_BIT_OBS_SEL Bit Mask */
#define TOP_OBS_CFG_CBT_CA_BIT_OBS_SEL_OFS       8U                                          /*!< TOP OBS CFG: CBT_CA_BIT_OBS_SEL Bit Offset */
#define TOP_OBS_CFG_CBT_CA_BIT_OBS_SEL(regval)   (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< TOP OBS CFG: CBT_CA_BIT_OBS_SEL Bit Value */
#define TOP_OBS_CFG_CBT_MISC_OBS_SEL_MASK        BITS(12,13)                                   /*!< TOP OBS CFG: CBT_MISC_OBS_SEL Bit Mask */
#define TOP_OBS_CFG_CBT_MISC_OBS_SEL_OFS         12U                                          /*!< TOP OBS CFG: CBT_MISC_OBS_SEL Bit Offset */
#define TOP_OBS_CFG_CBT_MISC_OBS_SEL(regval)     (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TOP OBS CFG: CBT_MISC_OBS_SEL Bit Value */

 /* ===== TOP OBS MISC_CTRL_OBS Register definition ===== */
#define TOP_OBS_MISC_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== TOP OBS LP_OBS Register definition ===== */
#define TOP_OBS_LP_OBS_OBS                          BITS(0,31)

 /* ===== TOP OBS PAD_CAL_OBS Register definition ===== */
#define TOP_OBS_PAD_CAL_OBS_OBS                          BITS(0,31)

 /* ===== TOP OBS CBT_MISC_OBS Register definition ===== */
#define TOP_OBS_CBT_MISC_OBS_OBS                          BITS(0,31)

 /* ===== TOP OBS CBT_CA_GRP0_LE_OBS Register definition ===== */
#define TOP_OBS_CBT_CA_GRP0_LE_OBS_LE_DLY                       BITS(0,10)
#define TOP_OBS_CBT_CA_GRP0_LE_OBS_LE_FND                       BIT(11)                                      /*!< N/A */
#define TOP_OBS_CBT_CA_GRP0_LE_OBS_COM_LE_DLY                   BITS(16,26)

 /* ===== TOP OBS CBT_CA_GRP0_TE_OBS Register definition ===== */
#define TOP_OBS_CBT_CA_GRP0_TE_OBS_TE_DLY                       BITS(0,10)
#define TOP_OBS_CBT_CA_GRP0_TE_OBS_TE_FND                       BIT(11)                                      /*!< N/A */
#define TOP_OBS_CBT_CA_GRP0_TE_OBS_COM_TE_DLY                   BITS(16,26)

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG0 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR0_MASK               BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR0_OFS                0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR0(regval)            (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR1_MASK               BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR1_OFS                8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR1(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR1 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR2_MASK               BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR2 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR2_OFS                16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR2 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR2(regval)            (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR2 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR3_MASK               BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR3 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR3_OFS                24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR3 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG0_DFI_ADDR3(regval)            (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG0: DFI_ADDR3 Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG1 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR4_MASK               BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR4 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR4_OFS                0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR4 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR4(regval)            (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR4 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR5_MASK               BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR5 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR5_OFS                8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR5 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR5(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR5 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR6_MASK               BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR6 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR6_OFS                16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR6 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR6(regval)            (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR6 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR7_MASK               BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR7 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR7_OFS                24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR7 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG1_DFI_ADDR7(regval)            (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG1: DFI_ADDR7 Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG2 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR8_MASK               BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR8 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR8_OFS                0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR8 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR8(regval)            (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR8 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR9_MASK               BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR9 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR9_OFS                8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR9 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR9(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR9 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR10_MASK              BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR10 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR10_OFS               16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR10 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR10(regval)           (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR10 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR11_MASK              BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR11 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR11_OFS               24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR11 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG2_DFI_ADDR11(regval)           (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG2: DFI_ADDR11 Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG3 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR12_MASK              BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR12 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR12_OFS               0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR12 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR12(regval)           (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR12 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR13_MASK              BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR13 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR13_OFS               8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR13 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR13(regval)           (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR13 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR14_BG1_MASK          BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR14_BG1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR14_BG1_OFS           16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR14_BG1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR14_BG1(regval)       (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR14_BG1 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR15_17_MASK           BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR15_17 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR15_17_OFS            24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR15_17 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG3_DFI_ADDR15_17(regval)        (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG3: DFI_ADDR15_17 Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG4 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA0_MASK                 BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA0_OFS                  0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA0(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA1_MASK                 BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA1_OFS                  8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA1(regval)              (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA1 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA2_BG0_MASK             BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA2_BG0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA2_BG0_OFS              16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA2_BG0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_BA2_BG0(regval)          (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_BA2_BG0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_PAR_MASK                 BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_PAR Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_PAR_OFS                  24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_PAR Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG4_DFI_PAR(regval)              (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG4: DFI_PAR Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG5 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_RAS_N_MASK               BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_RAS_N Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_RAS_N_OFS                0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_RAS_N Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_RAS_N(regval)            (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_RAS_N Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_CAS_N_MASK               BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_CAS_N Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_CAS_N_OFS                8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_CAS_N Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_CAS_N(regval)            (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_CAS_N Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_WE_N_MASK                BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_WE_N Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_WE_N_OFS                 16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_WE_N Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_WE_N(regval)             (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_WE_N Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_ACT_N_MASK               BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_ACT_N Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_ACT_N_OFS                24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_ACT_N Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG5_DFI_ACT_N(regval)            (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG5: DFI_ACT_N Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG6 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CS0_MASK                 BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CS0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CS0_OFS                  0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CS0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CS0(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CS0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CKE0_MASK                BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CKE0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CKE0_OFS                 8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CKE0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_CKE0(regval)             (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_CKE0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_ODT0_MASK                BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_ODT0 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_ODT0_OFS                 16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_ODT0 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_ODT0(regval)             (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_ODT0 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_RESET_N_MASK             BITS(24,28)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_RESET_N Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_RESET_N_OFS              24U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_RESET_N Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG6_DFI_RESET_N(regval)          (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP D34 AC SWAP CFG6: DFI_RESET_N Bit Value */

 /* ===== TOP PAD SWAP D34_AC_SWAP_CFG7 Register definition ===== */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CS1_MASK                 BITS(0,4)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CS1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CS1_OFS                  0U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CS1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CS1(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CS1 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CKE1_MASK                BITS(8,12)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CKE1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CKE1_OFS                 8U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CKE1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_CKE1(regval)             (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_CKE1 Bit Value */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_ODT1_MASK                BITS(16,20)                                   /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_ODT1 Bit Mask */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_ODT1_OFS                 16U                                          /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_ODT1 Bit Offset */
#define TOP_PAD_SWAP_D34_AC_SWAP_CFG7_DFI_ODT1(regval)             (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP D34 AC SWAP CFG7: DFI_ODT1 Bit Value */

 /* ===== TOP PAD SWAP LP34_AC_SWAP_CFG0 Register definition ===== */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR0_MASK       BITS(0,4)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR0 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR0_OFS        0U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR0 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR0(regval)    (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR0 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR1_MASK       BITS(8,12)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR1 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR1_OFS        8U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR1 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR1(regval)    (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR1 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR2_MASK       BITS(16,20)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR2 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR2_OFS        16U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR2 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR2(regval)    (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR2 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR3_MASK       BITS(24,28)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR3 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR3_OFS        24U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR3 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG0_CA_GRP0_DFI_ADDR3(regval)    (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP LP34 AC SWAP CFG0: CA_GRP0_DFI_ADDR3 Bit Value */

 /* ===== TOP PAD SWAP LP34_AC_SWAP_CFG1 Register definition ===== */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR4_MASK       BITS(0,4)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR4 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR4_OFS        0U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR4 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR4(regval)    (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR4 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR5_MASK       BITS(8,12)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR5 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR5_OFS        8U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR5 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_CA_GRP0_DFI_ADDR5(regval)    (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP LP34 AC SWAP CFG1: CA_GRP0_DFI_ADDR5 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_DFI_RESET_N_MASK             BITS(16,20)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG1: DFI_RESET_N Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_DFI_RESET_N_OFS              16U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG1: DFI_RESET_N Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG1_DFI_RESET_N(regval)          (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP LP34 AC SWAP CFG1: DFI_RESET_N Bit Value */

 /* ===== TOP PAD SWAP LP34_AC_SWAP_CFG2 Register definition ===== */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR0_MASK       BITS(0,4)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR0 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR0_OFS        0U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR0 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR0(regval)    (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR0 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR1_MASK       BITS(8,12)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR1 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR1_OFS        8U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR1 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR1(regval)    (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR1 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR2_MASK       BITS(16,20)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR2 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR2_OFS        16U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR2 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR2(regval)    (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR2 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR3_MASK       BITS(24,28)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR3 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR3_OFS        24U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR3 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG2_CA_GRP1_DFI_ADDR3(regval)    (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP LP34 AC SWAP CFG2: CA_GRP1_DFI_ADDR3 Bit Value */

 /* ===== TOP PAD SWAP LP34_AC_SWAP_CFG3 Register definition ===== */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR4_MASK       BITS(0,4)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR4 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR4_OFS        0U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR4 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR4(regval)    (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR4 Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR5_MASK       BITS(8,12)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR5 Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR5_OFS        8U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR5 Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG3_CA_GRP1_DFI_ADDR5(regval)    (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP LP34 AC SWAP CFG3: CA_GRP1_DFI_ADDR5 Bit Value */

 /* ===== TOP PAD SWAP LP34_AC_SWAP_CFG4 Register definition ===== */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CS_MASK          BITS(0,4)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CS Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CS_OFS           0U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CS Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CS(regval)       (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CS Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CKE_MASK         BITS(8,12)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CKE Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CKE_OFS          8U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CKE Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R0_GRP0_DFI_CKE(regval)      (BITS(8,12) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R0_GRP0_DFI_CKE Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CS_MASK          BITS(16,20)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CS Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CS_OFS           16U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CS Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CS(regval)       (BITS(16,20) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CS Bit Value */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CKE_MASK         BITS(24,28)                                   /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CKE Bit Mask */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CKE_OFS          24U                                          /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CKE Bit Offset */
#define TOP_PAD_SWAP_LP34_AC_SWAP_CFG4_R1_GRP0_DFI_CKE(regval)      (BITS(24,28) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP LP34 AC SWAP CFG4: R1_GRP0_DFI_CKE Bit Value */

 /* ===== TOP PAD SWAP DB0_SWAP_CFG0 Register definition ===== */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ0_MASK                     BITS(0,3)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ0 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ0_OFS                      0U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ0 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ0(regval)                  (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ0 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ1_MASK                     BITS(4,7)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ1 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ1_OFS                      4U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ1 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ1(regval)                  (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ1 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ2_MASK                     BITS(8,11)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ2 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ2_OFS                      8U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ2 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ2(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ2 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ3_MASK                     BITS(12,15)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ3 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ3_OFS                      12U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ3 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ3(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ3 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ4_MASK                     BITS(16,19)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ4 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ4_OFS                      16U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ4 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ4(regval)                  (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ4 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ5_MASK                     BITS(20,23)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ5 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ5_OFS                      20U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ5 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ5(regval)                  (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ5 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ6_MASK                     BITS(24,27)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ6 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ6_OFS                      24U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ6 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ6(regval)                  (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ6 Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ7_MASK                     BITS(28,31)                                   /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ7 Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ7_OFS                      28U                                          /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ7 Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG0_DQ7(regval)                  (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< TOP PAD SWAP DB0 SWAP CFG0: DQ7 Bit Value */

 /* ===== TOP PAD SWAP DB0_SWAP_CFG1 Register definition ===== */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DM_DBI_MASK                  BITS(0,3)                                   /*!< TOP PAD SWAP DB0 SWAP CFG1: DM_DBI Bit Mask */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DM_DBI_OFS                   0U                                          /*!< TOP PAD SWAP DB0 SWAP CFG1: DM_DBI Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DM_DBI(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP DB0 SWAP CFG1: DM_DBI Bit Value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DBYTE                        BIT(4)                                      /*!< Indicates the target DBYTE that the given DFI data bus are mapped to. Legal range: 0~1. The DFI data bus includes below signals: dfi_wrdata_P0/p1[0+:8], dfi_wrdata_P0/p1[16+:8], dfi_wrdata_mask_p0/p1, dfi_rddata_w0/w1[0+:8], dfi_rddata_w0/w1[16+:8], dfi_rddata_dbi_w0/w1 Note: All these DB*_SWAP_CFG1.dbyte must be unique value */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DBYTE_OFS                    4U                                          /*!< TOP PAD SWAP DB0 SWAP CFG1: DBYTE Bit Offset */
#define TOP_PAD_SWAP_DB0_SWAP_CFG1_DBYTE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP PAD SWAP DB0 SWAP CFG1: DBYTE Bit Value */

 /* ===== TOP PAD SWAP DB1_SWAP_CFG0 Register definition ===== */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ0_MASK                     BITS(0,3)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ0 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ0_OFS                      0U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ0 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ0(regval)                  (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ0 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ1_MASK                     BITS(4,7)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ1 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ1_OFS                      4U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ1 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ1(regval)                  (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ1 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ2_MASK                     BITS(8,11)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ2 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ2_OFS                      8U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ2 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ2(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ2 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ3_MASK                     BITS(12,15)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ3 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ3_OFS                      12U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ3 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ3(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ3 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ4_MASK                     BITS(16,19)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ4 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ4_OFS                      16U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ4 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ4(regval)                  (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ4 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ5_MASK                     BITS(20,23)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ5 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ5_OFS                      20U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ5 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ5(regval)                  (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ5 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ6_MASK                     BITS(24,27)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ6 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ6_OFS                      24U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ6 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ6(regval)                  (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ6 Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ7_MASK                     BITS(28,31)                                   /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ7 Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ7_OFS                      28U                                          /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ7 Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG0_DQ7(regval)                  (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< TOP PAD SWAP DB1 SWAP CFG0: DQ7 Bit Value */

 /* ===== TOP PAD SWAP DB1_SWAP_CFG1 Register definition ===== */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DM_DBI_MASK                  BITS(0,3)                                   /*!< TOP PAD SWAP DB1 SWAP CFG1: DM_DBI Bit Mask */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DM_DBI_OFS                   0U                                          /*!< TOP PAD SWAP DB1 SWAP CFG1: DM_DBI Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DM_DBI(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< TOP PAD SWAP DB1 SWAP CFG1: DM_DBI Bit Value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DBYTE                        BIT(4)                                      /*!< Indicates the target DBYTE that the given DFI data bus are mapped to. Legal range: 0~1. The DFI data bus includes below signals: dfi_wrdata_P0/p1[8+:8], dfi_wrdata_P0/p1[24+:8], dfi_wrdata_mask_p0/p1, dfi_rddata_w0/w1[8+:8], dfi_rddata_w0/w1[24+:8], dfi_rddata_dbi_w0/w1 Note: All these DB*_SWAP_CFG1.dbyte must be unique value */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DBYTE_OFS                    4U                                          /*!< TOP PAD SWAP DB1 SWAP CFG1: DBYTE Bit Offset */
#define TOP_PAD_SWAP_DB1_SWAP_CFG1_DBYTE_VAL(regval)                (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP PAD SWAP DB1 SWAP CFG1: DBYTE Bit Value */

 /* ===== TOP PAD FUNC SLEW_CFG Register definition ===== */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_P_MASK           BITS(0,2)                                   /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_P Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_P_OFS            0U                                          /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_P Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_P(regval)        (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_P Bit Value */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_N_MASK           BITS(4,6)                                   /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_N Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_N_OFS            4U                                          /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_N Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_AC_PAD_SLEW_N(regval)        (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< TOP PAD FUNC SLEW CFG: AC_PAD_SLEW_N Bit Value */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_P_MASK           BITS(8,10)                                   /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_P Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_P_OFS            8U                                          /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_P Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_P(regval)        (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_P Bit Value */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_N_MASK           BITS(12,14)                                   /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_N Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_N_OFS            12U                                          /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_N Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_DB_PAD_SLEW_N(regval)        (BITS(12,14) & ((uint32_t)(regval) << 12))        /*!< TOP PAD FUNC SLEW CFG: DB_PAD_SLEW_N Bit Value */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_P_MASK          BITS(16,18)                                   /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_P Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_P_OFS           16U                                          /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_P Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_P(regval)       (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_P Bit Value */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_N_MASK          BITS(20,22)                                   /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_N Bit Mask */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_N_OFS           20U                                          /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_N Bit Offset */
#define TOP_PAD_FUNC_SLEW_CFG_CLK_PAD_SLEW_N(regval)       (BITS(20,22) & ((uint32_t)(regval) << 20))        /*!< TOP PAD FUNC SLEW CFG: CLK_PAD_SLEW_N Bit Value */

 /* ===== TOP PAD FUNC RX_CAL_CFG Register definition ===== */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_UP_MASK              BITS(0,5)                                   /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_UP Bit Mask */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_UP_OFS               0U                                          /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_UP Bit Offset */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_UP(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_UP Bit Value */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_DOWN_MASK            BITS(8,13)                                   /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_DOWN Bit Mask */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_DOWN_OFS             8U                                          /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_DOWN Bit Offset */
#define TOP_PAD_FUNC_RX_CAL_CFG_AC_CODE_DOWN(regval)         (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< TOP PAD FUNC RX CAL CFG: AC_CODE_DOWN Bit Value */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_UP_MASK             BITS(16,21)                                   /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_UP Bit Mask */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_UP_OFS              16U                                          /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_UP Bit Offset */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_UP(regval)          (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_UP Bit Value */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_DOWN_MASK           BITS(24,29)                                   /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_DOWN Bit Mask */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_DOWN_OFS            24U                                          /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_DOWN Bit Offset */
#define TOP_PAD_FUNC_RX_CAL_CFG_CLK_CODE_DOWN(regval)        (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< TOP PAD FUNC RX CAL CFG: CLK_CODE_DOWN Bit Value */

 /* ===== TOP PAD FUNC TSEL_CFG Register definition ===== */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL                     BIT(0)                                      /*!< TSEL for the CLK PADs. */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_OFS                 0U                                          /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL Bit Offset */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL Bit Value */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_P_MASK              BITS(4,7)                                   /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_P Bit Mask */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_P_OFS               4U                                          /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_P Bit Offset */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_P(regval)           (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_P Bit Value */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_N_MASK              BITS(8,11)                                   /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_N Bit Mask */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_N_OFS               8U                                          /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_N Bit Offset */
#define TOP_PAD_FUNC_TSEL_CFG_CLK_TSEL_N(regval)           (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< TOP PAD FUNC TSEL CFG: CLK_TSEL_N Bit Value */

 /* ===== TOP PAD FUNC MISC_PAD_CFG Register definition ===== */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREF_GEN_EN               BIT(7)                                      /*!< EN_LV for all the vref_gen for all the ACS4 PADs and CLK PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREF_GEN_EN_OFS           7U                                          /*!< TOP PAD FUNC MISC PAD CFG: AC_VREF_GEN_EN Bit Offset */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREF_GEN_EN_VAL(regval)       (BIT(7) & ((uint32_t)(regval) << 7))        /*!< TOP PAD FUNC MISC PAD CFG: AC_VREF_GEN_EN Bit Value */
#define TOP_PAD_FUNC_MISC_PAD_CFG_DB_VREF_GEN_EN               BIT(8)                                      /*!< EN_LV for all the vref_gen for all the DBYTE PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_MISC_PAD_CFG_DB_VREF_GEN_EN_OFS           8U                                          /*!< TOP PAD FUNC MISC PAD CFG: DB_VREF_GEN_EN Bit Offset */
#define TOP_PAD_FUNC_MISC_PAD_CFG_DB_VREF_GEN_EN_VAL(regval)       (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TOP PAD FUNC MISC PAD CFG: DB_VREF_GEN_EN Bit Value */
#define TOP_PAD_FUNC_MISC_PAD_CFG_ATB_EN                       BIT(9)                                      /*!< EN for the DDR_ANA_TEST PAD. */
#define TOP_PAD_FUNC_MISC_PAD_CFG_ATB_EN_OFS                   9U                                          /*!< TOP PAD FUNC MISC PAD CFG: ATB_EN Bit Offset */
#define TOP_PAD_FUNC_MISC_PAD_CFG_ATB_EN_VAL(regval)               (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TOP PAD FUNC MISC PAD CFG: ATB_EN Bit Value */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREFSEL_MASK              BITS(12,19)                                   /*!< TOP PAD FUNC MISC PAD CFG: AC_VREFSEL Bit Mask */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREFSEL_OFS               12U                                          /*!< TOP PAD FUNC MISC PAD CFG: AC_VREFSEL Bit Offset */
#define TOP_PAD_FUNC_MISC_PAD_CFG_AC_VREFSEL(regval)           (BITS(12,19) & ((uint32_t)(regval) << 12))        /*!< TOP PAD FUNC MISC PAD CFG: AC_VREFSEL Bit Value */

 /* ===== TOP PAD FUNC AC_PD_CFG0 Register definition ===== */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA0_PD                       BIT(0)                                      /*!< PD for the ca0_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA0_PD_OFS                   0U                                          /*!< TOP PAD FUNC AC PD CFG0: CA0_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA0_PD_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC AC PD CFG0: CA0_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA1_PD                       BIT(1)                                      /*!< PD for the ca1_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA1_PD_OFS                   1U                                          /*!< TOP PAD FUNC AC PD CFG0: CA1_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA1_PD_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP PAD FUNC AC PD CFG0: CA1_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA2_PD                       BIT(2)                                      /*!< PD for the ca2_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA2_PD_OFS                   2U                                          /*!< TOP PAD FUNC AC PD CFG0: CA2_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA2_PD_VAL(regval)               (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP PAD FUNC AC PD CFG0: CA2_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA3_PD                       BIT(3)                                      /*!< PD for the ca3_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA3_PD_OFS                   3U                                          /*!< TOP PAD FUNC AC PD CFG0: CA3_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA3_PD_VAL(regval)               (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP PAD FUNC AC PD CFG0: CA3_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA4_PD                       BIT(4)                                      /*!< PD for the ca4_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA4_PD_OFS                   4U                                          /*!< TOP PAD FUNC AC PD CFG0: CA4_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA4_PD_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP PAD FUNC AC PD CFG0: CA4_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA5_PD                       BIT(5)                                      /*!< PD for the ca5_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA5_PD_OFS                   5U                                          /*!< TOP PAD FUNC AC PD CFG0: CA5_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA5_PD_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TOP PAD FUNC AC PD CFG0: CA5_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA6_PD                       BIT(6)                                      /*!< PD for the ca6_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA6_PD_OFS                   6U                                          /*!< TOP PAD FUNC AC PD CFG0: CA6_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA6_PD_VAL(regval)               (BIT(6) & ((uint32_t)(regval) << 6))        /*!< TOP PAD FUNC AC PD CFG0: CA6_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA7_PD                       BIT(7)                                      /*!< PD for the ca7_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA7_PD_OFS                   7U                                          /*!< TOP PAD FUNC AC PD CFG0: CA7_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA7_PD_VAL(regval)               (BIT(7) & ((uint32_t)(regval) << 7))        /*!< TOP PAD FUNC AC PD CFG0: CA7_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA8_PD                       BIT(8)                                      /*!< PD for the ca8_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA8_PD_OFS                   8U                                          /*!< TOP PAD FUNC AC PD CFG0: CA8_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA8_PD_VAL(regval)               (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TOP PAD FUNC AC PD CFG0: CA8_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA9_PD                       BIT(9)                                      /*!< PD for the ca9_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA9_PD_OFS                   9U                                          /*!< TOP PAD FUNC AC PD CFG0: CA9_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA9_PD_VAL(regval)               (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TOP PAD FUNC AC PD CFG0: CA9_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA10_PD                      BIT(10)                                      /*!< PD for the ca10_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA10_PD_OFS                  10U                                          /*!< TOP PAD FUNC AC PD CFG0: CA10_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA10_PD_VAL(regval)              (BIT(10) & ((uint32_t)(regval) << 10))        /*!< TOP PAD FUNC AC PD CFG0: CA10_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA11_PD                      BIT(11)                                      /*!< PD for the ca11_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA11_PD_OFS                  11U                                          /*!< TOP PAD FUNC AC PD CFG0: CA11_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA11_PD_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< TOP PAD FUNC AC PD CFG0: CA11_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA12_PD                      BIT(12)                                      /*!< PD for the ca12_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA12_PD_OFS                  12U                                          /*!< TOP PAD FUNC AC PD CFG0: CA12_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA12_PD_VAL(regval)              (BIT(12) & ((uint32_t)(regval) << 12))        /*!< TOP PAD FUNC AC PD CFG0: CA12_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA13_PD                      BIT(13)                                      /*!< PD for the ca13_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA13_PD_OFS                  13U                                          /*!< TOP PAD FUNC AC PD CFG0: CA13_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA13_PD_VAL(regval)              (BIT(13) & ((uint32_t)(regval) << 13))        /*!< TOP PAD FUNC AC PD CFG0: CA13_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA14_PD                      BIT(14)                                      /*!< PD for the ca14_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA14_PD_OFS                  14U                                          /*!< TOP PAD FUNC AC PD CFG0: CA14_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA14_PD_VAL(regval)              (BIT(14) & ((uint32_t)(regval) << 14))        /*!< TOP PAD FUNC AC PD CFG0: CA14_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA15_PD                      BIT(15)                                      /*!< PD for the ca15_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA15_PD_OFS                  15U                                          /*!< TOP PAD FUNC AC PD CFG0: CA15_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA15_PD_VAL(regval)              (BIT(15) & ((uint32_t)(regval) << 15))        /*!< TOP PAD FUNC AC PD CFG0: CA15_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA16_PD                      BIT(16)                                      /*!< PD for the ca16_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA16_PD_OFS                  16U                                          /*!< TOP PAD FUNC AC PD CFG0: CA16_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA16_PD_VAL(regval)              (BIT(16) & ((uint32_t)(regval) << 16))        /*!< TOP PAD FUNC AC PD CFG0: CA16_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA17_PD                      BIT(17)                                      /*!< PD for the ca17_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA17_PD_OFS                  17U                                          /*!< TOP PAD FUNC AC PD CFG0: CA17_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA17_PD_VAL(regval)              (BIT(17) & ((uint32_t)(regval) << 17))        /*!< TOP PAD FUNC AC PD CFG0: CA17_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA18_PD                      BIT(18)                                      /*!< PD for the ca18_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA18_PD_OFS                  18U                                          /*!< TOP PAD FUNC AC PD CFG0: CA18_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA18_PD_VAL(regval)              (BIT(18) & ((uint32_t)(regval) << 18))        /*!< TOP PAD FUNC AC PD CFG0: CA18_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA19_PD                      BIT(19)                                      /*!< PD for the ca19_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA19_PD_OFS                  19U                                          /*!< TOP PAD FUNC AC PD CFG0: CA19_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA19_PD_VAL(regval)              (BIT(19) & ((uint32_t)(regval) << 19))        /*!< TOP PAD FUNC AC PD CFG0: CA19_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA20_PD                      BIT(20)                                      /*!< PD for the ca20_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA20_PD_OFS                  20U                                          /*!< TOP PAD FUNC AC PD CFG0: CA20_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA20_PD_VAL(regval)              (BIT(20) & ((uint32_t)(regval) << 20))        /*!< TOP PAD FUNC AC PD CFG0: CA20_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA21_PD                      BIT(21)                                      /*!< PD for the ca21_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA21_PD_OFS                  21U                                          /*!< TOP PAD FUNC AC PD CFG0: CA21_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA21_PD_VAL(regval)              (BIT(21) & ((uint32_t)(regval) << 21))        /*!< TOP PAD FUNC AC PD CFG0: CA21_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA22_PD                      BIT(22)                                      /*!< PD for the ca22_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA22_PD_OFS                  22U                                          /*!< TOP PAD FUNC AC PD CFG0: CA22_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA22_PD_VAL(regval)              (BIT(22) & ((uint32_t)(regval) << 22))        /*!< TOP PAD FUNC AC PD CFG0: CA22_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA23_PD                      BIT(23)                                      /*!< PD for the ca23_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA23_PD_OFS                  23U                                          /*!< TOP PAD FUNC AC PD CFG0: CA23_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA23_PD_VAL(regval)              (BIT(23) & ((uint32_t)(regval) << 23))        /*!< TOP PAD FUNC AC PD CFG0: CA23_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA24_PD                      BIT(24)                                      /*!< PD for the ca24_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA24_PD_OFS                  24U                                          /*!< TOP PAD FUNC AC PD CFG0: CA24_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA24_PD_VAL(regval)              (BIT(24) & ((uint32_t)(regval) << 24))        /*!< TOP PAD FUNC AC PD CFG0: CA24_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA25_PD                      BIT(25)                                      /*!< PD for the ca25_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA25_PD_OFS                  25U                                          /*!< TOP PAD FUNC AC PD CFG0: CA25_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA25_PD_VAL(regval)              (BIT(25) & ((uint32_t)(regval) << 25))        /*!< TOP PAD FUNC AC PD CFG0: CA25_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA26_PD                      BIT(26)                                      /*!< PD for the ca26_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA26_PD_OFS                  26U                                          /*!< TOP PAD FUNC AC PD CFG0: CA26_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA26_PD_VAL(regval)              (BIT(26) & ((uint32_t)(regval) << 26))        /*!< TOP PAD FUNC AC PD CFG0: CA26_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA27_PD                      BIT(27)                                      /*!< PD for the ca27_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA27_PD_OFS                  27U                                          /*!< TOP PAD FUNC AC PD CFG0: CA27_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA27_PD_VAL(regval)              (BIT(27) & ((uint32_t)(regval) << 27))        /*!< TOP PAD FUNC AC PD CFG0: CA27_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA28_PD                      BIT(28)                                      /*!< PD for the ca28_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA28_PD_OFS                  28U                                          /*!< TOP PAD FUNC AC PD CFG0: CA28_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA28_PD_VAL(regval)              (BIT(28) & ((uint32_t)(regval) << 28))        /*!< TOP PAD FUNC AC PD CFG0: CA28_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA29_PD                      BIT(29)                                      /*!< PD for the ca29_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA29_PD_OFS                  29U                                          /*!< TOP PAD FUNC AC PD CFG0: CA29_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA29_PD_VAL(regval)              (BIT(29) & ((uint32_t)(regval) << 29))        /*!< TOP PAD FUNC AC PD CFG0: CA29_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA30_PD                      BIT(30)                                      /*!< PD for the ca30_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA30_PD_OFS                  30U                                          /*!< TOP PAD FUNC AC PD CFG0: CA30_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA30_PD_VAL(regval)              (BIT(30) & ((uint32_t)(regval) << 30))        /*!< TOP PAD FUNC AC PD CFG0: CA30_PD Bit Value */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA31_PD                      BIT(31)                                      /*!< PD for the ca31_pad. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA31_PD_OFS                  31U                                          /*!< TOP PAD FUNC AC PD CFG0: CA31_PD Bit Offset */
#define TOP_PAD_FUNC_AC_PD_CFG0_CA31_PD_VAL(regval)              (BIT(31) & ((uint32_t)(regval) << 31))        /*!< TOP PAD FUNC AC PD CFG0: CA31_PD Bit Value */

 /* ===== TOP PAD FUNC MISC_PD_CFG Register definition ===== */
#define TOP_PAD_FUNC_MISC_PD_CFG_CLK0_PD                      BIT(0)                                      /*!< PD for the CLK PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_MISC_PD_CFG_CLK0_PD_OFS                  0U                                          /*!< TOP PAD FUNC MISC PD CFG: CLK0_PD Bit Offset */
#define TOP_PAD_FUNC_MISC_PD_CFG_CLK0_PD_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC MISC PD CFG: CLK0_PD Bit Value */

 /* ===== TOP PAD FUNC DB_PD_CFG Register definition ===== */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_LNIB_PD                  BIT(0)                                      /*!< PD for the dqs/dqs_dm/dq PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_LNIB_PD_OFS              0U                                          /*!< TOP PAD FUNC DB PD CFG: DB0_LNIB_PD Bit Offset */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_LNIB_PD_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD FUNC DB PD CFG: DB0_LNIB_PD Bit Value */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_HNIB_PD                  BIT(1)                                      /*!< PD for the dqs/dqs_dm/dq PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_HNIB_PD_OFS              1U                                          /*!< TOP PAD FUNC DB PD CFG: DB0_HNIB_PD Bit Offset */
#define TOP_PAD_FUNC_DB_PD_CFG_DB0_HNIB_PD_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP PAD FUNC DB PD CFG: DB0_HNIB_PD Bit Value */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_LNIB_PD                  BIT(2)                                      /*!< PD for the dqs/dqs_dm/dq PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_LNIB_PD_OFS              2U                                          /*!< TOP PAD FUNC DB PD CFG: DB1_LNIB_PD Bit Offset */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_LNIB_PD_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP PAD FUNC DB PD CFG: DB1_LNIB_PD Bit Value */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_HNIB_PD                  BIT(3)                                      /*!< PD for the dqs/dqs_dm/dq PADs. Note: See details in the IO spec. */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_HNIB_PD_OFS              3U                                          /*!< TOP PAD FUNC DB PD CFG: DB1_HNIB_PD Bit Offset */
#define TOP_PAD_FUNC_DB_PD_CFG_DB1_HNIB_PD_VAL(regval)          (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP PAD FUNC DB PD CFG: DB1_HNIB_PD Bit Value */

 /* ===== TOP PAD ATB AC_ATB_CFG0 Register definition ===== */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA0_ATB_SEL_MASK             BITS(0,1)                                   /*!< TOP PAD ATB AC ATB CFG0: CA0_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA0_ATB_SEL_OFS              0U                                          /*!< TOP PAD ATB AC ATB CFG0: CA0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA0_ATB_SEL(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB AC ATB CFG0: CA0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA1_ATB_SEL_MASK             BITS(2,3)                                   /*!< TOP PAD ATB AC ATB CFG0: CA1_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA1_ATB_SEL_OFS              2U                                          /*!< TOP PAD ATB AC ATB CFG0: CA1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA1_ATB_SEL(regval)          (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB AC ATB CFG0: CA1_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA2_ATB_SEL_MASK             BITS(4,5)                                   /*!< TOP PAD ATB AC ATB CFG0: CA2_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA2_ATB_SEL_OFS              4U                                          /*!< TOP PAD ATB AC ATB CFG0: CA2_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA2_ATB_SEL(regval)          (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB AC ATB CFG0: CA2_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA3_ATB_SEL_MASK             BITS(6,7)                                   /*!< TOP PAD ATB AC ATB CFG0: CA3_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA3_ATB_SEL_OFS              6U                                          /*!< TOP PAD ATB AC ATB CFG0: CA3_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA3_ATB_SEL(regval)          (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< TOP PAD ATB AC ATB CFG0: CA3_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA4_ATB_SEL_MASK             BITS(8,9)                                   /*!< TOP PAD ATB AC ATB CFG0: CA4_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA4_ATB_SEL_OFS              8U                                          /*!< TOP PAD ATB AC ATB CFG0: CA4_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA4_ATB_SEL(regval)          (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< TOP PAD ATB AC ATB CFG0: CA4_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA5_ATB_SEL_MASK             BITS(10,11)                                   /*!< TOP PAD ATB AC ATB CFG0: CA5_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA5_ATB_SEL_OFS              10U                                          /*!< TOP PAD ATB AC ATB CFG0: CA5_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA5_ATB_SEL(regval)          (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< TOP PAD ATB AC ATB CFG0: CA5_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA6_ATB_SEL_MASK             BITS(12,13)                                   /*!< TOP PAD ATB AC ATB CFG0: CA6_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA6_ATB_SEL_OFS              12U                                          /*!< TOP PAD ATB AC ATB CFG0: CA6_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA6_ATB_SEL(regval)          (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TOP PAD ATB AC ATB CFG0: CA6_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA7_ATB_SEL_MASK             BITS(14,15)                                   /*!< TOP PAD ATB AC ATB CFG0: CA7_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA7_ATB_SEL_OFS              14U                                          /*!< TOP PAD ATB AC ATB CFG0: CA7_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA7_ATB_SEL(regval)          (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< TOP PAD ATB AC ATB CFG0: CA7_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA8_ATB_SEL_MASK             BITS(16,17)                                   /*!< TOP PAD ATB AC ATB CFG0: CA8_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA8_ATB_SEL_OFS              16U                                          /*!< TOP PAD ATB AC ATB CFG0: CA8_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA8_ATB_SEL(regval)          (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< TOP PAD ATB AC ATB CFG0: CA8_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA9_ATB_SEL_MASK             BITS(18,19)                                   /*!< TOP PAD ATB AC ATB CFG0: CA9_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA9_ATB_SEL_OFS              18U                                          /*!< TOP PAD ATB AC ATB CFG0: CA9_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA9_ATB_SEL(regval)          (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< TOP PAD ATB AC ATB CFG0: CA9_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA10_ATB_SEL_MASK            BITS(20,21)                                   /*!< TOP PAD ATB AC ATB CFG0: CA10_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA10_ATB_SEL_OFS             20U                                          /*!< TOP PAD ATB AC ATB CFG0: CA10_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA10_ATB_SEL(regval)         (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< TOP PAD ATB AC ATB CFG0: CA10_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA11_ATB_SEL_MASK            BITS(22,23)                                   /*!< TOP PAD ATB AC ATB CFG0: CA11_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA11_ATB_SEL_OFS             22U                                          /*!< TOP PAD ATB AC ATB CFG0: CA11_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA11_ATB_SEL(regval)         (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< TOP PAD ATB AC ATB CFG0: CA11_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA12_ATB_SEL_MASK            BITS(24,25)                                   /*!< TOP PAD ATB AC ATB CFG0: CA12_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA12_ATB_SEL_OFS             24U                                          /*!< TOP PAD ATB AC ATB CFG0: CA12_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA12_ATB_SEL(regval)         (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< TOP PAD ATB AC ATB CFG0: CA12_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA13_ATB_SEL_MASK            BITS(26,27)                                   /*!< TOP PAD ATB AC ATB CFG0: CA13_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA13_ATB_SEL_OFS             26U                                          /*!< TOP PAD ATB AC ATB CFG0: CA13_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA13_ATB_SEL(regval)         (BITS(26,27) & ((uint32_t)(regval) << 26))        /*!< TOP PAD ATB AC ATB CFG0: CA13_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA14_ATB_SEL_MASK            BITS(28,29)                                   /*!< TOP PAD ATB AC ATB CFG0: CA14_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA14_ATB_SEL_OFS             28U                                          /*!< TOP PAD ATB AC ATB CFG0: CA14_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA14_ATB_SEL(regval)         (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< TOP PAD ATB AC ATB CFG0: CA14_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA15_ATB_SEL_MASK            BITS(30,31)                                   /*!< TOP PAD ATB AC ATB CFG0: CA15_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA15_ATB_SEL_OFS             30U                                          /*!< TOP PAD ATB AC ATB CFG0: CA15_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG0_CA15_ATB_SEL(regval)         (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< TOP PAD ATB AC ATB CFG0: CA15_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB AC_ATB_CFG1 Register definition ===== */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA16_ATB_SEL_MASK            BITS(0,1)                                   /*!< TOP PAD ATB AC ATB CFG1: CA16_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA16_ATB_SEL_OFS             0U                                          /*!< TOP PAD ATB AC ATB CFG1: CA16_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA16_ATB_SEL(regval)         (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB AC ATB CFG1: CA16_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA17_ATB_SEL_MASK            BITS(2,3)                                   /*!< TOP PAD ATB AC ATB CFG1: CA17_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA17_ATB_SEL_OFS             2U                                          /*!< TOP PAD ATB AC ATB CFG1: CA17_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA17_ATB_SEL(regval)         (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB AC ATB CFG1: CA17_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA18_ATB_SEL_MASK            BITS(4,5)                                   /*!< TOP PAD ATB AC ATB CFG1: CA18_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA18_ATB_SEL_OFS             4U                                          /*!< TOP PAD ATB AC ATB CFG1: CA18_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA18_ATB_SEL(regval)         (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB AC ATB CFG1: CA18_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA19_ATB_SEL_MASK            BITS(6,7)                                   /*!< TOP PAD ATB AC ATB CFG1: CA19_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA19_ATB_SEL_OFS             6U                                          /*!< TOP PAD ATB AC ATB CFG1: CA19_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA19_ATB_SEL(regval)         (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< TOP PAD ATB AC ATB CFG1: CA19_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA20_ATB_SEL_MASK            BITS(8,9)                                   /*!< TOP PAD ATB AC ATB CFG1: CA20_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA20_ATB_SEL_OFS             8U                                          /*!< TOP PAD ATB AC ATB CFG1: CA20_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA20_ATB_SEL(regval)         (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< TOP PAD ATB AC ATB CFG1: CA20_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA21_ATB_SEL_MASK            BITS(10,11)                                   /*!< TOP PAD ATB AC ATB CFG1: CA21_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA21_ATB_SEL_OFS             10U                                          /*!< TOP PAD ATB AC ATB CFG1: CA21_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA21_ATB_SEL(regval)         (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< TOP PAD ATB AC ATB CFG1: CA21_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA22_ATB_SEL_MASK            BITS(12,13)                                   /*!< TOP PAD ATB AC ATB CFG1: CA22_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA22_ATB_SEL_OFS             12U                                          /*!< TOP PAD ATB AC ATB CFG1: CA22_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA22_ATB_SEL(regval)         (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TOP PAD ATB AC ATB CFG1: CA22_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA23_ATB_SEL_MASK            BITS(14,15)                                   /*!< TOP PAD ATB AC ATB CFG1: CA23_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA23_ATB_SEL_OFS             14U                                          /*!< TOP PAD ATB AC ATB CFG1: CA23_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA23_ATB_SEL(regval)         (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< TOP PAD ATB AC ATB CFG1: CA23_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA24_ATB_SEL_MASK            BITS(16,17)                                   /*!< TOP PAD ATB AC ATB CFG1: CA24_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA24_ATB_SEL_OFS             16U                                          /*!< TOP PAD ATB AC ATB CFG1: CA24_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA24_ATB_SEL(regval)         (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< TOP PAD ATB AC ATB CFG1: CA24_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA25_ATB_SEL_MASK            BITS(18,19)                                   /*!< TOP PAD ATB AC ATB CFG1: CA25_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA25_ATB_SEL_OFS             18U                                          /*!< TOP PAD ATB AC ATB CFG1: CA25_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA25_ATB_SEL(regval)         (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< TOP PAD ATB AC ATB CFG1: CA25_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA26_ATB_SEL_MASK            BITS(20,21)                                   /*!< TOP PAD ATB AC ATB CFG1: CA26_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA26_ATB_SEL_OFS             20U                                          /*!< TOP PAD ATB AC ATB CFG1: CA26_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA26_ATB_SEL(regval)         (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< TOP PAD ATB AC ATB CFG1: CA26_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA27_ATB_SEL_MASK            BITS(22,23)                                   /*!< TOP PAD ATB AC ATB CFG1: CA27_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA27_ATB_SEL_OFS             22U                                          /*!< TOP PAD ATB AC ATB CFG1: CA27_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA27_ATB_SEL(regval)         (BITS(22,23) & ((uint32_t)(regval) << 22))        /*!< TOP PAD ATB AC ATB CFG1: CA27_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA28_ATB_SEL_MASK            BITS(24,25)                                   /*!< TOP PAD ATB AC ATB CFG1: CA28_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA28_ATB_SEL_OFS             24U                                          /*!< TOP PAD ATB AC ATB CFG1: CA28_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA28_ATB_SEL(regval)         (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< TOP PAD ATB AC ATB CFG1: CA28_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA29_ATB_SEL_MASK            BITS(26,27)                                   /*!< TOP PAD ATB AC ATB CFG1: CA29_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA29_ATB_SEL_OFS             26U                                          /*!< TOP PAD ATB AC ATB CFG1: CA29_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA29_ATB_SEL(regval)         (BITS(26,27) & ((uint32_t)(regval) << 26))        /*!< TOP PAD ATB AC ATB CFG1: CA29_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA30_ATB_SEL_MASK            BITS(28,29)                                   /*!< TOP PAD ATB AC ATB CFG1: CA30_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA30_ATB_SEL_OFS             28U                                          /*!< TOP PAD ATB AC ATB CFG1: CA30_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA30_ATB_SEL(regval)         (BITS(28,29) & ((uint32_t)(regval) << 28))        /*!< TOP PAD ATB AC ATB CFG1: CA30_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA31_ATB_SEL_MASK            BITS(30,31)                                   /*!< TOP PAD ATB AC ATB CFG1: CA31_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA31_ATB_SEL_OFS             30U                                          /*!< TOP PAD ATB AC ATB CFG1: CA31_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_ATB_CFG1_CA31_ATB_SEL(regval)         (BITS(30,31) & ((uint32_t)(regval) << 30))        /*!< TOP PAD ATB AC ATB CFG1: CA31_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB MISC_ATB_CFG Register definition ===== */
#define TOP_PAD_ATB_MISC_ATB_CFG_CLK0_ATB_SEL_MASK            BITS(0,1)                                   /*!< TOP PAD ATB MISC ATB CFG: CLK0_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_MISC_ATB_CFG_CLK0_ATB_SEL_OFS             0U                                          /*!< TOP PAD ATB MISC ATB CFG: CLK0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_MISC_ATB_CFG_CLK0_ATB_SEL(regval)         (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB MISC ATB CFG: CLK0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_MISC_ATB_CFG_PAD_CAL_ATB_SEL_MASK         BITS(4,8)                                   /*!< TOP PAD ATB MISC ATB CFG: PAD_CAL_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_MISC_ATB_CFG_PAD_CAL_ATB_SEL_OFS          4U                                          /*!< TOP PAD ATB MISC ATB CFG: PAD_CAL_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_MISC_ATB_CFG_PAD_CAL_ATB_SEL(regval)      (BITS(4,8) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB MISC ATB CFG: PAD_CAL_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB DB_ATB_CFG0 Register definition ===== */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ0_ATB_SEL_MASK             BITS(0,1)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ0_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ0_ATB_SEL_OFS              0U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ0_ATB_SEL(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB DB ATB CFG0: DQ0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ1_ATB_SEL_MASK             BITS(2,3)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ1_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ1_ATB_SEL_OFS              2U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ1_ATB_SEL(regval)          (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB DB ATB CFG0: DQ1_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ2_ATB_SEL_MASK             BITS(4,5)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ2_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ2_ATB_SEL_OFS              4U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ2_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ2_ATB_SEL(regval)          (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB DB ATB CFG0: DQ2_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ3_ATB_SEL_MASK             BITS(6,7)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ3_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ3_ATB_SEL_OFS              6U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ3_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ3_ATB_SEL(regval)          (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< TOP PAD ATB DB ATB CFG0: DQ3_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ4_ATB_SEL_MASK             BITS(8,9)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ4_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ4_ATB_SEL_OFS              8U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ4_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ4_ATB_SEL(regval)          (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< TOP PAD ATB DB ATB CFG0: DQ4_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ5_ATB_SEL_MASK             BITS(10,11)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ5_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ5_ATB_SEL_OFS              10U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ5_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ5_ATB_SEL(regval)          (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< TOP PAD ATB DB ATB CFG0: DQ5_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ6_ATB_SEL_MASK             BITS(12,13)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ6_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ6_ATB_SEL_OFS              12U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ6_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ6_ATB_SEL(regval)          (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TOP PAD ATB DB ATB CFG0: DQ6_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ7_ATB_SEL_MASK             BITS(14,15)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ7_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ7_ATB_SEL_OFS              14U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ7_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ7_ATB_SEL(regval)          (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< TOP PAD ATB DB ATB CFG0: DQ7_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ8_ATB_SEL_MASK             BITS(16,17)                                   /*!< TOP PAD ATB DB ATB CFG0: DQ8_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ8_ATB_SEL_OFS              16U                                          /*!< TOP PAD ATB DB ATB CFG0: DQ8_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQ8_ATB_SEL(regval)          (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< TOP PAD ATB DB ATB CFG0: DQ8_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQS_ATB_SEL_MASK             BITS(18,19)                                   /*!< TOP PAD ATB DB ATB CFG0: DQS_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQS_ATB_SEL_OFS              18U                                          /*!< TOP PAD ATB DB ATB CFG0: DQS_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG0_DQS_ATB_SEL(regval)          (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< TOP PAD ATB DB ATB CFG0: DQS_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB DB_ATB_CFG1 Register definition ===== */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ0_ATB_SEL_MASK             BITS(0,1)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ0_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ0_ATB_SEL_OFS              0U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ0_ATB_SEL(regval)          (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB DB ATB CFG1: DQ0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ1_ATB_SEL_MASK             BITS(2,3)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ1_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ1_ATB_SEL_OFS              2U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ1_ATB_SEL(regval)          (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB DB ATB CFG1: DQ1_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ2_ATB_SEL_MASK             BITS(4,5)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ2_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ2_ATB_SEL_OFS              4U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ2_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ2_ATB_SEL(regval)          (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB DB ATB CFG1: DQ2_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ3_ATB_SEL_MASK             BITS(6,7)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ3_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ3_ATB_SEL_OFS              6U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ3_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ3_ATB_SEL(regval)          (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< TOP PAD ATB DB ATB CFG1: DQ3_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ4_ATB_SEL_MASK             BITS(8,9)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ4_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ4_ATB_SEL_OFS              8U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ4_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ4_ATB_SEL(regval)          (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< TOP PAD ATB DB ATB CFG1: DQ4_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ5_ATB_SEL_MASK             BITS(10,11)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ5_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ5_ATB_SEL_OFS              10U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ5_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ5_ATB_SEL(regval)          (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< TOP PAD ATB DB ATB CFG1: DQ5_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ6_ATB_SEL_MASK             BITS(12,13)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ6_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ6_ATB_SEL_OFS              12U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ6_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ6_ATB_SEL(regval)          (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TOP PAD ATB DB ATB CFG1: DQ6_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ7_ATB_SEL_MASK             BITS(14,15)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ7_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ7_ATB_SEL_OFS              14U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ7_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ7_ATB_SEL(regval)          (BITS(14,15) & ((uint32_t)(regval) << 14))        /*!< TOP PAD ATB DB ATB CFG1: DQ7_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ8_ATB_SEL_MASK             BITS(16,17)                                   /*!< TOP PAD ATB DB ATB CFG1: DQ8_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ8_ATB_SEL_OFS              16U                                          /*!< TOP PAD ATB DB ATB CFG1: DQ8_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQ8_ATB_SEL(regval)          (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< TOP PAD ATB DB ATB CFG1: DQ8_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQS_ATB_SEL_MASK             BITS(18,19)                                   /*!< TOP PAD ATB DB ATB CFG1: DQS_ATB_SEL Bit Mask */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQS_ATB_SEL_OFS              18U                                          /*!< TOP PAD ATB DB ATB CFG1: DQS_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_ATB_CFG1_DQS_ATB_SEL(regval)          (BITS(18,19) & ((uint32_t)(regval) << 18))        /*!< TOP PAD ATB DB ATB CFG1: DQS_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB AC_VREF_ATB_CFG Register definition ===== */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF0_ATB_SEL                BIT(0)                                      /*!< ATB_SEL for the u_vref_gen_0. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF0_ATB_SEL_OFS            0U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF0_ATB_SEL_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF1_ATB_SEL                BIT(1)                                      /*!< ATB_SEL for the u_vref_gen_1. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF1_ATB_SEL_OFS            1U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF1_ATB_SEL_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF1_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF2_ATB_SEL                BIT(2)                                      /*!< ATB_SEL for the u_vref_gen_2. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF2_ATB_SEL_OFS            2U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF2_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF2_ATB_SEL_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF2_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF3_ATB_SEL                BIT(3)                                      /*!< ATB_SEL for the u_vref_gen_3. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF3_ATB_SEL_OFS            3U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF3_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF3_ATB_SEL_VAL(regval)        (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF3_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF4_ATB_SEL                BIT(4)                                      /*!< ATB_SEL for the u_vref_gen_4. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF4_ATB_SEL_OFS            4U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF4_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF4_ATB_SEL_VAL(regval)        (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF4_ATB_SEL Bit Value */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF5_ATB_SEL                BIT(5)                                      /*!< ATB_SEL for the u_vref_gen_5. Note: See details in the IO spec. */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF5_ATB_SEL_OFS            5U                                          /*!< TOP PAD ATB AC VREF ATB CFG: VREF5_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_AC_VREF_ATB_CFG_VREF5_ATB_SEL_VAL(regval)        (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TOP PAD ATB AC VREF ATB CFG: VREF5_ATB_SEL Bit Value */

 /* ===== TOP PAD ATB DB_VREF_ATB_CFG Register definition ===== */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF0_ATB_SEL           BIT(0)                                      /*!< ATB_SEL for the vref_gen of DBYTE[0] low nibble. Note: See details in the IO spec. */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF0_ATB_SEL_OFS       0U                                          /*!< TOP PAD ATB DB VREF ATB CFG: LNIB_VREF0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF0_ATB_SEL_VAL(regval)   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TOP PAD ATB DB VREF ATB CFG: LNIB_VREF0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF0_ATB_SEL           BIT(1)                                      /*!< ATB_SEL for the vref_gen of DBYTE[0] high nibble. Note: See details in the IO spec. */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF0_ATB_SEL_OFS       1U                                          /*!< TOP PAD ATB DB VREF ATB CFG: HNIB_VREF0_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF0_ATB_SEL_VAL(regval)   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TOP PAD ATB DB VREF ATB CFG: HNIB_VREF0_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF1_ATB_SEL           BIT(2)                                      /*!< ATB_SEL for the vref_gen of DBYTE[1] low nibble. Note: See details in the IO spec. */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF1_ATB_SEL_OFS       2U                                          /*!< TOP PAD ATB DB VREF ATB CFG: LNIB_VREF1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_LNIB_VREF1_ATB_SEL_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TOP PAD ATB DB VREF ATB CFG: LNIB_VREF1_ATB_SEL Bit Value */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF1_ATB_SEL           BIT(3)                                      /*!< ATB_SEL for the vref_gen of DBYTE[1] high nibble. Note: See details in the IO spec. */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF1_ATB_SEL_OFS       3U                                          /*!< TOP PAD ATB DB VREF ATB CFG: HNIB_VREF1_ATB_SEL Bit Offset */
#define TOP_PAD_ATB_DB_VREF_ATB_CFG_HNIB_VREF1_ATB_SEL_VAL(regval)   (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TOP PAD ATB DB VREF ATB CFG: HNIB_VREF1_ATB_SEL Bit Value */

#define IDT_GNRL_GNRL_CFG_OFFSET                                           0x0 /*!< Independent general configuration */
#define IDT_GNRL_TRAIN_STEP_CFG_OFFSET                                     0x4 /*!< Independent raining configuration */
#define IDT_GNRL_TRAIN_MISC_CFG_OFFSET                                     0x8 /*!< Independent raining configuration */
#define IDT_GNRL_WDQLVL_CFG0_OFFSET                                        0xc /*!< WDQLVL configuration */
#define IDT_GNRL_WDQLVL_CFG1_OFFSET                                        0x10 /*!< WDQLVL configuration */
#define IDT_GNRL_DQ_VREF_CFG_OFFSET                                        0x14 /*!< DQ VREF configuration */
#define IDT_GNRL_ODT_MAP_OFFSET                                            0x18 /*!< ODT mapping for each rank */
#define IDT_GNRL_CA_VREF_CFG_OFFSET                                        0x1c /*!< CA VREF configuration, only for LPDDR4 */
#define IDT_GNRL_F0_VREF_RANGE_CFG_OFFSET                                  0x20 /*!< VREF range configuration for frequency 0 */
#define IDT_GNRL_F1_VREF_RANGE_CFG_OFFSET                                  0x24 /*!< VREF range configuration for frequency 1 */
#define IDT_GNRL_RETRAIN_CFG_OFFSET                                        0x30 /*!< Re-train configuration, only for LPDDR4 */
#define IDT_GNRL_IDT_LVL_STATUS_OFFSET                                     0x34 /*!< Independent training error status */
#define IDT_OBS_CFG_OFFSET                                                0x40 /*!< Reserved for debug */
#define IDT_OBS_DDR_INIT_OBS_OFFSET                                       0x44 /*!< Reserved for debug */
#define IDT_OBS_MR_SEQR_OBS_OFFSET                                        0x48 /*!< Reserved for debug */
#define IDT_OBS_WRLVL_CTRL_OBS_OFFSET                                     0x4c /*!< Reserved for debug */
#define IDT_OBS_RDLVL_CTRL_OBS_OFFSET                                     0x50 /*!< Reserved for debug */
#define IDT_OBS_WDQLVL_CTRL_OBS_OFFSET                                    0x54 /*!< Reserved for debug */
#define IDT_OBS_CALVL_CTRL_OBS_OFFSET                                     0x58 /*!< Reserved for debug */
#define IDT_OBS_PMI_CTRL_OBS_OFFSET                                       0x5c /*!< Reserved for debug */
#define IDT_OBS_GLB_CTRL_OBS_OFFSET                                       0x60 /*!< Reserved for debug */
#define IDT_OBS_FC_CTRL_OBS_OFFSET                                        0x64 /*!< Reserved for debug */
#define IDT_OBS_DFS_HDSHK_OBS_OFFSET                                      0x68 /*!< Reserved for debug */
#define IDT_OBS_REFM_OBS_OFFSET                                           0x6c /*!< Reserved for debug */
#define IDT_OBS_RSM_OBS_OFFSET                                            0x70 /*!< Reserved for debug */
#define IDT_OBS_MBIST_OBS_OFFSET                                          0x74 /*!< Reserved for debug */
#define IDT_MBIST_MBIST_CTRL_OFFSET                                         0x80 /*!< MBIST control */
#define IDT_MBIST_MBIST_ADDR0_OFFSET                                        0x84 /*!< MBIST address configuration */
#define IDT_MBIST_MBIST_ADDR1_OFFSET                                        0x88 /*!< MBIST address configuration */
#define IDT_MBIST_MBIST_ADDR2_OFFSET                                        0x8c /*!< MBIST address configuration */
#define IDT_MBIST_MBIST_STATUS_OFFSET                                       0xa0 /*!< MBIST status */
#define IDT_MBIST_MBIST_FAIL_ADDR0_OFFSET                                   0xa4 /*!< MBIST fail address */
#define IDT_MBIST_MBIST_FAIL_ADDR1_OFFSET                                   0xa8 /*!< MBIST fail address */
#define IDT_MBIST_MBIST_FAIL_DB0_OFFSET                                     0xb0 /*!< MBIST read data of DBYTE0 for the failed address */
#define IDT_MBIST_MBIST_FAIL_DB1_OFFSET                                     0xb4 /*!< MBIST read data of DBYTE1 for the failed address */
#define IDT_AF_TMG_AF_DDR_TMG0_OFFSET                                        0xe0 /*!< DDR timing configuration for all frequencies */
#define IDT_AF_TMG_AF_DDR_TMG1_OFFSET                                        0xe4 /*!< DDR timing configuration for all frequencies */
#define IDT_AF_TMG_AF_DFI_TMG0_OFFSET                                        0xe8 /*!< DFI timing configuration for all frequencies */
#define IDT_FX_TMG_F0_DDR_TMG0_OFFSET                                        0x100 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG1_OFFSET                                        0x104 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG2_OFFSET                                        0x108 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG3_OFFSET                                        0x10c /*!< DDR timing configuration 3 for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG4_OFFSET                                        0x110 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG5_OFFSET                                        0x114 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG6_OFFSET                                        0x118 /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DDR_TMG7_OFFSET                                        0x11c /*!< DDR timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG0_OFFSET                                        0x120 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG1_OFFSET                                        0x124 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG2_OFFSET                                        0x128 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG3_OFFSET                                        0x12c /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG4_OFFSET                                        0x130 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_DFI_TMG5_OFFSET                                        0x134 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_RETRAIN_TMG_OFFSET                                     0x138 /*!< DFI timing configuration for frequency 0 */
#define IDT_FX_TMG_F0_ODT_TMG_OFFSET                                         0x13c /*!< ODT timing configuration for frequency 0 */
#define IDT_FX_TMG_F1_DDR_TMG0_OFFSET                                        0x140 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG1_OFFSET                                        0x144 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG2_OFFSET                                        0x148 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG3_OFFSET                                        0x14c /*!< DDR timing configuration 3 for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG4_OFFSET                                        0x150 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG5_OFFSET                                        0x154 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG6_OFFSET                                        0x158 /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DDR_TMG7_OFFSET                                        0x15c /*!< DDR timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG0_OFFSET                                        0x160 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG1_OFFSET                                        0x164 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG2_OFFSET                                        0x168 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG3_OFFSET                                        0x16c /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG4_OFFSET                                        0x170 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_DFI_TMG5_OFFSET                                        0x174 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_RETRAIN_TMG_OFFSET                                     0x178 /*!< DFI timing configuration for frequency 1 */
#define IDT_FX_TMG_F1_ODT_TMG_OFFSET                                         0x17c /*!< ODT timing configuration for frequency 1 */
#define IDT_FX_MR_F0_MR_CFG0_OFFSET                                         0x200 /*!< MR configuration for frequency 0 */
#define IDT_FX_MR_F0_MR_CFG1_OFFSET                                         0x204 /*!< MR configuration for frequency 0 */
#define IDT_FX_MR_F0_MR_CFG2_OFFSET                                         0x208 /*!< MR configuration for frequency 0 */
#define IDT_FX_MR_F0_MR_CFG3_OFFSET                                         0x20c /*!< MR configuration for frequency 0 */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_OFFSET                                 0x210 /*!< LPDDR34 MR configuration for (frequency 0, rank 0, CA group 0) */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_OFFSET                                 0x220 /*!< LPDDR34 MR configuration for (frequency 0, rank 1, CA group 0) */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_OFFSET                                   0x244 /*!< DDR34 MR configuration for (frequency 0, rank1) */
#define IDT_FX_MR_F1_MR_CFG0_OFFSET                                         0x260 /*!< MR configuration for frequency 1 */
#define IDT_FX_MR_F1_MR_CFG1_OFFSET                                         0x264 /*!< MR configuration for frequency 1 */
#define IDT_FX_MR_F1_MR_CFG2_OFFSET                                         0x268 /*!< MR configuration for frequency 1 */
#define IDT_FX_MR_F1_MR_CFG3_OFFSET                                         0x26c /*!< MR configuration for frequency 1 */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_OFFSET                                 0x270 /*!< LPDDR34 MR configuration for (frequency 1, rank 0, CA group 0) */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_OFFSET                                 0x280 /*!< LPDDR34 MR configuration for (frequency 1, rank 1, CA group 0) */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_OFFSET                                   0x2a4 /*!< DDR34 MR configuration for (frequency 1, rank1) */
#define IDT_AF_MR_AF_MR_CFG0_OFFSET                                         0x3a0 /*!< LPDDR4 MR configuration for all frequency */
#define IDT_AF_MR_AF_MR_CFG1_OFFSET                                         0x3a4 /*!< LPDDR4 MR configuration for all frequency */
#define IDT_AF_MR_AF_R0_FSP_CFG_OFFSET                                      0x3b0 /*!< FSP configuration for rank 1 */
#define IDT_AF_MR_AF_R1_FSP_CFG_OFFSET                                      0x3b4 /*!< FSP configuration for rank 1 */
#define IDT_BOOT_BOOT_DDR_TMG0_OFFSET                                      0x3c0 /*!< LPDDR4 DDR timing configuration for boot frequency */
#define IDT_BOOT_BOOT_DDR_TMG1_OFFSET                                      0x3c4 /*!< LPDDR4 DDR timing configuration for boot frequency */
#define IDT_BOOT_BOOT_DDR_TMG2_OFFSET                                      0x3c8 /*!< LPDDR4 DDR timing configuration for boot frequency. */
#define IDT_BOOT_BOOT_DFI_TMG0_OFFSET                                      0x3d0 /*!< LPDDR4 DFI timing configuration for boot frequency */
#define IDT_BOOT_BOOT_MR_CFG0_OFFSET                                       0x3e0 /*!< LPDDR4 MR configuration for boot frequency */
#define IDT_BOOT_BOOT_MR_CFG1_OFFSET                                       0x3e4 /*!< LPDDR4 MR configuration for boot frequency */

 /* ===== IDT GNRL GNRL_CFG Register definition ===== */
#define IDT_GNRL_GNRL_CFG_CS_MAP_MASK                  BITS(0,1)                                   /*!< IDT GNRL GNRL CFG: CS_MAP Bit Mask */
#define IDT_GNRL_GNRL_CFG_CS_MAP_OFS                   0U                                          /*!< IDT GNRL GNRL CFG: CS_MAP Bit Offset */
#define IDT_GNRL_GNRL_CFG_CS_MAP(regval)               (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL GNRL CFG: CS_MAP Bit Value */
#define IDT_GNRL_GNRL_CFG_FREQ_MAP_MASK                BITS(8,9)                                   /*!< IDT GNRL GNRL CFG: FREQ_MAP Bit Mask */
#define IDT_GNRL_GNRL_CFG_FREQ_MAP_OFS                 8U                                          /*!< IDT GNRL GNRL CFG: FREQ_MAP Bit Offset */
#define IDT_GNRL_GNRL_CFG_FREQ_MAP(regval)             (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL GNRL CFG: FREQ_MAP Bit Value */
#define IDT_GNRL_GNRL_CFG_INIT_STATE                   BIT(16)                                      /*!< 1 - After training, DDR starts from self-refresh state. 0 - After training, DDR starts from idle state. */
#define IDT_GNRL_GNRL_CFG_INIT_STATE_OFS               16U                                          /*!< IDT GNRL GNRL CFG: INIT_STATE Bit Offset */
#define IDT_GNRL_GNRL_CFG_INIT_STATE_VAL(regval)           (BIT(16) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL GNRL CFG: INIT_STATE Bit Value */
#define IDT_GNRL_GNRL_CFG_SHARE_MR                     BIT(17)                                      /*!< 1 - Use the MR values of rank0 for all ranks during device init. 0 - Use different MR values for different ranks. */
#define IDT_GNRL_GNRL_CFG_SHARE_MR_OFS                 17U                                          /*!< IDT GNRL GNRL CFG: SHARE_MR Bit Offset */
#define IDT_GNRL_GNRL_CFG_SHARE_MR_VAL(regval)             (BIT(17) & ((uint32_t)(regval) << 17))        /*!< IDT GNRL GNRL CFG: SHARE_MR Bit Value */
#define IDT_GNRL_GNRL_CFG_DFS_MR_AUTO_LOAD             BIT(18)                                      /*!< Indicates whether load MR for the new frequency when changing frequency in mission mode. 1 - Load MR for the new frequency. 0 - Only changing frequency. Note: If TRAIN_CFG.poi_en is 0, dfs_mr_auto_load must be 0. */
#define IDT_GNRL_GNRL_CFG_DFS_MR_AUTO_LOAD_OFS         18U                                          /*!< IDT GNRL GNRL CFG: DFS_MR_AUTO_LOAD Bit Offset */
#define IDT_GNRL_GNRL_CFG_DFS_MR_AUTO_LOAD_VAL(regval)     (BIT(18) & ((uint32_t)(regval) << 18))        /*!< IDT GNRL GNRL CFG: DFS_MR_AUTO_LOAD Bit Value */
#define IDT_GNRL_GNRL_CFG_RDIMM_EN                     BIT(19)                                      /*!< 1 - Use RDIMM 0 - Use UDIMM or SDRAM soldered directed to PCB */
#define IDT_GNRL_GNRL_CFG_RDIMM_EN_OFS                 19U                                          /*!< IDT GNRL GNRL CFG: RDIMM_EN Bit Offset */
#define IDT_GNRL_GNRL_CFG_RDIMM_EN_VAL(regval)             (BIT(19) & ((uint32_t)(regval) << 19))        /*!< IDT GNRL GNRL CFG: RDIMM_EN Bit Value */
#define IDT_GNRL_GNRL_CFG_POSTPONE_REF_MASK            BITS(20,23)                                   /*!< IDT GNRL GNRL CFG: POSTPONE_REF Bit Mask */
#define IDT_GNRL_GNRL_CFG_POSTPONE_REF_OFS             20U                                          /*!< IDT GNRL GNRL CFG: POSTPONE_REF Bit Offset */
#define IDT_GNRL_GNRL_CFG_POSTPONE_REF(regval)         (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< IDT GNRL GNRL CFG: POSTPONE_REF Bit Value */
#define IDT_GNRL_GNRL_CFG_CHG_CS_DR_LVL                BIT(24)                                      /*!< 1 - Change to next rank after each leveling step is complete. 0 - Change to next rank after all the leveling steps are complete for each rank. Note: Value 0 is only support for LPDDR4. */
#define IDT_GNRL_GNRL_CFG_CHG_CS_DR_LVL_OFS            24U                                          /*!< IDT GNRL GNRL CFG: CHG_CS_DR_LVL Bit Offset */
#define IDT_GNRL_GNRL_CFG_CHG_CS_DR_LVL_VAL(regval)        (BIT(24) & ((uint32_t)(regval) << 24))        /*!< IDT GNRL GNRL CFG: CHG_CS_DR_LVL Bit Value */
#define IDT_GNRL_GNRL_CFG_SKIP_INITIAL_TRAIN           BIT(25)                                      /*!< 1 - Skip initial train after de-assert rst_n. 0 - Run the initial train triggered by dfi_init_start after de-assert rst_n. Note: This field should be set to 1 prior to assert dfi_init_start during data retention mode exit sequence. */
#define IDT_GNRL_GNRL_CFG_SKIP_INITIAL_TRAIN_OFS       25U                                          /*!< IDT GNRL GNRL CFG: SKIP_INITIAL_TRAIN Bit Offset */
#define IDT_GNRL_GNRL_CFG_SKIP_INITIAL_TRAIN_VAL(regval)   (BIT(25) & ((uint32_t)(regval) << 25))        /*!< IDT GNRL GNRL CFG: SKIP_INITIAL_TRAIN Bit Value */

 /* ===== IDT GNRL TRAIN_STEP_CFG Register definition ===== */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WRLVL_EN                  BIT(0)                                      /*!< 1 - Enable write leveling during the independent training triggered by first dfi_init_start. 0 - Disable write leveling during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WRLVL_EN_OFS              0U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_WRLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WRLVL_EN_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL TRAIN STEP CFG: F0_WRLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_GATE_EN             BIT(1)                                      /*!< 1 - Enable read gate training during the independent training triggered by first dfi_init_start. 0 - Disable read gate training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_GATE_EN_OFS         1U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_RDLVL_GATE_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_GATE_EN_VAL(regval)     (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT GNRL TRAIN STEP CFG: F0_RDLVL_GATE_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_EN                  BIT(2)                                      /*!< 1 - Enable read data eye training during the independent training triggered by first dfi_init_start. 0 - Disable read data eye training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_EN_OFS              2U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_RDLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_RDLVL_EN_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< IDT GNRL TRAIN STEP CFG: F0_RDLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WDQLVL_EN                 BIT(3)                                      /*!< 1 - Enable write DQ training during the independent training triggered by first dfi_init_start. 0 - Disable write DQ training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WDQLVL_EN_OFS             3U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_WDQLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_WDQLVL_EN_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3))        /*!< IDT GNRL TRAIN STEP CFG: F0_WDQLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_CALVL_EN                  BIT(4)                                      /*!< 1 - Enable ca training during the independent training triggered by first dfi_init_start. 0 - Disable ca training during the independent training triggered by first dfi_init_start. Note: Only for LPDDR3/LPDDR4. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_CALVL_EN_OFS              4U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_CALVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_CALVL_EN_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4))        /*!< IDT GNRL TRAIN STEP CFG: F0_CALVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQS2DQ_EN                 BIT(5)                                      /*!< Set this field to 1 to enable wdqlvl to compensate tDQS2DQ drift when retrain is triggered either via PHY master interface or changing frequency. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQS2DQ_EN_OFS             5U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_DQS2DQ_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQS2DQ_EN_VAL(regval)         (BIT(5) & ((uint32_t)(regval) << 5))        /*!< IDT GNRL TRAIN STEP CFG: F0_DQS2DQ_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQSCK_EN                  BIT(6)                                      /*!< Set this field to 1 to enable rdlvl_gate to compensate tDQS2CK drift when retrain is triggered either via PHY master interface or changing frequency. */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQSCK_EN_OFS              6U                                          /*!< IDT GNRL TRAIN STEP CFG: F0_DQSCK_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F0_DQSCK_EN_VAL(regval)          (BIT(6) & ((uint32_t)(regval) << 6))        /*!< IDT GNRL TRAIN STEP CFG: F0_DQSCK_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WRLVL_EN                  BIT(8)                                      /*!< 1 - Enable write leveling during the independent training triggered by first dfi_init_start. 0 - Disable write leveling during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WRLVL_EN_OFS              8U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_WRLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WRLVL_EN_VAL(regval)          (BIT(8) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL TRAIN STEP CFG: F1_WRLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_GATE_EN             BIT(9)                                      /*!< 1 - Enable read gate training during the independent training triggered by first dfi_init_start. 0 - Disable read gate training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_GATE_EN_OFS         9U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_RDLVL_GATE_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_GATE_EN_VAL(regval)     (BIT(9) & ((uint32_t)(regval) << 9))        /*!< IDT GNRL TRAIN STEP CFG: F1_RDLVL_GATE_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_EN                  BIT(10)                                      /*!< 1 - Enable read data eye training during the independent training triggered by first dfi_init_start. 0 - Disable read data eye training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_EN_OFS              10U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_RDLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_RDLVL_EN_VAL(regval)          (BIT(10) & ((uint32_t)(regval) << 10))        /*!< IDT GNRL TRAIN STEP CFG: F1_RDLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WDQLVL_EN                 BIT(11)                                      /*!< 1 - Enable write DQ training during the independent training triggered by first dfi_init_start. 0 - Disable write DQ training during the independent training triggered by first dfi_init_start. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WDQLVL_EN_OFS             11U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_WDQLVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_WDQLVL_EN_VAL(regval)         (BIT(11) & ((uint32_t)(regval) << 11))        /*!< IDT GNRL TRAIN STEP CFG: F1_WDQLVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_CALVL_EN                  BIT(12)                                      /*!< 1 - Enable ca training during the independent training triggered by first dfi_init_start. 0 - Disable ca training during the independent training triggered by first dfi_init_start. Note: Only for LPDDR3/LPDDR4. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_CALVL_EN_OFS              12U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_CALVL_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_CALVL_EN_VAL(regval)          (BIT(12) & ((uint32_t)(regval) << 12))        /*!< IDT GNRL TRAIN STEP CFG: F1_CALVL_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQS2DQ_EN                 BIT(13)                                      /*!< Set this field to 1 to enable wdqlvl to compensate tDQS2DQ drift when retrain is triggered either via PHY master interface or changing frequency. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQS2DQ_EN_OFS             13U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_DQS2DQ_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQS2DQ_EN_VAL(regval)         (BIT(13) & ((uint32_t)(regval) << 13))        /*!< IDT GNRL TRAIN STEP CFG: F1_DQS2DQ_EN Bit Value */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQSCK_EN                  BIT(14)                                      /*!< Set this field to 1 to enable rdlvl_gate to compensate tDQS2CK drift when retrain is triggered either via PHY master interface or changing frequency. */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQSCK_EN_OFS              14U                                          /*!< IDT GNRL TRAIN STEP CFG: F1_DQSCK_EN Bit Offset */
#define IDT_GNRL_TRAIN_STEP_CFG_F1_DQSCK_EN_VAL(regval)          (BIT(14) & ((uint32_t)(regval) << 14))        /*!< IDT GNRL TRAIN STEP CFG: F1_DQSCK_EN Bit Value */

 /* ===== IDT GNRL TRAIN_MISC_CFG Register definition ===== */
#define IDT_GNRL_TRAIN_MISC_CFG_POI_EN                       BIT(0)                                      /*!< 1 - Enable DRAM power on init during the independent training triggered by first dfi_init_start. 0 - Disable DRAM power on init during the independent training triggered by first dfi_init_start. Note: If TRAIN_CFG.poi_en is 0, all the *lvl*_en fields in TRAIN_CFG must be 0. */
#define IDT_GNRL_TRAIN_MISC_CFG_POI_EN_OFS                   0U                                          /*!< IDT GNRL TRAIN MISC CFG: POI_EN Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_POI_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL TRAIN MISC CFG: POI_EN Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_DDR4_VREF_INIT_EN            BIT(1)                                      /*!< 1 - Modify DQ vref before write leveling. 0 - Do not modify DQ vref before write leveling. Note: This bit is only for DDR4. */
#define IDT_GNRL_TRAIN_MISC_CFG_DDR4_VREF_INIT_EN_OFS        1U                                          /*!< IDT GNRL TRAIN MISC CFG: DDR4_VREF_INIT_EN Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_DDR4_VREF_INIT_EN_VAL(regval)    (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT GNRL TRAIN MISC CFG: DDR4_VREF_INIT_EN Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_PAT_MASK                 BITS(8,9)                                   /*!< IDT GNRL TRAIN MISC CFG: LVL_PAT Bit Mask */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_PAT_OFS                  8U                                          /*!< IDT GNRL TRAIN MISC CFG: LVL_PAT Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_PAT(regval)              (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL TRAIN MISC CFG: LVL_PAT Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_WRLVL_STRB_LEN_MASK          BITS(12,14)                                   /*!< IDT GNRL TRAIN MISC CFG: WRLVL_STRB_LEN Bit Mask */
#define IDT_GNRL_TRAIN_MISC_CFG_WRLVL_STRB_LEN_OFS           12U                                          /*!< IDT GNRL TRAIN MISC CFG: WRLVL_STRB_LEN Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_WRLVL_STRB_LEN(regval)       (BITS(12,14) & ((uint32_t)(regval) << 12))        /*!< IDT GNRL TRAIN MISC CFG: WRLVL_STRB_LEN Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_WDQLVL_BST_MASK              BITS(16,17)                                   /*!< IDT GNRL TRAIN MISC CFG: WDQLVL_BST Bit Mask */
#define IDT_GNRL_TRAIN_MISC_CFG_WDQLVL_BST_OFS               16U                                          /*!< IDT GNRL TRAIN MISC CFG: WDQLVL_BST Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_WDQLVL_BST(regval)           (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL TRAIN MISC CFG: WDQLVL_BST Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_QOFF_B4_WRLVL                BIT(21)                                      /*!< 1 - Enable Qoff(DDR4 MR1) before write leveling. 0 - Disable Qoff(DDR4 MR1) before write leveling. Note: This bit is only for DDR4. Recommend to set this bit to 1 for DDR4 multi-rank. If this bit is set to 1, the rtt_nom (in MR1) for all ranks must be the same value. */
#define IDT_GNRL_TRAIN_MISC_CFG_QOFF_B4_WRLVL_OFS            21U                                          /*!< IDT GNRL TRAIN MISC CFG: QOFF_B4_WRLVL Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_QOFF_B4_WRLVL_VAL(regval)        (BIT(21) & ((uint32_t)(regval) << 21))        /*!< IDT GNRL TRAIN MISC CFG: QOFF_B4_WRLVL Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MAP_MASK             BITS(24,25)                                   /*!< IDT GNRL TRAIN MISC CFG: CATR_SW_MAP Bit Mask */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MAP_OFS              24U                                          /*!< IDT GNRL TRAIN MISC CFG: CATR_SW_MAP Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MAP(regval)          (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< IDT GNRL TRAIN MISC CFG: CATR_SW_MAP Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MODE                 BIT(28)                                      /*!< 1 - CATR is given by software. 0 - Read CATR from LPDDR4 MR1. Note: Only for LPDDR4. */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MODE_OFS             28U                                          /*!< IDT GNRL TRAIN MISC CFG: CATR_SW_MODE Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_CATR_SW_MODE_VAL(regval)         (BIT(28) & ((uint32_t)(regval) << 28))        /*!< IDT GNRL TRAIN MISC CFG: CATR_SW_MODE Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_MAX_TMR_EN               BIT(29)                                      /*!< 1 - Enable leveling max timer. 0 - Disable leveling max timer. Note: This bit must be set to 0 in training debug mode. */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_MAX_TMR_EN_OFS           29U                                          /*!< IDT GNRL TRAIN MISC CFG: LVL_MAX_TMR_EN Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_LVL_MAX_TMR_EN_VAL(regval)       (BIT(29) & ((uint32_t)(regval) << 29))        /*!< IDT GNRL TRAIN MISC CFG: LVL_MAX_TMR_EN Bit Value */
#define IDT_GNRL_TRAIN_MISC_CFG_ERR_CLR                      BIT(31)                                      /*!< Setting this field to 1 causes the IDT training status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define IDT_GNRL_TRAIN_MISC_CFG_ERR_CLR_OFS                  31U                                          /*!< IDT GNRL TRAIN MISC CFG: ERR_CLR Bit Offset */
#define IDT_GNRL_TRAIN_MISC_CFG_ERR_CLR_VAL(regval)              (BIT(31) & ((uint32_t)(regval) << 31))        /*!< IDT GNRL TRAIN MISC CFG: ERR_CLR Bit Value */

 /* ===== IDT GNRL WDQLVL_CFG0 Register definition ===== */
#define IDT_GNRL_WDQLVL_CFG0_START_BG_MASK                BITS(0,1)                                   /*!< IDT GNRL WDQLVL CFG0: START_BG Bit Mask */
#define IDT_GNRL_WDQLVL_CFG0_START_BG_OFS                 0U                                          /*!< IDT GNRL WDQLVL CFG0: START_BG Bit Offset */
#define IDT_GNRL_WDQLVL_CFG0_START_BG(regval)             (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL WDQLVL CFG0: START_BG Bit Value */
#define IDT_GNRL_WDQLVL_CFG0_START_BANK_MASK              BITS(2,4)                                   /*!< IDT GNRL WDQLVL CFG0: START_BANK Bit Mask */
#define IDT_GNRL_WDQLVL_CFG0_START_BANK_OFS               2U                                          /*!< IDT GNRL WDQLVL CFG0: START_BANK Bit Offset */
#define IDT_GNRL_WDQLVL_CFG0_START_BANK(regval)           (BITS(2,4) & ((uint32_t)(regval) << 2))        /*!< IDT GNRL WDQLVL CFG0: START_BANK Bit Value */
#define IDT_GNRL_WDQLVL_CFG0_START_ROW_MASK               BITS(5,23)                                   /*!< IDT GNRL WDQLVL CFG0: START_ROW Bit Mask */
#define IDT_GNRL_WDQLVL_CFG0_START_ROW_OFS                5U                                          /*!< IDT GNRL WDQLVL CFG0: START_ROW Bit Offset */
#define IDT_GNRL_WDQLVL_CFG0_START_ROW(regval)            (BITS(5,23) & ((uint32_t)(regval) << 5))        /*!< IDT GNRL WDQLVL CFG0: START_ROW Bit Value */

 /* ===== IDT GNRL WDQLVL_CFG1 Register definition ===== */
#define IDT_GNRL_WDQLVL_CFG1_START_COL_MASK               BITS(0,8)                                   /*!< IDT GNRL WDQLVL CFG1: START_COL Bit Mask */
#define IDT_GNRL_WDQLVL_CFG1_START_COL_OFS                0U                                          /*!< IDT GNRL WDQLVL CFG1: START_COL Bit Offset */
#define IDT_GNRL_WDQLVL_CFG1_START_COL(regval)            (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL WDQLVL CFG1: START_COL Bit Value */
#define IDT_GNRL_WDQLVL_CFG1_COL_STEP_MASK                BITS(9,14)                                   /*!< IDT GNRL WDQLVL CFG1: COL_STEP Bit Mask */
#define IDT_GNRL_WDQLVL_CFG1_COL_STEP_OFS                 9U                                          /*!< IDT GNRL WDQLVL CFG1: COL_STEP Bit Offset */
#define IDT_GNRL_WDQLVL_CFG1_COL_STEP(regval)             (BITS(9,14) & ((uint32_t)(regval) << 9))        /*!< IDT GNRL WDQLVL CFG1: COL_STEP Bit Value */

 /* ===== IDT GNRL DQ_VREF_CFG Register definition ===== */
#define IDT_GNRL_DQ_VREF_CFG_STEP_MASK                    BITS(16,18)                                   /*!< IDT GNRL DQ VREF CFG: STEP Bit Mask */
#define IDT_GNRL_DQ_VREF_CFG_STEP_OFS                     16U                                          /*!< IDT GNRL DQ VREF CFG: STEP Bit Offset */
#define IDT_GNRL_DQ_VREF_CFG_STEP(regval)                 (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL DQ VREF CFG: STEP Bit Value */
#define IDT_GNRL_DQ_VREF_CFG_BEST_WGHT_MASK               BITS(20,25)                                   /*!< IDT GNRL DQ VREF CFG: BEST_WGHT Bit Mask */
#define IDT_GNRL_DQ_VREF_CFG_BEST_WGHT_OFS                20U                                          /*!< IDT GNRL DQ VREF CFG: BEST_WGHT Bit Offset */
#define IDT_GNRL_DQ_VREF_CFG_BEST_WGHT(regval)            (BITS(20,25) & ((uint32_t)(regval) << 20))        /*!< IDT GNRL DQ VREF CFG: BEST_WGHT Bit Value */
#define IDT_GNRL_DQ_VREF_CFG_WIN_WGHT_MASK                BITS(26,31)                                   /*!< IDT GNRL DQ VREF CFG: WIN_WGHT Bit Mask */
#define IDT_GNRL_DQ_VREF_CFG_WIN_WGHT_OFS                 26U                                          /*!< IDT GNRL DQ VREF CFG: WIN_WGHT Bit Offset */
#define IDT_GNRL_DQ_VREF_CFG_WIN_WGHT(regval)             (BITS(26,31) & ((uint32_t)(regval) << 26))        /*!< IDT GNRL DQ VREF CFG: WIN_WGHT Bit Value */

 /* ===== IDT GNRL ODT_MAP Register definition ===== */
#define IDT_GNRL_ODT_MAP_R0_WR_ODT_MASK               BITS(0,1)                                   /*!< IDT GNRL ODT MAP: R0_WR_ODT Bit Mask */
#define IDT_GNRL_ODT_MAP_R0_WR_ODT_OFS                0U                                          /*!< IDT GNRL ODT MAP: R0_WR_ODT Bit Offset */
#define IDT_GNRL_ODT_MAP_R0_WR_ODT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL ODT MAP: R0_WR_ODT Bit Value */
#define IDT_GNRL_ODT_MAP_R0_RD_ODT_MASK               BITS(4,5)                                   /*!< IDT GNRL ODT MAP: R0_RD_ODT Bit Mask */
#define IDT_GNRL_ODT_MAP_R0_RD_ODT_OFS                4U                                          /*!< IDT GNRL ODT MAP: R0_RD_ODT Bit Offset */
#define IDT_GNRL_ODT_MAP_R0_RD_ODT(regval)            (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< IDT GNRL ODT MAP: R0_RD_ODT Bit Value */
#define IDT_GNRL_ODT_MAP_R1_WR_ODT_MASK               BITS(8,9)                                   /*!< IDT GNRL ODT MAP: R1_WR_ODT Bit Mask */
#define IDT_GNRL_ODT_MAP_R1_WR_ODT_OFS                8U                                          /*!< IDT GNRL ODT MAP: R1_WR_ODT Bit Offset */
#define IDT_GNRL_ODT_MAP_R1_WR_ODT(regval)            (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL ODT MAP: R1_WR_ODT Bit Value */
#define IDT_GNRL_ODT_MAP_R1_RD_ODT_MASK               BITS(12,13)                                   /*!< IDT GNRL ODT MAP: R1_RD_ODT Bit Mask */
#define IDT_GNRL_ODT_MAP_R1_RD_ODT_OFS                12U                                          /*!< IDT GNRL ODT MAP: R1_RD_ODT Bit Offset */
#define IDT_GNRL_ODT_MAP_R1_RD_ODT(regval)            (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< IDT GNRL ODT MAP: R1_RD_ODT Bit Value */

 /* ===== IDT GNRL CA_VREF_CFG Register definition ===== */
#define IDT_GNRL_CA_VREF_CFG_STEP_MASK                    BITS(16,18)                                   /*!< IDT GNRL CA VREF CFG: STEP Bit Mask */
#define IDT_GNRL_CA_VREF_CFG_STEP_OFS                     16U                                          /*!< IDT GNRL CA VREF CFG: STEP Bit Offset */
#define IDT_GNRL_CA_VREF_CFG_STEP(regval)                 (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL CA VREF CFG: STEP Bit Value */
#define IDT_GNRL_CA_VREF_CFG_BEST_WGHT_MASK               BITS(20,25)                                   /*!< IDT GNRL CA VREF CFG: BEST_WGHT Bit Mask */
#define IDT_GNRL_CA_VREF_CFG_BEST_WGHT_OFS                20U                                          /*!< IDT GNRL CA VREF CFG: BEST_WGHT Bit Offset */
#define IDT_GNRL_CA_VREF_CFG_BEST_WGHT(regval)            (BITS(20,25) & ((uint32_t)(regval) << 20))        /*!< IDT GNRL CA VREF CFG: BEST_WGHT Bit Value */
#define IDT_GNRL_CA_VREF_CFG_WIN_WGHT_MASK                BITS(26,31)                                   /*!< IDT GNRL CA VREF CFG: WIN_WGHT Bit Mask */
#define IDT_GNRL_CA_VREF_CFG_WIN_WGHT_OFS                 26U                                          /*!< IDT GNRL CA VREF CFG: WIN_WGHT Bit Offset */
#define IDT_GNRL_CA_VREF_CFG_WIN_WGHT(regval)             (BITS(26,31) & ((uint32_t)(regval) << 26))        /*!< IDT GNRL CA VREF CFG: WIN_WGHT Bit Value */

 /* ===== IDT GNRL F0_VREF_RANGE_CFG Register definition ===== */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ST_PT_MASK           BITS(0,6)                                   /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ST_PT Bit Mask */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ST_PT_OFS            0U                                          /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ST_PT Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ST_PT(regval)        (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ST_PT Bit Value */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ED_PT_MASK           BITS(8,14)                                   /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ED_PT Bit Mask */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ED_PT_OFS            8U                                          /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ED_PT Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_ED_PT(regval)        (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_ED_PT Bit Value */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_CFG_DIS              BIT(15)                                      /*!< If this field is set to 1, the dq vref will not be changed. */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_CFG_DIS_OFS          15U                                          /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_CFG_DIS Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_DQ_VREF_CFG_DIS_VAL(regval)      (BIT(15) & ((uint32_t)(regval) << 15))        /*!< IDT GNRL F0 VREF RANGE CFG: DQ_VREF_CFG_DIS Bit Value */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ST_PT_MASK           BITS(16,22)                                   /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ST_PT Bit Mask */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ST_PT_OFS            16U                                          /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ST_PT Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ST_PT(regval)        (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ST_PT Bit Value */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ED_PT_MASK           BITS(24,30)                                   /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ED_PT Bit Mask */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ED_PT_OFS            24U                                          /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ED_PT Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_ED_PT(regval)        (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_ED_PT Bit Value */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_CFG_DIS              BIT(31)                                      /*!< If this field is set to 1, the ca vref will not be changed. */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_CFG_DIS_OFS          31U                                          /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_CFG_DIS Bit Offset */
#define IDT_GNRL_F0_VREF_RANGE_CFG_CA_VREF_CFG_DIS_VAL(regval)      (BIT(31) & ((uint32_t)(regval) << 31))        /*!< IDT GNRL F0 VREF RANGE CFG: CA_VREF_CFG_DIS Bit Value */

 /* ===== IDT GNRL F1_VREF_RANGE_CFG Register definition ===== */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ST_PT_MASK           BITS(0,6)                                   /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ST_PT Bit Mask */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ST_PT_OFS            0U                                          /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ST_PT Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ST_PT(regval)        (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ST_PT Bit Value */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ED_PT_MASK           BITS(8,14)                                   /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ED_PT Bit Mask */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ED_PT_OFS            8U                                          /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ED_PT Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_ED_PT(regval)        (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_ED_PT Bit Value */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_CFG_DIS              BIT(15)                                      /*!< If this field is set to 1, the dq vref will not be changed. */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_CFG_DIS_OFS          15U                                          /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_CFG_DIS Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_DQ_VREF_CFG_DIS_VAL(regval)      (BIT(15) & ((uint32_t)(regval) << 15))        /*!< IDT GNRL F1 VREF RANGE CFG: DQ_VREF_CFG_DIS Bit Value */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ST_PT_MASK           BITS(16,22)                                   /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ST_PT Bit Mask */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ST_PT_OFS            16U                                          /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ST_PT Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ST_PT(regval)        (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ST_PT Bit Value */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ED_PT_MASK           BITS(24,30)                                   /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ED_PT Bit Mask */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ED_PT_OFS            24U                                          /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ED_PT Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_ED_PT(regval)        (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_ED_PT Bit Value */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_CFG_DIS              BIT(31)                                      /*!< If this field is set to 1, the ca vref will not be changed. */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_CFG_DIS_OFS          31U                                          /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_CFG_DIS Bit Offset */
#define IDT_GNRL_F1_VREF_RANGE_CFG_CA_VREF_CFG_DIS_VAL(regval)      (BIT(31) & ((uint32_t)(regval) << 31))        /*!< IDT GNRL F1 VREF RANGE CFG: CA_VREF_CFG_DIS Bit Value */

 /* ===== IDT GNRL RETRAIN_CFG Register definition ===== */
#define IDT_GNRL_RETRAIN_CFG_PHYMSTR_EN                   BIT(0)                                      /*!< 1 - Enable periodically retrain via PHY master interface 0 - Disable periodically retrain via PHY master interface */
#define IDT_GNRL_RETRAIN_CFG_PHYMSTR_EN_OFS               0U                                          /*!< IDT GNRL RETRAIN CFG: PHYMSTR_EN Bit Offset */
#define IDT_GNRL_RETRAIN_CFG_PHYMSTR_EN_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT GNRL RETRAIN CFG: PHYMSTR_EN Bit Value */
#define IDT_GNRL_RETRAIN_CFG_FC_RETRAIN_EN                BIT(1)                                      /*!< 1 - Enable retrain when changing frequency under mission mode. 0 - Disable retrain when changing frequency under mission mode. */
#define IDT_GNRL_RETRAIN_CFG_FC_RETRAIN_EN_OFS            1U                                          /*!< IDT GNRL RETRAIN CFG: FC_RETRAIN_EN Bit Offset */
#define IDT_GNRL_RETRAIN_CFG_FC_RETRAIN_EN_VAL(regval)        (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT GNRL RETRAIN CFG: FC_RETRAIN_EN Bit Value */
#define IDT_GNRL_RETRAIN_CFG_SW_TRG                       BIT(4)                                      /*!< Setting this field to 1 to trigger dfi_phymstr_req immediately. Note: The hardware automatically clears this bit at the next clock cycle. */
#define IDT_GNRL_RETRAIN_CFG_SW_TRG_OFS                   4U                                          /*!< IDT GNRL RETRAIN CFG: SW_TRG Bit Offset */
#define IDT_GNRL_RETRAIN_CFG_SW_TRG_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< IDT GNRL RETRAIN CFG: SW_TRG Bit Value */

 /* ===== IDT GNRL IDT_LVL_STATUS Register definition ===== */
#define IDT_GNRL_IDT_LVL_STATUS_R0_WRLVL_ERR                 BIT(0)                                      /*!< Indicate write leveling for rank 0 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R0_RDLVL_GATE_ERR            BIT(1)                                      /*!< Indicate read gate training for rank 0 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R0_RDLVL_ERR                 BIT(2)                                      /*!< Indicate read data eye training for rank 0 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R0_WDQLVL_ERR                BITS(3,4)
#define IDT_GNRL_IDT_LVL_STATUS_R0_CALVL_ERR                 BITS(5,6)
#define IDT_GNRL_IDT_LVL_STATUS_CATR_ERR                     BIT(7)                                      /*!< Indicate LPDDR4 CATR has error. */
#define IDT_GNRL_IDT_LVL_STATUS_R1_WRLVL_ERR                 BIT(8)                                      /*!< Indicate write leveling for rank 1 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R1_RDLVL_GATE_ERR            BIT(9)                                      /*!< Indicate read gate training for rank 1 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R1_RDLVL_ERR                 BIT(10)                                      /*!< Indicate read data eye training for rank 1 is timeout if asserted. */
#define IDT_GNRL_IDT_LVL_STATUS_R1_WDQLVL_ERR                BITS(11,12)
#define IDT_GNRL_IDT_LVL_STATUS_R1_CALVL_ERR                 BITS(13,14)

 /* ===== IDT OBS CFG Register definition ===== */
#define IDT_OBS_CFG_DDR_INIT_OBS_SEL             BIT(0)                                      /*!< N/A */
#define IDT_OBS_CFG_DDR_INIT_OBS_SEL_OFS         0U                                          /*!< IDT OBS CFG: DDR_INIT_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_DDR_INIT_OBS_SEL_VAL(regval)     (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT OBS CFG: DDR_INIT_OBS_SEL Bit Value */
#define IDT_OBS_CFG_FC_CTRL_OBS_SEL              BIT(1)                                      /*!< N/A */
#define IDT_OBS_CFG_FC_CTRL_OBS_SEL_OFS          1U                                          /*!< IDT OBS CFG: FC_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_FC_CTRL_OBS_SEL_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT OBS CFG: FC_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_WRLVL_CTRL_OBS_SEL           BIT(2)                                      /*!< N/A */
#define IDT_OBS_CFG_WRLVL_CTRL_OBS_SEL_OFS       2U                                          /*!< IDT OBS CFG: WRLVL_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_WRLVL_CTRL_OBS_SEL_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2))        /*!< IDT OBS CFG: WRLVL_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_RDLVL_CTRL_OBS_SEL           BIT(3)                                      /*!< N/A */
#define IDT_OBS_CFG_RDLVL_CTRL_OBS_SEL_OFS       3U                                          /*!< IDT OBS CFG: RDLVL_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_RDLVL_CTRL_OBS_SEL_VAL(regval)   (BIT(3) & ((uint32_t)(regval) << 3))        /*!< IDT OBS CFG: RDLVL_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_WDQLVL_CTRL_OBS_SEL_MASK     BITS(4,5)                                   /*!< IDT OBS CFG: WDQLVL_CTRL_OBS_SEL Bit Mask */
#define IDT_OBS_CFG_WDQLVL_CTRL_OBS_SEL_OFS      4U                                          /*!< IDT OBS CFG: WDQLVL_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_WDQLVL_CTRL_OBS_SEL(regval)  (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< IDT OBS CFG: WDQLVL_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_CALVL_CTRL_OBS_SEL_MASK      BITS(8,9)                                   /*!< IDT OBS CFG: CALVL_CTRL_OBS_SEL Bit Mask */
#define IDT_OBS_CFG_CALVL_CTRL_OBS_SEL_OFS       8U                                          /*!< IDT OBS CFG: CALVL_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_CALVL_CTRL_OBS_SEL(regval)   (BITS(8,9) & ((uint32_t)(regval) << 8))        /*!< IDT OBS CFG: CALVL_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_PMI_CTRL_OBS_SEL             BIT(16)                                      /*!< N/A */
#define IDT_OBS_CFG_PMI_CTRL_OBS_SEL_OFS         16U                                          /*!< IDT OBS CFG: PMI_CTRL_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_PMI_CTRL_OBS_SEL_VAL(regval)     (BIT(16) & ((uint32_t)(regval) << 16))        /*!< IDT OBS CFG: PMI_CTRL_OBS_SEL Bit Value */
#define IDT_OBS_CFG_MBIST_OBS_SEL_MASK           BITS(20,21)                                   /*!< IDT OBS CFG: MBIST_OBS_SEL Bit Mask */
#define IDT_OBS_CFG_MBIST_OBS_SEL_OFS            20U                                          /*!< IDT OBS CFG: MBIST_OBS_SEL Bit Offset */
#define IDT_OBS_CFG_MBIST_OBS_SEL(regval)        (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< IDT OBS CFG: MBIST_OBS_SEL Bit Value */

 /* ===== IDT OBS DDR_INIT_OBS Register definition ===== */
#define IDT_OBS_DDR_INIT_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS MR_SEQR_OBS Register definition ===== */
#define IDT_OBS_MR_SEQR_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS WRLVL_CTRL_OBS Register definition ===== */
#define IDT_OBS_WRLVL_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS RDLVL_CTRL_OBS Register definition ===== */
#define IDT_OBS_RDLVL_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS WDQLVL_CTRL_OBS Register definition ===== */
#define IDT_OBS_WDQLVL_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS CALVL_CTRL_OBS Register definition ===== */
#define IDT_OBS_CALVL_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS PMI_CTRL_OBS Register definition ===== */
#define IDT_OBS_PMI_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS GLB_CTRL_OBS Register definition ===== */
#define IDT_OBS_GLB_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS FC_CTRL_OBS Register definition ===== */
#define IDT_OBS_FC_CTRL_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS DFS_HDSHK_OBS Register definition ===== */
#define IDT_OBS_DFS_HDSHK_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS REFM_OBS Register definition ===== */
#define IDT_OBS_REFM_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS RSM_OBS Register definition ===== */
#define IDT_OBS_RSM_OBS_OBS                          BITS(0,31)

 /* ===== IDT OBS MBIST_OBS Register definition ===== */
#define IDT_OBS_MBIST_OBS_OBS                          BITS(0,31)

 /* ===== IDT MBIST MBIST_CTRL Register definition ===== */
#define IDT_MBIST_MBIST_CTRL_EN                           BIT(0)                                      /*!< Set this bit to enable mbist mode. */
#define IDT_MBIST_MBIST_CTRL_EN_OFS                       0U                                          /*!< IDT MBIST MBIST CTRL: EN Bit Offset */
#define IDT_MBIST_MBIST_CTRL_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT MBIST MBIST CTRL: EN Bit Value */
#define IDT_MBIST_MBIST_CTRL_GO                           BIT(1)                                      /*!< Set this bit to start mbist. Note: MBIST_CTRL.en must be asserted prior to asserting MBIST_CTRL.go. */
#define IDT_MBIST_MBIST_CTRL_GO_OFS                       1U                                          /*!< IDT MBIST MBIST CTRL: GO Bit Offset */
#define IDT_MBIST_MBIST_CTRL_GO_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT MBIST MBIST CTRL: GO Bit Value */
#define IDT_MBIST_MBIST_CTRL_FREE_RUN                     BIT(4)                                      /*!< 0 - Run specific pattern once and then assert done. 1 - Repeat specific pattern until de-asserting MBIST_CTRL.go or error occurs. */
#define IDT_MBIST_MBIST_CTRL_FREE_RUN_OFS                 4U                                          /*!< IDT MBIST MBIST CTRL: FREE_RUN Bit Offset */
#define IDT_MBIST_MBIST_CTRL_FREE_RUN_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< IDT MBIST MBIST CTRL: FREE_RUN Bit Value */

 /* ===== IDT MBIST MBIST_ADDR0 Register definition ===== */
#define IDT_MBIST_MBIST_ADDR0_MIN_CS_MASK                  BITS(0,1)                                   /*!< IDT MBIST MBIST ADDR0: MIN_CS Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MIN_CS_OFS                   0U                                          /*!< IDT MBIST MBIST ADDR0: MIN_CS Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MIN_CS(regval)               (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< IDT MBIST MBIST ADDR0: MIN_CS Bit Value */
#define IDT_MBIST_MBIST_ADDR0_MIN_BG_MASK                  BITS(4,5)                                   /*!< IDT MBIST MBIST ADDR0: MIN_BG Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MIN_BG_OFS                   4U                                          /*!< IDT MBIST MBIST ADDR0: MIN_BG Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MIN_BG(regval)               (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< IDT MBIST MBIST ADDR0: MIN_BG Bit Value */
#define IDT_MBIST_MBIST_ADDR0_MIN_BANK_MASK                BITS(8,10)                                   /*!< IDT MBIST MBIST ADDR0: MIN_BANK Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MIN_BANK_OFS                 8U                                          /*!< IDT MBIST MBIST ADDR0: MIN_BANK Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MIN_BANK(regval)             (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< IDT MBIST MBIST ADDR0: MIN_BANK Bit Value */
#define IDT_MBIST_MBIST_ADDR0_MAX_CS_MASK                  BITS(16,17)                                   /*!< IDT MBIST MBIST ADDR0: MAX_CS Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MAX_CS_OFS                   16U                                          /*!< IDT MBIST MBIST ADDR0: MAX_CS Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MAX_CS(regval)               (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< IDT MBIST MBIST ADDR0: MAX_CS Bit Value */
#define IDT_MBIST_MBIST_ADDR0_MAX_BG_MASK                  BITS(20,21)                                   /*!< IDT MBIST MBIST ADDR0: MAX_BG Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MAX_BG_OFS                   20U                                          /*!< IDT MBIST MBIST ADDR0: MAX_BG Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MAX_BG(regval)               (BITS(20,21) & ((uint32_t)(regval) << 20))        /*!< IDT MBIST MBIST ADDR0: MAX_BG Bit Value */
#define IDT_MBIST_MBIST_ADDR0_MAX_BANK_MASK                BITS(24,26)                                   /*!< IDT MBIST MBIST ADDR0: MAX_BANK Bit Mask */
#define IDT_MBIST_MBIST_ADDR0_MAX_BANK_OFS                 24U                                          /*!< IDT MBIST MBIST ADDR0: MAX_BANK Bit Offset */
#define IDT_MBIST_MBIST_ADDR0_MAX_BANK(regval)             (BITS(24,26) & ((uint32_t)(regval) << 24))        /*!< IDT MBIST MBIST ADDR0: MAX_BANK Bit Value */

 /* ===== IDT MBIST MBIST_ADDR1 Register definition ===== */
#define IDT_MBIST_MBIST_ADDR1_MIN_ROW_MASK                 BITS(0,18)                                   /*!< IDT MBIST MBIST ADDR1: MIN_ROW Bit Mask */
#define IDT_MBIST_MBIST_ADDR1_MIN_ROW_OFS                  0U                                          /*!< IDT MBIST MBIST ADDR1: MIN_ROW Bit Offset */
#define IDT_MBIST_MBIST_ADDR1_MIN_ROW(regval)              (BITS(0,18) & ((uint32_t)(regval) << 0))        /*!< IDT MBIST MBIST ADDR1: MIN_ROW Bit Value */
#define IDT_MBIST_MBIST_ADDR1_MIN_COL_MASK                 BITS(19,27)                                   /*!< IDT MBIST MBIST ADDR1: MIN_COL Bit Mask */
#define IDT_MBIST_MBIST_ADDR1_MIN_COL_OFS                  19U                                          /*!< IDT MBIST MBIST ADDR1: MIN_COL Bit Offset */
#define IDT_MBIST_MBIST_ADDR1_MIN_COL(regval)              (BITS(19,27) & ((uint32_t)(regval) << 19))        /*!< IDT MBIST MBIST ADDR1: MIN_COL Bit Value */

 /* ===== IDT MBIST MBIST_ADDR2 Register definition ===== */
#define IDT_MBIST_MBIST_ADDR2_MAX_ROW_MASK                 BITS(0,18)                                   /*!< IDT MBIST MBIST ADDR2: MAX_ROW Bit Mask */
#define IDT_MBIST_MBIST_ADDR2_MAX_ROW_OFS                  0U                                          /*!< IDT MBIST MBIST ADDR2: MAX_ROW Bit Offset */
#define IDT_MBIST_MBIST_ADDR2_MAX_ROW(regval)              (BITS(0,18) & ((uint32_t)(regval) << 0))        /*!< IDT MBIST MBIST ADDR2: MAX_ROW Bit Value */
#define IDT_MBIST_MBIST_ADDR2_MAX_COL_MASK                 BITS(19,27)                                   /*!< IDT MBIST MBIST ADDR2: MAX_COL Bit Mask */
#define IDT_MBIST_MBIST_ADDR2_MAX_COL_OFS                  19U                                          /*!< IDT MBIST MBIST ADDR2: MAX_COL Bit Offset */
#define IDT_MBIST_MBIST_ADDR2_MAX_COL(regval)              (BITS(19,27) & ((uint32_t)(regval) << 19))        /*!< IDT MBIST MBIST ADDR2: MAX_COL Bit Value */

 /* ===== IDT MBIST MBIST_STATUS Register definition ===== */
#define IDT_MBIST_MBIST_STATUS_DONE                         BIT(0)                                      /*!< 0 - Running 1 - Done */
#define IDT_MBIST_MBIST_STATUS_RESULT                       BIT(1)                                      /*!< 0 - PASS 1 - FAIL */
#define IDT_MBIST_MBIST_STATUS_RD_TIMEOUT                   BIT(2)                                      /*!< Indicates whether the dfi_rddata_valid is timeout. */
#define IDT_MBIST_MBIST_STATUS_EXP_DATA                     BITS(16,23)

 /* ===== IDT MBIST MBIST_FAIL_ADDR0 Register definition ===== */
#define IDT_MBIST_MBIST_FAIL_ADDR0_CS                           BITS(0,1)
#define IDT_MBIST_MBIST_FAIL_ADDR0_BG                           BITS(4,5)
#define IDT_MBIST_MBIST_FAIL_ADDR0_BANK                         BITS(8,10)

 /* ===== IDT MBIST MBIST_FAIL_ADDR1 Register definition ===== */
#define IDT_MBIST_MBIST_FAIL_ADDR1_ROW                          BITS(0,18)
#define IDT_MBIST_MBIST_FAIL_ADDR1_COL                          BITS(19,27)

 /* ===== IDT MBIST MBIST_FAIL_DB0 Register definition ===== */
#define IDT_MBIST_MBIST_FAIL_DB0_DATA                         BITS(0,7)

 /* ===== IDT MBIST MBIST_FAIL_DB1 Register definition ===== */
#define IDT_MBIST_MBIST_FAIL_DB1_DATA                         BITS(0,7)

 /* ===== IDT AF TMG AF_DDR_TMG0 Register definition ===== */
#define IDT_AF_TMG_AF_DDR_TMG0_T_RST_N_X1024_MASK           BITS(0,8)                                   /*!< IDT AF TMG AF DDR TMG0: T_RST_N_X1024 Bit Mask */
#define IDT_AF_TMG_AF_DDR_TMG0_T_RST_N_X1024_OFS            0U                                          /*!< IDT AF TMG AF DDR TMG0: T_RST_N_X1024 Bit Offset */
#define IDT_AF_TMG_AF_DDR_TMG0_T_RST_N_X1024(regval)        (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< IDT AF TMG AF DDR TMG0: T_RST_N_X1024 Bit Value */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQINIT_X32_MASK            BITS(16,23)                                   /*!< IDT AF TMG AF DDR TMG0: T_ZQINIT_X32 Bit Mask */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQINIT_X32_OFS             16U                                          /*!< IDT AF TMG AF DDR TMG0: T_ZQINIT_X32 Bit Offset */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQINIT_X32(regval)         (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT AF TMG AF DDR TMG0: T_ZQINIT_X32 Bit Value */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQLAT_MASK                 BITS(24,29)                                   /*!< IDT AF TMG AF DDR TMG0: T_ZQLAT Bit Mask */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQLAT_OFS                  24U                                          /*!< IDT AF TMG AF DDR TMG0: T_ZQLAT Bit Offset */
#define IDT_AF_TMG_AF_DDR_TMG0_T_ZQLAT(regval)              (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT AF TMG AF DDR TMG0: T_ZQLAT Bit Value */

 /* ===== IDT AF TMG AF_DDR_TMG1 Register definition ===== */
#define IDT_AF_TMG_AF_DDR_TMG1_T_PRE_CKE_X1024_MASK         BITS(0,11)                                   /*!< IDT AF TMG AF DDR TMG1: T_PRE_CKE_X1024 Bit Mask */
#define IDT_AF_TMG_AF_DDR_TMG1_T_PRE_CKE_X1024_OFS          0U                                          /*!< IDT AF TMG AF DDR TMG1: T_PRE_CKE_X1024 Bit Offset */
#define IDT_AF_TMG_AF_DDR_TMG1_T_PRE_CKE_X1024(regval)      (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< IDT AF TMG AF DDR TMG1: T_PRE_CKE_X1024 Bit Value */
#define IDT_AF_TMG_AF_DDR_TMG1_T_POST_CKE_X1024_MASK        BITS(16,25)                                   /*!< IDT AF TMG AF DDR TMG1: T_POST_CKE_X1024 Bit Mask */
#define IDT_AF_TMG_AF_DDR_TMG1_T_POST_CKE_X1024_OFS         16U                                          /*!< IDT AF TMG AF DDR TMG1: T_POST_CKE_X1024 Bit Offset */
#define IDT_AF_TMG_AF_DDR_TMG1_T_POST_CKE_X1024(regval)     (BITS(16,25) & ((uint32_t)(regval) << 16))        /*!< IDT AF TMG AF DDR TMG1: T_POST_CKE_X1024 Bit Value */

 /* ===== IDT AF TMG AF_DFI_TMG0 Register definition ===== */
#define IDT_AF_TMG_AF_DFI_TMG0_T_CTRL_DLY_MASK              BITS(0,3)                                   /*!< IDT AF TMG AF DFI TMG0: T_CTRL_DLY Bit Mask */
#define IDT_AF_TMG_AF_DFI_TMG0_T_CTRL_DLY_OFS               0U                                          /*!< IDT AF TMG AF DFI TMG0: T_CTRL_DLY Bit Offset */
#define IDT_AF_TMG_AF_DFI_TMG0_T_CTRL_DLY(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< IDT AF TMG AF DFI TMG0: T_CTRL_DLY Bit Value */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_DIS_MASK          BITS(8,11)                                   /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_DIS Bit Mask */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_DIS_OFS           8U                                          /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_DIS Bit Offset */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_DIS(regval)       (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_DIS Bit Value */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_EN_MASK           BITS(16,19)                                   /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_EN Bit Mask */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_EN_OFS            16U                                          /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_EN Bit Offset */
#define IDT_AF_TMG_AF_DFI_TMG0_T_DRAM_CLK_EN(regval)        (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT AF TMG AF DFI TMG0: T_DRAM_CLK_EN Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG0 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MRD_MASK                   BITS(0,5)                                   /*!< IDT FX TMG F0 DDR TMG0: T_MRD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MRD_OFS                    0U                                          /*!< IDT FX TMG F0 DDR TMG0: T_MRD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MRD(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG0: T_MRD Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MOD_MASK                   BITS(8,13)                                   /*!< IDT FX TMG F0 DDR TMG0: T_MOD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MOD_OFS                    8U                                          /*!< IDT FX TMG F0 DDR TMG0: T_MOD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG0_T_MOD(regval)                (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DDR TMG0: T_MOD Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RRD_MASK                   BITS(16,21)                                   /*!< IDT FX TMG F0 DDR TMG0: T_RRD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RRD_OFS                    16U                                          /*!< IDT FX TMG F0 DDR TMG0: T_RRD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RRD(regval)                (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DDR TMG0: T_RRD Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RCD_MASK                   BITS(24,29)                                   /*!< IDT FX TMG F0 DDR TMG0: T_RCD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RCD_OFS                    24U                                          /*!< IDT FX TMG F0 DDR TMG0: T_RCD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG0_T_RCD(regval)                (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F0 DDR TMG0: T_RCD Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG1 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RTP_MASK                   BITS(0,5)                                   /*!< IDT FX TMG F0 DDR TMG1: T_RTP Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RTP_OFS                    0U                                          /*!< IDT FX TMG F0 DDR TMG1: T_RTP Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RTP(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG1: T_RTP Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RP_MASK                    BITS(8,13)                                   /*!< IDT FX TMG F0 DDR TMG1: T_RP Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RP_OFS                     8U                                          /*!< IDT FX TMG F0 DDR TMG1: T_RP Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG1_T_RP(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DDR TMG1: T_RP Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD_MASK                   BITS(16,21)                                   /*!< IDT FX TMG F0 DDR TMG1: T_CCD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD_OFS                    16U                                          /*!< IDT FX TMG F0 DDR TMG1: T_CCD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD(regval)                (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DDR TMG1: T_CCD Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD_L_MASK                 BITS(24,29)                                   /*!< IDT FX TMG F0 DDR TMG1: T_CCD_L Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD_L_OFS                  24U                                          /*!< IDT FX TMG F0 DDR TMG1: T_CCD_L Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG1_T_CCD_L(regval)              (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F0 DDR TMG1: T_CCD_L Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG2 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG2_T_ODT_OFF_TO_MRW_MASK        BITS(0,5)                                   /*!< IDT FX TMG F0 DDR TMG2: T_ODT_OFF_TO_MRW Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG2_T_ODT_OFF_TO_MRW_OFS         0U                                          /*!< IDT FX TMG F0 DDR TMG2: T_ODT_OFF_TO_MRW Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG2_T_ODT_OFF_TO_MRW(regval)     (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG2: T_ODT_OFF_TO_MRW Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG2_T_XS_MASK                    BITS(8,17)                                   /*!< IDT FX TMG F0 DDR TMG2: T_XS Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG2_T_XS_OFS                     8U                                          /*!< IDT FX TMG F0 DDR TMG2: T_XS Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG2_T_XS(regval)                 (BITS(8,17) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DDR TMG2: T_XS Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG2_T_DLLK_MASK                  BITS(20,29)                                   /*!< IDT FX TMG F0 DDR TMG2: T_DLLK Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG2_T_DLLK_OFS                   20U                                          /*!< IDT FX TMG F0 DDR TMG2: T_DLLK Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG2_T_DLLK(regval)               (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F0 DDR TMG2: T_DLLK Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG3 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_ENT_MASK              BITS(0,9)                                   /*!< IDT FX TMG F0 DDR TMG3: T_VREF_ENT Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_ENT_OFS               0U                                          /*!< IDT FX TMG F0 DDR TMG3: T_VREF_ENT Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_ENT(regval)           (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG3: T_VREF_ENT Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_EXIT_MASK             BITS(10,19)                                   /*!< IDT FX TMG F0 DDR TMG3: T_VREF_EXIT Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_EXIT_OFS              10U                                          /*!< IDT FX TMG F0 DDR TMG3: T_VREF_EXIT Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_EXIT(regval)          (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F0 DDR TMG3: T_VREF_EXIT Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_DQ_MASK               BITS(20,29)                                   /*!< IDT FX TMG F0 DDR TMG3: T_VREF_DQ Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_DQ_OFS                20U                                          /*!< IDT FX TMG F0 DDR TMG3: T_VREF_DQ Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG3_T_VREF_DQ(regval)            (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F0 DDR TMG3: T_VREF_DQ Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG4 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2RD_MASK                 BITS(0,5)                                   /*!< IDT FX TMG F0 DDR TMG4: T_WR2RD Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2RD_OFS                  0U                                          /*!< IDT FX TMG F0 DDR TMG4: T_WR2RD Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2RD(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG4: T_WR2RD Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2PRE_MASK                BITS(8,13)                                   /*!< IDT FX TMG F0 DDR TMG4: T_WR2PRE Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2PRE_OFS                 8U                                          /*!< IDT FX TMG F0 DDR TMG4: T_WR2PRE Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG4_T_WR2PRE(regval)             (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DDR TMG4: T_WR2PRE Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG4_T_RD2WR_MASK                 BITS(16,21)                                   /*!< IDT FX TMG F0 DDR TMG4: T_RD2WR Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG4_T_RD2WR_OFS                  16U                                          /*!< IDT FX TMG F0 DDR TMG4: T_RD2WR Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG4_T_RD2WR(regval)              (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DDR TMG4: T_RD2WR Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG5 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REFI_X32_MASK              BITS(0,9)                                   /*!< IDT FX TMG F0 DDR TMG5: T_REFI_X32 Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REFI_X32_OFS               0U                                          /*!< IDT FX TMG F0 DDR TMG5: T_REFI_X32 Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REFI_X32(regval)           (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG5: T_REFI_X32 Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG5_T_RFC_MASK                   BITS(10,19)                                   /*!< IDT FX TMG F0 DDR TMG5: T_RFC Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG5_T_RFC_OFS                    10U                                          /*!< IDT FX TMG F0 DDR TMG5: T_RFC Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG5_T_RFC(regval)                (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F0 DDR TMG5: T_RFC Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REF_MARGIN_MASK            BITS(20,29)                                   /*!< IDT FX TMG F0 DDR TMG5: T_REF_MARGIN Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REF_MARGIN_OFS             20U                                          /*!< IDT FX TMG F0 DDR TMG5: T_REF_MARGIN Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG5_T_REF_MARGIN(regval)         (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F0 DDR TMG5: T_REF_MARGIN Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG6 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG6_T_CAENT_MASK                 BITS(0,9)                                   /*!< IDT FX TMG F0 DDR TMG6: T_CAENT Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG6_T_CAENT_OFS                  0U                                          /*!< IDT FX TMG F0 DDR TMG6: T_CAENT Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG6_T_CAENT(regval)              (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG6: T_CAENT Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG6_T_VREF_CA_MASK               BITS(10,19)                                   /*!< IDT FX TMG F0 DDR TMG6: T_VREF_CA Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG6_T_VREF_CA_OFS                10U                                          /*!< IDT FX TMG F0 DDR TMG6: T_VREF_CA Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG6_T_VREF_CA(regval)            (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F0 DDR TMG6: T_VREF_CA Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG6_T_XCBT_MASK                  BITS(20,29)                                   /*!< IDT FX TMG F0 DDR TMG6: T_XCBT Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG6_T_XCBT_OFS                   20U                                          /*!< IDT FX TMG F0 DDR TMG6: T_XCBT Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG6_T_XCBT(regval)               (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F0 DDR TMG6: T_XCBT Bit Value */

 /* ===== IDT FX TMG F0_DDR_TMG7 Register definition ===== */
#define IDT_FX_TMG_F0_DDR_TMG7_T_FC_MASK                    BITS(0,9)                                   /*!< IDT FX TMG F0 DDR TMG7: T_FC Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG7_T_FC_OFS                     0U                                          /*!< IDT FX TMG F0 DDR TMG7: T_FC Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG7_T_FC(regval)                 (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DDR TMG7: T_FC Bit Value */
#define IDT_FX_TMG_F0_DDR_TMG7_T_CKCKEH_MASK                BITS(16,21)                                   /*!< IDT FX TMG F0 DDR TMG7: T_CKCKEH Bit Mask */
#define IDT_FX_TMG_F0_DDR_TMG7_T_CKCKEH_OFS                 16U                                          /*!< IDT FX TMG F0 DDR TMG7: T_CKCKEH Bit Offset */
#define IDT_FX_TMG_F0_DDR_TMG7_T_CKCKEH(regval)             (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DDR TMG7: T_CKCKEH Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG0 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_EN_MASK              BITS(0,6)                                   /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_EN Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_EN_OFS               0U                                          /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_EN Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_EN(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_EN Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_WW_MASK              BITS(8,14)                                   /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_WW Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_WW_OFS               8U                                          /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_WW Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_WW(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_WW Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_MAX Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_MAX_OFS              16U                                          /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_MAX Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG0_T_WRLVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG0: T_WRLVL_MAX Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG1 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_EN_MASK              BITS(0,6)                                   /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_EN Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_EN_OFS               0U                                          /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_EN Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_EN(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_EN Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_RR_MASK              BITS(8,14)                                   /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_RR Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_RR_OFS               8U                                          /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_RR Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_RR(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_RR Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_MAX Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_MAX_OFS              16U                                          /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_MAX Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG1_T_RDLVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG1: T_RDLVL_MAX Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG2 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_EN_MASK             BITS(0,6)                                   /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_EN Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_EN_OFS              0U                                          /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_EN Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_EN(regval)          (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_EN Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_RW_MASK             BITS(8,14)                                   /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_RW Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_RW_OFS              8U                                          /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_RW Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_RW(regval)          (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_RW Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_MAX_MASK            BITS(16,19)                                   /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_MAX Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_MAX_OFS             16U                                          /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_MAX Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG2_T_WDQLVL_MAX(regval)         (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG2: T_WDQLVL_MAX Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG3 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRLAT_MASK             BITS(0,5)                                   /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRLAT Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRLAT_OFS              0U                                          /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRLAT Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRLAT(regval)          (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRLAT Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRDATA_MASK            BITS(8,13)                                   /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRDATA Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRDATA_OFS             8U                                          /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRDATA Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG3_T_PHY_WRDATA(regval)         (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG3: T_PHY_WRDATA Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RDDATA_EN_MASK             BITS(16,21)                                   /*!< IDT FX TMG F0 DFI TMG3: T_RDDATA_EN Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RDDATA_EN_OFS              16U                                          /*!< IDT FX TMG F0 DFI TMG3: T_RDDATA_EN Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RDDATA_EN(regval)          (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG3: T_RDDATA_EN Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RD2VLD_END_MASK            BITS(24,29)                                   /*!< IDT FX TMG F0 DFI TMG3: T_RD2VLD_END Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RD2VLD_END_OFS             24U                                          /*!< IDT FX TMG F0 DFI TMG3: T_RD2VLD_END Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG3_T_RD2VLD_END(regval)         (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F0 DFI TMG3: T_RD2VLD_END Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG4 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_EN_MASK              BITS(0,5)                                   /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_EN Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_EN_OFS               0U                                          /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_EN Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_EN(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_EN Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_DATA_MASK            BITS(8,13)                                   /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_DATA Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_DATA_OFS             8U                                          /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_DATA Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_DATA(regval)         (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_DATA Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_STROBE_MASK          BITS(16,21)                                   /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_STROBE Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_STROBE_OFS           16U                                          /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_STROBE Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG4_T_CALVL_STROBE(regval)       (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG4: T_CALVL_STROBE Bit Value */

 /* ===== IDT FX TMG F0_DFI_TMG5 Register definition ===== */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CC_MASK              BITS(0,6)                                   /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CC Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CC_OFS               0U                                          /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CC Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CC Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CAPTURE_MASK         BITS(8,14)                                   /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CAPTURE Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CAPTURE_OFS          8U                                          /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CAPTURE Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_CAPTURE(regval)      (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_CAPTURE Bit Value */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_MAX Bit Mask */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_MAX_OFS              16U                                          /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_MAX Bit Offset */
#define IDT_FX_TMG_F0_DFI_TMG5_T_CALVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 DFI TMG5: T_CALVL_MAX Bit Value */

 /* ===== IDT FX TMG F0_RETRAIN_TMG Register definition ===== */
#define IDT_FX_TMG_F0_RETRAIN_TMG_MSTR_INTRVL_MASK             BITS(0,4)                                   /*!< IDT FX TMG F0 RETRAIN TMG: MSTR_INTRVL Bit Mask */
#define IDT_FX_TMG_F0_RETRAIN_TMG_MSTR_INTRVL_OFS              0U                                          /*!< IDT FX TMG F0 RETRAIN TMG: MSTR_INTRVL Bit Offset */
#define IDT_FX_TMG_F0_RETRAIN_TMG_MSTR_INTRVL(regval)          (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 RETRAIN TMG: MSTR_INTRVL Bit Value */

 /* ===== IDT FX TMG F0_ODT_TMG Register definition ===== */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_DLY_MASK              BITS(0,5)                                   /*!< IDT FX TMG F0 ODT TMG: WR_ODT_DLY Bit Mask */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_DLY_OFS               0U                                          /*!< IDT FX TMG F0 ODT TMG: WR_ODT_DLY Bit Offset */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_DLY(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F0 ODT TMG: WR_ODT_DLY Bit Value */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_HOLD_MASK             BITS(8,11)                                   /*!< IDT FX TMG F0 ODT TMG: WR_ODT_HOLD Bit Mask */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_HOLD_OFS              8U                                          /*!< IDT FX TMG F0 ODT TMG: WR_ODT_HOLD Bit Offset */
#define IDT_FX_TMG_F0_ODT_TMG_WR_ODT_HOLD(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F0 ODT TMG: WR_ODT_HOLD Bit Value */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_DLY_MASK              BITS(16,21)                                   /*!< IDT FX TMG F0 ODT TMG: RD_ODT_DLY Bit Mask */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_DLY_OFS               16U                                          /*!< IDT FX TMG F0 ODT TMG: RD_ODT_DLY Bit Offset */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_DLY(regval)           (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F0 ODT TMG: RD_ODT_DLY Bit Value */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_HOLD_MASK             BITS(24,27)                                   /*!< IDT FX TMG F0 ODT TMG: RD_ODT_HOLD Bit Mask */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_HOLD_OFS              24U                                          /*!< IDT FX TMG F0 ODT TMG: RD_ODT_HOLD Bit Offset */
#define IDT_FX_TMG_F0_ODT_TMG_RD_ODT_HOLD(regval)          (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F0 ODT TMG: RD_ODT_HOLD Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG0 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MRD_MASK                   BITS(0,5)                                   /*!< IDT FX TMG F1 DDR TMG0: T_MRD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MRD_OFS                    0U                                          /*!< IDT FX TMG F1 DDR TMG0: T_MRD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MRD(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG0: T_MRD Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MOD_MASK                   BITS(8,13)                                   /*!< IDT FX TMG F1 DDR TMG0: T_MOD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MOD_OFS                    8U                                          /*!< IDT FX TMG F1 DDR TMG0: T_MOD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG0_T_MOD(regval)                (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DDR TMG0: T_MOD Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RRD_MASK                   BITS(16,21)                                   /*!< IDT FX TMG F1 DDR TMG0: T_RRD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RRD_OFS                    16U                                          /*!< IDT FX TMG F1 DDR TMG0: T_RRD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RRD(regval)                (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DDR TMG0: T_RRD Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RCD_MASK                   BITS(24,29)                                   /*!< IDT FX TMG F1 DDR TMG0: T_RCD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RCD_OFS                    24U                                          /*!< IDT FX TMG F1 DDR TMG0: T_RCD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG0_T_RCD(regval)                (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F1 DDR TMG0: T_RCD Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG1 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RTP_MASK                   BITS(0,5)                                   /*!< IDT FX TMG F1 DDR TMG1: T_RTP Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RTP_OFS                    0U                                          /*!< IDT FX TMG F1 DDR TMG1: T_RTP Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RTP(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG1: T_RTP Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RP_MASK                    BITS(8,13)                                   /*!< IDT FX TMG F1 DDR TMG1: T_RP Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RP_OFS                     8U                                          /*!< IDT FX TMG F1 DDR TMG1: T_RP Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG1_T_RP(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DDR TMG1: T_RP Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD_MASK                   BITS(16,21)                                   /*!< IDT FX TMG F1 DDR TMG1: T_CCD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD_OFS                    16U                                          /*!< IDT FX TMG F1 DDR TMG1: T_CCD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD(regval)                (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DDR TMG1: T_CCD Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD_L_MASK                 BITS(24,29)                                   /*!< IDT FX TMG F1 DDR TMG1: T_CCD_L Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD_L_OFS                  24U                                          /*!< IDT FX TMG F1 DDR TMG1: T_CCD_L Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG1_T_CCD_L(regval)              (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F1 DDR TMG1: T_CCD_L Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG2 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG2_T_ODT_OFF_TO_MRW_MASK        BITS(0,5)                                   /*!< IDT FX TMG F1 DDR TMG2: T_ODT_OFF_TO_MRW Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG2_T_ODT_OFF_TO_MRW_OFS         0U                                          /*!< IDT FX TMG F1 DDR TMG2: T_ODT_OFF_TO_MRW Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG2_T_ODT_OFF_TO_MRW(regval)     (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG2: T_ODT_OFF_TO_MRW Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG2_T_XS_MASK                    BITS(8,17)                                   /*!< IDT FX TMG F1 DDR TMG2: T_XS Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG2_T_XS_OFS                     8U                                          /*!< IDT FX TMG F1 DDR TMG2: T_XS Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG2_T_XS(regval)                 (BITS(8,17) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DDR TMG2: T_XS Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG2_T_DLLK_MASK                  BITS(20,29)                                   /*!< IDT FX TMG F1 DDR TMG2: T_DLLK Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG2_T_DLLK_OFS                   20U                                          /*!< IDT FX TMG F1 DDR TMG2: T_DLLK Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG2_T_DLLK(regval)               (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F1 DDR TMG2: T_DLLK Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG3 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_ENT_MASK              BITS(0,9)                                   /*!< IDT FX TMG F1 DDR TMG3: T_VREF_ENT Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_ENT_OFS               0U                                          /*!< IDT FX TMG F1 DDR TMG3: T_VREF_ENT Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_ENT(regval)           (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG3: T_VREF_ENT Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_EXIT_MASK             BITS(10,19)                                   /*!< IDT FX TMG F1 DDR TMG3: T_VREF_EXIT Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_EXIT_OFS              10U                                          /*!< IDT FX TMG F1 DDR TMG3: T_VREF_EXIT Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_EXIT(regval)          (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F1 DDR TMG3: T_VREF_EXIT Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_DQ_MASK               BITS(20,29)                                   /*!< IDT FX TMG F1 DDR TMG3: T_VREF_DQ Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_DQ_OFS                20U                                          /*!< IDT FX TMG F1 DDR TMG3: T_VREF_DQ Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG3_T_VREF_DQ(regval)            (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F1 DDR TMG3: T_VREF_DQ Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG4 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2RD_MASK                 BITS(0,5)                                   /*!< IDT FX TMG F1 DDR TMG4: T_WR2RD Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2RD_OFS                  0U                                          /*!< IDT FX TMG F1 DDR TMG4: T_WR2RD Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2RD(regval)              (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG4: T_WR2RD Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2PRE_MASK                BITS(8,13)                                   /*!< IDT FX TMG F1 DDR TMG4: T_WR2PRE Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2PRE_OFS                 8U                                          /*!< IDT FX TMG F1 DDR TMG4: T_WR2PRE Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG4_T_WR2PRE(regval)             (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DDR TMG4: T_WR2PRE Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG4_T_RD2WR_MASK                 BITS(16,21)                                   /*!< IDT FX TMG F1 DDR TMG4: T_RD2WR Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG4_T_RD2WR_OFS                  16U                                          /*!< IDT FX TMG F1 DDR TMG4: T_RD2WR Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG4_T_RD2WR(regval)              (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DDR TMG4: T_RD2WR Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG5 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REFI_X32_MASK              BITS(0,9)                                   /*!< IDT FX TMG F1 DDR TMG5: T_REFI_X32 Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REFI_X32_OFS               0U                                          /*!< IDT FX TMG F1 DDR TMG5: T_REFI_X32 Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REFI_X32(regval)           (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG5: T_REFI_X32 Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG5_T_RFC_MASK                   BITS(10,19)                                   /*!< IDT FX TMG F1 DDR TMG5: T_RFC Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG5_T_RFC_OFS                    10U                                          /*!< IDT FX TMG F1 DDR TMG5: T_RFC Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG5_T_RFC(regval)                (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F1 DDR TMG5: T_RFC Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REF_MARGIN_MASK            BITS(20,29)                                   /*!< IDT FX TMG F1 DDR TMG5: T_REF_MARGIN Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REF_MARGIN_OFS             20U                                          /*!< IDT FX TMG F1 DDR TMG5: T_REF_MARGIN Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG5_T_REF_MARGIN(regval)         (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F1 DDR TMG5: T_REF_MARGIN Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG6 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG6_T_CAENT_MASK                 BITS(0,9)                                   /*!< IDT FX TMG F1 DDR TMG6: T_CAENT Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG6_T_CAENT_OFS                  0U                                          /*!< IDT FX TMG F1 DDR TMG6: T_CAENT Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG6_T_CAENT(regval)              (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG6: T_CAENT Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG6_T_VREF_CA_MASK               BITS(10,19)                                   /*!< IDT FX TMG F1 DDR TMG6: T_VREF_CA Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG6_T_VREF_CA_OFS                10U                                          /*!< IDT FX TMG F1 DDR TMG6: T_VREF_CA Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG6_T_VREF_CA(regval)            (BITS(10,19) & ((uint32_t)(regval) << 10))        /*!< IDT FX TMG F1 DDR TMG6: T_VREF_CA Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG6_T_XCBT_MASK                  BITS(20,29)                                   /*!< IDT FX TMG F1 DDR TMG6: T_XCBT Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG6_T_XCBT_OFS                   20U                                          /*!< IDT FX TMG F1 DDR TMG6: T_XCBT Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG6_T_XCBT(regval)               (BITS(20,29) & ((uint32_t)(regval) << 20))        /*!< IDT FX TMG F1 DDR TMG6: T_XCBT Bit Value */

 /* ===== IDT FX TMG F1_DDR_TMG7 Register definition ===== */
#define IDT_FX_TMG_F1_DDR_TMG7_T_FC_MASK                    BITS(0,9)                                   /*!< IDT FX TMG F1 DDR TMG7: T_FC Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG7_T_FC_OFS                     0U                                          /*!< IDT FX TMG F1 DDR TMG7: T_FC Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG7_T_FC(regval)                 (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DDR TMG7: T_FC Bit Value */
#define IDT_FX_TMG_F1_DDR_TMG7_T_CKCKEH_MASK                BITS(16,21)                                   /*!< IDT FX TMG F1 DDR TMG7: T_CKCKEH Bit Mask */
#define IDT_FX_TMG_F1_DDR_TMG7_T_CKCKEH_OFS                 16U                                          /*!< IDT FX TMG F1 DDR TMG7: T_CKCKEH Bit Offset */
#define IDT_FX_TMG_F1_DDR_TMG7_T_CKCKEH(regval)             (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DDR TMG7: T_CKCKEH Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG0 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_EN_MASK              BITS(0,6)                                   /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_EN Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_EN_OFS               0U                                          /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_EN Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_EN(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_EN Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_WW_MASK              BITS(8,14)                                   /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_WW Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_WW_OFS               8U                                          /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_WW Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_WW(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_WW Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_MAX Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_MAX_OFS              16U                                          /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_MAX Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG0_T_WRLVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG0: T_WRLVL_MAX Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG1 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_EN_MASK              BITS(0,6)                                   /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_EN Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_EN_OFS               0U                                          /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_EN Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_EN(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_EN Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_RR_MASK              BITS(8,14)                                   /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_RR Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_RR_OFS               8U                                          /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_RR Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_RR(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_RR Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_MAX Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_MAX_OFS              16U                                          /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_MAX Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG1_T_RDLVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG1: T_RDLVL_MAX Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG2 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_EN_MASK             BITS(0,6)                                   /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_EN Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_EN_OFS              0U                                          /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_EN Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_EN(regval)          (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_EN Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_RW_MASK             BITS(8,14)                                   /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_RW Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_RW_OFS              8U                                          /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_RW Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_RW(regval)          (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_RW Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_MAX_MASK            BITS(16,19)                                   /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_MAX Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_MAX_OFS             16U                                          /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_MAX Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG2_T_WDQLVL_MAX(regval)         (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG2: T_WDQLVL_MAX Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG3 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRLAT_MASK             BITS(0,5)                                   /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRLAT Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRLAT_OFS              0U                                          /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRLAT Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRLAT(regval)          (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRLAT Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRDATA_MASK            BITS(8,13)                                   /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRDATA Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRDATA_OFS             8U                                          /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRDATA Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG3_T_PHY_WRDATA(regval)         (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG3: T_PHY_WRDATA Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RDDATA_EN_MASK             BITS(16,21)                                   /*!< IDT FX TMG F1 DFI TMG3: T_RDDATA_EN Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RDDATA_EN_OFS              16U                                          /*!< IDT FX TMG F1 DFI TMG3: T_RDDATA_EN Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RDDATA_EN(regval)          (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG3: T_RDDATA_EN Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RD2VLD_END_MASK            BITS(24,29)                                   /*!< IDT FX TMG F1 DFI TMG3: T_RD2VLD_END Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RD2VLD_END_OFS             24U                                          /*!< IDT FX TMG F1 DFI TMG3: T_RD2VLD_END Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG3_T_RD2VLD_END(regval)         (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F1 DFI TMG3: T_RD2VLD_END Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG4 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_EN_MASK              BITS(0,5)                                   /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_EN Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_EN_OFS               0U                                          /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_EN Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_EN(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_EN Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_DATA_MASK            BITS(8,13)                                   /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_DATA Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_DATA_OFS             8U                                          /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_DATA Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_DATA(regval)         (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_DATA Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_STROBE_MASK          BITS(16,21)                                   /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_STROBE Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_STROBE_OFS           16U                                          /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_STROBE Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG4_T_CALVL_STROBE(regval)       (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG4: T_CALVL_STROBE Bit Value */

 /* ===== IDT FX TMG F1_DFI_TMG5 Register definition ===== */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CC_MASK              BITS(0,6)                                   /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CC Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CC_OFS               0U                                          /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CC Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CC Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CAPTURE_MASK         BITS(8,14)                                   /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CAPTURE Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CAPTURE_OFS          8U                                          /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CAPTURE Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_CAPTURE(regval)      (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_CAPTURE Bit Value */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_MAX_MASK             BITS(16,19)                                   /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_MAX Bit Mask */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_MAX_OFS              16U                                          /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_MAX Bit Offset */
#define IDT_FX_TMG_F1_DFI_TMG5_T_CALVL_MAX(regval)          (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 DFI TMG5: T_CALVL_MAX Bit Value */

 /* ===== IDT FX TMG F1_RETRAIN_TMG Register definition ===== */
#define IDT_FX_TMG_F1_RETRAIN_TMG_MSTR_INTRVL_MASK             BITS(0,4)                                   /*!< IDT FX TMG F1 RETRAIN TMG: MSTR_INTRVL Bit Mask */
#define IDT_FX_TMG_F1_RETRAIN_TMG_MSTR_INTRVL_OFS              0U                                          /*!< IDT FX TMG F1 RETRAIN TMG: MSTR_INTRVL Bit Offset */
#define IDT_FX_TMG_F1_RETRAIN_TMG_MSTR_INTRVL(regval)          (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 RETRAIN TMG: MSTR_INTRVL Bit Value */

 /* ===== IDT FX TMG F1_ODT_TMG Register definition ===== */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_DLY_MASK              BITS(0,5)                                   /*!< IDT FX TMG F1 ODT TMG: WR_ODT_DLY Bit Mask */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_DLY_OFS               0U                                          /*!< IDT FX TMG F1 ODT TMG: WR_ODT_DLY Bit Offset */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_DLY(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT FX TMG F1 ODT TMG: WR_ODT_DLY Bit Value */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_HOLD_MASK             BITS(8,11)                                   /*!< IDT FX TMG F1 ODT TMG: WR_ODT_HOLD Bit Mask */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_HOLD_OFS              8U                                          /*!< IDT FX TMG F1 ODT TMG: WR_ODT_HOLD Bit Offset */
#define IDT_FX_TMG_F1_ODT_TMG_WR_ODT_HOLD(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< IDT FX TMG F1 ODT TMG: WR_ODT_HOLD Bit Value */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_DLY_MASK              BITS(16,21)                                   /*!< IDT FX TMG F1 ODT TMG: RD_ODT_DLY Bit Mask */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_DLY_OFS               16U                                          /*!< IDT FX TMG F1 ODT TMG: RD_ODT_DLY Bit Offset */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_DLY(regval)           (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT FX TMG F1 ODT TMG: RD_ODT_DLY Bit Value */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_HOLD_MASK             BITS(24,27)                                   /*!< IDT FX TMG F1 ODT TMG: RD_ODT_HOLD Bit Mask */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_HOLD_OFS              24U                                          /*!< IDT FX TMG F1 ODT TMG: RD_ODT_HOLD Bit Offset */
#define IDT_FX_TMG_F1_ODT_TMG_RD_ODT_HOLD(regval)          (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< IDT FX TMG F1 ODT TMG: RD_ODT_HOLD Bit Value */

 /* ===== IDT FX MR F0_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F0_MR_CFG0_MR0_MASK                     BITS(0,15)                                   /*!< IDT FX MR F0 MR CFG0: MR0 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG0_MR0_OFS                      0U                                          /*!< IDT FX MR F0 MR CFG0: MR0 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG0_MR0(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 MR CFG0: MR0 Bit Value */
#define IDT_FX_MR_F0_MR_CFG0_MR1_MASK                     BITS(16,31)                                   /*!< IDT FX MR F0 MR CFG0: MR1 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG0_MR1_OFS                      16U                                          /*!< IDT FX MR F0 MR CFG0: MR1 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG0_MR1(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 MR CFG0: MR1 Bit Value */

 /* ===== IDT FX MR F0_MR_CFG1 Register definition ===== */
#define IDT_FX_MR_F0_MR_CFG1_MR2_MASK                     BITS(0,15)                                   /*!< IDT FX MR F0 MR CFG1: MR2 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG1_MR2_OFS                      0U                                          /*!< IDT FX MR F0 MR CFG1: MR2 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG1_MR2(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 MR CFG1: MR2 Bit Value */
#define IDT_FX_MR_F0_MR_CFG1_MR3_MASK                     BITS(16,31)                                   /*!< IDT FX MR F0 MR CFG1: MR3 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG1_MR3_OFS                      16U                                          /*!< IDT FX MR F0 MR CFG1: MR3 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG1_MR3(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 MR CFG1: MR3 Bit Value */

 /* ===== IDT FX MR F0_MR_CFG2 Register definition ===== */
#define IDT_FX_MR_F0_MR_CFG2_MR4_MASK                     BITS(0,15)                                   /*!< IDT FX MR F0 MR CFG2: MR4 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG2_MR4_OFS                      0U                                          /*!< IDT FX MR F0 MR CFG2: MR4 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG2_MR4(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 MR CFG2: MR4 Bit Value */
#define IDT_FX_MR_F0_MR_CFG2_MR5_MASK                     BITS(16,31)                                   /*!< IDT FX MR F0 MR CFG2: MR5 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG2_MR5_OFS                      16U                                          /*!< IDT FX MR F0 MR CFG2: MR5 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG2_MR5(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 MR CFG2: MR5 Bit Value */

 /* ===== IDT FX MR F0_MR_CFG3 Register definition ===== */
#define IDT_FX_MR_F0_MR_CFG3_MR6_MASK                     BITS(0,15)                                   /*!< IDT FX MR F0 MR CFG3: MR6 Bit Mask */
#define IDT_FX_MR_F0_MR_CFG3_MR6_OFS                      0U                                          /*!< IDT FX MR F0 MR CFG3: MR6 Bit Offset */
#define IDT_FX_MR_F0_MR_CFG3_MR6(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 MR CFG3: MR6 Bit Value */

 /* ===== IDT FX MR F0_LP34_R0_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR11_MASK                    BITS(0,7)                                   /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR11 Bit Mask */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR11_OFS                     0U                                          /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR11 Bit Offset */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR11(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR11 Bit Value */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR12_MASK                    BITS(8,15)                                   /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR12 Bit Mask */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR12_OFS                     8U                                          /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR12 Bit Offset */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR12(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR12 Bit Value */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR14_MASK                    BITS(16,23)                                   /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR14 Bit Mask */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR14_OFS                     16U                                          /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR14 Bit Offset */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR14(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR14 Bit Value */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR22_MASK                    BITS(24,31)                                   /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR22 Bit Mask */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR22_OFS                     24U                                          /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR22 Bit Offset */
#define IDT_FX_MR_F0_LP34_R0_MR_CFG0_MR22(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT FX MR F0 LP34 R0 MR CFG0: MR22 Bit Value */

 /* ===== IDT FX MR F0_LP34_R1_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR11_MASK                    BITS(0,7)                                   /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR11 Bit Mask */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR11_OFS                     0U                                          /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR11 Bit Offset */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR11(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR11 Bit Value */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR12_MASK                    BITS(8,15)                                   /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR12 Bit Mask */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR12_OFS                     8U                                          /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR12 Bit Offset */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR12(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR12 Bit Value */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR14_MASK                    BITS(16,23)                                   /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR14 Bit Mask */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR14_OFS                     16U                                          /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR14 Bit Offset */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR14(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR14 Bit Value */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR22_MASK                    BITS(24,31)                                   /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR22 Bit Mask */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR22_OFS                     24U                                          /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR22 Bit Offset */
#define IDT_FX_MR_F0_LP34_R1_MR_CFG0_MR22(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT FX MR F0 LP34 R1 MR CFG0: MR22 Bit Value */

 /* ===== IDT FX MR F0_D34_R1_MR_CFG Register definition ===== */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_NOM_MASK                 BITS(0,2)                                   /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_NOM Bit Mask */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_NOM_OFS                  0U                                          /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_NOM Bit Offset */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_NOM(regval)              (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_NOM Bit Value */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_WR_MASK                  BITS(4,6)                                   /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_WR Bit Mask */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_WR_OFS                   4U                                          /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_WR Bit Offset */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_WR(regval)               (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_WR Bit Value */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_PARK_MASK                BITS(8,10)                                   /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_PARK Bit Mask */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_PARK_OFS                 8U                                          /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_PARK Bit Offset */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_RTT_PARK(regval)             (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F0 D34 R1 MR CFG: RTT_PARK Bit Value */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_VREFDQ_MASK                  BITS(16,22)                                   /*!< IDT FX MR F0 D34 R1 MR CFG: VREFDQ Bit Mask */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_VREFDQ_OFS                   16U                                          /*!< IDT FX MR F0 D34 R1 MR CFG: VREFDQ Bit Offset */
#define IDT_FX_MR_F0_D34_R1_MR_CFG_VREFDQ(regval)               (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F0 D34 R1 MR CFG: VREFDQ Bit Value */

 /* ===== IDT FX MR F1_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F1_MR_CFG0_MR0_MASK                     BITS(0,15)                                   /*!< IDT FX MR F1 MR CFG0: MR0 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG0_MR0_OFS                      0U                                          /*!< IDT FX MR F1 MR CFG0: MR0 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG0_MR0(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 MR CFG0: MR0 Bit Value */
#define IDT_FX_MR_F1_MR_CFG0_MR1_MASK                     BITS(16,31)                                   /*!< IDT FX MR F1 MR CFG0: MR1 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG0_MR1_OFS                      16U                                          /*!< IDT FX MR F1 MR CFG0: MR1 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG0_MR1(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 MR CFG0: MR1 Bit Value */

 /* ===== IDT FX MR F1_MR_CFG1 Register definition ===== */
#define IDT_FX_MR_F1_MR_CFG1_MR2_MASK                     BITS(0,15)                                   /*!< IDT FX MR F1 MR CFG1: MR2 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG1_MR2_OFS                      0U                                          /*!< IDT FX MR F1 MR CFG1: MR2 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG1_MR2(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 MR CFG1: MR2 Bit Value */
#define IDT_FX_MR_F1_MR_CFG1_MR3_MASK                     BITS(16,31)                                   /*!< IDT FX MR F1 MR CFG1: MR3 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG1_MR3_OFS                      16U                                          /*!< IDT FX MR F1 MR CFG1: MR3 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG1_MR3(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 MR CFG1: MR3 Bit Value */

 /* ===== IDT FX MR F1_MR_CFG2 Register definition ===== */
#define IDT_FX_MR_F1_MR_CFG2_MR4_MASK                     BITS(0,15)                                   /*!< IDT FX MR F1 MR CFG2: MR4 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG2_MR4_OFS                      0U                                          /*!< IDT FX MR F1 MR CFG2: MR4 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG2_MR4(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 MR CFG2: MR4 Bit Value */
#define IDT_FX_MR_F1_MR_CFG2_MR5_MASK                     BITS(16,31)                                   /*!< IDT FX MR F1 MR CFG2: MR5 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG2_MR5_OFS                      16U                                          /*!< IDT FX MR F1 MR CFG2: MR5 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG2_MR5(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 MR CFG2: MR5 Bit Value */

 /* ===== IDT FX MR F1_MR_CFG3 Register definition ===== */
#define IDT_FX_MR_F1_MR_CFG3_MR6_MASK                     BITS(0,15)                                   /*!< IDT FX MR F1 MR CFG3: MR6 Bit Mask */
#define IDT_FX_MR_F1_MR_CFG3_MR6_OFS                      0U                                          /*!< IDT FX MR F1 MR CFG3: MR6 Bit Offset */
#define IDT_FX_MR_F1_MR_CFG3_MR6(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 MR CFG3: MR6 Bit Value */

 /* ===== IDT FX MR F1_LP34_R0_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR11_MASK                    BITS(0,7)                                   /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR11 Bit Mask */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR11_OFS                     0U                                          /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR11 Bit Offset */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR11(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR11 Bit Value */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR12_MASK                    BITS(8,15)                                   /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR12 Bit Mask */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR12_OFS                     8U                                          /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR12 Bit Offset */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR12(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR12 Bit Value */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR14_MASK                    BITS(16,23)                                   /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR14 Bit Mask */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR14_OFS                     16U                                          /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR14 Bit Offset */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR14(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR14 Bit Value */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR22_MASK                    BITS(24,31)                                   /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR22 Bit Mask */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR22_OFS                     24U                                          /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR22 Bit Offset */
#define IDT_FX_MR_F1_LP34_R0_MR_CFG0_MR22(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT FX MR F1 LP34 R0 MR CFG0: MR22 Bit Value */

 /* ===== IDT FX MR F1_LP34_R1_MR_CFG0 Register definition ===== */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR11_MASK                    BITS(0,7)                                   /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR11 Bit Mask */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR11_OFS                     0U                                          /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR11 Bit Offset */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR11(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR11 Bit Value */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR12_MASK                    BITS(8,15)                                   /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR12 Bit Mask */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR12_OFS                     8U                                          /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR12 Bit Offset */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR12(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR12 Bit Value */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR14_MASK                    BITS(16,23)                                   /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR14 Bit Mask */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR14_OFS                     16U                                          /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR14 Bit Offset */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR14(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR14 Bit Value */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR22_MASK                    BITS(24,31)                                   /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR22 Bit Mask */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR22_OFS                     24U                                          /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR22 Bit Offset */
#define IDT_FX_MR_F1_LP34_R1_MR_CFG0_MR22(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT FX MR F1 LP34 R1 MR CFG0: MR22 Bit Value */

 /* ===== IDT FX MR F1_D34_R1_MR_CFG Register definition ===== */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_NOM_MASK                 BITS(0,2)                                   /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_NOM Bit Mask */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_NOM_OFS                  0U                                          /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_NOM Bit Offset */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_NOM(regval)              (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_NOM Bit Value */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_WR_MASK                  BITS(4,6)                                   /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_WR Bit Mask */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_WR_OFS                   4U                                          /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_WR Bit Offset */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_WR(regval)               (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_WR Bit Value */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_PARK_MASK                BITS(8,10)                                   /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_PARK Bit Mask */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_PARK_OFS                 8U                                          /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_PARK Bit Offset */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_RTT_PARK(regval)             (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< IDT FX MR F1 D34 R1 MR CFG: RTT_PARK Bit Value */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_VREFDQ_MASK                  BITS(16,22)                                   /*!< IDT FX MR F1 D34 R1 MR CFG: VREFDQ Bit Mask */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_VREFDQ_OFS                   16U                                          /*!< IDT FX MR F1 D34 R1 MR CFG: VREFDQ Bit Offset */
#define IDT_FX_MR_F1_D34_R1_MR_CFG_VREFDQ(regval)               (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< IDT FX MR F1 D34 R1 MR CFG: VREFDQ Bit Value */

 /* ===== IDT AF MR AF_MR_CFG0 Register definition ===== */
#define IDT_AF_MR_AF_MR_CFG0_MR13_MASK                    BITS(0,5)                                   /*!< IDT AF MR AF MR CFG0: MR13 Bit Mask */
#define IDT_AF_MR_AF_MR_CFG0_MR13_OFS                     0U                                          /*!< IDT AF MR AF MR CFG0: MR13 Bit Offset */
#define IDT_AF_MR_AF_MR_CFG0_MR13(regval)                 (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT AF MR AF MR CFG0: MR13 Bit Value */

 /* ===== IDT AF MR AF_MR_CFG1 Register definition ===== */
#define IDT_AF_MR_AF_MR_CFG1_MR15_MASK                    BITS(0,7)                                   /*!< IDT AF MR AF MR CFG1: MR15 Bit Mask */
#define IDT_AF_MR_AF_MR_CFG1_MR15_OFS                     0U                                          /*!< IDT AF MR AF MR CFG1: MR15 Bit Offset */
#define IDT_AF_MR_AF_MR_CFG1_MR15(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT AF MR AF MR CFG1: MR15 Bit Value */
#define IDT_AF_MR_AF_MR_CFG1_MR20_MASK                    BITS(8,15)                                   /*!< IDT AF MR AF MR CFG1: MR20 Bit Mask */
#define IDT_AF_MR_AF_MR_CFG1_MR20_OFS                     8U                                          /*!< IDT AF MR AF MR CFG1: MR20 Bit Offset */
#define IDT_AF_MR_AF_MR_CFG1_MR20(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT AF MR AF MR CFG1: MR20 Bit Value */
#define IDT_AF_MR_AF_MR_CFG1_MR32_MASK                    BITS(16,23)                                   /*!< IDT AF MR AF MR CFG1: MR32 Bit Mask */
#define IDT_AF_MR_AF_MR_CFG1_MR32_OFS                     16U                                          /*!< IDT AF MR AF MR CFG1: MR32 Bit Offset */
#define IDT_AF_MR_AF_MR_CFG1_MR32(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT AF MR AF MR CFG1: MR32 Bit Value */
#define IDT_AF_MR_AF_MR_CFG1_MR40_MASK                    BITS(24,31)                                   /*!< IDT AF MR AF MR CFG1: MR40 Bit Mask */
#define IDT_AF_MR_AF_MR_CFG1_MR40_OFS                     24U                                          /*!< IDT AF MR AF MR CFG1: MR40 Bit Offset */
#define IDT_AF_MR_AF_MR_CFG1_MR40(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT AF MR AF MR CFG1: MR40 Bit Value */

 /* ===== IDT AF MR AF_R0_FSP_CFG Register definition ===== */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_OP                       BIT(0)                                      /*!< Indicates the FSP-OP of MR13 for rank 1. Used only for LPDDR4. */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_OP_OFS                   0U                                          /*!< IDT AF MR AF R0 FSP CFG: FSP_OP Bit Offset */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_OP_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT AF MR AF R0 FSP CFG: FSP_OP Bit Value */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_WR                       BIT(1)                                      /*!< Indicates the FSP-WR of MR13 for rank 1. Used only for LPDDR4. */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_WR_OFS                   1U                                          /*!< IDT AF MR AF R0 FSP CFG: FSP_WR Bit Offset */
#define IDT_AF_MR_AF_R0_FSP_CFG_FSP_WR_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT AF MR AF R0 FSP CFG: FSP_WR Bit Value */

 /* ===== IDT AF MR AF_R1_FSP_CFG Register definition ===== */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_OP                       BIT(0)                                      /*!< Indicates the FSP-OP of MR13 for rank 1. Used only for LPDDR4. */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_OP_OFS                   0U                                          /*!< IDT AF MR AF R1 FSP CFG: FSP_OP Bit Offset */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_OP_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< IDT AF MR AF R1 FSP CFG: FSP_OP Bit Value */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_WR                       BIT(1)                                      /*!< Indicates the FSP-WR of MR13 for rank 1. Used only for LPDDR4. */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_WR_OFS                   1U                                          /*!< IDT AF MR AF R1 FSP CFG: FSP_WR Bit Offset */
#define IDT_AF_MR_AF_R1_FSP_CFG_FSP_WR_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< IDT AF MR AF R1 FSP CFG: FSP_WR Bit Value */

 /* ===== IDT BOOT BOOT_DDR_TMG0 Register definition ===== */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MRD_MASK                   BITS(0,5)                                   /*!< IDT BOOT BOOT DDR TMG0: T_MRD Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MRD_OFS                    0U                                          /*!< IDT BOOT BOOT DDR TMG0: T_MRD Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MRD(regval)                (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT BOOT BOOT DDR TMG0: T_MRD Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MOD_MASK                   BITS(8,13)                                   /*!< IDT BOOT BOOT DDR TMG0: T_MOD Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MOD_OFS                    8U                                          /*!< IDT BOOT BOOT DDR TMG0: T_MOD Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG0_T_MOD(regval)                (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT BOOT BOOT DDR TMG0: T_MOD Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG0_T_CAENT_MASK                 BITS(16,21)                                   /*!< IDT BOOT BOOT DDR TMG0: T_CAENT Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG0_T_CAENT_OFS                  16U                                          /*!< IDT BOOT BOOT DDR TMG0: T_CAENT Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG0_T_CAENT(regval)              (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT BOOT BOOT DDR TMG0: T_CAENT Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG0_T_XCBT_MASK                  BITS(24,29)                                   /*!< IDT BOOT BOOT DDR TMG0: T_XCBT Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG0_T_XCBT_OFS                   24U                                          /*!< IDT BOOT BOOT DDR TMG0: T_XCBT Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG0_T_XCBT(regval)               (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT BOOT BOOT DDR TMG0: T_XCBT Bit Value */

 /* ===== IDT BOOT BOOT_DDR_TMG1 Register definition ===== */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_ENT_MASK              BITS(0,5)                                   /*!< IDT BOOT BOOT DDR TMG1: T_VREF_ENT Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_ENT_OFS               0U                                          /*!< IDT BOOT BOOT DDR TMG1: T_VREF_ENT Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_ENT(regval)           (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT BOOT BOOT DDR TMG1: T_VREF_ENT Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_EXIT_MASK             BITS(8,13)                                   /*!< IDT BOOT BOOT DDR TMG1: T_VREF_EXIT Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_EXIT_OFS              8U                                          /*!< IDT BOOT BOOT DDR TMG1: T_VREF_EXIT Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_EXIT(regval)          (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< IDT BOOT BOOT DDR TMG1: T_VREF_EXIT Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_DQ_MASK               BITS(16,21)                                   /*!< IDT BOOT BOOT DDR TMG1: T_VREF_DQ Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_DQ_OFS                16U                                          /*!< IDT BOOT BOOT DDR TMG1: T_VREF_DQ Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_DQ(regval)            (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT BOOT BOOT DDR TMG1: T_VREF_DQ Bit Value */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_CA_MASK               BITS(24,29)                                   /*!< IDT BOOT BOOT DDR TMG1: T_VREF_CA Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_CA_OFS                24U                                          /*!< IDT BOOT BOOT DDR TMG1: T_VREF_CA Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG1_T_VREF_CA(regval)            (BITS(24,29) & ((uint32_t)(regval) << 24))        /*!< IDT BOOT BOOT DDR TMG1: T_VREF_CA Bit Value */

 /* ===== IDT BOOT BOOT_DDR_TMG2 Register definition ===== */
#define IDT_BOOT_BOOT_DDR_TMG2_T_FC_MASK                    BITS(0,5)                                   /*!< IDT BOOT BOOT DDR TMG2: T_FC Bit Mask */
#define IDT_BOOT_BOOT_DDR_TMG2_T_FC_OFS                     0U                                          /*!< IDT BOOT BOOT DDR TMG2: T_FC Bit Offset */
#define IDT_BOOT_BOOT_DDR_TMG2_T_FC(regval)                 (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< IDT BOOT BOOT DDR TMG2: T_FC Bit Value */

 /* ===== IDT BOOT BOOT_DFI_TMG0 Register definition ===== */
#define IDT_BOOT_BOOT_DFI_TMG0_T_RDDATA_EN_MASK             BITS(16,21)                                   /*!< IDT BOOT BOOT DFI TMG0: T_RDDATA_EN Bit Mask */
#define IDT_BOOT_BOOT_DFI_TMG0_T_RDDATA_EN_OFS              16U                                          /*!< IDT BOOT BOOT DFI TMG0: T_RDDATA_EN Bit Offset */
#define IDT_BOOT_BOOT_DFI_TMG0_T_RDDATA_EN(regval)          (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< IDT BOOT BOOT DFI TMG0: T_RDDATA_EN Bit Value */

 /* ===== IDT BOOT BOOT_MR_CFG0 Register definition ===== */
#define IDT_BOOT_BOOT_MR_CFG0_MR1_MASK                     BITS(0,7)                                   /*!< IDT BOOT BOOT MR CFG0: MR1 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG0_MR1_OFS                      0U                                          /*!< IDT BOOT BOOT MR CFG0: MR1 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG0_MR1(regval)                  (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT BOOT BOOT MR CFG0: MR1 Bit Value */
#define IDT_BOOT_BOOT_MR_CFG0_MR2_MASK                     BITS(8,15)                                   /*!< IDT BOOT BOOT MR CFG0: MR2 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG0_MR2_OFS                      8U                                          /*!< IDT BOOT BOOT MR CFG0: MR2 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG0_MR2(regval)                  (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT BOOT BOOT MR CFG0: MR2 Bit Value */
#define IDT_BOOT_BOOT_MR_CFG0_MR3_MASK                     BITS(16,23)                                   /*!< IDT BOOT BOOT MR CFG0: MR3 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG0_MR3_OFS                      16U                                          /*!< IDT BOOT BOOT MR CFG0: MR3 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG0_MR3(regval)                  (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT BOOT BOOT MR CFG0: MR3 Bit Value */

 /* ===== IDT BOOT BOOT_MR_CFG1 Register definition ===== */
#define IDT_BOOT_BOOT_MR_CFG1_MR11_MASK                    BITS(0,7)                                   /*!< IDT BOOT BOOT MR CFG1: MR11 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG1_MR11_OFS                     0U                                          /*!< IDT BOOT BOOT MR CFG1: MR11 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG1_MR11(regval)                 (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< IDT BOOT BOOT MR CFG1: MR11 Bit Value */
#define IDT_BOOT_BOOT_MR_CFG1_MR12_MASK                    BITS(8,15)                                   /*!< IDT BOOT BOOT MR CFG1: MR12 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG1_MR12_OFS                     8U                                          /*!< IDT BOOT BOOT MR CFG1: MR12 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG1_MR12(regval)                 (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< IDT BOOT BOOT MR CFG1: MR12 Bit Value */
#define IDT_BOOT_BOOT_MR_CFG1_MR14_MASK                    BITS(16,23)                                   /*!< IDT BOOT BOOT MR CFG1: MR14 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG1_MR14_OFS                     16U                                          /*!< IDT BOOT BOOT MR CFG1: MR14 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG1_MR14(regval)                 (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< IDT BOOT BOOT MR CFG1: MR14 Bit Value */
#define IDT_BOOT_BOOT_MR_CFG1_MR22_MASK                    BITS(24,31)                                   /*!< IDT BOOT BOOT MR CFG1: MR22 Bit Mask */
#define IDT_BOOT_BOOT_MR_CFG1_MR22_OFS                     24U                                          /*!< IDT BOOT BOOT MR CFG1: MR22 Bit Offset */
#define IDT_BOOT_BOOT_MR_CFG1_MR22(regval)                 (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< IDT BOOT BOOT MR CFG1: MR22 Bit Value */

#define ACS4_AF_AC_GNRL_CFG_OFFSET                                        0x0 /*!< ACS4 general configuration */
#define ACS4_AF_AC_LPBK_CFG_OFFSET                                        0x4 /*!< ACS4 Loop back configuration */
#define ACS4_AF_AC_LPBK_STATUS_OFFSET                                     0x8 /*!< ACS4 Loop back status */
#define ACS4_AF_AC_SW_CTRL_CFG_OFFSET                                     0xc /*!< DBYTE software control configruration */
#define ACS4_AF_AC_PAD_TSEL_OFFSET                                        0x10 /*!< ACS4 PAD TSEL configuration */
#define ACS4_OBS_AC_OBS_CFG_OFFSET                                         0x80 /*!< Reserved for debug */
#define ACS4_OBS_AC_SLV_OBS_OFFSET                                         0x84 /*!< Reserved for debug */
#define ACS4_OBS_AC_LPBK_OBS_OFFSET                                        0x88 /*!< Reserved for debug */
#define ACS4_FX_AC_F0_BIT0_CFG_OFFSET                                     0x100 /*!< ACS4 bit 0 delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT1_CFG_OFFSET                                     0x104 /*!< ACS4 bit 1 delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT2_CFG_OFFSET                                     0x108 /*!< ACS4 bit 2 delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT3_CFG_OFFSET                                     0x10c /*!< ACS4 bit 3 delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_COM_SW_CFG_OFFSET                                   0x110 /*!< ACS4 software mode delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_OFFSET                                  0x120 /*!< ACS4 bit 0 software mode delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_OFFSET                                  0x124 /*!< ACS4 bit 1 software mode delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_OFFSET                                  0x128 /*!< ACS4 bit 2 software mode delay configuration for frequency 0 */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_OFFSET                                  0x12c /*!< ACS4 bit 3 software mode delay configuration for frequency 0 */
#define ACS4_FX_AC_F1_BIT0_CFG_OFFSET                                     0x140 /*!< ACS4 bit 0 delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT1_CFG_OFFSET                                     0x144 /*!< ACS4 bit 1 delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT2_CFG_OFFSET                                     0x148 /*!< ACS4 bit 2 delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT3_CFG_OFFSET                                     0x14c /*!< ACS4 bit 3 delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_COM_SW_CFG_OFFSET                                   0x150 /*!< ACS4 software mode delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_OFFSET                                  0x160 /*!< ACS4 bit 0 software mode delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_OFFSET                                  0x164 /*!< ACS4 bit 1 software mode delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_OFFSET                                  0x168 /*!< ACS4 bit 2 software mode delay configuration for frequency 1 */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_OFFSET                                  0x16c /*!< ACS4 bit 3 software mode delay configuration for frequency 1 */
#define ACS4_BOOT_AC_BOOT_CFG_OFFSET                                        0x200 /*!< LPDDR4 boot configuration */

 /* ===== ACS4 AF AC_GNRL_CFG Register definition ===== */
#define ACS4_AF_AC_GNRL_CFG_BIT_MASK_MASK                BITS(0,3)                                   /*!< ACS4 AF AC GNRL CFG: BIT_MASK Bit Mask */
#define ACS4_AF_AC_GNRL_CFG_BIT_MASK_OFS                 0U                                          /*!< ACS4 AF AC GNRL CFG: BIT_MASK Bit Offset */
#define ACS4_AF_AC_GNRL_CFG_BIT_MASK(regval)             (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< ACS4 AF AC GNRL CFG: BIT_MASK Bit Value */

 /* ===== ACS4 AF AC_LPBK_CFG Register definition ===== */
#define ACS4_AF_AC_LPBK_CFG_EN                           BIT(0)                                      /*!< 1 - Enable loop back mode 0 - Disable loop back mode */
#define ACS4_AF_AC_LPBK_CFG_EN_OFS                       0U                                          /*!< ACS4 AF AC LPBK CFG: EN Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACS4 AF AC LPBK CFG: EN Bit Value */
#define ACS4_AF_AC_LPBK_CFG_GO                           BIT(1)                                      /*!< 1 - Start loop back test 0 - Stop loop back test */
#define ACS4_AF_AC_LPBK_CFG_GO_OFS                       1U                                          /*!< ACS4 AF AC LPBK CFG: GO Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_GO_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< ACS4 AF AC LPBK CFG: GO Bit Value */
#define ACS4_AF_AC_LPBK_CFG_PAT                          BIT(2)                                      /*!< 1 - Use PRBS pattern 0 - Use clock pattern(010101...) */
#define ACS4_AF_AC_LPBK_CFG_PAT_OFS                      2U                                          /*!< ACS4 AF AC LPBK CFG: PAT Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_PAT_VAL(regval)                  (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 AF AC LPBK CFG: PAT Bit Value */
#define ACS4_AF_AC_LPBK_CFG_EXT                          BIT(3)                                      /*!< 1 - External loop back 0 - Internal loop back */
#define ACS4_AF_AC_LPBK_CFG_EXT_OFS                      3U                                          /*!< ACS4 AF AC LPBK CFG: EXT Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_EXT_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 AF AC LPBK CFG: EXT Bit Value */
#define ACS4_AF_AC_LPBK_CFG_SAMP_CNT_MASK                BITS(4,5)                                   /*!< ACS4 AF AC LPBK CFG: SAMP_CNT Bit Mask */
#define ACS4_AF_AC_LPBK_CFG_SAMP_CNT_OFS                 4U                                          /*!< ACS4 AF AC LPBK CFG: SAMP_CNT Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_SAMP_CNT(regval)             (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< ACS4 AF AC LPBK CFG: SAMP_CNT Bit Value */
#define ACS4_AF_AC_LPBK_CFG_CLR                          BIT(8)                                      /*!< Setting this field to 1 causes the loop back status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define ACS4_AF_AC_LPBK_CFG_CLR_OFS                      8U                                          /*!< ACS4 AF AC LPBK CFG: CLR Bit Offset */
#define ACS4_AF_AC_LPBK_CFG_CLR_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< ACS4 AF AC LPBK CFG: CLR Bit Value */

 /* ===== ACS4 AF AC_LPBK_STATUS Register definition ===== */
#define ACS4_AF_AC_LPBK_STATUS_DONE                         BIT(0)                                      /*!< Loopback done status */
#define ACS4_AF_AC_LPBK_STATUS_ERR                          BIT(1)                                      /*!< Loopback error status */
#define ACS4_AF_AC_LPBK_STATUS_ERR_CNT                      BITS(4,7)
#define ACS4_AF_AC_LPBK_STATUS_ERR_IDX_1ST                  BITS(16,25)

 /* ===== ACS4 AF AC_SW_CTRL_CFG Register definition ===== */
#define ACS4_AF_AC_SW_CTRL_CFG_SLV_SW_MODE                  BIT(0)                                      /*!< 1 - Enable software mode for slave delay 0 - Disable software mode for slave delay Note: In software mode, the delay encode values are driven by software registers directly. In hardware mode, the delay encode values are calculated by hardware. */
#define ACS4_AF_AC_SW_CTRL_CFG_SLV_SW_MODE_OFS              0U                                          /*!< ACS4 AF AC SW CTRL CFG: SLV_SW_MODE Bit Offset */
#define ACS4_AF_AC_SW_CTRL_CFG_SLV_SW_MODE_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACS4 AF AC SW CTRL CFG: SLV_SW_MODE Bit Value */

 /* ===== ACS4 AF AC_PAD_TSEL Register definition ===== */
#define ACS4_AF_AC_PAD_TSEL_TSEL                         BIT(0)                                      /*!< TSEL for the PADs of the current ACS4. See details in the IO spec. */
#define ACS4_AF_AC_PAD_TSEL_TSEL_OFS                     0U                                          /*!< ACS4 AF AC PAD TSEL: TSEL Bit Offset */
#define ACS4_AF_AC_PAD_TSEL_TSEL_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACS4 AF AC PAD TSEL: TSEL Bit Value */
#define ACS4_AF_AC_PAD_TSEL_TSEL_P_MASK                  BITS(4,7)                                   /*!< ACS4 AF AC PAD TSEL: TSEL_P Bit Mask */
#define ACS4_AF_AC_PAD_TSEL_TSEL_P_OFS                   4U                                          /*!< ACS4 AF AC PAD TSEL: TSEL_P Bit Offset */
#define ACS4_AF_AC_PAD_TSEL_TSEL_P(regval)               (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< ACS4 AF AC PAD TSEL: TSEL_P Bit Value */
#define ACS4_AF_AC_PAD_TSEL_TSEL_N_MASK                  BITS(8,11)                                   /*!< ACS4 AF AC PAD TSEL: TSEL_N Bit Mask */
#define ACS4_AF_AC_PAD_TSEL_TSEL_N_OFS                   8U                                          /*!< ACS4 AF AC PAD TSEL: TSEL_N Bit Offset */
#define ACS4_AF_AC_PAD_TSEL_TSEL_N(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< ACS4 AF AC PAD TSEL: TSEL_N Bit Value */

 /* ===== ACS4 OBS AC_OBS_CFG Register definition ===== */
#define ACS4_OBS_AC_OBS_CFG_SLV_BIT_OBS_SEL_MASK         BITS(0,1)                                   /*!< ACS4 OBS AC OBS CFG: SLV_BIT_OBS_SEL Bit Mask */
#define ACS4_OBS_AC_OBS_CFG_SLV_BIT_OBS_SEL_OFS          0U                                          /*!< ACS4 OBS AC OBS CFG: SLV_BIT_OBS_SEL Bit Offset */
#define ACS4_OBS_AC_OBS_CFG_SLV_BIT_OBS_SEL(regval)      (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 OBS AC OBS CFG: SLV_BIT_OBS_SEL Bit Value */

 /* ===== ACS4 OBS AC_SLV_OBS Register definition ===== */
#define ACS4_OBS_AC_SLV_OBS_OBS                          BITS(0,31)

 /* ===== ACS4 OBS AC_LPBK_OBS Register definition ===== */
#define ACS4_OBS_AC_LPBK_OBS_OBS                          BITS(0,31)

 /* ===== ACS4 FX AC_F0_BIT0_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT0_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F0 BIT0 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F0_BIT0_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F0 BIT0 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F0_BIT0_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT0 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F0_BIT1_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT1_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F0 BIT1 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F0_BIT1_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F0 BIT1 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F0_BIT1_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT1 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F0_BIT2_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT2_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F0 BIT2 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F0_BIT2_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F0 BIT2 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F0_BIT2_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT2 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F0_BIT3_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT3_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F0 BIT3 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F0_BIT3_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F0 BIT3 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F0_BIT3_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT3 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F0_COM_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F0_COM_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< ACS4 FX AC F0 COM SW CFG: BASE_ENC Bit Mask */
#define ACS4_FX_AC_F0_COM_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< ACS4 FX AC F0 COM SW CFG: BASE_ENC Bit Offset */
#define ACS4_FX_AC_F0_COM_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 COM SW CFG: BASE_ENC Bit Value */

 /* ===== ACS4 FX AC_F0_BIT0_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F0 BIT0 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F0 BIT0 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT0 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F0 BIT0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F0 BIT0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F0 BIT0 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F0 BIT0 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F0 BIT0 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F0 BIT0 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F0_BIT0_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F0 BIT0 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F0_BIT1_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F0 BIT1 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F0 BIT1 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT1 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F0 BIT1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F0 BIT1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F0 BIT1 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F0 BIT1 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F0 BIT1 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F0 BIT1 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F0_BIT1_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F0 BIT1 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F0_BIT2_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F0 BIT2 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F0 BIT2 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT2 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F0 BIT2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F0 BIT2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F0 BIT2 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F0 BIT2 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F0 BIT2 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F0 BIT2 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F0_BIT2_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F0 BIT2 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F0_BIT3_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F0 BIT3 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F0 BIT3 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F0 BIT3 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F0 BIT3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F0 BIT3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F0 BIT3 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F0 BIT3 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F0 BIT3 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F0 BIT3 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F0_BIT3_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F0 BIT3 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F1_BIT0_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT0_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F1 BIT0 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F1_BIT0_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F1 BIT0 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F1_BIT0_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT0 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F1_BIT1_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT1_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F1 BIT1 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F1_BIT1_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F1 BIT1 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F1_BIT1_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT1 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F1_BIT2_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT2_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F1 BIT2 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F1_BIT2_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F1 BIT2 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F1_BIT2_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT2 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F1_BIT3_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT3_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 FX AC F1 BIT3 CFG: SLV_DLY Bit Mask */
#define ACS4_FX_AC_F1_BIT3_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 FX AC F1 BIT3 CFG: SLV_DLY Bit Offset */
#define ACS4_FX_AC_F1_BIT3_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT3 CFG: SLV_DLY Bit Value */

 /* ===== ACS4 FX AC_F1_COM_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F1_COM_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< ACS4 FX AC F1 COM SW CFG: BASE_ENC Bit Mask */
#define ACS4_FX_AC_F1_COM_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< ACS4 FX AC F1 COM SW CFG: BASE_ENC Bit Offset */
#define ACS4_FX_AC_F1_COM_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 COM SW CFG: BASE_ENC Bit Value */

 /* ===== ACS4 FX AC_F1_BIT0_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F1 BIT0 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F1 BIT0 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT0 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F1 BIT0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F1 BIT0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F1 BIT0 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F1 BIT0 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F1 BIT0 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F1 BIT0 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F1_BIT0_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F1 BIT0 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F1_BIT1_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F1 BIT1 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F1 BIT1 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT1 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F1 BIT1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F1 BIT1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F1 BIT1 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F1 BIT1 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F1 BIT1 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F1 BIT1 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F1_BIT1_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F1 BIT1 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F1_BIT2_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F1 BIT2 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F1 BIT2 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT2 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F1 BIT2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F1 BIT2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F1 BIT2 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F1 BIT2 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F1 BIT2 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F1 BIT2 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F1_BIT2_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F1 BIT2 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 FX AC_F1_BIT3_SW_CFG Register definition ===== */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_CYC_SHIFT_MASK               BITS(0,1)                                   /*!< ACS4 FX AC F1 BIT3 SW CFG: CYC_SHIFT Bit Mask */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_CYC_SHIFT_OFS                0U                                          /*!< ACS4 FX AC F1 BIT3 SW CFG: CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_CYC_SHIFT(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< ACS4 FX AC F1 BIT3 SW CFG: CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC_SHIFT               BIT(2)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC_SHIFT_OFS           2U                                          /*!< ACS4 FX AC F1 BIT3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACS4 FX AC F1 BIT3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC                     BIT(3)                                      /*!< See details in user manual. */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC_OFS                 3U                                          /*!< ACS4 FX AC F1 BIT3 SW CFG: HALF_CYC Bit Offset */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACS4 FX AC F1 BIT3 SW CFG: HALF_CYC Bit Value */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_ADDER_ENC_MASK               BITS(4,11)                                   /*!< ACS4 FX AC F1 BIT3 SW CFG: ADDER_ENC Bit Mask */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_ADDER_ENC_OFS                4U                                          /*!< ACS4 FX AC F1 BIT3 SW CFG: ADDER_ENC Bit Offset */
#define ACS4_FX_AC_F1_BIT3_SW_CFG_ADDER_ENC(regval)            (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< ACS4 FX AC F1 BIT3 SW CFG: ADDER_ENC Bit Value */

 /* ===== ACS4 BOOT AC_BOOT_CFG Register definition ===== */
#define ACS4_BOOT_AC_BOOT_CFG_SLV_DLY_MASK                 BITS(0,10)                                   /*!< ACS4 BOOT AC BOOT CFG: SLV_DLY Bit Mask */
#define ACS4_BOOT_AC_BOOT_CFG_SLV_DLY_OFS                  0U                                          /*!< ACS4 BOOT AC BOOT CFG: SLV_DLY Bit Offset */
#define ACS4_BOOT_AC_BOOT_CFG_SLV_DLY(regval)              (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACS4 BOOT AC BOOT CFG: SLV_DLY Bit Value */

#define DBYTE_AF_DB_GNRL_CFG_OFFSET                                        0x0 /*!< General configuration */
#define DBYTE_AF_DB_LPBK_CFG_OFFSET                                        0x4 /*!< DBYTE loop back configuration */
#define DBYTE_AF_DB_LPBK_STATUS_OFFSET                                     0x8 /*!< DBYTE loop back status */
#define DBYTE_AF_DB_MSTR_CFG_OFFSET                                        0x10 /*!< DBYTE master delay line configuration for all frequencies */
#define DBYTE_AF_DB_SW_CTRL_CFG_OFFSET                                     0x14 /*!< DBYTE software control configruration */
#define DBYTE_AF_DB_SWAP_CFG0_OFFSET                                       0x18 /*!< DBYTE swap configuration */
#define DBYTE_AF_DB_SWAP_CFG1_OFFSET                                       0x1c /*!< DBYTE swap configuration */
#define DBYTE_AF_DB_LVL_COM_CFG_OFFSET                                     0x20 /*!< DBYTE common configuration for training */
#define DBYTE_AF_DB_WRLVL_CFG_OFFSET                                       0x24 /*!< DBYTE write leveling configuration */
#define DBYTE_AF_DB_GTLVL_CFG_OFFSET                                       0x28 /*!< DBYTE read DQS gate training configuration */
#define DBYTE_AF_DB_RDLVL_CFG0_OFFSET                                      0x2c /*!< DBYTE read data eye training configuration */
#define DBYTE_AF_DB_RDLVL_CFG1_OFFSET                                      0x30 /*!< DBYTE read data eye training configuration */
#define DBYTE_AF_DB_RDLVL_CFG2_OFFSET                                      0x34 /*!< DBYTE read data eye training configuration */
#define DBYTE_AF_DB_WDQLVL_CFG0_OFFSET                                     0x40 /*!< DBYTE write DQ training configuration */
#define DBYTE_AF_DB_WDQLVL_CFG1_OFFSET                                     0x44 /*!< DBYTE write DQ training configuration */
#define DBYTE_AF_DB_WDQLVL_CFG2_OFFSET                                     0x48 /*!< DBYTE write DQ training configuration */
#define DBYTE_AF_DB_WDQLVL_CFG3_OFFSET                                     0x4c /*!< DBYTE write DQ training configuration */
#define DBYTE_AF_DB_LVL_STATUS_OFFSET                                      0x50 /*!< DBYTE training error status */
#define DBYTE_AF_DB_RX_CAL_CFG_OFFSET                                      0x54 /*!< DBYTE RX offset calibration configuration */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_OFFSET                                 0x58 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_OFFSET                                 0x5c /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_OFFSET                                 0x60 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_OFFSET                                 0x64 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_OFFSET                                 0x68 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_OFFSET                                 0x6c /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_OFFSET                                 0x70 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_OFFSET                                 0x74 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_OFFSET                                 0x78 /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_OFFSET                                 0x7c /*!< DBYTE RX offset calibration code for each PAD */
#define DBYTE_AF_DB_TSEL_CFG_OFFSET                                        0x84 /*!< DBYTE PAD TSEL configuration */
#define DBYTE_OBS_DB_OBS_CFG_OFFSET                                         0xa0 /*!< Reserved for debug */
#define DBYTE_OBS_DB_MSTR_OBS_OFFSET                                        0xa4 /*!< Reserved for debug */
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_OFFSET                                   0xa8 /*!< Reserved for debug */
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_OFFSET                                    0xac /*!< Reserved for debug */
#define DBYTE_OBS_DB_SLV_RDDQS_OBS_OFFSET                                   0xb0 /*!< Reserved for debug */
#define DBYTE_OBS_DB_SLV_RDDQS_GT_OBS_OFFSET                                0xb4 /*!< Reserved for debug */
#define DBYTE_OBS_DB_SLV_MISC_OBS_OFFSET                                    0xb8 /*!< Reserved for debug */
#define DBYTE_OBS_DB_WRLVL_OBS_OFFSET                                       0xbc /*!< Reserved for debug */
#define DBYTE_OBS_DB_WRLVL_MISC_OBS_OFFSET                                  0xc4 /*!< Reserved for debug */
#define DBYTE_OBS_DB_GTLVL_OBS_OFFSET                                       0xc8 /*!< Reserved for debug */
#define DBYTE_OBS_DB_GTLVL_MISC_OBS_OFFSET                                  0xd0 /*!< Reserved for debug */
#define DBYTE_OBS_DB_RDLVL_DQS_R_OBS_OFFSET                                 0xd4 /*!< Reserved for debug */
#define DBYTE_OBS_DB_RDLVL_DQS_F_OBS_OFFSET                                 0xd8 /*!< Reserved for debug */
#define DBYTE_OBS_DB_RDLVL_MISC_OBS_OFFSET                                  0xdc /*!< Reserved for debug */
#define DBYTE_OBS_DB_WDQLVL_OBS_OFFSET                                      0xe0 /*!< Reserved for debug */
#define DBYTE_OBS_DB_WDQLVL_MISC_OBS_OFFSET                                 0xe4 /*!< Reserved for debug */
#define DBYTE_OBS_DB_RX_CAL_OBS_OFFSET                                      0xe8 /*!< Reserved for debug */
#define DBYTE_OBS_DB_RD_FIFO_OBS_OFFSET                                     0xec /*!< Reserved for debug */
#define DBYTE_OBS_DB_LPBK_OBS_OFFSET                                        0xf0 /*!< Reserved for debug */
#define DBYTE_FX_DB_F0_MISC_CFG_OFFSET                                     0x100 /*!< DBYTE misc configuration for frequency 0 */
#define DBYTE_FX_DB_F0_TMG_OFFSET                                          0x110 /*!< DBYTE timing configuration for frequency 0 */
#define DBYTE_FX_DB_F0_TMG1_OFFSET                                         0x120 /*!< DBYTE timing configuration for frequency 0 */
#define DBYTE_FX_DB_F0_VREF_CFG_OFFSET                                     0x130 /*!< DBYTE read vref configuration for frequency 0 */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_OFFSET                                  0x140 /*!< DBYTE read vrefsel for frequency 0 */
#define DBYTE_FX_DB_F1_MISC_CFG_OFFSET                                     0x104 /*!< DBYTE misc configuration for frequency 1 */
#define DBYTE_FX_DB_F1_TMG_OFFSET                                          0x114 /*!< DBYTE timing configuration for frequency 1 */
#define DBYTE_FX_DB_F1_TMG1_OFFSET                                         0x124 /*!< DBYTE timing configuration for frequency 1 */
#define DBYTE_FX_DB_F1_VREF_CFG_OFFSET                                     0x134 /*!< DBYTE read vref configuration for frequency 1 */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_OFFSET                                  0x144 /*!< DBYTE read vrefsel for frequency 1 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_OFFSET                            0x200 /*!< Evaluated skew between clk and write DQS for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_OFFSET                                 0x204 /*!< Trained write DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_OFFSET                        0x208 /*!< Evaluated start point of read gate training for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_OFFSET                              0x20c /*!< Trained read gate delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_OFFSET                             0x220 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_OFFSET                             0x224 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_OFFSET                             0x228 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_OFFSET                             0x22c /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_OFFSET                             0x230 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_OFFSET                             0x234 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_OFFSET                             0x238 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_OFFSET                             0x23c /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_OFFSET                             0x240 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_OFFSET                                 0x244 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_CFG_OFFSET                                 0x248 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_CFG_OFFSET                                 0x24c /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_CFG_OFFSET                                 0x250 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_CFG_OFFSET                                 0x254 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_CFG_OFFSET                                 0x258 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_CFG_OFFSET                                 0x25c /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_CFG_OFFSET                                 0x260 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_CFG_OFFSET                                 0x264 /*!< Trained write DQ delay for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_OFFSET                              0x268 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ_SW_CFG_OFFSET                               0x270 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_OFFSET                              0x274 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_OFFSET                              0x278 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_OFFSET                              0x27c /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_OFFSET                              0x280 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_OFFSET                              0x284 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_OFFSET                              0x288 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_OFFSET                              0x28c /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_OFFSET                              0x290 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_OFFSET                              0x294 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_OFFSET                              0x298 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_OFFSET                          0x29c /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_OFFSET                          0x2a0 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_OFFSET                          0x2a4 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_OFFSET                          0x2a8 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_OFFSET                          0x2ac /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_OFFSET                          0x2b0 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_OFFSET                          0x2b4 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_OFFSET                          0x2b8 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_OFFSET                          0x2bc /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_OFFSET                           0x2c0 /*!< DBYTE software mode configuration for frequency 0, rank 0 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_OFFSET                            0x300 /*!< Evaluated skew between clk and write DQS for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_OFFSET                                 0x304 /*!< Trained write DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_OFFSET                        0x308 /*!< Evaluated start point of read gate training for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_OFFSET                              0x30c /*!< Trained read gate delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_OFFSET                             0x320 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_OFFSET                             0x324 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_OFFSET                             0x328 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_OFFSET                             0x32c /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_OFFSET                             0x330 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_OFFSET                             0x334 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_OFFSET                             0x338 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_OFFSET                             0x33c /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_OFFSET                             0x340 /*!< Trained read DQ delay enc and read DQS delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_CFG_OFFSET                                 0x344 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_CFG_OFFSET                                 0x348 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_CFG_OFFSET                                 0x34c /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_CFG_OFFSET                                 0x350 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_CFG_OFFSET                                 0x354 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_CFG_OFFSET                                 0x358 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_CFG_OFFSET                                 0x35c /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_CFG_OFFSET                                 0x360 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_CFG_OFFSET                                 0x364 /*!< Trained write DQ delay for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_OFFSET                              0x368 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ_SW_CFG_OFFSET                               0x370 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_OFFSET                              0x374 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_OFFSET                              0x378 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_OFFSET                              0x37c /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_OFFSET                              0x380 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_OFFSET                              0x384 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_OFFSET                              0x388 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_OFFSET                              0x38c /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_OFFSET                              0x390 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_OFFSET                              0x394 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_OFFSET                              0x398 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_OFFSET                          0x39c /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_OFFSET                          0x3a0 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_OFFSET                          0x3a4 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_OFFSET                          0x3a8 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_OFFSET                          0x3ac /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_OFFSET                          0x3b0 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_OFFSET                          0x3b4 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_OFFSET                          0x3b8 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_OFFSET                          0x3bc /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_OFFSET                           0x3c0 /*!< DBYTE software mode configuration for frequency 0, rank 1 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_OFFSET                            0x400 /*!< Evaluated skew between clk and write DQS for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_OFFSET                                 0x404 /*!< Trained write DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_OFFSET                        0x408 /*!< Evaluated start point of read gate training for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_OFFSET                              0x40c /*!< Trained read gate delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_OFFSET                             0x420 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_OFFSET                             0x424 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_OFFSET                             0x428 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_OFFSET                             0x42c /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_OFFSET                             0x430 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_OFFSET                             0x434 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_OFFSET                             0x438 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_OFFSET                             0x43c /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_OFFSET                             0x440 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_CFG_OFFSET                                 0x444 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_CFG_OFFSET                                 0x448 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_CFG_OFFSET                                 0x44c /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_CFG_OFFSET                                 0x450 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_CFG_OFFSET                                 0x454 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_CFG_OFFSET                                 0x458 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_CFG_OFFSET                                 0x45c /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_CFG_OFFSET                                 0x460 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_CFG_OFFSET                                 0x464 /*!< Trained write DQ delay for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_OFFSET                              0x468 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ_SW_CFG_OFFSET                               0x470 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_OFFSET                              0x474 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_OFFSET                              0x478 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_OFFSET                              0x47c /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_OFFSET                              0x480 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_OFFSET                              0x484 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_OFFSET                              0x488 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_OFFSET                              0x48c /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_OFFSET                              0x490 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_OFFSET                              0x494 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_OFFSET                              0x498 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_OFFSET                          0x49c /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_OFFSET                          0x4a0 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_OFFSET                          0x4a4 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_OFFSET                          0x4a8 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_OFFSET                          0x4ac /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_OFFSET                          0x4b0 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_OFFSET                          0x4b4 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_OFFSET                          0x4b8 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_OFFSET                          0x4bc /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_OFFSET                           0x4c0 /*!< DBYTE software mode configuration for frequency 1, rank 0 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_OFFSET                            0x500 /*!< Evaluated skew between clk and write DQS for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_OFFSET                                 0x504 /*!< Trained write DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_OFFSET                        0x508 /*!< Evaluated start point of read gate training for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_OFFSET                              0x50c /*!< Trained read gate delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_OFFSET                             0x520 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_OFFSET                             0x524 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_OFFSET                             0x528 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_OFFSET                             0x52c /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_OFFSET                             0x530 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_OFFSET                             0x534 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_OFFSET                             0x538 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_OFFSET                             0x53c /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_OFFSET                             0x540 /*!< Trained read DQ delay enc and read DQS delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_CFG_OFFSET                                 0x544 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_CFG_OFFSET                                 0x548 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_CFG_OFFSET                                 0x54c /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_CFG_OFFSET                                 0x550 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_CFG_OFFSET                                 0x554 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_CFG_OFFSET                                 0x558 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_CFG_OFFSET                                 0x55c /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_CFG_OFFSET                                 0x560 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_CFG_OFFSET                                 0x564 /*!< Trained write DQ delay for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_OFFSET                              0x568 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ_SW_CFG_OFFSET                               0x570 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_OFFSET                              0x574 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_OFFSET                              0x578 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_OFFSET                              0x57c /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_OFFSET                              0x580 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_OFFSET                              0x584 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_OFFSET                              0x588 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_OFFSET                              0x58c /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_OFFSET                              0x590 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_OFFSET                              0x594 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_OFFSET                              0x598 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_OFFSET                          0x59c /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_OFFSET                          0x5a0 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_OFFSET                          0x5a4 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_OFFSET                          0x5a8 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_OFFSET                          0x5ac /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_OFFSET                          0x5b0 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_OFFSET                          0x5b4 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_OFFSET                          0x5b8 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_OFFSET                          0x5bc /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_OFFSET                           0x5c0 /*!< DBYTE software mode configuration for frequency 1, rank 1 */
#define DBYTE_BOOT_DB_BOOT_TMG_OFFSET                                        0x1200 /*!< DBYTE timing configuration for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_TMG1_OFFSET                                       0x1204 /*!< DBYTE timing configuration for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_OFFSET                                   0x1208 /*!< DBYTE read vrefsel for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_OFFSET                                  0x1210 /*!< DBYTE write DQS delay for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_OFFSET                               0x1214 /*!< DBYTE read gate delay for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_OFFSET                                   0x1218 /*!< DBYTE read DQ and read DQS delay for LPDDR4 boot frequency */
#define DBYTE_BOOT_DB_BOOT_WRDQ_CFG_OFFSET                                   0x121c /*!< DBYTE write DQ delay for LPDDR4 boot frequency */

 /* ===== DBYTE AF DB_GNRL_CFG Register definition ===== */
#define DBYTE_AF_DB_GNRL_CFG_BIT_MASK_MASK                BITS(0,8)                                   /*!< DBYTE AF DB GNRL CFG: BIT_MASK Bit Mask */
#define DBYTE_AF_DB_GNRL_CFG_BIT_MASK_OFS                 0U                                          /*!< DBYTE AF DB GNRL CFG: BIT_MASK Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_BIT_MASK(regval)             (BITS(0,8) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB GNRL CFG: BIT_MASK Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_DDR3                         BIT(12)                                      /*!< Selects DDR3 SDRAM 1 - DDR3 SDRAM device in use. 0 - non-DDR3 SDRAM device in use. */
#define DBYTE_AF_DB_GNRL_CFG_DDR3_OFS                     12U                                          /*!< DBYTE AF DB GNRL CFG: DDR3 Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_DDR3_VAL(regval)                 (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB GNRL CFG: DDR3 Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_DDR4                         BIT(13)                                      /*!< Selects DDR4 SDRAM 1 - DDR4 SDRAM device in use. 0 - non-DDR4 SDRAM device in use. */
#define DBYTE_AF_DB_GNRL_CFG_DDR4_OFS                     13U                                          /*!< DBYTE AF DB GNRL CFG: DDR4 Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_DDR4_VAL(regval)                 (BIT(13) & ((uint32_t)(regval) << 13))        /*!< DBYTE AF DB GNRL CFG: DDR4 Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_LP3                          BIT(14)                                      /*!< Selects LPDDR3 SDRAM 1 - LPDDR3 SDRAM device in use. 0 - non-LPDDR3 SDRAM device in use. */
#define DBYTE_AF_DB_GNRL_CFG_LP3_OFS                      14U                                          /*!< DBYTE AF DB GNRL CFG: LP3 Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_LP3_VAL(regval)                  (BIT(14) & ((uint32_t)(regval) << 14))        /*!< DBYTE AF DB GNRL CFG: LP3 Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_LP4                          BIT(15)                                      /*!< Selects LPDDR4 SDRAM 1 - LPDDR4 SDRAM device in use. 0 - non-LPDDR4 SDRAM device in use. */
#define DBYTE_AF_DB_GNRL_CFG_LP4_OFS                      15U                                          /*!< DBYTE AF DB GNRL CFG: LP4 Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_LP4_VAL(regval)                  (BIT(15) & ((uint32_t)(regval) << 15))        /*!< DBYTE AF DB GNRL CFG: LP4 Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_CS_MAP_MASK                  BITS(16,17)                                   /*!< DBYTE AF DB GNRL CFG: CS_MAP Bit Mask */
#define DBYTE_AF_DB_GNRL_CFG_CS_MAP_OFS                   16U                                          /*!< DBYTE AF DB GNRL CFG: CS_MAP Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_CS_MAP(regval)               (BITS(16,17) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB GNRL CFG: CS_MAP Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQS               BIT(24)                                      /*!< 1 - Different rank use different wrdqs dly registers 0 - All ranks use the same wrdqs dly registers of rank 0 */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQS_OFS           24U                                          /*!< DBYTE AF DB GNRL CFG: PER_RANK_WRDQS Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQS_VAL(regval)       (BIT(24) & ((uint32_t)(regval) << 24))        /*!< DBYTE AF DB GNRL CFG: PER_RANK_WRDQS Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQ                BIT(25)                                      /*!< 1 - Different rank use different wrdq dly registers 0 - All ranks use the same wrdq dly registers of rank 0 */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQ_OFS            25U                                          /*!< DBYTE AF DB GNRL CFG: PER_RANK_WRDQ Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_WRDQ_VAL(regval)        (BIT(25) & ((uint32_t)(regval) << 25))        /*!< DBYTE AF DB GNRL CFG: PER_RANK_WRDQ Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_GT            BIT(26)                                      /*!< 1 - Different rank use different rddqs_gt dly registers 0 - All ranks use the same rddqs_gt registers of rank 0 */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_GT_OFS        26U                                          /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQS_GT Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_GT_VAL(regval)    (BIT(26) & ((uint32_t)(regval) << 26))        /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQS_GT Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS               BIT(27)                                      /*!< 1 - Different rank use different rddqs registers 0 - All ranks use the same rddqs registers of rank 0 */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_OFS           27U                                          /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQS Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQS_VAL(regval)       (BIT(27) & ((uint32_t)(regval) << 27))        /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQS Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQ                BIT(28)                                      /*!< 1 - Different rank use different rddq registers 0 - All ranks use the same rddq registers of rank 0 */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQ_OFS            28U                                          /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQ Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_PER_RANK_RDDQ_VAL(regval)        (BIT(28) & ((uint32_t)(regval) << 28))        /*!< DBYTE AF DB GNRL CFG: PER_RANK_RDDQ Bit Value */
#define DBYTE_AF_DB_GNRL_CFG_GT_DQS_CNT_CMP               BIT(29)                                      /*!< 1 - To compare the dfi_rddata_en length with read dqs toggle, if not match, trigger a dqs_error 0 - Don't compare the dfi_rddata_en length with read dqs toggle. */
#define DBYTE_AF_DB_GNRL_CFG_GT_DQS_CNT_CMP_OFS           29U                                          /*!< DBYTE AF DB GNRL CFG: GT_DQS_CNT_CMP Bit Offset */
#define DBYTE_AF_DB_GNRL_CFG_GT_DQS_CNT_CMP_VAL(regval)       (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DBYTE AF DB GNRL CFG: GT_DQS_CNT_CMP Bit Value */

 /* ===== DBYTE AF DB_LPBK_CFG Register definition ===== */
#define DBYTE_AF_DB_LPBK_CFG_EN                           BIT(0)                                      /*!< 1 - Enable loop back mode 0 - Disable loop back mode */
#define DBYTE_AF_DB_LPBK_CFG_EN_OFS                       0U                                          /*!< DBYTE AF DB LPBK CFG: EN Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB LPBK CFG: EN Bit Value */
#define DBYTE_AF_DB_LPBK_CFG_GO                           BIT(1)                                      /*!< 1 - Start loop back test 0 - Stop loop back test */
#define DBYTE_AF_DB_LPBK_CFG_GO_OFS                       1U                                          /*!< DBYTE AF DB LPBK CFG: GO Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_GO_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DBYTE AF DB LPBK CFG: GO Bit Value */
#define DBYTE_AF_DB_LPBK_CFG_PAT                          BIT(2)                                      /*!< 1 - Use PRBS pattern 0 - Use clock pattern(010101...) */
#define DBYTE_AF_DB_LPBK_CFG_PAT_OFS                      2U                                          /*!< DBYTE AF DB LPBK CFG: PAT Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_PAT_VAL(regval)                  (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DBYTE AF DB LPBK CFG: PAT Bit Value */
#define DBYTE_AF_DB_LPBK_CFG_EXT                          BIT(3)                                      /*!< 1 - External loop back 0 - Internal loop back */
#define DBYTE_AF_DB_LPBK_CFG_EXT_OFS                      3U                                          /*!< DBYTE AF DB LPBK CFG: EXT Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_EXT_VAL(regval)                  (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DBYTE AF DB LPBK CFG: EXT Bit Value */
#define DBYTE_AF_DB_LPBK_CFG_SAMP_CNT_MASK                BITS(4,5)                                   /*!< DBYTE AF DB LPBK CFG: SAMP_CNT Bit Mask */
#define DBYTE_AF_DB_LPBK_CFG_SAMP_CNT_OFS                 4U                                          /*!< DBYTE AF DB LPBK CFG: SAMP_CNT Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_SAMP_CNT(regval)             (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< DBYTE AF DB LPBK CFG: SAMP_CNT Bit Value */
#define DBYTE_AF_DB_LPBK_CFG_CLR                          BIT(8)                                      /*!< Setting this field to 1 causes the loop back status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define DBYTE_AF_DB_LPBK_CFG_CLR_OFS                      8U                                          /*!< DBYTE AF DB LPBK CFG: CLR Bit Offset */
#define DBYTE_AF_DB_LPBK_CFG_CLR_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB LPBK CFG: CLR Bit Value */

 /* ===== DBYTE AF DB_LPBK_STATUS Register definition ===== */
#define DBYTE_AF_DB_LPBK_STATUS_DONE                         BIT(0)                                      /*!< Loopback done status */
#define DBYTE_AF_DB_LPBK_STATUS_ERR                          BIT(1)                                      /*!< Loopback error status */
#define DBYTE_AF_DB_LPBK_STATUS_ERR_CNT                      BITS(4,7)
#define DBYTE_AF_DB_LPBK_STATUS_ERR_IDX_1ST                  BITS(16,25)

 /* ===== DBYTE AF DB_MSTR_CFG Register definition ===== */
#define DBYTE_AF_DB_MSTR_CFG_CAPT_CNT_MASK                BITS(0,2)                                   /*!< DBYTE AF DB MSTR CFG: CAPT_CNT Bit Mask */
#define DBYTE_AF_DB_MSTR_CFG_CAPT_CNT_OFS                 0U                                          /*!< DBYTE AF DB MSTR CFG: CAPT_CNT Bit Offset */
#define DBYTE_AF_DB_MSTR_CFG_CAPT_CNT(regval)             (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB MSTR CFG: CAPT_CNT Bit Value */
#define DBYTE_AF_DB_MSTR_CFG_WAIT_CYC_MASK                BITS(4,8)                                   /*!< DBYTE AF DB MSTR CFG: WAIT_CYC Bit Mask */
#define DBYTE_AF_DB_MSTR_CFG_WAIT_CYC_OFS                 4U                                          /*!< DBYTE AF DB MSTR CFG: WAIT_CYC Bit Offset */
#define DBYTE_AF_DB_MSTR_CFG_WAIT_CYC(regval)             (BITS(4,8) & ((uint32_t)(regval) << 4))        /*!< DBYTE AF DB MSTR CFG: WAIT_CYC Bit Value */
#define DBYTE_AF_DB_MSTR_CFG_START_DLY_ENC_MASK           BITS(12,21)                                   /*!< DBYTE AF DB MSTR CFG: START_DLY_ENC Bit Mask */
#define DBYTE_AF_DB_MSTR_CFG_START_DLY_ENC_OFS            12U                                          /*!< DBYTE AF DB MSTR CFG: START_DLY_ENC Bit Offset */
#define DBYTE_AF_DB_MSTR_CFG_START_DLY_ENC(regval)        (BITS(12,21) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB MSTR CFG: START_DLY_ENC Bit Value */
#define DBYTE_AF_DB_MSTR_CFG_STEP_MASK                    BITS(24,27)                                   /*!< DBYTE AF DB MSTR CFG: STEP Bit Mask */
#define DBYTE_AF_DB_MSTR_CFG_STEP_OFS                     24U                                          /*!< DBYTE AF DB MSTR CFG: STEP Bit Offset */
#define DBYTE_AF_DB_MSTR_CFG_STEP(regval)                 (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< DBYTE AF DB MSTR CFG: STEP Bit Value */

 /* ===== DBYTE AF DB_SW_CTRL_CFG Register definition ===== */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_BYP_MODE             BIT(0)                                      /*!< 1 - Enable bypass mode for master delay line 0 - Disable bypass mode for master delay line Note: This field should be stable when PHY is in mission mode. */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_BYP_MODE_OFS         0U                                          /*!< DBYTE AF DB SW CTRL CFG: MSTR_SW_BYP_MODE Bit Offset */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_BYP_MODE_VAL(regval)     (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB SW CTRL CFG: MSTR_SW_BYP_MODE Bit Value */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_HALF_CLK_MODE         BIT(1)                                      /*!< 1 - Enable half clock mode for master delay line 0 - Disable half clock mode for master delay line Note: This field should be stable when PHY is in mission mode. */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_HALF_CLK_MODE_OFS     1U                                          /*!< DBYTE AF DB SW CTRL CFG: MSTR_SW_HALF_CLK_MODE Bit Offset */
#define DBYTE_AF_DB_SW_CTRL_CFG_MSTR_SW_HALF_CLK_MODE_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DBYTE AF DB SW CTRL CFG: MSTR_SW_HALF_CLK_MODE Bit Value */
#define DBYTE_AF_DB_SW_CTRL_CFG_SLV_SW_MODE                  BIT(2)                                      /*!< 1 - Enable software mode for slave delay 0 - Disable software mode for slave delay Note: In software mode, the delay encode values are driven by software registers directly. In hardware mode, the delay encode values are calculated by hardware. */
#define DBYTE_AF_DB_SW_CTRL_CFG_SLV_SW_MODE_OFS              2U                                          /*!< DBYTE AF DB SW CTRL CFG: SLV_SW_MODE Bit Offset */
#define DBYTE_AF_DB_SW_CTRL_CFG_SLV_SW_MODE_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< DBYTE AF DB SW CTRL CFG: SLV_SW_MODE Bit Value */
#define DBYTE_AF_DB_SW_CTRL_CFG_FIFO_SW_PTR_RESET            BIT(3)                                      /*!< Setting this field to 1 causes the read fifo pointer to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define DBYTE_AF_DB_SW_CTRL_CFG_FIFO_SW_PTR_RESET_OFS        3U                                          /*!< DBYTE AF DB SW CTRL CFG: FIFO_SW_PTR_RESET Bit Offset */
#define DBYTE_AF_DB_SW_CTRL_CFG_FIFO_SW_PTR_RESET_VAL(regval)    (BIT(3) & ((uint32_t)(regval) << 3))        /*!< DBYTE AF DB SW CTRL CFG: FIFO_SW_PTR_RESET Bit Value */

 /* ===== DBYTE AF DB_SWAP_CFG0 Register definition ===== */
#define DBYTE_AF_DB_SWAP_CFG0_DQ0_SWAP_MASK                BITS(0,3)                                   /*!< DBYTE AF DB SWAP CFG0: DQ0_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ0_SWAP_OFS                 0U                                          /*!< DBYTE AF DB SWAP CFG0: DQ0_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ0_SWAP(regval)             (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB SWAP CFG0: DQ0_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ1_SWAP_MASK                BITS(4,7)                                   /*!< DBYTE AF DB SWAP CFG0: DQ1_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ1_SWAP_OFS                 4U                                          /*!< DBYTE AF DB SWAP CFG0: DQ1_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ1_SWAP(regval)             (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< DBYTE AF DB SWAP CFG0: DQ1_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ2_SWAP_MASK                BITS(8,11)                                   /*!< DBYTE AF DB SWAP CFG0: DQ2_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ2_SWAP_OFS                 8U                                          /*!< DBYTE AF DB SWAP CFG0: DQ2_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ2_SWAP(regval)             (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB SWAP CFG0: DQ2_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ3_SWAP_MASK                BITS(12,15)                                   /*!< DBYTE AF DB SWAP CFG0: DQ3_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ3_SWAP_OFS                 12U                                          /*!< DBYTE AF DB SWAP CFG0: DQ3_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ3_SWAP(regval)             (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB SWAP CFG0: DQ3_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ4_SWAP_MASK                BITS(16,19)                                   /*!< DBYTE AF DB SWAP CFG0: DQ4_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ4_SWAP_OFS                 16U                                          /*!< DBYTE AF DB SWAP CFG0: DQ4_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ4_SWAP(regval)             (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB SWAP CFG0: DQ4_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ5_SWAP_MASK                BITS(20,23)                                   /*!< DBYTE AF DB SWAP CFG0: DQ5_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ5_SWAP_OFS                 20U                                          /*!< DBYTE AF DB SWAP CFG0: DQ5_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ5_SWAP(regval)             (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< DBYTE AF DB SWAP CFG0: DQ5_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ6_SWAP_MASK                BITS(24,27)                                   /*!< DBYTE AF DB SWAP CFG0: DQ6_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ6_SWAP_OFS                 24U                                          /*!< DBYTE AF DB SWAP CFG0: DQ6_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ6_SWAP(regval)             (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< DBYTE AF DB SWAP CFG0: DQ6_SWAP Bit Value */
#define DBYTE_AF_DB_SWAP_CFG0_DQ7_SWAP_MASK                BITS(28,31)                                   /*!< DBYTE AF DB SWAP CFG0: DQ7_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG0_DQ7_SWAP_OFS                 28U                                          /*!< DBYTE AF DB SWAP CFG0: DQ7_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG0_DQ7_SWAP(regval)             (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< DBYTE AF DB SWAP CFG0: DQ7_SWAP Bit Value */

 /* ===== DBYTE AF DB_SWAP_CFG1 Register definition ===== */
#define DBYTE_AF_DB_SWAP_CFG1_DM_DBI_SWAP_MASK             BITS(0,3)                                   /*!< DBYTE AF DB SWAP CFG1: DM_DBI_SWAP Bit Mask */
#define DBYTE_AF_DB_SWAP_CFG1_DM_DBI_SWAP_OFS              0U                                          /*!< DBYTE AF DB SWAP CFG1: DM_DBI_SWAP Bit Offset */
#define DBYTE_AF_DB_SWAP_CFG1_DM_DBI_SWAP(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB SWAP CFG1: DM_DBI_SWAP Bit Value */

 /* ===== DBYTE AF DB_LVL_COM_CFG Register definition ===== */
#define DBYTE_AF_DB_LVL_COM_CFG_UPDT_WAIT_CYC_MASK           BITS(8,10)                                   /*!< DBYTE AF DB LVL COM CFG: UPDT_WAIT_CYC Bit Mask */
#define DBYTE_AF_DB_LVL_COM_CFG_UPDT_WAIT_CYC_OFS            8U                                          /*!< DBYTE AF DB LVL COM CFG: UPDT_WAIT_CYC Bit Offset */
#define DBYTE_AF_DB_LVL_COM_CFG_UPDT_WAIT_CYC(regval)        (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB LVL COM CFG: UPDT_WAIT_CYC Bit Value */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_MODE                     BIT(28)                                      /*!< 1 - Run training in debug mode 0 - Run training in normal mode */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_MODE_OFS                 28U                                          /*!< DBYTE AF DB LVL COM CFG: DBG_MODE Bit Offset */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_MODE_VAL(regval)             (BIT(28) & ((uint32_t)(regval) << 28))        /*!< DBYTE AF DB LVL COM CFG: DBG_MODE Bit Value */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_CONT                     BIT(29)                                      /*!< 1 - Continue to run training 0 - Pause FSM at analyze state Note: The hardware automatically clears this bit at the next clock cycle. */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_CONT_OFS                 29U                                          /*!< DBYTE AF DB LVL COM CFG: DBG_CONT Bit Offset */
#define DBYTE_AF_DB_LVL_COM_CFG_DBG_CONT_VAL(regval)             (BIT(29) & ((uint32_t)(regval) << 29))        /*!< DBYTE AF DB LVL COM CFG: DBG_CONT Bit Value */
#define DBYTE_AF_DB_LVL_COM_CFG_ERR_CLR                      BIT(30)                                      /*!< Setting this field to 1 causes the training status to be cleared. Note: The hardware automatically clears this bit at the next clock cycle. */
#define DBYTE_AF_DB_LVL_COM_CFG_ERR_CLR_OFS                  30U                                          /*!< DBYTE AF DB LVL COM CFG: ERR_CLR Bit Offset */
#define DBYTE_AF_DB_LVL_COM_CFG_ERR_CLR_VAL(regval)              (BIT(30) & ((uint32_t)(regval) << 30))        /*!< DBYTE AF DB LVL COM CFG: ERR_CLR Bit Value */

 /* ===== DBYTE AF DB_WRLVL_CFG Register definition ===== */
#define DBYTE_AF_DB_WRLVL_CFG_CAPT_CNT_MASK                BITS(0,3)                                   /*!< DBYTE AF DB WRLVL CFG: CAPT_CNT Bit Mask */
#define DBYTE_AF_DB_WRLVL_CFG_CAPT_CNT_OFS                 0U                                          /*!< DBYTE AF DB WRLVL CFG: CAPT_CNT Bit Offset */
#define DBYTE_AF_DB_WRLVL_CFG_CAPT_CNT(regval)             (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB WRLVL CFG: CAPT_CNT Bit Value */
#define DBYTE_AF_DB_WRLVL_CFG_DLY_STEP_MASK                BITS(8,11)                                   /*!< DBYTE AF DB WRLVL CFG: DLY_STEP Bit Mask */
#define DBYTE_AF_DB_WRLVL_CFG_DLY_STEP_OFS                 8U                                          /*!< DBYTE AF DB WRLVL CFG: DLY_STEP Bit Offset */
#define DBYTE_AF_DB_WRLVL_CFG_DLY_STEP(regval)             (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB WRLVL CFG: DLY_STEP Bit Value */
#define DBYTE_AF_DB_WRLVL_CFG_ALL_DQ                       BIT(16)                                      /*!< If DRAM only drives one DQ for write leveling feedback, set this bit to 0. If DRAM drives all DQ for write leveling feedback, set this bit to 1. */
#define DBYTE_AF_DB_WRLVL_CFG_ALL_DQ_OFS                   16U                                          /*!< DBYTE AF DB WRLVL CFG: ALL_DQ Bit Offset */
#define DBYTE_AF_DB_WRLVL_CFG_ALL_DQ_VAL(regval)               (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB WRLVL CFG: ALL_DQ Bit Value */

 /* ===== DBYTE AF DB_GTLVL_CFG Register definition ===== */
#define DBYTE_AF_DB_GTLVL_CFG_RESP_WAIT_CYC_MASK           BITS(0,3)                                   /*!< DBYTE AF DB GTLVL CFG: RESP_WAIT_CYC Bit Mask */
#define DBYTE_AF_DB_GTLVL_CFG_RESP_WAIT_CYC_OFS            0U                                          /*!< DBYTE AF DB GTLVL CFG: RESP_WAIT_CYC Bit Offset */
#define DBYTE_AF_DB_GTLVL_CFG_RESP_WAIT_CYC(regval)        (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB GTLVL CFG: RESP_WAIT_CYC Bit Value */
#define DBYTE_AF_DB_GTLVL_CFG_CAPT_CNT_MASK                BITS(8,11)                                   /*!< DBYTE AF DB GTLVL CFG: CAPT_CNT Bit Mask */
#define DBYTE_AF_DB_GTLVL_CFG_CAPT_CNT_OFS                 8U                                          /*!< DBYTE AF DB GTLVL CFG: CAPT_CNT Bit Offset */
#define DBYTE_AF_DB_GTLVL_CFG_CAPT_CNT(regval)             (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB GTLVL CFG: CAPT_CNT Bit Value */
#define DBYTE_AF_DB_GTLVL_CFG_DLY_STEP_MASK                BITS(12,15)                                   /*!< DBYTE AF DB GTLVL CFG: DLY_STEP Bit Mask */
#define DBYTE_AF_DB_GTLVL_CFG_DLY_STEP_OFS                 12U                                          /*!< DBYTE AF DB GTLVL CFG: DLY_STEP Bit Offset */
#define DBYTE_AF_DB_GTLVL_CFG_DLY_STEP(regval)             (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB GTLVL CFG: DLY_STEP Bit Value */

 /* ===== DBYTE AF DB_RDLVL_CFG0 Register definition ===== */
#define DBYTE_AF_DB_RDLVL_CFG0_CAPT_CNT_MASK                BITS(0,3)                                   /*!< DBYTE AF DB RDLVL CFG0: CAPT_CNT Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG0_CAPT_CNT_OFS                 0U                                          /*!< DBYTE AF DB RDLVL CFG0: CAPT_CNT Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_CAPT_CNT(regval)             (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB RDLVL CFG0: CAPT_CNT Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG0_DLY_STEP_MASK                BITS(4,7)                                   /*!< DBYTE AF DB RDLVL CFG0: DLY_STEP Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG0_DLY_STEP_OFS                 4U                                          /*!< DBYTE AF DB RDLVL CFG0: DLY_STEP Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_DLY_STEP(regval)             (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< DBYTE AF DB RDLVL CFG0: DLY_STEP Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG0_RDLVL_BIT_MASK_MASK          BITS(8,16)                                   /*!< DBYTE AF DB RDLVL CFG0: RDLVL_BIT_MASK Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG0_RDLVL_BIT_MASK_OFS           8U                                          /*!< DBYTE AF DB RDLVL CFG0: RDLVL_BIT_MASK Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_RDLVL_BIT_MASK(regval)       (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB RDLVL CFG0: RDLVL_BIT_MASK Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG0_DQ_DESKEW_EN                 BIT(18)                                      /*!< 1 - Train read dq delay line prior to training read dqs delay line. 0 - Do not train dq delay line. */
#define DBYTE_AF_DB_RDLVL_CFG0_DQ_DESKEW_EN_OFS             18U                                          /*!< DBYTE AF DB RDLVL CFG0: DQ_DESKEW_EN Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_DQ_DESKEW_EN_VAL(regval)         (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE AF DB RDLVL CFG0: DQ_DESKEW_EN Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG0_VREF_PER_FREQ_EN             BIT(19)                                      /*!< 1 - The read vref train should be performed for each frequency. 0 - The read vref train should be performed only for one frequency and other frequency also use the trained vrefsel. */
#define DBYTE_AF_DB_RDLVL_CFG0_VREF_PER_FREQ_EN_OFS         19U                                          /*!< DBYTE AF DB RDLVL CFG0: VREF_PER_FREQ_EN Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_VREF_PER_FREQ_EN_VAL(regval)     (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DBYTE AF DB RDLVL CFG0: VREF_PER_FREQ_EN Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG0_MAX_DQS_DLY_MASK             BITS(20,28)                                   /*!< DBYTE AF DB RDLVL CFG0: MAX_DQS_DLY Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG0_MAX_DQS_DLY_OFS              20U                                          /*!< DBYTE AF DB RDLVL CFG0: MAX_DQS_DLY Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG0_MAX_DQS_DLY(regval)          (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE AF DB RDLVL CFG0: MAX_DQS_DLY Bit Value */

 /* ===== DBYTE AF DB_RDLVL_CFG1 Register definition ===== */
#define DBYTE_AF_DB_RDLVL_CFG1_VREF_STEP_MASK               BITS(0,4)                                   /*!< DBYTE AF DB RDLVL CFG1: VREF_STEP Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG1_VREF_STEP_OFS                0U                                          /*!< DBYTE AF DB RDLVL CFG1: VREF_STEP Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG1_VREF_STEP(regval)            (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB RDLVL CFG1: VREF_STEP Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT_INV_MASK                 BITS(8,15)                                   /*!< DBYTE AF DB RDLVL CFG1: PAT_INV Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT_INV_OFS                  8U                                          /*!< DBYTE AF DB RDLVL CFG1: PAT_INV Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT_INV(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB RDLVL CFG1: PAT_INV Bit Value */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT_MASK                     BITS(16,31)                                   /*!< DBYTE AF DB RDLVL CFG1: PAT Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT_OFS                      16U                                          /*!< DBYTE AF DB RDLVL CFG1: PAT Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG1_PAT(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB RDLVL CFG1: PAT Bit Value */

 /* ===== DBYTE AF DB_RDLVL_CFG2 Register definition ===== */
#define DBYTE_AF_DB_RDLVL_CFG2_WIN_SIZ_THR_MASK             BITS(0,7)                                   /*!< DBYTE AF DB RDLVL CFG2: WIN_SIZ_THR Bit Mask */
#define DBYTE_AF_DB_RDLVL_CFG2_WIN_SIZ_THR_OFS              0U                                          /*!< DBYTE AF DB RDLVL CFG2: WIN_SIZ_THR Bit Offset */
#define DBYTE_AF_DB_RDLVL_CFG2_WIN_SIZ_THR(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB RDLVL CFG2: WIN_SIZ_THR Bit Value */

 /* ===== DBYTE AF DB_WDQLVL_CFG0 Register definition ===== */
#define DBYTE_AF_DB_WDQLVL_CFG0_WRDQ_TRAIN_EN                BIT(0)                                      /*!< 1 - Enable write DQ training 0 - Disable write DQ training Note: If setting this filed to 0, wdqlvl is only used for training dram vref. */
#define DBYTE_AF_DB_WDQLVL_CFG0_WRDQ_TRAIN_EN_OFS            0U                                          /*!< DBYTE AF DB WDQLVL CFG0: WRDQ_TRAIN_EN Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG0_WRDQ_TRAIN_EN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB WDQLVL CFG0: WRDQ_TRAIN_EN Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG0_WDQLVL_BIT_MASK_MASK         BITS(1,9)                                   /*!< DBYTE AF DB WDQLVL CFG0: WDQLVL_BIT_MASK Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG0_WDQLVL_BIT_MASK_OFS          1U                                          /*!< DBYTE AF DB WDQLVL CFG0: WDQLVL_BIT_MASK Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG0_WDQLVL_BIT_MASK(regval)      (BITS(1,9) & ((uint32_t)(regval) << 1))        /*!< DBYTE AF DB WDQLVL CFG0: WDQLVL_BIT_MASK Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG0_CDLY_STEP_MASK               BITS(12,15)                                   /*!< DBYTE AF DB WDQLVL CFG0: CDLY_STEP Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG0_CDLY_STEP_OFS                12U                                          /*!< DBYTE AF DB WDQLVL CFG0: CDLY_STEP Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG0_CDLY_STEP(regval)            (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB WDQLVL CFG0: CDLY_STEP Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG0_FDLY_STEP_MASK               BITS(16,19)                                   /*!< DBYTE AF DB WDQLVL CFG0: FDLY_STEP Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG0_FDLY_STEP_OFS                16U                                          /*!< DBYTE AF DB WDQLVL CFG0: FDLY_STEP Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG0_FDLY_STEP(regval)            (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB WDQLVL CFG0: FDLY_STEP Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG0_WIN_SIZ_THR_MASK             BITS(20,27)                                   /*!< DBYTE AF DB WDQLVL CFG0: WIN_SIZ_THR Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG0_WIN_SIZ_THR_OFS              20U                                          /*!< DBYTE AF DB WDQLVL CFG0: WIN_SIZ_THR Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG0_WIN_SIZ_THR(regval)          (BITS(20,27) & ((uint32_t)(regval) << 20))        /*!< DBYTE AF DB WDQLVL CFG0: WIN_SIZ_THR Bit Value */

 /* ===== DBYTE AF DB_WDQLVL_CFG1 Register definition ===== */
#define DBYTE_AF_DB_WDQLVL_CFG1_SLV_DLY_START_MASK           BITS(0,11)                                   /*!< DBYTE AF DB WDQLVL CFG1: SLV_DLY_START Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG1_SLV_DLY_START_OFS            0U                                          /*!< DBYTE AF DB WDQLVL CFG1: SLV_DLY_START Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG1_SLV_DLY_START(regval)        (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB WDQLVL CFG1: SLV_DLY_START Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG1_LEFT_ABRT_THR_MASK           BITS(12,23)                                   /*!< DBYTE AF DB WDQLVL CFG1: LEFT_ABRT_THR Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG1_LEFT_ABRT_THR_OFS            12U                                          /*!< DBYTE AF DB WDQLVL CFG1: LEFT_ABRT_THR Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG1_LEFT_ABRT_THR(regval)        (BITS(12,23) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB WDQLVL CFG1: LEFT_ABRT_THR Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG1_TE_JUMP_STEP_MASK            BITS(24,31)                                   /*!< DBYTE AF DB WDQLVL CFG1: TE_JUMP_STEP Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG1_TE_JUMP_STEP_OFS             24U                                          /*!< DBYTE AF DB WDQLVL CFG1: TE_JUMP_STEP Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG1_TE_JUMP_STEP(regval)         (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE AF DB WDQLVL CFG1: TE_JUMP_STEP Bit Value */

 /* ===== DBYTE AF DB_WDQLVL_CFG2 Register definition ===== */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MIN_MASK             BITS(0,11)                                   /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MIN Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MIN_OFS              0U                                          /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MIN Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MIN(regval)          (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MIN Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MAX_MASK             BITS(12,23)                                   /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MAX Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MAX_OFS              12U                                          /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MAX Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG2_SLV_DLY_MAX(regval)          (BITS(12,23) & ((uint32_t)(regval) << 12))        /*!< DBYTE AF DB WDQLVL CFG2: SLV_DLY_MAX Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG2_TE_VLD_SIZE_MASK             BITS(24,31)                                   /*!< DBYTE AF DB WDQLVL CFG2: TE_VLD_SIZE Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG2_TE_VLD_SIZE_OFS              24U                                          /*!< DBYTE AF DB WDQLVL CFG2: TE_VLD_SIZE Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG2_TE_VLD_SIZE(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE AF DB WDQLVL CFG2: TE_VLD_SIZE Bit Value */

 /* ===== DBYTE AF DB_WDQLVL_CFG3 Register definition ===== */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT0_MASK                BITS(0,15)                                   /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT0 Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT0_OFS                 0U                                          /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT0 Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT0(regval)             (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT0 Bit Value */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT1_MASK                BITS(16,31)                                   /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT1 Bit Mask */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT1_OFS                 16U                                          /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT1 Bit Offset */
#define DBYTE_AF_DB_WDQLVL_CFG3_USR_PAT1(regval)             (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB WDQLVL CFG3: USR_PAT1 Bit Value */

 /* ===== DBYTE AF DB_LVL_STATUS Register definition ===== */
#define DBYTE_AF_DB_LVL_STATUS_R0_WRLVL_ERR                 BIT(0)                                      /*!< Indicates the wrlvl status of rank 0. Note: For X4 device, this field indicates the status of low nibble. For other devices, this field indicates the status of DBYTE. */
#define DBYTE_AF_DB_LVL_STATUS_R0_GTLVL_ERR                 BIT(2)                                      /*!< Indicates the read gate training status of rank 0. For X4 device, this field indicates the status of low nibble. For other devices, this field indicates the status of DBYTE. */
#define DBYTE_AF_DB_LVL_STATUS_R0_RDLVL_ERR                 BITS(4,5)
#define DBYTE_AF_DB_LVL_STATUS_R0_WDQLVL_ERR                BITS(6,7)
#define DBYTE_AF_DB_LVL_STATUS_R1_WRLVL_ERR                 BIT(8)                                      /*!< Indicates the wrlvl status of rank 1. Note: For X4 device, this field indicates the status of low nibble. For other devices, this field indicates the status of DBYTE. */
#define DBYTE_AF_DB_LVL_STATUS_R1_GTLVL_ERR                 BIT(10)                                      /*!< Indicates the read gate training status of rank 1. For X4 device, this field indicates the status of low nibble. For other devices, this field indicates the status of DBYTE. */
#define DBYTE_AF_DB_LVL_STATUS_R1_RDLVL_ERR                 BITS(12,13)
#define DBYTE_AF_DB_LVL_STATUS_R1_WDQLVL_ERR                BITS(14,15)

 /* ===== DBYTE AF DB_RX_CAL_CFG Register definition ===== */
#define DBYTE_AF_DB_RX_CAL_CFG_EN                           BIT(0)                                      /*!< 1 - Enable rx offset calibration triggered by first DFI init or sw_trg. 0 - Disable rx offset calibration triggered by first DFI init or sw_trg. */
#define DBYTE_AF_DB_RX_CAL_CFG_EN_OFS                       0U                                          /*!< DBYTE AF DB RX CAL CFG: EN Bit Offset */
#define DBYTE_AF_DB_RX_CAL_CFG_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB RX CAL CFG: EN Bit Value */
#define DBYTE_AF_DB_RX_CAL_CFG_SW_TRG                       BIT(1)                                      /*!< Setting this field to 1 to trigger rx offset calibration. Note: The hardware automatically clears this bit at the next clock cycle. */
#define DBYTE_AF_DB_RX_CAL_CFG_SW_TRG_OFS                   1U                                          /*!< DBYTE AF DB RX CAL CFG: SW_TRG Bit Offset */
#define DBYTE_AF_DB_RX_CAL_CFG_SW_TRG_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DBYTE AF DB RX CAL CFG: SW_TRG Bit Value */
#define DBYTE_AF_DB_RX_CAL_CFG_WAIT_CYC_MASK                BITS(8,19)                                   /*!< DBYTE AF DB RX CAL CFG: WAIT_CYC Bit Mask */
#define DBYTE_AF_DB_RX_CAL_CFG_WAIT_CYC_OFS                 8U                                          /*!< DBYTE AF DB RX CAL CFG: WAIT_CYC Bit Offset */
#define DBYTE_AF_DB_RX_CAL_CFG_WAIT_CYC(regval)             (BITS(8,19) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB RX CAL CFG: WAIT_CYC Bit Value */

 /* ===== DBYTE AF DB_DQ0_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ0 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ0 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ0 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ0 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ0 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ0_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ0 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ1_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ1 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ1 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ1 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ1 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ1 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ1_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ1 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ2_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ2 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ2 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ2 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ2 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ2 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ2_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ2 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ3_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ3 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ3 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ3 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ3 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ3 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ3_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ3 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ4_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ4 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ4 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ4 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ4 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ4 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ4_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ4 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ5_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ5 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ5 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ5 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ5 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ5 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ5_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ5 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ6_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ6 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ6 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ6 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ6 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ6 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ6_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ6 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ7_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ7 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ7 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ7 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ7 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ7 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ7_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ7 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQ8_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQ8 RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQ8 RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQ8 RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQ8 RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQ8 RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQ8_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQ8 RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_DQS_RX_CAL_CODE Register definition ===== */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_UP_MASK                      BITS(0,5)                                   /*!< DBYTE AF DB DQS RX CAL CODE: UP Bit Mask */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_UP_OFS                       0U                                          /*!< DBYTE AF DB DQS RX CAL CODE: UP Bit Offset */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_UP(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< DBYTE AF DB DQS RX CAL CODE: UP Bit Value */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_DOWN_MASK                    BITS(8,13)                                   /*!< DBYTE AF DB DQS RX CAL CODE: DOWN Bit Mask */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_DOWN_OFS                     8U                                          /*!< DBYTE AF DB DQS RX CAL CODE: DOWN Bit Offset */
#define DBYTE_AF_DB_DQS_RX_CAL_CODE_DOWN(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB DQS RX CAL CODE: DOWN Bit Value */

 /* ===== DBYTE AF DB_TSEL_CFG Register definition ===== */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_EN                   BIT(1)                                      /*!< When SDRAM is driving DQ/DQS_DM/DQS, this field controls the TSEL of the PADs in current DBYTE. */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_EN_OFS               1U                                          /*!< DBYTE AF DB TSEL CFG: RD_TSEL_EN Bit Offset */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_EN_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< DBYTE AF DB TSEL CFG: RD_TSEL_EN Bit Value */
#define DBYTE_AF_DB_TSEL_CFG_WR_TSEL_VAL_MASK             BITS(8,15)                                   /*!< DBYTE AF DB TSEL CFG: WR_TSEL_VAL Bit Mask */
#define DBYTE_AF_DB_TSEL_CFG_WR_TSEL_VAL_OFS              8U                                          /*!< DBYTE AF DB TSEL CFG: WR_TSEL_VAL Bit Offset */
#define DBYTE_AF_DB_TSEL_CFG_WR_TSEL_VAL(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE AF DB TSEL CFG: WR_TSEL_VAL Bit Value */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_VAL_MASK             BITS(16,23)                                   /*!< DBYTE AF DB TSEL CFG: RD_TSEL_VAL Bit Mask */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_VAL_OFS              16U                                          /*!< DBYTE AF DB TSEL CFG: RD_TSEL_VAL Bit Offset */
#define DBYTE_AF_DB_TSEL_CFG_RD_TSEL_VAL(regval)          (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DBYTE AF DB TSEL CFG: RD_TSEL_VAL Bit Value */

 /* ===== DBYTE OBS DB_OBS_CFG Register definition ===== */
#define DBYTE_OBS_DB_OBS_CFG_MSTR_OBS_SEL_MASK            BITS(0,1)                                   /*!< DBYTE OBS DB OBS CFG: MSTR_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_MSTR_OBS_SEL_OFS             0U                                          /*!< DBYTE OBS DB OBS CFG: MSTR_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_MSTR_OBS_SEL(regval)         (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< DBYTE OBS DB OBS CFG: MSTR_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_SLV_BIT_OBS_SEL_MASK         BITS(4,7)                                   /*!< DBYTE OBS DB OBS CFG: SLV_BIT_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_SLV_BIT_OBS_SEL_OFS          4U                                          /*!< DBYTE OBS DB OBS CFG: SLV_BIT_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_SLV_BIT_OBS_SEL(regval)      (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< DBYTE OBS DB OBS CFG: SLV_BIT_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_SLV_CS_OBS_SEL               BIT(8)                                      /*!< N/A */
#define DBYTE_OBS_DB_OBS_CFG_SLV_CS_OBS_SEL_OFS           8U                                          /*!< DBYTE OBS DB OBS CFG: SLV_CS_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_SLV_CS_OBS_SEL_VAL(regval)       (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE OBS DB OBS CFG: SLV_CS_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_SLV_MISC_OBS_SEL_MASK        BITS(12,13)                                   /*!< DBYTE OBS DB OBS CFG: SLV_MISC_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_SLV_MISC_OBS_SEL_OFS         12U                                          /*!< DBYTE OBS DB OBS CFG: SLV_MISC_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_SLV_MISC_OBS_SEL(regval)     (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< DBYTE OBS DB OBS CFG: SLV_MISC_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_BIT_OBS_SEL_MASK       BITS(16,19)                                   /*!< DBYTE OBS DB OBS CFG: RDLVL_BIT_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_BIT_OBS_SEL_OFS        16U                                          /*!< DBYTE OBS DB OBS CFG: RDLVL_BIT_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_BIT_OBS_SEL(regval)    (BITS(16,19) & ((uint32_t)(regval) << 16))        /*!< DBYTE OBS DB OBS CFG: RDLVL_BIT_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_BIT_OBS_SEL_MASK      BITS(20,23)                                   /*!< DBYTE OBS DB OBS CFG: WDQLVL_BIT_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_BIT_OBS_SEL_OFS       20U                                          /*!< DBYTE OBS DB OBS CFG: WDQLVL_BIT_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_BIT_OBS_SEL(regval)   (BITS(20,23) & ((uint32_t)(regval) << 20))        /*!< DBYTE OBS DB OBS CFG: WDQLVL_BIT_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_MISC_OBS_SEL_MASK      BITS(24,25)                                   /*!< DBYTE OBS DB OBS CFG: RDLVL_MISC_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_MISC_OBS_SEL_OFS       24U                                          /*!< DBYTE OBS DB OBS CFG: RDLVL_MISC_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_RDLVL_MISC_OBS_SEL(regval)   (BITS(24,25) & ((uint32_t)(regval) << 24))        /*!< DBYTE OBS DB OBS CFG: RDLVL_MISC_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_MISC_OBS_SEL_MASK     BITS(26,27)                                   /*!< DBYTE OBS DB OBS CFG: WDQLVL_MISC_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_MISC_OBS_SEL_OFS      26U                                          /*!< DBYTE OBS DB OBS CFG: WDQLVL_MISC_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_WDQLVL_MISC_OBS_SEL(regval)  (BITS(26,27) & ((uint32_t)(regval) << 26))        /*!< DBYTE OBS DB OBS CFG: WDQLVL_MISC_OBS_SEL Bit Value */
#define DBYTE_OBS_DB_OBS_CFG_RD_FIFO_BIT_OBS_SEL_MASK     BITS(28,31)                                   /*!< DBYTE OBS DB OBS CFG: RD_FIFO_BIT_OBS_SEL Bit Mask */
#define DBYTE_OBS_DB_OBS_CFG_RD_FIFO_BIT_OBS_SEL_OFS      28U                                          /*!< DBYTE OBS DB OBS CFG: RD_FIFO_BIT_OBS_SEL Bit Offset */
#define DBYTE_OBS_DB_OBS_CFG_RD_FIFO_BIT_OBS_SEL(regval)  (BITS(28,31) & ((uint32_t)(regval) << 28))        /*!< DBYTE OBS DB OBS CFG: RD_FIFO_BIT_OBS_SEL Bit Value */

 /* ===== DBYTE OBS DB_MSTR_OBS Register definition ===== */
#define DBYTE_OBS_DB_MSTR_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_SLV_WRDQS_OBS Register definition ===== */
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_BASE_ENC                     BITS(0,6)
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_ADDER_ENC                    BITS(8,15)
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_HALF_CYC                     BIT(16)                                      /*!< N/A */
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_HALF_CYC_SHIFT               BIT(17)                                      /*!< N/A */
#define DBYTE_OBS_DB_SLV_WRDQS_OBS_CYC_SHIFT                    BIT(18)                                      /*!< N/A */

 /* ===== DBYTE OBS DB_SLV_WRDQ_OBS Register definition ===== */
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_BASE_ENC                     BITS(0,7)
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_ADDER_ENC                    BITS(8,15)
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_HALF_CYC                     BIT(16)                                      /*!< N/A */
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_HALF_CYC_SHIFT               BIT(17)                                      /*!< N/A */
#define DBYTE_OBS_DB_SLV_WRDQ_OBS_CYC_SHIFT                    BITS(18,19)

 /* ===== DBYTE OBS DB_SLV_RDDQS_OBS Register definition ===== */
#define DBYTE_OBS_DB_SLV_RDDQS_OBS_R_BASE_ENC                   BITS(0,6)
#define DBYTE_OBS_DB_SLV_RDDQS_OBS_R_ADDER_ENC                  BITS(8,15)
#define DBYTE_OBS_DB_SLV_RDDQS_OBS_F_BASE_ENC                   BITS(16,22)
#define DBYTE_OBS_DB_SLV_RDDQS_OBS_F_ADDER_ENC                  BITS(24,31)

 /* ===== DBYTE OBS DB_SLV_RDDQS_GT_OBS Register definition ===== */
#define DBYTE_OBS_DB_SLV_RDDQS_GT_OBS_ENC                          BITS(0,9)
#define DBYTE_OBS_DB_SLV_RDDQS_GT_OBS_HALF_CYC                     BIT(16)                                      /*!< N/A */

 /* ===== DBYTE OBS DB_SLV_MISC_OBS Register definition ===== */
#define DBYTE_OBS_DB_SLV_MISC_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_WRLVL_OBS Register definition ===== */
#define DBYTE_OBS_DB_WRLVL_OBS_HARD0_DLY                    BITS(0,9)
#define DBYTE_OBS_DB_WRLVL_OBS_HARD1_DLY                    BITS(16,25)

 /* ===== DBYTE OBS DB_WRLVL_MISC_OBS Register definition ===== */
#define DBYTE_OBS_DB_WRLVL_MISC_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_GTLVL_OBS Register definition ===== */
#define DBYTE_OBS_DB_GTLVL_OBS_HARD0_DLY                    BITS(0,13)
#define DBYTE_OBS_DB_GTLVL_OBS_HARD1_DLY                    BITS(16,29)

 /* ===== DBYTE OBS DB_GTLVL_MISC_OBS Register definition ===== */
#define DBYTE_OBS_DB_GTLVL_MISC_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_RDLVL_DQS_R_OBS Register definition ===== */
#define DBYTE_OBS_DB_RDLVL_DQS_R_OBS_LE_DLY                       BITS(0,8)
#define DBYTE_OBS_DB_RDLVL_DQS_R_OBS_TE_DLY                       BITS(16,24)

 /* ===== DBYTE OBS DB_RDLVL_DQS_F_OBS Register definition ===== */
#define DBYTE_OBS_DB_RDLVL_DQS_F_OBS_LE_DLY                       BITS(0,8)
#define DBYTE_OBS_DB_RDLVL_DQS_F_OBS_TE_DLY                       BITS(16,24)

 /* ===== DBYTE OBS DB_RDLVL_MISC_OBS Register definition ===== */
#define DBYTE_OBS_DB_RDLVL_MISC_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_WDQLVL_OBS Register definition ===== */
#define DBYTE_OBS_DB_WDQLVL_OBS_LE_DLY                       BITS(0,11)
#define DBYTE_OBS_DB_WDQLVL_OBS_TE_DLY                       BITS(16,27)

 /* ===== DBYTE OBS DB_WDQLVL_MISC_OBS Register definition ===== */
#define DBYTE_OBS_DB_WDQLVL_MISC_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_RX_CAL_OBS Register definition ===== */
#define DBYTE_OBS_DB_RX_CAL_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_RD_FIFO_OBS Register definition ===== */
#define DBYTE_OBS_DB_RD_FIFO_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE OBS DB_LPBK_OBS Register definition ===== */
#define DBYTE_OBS_DB_LPBK_OBS_OBS                          BITS(0,31)

 /* ===== DBYTE FX DB_F0_MISC_CFG Register definition ===== */
#define DBYTE_FX_DB_F0_MISC_CFG_PVT_DRFT_THR_MASK            BITS(0,3)                                   /*!< DBYTE FX DB F0 MISC CFG: PVT_DRFT_THR Bit Mask */
#define DBYTE_FX_DB_F0_MISC_CFG_PVT_DRFT_THR_OFS             0U                                          /*!< DBYTE FX DB F0 MISC CFG: PVT_DRFT_THR Bit Offset */
#define DBYTE_FX_DB_F0_MISC_CFG_PVT_DRFT_THR(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F0 MISC CFG: PVT_DRFT_THR Bit Value */
#define DBYTE_FX_DB_F0_MISC_CFG_BACK_STEP_MASK               BITS(16,24)                                   /*!< DBYTE FX DB F0 MISC CFG: BACK_STEP Bit Mask */
#define DBYTE_FX_DB_F0_MISC_CFG_BACK_STEP_OFS                16U                                          /*!< DBYTE FX DB F0 MISC CFG: BACK_STEP Bit Offset */
#define DBYTE_FX_DB_F0_MISC_CFG_BACK_STEP(regval)            (BITS(16,24) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F0 MISC CFG: BACK_STEP Bit Value */

 /* ===== DBYTE FX DB_F0_TMG Register definition ===== */
#define DBYTE_FX_DB_F0_TMG_IE_DLY_MASK                  BITS(0,2)                                   /*!< DBYTE FX DB F0 TMG: IE_DLY Bit Mask */
#define DBYTE_FX_DB_F0_TMG_IE_DLY_OFS                   0U                                          /*!< DBYTE FX DB F0 TMG: IE_DLY Bit Offset */
#define DBYTE_FX_DB_F0_TMG_IE_DLY(regval)               (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F0 TMG: IE_DLY Bit Value */
#define DBYTE_FX_DB_F0_TMG_TSEL_DLY_MASK                BITS(4,6)                                   /*!< DBYTE FX DB F0 TMG: TSEL_DLY Bit Mask */
#define DBYTE_FX_DB_F0_TMG_TSEL_DLY_OFS                 4U                                          /*!< DBYTE FX DB F0 TMG: TSEL_DLY Bit Offset */
#define DBYTE_FX_DB_F0_TMG_TSEL_DLY(regval)             (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< DBYTE FX DB F0 TMG: TSEL_DLY Bit Value */
#define DBYTE_FX_DB_F0_TMG_RD_FIFO_DLY_MASK             BITS(8,11)                                   /*!< DBYTE FX DB F0 TMG: RD_FIFO_DLY Bit Mask */
#define DBYTE_FX_DB_F0_TMG_RD_FIFO_DLY_OFS              8U                                          /*!< DBYTE FX DB F0 TMG: RD_FIFO_DLY Bit Offset */
#define DBYTE_FX_DB_F0_TMG_RD_FIFO_DLY(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F0 TMG: RD_FIFO_DLY Bit Value */
#define DBYTE_FX_DB_F0_TMG_WR_PREAMBLE                  BIT(16)                                      /*!< 1 - Set write preamble to 2 tCK 0 - Set write preamble to 1 tCK */
#define DBYTE_FX_DB_F0_TMG_WR_PREAMBLE_OFS              16U                                          /*!< DBYTE FX DB F0 TMG: WR_PREAMBLE Bit Offset */
#define DBYTE_FX_DB_F0_TMG_WR_PREAMBLE_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F0 TMG: WR_PREAMBLE Bit Value */
#define DBYTE_FX_DB_F0_TMG_WR_POSTAMBLE                 BIT(17)                                      /*!< 1 - Set write postamble to 1.5 tCK 0 - Set write postamble to 0.5 tCK */
#define DBYTE_FX_DB_F0_TMG_WR_POSTAMBLE_OFS             17U                                          /*!< DBYTE FX DB F0 TMG: WR_POSTAMBLE Bit Offset */
#define DBYTE_FX_DB_F0_TMG_WR_POSTAMBLE_VAL(regval)         (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX DB F0 TMG: WR_POSTAMBLE Bit Value */
#define DBYTE_FX_DB_F0_TMG_RD_PREAMBLE                  BIT(18)                                      /*!< 1 - Set read preamble to 2 tCK 0 - Set read preamble to 1 tCK */
#define DBYTE_FX_DB_F0_TMG_RD_PREAMBLE_OFS              18U                                          /*!< DBYTE FX DB F0 TMG: RD_PREAMBLE Bit Offset */
#define DBYTE_FX_DB_F0_TMG_RD_PREAMBLE_VAL(regval)          (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX DB F0 TMG: RD_PREAMBLE Bit Value */
#define DBYTE_FX_DB_F0_TMG_RD_POSTAMBLE                 BIT(19)                                      /*!< 1 - Set read postamble to 1.5 tCK 0 - Set read postamble to 0.5 tCK */
#define DBYTE_FX_DB_F0_TMG_RD_POSTAMBLE_OFS             19U                                          /*!< DBYTE FX DB F0 TMG: RD_POSTAMBLE Bit Offset */
#define DBYTE_FX_DB_F0_TMG_RD_POSTAMBLE_VAL(regval)         (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DBYTE FX DB F0 TMG: RD_POSTAMBLE Bit Value */
#define DBYTE_FX_DB_F0_TMG_WRLVL_RESP_WAIT_CYC_MASK     BITS(20,25)                                   /*!< DBYTE FX DB F0 TMG: WRLVL_RESP_WAIT_CYC Bit Mask */
#define DBYTE_FX_DB_F0_TMG_WRLVL_RESP_WAIT_CYC_OFS      20U                                          /*!< DBYTE FX DB F0 TMG: WRLVL_RESP_WAIT_CYC Bit Offset */
#define DBYTE_FX_DB_F0_TMG_WRLVL_RESP_WAIT_CYC(regval)  (BITS(20,25) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX DB F0 TMG: WRLVL_RESP_WAIT_CYC Bit Value */

 /* ===== DBYTE FX DB_F0_TMG1 Register definition ===== */
#define DBYTE_FX_DB_F0_TMG1_OE_TMG_MASK                  BITS(0,7)                                   /*!< DBYTE FX DB F0 TMG1: OE_TMG Bit Mask */
#define DBYTE_FX_DB_F0_TMG1_OE_TMG_OFS                   0U                                          /*!< DBYTE FX DB F0 TMG1: OE_TMG Bit Offset */
#define DBYTE_FX_DB_F0_TMG1_OE_TMG(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F0 TMG1: OE_TMG Bit Value */
#define DBYTE_FX_DB_F0_TMG1_IE_TMG_MASK                  BITS(8,15)                                   /*!< DBYTE FX DB F0 TMG1: IE_TMG Bit Mask */
#define DBYTE_FX_DB_F0_TMG1_IE_TMG_OFS                   8U                                          /*!< DBYTE FX DB F0 TMG1: IE_TMG Bit Offset */
#define DBYTE_FX_DB_F0_TMG1_IE_TMG(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F0 TMG1: IE_TMG Bit Value */
#define DBYTE_FX_DB_F0_TMG1_DQS_OE_TMG_MASK              BITS(16,23)                                   /*!< DBYTE FX DB F0 TMG1: DQS_OE_TMG Bit Mask */
#define DBYTE_FX_DB_F0_TMG1_DQS_OE_TMG_OFS               16U                                          /*!< DBYTE FX DB F0 TMG1: DQS_OE_TMG Bit Offset */
#define DBYTE_FX_DB_F0_TMG1_DQS_OE_TMG(regval)           (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F0 TMG1: DQS_OE_TMG Bit Value */
#define DBYTE_FX_DB_F0_TMG1_RD_TSEL_TMG_MASK             BITS(24,31)                                   /*!< DBYTE FX DB F0 TMG1: RD_TSEL_TMG Bit Mask */
#define DBYTE_FX_DB_F0_TMG1_RD_TSEL_TMG_OFS              24U                                          /*!< DBYTE FX DB F0 TMG1: RD_TSEL_TMG Bit Offset */
#define DBYTE_FX_DB_F0_TMG1_RD_TSEL_TMG(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE FX DB F0 TMG1: RD_TSEL_TMG Bit Value */

 /* ===== DBYTE FX DB_F0_VREF_CFG Register definition ===== */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_EN                BIT(0)                                      /*!< 1 - Read vref training is enabled. 0 - Read vref training is disabled. */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_EN_OFS            0U                                          /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_EN Bit Offset */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_EN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_EN Bit Value */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_STABLE_TIME_MASK        BITS(4,14)                                   /*!< DBYTE FX DB F0 VREF CFG: VREF_STABLE_TIME Bit Mask */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_STABLE_TIME_OFS         4U                                          /*!< DBYTE FX DB F0 VREF CFG: VREF_STABLE_TIME Bit Offset */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_STABLE_TIME(regval)     (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< DBYTE FX DB F0 VREF CFG: VREF_STABLE_TIME Bit Value */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ST_PT_MASK        BITS(16,23)                                   /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ST_PT Bit Mask */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ST_PT_OFS         16U                                          /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ST_PT Bit Offset */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ST_PT(regval)     (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ST_PT Bit Value */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ED_PT_MASK        BITS(24,31)                                   /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ED_PT Bit Mask */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ED_PT_OFS         24U                                          /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ED_PT Bit Offset */
#define DBYTE_FX_DB_F0_VREF_CFG_VREF_TRAIN_ED_PT(regval)     (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE FX DB F0 VREF CFG: VREF_TRAIN_ED_PT Bit Value */

 /* ===== DBYTE FX DB_F0_VREFSEL_CFG Register definition ===== */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_LNIB_VREFSEL_MASK            BITS(0,7)                                   /*!< DBYTE FX DB F0 VREFSEL CFG: LNIB_VREFSEL Bit Mask */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_LNIB_VREFSEL_OFS             0U                                          /*!< DBYTE FX DB F0 VREFSEL CFG: LNIB_VREFSEL Bit Offset */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_LNIB_VREFSEL(regval)         (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F0 VREFSEL CFG: LNIB_VREFSEL Bit Value */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_HNIB_VREFSEL_MASK            BITS(8,15)                                   /*!< DBYTE FX DB F0 VREFSEL CFG: HNIB_VREFSEL Bit Mask */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_HNIB_VREFSEL_OFS             8U                                          /*!< DBYTE FX DB F0 VREFSEL CFG: HNIB_VREFSEL Bit Offset */
#define DBYTE_FX_DB_F0_VREFSEL_CFG_HNIB_VREFSEL(regval)         (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F0 VREFSEL CFG: HNIB_VREFSEL Bit Value */

 /* ===== DBYTE FX DB_F1_MISC_CFG Register definition ===== */
#define DBYTE_FX_DB_F1_MISC_CFG_PVT_DRFT_THR_MASK            BITS(0,3)                                   /*!< DBYTE FX DB F1 MISC CFG: PVT_DRFT_THR Bit Mask */
#define DBYTE_FX_DB_F1_MISC_CFG_PVT_DRFT_THR_OFS             0U                                          /*!< DBYTE FX DB F1 MISC CFG: PVT_DRFT_THR Bit Offset */
#define DBYTE_FX_DB_F1_MISC_CFG_PVT_DRFT_THR(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F1 MISC CFG: PVT_DRFT_THR Bit Value */
#define DBYTE_FX_DB_F1_MISC_CFG_BACK_STEP_MASK               BITS(16,24)                                   /*!< DBYTE FX DB F1 MISC CFG: BACK_STEP Bit Mask */
#define DBYTE_FX_DB_F1_MISC_CFG_BACK_STEP_OFS                16U                                          /*!< DBYTE FX DB F1 MISC CFG: BACK_STEP Bit Offset */
#define DBYTE_FX_DB_F1_MISC_CFG_BACK_STEP(regval)            (BITS(16,24) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F1 MISC CFG: BACK_STEP Bit Value */

 /* ===== DBYTE FX DB_F1_TMG Register definition ===== */
#define DBYTE_FX_DB_F1_TMG_IE_DLY_MASK                  BITS(0,2)                                   /*!< DBYTE FX DB F1 TMG: IE_DLY Bit Mask */
#define DBYTE_FX_DB_F1_TMG_IE_DLY_OFS                   0U                                          /*!< DBYTE FX DB F1 TMG: IE_DLY Bit Offset */
#define DBYTE_FX_DB_F1_TMG_IE_DLY(regval)               (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F1 TMG: IE_DLY Bit Value */
#define DBYTE_FX_DB_F1_TMG_TSEL_DLY_MASK                BITS(4,6)                                   /*!< DBYTE FX DB F1 TMG: TSEL_DLY Bit Mask */
#define DBYTE_FX_DB_F1_TMG_TSEL_DLY_OFS                 4U                                          /*!< DBYTE FX DB F1 TMG: TSEL_DLY Bit Offset */
#define DBYTE_FX_DB_F1_TMG_TSEL_DLY(regval)             (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< DBYTE FX DB F1 TMG: TSEL_DLY Bit Value */
#define DBYTE_FX_DB_F1_TMG_RD_FIFO_DLY_MASK             BITS(8,11)                                   /*!< DBYTE FX DB F1 TMG: RD_FIFO_DLY Bit Mask */
#define DBYTE_FX_DB_F1_TMG_RD_FIFO_DLY_OFS              8U                                          /*!< DBYTE FX DB F1 TMG: RD_FIFO_DLY Bit Offset */
#define DBYTE_FX_DB_F1_TMG_RD_FIFO_DLY(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F1 TMG: RD_FIFO_DLY Bit Value */
#define DBYTE_FX_DB_F1_TMG_WR_PREAMBLE                  BIT(16)                                      /*!< 1 - Set write preamble to 2 tCK 0 - Set write preamble to 1 tCK */
#define DBYTE_FX_DB_F1_TMG_WR_PREAMBLE_OFS              16U                                          /*!< DBYTE FX DB F1 TMG: WR_PREAMBLE Bit Offset */
#define DBYTE_FX_DB_F1_TMG_WR_PREAMBLE_VAL(regval)          (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F1 TMG: WR_PREAMBLE Bit Value */
#define DBYTE_FX_DB_F1_TMG_WR_POSTAMBLE                 BIT(17)                                      /*!< 1 - Set write postamble to 1.5 tCK 0 - Set write postamble to 0.5 tCK */
#define DBYTE_FX_DB_F1_TMG_WR_POSTAMBLE_OFS             17U                                          /*!< DBYTE FX DB F1 TMG: WR_POSTAMBLE Bit Offset */
#define DBYTE_FX_DB_F1_TMG_WR_POSTAMBLE_VAL(regval)         (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX DB F1 TMG: WR_POSTAMBLE Bit Value */
#define DBYTE_FX_DB_F1_TMG_RD_PREAMBLE                  BIT(18)                                      /*!< 1 - Set read preamble to 2 tCK 0 - Set read preamble to 1 tCK */
#define DBYTE_FX_DB_F1_TMG_RD_PREAMBLE_OFS              18U                                          /*!< DBYTE FX DB F1 TMG: RD_PREAMBLE Bit Offset */
#define DBYTE_FX_DB_F1_TMG_RD_PREAMBLE_VAL(regval)          (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX DB F1 TMG: RD_PREAMBLE Bit Value */
#define DBYTE_FX_DB_F1_TMG_RD_POSTAMBLE                 BIT(19)                                      /*!< 1 - Set read postamble to 1.5 tCK 0 - Set read postamble to 0.5 tCK */
#define DBYTE_FX_DB_F1_TMG_RD_POSTAMBLE_OFS             19U                                          /*!< DBYTE FX DB F1 TMG: RD_POSTAMBLE Bit Offset */
#define DBYTE_FX_DB_F1_TMG_RD_POSTAMBLE_VAL(regval)         (BIT(19) & ((uint32_t)(regval) << 19))        /*!< DBYTE FX DB F1 TMG: RD_POSTAMBLE Bit Value */
#define DBYTE_FX_DB_F1_TMG_WRLVL_RESP_WAIT_CYC_MASK     BITS(20,25)                                   /*!< DBYTE FX DB F1 TMG: WRLVL_RESP_WAIT_CYC Bit Mask */
#define DBYTE_FX_DB_F1_TMG_WRLVL_RESP_WAIT_CYC_OFS      20U                                          /*!< DBYTE FX DB F1 TMG: WRLVL_RESP_WAIT_CYC Bit Offset */
#define DBYTE_FX_DB_F1_TMG_WRLVL_RESP_WAIT_CYC(regval)  (BITS(20,25) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX DB F1 TMG: WRLVL_RESP_WAIT_CYC Bit Value */

 /* ===== DBYTE FX DB_F1_TMG1 Register definition ===== */
#define DBYTE_FX_DB_F1_TMG1_OE_TMG_MASK                  BITS(0,7)                                   /*!< DBYTE FX DB F1 TMG1: OE_TMG Bit Mask */
#define DBYTE_FX_DB_F1_TMG1_OE_TMG_OFS                   0U                                          /*!< DBYTE FX DB F1 TMG1: OE_TMG Bit Offset */
#define DBYTE_FX_DB_F1_TMG1_OE_TMG(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F1 TMG1: OE_TMG Bit Value */
#define DBYTE_FX_DB_F1_TMG1_IE_TMG_MASK                  BITS(8,15)                                   /*!< DBYTE FX DB F1 TMG1: IE_TMG Bit Mask */
#define DBYTE_FX_DB_F1_TMG1_IE_TMG_OFS                   8U                                          /*!< DBYTE FX DB F1 TMG1: IE_TMG Bit Offset */
#define DBYTE_FX_DB_F1_TMG1_IE_TMG(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F1 TMG1: IE_TMG Bit Value */
#define DBYTE_FX_DB_F1_TMG1_DQS_OE_TMG_MASK              BITS(16,23)                                   /*!< DBYTE FX DB F1 TMG1: DQS_OE_TMG Bit Mask */
#define DBYTE_FX_DB_F1_TMG1_DQS_OE_TMG_OFS               16U                                          /*!< DBYTE FX DB F1 TMG1: DQS_OE_TMG Bit Offset */
#define DBYTE_FX_DB_F1_TMG1_DQS_OE_TMG(regval)           (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F1 TMG1: DQS_OE_TMG Bit Value */
#define DBYTE_FX_DB_F1_TMG1_RD_TSEL_TMG_MASK             BITS(24,31)                                   /*!< DBYTE FX DB F1 TMG1: RD_TSEL_TMG Bit Mask */
#define DBYTE_FX_DB_F1_TMG1_RD_TSEL_TMG_OFS              24U                                          /*!< DBYTE FX DB F1 TMG1: RD_TSEL_TMG Bit Offset */
#define DBYTE_FX_DB_F1_TMG1_RD_TSEL_TMG(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE FX DB F1 TMG1: RD_TSEL_TMG Bit Value */

 /* ===== DBYTE FX DB_F1_VREF_CFG Register definition ===== */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_EN                BIT(0)                                      /*!< 1 - Read vref training is enabled. 0 - Read vref training is disabled. */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_EN_OFS            0U                                          /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_EN Bit Offset */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_EN_VAL(regval)        (BIT(0) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_EN Bit Value */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_STABLE_TIME_MASK        BITS(4,14)                                   /*!< DBYTE FX DB F1 VREF CFG: VREF_STABLE_TIME Bit Mask */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_STABLE_TIME_OFS         4U                                          /*!< DBYTE FX DB F1 VREF CFG: VREF_STABLE_TIME Bit Offset */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_STABLE_TIME(regval)     (BITS(4,14) & ((uint32_t)(regval) << 4))        /*!< DBYTE FX DB F1 VREF CFG: VREF_STABLE_TIME Bit Value */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ST_PT_MASK        BITS(16,23)                                   /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ST_PT Bit Mask */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ST_PT_OFS         16U                                          /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ST_PT Bit Offset */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ST_PT(regval)     (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ST_PT Bit Value */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ED_PT_MASK        BITS(24,31)                                   /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ED_PT Bit Mask */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ED_PT_OFS         24U                                          /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ED_PT Bit Offset */
#define DBYTE_FX_DB_F1_VREF_CFG_VREF_TRAIN_ED_PT(regval)     (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE FX DB F1 VREF CFG: VREF_TRAIN_ED_PT Bit Value */

 /* ===== DBYTE FX DB_F1_VREFSEL_CFG Register definition ===== */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_LNIB_VREFSEL_MASK            BITS(0,7)                                   /*!< DBYTE FX DB F1 VREFSEL CFG: LNIB_VREFSEL Bit Mask */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_LNIB_VREFSEL_OFS             0U                                          /*!< DBYTE FX DB F1 VREFSEL CFG: LNIB_VREFSEL Bit Offset */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_LNIB_VREFSEL(regval)         (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX DB F1 VREFSEL CFG: LNIB_VREFSEL Bit Value */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_HNIB_VREFSEL_MASK            BITS(8,15)                                   /*!< DBYTE FX DB F1 VREFSEL CFG: HNIB_VREFSEL Bit Mask */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_HNIB_VREFSEL_OFS             8U                                          /*!< DBYTE FX DB F1 VREFSEL CFG: HNIB_VREFSEL Bit Offset */
#define DBYTE_FX_DB_F1_VREFSEL_CFG_HNIB_VREFSEL(regval)         (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX DB F1 VREFSEL CFG: HNIB_VREFSEL Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQS_INIT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_CYC_LAT_MASK            BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_CYC_LAT_OFS             0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_CYC_LAT(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_SLV_DLY_MASK            BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_SLV_DLY_OFS             8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_INIT_CFG_INIT_SLV_DLY(regval)         (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQS_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_CYC_LAT_MASK                 BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_CYC_LAT(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQS CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_GT_START_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_CYC_LAT_START_MASK           BITS(0,4)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: CYC_LAT_START Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_CYC_LAT_START_OFS            0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: CYC_LAT_START Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_CYC_LAT_START(regval)        (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: CYC_LAT_START Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_SLV_DLY_START_MASK           BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: SLV_DLY_START Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_SLV_DLY_START_OFS            8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: SLV_DLY_START Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_START_CFG_SLV_DLY_START(regval)        (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT START CFG: SLV_DLY_START Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_GT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_CYC_LAT_MASK                 BITS(0,4)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_CYC_LAT(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ0 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ0 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ0 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ1 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ1 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ1 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ2 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ2 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ2 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ3 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ3 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ3 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ4 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ4 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ4 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ5 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ5 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ5 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ6 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ6 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ6 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ7 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ7 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ7 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ8 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ8 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ8 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_BASE_ENC_MASK                BITS(0,6)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_BASE_ENC(regval)             (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_ADDER_ENC_MASK               BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_ADDER_ENC_OFS                8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_ADDER_ENC(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC                     BIT(16)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC_OFS                 16U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC_VAL(regval)             (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT               BIT(17)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT_OFS           17U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_CYC_SHIFT                    BIT(18)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_CYC_SHIFT_OFS                18U                                          /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQS_SW_CFG_CYC_SHIFT_VAL(regval)            (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX RX DB F0 R0 WRDQS SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ SW CFG: BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ0_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ1_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ2_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ3_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ4_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ5_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ6_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ7_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_WRDQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_WRDQ8_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_R_BASE_ENC_MASK              BITS(0,6)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: R_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_R_BASE_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: R_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_R_BASE_ENC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: R_BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_F_BASE_ENC_MASK              BITS(8,14)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: F_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_F_BASE_ENC_OFS               8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: F_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_SW_CFG_F_BASE_ENC(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS SW CFG: F_BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_DQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R0_RDDQS_GT_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_ENC_MASK                     BITS(0,9)                                   /*!< DBYTE FX RX DB F0 R0 RDDQS GT SW CFG: ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_ENC_OFS                      0U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT SW CFG: ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_ENC(regval)                  (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT SW CFG: ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_HALF_CYC                     BIT(12)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_HALF_CYC_OFS                 12U                                          /*!< DBYTE FX RX DB F0 R0 RDDQS GT SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R0_RDDQS_GT_SW_CFG_HALF_CYC_VAL(regval)             (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE FX RX DB F0 R0 RDDQS GT SW CFG: HALF_CYC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQS_INIT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_CYC_LAT_MASK            BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_CYC_LAT_OFS             0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_CYC_LAT(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_SLV_DLY_MASK            BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_SLV_DLY_OFS             8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_INIT_CFG_INIT_SLV_DLY(regval)         (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQS_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_CYC_LAT_MASK                 BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_CYC_LAT(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQS CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_GT_START_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_CYC_LAT_START_MASK           BITS(0,4)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: CYC_LAT_START Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_CYC_LAT_START_OFS            0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: CYC_LAT_START Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_CYC_LAT_START(regval)        (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: CYC_LAT_START Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_SLV_DLY_START_MASK           BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: SLV_DLY_START Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_SLV_DLY_START_OFS            8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: SLV_DLY_START Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_START_CFG_SLV_DLY_START(regval)        (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT START CFG: SLV_DLY_START Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_GT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_CYC_LAT_MASK                 BITS(0,4)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_CYC_LAT(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ0 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ0 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ0 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ1 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ1 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ1 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ2 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ2 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ2 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ3 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ3 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ3 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ4 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ4 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ4 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ5 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ5 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ5 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ6 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ6 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ6 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ7 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ7 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ7 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ8 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ8 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ8 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_BASE_ENC_MASK                BITS(0,6)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_BASE_ENC(regval)             (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_ADDER_ENC_MASK               BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_ADDER_ENC_OFS                8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_ADDER_ENC(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC                     BIT(16)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC_OFS                 16U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC_VAL(regval)             (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT               BIT(17)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT_OFS           17U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_CYC_SHIFT                    BIT(18)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_CYC_SHIFT_OFS                18U                                          /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQS_SW_CFG_CYC_SHIFT_VAL(regval)            (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX RX DB F0 R1 WRDQS SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ SW CFG: BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ0_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ1_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ2_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ3_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ4_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ5_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ6_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ7_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_WRDQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_WRDQ8_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F0 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_R_BASE_ENC_MASK              BITS(0,6)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: R_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_R_BASE_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: R_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_R_BASE_ENC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: R_BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_F_BASE_ENC_MASK              BITS(8,14)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: F_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_F_BASE_ENC_OFS               8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: F_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_SW_CFG_F_BASE_ENC(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS SW CFG: F_BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_DQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F0 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F0_R1_RDDQS_GT_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_ENC_MASK                     BITS(0,9)                                   /*!< DBYTE FX RX DB F0 R1 RDDQS GT SW CFG: ENC Bit Mask */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_ENC_OFS                      0U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT SW CFG: ENC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_ENC(regval)                  (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT SW CFG: ENC Bit Value */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_HALF_CYC                     BIT(12)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_HALF_CYC_OFS                 12U                                          /*!< DBYTE FX RX DB F0 R1 RDDQS GT SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F0_R1_RDDQS_GT_SW_CFG_HALF_CYC_VAL(regval)             (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE FX RX DB F0 R1 RDDQS GT SW CFG: HALF_CYC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQS_INIT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_CYC_LAT_MASK            BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_CYC_LAT_OFS             0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_CYC_LAT(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_SLV_DLY_MASK            BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_SLV_DLY_OFS             8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_INIT_CFG_INIT_SLV_DLY(regval)         (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQS INIT CFG: INIT_SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQS_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_CYC_LAT_MASK                 BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_CYC_LAT(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQS CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_GT_START_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_CYC_LAT_START_MASK           BITS(0,4)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: CYC_LAT_START Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_CYC_LAT_START_OFS            0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: CYC_LAT_START Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_CYC_LAT_START(regval)        (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: CYC_LAT_START Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_SLV_DLY_START_MASK           BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: SLV_DLY_START Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_SLV_DLY_START_OFS            8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: SLV_DLY_START Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_START_CFG_SLV_DLY_START(regval)        (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT START CFG: SLV_DLY_START Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_GT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_CYC_LAT_MASK                 BITS(0,4)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_CYC_LAT(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ0 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ0 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ0 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ1 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ1 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ1 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ2 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ2 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ2 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ3 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ3 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ3 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ4 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ4 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ4 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ5 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ5 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ5 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ6 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ6 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ6 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ7 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ7 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ7 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ8 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ8 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ8 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_BASE_ENC_MASK                BITS(0,6)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_BASE_ENC(regval)             (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_ADDER_ENC_MASK               BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_ADDER_ENC_OFS                8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_ADDER_ENC(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC                     BIT(16)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC_OFS                 16U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC_VAL(regval)             (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT               BIT(17)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT_OFS           17U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_CYC_SHIFT                    BIT(18)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_CYC_SHIFT_OFS                18U                                          /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQS_SW_CFG_CYC_SHIFT_VAL(regval)            (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX RX DB F1 R0 WRDQS SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ SW CFG: BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ0_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ0 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ1_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ1 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ2_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ2 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ3_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ3 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ4_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ4 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ5_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ5 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ6_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ6 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ7_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ7 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_WRDQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_WRDQ8_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R0 WRDQ8 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_R_BASE_ENC_MASK              BITS(0,6)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: R_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_R_BASE_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: R_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_R_BASE_ENC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: R_BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_F_BASE_ENC_MASK              BITS(8,14)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: F_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_F_BASE_ENC_OFS               8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: F_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_SW_CFG_F_BASE_ENC(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS SW CFG: F_BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ0_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ1_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ2_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ3_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ4_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ5_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ6_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ7_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_DQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_DQ8_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R0 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R0_RDDQS_GT_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_ENC_MASK                     BITS(0,9)                                   /*!< DBYTE FX RX DB F1 R0 RDDQS GT SW CFG: ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_ENC_OFS                      0U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT SW CFG: ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_ENC(regval)                  (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT SW CFG: ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_HALF_CYC                     BIT(12)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_HALF_CYC_OFS                 12U                                          /*!< DBYTE FX RX DB F1 R0 RDDQS GT SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R0_RDDQS_GT_SW_CFG_HALF_CYC_VAL(regval)             (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE FX RX DB F1 R0 RDDQS GT SW CFG: HALF_CYC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQS_INIT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_CYC_LAT_MASK            BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_CYC_LAT_OFS             0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_CYC_LAT(regval)         (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_SLV_DLY_MASK            BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_SLV_DLY_OFS             8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_INIT_CFG_INIT_SLV_DLY(regval)         (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQS INIT CFG: INIT_SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQS_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_CYC_LAT_MASK                 BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_CYC_LAT(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQS CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_GT_START_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_CYC_LAT_START_MASK           BITS(0,4)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: CYC_LAT_START Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_CYC_LAT_START_OFS            0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: CYC_LAT_START Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_CYC_LAT_START(regval)        (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: CYC_LAT_START Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_SLV_DLY_START_MASK           BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: SLV_DLY_START Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_SLV_DLY_START_OFS            8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: SLV_DLY_START Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_START_CFG_SLV_DLY_START(regval)        (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT START CFG: SLV_DLY_START Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_GT_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_CYC_LAT_MASK                 BITS(0,4)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: CYC_LAT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: CYC_LAT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_CYC_LAT(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: CYC_LAT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: SLV_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: SLV_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT CFG: SLV_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_R_DLY_MASK               BITS(8,16)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_R_DLY_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_R_DLY(regval)            (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_R_DLY Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_F_DLY_MASK               BITS(20,28)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_F_DLY_OFS                20U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_CFG_DQS_F_DLY(regval)            (BITS(20,28) & ((uint32_t)(regval) << 20))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 CFG: DQS_F_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ0_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ0 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ0 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ0 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ1_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ1 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ1 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ1 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ2_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ2 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ2 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ2 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ3_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ3 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ3 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ3 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ4_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ4 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ4 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ4 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ5_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ5 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ5 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ5 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ6_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ6 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ6 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ6 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ7_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ7 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ7 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ7 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ8_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ8 CFG: DQ_DLY Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ8 CFG: DQ_DLY Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ8 CFG: DQ_DLY Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_BASE_ENC_MASK                BITS(0,6)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_BASE_ENC(regval)             (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_ADDER_ENC_MASK               BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_ADDER_ENC_OFS                8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_ADDER_ENC(regval)            (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC                     BIT(16)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC_OFS                 16U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC_VAL(regval)             (BIT(16) & ((uint32_t)(regval) << 16))        /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT               BIT(17)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT_OFS           17U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(17) & ((uint32_t)(regval) << 17))        /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_CYC_SHIFT                    BIT(18)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_CYC_SHIFT_OFS                18U                                          /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQS_SW_CFG_CYC_SHIFT_VAL(regval)            (BIT(18) & ((uint32_t)(regval) << 18))        /*!< DBYTE FX RX DB F1 R1 WRDQS SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ_SW_CFG_BASE_ENC_MASK                BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ SW CFG: BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ_SW_CFG_BASE_ENC_OFS                 0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ SW CFG: BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ_SW_CFG_BASE_ENC(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ SW CFG: BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ0_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ0 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ1_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ1 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ2_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ2 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ3_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ3 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ4_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ4 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ5_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ5 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ6_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ6 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ7_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ7 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_WRDQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_ADDER_ENC_MASK               BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_ADDER_ENC_OFS                0U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_ADDER_ENC(regval)            (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC                     BIT(8)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC_OFS                 8U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC_VAL(regval)             (BIT(8) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: HALF_CYC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT               BIT(9)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT_OFS           9U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_HALF_CYC_SHIFT_VAL(regval)       (BIT(9) & ((uint32_t)(regval) << 9))        /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: HALF_CYC_SHIFT Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_CYC_SHIFT_MASK               BITS(10,11)                                   /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_CYC_SHIFT_OFS                10U                                          /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_WRDQ8_SW_CFG_CYC_SHIFT(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< DBYTE FX RX DB F1 R1 WRDQ8 SW CFG: CYC_SHIFT Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_R_BASE_ENC_MASK              BITS(0,6)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: R_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_R_BASE_ENC_OFS               0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: R_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_R_BASE_ENC(regval)           (BITS(0,6) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: R_BASE_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_F_BASE_ENC_MASK              BITS(8,14)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: F_BASE_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_F_BASE_ENC_OFS               8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: F_BASE_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_SW_CFG_F_BASE_ENC(regval)           (BITS(8,14) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS SW CFG: F_BASE_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ0_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ0_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ0 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ1_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ1_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ1 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ2_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ2_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ2 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ3_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ3_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ3 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ4_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ4_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ4 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ5_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ5_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ5 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ6_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ6_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ6 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ7_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ7_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ7 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_DQ8_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_MASK             BITS(0,7)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC_OFS              0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_R_ADDER_ENC(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: R_ADDER_ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_MASK             BITS(8,15)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC_OFS              8U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_DQ8_SW_CFG_F_ADDER_ENC(regval)          (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE FX RX DB F1 R1 RDDQS DQ8 SW CFG: F_ADDER_ENC Bit Value */

 /* ===== DBYTE FX RX DB_F1_R1_RDDQS_GT_SW_CFG Register definition ===== */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_ENC_MASK                     BITS(0,9)                                   /*!< DBYTE FX RX DB F1 R1 RDDQS GT SW CFG: ENC Bit Mask */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_ENC_OFS                      0U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT SW CFG: ENC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_ENC(regval)                  (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT SW CFG: ENC Bit Value */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_HALF_CYC                     BIT(12)                                      /*!< See details in the ARCH spec */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_HALF_CYC_OFS                 12U                                          /*!< DBYTE FX RX DB F1 R1 RDDQS GT SW CFG: HALF_CYC Bit Offset */
#define DBYTE_FX_RX_DB_F1_R1_RDDQS_GT_SW_CFG_HALF_CYC_VAL(regval)             (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE FX RX DB F1 R1 RDDQS GT SW CFG: HALF_CYC Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_TMG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_TMG_IE_DLY_MASK                  BITS(0,2)                                   /*!< DBYTE BOOT DB BOOT TMG: IE_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG_IE_DLY_OFS                   0U                                          /*!< DBYTE BOOT DB BOOT TMG: IE_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG_IE_DLY(regval)               (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT TMG: IE_DLY Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG_TSEL_DLY_MASK                BITS(4,6)                                   /*!< DBYTE BOOT DB BOOT TMG: TSEL_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG_TSEL_DLY_OFS                 4U                                          /*!< DBYTE BOOT DB BOOT TMG: TSEL_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG_TSEL_DLY(regval)             (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< DBYTE BOOT DB BOOT TMG: TSEL_DLY Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_FIFO_DLY_MASK             BITS(8,11)                                   /*!< DBYTE BOOT DB BOOT TMG: RD_FIFO_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_FIFO_DLY_OFS              8U                                          /*!< DBYTE BOOT DB BOOT TMG: RD_FIFO_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_FIFO_DLY(regval)          (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT TMG: RD_FIFO_DLY Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_PREAMBLE                  BIT(12)                                      /*!< 1 - Set read preamble to 2 tCK 0 - Set read preamble to 1 tCK */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_PREAMBLE_OFS              12U                                          /*!< DBYTE BOOT DB BOOT TMG: RD_PREAMBLE Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_PREAMBLE_VAL(regval)          (BIT(12) & ((uint32_t)(regval) << 12))        /*!< DBYTE BOOT DB BOOT TMG: RD_PREAMBLE Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_POSTAMBLE                 BIT(13)                                      /*!< 1 - Set read postamble to 1.5 tCK 0 - Set read postamble to 0.5 tCK */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_POSTAMBLE_OFS             13U                                          /*!< DBYTE BOOT DB BOOT TMG: RD_POSTAMBLE Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG_RD_POSTAMBLE_VAL(regval)         (BIT(13) & ((uint32_t)(regval) << 13))        /*!< DBYTE BOOT DB BOOT TMG: RD_POSTAMBLE Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_TMG1 Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_TMG1_OE_TMG_MASK                  BITS(0,7)                                   /*!< DBYTE BOOT DB BOOT TMG1: OE_TMG Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG1_OE_TMG_OFS                   0U                                          /*!< DBYTE BOOT DB BOOT TMG1: OE_TMG Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG1_OE_TMG(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT TMG1: OE_TMG Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG1_IE_TMG_MASK                  BITS(8,15)                                   /*!< DBYTE BOOT DB BOOT TMG1: IE_TMG Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG1_IE_TMG_OFS                   8U                                          /*!< DBYTE BOOT DB BOOT TMG1: IE_TMG Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG1_IE_TMG(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT TMG1: IE_TMG Bit Value */
#define DBYTE_BOOT_DB_BOOT_TMG1_RD_TSEL_TMG_MASK             BITS(24,31)                                   /*!< DBYTE BOOT DB BOOT TMG1: RD_TSEL_TMG Bit Mask */
#define DBYTE_BOOT_DB_BOOT_TMG1_RD_TSEL_TMG_OFS              24U                                          /*!< DBYTE BOOT DB BOOT TMG1: RD_TSEL_TMG Bit Offset */
#define DBYTE_BOOT_DB_BOOT_TMG1_RD_TSEL_TMG(regval)          (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< DBYTE BOOT DB BOOT TMG1: RD_TSEL_TMG Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_VREF_CFG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_LNIB_VREFSEL_MASK            BITS(0,7)                                   /*!< DBYTE BOOT DB BOOT VREF CFG: LNIB_VREFSEL Bit Mask */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_LNIB_VREFSEL_OFS             0U                                          /*!< DBYTE BOOT DB BOOT VREF CFG: LNIB_VREFSEL Bit Offset */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_LNIB_VREFSEL(regval)         (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT VREF CFG: LNIB_VREFSEL Bit Value */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_HNIB_VREFSEL_MASK            BITS(8,15)                                   /*!< DBYTE BOOT DB BOOT VREF CFG: HNIB_VREFSEL Bit Mask */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_HNIB_VREFSEL_OFS             8U                                          /*!< DBYTE BOOT DB BOOT VREF CFG: HNIB_VREFSEL Bit Offset */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_HNIB_VREFSEL(regval)         (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT VREF CFG: HNIB_VREFSEL Bit Value */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_VREF_STABLE_TIME_MASK        BITS(16,26)                                   /*!< DBYTE BOOT DB BOOT VREF CFG: VREF_STABLE_TIME Bit Mask */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_VREF_STABLE_TIME_OFS         16U                                          /*!< DBYTE BOOT DB BOOT VREF CFG: VREF_STABLE_TIME Bit Offset */
#define DBYTE_BOOT_DB_BOOT_VREF_CFG_VREF_STABLE_TIME(regval)     (BITS(16,26) & ((uint32_t)(regval) << 16))        /*!< DBYTE BOOT DB BOOT VREF CFG: VREF_STABLE_TIME Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_WRDQS_CFG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_CYC_LAT_MASK                 BITS(0,3)                                   /*!< DBYTE BOOT DB BOOT WRDQS CFG: CYC_LAT Bit Mask */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE BOOT DB BOOT WRDQS CFG: CYC_LAT Bit Offset */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_CYC_LAT(regval)              (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT WRDQS CFG: CYC_LAT Bit Value */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE BOOT DB BOOT WRDQS CFG: SLV_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE BOOT DB BOOT WRDQS CFG: SLV_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_WRDQS_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT WRDQS CFG: SLV_DLY Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_RDDQS_GT_CFG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_CYC_LAT_MASK                 BITS(0,4)                                   /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: CYC_LAT Bit Mask */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_CYC_LAT_OFS                  0U                                          /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: CYC_LAT Bit Offset */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_CYC_LAT(regval)              (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: CYC_LAT Bit Value */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_SLV_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: SLV_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_SLV_DLY_OFS                  8U                                          /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: SLV_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_RDDQS_GT_CFG_SLV_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT RDDQS GT CFG: SLV_DLY Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_RDDQ_CFG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQ_DLY_ENC_MASK              BITS(0,3)                                   /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQ_DLY_ENC Bit Mask */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQ_DLY_ENC_OFS               0U                                          /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQ_DLY_ENC Bit Offset */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQ_DLY_ENC(regval)           (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQ_DLY_ENC Bit Value */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQS_DLY_MASK                 BITS(8,16)                                   /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQS_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQS_DLY_OFS                  8U                                          /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQS_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_RDDQ_CFG_DQS_DLY(regval)              (BITS(8,16) & ((uint32_t)(regval) << 8))        /*!< DBYTE BOOT DB BOOT RDDQ CFG: DQS_DLY Bit Value */

 /* ===== DBYTE BOOT DB_BOOT_WRDQ_CFG Register definition ===== */
#define DBYTE_BOOT_DB_BOOT_WRDQ_CFG_DQ_DLY_MASK                  BITS(0,11)                                   /*!< DBYTE BOOT DB BOOT WRDQ CFG: DQ_DLY Bit Mask */
#define DBYTE_BOOT_DB_BOOT_WRDQ_CFG_DQ_DLY_OFS                   0U                                          /*!< DBYTE BOOT DB BOOT WRDQ CFG: DQ_DLY Bit Offset */
#define DBYTE_BOOT_DB_BOOT_WRDQ_CFG_DQ_DLY(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< DBYTE BOOT DB BOOT WRDQ CFG: DQ_DLY Bit Value */

#ifdef __cplusplus
}
#endif

#endif
