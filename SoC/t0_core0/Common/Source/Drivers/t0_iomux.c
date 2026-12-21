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
/* Includes ------------------------------------------------------------------*/
#include "t0.h"
#include "t0_iomux.h"

/**
 * @file     t0_iomux.c
 * @brief    This file contains all the functions prototypes for the IOMUX firmware
  */

/**
  * \brief  Bit fields of the pad control register.
  */
struct pad_control_t {
	uint32_t ie_sel : 1;
    uint32_t pd_sel : 1;
    uint32_t pu_sel : 1;
    uint32_t oe_sel : 1;
    uint32_t do_sel : 2;
    uint32_t bus_keep_sel : 1;
    uint32_t Reserved : 25;
} __attribute__((packed, aligned(4)));

/**
  * \brief  Layout of one pad configuration entry: physical configuration,
  *         pad control bits and pad_spw.
  */
struct pad_config_t {
    struct pad_physical_config_t pad_phy_cfg;
    struct pad_control_t pad_ctl;
    uint32_t pad_spw;
}__attribute__((packed, aligned(4)));

/**
  * \brief  Placeholder structure for the IOMUX register layout.
  */
struct iomux_s{

}__attribute__((packed, aligned(4)));

/**
  * \brief  Table mapping each pad id to its pad group index.
  */
struct pad_group pad_goup_info[]=
{

    { .pad_id = 0,.group_id=0},

    { .pad_id = 1,.group_id=0},

    { .pad_id = 2,.group_id=0},

    { .pad_id = 3,.group_id=0},

    { .pad_id = 4,.group_id=0},

    { .pad_id = 5,.group_id=0},

    { .pad_id = 6,.group_id=0},

    { .pad_id = 7,.group_id=0},

    { .pad_id = 8,.group_id=0},

    { .pad_id = 9,.group_id=0},

    { .pad_id = 10,.group_id=0},

    { .pad_id = 11,.group_id=0},

    { .pad_id = 12,.group_id=0},

    { .pad_id = 13,.group_id=0},

    { .pad_id = 14,.group_id=0},

    { .pad_id = 15,.group_id=0},

    { .pad_id = 16,.group_id=0},

    { .pad_id = 17,.group_id=0},

    { .pad_id = 18,.group_id=0},

    { .pad_id = 19,.group_id=0},

    { .pad_id = 20,.group_id=0},

    { .pad_id = 21,.group_id=0},

    { .pad_id = 22,.group_id=1},

    { .pad_id = 23,.group_id=1},

    { .pad_id = 24,.group_id=1},

    { .pad_id = 25,.group_id=1},

    { .pad_id = 26,.group_id=1},

    { .pad_id = 27,.group_id=1},

    { .pad_id = 28,.group_id=1},

    { .pad_id = 29,.group_id=1},

    { .pad_id = 30,.group_id=1},

    { .pad_id = 31,.group_id=1},

    { .pad_id = 32,.group_id=1},

    { .pad_id = 33,.group_id=1},

    { .pad_id = 34,.group_id=1},

    { .pad_id = 35,.group_id=1},

    { .pad_id = 36,.group_id=1},

    { .pad_id = 37,.group_id=1},

    { .pad_id = 38,.group_id=1},

    { .pad_id = 39,.group_id=1},

    { .pad_id = 40,.group_id=1},

    { .pad_id = 41,.group_id=1},

    { .pad_id = 42,.group_id=1},

    { .pad_id = 43,.group_id=2},

    { .pad_id = 44,.group_id=2},

    { .pad_id = 45,.group_id=2},

    { .pad_id = 46,.group_id=2},

    { .pad_id = 47,.group_id=2},

    { .pad_id = 48,.group_id=2},

    { .pad_id = 49,.group_id=2},

    { .pad_id = 50,.group_id=2},

    { .pad_id = 51,.group_id=2},

    { .pad_id = 52,.group_id=2},

    { .pad_id = 53,.group_id=2},

    { .pad_id = 54,.group_id=2},

    { .pad_id = 55,.group_id=2},

    { .pad_id = 56,.group_id=2},

    { .pad_id = 57,.group_id=2},

    { .pad_id = 58,.group_id=2},

    { .pad_id = 59,.group_id=2},

    { .pad_id = 60,.group_id=2},

    { .pad_id = 61,.group_id=2},

    { .pad_id = 62,.group_id=2},

    { .pad_id = 63,.group_id=2},

    { .pad_id = 64,.group_id=3},

    { .pad_id = 65,.group_id=3},

    { .pad_id = 66,.group_id=3},

    { .pad_id = 67,.group_id=3},

    { .pad_id = 68,.group_id=3},

    { .pad_id = 69,.group_id=3},

    { .pad_id = 70,.group_id=3},

    { .pad_id = 71,.group_id=3},

    { .pad_id = 72,.group_id=3},

    { .pad_id = 73,.group_id=3},

    { .pad_id = 74,.group_id=3},

    { .pad_id = 75,.group_id=3},

    { .pad_id = 76,.group_id=3},

    { .pad_id = 77,.group_id=3},

    { .pad_id = 78,.group_id=3},

    { .pad_id = 79,.group_id=3},

    { .pad_id = 80,.group_id=3},

    { .pad_id = 81,.group_id=3},

    { .pad_id = 82,.group_id=3},

    { .pad_id = 83,.group_id=3},

    { .pad_id = 84,.group_id=3},

    { .pad_id = 85,.group_id=4},

    { .pad_id = 86,.group_id=4},

    { .pad_id = 87,.group_id=4},

    { .pad_id = 88,.group_id=4},

    { .pad_id = 89,.group_id=4},

    { .pad_id = 90,.group_id=4},

    { .pad_id = 91,.group_id=4},

    { .pad_id = 92,.group_id=4},

    { .pad_id = 93,.group_id=4},

    { .pad_id = 94,.group_id=4},

    { .pad_id = 95,.group_id=4},

    { .pad_id = 96,.group_id=4},

    { .pad_id = 97,.group_id=4},

    { .pad_id = 98,.group_id=4},

    { .pad_id = 99,.group_id=4},

    { .pad_id = 100,.group_id=4},

    { .pad_id = 101,.group_id=4},

    { .pad_id = 102,.group_id=4},

    { .pad_id = 103,.group_id=4},

    { .pad_id = 104,.group_id=4},

    { .pad_id = 105,.group_id=4},

    { .pad_id = 106,.group_id=5},

    { .pad_id = 107,.group_id=5},

    { .pad_id = 108,.group_id=5},

    { .pad_id = 109,.group_id=5},

    { .pad_id = 110,.group_id=5},

    { .pad_id = 111,.group_id=5},

    { .pad_id = 112,.group_id=5},

    { .pad_id = 113,.group_id=5},

    { .pad_id = 114,.group_id=5},

    { .pad_id = 115,.group_id=5},

    { .pad_id = 116,.group_id=5},

    { .pad_id = 117,.group_id=5},

    { .pad_id = 118,.group_id=5},

    { .pad_id = 119,.group_id=5},

    { .pad_id = 120,.group_id=5},

    { .pad_id = 121,.group_id=5},

    { .pad_id = 122,.group_id=5},

    { .pad_id = 123,.group_id=5},

    { .pad_id = 124,.group_id=5},

    { .pad_id = 125,.group_id=5},

    { .pad_id = 126,.group_id=5},

    { .pad_id = 127,.group_id=6},

    { .pad_id = 128,.group_id=6},

    { .pad_id = 129,.group_id=6},

    { .pad_id = 130,.group_id=6},

    { .pad_id = 131,.group_id=6},

    { .pad_id = 132,.group_id=6},

    { .pad_id = 133,.group_id=6},

    { .pad_id = 134,.group_id=6},

    { .pad_id = 135,.group_id=6},

    { .pad_id = 136,.group_id=6},

    { .pad_id = 137,.group_id=6},

    { .pad_id = 138,.group_id=6},

    { .pad_id = 139,.group_id=6},

    { .pad_id = 140,.group_id=6},

    { .pad_id = 141,.group_id=6},

    { .pad_id = 142,.group_id=6},

    { .pad_id = 143,.group_id=6},

    { .pad_id = 144,.group_id=6},

    { .pad_id = 145,.group_id=6},

    { .pad_id = 146,.group_id=6},

    { .pad_id = 147,.group_id=6},

    { .pad_id = 148,.group_id=7},

    { .pad_id = 149,.group_id=7},

    { .pad_id = 150,.group_id=7},

    { .pad_id = 151,.group_id=7},

    { .pad_id = 152,.group_id=7},

    { .pad_id = 153,.group_id=7},

    { .pad_id = 154,.group_id=7},

    { .pad_id = 155,.group_id=7},

    { .pad_id = 156,.group_id=7},

    { .pad_id = 157,.group_id=7},

    { .pad_id = 158,.group_id=7},

    { .pad_id = 159,.group_id=7},

    { .pad_id = 160,.group_id=7},

    { .pad_id = 161,.group_id=7},

    { .pad_id = 162,.group_id=7},

    { .pad_id = 163,.group_id=7},

    { .pad_id = 164,.group_id=7},

    { .pad_id = 165,.group_id=7},

    { .pad_id = 166,.group_id=7},

    { .pad_id = 167,.group_id=7},

    { .pad_id = 168,.group_id=7},
};

/**
  * \brief  Table mapping each low-speed IOF id to its IOF group.
  */
struct ls_iof_t ls_iof[]={

    {.iof_id = 0, .grp_id=0},

    {.iof_id = 1, .grp_id=1},

    {.iof_id = 2, .grp_id=2},

    {.iof_id = 3, .grp_id=0},

    {.iof_id = 4, .grp_id=0},

    {.iof_id = 5, .grp_id=0},

    {.iof_id = 6, .grp_id=0},

    {.iof_id = 7, .grp_id=0},

    {.iof_id = 8, .grp_id=0},

    {.iof_id = 9, .grp_id=0},

    {.iof_id = 10, .grp_id=0},

    {.iof_id = 11, .grp_id=0},

    {.iof_id = 12, .grp_id=0},

    {.iof_id = 13, .grp_id=0},

    {.iof_id = 14, .grp_id=0},

    {.iof_id = 15, .grp_id=0},

    {.iof_id = 16, .grp_id=0},

    {.iof_id = 17, .grp_id=0},

    {.iof_id = 18, .grp_id=0},

    {.iof_id = 19, .grp_id=0},

    {.iof_id = 20, .grp_id=0},

    {.iof_id = 21, .grp_id=0},

    {.iof_id = 22, .grp_id=0},

    {.iof_id = 23, .grp_id=0},

    {.iof_id = 24, .grp_id=0},

    {.iof_id = 25, .grp_id=0},

    {.iof_id = 26, .grp_id=0},

    {.iof_id = 27, .grp_id=0},

    {.iof_id = 28, .grp_id=0},

    {.iof_id = 29, .grp_id=0},

    {.iof_id = 30, .grp_id=0},

    {.iof_id = 31, .grp_id=0},

    {.iof_id = 32, .grp_id=0},

    {.iof_id = 33, .grp_id=0},

    {.iof_id = 34, .grp_id=0},

    {.iof_id = 35, .grp_id=0},

    {.iof_id = 36, .grp_id=0},

    {.iof_id = 37, .grp_id=0},

    {.iof_id = 38, .grp_id=0},

    {.iof_id = 39, .grp_id=0},

    {.iof_id = 40, .grp_id=0},

    {.iof_id = 41, .grp_id=0},

    {.iof_id = 42, .grp_id=0},

    {.iof_id = 43, .grp_id=0},

    {.iof_id = 44, .grp_id=0},

    {.iof_id = 45, .grp_id=0},

    {.iof_id = 46, .grp_id=0},

    {.iof_id = 47, .grp_id=0},

    {.iof_id = 48, .grp_id=1},

    {.iof_id = 49, .grp_id=1},

    {.iof_id = 50, .grp_id=1},

    {.iof_id = 51, .grp_id=1},

    {.iof_id = 52, .grp_id=1},

    {.iof_id = 53, .grp_id=1},

    {.iof_id = 54, .grp_id=1},

    {.iof_id = 55, .grp_id=1},

    {.iof_id = 56, .grp_id=1},

    {.iof_id = 57, .grp_id=1},

    {.iof_id = 58, .grp_id=1},

    {.iof_id = 59, .grp_id=1},

    {.iof_id = 60, .grp_id=1},

    {.iof_id = 61, .grp_id=1},

    {.iof_id = 62, .grp_id=1},

    {.iof_id = 63, .grp_id=1},

    {.iof_id = 64, .grp_id=1},

    {.iof_id = 65, .grp_id=1},

    {.iof_id = 66, .grp_id=1},

    {.iof_id = 67, .grp_id=1},

    {.iof_id = 68, .grp_id=1},

    {.iof_id = 69, .grp_id=1},

    {.iof_id = 70, .grp_id=1},

    {.iof_id = 71, .grp_id=1},

    {.iof_id = 72, .grp_id=1},

    {.iof_id = 73, .grp_id=1},

    {.iof_id = 74, .grp_id=1},

    {.iof_id = 75, .grp_id=1},

    {.iof_id = 76, .grp_id=1},

    {.iof_id = 77, .grp_id=1},

    {.iof_id = 78, .grp_id=1},

    {.iof_id = 79, .grp_id=1},

    {.iof_id = 80, .grp_id=1},

    {.iof_id = 81, .grp_id=1},

    {.iof_id = 82, .grp_id=1},

    {.iof_id = 83, .grp_id=1},

    {.iof_id = 84, .grp_id=1},

    {.iof_id = 85, .grp_id=1},

    {.iof_id = 86, .grp_id=1},

    {.iof_id = 87, .grp_id=1},

    {.iof_id = 88, .grp_id=1},

    {.iof_id = 89, .grp_id=1},

    {.iof_id = 90, .grp_id=1},

    {.iof_id = 91, .grp_id=1},

    {.iof_id = 92, .grp_id=1},

    {.iof_id = 93, .grp_id=1},

    {.iof_id = 94, .grp_id=1},

    {.iof_id = 95, .grp_id=1},

    {.iof_id = 96, .grp_id=1},

    {.iof_id = 97, .grp_id=1},

    {.iof_id = 98, .grp_id=1},

    {.iof_id = 99, .grp_id=1},

    {.iof_id = 100, .grp_id=1},

    {.iof_id = 101, .grp_id=1},

    {.iof_id = 102, .grp_id=1},

    {.iof_id = 103, .grp_id=1},

    {.iof_id = 104, .grp_id=1},

    {.iof_id = 105, .grp_id=1},

    {.iof_id = 106, .grp_id=1},

    {.iof_id = 107, .grp_id=2},

    {.iof_id = 108, .grp_id=2},

    {.iof_id = 109, .grp_id=2},

    {.iof_id = 110, .grp_id=2},

    {.iof_id = 111, .grp_id=2},

    {.iof_id = 112, .grp_id=2},

    {.iof_id = 113, .grp_id=2},

    {.iof_id = 114, .grp_id=2},

    {.iof_id = 115, .grp_id=2},

    {.iof_id = 116, .grp_id=2},

    {.iof_id = 117, .grp_id=2},

    {.iof_id = 118, .grp_id=2},

    {.iof_id = 119, .grp_id=2},

    {.iof_id = 120, .grp_id=2},

    {.iof_id = 121, .grp_id=2},

    {.iof_id = 122, .grp_id=2},

    {.iof_id = 123, .grp_id=2},

    {.iof_id = 124, .grp_id=2},

    {.iof_id = 125, .grp_id=2},

    {.iof_id = 126, .grp_id=2},

    {.iof_id = 127, .grp_id=2},

    {.iof_id = 128, .grp_id=2},

    {.iof_id = 129, .grp_id=2},

    {.iof_id = 130, .grp_id=2},

    {.iof_id = 131, .grp_id=2},

    {.iof_id = 132, .grp_id=2},

    {.iof_id = 133, .grp_id=2},

    {.iof_id = 134, .grp_id=2},

    {.iof_id = 135, .grp_id=2},

    {.iof_id = 136, .grp_id=2},

    {.iof_id = 137, .grp_id=2},

    {.iof_id = 138, .grp_id=2},

    {.iof_id = 139, .grp_id=2},

    {.iof_id = 140, .grp_id=2},

    {.iof_id = 141, .grp_id=2},

    {.iof_id = 142, .grp_id=2},

    {.iof_id = 143, .grp_id=2},

    {.iof_id = 144, .grp_id=2},

    {.iof_id = 145, .grp_id=2},

    {.iof_id = 146, .grp_id=2},

    {.iof_id = 147, .grp_id=2},

    {.iof_id = 148, .grp_id=2},

    {.iof_id = 149, .grp_id=2},

    {.iof_id = 150, .grp_id=2},

    {.iof_id = 151, .grp_id=2},

    {.iof_id = 152, .grp_id=2},

    {.iof_id = 153, .grp_id=2},

    {.iof_id = 154, .grp_id=2},

    {.iof_id = 155, .grp_id=2},

    {.iof_id = 156, .grp_id=2},

    {.iof_id = 157, .grp_id=2},

    {.iof_id = 158, .grp_id=2},

    {.iof_id = 159, .grp_id=2},

    {.iof_id = 160, .grp_id=2},

    {.iof_id = 161, .grp_id=2},

    {.iof_id = 162, .grp_id=2},

    {.iof_id = 163, .grp_id=3},

    {.iof_id = 164, .grp_id=3},

    {.iof_id = 165, .grp_id=3},

    {.iof_id = 166, .grp_id=3},

    {.iof_id = 167, .grp_id=3},

    {.iof_id = 168, .grp_id=3},

    {.iof_id = 169, .grp_id=3},

    {.iof_id = 170, .grp_id=3},

    {.iof_id = 171, .grp_id=3},

    {.iof_id = 172, .grp_id=3},

    {.iof_id = 173, .grp_id=3},

    {.iof_id = 174, .grp_id=3},

    {.iof_id = 175, .grp_id=3},

    {.iof_id = 176, .grp_id=3},

    {.iof_id = 177, .grp_id=3},

    {.iof_id = 178, .grp_id=3},

    {.iof_id = 179, .grp_id=3},

    {.iof_id = 180, .grp_id=3},

    {.iof_id = 181, .grp_id=3},

    {.iof_id = 182, .grp_id=3},

    {.iof_id = 183, .grp_id=3},

    {.iof_id = 184, .grp_id=3},

    {.iof_id = 185, .grp_id=3},

    {.iof_id = 186, .grp_id=3},

    {.iof_id = 187, .grp_id=3},

    {.iof_id = 188, .grp_id=3},

    {.iof_id = 189, .grp_id=3},

    {.iof_id = 190, .grp_id=3},

    {.iof_id = 191, .grp_id=3},

    {.iof_id = 192, .grp_id=3},

    {.iof_id = 193, .grp_id=3},

    {.iof_id = 194, .grp_id=3},

    {.iof_id = 195, .grp_id=3},

    {.iof_id = 196, .grp_id=3},

    {.iof_id = 197, .grp_id=3},

    {.iof_id = 198, .grp_id=3},

    {.iof_id = 199, .grp_id=3},

    {.iof_id = 200, .grp_id=3},

    {.iof_id = 201, .grp_id=3},

    {.iof_id = 202, .grp_id=3},

    {.iof_id = 203, .grp_id=3},

    {.iof_id = 204, .grp_id=3},

    {.iof_id = 205, .grp_id=3},

    {.iof_id = 206, .grp_id=3},

    {.iof_id = 207, .grp_id=3},

    {.iof_id = 208, .grp_id=3},

    {.iof_id = 209, .grp_id=3},

    {.iof_id = 210, .grp_id=3},

    {.iof_id = 211, .grp_id=3},

    {.iof_id = 212, .grp_id=3},

    {.iof_id = 213, .grp_id=3},

    {.iof_id = 214, .grp_id=3},

    {.iof_id = 215, .grp_id=3},

    {.iof_id = 216, .grp_id=3},

    {.iof_id = 217, .grp_id=3},

    {.iof_id = 218, .grp_id=4},

    {.iof_id = 219, .grp_id=4},

    {.iof_id = 220, .grp_id=4},

    {.iof_id = 221, .grp_id=4},

    {.iof_id = 222, .grp_id=4},

    {.iof_id = 223, .grp_id=4},

    {.iof_id = 224, .grp_id=4},

    {.iof_id = 225, .grp_id=4},

    {.iof_id = 226, .grp_id=4},

    {.iof_id = 227, .grp_id=4},

    {.iof_id = 228, .grp_id=4},

    {.iof_id = 229, .grp_id=4},

    {.iof_id = 230, .grp_id=4},

    {.iof_id = 231, .grp_id=4},

    {.iof_id = 232, .grp_id=4},

    {.iof_id = 233, .grp_id=4},

    {.iof_id = 234, .grp_id=4},

    {.iof_id = 235, .grp_id=4},

    {.iof_id = 236, .grp_id=4},

    {.iof_id = 237, .grp_id=4},

    {.iof_id = 238, .grp_id=4},

    {.iof_id = 239, .grp_id=4},

    {.iof_id = 240, .grp_id=4},

    {.iof_id = 241, .grp_id=4},

    {.iof_id = 242, .grp_id=4},

    {.iof_id = 243, .grp_id=4},

    {.iof_id = 244, .grp_id=4},

    {.iof_id = 245, .grp_id=4},

    {.iof_id = 246, .grp_id=4},

    {.iof_id = 247, .grp_id=4},

    {.iof_id = 248, .grp_id=4},

    {.iof_id = 249, .grp_id=4},

    {.iof_id = 250, .grp_id=4},

    {.iof_id = 251, .grp_id=4},

    {.iof_id = 252, .grp_id=4},

    {.iof_id = 253, .grp_id=4},

    {.iof_id = 254, .grp_id=4},

    {.iof_id = 255, .grp_id=4},

    {.iof_id = 256, .grp_id=4},

    {.iof_id = 257, .grp_id=4},

    {.iof_id = 258, .grp_id=4},

    {.iof_id = 259, .grp_id=4},

    {.iof_id = 260, .grp_id=4},

    {.iof_id = 261, .grp_id=4},

    {.iof_id = 262, .grp_id=4},

    {.iof_id = 263, .grp_id=4},

    {.iof_id = 264, .grp_id=4},

    {.iof_id = 265, .grp_id=4},

    {.iof_id = 266, .grp_id=4},

    {.iof_id = 267, .grp_id=4},

    {.iof_id = 268, .grp_id=5},

    {.iof_id = 269, .grp_id=5},

    {.iof_id = 270, .grp_id=5},

    {.iof_id = 271, .grp_id=5},

    {.iof_id = 272, .grp_id=5},

    {.iof_id = 273, .grp_id=5},

    {.iof_id = 274, .grp_id=5},

    {.iof_id = 275, .grp_id=5},

    {.iof_id = 276, .grp_id=5},

    {.iof_id = 277, .grp_id=5},

    {.iof_id = 278, .grp_id=5},

    {.iof_id = 279, .grp_id=5},

    {.iof_id = 280, .grp_id=5},

    {.iof_id = 281, .grp_id=5},

    {.iof_id = 282, .grp_id=5},

    {.iof_id = 283, .grp_id=5},

    {.iof_id = 284, .grp_id=5},

    {.iof_id = 285, .grp_id=5},

    {.iof_id = 286, .grp_id=5},

    {.iof_id = 287, .grp_id=5},

    {.iof_id = 288, .grp_id=5},

    {.iof_id = 289, .grp_id=5},

    {.iof_id = 290, .grp_id=5},

    {.iof_id = 291, .grp_id=5},

    {.iof_id = 292, .grp_id=5},

    {.iof_id = 293, .grp_id=5},

    {.iof_id = 294, .grp_id=5},

    {.iof_id = 295, .grp_id=5},

    {.iof_id = 296, .grp_id=5},

    {.iof_id = 297, .grp_id=5},

    {.iof_id = 298, .grp_id=5},

    {.iof_id = 299, .grp_id=5},

    {.iof_id = 300, .grp_id=5},

    {.iof_id = 301, .grp_id=5},

    {.iof_id = 302, .grp_id=5},

    {.iof_id = 303, .grp_id=5},

    {.iof_id = 304, .grp_id=5},

    {.iof_id = 305, .grp_id=5},

    {.iof_id = 306, .grp_id=5},

    {.iof_id = 307, .grp_id=5},

    {.iof_id = 308, .grp_id=5},

    {.iof_id = 309, .grp_id=5},

    {.iof_id = 310, .grp_id=5},

    {.iof_id = 311, .grp_id=5},

    {.iof_id = 312, .grp_id=5},

    {.iof_id = 313, .grp_id=5},

    {.iof_id = 314, .grp_id=5},

    {.iof_id = 315, .grp_id=5},

    {.iof_id = 316, .grp_id=5},

    {.iof_id = 317, .grp_id=6},

    {.iof_id = 318, .grp_id=6},

    {.iof_id = 319, .grp_id=6},

    {.iof_id = 320, .grp_id=6},

    {.iof_id = 321, .grp_id=6},

    {.iof_id = 322, .grp_id=6},

    {.iof_id = 323, .grp_id=6},

    {.iof_id = 324, .grp_id=6},

    {.iof_id = 325, .grp_id=6},

    {.iof_id = 326, .grp_id=6},

    {.iof_id = 327, .grp_id=6},

    {.iof_id = 328, .grp_id=6},

    {.iof_id = 329, .grp_id=6},

    {.iof_id = 330, .grp_id=6},

    {.iof_id = 331, .grp_id=6},

    {.iof_id = 332, .grp_id=6},

    {.iof_id = 333, .grp_id=6},

    {.iof_id = 334, .grp_id=6},

    {.iof_id = 335, .grp_id=6},

    {.iof_id = 336, .grp_id=6},

    {.iof_id = 337, .grp_id=6},

    {.iof_id = 338, .grp_id=6},

    {.iof_id = 339, .grp_id=6},

    {.iof_id = 340, .grp_id=6},

    {.iof_id = 341, .grp_id=6},

    {.iof_id = 342, .grp_id=6},

    {.iof_id = 343, .grp_id=6},

    {.iof_id = 344, .grp_id=6},

    {.iof_id = 345, .grp_id=6},

    {.iof_id = 346, .grp_id=6},

    {.iof_id = 347, .grp_id=6},

    {.iof_id = 348, .grp_id=6},

    {.iof_id = 349, .grp_id=6},

    {.iof_id = 350, .grp_id=6},

    {.iof_id = 351, .grp_id=6},

    {.iof_id = 352, .grp_id=6},

    {.iof_id = 353, .grp_id=6},

    {.iof_id = 354, .grp_id=6},

    {.iof_id = 355, .grp_id=6},

    {.iof_id = 356, .grp_id=6},

    {.iof_id = 357, .grp_id=6},

    {.iof_id = 358, .grp_id=6},

    {.iof_id = 359, .grp_id=6},

    {.iof_id = 360, .grp_id=6},

    {.iof_id = 361, .grp_id=7},

    {.iof_id = 362, .grp_id=7},

    {.iof_id = 363, .grp_id=7},

    {.iof_id = 364, .grp_id=7},

    {.iof_id = 365, .grp_id=7},

    {.iof_id = 366, .grp_id=7},

    {.iof_id = 367, .grp_id=7},

    {.iof_id = 368, .grp_id=7},

    {.iof_id = 369, .grp_id=7},

    {.iof_id = 370, .grp_id=7},

    {.iof_id = 371, .grp_id=7},

    {.iof_id = 372, .grp_id=7},

    {.iof_id = 373, .grp_id=7},

    {.iof_id = 374, .grp_id=7},

    {.iof_id = 375, .grp_id=7},

    {.iof_id = 376, .grp_id=7},

    {.iof_id = 377, .grp_id=7},

    {.iof_id = 378, .grp_id=7},

    {.iof_id = 379, .grp_id=7},

    {.iof_id = 380, .grp_id=7},

    {.iof_id = 381, .grp_id=7},

    {.iof_id = 382, .grp_id=7},

    {.iof_id = 383, .grp_id=7},

    {.iof_id = 384, .grp_id=7},

    {.iof_id = 385, .grp_id=7},

    {.iof_id = 386, .grp_id=7},

    {.iof_id = 387, .grp_id=7},

    {.iof_id = 388, .grp_id=7},

    {.iof_id = 389, .grp_id=7},

    {.iof_id = 390, .grp_id=7},

    {.iof_id = 391, .grp_id=7},

    {.iof_id = 392, .grp_id=7},

    {.iof_id = 393, .grp_id=7},

    {.iof_id = 394, .grp_id=7},

    {.iof_id = 395, .grp_id=7},

    {.iof_id = 396, .grp_id=7},

    {.iof_id = 397, .grp_id=7},

    {.iof_id = 398, .grp_id=7},

    {.iof_id = 399, .grp_id=7},

    {.iof_id = 400, .grp_id=7},

    {.iof_id = 401, .grp_id=7},

    {.iof_id = 402, .grp_id=7},

    {.iof_id = 403, .grp_id=7},
};

/**
  * \brief  Table giving the start and end low-speed IOF ids of each IOF group.
  */
struct ls_grp_iof_t ls_grp_iof[]={

    {.grp_iof_start_id = 0, .grp_iof_end_id=47},
    {.grp_iof_start_id = 1, .grp_iof_end_id=106},
    {.grp_iof_start_id = 2, .grp_iof_end_id=162},
    {.grp_iof_start_id = 163, .grp_iof_end_id=217},
    {.grp_iof_start_id = 218, .grp_iof_end_id=267},
    {.grp_iof_start_id = 268, .grp_iof_end_id=316},
    {.grp_iof_start_id = 317, .grp_iof_end_id=360},
    {.grp_iof_start_id = 361, .grp_iof_end_id=403},

};

/**
  * \brief  Static configuration table of all pads (PAD0..PAD168).
  */
static const struct pad_config_t iomux_physical_config[PAD_NUM]={

    /* PAD0 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD1 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD2 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD3 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD4 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD5 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD6 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD7 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD8 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD9 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD10 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD11 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD12 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD13 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD14 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD15 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD16 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD17 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD18 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD19 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD20 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD21 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD22 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD23 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD24 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD25 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD26 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD27 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD28 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD29 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD30 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD31 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD32 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD33 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD34 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD35 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD36 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD37 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD38 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD39 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD40 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD41 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD42 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD43 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD44 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD45 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD46 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD47 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD48 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD49 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD50 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD51 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD52 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD53 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD54 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD55 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD56 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD57 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD58 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD59 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD60 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD61 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD62 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD63 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD64 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD65 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD66 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD67 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD68 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD69 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD70 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD71 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD72 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD73 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD74 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD75 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD76 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD77 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD78 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD79 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD80 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD81 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD82 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD83 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD84 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD85 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD86 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD87 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD88 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD89 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD90 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD91 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD92 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD93 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD94 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD95 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD96 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD97 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD98 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD99 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD100 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD101 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD102 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD103 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD104 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD105 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD106 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD107 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD108 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD109 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD110 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD111 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD112 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD113 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD114 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD115 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD116 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD117 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD118 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD119 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD120 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD121 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD122 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD123 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD124 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD125 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 1,},
        .pad_spw       = 1,
    },

    /* PAD126 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD127 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD128 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD129 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD130 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD131 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD132 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD133 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD134 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD135 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD136 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD137 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD138 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD139 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD140 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD141 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD142 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD143 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD144 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD145 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD146 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD147 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD148 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD149 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD150 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 1,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 0,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD151 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD152 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD153 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD154 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD155 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD156 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD157 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD158 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD159 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 1,
        .pd_sel        = 1,
        .pu_sel        = 1,
        .oe_sel        = 1,
        .do_sel        = 1,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD160 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD161 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD162 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD163 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD164 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD165 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD166 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD167 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },

    /* PAD168 */
    {
        {.ie_en        = 1 ,
        .ie_inv        = 0 ,
        .oe_en         = 0,
        .oe_inv        = 0,
        .do_val        = 0,
        .do_inv        = 0,
        .ds            = 3,
        .pd            = 0,
        .pu            = 0,
        .spu           = 0,
        .st            = 0,
        .sl            = 0,
        .analog_en     = 0,
        .sw_bus_keep   = 0},
        {.ie_sel       = 0,
        .pd_sel        = 0,
        .pu_sel        = 0,
        .oe_sel        = 0,
        .do_sel        = 0,
        .bus_keep_sel  = 0,},
        .pad_spw       = 1,
    },
};

/**
  * \brief  Get the table index of the specified pad in pad_goup_info.
  * \param  pad_id: specifies the pad id.
  * \return Table index of the pad, or 0xFFFFFFFF if not found.
  */
static uint32_t get_pad_group(uint32_t pad_id)
{
    uint32_t index=0xFFFFFFFF;
    if(pad_goup_info[pad_id].pad_id != pad_id)
    {
        for(int i=0; i<pad_id; i++)
        {
            if(pad_goup_info[i].pad_id == pad_id)
            {
                index=i;
                break;
            }
        }
    }else{
        index=pad_id;
    }
    return index ;
}

/**
  * \brief  Clear the low-speed input source selection slot of an IOF.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id whose group selects the register set.
  * \param  per_iof_id: specifies the low-speed IOF slot index.
  * \return 0.
  * \note   The slot is written with PAD_NUM + 1 to mark no pad selected.
  */
static uint32_t iomux_set_io_raw(uint32_t IO_MUX_BASE, uint32_t pad_id, uint32_t per_iof_id)
{

    REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(pad_goup_info[pad_id].group_id) + 0x4 * per_iof_id))= PAD_NUM+1 ;

    return 0;
}

/**
  * \brief  Configure a low-speed pad's IOF function and output control.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id to configure.
  * \param  hs_ls: value written to HS_CHNL_SEL.
  * \param  per_iof_id: peripheral IOF id written to LS_SRC_SEL.
  * \return 0.
  * \note   Sets DO_SEL_HS and OE_SEL_HS_CHANNEL in the pad control register.
  */
static uint32_t iomux_set_io_func(uint32_t IO_MUX_BASE, uint32_t pad_id,uint32_t hs_ls,uint32_t per_iof_id)
{
    uint32_t pad_index;
    uint32_t * addr;
    pad_index=get_pad_group(pad_id);

    addr = ADDR32P(IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id));
    addr[pad_id] = per_iof_id ;
    addr = ADDR32P(IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id));
    addr[pad_id] = hs_ls;
    addr = ADDR32P(IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id));
    addr[pad_id] |= DO_SEL_HS | OE_SEL_HS_CHANNEL  ;

    return 0;
}

/**
  * \brief  Release a pad from all low-speed IOF input slots of its group.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id to unmap.
  * \return 0.
  */
static uint32_t set_pad_ls_ival_tie0(unsigned long IO_MUX_BASE,uint32_t pad_id)
{
    uint32_t group_id_tmp;
    group_id_tmp = pad_goup_info[pad_id].group_id;
    for(uint32_t i = ls_grp_iof[group_id_tmp].grp_iof_start_id ;i<ls_grp_iof[group_id_tmp].grp_iof_end_id+1; i++)
    {
        if(REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(group_id_tmp) + 0x4 * i))== pad_id)
        {
            REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(group_id_tmp) + 0x4 * i)) = PAD_NUM+1;
        }
    }

    return 0;
}

/**
  * \brief  Configure the output (OVAL) function of a pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the peripheral IOF id or high-speed channel index.
  * \param  pad_id: specifies the pad id to configure.
  * \param  hs_ls: channel/speed selection: 0 low speed, 1..3 high-speed channel, 4/5 direct HS value.
  * \return 0.
  */
uint8_t iomux_set_io_oval(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls)
{
    uint32_t pad_index;
    uint32_t * addr;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
       case 0:

            /* Compare all IO */
            for (int index = 0; index < PAD_NUM; index++) {
                if (REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id)  + 0x4 * pad_id)) == per_iof_id && index != pad_id)
                    iomux_set_io_raw(IO_MUX_BASE,index, per_iof_id);
            }
            iomux_set_io_func(IO_MUX_BASE,pad_id,hs_ls, per_iof_id);
            break;
        case 1:
        case 2:
        case 3:
            addr = ADDR32P(IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[per_iof_id] = hs_ls;
            addr = ADDR32P(IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[per_iof_id] |=  DO_SEL_HS | OE_SEL_HS_CHANNEL; ;

            break;
        case 4:
        case 5:
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
        default:
            break;
    }
    return 0;
}

/**
  * \brief  Configure the input (IVAL) function of a pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the peripheral IOF id or high-speed channel index.
  * \param  pad_id: specifies the pad id to configure.
  * \param  hs_ls: channel/speed selection: 0 low speed, 1..3 high-speed channel.
  * \return 0.
  * \note   High-speed mode releases the pad's low-speed input slots first.
  */
uint8_t iomux_set_io_ival(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls)
{
    uint32_t pad_index;
    uint32_t * addr;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
        case 0:

            addr = ADDR32P(IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[pad_id]= per_iof_id ;
            addr = ADDR32P(IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[per_iof_id]= pad_id ;
            addr = ADDR32P(IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[pad_id]|= 0x1 ;
            addr[pad_id]&= ~(BIT(3)) ;

            break;
        case 1:
        case 2:
        case 3:
            set_pad_ls_ival_tie0(IO_MUX_BASE,pad_id);
            addr = ADDR32P(IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[per_iof_id]= hs_ls ;
            addr = ADDR32P(IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id));
            addr[per_iof_id] |=  DO_SEL_HS |  IE_SEL;

            break;
        default:
            break    ;
    }
    return 0;
}

/**
  * \brief  Set the pull mode of a pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id to configure.
  * \param  pull: pull mode, see enum iomux_pull_e.
  * \return 0.
  */
uint32_t iomux_set_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id, enum iomux_pull_e pull)
{
    uint32_t pad_index;
    struct pad_physical_config_t * addr;
    pad_index=get_pad_group(pad_id);
    addr = (struct pad_physical_config_t *)ADDR32P(IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id));
    struct pad_physical_config_t cfg = (addr[pad_id]);

    switch(pull){
        case IOMUX_PULL_NONE:
            cfg.pd =0;
            cfg.pu=0;
            cfg.spu=0;
            break;
        case IOMUX_PULL_DOWN:
            cfg.pd =1;
            cfg.pu=0;
            cfg.spu=0;
            break;
        case IOMUX_PULL_UP:
            cfg.pd =0;
            cfg.pu=1;
            cfg.spu=0;
            break;
        case IOMUX_STRONG_PULL_UP:
            cfg.pd =0;
            cfg.pu=1;
            cfg.spu=1;
            break;
        default:
            break;
    }
    addr[pad_id] = cfg;
    return 0;
}

/**
  * \brief  Get the pull mode of a pad from its physical configuration.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id to query.
  * \return Current pull mode, see enum iomux_pull_e.
  */
uint32_t iomux_get_io_pull(unsigned long IO_MUX_BASE, uint32_t pad_id)
{
    enum iomux_pull_e pull;
    uint32_t pad_index;
    struct pad_physical_config_t * addr;
    pad_index=get_pad_group(pad_id);
    addr = (struct pad_physical_config_t *)ADDR32P(IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id));
    struct pad_physical_config_t cfg = (addr[pad_id]);

	if (cfg.pd == 0)
		pull = IOMUX_PULL_NONE;
	else if (cfg.pu == 0)
		pull = IOMUX_PULL_DOWN;
	else if (cfg.spu == 0)
		pull = IOMUX_PULL_UP;
	else
		pull = IOMUX_STRONG_PULL_UP;
	return pull;

}

/**
  * \brief  Switch the specified signals of one pad back to PADx_PHYSICAL_CONTROL.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  * \param  sel_mask: combination of PAD_CONTROL_IE_SEL_MASK/PAD_CONTROL_PD_SEL_MASK/
  *                   PAD_CONTROL_PU_SEL_MASK/PAD_CONTROL_OE_SEL_MASK/PAD_CONTROL_DO_SEL_MASK.
  * \note   Only the given sel bits are cleared, bus_keep_sel(bit7) and the sequence
  *         generator enable(bit9) are kept untouched.
  */
void iomux_pad_ctrl_sel_physical(unsigned long IO_MUX_BASE, uint32_t pad_id, uint32_t sel_mask)
{
    uint32_t pad_index;

    pad_index=get_pad_group(pad_id);

    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) &= ~(sel_mask) ;
}

/**
  * \brief  Set the output value of the specified pad through PADx_PHYSICAL_CONTROL.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  * \param  ctrl: bit mask to be updated, such as DO_VAL/DO_INV/OE_EN/DS.
  * \param  val: 1 to set the bits in ctrl, 0 to clear them.
  * \note   When ctrl contains DO_VAL, OE_EN is enabled automatically, so writing the
  *         output value is enough to drive the pad. Pass (OE_EN, 0) to disable output.
  */
void iomux_pad_phy_ctrl_output(unsigned long IO_MUX_BASE, uint32_t pad_id ,uint32_t ctrl,uint32_t val)
{
    uint32_t pad_index;
    uint32_t reg_ofs;



    pad_index=get_pad_group(pad_id);


    /* select PAD_PHYSICAL as the source of the output value and output enable */
    iomux_pad_ctrl_sel_physical(IO_MUX_BASE, pad_id, PAD_CONTROL_OE_SEL_MASK | PAD_CONTROL_DO_SEL_MASK);

    reg_ofs = IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id;
    if(val==1){
        REG32(reg_ofs) |= ctrl ;
    }else{
        REG32(reg_ofs) &= ~(ctrl) ;
    }

    /* writing the output value implies the pad driver must be enabled */
    if (ctrl & DO_VAL) {
        REG32(reg_ofs) |= OE_EN;
    }
}


/**
  * \brief  Read the input value of the specified pad through PADx_PHYSICAL_CONTROL.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  * \return 0 or 1, the current input level of the pad.
  * \note   This is NOT a pure read interface: it switches ie_sel/pd_sel/pu_sel to
  *         PAD_PHYSICAL and enables IE_EN before reading di_val, otherwise di_val
  *         always reads 0 ("0: input Low or IE disabled").
  */
uint32_t iomux_pad_get_phy_ctrl_ival(unsigned long IO_MUX_BASE, uint32_t pad_id )
{
    uint32_t pad_index;
    uint32_t reg_ofs;

    pad_index=get_pad_group(pad_id);

    /* select PAD_PHYSICAL as the source of the input and pull signals */
    iomux_pad_ctrl_sel_physical(IO_MUX_BASE, pad_id,
                                PAD_CONTROL_IE_SEL_MASK | PAD_CONTROL_PD_SEL_MASK | PAD_CONTROL_PU_SEL_MASK);

    reg_ofs = IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id;
    /* the input buffer must be enabled, otherwise di_val is meaningless */
    REG32(reg_ofs) |= IE_EN;

    return (REG32(reg_ofs) & DI_VAL) ? 1U : 0U;
}

/**
  * \brief  Configurates the specified pad oval.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the iof number from 0 to 31.
  * \param  pad_id:  specifies the LGPIO pin from 0 to 31.
  * \param  hs_ls: high speed/low speed
  * \param  pad_grp: pad group.
  * \param  ls_per_grp: per group in ls mode.
  */

uint8_t iomux_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls,uint8_t  pad_grp,uint8_t ls_per_grp)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
       case 0:
            if(pad_grp != ls_per_grp)
                while(1);
            REG32((IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id)    + 0x4 * pad_id))= per_iof_id ;
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id)  + 0x4 * pad_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id)  + 0x4 * pad_id)) |=  DO_SEL_HS | OE_SEL_HS_CHANNEL ;
            break;
        case 1:
        case 2:
        case 3:
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))|=  DO_SEL_HS | OE_SEL_HS_CHANNEL;
            break;
        case 4:
        case 5:
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
        default:
            break;
    }
    return 0;
}

/**
  * \brief  Configurates the specified pad ival.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the iof number from 0 to 31.
  * \param  pad_id:  specifies the LGPIO pin from 0 to 31.
  * \param  hs_ls: high speed/low speed
  * \param  pad_grp: pad group.
  * \param  ls_per_grp: per group in ls mode.
  */
uint8_t iomux_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls ,uint8_t  pad_grp,uint8_t ls_per_grp)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
        case 0:
            if(pad_grp != ls_per_grp)
                while(1);
            REG32((IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))= per_iof_id ;
            REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(pad_goup_info[pad_id].group_id) + 0x4 * per_iof_id))= pad_id ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= 0x1 ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))&= ~(BIT(3)) ;
            break;
        case 1:
        case 2:
        case 3:
            set_pad_ls_ival_tie0(IO_MUX_BASE,pad_id);
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))|=  DO_SEL_HS |  IE_SEL;
            break;
        default:
            break    ;
    }
    return 0;
}

/**
  * \brief  Configurates the specified pad oval.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the iof number from 0 to 31.
  * \param  pad_id:  specifies the LGPIO pin from 0 to 31.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */

void iomux_ls_iof_oval_cfg(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
       case 0:
            REG32((IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id)    + 0x4 * pad_id))= per_iof_id ;
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) |=  DO_SEL_HS | OE_SEL_HS_CHANNEL ;
            break;
        case 1:
        case 2:
        case 3:
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))|=  DO_SEL_HS | OE_SEL_HS_CHANNEL;
            break;

        default:
            break;
    }
    return;
}

/**
  * \brief  Configurates the specified pad ival.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_id: specifies the iof number from 0 to 31.
  * \param  pad_id:  specifies the LGPIO pin from 0 to 31.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_ival_cfg(unsigned long IO_MUX_BASE, uint32_t per_iof_id,uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    switch(hs_ls)
    {
        case 0:
            REG32((IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_id].group_id) + 0x4 * pad_id))= per_iof_id ;
            REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= pad_id ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= 0x1 ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_id].group_id) + 0x4 * pad_id))&= ~(BIT(3)) ;
            break;
        case 1:
        case 2:
        case 3:

            set_pad_ls_ival_tie0(IO_MUX_BASE,pad_id);
            REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))= hs_ls ;
            REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_id))|=  DO_SEL_HS |  IE_SEL;
            break;
        default:
            break    ;
    }
    return;
}

/**
  * \brief  Set control bits of the specified pad's physical configuration register.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  * \param  ctrl: bit mask to be set, such as IE_EN/PD/PU/OE_EN/DO_VAL.
  */
void iomux_pad_phy_ctrl(unsigned long IO_MUX_BASE, uint32_t pad_id ,uint32_t ctrl )
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= ctrl ;
}

/**
  * \brief  Pull up the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id:  specifies the pad number.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_pullup_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))&= ~(PU) ;
}

/**
  * \brief  Pull down the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id:  specifies the pad number.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_pulldown_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))&= ~(PD) ;
}

/**
  * \brief  Enable the pull-up of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad number.
  * \param  hs_ls: high speed/low speed.
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_pullup_cfg(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= PU ;
}
/**
  * \brief  Disable the pull-up of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad number.
  * \param  hs_ls: high speed/low speed.
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_pullup_cfg_disable(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);

    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) &= ~(BIT(18)) ;
}
/**
  * \brief  Pull down the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id:  specifies the pad number.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_pulldown_cfg(unsigned long IO_MUX_BASE, uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= PD ;
}

/**
  * \brief  Configurates the specified pad only in low speed mode.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  per_iof_ival_num : specified peripheral the iof number of ival.
  * \param  per_iof_oval_num : specified peripheral the iof number of oval.
  * \param  pad_id:  specifies the pad number.
  * \param  hs_ls: high speed/low speed
  * \param  phy_cntr_sel: reserved.
  * \param  phy_cntr: reserved.
  */
void iomux_ls_iof_loopback_cfg(unsigned long IO_MUX_BASE, uint32_t per_iof_ival_num ,uint32_t per_iof_oval_num ,uint32_t pad_id, uint8_t hs_ls ,uint8_t  phy_cntr_sel,uint32_t phy_cntr)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + LS_SRC_SEL_OFS(pad_goup_info[pad_index].group_id)    + 0x4 * pad_id))= per_iof_oval_num ;
    REG32((IO_MUX_BASE + HS_CHNL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))= hs_ls ;
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) |=  DO_SEL_HS | OE_SEL_HS_CHANNEL ;
    REG32((IO_MUX_BASE + LS_SRC0_IVAL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * per_iof_ival_num))= pad_id ;
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id))|= 0x1 ;
}

/**
  * \brief  Select the PAD_PHYSICAL pull-up control of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  */
void iomux_pu_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_id)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) |= PU_SEL ;
}

/**
  * \brief  Select the PAD_PHYSICAL pull-down control of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  */
void iomux_pd_sel_assert(unsigned long IO_MUX_BASE, uint32_t pad_id)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) |= PD_SEL ;
}

/**
  * \brief  Clear the pull-up select bit of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  */
void iomux_pu_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_id)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) &= (uint32_t)(~PU_SEL) ;
}

/**
  * \brief  Clear the pull-down select bit of the specified pad.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  pad_id: specifies the pad id.
  */
void iomux_pd_sel_deassert(unsigned long IO_MUX_BASE, uint32_t pad_id)
{
    uint32_t pad_index;
    pad_index=get_pad_group(pad_id);
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(pad_goup_info[pad_index].group_id) + 0x4 * pad_id)) &= (uint32_t)(~PD_SEL) ;
}

/*
 * State shared with the sequence generator software interface:
 * element_per_code is the number of FIFO entries per sequence step,
 * seq_pad_num is the number of pads in the sequence, and
 * seq_grp_num is the active sequence generator group.
 */
volatile uint32_t element_per_code = 0;
volatile uint32_t seq_pad_num = 0;
volatile uint32_t seq_grp_num = 0;
/* --------------------------------------------- sequence gen hardware config interface --------------------------------------------- */
/**
  * \brief  Initialize the IOMUX sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  init: sequence generator configuration (sequence info, prescaler,
  *               start address, FIFO depth, work mode and used pads).
  */
void iomux_seg_init(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef *init)
{
    /* get sequence info*/
    iomux_get_seqinfo(IOMUX_BASE, &(init->seq_padinfo));
    seq_pad_num = init->seq_padinfo.SeqInfo_bit.seq_pad_num;
    seq_grp_num = init->seq_padinfo.SeqInfo_bit.seq_pad_grp;

    /* enable sequence gen */
    REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) |= SEQUENCE_GEN_ENABLE;

    /* cfg iomux wave prescaler */
    REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) |= ((init->prescaler << SEQUENCE_GEN_PSC_OFFSET) & SEQUENCE_GEN_PSC_MASK);

    /* cfg sequence data addr */
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    REG32(IO_MUX_BASE + SEQUENCE_ST_HIGH(seq_grp_num)) = CAL_ADDR_HI(init->start_addr);
#endif
    REG32(IO_MUX_BASE + SEQUENCE_ST_LOW(seq_grp_num)) = CAL_ADDR_LO(init->start_addr);

    /* cfg sequence fifo depth */
    REG32(IO_MUX_BASE + SEQUENCE_RAM_DEPTH(seq_grp_num)) = init->ram_depth;

    /* cfg sequence mode */
    REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) |= init->work_mode;

    /* calculate element_per_code(round up to an integer) */
    element_per_code = (seq_pad_num + SEQUENCE_PAD_NUM_PER_FIFO - 1)/SEQUENCE_PAD_NUM_PER_FIFO;

    /* enable seq gen */
    for(int i = 0; i < init->used_seq_pad_num; i++) {
        iomux_seqence_gen_pad_cfg(IO_MUX_BASE, seq_grp_num, init->used_seq_pad_arr[i]);
    }
}

/**
  * \brief  Set the number of sequence steps to generate.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  sequence_step: number of FIFO entries to output.
  */
void iomux_seq_step_cfg(unsigned long IO_MUX_BASE, uint32_t sequence_step)
{
    REG32(IO_MUX_BASE + SEQUENCE_STEP(seq_grp_num)) = sequence_step;
}

/**
  * \brief  Get the sequence generator FIFO write pointer.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \return Current FIFO write pointer.
  */
uint32_t iomux_get_write_ptr(unsigned long IO_MUX_BASE)
{
    uint32_t write_ptr;

    write_ptr = REG32(IO_MUX_BASE + SEQUENCE_RAM_WPTR(seq_grp_num));
    return write_ptr;
}

/**
  * \brief  Get the remaining space of the sequence generator FIFO.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \return Remaining FIFO space in entries.
  */
uint32_t iomux_get_remain_space(unsigned long IO_MUX_BASE)
{
    uint32_t remain_space;

    remain_space = (REG32(IO_MUX_BASE + SEQUENCE_STATUS(seq_grp_num)) & SEQUENCE_STATUS_REMAIN_SPACE_MASK) >> SEQUENCE_STATUS_REMAIN_SPACE_OFFSET;
    return remain_space;
}

/**
  * \brief  Get the sequence generator information.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  sequence_info: output sequence information structure.
  * \note   Reads SEQUENCE_GEN_INFO registers until a non-zero entry is found.
  */
void iomux_get_seqinfo(unsigned long IO_MUX_BASE, IOMUX_SeqInfoTypedef *sequence_info)
{
    static uint32_t seq_info = 0;
    for(int index = 0; index < 10; index++){
        seq_info = REG32(IO_MUX_BASE + SEQUENCE_GEN_INFO(index));
        if(seq_info) break;
    }
    sequence_info->SeqInfo_reg = seq_info;
}

/**
  * \brief  Route a pad to the sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  seq_pad_grp: sequence pad group index.
  * \param  seq_pad_index: pad index inside the group.
  * \note   Selects PAD_PHYSICAL for all pad control signals and enables the sequence generator.
  */
void iomux_seqence_gen_pad_cfg(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index)
{
    uint32_t tmp_reg = REG32((IO_MUX_BASE + CNTRL_SEL_OFS(seq_pad_grp) + 0x4 * seq_pad_index));
    tmp_reg &= (~(PAD_CONTROL_IE_SEL_MASK | PAD_CONTROL_PD_SEL_MASK | PAD_CONTROL_PU_SEL_MASK | PAD_CONTROL_OE_SEL_MASK | PAD_CONTROL_DO_SEL_MASK));
    tmp_reg |= (PAD_CONTROL_IE_SEL_PHYSICAL | PAD_CONTROL_PD_SEL_PHYSICAL | PAD_CONTROL_PU_SEL_PHYSICAL | PAD_CONTROL_OE_SEL_PHYSICAL | PAD_CONTROL_DO_SEL_PHYSICAL |PAD_CONTROL_SEQUENCE_GEN_ENABLE);
    REG32((IO_MUX_BASE + CNTRL_SEL_OFS(seq_pad_grp) + 0x4 * seq_pad_index)) = tmp_reg;
}

/**
  * \brief  Disable the input buffer of a pad used by the sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  seq_pad_grp: sequence pad group index.
  * \param  seq_pad_index: pad index inside the group.
  */
void iomux_seqence_gen_ie_disable(unsigned long IO_MUX_BASE, uint32_t seq_pad_grp, uint32_t seq_pad_index)
{
    uint32_t tmp_reg = REG32((IO_MUX_BASE + PHY_CNTRL_OFS(seq_pad_grp) + 0x4 * seq_pad_index));
    tmp_reg &= (~IE_EN);
    REG32((IO_MUX_BASE + PHY_CNTRL_OFS(seq_pad_grp) + 0x4 * seq_pad_index)) = tmp_reg;
}

/**
  * \brief  Enable or disable the sequence generator auto wrap mode.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  status: ENABLE to enable auto wrap mode, DISABLE to disable it.
  */
void iomux_wrap_mode_cfg(unsigned long IO_MUX_BASE, ControlStatus status)
{
    if(status == ENABLE) {
        REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) |= SEQUENCE_GEN_AUTO_WRAP_MODE_ENABLE;
    } else {
        REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) &= (~SEQUENCE_GEN_AUTO_WRAP_MODE_ENABLE);
        while (REG32(IO_MUX_BASE + SEQUENCE_GEN(seq_grp_num)) & SEQUENCE_GEN_AUTO_WRAP_MODE_MASK) {}
    }

}

/* --------------------------------------------- sequence gen software produces data interface --------------------------------------------- */

/**
  * \brief  Pack the pad states of one FIFO entry into a 64-bit word.
  * \param  pads: array of pad states, SEQUENCE_PAD_NUM_PER_FIFO entries.
  * \return Packed 64-bit FIFO word; each pad uses 4 bits (oe, oval, pu, pd).
  */
uint64_t pack_pads_to_64bit(SEQ_PAD pads[SEQUENCE_PAD_NUM_PER_FIFO])
{
    uint64_t result = 0;
    uint32_t tmp_low = 0, tmp_high = 0;
    uint8_t pad_value = 0;
    for (int i = 0; i < SEQUENCE_PAD_NUM_PER_FIFO/2; i++) {
        if(pads[i].PAD_reg != 0){
            pad_value = (pads[i].PAD_bit.oe) | (pads[i].PAD_bit.oval << 1) | (pads[i].PAD_bit.pu << 2) | (pads[i].PAD_bit.pd << 3);
            tmp_low |= ((pad_value & 0xF) << (i * 4));
        }
    }

    for (int j = SEQUENCE_PAD_NUM_PER_FIFO/2; j < SEQUENCE_PAD_NUM_PER_FIFO; j++) {
        if(pads[j].PAD_reg != 0){
            pad_value = (pads[j].PAD_bit.oe) | (pads[j].PAD_bit.oval << 1) | (pads[j].PAD_bit.pu << 2) | (pads[j].PAD_bit.pd << 3);
            tmp_high |= ((pad_value & 0xF) << (j * 4));
        }
    }

    result = (tmp_low | ((uint64_t)tmp_high << 32));

    return result;
}

/**
  * \brief  Send one UART byte through the IOMUX sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  iomux_seq_init: sequence generator configuration.
  * \param  send_data: byte to transmit, LSB first.
  * \note   Generates start bit, 8 data bits and stop bit, writes them to the FIFO,
  *         then starts the sequence generator.
  */
void iomux_send_byte_uart(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data)
{
    uint64_t *ram_fifo_addr;
    ram_fifo_addr = ADDR64P(iomux_seq_init.start_addr);

    uint32_t seq_pad_index = iomux_seq_init.used_seq_pad_arr[0] - 43;

    SEQ_PAD pads[seq_pad_num];
    SEQ_PAD temp_pads[SEQUENCE_PAD_NUM_PER_FIFO] = {0};

    int remaining = 0;

    for(int n = 0; n < 10; n++) {
        /* init pads value */
        for(int i = 0; i < seq_pad_num; i++) {
            pads[i].PAD_reg = ((seq_pad_index != i) ? 0 : \
                                ((n == 0) ? SEQUENCE_GEN_OUTPUT_OVAL0 : \
                                ((n == 9) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                ((send_data >> (n - 1)) & BIT(0)) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                SEQUENCE_GEN_OUTPUT_OVAL0))); \
        }

        for (int i = 0; i < seq_pad_num; i += SEQUENCE_PAD_NUM_PER_FIFO) {
            remaining = seq_pad_num - i;
            for (int j = 0; j < remaining && j < SEQUENCE_PAD_NUM_PER_FIFO; j++) {
                temp_pads[j] = pads[i + j];
            }

            *ram_fifo_addr++ = pack_pads_to_64bit(temp_pads);
        }
    }

    /* start */
    iomux_seq_step_cfg(IOMUX_BASE, 10*element_per_code);
}

/**
  * \brief  Send I2C start and address phase through the IOMUX sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  iomux_seq_init: sequence generator configuration.
  * \param  addr: address byte to transmit.
  * \note   Generates start condition, 8 address bits and ACK slot, writes them to the FIFO,
  *         then starts the sequence generator.
  */
void iomux_send_addr_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t addr)
{

    uint32_t sda = iomux_seq_init.used_seq_pad_arr[0] - 43;
    uint32_t scl = iomux_seq_init.used_seq_pad_arr[1] - 43;
    uint64_t *ram_fifo_addr;
    ram_fifo_addr = ADDR64P(iomux_seq_init.start_addr);

    SEQ_PAD pads[seq_pad_num];
    SEQ_PAD temp_pads[SEQUENCE_PAD_NUM_PER_FIFO] = {0};

    int remaining = 0;

    /* start + addr */
    for(int n = 0; n < 39; n++) {
        /* init pads value */
        for(int i = 0; i < seq_pad_num; i++) {
            if((i != sda) && (i != scl)) {
                pads[i].PAD_reg = SEQUENCE_GEN_OUTPUT_RELEASE;
            } else {
                if(n < 3) { /* start */
                    if(i == sda) {
                        pads[i].PAD_reg = ((n == 0) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                            ((n == 1) ? SEQUENCE_GEN_OUTPUT_OVAL0 : \
                                            ((n == 2) ? SEQUENCE_GEN_OUTPUT_OVAL0 : \
                                            SEQUENCE_GEN_OUTPUT_RELEASE)));
                    }

                    if (i == scl) {
                        pads[i].PAD_reg = ((n == 0) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                            ((n == 1) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                            ((n == 2) ? SEQUENCE_GEN_OUTPUT_OVAL0 : \
                                            SEQUENCE_GEN_OUTPUT_RELEASE)));
                    }
                } else if (n > 34) { /* ack bit */
                    if(i == sda) {
                        pads[i].PAD_reg = SEQUENCE_GEN_OUTPUT_RELEASE;
                    }
                    if (i == scl) {
                        if((n-35)%4 == 1 || (n-35)%4 == 2) {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                } else { /* addr */
                    if(i == sda) {
                        if((addr >> (34-n)/4) & BIT(0)) {
                            pads[sda].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[sda].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                    if(i == scl) {
                        if((n-3)%4 == 1 || (n-3)%4 == 2) {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < seq_pad_num; i += SEQUENCE_PAD_NUM_PER_FIFO) {
            remaining = seq_pad_num - i;
            for (int j = 0; j < remaining && j < SEQUENCE_PAD_NUM_PER_FIFO; j++) {
                temp_pads[j] = pads[i + j];
            }

            *ram_fifo_addr++ = pack_pads_to_64bit(temp_pads);
        }
    }

    /* start */
    iomux_seq_step_cfg(IOMUX_BASE, 39*element_per_code);

}

/**
  * \brief  Send one I2C data byte through the IOMUX sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  iomux_seq_init: sequence generator configuration.
  * \param  send_data: data byte to transmit.
  * \note   Generates 8 data bits and ACK slot, writes them to the FIFO,
  *         then starts the sequence generator.
  */
void iomux_send_byte_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init, uint8_t send_data)
{

    uint32_t sda = iomux_seq_init.used_seq_pad_arr[0] - 43;
    uint32_t scl = iomux_seq_init.used_seq_pad_arr[1] - 43;

    uint64_t *ram_fifo_addr;
    ram_fifo_addr = ADDR64P(iomux_seq_init.start_addr);

    SEQ_PAD pads[seq_pad_num];
    SEQ_PAD temp_pads[SEQUENCE_PAD_NUM_PER_FIFO] = {0};

    int remaining = 0;

    /* start + addr */
    for(int n = 0; n < 36; n++) {
        /* init pads value */
        for(int i = 0; i < seq_pad_num; i++) {
            if((i != sda) && (i != scl)) {
                pads[i].PAD_reg = SEQUENCE_GEN_OUTPUT_RELEASE;
            } else {
                if (n > 31) {
                    if(i == sda) {
                        pads[i].PAD_reg = SEQUENCE_GEN_OUTPUT_RELEASE;
                    }
                    if (i == scl) {
                        if((n-32)%4 == 1 || (n-32)%4 == 2) {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                } else {
                    if(i == sda) {
                        if((send_data >> (31-n)/4) & BIT(0)) {
                            pads[sda].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[sda].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                    if(i == scl) {
                        if((n)%4 == 1 || (n)%4 == 2) {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL1;
                        } else {
                            pads[scl].PAD_reg = SEQUENCE_GEN_OUTPUT_OVAL0;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < seq_pad_num; i += SEQUENCE_PAD_NUM_PER_FIFO) {
            remaining = seq_pad_num - i;
            for (int j = 0; j < remaining && j < SEQUENCE_PAD_NUM_PER_FIFO; j++) {
                temp_pads[j] = pads[i + j];
            }

            *ram_fifo_addr++ = pack_pads_to_64bit(temp_pads);
        }
    }

    /* start */
    iomux_seq_step_cfg(IOMUX_BASE, 36*element_per_code);
}

/**
  * \brief  Send an I2C stop condition through the IOMUX sequence generator.
  * \param  IO_MUX_BASE: the IO_MUX base address.
  * \param  iomux_seq_init: sequence generator configuration.
  * \note   Generates the stop waveform, writes it to the FIFO, then starts the sequence generator.
  */
void iomux_send_stop_i2c(unsigned long IO_MUX_BASE, IOMUX_SeqInitTypeDef iomux_seq_init)
{

    uint32_t sda = iomux_seq_init.used_seq_pad_arr[0] - 43;
    uint32_t scl = iomux_seq_init.used_seq_pad_arr[1] - 43;

    uint64_t *ram_fifo_addr;
    ram_fifo_addr = ADDR64P(iomux_seq_init.start_addr);

    SEQ_PAD pads[seq_pad_num];
    SEQ_PAD temp_pads[SEQUENCE_PAD_NUM_PER_FIFO] = {0};

    int remaining = 0;

    /* start + addr */
    for(int n = 0; n < 3; n++) {
        /* init pads value */
        for(int i = 0; i < seq_pad_num; i++) {
            if((i != sda) && (i != scl)) {
                pads[i].PAD_reg = SEQUENCE_GEN_OUTPUT_RELEASE;
            } else {
                if(i == sda) {
                    pads[i].PAD_reg = ((n == 0) ? SEQUENCE_GEN_OUTPUT_OVAL0 :   \
                                        ((n == 1) ? SEQUENCE_GEN_OUTPUT_OVAL0 : \
                                        ((n == 2) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                        SEQUENCE_GEN_OUTPUT_RELEASE)));
                }

                if (i == scl) {
                    pads[i].PAD_reg = ((n == 0) ? SEQUENCE_GEN_OUTPUT_OVAL0 :   \
                                        ((n == 1) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                        ((n == 2) ? SEQUENCE_GEN_OUTPUT_OVAL1 : \
                                        SEQUENCE_GEN_OUTPUT_RELEASE)));
                }
            }
        }

        for (int i = 0; i < seq_pad_num; i += SEQUENCE_PAD_NUM_PER_FIFO) {
            remaining = seq_pad_num - i;
            for (int j = 0; j < remaining && j < SEQUENCE_PAD_NUM_PER_FIFO; j++) {
                temp_pads[j] = pads[i + j];
            }

            *ram_fifo_addr++ = pack_pads_to_64bit(temp_pads);
        }
    }

    /* start */
    iomux_seq_step_cfg(IOMUX_BASE, 3*element_per_code);
}
