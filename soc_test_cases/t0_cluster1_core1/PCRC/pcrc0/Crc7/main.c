/**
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
#include <stdio.h>
#include <stdlib.h>
#include "nuclei_sdk_hal.h"

uint8_t data[]={0x99, 0x91, 0x36, 0xce, 0xa6, 0xc8, 0x91, 0x63, 0x22, 0x89,
                0x86, 0xac, 0x3e, 0x99, 0xcd, 0xaa, 0xee, 0x91, 0x23, 0x78,
                0x90, 0x67, 0x83, 0x23, 0x67, 0xa0, 0xca, 0xdd, 0x9a, 0x8e,
                0xdf, 0x9f, 0x9c, 0x66, 0x71, 0x33, 0x29, 0x88, 0x91, 0x19,
                0x99, 0x10, 0xdd, 0xbb, 0xba, 0x9a, 0xbd, 0xff, 0xfa, 0x9f,
                0x89, 0x91, 0x66, 0x69, 0xfa, 0xaf, 0xbc, 0xb6, 0x0b, 0xcf,
                0x32, 0x11, 0x99};

#define ARR_SIZE sizeof(data)

void main(void)
{
    #ifdef MISC_HAS_PCRC0_HAS_CLK
    pcrc0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_PCRC0_RST
    pcrc0_set_rst(DISABLE);
    pcrc0_set_rst(ENABLE);
    #endif

    crc_config_t crc7mmc;
    uint8_t cal_value = 1;
    uint8_t id_value = 1;
    uint8_t cal_value_verify = 0;
    uint8_t state0 = 0;
    uint8_t state1 = 0;
#ifndef CFG_SIMULATION
    printf("PCRC CRC7/MMC test!\n");
#endif

    crc7mmc.init = 0;
    crc7mmc.rev_in = PCRC_CR_REV_IN_NONE;
    crc7mmc.rev_out = PCRC_CR_REV_OUT_NONE;
    crc7mmc.polysize = PCRC_CR_POLYSIZE_7_BITS;
    crc7mmc.poly = 0X09;
    crc7mmc.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc7mmc.init); /* set the initial value in INIT register */
    id_value = pcrc_idr_register_read(PCRC0);
    pcrc_data_register_reset(PCRC0);               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    if ((id_value != (pcrc_idr_register_read(PCRC0) & 0x000000FF)) || (id_value != 0xFF)) {
        simulation_fail();
        while (1) {}
    }
    pcrc_cr_rev_in(PCRC0, crc7mmc.rev_in);            /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc7mmc.rev_out);          /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc7mmc.polysize); /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc7mmc.poly);    /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE);                 /* calculate the CRC number */
    cal_value_verify = pcrc_checksum7(data, ARR_SIZE, crc7mmc.init, crc7mmc.poly); /* use program to verify the calculate reselt */
    state0 = (cal_value == cal_value_verify);

    if (crc7mmc.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state1 = (cal_value != id_value);
    
    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }
    printf("id_value: %x\r\n");
    pcrc_init_register_write(PCRC0, id_value);                     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc7mmc.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state1 = (cal_value == id_value);
    printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
    if (state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
