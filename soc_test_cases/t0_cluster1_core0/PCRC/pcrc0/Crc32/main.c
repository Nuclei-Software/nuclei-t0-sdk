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

#define PCRC_CRC32_CAL          1
#define PCRC_CRC32MPEG_CAL      2

uint8_t g_test_data[] = {0x99, 0x91, 0x36, 0xce, 0xa6, 0xc8, 0x91, 0x63, 0x22, 0x89,
                         0x86, 0xac, 0x3e, 0x99, 0xcd, 0xaa, 0xee, 0x91, 0x23, 0x78,
                         0x90, 0x67, 0x83, 0x23, 0x67, 0xa0, 0xca, 0xdd, 0x9a, 0x8e,
                         0xdf, 0x9f, 0x9c, 0x66, 0x71, 0x33, 0x29, 0x88, 0x91, 0x19,
                         0x99, 0x10, 0xdd, 0xbb, 0xba, 0x9a, 0xbd, 0xff, 0xfa, 0x9f,
                         0x89, 0x91, 0x66, 0x69, 0xfa, 0xaf, 0xbc, 0xb6, 0x0b, 0xcf,
                         0x32, 0x11, 0x99};

#define ARR_SIZE sizeof(g_test_data)


uint32_t pcrc_bit_swap_in_word(uint32_t x)
{
    // Step 1: swap halves (16-bit chunks)
    x = (x >> 16) | (x << 16);
    // Step 2: swap bytes within each half
    x = ((x & 0xFF00FF00) >> 8) | ((x & 0x00FF00FF) << 8);
    // Step 3: reverse bits in each byte
    x = ((x & 0xF0F0F0F0) >> 4) | ((x & 0x0F0F0F0F) << 4);
    x = ((x & 0xCCCCCCCC) >> 2) | ((x & 0x33333333) << 2);
    x = ((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1);
    return x;
}

void main(void)
{
    #ifdef MISC_HAS_PCRC0_HAS_CLK
    pcrc0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_PCRC0_RST
    pcrc0_set_rst(DISABLE);
    pcrc0_set_rst(ENABLE);
    #endif

    crc_config_t crc32;
    uint32_t cal_value = 1;
    uint32_t id_value = 1;
    uint32_t id_init_value = 1;
    uint32_t cal_value_verify = 0;
    uint8_t state0 = 0;
    uint8_t state1 = 0;

#ifndef CFG_SIMULATION
    printf("PCRC CRC32 test!\n");
#endif

    crc32.init = 0XFFFFFFFF;
    crc32.rev_in = PCRC_CR_REV_IN_BYTE;
    crc32.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc32.polysize = PCRC_CR_POLYSIZE_32_BITS;
    crc32.poly = 0X4C11DB7;
    crc32.res_xor = 0XFFFFFFFF;

    pcrc_init_register_write(PCRC0, crc32.init);     /* set the initial value in INIT register */
    id_value = pcrc_idr_register_read(PCRC0);
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    /* reset initial value is 0xFF */
    if ((id_value != (pcrc_idr_register_read(PCRC0))) || (id_value != 0xFFFFFFFF)) {
        printf("id_value: %x\r\n", id_value);
        simulation_fail();
        while (1) {}
    }
    pcrc_cr_rev_in(PCRC0, crc32.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc32.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc32.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc32.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate32(PCRC0, g_test_data, ARR_SIZE) ^ crc32.res_xor;             /* calculate the CRC number */
    cal_value_verify = pcrc_checksum32(g_test_data, ARR_SIZE, crc32.init, crc32.poly, PCRC_CRC32_CAL); /* use program to verify the calculate result */
    id_value = pcrc_idr_register_read(PCRC0);
    state0 = (cal_value == cal_value_verify);
    state1 = (cal_value == (id_value ^ crc32.res_xor));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }
    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc32.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_word(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                         /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                       /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate32(PCRC0, g_test_data, ARR_SIZE);        /* calculate the CRC number */
    id_value = pcrc_idr_register_read(PCRC0);
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC32MPEG test!\n");
#endif

    crc32.init = 0XFFFFFFFF;
    crc32.rev_in = PCRC_CR_REV_IN_NONE;
    crc32.rev_out = PCRC_CR_REV_OUT_NONE;
    crc32.polysize = PCRC_CR_POLYSIZE_32_BITS;
    crc32.poly = 0X4C11DB7;
    crc32.res_xor = 0x0;

    pcrc_init_register_write(PCRC0, crc32.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    pcrc_cr_rev_in(PCRC0, crc32.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc32.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc32.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc32.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate32(PCRC0, g_test_data, ARR_SIZE) ^ crc32.res_xor;                 /* calculate the CRC number */
    cal_value_verify = pcrc_checksum32(g_test_data, ARR_SIZE, crc32.init, crc32.poly, PCRC_CRC32MPEG_CAL); /* use program to verify the calculate result */
    id_value = pcrc_idr_register_read(PCRC0);
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc32.init) ? (cal_value == (id_value ^ crc32.res_xor)) : (cal_value != (id_value ^ crc32.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc32.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_word(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate32(PCRC0, g_test_data, ARR_SIZE); /* calculate the CRC number */
    id_value = pcrc_idr_register_read(PCRC0);
    state1 = (cal_value == id_value);
    printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
    if (state1) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
