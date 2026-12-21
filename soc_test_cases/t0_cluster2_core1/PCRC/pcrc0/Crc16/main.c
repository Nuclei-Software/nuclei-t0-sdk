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

#define PCRC_CRC16IBM_CAL           1
#define PCRC_CRC16MAXIM_CAL         2
#define PCRC_CRC16USB_CAL           3
#define PCRC_CRC16MODBUS_CAL        4
#define PCRC_CRC16CCITT_CAL         5
#define PCRC_CRC16CCITT_FALSE_CAL   6
#define PCRC_CRC16X25               7
#define PCRC_CRC16XMODEM            8
#define PCRC_CRC16DNP_CAL           9

uint8_t data[]={0x99, 0x91, 0x36, 0xce, 0xa6, 0xc8, 0x91, 0x63, 0x22, 0x89,
                0x86, 0xac, 0x3e, 0x99, 0xcd, 0xaa, 0xee, 0x91, 0x23, 0x78,
                0x90, 0x67, 0x83, 0x23, 0x67, 0xa0, 0xca, 0xdd, 0x9a, 0x8e,
                0xdf, 0x9f, 0x9c, 0x66, 0x71, 0x33, 0x29, 0x88, 0x91, 0x19,
                0x99, 0x10, 0xdd, 0xbb, 0xba, 0x9a, 0xbd, 0xff, 0xfa, 0x9f,
                0x89, 0x91, 0x66, 0x69, 0xfa, 0xaf, 0xbc, 0xb6, 0x0b, 0xcf,
                0x32, 0x11, 0x99};

#define ARR_SIZE sizeof(data)

uint16_t pcrc_bit_swap_in_hword(uint16_t x)
{
    // Step 1: swap bytes (high<->low)
    x = (x >> 8) | (x << 8);
    // Now reverse bits in each byte using the same pattern as 8-bit
    x = ((x & 0xF0F0) >> 4) | ((x & 0x0F0F) << 4);
    x = ((x & 0xCCCC) >> 2) | ((x & 0x3333) << 2);
    x = ((x & 0xAAAA) >> 1) | ((x & 0x5555) << 1);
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

    crc_config_t crc16;
    uint16_t cal_value = 1;
    uint16_t id_value = 1;
    uint16_t id_init_value = 1;
    uint16_t cal_value_verify = 0;
    uint8_t state0 = 0;
    uint8_t state1 = 0;

#ifndef CFG_SIMULATION
    printf("PCRC CRC16IBM test!\n");
#endif

    crc16.init = 0;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X8005;
    crc16.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    /* reset initial value is 0xFF */
    if ((id_value != (pcrc_idr_register_read(PCRC0) & 0x0000FFFF)) || (id_value != 0xFFFF)) {
        printf("id_value: %x\r\n", id_value);
        simulation_fail();
        while (1) {}
    }
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;                /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16IBM_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = (cal_value != (id_value ^ crc16.res_xor));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }
    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16MAXIM test!\n");
#endif

    crc16.init = 0;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X8005;
    crc16.res_xor = 0XFFFF;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;              /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16MAXIM_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16USB test!\n");
#endif

    crc16.init = 0XFFFF;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X8005;
    crc16.res_xor = 0XFFFF;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16USB_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16CCITT test!\n");
#endif

    crc16.init = 0;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X1021;
    crc16.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16CCITT_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16CCITT_FALSE test!\n");
#endif

    crc16.init = 0XFFFF;
    crc16.rev_in = PCRC_CR_REV_IN_NONE;
    crc16.rev_out = PCRC_CR_REV_OUT_NONE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X1021;
    crc16.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16CCITT_FALSE_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16X25 test!\n");
#endif

    crc16.init = 0XFFFF;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X1021;
    crc16.res_xor = 0XFFFF;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16X25); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16XMODEM test!\n");
#endif

    crc16.init = 0;
    crc16.rev_in = PCRC_CR_REV_IN_NONE;
    crc16.rev_out = PCRC_CR_REV_OUT_NONE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X1021;
    crc16.res_xor = 0;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;               /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16XMODEM); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16DNP test!\n");
#endif

    crc16.init = 0;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X3D65;
    crc16.res_xor = 0XFFFF;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                 /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    printf("id_init_value: %x\r\n", id_init_value);
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;                /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16DNP_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    pcrc_data_register_reset(PCRC0);                                   /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE);     /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state1 = (cal_value == id_value);
    
    if (state1 == 0) {
        printf("cal_value: %x, id_value: %x\r\n", cal_value, id_value);
        simulation_fail();
        while (1) {}
    }

#ifndef CFG_SIMULATION
    printf("PCRC CRC16MODBUS test!\n");
#endif

    crc16.init = 0XFFFF;
    crc16.rev_in = PCRC_CR_REV_IN_BYTE;
    crc16.rev_out = PCRC_CR_REV_OUT_BYTE;
    crc16.polysize = PCRC_CR_POLYSIZE_16_BITS;
    crc16.poly = 0X8005;
    crc16.res_xor = 0x0;

    pcrc_init_register_write(PCRC0, crc16.init);     /* set the initial value in INIT register */
    pcrc_data_register_reset(PCRC0);                /* reset the CRC unit and set the data register to the value stored in the INIT register */
    id_init_value = id_value;
    pcrc_cr_rev_in(PCRC0, crc16.rev_in);             /* set the type of reverse input data */
    pcrc_cr_rev_out(PCRC0, crc16.rev_out);           /* set the type of reverse output data */
    pcrc_cr_polysize_select(PCRC0, crc16.polysize);  /* set polynomial size */
    pcrc_poly_register_write(PCRC0, crc16.poly);     /* set the coefficients of the polynomial in POL register */
    
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE) ^ crc16.res_xor;                   /* calculate the CRC number */
    cal_value_verify = pcrc_checksum16(data, ARR_SIZE, crc16.init, crc16.poly, PCRC_CRC16MODBUS_CAL); /* use program to verify the calculate result */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
    }
    state0 = (cal_value == cal_value_verify);
    state1 = ((id_init_value == crc16.init) ? (cal_value == (id_value ^ crc16.res_xor)) : (cal_value != (id_value ^ crc16.res_xor)));

    if ((state0 == 0) || (state1 == 0)) {
        printf("cal_value: %x, cal_value_verify: %x, id_value: %x\r\n", cal_value, cal_value_verify, id_value);
        simulation_fail();
        while (1) {}
    }

    printf("id_value as init: %x\r\n", id_value);
    /* IDR register is not affected by CRC soft reset */
    if (crc16.rev_in == PCRC_CR_REV_IN_BYTE) {
        pcrc_init_register_write(PCRC0, pcrc_bit_swap_in_hword(id_value));  /* set the initial value in INIT register */
    } else {
        pcrc_init_register_write(PCRC0, id_value);                 /* set the initial value in INIT register */
    }
    
    pcrc_data_register_reset(PCRC0);                               /* reset the CRC unit and set the data register to the value stored in the INIT register */
    cal_value = pcrc_block_data_calculate16(PCRC0, data, ARR_SIZE); /* calculate the CRC number */
    if (crc16.rev_out == PCRC_CR_REV_OUT_NONE) {
        id_value = pcrc_idr_register_read(PCRC0);
    } else {
        id_value = pcrc_idr_register_read(PCRC0) >> 16;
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
