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
 * @file    t0_pcrc.c
 * @brief   This file provides all the PCRC firmware functions.
 */

#include "t0_pcrc.h"

/**
 * @brief Reset the CRC calculation unit and set the data register to the value stored in the PCRC_INIT register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 */
void pcrc_data_register_reset(PCRC_TypeDef *pcrc)
{
    pcrc->CR |= (uint32_t)PCRC_CR_RESET;
}


/**
 * @brief Set the reversal of the bit order of the output data
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param rev_out   Reversal of the bit order
 *     @arg PCRC_CR_REV_OUT_NONE: Bit order not affected
 *     @arg PCRC_CR_REV_OUT_BYTE: Bit reversal done by byte
 *     @arg PCRC_CR_REV_OUT_HALF_WORD: Bit reversal done by half-word
 *     @arg PCRC_CR_REV_OUT_WORD: Bit reversal done by word
 */
void pcrc_cr_rev_out(PCRC_TypeDef *pcrc, uint32_t rev_out)
{
    pcrc->CR &= ~PCRC_CR_REV_OUT;
    pcrc->CR |= rev_out;
}


/**
 * @brief Set the reversal of the bit order of the input data
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param rev_in    Reversal of the bit order
 *     @arg PCRC_CR_REV_IN_NONE: Bit order not affected
 *     @arg PCRC_CR_REV_IN_BYTE: Bit reversal done by byte
 *     @arg PCRC_CR_REV_IN_HALF_WORD: Bit reversal done by half-word
 *     @arg PCRC_CR_REV_IN_WORD: Bit reversal done by word
 */
void pcrc_cr_rev_in(PCRC_TypeDef *pcrc, uint32_t rev_in)
{
    pcrc->CR &= ~PCRC_CR_REV_IN_MASK;
    pcrc->CR |= rev_in;
}


/**
 * @brief Set the polynomial size
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param polysize  The size of the polynomial
 *     @arg PCRC_CR_POLYSIZE_32_BITS: 32 bits polynomial
 *     @arg PCRC_CR_POLYSIZE_16_BITS: 16 bits polynomial
 *     @arg PCRC_CR_POLYSIZE_8_BITS: 8 bits polynomial
 *     @arg PCRC_CR_POLYSIZE_7_BITS: 7 bits polynomial
 */
void pcrc_cr_polysize_select(PCRC_TypeDef *pcrc, uint32_t polysize)
{
    pcrc->CR &= ~PCRC_CR_POLYSIZE_MASK;
    pcrc->CR |= polysize;
}


/**
 * @brief Write the CRC initial value
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param value     CRC initial value written to the PCRC_INIT register
 */
void pcrc_init_register_write(PCRC_TypeDef *pcrc, uint32_t value)
{
    pcrc->INIT = value;
}


/**
 * @brief Read the value of CRC_INIT in PCRC_INIT register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 *
 * @return          The value of the PCRC_INIT register
 */
uint32_t pcrc_init_register_read(PCRC_TypeDef *pcrc)
{
    return pcrc->INIT;
}


/**
 * @brief Read the PCRC_IDR register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 *
 * @return          The value of the PCRC_IDR register
 */
uint32_t pcrc_idr_register_read(PCRC_TypeDef *pcrc)
{
    return pcrc->IDR;
}


/**
 * @brief Write the PCRC_POLY register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param value     The coefficients of the polynomial written to the PCRC_POLY register
 */
void pcrc_poly_register_write(PCRC_TypeDef *pcrc, uint32_t value)
{
    pcrc->POLY = value;
}


/**
 * @brief Read the PCRC_POLY register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 *
 * @return          The value of the PCRC_POLY register
 */
uint32_t pcrc_poly_register_read(PCRC_TypeDef *pcrc)
{
    return pcrc->POLY;
}


/**
 * @brief Read the PCRC_DR register
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 *
 * @return          The previous CRC calculation result
 */
uint32_t pcrc_data_register_read(PCRC_TypeDef *pcrc)
{
    uint32_t data;

    data = pcrc->DR;

    return data;
}


/**
 * @brief Calculate the 32 bits CRC value by hardware
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 *
 * @return          32-bits CRC value
 */
uint32_t pcrc_block_data_calculate32(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size)
{
    uint32_t addr_temp = 0;
    uint32_t mod_by_4 = 0;
    uint32_t size_of_word_array = 0;
    uint32_t word_idx = 0;
    uint32_t index = 0;
    uint32_t value32 = 0;
    uint8_t i = 0;

    mod_by_4 = size % 4;

    size_of_word_array = size / 4;

    uint32_t array32[size_of_word_array];

    addr_temp = (uint32_t)(pcrc);
    for (word_idx = 0; word_idx < size_of_word_array; word_idx++) {
        array32[word_idx] = (array[word_idx * 4 + 3] << 24 | array[word_idx * 4 + 2] << 16 |
                             array[word_idx * 4 + 1] << 8 | array[word_idx * 4]);
    }

    if (mod_by_4 == 0) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
    } else if (size > 4) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
        for (i = 4 * size_of_word_array; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    } else {
        for (index = 0; index < size; index++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    }

    value32 = pcrc->DR;

    return value32;
}


/**
 * @brief Calculate the 16 bits CRC value by hardware
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 *
 * @return          16-bits CRC value
 */
uint16_t pcrc_block_data_calculate16(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size)
{
    uint32_t addr_temp = 0;
    uint32_t mod_by_4 = 0;
    uint32_t size_of_word_array = 0;
    uint32_t word_idx = 0;
    uint32_t index = 0;
    uint16_t value16 = 0;
    uint8_t i = 0;

    mod_by_4 = size % 4;

    size_of_word_array = size / 4;

    uint32_t array32[size_of_word_array];

    addr_temp = (uint32_t)(pcrc);
    for (word_idx = 0; word_idx < size_of_word_array; word_idx++) {
        array32[word_idx] = (array[word_idx * 4 + 3] << 24 | array[word_idx * 4 + 2] << 16 |
                             array[word_idx * 4 + 1] << 8 | array[word_idx * 4]);
    }

    if (mod_by_4 == 0) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
    } else if (size > 4) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
        for (i = 4 * size_of_word_array; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    } else {
        for (i = 0; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    }

    if (pcrc->CR & PCRC_CR_REV_OUT) {
        value16 = pcrc->DR >> 16;
    } else {
        value16 = pcrc->DR;
    }

    return value16;
}


/**
 * @brief Calculate the 8 bits CRC value by hardware
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 *
 * @return          8-bits CRC value
 */
uint8_t pcrc_block_data_calculate8(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size)
{
    uint32_t addr_temp = 0;
    uint32_t mod_by_4 = 0;
    uint32_t size_of_word_array = 0;
    uint32_t word_idx = 0;
    uint32_t index = 0;
    uint8_t value8 = 0;
    uint8_t i = 0;

    mod_by_4 = size % 4;

    size_of_word_array = size / 4;

    uint32_t array32[size_of_word_array];

    addr_temp = (uint32_t)(pcrc);
    for (word_idx = 0; word_idx < size_of_word_array; word_idx++) {
        array32[word_idx] = (array[word_idx * 4 + 3] << 24 | array[word_idx * 4 + 2] << 16 |
                             array[word_idx * 4 + 1] << 8 | array[word_idx * 4]);
    }

    if (mod_by_4 == 0) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
    } else if (size > 4) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
        for (i = 4 * size_of_word_array; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    } else {
        for (i = 0; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    }

    if (pcrc->CR & PCRC_CR_REV_OUT) {
        value8 = pcrc->DR >> 24;
    } else {
        value8 = pcrc->DR;
    }

    return value8;
}


/**
 * @brief Calculate the 7 bits CRC value by hardware
 *
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 *
 * @return          7-bits CRC value
 */
uint8_t pcrc_block_data_calculate7(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size)
{
    uint32_t addr_temp = 0;
    uint32_t mod_by_4 = 0;
    uint32_t size_of_word_array = 0;
    uint32_t word_idx = 0;
    uint32_t index = 0;
    uint8_t value7 = 0;
    uint8_t i = 0;

    mod_by_4 = size % 4;

    size_of_word_array = size / 4;

    uint32_t array32[size_of_word_array];

    addr_temp = (uint32_t)(pcrc);
    for (word_idx = 0; word_idx < size_of_word_array; word_idx++) {
        array32[word_idx] = (array[word_idx * 4 + 3] << 24 | array[word_idx * 4 + 2] << 16 |
                             array[word_idx * 4 + 1] << 8 | array[word_idx * 4]);
    }

    if (mod_by_4 == 0) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
    } else if (size > 4) {
        for (index = 0; index < size_of_word_array; index++) {
            pcrc->DR = array32[index];
        }
        for (i = 4 * size_of_word_array; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    } else {
        for (i = 0; i < size; i++) {
            REG8(addr_temp + PCRC_DR_OFFSET) = array[i];
        }
    }

    if (pcrc->CR & PCRC_CR_REV_OUT) {
        value7 = pcrc->DR >> 24;
    } else {
        value7 = pcrc->DR;
    }

    return value7;
}


/**
 * @brief Calculate the result of the CRC32 by program
 *
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc32
 *     @arg 1: CRC32
 *     @arg 2: CRC32MPEG
 *
 * @return          32-bit value calculated by CRC
 */
uint32_t pcrc_checksum32(const uint8_t *buf, uint32_t len, uint32_t init_val, uint32_t poly_val, uint8_t crc_type)
{
    uint32_t rem = init_val;

    switch (crc_type) {
        case 1: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 31; j >= 24; --j) {
                    if (((buf[i] << j) ^ rem) & 0x80000000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 32; ++i) {
                ref |= ((rem >> i) & 1) << (31 - i);
            }
            return ref ^ 0xFFFFFFFF;
        }
        break;

        case 2: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 24; j <= 31; ++j) {
                    if (((buf[i] << j) ^ rem) & 0x80000000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            return rem;
        }
        break;
    }
}


/**
 * @brief Calculate the result of the CRC16 by program
 *
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc16
 *     @arg 1: CRC16IBM
 *     @arg 2: CRC16MAXIM
 *     @arg 3: CRC16USB
 *     @arg 4: CRC16MODBUS
 *     @arg 5: CRC16CCITT
 *     @arg 6: CRC16CCITT false
 *     @arg 7: CRC16x25
 *     @arg 8: CRC16MODEM
 *     @arg 9: CRC16DNP
 *
 * @return          16-bit value calculated by CRC
 */
uint16_t pcrc_checksum16(const uint8_t *buf, uint32_t len, uint16_t init_val, uint16_t poly_val, uint8_t crc_type)
{
    uint32_t rem = init_val;

    switch (crc_type) {
        case 1: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref;
        }
        break;

        case 2: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref ^ 0xFFFF;
        }
        break;

        case 3: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref ^ 0xFFFF;
        }
        break;

        case 4: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref;
        }
        break;

        case 5: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref;
        }
        break;

        case 6: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 8; j <= 15; ++j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            return rem & 0xFFFF;
        }
        break;

        case 7: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref ^ 0xFFFF;
        }
        break;

        case 8: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 8; j <= 15; ++j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            return rem & 0xFFFF;
        }
        break;

        case 9: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 15; j >= 8; --j) {
                    if (((buf[i] << j) ^ rem) & 0x8000) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 16; ++i) {
                ref |= ((rem >> i) & 1) << (15 - i);
            }
            return ref ^ 0xFFFF;
        }
        break;
    }
}


/**
 * @brief Calculate the result of the CRC8 by program
 *
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc8
 *     @arg 1: CRC8
 *     @arg 2: CRC8ITU
 *     @arg 3: CRC8ROHC
 *     @arg 4: CRC8MAXIM
 *
 * @return          8-bit value calculated by CRC
 */
uint8_t pcrc_checksum8(const uint8_t *buf, uint32_t len, uint8_t init_val, uint8_t poly_val, uint8_t crc_type)
{
    uint32_t rem = init_val;

    switch (crc_type) {
        case 1: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 0; j <= 7; ++j) {
                    if (((buf[i] << j) ^ rem) & 0x80) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            return rem & 0xFF;
        }
        break;

        case 2: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 0; j <= 7; ++j) {
                    if (((buf[i] << j) ^ rem) & 0x80) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            return (rem ^ 0x55) & 0xFF;
        }
        break;

        case 3: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 8; j > 0; j--) {
                    if (((buf[i] << (j - 1)) ^ rem) & 0x80) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 8; ++i) {
                ref |= ((rem >> i) & 1) << (7 - i);
            }
            return ref & 0xFF;
        }
        break;

        case 4: {
            for (uint32_t i = 0; i < len; ++i) {
                for (uint8_t j = 8; j > 0; --j) {
                    if (((buf[i] << (j - 1)) ^ rem) & 0x80) {
                        rem = (rem << 1) ^ poly_val;
                    } else {
                        rem = rem << 1;
                    }
                }
            }
            uint32_t ref = 0;
            for (uint8_t i = 0; i < 8; ++i) {
                ref |= ((rem >> i) & 1) << (7 - i);
            }
            return ref & 0xFF;
        }
        break;
    }
}


/**
 * @brief Calculate the result of the CRC7 by program
 *
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 *
 * @return          8-bit value calculated by CRC7
 */
uint8_t pcrc_checksum7(const uint8_t *buf, uint32_t len, uint8_t init_val, uint8_t poly_val)
{
    uint32_t rem = init_val;

    for (uint32_t i = 0; i < len; ++i) {
        for (uint8_t j = 0; j <= 7; ++j) {
            if (((buf[i] << j) ^ rem) & 0x80) {
                rem = rem ^ poly_val;
                rem = rem << 1;
            } else {
                rem = rem << 1;
            }
        }
    }

    return (rem & 0xFF) >> 1;
}
