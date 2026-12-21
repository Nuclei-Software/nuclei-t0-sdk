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

/* #define crc8_work 1 */
/* #define crc8itu_work 2 */
/* #define crc8rohc_work 3 */
/* #define crc8maxim_work 4 */

#define PCRC_CRC8_CAL       1
#define PCRC_CRC8ITU_CAL    2
#define PCRC_CRC8ROHC_CAL   3
#define PCRC_CRC8MAIXM_CAL  4

#define crc8maxim_work 4

crc_config_t crc8 = {PCRC_CR_REV_IN_NONE, PCRC_CR_REV_OUT_NONE, PCRC_CR_POLYSIZE_8_BITS, 0, 0X00, 0X07};
crc_config_t crc8itu = {PCRC_CR_REV_IN_NONE, PCRC_CR_REV_OUT_NONE, PCRC_CR_POLYSIZE_8_BITS, 0, 0X55, 0X07};
crc_config_t crc8rohc = {PCRC_CR_REV_IN_BYTE, PCRC_CR_REV_OUT_BYTE, PCRC_CR_POLYSIZE_8_BITS, 0XFF, 0x00, 0X07};
crc_config_t crc8maxim = {PCRC_CR_REV_IN_BYTE, PCRC_CR_REV_OUT_BYTE, PCRC_CR_POLYSIZE_8_BITS, 0, 0X00, 0X31};

uint8_t data[]={0x99, 0x91, 0x36, 0xce, 0xa6, 0xc8, 0x91, 0x63, 0x22, 0x89,
                0x86, 0xac, 0x3e, 0x99, 0xcd, 0xaa, 0xee, 0x91, 0x23, 0x78,
                0x90, 0x67, 0x83, 0x23, 0x67, 0xa0, 0xca, 0xdd, 0x9a, 0x8e,
                0xdf, 0x9f, 0x9c, 0x66, 0x71, 0x33, 0x29, 0x88, 0x91, 0x19,
                0x99, 0x10, 0xdd, 0xbb, 0xba, 0x9a, 0xbd, 0xff, 0xfa, 0x9f,
                0x89, 0x91, 0x66, 0x69, 0xfa, 0xaf, 0xbc, 0xb6, 0x0b, 0xcf,
                0x32, 0x11, 0x99};
#define ARR_SIZE sizeof(data)

// void pcrc_bit_swap_in_byte(uint8_t* in, uint8_t* out, uint32_t len)
// {
//     uint8_t tmp = 0;
//     for (int i = 0; i < len; i++) {
//         out[i] = in[i];
//         out[i] = (out[i] & 0xF0) >> 4 | (out[i] & 0x0F) << 4;
//         out[i] = (out[i] & 0xCC) >> 2 | (out[i] & 0x33) << 2;
//         out[i] = (out[i] & 0xAA) >> 1 | (out[i] & 0x55) << 1;
//     }
// }

uint8_t pcrc_bit_swap_in_byte(uint8_t b)
{
    b = b;
    b = (b & 0xF0) >> 4 | (b & 0x0F) << 4;
    b = (b & 0xCC) >> 2 | (b & 0x33) << 2;
    b = (b & 0xAA) >> 1 | (b & 0x55) << 1;

    return b;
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

    crc_config_t crc8;
    uint8_t cal_value = 1;
    uint8_t id_value = 1;
    uint8_t id_init_value = 1;
    uint8_t cal_value_verify = 0;
    uint8_t state0 = 0;
    uint8_t state1 = 0;

#ifndef CFG_SIMULATION
    printf("PCRC CRC8 test!\n");
#endif

    crc8.init = 0;
    crc8.rev_in = PCRC_CR_REV_IN_NONE;
    crc8.rev_out = PCRC_CR_REV_OUT_NONE;
    crc8.polysize = PCRC_CR_POLYSIZE_8_BITS;
    crc8.poly = 0X07;
    crc8.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc8.init);     /* set the initial value in INIT register */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    /* reset initial value is 0xFF */
    if ((id_value != (pcrc_idr_register_read(PCRC0) & 0x000000FF)) || (id_value != 0xFF)) {
        printf("id_value: %x\r\n", id_value);
        simulation_fail();
        while (1) {}
    }
    pcrc_cr_rev_in(PCRC0, crc8.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc8.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc8.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc8.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE) ^ crc8.res_xor;           /* calculate the CRC number */
    cal_value_verify = pcrc_checksum8(data, ARR_SIZE, crc8.init, crc8.poly, PCRC_CRC8_CAL); /* use program to verify the calculate result */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = (cal_value != (id_value ^ crc8.res_xor));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }
    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc8.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_byte(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC8ITU test!\n");
#endif

    crc8.init = 0;
    crc8.rev_in = PCRC_CR_REV_IN_NONE;
    crc8.rev_out = PCRC_CR_REV_OUT_NONE;
    crc8.polysize = PCRC_CR_POLYSIZE_8_BITS;
    crc8.poly = 0X07;
    crc8.res_xor = 0x55;

    pcrc_init_register_write(PCRC0, crc8.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    pcrc_cr_rev_in(PCRC0, crc8.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc8.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc8.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc8.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE) ^ crc8.res_xor;              /* calculate the CRC number */
    cal_value_verify = pcrc_checksum8(data, ARR_SIZE, crc8.init, crc8.poly, PCRC_CRC8ITU_CAL); /* use program to verify the calculate result */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc8.init) ? (cal_value == (id_value ^ crc8.res_xor)) : (cal_value != (id_value ^ crc8.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc8.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_byte(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC8ROHC test!\n");
#endif

    crc8.init = 0xFF;
    crc8.rev_in = PCRC_CR_REV_IN_BYTE;
    crc8.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc8.polysize = PCRC_CR_POLYSIZE_8_BITS;
    crc8.poly = 0X07;
    crc8.res_xor = 0x0;

    pcrc_init_register_write(PCRC0, crc8.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc8.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc8.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc8.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc8.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE) ^ crc8.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum8(data, ARR_SIZE, crc8.init, crc8.poly, PCRC_CRC8ROHC_CAL); /* use program to verify the calculate result */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc8.init) ? (cal_value == (id_value ^ crc8.res_xor)) : (cal_value != (id_value ^ crc8.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc8.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_byte(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    cal_value_verify = pcrc_checksum8(data, ARR_SIZE, crc8.init, crc8.poly, PCRC_CRC8ROHC_CAL);
    printf("cal_value_verify: %x\r\n", cal_value_verify);
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC8MAIXM test!\n");
#endif

    crc8.init = 0x0;
    crc8.rev_in = PCRC_CR_REV_IN_BYTE;
    crc8.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc8.polysize = PCRC_CR_POLYSIZE_8_BITS;
    crc8.poly = 0X31;
    crc8.res_xor = 0x0;

    pcrc_init_register_write(PCRC0, crc8.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    pcrc_cr_rev_in(PCRC0, crc8.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc8.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc8.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc8.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE) ^ crc8.res_xor;                /* calculate the CRC number */
    cal_value_verify = pcrc_checksum8(data, ARR_SIZE, crc8.init, crc8.poly, PCRC_CRC8MAIXM_CAL); /* use program to verify the calculate result */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 24;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc8.init) ? (cal_value == (id_value ^ crc8.res_xor)) : (cal_value != (id_value ^ crc8.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc8.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_byte(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate8(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc8.rev_out == PCRC_CR_REV_OUT_NONE) {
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
