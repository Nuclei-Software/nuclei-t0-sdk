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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _T0_IOMUX_AOND_H
#define _T0_IOMUX_AOND_H

/*!
 * @file     t0_iomux_aond.h
 * @brief    This file contains all the functions prototypes for the IOMUX firmware
 */
#ifdef __cplusplus
 extern "C" {
#endif

#include "t0_iomux_reg.h"

#define PAD_NUM      169
#define LS_IOF_NUM      404

#define PAD_NUM                    169

/************************PAD Info Start***********************************/  

enum iomux_aond_hs_function_e{
                
    FUNC_RTC0_RTC_TAMP_IN_0 = 1,  /*!< RTC0 RTC TAMP IN 0  */
                
    FUNC_RTC0_RTC_TAMP_OUT_0 = 2,  /*!< RTC0 RTC TAMP OUT 0  */
                
    FUNC_RTC0_RTC_TS = 0,  /*!< RTC0 RTC TS  */
                
    FUNC_PMU_PMIC_ACK = 4,  /*!< PMU PMIC ACK  */
                
    FUNC_PMU_PMIC_PWR_ON = 3,  /*!< PMU PMIC PWR ON  */
};

/************************PAD Info End***********************************/  

/************************LS Info Start**********************************/     

/************************LS Info End**********************************/ 

#define RTC0_RTC_TAMP_IN_0_IOF_OVAL     1
#define RTC0_RTC_TAMP_IN_0_IOF_IVAL     1
#define RTC0_RTC_TAMP_IN_0_HS_SEL       1
#define RTC0_RTC_TAMP_IN_0_IOMUX_SEL    IOMUX_AOND
                
#define RTC0_RTC_TAMP_OUT_0_IOF_OVAL     2
#define RTC0_RTC_TAMP_OUT_0_IOF_IVAL     2
#define RTC0_RTC_TAMP_OUT_0_HS_SEL       1
#define RTC0_RTC_TAMP_OUT_0_IOMUX_SEL    IOMUX_AOND
                
#define RTC0_RTC_TS_IOF_OVAL     0
#define RTC0_RTC_TS_IOF_IVAL     0
#define RTC0_RTC_TS_HS_SEL       1
#define RTC0_RTC_TS_IOMUX_SEL    IOMUX_AOND
                
#define PMU_PMIC_ACK_IOF_OVAL     4
#define PMU_PMIC_ACK_IOF_IVAL     4
#define PMU_PMIC_ACK_HS_SEL       1
#define PMU_PMIC_ACK_IOMUX_SEL    IOMUX_AOND
                
#define PMU_PMIC_PWR_ON_IOF_OVAL     3
#define PMU_PMIC_PWR_ON_IOF_IVAL     3
#define PMU_PMIC_PWR_ON_HS_SEL       1
#define PMU_PMIC_PWR_ON_IOMUX_SEL    IOMUX_AOND

uint8_t iomux_set_io_ival(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls);
uint8_t iomux_set_io_oval(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls);
uint32_t iomux_set_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id, enum iomux_pull_e pull);
void iomux_ls_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
uint8_t iomux_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  pad_grp,uint8_t ls_per_grp);
uint8_t iomux_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_num,uint32_t pad_num, uint8_t hs_ls,uint8_t  pad_grp,uint8_t ls_per_grp);
void iomux_ls_iof_pullup_cfg(unsigned long IO_MUX_BASE, uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_pulldown_cfg(unsigned long IO_MUX_BASE, uint32_t pad_num, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_ls_iof_loopback_cfg(unsigned long IO_MUX_BASE, uint32_t PER_iof_ival_num ,uint32_t PER_iof_oval_num ,uint32_t pad_num, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr);
void iomux_pu_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pd_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pu_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pd_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_num);
void iomux_pad_phy_ctrl(unsigned long IO_MUX_BASE, uint32_t pad_num ,uint32_t ctrl );
uint32_t iomux_get_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id);

/* --------------------------------------------- sequence gen hardware config interface --------------------------------------------- */
void iomux_seg_init(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef *init);
void iomux_seq_step_cfg(unsigned long IO_MUX_BASE, uint32_t sequence_step);
uint32_t iomux_get_write_ptr(unsigned long IO_MUX_BASE);
uint32_t iomux_get_remain_space(unsigned long IO_MUX_BASE);
void iomux_seqence_gen_pad_cfg(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index);
void iomux_seqence_gen_ie_disable(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index);
void iomux_get_seqinfo(unsigned long IO_MUX_BASE, IOMUX_SeqInfoTypedef *sequence_info);
void iomux_wrap_mode_cfg(unsigned long IO_MUX_BASE, ControlStatus status);
/* --------------------------------------------- sequence gen software produces data interface --------------------------------------------- */
uint64_t pack_pads_to_64bit(SEQ_PAD pads[SEQUENCE_PAD_NUM_PER_FIFO]);
void iomux_send_byte_uart(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data);

void iomux_send_addr_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t addr);
void iomux_send_byte_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data);
void iomux_send_stop_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init);

#ifdef __cplusplus
}
#endif
#endif
