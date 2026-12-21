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

#ifndef _T0_PCRC_H_
#define _T0_PCRC_H_
/**
 * @file    t0_pcrc.h
 * @brief   This file contains all the functions prototypes for the PCRC firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"

#define PCRC_DR_OFFSET                                                 0x0 /*!< CRC Data Register */
#define PCRC_IDR_OFFSET                                                0x4 /*!< CRC Independent Data Register */
#define PCRC_CR_OFFSET                                                 0x8 /*!< CRC Control Register */
#define PCRC_INIT_OFFSET                                               0xc /*!< CRC Initial Register */
#define PCRC_POLY_OFFSET                                               0x10 /*!< CRC Polynomial Register */
#define PCRC_IP_VER_OFFSET                                             0x14 /*!< PCRC IP VERSION REG */

 /* ===== PCRC DR Register definition ===== */
#define PCRC_DR_DR_MASK                      BITS(0,31)                                   /*!< PCRC DR: DR Bit Mask */
#define PCRC_DR_DR_OFS                       0U                                          /*!< PCRC DR: DR Bit Offset */
#define PCRC_DR_DR(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< PCRC DR: DR Bit Value */

 /* ===== PCRC IDR Register definition ===== */
#define PCRC_IDR_IDR                          BITS(0,31)

 /* ===== PCRC CR Register definition ===== */
#define PCRC_CR_RESET                        BIT(0)                                      /*!< Reset This bit is set by software to reset the CRC calculation unit and set the data register to the value stored  In the PCRC_INIT register.This bit can only be set, it is automatically cleared by hardware. */
#define PCRC_CR_RESET_OFS                    0U                                          /*!< PCRC CR: RESET Bit Offset */
#define PCRC_CR_RESET_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< PCRC CR: RESET Bit Value */
#define PCRC_CR_POLYSIZE_MASK                BITS(3,4)                                   /*!< PCRC CR: POLYSIZE Bit Mask */
#define PCRC_CR_POLYSIZE_OFS                 3U                                          /*!< PCRC CR: POLYSIZE Bit Offset */
#define PCRC_CR_POLYSIZE(regval)             (BITS(3,4) & ((uint32_t)(regval) << 3))        /*!< PCRC CR: POLYSIZE Bit Value */
#define PCRC_CR_POLYSIZE_32_BITS                  PCRC_CR_POLYSIZE(0)                                                    /*!< 32_BITS */
#define PCRC_CR_POLYSIZE_16_BITS                  PCRC_CR_POLYSIZE(1)                                                    /*!< 16_BITS */
#define PCRC_CR_POLYSIZE_8_BITS                   PCRC_CR_POLYSIZE(2)                                                    /*!< 8_BITS */
#define PCRC_CR_POLYSIZE_7_BITS                   PCRC_CR_POLYSIZE(3)                                                    /*!< 7_BITS */

/**
  * \brief Check the PCRC cr polysize bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid polysize bits.
  * \retval 1 This is a valid polysize bits.
  */
#define IS_PCRC_CR_POLYSIZE(regval)               (\
                                         ((regval) == PCRC_CR_POLYSIZE_32_BITS             ) || \
                                         ((regval) == PCRC_CR_POLYSIZE_16_BITS             ) || \
                                         ((regval) == PCRC_CR_POLYSIZE_8_BITS              ) || \
                                         ((regval) == PCRC_CR_POLYSIZE_7_BITS              )  \
                                                 )

#define PCRC_CR_REV_IN_MASK                  BITS(5,6)                                   /*!< PCRC CR: REV_IN Bit Mask */
#define PCRC_CR_REV_IN_OFS                   5U                                          /*!< PCRC CR: REV_IN Bit Offset */
#define PCRC_CR_REV_IN(regval)               (BITS(5,6) & ((uint32_t)(regval) << 5))        /*!< PCRC CR: REV_IN Bit Value */
#define PCRC_CR_REV_IN_NONE                       PCRC_CR_REV_IN(0)                                                    /*!< NONE */
#define PCRC_CR_REV_IN_BYTE                       PCRC_CR_REV_IN(1)                                                    /*!< BYTE */
#define PCRC_CR_REV_IN_HALF_WORD                  PCRC_CR_REV_IN(2)                                                    /*!< HALF_WORD */
#define PCRC_CR_REV_IN_WORD                       PCRC_CR_REV_IN(3)                                                    /*!< WORD */

/**
  * \brief Check the PCRC cr rev_in bits parameters.
  * \param regval bits value to be checked.
  * \retval 0 This is not a valid rev_in bits.
  * \retval 1 This is a valid rev_in bits.
  */
#define IS_PCRC_CR_REV_IN(regval)                 (\
                                           ((regval) == PCRC_CR_REV_IN_NONE                ) || \
                                           ((regval) == PCRC_CR_REV_IN_BYTE                ) || \
                                           ((regval) == PCRC_CR_REV_IN_HALF_WORD           ) || \
                                           ((regval) == PCRC_CR_REV_IN_WORD                )  \
                                                 )

#define PCRC_CR_REV_OUT                      BIT(7)                                      /*!< Reverse Output Data These bits control the reversal of the bit order of the output data - 2'b00: none: Bit order not affected - 2'b01: byte: Bit reversal done by byte - 2'b10: half-word: Bit reversal done by half-word - 2'b11: word: Bit reversal done by word */
#define PCRC_CR_REV_OUT_OFS                  7U                                          /*!< PCRC CR: REV_OUT Bit Offset */
#define PCRC_CR_REV_OUT_VAL(regval)              (BIT(7) & ((uint32_t)(regval) << 7))        /*!< PCRC CR: REV_OUT Bit Value */
#define PCRC_CR_REV_OUT_NONE                      0x0UL                                                  /*!< NONE */
#define PCRC_CR_REV_OUT_BYTE                      BIT(7)                                                   /*!< BYTE */
#define PCRC_CR_REV_OUT_HALF_WORD                 PCRC_CR_REV_OUT_VAL(2)                                                    /*!< HALF_WORD */
#define PCRC_CR_REV_OUT_WORD                      PCRC_CR_REV_OUT_VAL(3)                                                    /*!< WORD */

/**
  * \brief Check the PCRC cr rev_out bit parameters.
  * \param regval bit value to be checked.
  * \retval 0 This is not a valid rev_out bit.
  * \retval 1 This is a valid rev_out bit.
  */
#define IS_PCRC_CR_REV_OUT(regval)                (\
                                          ((regval) == PCRC_CR_REV_OUT_NONE                ) || \
                                          ((regval) == PCRC_CR_REV_OUT_BYTE                ) || \
                                          ((regval) == PCRC_CR_REV_OUT_HALF_WORD           ) || \
                                          ((regval) == PCRC_CR_REV_OUT_WORD                )  \
                                                 )

 /* ===== PCRC INIT Register definition ===== */
#define PCRC_INIT_CRC_INIT_MASK                BITS(0,31)                                   /*!< PCRC INIT: CRC_INIT Bit Mask */
#define PCRC_INIT_CRC_INIT_OFS                 0U                                          /*!< PCRC INIT: CRC_INIT Bit Offset */
#define PCRC_INIT_CRC_INIT(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< PCRC INIT: CRC_INIT Bit Value */

 /* ===== PCRC POLY Register definition ===== */
#define PCRC_POLY_CRC_POLY_MASK                BITS(0,31)                                   /*!< PCRC POLY: CRC_POLY Bit Mask */
#define PCRC_POLY_CRC_POLY_OFS                 0U                                          /*!< PCRC POLY: CRC_POLY Bit Offset */
#define PCRC_POLY_CRC_POLY(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< PCRC POLY: CRC_POLY Bit Value */

 /* ===== PCRC IP_VER Register definition ===== */
#define PCRC_IP_VER_IP_VER                       BITS(0,31)

/* function declarations */

/**
 * @brief Reset the PCRC data register(CRC_DATA) to the value stored in the PCRC_INIT register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 */
void pcrc_data_register_reset(PCRC_TypeDef *pcrc);

/**
 * @brief Set the reversal of the bit order of the output data
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param rev_out   Reversal of the bit order, @ref PCRC_CR_REV_OUT_NONE / @ref PCRC_CR_REV_OUT_BYTE
 */
void pcrc_cr_rev_out(PCRC_TypeDef *pcrc, uint32_t rev_out);

/**
 * @brief Set the reversal of the bit order of the input data
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param rev_in    Reversal of the bit order by word/halfword/byte
 */
void pcrc_cr_rev_in(PCRC_TypeDef *pcrc, uint32_t rev_in);

/**
 * @brief Select the polynomial size
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param polysize  The size of the polynomial
 */
void pcrc_cr_polysize_select(PCRC_TypeDef *pcrc, uint32_t polysize);

/**
 * @brief Write the initial value to the PCRC_INIT register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param value     CRC initial value
 */
void pcrc_init_register_write(PCRC_TypeDef *pcrc, uint32_t value);

/**
 * @brief Read the value of the PCRC_INIT register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @return          The value of the PCRC_INIT register
 */
uint32_t pcrc_init_register_read(PCRC_TypeDef *pcrc);

/**
 * @brief Set the coefficients of the polynomial in the PCRC_POLY register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param value     The coefficients of the polynomial
 */
void pcrc_poly_register_write(PCRC_TypeDef *pcrc, uint32_t value);

/**
 * @brief Read the coefficients of the polynomial from the PCRC_POLY register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @return          The value of the PCRC_POLY register
 */
uint32_t pcrc_poly_register_read(PCRC_TypeDef *pcrc);

/**
 * @brief Read the value of the PCRC_DR register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @return          The previous CRC calculation result
 */
uint32_t pcrc_data_register_read(PCRC_TypeDef *pcrc);

/**
 * @brief Read the value of the PCRC_IDR register
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @return          The value of the PCRC_IDR register
 */
uint32_t pcrc_idr_register_read(PCRC_TypeDef *pcrc);

/**
 * @brief Calculate the 32-bits CRC value of a data block by hardware
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 * @return          32-bits CRC value
 */
uint32_t pcrc_block_data_calculate32(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size);

/**
 * @brief Calculate the 16-bits CRC value of a data block by hardware
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 * @return          16-bits CRC value
 */
uint16_t pcrc_block_data_calculate16(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size);

/**
 * @brief Calculate the 8-bits CRC value of a data block by hardware
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 * @return          8-bits CRC value
 */
uint8_t pcrc_block_data_calculate8(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size);

/**
 * @brief Calculate the 7-bits CRC value of a data block by hardware
 * @param pcrc      Pointer to the PCRC peripheral register structure
 * @param array     Pointer to an array of 8-bit values
 * @param size      Size of the array
 * @return          7-bits CRC value
 */
uint8_t pcrc_block_data_calculate7(PCRC_TypeDef *pcrc, uint8_t *array, uint32_t size);

/**
 * @brief Calculate the 32-bits CRC checksum by software
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc32, 1: CRC32, 2: CRC32MPEG
 * @return          32-bit value calculated by CRC
 */
uint32_t pcrc_checksum32(const uint8_t *buf, uint32_t len, uint32_t init_val, uint32_t poly_val, uint8_t crc_type);

/**
 * @brief Calculate the 16-bits CRC checksum by software
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc16, 1 ~ 9: CRC16IBM ~ CRC16DNP
 * @return          16-bit value calculated by CRC
 */
uint16_t pcrc_checksum16(const uint8_t *buf, uint32_t len, uint16_t init_val, uint16_t poly_val, uint8_t crc_type);

/**
 * @brief Calculate the 8-bits CRC checksum by software
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @param crc_type  Type of crc8, 1 ~ 4: CRC8 ~ CRC8MAXIM
 * @return          8-bit value calculated by CRC
 */
uint8_t pcrc_checksum8(const uint8_t *buf, uint32_t len, uint8_t init_val, uint8_t poly_val, uint8_t crc_type);

/**
 * @brief Calculate the 7-bits CRC checksum by software
 * @param buf       Pointer to an array of 8-bit values
 * @param len       Number of elements in the array
 * @param init_val  Initial value in the INIT register
 * @param poly_val  The coefficients of the polynomial
 * @return          8-bit value calculated by CRC7
 */
uint8_t pcrc_checksum7(const uint8_t *buf, uint32_t len, uint8_t init_val, uint8_t poly_val);

/**
 * @brief PCRC configure structure definition
 */
typedef struct {
    uint32_t rev_in;      /**< Set the reverse type of input data. */
    uint32_t rev_out;     /**< Set the reverse type of output data. */
    uint32_t polysize;    /**< Set the polynomial size. */
    uint32_t init;        /**< Set the initial value in INIT register used for CRC calculation. */
    uint32_t res_xor;     /**< The final CRC result equals to the result XOR with it. */
    uint32_t poly;        /**< Set the coefficients of the polynomial. */
} crc_config_t;

extern crc_config_t g_pcrc_crc7mmc;            /**< CRC7/MMC configure parameters structure. */
extern crc_config_t g_pcrc_crc8;               /**< CRC8 configure parameters structure. */
extern crc_config_t g_pcrc_crc8itu;            /**< CRC8/ITU configure parameters structure. */
extern crc_config_t g_pcrc_crc8rohc;           /**< CRC8/ROHC configure parameters structure. */
extern crc_config_t g_pcrc_crc8maxim;          /**< CRC8/MAXIM configure parameters structure. */
extern crc_config_t g_pcrc_crc16ibm;           /**< CRC16/IBM configure parameters structure. */
extern crc_config_t g_pcrc_crc16maxim;         /**< CRC16/MAXIM configure parameters structure. */
extern crc_config_t g_pcrc_crc16usb;           /**< CRC16/USB configure parameters structure. */
extern crc_config_t g_pcrc_crc16modbus;        /**< CRC16/MODBUS configure parameters structure. */
extern crc_config_t g_pcrc_crc16ccitt;         /**< CRC16/CCITT configure parameters structure. */
extern crc_config_t g_pcrc_crc16ccitt_false;   /**< CRC16/CCITT-FALSE configure parameters structure. */
extern crc_config_t g_pcrc_crc16x25;           /**< CRC16/X25 configure parameters structure. */
extern crc_config_t g_pcrc_crc16xmodem;        /**< CRC16/XMODEM configure parameters structure. */
extern crc_config_t g_pcrc_crc16dnp;           /**< CRC16/DNP configure parameters structure. */
extern crc_config_t g_pcrc_crc32;              /**< CRC32 configure parameters structure. */
extern crc_config_t g_pcrc_crc32mpeg;          /**< CRC32/MPEG configure parameters structure. */

#ifdef __cplusplus
}
#endif

#endif
/* _t0_PCRC_H */
