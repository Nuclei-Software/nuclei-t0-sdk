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
#include "t0_jpeg.h"

/*!
 * @file     t0_jpeg.c
 * @brief    This file contains all the functions prototypes for the JPEG firmware
 */

/* Private function prototypes -----------------------------------------------*/

static ErrStatus jpeg_set_huff_enc_mem(jpeg_handle_t *Jpegx);
static void jpeg_set_huff_dht_mem(jpeg_handle_t *Jpegx);

static ErrStatus jpeg_set_huff_ac_mem(jpeg_handle_t *Jpegx, jpeg_ac_huff_table_t *HuffTableAC,
                                      const volatile uint32_t *ACTableAddress);
static ErrStatus jpeg_set_huff_dc_mem(jpeg_handle_t *Jpegx, jpeg_dc_huff_table_t *HuffTableDC,
                                      const volatile uint32_t *DCTableAddress);

static ErrStatus jpeg_bits_to_size_codes(uint8_t *Bits, uint8_t *Huffsize, uint32_t *Huffcode, uint32_t *LastK);
static ErrStatus jpeg_dc_huff_bits_vals_to_size_codes(jpeg_dc_huff_table_t *DC_BitsValsTable,
                                                      jpeg_dc_huff_code_table_t *DC_SizeCodesTable);
static ErrStatus jpeg_ac_huff_bits_vals_to_size_codes(jpeg_ac_huff_table_t *AC_BitsValsTable,
                                                      jpeg_ac_huff_code_table_t *AC_SizeCodesTable);

static void jpeg_init_process(jpeg_handle_t *Jpegx);
static uint32_t jpeg_process(jpeg_handle_t *Jpegx);
static void jpeg_dma_end_process(jpeg_handle_t *Jpegx);
static uint32_t jpeg_get_quality(jpeg_handle_t *Jpegx);
static ErrStatus jpeg_dma_start_process(jpeg_handle_t *Jpegx);
static void jpeg_start(jpeg_handle_t *Jpegx);
static void jpeg_stop(jpeg_handle_t *Jpegx);

/* Private variables ---------------------------------------------------------*/

static const jpeg_dc_huff_table_t s_jpeg_dc_lum_huff_table =
{
    { 0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 },   /*Bits*/
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb }           /*HUFFVAL */
};

static const jpeg_dc_huff_table_t s_jpeg_dc_chrom_huff_table =
{
    { 0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },  /*Bits*/
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb }          /*HUFFVAL */
};

static const jpeg_ac_huff_table_t s_jpeg_ac_lum_huff_table =
{
    { 0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d },  /*Bits*/

    {
        0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12,     /*HUFFVAL */
        0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
        0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xa1, 0x08,
        0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0,
        0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16,
        0x17, 0x18, 0x19, 0x1a, 0x25, 0x26, 0x27, 0x28,
        0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
        0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
        0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
        0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
        0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
        0x7a, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
        0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
        0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
        0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
        0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5,
        0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4,
        0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2,
        0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea,
        0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
        0xf9, 0xfa
    }
};

static const jpeg_ac_huff_table_t s_jpeg_ac_chrom_huff_table =
{
    { 0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77 },   /*Bits*/
    {
        0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21,      /*HUFFVAL */
        0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71,
        0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91,
        0xa1, 0xb1, 0xc1, 0x09, 0x23, 0x33, 0x52, 0xf0,
        0x15, 0x62, 0x72, 0xd1, 0x0a, 0x16, 0x24, 0x34,
        0xe1, 0x25, 0xf1, 0x17, 0x18, 0x19, 0x1a, 0x26,
        0x27, 0x28, 0x29, 0x2a, 0x35, 0x36, 0x37, 0x38,
        0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
        0x49, 0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
        0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
        0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
        0x79, 0x7a, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
        0x88, 0x89, 0x8a, 0x92, 0x93, 0x94, 0x95, 0x96,
        0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5,
        0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4,
        0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3,
        0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2,
        0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda,
        0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9,
        0xea, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
        0xf9, 0xfa
    }
};

static const uint8_t s_jpeg_zigzag_order[JPEG_QUANT_TABLE_SIZE] =
{
    0,   1,   8,  16,   9,   2,   3,  10,
    17,  24,  32,  25,  18,  11,   4,   5,
    12,  19,  26,  33,  40,  48,  41,  34,
    27,  20,  13,   6,   7,  14,  21,  28,
    35,  42,  49,  56,  57,  50,  43,  36,
    29,  22,  15,  23,  30,  37,  44,  51,
    58,  59,  52,  45,  38,  31,  39,  46,
    53,  60,  61,  54,  47,  55,  62,  63
};

/**
 * @brief  Extract the image configuration from the JPEG header during the decoding
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pInfo pointer to a jpeg_config_t structure that receives the decoded header information
 * @return Err status
 */
ErrStatus jpeg_get_info(jpeg_handle_t *Jpegx, jpeg_config_t *pInfo)
{
    uint32_t yblockNb;
    uint32_t cBblockNb;
    uint32_t cRblockNb;

    /* Check the JPEG handle allocation */
    if ((Jpegx == NULL) || (pInfo == NULL)) {
        return ERROR;
    }

    /*Read the conf parameters */
    if ((Jpegx->Instance->CFG1 & JPEG_CFG1_NF_MASK) == JPEG_CFG1_NF(2)) {
        pInfo->ColorSpace = JPEG_YCBCR_COLORSPACE;
    } else if ((Jpegx->Instance->CFG1 & JPEG_CFG1_NF_MASK) == 0UL) {
        pInfo->ColorSpace = JPEG_GRAYSCALE_COLORSPACE;
    } else if ((Jpegx->Instance->CFG1 & JPEG_CFG1_NF_MASK) == JPEG_CFG1_NF_MASK) {
        pInfo->ColorSpace = JPEG_CMYK_COLORSPACE;
    } else {
        return ERROR;
    }

    pInfo->ImageHeight = (Jpegx->Instance->CFG1 & 0xFFFF0000UL) >> 16;
    pInfo->ImageWidth  = (Jpegx->Instance->CFG3 & 0xFFFF0000UL) >> 16;

    if ((pInfo->ColorSpace == JPEG_YCBCR_COLORSPACE) || (pInfo->ColorSpace == JPEG_CMYK_COLORSPACE)) {
        yblockNb  = (Jpegx->Instance->CFG4 & JPEG_CFG4_NB_MASK) >> 4;
        cBblockNb = (Jpegx->Instance->CFG5 & JPEG_CFG5_NB_MASK) >> 4;
        cRblockNb = (Jpegx->Instance->CFG6 & JPEG_CFG6_NB_MASK) >> 4;

        if ((yblockNb == 1UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL)) {
            pInfo->ChromaSubsampling = JPEG_422_SUBSAMPLING; /*16x8 block*/
        } else if ((yblockNb == 0UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL)) {
            pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
        } else if ((yblockNb == 3UL) && (cBblockNb == 0UL) && (cRblockNb == 0UL)) {
            pInfo->ChromaSubsampling = JPEG_420_SUBSAMPLING;
        } else { /*Default is 4:4:4*/
            pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
        }
    } else {
        pInfo->ChromaSubsampling = JPEG_444_SUBSAMPLING;
    }

    pInfo->ImageQuality = jpeg_get_quality(Jpegx);

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Initialize the JPEG controller
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @return Err status
 */
ErrStatus jpeg_init(jpeg_handle_t *Jpegx)
{
    /* These are the sample quantization tables given in JPEG spec ISO/IEC 10918-1 standard , section K.1. */
    static const uint8_t s_jpeg_lum_quant_table[JPEG_QUANT_TABLE_SIZE] =
    {
        16,  11,  10,  16,  24,  40,  51,  61,
        12,  12,  14,  19,  26,  58,  60,  55,
        14,  13,  16,  24,  40,  57,  69,  56,
        14,  17,  22,  29,  51,  87,  80,  62,
        18,  22,  37,  56,  68, 109, 103,  77,
        24,  35,  55,  64,  81, 104, 113,  92,
        49,  64,  78,  87, 103, 121, 120, 101,
        72,  92,  95,  98, 112, 100, 103,  99
    };
    static const uint8_t s_jpeg_chrom_quant_table[JPEG_QUANT_TABLE_SIZE] =
    {
        17,  18,  24,  47,  99,  99,  99,  99,
        18,  21,  26,  66,  99,  99,  99,  99,
        24,  26,  56,  99,  99,  99,  99,  99,
        47,  66,  99,  99,  99,  99,  99,  99,
        99,  99,  99,  99,  99,  99,  99,  99,
        99,  99,  99,  99,  99,  99,  99,  99,
        99,  99,  99,  99,  99,  99,  99,  99,
        99,  99,  99,  99,  99,  99,  99,  99
    };

    /* Check the JPEG handle allocation */
    if (Jpegx == NULL) {
        return ERROR;
    }

    /* Change the JPEG state */
    Jpegx->State = JPEG_STATE_BUSY;

    /* Stop the JPEG encoding/decoding process*/
    jpeg_stop(Jpegx);

    /* Disable All Interrupts */
    JPEG_DISABLE_IT(Jpegx, JPEG_INTERRUPT_MASK);

    /* Clear all flags */
    JPEG_CLEAR_FLAG(Jpegx, JPEG_FLAG_ALL);

    /* init default quantization tables*/
    Jpegx->QuantTable0 = ADDR8P(s_jpeg_lum_quant_table);
    Jpegx->QuantTable1 = ADDR8P(s_jpeg_chrom_quant_table);
    Jpegx->QuantTable2 = NULL;
    Jpegx->QuantTable3 = NULL;

    /* init the default Huffman tables*/
    if (jpeg_set_huff_enc_mem(Jpegx) != SUCCESS) {
        Jpegx->ErrorCode = JPEG_ERROR_HUFF_TABLE;
        return ERROR;
    }

    /* Enable header processing*/
    Jpegx->Instance->CFG1 |= JPEG_CFG1_HDR;

    /* Reset JpegInCount and JpegOutCount */
    Jpegx->JpegInCount = 0;
    Jpegx->JpegOutCount = 0;

    /* Change the JPEG state */
    Jpegx->State = JPEG_STATE_READY;

    /* Reset the JPEG ErrorCode */
    Jpegx->ErrorCode = JPEG_ERROR_NONE;

    /*Clear the context filelds*/
    Jpegx->Context = 0;

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Configure the JPEG encoder register huffman tables to used during
 *         the encdoing operation
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return Err status
 */
static ErrStatus jpeg_set_huff_enc_mem(jpeg_handle_t *Jpegx)
{
    ErrStatus error;

    jpeg_set_huff_dht_mem(Jpegx);
    error = jpeg_set_huff_ac_mem(Jpegx, (jpeg_ac_huff_table_t *)(&s_jpeg_ac_lum_huff_table),
                                 (Jpegx->Instance->HUFFENC_AC0));
    if (error != SUCCESS) {
        return  error;
    }

    error = jpeg_set_huff_ac_mem(Jpegx, (jpeg_ac_huff_table_t *)(&s_jpeg_ac_chrom_huff_table),
                                 (Jpegx->Instance->HUFFENC_AC1));
    if (error != SUCCESS) {
        return  error;
    }

    error = jpeg_set_huff_dc_mem(Jpegx, (jpeg_dc_huff_table_t *)(&s_jpeg_dc_lum_huff_table),
                                 Jpegx->Instance->HUFFENC_DC0);
    if (error != SUCCESS) {
        return  error;
    }

    error = jpeg_set_huff_dc_mem(Jpegx, (jpeg_dc_huff_table_t *)(&s_jpeg_dc_chrom_huff_table),
                                Jpegx->Instance->HUFFENC_DC1);
    if (error != SUCCESS) {
        return  error;
    }
    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Configure the JPEG register huffman tables to be included in the JPEG
 *         file header (used for encoding only)
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_set_huff_dht_mem(jpeg_handle_t *Jpegx)
{
    jpeg_ac_huff_table_t *HuffTableAC0 = (jpeg_ac_huff_table_t *)&s_jpeg_ac_lum_huff_table;
    jpeg_ac_huff_table_t *HuffTableAC1 = (jpeg_ac_huff_table_t *)&s_jpeg_ac_chrom_huff_table;
    jpeg_dc_huff_table_t *HuffTableDC0 = (jpeg_dc_huff_table_t *)&s_jpeg_dc_lum_huff_table;
    jpeg_dc_huff_table_t *HuffTableDC1 = (jpeg_dc_huff_table_t *)&s_jpeg_dc_chrom_huff_table;
    uint32_t value, index;
    volatile uint32_t *address;

    /* DC0 Huffman Table : BITS*/
    /* DC0 BITS is a 16 Bytes table i.e 4x32bits words from DHTMEM base address to DHTMEM + 3*/
    address = (Jpegx->Instance->DHTMEM + 3);
    index = 16;
    while (index > 3UL) {

        *address = (((uint32_t)HuffTableDC0->Bits[index - 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableDC0->Bits[index - 2UL] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableDC0->Bits[index - 3UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableDC0->Bits[index - 4UL] & 0xFFUL);
        address--;
        index -= 4UL;

    }
    /* DC0 Huffman Table : Val*/
    /* DC0 VALS is a 12 Bytes table i.e 3x32bits words from DHTMEM base address +4 to DHTMEM + 6 */
    address = (Jpegx->Instance->DHTMEM + 6);
    index = 12;
    while (index > 3UL) {
        *address = (((uint32_t)HuffTableDC0->HuffVal[index - 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableDC0->HuffVal[index - 2UL] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableDC0->HuffVal[index - 3UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableDC0->HuffVal[index - 4UL] & 0xFFUL);
        address--;
        index -= 4UL;
    }

    /* AC0 Huffman Table : BITS*/
    /* AC0 BITS is a 16 Bytes table i.e 4x32bits words from DHTMEM base address + 7 to DHTMEM + 10*/
    address = (Jpegx->Instance->DHTMEM + 10UL);
    index = 16;
    while (index > 3UL) {

        *address = (((uint32_t)HuffTableAC0->Bits[index - 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableAC0->Bits[index - 2UL] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableAC0->Bits[index - 3UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableAC0->Bits[index - 4UL] & 0xFFUL);
        address--;
        index -= 4UL;

    }
    /* AC0 Huffman Table : Val*/
    /* AC0 VALS is a 162 Bytes table i.e 41x32bits words from DHTMEM base address + 11 to DHTMEM + 51 */
    /* only Byte 0 and Byte 1 of the last word (@ DHTMEM + 51) belong to AC0 VALS table */
    address = (Jpegx->Instance->DHTMEM + 51);
    value = *address & 0xFFFF0000U;
    value = value | (((uint32_t)HuffTableAC0->HuffVal[161] & 0xFFUL) << 8)
        | ((uint32_t)HuffTableAC0->HuffVal[160] & 0xFFUL);
    *address = value;

    /*continue setting 160 AC0 huffman values */
    address--; /* address = Jpegx->Instance->DHTMEM + 50*/
    index = 160;
    while (index > 3UL) {
        *address = (((uint32_t)HuffTableAC0->HuffVal[index - 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableAC0->HuffVal[index - 2UL] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableAC0->HuffVal[index - 3UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableAC0->HuffVal[index - 4UL] & 0xFFUL);
        address--;
        index -= 4UL;
    }

    /* DC1 Huffman Table : BITS*/
    /* DC1 BITS is a 16 Bytes table i.e 4x32bits words from DHTMEM + 51 base address to DHTMEM + 55*/
    /* only Byte 2 and Byte 3 of the first word (@ DHTMEM + 51) belong to DC1 Bits table */
    address = (Jpegx->Instance->DHTMEM + 51);
    value = *address & 0x0000FFFFU;
    value = value | (((uint32_t)HuffTableDC1->Bits[1] & 0xFFUL) << 24)
        | (((uint32_t)HuffTableDC1->Bits[0] & 0xFFUL) << 16);
    *address = value;

    /* only Byte 0 and Byte 1 of the last word (@ DHTMEM + 55) belong to DC1 Bits table */
    address = (Jpegx->Instance->DHTMEM + 55);
    value = *address & 0xFFFF0000U;
    value = value | (((uint32_t)HuffTableDC1->Bits[15] & 0xFFUL) << 8) | ((uint32_t)HuffTableDC1->Bits[14] & 0xFFUL);
    *address = value;

    /*continue setting 12 DC1 huffman Bits from DHTMEM + 54 down to DHTMEM + 52*/
    address--;
    index = 12;
    while (index > 3UL) {

        *address = (((uint32_t)HuffTableDC1->Bits[index + 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableDC1->Bits[index] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableDC1->Bits[index - 1UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableDC1->Bits[index - 2UL] & 0xFFUL);
        address--;
        index -= 4UL;

    }
    /* DC1 Huffman Table : Val*/
    /* DC1 VALS is a 12 Bytes table i.e 3x32bits words from DHTMEM base address +55 to DHTMEM + 58 */
    /* only Byte 2 and Byte 3 of the first word (@ DHTMEM + 55) belong to DC1 Val table */
    address = (Jpegx->Instance->DHTMEM + 55);
    value = *address & 0x0000FFFFUL;
    value = value | (((uint32_t)HuffTableDC1->HuffVal[1] & 0xFFUL) << 24)
        | (((uint32_t)HuffTableDC1->HuffVal[0] & 0xFFUL) <<
                                                                            16);
    *address = value;

    /* only Byte 0 and Byte 1 of the last word (@ DHTMEM + 58) belong to DC1 Val table */
    address = (Jpegx->Instance->DHTMEM + 58);
    value = *address & 0xFFFF0000UL;
    value = value | (((uint32_t)HuffTableDC1->HuffVal[11] & 0xFFUL) << 8)
        | ((uint32_t)HuffTableDC1->HuffVal[10] & 0xFFUL);
    *address = value;

    /*continue setting 8 DC1 huffman val from DHTMEM + 57 down to DHTMEM + 56*/
    address--;
    index = 8;
    while (index > 3UL) {
        *address = (((uint32_t)HuffTableDC1->HuffVal[index + 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableDC1->HuffVal[index] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableDC1->HuffVal[index - 1UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableDC1->HuffVal[index - 2UL] & 0xFFUL);
        address--;
        index -= 4UL;
    }

    /* AC1 Huffman Table : BITS*/
    /* AC1 BITS is a 16 Bytes table i.e 4x32bits words from DHTMEM base address + 58 to DHTMEM + 62*/
    /* only Byte 2 and Byte 3 of the first word (@ DHTMEM + 58) belong to AC1 Bits table */
    address = (Jpegx->Instance->DHTMEM + 58);
    value = *address & 0x0000FFFFU;
    value = value | (((uint32_t)HuffTableAC1->Bits[1] & 0xFFUL) << 24)
        | (((uint32_t)HuffTableAC1->Bits[0] & 0xFFUL) << 16);
    *address = value;

    /* only Byte 0 and Byte 1 of the last word (@ DHTMEM + 62) belong to Bits Val table */
    address = (Jpegx->Instance->DHTMEM + 62);
    value = *address & 0xFFFF0000U;
    value = value | (((uint32_t)HuffTableAC1->Bits[15] & 0xFFUL) << 8) | ((uint32_t)HuffTableAC1->Bits[14] & 0xFFUL);
    *address = value;

    /*continue setting 12 AC1 huffman Bits from DHTMEM + 61 down to DHTMEM + 59*/
    address--;
    index = 12;
    while (index > 3UL) {
        *address = (((uint32_t)HuffTableAC1->Bits[index + 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableAC1->Bits[index] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableAC1->Bits[index - 1UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableAC1->Bits[index - 2UL] & 0xFFUL);
        address--;
        index -= 4UL;
    }
    /* AC1 Huffman Table : Val*/
    /* AC1 VALS is a 162 Bytes table i.e 41x32bits words from DHTMEM base address + 62 to DHTMEM + 102 */
    /* only Byte 2 and Byte 3 of the first word (@ DHTMEM + 62) belong to AC1 VALS table */
    address = (Jpegx->Instance->DHTMEM + 62);
    value = *address & 0x0000FFFFUL;
    value = value | (((uint32_t)HuffTableAC1->HuffVal[1] & 0xFFUL) << 24)
        | (((uint32_t)HuffTableAC1->HuffVal[0] & 0xFFUL) <<
                                                                            16);
    *address = value;

    /*continue setting 160 AC1 huffman values from DHTMEM + 63 to DHTMEM+102 */
    address = (Jpegx->Instance->DHTMEM + 102);
    index = 160;
    while (index > 3UL) {
        *address = (((uint32_t)HuffTableAC1->HuffVal[index + 1UL] & 0xFFUL) << 24) |
                (((uint32_t)HuffTableAC1->HuffVal[index] & 0xFFUL) << 16) |
                (((uint32_t)HuffTableAC1->HuffVal[index - 1UL] & 0xFFUL) << 8) |
                ((uint32_t)HuffTableAC1->HuffVal[index - 2UL] & 0xFFUL);
        address--;
        index -= 4UL;
    }
}

/**
 * @brief  Set the JPEG register with an AC huffman table at the given AC table address
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @param HuffTableAC pointer to AC huffman table
 * @param ACTableAddress Encoder AC huffman table address it could be HUFFENC_AC0 or HUFFENC_AC1.
 * @return Err status
 */
static ErrStatus jpeg_set_huff_ac_mem(jpeg_handle_t *Jpegx, jpeg_ac_huff_table_t *HuffTableAC,
                                             const volatile uint32_t *ACTableAddress)
{
    ErrStatus error;
    jpeg_ac_huff_code_table_t acSizeCodesTable, acSizeCodesTable_tmp;
    uint32_t i, lsb, msb;
    volatile uint32_t *address, *addressDef;

    if (ACTableAddress == (Jpegx->Instance->HUFFENC_AC0)) {
        address = (Jpegx->Instance->HUFFENC_AC0 + (JPEG_AC_HUFF_TABLE_SIZE / 2UL));
    } else if (ACTableAddress == (Jpegx->Instance->HUFFENC_AC1)) {
        address = (Jpegx->Instance->HUFFENC_AC1 + (JPEG_AC_HUFF_TABLE_SIZE / 2UL));
    } else {
        return ERROR;
    }

    if (HuffTableAC != NULL) {
        error = jpeg_ac_huff_bits_vals_to_size_codes(HuffTableAC, &acSizeCodesTable_tmp);
        if (error != SUCCESS) {
            return  error;
        }

        /* adjust huffman code table order */
        for (int i = 0; i < 162; i++) {
            acSizeCodesTable.CodeLength[i] = (0 < i && i < 151) ?  acSizeCodesTable_tmp.CodeLength[i-1] : \
                                        (i > 151) ? acSizeCodesTable_tmp.CodeLength[i-2] :  \
                                        (i == 0) ? acSizeCodesTable_tmp.CodeLength[160] :   \
                                        (i == 151) ? acSizeCodesTable_tmp.CodeLength[161] : \
                                        0xf/*not expect*/;

            acSizeCodesTable.HuffmanCode[i] = (0 < i && i < 151) ?  acSizeCodesTable_tmp.HuffmanCode[i-1] : \
                                        (i > 151) ? acSizeCodesTable_tmp.HuffmanCode[i-2] : \
                                        (i == 0) ? acSizeCodesTable_tmp.HuffmanCode[160] :  \
                                        (i == 151) ? acSizeCodesTable_tmp.HuffmanCode[161] :    \
                                        0xf/*not expect*/;
        }

        /* Default values settings: 162:167 FFFh , 168:175 FD0h_FD7h */
        /* Locations 162:175 of each AC table contain information is not used */

        addressDef = address;
        for (i = 0; i < 3UL; i++) {
            *addressDef = 0x0FFF0FFF;
            addressDef++;
        }
        *addressDef = 0x0FD10FD0;
        addressDef++;
        *addressDef = 0x0FD30FD2;
        addressDef++;
        *addressDef = 0x0FD50FD4;
        addressDef++;
        *addressDef = 0x0FD70FD6;
        /* end of Locations 162:175  */

        i = JPEG_AC_HUFF_TABLE_SIZE;
        while (i > 1UL) {
            i--;
            address--;
            msb = ((uint32_t)(((uint32_t)acSizeCodesTable.CodeLength[i] & 0xFU) << 8))
                | ((uint32_t)acSizeCodesTable.HuffmanCode[i] & 0xFFUL);
            i--;
            lsb = ((uint32_t)(((uint32_t)acSizeCodesTable.CodeLength[i] & 0xFU) << 8))
                | ((uint32_t)acSizeCodesTable.HuffmanCode[i] & 0xFFUL);

            *address = lsb | (msb << 16);
        }
    }

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Configure the JPEG registers with a given quantization table
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @param QTable pointer to an array of 64 bytes giving the quantization table
 * @param QTableAddress destination quantization address in the JPEG peripheral
 *         it could be QMEM0, QMEM1, QMEM2 or QMEM3
 * @return 0 if no error, 1 if error
 */
static uint32_t jpeg_set_quantization_mem(jpeg_handle_t *Jpegx, uint8_t *QTable,
                                                    volatile uint32_t *QTableAddress)
{
    uint32_t i;
    uint32_t j;
    uint32_t quantRow;
    uint32_t quantVal;
    uint32_t ScaleFactor;
    volatile uint32_t *tableAddress;

    tableAddress = QTableAddress;

    if ((Jpegx->Conf.ImageQuality >= 50UL) && (Jpegx->Conf.ImageQuality <= 100UL)) {
        ScaleFactor = 200UL - (Jpegx->Conf.ImageQuality * 2UL);
    } else if (Jpegx->Conf.ImageQuality > 0UL) {
        ScaleFactor = ((uint32_t) 5000) / ((uint32_t) Jpegx->Conf.ImageQuality);
    } else {
        return 1UL;
    }

    /*Quantization_table = (Standard_quanization_table * ScaleFactor + 50) / 100*/
    i = 0;
    while (i < (JPEG_QUANT_TABLE_SIZE - 3UL)) {
        quantRow = 0;
        for (j = 0; j < 4UL; j++) {
            /* Note that the quantization coefficients must be specified in the table in zigzag order */
            quantVal = ((((uint32_t) QTable[s_jpeg_zigzag_order[i + j]]) * ScaleFactor) + 50UL) / 100UL;

        if (quantVal == 0UL) {
            quantVal = 1UL;
        } else if (quantVal > 255UL) {
            quantVal = 255UL;
        } else {
            /* Nothing to do, keep same value of quantVal */
        }

            quantRow |= ((quantVal & 0xFFUL) << (8UL * j));
        }

        i += 4UL;
        *tableAddress = quantRow;
        tableAddress ++;
    }

    /* Return function status */
    return 0UL;
}

/**
 * @brief  Transform a Bits/Vals AC Huffman table to sizes/Codes huffman Table
 *         that can programmed to the JPEG encoder registers
 * @param AC_BitsValsTable pointer to AC huffman bits/vals table
 * @param AC_SizeCodesTable pointer to AC huffman Sizes/Codes table
 * @return Err status
 */
static ErrStatus jpeg_ac_huff_bits_vals_to_size_codes(jpeg_ac_huff_table_t *AC_BitsValsTable,
                                                      jpeg_ac_huff_code_table_t *AC_SizeCodesTable)
{
    ErrStatus error;
    uint8_t huffsize[257];
    uint32_t huffcode[257];
    uint32_t k;
    uint32_t l, lsb, msb;
    uint32_t lastK;

    error = jpeg_bits_to_size_codes(AC_BitsValsTable->Bits, huffsize, huffcode, &lastK);
    if (error != SUCCESS) {
        return  error;
    }

    /* Figure C.3: Ordering procedure for encoding procedure code tables */
    k = 0;

    while (k < lastK) {
        l = AC_BitsValsTable->HuffVal[k];
        if (l == 0UL) {
            l = 160; /*l = 0x00 EOB code*/
        } else if (l == 0xF0UL) {/* l = 0xF0 ZRL code*/
            l = 161;
        } else {
            msb = (l & 0xF0UL) >> 4;
            lsb = (l & 0x0FUL);
            l = (msb * 10UL) + lsb - 1UL;
        }

        if (l >= JPEG_AC_HUFF_TABLE_SIZE) {
            return ERROR; /* Huffman Table overflow error*/
        } else {
            AC_SizeCodesTable->HuffmanCode[l] = huffcode[k];
            AC_SizeCodesTable->CodeLength[l] = huffsize[k] - 1U;
            k++;
        }
    }

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Generates Huffman sizes/Codes Table from Bits/vals Table
 * @param Bits pointer to bits table
 * @param Huffsize pointer to sizes table
 * @param Huffcode pointer to codes table
 * @param LastK pointer to last Coeff (table dimmension)
 * @return Err status
 */
static ErrStatus jpeg_bits_to_size_codes(uint8_t *Bits, uint8_t *Huffsize, uint32_t *Huffcode, uint32_t *LastK)
{
    uint32_t i;
    uint32_t p;
    uint32_t l;
    uint32_t code;
    uint32_t si;

    /* Figure C.1: Generation of table of Huffman code sizes */
    p = 0;
    for (l = 0; l < 16UL; l++) {
        i = (uint32_t)Bits[l];
        if ((p + i) > 256UL) {
            /* check for table overflow */
            return ERROR;
        }
        while (i != 0UL) {
            Huffsize[p] = (uint8_t) l + 1U;
            p++;
            i--;
        }
    }
    Huffsize[p] = 0;
    *LastK = p;

    /* Figure C.2: Generation of table of Huffman codes */
    code = 0;
    si = Huffsize[0];
    p = 0;
    while (Huffsize[p] != 0U) {
        while (((uint32_t) Huffsize[p]) == si) {
            Huffcode[p] = code;
            p++;
            code++;
        }
        /* code must fit in "size" bits (si), no code is allowed to be all ones*/
        if (si > 31UL) {
            return ERROR;
        }
        if (((uint32_t) code) >= (((uint32_t) 1) << si)) {
            return ERROR;
        }
        code <<= 1;
        si++;
    }
    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Set the JPEG register with an DC huffman table at the given DC table address
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @param HuffTableDC pointer to DC huffman table
 * @param DCTableAddress Encoder DC huffman table address it could be HUFFENC_DC0 or HUFFENC_DC1.
 * @return Err status
 */
static ErrStatus jpeg_set_huff_dc_mem(jpeg_handle_t *Jpegx, jpeg_dc_huff_table_t *HuffTableDC,
                                      const volatile uint32_t *DCTableAddress)
{
    ErrStatus error;
    jpeg_dc_huff_code_table_t dcSizeCodesTable;
    uint32_t i;
    uint32_t lsb;
    uint32_t msb;
    volatile uint32_t *address, *addressDef;

    if (DCTableAddress == (Jpegx->Instance->HUFFENC_DC0)) {
        address = (Jpegx->Instance->HUFFENC_DC0 + (JPEG_DC_HUFF_TABLE_SIZE / 2UL));
    } else if (DCTableAddress == (Jpegx->Instance->HUFFENC_DC1)) {
        address = (Jpegx->Instance->HUFFENC_DC1 + (JPEG_DC_HUFF_TABLE_SIZE / 2UL));
    } else {
        return ERROR;
    }

    if (HuffTableDC != NULL) {
        error = jpeg_dc_huff_bits_vals_to_size_codes(HuffTableDC, &dcSizeCodesTable);
        if (error != SUCCESS) {
            return  error;
        }
        addressDef = address;
        *addressDef = 0x0FFF0FFF;
        addressDef++;
        *addressDef = 0x0FFF0FFF;

        i = JPEG_DC_HUFF_TABLE_SIZE;
        while (i > 1UL) {
            i--;
            address --;
            msb = ((uint32_t)(((uint32_t)dcSizeCodesTable.CodeLength[i] & 0xFU) << 8))
                | ((uint32_t)dcSizeCodesTable.HuffmanCode[i] &
                                                                                        0xFFUL);
            i--;
            lsb = ((uint32_t)(((uint32_t)dcSizeCodesTable.CodeLength[i] & 0xFU) << 8))
                | ((uint32_t)dcSizeCodesTable.HuffmanCode[i] &
                                                                                        0xFFUL);

            *address = lsb | (msb << 16);
        }
    }

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Transform a Bits/Vals DC Huffman table to sizes/Codes huffman Table
 *         that can programmed to the JPEG encoder registers
 * @param DC_BitsValsTable pointer to DC huffman bits/vals table
 * @param DC_SizeCodesTable pointer to DC huffman Sizes/Codes table
 * @return Err status
 */
static ErrStatus jpeg_dc_huff_bits_vals_to_size_codes(jpeg_dc_huff_table_t *DC_BitsValsTable,
                                                      jpeg_dc_huff_code_table_t *DC_SizeCodesTable)
{
    ErrStatus error;

    uint32_t k;
    uint32_t l;
    uint32_t lastK;
    uint8_t huffsize[257];
    uint32_t huffcode[257];
    error = jpeg_bits_to_size_codes(DC_BitsValsTable->Bits, huffsize, huffcode, &lastK);
    if (error != SUCCESS) {
        return  error;
    }
    /* Figure C.3: ordering procedure for encoding procedure code tables */
    k = 0;

    while (k < lastK) {
        l = DC_BitsValsTable->HuffVal[k];
        if (l >= JPEG_DC_HUFF_TABLE_SIZE) {
            return ERROR; /* Huffman Table overflow error*/
        } else {
            DC_SizeCodesTable->HuffmanCode[l] = huffcode[k];
            DC_SizeCodesTable->CodeLength[l] = huffsize[k] - 1U;
            k++;
        }
    }

    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Init the JPEG encoding/decoding process
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_init_process(jpeg_handle_t *Jpegx)
{
    /*Reset pause*/
    Jpegx->Context &= (~(JPEG_CONTEXT_PAUSE_INPUT | JPEG_CONTEXT_PAUSE_OUTPUT));

    if ((Jpegx->Context & JPEG_CONTEXT_OPERATION_MASK) == JPEG_CONTEXT_DECODE) {
        /*Set JPEG Codec to Decoding mode */
        Jpegx->Instance->CFG1 |= JPEG_CFG1_DE;
    } else /* JPEG_CONTEXT_ENCODE */ {
        /*Set JPEG Codec to Encoding mode */
        Jpegx->Instance->CFG1 &= ~JPEG_CFG1_DE;
    }

    /*Stop JPEG processing */
    jpeg_stop(Jpegx);

    /* Disable All Interrupts */
    JPEG_DISABLE_IT(Jpegx, JPEG_INTERRUPT_MASK);

    /* Clear all flags */
    JPEG_CLEAR_FLAG(Jpegx, JPEG_FLAG_ALL);

    if ((Jpegx->Context & JPEG_CONTEXT_METHOD_MASK) == JPEG_CONTEXT_DMA) {
        /*Enable End Of Conversation, and End Of Header parsing interruptions*/
        JPEG_ENABLE_IT(Jpegx, JPEG_CR_EOCIE | JPEG_CR_HPDIE);
    } else {
        /* Nothing to do */
    }
}

/**
 * @brief  JPEG encoding/decoding process
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return JPEG_PROCESS_DONE if the process has ends else JPEG_PROCESS_ONGOING
 */
static uint32_t jpeg_process(jpeg_handle_t *Jpegx)
{
    /*End of header processing flag rises*/
    if ((Jpegx->Context & JPEG_CONTEXT_OPERATION_MASK) == JPEG_CONTEXT_DECODE) {
        if (JPEG_GET_FLAG(Jpegx, JPEG_SR_HPDF) != 0UL) {
            /*Call Header parsing complete callback */
            (void) jpeg_get_info(Jpegx, &Jpegx->Conf);

            /* Reset the ImageQuality */
            Jpegx->Conf.ImageQuality = 0;
            /* Note : the image quality is only available at the end of the decoding operation */
            /* at the current stage the calculated image quality is not correct so reset it */

            /*Call Info Ready callback */

            jpeg_info_ready_callback(Jpegx, &Jpegx->Conf);

            JPEG_DISABLE_IT(Jpegx, JPEG_CR_HPDIE);

            /* Clear header processing done flag */
            JPEG_CLEAR_FLAG(Jpegx, JPEG_SR_HPDF);
        }
    }

    /*End of Conversion handling*/
    if (JPEG_GET_FLAG(Jpegx, JPEG_SR_EOCF) != 0UL) {
        Jpegx->Context |= JPEG_CONTEXT_ENDING_DMA;
        /*Stop Encoding/Decoding*/
        jpeg_stop(Jpegx);

        JPEG_DISABLE_IT(Jpegx, JPEG_INTERRUPT_MASK);

        /* Clear all flags */
        JPEG_CLEAR_FLAG(Jpegx, JPEG_FLAG_ALL);

        jpeg_dma_end_process(Jpegx);
    }
}

/**
 * @brief  Calculate the decoded image quality (from 1 to 100)
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return JPEG image quality from 1 to 100.
 */
static uint32_t jpeg_get_quality(jpeg_handle_t *Jpegx)
{
    uint32_t quality = 0;
    uint32_t quantRow, quantVal, scale, i, j;
    volatile uint32_t *tableAddress = Jpegx->Instance->QMEM0;

    i = 0;
    while (i < (JPEG_QUANT_TABLE_SIZE - 3UL)) {
        quantRow = *tableAddress;
        for (j = 0; j < 4UL; j++) {
            quantVal = (quantRow >> (8UL * j)) & 0xFFUL;
            if (quantVal == 1UL) {
                /* if Quantization value = 1 then quality is 100%*/
                quality += 100UL;
            } else {
                /* Note that the quantization coefficients must be specified in the table in zigzag order */
                scale = (quantVal * 100UL) / ((uint32_t) Jpegx->QuantTable0[s_jpeg_zigzag_order[i + j]]);

                if (scale <= 100UL) {
                    quality += (200UL - scale) / 2UL;
                } else {
                    quality += 5000UL / scale;
                }
            }
        }
        i += 4UL;
        tableAddress ++;
    }

    return (quality / 64UL);
}

/**
 * @brief  Configure the JPEG registers for RGB color space
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_set_color_rgb(jpeg_handle_t *Jpegx)
{
    uint32_t ySamplingR;
    uint32_t ySamplingG;
    uint32_t yblockNb;

    /*Set Number of color components to 3*/
    Jpegx->Instance->CFG1 &=  ~JPEG_CFG1_NF_MASK;
    Jpegx->Instance->CFG1 |=  JPEG_CFG1_NF(2);

    /* compute MCU block size and R, G ,B sampling factors*/
    if (Jpegx->Conf.ChromaSubsampling == JPEG_420_SUBSAMPLING) {
        ySamplingR  = JPEG_CFG4_HSF(2);   /* Hs = 2*/
        ySamplingG  = JPEG_CFG4_VSF(2);   /* Vs = 2*/

        yblockNb  = 0x30; /* 4 blocks of 8x8*/
    } else if (Jpegx->Conf.ChromaSubsampling == JPEG_422_SUBSAMPLING) {
        ySamplingR  = JPEG_CFG4_HSF(1);   /* Hs = 2*/
        ySamplingG  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0x10; /* 2 blocks of 8x8*/
    } else {/*JPEG_444_SUBSAMPLING and default*/
        ySamplingR  = JPEG_CFG4_HSF(1);   /* Hs = 1*/
        ySamplingG  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0; /* 1 block of 8x8*/
    }

    Jpegx->Instance->CFG1 &= ~(JPEG_CFG1_NF_MASK | JPEG_CFG1_NS_MASK);
    Jpegx->Instance->CFG1 |= (JPEG_CFG1_NF(2) | JPEG_CFG1_NS(2));

    /*Reset CFG4 register*/
    Jpegx->Instance->CFG4 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 0 */
    Jpegx->Instance->CFG4 |= (ySamplingR | ySamplingG | (yblockNb & JPEG_CFG4_NB_MASK));

    /*Reset CFG5 register*/
    Jpegx->Instance->CFG5 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 1 */
    Jpegx->Instance->CFG5 |= (JPEG_CFG5_HSF(1) | JPEG_CFG5_VSF(1) | JPEG_CFG5_QT(1) | JPEG_CFG5_HA | JPEG_CFG5_HD);

    /*Reset CFG6 register*/
    Jpegx->Instance->CFG6 =  0;
    /*Set Horizental and Vertical  sampling factor and number of blocks for component 2*/
    /* In YCBCR , by default, both chrominance components (component 1 and component 2) use the same Quantization table
       (table 1) */
    /* In YCBCR , both chrominance components (component 1 and component 2) use the same Huffman tables (table 1) */
    Jpegx->Instance->CFG6 |= (JPEG_CFG6_HSF(1) | JPEG_CFG6_VSF(1) | JPEG_CFG6_QT(1) | JPEG_CFG6_HA | JPEG_CFG6_HD);
}

/**
 * @brief  Configure the JPEG registers for GrayScale color space
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_set_color_grayscale(jpeg_handle_t *Jpegx)
{
    /*Set Number of color components to 1*/
    Jpegx->Instance->CFG1 &= ~(JPEG_CFG1_NF_MASK | JPEG_CFG1_NS_MASK);

    /*in GrayScale use 1 single Quantization table (Table 0)*/
    /*in GrayScale use only one couple of AC/DC huffman table (table 0)*/

    /*Reset CFG4 register*/
    Jpegx->Instance->CFG4 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 0 */
    Jpegx->Instance->CFG4 |=  JPEG_CFG4_HSF(1) | JPEG_CFG4_VSF(1);
}

/**
 * @brief  Configure the JPEG registers for YCbCr color space
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_set_color_ycbcr(jpeg_handle_t *Jpegx)
{
    uint32_t ySamplingH;
    uint32_t ySamplingV;
    uint32_t yblockNb;

    /*Set Number of color components to 3*/
    Jpegx->Instance->CFG1 &=  ~JPEG_CFG1_NF_MASK;
    Jpegx->Instance->CFG1 |=  JPEG_CFG1_NF(1);

    /* compute MCU block size and Y, Cb ,Cr sampling factors*/
    if (Jpegx->Conf.ChromaSubsampling == JPEG_420_SUBSAMPLING) {
        ySamplingH  = JPEG_CFG4_HSF(2);   /* Hs = 2*/
        ySamplingV  = JPEG_CFG4_VSF(2);   /* Vs = 2*/

        yblockNb  = 0x30; /* 4 blocks of 8x8*/
    } else if (Jpegx->Conf.ChromaSubsampling == JPEG_422_SUBSAMPLING) {
        ySamplingH  = JPEG_CFG4_HSF(2);   /* Hs = 2*/
        ySamplingV  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0x10; /* 2 blocks of 8x8*/
    } else {/*JPEG_444_SUBSAMPLING and default*/
        ySamplingH  = JPEG_CFG4_HSF(1);   /* Hs = 1*/
        ySamplingV  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0; /* 1 block of 8x8*/
    }

    Jpegx->Instance->CFG1 &= ~(JPEG_CFG1_NF_MASK | JPEG_CFG1_NS_MASK);
    Jpegx->Instance->CFG1 |= (JPEG_CFG1_NF(2) | JPEG_CFG1_NS(2));

    /*Reset CFG4 register*/
    Jpegx->Instance->CFG4 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 0 */
    Jpegx->Instance->CFG4 |= (ySamplingH | ySamplingV | (yblockNb & JPEG_CFG4_NB_MASK));

    /*Reset CFG5 register*/
    Jpegx->Instance->CFG5 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 1 */
    Jpegx->Instance->CFG5 |= (JPEG_CFG5_HSF(1) | JPEG_CFG5_VSF(1) | JPEG_CFG5_QT(1) | JPEG_CFG5_HA | JPEG_CFG5_HD);

    /*Reset CFG6 register*/
    Jpegx->Instance->CFG6 =  0;
    /*Set Horizental and Vertical  sampling factor and number of blocks for component 2*/
    /* In YCBCR , by default, both chrominance components (component 1 and component 2) use the same Quantization table
       (table 1) */
    /* In YCBCR , both chrominance components (component 1 and component 2) use the same Huffman tables (table 1) */
    Jpegx->Instance->CFG6 |= (JPEG_CFG6_HSF(1) | JPEG_CFG6_VSF(1) | JPEG_CFG6_QT(1) | JPEG_CFG6_HA | JPEG_CFG6_HD);
}

/**
 * @brief  Configure the JPEG registers for CMYK color space
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return None
 */
static void jpeg_set_color_cmyk(jpeg_handle_t *Jpegx)
{
    uint32_t ySamplingH;
    uint32_t ySamplingV;
    uint32_t yblockNb;

    /*Set Number of color components to 4*/
    Jpegx->Instance->CFG1 |= (JPEG_CFG1_NF_MASK | JPEG_CFG1_NS_MASK);

    /* compute MCU block size and Y, Cb ,Cr sampling factors*/
    if (Jpegx->Conf.ChromaSubsampling == JPEG_420_SUBSAMPLING) {
        ySamplingH  = JPEG_CFG4_HSF(2);   /* Hs = 2*/
        ySamplingV  = JPEG_CFG4_VSF(2);   /* Vs = 2*/

        yblockNb  = 0x30; /* 4 blocks of 8x8*/
    } else if (Jpegx->Conf.ChromaSubsampling == JPEG_422_SUBSAMPLING) {
        ySamplingH  = JPEG_CFG4_HSF(2);   /* Hs = 2*/
        ySamplingV  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0x10; /* 2 blocks of 8x8*/
    } else {/*JPEG_444_SUBSAMPLING and default*/
        ySamplingH  = JPEG_CFG4_HSF(1);   /* Hs = 1*/
        ySamplingV  = JPEG_CFG4_VSF(1);   /* Vs = 1*/

        yblockNb  = 0; /* 1 block of 8x8*/
    }

    /*Reset CFG4 register*/
    Jpegx->Instance->CFG4 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 0 */
    Jpegx->Instance->CFG4 |= (ySamplingH | ySamplingV | (yblockNb & JPEG_CFG4_NB_MASK));

    /*Reset CFG5 register*/
    Jpegx->Instance->CFG5 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 1 */
    Jpegx->Instance->CFG5 |= (JPEG_CFG5_HSF(1) | JPEG_CFG5_VSF(1));

    /*Reset CFG6 register*/
    Jpegx->Instance->CFG6 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 2 */
    Jpegx->Instance->CFG6 |= (JPEG_CFG6_HSF(1) | JPEG_CFG6_VSF(1));

    /*Reset CFG7 register*/
    Jpegx->Instance->CFG7 =  0;
    /* Set Horizental and Vertical sampling factor , number of blocks , Quantization table and Huffman AC/DC tables for
       component 3 */
    Jpegx->Instance->CFG7 |= (JPEG_CFG7_HSF(1) | JPEG_CFG7_VSF(1));
}

/**
 * @brief  Start JPEG encoding with DMA
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataInMCU pointer to the input (raw image) buffer
 * @param  InDataLength size in bytes of the input buffer
 * @param  pDataOut pointer to the jpeg output data buffer
 * @param  OutDataLength size in bytes of the output buffer
 * @return Err status
 */
ErrStatus jpeg_encode_dma(jpeg_handle_t *Jpegx, uint8_t *pDataInMCU, uint32_t InDataLength,
                         uint8_t *pDataOut, uint32_t OutDataLength)
{
    /* Check the parameters */

    /* Check In/out buffer allocation and size */
    if ((Jpegx == NULL) || (pDataInMCU == NULL) || (pDataOut == NULL)) {
        return ERROR;
    }

    if (Jpegx->State != JPEG_STATE_READY) {
        return ERROR;
    } else {
        if ((Jpegx->Context & JPEG_CONTEXT_CONF_ENCODING) == JPEG_CONTEXT_CONF_ENCODING) {
            /*Change JPEG state*/
            Jpegx->State = JPEG_STATE_BUSY_ENCODING;

            /*Set the Context to Encode with DMA*/
            Jpegx->Context &= ~(JPEG_CONTEXT_OPERATION_MASK | JPEG_CONTEXT_METHOD_MASK);
            Jpegx->Context |= (JPEG_CONTEXT_ENCODE | JPEG_CONTEXT_DMA);

            /*Store In/out buffers pointers and size*/
            Jpegx->pJpegInBuffPtr = pDataInMCU;
            Jpegx->pJpegOutBuffPtr = pDataOut;
            Jpegx->InDataLength = InDataLength;
            Jpegx->OutDataLength = OutDataLength;

            /*Reset In/out data counter */
            Jpegx->JpegInCount = 0;
            Jpegx->JpegOutCount = 0;

            /*Init decoding process*/
            jpeg_init_process(Jpegx);

            /* JPEG encoding process using DMA */
            if (jpeg_dma_start_process(Jpegx) != SUCCESS) {
                /* Update State */
                Jpegx->State = JPEG_STATE_ERROR;
                return ERROR;
            }
        } else {
            return ERROR;
        }
    }
    /* Return function status */
    return SUCCESS;
}

/**
 * @brief  Start JPEG decoding with DMA
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataIn pointer to the input JPEG data buffer
 * @param  InDataLength size in bytes of the input buffer
 * @param  pDataOutMCU pointer to the decoded output data buffer
 * @param  OutDataLength size in bytes of the output buffer
 * @return Err status
 */
ErrStatus  jpeg_decode_dma(jpeg_handle_t *Jpegx, uint8_t *pDataIn, uint32_t InDataLength,
                                       uint8_t *pDataOutMCU, uint32_t OutDataLength)
{
    /* Check In/out buffer allocation and size */
    if ((Jpegx == NULL) || (pDataIn == NULL) || (pDataOutMCU == NULL)) {
        return ERROR;
    }

    if (Jpegx->State == JPEG_STATE_READY) {
        /*Change JPEG state*/
        Jpegx->State = JPEG_STATE_BUSY_DECODING;

        /*Set the Context to Decode with DMA*/
        Jpegx->Context &= ~(JPEG_CONTEXT_OPERATION_MASK | JPEG_CONTEXT_METHOD_MASK);
        Jpegx->Context |= (JPEG_CONTEXT_DECODE | JPEG_CONTEXT_DMA);

        /*Store In/out buffers pointers and size*/
        Jpegx->pJpegInBuffPtr = pDataIn;
        Jpegx->pJpegOutBuffPtr = pDataOutMCU;
        Jpegx->InDataLength = InDataLength;
        Jpegx->OutDataLength = OutDataLength;

        /*Reset In/out data counter */
        Jpegx->JpegInCount = 0;
        Jpegx->JpegOutCount = 0;

        /*Init decoding process*/
        jpeg_init_process(Jpegx);

        /* JPEG decoding process using DMA */
        if (jpeg_dma_start_process(Jpegx) != SUCCESS) {
            /* Update State */
            Jpegx->State = JPEG_STATE_ERROR;
            return ERROR;
        }
    } else {
        return ERROR;
    }
    /* Return function status */
    return SUCCESS;
}

static void jpeg_start(jpeg_handle_t *Jpegx)
{
    Jpegx->Instance->CFG0 |= (JPEG_CFG0_START);
}

static void jpeg_stop(jpeg_handle_t *Jpegx)
{
    Jpegx->Instance->CFG0 &= (~JPEG_CFG0_START);
}

/* ---------------------------- call back function ---------------------------- */
/**
 * @brief  New input data chunk callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  NbDecodedData number of bytes consumed from the previous chunk
 */
__WEAK void jpeg_get_data_callback(jpeg_handle_t *Jpegx, uint32_t NbDecodedData)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Jpegx);
    UNUSED(NbDecodedData);

    /* NOTE : This function Should not be modified, when the callback is needed,
                the jpeg_get_data_callback could be implemented in the user file
    */
}

/**
 * @brief  Decoded/encoded data ready callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataOut pointer to the output data buffer
 * @param  OutDataLength number of bytes available in the output buffer
 */
__WEAK void jpeg_data_ready_callback(jpeg_handle_t *Jpegx, uint8_t *pDataOut, uint32_t OutDataLength)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Jpegx);
    UNUSED(pDataOut);
    UNUSED(OutDataLength);

    /* NOTE : This function Should not be modified, when the callback is needed,
                the jpeg_data_ready_callback could be implemented in the user file
    */
}

/**
 * @brief  Decoding complete callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
__WEAK void jpeg_decode_cplt_callback(jpeg_handle_t *Jpegx)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Jpegx);

    /* NOTE : This function Should not be modified, when the callback is needed,
              the jpeg_decode_cplt_callback could be implemented in the user file
    */
}

/**
 * @brief  Image information ready callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pInfo pointer to a jpeg_config_t structure that contains the decoded header information
 */
__WEAK void jpeg_info_ready_callback(jpeg_handle_t *Jpegx, jpeg_config_t *pInfo)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Jpegx);
    UNUSED(pInfo);

    /* NOTE : This function Should not be modified, when the callback is needed,
              the jpeg_info_ready_callback could be implemented in the user file
    */
}

/**
 * @brief  Encoding complete callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
__WEAK void jpeg_encode_cplt_callback(jpeg_handle_t *Jpegx)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Jpegx);

    /* NOTE : This function Should not be modified, when the callback is needed,
              the jpeg_encode_cplt_callback could be implemented in the user file
    */
}

/**
 * @brief  Set the JPEG encoding configuration
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pConf pointer to a jpeg_config_t structure that contains the encoding configuration
 * @return Err status
 */
ErrStatus jpeg_config_encoding(jpeg_handle_t *Jpegx, jpeg_config_t *pConf)
{
    uint32_t error;
    uint32_t numberMCU;
    uint32_t hfactor;
    uint32_t vfactor;
    uint32_t hMCU;
    uint32_t vMCU;

    /* Check the JPEG handle allocation */
    if ((Jpegx == NULL) || (pConf == NULL)) {
        return ERROR;
    } else {
        /* Check the parameters */

        if (Jpegx->State == JPEG_STATE_READY) {
            Jpegx->State = JPEG_STATE_BUSY;

            Jpegx->Conf.ColorSpace          =  pConf->ColorSpace;
            Jpegx->Conf.ChromaSubsampling   =  pConf->ChromaSubsampling;
            Jpegx->Conf.ImageHeight         =  pConf->ImageHeight;
            Jpegx->Conf.ImageWidth          =  pConf->ImageWidth;
            Jpegx->Conf.ImageQuality        =  pConf->ImageQuality;

            /* Reset the Color Space : by default only one quantization table is used*/
            Jpegx->Instance->CFG1 &= ~JPEG_CFG1_COLSPACE_MASK;

            /* Set Number of color components*/
            if (Jpegx->Conf.ColorSpace == JPEG_GRAYSCALE_COLORSPACE) {
                /*Gray Scale is only one component 8x8 blocks i.e 4:4:4*/
                Jpegx->Conf.ChromaSubsampling = JPEG_444_SUBSAMPLING;

                jpeg_set_color_grayscale(Jpegx);
                /* Set quantization table 0*/
                error = jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable0, (Jpegx->Instance->QMEM0));
            } else if (Jpegx->Conf.ColorSpace == JPEG_YCBCR_COLORSPACE) {
                /*
                Set the Color Space for YCbCr : 2 quantization tables are used
                one for Luminance(Y) and one for both Chrominances (Cb & Cr)
                */
                Jpegx->Instance->CFG1 |= JPEG_YCBCR_COLORSPACE;

                jpeg_set_color_ycbcr(Jpegx);

                /* Set quantization table 0*/
                error  = jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable0, (Jpegx->Instance->QMEM0));
                /*By default quantization table 0 for component 0 and quantization table 1 for both components 1 and 2*/
                error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable1, (Jpegx->Instance->QMEM1));

                if ((Jpegx->Context & JPEG_CONTEXT_CUSTOM_TABLES) != 0UL) {
                    /*Use user customized quantization tables , 1 table per component*/
                    /* use 3 quantization tables , one for each component*/
                    Jpegx->Instance->CFG1 &= (~JPEG_CFG1_COLSPACE_MASK);
                    Jpegx->Instance->CFG1 |= JPEG_YCBCR_COLORSPACE;

                    error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable2, (Jpegx->Instance->QMEM2));

                    /*Use Quantization 1 table for component 1*/
                    Jpegx->Instance->CFG5 &= (~JPEG_CFG6_QT_MASK);
                    Jpegx->Instance->CFG5 |=  JPEG_CFG5_QT(0);

                    /*Use Quantization 2 table for component 2*/
                    Jpegx->Instance->CFG6 &= (~JPEG_CFG6_QT_MASK);
                    Jpegx->Instance->CFG6 |=  JPEG_CFG6_QT(1);
                }
            } else if (Jpegx->Conf.ColorSpace == JPEG_RGB_COLORSPACE) {
                /*
                Set the Color Space for RGB : 3 quantization tables are used
                one for Luminance(Y) and one for both Chrominances (Cb & Cr)
                */
                Jpegx->Instance->CFG1 |= JPEG_RGB_COLORSPACE;

                jpeg_set_color_rgb(Jpegx);

                /* Set quantization table 0*/
                error  = jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable0, (Jpegx->Instance->QMEM0));
                /*By default quantization table 0 for component 0 and quantization table 1 for both components 1 and 2*/
                error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable1, (Jpegx->Instance->QMEM1));

                if ((Jpegx->Context & JPEG_CONTEXT_CUSTOM_TABLES) != 0UL) {
                    /*Use user customized quantization tables , 1 table per component*/
                    /* use 3 quantization tables , one for each component*/
                    Jpegx->Instance->CFG1 &= (~JPEG_CFG1_COLSPACE_MASK);
                    Jpegx->Instance->CFG1 |= JPEG_RGB_COLORSPACE;

                    error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable2, (Jpegx->Instance->QMEM2));

                    /*Use Quantization 1 table for component 1*/
                    Jpegx->Instance->CFG5 &= (~JPEG_CFG5_QT_MASK);
                    Jpegx->Instance->CFG5 |=  JPEG_CFG5_QT(0);

                    /*Use Quantization 2 table for component 2*/
                    Jpegx->Instance->CFG6 &= (~JPEG_CFG6_QT_MASK);
                    Jpegx->Instance->CFG6 |=  JPEG_CFG6_QT(1);
                }
            } else {/* ColorSpace == JPEG_CMYK_COLORSPACE */
                Jpegx->Instance->CFG1 |= JPEG_CMYK_COLORSPACE;
                jpeg_set_color_cmyk(Jpegx);

                /* Set quantization table 0*/
                error  = jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable0, (Jpegx->Instance->QMEM0));
                /*By default quantization table 0 for All components*/

                if ((Jpegx->Context & JPEG_CONTEXT_CUSTOM_TABLES) != 0UL) {
                    /*Use user customized quantization tables , 1 table per component*/
                    /* use 4 quantization tables , one for each component*/
                    Jpegx->Instance->CFG1 |= JPEG_CMYK_COLORSPACE;

                    error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable1, (Jpegx->Instance->QMEM1));
                    error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable2, (Jpegx->Instance->QMEM2));
                    error |= jpeg_set_quantization_mem(Jpegx, Jpegx->QuantTable3, (Jpegx->Instance->QMEM3));

                    /*Use Quantization 1 table for component 1*/
                    Jpegx->Instance->CFG5 |=  JPEG_CFG5_QT(0);

                    /*Use Quantization 2 table for component 2*/
                    Jpegx->Instance->CFG6 |=  JPEG_CFG6_QT(1);

                    /*Use Quantization 3 table for component 3*/
                    Jpegx->Instance->CFG7 |=  JPEG_CFG7_QT_MASK;
                }
            }

            if (error != 0UL) {
                Jpegx->ErrorCode = JPEG_ERROR_QUANT_TABLE;

                /* Set the JPEG State to ready */
                Jpegx->State = JPEG_STATE_READY;

                return  ERROR;
            }
            /* Set the image size*/
            /* set the number of lines*/
            MODIFY_REG(Jpegx->Instance->CFG1, JPEG_CFG1_YSIZE_MASK, ((Jpegx->Conf.ImageHeight & 0x0000FFFFUL) << 16));
            /* set the number of pixels per line*/
            MODIFY_REG(Jpegx->Instance->CFG3, JPEG_CFG3_XSIZE_MASK, ((Jpegx->Conf.ImageWidth & 0x0000FFFFUL) << 16));

            if (Jpegx->Conf.ChromaSubsampling == JPEG_420_SUBSAMPLING) {/* 4:2:0*/
                hfactor = 16;
                vfactor = 16;
            } else if (Jpegx->Conf.ChromaSubsampling == JPEG_422_SUBSAMPLING) {/* 4:2:2*/
                hfactor = 16;
                vfactor = 8;
            } else {/* Default is 8x8 MCU,  4:4:4*/
                hfactor = 8;
                vfactor = 8;
            }

            hMCU = (Jpegx->Conf.ImageWidth / hfactor);
            if ((Jpegx->Conf.ImageWidth % hfactor) != 0UL) {
                hMCU++; /*+1 for horizontal incomplete MCU */
            }

            vMCU = (Jpegx->Conf.ImageHeight / vfactor);
            if ((Jpegx->Conf.ImageHeight % vfactor) != 0UL) {
                vMCU++; /*+1 for vertical incomplete MCU */
            }

            numberMCU = (hMCU * vMCU) - 1UL; /* Bit Field JPEG_CFG2_NMCU shall be set to NB_MCU - 1*/
            /* Set the number of MCU*/
            Jpegx->Instance->CFG2 = (numberMCU & JPEG_CFG2_NMCU_MASK);

            Jpegx->Context |= JPEG_CONTEXT_CONF_ENCODING;

            /* Set the JPEG State to ready */
            Jpegx->State = JPEG_STATE_READY;

            /* Return function status */
            return SUCCESS;
        } else {
            /* Return function status */
            return ERROR;
        }
    }
}

/**
 * @brief  Start the JPEG DMA process (encoding/decoding)
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return JPEG_PROCESS_DONE if process ends else JPEG_PROCESS_ONGOING
 */
static ErrStatus jpeg_dma_start_process(jpeg_handle_t *Jpegx)
{
    Jpegx->Instance->IN_CFG_L = CAL_ADDR_LO(Jpegx->pJpegInBuffPtr);
    Jpegx->Instance->OUT_CFG_L = CAL_ADDR_LO(Jpegx->pJpegOutBuffPtr);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    Jpegx->Instance->IN_CFG_H = CAL_ADDR_HI(Jpegx->pJpegInBuffPtr);
    Jpegx->Instance->OUT_CFG_H = CAL_ADDR_HI(Jpegx->pJpegOutBuffPtr);
#endif
    /*Start Encoding/Decoding*/
    jpeg_start(Jpegx);

    return SUCCESS;
}

/**
 * @brief  JPEG interrupt request handler
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
void jpeg_irq_handler(jpeg_handle_t *Jpegx)
{
    switch (Jpegx->State) {
        case JPEG_STATE_BUSY_ENCODING:
        case JPEG_STATE_BUSY_DECODING:
            /* continue JPEG data encoding/Decoding*/
            /* JPEG data processing : In/Out FIFO transfer*/
            if ((Jpegx->Context & JPEG_CONTEXT_METHOD_MASK) == JPEG_CONTEXT_DMA) {
                (void) jpeg_process(Jpegx);
            } else {
                /* Nothing to do */
            }
        break;

        default:
            /* Nothing to do */
        break;
    }
}

/**
 * @brief  Finalize the current JPEG DMA process (encoding/decoding)
 * @param Jpegx pointer to a jpeg_handle_t structure that contains
 *         the configuration information for JPEG module
 * @return JPEG_PROCESS_DONE
 */
static void jpeg_dma_end_process(jpeg_handle_t *Jpegx)
{
    uint32_t tmpContext;

    /*Check if remaining data in the output FIFO*/
    if (JPEG_GET_FLAG(Jpegx, JPEG_SR_COF) == 0UL) {

        /* Stop Encoding/Decoding*/
        jpeg_stop(Jpegx);

        tmpContext = Jpegx->Context;
        /*Clear all context fileds execpt JPEG_CONTEXT_CONF_ENCODING and JPEG_CONTEXT_CUSTOM_TABLES*/
        Jpegx->Context &= (JPEG_CONTEXT_CONF_ENCODING | JPEG_CONTEXT_CUSTOM_TABLES);

        /* Change the JPEG state */
        Jpegx->State = JPEG_STATE_READY;

        /*Call End of Encoding/Decoding callback */
        if ((tmpContext & JPEG_CONTEXT_OPERATION_MASK) == JPEG_CONTEXT_DECODE) {
            jpeg_decode_cplt_callback(Jpegx);
        } else {/* JPEG_CONTEXT_ENCODE */
            jpeg_encode_cplt_callback(Jpegx);
        }
    } else {
        /* Nothing to do */
    }
}
