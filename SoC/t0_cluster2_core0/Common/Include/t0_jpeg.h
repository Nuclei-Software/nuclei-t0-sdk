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

#ifndef T0_JPEG_H
#define T0_JPEG_H
/*!
 * @file     t0_jpeg.h
 * @brief    This file contains all the functions prototypes for the JPEG firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0.h"
#ifndef UNUSED
#define UNUSED(x) ((void)(x))
#endif

#define WRITE_REG(REG, VAL)   ((REG) = (VAL))
#define READ_REG(REG)         ((REG))
#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))

#define JPEG_TIMEOUT_VALUE  ((uint32_t)1000)     /* 1s */
#define JPEG_AC_HUFF_TABLE_SIZE  ((uint32_t)162) /* Huffman AC table size : 162 codes*/
#define JPEG_DC_HUFF_TABLE_SIZE  ((uint32_t)12)  /* Huffman AC table size : 12 codes*/

#define JPEG_FIFO_SIZE ((uint32_t)16U)             /* JPEG Input/Output HW FIFO size in words*/

#define JPEG_FIFO_TH_SIZE ((uint32_t)8U)              /* JPEG Input/Output HW FIFO Threshold in words*/

#define JPEG_CONTEXT_ENCODE          ((uint32_t)0x00000001) /* JPEG context : operation is encoding*/
#define JPEG_CONTEXT_DECODE          ((uint32_t)0x00000002) /* JPEG context : operation is decoding*/
#define JPEG_CONTEXT_OPERATION_MASK  ((uint32_t)0x00000003) /* JPEG context : operation Mask */

#define JPEG_CONTEXT_POLLING        ((uint32_t)0x00000004)  /* JPEG context : Transfer use Polling */
#define JPEG_CONTEXT_IT             ((uint32_t)0x00000008)  /* JPEG context : Transfer use Interrupt */
#define JPEG_CONTEXT_DMA            ((uint32_t)0x0000000C)  /* JPEG context : Transfer use DMA */
#define JPEG_CONTEXT_METHOD_MASK    ((uint32_t)0x0000000C)  /* JPEG context : Transfer Mask */

#define JPEG_CONTEXT_CONF_ENCODING  ((uint32_t)0x00000100)  /* JPEG context : encoding config done */

#define JPEG_CONTEXT_PAUSE_INPUT    ((uint32_t)0x00001000)  /* JPEG context : Pause Input */
#define JPEG_CONTEXT_PAUSE_OUTPUT   ((uint32_t)0x00002000)  /* JPEG context : Pause Output */

#define JPEG_CONTEXT_CUSTOM_TABLES  ((uint32_t)0x00004000)  /* JPEG context : Use custom quantization tables */

#define JPEG_CONTEXT_ENDING_DMA     ((uint32_t)0x00008000)  /* JPEG context : ending with DMA in progress */

#define JPEG_PROCESS_ONGOING        ((uint32_t)0x00000000)  /* Process is on going */
#define JPEG_PROCESS_DONE           ((uint32_t)0x00000001)  /* Process is done (ends) */

#define JPEG_INTERRUPT_MASK  ((uint32_t)0x00000020U) /* JPEG Interrupt Mask*/

#define JPEG_QUANT_TABLE_SIZE  ((uint32_t)64U) /*!< JPEG Quantization Table Size in bytes  */

#define JPEG_FLAG_ALL      ((uint32_t)0x00000060U)     /*!< JPEG Codec All previous flag*/

/* JPEG Color Space */
#define JPEG_GRAYSCALE_COLORSPACE     ((uint32_t)0x00000000U)
#define JPEG_YCBCR_COLORSPACE         JPEG_CFG1_COLSPACE(1)
#define JPEG_RGB_COLORSPACE           JPEG_CFG1_COLSPACE(2)
#define JPEG_CMYK_COLORSPACE          JPEG_CFG1_COLSPACE(3)

/* JPEG Chrominance Sampling */
#define JPEG_444_SUBSAMPLING     ((uint32_t)0x00000000U)   /*!< Chroma Subsampling 4:4:4 */
#define JPEG_420_SUBSAMPLING     ((uint32_t)0x00000001U)   /*!< Chroma Subsampling 4:2:0 */
#define JPEG_422_SUBSAMPLING     ((uint32_t)0x00000002U)   /*!< Chroma Subsampling 4:2:2 */

/* JPEG image quality range */
#define JPEG_IMAGE_QUALITY_MIN     ((uint32_t)1U)     /*!< Minimum JPEG quality */
#define JPEG_IMAGE_QUALITY_MAX     ((uint32_t)100U)   /*!< Maximum JPEG quality */

#define JPEG_PAUSE_RESUME_INPUT          ((uint32_t)0x00000001U)     /*!< Pause/Resume Input FIFO Xfer*/
#define JPEG_PAUSE_RESUME_OUTPUT         ((uint32_t)0x00000002U)     /*!< Pause/Resume Output FIFO Xfer*/
#define JPEG_PAUSE_RESUME_INPUT_OUTPUT   ((uint32_t)0x00000003U)     /*!< Pause/Resume Input and Output FIFO Xfer*/
#define JPEG_MAX_DELAY                 0xFFFFFFFFU

#define JPEG_ERROR_NONE         ((uint32_t)0x00000000U)    /*!< No error */
#define JPEG_ERROR_HUFF_TABLE   ((uint32_t)0x00000001U)    /*!< Huffman table programming error */
#define JPEG_ERROR_QUANT_TABLE  ((uint32_t)0x00000002U)    /*!< Quantization table programming error */
#define JPEG_ERROR_DMA          ((uint32_t)0x00000004U)    /*!< DMA transfer error */
#define JPEG_ERROR_TIMEOUT      ((uint32_t)0x00000008U)    /*!< Timeout error */

/* Private macros */
#define IS_JPEG_CHROMASUBSAMPLING(SUBSAMPLING) (((SUBSAMPLING) == JPEG_444_SUBSAMPLING) ||                                                 ((SUBSAMPLING) == JPEG_420_SUBSAMPLING) ||                                                 ((SUBSAMPLING) == JPEG_422_SUBSAMPLING))

#define IS_JPEG_IMAGE_QUALITY(NUMBER) (((NUMBER) >= JPEG_IMAGE_QUALITY_MIN) && ((NUMBER) <= JPEG_IMAGE_QUALITY_MAX))

#define IS_JPEG_COLORSPACE(COLORSPACE) (((COLORSPACE) == JPEG_GRAYSCALE_COLORSPACE) ||                                         ((COLORSPACE) == JPEG_YCBCR_COLORSPACE)     ||                                         ((COLORSPACE) == JPEG_CMYK_COLORSPACE)      ||                                         ((COLORSPACE) == JPEG_RGB_COLORSPACE))

#define IS_JPEG_PAUSE_RESUME_STATE(VALUE) (((VALUE) == JPEG_PAUSE_RESUME_INPUT) ||                                            ((VALUE) == JPEG_PAUSE_RESUME_OUTPUT)||                                            ((VALUE) == JPEG_PAUSE_RESUME_INPUT_OUTPUT))

/* JPEG state structure definition */
typedef enum
{
    JPEG_STATE_RESET              = 0x00U,  /*!< JPEG not yet initialized or disabled  */
    JPEG_STATE_READY              = 0x01U,  /*!< JPEG initialized and ready for use    */
    JPEG_STATE_BUSY               = 0x02U,  /*!< JPEG internal processing is ongoing   */
    JPEG_STATE_BUSY_ENCODING      = 0x03U,  /*!< JPEG encoding processing is ongoing   */
    JPEG_STATE_BUSY_DECODING      = 0x04U,  /*!< JPEG decoding processing is ongoing   */
    JPEG_STATE_TIMEOUT            = 0x05U,  /*!< JPEG timeout state                    */
    JPEG_STATE_ERROR              = 0x06U   /*!< JPEG error state                      */
} jpeg_state_t;

/**
 * @brief  JPEG encoding configuration Structure definition
 */
typedef struct
{
    uint32_t ColorSpace;               /*!< Image Color space : gray-scale, YCBCR, RGB or CMYK; This parameter can be a value of JPEG_ColorSpace */
    uint32_t ChromaSubsampling;        /*!< Chroma Subsampling in case of YCBCR or CMYK color space, 0-> 4:4:4 , 1-> 4:2:2, 2 -> 4:1:1, 3 -> 4:2:0
                                            This parameter can be a value of JPEG_ChromaSubsampling */
    uint32_t ImageHeight;              /*!< Image height : number of lines */
    uint32_t ImageWidth;               /*!< Image width : number of pixels per line */
    uint32_t ImageQuality;             /*!< Quality of the JPEG encoding : from 1 to 100 */
} jpeg_config_t;

/**
 * @brief  JPEG handle structure definition
 */
typedef struct
{
    JPEG_TypeDef *Instance;              /*!< JPEG peripheral register base address */
    jpeg_config_t Conf;                  /*!< Current JPEG encoding/decoding parameters */
    uint8_t *pJpegInBuffPtr;             /*!< Pointer to JPEG processing (encoding, decoding,...) input buffer */
    uint8_t *pJpegOutBuffPtr;            /*!< Pointer to JPEG processing (encoding, decoding,...) output buffer */
    volatile uint32_t JpegInCount;       /*!< Internal counter of input data */
    volatile uint32_t JpegOutCount;      /*!< Internal counter of output data */
    uint32_t InDataLength;               /*!< Input buffer length in bytes */
    uint32_t OutDataLength;              /*!< Output buffer length in bytes */
    uint8_t CustomQuanTable;             /*!< If set to 1, user customized quantization tables are used */
    uint8_t *QuantTable0;                /*!< Basic quantization table for component 0 */
    uint8_t *QuantTable1;                /*!< Basic quantization table for component 1 */
    uint8_t *QuantTable2;                /*!< Basic quantization table for component 2 */
    uint8_t *QuantTable3;                /*!< Basic quantization table for component 3 */
    volatile jpeg_state_t State;         /*!< JPEG peripheral state */
    volatile uint32_t ErrorCode;         /*!< JPEG error code */
    volatile uint32_t Context;           /*!< JPEG internal context */
} jpeg_handle_t;

/**
 * @brief  JPEG AC Huffman table structure definition, compliant with ISO/IEC 10918-1 Annex C
 */
typedef struct
{
    /* These two fields directly represent the contents of a JPEG DHT marker */
    uint8_t Bits[16];                    /*!< bits[k] = # of symbols with codes of length k bits, corresponds to BITS list in Annex C */
    uint8_t HuffVal[162];                /*!< The symbols, in order of incremented code length, corresponds to HUFFVAL list in Annex C */
} jpeg_ac_huff_table_t;

/**
 * @brief  JPEG DC Huffman table structure definition, compliant with ISO/IEC 10918-1 Annex C
 */
typedef struct
{
    /* These two fields directly represent the contents of a JPEG DHT marker */
    uint8_t Bits[16];                    /*!< bits[k] = # of symbols with codes of length k bits, corresponds to BITS list in Annex C */
    uint8_t HuffVal[12];                 /*!< The symbols, in order of incremented code length, corresponds to HUFFVAL list in Annex C */
} jpeg_dc_huff_table_t;

/**
 * @brief  JPEG AC Huffman code table structure definition
 */
typedef struct
{
    uint8_t CodeLength[JPEG_AC_HUFF_TABLE_SIZE];      /*!< Code length */
    uint32_t HuffmanCode[JPEG_AC_HUFF_TABLE_SIZE];    /*!< Huffman code */
} jpeg_ac_huff_code_table_t;

/**
 * @brief  JPEG DC Huffman code table structure definition
 */
typedef struct
{
    uint8_t CodeLength[JPEG_DC_HUFF_TABLE_SIZE];        /*!< Code length  */
    uint32_t HuffmanCode[JPEG_DC_HUFF_TABLE_SIZE];    /*!< HuffmanCode */
} jpeg_dc_huff_code_table_t;

#define JPEG_CFG0_OFFSET                                               0x0 /*!< N/A */
#define JPEG_CFG1_OFFSET                                               0x4 /*!< N/A */
#define JPEG_CFG2_OFFSET                                               0x8 /*!< N/A */
#define JPEG_CFG3_OFFSET                                               0xc /*!< N/A */
#define JPEG_CFG4_OFFSET                                               0x20 /*!< N/A */
#define JPEG_CFG5_OFFSET                                               0x24 /*!< N/A */
#define JPEG_CFG6_OFFSET                                               0x28 /*!< N/A */
#define JPEG_CFG7_OFFSET                                               0x2c /*!< N/A */
#define JPEG_CR_OFFSET                                                 0x30 /*!< N/A */
#define JPEG_SR_OFFSET                                                 0x34 /*!< N/A */
#define JPEG_CFR_OFFSET                                                0x38 /*!< N/A */
#define JPEG_QMEM_0_0_OFFSET                                           0x50 /*!< N/A */
#define JPEG_QMEM_0_1_OFFSET                                           0x54 /*!< N/A */
#define JPEG_QMEM_0_2_OFFSET                                           0x58 /*!< N/A */
#define JPEG_QMEM_0_3_OFFSET                                           0x5c /*!< N/A */
#define JPEG_QMEM_0_4_OFFSET                                           0x60 /*!< N/A */
#define JPEG_QMEM_0_5_OFFSET                                           0x64 /*!< N/A */
#define JPEG_QMEM_0_6_OFFSET                                           0x68 /*!< N/A */
#define JPEG_QMEM_0_7_OFFSET                                           0x6c /*!< N/A */
#define JPEG_QMEM_0_8_OFFSET                                           0x70 /*!< N/A */
#define JPEG_QMEM_0_9_OFFSET                                           0x74 /*!< N/A */
#define JPEG_QMEM_0_10_OFFSET                                          0x78 /*!< N/A */
#define JPEG_QMEM_0_11_OFFSET                                          0x7c /*!< N/A */
#define JPEG_QMEM_0_12_OFFSET                                          0x80 /*!< N/A */
#define JPEG_QMEM_0_13_OFFSET                                          0x84 /*!< N/A */
#define JPEG_QMEM_0_14_OFFSET                                          0x88 /*!< N/A */
#define JPEG_QMEM_0_15_OFFSET                                          0x8c /*!< N/A */
#define JPEG_QMEM_1_0_OFFSET                                           0x90 /*!< N/A */
#define JPEG_QMEM_1_1_OFFSET                                           0x94 /*!< N/A */
#define JPEG_QMEM_1_2_OFFSET                                           0x98 /*!< N/A */
#define JPEG_QMEM_1_3_OFFSET                                           0x9c /*!< N/A */
#define JPEG_QMEM_1_4_OFFSET                                           0xa0 /*!< N/A */
#define JPEG_QMEM_1_5_OFFSET                                           0xa4 /*!< N/A */
#define JPEG_QMEM_1_6_OFFSET                                           0xa8 /*!< N/A */
#define JPEG_QMEM_1_7_OFFSET                                           0xac /*!< N/A */
#define JPEG_QMEM_1_8_OFFSET                                           0xb0 /*!< N/A */
#define JPEG_QMEM_1_9_OFFSET                                           0xb4 /*!< N/A */
#define JPEG_QMEM_1_10_OFFSET                                          0xb8 /*!< N/A */
#define JPEG_QMEM_1_11_OFFSET                                          0xbc /*!< N/A */
#define JPEG_QMEM_1_12_OFFSET                                          0xc0 /*!< N/A */
#define JPEG_QMEM_1_13_OFFSET                                          0xc4 /*!< N/A */
#define JPEG_QMEM_1_14_OFFSET                                          0xc8 /*!< N/A */
#define JPEG_QMEM_1_15_OFFSET                                          0xcc /*!< N/A */
#define JPEG_QMEM_2_0_OFFSET                                           0xd0 /*!< N/A */
#define JPEG_QMEM_2_1_OFFSET                                           0xd4 /*!< N/A */
#define JPEG_QMEM_2_2_OFFSET                                           0xd8 /*!< N/A */
#define JPEG_QMEM_2_3_OFFSET                                           0xdc /*!< N/A */
#define JPEG_QMEM_2_4_OFFSET                                           0xe0 /*!< N/A */
#define JPEG_QMEM_2_5_OFFSET                                           0xe4 /*!< N/A */
#define JPEG_QMEM_2_6_OFFSET                                           0xe8 /*!< N/A */
#define JPEG_QMEM_2_7_OFFSET                                           0xec /*!< N/A */
#define JPEG_QMEM_2_8_OFFSET                                           0xf0 /*!< N/A */
#define JPEG_QMEM_2_9_OFFSET                                           0xf4 /*!< N/A */
#define JPEG_QMEM_2_10_OFFSET                                          0xf8 /*!< N/A */
#define JPEG_QMEM_2_11_OFFSET                                          0xfc /*!< N/A */
#define JPEG_QMEM_2_12_OFFSET                                          0x100 /*!< N/A */
#define JPEG_QMEM_2_13_OFFSET                                          0x104 /*!< N/A */
#define JPEG_QMEM_2_14_OFFSET                                          0x108 /*!< N/A */
#define JPEG_QMEM_2_15_OFFSET                                          0x10c /*!< N/A */
#define JPEG_QMEM_3_0_OFFSET                                           0x110 /*!< N/A */
#define JPEG_QMEM_3_1_OFFSET                                           0x114 /*!< N/A */
#define JPEG_QMEM_3_2_OFFSET                                           0x118 /*!< N/A */
#define JPEG_QMEM_3_3_OFFSET                                           0x11c /*!< N/A */
#define JPEG_QMEM_3_4_OFFSET                                           0x120 /*!< N/A */
#define JPEG_QMEM_3_5_OFFSET                                           0x124 /*!< N/A */
#define JPEG_QMEM_3_6_OFFSET                                           0x128 /*!< N/A */
#define JPEG_QMEM_3_7_OFFSET                                           0x12c /*!< N/A */
#define JPEG_QMEM_3_8_OFFSET                                           0x130 /*!< N/A */
#define JPEG_QMEM_3_9_OFFSET                                           0x134 /*!< N/A */
#define JPEG_QMEM_3_10_OFFSET                                          0x138 /*!< N/A */
#define JPEG_QMEM_3_11_OFFSET                                          0x13c /*!< N/A */
#define JPEG_QMEM_3_12_OFFSET                                          0x140 /*!< N/A */
#define JPEG_QMEM_3_13_OFFSET                                          0x144 /*!< N/A */
#define JPEG_QMEM_3_14_OFFSET                                          0x148 /*!< N/A */
#define JPEG_QMEM_3_15_OFFSET                                          0x14c /*!< N/A */
#define JPEG_HUFFMIN0_OFFSET                                           0x150 /*!< N/A */
#define JPEG_HUFFMIN1_OFFSET                                           0x154 /*!< N/A */
#define JPEG_HUFFMIN2_OFFSET                                           0x158 /*!< N/A */
#define JPEG_HUFFMIN3_OFFSET                                           0x15c /*!< N/A */
#define JPEG_HUFFMIN4_OFFSET                                           0x160 /*!< N/A */
#define JPEG_HUFFMIN5_OFFSET                                           0x164 /*!< N/A */
#define JPEG_HUFFMIN6_OFFSET                                           0x168 /*!< N/A */
#define JPEG_HUFFMIN7_OFFSET                                           0x16c /*!< N/A */
#define JPEG_HUFFMIN8_OFFSET                                           0x170 /*!< N/A */
#define JPEG_HUFFMIN9_OFFSET                                           0x174 /*!< N/A */
#define JPEG_HUFFMIN10_OFFSET                                          0x178 /*!< N/A */
#define JPEG_HUFFMIN11_OFFSET                                          0x17c /*!< N/A */
#define JPEG_HUFFMIN12_OFFSET                                          0x180 /*!< N/A */
#define JPEG_HUFFMIN13_OFFSET                                          0x184 /*!< N/A */
#define JPEG_HUFFMIN14_OFFSET                                          0x188 /*!< N/A */
#define JPEG_HUFFMIN15_OFFSET                                          0x18c /*!< N/A */
#define JPEG_HUFFBASE0_OFFSET                                          0x190 /*!< N/A */
#define JPEG_HUFFBASE1_OFFSET                                          0x194 /*!< N/A */
#define JPEG_HUFFBASE2_OFFSET                                          0x198 /*!< N/A */
#define JPEG_HUFFBASE3_OFFSET                                          0x19c /*!< N/A */
#define JPEG_HUFFBASE4_OFFSET                                          0x1a0 /*!< N/A */
#define JPEG_HUFFBASE5_OFFSET                                          0x1a4 /*!< N/A */
#define JPEG_HUFFBASE6_OFFSET                                          0x1a8 /*!< N/A */
#define JPEG_HUFFBASE7_OFFSET                                          0x1ac /*!< N/A */
#define JPEG_HUFFBASE8_OFFSET                                          0x1b0 /*!< N/A */
#define JPEG_HUFFBASE9_OFFSET                                          0x1b4 /*!< N/A */
#define JPEG_HUFFBASE10_OFFSET                                         0x1b8 /*!< N/A */
#define JPEG_HUFFBASE11_OFFSET                                         0x1bc /*!< N/A */
#define JPEG_HUFFBASE12_OFFSET                                         0x1c0 /*!< N/A */
#define JPEG_HUFFBASE13_OFFSET                                         0x1c4 /*!< N/A */
#define JPEG_HUFFBASE14_OFFSET                                         0x1c8 /*!< N/A */
#define JPEG_HUFFBASE15_OFFSET                                         0x1cc /*!< N/A */
#define JPEG_HUFFBASE16_OFFSET                                         0x1d0 /*!< N/A */
#define JPEG_HUFFBASE17_OFFSET                                         0x1d4 /*!< N/A */
#define JPEG_HUFFBASE18_OFFSET                                         0x1d8 /*!< N/A */
#define JPEG_HUFFBASE19_OFFSET                                         0x1dc /*!< N/A */
#define JPEG_HUFFBASE20_OFFSET                                         0x1e0 /*!< N/A */
#define JPEG_HUFFBASE21_OFFSET                                         0x1e4 /*!< N/A */
#define JPEG_HUFFBASE22_OFFSET                                         0x1e8 /*!< N/A */
#define JPEG_HUFFBASE23_OFFSET                                         0x1ec /*!< N/A */
#define JPEG_HUFFBASE24_OFFSET                                         0x1f0 /*!< N/A */
#define JPEG_HUFFBASE25_OFFSET                                         0x1f4 /*!< N/A */
#define JPEG_HUFFBASE26_OFFSET                                         0x1f8 /*!< N/A */
#define JPEG_HUFFBASE27_OFFSET                                         0x1fc /*!< N/A */
#define JPEG_HUFFBASE28_OFFSET                                         0x200 /*!< N/A */
#define JPEG_HUFFBASE29_OFFSET                                         0x204 /*!< N/A */
#define JPEG_HUFFBASE30_OFFSET                                         0x208 /*!< N/A */
#define JPEG_HUFFBASE31_OFFSET                                         0x20c /*!< N/A */
#define JPEG_HUFFSYMB0_OFFSET                                          0x210 /*!< N/A */
#define JPEG_HUFFSYMB1_OFFSET                                          0x214 /*!< N/A */
#define JPEG_HUFFSYMB2_OFFSET                                          0x218 /*!< N/A */
#define JPEG_HUFFSYMB3_OFFSET                                          0x21c /*!< N/A */
#define JPEG_HUFFSYMB4_OFFSET                                          0x220 /*!< N/A */
#define JPEG_HUFFSYMB5_OFFSET                                          0x224 /*!< N/A */
#define JPEG_HUFFSYMB6_OFFSET                                          0x228 /*!< N/A */
#define JPEG_HUFFSYMB7_OFFSET                                          0x22c /*!< N/A */
#define JPEG_HUFFSYMB8_OFFSET                                          0x230 /*!< N/A */
#define JPEG_HUFFSYMB9_OFFSET                                          0x234 /*!< N/A */
#define JPEG_HUFFSYMB10_OFFSET                                         0x238 /*!< N/A */
#define JPEG_HUFFSYMB11_OFFSET                                         0x23c /*!< N/A */
#define JPEG_HUFFSYMB12_OFFSET                                         0x240 /*!< N/A */
#define JPEG_HUFFSYMB13_OFFSET                                         0x244 /*!< N/A */
#define JPEG_HUFFSYMB14_OFFSET                                         0x248 /*!< N/A */
#define JPEG_HUFFSYMB15_OFFSET                                         0x24c /*!< N/A */
#define JPEG_HUFFSYMB16_OFFSET                                         0x250 /*!< N/A */
#define JPEG_HUFFSYMB17_OFFSET                                         0x254 /*!< N/A */
#define JPEG_HUFFSYMB18_OFFSET                                         0x258 /*!< N/A */
#define JPEG_HUFFSYMB19_OFFSET                                         0x25c /*!< N/A */
#define JPEG_HUFFSYMB20_OFFSET                                         0x260 /*!< N/A */
#define JPEG_HUFFSYMB21_OFFSET                                         0x264 /*!< N/A */
#define JPEG_HUFFSYMB22_OFFSET                                         0x268 /*!< N/A */
#define JPEG_HUFFSYMB23_OFFSET                                         0x26c /*!< N/A */
#define JPEG_HUFFSYMB24_OFFSET                                         0x270 /*!< N/A */
#define JPEG_HUFFSYMB25_OFFSET                                         0x274 /*!< N/A */
#define JPEG_HUFFSYMB26_OFFSET                                         0x278 /*!< N/A */
#define JPEG_HUFFSYMB27_OFFSET                                         0x27c /*!< N/A */
#define JPEG_HUFFSYMB28_OFFSET                                         0x280 /*!< N/A */
#define JPEG_HUFFSYMB29_OFFSET                                         0x284 /*!< N/A */
#define JPEG_HUFFSYMB30_OFFSET                                         0x288 /*!< N/A */
#define JPEG_HUFFSYMB31_OFFSET                                         0x28c /*!< N/A */
#define JPEG_HUFFSYMB32_OFFSET                                         0x290 /*!< N/A */
#define JPEG_HUFFSYMB33_OFFSET                                         0x294 /*!< N/A */
#define JPEG_HUFFSYMB34_OFFSET                                         0x298 /*!< N/A */
#define JPEG_HUFFSYMB35_OFFSET                                         0x29c /*!< N/A */
#define JPEG_HUFFSYMB36_OFFSET                                         0x2a0 /*!< N/A */
#define JPEG_HUFFSYMB37_OFFSET                                         0x2a4 /*!< N/A */
#define JPEG_HUFFSYMB38_OFFSET                                         0x2a8 /*!< N/A */
#define JPEG_HUFFSYMB39_OFFSET                                         0x2ac /*!< N/A */
#define JPEG_HUFFSYMB40_OFFSET                                         0x2b0 /*!< N/A */
#define JPEG_HUFFSYMB41_OFFSET                                         0x2b4 /*!< N/A */
#define JPEG_HUFFSYMB42_OFFSET                                         0x2b8 /*!< N/A */
#define JPEG_HUFFSYMB43_OFFSET                                         0x2bc /*!< N/A */
#define JPEG_HUFFSYMB44_OFFSET                                         0x2c0 /*!< N/A */
#define JPEG_HUFFSYMB45_OFFSET                                         0x2c4 /*!< N/A */
#define JPEG_HUFFSYMB46_OFFSET                                         0x2c8 /*!< N/A */
#define JPEG_HUFFSYMB47_OFFSET                                         0x2cc /*!< N/A */
#define JPEG_HUFFSYMB48_OFFSET                                         0x2d0 /*!< N/A */
#define JPEG_HUFFSYMB49_OFFSET                                         0x2d4 /*!< N/A */
#define JPEG_HUFFSYMB50_OFFSET                                         0x2d8 /*!< N/A */
#define JPEG_HUFFSYMB51_OFFSET                                         0x2dc /*!< N/A */
#define JPEG_HUFFSYMB52_OFFSET                                         0x2e0 /*!< N/A */
#define JPEG_HUFFSYMB53_OFFSET                                         0x2e4 /*!< N/A */
#define JPEG_HUFFSYMB54_OFFSET                                         0x2e8 /*!< N/A */
#define JPEG_HUFFSYMB55_OFFSET                                         0x2ec /*!< N/A */
#define JPEG_HUFFSYMB56_OFFSET                                         0x2f0 /*!< N/A */
#define JPEG_HUFFSYMB57_OFFSET                                         0x2f4 /*!< N/A */
#define JPEG_HUFFSYMB58_OFFSET                                         0x2f8 /*!< N/A */
#define JPEG_HUFFSYMB59_OFFSET                                         0x2fc /*!< N/A */
#define JPEG_HUFFSYMB60_OFFSET                                         0x300 /*!< N/A */
#define JPEG_HUFFSYMB61_OFFSET                                         0x304 /*!< N/A */
#define JPEG_HUFFSYMB62_OFFSET                                         0x308 /*!< N/A */
#define JPEG_HUFFSYMB63_OFFSET                                         0x30c /*!< N/A */
#define JPEG_HUFFSYMB64_OFFSET                                         0x310 /*!< N/A */
#define JPEG_HUFFSYMB65_OFFSET                                         0x314 /*!< N/A */
#define JPEG_HUFFSYMB66_OFFSET                                         0x318 /*!< N/A */
#define JPEG_HUFFSYMB67_OFFSET                                         0x31c /*!< N/A */
#define JPEG_HUFFSYMB68_OFFSET                                         0x320 /*!< N/A */
#define JPEG_HUFFSYMB69_OFFSET                                         0x324 /*!< N/A */
#define JPEG_HUFFSYMB70_OFFSET                                         0x328 /*!< N/A */
#define JPEG_HUFFSYMB71_OFFSET                                         0x32c /*!< N/A */
#define JPEG_HUFFSYMB72_OFFSET                                         0x330 /*!< N/A */
#define JPEG_HUFFSYMB73_OFFSET                                         0x334 /*!< N/A */
#define JPEG_HUFFSYMB74_OFFSET                                         0x338 /*!< N/A */
#define JPEG_HUFFSYMB75_OFFSET                                         0x33c /*!< N/A */
#define JPEG_HUFFSYMB76_OFFSET                                         0x340 /*!< N/A */
#define JPEG_HUFFSYMB77_OFFSET                                         0x344 /*!< N/A */
#define JPEG_HUFFSYMB78_OFFSET                                         0x348 /*!< N/A */
#define JPEG_HUFFSYMB79_OFFSET                                         0x34c /*!< N/A */
#define JPEG_HUFFSYMB80_OFFSET                                         0x350 /*!< N/A */
#define JPEG_HUFFSYMB81_OFFSET                                         0x354 /*!< N/A */
#define JPEG_HUFFSYMB82_OFFSET                                         0x358 /*!< N/A */
#define JPEG_HUFFSYMB83_OFFSET                                         0x35c /*!< N/A */
#define JPEG_DHTMEM0_OFFSET                                            0x360 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM1_OFFSET                                            0x364 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM2_OFFSET                                            0x368 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM3_OFFSET                                            0x36c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM4_OFFSET                                            0x370 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM5_OFFSET                                            0x374 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM6_OFFSET                                            0x378 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM7_OFFSET                                            0x37c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM8_OFFSET                                            0x380 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM9_OFFSET                                            0x384 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM10_OFFSET                                           0x388 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM11_OFFSET                                           0x38c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM12_OFFSET                                           0x390 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM13_OFFSET                                           0x394 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM14_OFFSET                                           0x398 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM15_OFFSET                                           0x39c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM16_OFFSET                                           0x3a0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM17_OFFSET                                           0x3a4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM18_OFFSET                                           0x3a8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM19_OFFSET                                           0x3ac /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM20_OFFSET                                           0x3b0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM21_OFFSET                                           0x3b4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM22_OFFSET                                           0x3b8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM23_OFFSET                                           0x3bc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM24_OFFSET                                           0x3c0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM25_OFFSET                                           0x3c4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM26_OFFSET                                           0x3c8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM27_OFFSET                                           0x3cc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM28_OFFSET                                           0x3d0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM29_OFFSET                                           0x3d4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM30_OFFSET                                           0x3d8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM31_OFFSET                                           0x3dc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM32_OFFSET                                           0x3e0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM33_OFFSET                                           0x3e4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM34_OFFSET                                           0x3e8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM35_OFFSET                                           0x3ec /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM36_OFFSET                                           0x3f0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM37_OFFSET                                           0x3f4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM38_OFFSET                                           0x3f8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM39_OFFSET                                           0x3fc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM40_OFFSET                                           0x400 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM41_OFFSET                                           0x404 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM42_OFFSET                                           0x408 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM43_OFFSET                                           0x40c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM44_OFFSET                                           0x410 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM45_OFFSET                                           0x414 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM46_OFFSET                                           0x418 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM47_OFFSET                                           0x41c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM48_OFFSET                                           0x420 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM49_OFFSET                                           0x424 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM50_OFFSET                                           0x428 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM51_OFFSET                                           0x42c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM52_OFFSET                                           0x430 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM53_OFFSET                                           0x434 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM54_OFFSET                                           0x438 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM55_OFFSET                                           0x43c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM56_OFFSET                                           0x440 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM57_OFFSET                                           0x444 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM58_OFFSET                                           0x448 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM59_OFFSET                                           0x44c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM60_OFFSET                                           0x450 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM61_OFFSET                                           0x454 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM62_OFFSET                                           0x458 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM63_OFFSET                                           0x45c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM64_OFFSET                                           0x460 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM65_OFFSET                                           0x464 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM66_OFFSET                                           0x468 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM67_OFFSET                                           0x46c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM68_OFFSET                                           0x470 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM69_OFFSET                                           0x474 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM70_OFFSET                                           0x478 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM71_OFFSET                                           0x47c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM72_OFFSET                                           0x480 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM73_OFFSET                                           0x484 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM74_OFFSET                                           0x488 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM75_OFFSET                                           0x48c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM76_OFFSET                                           0x490 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM77_OFFSET                                           0x494 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM78_OFFSET                                           0x498 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM79_OFFSET                                           0x49c /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM80_OFFSET                                           0x4a0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM81_OFFSET                                           0x4a4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM82_OFFSET                                           0x4a8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM83_OFFSET                                           0x4ac /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM84_OFFSET                                           0x4b0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM85_OFFSET                                           0x4b4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM86_OFFSET                                           0x4b8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM87_OFFSET                                           0x4bc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM88_OFFSET                                           0x4c0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM89_OFFSET                                           0x4c4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM90_OFFSET                                           0x4c8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM91_OFFSET                                           0x4cc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM92_OFFSET                                           0x4d0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM93_OFFSET                                           0x4d4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM94_OFFSET                                           0x4d8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM95_OFFSET                                           0x4dc /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM96_OFFSET                                           0x4e0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM97_OFFSET                                           0x4e4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM98_OFFSET                                           0x4e8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM99_OFFSET                                           0x4ec /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM100_OFFSET                                          0x4f0 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM101_OFFSET                                          0x4f4 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_DHTMEM102_OFFSET                                          0x4f8 /*!< This memory stores the DHT marker segment for header generating when encoding process active */
#define JPEG_HUFFENC_AC_0_0_OFFSET                                     0x500 /*!< N/A */
#define JPEG_HUFFENC_AC_0_1_OFFSET                                     0x504 /*!< N/A */
#define JPEG_HUFFENC_AC_0_2_OFFSET                                     0x508 /*!< N/A */
#define JPEG_HUFFENC_AC_0_3_OFFSET                                     0x50c /*!< N/A */
#define JPEG_HUFFENC_AC_0_4_OFFSET                                     0x510 /*!< N/A */
#define JPEG_HUFFENC_AC_0_5_OFFSET                                     0x514 /*!< N/A */
#define JPEG_HUFFENC_AC_0_6_OFFSET                                     0x518 /*!< N/A */
#define JPEG_HUFFENC_AC_0_7_OFFSET                                     0x51c /*!< N/A */
#define JPEG_HUFFENC_AC_0_8_OFFSET                                     0x520 /*!< N/A */
#define JPEG_HUFFENC_AC_0_9_OFFSET                                     0x524 /*!< N/A */
#define JPEG_HUFFENC_AC_0_10_OFFSET                                    0x528 /*!< N/A */
#define JPEG_HUFFENC_AC_0_11_OFFSET                                    0x52c /*!< N/A */
#define JPEG_HUFFENC_AC_0_12_OFFSET                                    0x530 /*!< N/A */
#define JPEG_HUFFENC_AC_0_13_OFFSET                                    0x534 /*!< N/A */
#define JPEG_HUFFENC_AC_0_14_OFFSET                                    0x538 /*!< N/A */
#define JPEG_HUFFENC_AC_0_15_OFFSET                                    0x53c /*!< N/A */
#define JPEG_HUFFENC_AC_0_16_OFFSET                                    0x540 /*!< N/A */
#define JPEG_HUFFENC_AC_0_17_OFFSET                                    0x544 /*!< N/A */
#define JPEG_HUFFENC_AC_0_18_OFFSET                                    0x548 /*!< N/A */
#define JPEG_HUFFENC_AC_0_19_OFFSET                                    0x54c /*!< N/A */
#define JPEG_HUFFENC_AC_0_20_OFFSET                                    0x550 /*!< N/A */
#define JPEG_HUFFENC_AC_0_21_OFFSET                                    0x554 /*!< N/A */
#define JPEG_HUFFENC_AC_0_22_OFFSET                                    0x558 /*!< N/A */
#define JPEG_HUFFENC_AC_0_23_OFFSET                                    0x55c /*!< N/A */
#define JPEG_HUFFENC_AC_0_24_OFFSET                                    0x560 /*!< N/A */
#define JPEG_HUFFENC_AC_0_25_OFFSET                                    0x564 /*!< N/A */
#define JPEG_HUFFENC_AC_0_26_OFFSET                                    0x568 /*!< N/A */
#define JPEG_HUFFENC_AC_0_27_OFFSET                                    0x56c /*!< N/A */
#define JPEG_HUFFENC_AC_0_28_OFFSET                                    0x570 /*!< N/A */
#define JPEG_HUFFENC_AC_0_29_OFFSET                                    0x574 /*!< N/A */
#define JPEG_HUFFENC_AC_0_30_OFFSET                                    0x578 /*!< N/A */
#define JPEG_HUFFENC_AC_0_31_OFFSET                                    0x57c /*!< N/A */
#define JPEG_HUFFENC_AC_0_32_OFFSET                                    0x580 /*!< N/A */
#define JPEG_HUFFENC_AC_0_33_OFFSET                                    0x584 /*!< N/A */
#define JPEG_HUFFENC_AC_0_34_OFFSET                                    0x588 /*!< N/A */
#define JPEG_HUFFENC_AC_0_35_OFFSET                                    0x58c /*!< N/A */
#define JPEG_HUFFENC_AC_0_36_OFFSET                                    0x590 /*!< N/A */
#define JPEG_HUFFENC_AC_0_37_OFFSET                                    0x594 /*!< N/A */
#define JPEG_HUFFENC_AC_0_38_OFFSET                                    0x598 /*!< N/A */
#define JPEG_HUFFENC_AC_0_39_OFFSET                                    0x59c /*!< N/A */
#define JPEG_HUFFENC_AC_0_40_OFFSET                                    0x5a0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_41_OFFSET                                    0x5a4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_42_OFFSET                                    0x5a8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_43_OFFSET                                    0x5ac /*!< N/A */
#define JPEG_HUFFENC_AC_0_44_OFFSET                                    0x5b0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_45_OFFSET                                    0x5b4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_46_OFFSET                                    0x5b8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_47_OFFSET                                    0x5bc /*!< N/A */
#define JPEG_HUFFENC_AC_0_48_OFFSET                                    0x5c0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_49_OFFSET                                    0x5c4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_50_OFFSET                                    0x5c8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_51_OFFSET                                    0x5cc /*!< N/A */
#define JPEG_HUFFENC_AC_0_52_OFFSET                                    0x5d0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_53_OFFSET                                    0x5d4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_54_OFFSET                                    0x5d8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_55_OFFSET                                    0x5dc /*!< N/A */
#define JPEG_HUFFENC_AC_0_56_OFFSET                                    0x5e0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_57_OFFSET                                    0x5e4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_58_OFFSET                                    0x5e8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_59_OFFSET                                    0x5ec /*!< N/A */
#define JPEG_HUFFENC_AC_0_60_OFFSET                                    0x5f0 /*!< N/A */
#define JPEG_HUFFENC_AC_0_61_OFFSET                                    0x5f4 /*!< N/A */
#define JPEG_HUFFENC_AC_0_62_OFFSET                                    0x5f8 /*!< N/A */
#define JPEG_HUFFENC_AC_0_63_OFFSET                                    0x5fc /*!< N/A */
#define JPEG_HUFFENC_AC_0_64_OFFSET                                    0x600 /*!< N/A */
#define JPEG_HUFFENC_AC_0_65_OFFSET                                    0x604 /*!< N/A */
#define JPEG_HUFFENC_AC_0_66_OFFSET                                    0x608 /*!< N/A */
#define JPEG_HUFFENC_AC_0_67_OFFSET                                    0x60c /*!< N/A */
#define JPEG_HUFFENC_AC_0_68_OFFSET                                    0x610 /*!< N/A */
#define JPEG_HUFFENC_AC_0_69_OFFSET                                    0x614 /*!< N/A */
#define JPEG_HUFFENC_AC_0_70_OFFSET                                    0x618 /*!< N/A */
#define JPEG_HUFFENC_AC_0_71_OFFSET                                    0x61c /*!< N/A */
#define JPEG_HUFFENC_AC_0_72_OFFSET                                    0x620 /*!< N/A */
#define JPEG_HUFFENC_AC_0_73_OFFSET                                    0x624 /*!< N/A */
#define JPEG_HUFFENC_AC_0_74_OFFSET                                    0x628 /*!< N/A */
#define JPEG_HUFFENC_AC_0_75_OFFSET                                    0x62c /*!< N/A */
#define JPEG_HUFFENC_AC_0_76_OFFSET                                    0x630 /*!< N/A */
#define JPEG_HUFFENC_AC_0_77_OFFSET                                    0x634 /*!< N/A */
#define JPEG_HUFFENC_AC_0_78_OFFSET                                    0x638 /*!< N/A */
#define JPEG_HUFFENC_AC_0_79_OFFSET                                    0x63c /*!< N/A */
#define JPEG_HUFFENC_AC_0_80_OFFSET                                    0x640 /*!< N/A */
#define JPEG_HUFFENC_AC_0_81_OFFSET                                    0x644 /*!< N/A */
#define JPEG_HUFFENC_AC_0_82_OFFSET                                    0x648 /*!< N/A */
#define JPEG_HUFFENC_AC_0_83_OFFSET                                    0x64c /*!< N/A */
#define JPEG_HUFFENC_AC_0_84_OFFSET                                    0x650 /*!< N/A */
#define JPEG_HUFFENC_AC_0_85_OFFSET                                    0x654 /*!< N/A */
#define JPEG_HUFFENC_AC_0_86_OFFSET                                    0x658 /*!< N/A */
#define JPEG_HUFFENC_AC_0_87_OFFSET                                    0x65c /*!< N/A */
#define JPEG_HUFFENC_AC_1_0_OFFSET                                     0x660 /*!< N/A */
#define JPEG_HUFFENC_AC_1_1_OFFSET                                     0x664 /*!< N/A */
#define JPEG_HUFFENC_AC_1_2_OFFSET                                     0x668 /*!< N/A */
#define JPEG_HUFFENC_AC_1_3_OFFSET                                     0x66c /*!< N/A */
#define JPEG_HUFFENC_AC_1_4_OFFSET                                     0x670 /*!< N/A */
#define JPEG_HUFFENC_AC_1_5_OFFSET                                     0x674 /*!< N/A */
#define JPEG_HUFFENC_AC_1_6_OFFSET                                     0x678 /*!< N/A */
#define JPEG_HUFFENC_AC_1_7_OFFSET                                     0x67c /*!< N/A */
#define JPEG_HUFFENC_AC_1_8_OFFSET                                     0x680 /*!< N/A */
#define JPEG_HUFFENC_AC_1_9_OFFSET                                     0x684 /*!< N/A */
#define JPEG_HUFFENC_AC_1_10_OFFSET                                    0x688 /*!< N/A */
#define JPEG_HUFFENC_AC_1_11_OFFSET                                    0x68c /*!< N/A */
#define JPEG_HUFFENC_AC_1_12_OFFSET                                    0x690 /*!< N/A */
#define JPEG_HUFFENC_AC_1_13_OFFSET                                    0x694 /*!< N/A */
#define JPEG_HUFFENC_AC_1_14_OFFSET                                    0x698 /*!< N/A */
#define JPEG_HUFFENC_AC_1_15_OFFSET                                    0x69c /*!< N/A */
#define JPEG_HUFFENC_AC_1_16_OFFSET                                    0x6a0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_17_OFFSET                                    0x6a4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_18_OFFSET                                    0x6a8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_19_OFFSET                                    0x6ac /*!< N/A */
#define JPEG_HUFFENC_AC_1_20_OFFSET                                    0x6b0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_21_OFFSET                                    0x6b4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_22_OFFSET                                    0x6b8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_23_OFFSET                                    0x6bc /*!< N/A */
#define JPEG_HUFFENC_AC_1_24_OFFSET                                    0x6c0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_25_OFFSET                                    0x6c4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_26_OFFSET                                    0x6c8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_27_OFFSET                                    0x6cc /*!< N/A */
#define JPEG_HUFFENC_AC_1_28_OFFSET                                    0x6d0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_29_OFFSET                                    0x6d4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_30_OFFSET                                    0x6d8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_31_OFFSET                                    0x6dc /*!< N/A */
#define JPEG_HUFFENC_AC_1_32_OFFSET                                    0x6e0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_33_OFFSET                                    0x6e4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_34_OFFSET                                    0x6e8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_35_OFFSET                                    0x6ec /*!< N/A */
#define JPEG_HUFFENC_AC_1_36_OFFSET                                    0x6f0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_37_OFFSET                                    0x6f4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_38_OFFSET                                    0x6f8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_39_OFFSET                                    0x6fc /*!< N/A */
#define JPEG_HUFFENC_AC_1_40_OFFSET                                    0x700 /*!< N/A */
#define JPEG_HUFFENC_AC_1_41_OFFSET                                    0x704 /*!< N/A */
#define JPEG_HUFFENC_AC_1_42_OFFSET                                    0x708 /*!< N/A */
#define JPEG_HUFFENC_AC_1_43_OFFSET                                    0x70c /*!< N/A */
#define JPEG_HUFFENC_AC_1_44_OFFSET                                    0x710 /*!< N/A */
#define JPEG_HUFFENC_AC_1_45_OFFSET                                    0x714 /*!< N/A */
#define JPEG_HUFFENC_AC_1_46_OFFSET                                    0x718 /*!< N/A */
#define JPEG_HUFFENC_AC_1_47_OFFSET                                    0x71c /*!< N/A */
#define JPEG_HUFFENC_AC_1_48_OFFSET                                    0x720 /*!< N/A */
#define JPEG_HUFFENC_AC_1_49_OFFSET                                    0x724 /*!< N/A */
#define JPEG_HUFFENC_AC_1_50_OFFSET                                    0x728 /*!< N/A */
#define JPEG_HUFFENC_AC_1_51_OFFSET                                    0x72c /*!< N/A */
#define JPEG_HUFFENC_AC_1_52_OFFSET                                    0x730 /*!< N/A */
#define JPEG_HUFFENC_AC_1_53_OFFSET                                    0x734 /*!< N/A */
#define JPEG_HUFFENC_AC_1_54_OFFSET                                    0x738 /*!< N/A */
#define JPEG_HUFFENC_AC_1_55_OFFSET                                    0x73c /*!< N/A */
#define JPEG_HUFFENC_AC_1_56_OFFSET                                    0x740 /*!< N/A */
#define JPEG_HUFFENC_AC_1_57_OFFSET                                    0x744 /*!< N/A */
#define JPEG_HUFFENC_AC_1_58_OFFSET                                    0x748 /*!< N/A */
#define JPEG_HUFFENC_AC_1_59_OFFSET                                    0x74c /*!< N/A */
#define JPEG_HUFFENC_AC_1_60_OFFSET                                    0x750 /*!< N/A */
#define JPEG_HUFFENC_AC_1_61_OFFSET                                    0x754 /*!< N/A */
#define JPEG_HUFFENC_AC_1_62_OFFSET                                    0x758 /*!< N/A */
#define JPEG_HUFFENC_AC_1_63_OFFSET                                    0x75c /*!< N/A */
#define JPEG_HUFFENC_AC_1_64_OFFSET                                    0x760 /*!< N/A */
#define JPEG_HUFFENC_AC_1_65_OFFSET                                    0x764 /*!< N/A */
#define JPEG_HUFFENC_AC_1_66_OFFSET                                    0x768 /*!< N/A */
#define JPEG_HUFFENC_AC_1_67_OFFSET                                    0x76c /*!< N/A */
#define JPEG_HUFFENC_AC_1_68_OFFSET                                    0x770 /*!< N/A */
#define JPEG_HUFFENC_AC_1_69_OFFSET                                    0x774 /*!< N/A */
#define JPEG_HUFFENC_AC_1_70_OFFSET                                    0x778 /*!< N/A */
#define JPEG_HUFFENC_AC_1_71_OFFSET                                    0x77c /*!< N/A */
#define JPEG_HUFFENC_AC_1_72_OFFSET                                    0x780 /*!< N/A */
#define JPEG_HUFFENC_AC_1_73_OFFSET                                    0x784 /*!< N/A */
#define JPEG_HUFFENC_AC_1_74_OFFSET                                    0x788 /*!< N/A */
#define JPEG_HUFFENC_AC_1_75_OFFSET                                    0x78c /*!< N/A */
#define JPEG_HUFFENC_AC_1_76_OFFSET                                    0x790 /*!< N/A */
#define JPEG_HUFFENC_AC_1_77_OFFSET                                    0x794 /*!< N/A */
#define JPEG_HUFFENC_AC_1_78_OFFSET                                    0x798 /*!< N/A */
#define JPEG_HUFFENC_AC_1_79_OFFSET                                    0x79c /*!< N/A */
#define JPEG_HUFFENC_AC_1_80_OFFSET                                    0x7a0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_81_OFFSET                                    0x7a4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_82_OFFSET                                    0x7a8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_83_OFFSET                                    0x7ac /*!< N/A */
#define JPEG_HUFFENC_AC_1_84_OFFSET                                    0x7b0 /*!< N/A */
#define JPEG_HUFFENC_AC_1_85_OFFSET                                    0x7b4 /*!< N/A */
#define JPEG_HUFFENC_AC_1_86_OFFSET                                    0x7b8 /*!< N/A */
#define JPEG_HUFFENC_AC_1_87_OFFSET                                    0x7bc /*!< N/A */
#define JPEG_HUFFENC_DC_0_0_OFFSET                                     0x7c0 /*!< N/A */
#define JPEG_HUFFENC_DC_0_1_OFFSET                                     0x7c4 /*!< N/A */
#define JPEG_HUFFENC_DC_0_2_OFFSET                                     0x7c8 /*!< N/A */
#define JPEG_HUFFENC_DC_0_3_OFFSET                                     0x7cc /*!< N/A */
#define JPEG_HUFFENC_DC_0_4_OFFSET                                     0x7d0 /*!< N/A */
#define JPEG_HUFFENC_DC_0_5_OFFSET                                     0x7d4 /*!< N/A */
#define JPEG_HUFFENC_DC_0_6_OFFSET                                     0x7d8 /*!< N/A */
#define JPEG_HUFFENC_DC_0_7_OFFSET                                     0x7dc /*!< N/A */
#define JPEG_HUFFENC_DC_1_0_OFFSET                                     0x7e0 /*!< N/A */
#define JPEG_HUFFENC_DC_1_1_OFFSET                                     0x7e4 /*!< N/A */
#define JPEG_HUFFENC_DC_1_2_OFFSET                                     0x7e8 /*!< N/A */
#define JPEG_HUFFENC_DC_1_3_OFFSET                                     0x7ec /*!< N/A */
#define JPEG_HUFFENC_DC_1_4_OFFSET                                     0x7f0 /*!< N/A */
#define JPEG_HUFFENC_DC_1_5_OFFSET                                     0x7f4 /*!< N/A */
#define JPEG_HUFFENC_DC_1_6_OFFSET                                     0x7f8 /*!< N/A */
#define JPEG_HUFFENC_DC_1_7_OFFSET                                     0x7fc /*!< N/A */
#define JPEG_MODE_OFFSET                                               0xbe8 /*!< N/A */
#define JPEG_IN_CFG0_OFFSET                                            0xbec /*!< N/A */
#define JPEG_IN_CFG1_OFFSET                                            0xbf0 /*!< N/A */
#define JPEG_OUT_CFG0_OFFSET                                           0xc10 /*!< N/A */
#define JPEG_OUT_CFG1_OFFSET                                           0xc14 /*!< N/A */

 /* ===== JPEG CFG0 Register definition ===== */
#define JPEG_CFG0_START                        BIT(0)                                      /*!< start the jpeg module */
#define JPEG_CFG0_START_OFS                    0U                                          /*!< JPEG CFG0: START Bit Offset */
#define JPEG_CFG0_START_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG0: START Bit Value */

 /* ===== JPEG CFG1 Register definition ===== */
#define JPEG_CFG1_NF_MASK                      BITS(0,1)                                   /*!< JPEG CFG1: NF Bit Mask */
#define JPEG_CFG1_NF_OFS                       0U                                          /*!< JPEG CFG1: NF Bit Offset */
#define JPEG_CFG1_NF(regval)                   (BITS(0,1) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG1: NF Bit Value */
#define JPEG_CFG1_DE                           BIT(3)                                      /*!< codec operation as encoder or decoder 1’b0: encode 1’b1: decode */
#define JPEG_CFG1_DE_OFS                       3U                                          /*!< JPEG CFG1: DE Bit Offset */
#define JPEG_CFG1_DE_VAL(regval)                   (BIT(3) & ((uint32_t)(regval) << 3))        /*!< JPEG CFG1: DE Bit Value */
#define JPEG_CFG1_COLSPACE_MASK                BITS(4,5)                                   /*!< JPEG CFG1: COLSPACE Bit Mask */
#define JPEG_CFG1_COLSPACE_OFS                 4U                                          /*!< JPEG CFG1: COLSPACE Bit Offset */
#define JPEG_CFG1_COLSPACE(regval)             (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< JPEG CFG1: COLSPACE Bit Value */
#define JPEG_CFG1_NS_MASK                      BITS(6,7)                                   /*!< JPEG CFG1: NS Bit Mask */
#define JPEG_CFG1_NS_OFS                       6U                                          /*!< JPEG CFG1: NS Bit Offset */
#define JPEG_CFG1_NS(regval)                   (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< JPEG CFG1: NS Bit Value */
#define JPEG_CFG1_HDR                          BIT(8)                                      /*!< header processing This bit enables the header processing (generation/parsing) 1’b0: disable 1’b1: enable */
#define JPEG_CFG1_HDR_OFS                      8U                                          /*!< JPEG CFG1: HDR Bit Offset */
#define JPEG_CFG1_HDR_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< JPEG CFG1: HDR Bit Value */
#define JPEG_CFG1_YSIZE_MASK                   BITS(16,31)                                   /*!< JPEG CFG1: YSIZE Bit Mask */
#define JPEG_CFG1_YSIZE_OFS                    16U                                          /*!< JPEG CFG1: YSIZE Bit Offset */
#define JPEG_CFG1_YSIZE(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< JPEG CFG1: YSIZE Bit Value */

 /* ===== JPEG CFG2 Register definition ===== */
#define JPEG_CFG2_NMCU_MASK                    BITS(0,25)                                   /*!< JPEG CFG2: NMCU Bit Mask */
#define JPEG_CFG2_NMCU_OFS                     0U                                          /*!< JPEG CFG2: NMCU Bit Offset */
#define JPEG_CFG2_NMCU(regval)                 (BITS(0,25) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG2: NMCU Bit Value */

 /* ===== JPEG CFG3 Register definition ===== */
#define JPEG_CFG3_XSIZE_MASK                   BITS(16,31)                                   /*!< JPEG CFG3: XSIZE Bit Mask */
#define JPEG_CFG3_XSIZE_OFS                    16U                                          /*!< JPEG CFG3: XSIZE Bit Offset */
#define JPEG_CFG3_XSIZE(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< JPEG CFG3: XSIZE Bit Value */

 /* ===== JPEG CFG4 Register definition ===== */
#define JPEG_CFG4_HD                           BIT(0)                                      /*!< huffman dc Selects the huffman table for encoding DC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG4_HD_OFS                       0U                                          /*!< JPEG CFG4: HD Bit Offset */
#define JPEG_CFG4_HD_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG4: HD Bit Value */
#define JPEG_CFG4_HA                           BIT(1)                                      /*!< huffman ac Selects the huffman table for encoding AC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG4_HA_OFS                       1U                                          /*!< JPEG CFG4: HA Bit Offset */
#define JPEG_CFG4_HA_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG CFG4: HA Bit Value */
#define JPEG_CFG4_QT_MASK                      BITS(2,3)                                   /*!< JPEG CFG4: QT Bit Mask */
#define JPEG_CFG4_QT_OFS                       2U                                          /*!< JPEG CFG4: QT Bit Offset */
#define JPEG_CFG4_QT(regval)                   (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< JPEG CFG4: QT Bit Value */
#define JPEG_CFG4_NB_MASK                      BITS(4,7)                                   /*!< JPEG CFG4: NB Bit Mask */
#define JPEG_CFG4_NB_OFS                       4U                                          /*!< JPEG CFG4: NB Bit Offset */
#define JPEG_CFG4_NB(regval)                   (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< JPEG CFG4: NB Bit Value */
#define JPEG_CFG4_VSF_MASK                     BITS(8,11)                                   /*!< JPEG CFG4: VSF Bit Mask */
#define JPEG_CFG4_VSF_OFS                      8U                                          /*!< JPEG CFG4: VSF Bit Offset */
#define JPEG_CFG4_VSF(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG CFG4: VSF Bit Value */
#define JPEG_CFG4_HSF_MASK                     BITS(12,15)                                   /*!< JPEG CFG4: HSF Bit Mask */
#define JPEG_CFG4_HSF_OFS                      12U                                          /*!< JPEG CFG4: HSF Bit Offset */
#define JPEG_CFG4_HSF(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< JPEG CFG4: HSF Bit Value */

 /* ===== JPEG CFG5 Register definition ===== */
#define JPEG_CFG5_HD                           BIT(0)                                      /*!< huffman dc Selects the huffman table for encoding DC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG5_HD_OFS                       0U                                          /*!< JPEG CFG5: HD Bit Offset */
#define JPEG_CFG5_HD_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG5: HD Bit Value */
#define JPEG_CFG5_HA                           BIT(1)                                      /*!< huffman ac Selects the huffman table for encoding AC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG5_HA_OFS                       1U                                          /*!< JPEG CFG5: HA Bit Offset */
#define JPEG_CFG5_HA_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG CFG5: HA Bit Value */
#define JPEG_CFG5_QT_MASK                      BITS(2,3)                                   /*!< JPEG CFG5: QT Bit Mask */
#define JPEG_CFG5_QT_OFS                       2U                                          /*!< JPEG CFG5: QT Bit Offset */
#define JPEG_CFG5_QT(regval)                   (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< JPEG CFG5: QT Bit Value */
#define JPEG_CFG5_NB_MASK                      BITS(4,7)                                   /*!< JPEG CFG5: NB Bit Mask */
#define JPEG_CFG5_NB_OFS                       4U                                          /*!< JPEG CFG5: NB Bit Offset */
#define JPEG_CFG5_NB(regval)                   (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< JPEG CFG5: NB Bit Value */
#define JPEG_CFG5_VSF_MASK                     BITS(8,11)                                   /*!< JPEG CFG5: VSF Bit Mask */
#define JPEG_CFG5_VSF_OFS                      8U                                          /*!< JPEG CFG5: VSF Bit Offset */
#define JPEG_CFG5_VSF(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG CFG5: VSF Bit Value */
#define JPEG_CFG5_HSF_MASK                     BITS(12,15)                                   /*!< JPEG CFG5: HSF Bit Mask */
#define JPEG_CFG5_HSF_OFS                      12U                                          /*!< JPEG CFG5: HSF Bit Offset */
#define JPEG_CFG5_HSF(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< JPEG CFG5: HSF Bit Value */

 /* ===== JPEG CFG6 Register definition ===== */
#define JPEG_CFG6_HD                           BIT(0)                                      /*!< huffman dc Selects the huffman table for encoding DC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG6_HD_OFS                       0U                                          /*!< JPEG CFG6: HD Bit Offset */
#define JPEG_CFG6_HD_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG6: HD Bit Value */
#define JPEG_CFG6_HA                           BIT(1)                                      /*!< huffman ac Selects the huffman table for encoding AC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG6_HA_OFS                       1U                                          /*!< JPEG CFG6: HA Bit Offset */
#define JPEG_CFG6_HA_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG CFG6: HA Bit Value */
#define JPEG_CFG6_QT_MASK                      BITS(2,3)                                   /*!< JPEG CFG6: QT Bit Mask */
#define JPEG_CFG6_QT_OFS                       2U                                          /*!< JPEG CFG6: QT Bit Offset */
#define JPEG_CFG6_QT(regval)                   (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< JPEG CFG6: QT Bit Value */
#define JPEG_CFG6_NB_MASK                      BITS(4,7)                                   /*!< JPEG CFG6: NB Bit Mask */
#define JPEG_CFG6_NB_OFS                       4U                                          /*!< JPEG CFG6: NB Bit Offset */
#define JPEG_CFG6_NB(regval)                   (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< JPEG CFG6: NB Bit Value */
#define JPEG_CFG6_VSF_MASK                     BITS(8,11)                                   /*!< JPEG CFG6: VSF Bit Mask */
#define JPEG_CFG6_VSF_OFS                      8U                                          /*!< JPEG CFG6: VSF Bit Offset */
#define JPEG_CFG6_VSF(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG CFG6: VSF Bit Value */
#define JPEG_CFG6_HSF_MASK                     BITS(12,15)                                   /*!< JPEG CFG6: HSF Bit Mask */
#define JPEG_CFG6_HSF_OFS                      12U                                          /*!< JPEG CFG6: HSF Bit Offset */
#define JPEG_CFG6_HSF(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< JPEG CFG6: HSF Bit Value */

 /* ===== JPEG CFG7 Register definition ===== */
#define JPEG_CFG7_HD                           BIT(0)                                      /*!< huffman dc Selects the huffman table for encoding DC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG7_HD_OFS                       0U                                          /*!< JPEG CFG7: HD Bit Offset */
#define JPEG_CFG7_HD_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CFG7: HD Bit Value */
#define JPEG_CFG7_HA                           BIT(1)                                      /*!< huffman ac Selects the huffman table for encoding AC coefficients 1’b0: not selected 1’b1: selected */
#define JPEG_CFG7_HA_OFS                       1U                                          /*!< JPEG CFG7: HA Bit Offset */
#define JPEG_CFG7_HA_VAL(regval)                   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG CFG7: HA Bit Value */
#define JPEG_CFG7_QT_MASK                      BITS(2,3)                                   /*!< JPEG CFG7: QT Bit Mask */
#define JPEG_CFG7_QT_OFS                       2U                                          /*!< JPEG CFG7: QT Bit Offset */
#define JPEG_CFG7_QT(regval)                   (BITS(2,3) & ((uint32_t)(regval) << 2))        /*!< JPEG CFG7: QT Bit Value */
#define JPEG_CFG7_NB_MASK                      BITS(4,7)                                   /*!< JPEG CFG7: NB Bit Mask */
#define JPEG_CFG7_NB_OFS                       4U                                          /*!< JPEG CFG7: NB Bit Offset */
#define JPEG_CFG7_NB(regval)                   (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< JPEG CFG7: NB Bit Value */
#define JPEG_CFG7_VSF_MASK                     BITS(8,11)                                   /*!< JPEG CFG7: VSF Bit Mask */
#define JPEG_CFG7_VSF_OFS                      8U                                          /*!< JPEG CFG7: VSF Bit Offset */
#define JPEG_CFG7_VSF(regval)                  (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG CFG7: VSF Bit Value */
#define JPEG_CFG7_HSF_MASK                     BITS(12,15)                                   /*!< JPEG CFG7: HSF Bit Mask */
#define JPEG_CFG7_HSF_OFS                      12U                                          /*!< JPEG CFG7: HSF Bit Offset */
#define JPEG_CFG7_HSF(regval)                  (BITS(12,15) & ((uint32_t)(regval) << 12))        /*!< JPEG CFG7: HSF Bit Value */

 /* ===== JPEG CR Register definition ===== */
#define JPEG_CR_BUS_WR_ERR_INTR_EN           BIT(0)                                      /*!< Interrupt Enable for ICB Bus Write Error */
#define JPEG_CR_BUS_WR_ERR_INTR_EN_OFS       0U                                          /*!< JPEG CR: BUS_WR_ERR_INTR_EN Bit Offset */
#define JPEG_CR_BUS_WR_ERR_INTR_EN_VAL(regval)   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG CR: BUS_WR_ERR_INTR_EN Bit Value */
#define JPEG_CR_BUS_RD_ERR_INTR_EN           BIT(1)                                      /*!< Interrupt Enable for ICB Bus Read Error */
#define JPEG_CR_BUS_RD_ERR_INTR_EN_OFS       1U                                          /*!< JPEG CR: BUS_RD_ERR_INTR_EN Bit Offset */
#define JPEG_CR_BUS_RD_ERR_INTR_EN_VAL(regval)   (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG CR: BUS_RD_ERR_INTR_EN Bit Value */
#define JPEG_CR_EOCIE                        BIT(5)                                      /*!< end of conversion interrupt enable This bit enables interrupt generation at the end of conversion. 1’b0: disabled 1’b1: enabled */
#define JPEG_CR_EOCIE_OFS                    5U                                          /*!< JPEG CR: EOCIE Bit Offset */
#define JPEG_CR_EOCIE_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< JPEG CR: EOCIE Bit Value */
#define JPEG_CR_HPDIE                        BIT(6)                                      /*!< header parsing done interrupt enable This bie enables interrupt generation upon the completion of the header parsing operation. 1’b0: disabled 1’b1: enabled */
#define JPEG_CR_HPDIE_OFS                    6U                                          /*!< JPEG CR: HPDIE Bit Offset */
#define JPEG_CR_HPDIE_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6))        /*!< JPEG CR: HPDIE Bit Value */

 /* ===== JPEG SR Register definition ===== */
#define JPEG_SR_BUS_WR_ERR_INTR              BIT(0)                                      /*!< Interrupt for ICB Bus Write Error */
#define JPEG_SR_BUS_WR_ERR_INTR_OFS          0U                                          /*!< JPEG SR: BUS_WR_ERR_INTR Bit Offset */
#define JPEG_SR_BUS_WR_ERR_INTR_VAL(regval)      (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG SR: BUS_WR_ERR_INTR Bit Value */
#define JPEG_SR_BUS_RD_ERR_INTR              BIT(1)                                      /*!< Interrupt for ICB Bus Read Error */
#define JPEG_SR_BUS_RD_ERR_INTR_OFS          1U                                          /*!< JPEG SR: BUS_RD_ERR_INTR Bit Offset */
#define JPEG_SR_BUS_RD_ERR_INTR_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< JPEG SR: BUS_RD_ERR_INTR Bit Value */
#define JPEG_SR_EOCF                         BIT(5)                                      /*!< end of conversion flag This bit flags the completion of encode/decode process and data transfer to the output FIFO. 1’b0: not completed 1’b1: completed */
#define JPEG_SR_HPDF                         BIT(6)                                      /*!< header parsing done flag In decode mode, this bit flags the completion of header parsing and updating internal registers. 1’b0: not completed 1’b1: completed */
#define JPEG_SR_COF                          BIT(7)                                      /*!< codec operation flag This bit flags encode/decode operation in progress. 1’b0: not in progress 1’b1: in progress */

 /* ===== JPEG CFR Register definition ===== */
#define JPEG_CFR_CEOCF                        BIT(5)                                      /*!< clear end of conversion flag Writing 1 clears the ECF bit of the JPEG_SR register. 1’b0: no effect 1’b1: clear */
#define JPEG_CFR_CEOCF_OFS                    5U                                          /*!< JPEG CFR: CEOCF Bit Offset */
#define JPEG_CFR_CEOCF_VAL(regval)                (BIT(5) & ((uint32_t)(regval) << 5))        /*!< JPEG CFR: CEOCF Bit Value */
#define JPEG_CFR_CHPDF                        BIT(6)                                      /*!< clear header parsing done flag Writing 1 clears the HPDF bit of the JPEG_SR register. 1’b0: no effect 1’b1: clear */
#define JPEG_CFR_CHPDF_OFS                    6U                                          /*!< JPEG CFR: CHPDF Bit Offset */
#define JPEG_CFR_CHPDF_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6))        /*!< JPEG CFR: CHPDF Bit Value */

 /* ===== JPEG QMEM_0_0 Register definition ===== */
#define JPEG_QMEM_0_0_QCOEF0_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 0 0: QCOEF0 Bit Mask */
#define JPEG_QMEM_0_0_QCOEF0_OFS                   0U                                          /*!< JPEG QMEM 0 0: QCOEF0 Bit Offset */
#define JPEG_QMEM_0_0_QCOEF0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 0: QCOEF0 Bit Value */
#define JPEG_QMEM_0_0_QCOEF1_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 0 0: QCOEF1 Bit Mask */
#define JPEG_QMEM_0_0_QCOEF1_OFS                   8U                                          /*!< JPEG QMEM 0 0: QCOEF1 Bit Offset */
#define JPEG_QMEM_0_0_QCOEF1(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 0: QCOEF1 Bit Value */
#define JPEG_QMEM_0_0_QCOEF2_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 0 0: QCOEF2 Bit Mask */
#define JPEG_QMEM_0_0_QCOEF2_OFS                   16U                                          /*!< JPEG QMEM 0 0: QCOEF2 Bit Offset */
#define JPEG_QMEM_0_0_QCOEF2(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 0: QCOEF2 Bit Value */
#define JPEG_QMEM_0_0_QCOEF3_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 0 0: QCOEF3 Bit Mask */
#define JPEG_QMEM_0_0_QCOEF3_OFS                   24U                                          /*!< JPEG QMEM 0 0: QCOEF3 Bit Offset */
#define JPEG_QMEM_0_0_QCOEF3(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 0: QCOEF3 Bit Value */

 /* ===== JPEG QMEM_0_1 Register definition ===== */
#define JPEG_QMEM_0_1_QCOEF4_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 0 1: QCOEF4 Bit Mask */
#define JPEG_QMEM_0_1_QCOEF4_OFS                   0U                                          /*!< JPEG QMEM 0 1: QCOEF4 Bit Offset */
#define JPEG_QMEM_0_1_QCOEF4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 1: QCOEF4 Bit Value */
#define JPEG_QMEM_0_1_QCOEF5_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 0 1: QCOEF5 Bit Mask */
#define JPEG_QMEM_0_1_QCOEF5_OFS                   8U                                          /*!< JPEG QMEM 0 1: QCOEF5 Bit Offset */
#define JPEG_QMEM_0_1_QCOEF5(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 1: QCOEF5 Bit Value */
#define JPEG_QMEM_0_1_QCOEF6_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 0 1: QCOEF6 Bit Mask */
#define JPEG_QMEM_0_1_QCOEF6_OFS                   16U                                          /*!< JPEG QMEM 0 1: QCOEF6 Bit Offset */
#define JPEG_QMEM_0_1_QCOEF6(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 1: QCOEF6 Bit Value */
#define JPEG_QMEM_0_1_QCOEF7_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 0 1: QCOEF7 Bit Mask */
#define JPEG_QMEM_0_1_QCOEF7_OFS                   24U                                          /*!< JPEG QMEM 0 1: QCOEF7 Bit Offset */
#define JPEG_QMEM_0_1_QCOEF7(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 1: QCOEF7 Bit Value */

 /* ===== JPEG QMEM_0_2 Register definition ===== */
#define JPEG_QMEM_0_2_QCOEF8_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 0 2: QCOEF8 Bit Mask */
#define JPEG_QMEM_0_2_QCOEF8_OFS                   0U                                          /*!< JPEG QMEM 0 2: QCOEF8 Bit Offset */
#define JPEG_QMEM_0_2_QCOEF8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 2: QCOEF8 Bit Value */
#define JPEG_QMEM_0_2_QCOEF9_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 0 2: QCOEF9 Bit Mask */
#define JPEG_QMEM_0_2_QCOEF9_OFS                   8U                                          /*!< JPEG QMEM 0 2: QCOEF9 Bit Offset */
#define JPEG_QMEM_0_2_QCOEF9(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 2: QCOEF9 Bit Value */
#define JPEG_QMEM_0_2_QCOEF10_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 2: QCOEF10 Bit Mask */
#define JPEG_QMEM_0_2_QCOEF10_OFS                  16U                                          /*!< JPEG QMEM 0 2: QCOEF10 Bit Offset */
#define JPEG_QMEM_0_2_QCOEF10(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 2: QCOEF10 Bit Value */
#define JPEG_QMEM_0_2_QCOEF11_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 2: QCOEF11 Bit Mask */
#define JPEG_QMEM_0_2_QCOEF11_OFS                  24U                                          /*!< JPEG QMEM 0 2: QCOEF11 Bit Offset */
#define JPEG_QMEM_0_2_QCOEF11(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 2: QCOEF11 Bit Value */

 /* ===== JPEG QMEM_0_3 Register definition ===== */
#define JPEG_QMEM_0_3_QCOEF12_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 3: QCOEF12 Bit Mask */
#define JPEG_QMEM_0_3_QCOEF12_OFS                  0U                                          /*!< JPEG QMEM 0 3: QCOEF12 Bit Offset */
#define JPEG_QMEM_0_3_QCOEF12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 3: QCOEF12 Bit Value */
#define JPEG_QMEM_0_3_QCOEF13_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 3: QCOEF13 Bit Mask */
#define JPEG_QMEM_0_3_QCOEF13_OFS                  8U                                          /*!< JPEG QMEM 0 3: QCOEF13 Bit Offset */
#define JPEG_QMEM_0_3_QCOEF13(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 3: QCOEF13 Bit Value */
#define JPEG_QMEM_0_3_QCOEF14_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 3: QCOEF14 Bit Mask */
#define JPEG_QMEM_0_3_QCOEF14_OFS                  16U                                          /*!< JPEG QMEM 0 3: QCOEF14 Bit Offset */
#define JPEG_QMEM_0_3_QCOEF14(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 3: QCOEF14 Bit Value */
#define JPEG_QMEM_0_3_QCOEF15_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 3: QCOEF15 Bit Mask */
#define JPEG_QMEM_0_3_QCOEF15_OFS                  24U                                          /*!< JPEG QMEM 0 3: QCOEF15 Bit Offset */
#define JPEG_QMEM_0_3_QCOEF15(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 3: QCOEF15 Bit Value */

 /* ===== JPEG QMEM_0_4 Register definition ===== */
#define JPEG_QMEM_0_4_QCOEF16_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 4: QCOEF16 Bit Mask */
#define JPEG_QMEM_0_4_QCOEF16_OFS                  0U                                          /*!< JPEG QMEM 0 4: QCOEF16 Bit Offset */
#define JPEG_QMEM_0_4_QCOEF16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 4: QCOEF16 Bit Value */
#define JPEG_QMEM_0_4_QCOEF17_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 4: QCOEF17 Bit Mask */
#define JPEG_QMEM_0_4_QCOEF17_OFS                  8U                                          /*!< JPEG QMEM 0 4: QCOEF17 Bit Offset */
#define JPEG_QMEM_0_4_QCOEF17(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 4: QCOEF17 Bit Value */
#define JPEG_QMEM_0_4_QCOEF18_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 4: QCOEF18 Bit Mask */
#define JPEG_QMEM_0_4_QCOEF18_OFS                  16U                                          /*!< JPEG QMEM 0 4: QCOEF18 Bit Offset */
#define JPEG_QMEM_0_4_QCOEF18(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 4: QCOEF18 Bit Value */
#define JPEG_QMEM_0_4_QCOEF19_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 4: QCOEF19 Bit Mask */
#define JPEG_QMEM_0_4_QCOEF19_OFS                  24U                                          /*!< JPEG QMEM 0 4: QCOEF19 Bit Offset */
#define JPEG_QMEM_0_4_QCOEF19(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 4: QCOEF19 Bit Value */

 /* ===== JPEG QMEM_0_5 Register definition ===== */
#define JPEG_QMEM_0_5_QCOEF20_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 5: QCOEF20 Bit Mask */
#define JPEG_QMEM_0_5_QCOEF20_OFS                  0U                                          /*!< JPEG QMEM 0 5: QCOEF20 Bit Offset */
#define JPEG_QMEM_0_5_QCOEF20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 5: QCOEF20 Bit Value */
#define JPEG_QMEM_0_5_QCOEF21_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 5: QCOEF21 Bit Mask */
#define JPEG_QMEM_0_5_QCOEF21_OFS                  8U                                          /*!< JPEG QMEM 0 5: QCOEF21 Bit Offset */
#define JPEG_QMEM_0_5_QCOEF21(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 5: QCOEF21 Bit Value */
#define JPEG_QMEM_0_5_QCOEF22_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 5: QCOEF22 Bit Mask */
#define JPEG_QMEM_0_5_QCOEF22_OFS                  16U                                          /*!< JPEG QMEM 0 5: QCOEF22 Bit Offset */
#define JPEG_QMEM_0_5_QCOEF22(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 5: QCOEF22 Bit Value */
#define JPEG_QMEM_0_5_QCOEF23_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 5: QCOEF23 Bit Mask */
#define JPEG_QMEM_0_5_QCOEF23_OFS                  24U                                          /*!< JPEG QMEM 0 5: QCOEF23 Bit Offset */
#define JPEG_QMEM_0_5_QCOEF23(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 5: QCOEF23 Bit Value */

 /* ===== JPEG QMEM_0_6 Register definition ===== */
#define JPEG_QMEM_0_6_QCOEF24_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 6: QCOEF24 Bit Mask */
#define JPEG_QMEM_0_6_QCOEF24_OFS                  0U                                          /*!< JPEG QMEM 0 6: QCOEF24 Bit Offset */
#define JPEG_QMEM_0_6_QCOEF24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 6: QCOEF24 Bit Value */
#define JPEG_QMEM_0_6_QCOEF25_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 6: QCOEF25 Bit Mask */
#define JPEG_QMEM_0_6_QCOEF25_OFS                  8U                                          /*!< JPEG QMEM 0 6: QCOEF25 Bit Offset */
#define JPEG_QMEM_0_6_QCOEF25(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 6: QCOEF25 Bit Value */
#define JPEG_QMEM_0_6_QCOEF26_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 6: QCOEF26 Bit Mask */
#define JPEG_QMEM_0_6_QCOEF26_OFS                  16U                                          /*!< JPEG QMEM 0 6: QCOEF26 Bit Offset */
#define JPEG_QMEM_0_6_QCOEF26(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 6: QCOEF26 Bit Value */
#define JPEG_QMEM_0_6_QCOEF27_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 6: QCOEF27 Bit Mask */
#define JPEG_QMEM_0_6_QCOEF27_OFS                  24U                                          /*!< JPEG QMEM 0 6: QCOEF27 Bit Offset */
#define JPEG_QMEM_0_6_QCOEF27(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 6: QCOEF27 Bit Value */

 /* ===== JPEG QMEM_0_7 Register definition ===== */
#define JPEG_QMEM_0_7_QCOEF28_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 7: QCOEF28 Bit Mask */
#define JPEG_QMEM_0_7_QCOEF28_OFS                  0U                                          /*!< JPEG QMEM 0 7: QCOEF28 Bit Offset */
#define JPEG_QMEM_0_7_QCOEF28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 7: QCOEF28 Bit Value */
#define JPEG_QMEM_0_7_QCOEF29_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 7: QCOEF29 Bit Mask */
#define JPEG_QMEM_0_7_QCOEF29_OFS                  8U                                          /*!< JPEG QMEM 0 7: QCOEF29 Bit Offset */
#define JPEG_QMEM_0_7_QCOEF29(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 7: QCOEF29 Bit Value */
#define JPEG_QMEM_0_7_QCOEF30_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 7: QCOEF30 Bit Mask */
#define JPEG_QMEM_0_7_QCOEF30_OFS                  16U                                          /*!< JPEG QMEM 0 7: QCOEF30 Bit Offset */
#define JPEG_QMEM_0_7_QCOEF30(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 7: QCOEF30 Bit Value */
#define JPEG_QMEM_0_7_QCOEF31_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 7: QCOEF31 Bit Mask */
#define JPEG_QMEM_0_7_QCOEF31_OFS                  24U                                          /*!< JPEG QMEM 0 7: QCOEF31 Bit Offset */
#define JPEG_QMEM_0_7_QCOEF31(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 7: QCOEF31 Bit Value */

 /* ===== JPEG QMEM_0_8 Register definition ===== */
#define JPEG_QMEM_0_8_QCOEF32_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 8: QCOEF32 Bit Mask */
#define JPEG_QMEM_0_8_QCOEF32_OFS                  0U                                          /*!< JPEG QMEM 0 8: QCOEF32 Bit Offset */
#define JPEG_QMEM_0_8_QCOEF32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 8: QCOEF32 Bit Value */
#define JPEG_QMEM_0_8_QCOEF33_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 8: QCOEF33 Bit Mask */
#define JPEG_QMEM_0_8_QCOEF33_OFS                  8U                                          /*!< JPEG QMEM 0 8: QCOEF33 Bit Offset */
#define JPEG_QMEM_0_8_QCOEF33(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 8: QCOEF33 Bit Value */
#define JPEG_QMEM_0_8_QCOEF34_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 8: QCOEF34 Bit Mask */
#define JPEG_QMEM_0_8_QCOEF34_OFS                  16U                                          /*!< JPEG QMEM 0 8: QCOEF34 Bit Offset */
#define JPEG_QMEM_0_8_QCOEF34(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 8: QCOEF34 Bit Value */
#define JPEG_QMEM_0_8_QCOEF35_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 8: QCOEF35 Bit Mask */
#define JPEG_QMEM_0_8_QCOEF35_OFS                  24U                                          /*!< JPEG QMEM 0 8: QCOEF35 Bit Offset */
#define JPEG_QMEM_0_8_QCOEF35(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 8: QCOEF35 Bit Value */

 /* ===== JPEG QMEM_0_9 Register definition ===== */
#define JPEG_QMEM_0_9_QCOEF36_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 9: QCOEF36 Bit Mask */
#define JPEG_QMEM_0_9_QCOEF36_OFS                  0U                                          /*!< JPEG QMEM 0 9: QCOEF36 Bit Offset */
#define JPEG_QMEM_0_9_QCOEF36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 9: QCOEF36 Bit Value */
#define JPEG_QMEM_0_9_QCOEF37_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 9: QCOEF37 Bit Mask */
#define JPEG_QMEM_0_9_QCOEF37_OFS                  8U                                          /*!< JPEG QMEM 0 9: QCOEF37 Bit Offset */
#define JPEG_QMEM_0_9_QCOEF37(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 9: QCOEF37 Bit Value */
#define JPEG_QMEM_0_9_QCOEF38_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 9: QCOEF38 Bit Mask */
#define JPEG_QMEM_0_9_QCOEF38_OFS                  16U                                          /*!< JPEG QMEM 0 9: QCOEF38 Bit Offset */
#define JPEG_QMEM_0_9_QCOEF38(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 9: QCOEF38 Bit Value */
#define JPEG_QMEM_0_9_QCOEF39_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 9: QCOEF39 Bit Mask */
#define JPEG_QMEM_0_9_QCOEF39_OFS                  24U                                          /*!< JPEG QMEM 0 9: QCOEF39 Bit Offset */
#define JPEG_QMEM_0_9_QCOEF39(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 9: QCOEF39 Bit Value */

 /* ===== JPEG QMEM_0_10 Register definition ===== */
#define JPEG_QMEM_0_10_QCOEF40_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 10: QCOEF40 Bit Mask */
#define JPEG_QMEM_0_10_QCOEF40_OFS                  0U                                          /*!< JPEG QMEM 0 10: QCOEF40 Bit Offset */
#define JPEG_QMEM_0_10_QCOEF40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 10: QCOEF40 Bit Value */
#define JPEG_QMEM_0_10_QCOEF41_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 10: QCOEF41 Bit Mask */
#define JPEG_QMEM_0_10_QCOEF41_OFS                  8U                                          /*!< JPEG QMEM 0 10: QCOEF41 Bit Offset */
#define JPEG_QMEM_0_10_QCOEF41(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 10: QCOEF41 Bit Value */
#define JPEG_QMEM_0_10_QCOEF42_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 10: QCOEF42 Bit Mask */
#define JPEG_QMEM_0_10_QCOEF42_OFS                  16U                                          /*!< JPEG QMEM 0 10: QCOEF42 Bit Offset */
#define JPEG_QMEM_0_10_QCOEF42(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 10: QCOEF42 Bit Value */
#define JPEG_QMEM_0_10_QCOEF43_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 10: QCOEF43 Bit Mask */
#define JPEG_QMEM_0_10_QCOEF43_OFS                  24U                                          /*!< JPEG QMEM 0 10: QCOEF43 Bit Offset */
#define JPEG_QMEM_0_10_QCOEF43(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 10: QCOEF43 Bit Value */

 /* ===== JPEG QMEM_0_11 Register definition ===== */
#define JPEG_QMEM_0_11_QCOEF44_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 11: QCOEF44 Bit Mask */
#define JPEG_QMEM_0_11_QCOEF44_OFS                  0U                                          /*!< JPEG QMEM 0 11: QCOEF44 Bit Offset */
#define JPEG_QMEM_0_11_QCOEF44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 11: QCOEF44 Bit Value */
#define JPEG_QMEM_0_11_QCOEF45_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 11: QCOEF45 Bit Mask */
#define JPEG_QMEM_0_11_QCOEF45_OFS                  8U                                          /*!< JPEG QMEM 0 11: QCOEF45 Bit Offset */
#define JPEG_QMEM_0_11_QCOEF45(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 11: QCOEF45 Bit Value */
#define JPEG_QMEM_0_11_QCOEF46_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 11: QCOEF46 Bit Mask */
#define JPEG_QMEM_0_11_QCOEF46_OFS                  16U                                          /*!< JPEG QMEM 0 11: QCOEF46 Bit Offset */
#define JPEG_QMEM_0_11_QCOEF46(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 11: QCOEF46 Bit Value */
#define JPEG_QMEM_0_11_QCOEF47_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 11: QCOEF47 Bit Mask */
#define JPEG_QMEM_0_11_QCOEF47_OFS                  24U                                          /*!< JPEG QMEM 0 11: QCOEF47 Bit Offset */
#define JPEG_QMEM_0_11_QCOEF47(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 11: QCOEF47 Bit Value */

 /* ===== JPEG QMEM_0_12 Register definition ===== */
#define JPEG_QMEM_0_12_QCOEF48_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 12: QCOEF48 Bit Mask */
#define JPEG_QMEM_0_12_QCOEF48_OFS                  0U                                          /*!< JPEG QMEM 0 12: QCOEF48 Bit Offset */
#define JPEG_QMEM_0_12_QCOEF48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 12: QCOEF48 Bit Value */
#define JPEG_QMEM_0_12_QCOEF49_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 12: QCOEF49 Bit Mask */
#define JPEG_QMEM_0_12_QCOEF49_OFS                  8U                                          /*!< JPEG QMEM 0 12: QCOEF49 Bit Offset */
#define JPEG_QMEM_0_12_QCOEF49(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 12: QCOEF49 Bit Value */
#define JPEG_QMEM_0_12_QCOEF50_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 12: QCOEF50 Bit Mask */
#define JPEG_QMEM_0_12_QCOEF50_OFS                  16U                                          /*!< JPEG QMEM 0 12: QCOEF50 Bit Offset */
#define JPEG_QMEM_0_12_QCOEF50(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 12: QCOEF50 Bit Value */
#define JPEG_QMEM_0_12_QCOEF51_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 12: QCOEF51 Bit Mask */
#define JPEG_QMEM_0_12_QCOEF51_OFS                  24U                                          /*!< JPEG QMEM 0 12: QCOEF51 Bit Offset */
#define JPEG_QMEM_0_12_QCOEF51(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 12: QCOEF51 Bit Value */

 /* ===== JPEG QMEM_0_13 Register definition ===== */
#define JPEG_QMEM_0_13_QCOEF52_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 13: QCOEF52 Bit Mask */
#define JPEG_QMEM_0_13_QCOEF52_OFS                  0U                                          /*!< JPEG QMEM 0 13: QCOEF52 Bit Offset */
#define JPEG_QMEM_0_13_QCOEF52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 13: QCOEF52 Bit Value */
#define JPEG_QMEM_0_13_QCOEF53_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 13: QCOEF53 Bit Mask */
#define JPEG_QMEM_0_13_QCOEF53_OFS                  8U                                          /*!< JPEG QMEM 0 13: QCOEF53 Bit Offset */
#define JPEG_QMEM_0_13_QCOEF53(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 13: QCOEF53 Bit Value */
#define JPEG_QMEM_0_13_QCOEF54_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 13: QCOEF54 Bit Mask */
#define JPEG_QMEM_0_13_QCOEF54_OFS                  16U                                          /*!< JPEG QMEM 0 13: QCOEF54 Bit Offset */
#define JPEG_QMEM_0_13_QCOEF54(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 13: QCOEF54 Bit Value */
#define JPEG_QMEM_0_13_QCOEF55_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 13: QCOEF55 Bit Mask */
#define JPEG_QMEM_0_13_QCOEF55_OFS                  24U                                          /*!< JPEG QMEM 0 13: QCOEF55 Bit Offset */
#define JPEG_QMEM_0_13_QCOEF55(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 13: QCOEF55 Bit Value */

 /* ===== JPEG QMEM_0_14 Register definition ===== */
#define JPEG_QMEM_0_14_QCOEF56_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 14: QCOEF56 Bit Mask */
#define JPEG_QMEM_0_14_QCOEF56_OFS                  0U                                          /*!< JPEG QMEM 0 14: QCOEF56 Bit Offset */
#define JPEG_QMEM_0_14_QCOEF56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 14: QCOEF56 Bit Value */
#define JPEG_QMEM_0_14_QCOEF57_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 14: QCOEF57 Bit Mask */
#define JPEG_QMEM_0_14_QCOEF57_OFS                  8U                                          /*!< JPEG QMEM 0 14: QCOEF57 Bit Offset */
#define JPEG_QMEM_0_14_QCOEF57(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 14: QCOEF57 Bit Value */
#define JPEG_QMEM_0_14_QCOEF58_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 14: QCOEF58 Bit Mask */
#define JPEG_QMEM_0_14_QCOEF58_OFS                  16U                                          /*!< JPEG QMEM 0 14: QCOEF58 Bit Offset */
#define JPEG_QMEM_0_14_QCOEF58(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 14: QCOEF58 Bit Value */
#define JPEG_QMEM_0_14_QCOEF59_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 14: QCOEF59 Bit Mask */
#define JPEG_QMEM_0_14_QCOEF59_OFS                  24U                                          /*!< JPEG QMEM 0 14: QCOEF59 Bit Offset */
#define JPEG_QMEM_0_14_QCOEF59(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 14: QCOEF59 Bit Value */

 /* ===== JPEG QMEM_0_15 Register definition ===== */
#define JPEG_QMEM_0_15_QCOEF60_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 0 15: QCOEF60 Bit Mask */
#define JPEG_QMEM_0_15_QCOEF60_OFS                  0U                                          /*!< JPEG QMEM 0 15: QCOEF60 Bit Offset */
#define JPEG_QMEM_0_15_QCOEF60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 0 15: QCOEF60 Bit Value */
#define JPEG_QMEM_0_15_QCOEF61_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 0 15: QCOEF61 Bit Mask */
#define JPEG_QMEM_0_15_QCOEF61_OFS                  8U                                          /*!< JPEG QMEM 0 15: QCOEF61 Bit Offset */
#define JPEG_QMEM_0_15_QCOEF61(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 0 15: QCOEF61 Bit Value */
#define JPEG_QMEM_0_15_QCOEF62_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 0 15: QCOEF62 Bit Mask */
#define JPEG_QMEM_0_15_QCOEF62_OFS                  16U                                          /*!< JPEG QMEM 0 15: QCOEF62 Bit Offset */
#define JPEG_QMEM_0_15_QCOEF62(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 0 15: QCOEF62 Bit Value */
#define JPEG_QMEM_0_15_QCOEF63_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 0 15: QCOEF63 Bit Mask */
#define JPEG_QMEM_0_15_QCOEF63_OFS                  24U                                          /*!< JPEG QMEM 0 15: QCOEF63 Bit Offset */
#define JPEG_QMEM_0_15_QCOEF63(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 0 15: QCOEF63 Bit Value */

 /* ===== JPEG QMEM_1_0 Register definition ===== */
#define JPEG_QMEM_1_0_QCOEF0_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 1 0: QCOEF0 Bit Mask */
#define JPEG_QMEM_1_0_QCOEF0_OFS                   0U                                          /*!< JPEG QMEM 1 0: QCOEF0 Bit Offset */
#define JPEG_QMEM_1_0_QCOEF0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 0: QCOEF0 Bit Value */
#define JPEG_QMEM_1_0_QCOEF1_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 1 0: QCOEF1 Bit Mask */
#define JPEG_QMEM_1_0_QCOEF1_OFS                   8U                                          /*!< JPEG QMEM 1 0: QCOEF1 Bit Offset */
#define JPEG_QMEM_1_0_QCOEF1(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 0: QCOEF1 Bit Value */
#define JPEG_QMEM_1_0_QCOEF2_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 1 0: QCOEF2 Bit Mask */
#define JPEG_QMEM_1_0_QCOEF2_OFS                   16U                                          /*!< JPEG QMEM 1 0: QCOEF2 Bit Offset */
#define JPEG_QMEM_1_0_QCOEF2(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 0: QCOEF2 Bit Value */
#define JPEG_QMEM_1_0_QCOEF3_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 1 0: QCOEF3 Bit Mask */
#define JPEG_QMEM_1_0_QCOEF3_OFS                   24U                                          /*!< JPEG QMEM 1 0: QCOEF3 Bit Offset */
#define JPEG_QMEM_1_0_QCOEF3(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 0: QCOEF3 Bit Value */

 /* ===== JPEG QMEM_1_1 Register definition ===== */
#define JPEG_QMEM_1_1_QCOEF4_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 1 1: QCOEF4 Bit Mask */
#define JPEG_QMEM_1_1_QCOEF4_OFS                   0U                                          /*!< JPEG QMEM 1 1: QCOEF4 Bit Offset */
#define JPEG_QMEM_1_1_QCOEF4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 1: QCOEF4 Bit Value */
#define JPEG_QMEM_1_1_QCOEF5_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 1 1: QCOEF5 Bit Mask */
#define JPEG_QMEM_1_1_QCOEF5_OFS                   8U                                          /*!< JPEG QMEM 1 1: QCOEF5 Bit Offset */
#define JPEG_QMEM_1_1_QCOEF5(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 1: QCOEF5 Bit Value */
#define JPEG_QMEM_1_1_QCOEF6_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 1 1: QCOEF6 Bit Mask */
#define JPEG_QMEM_1_1_QCOEF6_OFS                   16U                                          /*!< JPEG QMEM 1 1: QCOEF6 Bit Offset */
#define JPEG_QMEM_1_1_QCOEF6(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 1: QCOEF6 Bit Value */
#define JPEG_QMEM_1_1_QCOEF7_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 1 1: QCOEF7 Bit Mask */
#define JPEG_QMEM_1_1_QCOEF7_OFS                   24U                                          /*!< JPEG QMEM 1 1: QCOEF7 Bit Offset */
#define JPEG_QMEM_1_1_QCOEF7(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 1: QCOEF7 Bit Value */

 /* ===== JPEG QMEM_1_2 Register definition ===== */
#define JPEG_QMEM_1_2_QCOEF8_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 1 2: QCOEF8 Bit Mask */
#define JPEG_QMEM_1_2_QCOEF8_OFS                   0U                                          /*!< JPEG QMEM 1 2: QCOEF8 Bit Offset */
#define JPEG_QMEM_1_2_QCOEF8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 2: QCOEF8 Bit Value */
#define JPEG_QMEM_1_2_QCOEF9_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 1 2: QCOEF9 Bit Mask */
#define JPEG_QMEM_1_2_QCOEF9_OFS                   8U                                          /*!< JPEG QMEM 1 2: QCOEF9 Bit Offset */
#define JPEG_QMEM_1_2_QCOEF9(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 2: QCOEF9 Bit Value */
#define JPEG_QMEM_1_2_QCOEF10_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 2: QCOEF10 Bit Mask */
#define JPEG_QMEM_1_2_QCOEF10_OFS                  16U                                          /*!< JPEG QMEM 1 2: QCOEF10 Bit Offset */
#define JPEG_QMEM_1_2_QCOEF10(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 2: QCOEF10 Bit Value */
#define JPEG_QMEM_1_2_QCOEF11_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 2: QCOEF11 Bit Mask */
#define JPEG_QMEM_1_2_QCOEF11_OFS                  24U                                          /*!< JPEG QMEM 1 2: QCOEF11 Bit Offset */
#define JPEG_QMEM_1_2_QCOEF11(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 2: QCOEF11 Bit Value */

 /* ===== JPEG QMEM_1_3 Register definition ===== */
#define JPEG_QMEM_1_3_QCOEF12_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 3: QCOEF12 Bit Mask */
#define JPEG_QMEM_1_3_QCOEF12_OFS                  0U                                          /*!< JPEG QMEM 1 3: QCOEF12 Bit Offset */
#define JPEG_QMEM_1_3_QCOEF12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 3: QCOEF12 Bit Value */
#define JPEG_QMEM_1_3_QCOEF13_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 3: QCOEF13 Bit Mask */
#define JPEG_QMEM_1_3_QCOEF13_OFS                  8U                                          /*!< JPEG QMEM 1 3: QCOEF13 Bit Offset */
#define JPEG_QMEM_1_3_QCOEF13(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 3: QCOEF13 Bit Value */
#define JPEG_QMEM_1_3_QCOEF14_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 3: QCOEF14 Bit Mask */
#define JPEG_QMEM_1_3_QCOEF14_OFS                  16U                                          /*!< JPEG QMEM 1 3: QCOEF14 Bit Offset */
#define JPEG_QMEM_1_3_QCOEF14(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 3: QCOEF14 Bit Value */
#define JPEG_QMEM_1_3_QCOEF15_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 3: QCOEF15 Bit Mask */
#define JPEG_QMEM_1_3_QCOEF15_OFS                  24U                                          /*!< JPEG QMEM 1 3: QCOEF15 Bit Offset */
#define JPEG_QMEM_1_3_QCOEF15(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 3: QCOEF15 Bit Value */

 /* ===== JPEG QMEM_1_4 Register definition ===== */
#define JPEG_QMEM_1_4_QCOEF16_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 4: QCOEF16 Bit Mask */
#define JPEG_QMEM_1_4_QCOEF16_OFS                  0U                                          /*!< JPEG QMEM 1 4: QCOEF16 Bit Offset */
#define JPEG_QMEM_1_4_QCOEF16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 4: QCOEF16 Bit Value */
#define JPEG_QMEM_1_4_QCOEF17_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 4: QCOEF17 Bit Mask */
#define JPEG_QMEM_1_4_QCOEF17_OFS                  8U                                          /*!< JPEG QMEM 1 4: QCOEF17 Bit Offset */
#define JPEG_QMEM_1_4_QCOEF17(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 4: QCOEF17 Bit Value */
#define JPEG_QMEM_1_4_QCOEF18_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 4: QCOEF18 Bit Mask */
#define JPEG_QMEM_1_4_QCOEF18_OFS                  16U                                          /*!< JPEG QMEM 1 4: QCOEF18 Bit Offset */
#define JPEG_QMEM_1_4_QCOEF18(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 4: QCOEF18 Bit Value */
#define JPEG_QMEM_1_4_QCOEF19_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 4: QCOEF19 Bit Mask */
#define JPEG_QMEM_1_4_QCOEF19_OFS                  24U                                          /*!< JPEG QMEM 1 4: QCOEF19 Bit Offset */
#define JPEG_QMEM_1_4_QCOEF19(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 4: QCOEF19 Bit Value */

 /* ===== JPEG QMEM_1_5 Register definition ===== */
#define JPEG_QMEM_1_5_QCOEF20_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 5: QCOEF20 Bit Mask */
#define JPEG_QMEM_1_5_QCOEF20_OFS                  0U                                          /*!< JPEG QMEM 1 5: QCOEF20 Bit Offset */
#define JPEG_QMEM_1_5_QCOEF20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 5: QCOEF20 Bit Value */
#define JPEG_QMEM_1_5_QCOEF21_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 5: QCOEF21 Bit Mask */
#define JPEG_QMEM_1_5_QCOEF21_OFS                  8U                                          /*!< JPEG QMEM 1 5: QCOEF21 Bit Offset */
#define JPEG_QMEM_1_5_QCOEF21(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 5: QCOEF21 Bit Value */
#define JPEG_QMEM_1_5_QCOEF22_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 5: QCOEF22 Bit Mask */
#define JPEG_QMEM_1_5_QCOEF22_OFS                  16U                                          /*!< JPEG QMEM 1 5: QCOEF22 Bit Offset */
#define JPEG_QMEM_1_5_QCOEF22(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 5: QCOEF22 Bit Value */
#define JPEG_QMEM_1_5_QCOEF23_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 5: QCOEF23 Bit Mask */
#define JPEG_QMEM_1_5_QCOEF23_OFS                  24U                                          /*!< JPEG QMEM 1 5: QCOEF23 Bit Offset */
#define JPEG_QMEM_1_5_QCOEF23(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 5: QCOEF23 Bit Value */

 /* ===== JPEG QMEM_1_6 Register definition ===== */
#define JPEG_QMEM_1_6_QCOEF24_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 6: QCOEF24 Bit Mask */
#define JPEG_QMEM_1_6_QCOEF24_OFS                  0U                                          /*!< JPEG QMEM 1 6: QCOEF24 Bit Offset */
#define JPEG_QMEM_1_6_QCOEF24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 6: QCOEF24 Bit Value */
#define JPEG_QMEM_1_6_QCOEF25_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 6: QCOEF25 Bit Mask */
#define JPEG_QMEM_1_6_QCOEF25_OFS                  8U                                          /*!< JPEG QMEM 1 6: QCOEF25 Bit Offset */
#define JPEG_QMEM_1_6_QCOEF25(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 6: QCOEF25 Bit Value */
#define JPEG_QMEM_1_6_QCOEF26_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 6: QCOEF26 Bit Mask */
#define JPEG_QMEM_1_6_QCOEF26_OFS                  16U                                          /*!< JPEG QMEM 1 6: QCOEF26 Bit Offset */
#define JPEG_QMEM_1_6_QCOEF26(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 6: QCOEF26 Bit Value */
#define JPEG_QMEM_1_6_QCOEF27_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 6: QCOEF27 Bit Mask */
#define JPEG_QMEM_1_6_QCOEF27_OFS                  24U                                          /*!< JPEG QMEM 1 6: QCOEF27 Bit Offset */
#define JPEG_QMEM_1_6_QCOEF27(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 6: QCOEF27 Bit Value */

 /* ===== JPEG QMEM_1_7 Register definition ===== */
#define JPEG_QMEM_1_7_QCOEF28_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 7: QCOEF28 Bit Mask */
#define JPEG_QMEM_1_7_QCOEF28_OFS                  0U                                          /*!< JPEG QMEM 1 7: QCOEF28 Bit Offset */
#define JPEG_QMEM_1_7_QCOEF28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 7: QCOEF28 Bit Value */
#define JPEG_QMEM_1_7_QCOEF29_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 7: QCOEF29 Bit Mask */
#define JPEG_QMEM_1_7_QCOEF29_OFS                  8U                                          /*!< JPEG QMEM 1 7: QCOEF29 Bit Offset */
#define JPEG_QMEM_1_7_QCOEF29(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 7: QCOEF29 Bit Value */
#define JPEG_QMEM_1_7_QCOEF30_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 7: QCOEF30 Bit Mask */
#define JPEG_QMEM_1_7_QCOEF30_OFS                  16U                                          /*!< JPEG QMEM 1 7: QCOEF30 Bit Offset */
#define JPEG_QMEM_1_7_QCOEF30(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 7: QCOEF30 Bit Value */
#define JPEG_QMEM_1_7_QCOEF31_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 7: QCOEF31 Bit Mask */
#define JPEG_QMEM_1_7_QCOEF31_OFS                  24U                                          /*!< JPEG QMEM 1 7: QCOEF31 Bit Offset */
#define JPEG_QMEM_1_7_QCOEF31(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 7: QCOEF31 Bit Value */

 /* ===== JPEG QMEM_1_8 Register definition ===== */
#define JPEG_QMEM_1_8_QCOEF32_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 8: QCOEF32 Bit Mask */
#define JPEG_QMEM_1_8_QCOEF32_OFS                  0U                                          /*!< JPEG QMEM 1 8: QCOEF32 Bit Offset */
#define JPEG_QMEM_1_8_QCOEF32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 8: QCOEF32 Bit Value */
#define JPEG_QMEM_1_8_QCOEF33_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 8: QCOEF33 Bit Mask */
#define JPEG_QMEM_1_8_QCOEF33_OFS                  8U                                          /*!< JPEG QMEM 1 8: QCOEF33 Bit Offset */
#define JPEG_QMEM_1_8_QCOEF33(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 8: QCOEF33 Bit Value */
#define JPEG_QMEM_1_8_QCOEF34_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 8: QCOEF34 Bit Mask */
#define JPEG_QMEM_1_8_QCOEF34_OFS                  16U                                          /*!< JPEG QMEM 1 8: QCOEF34 Bit Offset */
#define JPEG_QMEM_1_8_QCOEF34(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 8: QCOEF34 Bit Value */
#define JPEG_QMEM_1_8_QCOEF35_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 8: QCOEF35 Bit Mask */
#define JPEG_QMEM_1_8_QCOEF35_OFS                  24U                                          /*!< JPEG QMEM 1 8: QCOEF35 Bit Offset */
#define JPEG_QMEM_1_8_QCOEF35(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 8: QCOEF35 Bit Value */

 /* ===== JPEG QMEM_1_9 Register definition ===== */
#define JPEG_QMEM_1_9_QCOEF36_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 9: QCOEF36 Bit Mask */
#define JPEG_QMEM_1_9_QCOEF36_OFS                  0U                                          /*!< JPEG QMEM 1 9: QCOEF36 Bit Offset */
#define JPEG_QMEM_1_9_QCOEF36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 9: QCOEF36 Bit Value */
#define JPEG_QMEM_1_9_QCOEF37_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 9: QCOEF37 Bit Mask */
#define JPEG_QMEM_1_9_QCOEF37_OFS                  8U                                          /*!< JPEG QMEM 1 9: QCOEF37 Bit Offset */
#define JPEG_QMEM_1_9_QCOEF37(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 9: QCOEF37 Bit Value */
#define JPEG_QMEM_1_9_QCOEF38_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 9: QCOEF38 Bit Mask */
#define JPEG_QMEM_1_9_QCOEF38_OFS                  16U                                          /*!< JPEG QMEM 1 9: QCOEF38 Bit Offset */
#define JPEG_QMEM_1_9_QCOEF38(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 9: QCOEF38 Bit Value */
#define JPEG_QMEM_1_9_QCOEF39_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 9: QCOEF39 Bit Mask */
#define JPEG_QMEM_1_9_QCOEF39_OFS                  24U                                          /*!< JPEG QMEM 1 9: QCOEF39 Bit Offset */
#define JPEG_QMEM_1_9_QCOEF39(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 9: QCOEF39 Bit Value */

 /* ===== JPEG QMEM_1_10 Register definition ===== */
#define JPEG_QMEM_1_10_QCOEF40_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 10: QCOEF40 Bit Mask */
#define JPEG_QMEM_1_10_QCOEF40_OFS                  0U                                          /*!< JPEG QMEM 1 10: QCOEF40 Bit Offset */
#define JPEG_QMEM_1_10_QCOEF40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 10: QCOEF40 Bit Value */
#define JPEG_QMEM_1_10_QCOEF41_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 10: QCOEF41 Bit Mask */
#define JPEG_QMEM_1_10_QCOEF41_OFS                  8U                                          /*!< JPEG QMEM 1 10: QCOEF41 Bit Offset */
#define JPEG_QMEM_1_10_QCOEF41(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 10: QCOEF41 Bit Value */
#define JPEG_QMEM_1_10_QCOEF42_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 10: QCOEF42 Bit Mask */
#define JPEG_QMEM_1_10_QCOEF42_OFS                  16U                                          /*!< JPEG QMEM 1 10: QCOEF42 Bit Offset */
#define JPEG_QMEM_1_10_QCOEF42(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 10: QCOEF42 Bit Value */
#define JPEG_QMEM_1_10_QCOEF43_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 10: QCOEF43 Bit Mask */
#define JPEG_QMEM_1_10_QCOEF43_OFS                  24U                                          /*!< JPEG QMEM 1 10: QCOEF43 Bit Offset */
#define JPEG_QMEM_1_10_QCOEF43(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 10: QCOEF43 Bit Value */

 /* ===== JPEG QMEM_1_11 Register definition ===== */
#define JPEG_QMEM_1_11_QCOEF44_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 11: QCOEF44 Bit Mask */
#define JPEG_QMEM_1_11_QCOEF44_OFS                  0U                                          /*!< JPEG QMEM 1 11: QCOEF44 Bit Offset */
#define JPEG_QMEM_1_11_QCOEF44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 11: QCOEF44 Bit Value */
#define JPEG_QMEM_1_11_QCOEF45_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 11: QCOEF45 Bit Mask */
#define JPEG_QMEM_1_11_QCOEF45_OFS                  8U                                          /*!< JPEG QMEM 1 11: QCOEF45 Bit Offset */
#define JPEG_QMEM_1_11_QCOEF45(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 11: QCOEF45 Bit Value */
#define JPEG_QMEM_1_11_QCOEF46_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 11: QCOEF46 Bit Mask */
#define JPEG_QMEM_1_11_QCOEF46_OFS                  16U                                          /*!< JPEG QMEM 1 11: QCOEF46 Bit Offset */
#define JPEG_QMEM_1_11_QCOEF46(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 11: QCOEF46 Bit Value */
#define JPEG_QMEM_1_11_QCOEF47_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 11: QCOEF47 Bit Mask */
#define JPEG_QMEM_1_11_QCOEF47_OFS                  24U                                          /*!< JPEG QMEM 1 11: QCOEF47 Bit Offset */
#define JPEG_QMEM_1_11_QCOEF47(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 11: QCOEF47 Bit Value */

 /* ===== JPEG QMEM_1_12 Register definition ===== */
#define JPEG_QMEM_1_12_QCOEF48_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 12: QCOEF48 Bit Mask */
#define JPEG_QMEM_1_12_QCOEF48_OFS                  0U                                          /*!< JPEG QMEM 1 12: QCOEF48 Bit Offset */
#define JPEG_QMEM_1_12_QCOEF48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 12: QCOEF48 Bit Value */
#define JPEG_QMEM_1_12_QCOEF49_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 12: QCOEF49 Bit Mask */
#define JPEG_QMEM_1_12_QCOEF49_OFS                  8U                                          /*!< JPEG QMEM 1 12: QCOEF49 Bit Offset */
#define JPEG_QMEM_1_12_QCOEF49(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 12: QCOEF49 Bit Value */
#define JPEG_QMEM_1_12_QCOEF50_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 12: QCOEF50 Bit Mask */
#define JPEG_QMEM_1_12_QCOEF50_OFS                  16U                                          /*!< JPEG QMEM 1 12: QCOEF50 Bit Offset */
#define JPEG_QMEM_1_12_QCOEF50(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 12: QCOEF50 Bit Value */
#define JPEG_QMEM_1_12_QCOEF51_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 12: QCOEF51 Bit Mask */
#define JPEG_QMEM_1_12_QCOEF51_OFS                  24U                                          /*!< JPEG QMEM 1 12: QCOEF51 Bit Offset */
#define JPEG_QMEM_1_12_QCOEF51(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 12: QCOEF51 Bit Value */

 /* ===== JPEG QMEM_1_13 Register definition ===== */
#define JPEG_QMEM_1_13_QCOEF52_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 13: QCOEF52 Bit Mask */
#define JPEG_QMEM_1_13_QCOEF52_OFS                  0U                                          /*!< JPEG QMEM 1 13: QCOEF52 Bit Offset */
#define JPEG_QMEM_1_13_QCOEF52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 13: QCOEF52 Bit Value */
#define JPEG_QMEM_1_13_QCOEF53_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 13: QCOEF53 Bit Mask */
#define JPEG_QMEM_1_13_QCOEF53_OFS                  8U                                          /*!< JPEG QMEM 1 13: QCOEF53 Bit Offset */
#define JPEG_QMEM_1_13_QCOEF53(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 13: QCOEF53 Bit Value */
#define JPEG_QMEM_1_13_QCOEF54_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 13: QCOEF54 Bit Mask */
#define JPEG_QMEM_1_13_QCOEF54_OFS                  16U                                          /*!< JPEG QMEM 1 13: QCOEF54 Bit Offset */
#define JPEG_QMEM_1_13_QCOEF54(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 13: QCOEF54 Bit Value */
#define JPEG_QMEM_1_13_QCOEF55_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 13: QCOEF55 Bit Mask */
#define JPEG_QMEM_1_13_QCOEF55_OFS                  24U                                          /*!< JPEG QMEM 1 13: QCOEF55 Bit Offset */
#define JPEG_QMEM_1_13_QCOEF55(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 13: QCOEF55 Bit Value */

 /* ===== JPEG QMEM_1_14 Register definition ===== */
#define JPEG_QMEM_1_14_QCOEF56_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 14: QCOEF56 Bit Mask */
#define JPEG_QMEM_1_14_QCOEF56_OFS                  0U                                          /*!< JPEG QMEM 1 14: QCOEF56 Bit Offset */
#define JPEG_QMEM_1_14_QCOEF56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 14: QCOEF56 Bit Value */
#define JPEG_QMEM_1_14_QCOEF57_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 14: QCOEF57 Bit Mask */
#define JPEG_QMEM_1_14_QCOEF57_OFS                  8U                                          /*!< JPEG QMEM 1 14: QCOEF57 Bit Offset */
#define JPEG_QMEM_1_14_QCOEF57(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 14: QCOEF57 Bit Value */
#define JPEG_QMEM_1_14_QCOEF58_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 14: QCOEF58 Bit Mask */
#define JPEG_QMEM_1_14_QCOEF58_OFS                  16U                                          /*!< JPEG QMEM 1 14: QCOEF58 Bit Offset */
#define JPEG_QMEM_1_14_QCOEF58(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 14: QCOEF58 Bit Value */
#define JPEG_QMEM_1_14_QCOEF59_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 14: QCOEF59 Bit Mask */
#define JPEG_QMEM_1_14_QCOEF59_OFS                  24U                                          /*!< JPEG QMEM 1 14: QCOEF59 Bit Offset */
#define JPEG_QMEM_1_14_QCOEF59(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 14: QCOEF59 Bit Value */

 /* ===== JPEG QMEM_1_15 Register definition ===== */
#define JPEG_QMEM_1_15_QCOEF60_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 1 15: QCOEF60 Bit Mask */
#define JPEG_QMEM_1_15_QCOEF60_OFS                  0U                                          /*!< JPEG QMEM 1 15: QCOEF60 Bit Offset */
#define JPEG_QMEM_1_15_QCOEF60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 1 15: QCOEF60 Bit Value */
#define JPEG_QMEM_1_15_QCOEF61_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 1 15: QCOEF61 Bit Mask */
#define JPEG_QMEM_1_15_QCOEF61_OFS                  8U                                          /*!< JPEG QMEM 1 15: QCOEF61 Bit Offset */
#define JPEG_QMEM_1_15_QCOEF61(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 1 15: QCOEF61 Bit Value */
#define JPEG_QMEM_1_15_QCOEF62_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 1 15: QCOEF62 Bit Mask */
#define JPEG_QMEM_1_15_QCOEF62_OFS                  16U                                          /*!< JPEG QMEM 1 15: QCOEF62 Bit Offset */
#define JPEG_QMEM_1_15_QCOEF62(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 1 15: QCOEF62 Bit Value */
#define JPEG_QMEM_1_15_QCOEF63_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 1 15: QCOEF63 Bit Mask */
#define JPEG_QMEM_1_15_QCOEF63_OFS                  24U                                          /*!< JPEG QMEM 1 15: QCOEF63 Bit Offset */
#define JPEG_QMEM_1_15_QCOEF63(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 1 15: QCOEF63 Bit Value */

 /* ===== JPEG QMEM_2_0 Register definition ===== */
#define JPEG_QMEM_2_0_QCOEF0_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 2 0: QCOEF0 Bit Mask */
#define JPEG_QMEM_2_0_QCOEF0_OFS                   0U                                          /*!< JPEG QMEM 2 0: QCOEF0 Bit Offset */
#define JPEG_QMEM_2_0_QCOEF0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 0: QCOEF0 Bit Value */
#define JPEG_QMEM_2_0_QCOEF1_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 2 0: QCOEF1 Bit Mask */
#define JPEG_QMEM_2_0_QCOEF1_OFS                   8U                                          /*!< JPEG QMEM 2 0: QCOEF1 Bit Offset */
#define JPEG_QMEM_2_0_QCOEF1(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 0: QCOEF1 Bit Value */
#define JPEG_QMEM_2_0_QCOEF2_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 2 0: QCOEF2 Bit Mask */
#define JPEG_QMEM_2_0_QCOEF2_OFS                   16U                                          /*!< JPEG QMEM 2 0: QCOEF2 Bit Offset */
#define JPEG_QMEM_2_0_QCOEF2(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 0: QCOEF2 Bit Value */
#define JPEG_QMEM_2_0_QCOEF3_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 2 0: QCOEF3 Bit Mask */
#define JPEG_QMEM_2_0_QCOEF3_OFS                   24U                                          /*!< JPEG QMEM 2 0: QCOEF3 Bit Offset */
#define JPEG_QMEM_2_0_QCOEF3(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 0: QCOEF3 Bit Value */

 /* ===== JPEG QMEM_2_1 Register definition ===== */
#define JPEG_QMEM_2_1_QCOEF4_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 2 1: QCOEF4 Bit Mask */
#define JPEG_QMEM_2_1_QCOEF4_OFS                   0U                                          /*!< JPEG QMEM 2 1: QCOEF4 Bit Offset */
#define JPEG_QMEM_2_1_QCOEF4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 1: QCOEF4 Bit Value */
#define JPEG_QMEM_2_1_QCOEF5_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 2 1: QCOEF5 Bit Mask */
#define JPEG_QMEM_2_1_QCOEF5_OFS                   8U                                          /*!< JPEG QMEM 2 1: QCOEF5 Bit Offset */
#define JPEG_QMEM_2_1_QCOEF5(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 1: QCOEF5 Bit Value */
#define JPEG_QMEM_2_1_QCOEF6_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 2 1: QCOEF6 Bit Mask */
#define JPEG_QMEM_2_1_QCOEF6_OFS                   16U                                          /*!< JPEG QMEM 2 1: QCOEF6 Bit Offset */
#define JPEG_QMEM_2_1_QCOEF6(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 1: QCOEF6 Bit Value */
#define JPEG_QMEM_2_1_QCOEF7_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 2 1: QCOEF7 Bit Mask */
#define JPEG_QMEM_2_1_QCOEF7_OFS                   24U                                          /*!< JPEG QMEM 2 1: QCOEF7 Bit Offset */
#define JPEG_QMEM_2_1_QCOEF7(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 1: QCOEF7 Bit Value */

 /* ===== JPEG QMEM_2_2 Register definition ===== */
#define JPEG_QMEM_2_2_QCOEF8_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 2 2: QCOEF8 Bit Mask */
#define JPEG_QMEM_2_2_QCOEF8_OFS                   0U                                          /*!< JPEG QMEM 2 2: QCOEF8 Bit Offset */
#define JPEG_QMEM_2_2_QCOEF8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 2: QCOEF8 Bit Value */
#define JPEG_QMEM_2_2_QCOEF9_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 2 2: QCOEF9 Bit Mask */
#define JPEG_QMEM_2_2_QCOEF9_OFS                   8U                                          /*!< JPEG QMEM 2 2: QCOEF9 Bit Offset */
#define JPEG_QMEM_2_2_QCOEF9(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 2: QCOEF9 Bit Value */
#define JPEG_QMEM_2_2_QCOEF10_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 2: QCOEF10 Bit Mask */
#define JPEG_QMEM_2_2_QCOEF10_OFS                  16U                                          /*!< JPEG QMEM 2 2: QCOEF10 Bit Offset */
#define JPEG_QMEM_2_2_QCOEF10(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 2: QCOEF10 Bit Value */
#define JPEG_QMEM_2_2_QCOEF11_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 2: QCOEF11 Bit Mask */
#define JPEG_QMEM_2_2_QCOEF11_OFS                  24U                                          /*!< JPEG QMEM 2 2: QCOEF11 Bit Offset */
#define JPEG_QMEM_2_2_QCOEF11(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 2: QCOEF11 Bit Value */

 /* ===== JPEG QMEM_2_3 Register definition ===== */
#define JPEG_QMEM_2_3_QCOEF12_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 3: QCOEF12 Bit Mask */
#define JPEG_QMEM_2_3_QCOEF12_OFS                  0U                                          /*!< JPEG QMEM 2 3: QCOEF12 Bit Offset */
#define JPEG_QMEM_2_3_QCOEF12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 3: QCOEF12 Bit Value */
#define JPEG_QMEM_2_3_QCOEF13_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 3: QCOEF13 Bit Mask */
#define JPEG_QMEM_2_3_QCOEF13_OFS                  8U                                          /*!< JPEG QMEM 2 3: QCOEF13 Bit Offset */
#define JPEG_QMEM_2_3_QCOEF13(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 3: QCOEF13 Bit Value */
#define JPEG_QMEM_2_3_QCOEF14_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 3: QCOEF14 Bit Mask */
#define JPEG_QMEM_2_3_QCOEF14_OFS                  16U                                          /*!< JPEG QMEM 2 3: QCOEF14 Bit Offset */
#define JPEG_QMEM_2_3_QCOEF14(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 3: QCOEF14 Bit Value */
#define JPEG_QMEM_2_3_QCOEF15_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 3: QCOEF15 Bit Mask */
#define JPEG_QMEM_2_3_QCOEF15_OFS                  24U                                          /*!< JPEG QMEM 2 3: QCOEF15 Bit Offset */
#define JPEG_QMEM_2_3_QCOEF15(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 3: QCOEF15 Bit Value */

 /* ===== JPEG QMEM_2_4 Register definition ===== */
#define JPEG_QMEM_2_4_QCOEF16_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 4: QCOEF16 Bit Mask */
#define JPEG_QMEM_2_4_QCOEF16_OFS                  0U                                          /*!< JPEG QMEM 2 4: QCOEF16 Bit Offset */
#define JPEG_QMEM_2_4_QCOEF16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 4: QCOEF16 Bit Value */
#define JPEG_QMEM_2_4_QCOEF17_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 4: QCOEF17 Bit Mask */
#define JPEG_QMEM_2_4_QCOEF17_OFS                  8U                                          /*!< JPEG QMEM 2 4: QCOEF17 Bit Offset */
#define JPEG_QMEM_2_4_QCOEF17(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 4: QCOEF17 Bit Value */
#define JPEG_QMEM_2_4_QCOEF18_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 4: QCOEF18 Bit Mask */
#define JPEG_QMEM_2_4_QCOEF18_OFS                  16U                                          /*!< JPEG QMEM 2 4: QCOEF18 Bit Offset */
#define JPEG_QMEM_2_4_QCOEF18(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 4: QCOEF18 Bit Value */
#define JPEG_QMEM_2_4_QCOEF19_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 4: QCOEF19 Bit Mask */
#define JPEG_QMEM_2_4_QCOEF19_OFS                  24U                                          /*!< JPEG QMEM 2 4: QCOEF19 Bit Offset */
#define JPEG_QMEM_2_4_QCOEF19(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 4: QCOEF19 Bit Value */

 /* ===== JPEG QMEM_2_5 Register definition ===== */
#define JPEG_QMEM_2_5_QCOEF20_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 5: QCOEF20 Bit Mask */
#define JPEG_QMEM_2_5_QCOEF20_OFS                  0U                                          /*!< JPEG QMEM 2 5: QCOEF20 Bit Offset */
#define JPEG_QMEM_2_5_QCOEF20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 5: QCOEF20 Bit Value */
#define JPEG_QMEM_2_5_QCOEF21_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 5: QCOEF21 Bit Mask */
#define JPEG_QMEM_2_5_QCOEF21_OFS                  8U                                          /*!< JPEG QMEM 2 5: QCOEF21 Bit Offset */
#define JPEG_QMEM_2_5_QCOEF21(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 5: QCOEF21 Bit Value */
#define JPEG_QMEM_2_5_QCOEF22_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 5: QCOEF22 Bit Mask */
#define JPEG_QMEM_2_5_QCOEF22_OFS                  16U                                          /*!< JPEG QMEM 2 5: QCOEF22 Bit Offset */
#define JPEG_QMEM_2_5_QCOEF22(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 5: QCOEF22 Bit Value */
#define JPEG_QMEM_2_5_QCOEF23_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 5: QCOEF23 Bit Mask */
#define JPEG_QMEM_2_5_QCOEF23_OFS                  24U                                          /*!< JPEG QMEM 2 5: QCOEF23 Bit Offset */
#define JPEG_QMEM_2_5_QCOEF23(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 5: QCOEF23 Bit Value */

 /* ===== JPEG QMEM_2_6 Register definition ===== */
#define JPEG_QMEM_2_6_QCOEF24_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 6: QCOEF24 Bit Mask */
#define JPEG_QMEM_2_6_QCOEF24_OFS                  0U                                          /*!< JPEG QMEM 2 6: QCOEF24 Bit Offset */
#define JPEG_QMEM_2_6_QCOEF24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 6: QCOEF24 Bit Value */
#define JPEG_QMEM_2_6_QCOEF25_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 6: QCOEF25 Bit Mask */
#define JPEG_QMEM_2_6_QCOEF25_OFS                  8U                                          /*!< JPEG QMEM 2 6: QCOEF25 Bit Offset */
#define JPEG_QMEM_2_6_QCOEF25(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 6: QCOEF25 Bit Value */
#define JPEG_QMEM_2_6_QCOEF26_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 6: QCOEF26 Bit Mask */
#define JPEG_QMEM_2_6_QCOEF26_OFS                  16U                                          /*!< JPEG QMEM 2 6: QCOEF26 Bit Offset */
#define JPEG_QMEM_2_6_QCOEF26(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 6: QCOEF26 Bit Value */
#define JPEG_QMEM_2_6_QCOEF27_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 6: QCOEF27 Bit Mask */
#define JPEG_QMEM_2_6_QCOEF27_OFS                  24U                                          /*!< JPEG QMEM 2 6: QCOEF27 Bit Offset */
#define JPEG_QMEM_2_6_QCOEF27(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 6: QCOEF27 Bit Value */

 /* ===== JPEG QMEM_2_7 Register definition ===== */
#define JPEG_QMEM_2_7_QCOEF28_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 7: QCOEF28 Bit Mask */
#define JPEG_QMEM_2_7_QCOEF28_OFS                  0U                                          /*!< JPEG QMEM 2 7: QCOEF28 Bit Offset */
#define JPEG_QMEM_2_7_QCOEF28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 7: QCOEF28 Bit Value */
#define JPEG_QMEM_2_7_QCOEF29_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 7: QCOEF29 Bit Mask */
#define JPEG_QMEM_2_7_QCOEF29_OFS                  8U                                          /*!< JPEG QMEM 2 7: QCOEF29 Bit Offset */
#define JPEG_QMEM_2_7_QCOEF29(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 7: QCOEF29 Bit Value */
#define JPEG_QMEM_2_7_QCOEF30_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 7: QCOEF30 Bit Mask */
#define JPEG_QMEM_2_7_QCOEF30_OFS                  16U                                          /*!< JPEG QMEM 2 7: QCOEF30 Bit Offset */
#define JPEG_QMEM_2_7_QCOEF30(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 7: QCOEF30 Bit Value */
#define JPEG_QMEM_2_7_QCOEF31_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 7: QCOEF31 Bit Mask */
#define JPEG_QMEM_2_7_QCOEF31_OFS                  24U                                          /*!< JPEG QMEM 2 7: QCOEF31 Bit Offset */
#define JPEG_QMEM_2_7_QCOEF31(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 7: QCOEF31 Bit Value */

 /* ===== JPEG QMEM_2_8 Register definition ===== */
#define JPEG_QMEM_2_8_QCOEF32_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 8: QCOEF32 Bit Mask */
#define JPEG_QMEM_2_8_QCOEF32_OFS                  0U                                          /*!< JPEG QMEM 2 8: QCOEF32 Bit Offset */
#define JPEG_QMEM_2_8_QCOEF32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 8: QCOEF32 Bit Value */
#define JPEG_QMEM_2_8_QCOEF33_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 8: QCOEF33 Bit Mask */
#define JPEG_QMEM_2_8_QCOEF33_OFS                  8U                                          /*!< JPEG QMEM 2 8: QCOEF33 Bit Offset */
#define JPEG_QMEM_2_8_QCOEF33(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 8: QCOEF33 Bit Value */
#define JPEG_QMEM_2_8_QCOEF34_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 8: QCOEF34 Bit Mask */
#define JPEG_QMEM_2_8_QCOEF34_OFS                  16U                                          /*!< JPEG QMEM 2 8: QCOEF34 Bit Offset */
#define JPEG_QMEM_2_8_QCOEF34(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 8: QCOEF34 Bit Value */
#define JPEG_QMEM_2_8_QCOEF35_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 8: QCOEF35 Bit Mask */
#define JPEG_QMEM_2_8_QCOEF35_OFS                  24U                                          /*!< JPEG QMEM 2 8: QCOEF35 Bit Offset */
#define JPEG_QMEM_2_8_QCOEF35(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 8: QCOEF35 Bit Value */

 /* ===== JPEG QMEM_2_9 Register definition ===== */
#define JPEG_QMEM_2_9_QCOEF36_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 9: QCOEF36 Bit Mask */
#define JPEG_QMEM_2_9_QCOEF36_OFS                  0U                                          /*!< JPEG QMEM 2 9: QCOEF36 Bit Offset */
#define JPEG_QMEM_2_9_QCOEF36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 9: QCOEF36 Bit Value */
#define JPEG_QMEM_2_9_QCOEF37_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 9: QCOEF37 Bit Mask */
#define JPEG_QMEM_2_9_QCOEF37_OFS                  8U                                          /*!< JPEG QMEM 2 9: QCOEF37 Bit Offset */
#define JPEG_QMEM_2_9_QCOEF37(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 9: QCOEF37 Bit Value */
#define JPEG_QMEM_2_9_QCOEF38_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 9: QCOEF38 Bit Mask */
#define JPEG_QMEM_2_9_QCOEF38_OFS                  16U                                          /*!< JPEG QMEM 2 9: QCOEF38 Bit Offset */
#define JPEG_QMEM_2_9_QCOEF38(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 9: QCOEF38 Bit Value */
#define JPEG_QMEM_2_9_QCOEF39_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 9: QCOEF39 Bit Mask */
#define JPEG_QMEM_2_9_QCOEF39_OFS                  24U                                          /*!< JPEG QMEM 2 9: QCOEF39 Bit Offset */
#define JPEG_QMEM_2_9_QCOEF39(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 9: QCOEF39 Bit Value */

 /* ===== JPEG QMEM_2_10 Register definition ===== */
#define JPEG_QMEM_2_10_QCOEF40_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 10: QCOEF40 Bit Mask */
#define JPEG_QMEM_2_10_QCOEF40_OFS                  0U                                          /*!< JPEG QMEM 2 10: QCOEF40 Bit Offset */
#define JPEG_QMEM_2_10_QCOEF40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 10: QCOEF40 Bit Value */
#define JPEG_QMEM_2_10_QCOEF41_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 10: QCOEF41 Bit Mask */
#define JPEG_QMEM_2_10_QCOEF41_OFS                  8U                                          /*!< JPEG QMEM 2 10: QCOEF41 Bit Offset */
#define JPEG_QMEM_2_10_QCOEF41(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 10: QCOEF41 Bit Value */
#define JPEG_QMEM_2_10_QCOEF42_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 10: QCOEF42 Bit Mask */
#define JPEG_QMEM_2_10_QCOEF42_OFS                  16U                                          /*!< JPEG QMEM 2 10: QCOEF42 Bit Offset */
#define JPEG_QMEM_2_10_QCOEF42(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 10: QCOEF42 Bit Value */
#define JPEG_QMEM_2_10_QCOEF43_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 10: QCOEF43 Bit Mask */
#define JPEG_QMEM_2_10_QCOEF43_OFS                  24U                                          /*!< JPEG QMEM 2 10: QCOEF43 Bit Offset */
#define JPEG_QMEM_2_10_QCOEF43(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 10: QCOEF43 Bit Value */

 /* ===== JPEG QMEM_2_11 Register definition ===== */
#define JPEG_QMEM_2_11_QCOEF44_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 11: QCOEF44 Bit Mask */
#define JPEG_QMEM_2_11_QCOEF44_OFS                  0U                                          /*!< JPEG QMEM 2 11: QCOEF44 Bit Offset */
#define JPEG_QMEM_2_11_QCOEF44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 11: QCOEF44 Bit Value */
#define JPEG_QMEM_2_11_QCOEF45_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 11: QCOEF45 Bit Mask */
#define JPEG_QMEM_2_11_QCOEF45_OFS                  8U                                          /*!< JPEG QMEM 2 11: QCOEF45 Bit Offset */
#define JPEG_QMEM_2_11_QCOEF45(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 11: QCOEF45 Bit Value */
#define JPEG_QMEM_2_11_QCOEF46_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 11: QCOEF46 Bit Mask */
#define JPEG_QMEM_2_11_QCOEF46_OFS                  16U                                          /*!< JPEG QMEM 2 11: QCOEF46 Bit Offset */
#define JPEG_QMEM_2_11_QCOEF46(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 11: QCOEF46 Bit Value */
#define JPEG_QMEM_2_11_QCOEF47_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 11: QCOEF47 Bit Mask */
#define JPEG_QMEM_2_11_QCOEF47_OFS                  24U                                          /*!< JPEG QMEM 2 11: QCOEF47 Bit Offset */
#define JPEG_QMEM_2_11_QCOEF47(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 11: QCOEF47 Bit Value */

 /* ===== JPEG QMEM_2_12 Register definition ===== */
#define JPEG_QMEM_2_12_QCOEF48_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 12: QCOEF48 Bit Mask */
#define JPEG_QMEM_2_12_QCOEF48_OFS                  0U                                          /*!< JPEG QMEM 2 12: QCOEF48 Bit Offset */
#define JPEG_QMEM_2_12_QCOEF48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 12: QCOEF48 Bit Value */
#define JPEG_QMEM_2_12_QCOEF49_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 12: QCOEF49 Bit Mask */
#define JPEG_QMEM_2_12_QCOEF49_OFS                  8U                                          /*!< JPEG QMEM 2 12: QCOEF49 Bit Offset */
#define JPEG_QMEM_2_12_QCOEF49(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 12: QCOEF49 Bit Value */
#define JPEG_QMEM_2_12_QCOEF50_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 12: QCOEF50 Bit Mask */
#define JPEG_QMEM_2_12_QCOEF50_OFS                  16U                                          /*!< JPEG QMEM 2 12: QCOEF50 Bit Offset */
#define JPEG_QMEM_2_12_QCOEF50(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 12: QCOEF50 Bit Value */
#define JPEG_QMEM_2_12_QCOEF51_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 12: QCOEF51 Bit Mask */
#define JPEG_QMEM_2_12_QCOEF51_OFS                  24U                                          /*!< JPEG QMEM 2 12: QCOEF51 Bit Offset */
#define JPEG_QMEM_2_12_QCOEF51(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 12: QCOEF51 Bit Value */

 /* ===== JPEG QMEM_2_13 Register definition ===== */
#define JPEG_QMEM_2_13_QCOEF52_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 13: QCOEF52 Bit Mask */
#define JPEG_QMEM_2_13_QCOEF52_OFS                  0U                                          /*!< JPEG QMEM 2 13: QCOEF52 Bit Offset */
#define JPEG_QMEM_2_13_QCOEF52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 13: QCOEF52 Bit Value */
#define JPEG_QMEM_2_13_QCOEF53_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 13: QCOEF53 Bit Mask */
#define JPEG_QMEM_2_13_QCOEF53_OFS                  8U                                          /*!< JPEG QMEM 2 13: QCOEF53 Bit Offset */
#define JPEG_QMEM_2_13_QCOEF53(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 13: QCOEF53 Bit Value */
#define JPEG_QMEM_2_13_QCOEF54_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 13: QCOEF54 Bit Mask */
#define JPEG_QMEM_2_13_QCOEF54_OFS                  16U                                          /*!< JPEG QMEM 2 13: QCOEF54 Bit Offset */
#define JPEG_QMEM_2_13_QCOEF54(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 13: QCOEF54 Bit Value */
#define JPEG_QMEM_2_13_QCOEF55_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 13: QCOEF55 Bit Mask */
#define JPEG_QMEM_2_13_QCOEF55_OFS                  24U                                          /*!< JPEG QMEM 2 13: QCOEF55 Bit Offset */
#define JPEG_QMEM_2_13_QCOEF55(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 13: QCOEF55 Bit Value */

 /* ===== JPEG QMEM_2_14 Register definition ===== */
#define JPEG_QMEM_2_14_QCOEF56_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 14: QCOEF56 Bit Mask */
#define JPEG_QMEM_2_14_QCOEF56_OFS                  0U                                          /*!< JPEG QMEM 2 14: QCOEF56 Bit Offset */
#define JPEG_QMEM_2_14_QCOEF56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 14: QCOEF56 Bit Value */
#define JPEG_QMEM_2_14_QCOEF57_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 14: QCOEF57 Bit Mask */
#define JPEG_QMEM_2_14_QCOEF57_OFS                  8U                                          /*!< JPEG QMEM 2 14: QCOEF57 Bit Offset */
#define JPEG_QMEM_2_14_QCOEF57(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 14: QCOEF57 Bit Value */
#define JPEG_QMEM_2_14_QCOEF58_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 14: QCOEF58 Bit Mask */
#define JPEG_QMEM_2_14_QCOEF58_OFS                  16U                                          /*!< JPEG QMEM 2 14: QCOEF58 Bit Offset */
#define JPEG_QMEM_2_14_QCOEF58(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 14: QCOEF58 Bit Value */
#define JPEG_QMEM_2_14_QCOEF59_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 14: QCOEF59 Bit Mask */
#define JPEG_QMEM_2_14_QCOEF59_OFS                  24U                                          /*!< JPEG QMEM 2 14: QCOEF59 Bit Offset */
#define JPEG_QMEM_2_14_QCOEF59(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 14: QCOEF59 Bit Value */

 /* ===== JPEG QMEM_2_15 Register definition ===== */
#define JPEG_QMEM_2_15_QCOEF60_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 2 15: QCOEF60 Bit Mask */
#define JPEG_QMEM_2_15_QCOEF60_OFS                  0U                                          /*!< JPEG QMEM 2 15: QCOEF60 Bit Offset */
#define JPEG_QMEM_2_15_QCOEF60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 2 15: QCOEF60 Bit Value */
#define JPEG_QMEM_2_15_QCOEF61_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 2 15: QCOEF61 Bit Mask */
#define JPEG_QMEM_2_15_QCOEF61_OFS                  8U                                          /*!< JPEG QMEM 2 15: QCOEF61 Bit Offset */
#define JPEG_QMEM_2_15_QCOEF61(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 2 15: QCOEF61 Bit Value */
#define JPEG_QMEM_2_15_QCOEF62_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 2 15: QCOEF62 Bit Mask */
#define JPEG_QMEM_2_15_QCOEF62_OFS                  16U                                          /*!< JPEG QMEM 2 15: QCOEF62 Bit Offset */
#define JPEG_QMEM_2_15_QCOEF62(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 2 15: QCOEF62 Bit Value */
#define JPEG_QMEM_2_15_QCOEF63_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 2 15: QCOEF63 Bit Mask */
#define JPEG_QMEM_2_15_QCOEF63_OFS                  24U                                          /*!< JPEG QMEM 2 15: QCOEF63 Bit Offset */
#define JPEG_QMEM_2_15_QCOEF63(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 2 15: QCOEF63 Bit Value */

 /* ===== JPEG QMEM_3_0 Register definition ===== */
#define JPEG_QMEM_3_0_QCOEF0_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 3 0: QCOEF0 Bit Mask */
#define JPEG_QMEM_3_0_QCOEF0_OFS                   0U                                          /*!< JPEG QMEM 3 0: QCOEF0 Bit Offset */
#define JPEG_QMEM_3_0_QCOEF0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 0: QCOEF0 Bit Value */
#define JPEG_QMEM_3_0_QCOEF1_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 3 0: QCOEF1 Bit Mask */
#define JPEG_QMEM_3_0_QCOEF1_OFS                   8U                                          /*!< JPEG QMEM 3 0: QCOEF1 Bit Offset */
#define JPEG_QMEM_3_0_QCOEF1(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 0: QCOEF1 Bit Value */
#define JPEG_QMEM_3_0_QCOEF2_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 3 0: QCOEF2 Bit Mask */
#define JPEG_QMEM_3_0_QCOEF2_OFS                   16U                                          /*!< JPEG QMEM 3 0: QCOEF2 Bit Offset */
#define JPEG_QMEM_3_0_QCOEF2(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 0: QCOEF2 Bit Value */
#define JPEG_QMEM_3_0_QCOEF3_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 3 0: QCOEF3 Bit Mask */
#define JPEG_QMEM_3_0_QCOEF3_OFS                   24U                                          /*!< JPEG QMEM 3 0: QCOEF3 Bit Offset */
#define JPEG_QMEM_3_0_QCOEF3(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 0: QCOEF3 Bit Value */

 /* ===== JPEG QMEM_3_1 Register definition ===== */
#define JPEG_QMEM_3_1_QCOEF4_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 3 1: QCOEF4 Bit Mask */
#define JPEG_QMEM_3_1_QCOEF4_OFS                   0U                                          /*!< JPEG QMEM 3 1: QCOEF4 Bit Offset */
#define JPEG_QMEM_3_1_QCOEF4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 1: QCOEF4 Bit Value */
#define JPEG_QMEM_3_1_QCOEF5_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 3 1: QCOEF5 Bit Mask */
#define JPEG_QMEM_3_1_QCOEF5_OFS                   8U                                          /*!< JPEG QMEM 3 1: QCOEF5 Bit Offset */
#define JPEG_QMEM_3_1_QCOEF5(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 1: QCOEF5 Bit Value */
#define JPEG_QMEM_3_1_QCOEF6_MASK                  BITS(16,23)                                   /*!< JPEG QMEM 3 1: QCOEF6 Bit Mask */
#define JPEG_QMEM_3_1_QCOEF6_OFS                   16U                                          /*!< JPEG QMEM 3 1: QCOEF6 Bit Offset */
#define JPEG_QMEM_3_1_QCOEF6(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 1: QCOEF6 Bit Value */
#define JPEG_QMEM_3_1_QCOEF7_MASK                  BITS(24,31)                                   /*!< JPEG QMEM 3 1: QCOEF7 Bit Mask */
#define JPEG_QMEM_3_1_QCOEF7_OFS                   24U                                          /*!< JPEG QMEM 3 1: QCOEF7 Bit Offset */
#define JPEG_QMEM_3_1_QCOEF7(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 1: QCOEF7 Bit Value */

 /* ===== JPEG QMEM_3_2 Register definition ===== */
#define JPEG_QMEM_3_2_QCOEF8_MASK                  BITS(0,7)                                   /*!< JPEG QMEM 3 2: QCOEF8 Bit Mask */
#define JPEG_QMEM_3_2_QCOEF8_OFS                   0U                                          /*!< JPEG QMEM 3 2: QCOEF8 Bit Offset */
#define JPEG_QMEM_3_2_QCOEF8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 2: QCOEF8 Bit Value */
#define JPEG_QMEM_3_2_QCOEF9_MASK                  BITS(8,15)                                   /*!< JPEG QMEM 3 2: QCOEF9 Bit Mask */
#define JPEG_QMEM_3_2_QCOEF9_OFS                   8U                                          /*!< JPEG QMEM 3 2: QCOEF9 Bit Offset */
#define JPEG_QMEM_3_2_QCOEF9(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 2: QCOEF9 Bit Value */
#define JPEG_QMEM_3_2_QCOEF10_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 2: QCOEF10 Bit Mask */
#define JPEG_QMEM_3_2_QCOEF10_OFS                  16U                                          /*!< JPEG QMEM 3 2: QCOEF10 Bit Offset */
#define JPEG_QMEM_3_2_QCOEF10(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 2: QCOEF10 Bit Value */
#define JPEG_QMEM_3_2_QCOEF11_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 2: QCOEF11 Bit Mask */
#define JPEG_QMEM_3_2_QCOEF11_OFS                  24U                                          /*!< JPEG QMEM 3 2: QCOEF11 Bit Offset */
#define JPEG_QMEM_3_2_QCOEF11(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 2: QCOEF11 Bit Value */

 /* ===== JPEG QMEM_3_3 Register definition ===== */
#define JPEG_QMEM_3_3_QCOEF12_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 3: QCOEF12 Bit Mask */
#define JPEG_QMEM_3_3_QCOEF12_OFS                  0U                                          /*!< JPEG QMEM 3 3: QCOEF12 Bit Offset */
#define JPEG_QMEM_3_3_QCOEF12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 3: QCOEF12 Bit Value */
#define JPEG_QMEM_3_3_QCOEF13_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 3: QCOEF13 Bit Mask */
#define JPEG_QMEM_3_3_QCOEF13_OFS                  8U                                          /*!< JPEG QMEM 3 3: QCOEF13 Bit Offset */
#define JPEG_QMEM_3_3_QCOEF13(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 3: QCOEF13 Bit Value */
#define JPEG_QMEM_3_3_QCOEF14_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 3: QCOEF14 Bit Mask */
#define JPEG_QMEM_3_3_QCOEF14_OFS                  16U                                          /*!< JPEG QMEM 3 3: QCOEF14 Bit Offset */
#define JPEG_QMEM_3_3_QCOEF14(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 3: QCOEF14 Bit Value */
#define JPEG_QMEM_3_3_QCOEF15_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 3: QCOEF15 Bit Mask */
#define JPEG_QMEM_3_3_QCOEF15_OFS                  24U                                          /*!< JPEG QMEM 3 3: QCOEF15 Bit Offset */
#define JPEG_QMEM_3_3_QCOEF15(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 3: QCOEF15 Bit Value */

 /* ===== JPEG QMEM_3_4 Register definition ===== */
#define JPEG_QMEM_3_4_QCOEF16_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 4: QCOEF16 Bit Mask */
#define JPEG_QMEM_3_4_QCOEF16_OFS                  0U                                          /*!< JPEG QMEM 3 4: QCOEF16 Bit Offset */
#define JPEG_QMEM_3_4_QCOEF16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 4: QCOEF16 Bit Value */
#define JPEG_QMEM_3_4_QCOEF17_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 4: QCOEF17 Bit Mask */
#define JPEG_QMEM_3_4_QCOEF17_OFS                  8U                                          /*!< JPEG QMEM 3 4: QCOEF17 Bit Offset */
#define JPEG_QMEM_3_4_QCOEF17(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 4: QCOEF17 Bit Value */
#define JPEG_QMEM_3_4_QCOEF18_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 4: QCOEF18 Bit Mask */
#define JPEG_QMEM_3_4_QCOEF18_OFS                  16U                                          /*!< JPEG QMEM 3 4: QCOEF18 Bit Offset */
#define JPEG_QMEM_3_4_QCOEF18(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 4: QCOEF18 Bit Value */
#define JPEG_QMEM_3_4_QCOEF19_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 4: QCOEF19 Bit Mask */
#define JPEG_QMEM_3_4_QCOEF19_OFS                  24U                                          /*!< JPEG QMEM 3 4: QCOEF19 Bit Offset */
#define JPEG_QMEM_3_4_QCOEF19(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 4: QCOEF19 Bit Value */

 /* ===== JPEG QMEM_3_5 Register definition ===== */
#define JPEG_QMEM_3_5_QCOEF20_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 5: QCOEF20 Bit Mask */
#define JPEG_QMEM_3_5_QCOEF20_OFS                  0U                                          /*!< JPEG QMEM 3 5: QCOEF20 Bit Offset */
#define JPEG_QMEM_3_5_QCOEF20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 5: QCOEF20 Bit Value */
#define JPEG_QMEM_3_5_QCOEF21_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 5: QCOEF21 Bit Mask */
#define JPEG_QMEM_3_5_QCOEF21_OFS                  8U                                          /*!< JPEG QMEM 3 5: QCOEF21 Bit Offset */
#define JPEG_QMEM_3_5_QCOEF21(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 5: QCOEF21 Bit Value */
#define JPEG_QMEM_3_5_QCOEF22_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 5: QCOEF22 Bit Mask */
#define JPEG_QMEM_3_5_QCOEF22_OFS                  16U                                          /*!< JPEG QMEM 3 5: QCOEF22 Bit Offset */
#define JPEG_QMEM_3_5_QCOEF22(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 5: QCOEF22 Bit Value */
#define JPEG_QMEM_3_5_QCOEF23_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 5: QCOEF23 Bit Mask */
#define JPEG_QMEM_3_5_QCOEF23_OFS                  24U                                          /*!< JPEG QMEM 3 5: QCOEF23 Bit Offset */
#define JPEG_QMEM_3_5_QCOEF23(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 5: QCOEF23 Bit Value */

 /* ===== JPEG QMEM_3_6 Register definition ===== */
#define JPEG_QMEM_3_6_QCOEF24_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 6: QCOEF24 Bit Mask */
#define JPEG_QMEM_3_6_QCOEF24_OFS                  0U                                          /*!< JPEG QMEM 3 6: QCOEF24 Bit Offset */
#define JPEG_QMEM_3_6_QCOEF24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 6: QCOEF24 Bit Value */
#define JPEG_QMEM_3_6_QCOEF25_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 6: QCOEF25 Bit Mask */
#define JPEG_QMEM_3_6_QCOEF25_OFS                  8U                                          /*!< JPEG QMEM 3 6: QCOEF25 Bit Offset */
#define JPEG_QMEM_3_6_QCOEF25(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 6: QCOEF25 Bit Value */
#define JPEG_QMEM_3_6_QCOEF26_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 6: QCOEF26 Bit Mask */
#define JPEG_QMEM_3_6_QCOEF26_OFS                  16U                                          /*!< JPEG QMEM 3 6: QCOEF26 Bit Offset */
#define JPEG_QMEM_3_6_QCOEF26(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 6: QCOEF26 Bit Value */
#define JPEG_QMEM_3_6_QCOEF27_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 6: QCOEF27 Bit Mask */
#define JPEG_QMEM_3_6_QCOEF27_OFS                  24U                                          /*!< JPEG QMEM 3 6: QCOEF27 Bit Offset */
#define JPEG_QMEM_3_6_QCOEF27(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 6: QCOEF27 Bit Value */

 /* ===== JPEG QMEM_3_7 Register definition ===== */
#define JPEG_QMEM_3_7_QCOEF28_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 7: QCOEF28 Bit Mask */
#define JPEG_QMEM_3_7_QCOEF28_OFS                  0U                                          /*!< JPEG QMEM 3 7: QCOEF28 Bit Offset */
#define JPEG_QMEM_3_7_QCOEF28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 7: QCOEF28 Bit Value */
#define JPEG_QMEM_3_7_QCOEF29_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 7: QCOEF29 Bit Mask */
#define JPEG_QMEM_3_7_QCOEF29_OFS                  8U                                          /*!< JPEG QMEM 3 7: QCOEF29 Bit Offset */
#define JPEG_QMEM_3_7_QCOEF29(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 7: QCOEF29 Bit Value */
#define JPEG_QMEM_3_7_QCOEF30_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 7: QCOEF30 Bit Mask */
#define JPEG_QMEM_3_7_QCOEF30_OFS                  16U                                          /*!< JPEG QMEM 3 7: QCOEF30 Bit Offset */
#define JPEG_QMEM_3_7_QCOEF30(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 7: QCOEF30 Bit Value */
#define JPEG_QMEM_3_7_QCOEF31_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 7: QCOEF31 Bit Mask */
#define JPEG_QMEM_3_7_QCOEF31_OFS                  24U                                          /*!< JPEG QMEM 3 7: QCOEF31 Bit Offset */
#define JPEG_QMEM_3_7_QCOEF31(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 7: QCOEF31 Bit Value */

 /* ===== JPEG QMEM_3_8 Register definition ===== */
#define JPEG_QMEM_3_8_QCOEF32_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 8: QCOEF32 Bit Mask */
#define JPEG_QMEM_3_8_QCOEF32_OFS                  0U                                          /*!< JPEG QMEM 3 8: QCOEF32 Bit Offset */
#define JPEG_QMEM_3_8_QCOEF32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 8: QCOEF32 Bit Value */
#define JPEG_QMEM_3_8_QCOEF33_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 8: QCOEF33 Bit Mask */
#define JPEG_QMEM_3_8_QCOEF33_OFS                  8U                                          /*!< JPEG QMEM 3 8: QCOEF33 Bit Offset */
#define JPEG_QMEM_3_8_QCOEF33(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 8: QCOEF33 Bit Value */
#define JPEG_QMEM_3_8_QCOEF34_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 8: QCOEF34 Bit Mask */
#define JPEG_QMEM_3_8_QCOEF34_OFS                  16U                                          /*!< JPEG QMEM 3 8: QCOEF34 Bit Offset */
#define JPEG_QMEM_3_8_QCOEF34(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 8: QCOEF34 Bit Value */
#define JPEG_QMEM_3_8_QCOEF35_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 8: QCOEF35 Bit Mask */
#define JPEG_QMEM_3_8_QCOEF35_OFS                  24U                                          /*!< JPEG QMEM 3 8: QCOEF35 Bit Offset */
#define JPEG_QMEM_3_8_QCOEF35(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 8: QCOEF35 Bit Value */

 /* ===== JPEG QMEM_3_9 Register definition ===== */
#define JPEG_QMEM_3_9_QCOEF36_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 9: QCOEF36 Bit Mask */
#define JPEG_QMEM_3_9_QCOEF36_OFS                  0U                                          /*!< JPEG QMEM 3 9: QCOEF36 Bit Offset */
#define JPEG_QMEM_3_9_QCOEF36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 9: QCOEF36 Bit Value */
#define JPEG_QMEM_3_9_QCOEF37_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 9: QCOEF37 Bit Mask */
#define JPEG_QMEM_3_9_QCOEF37_OFS                  8U                                          /*!< JPEG QMEM 3 9: QCOEF37 Bit Offset */
#define JPEG_QMEM_3_9_QCOEF37(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 9: QCOEF37 Bit Value */
#define JPEG_QMEM_3_9_QCOEF38_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 9: QCOEF38 Bit Mask */
#define JPEG_QMEM_3_9_QCOEF38_OFS                  16U                                          /*!< JPEG QMEM 3 9: QCOEF38 Bit Offset */
#define JPEG_QMEM_3_9_QCOEF38(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 9: QCOEF38 Bit Value */
#define JPEG_QMEM_3_9_QCOEF39_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 9: QCOEF39 Bit Mask */
#define JPEG_QMEM_3_9_QCOEF39_OFS                  24U                                          /*!< JPEG QMEM 3 9: QCOEF39 Bit Offset */
#define JPEG_QMEM_3_9_QCOEF39(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 9: QCOEF39 Bit Value */

 /* ===== JPEG QMEM_3_10 Register definition ===== */
#define JPEG_QMEM_3_10_QCOEF40_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 10: QCOEF40 Bit Mask */
#define JPEG_QMEM_3_10_QCOEF40_OFS                  0U                                          /*!< JPEG QMEM 3 10: QCOEF40 Bit Offset */
#define JPEG_QMEM_3_10_QCOEF40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 10: QCOEF40 Bit Value */
#define JPEG_QMEM_3_10_QCOEF41_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 10: QCOEF41 Bit Mask */
#define JPEG_QMEM_3_10_QCOEF41_OFS                  8U                                          /*!< JPEG QMEM 3 10: QCOEF41 Bit Offset */
#define JPEG_QMEM_3_10_QCOEF41(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 10: QCOEF41 Bit Value */
#define JPEG_QMEM_3_10_QCOEF42_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 10: QCOEF42 Bit Mask */
#define JPEG_QMEM_3_10_QCOEF42_OFS                  16U                                          /*!< JPEG QMEM 3 10: QCOEF42 Bit Offset */
#define JPEG_QMEM_3_10_QCOEF42(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 10: QCOEF42 Bit Value */
#define JPEG_QMEM_3_10_QCOEF43_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 10: QCOEF43 Bit Mask */
#define JPEG_QMEM_3_10_QCOEF43_OFS                  24U                                          /*!< JPEG QMEM 3 10: QCOEF43 Bit Offset */
#define JPEG_QMEM_3_10_QCOEF43(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 10: QCOEF43 Bit Value */

 /* ===== JPEG QMEM_3_11 Register definition ===== */
#define JPEG_QMEM_3_11_QCOEF44_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 11: QCOEF44 Bit Mask */
#define JPEG_QMEM_3_11_QCOEF44_OFS                  0U                                          /*!< JPEG QMEM 3 11: QCOEF44 Bit Offset */
#define JPEG_QMEM_3_11_QCOEF44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 11: QCOEF44 Bit Value */
#define JPEG_QMEM_3_11_QCOEF45_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 11: QCOEF45 Bit Mask */
#define JPEG_QMEM_3_11_QCOEF45_OFS                  8U                                          /*!< JPEG QMEM 3 11: QCOEF45 Bit Offset */
#define JPEG_QMEM_3_11_QCOEF45(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 11: QCOEF45 Bit Value */
#define JPEG_QMEM_3_11_QCOEF46_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 11: QCOEF46 Bit Mask */
#define JPEG_QMEM_3_11_QCOEF46_OFS                  16U                                          /*!< JPEG QMEM 3 11: QCOEF46 Bit Offset */
#define JPEG_QMEM_3_11_QCOEF46(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 11: QCOEF46 Bit Value */
#define JPEG_QMEM_3_11_QCOEF47_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 11: QCOEF47 Bit Mask */
#define JPEG_QMEM_3_11_QCOEF47_OFS                  24U                                          /*!< JPEG QMEM 3 11: QCOEF47 Bit Offset */
#define JPEG_QMEM_3_11_QCOEF47(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 11: QCOEF47 Bit Value */

 /* ===== JPEG QMEM_3_12 Register definition ===== */
#define JPEG_QMEM_3_12_QCOEF48_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 12: QCOEF48 Bit Mask */
#define JPEG_QMEM_3_12_QCOEF48_OFS                  0U                                          /*!< JPEG QMEM 3 12: QCOEF48 Bit Offset */
#define JPEG_QMEM_3_12_QCOEF48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 12: QCOEF48 Bit Value */
#define JPEG_QMEM_3_12_QCOEF49_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 12: QCOEF49 Bit Mask */
#define JPEG_QMEM_3_12_QCOEF49_OFS                  8U                                          /*!< JPEG QMEM 3 12: QCOEF49 Bit Offset */
#define JPEG_QMEM_3_12_QCOEF49(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 12: QCOEF49 Bit Value */
#define JPEG_QMEM_3_12_QCOEF50_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 12: QCOEF50 Bit Mask */
#define JPEG_QMEM_3_12_QCOEF50_OFS                  16U                                          /*!< JPEG QMEM 3 12: QCOEF50 Bit Offset */
#define JPEG_QMEM_3_12_QCOEF50(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 12: QCOEF50 Bit Value */
#define JPEG_QMEM_3_12_QCOEF51_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 12: QCOEF51 Bit Mask */
#define JPEG_QMEM_3_12_QCOEF51_OFS                  24U                                          /*!< JPEG QMEM 3 12: QCOEF51 Bit Offset */
#define JPEG_QMEM_3_12_QCOEF51(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 12: QCOEF51 Bit Value */

 /* ===== JPEG QMEM_3_13 Register definition ===== */
#define JPEG_QMEM_3_13_QCOEF52_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 13: QCOEF52 Bit Mask */
#define JPEG_QMEM_3_13_QCOEF52_OFS                  0U                                          /*!< JPEG QMEM 3 13: QCOEF52 Bit Offset */
#define JPEG_QMEM_3_13_QCOEF52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 13: QCOEF52 Bit Value */
#define JPEG_QMEM_3_13_QCOEF53_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 13: QCOEF53 Bit Mask */
#define JPEG_QMEM_3_13_QCOEF53_OFS                  8U                                          /*!< JPEG QMEM 3 13: QCOEF53 Bit Offset */
#define JPEG_QMEM_3_13_QCOEF53(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 13: QCOEF53 Bit Value */
#define JPEG_QMEM_3_13_QCOEF54_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 13: QCOEF54 Bit Mask */
#define JPEG_QMEM_3_13_QCOEF54_OFS                  16U                                          /*!< JPEG QMEM 3 13: QCOEF54 Bit Offset */
#define JPEG_QMEM_3_13_QCOEF54(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 13: QCOEF54 Bit Value */
#define JPEG_QMEM_3_13_QCOEF55_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 13: QCOEF55 Bit Mask */
#define JPEG_QMEM_3_13_QCOEF55_OFS                  24U                                          /*!< JPEG QMEM 3 13: QCOEF55 Bit Offset */
#define JPEG_QMEM_3_13_QCOEF55(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 13: QCOEF55 Bit Value */

 /* ===== JPEG QMEM_3_14 Register definition ===== */
#define JPEG_QMEM_3_14_QCOEF56_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 14: QCOEF56 Bit Mask */
#define JPEG_QMEM_3_14_QCOEF56_OFS                  0U                                          /*!< JPEG QMEM 3 14: QCOEF56 Bit Offset */
#define JPEG_QMEM_3_14_QCOEF56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 14: QCOEF56 Bit Value */
#define JPEG_QMEM_3_14_QCOEF57_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 14: QCOEF57 Bit Mask */
#define JPEG_QMEM_3_14_QCOEF57_OFS                  8U                                          /*!< JPEG QMEM 3 14: QCOEF57 Bit Offset */
#define JPEG_QMEM_3_14_QCOEF57(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 14: QCOEF57 Bit Value */
#define JPEG_QMEM_3_14_QCOEF58_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 14: QCOEF58 Bit Mask */
#define JPEG_QMEM_3_14_QCOEF58_OFS                  16U                                          /*!< JPEG QMEM 3 14: QCOEF58 Bit Offset */
#define JPEG_QMEM_3_14_QCOEF58(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 14: QCOEF58 Bit Value */
#define JPEG_QMEM_3_14_QCOEF59_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 14: QCOEF59 Bit Mask */
#define JPEG_QMEM_3_14_QCOEF59_OFS                  24U                                          /*!< JPEG QMEM 3 14: QCOEF59 Bit Offset */
#define JPEG_QMEM_3_14_QCOEF59(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 14: QCOEF59 Bit Value */

 /* ===== JPEG QMEM_3_15 Register definition ===== */
#define JPEG_QMEM_3_15_QCOEF60_MASK                 BITS(0,7)                                   /*!< JPEG QMEM 3 15: QCOEF60 Bit Mask */
#define JPEG_QMEM_3_15_QCOEF60_OFS                  0U                                          /*!< JPEG QMEM 3 15: QCOEF60 Bit Offset */
#define JPEG_QMEM_3_15_QCOEF60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG QMEM 3 15: QCOEF60 Bit Value */
#define JPEG_QMEM_3_15_QCOEF61_MASK                 BITS(8,15)                                   /*!< JPEG QMEM 3 15: QCOEF61 Bit Mask */
#define JPEG_QMEM_3_15_QCOEF61_OFS                  8U                                          /*!< JPEG QMEM 3 15: QCOEF61 Bit Offset */
#define JPEG_QMEM_3_15_QCOEF61(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG QMEM 3 15: QCOEF61 Bit Value */
#define JPEG_QMEM_3_15_QCOEF62_MASK                 BITS(16,23)                                   /*!< JPEG QMEM 3 15: QCOEF62 Bit Mask */
#define JPEG_QMEM_3_15_QCOEF62_OFS                  16U                                          /*!< JPEG QMEM 3 15: QCOEF62 Bit Offset */
#define JPEG_QMEM_3_15_QCOEF62(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG QMEM 3 15: QCOEF62 Bit Value */
#define JPEG_QMEM_3_15_QCOEF63_MASK                 BITS(24,31)                                   /*!< JPEG QMEM 3 15: QCOEF63 Bit Mask */
#define JPEG_QMEM_3_15_QCOEF63_OFS                  24U                                          /*!< JPEG QMEM 3 15: QCOEF63 Bit Offset */
#define JPEG_QMEM_3_15_QCOEF63(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG QMEM 3 15: QCOEF63 Bit Value */

 /* ===== JPEG HUFFMIN0 Register definition ===== */
#define JPEG_HUFFMIN0_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN0: DATA Bit Mask */
#define JPEG_HUFFMIN0_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN0: DATA Bit Offset */
#define JPEG_HUFFMIN0_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN0: DATA Bit Value */

 /* ===== JPEG HUFFMIN1 Register definition ===== */
#define JPEG_HUFFMIN1_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN1: DATA Bit Mask */
#define JPEG_HUFFMIN1_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN1: DATA Bit Offset */
#define JPEG_HUFFMIN1_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN1: DATA Bit Value */

 /* ===== JPEG HUFFMIN2 Register definition ===== */
#define JPEG_HUFFMIN2_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN2: DATA Bit Mask */
#define JPEG_HUFFMIN2_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN2: DATA Bit Offset */
#define JPEG_HUFFMIN2_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN2: DATA Bit Value */

 /* ===== JPEG HUFFMIN3 Register definition ===== */
#define JPEG_HUFFMIN3_DATA_MASK                    BITS(0,3)                                   /*!< JPEG HUFFMIN3: DATA Bit Mask */
#define JPEG_HUFFMIN3_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN3: DATA Bit Offset */
#define JPEG_HUFFMIN3_DATA(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN3: DATA Bit Value */

 /* ===== JPEG HUFFMIN4 Register definition ===== */
#define JPEG_HUFFMIN4_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN4: DATA Bit Mask */
#define JPEG_HUFFMIN4_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN4: DATA Bit Offset */
#define JPEG_HUFFMIN4_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN4: DATA Bit Value */

 /* ===== JPEG HUFFMIN5 Register definition ===== */
#define JPEG_HUFFMIN5_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN5: DATA Bit Mask */
#define JPEG_HUFFMIN5_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN5: DATA Bit Offset */
#define JPEG_HUFFMIN5_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN5: DATA Bit Value */

 /* ===== JPEG HUFFMIN6 Register definition ===== */
#define JPEG_HUFFMIN6_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN6: DATA Bit Mask */
#define JPEG_HUFFMIN6_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN6: DATA Bit Offset */
#define JPEG_HUFFMIN6_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN6: DATA Bit Value */

 /* ===== JPEG HUFFMIN7 Register definition ===== */
#define JPEG_HUFFMIN7_DATA_MASK                    BITS(0,3)                                   /*!< JPEG HUFFMIN7: DATA Bit Mask */
#define JPEG_HUFFMIN7_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN7: DATA Bit Offset */
#define JPEG_HUFFMIN7_DATA(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN7: DATA Bit Value */

 /* ===== JPEG HUFFMIN8 Register definition ===== */
#define JPEG_HUFFMIN8_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN8: DATA Bit Mask */
#define JPEG_HUFFMIN8_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN8: DATA Bit Offset */
#define JPEG_HUFFMIN8_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN8: DATA Bit Value */

 /* ===== JPEG HUFFMIN9 Register definition ===== */
#define JPEG_HUFFMIN9_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN9: DATA Bit Mask */
#define JPEG_HUFFMIN9_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN9: DATA Bit Offset */
#define JPEG_HUFFMIN9_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN9: DATA Bit Value */

 /* ===== JPEG HUFFMIN10 Register definition ===== */
#define JPEG_HUFFMIN10_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN10: DATA Bit Mask */
#define JPEG_HUFFMIN10_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN10: DATA Bit Offset */
#define JPEG_HUFFMIN10_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN10: DATA Bit Value */

 /* ===== JPEG HUFFMIN11 Register definition ===== */
#define JPEG_HUFFMIN11_DATA_MASK                    BITS(0,3)                                   /*!< JPEG HUFFMIN11: DATA Bit Mask */
#define JPEG_HUFFMIN11_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN11: DATA Bit Offset */
#define JPEG_HUFFMIN11_DATA(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN11: DATA Bit Value */

 /* ===== JPEG HUFFMIN12 Register definition ===== */
#define JPEG_HUFFMIN12_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN12: DATA Bit Mask */
#define JPEG_HUFFMIN12_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN12: DATA Bit Offset */
#define JPEG_HUFFMIN12_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN12: DATA Bit Value */

 /* ===== JPEG HUFFMIN13 Register definition ===== */
#define JPEG_HUFFMIN13_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN13: DATA Bit Mask */
#define JPEG_HUFFMIN13_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN13: DATA Bit Offset */
#define JPEG_HUFFMIN13_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN13: DATA Bit Value */

 /* ===== JPEG HUFFMIN14 Register definition ===== */
#define JPEG_HUFFMIN14_DATA_MASK                    BITS(0,31)                                   /*!< JPEG HUFFMIN14: DATA Bit Mask */
#define JPEG_HUFFMIN14_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN14: DATA Bit Offset */
#define JPEG_HUFFMIN14_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN14: DATA Bit Value */

 /* ===== JPEG HUFFMIN15 Register definition ===== */
#define JPEG_HUFFMIN15_DATA_MASK                    BITS(0,3)                                   /*!< JPEG HUFFMIN15: DATA Bit Mask */
#define JPEG_HUFFMIN15_DATA_OFS                     0U                                          /*!< JPEG HUFFMIN15: DATA Bit Offset */
#define JPEG_HUFFMIN15_DATA(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFMIN15: DATA Bit Value */

 /* ===== JPEG HUFFBASE0 Register definition ===== */
#define JPEG_HUFFBASE0_DATA0_MASK                   BITS(0,11)                                   /*!< JPEG HUFFBASE0: DATA0 Bit Mask */
#define JPEG_HUFFBASE0_DATA0_OFS                    0U                                          /*!< JPEG HUFFBASE0: DATA0 Bit Offset */
#define JPEG_HUFFBASE0_DATA0(regval)                (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE0: DATA0 Bit Value */
#define JPEG_HUFFBASE0_DATA1_MASK                   BITS(16,27)                                   /*!< JPEG HUFFBASE0: DATA1 Bit Mask */
#define JPEG_HUFFBASE0_DATA1_OFS                    16U                                          /*!< JPEG HUFFBASE0: DATA1 Bit Offset */
#define JPEG_HUFFBASE0_DATA1(regval)                (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE0: DATA1 Bit Value */

 /* ===== JPEG HUFFBASE1 Register definition ===== */
#define JPEG_HUFFBASE1_DATA2_MASK                   BITS(0,11)                                   /*!< JPEG HUFFBASE1: DATA2 Bit Mask */
#define JPEG_HUFFBASE1_DATA2_OFS                    0U                                          /*!< JPEG HUFFBASE1: DATA2 Bit Offset */
#define JPEG_HUFFBASE1_DATA2(regval)                (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE1: DATA2 Bit Value */
#define JPEG_HUFFBASE1_DATA3_MASK                   BITS(16,27)                                   /*!< JPEG HUFFBASE1: DATA3 Bit Mask */
#define JPEG_HUFFBASE1_DATA3_OFS                    16U                                          /*!< JPEG HUFFBASE1: DATA3 Bit Offset */
#define JPEG_HUFFBASE1_DATA3(regval)                (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE1: DATA3 Bit Value */

 /* ===== JPEG HUFFBASE2 Register definition ===== */
#define JPEG_HUFFBASE2_DATA4_MASK                   BITS(0,11)                                   /*!< JPEG HUFFBASE2: DATA4 Bit Mask */
#define JPEG_HUFFBASE2_DATA4_OFS                    0U                                          /*!< JPEG HUFFBASE2: DATA4 Bit Offset */
#define JPEG_HUFFBASE2_DATA4(regval)                (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE2: DATA4 Bit Value */
#define JPEG_HUFFBASE2_DATA5_MASK                   BITS(16,27)                                   /*!< JPEG HUFFBASE2: DATA5 Bit Mask */
#define JPEG_HUFFBASE2_DATA5_OFS                    16U                                          /*!< JPEG HUFFBASE2: DATA5 Bit Offset */
#define JPEG_HUFFBASE2_DATA5(regval)                (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE2: DATA5 Bit Value */

 /* ===== JPEG HUFFBASE3 Register definition ===== */
#define JPEG_HUFFBASE3_DATA6_MASK                   BITS(0,11)                                   /*!< JPEG HUFFBASE3: DATA6 Bit Mask */
#define JPEG_HUFFBASE3_DATA6_OFS                    0U                                          /*!< JPEG HUFFBASE3: DATA6 Bit Offset */
#define JPEG_HUFFBASE3_DATA6(regval)                (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE3: DATA6 Bit Value */
#define JPEG_HUFFBASE3_DATA7_MASK                   BITS(16,27)                                   /*!< JPEG HUFFBASE3: DATA7 Bit Mask */
#define JPEG_HUFFBASE3_DATA7_OFS                    16U                                          /*!< JPEG HUFFBASE3: DATA7 Bit Offset */
#define JPEG_HUFFBASE3_DATA7(regval)                (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE3: DATA7 Bit Value */

 /* ===== JPEG HUFFBASE4 Register definition ===== */
#define JPEG_HUFFBASE4_DATA8_MASK                   BITS(0,11)                                   /*!< JPEG HUFFBASE4: DATA8 Bit Mask */
#define JPEG_HUFFBASE4_DATA8_OFS                    0U                                          /*!< JPEG HUFFBASE4: DATA8 Bit Offset */
#define JPEG_HUFFBASE4_DATA8(regval)                (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE4: DATA8 Bit Value */
#define JPEG_HUFFBASE4_DATA9_MASK                   BITS(16,27)                                   /*!< JPEG HUFFBASE4: DATA9 Bit Mask */
#define JPEG_HUFFBASE4_DATA9_OFS                    16U                                          /*!< JPEG HUFFBASE4: DATA9 Bit Offset */
#define JPEG_HUFFBASE4_DATA9(regval)                (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE4: DATA9 Bit Value */

 /* ===== JPEG HUFFBASE5 Register definition ===== */
#define JPEG_HUFFBASE5_DATA10_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE5: DATA10 Bit Mask */
#define JPEG_HUFFBASE5_DATA10_OFS                   0U                                          /*!< JPEG HUFFBASE5: DATA10 Bit Offset */
#define JPEG_HUFFBASE5_DATA10(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE5: DATA10 Bit Value */
#define JPEG_HUFFBASE5_DATA11_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE5: DATA11 Bit Mask */
#define JPEG_HUFFBASE5_DATA11_OFS                   16U                                          /*!< JPEG HUFFBASE5: DATA11 Bit Offset */
#define JPEG_HUFFBASE5_DATA11(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE5: DATA11 Bit Value */

 /* ===== JPEG HUFFBASE6 Register definition ===== */
#define JPEG_HUFFBASE6_DATA12_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE6: DATA12 Bit Mask */
#define JPEG_HUFFBASE6_DATA12_OFS                   0U                                          /*!< JPEG HUFFBASE6: DATA12 Bit Offset */
#define JPEG_HUFFBASE6_DATA12(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE6: DATA12 Bit Value */
#define JPEG_HUFFBASE6_DATA13_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE6: DATA13 Bit Mask */
#define JPEG_HUFFBASE6_DATA13_OFS                   16U                                          /*!< JPEG HUFFBASE6: DATA13 Bit Offset */
#define JPEG_HUFFBASE6_DATA13(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE6: DATA13 Bit Value */

 /* ===== JPEG HUFFBASE7 Register definition ===== */
#define JPEG_HUFFBASE7_DATA14_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE7: DATA14 Bit Mask */
#define JPEG_HUFFBASE7_DATA14_OFS                   0U                                          /*!< JPEG HUFFBASE7: DATA14 Bit Offset */
#define JPEG_HUFFBASE7_DATA14(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE7: DATA14 Bit Value */
#define JPEG_HUFFBASE7_DATA15_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE7: DATA15 Bit Mask */
#define JPEG_HUFFBASE7_DATA15_OFS                   16U                                          /*!< JPEG HUFFBASE7: DATA15 Bit Offset */
#define JPEG_HUFFBASE7_DATA15(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE7: DATA15 Bit Value */

 /* ===== JPEG HUFFBASE8 Register definition ===== */
#define JPEG_HUFFBASE8_DATA16_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE8: DATA16 Bit Mask */
#define JPEG_HUFFBASE8_DATA16_OFS                   0U                                          /*!< JPEG HUFFBASE8: DATA16 Bit Offset */
#define JPEG_HUFFBASE8_DATA16(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE8: DATA16 Bit Value */
#define JPEG_HUFFBASE8_DATA17_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE8: DATA17 Bit Mask */
#define JPEG_HUFFBASE8_DATA17_OFS                   16U                                          /*!< JPEG HUFFBASE8: DATA17 Bit Offset */
#define JPEG_HUFFBASE8_DATA17(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE8: DATA17 Bit Value */

 /* ===== JPEG HUFFBASE9 Register definition ===== */
#define JPEG_HUFFBASE9_DATA18_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE9: DATA18 Bit Mask */
#define JPEG_HUFFBASE9_DATA18_OFS                   0U                                          /*!< JPEG HUFFBASE9: DATA18 Bit Offset */
#define JPEG_HUFFBASE9_DATA18(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE9: DATA18 Bit Value */
#define JPEG_HUFFBASE9_DATA19_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE9: DATA19 Bit Mask */
#define JPEG_HUFFBASE9_DATA19_OFS                   16U                                          /*!< JPEG HUFFBASE9: DATA19 Bit Offset */
#define JPEG_HUFFBASE9_DATA19(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE9: DATA19 Bit Value */

 /* ===== JPEG HUFFBASE10 Register definition ===== */
#define JPEG_HUFFBASE10_DATA20_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE10: DATA20 Bit Mask */
#define JPEG_HUFFBASE10_DATA20_OFS                   0U                                          /*!< JPEG HUFFBASE10: DATA20 Bit Offset */
#define JPEG_HUFFBASE10_DATA20(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE10: DATA20 Bit Value */
#define JPEG_HUFFBASE10_DATA21_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE10: DATA21 Bit Mask */
#define JPEG_HUFFBASE10_DATA21_OFS                   16U                                          /*!< JPEG HUFFBASE10: DATA21 Bit Offset */
#define JPEG_HUFFBASE10_DATA21(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE10: DATA21 Bit Value */

 /* ===== JPEG HUFFBASE11 Register definition ===== */
#define JPEG_HUFFBASE11_DATA22_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE11: DATA22 Bit Mask */
#define JPEG_HUFFBASE11_DATA22_OFS                   0U                                          /*!< JPEG HUFFBASE11: DATA22 Bit Offset */
#define JPEG_HUFFBASE11_DATA22(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE11: DATA22 Bit Value */
#define JPEG_HUFFBASE11_DATA23_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE11: DATA23 Bit Mask */
#define JPEG_HUFFBASE11_DATA23_OFS                   16U                                          /*!< JPEG HUFFBASE11: DATA23 Bit Offset */
#define JPEG_HUFFBASE11_DATA23(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE11: DATA23 Bit Value */

 /* ===== JPEG HUFFBASE12 Register definition ===== */
#define JPEG_HUFFBASE12_DATA24_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE12: DATA24 Bit Mask */
#define JPEG_HUFFBASE12_DATA24_OFS                   0U                                          /*!< JPEG HUFFBASE12: DATA24 Bit Offset */
#define JPEG_HUFFBASE12_DATA24(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE12: DATA24 Bit Value */
#define JPEG_HUFFBASE12_DATA25_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE12: DATA25 Bit Mask */
#define JPEG_HUFFBASE12_DATA25_OFS                   16U                                          /*!< JPEG HUFFBASE12: DATA25 Bit Offset */
#define JPEG_HUFFBASE12_DATA25(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE12: DATA25 Bit Value */

 /* ===== JPEG HUFFBASE13 Register definition ===== */
#define JPEG_HUFFBASE13_DATA26_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE13: DATA26 Bit Mask */
#define JPEG_HUFFBASE13_DATA26_OFS                   0U                                          /*!< JPEG HUFFBASE13: DATA26 Bit Offset */
#define JPEG_HUFFBASE13_DATA26(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE13: DATA26 Bit Value */
#define JPEG_HUFFBASE13_DATA27_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE13: DATA27 Bit Mask */
#define JPEG_HUFFBASE13_DATA27_OFS                   16U                                          /*!< JPEG HUFFBASE13: DATA27 Bit Offset */
#define JPEG_HUFFBASE13_DATA27(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE13: DATA27 Bit Value */

 /* ===== JPEG HUFFBASE14 Register definition ===== */
#define JPEG_HUFFBASE14_DATA28_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE14: DATA28 Bit Mask */
#define JPEG_HUFFBASE14_DATA28_OFS                   0U                                          /*!< JPEG HUFFBASE14: DATA28 Bit Offset */
#define JPEG_HUFFBASE14_DATA28(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE14: DATA28 Bit Value */
#define JPEG_HUFFBASE14_DATA29_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE14: DATA29 Bit Mask */
#define JPEG_HUFFBASE14_DATA29_OFS                   16U                                          /*!< JPEG HUFFBASE14: DATA29 Bit Offset */
#define JPEG_HUFFBASE14_DATA29(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE14: DATA29 Bit Value */

 /* ===== JPEG HUFFBASE15 Register definition ===== */
#define JPEG_HUFFBASE15_DATA30_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE15: DATA30 Bit Mask */
#define JPEG_HUFFBASE15_DATA30_OFS                   0U                                          /*!< JPEG HUFFBASE15: DATA30 Bit Offset */
#define JPEG_HUFFBASE15_DATA30(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE15: DATA30 Bit Value */
#define JPEG_HUFFBASE15_DATA31_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE15: DATA31 Bit Mask */
#define JPEG_HUFFBASE15_DATA31_OFS                   16U                                          /*!< JPEG HUFFBASE15: DATA31 Bit Offset */
#define JPEG_HUFFBASE15_DATA31(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE15: DATA31 Bit Value */

 /* ===== JPEG HUFFBASE16 Register definition ===== */
#define JPEG_HUFFBASE16_DATA32_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE16: DATA32 Bit Mask */
#define JPEG_HUFFBASE16_DATA32_OFS                   0U                                          /*!< JPEG HUFFBASE16: DATA32 Bit Offset */
#define JPEG_HUFFBASE16_DATA32(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE16: DATA32 Bit Value */
#define JPEG_HUFFBASE16_DATA33_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE16: DATA33 Bit Mask */
#define JPEG_HUFFBASE16_DATA33_OFS                   16U                                          /*!< JPEG HUFFBASE16: DATA33 Bit Offset */
#define JPEG_HUFFBASE16_DATA33(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE16: DATA33 Bit Value */

 /* ===== JPEG HUFFBASE17 Register definition ===== */
#define JPEG_HUFFBASE17_DATA34_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE17: DATA34 Bit Mask */
#define JPEG_HUFFBASE17_DATA34_OFS                   0U                                          /*!< JPEG HUFFBASE17: DATA34 Bit Offset */
#define JPEG_HUFFBASE17_DATA34(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE17: DATA34 Bit Value */
#define JPEG_HUFFBASE17_DATA35_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE17: DATA35 Bit Mask */
#define JPEG_HUFFBASE17_DATA35_OFS                   16U                                          /*!< JPEG HUFFBASE17: DATA35 Bit Offset */
#define JPEG_HUFFBASE17_DATA35(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE17: DATA35 Bit Value */

 /* ===== JPEG HUFFBASE18 Register definition ===== */
#define JPEG_HUFFBASE18_DATA36_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE18: DATA36 Bit Mask */
#define JPEG_HUFFBASE18_DATA36_OFS                   0U                                          /*!< JPEG HUFFBASE18: DATA36 Bit Offset */
#define JPEG_HUFFBASE18_DATA36(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE18: DATA36 Bit Value */
#define JPEG_HUFFBASE18_DATA37_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE18: DATA37 Bit Mask */
#define JPEG_HUFFBASE18_DATA37_OFS                   16U                                          /*!< JPEG HUFFBASE18: DATA37 Bit Offset */
#define JPEG_HUFFBASE18_DATA37(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE18: DATA37 Bit Value */

 /* ===== JPEG HUFFBASE19 Register definition ===== */
#define JPEG_HUFFBASE19_DATA38_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE19: DATA38 Bit Mask */
#define JPEG_HUFFBASE19_DATA38_OFS                   0U                                          /*!< JPEG HUFFBASE19: DATA38 Bit Offset */
#define JPEG_HUFFBASE19_DATA38(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE19: DATA38 Bit Value */
#define JPEG_HUFFBASE19_DATA39_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE19: DATA39 Bit Mask */
#define JPEG_HUFFBASE19_DATA39_OFS                   16U                                          /*!< JPEG HUFFBASE19: DATA39 Bit Offset */
#define JPEG_HUFFBASE19_DATA39(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE19: DATA39 Bit Value */

 /* ===== JPEG HUFFBASE20 Register definition ===== */
#define JPEG_HUFFBASE20_DATA40_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE20: DATA40 Bit Mask */
#define JPEG_HUFFBASE20_DATA40_OFS                   0U                                          /*!< JPEG HUFFBASE20: DATA40 Bit Offset */
#define JPEG_HUFFBASE20_DATA40(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE20: DATA40 Bit Value */
#define JPEG_HUFFBASE20_DATA41_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE20: DATA41 Bit Mask */
#define JPEG_HUFFBASE20_DATA41_OFS                   16U                                          /*!< JPEG HUFFBASE20: DATA41 Bit Offset */
#define JPEG_HUFFBASE20_DATA41(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE20: DATA41 Bit Value */

 /* ===== JPEG HUFFBASE21 Register definition ===== */
#define JPEG_HUFFBASE21_DATA42_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE21: DATA42 Bit Mask */
#define JPEG_HUFFBASE21_DATA42_OFS                   0U                                          /*!< JPEG HUFFBASE21: DATA42 Bit Offset */
#define JPEG_HUFFBASE21_DATA42(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE21: DATA42 Bit Value */
#define JPEG_HUFFBASE21_DATA43_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE21: DATA43 Bit Mask */
#define JPEG_HUFFBASE21_DATA43_OFS                   16U                                          /*!< JPEG HUFFBASE21: DATA43 Bit Offset */
#define JPEG_HUFFBASE21_DATA43(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE21: DATA43 Bit Value */

 /* ===== JPEG HUFFBASE22 Register definition ===== */
#define JPEG_HUFFBASE22_DATA44_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE22: DATA44 Bit Mask */
#define JPEG_HUFFBASE22_DATA44_OFS                   0U                                          /*!< JPEG HUFFBASE22: DATA44 Bit Offset */
#define JPEG_HUFFBASE22_DATA44(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE22: DATA44 Bit Value */
#define JPEG_HUFFBASE22_DATA45_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE22: DATA45 Bit Mask */
#define JPEG_HUFFBASE22_DATA45_OFS                   16U                                          /*!< JPEG HUFFBASE22: DATA45 Bit Offset */
#define JPEG_HUFFBASE22_DATA45(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE22: DATA45 Bit Value */

 /* ===== JPEG HUFFBASE23 Register definition ===== */
#define JPEG_HUFFBASE23_DATA46_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE23: DATA46 Bit Mask */
#define JPEG_HUFFBASE23_DATA46_OFS                   0U                                          /*!< JPEG HUFFBASE23: DATA46 Bit Offset */
#define JPEG_HUFFBASE23_DATA46(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE23: DATA46 Bit Value */
#define JPEG_HUFFBASE23_DATA47_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE23: DATA47 Bit Mask */
#define JPEG_HUFFBASE23_DATA47_OFS                   16U                                          /*!< JPEG HUFFBASE23: DATA47 Bit Offset */
#define JPEG_HUFFBASE23_DATA47(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE23: DATA47 Bit Value */

 /* ===== JPEG HUFFBASE24 Register definition ===== */
#define JPEG_HUFFBASE24_DATA48_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE24: DATA48 Bit Mask */
#define JPEG_HUFFBASE24_DATA48_OFS                   0U                                          /*!< JPEG HUFFBASE24: DATA48 Bit Offset */
#define JPEG_HUFFBASE24_DATA48(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE24: DATA48 Bit Value */
#define JPEG_HUFFBASE24_DATA49_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE24: DATA49 Bit Mask */
#define JPEG_HUFFBASE24_DATA49_OFS                   16U                                          /*!< JPEG HUFFBASE24: DATA49 Bit Offset */
#define JPEG_HUFFBASE24_DATA49(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE24: DATA49 Bit Value */

 /* ===== JPEG HUFFBASE25 Register definition ===== */
#define JPEG_HUFFBASE25_DATA50_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE25: DATA50 Bit Mask */
#define JPEG_HUFFBASE25_DATA50_OFS                   0U                                          /*!< JPEG HUFFBASE25: DATA50 Bit Offset */
#define JPEG_HUFFBASE25_DATA50(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE25: DATA50 Bit Value */
#define JPEG_HUFFBASE25_DATA51_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE25: DATA51 Bit Mask */
#define JPEG_HUFFBASE25_DATA51_OFS                   16U                                          /*!< JPEG HUFFBASE25: DATA51 Bit Offset */
#define JPEG_HUFFBASE25_DATA51(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE25: DATA51 Bit Value */

 /* ===== JPEG HUFFBASE26 Register definition ===== */
#define JPEG_HUFFBASE26_DATA52_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE26: DATA52 Bit Mask */
#define JPEG_HUFFBASE26_DATA52_OFS                   0U                                          /*!< JPEG HUFFBASE26: DATA52 Bit Offset */
#define JPEG_HUFFBASE26_DATA52(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE26: DATA52 Bit Value */
#define JPEG_HUFFBASE26_DATA53_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE26: DATA53 Bit Mask */
#define JPEG_HUFFBASE26_DATA53_OFS                   16U                                          /*!< JPEG HUFFBASE26: DATA53 Bit Offset */
#define JPEG_HUFFBASE26_DATA53(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE26: DATA53 Bit Value */

 /* ===== JPEG HUFFBASE27 Register definition ===== */
#define JPEG_HUFFBASE27_DATA54_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE27: DATA54 Bit Mask */
#define JPEG_HUFFBASE27_DATA54_OFS                   0U                                          /*!< JPEG HUFFBASE27: DATA54 Bit Offset */
#define JPEG_HUFFBASE27_DATA54(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE27: DATA54 Bit Value */
#define JPEG_HUFFBASE27_DATA55_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE27: DATA55 Bit Mask */
#define JPEG_HUFFBASE27_DATA55_OFS                   16U                                          /*!< JPEG HUFFBASE27: DATA55 Bit Offset */
#define JPEG_HUFFBASE27_DATA55(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE27: DATA55 Bit Value */

 /* ===== JPEG HUFFBASE28 Register definition ===== */
#define JPEG_HUFFBASE28_DATA56_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE28: DATA56 Bit Mask */
#define JPEG_HUFFBASE28_DATA56_OFS                   0U                                          /*!< JPEG HUFFBASE28: DATA56 Bit Offset */
#define JPEG_HUFFBASE28_DATA56(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE28: DATA56 Bit Value */
#define JPEG_HUFFBASE28_DATA57_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE28: DATA57 Bit Mask */
#define JPEG_HUFFBASE28_DATA57_OFS                   16U                                          /*!< JPEG HUFFBASE28: DATA57 Bit Offset */
#define JPEG_HUFFBASE28_DATA57(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE28: DATA57 Bit Value */

 /* ===== JPEG HUFFBASE29 Register definition ===== */
#define JPEG_HUFFBASE29_DATA58_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE29: DATA58 Bit Mask */
#define JPEG_HUFFBASE29_DATA58_OFS                   0U                                          /*!< JPEG HUFFBASE29: DATA58 Bit Offset */
#define JPEG_HUFFBASE29_DATA58(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE29: DATA58 Bit Value */
#define JPEG_HUFFBASE29_DATA59_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE29: DATA59 Bit Mask */
#define JPEG_HUFFBASE29_DATA59_OFS                   16U                                          /*!< JPEG HUFFBASE29: DATA59 Bit Offset */
#define JPEG_HUFFBASE29_DATA59(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE29: DATA59 Bit Value */

 /* ===== JPEG HUFFBASE30 Register definition ===== */
#define JPEG_HUFFBASE30_DATA60_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE30: DATA60 Bit Mask */
#define JPEG_HUFFBASE30_DATA60_OFS                   0U                                          /*!< JPEG HUFFBASE30: DATA60 Bit Offset */
#define JPEG_HUFFBASE30_DATA60(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE30: DATA60 Bit Value */
#define JPEG_HUFFBASE30_DATA61_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE30: DATA61 Bit Mask */
#define JPEG_HUFFBASE30_DATA61_OFS                   16U                                          /*!< JPEG HUFFBASE30: DATA61 Bit Offset */
#define JPEG_HUFFBASE30_DATA61(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE30: DATA61 Bit Value */

 /* ===== JPEG HUFFBASE31 Register definition ===== */
#define JPEG_HUFFBASE31_DATA62_MASK                  BITS(0,11)                                   /*!< JPEG HUFFBASE31: DATA62 Bit Mask */
#define JPEG_HUFFBASE31_DATA62_OFS                   0U                                          /*!< JPEG HUFFBASE31: DATA62 Bit Offset */
#define JPEG_HUFFBASE31_DATA62(regval)               (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFBASE31: DATA62 Bit Value */
#define JPEG_HUFFBASE31_DATA63_MASK                  BITS(16,27)                                   /*!< JPEG HUFFBASE31: DATA63 Bit Mask */
#define JPEG_HUFFBASE31_DATA63_OFS                   16U                                          /*!< JPEG HUFFBASE31: DATA63 Bit Offset */
#define JPEG_HUFFBASE31_DATA63(regval)               (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFBASE31: DATA63 Bit Value */

 /* ===== JPEG HUFFSYMB0 Register definition ===== */
#define JPEG_HUFFSYMB0_DATA0_MASK                   BITS(0,7)                                   /*!< JPEG HUFFSYMB0: DATA0 Bit Mask */
#define JPEG_HUFFSYMB0_DATA0_OFS                    0U                                          /*!< JPEG HUFFSYMB0: DATA0 Bit Offset */
#define JPEG_HUFFSYMB0_DATA0(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB0: DATA0 Bit Value */
#define JPEG_HUFFSYMB0_DATA1_MASK                   BITS(8,15)                                   /*!< JPEG HUFFSYMB0: DATA1 Bit Mask */
#define JPEG_HUFFSYMB0_DATA1_OFS                    8U                                          /*!< JPEG HUFFSYMB0: DATA1 Bit Offset */
#define JPEG_HUFFSYMB0_DATA1(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB0: DATA1 Bit Value */
#define JPEG_HUFFSYMB0_DATA2_MASK                   BITS(16,23)                                   /*!< JPEG HUFFSYMB0: DATA2 Bit Mask */
#define JPEG_HUFFSYMB0_DATA2_OFS                    16U                                          /*!< JPEG HUFFSYMB0: DATA2 Bit Offset */
#define JPEG_HUFFSYMB0_DATA2(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB0: DATA2 Bit Value */
#define JPEG_HUFFSYMB0_DATA3_MASK                   BITS(24,31)                                   /*!< JPEG HUFFSYMB0: DATA3 Bit Mask */
#define JPEG_HUFFSYMB0_DATA3_OFS                    24U                                          /*!< JPEG HUFFSYMB0: DATA3 Bit Offset */
#define JPEG_HUFFSYMB0_DATA3(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB0: DATA3 Bit Value */

 /* ===== JPEG HUFFSYMB1 Register definition ===== */
#define JPEG_HUFFSYMB1_DATA4_MASK                   BITS(0,7)                                   /*!< JPEG HUFFSYMB1: DATA4 Bit Mask */
#define JPEG_HUFFSYMB1_DATA4_OFS                    0U                                          /*!< JPEG HUFFSYMB1: DATA4 Bit Offset */
#define JPEG_HUFFSYMB1_DATA4(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB1: DATA4 Bit Value */
#define JPEG_HUFFSYMB1_DATA5_MASK                   BITS(8,15)                                   /*!< JPEG HUFFSYMB1: DATA5 Bit Mask */
#define JPEG_HUFFSYMB1_DATA5_OFS                    8U                                          /*!< JPEG HUFFSYMB1: DATA5 Bit Offset */
#define JPEG_HUFFSYMB1_DATA5(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB1: DATA5 Bit Value */
#define JPEG_HUFFSYMB1_DATA6_MASK                   BITS(16,23)                                   /*!< JPEG HUFFSYMB1: DATA6 Bit Mask */
#define JPEG_HUFFSYMB1_DATA6_OFS                    16U                                          /*!< JPEG HUFFSYMB1: DATA6 Bit Offset */
#define JPEG_HUFFSYMB1_DATA6(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB1: DATA6 Bit Value */
#define JPEG_HUFFSYMB1_DATA7_MASK                   BITS(24,31)                                   /*!< JPEG HUFFSYMB1: DATA7 Bit Mask */
#define JPEG_HUFFSYMB1_DATA7_OFS                    24U                                          /*!< JPEG HUFFSYMB1: DATA7 Bit Offset */
#define JPEG_HUFFSYMB1_DATA7(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB1: DATA7 Bit Value */

 /* ===== JPEG HUFFSYMB2 Register definition ===== */
#define JPEG_HUFFSYMB2_DATA8_MASK                   BITS(0,7)                                   /*!< JPEG HUFFSYMB2: DATA8 Bit Mask */
#define JPEG_HUFFSYMB2_DATA8_OFS                    0U                                          /*!< JPEG HUFFSYMB2: DATA8 Bit Offset */
#define JPEG_HUFFSYMB2_DATA8(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB2: DATA8 Bit Value */
#define JPEG_HUFFSYMB2_DATA9_MASK                   BITS(8,15)                                   /*!< JPEG HUFFSYMB2: DATA9 Bit Mask */
#define JPEG_HUFFSYMB2_DATA9_OFS                    8U                                          /*!< JPEG HUFFSYMB2: DATA9 Bit Offset */
#define JPEG_HUFFSYMB2_DATA9(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB2: DATA9 Bit Value */
#define JPEG_HUFFSYMB2_DATA10_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB2: DATA10 Bit Mask */
#define JPEG_HUFFSYMB2_DATA10_OFS                   16U                                          /*!< JPEG HUFFSYMB2: DATA10 Bit Offset */
#define JPEG_HUFFSYMB2_DATA10(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB2: DATA10 Bit Value */
#define JPEG_HUFFSYMB2_DATA11_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB2: DATA11 Bit Mask */
#define JPEG_HUFFSYMB2_DATA11_OFS                   24U                                          /*!< JPEG HUFFSYMB2: DATA11 Bit Offset */
#define JPEG_HUFFSYMB2_DATA11(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB2: DATA11 Bit Value */

 /* ===== JPEG HUFFSYMB3 Register definition ===== */
#define JPEG_HUFFSYMB3_DATA12_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB3: DATA12 Bit Mask */
#define JPEG_HUFFSYMB3_DATA12_OFS                   0U                                          /*!< JPEG HUFFSYMB3: DATA12 Bit Offset */
#define JPEG_HUFFSYMB3_DATA12(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB3: DATA12 Bit Value */
#define JPEG_HUFFSYMB3_DATA13_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB3: DATA13 Bit Mask */
#define JPEG_HUFFSYMB3_DATA13_OFS                   8U                                          /*!< JPEG HUFFSYMB3: DATA13 Bit Offset */
#define JPEG_HUFFSYMB3_DATA13(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB3: DATA13 Bit Value */
#define JPEG_HUFFSYMB3_DATA14_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB3: DATA14 Bit Mask */
#define JPEG_HUFFSYMB3_DATA14_OFS                   16U                                          /*!< JPEG HUFFSYMB3: DATA14 Bit Offset */
#define JPEG_HUFFSYMB3_DATA14(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB3: DATA14 Bit Value */
#define JPEG_HUFFSYMB3_DATA15_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB3: DATA15 Bit Mask */
#define JPEG_HUFFSYMB3_DATA15_OFS                   24U                                          /*!< JPEG HUFFSYMB3: DATA15 Bit Offset */
#define JPEG_HUFFSYMB3_DATA15(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB3: DATA15 Bit Value */

 /* ===== JPEG HUFFSYMB4 Register definition ===== */
#define JPEG_HUFFSYMB4_DATA16_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB4: DATA16 Bit Mask */
#define JPEG_HUFFSYMB4_DATA16_OFS                   0U                                          /*!< JPEG HUFFSYMB4: DATA16 Bit Offset */
#define JPEG_HUFFSYMB4_DATA16(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB4: DATA16 Bit Value */
#define JPEG_HUFFSYMB4_DATA17_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB4: DATA17 Bit Mask */
#define JPEG_HUFFSYMB4_DATA17_OFS                   8U                                          /*!< JPEG HUFFSYMB4: DATA17 Bit Offset */
#define JPEG_HUFFSYMB4_DATA17(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB4: DATA17 Bit Value */
#define JPEG_HUFFSYMB4_DATA18_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB4: DATA18 Bit Mask */
#define JPEG_HUFFSYMB4_DATA18_OFS                   16U                                          /*!< JPEG HUFFSYMB4: DATA18 Bit Offset */
#define JPEG_HUFFSYMB4_DATA18(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB4: DATA18 Bit Value */
#define JPEG_HUFFSYMB4_DATA19_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB4: DATA19 Bit Mask */
#define JPEG_HUFFSYMB4_DATA19_OFS                   24U                                          /*!< JPEG HUFFSYMB4: DATA19 Bit Offset */
#define JPEG_HUFFSYMB4_DATA19(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB4: DATA19 Bit Value */

 /* ===== JPEG HUFFSYMB5 Register definition ===== */
#define JPEG_HUFFSYMB5_DATA20_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB5: DATA20 Bit Mask */
#define JPEG_HUFFSYMB5_DATA20_OFS                   0U                                          /*!< JPEG HUFFSYMB5: DATA20 Bit Offset */
#define JPEG_HUFFSYMB5_DATA20(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB5: DATA20 Bit Value */
#define JPEG_HUFFSYMB5_DATA21_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB5: DATA21 Bit Mask */
#define JPEG_HUFFSYMB5_DATA21_OFS                   8U                                          /*!< JPEG HUFFSYMB5: DATA21 Bit Offset */
#define JPEG_HUFFSYMB5_DATA21(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB5: DATA21 Bit Value */
#define JPEG_HUFFSYMB5_DATA22_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB5: DATA22 Bit Mask */
#define JPEG_HUFFSYMB5_DATA22_OFS                   16U                                          /*!< JPEG HUFFSYMB5: DATA22 Bit Offset */
#define JPEG_HUFFSYMB5_DATA22(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB5: DATA22 Bit Value */
#define JPEG_HUFFSYMB5_DATA23_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB5: DATA23 Bit Mask */
#define JPEG_HUFFSYMB5_DATA23_OFS                   24U                                          /*!< JPEG HUFFSYMB5: DATA23 Bit Offset */
#define JPEG_HUFFSYMB5_DATA23(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB5: DATA23 Bit Value */

 /* ===== JPEG HUFFSYMB6 Register definition ===== */
#define JPEG_HUFFSYMB6_DATA24_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB6: DATA24 Bit Mask */
#define JPEG_HUFFSYMB6_DATA24_OFS                   0U                                          /*!< JPEG HUFFSYMB6: DATA24 Bit Offset */
#define JPEG_HUFFSYMB6_DATA24(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB6: DATA24 Bit Value */
#define JPEG_HUFFSYMB6_DATA25_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB6: DATA25 Bit Mask */
#define JPEG_HUFFSYMB6_DATA25_OFS                   8U                                          /*!< JPEG HUFFSYMB6: DATA25 Bit Offset */
#define JPEG_HUFFSYMB6_DATA25(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB6: DATA25 Bit Value */
#define JPEG_HUFFSYMB6_DATA26_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB6: DATA26 Bit Mask */
#define JPEG_HUFFSYMB6_DATA26_OFS                   16U                                          /*!< JPEG HUFFSYMB6: DATA26 Bit Offset */
#define JPEG_HUFFSYMB6_DATA26(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB6: DATA26 Bit Value */
#define JPEG_HUFFSYMB6_DATA27_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB6: DATA27 Bit Mask */
#define JPEG_HUFFSYMB6_DATA27_OFS                   24U                                          /*!< JPEG HUFFSYMB6: DATA27 Bit Offset */
#define JPEG_HUFFSYMB6_DATA27(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB6: DATA27 Bit Value */

 /* ===== JPEG HUFFSYMB7 Register definition ===== */
#define JPEG_HUFFSYMB7_DATA28_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB7: DATA28 Bit Mask */
#define JPEG_HUFFSYMB7_DATA28_OFS                   0U                                          /*!< JPEG HUFFSYMB7: DATA28 Bit Offset */
#define JPEG_HUFFSYMB7_DATA28(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB7: DATA28 Bit Value */
#define JPEG_HUFFSYMB7_DATA29_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB7: DATA29 Bit Mask */
#define JPEG_HUFFSYMB7_DATA29_OFS                   8U                                          /*!< JPEG HUFFSYMB7: DATA29 Bit Offset */
#define JPEG_HUFFSYMB7_DATA29(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB7: DATA29 Bit Value */
#define JPEG_HUFFSYMB7_DATA30_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB7: DATA30 Bit Mask */
#define JPEG_HUFFSYMB7_DATA30_OFS                   16U                                          /*!< JPEG HUFFSYMB7: DATA30 Bit Offset */
#define JPEG_HUFFSYMB7_DATA30(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB7: DATA30 Bit Value */
#define JPEG_HUFFSYMB7_DATA31_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB7: DATA31 Bit Mask */
#define JPEG_HUFFSYMB7_DATA31_OFS                   24U                                          /*!< JPEG HUFFSYMB7: DATA31 Bit Offset */
#define JPEG_HUFFSYMB7_DATA31(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB7: DATA31 Bit Value */

 /* ===== JPEG HUFFSYMB8 Register definition ===== */
#define JPEG_HUFFSYMB8_DATA32_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB8: DATA32 Bit Mask */
#define JPEG_HUFFSYMB8_DATA32_OFS                   0U                                          /*!< JPEG HUFFSYMB8: DATA32 Bit Offset */
#define JPEG_HUFFSYMB8_DATA32(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB8: DATA32 Bit Value */
#define JPEG_HUFFSYMB8_DATA33_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB8: DATA33 Bit Mask */
#define JPEG_HUFFSYMB8_DATA33_OFS                   8U                                          /*!< JPEG HUFFSYMB8: DATA33 Bit Offset */
#define JPEG_HUFFSYMB8_DATA33(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB8: DATA33 Bit Value */
#define JPEG_HUFFSYMB8_DATA34_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB8: DATA34 Bit Mask */
#define JPEG_HUFFSYMB8_DATA34_OFS                   16U                                          /*!< JPEG HUFFSYMB8: DATA34 Bit Offset */
#define JPEG_HUFFSYMB8_DATA34(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB8: DATA34 Bit Value */
#define JPEG_HUFFSYMB8_DATA35_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB8: DATA35 Bit Mask */
#define JPEG_HUFFSYMB8_DATA35_OFS                   24U                                          /*!< JPEG HUFFSYMB8: DATA35 Bit Offset */
#define JPEG_HUFFSYMB8_DATA35(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB8: DATA35 Bit Value */

 /* ===== JPEG HUFFSYMB9 Register definition ===== */
#define JPEG_HUFFSYMB9_DATA36_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB9: DATA36 Bit Mask */
#define JPEG_HUFFSYMB9_DATA36_OFS                   0U                                          /*!< JPEG HUFFSYMB9: DATA36 Bit Offset */
#define JPEG_HUFFSYMB9_DATA36(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB9: DATA36 Bit Value */
#define JPEG_HUFFSYMB9_DATA37_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB9: DATA37 Bit Mask */
#define JPEG_HUFFSYMB9_DATA37_OFS                   8U                                          /*!< JPEG HUFFSYMB9: DATA37 Bit Offset */
#define JPEG_HUFFSYMB9_DATA37(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB9: DATA37 Bit Value */
#define JPEG_HUFFSYMB9_DATA38_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB9: DATA38 Bit Mask */
#define JPEG_HUFFSYMB9_DATA38_OFS                   16U                                          /*!< JPEG HUFFSYMB9: DATA38 Bit Offset */
#define JPEG_HUFFSYMB9_DATA38(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB9: DATA38 Bit Value */
#define JPEG_HUFFSYMB9_DATA39_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB9: DATA39 Bit Mask */
#define JPEG_HUFFSYMB9_DATA39_OFS                   24U                                          /*!< JPEG HUFFSYMB9: DATA39 Bit Offset */
#define JPEG_HUFFSYMB9_DATA39(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB9: DATA39 Bit Value */

 /* ===== JPEG HUFFSYMB10 Register definition ===== */
#define JPEG_HUFFSYMB10_DATA40_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB10: DATA40 Bit Mask */
#define JPEG_HUFFSYMB10_DATA40_OFS                   0U                                          /*!< JPEG HUFFSYMB10: DATA40 Bit Offset */
#define JPEG_HUFFSYMB10_DATA40(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB10: DATA40 Bit Value */
#define JPEG_HUFFSYMB10_DATA41_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB10: DATA41 Bit Mask */
#define JPEG_HUFFSYMB10_DATA41_OFS                   8U                                          /*!< JPEG HUFFSYMB10: DATA41 Bit Offset */
#define JPEG_HUFFSYMB10_DATA41(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB10: DATA41 Bit Value */
#define JPEG_HUFFSYMB10_DATA42_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB10: DATA42 Bit Mask */
#define JPEG_HUFFSYMB10_DATA42_OFS                   16U                                          /*!< JPEG HUFFSYMB10: DATA42 Bit Offset */
#define JPEG_HUFFSYMB10_DATA42(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB10: DATA42 Bit Value */
#define JPEG_HUFFSYMB10_DATA43_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB10: DATA43 Bit Mask */
#define JPEG_HUFFSYMB10_DATA43_OFS                   24U                                          /*!< JPEG HUFFSYMB10: DATA43 Bit Offset */
#define JPEG_HUFFSYMB10_DATA43(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB10: DATA43 Bit Value */

 /* ===== JPEG HUFFSYMB11 Register definition ===== */
#define JPEG_HUFFSYMB11_DATA44_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB11: DATA44 Bit Mask */
#define JPEG_HUFFSYMB11_DATA44_OFS                   0U                                          /*!< JPEG HUFFSYMB11: DATA44 Bit Offset */
#define JPEG_HUFFSYMB11_DATA44(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB11: DATA44 Bit Value */
#define JPEG_HUFFSYMB11_DATA45_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB11: DATA45 Bit Mask */
#define JPEG_HUFFSYMB11_DATA45_OFS                   8U                                          /*!< JPEG HUFFSYMB11: DATA45 Bit Offset */
#define JPEG_HUFFSYMB11_DATA45(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB11: DATA45 Bit Value */
#define JPEG_HUFFSYMB11_DATA46_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB11: DATA46 Bit Mask */
#define JPEG_HUFFSYMB11_DATA46_OFS                   16U                                          /*!< JPEG HUFFSYMB11: DATA46 Bit Offset */
#define JPEG_HUFFSYMB11_DATA46(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB11: DATA46 Bit Value */
#define JPEG_HUFFSYMB11_DATA47_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB11: DATA47 Bit Mask */
#define JPEG_HUFFSYMB11_DATA47_OFS                   24U                                          /*!< JPEG HUFFSYMB11: DATA47 Bit Offset */
#define JPEG_HUFFSYMB11_DATA47(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB11: DATA47 Bit Value */

 /* ===== JPEG HUFFSYMB12 Register definition ===== */
#define JPEG_HUFFSYMB12_DATA48_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB12: DATA48 Bit Mask */
#define JPEG_HUFFSYMB12_DATA48_OFS                   0U                                          /*!< JPEG HUFFSYMB12: DATA48 Bit Offset */
#define JPEG_HUFFSYMB12_DATA48(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB12: DATA48 Bit Value */
#define JPEG_HUFFSYMB12_DATA49_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB12: DATA49 Bit Mask */
#define JPEG_HUFFSYMB12_DATA49_OFS                   8U                                          /*!< JPEG HUFFSYMB12: DATA49 Bit Offset */
#define JPEG_HUFFSYMB12_DATA49(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB12: DATA49 Bit Value */
#define JPEG_HUFFSYMB12_DATA50_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB12: DATA50 Bit Mask */
#define JPEG_HUFFSYMB12_DATA50_OFS                   16U                                          /*!< JPEG HUFFSYMB12: DATA50 Bit Offset */
#define JPEG_HUFFSYMB12_DATA50(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB12: DATA50 Bit Value */
#define JPEG_HUFFSYMB12_DATA51_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB12: DATA51 Bit Mask */
#define JPEG_HUFFSYMB12_DATA51_OFS                   24U                                          /*!< JPEG HUFFSYMB12: DATA51 Bit Offset */
#define JPEG_HUFFSYMB12_DATA51(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB12: DATA51 Bit Value */

 /* ===== JPEG HUFFSYMB13 Register definition ===== */
#define JPEG_HUFFSYMB13_DATA52_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB13: DATA52 Bit Mask */
#define JPEG_HUFFSYMB13_DATA52_OFS                   0U                                          /*!< JPEG HUFFSYMB13: DATA52 Bit Offset */
#define JPEG_HUFFSYMB13_DATA52(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB13: DATA52 Bit Value */
#define JPEG_HUFFSYMB13_DATA53_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB13: DATA53 Bit Mask */
#define JPEG_HUFFSYMB13_DATA53_OFS                   8U                                          /*!< JPEG HUFFSYMB13: DATA53 Bit Offset */
#define JPEG_HUFFSYMB13_DATA53(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB13: DATA53 Bit Value */
#define JPEG_HUFFSYMB13_DATA54_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB13: DATA54 Bit Mask */
#define JPEG_HUFFSYMB13_DATA54_OFS                   16U                                          /*!< JPEG HUFFSYMB13: DATA54 Bit Offset */
#define JPEG_HUFFSYMB13_DATA54(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB13: DATA54 Bit Value */
#define JPEG_HUFFSYMB13_DATA55_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB13: DATA55 Bit Mask */
#define JPEG_HUFFSYMB13_DATA55_OFS                   24U                                          /*!< JPEG HUFFSYMB13: DATA55 Bit Offset */
#define JPEG_HUFFSYMB13_DATA55(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB13: DATA55 Bit Value */

 /* ===== JPEG HUFFSYMB14 Register definition ===== */
#define JPEG_HUFFSYMB14_DATA56_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB14: DATA56 Bit Mask */
#define JPEG_HUFFSYMB14_DATA56_OFS                   0U                                          /*!< JPEG HUFFSYMB14: DATA56 Bit Offset */
#define JPEG_HUFFSYMB14_DATA56(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB14: DATA56 Bit Value */
#define JPEG_HUFFSYMB14_DATA57_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB14: DATA57 Bit Mask */
#define JPEG_HUFFSYMB14_DATA57_OFS                   8U                                          /*!< JPEG HUFFSYMB14: DATA57 Bit Offset */
#define JPEG_HUFFSYMB14_DATA57(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB14: DATA57 Bit Value */
#define JPEG_HUFFSYMB14_DATA58_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB14: DATA58 Bit Mask */
#define JPEG_HUFFSYMB14_DATA58_OFS                   16U                                          /*!< JPEG HUFFSYMB14: DATA58 Bit Offset */
#define JPEG_HUFFSYMB14_DATA58(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB14: DATA58 Bit Value */
#define JPEG_HUFFSYMB14_DATA59_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB14: DATA59 Bit Mask */
#define JPEG_HUFFSYMB14_DATA59_OFS                   24U                                          /*!< JPEG HUFFSYMB14: DATA59 Bit Offset */
#define JPEG_HUFFSYMB14_DATA59(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB14: DATA59 Bit Value */

 /* ===== JPEG HUFFSYMB15 Register definition ===== */
#define JPEG_HUFFSYMB15_DATA60_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB15: DATA60 Bit Mask */
#define JPEG_HUFFSYMB15_DATA60_OFS                   0U                                          /*!< JPEG HUFFSYMB15: DATA60 Bit Offset */
#define JPEG_HUFFSYMB15_DATA60(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB15: DATA60 Bit Value */
#define JPEG_HUFFSYMB15_DATA61_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB15: DATA61 Bit Mask */
#define JPEG_HUFFSYMB15_DATA61_OFS                   8U                                          /*!< JPEG HUFFSYMB15: DATA61 Bit Offset */
#define JPEG_HUFFSYMB15_DATA61(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB15: DATA61 Bit Value */
#define JPEG_HUFFSYMB15_DATA62_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB15: DATA62 Bit Mask */
#define JPEG_HUFFSYMB15_DATA62_OFS                   16U                                          /*!< JPEG HUFFSYMB15: DATA62 Bit Offset */
#define JPEG_HUFFSYMB15_DATA62(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB15: DATA62 Bit Value */
#define JPEG_HUFFSYMB15_DATA63_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB15: DATA63 Bit Mask */
#define JPEG_HUFFSYMB15_DATA63_OFS                   24U                                          /*!< JPEG HUFFSYMB15: DATA63 Bit Offset */
#define JPEG_HUFFSYMB15_DATA63(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB15: DATA63 Bit Value */

 /* ===== JPEG HUFFSYMB16 Register definition ===== */
#define JPEG_HUFFSYMB16_DATA64_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB16: DATA64 Bit Mask */
#define JPEG_HUFFSYMB16_DATA64_OFS                   0U                                          /*!< JPEG HUFFSYMB16: DATA64 Bit Offset */
#define JPEG_HUFFSYMB16_DATA64(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB16: DATA64 Bit Value */
#define JPEG_HUFFSYMB16_DATA65_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB16: DATA65 Bit Mask */
#define JPEG_HUFFSYMB16_DATA65_OFS                   8U                                          /*!< JPEG HUFFSYMB16: DATA65 Bit Offset */
#define JPEG_HUFFSYMB16_DATA65(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB16: DATA65 Bit Value */
#define JPEG_HUFFSYMB16_DATA66_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB16: DATA66 Bit Mask */
#define JPEG_HUFFSYMB16_DATA66_OFS                   16U                                          /*!< JPEG HUFFSYMB16: DATA66 Bit Offset */
#define JPEG_HUFFSYMB16_DATA66(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB16: DATA66 Bit Value */
#define JPEG_HUFFSYMB16_DATA67_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB16: DATA67 Bit Mask */
#define JPEG_HUFFSYMB16_DATA67_OFS                   24U                                          /*!< JPEG HUFFSYMB16: DATA67 Bit Offset */
#define JPEG_HUFFSYMB16_DATA67(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB16: DATA67 Bit Value */

 /* ===== JPEG HUFFSYMB17 Register definition ===== */
#define JPEG_HUFFSYMB17_DATA68_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB17: DATA68 Bit Mask */
#define JPEG_HUFFSYMB17_DATA68_OFS                   0U                                          /*!< JPEG HUFFSYMB17: DATA68 Bit Offset */
#define JPEG_HUFFSYMB17_DATA68(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB17: DATA68 Bit Value */
#define JPEG_HUFFSYMB17_DATA69_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB17: DATA69 Bit Mask */
#define JPEG_HUFFSYMB17_DATA69_OFS                   8U                                          /*!< JPEG HUFFSYMB17: DATA69 Bit Offset */
#define JPEG_HUFFSYMB17_DATA69(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB17: DATA69 Bit Value */
#define JPEG_HUFFSYMB17_DATA70_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB17: DATA70 Bit Mask */
#define JPEG_HUFFSYMB17_DATA70_OFS                   16U                                          /*!< JPEG HUFFSYMB17: DATA70 Bit Offset */
#define JPEG_HUFFSYMB17_DATA70(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB17: DATA70 Bit Value */
#define JPEG_HUFFSYMB17_DATA71_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB17: DATA71 Bit Mask */
#define JPEG_HUFFSYMB17_DATA71_OFS                   24U                                          /*!< JPEG HUFFSYMB17: DATA71 Bit Offset */
#define JPEG_HUFFSYMB17_DATA71(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB17: DATA71 Bit Value */

 /* ===== JPEG HUFFSYMB18 Register definition ===== */
#define JPEG_HUFFSYMB18_DATA72_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB18: DATA72 Bit Mask */
#define JPEG_HUFFSYMB18_DATA72_OFS                   0U                                          /*!< JPEG HUFFSYMB18: DATA72 Bit Offset */
#define JPEG_HUFFSYMB18_DATA72(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB18: DATA72 Bit Value */
#define JPEG_HUFFSYMB18_DATA73_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB18: DATA73 Bit Mask */
#define JPEG_HUFFSYMB18_DATA73_OFS                   8U                                          /*!< JPEG HUFFSYMB18: DATA73 Bit Offset */
#define JPEG_HUFFSYMB18_DATA73(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB18: DATA73 Bit Value */
#define JPEG_HUFFSYMB18_DATA74_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB18: DATA74 Bit Mask */
#define JPEG_HUFFSYMB18_DATA74_OFS                   16U                                          /*!< JPEG HUFFSYMB18: DATA74 Bit Offset */
#define JPEG_HUFFSYMB18_DATA74(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB18: DATA74 Bit Value */
#define JPEG_HUFFSYMB18_DATA75_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB18: DATA75 Bit Mask */
#define JPEG_HUFFSYMB18_DATA75_OFS                   24U                                          /*!< JPEG HUFFSYMB18: DATA75 Bit Offset */
#define JPEG_HUFFSYMB18_DATA75(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB18: DATA75 Bit Value */

 /* ===== JPEG HUFFSYMB19 Register definition ===== */
#define JPEG_HUFFSYMB19_DATA76_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB19: DATA76 Bit Mask */
#define JPEG_HUFFSYMB19_DATA76_OFS                   0U                                          /*!< JPEG HUFFSYMB19: DATA76 Bit Offset */
#define JPEG_HUFFSYMB19_DATA76(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB19: DATA76 Bit Value */
#define JPEG_HUFFSYMB19_DATA77_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB19: DATA77 Bit Mask */
#define JPEG_HUFFSYMB19_DATA77_OFS                   8U                                          /*!< JPEG HUFFSYMB19: DATA77 Bit Offset */
#define JPEG_HUFFSYMB19_DATA77(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB19: DATA77 Bit Value */
#define JPEG_HUFFSYMB19_DATA78_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB19: DATA78 Bit Mask */
#define JPEG_HUFFSYMB19_DATA78_OFS                   16U                                          /*!< JPEG HUFFSYMB19: DATA78 Bit Offset */
#define JPEG_HUFFSYMB19_DATA78(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB19: DATA78 Bit Value */
#define JPEG_HUFFSYMB19_DATA79_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB19: DATA79 Bit Mask */
#define JPEG_HUFFSYMB19_DATA79_OFS                   24U                                          /*!< JPEG HUFFSYMB19: DATA79 Bit Offset */
#define JPEG_HUFFSYMB19_DATA79(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB19: DATA79 Bit Value */

 /* ===== JPEG HUFFSYMB20 Register definition ===== */
#define JPEG_HUFFSYMB20_DATA80_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB20: DATA80 Bit Mask */
#define JPEG_HUFFSYMB20_DATA80_OFS                   0U                                          /*!< JPEG HUFFSYMB20: DATA80 Bit Offset */
#define JPEG_HUFFSYMB20_DATA80(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB20: DATA80 Bit Value */
#define JPEG_HUFFSYMB20_DATA81_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB20: DATA81 Bit Mask */
#define JPEG_HUFFSYMB20_DATA81_OFS                   8U                                          /*!< JPEG HUFFSYMB20: DATA81 Bit Offset */
#define JPEG_HUFFSYMB20_DATA81(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB20: DATA81 Bit Value */
#define JPEG_HUFFSYMB20_DATA82_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB20: DATA82 Bit Mask */
#define JPEG_HUFFSYMB20_DATA82_OFS                   16U                                          /*!< JPEG HUFFSYMB20: DATA82 Bit Offset */
#define JPEG_HUFFSYMB20_DATA82(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB20: DATA82 Bit Value */
#define JPEG_HUFFSYMB20_DATA83_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB20: DATA83 Bit Mask */
#define JPEG_HUFFSYMB20_DATA83_OFS                   24U                                          /*!< JPEG HUFFSYMB20: DATA83 Bit Offset */
#define JPEG_HUFFSYMB20_DATA83(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB20: DATA83 Bit Value */

 /* ===== JPEG HUFFSYMB21 Register definition ===== */
#define JPEG_HUFFSYMB21_DATA84_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB21: DATA84 Bit Mask */
#define JPEG_HUFFSYMB21_DATA84_OFS                   0U                                          /*!< JPEG HUFFSYMB21: DATA84 Bit Offset */
#define JPEG_HUFFSYMB21_DATA84(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB21: DATA84 Bit Value */
#define JPEG_HUFFSYMB21_DATA85_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB21: DATA85 Bit Mask */
#define JPEG_HUFFSYMB21_DATA85_OFS                   8U                                          /*!< JPEG HUFFSYMB21: DATA85 Bit Offset */
#define JPEG_HUFFSYMB21_DATA85(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB21: DATA85 Bit Value */
#define JPEG_HUFFSYMB21_DATA86_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB21: DATA86 Bit Mask */
#define JPEG_HUFFSYMB21_DATA86_OFS                   16U                                          /*!< JPEG HUFFSYMB21: DATA86 Bit Offset */
#define JPEG_HUFFSYMB21_DATA86(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB21: DATA86 Bit Value */
#define JPEG_HUFFSYMB21_DATA87_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB21: DATA87 Bit Mask */
#define JPEG_HUFFSYMB21_DATA87_OFS                   24U                                          /*!< JPEG HUFFSYMB21: DATA87 Bit Offset */
#define JPEG_HUFFSYMB21_DATA87(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB21: DATA87 Bit Value */

 /* ===== JPEG HUFFSYMB22 Register definition ===== */
#define JPEG_HUFFSYMB22_DATA88_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB22: DATA88 Bit Mask */
#define JPEG_HUFFSYMB22_DATA88_OFS                   0U                                          /*!< JPEG HUFFSYMB22: DATA88 Bit Offset */
#define JPEG_HUFFSYMB22_DATA88(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB22: DATA88 Bit Value */
#define JPEG_HUFFSYMB22_DATA89_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB22: DATA89 Bit Mask */
#define JPEG_HUFFSYMB22_DATA89_OFS                   8U                                          /*!< JPEG HUFFSYMB22: DATA89 Bit Offset */
#define JPEG_HUFFSYMB22_DATA89(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB22: DATA89 Bit Value */
#define JPEG_HUFFSYMB22_DATA90_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB22: DATA90 Bit Mask */
#define JPEG_HUFFSYMB22_DATA90_OFS                   16U                                          /*!< JPEG HUFFSYMB22: DATA90 Bit Offset */
#define JPEG_HUFFSYMB22_DATA90(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB22: DATA90 Bit Value */
#define JPEG_HUFFSYMB22_DATA91_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB22: DATA91 Bit Mask */
#define JPEG_HUFFSYMB22_DATA91_OFS                   24U                                          /*!< JPEG HUFFSYMB22: DATA91 Bit Offset */
#define JPEG_HUFFSYMB22_DATA91(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB22: DATA91 Bit Value */

 /* ===== JPEG HUFFSYMB23 Register definition ===== */
#define JPEG_HUFFSYMB23_DATA92_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB23: DATA92 Bit Mask */
#define JPEG_HUFFSYMB23_DATA92_OFS                   0U                                          /*!< JPEG HUFFSYMB23: DATA92 Bit Offset */
#define JPEG_HUFFSYMB23_DATA92(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB23: DATA92 Bit Value */
#define JPEG_HUFFSYMB23_DATA93_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB23: DATA93 Bit Mask */
#define JPEG_HUFFSYMB23_DATA93_OFS                   8U                                          /*!< JPEG HUFFSYMB23: DATA93 Bit Offset */
#define JPEG_HUFFSYMB23_DATA93(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB23: DATA93 Bit Value */
#define JPEG_HUFFSYMB23_DATA94_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB23: DATA94 Bit Mask */
#define JPEG_HUFFSYMB23_DATA94_OFS                   16U                                          /*!< JPEG HUFFSYMB23: DATA94 Bit Offset */
#define JPEG_HUFFSYMB23_DATA94(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB23: DATA94 Bit Value */
#define JPEG_HUFFSYMB23_DATA95_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB23: DATA95 Bit Mask */
#define JPEG_HUFFSYMB23_DATA95_OFS                   24U                                          /*!< JPEG HUFFSYMB23: DATA95 Bit Offset */
#define JPEG_HUFFSYMB23_DATA95(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB23: DATA95 Bit Value */

 /* ===== JPEG HUFFSYMB24 Register definition ===== */
#define JPEG_HUFFSYMB24_DATA96_MASK                  BITS(0,7)                                   /*!< JPEG HUFFSYMB24: DATA96 Bit Mask */
#define JPEG_HUFFSYMB24_DATA96_OFS                   0U                                          /*!< JPEG HUFFSYMB24: DATA96 Bit Offset */
#define JPEG_HUFFSYMB24_DATA96(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB24: DATA96 Bit Value */
#define JPEG_HUFFSYMB24_DATA97_MASK                  BITS(8,15)                                   /*!< JPEG HUFFSYMB24: DATA97 Bit Mask */
#define JPEG_HUFFSYMB24_DATA97_OFS                   8U                                          /*!< JPEG HUFFSYMB24: DATA97 Bit Offset */
#define JPEG_HUFFSYMB24_DATA97(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB24: DATA97 Bit Value */
#define JPEG_HUFFSYMB24_DATA98_MASK                  BITS(16,23)                                   /*!< JPEG HUFFSYMB24: DATA98 Bit Mask */
#define JPEG_HUFFSYMB24_DATA98_OFS                   16U                                          /*!< JPEG HUFFSYMB24: DATA98 Bit Offset */
#define JPEG_HUFFSYMB24_DATA98(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB24: DATA98 Bit Value */
#define JPEG_HUFFSYMB24_DATA99_MASK                  BITS(24,31)                                   /*!< JPEG HUFFSYMB24: DATA99 Bit Mask */
#define JPEG_HUFFSYMB24_DATA99_OFS                   24U                                          /*!< JPEG HUFFSYMB24: DATA99 Bit Offset */
#define JPEG_HUFFSYMB24_DATA99(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB24: DATA99 Bit Value */

 /* ===== JPEG HUFFSYMB25 Register definition ===== */
#define JPEG_HUFFSYMB25_DATA100_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB25: DATA100 Bit Mask */
#define JPEG_HUFFSYMB25_DATA100_OFS                  0U                                          /*!< JPEG HUFFSYMB25: DATA100 Bit Offset */
#define JPEG_HUFFSYMB25_DATA100(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB25: DATA100 Bit Value */
#define JPEG_HUFFSYMB25_DATA101_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB25: DATA101 Bit Mask */
#define JPEG_HUFFSYMB25_DATA101_OFS                  8U                                          /*!< JPEG HUFFSYMB25: DATA101 Bit Offset */
#define JPEG_HUFFSYMB25_DATA101(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB25: DATA101 Bit Value */
#define JPEG_HUFFSYMB25_DATA102_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB25: DATA102 Bit Mask */
#define JPEG_HUFFSYMB25_DATA102_OFS                  16U                                          /*!< JPEG HUFFSYMB25: DATA102 Bit Offset */
#define JPEG_HUFFSYMB25_DATA102(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB25: DATA102 Bit Value */
#define JPEG_HUFFSYMB25_DATA103_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB25: DATA103 Bit Mask */
#define JPEG_HUFFSYMB25_DATA103_OFS                  24U                                          /*!< JPEG HUFFSYMB25: DATA103 Bit Offset */
#define JPEG_HUFFSYMB25_DATA103(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB25: DATA103 Bit Value */

 /* ===== JPEG HUFFSYMB26 Register definition ===== */
#define JPEG_HUFFSYMB26_DATA104_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB26: DATA104 Bit Mask */
#define JPEG_HUFFSYMB26_DATA104_OFS                  0U                                          /*!< JPEG HUFFSYMB26: DATA104 Bit Offset */
#define JPEG_HUFFSYMB26_DATA104(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB26: DATA104 Bit Value */
#define JPEG_HUFFSYMB26_DATA105_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB26: DATA105 Bit Mask */
#define JPEG_HUFFSYMB26_DATA105_OFS                  8U                                          /*!< JPEG HUFFSYMB26: DATA105 Bit Offset */
#define JPEG_HUFFSYMB26_DATA105(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB26: DATA105 Bit Value */
#define JPEG_HUFFSYMB26_DATA106_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB26: DATA106 Bit Mask */
#define JPEG_HUFFSYMB26_DATA106_OFS                  16U                                          /*!< JPEG HUFFSYMB26: DATA106 Bit Offset */
#define JPEG_HUFFSYMB26_DATA106(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB26: DATA106 Bit Value */
#define JPEG_HUFFSYMB26_DATA107_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB26: DATA107 Bit Mask */
#define JPEG_HUFFSYMB26_DATA107_OFS                  24U                                          /*!< JPEG HUFFSYMB26: DATA107 Bit Offset */
#define JPEG_HUFFSYMB26_DATA107(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB26: DATA107 Bit Value */

 /* ===== JPEG HUFFSYMB27 Register definition ===== */
#define JPEG_HUFFSYMB27_DATA108_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB27: DATA108 Bit Mask */
#define JPEG_HUFFSYMB27_DATA108_OFS                  0U                                          /*!< JPEG HUFFSYMB27: DATA108 Bit Offset */
#define JPEG_HUFFSYMB27_DATA108(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB27: DATA108 Bit Value */
#define JPEG_HUFFSYMB27_DATA109_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB27: DATA109 Bit Mask */
#define JPEG_HUFFSYMB27_DATA109_OFS                  8U                                          /*!< JPEG HUFFSYMB27: DATA109 Bit Offset */
#define JPEG_HUFFSYMB27_DATA109(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB27: DATA109 Bit Value */
#define JPEG_HUFFSYMB27_DATA110_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB27: DATA110 Bit Mask */
#define JPEG_HUFFSYMB27_DATA110_OFS                  16U                                          /*!< JPEG HUFFSYMB27: DATA110 Bit Offset */
#define JPEG_HUFFSYMB27_DATA110(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB27: DATA110 Bit Value */
#define JPEG_HUFFSYMB27_DATA111_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB27: DATA111 Bit Mask */
#define JPEG_HUFFSYMB27_DATA111_OFS                  24U                                          /*!< JPEG HUFFSYMB27: DATA111 Bit Offset */
#define JPEG_HUFFSYMB27_DATA111(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB27: DATA111 Bit Value */

 /* ===== JPEG HUFFSYMB28 Register definition ===== */
#define JPEG_HUFFSYMB28_DATA112_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB28: DATA112 Bit Mask */
#define JPEG_HUFFSYMB28_DATA112_OFS                  0U                                          /*!< JPEG HUFFSYMB28: DATA112 Bit Offset */
#define JPEG_HUFFSYMB28_DATA112(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB28: DATA112 Bit Value */
#define JPEG_HUFFSYMB28_DATA113_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB28: DATA113 Bit Mask */
#define JPEG_HUFFSYMB28_DATA113_OFS                  8U                                          /*!< JPEG HUFFSYMB28: DATA113 Bit Offset */
#define JPEG_HUFFSYMB28_DATA113(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB28: DATA113 Bit Value */
#define JPEG_HUFFSYMB28_DATA114_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB28: DATA114 Bit Mask */
#define JPEG_HUFFSYMB28_DATA114_OFS                  16U                                          /*!< JPEG HUFFSYMB28: DATA114 Bit Offset */
#define JPEG_HUFFSYMB28_DATA114(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB28: DATA114 Bit Value */
#define JPEG_HUFFSYMB28_DATA115_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB28: DATA115 Bit Mask */
#define JPEG_HUFFSYMB28_DATA115_OFS                  24U                                          /*!< JPEG HUFFSYMB28: DATA115 Bit Offset */
#define JPEG_HUFFSYMB28_DATA115(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB28: DATA115 Bit Value */

 /* ===== JPEG HUFFSYMB29 Register definition ===== */
#define JPEG_HUFFSYMB29_DATA116_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB29: DATA116 Bit Mask */
#define JPEG_HUFFSYMB29_DATA116_OFS                  0U                                          /*!< JPEG HUFFSYMB29: DATA116 Bit Offset */
#define JPEG_HUFFSYMB29_DATA116(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB29: DATA116 Bit Value */
#define JPEG_HUFFSYMB29_DATA117_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB29: DATA117 Bit Mask */
#define JPEG_HUFFSYMB29_DATA117_OFS                  8U                                          /*!< JPEG HUFFSYMB29: DATA117 Bit Offset */
#define JPEG_HUFFSYMB29_DATA117(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB29: DATA117 Bit Value */
#define JPEG_HUFFSYMB29_DATA118_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB29: DATA118 Bit Mask */
#define JPEG_HUFFSYMB29_DATA118_OFS                  16U                                          /*!< JPEG HUFFSYMB29: DATA118 Bit Offset */
#define JPEG_HUFFSYMB29_DATA118(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB29: DATA118 Bit Value */
#define JPEG_HUFFSYMB29_DATA119_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB29: DATA119 Bit Mask */
#define JPEG_HUFFSYMB29_DATA119_OFS                  24U                                          /*!< JPEG HUFFSYMB29: DATA119 Bit Offset */
#define JPEG_HUFFSYMB29_DATA119(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB29: DATA119 Bit Value */

 /* ===== JPEG HUFFSYMB30 Register definition ===== */
#define JPEG_HUFFSYMB30_DATA120_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB30: DATA120 Bit Mask */
#define JPEG_HUFFSYMB30_DATA120_OFS                  0U                                          /*!< JPEG HUFFSYMB30: DATA120 Bit Offset */
#define JPEG_HUFFSYMB30_DATA120(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB30: DATA120 Bit Value */
#define JPEG_HUFFSYMB30_DATA121_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB30: DATA121 Bit Mask */
#define JPEG_HUFFSYMB30_DATA121_OFS                  8U                                          /*!< JPEG HUFFSYMB30: DATA121 Bit Offset */
#define JPEG_HUFFSYMB30_DATA121(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB30: DATA121 Bit Value */
#define JPEG_HUFFSYMB30_DATA122_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB30: DATA122 Bit Mask */
#define JPEG_HUFFSYMB30_DATA122_OFS                  16U                                          /*!< JPEG HUFFSYMB30: DATA122 Bit Offset */
#define JPEG_HUFFSYMB30_DATA122(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB30: DATA122 Bit Value */
#define JPEG_HUFFSYMB30_DATA123_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB30: DATA123 Bit Mask */
#define JPEG_HUFFSYMB30_DATA123_OFS                  24U                                          /*!< JPEG HUFFSYMB30: DATA123 Bit Offset */
#define JPEG_HUFFSYMB30_DATA123(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB30: DATA123 Bit Value */

 /* ===== JPEG HUFFSYMB31 Register definition ===== */
#define JPEG_HUFFSYMB31_DATA124_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB31: DATA124 Bit Mask */
#define JPEG_HUFFSYMB31_DATA124_OFS                  0U                                          /*!< JPEG HUFFSYMB31: DATA124 Bit Offset */
#define JPEG_HUFFSYMB31_DATA124(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB31: DATA124 Bit Value */
#define JPEG_HUFFSYMB31_DATA125_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB31: DATA125 Bit Mask */
#define JPEG_HUFFSYMB31_DATA125_OFS                  8U                                          /*!< JPEG HUFFSYMB31: DATA125 Bit Offset */
#define JPEG_HUFFSYMB31_DATA125(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB31: DATA125 Bit Value */
#define JPEG_HUFFSYMB31_DATA126_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB31: DATA126 Bit Mask */
#define JPEG_HUFFSYMB31_DATA126_OFS                  16U                                          /*!< JPEG HUFFSYMB31: DATA126 Bit Offset */
#define JPEG_HUFFSYMB31_DATA126(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB31: DATA126 Bit Value */
#define JPEG_HUFFSYMB31_DATA127_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB31: DATA127 Bit Mask */
#define JPEG_HUFFSYMB31_DATA127_OFS                  24U                                          /*!< JPEG HUFFSYMB31: DATA127 Bit Offset */
#define JPEG_HUFFSYMB31_DATA127(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB31: DATA127 Bit Value */

 /* ===== JPEG HUFFSYMB32 Register definition ===== */
#define JPEG_HUFFSYMB32_DATA128_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB32: DATA128 Bit Mask */
#define JPEG_HUFFSYMB32_DATA128_OFS                  0U                                          /*!< JPEG HUFFSYMB32: DATA128 Bit Offset */
#define JPEG_HUFFSYMB32_DATA128(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB32: DATA128 Bit Value */
#define JPEG_HUFFSYMB32_DATA129_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB32: DATA129 Bit Mask */
#define JPEG_HUFFSYMB32_DATA129_OFS                  8U                                          /*!< JPEG HUFFSYMB32: DATA129 Bit Offset */
#define JPEG_HUFFSYMB32_DATA129(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB32: DATA129 Bit Value */
#define JPEG_HUFFSYMB32_DATA130_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB32: DATA130 Bit Mask */
#define JPEG_HUFFSYMB32_DATA130_OFS                  16U                                          /*!< JPEG HUFFSYMB32: DATA130 Bit Offset */
#define JPEG_HUFFSYMB32_DATA130(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB32: DATA130 Bit Value */
#define JPEG_HUFFSYMB32_DATA131_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB32: DATA131 Bit Mask */
#define JPEG_HUFFSYMB32_DATA131_OFS                  24U                                          /*!< JPEG HUFFSYMB32: DATA131 Bit Offset */
#define JPEG_HUFFSYMB32_DATA131(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB32: DATA131 Bit Value */

 /* ===== JPEG HUFFSYMB33 Register definition ===== */
#define JPEG_HUFFSYMB33_DATA132_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB33: DATA132 Bit Mask */
#define JPEG_HUFFSYMB33_DATA132_OFS                  0U                                          /*!< JPEG HUFFSYMB33: DATA132 Bit Offset */
#define JPEG_HUFFSYMB33_DATA132(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB33: DATA132 Bit Value */
#define JPEG_HUFFSYMB33_DATA133_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB33: DATA133 Bit Mask */
#define JPEG_HUFFSYMB33_DATA133_OFS                  8U                                          /*!< JPEG HUFFSYMB33: DATA133 Bit Offset */
#define JPEG_HUFFSYMB33_DATA133(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB33: DATA133 Bit Value */
#define JPEG_HUFFSYMB33_DATA134_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB33: DATA134 Bit Mask */
#define JPEG_HUFFSYMB33_DATA134_OFS                  16U                                          /*!< JPEG HUFFSYMB33: DATA134 Bit Offset */
#define JPEG_HUFFSYMB33_DATA134(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB33: DATA134 Bit Value */
#define JPEG_HUFFSYMB33_DATA135_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB33: DATA135 Bit Mask */
#define JPEG_HUFFSYMB33_DATA135_OFS                  24U                                          /*!< JPEG HUFFSYMB33: DATA135 Bit Offset */
#define JPEG_HUFFSYMB33_DATA135(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB33: DATA135 Bit Value */

 /* ===== JPEG HUFFSYMB34 Register definition ===== */
#define JPEG_HUFFSYMB34_DATA136_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB34: DATA136 Bit Mask */
#define JPEG_HUFFSYMB34_DATA136_OFS                  0U                                          /*!< JPEG HUFFSYMB34: DATA136 Bit Offset */
#define JPEG_HUFFSYMB34_DATA136(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB34: DATA136 Bit Value */
#define JPEG_HUFFSYMB34_DATA137_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB34: DATA137 Bit Mask */
#define JPEG_HUFFSYMB34_DATA137_OFS                  8U                                          /*!< JPEG HUFFSYMB34: DATA137 Bit Offset */
#define JPEG_HUFFSYMB34_DATA137(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB34: DATA137 Bit Value */
#define JPEG_HUFFSYMB34_DATA138_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB34: DATA138 Bit Mask */
#define JPEG_HUFFSYMB34_DATA138_OFS                  16U                                          /*!< JPEG HUFFSYMB34: DATA138 Bit Offset */
#define JPEG_HUFFSYMB34_DATA138(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB34: DATA138 Bit Value */
#define JPEG_HUFFSYMB34_DATA139_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB34: DATA139 Bit Mask */
#define JPEG_HUFFSYMB34_DATA139_OFS                  24U                                          /*!< JPEG HUFFSYMB34: DATA139 Bit Offset */
#define JPEG_HUFFSYMB34_DATA139(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB34: DATA139 Bit Value */

 /* ===== JPEG HUFFSYMB35 Register definition ===== */
#define JPEG_HUFFSYMB35_DATA140_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB35: DATA140 Bit Mask */
#define JPEG_HUFFSYMB35_DATA140_OFS                  0U                                          /*!< JPEG HUFFSYMB35: DATA140 Bit Offset */
#define JPEG_HUFFSYMB35_DATA140(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB35: DATA140 Bit Value */
#define JPEG_HUFFSYMB35_DATA141_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB35: DATA141 Bit Mask */
#define JPEG_HUFFSYMB35_DATA141_OFS                  8U                                          /*!< JPEG HUFFSYMB35: DATA141 Bit Offset */
#define JPEG_HUFFSYMB35_DATA141(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB35: DATA141 Bit Value */
#define JPEG_HUFFSYMB35_DATA142_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB35: DATA142 Bit Mask */
#define JPEG_HUFFSYMB35_DATA142_OFS                  16U                                          /*!< JPEG HUFFSYMB35: DATA142 Bit Offset */
#define JPEG_HUFFSYMB35_DATA142(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB35: DATA142 Bit Value */
#define JPEG_HUFFSYMB35_DATA143_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB35: DATA143 Bit Mask */
#define JPEG_HUFFSYMB35_DATA143_OFS                  24U                                          /*!< JPEG HUFFSYMB35: DATA143 Bit Offset */
#define JPEG_HUFFSYMB35_DATA143(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB35: DATA143 Bit Value */

 /* ===== JPEG HUFFSYMB36 Register definition ===== */
#define JPEG_HUFFSYMB36_DATA144_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB36: DATA144 Bit Mask */
#define JPEG_HUFFSYMB36_DATA144_OFS                  0U                                          /*!< JPEG HUFFSYMB36: DATA144 Bit Offset */
#define JPEG_HUFFSYMB36_DATA144(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB36: DATA144 Bit Value */
#define JPEG_HUFFSYMB36_DATA145_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB36: DATA145 Bit Mask */
#define JPEG_HUFFSYMB36_DATA145_OFS                  8U                                          /*!< JPEG HUFFSYMB36: DATA145 Bit Offset */
#define JPEG_HUFFSYMB36_DATA145(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB36: DATA145 Bit Value */
#define JPEG_HUFFSYMB36_DATA146_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB36: DATA146 Bit Mask */
#define JPEG_HUFFSYMB36_DATA146_OFS                  16U                                          /*!< JPEG HUFFSYMB36: DATA146 Bit Offset */
#define JPEG_HUFFSYMB36_DATA146(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB36: DATA146 Bit Value */
#define JPEG_HUFFSYMB36_DATA147_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB36: DATA147 Bit Mask */
#define JPEG_HUFFSYMB36_DATA147_OFS                  24U                                          /*!< JPEG HUFFSYMB36: DATA147 Bit Offset */
#define JPEG_HUFFSYMB36_DATA147(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB36: DATA147 Bit Value */

 /* ===== JPEG HUFFSYMB37 Register definition ===== */
#define JPEG_HUFFSYMB37_DATA148_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB37: DATA148 Bit Mask */
#define JPEG_HUFFSYMB37_DATA148_OFS                  0U                                          /*!< JPEG HUFFSYMB37: DATA148 Bit Offset */
#define JPEG_HUFFSYMB37_DATA148(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB37: DATA148 Bit Value */
#define JPEG_HUFFSYMB37_DATA149_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB37: DATA149 Bit Mask */
#define JPEG_HUFFSYMB37_DATA149_OFS                  8U                                          /*!< JPEG HUFFSYMB37: DATA149 Bit Offset */
#define JPEG_HUFFSYMB37_DATA149(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB37: DATA149 Bit Value */
#define JPEG_HUFFSYMB37_DATA150_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB37: DATA150 Bit Mask */
#define JPEG_HUFFSYMB37_DATA150_OFS                  16U                                          /*!< JPEG HUFFSYMB37: DATA150 Bit Offset */
#define JPEG_HUFFSYMB37_DATA150(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB37: DATA150 Bit Value */
#define JPEG_HUFFSYMB37_DATA151_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB37: DATA151 Bit Mask */
#define JPEG_HUFFSYMB37_DATA151_OFS                  24U                                          /*!< JPEG HUFFSYMB37: DATA151 Bit Offset */
#define JPEG_HUFFSYMB37_DATA151(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB37: DATA151 Bit Value */

 /* ===== JPEG HUFFSYMB38 Register definition ===== */
#define JPEG_HUFFSYMB38_DATA152_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB38: DATA152 Bit Mask */
#define JPEG_HUFFSYMB38_DATA152_OFS                  0U                                          /*!< JPEG HUFFSYMB38: DATA152 Bit Offset */
#define JPEG_HUFFSYMB38_DATA152(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB38: DATA152 Bit Value */
#define JPEG_HUFFSYMB38_DATA153_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB38: DATA153 Bit Mask */
#define JPEG_HUFFSYMB38_DATA153_OFS                  8U                                          /*!< JPEG HUFFSYMB38: DATA153 Bit Offset */
#define JPEG_HUFFSYMB38_DATA153(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB38: DATA153 Bit Value */
#define JPEG_HUFFSYMB38_DATA154_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB38: DATA154 Bit Mask */
#define JPEG_HUFFSYMB38_DATA154_OFS                  16U                                          /*!< JPEG HUFFSYMB38: DATA154 Bit Offset */
#define JPEG_HUFFSYMB38_DATA154(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB38: DATA154 Bit Value */
#define JPEG_HUFFSYMB38_DATA155_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB38: DATA155 Bit Mask */
#define JPEG_HUFFSYMB38_DATA155_OFS                  24U                                          /*!< JPEG HUFFSYMB38: DATA155 Bit Offset */
#define JPEG_HUFFSYMB38_DATA155(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB38: DATA155 Bit Value */

 /* ===== JPEG HUFFSYMB39 Register definition ===== */
#define JPEG_HUFFSYMB39_DATA156_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB39: DATA156 Bit Mask */
#define JPEG_HUFFSYMB39_DATA156_OFS                  0U                                          /*!< JPEG HUFFSYMB39: DATA156 Bit Offset */
#define JPEG_HUFFSYMB39_DATA156(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB39: DATA156 Bit Value */
#define JPEG_HUFFSYMB39_DATA157_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB39: DATA157 Bit Mask */
#define JPEG_HUFFSYMB39_DATA157_OFS                  8U                                          /*!< JPEG HUFFSYMB39: DATA157 Bit Offset */
#define JPEG_HUFFSYMB39_DATA157(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB39: DATA157 Bit Value */
#define JPEG_HUFFSYMB39_DATA158_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB39: DATA158 Bit Mask */
#define JPEG_HUFFSYMB39_DATA158_OFS                  16U                                          /*!< JPEG HUFFSYMB39: DATA158 Bit Offset */
#define JPEG_HUFFSYMB39_DATA158(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB39: DATA158 Bit Value */
#define JPEG_HUFFSYMB39_DATA159_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB39: DATA159 Bit Mask */
#define JPEG_HUFFSYMB39_DATA159_OFS                  24U                                          /*!< JPEG HUFFSYMB39: DATA159 Bit Offset */
#define JPEG_HUFFSYMB39_DATA159(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB39: DATA159 Bit Value */

 /* ===== JPEG HUFFSYMB40 Register definition ===== */
#define JPEG_HUFFSYMB40_DATA160_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB40: DATA160 Bit Mask */
#define JPEG_HUFFSYMB40_DATA160_OFS                  0U                                          /*!< JPEG HUFFSYMB40: DATA160 Bit Offset */
#define JPEG_HUFFSYMB40_DATA160(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB40: DATA160 Bit Value */
#define JPEG_HUFFSYMB40_DATA161_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB40: DATA161 Bit Mask */
#define JPEG_HUFFSYMB40_DATA161_OFS                  8U                                          /*!< JPEG HUFFSYMB40: DATA161 Bit Offset */
#define JPEG_HUFFSYMB40_DATA161(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB40: DATA161 Bit Value */
#define JPEG_HUFFSYMB40_DATA162_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB40: DATA162 Bit Mask */
#define JPEG_HUFFSYMB40_DATA162_OFS                  16U                                          /*!< JPEG HUFFSYMB40: DATA162 Bit Offset */
#define JPEG_HUFFSYMB40_DATA162(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB40: DATA162 Bit Value */
#define JPEG_HUFFSYMB40_DATA163_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB40: DATA163 Bit Mask */
#define JPEG_HUFFSYMB40_DATA163_OFS                  24U                                          /*!< JPEG HUFFSYMB40: DATA163 Bit Offset */
#define JPEG_HUFFSYMB40_DATA163(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB40: DATA163 Bit Value */

 /* ===== JPEG HUFFSYMB41 Register definition ===== */
#define JPEG_HUFFSYMB41_DATA164_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB41: DATA164 Bit Mask */
#define JPEG_HUFFSYMB41_DATA164_OFS                  0U                                          /*!< JPEG HUFFSYMB41: DATA164 Bit Offset */
#define JPEG_HUFFSYMB41_DATA164(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB41: DATA164 Bit Value */
#define JPEG_HUFFSYMB41_DATA165_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB41: DATA165 Bit Mask */
#define JPEG_HUFFSYMB41_DATA165_OFS                  8U                                          /*!< JPEG HUFFSYMB41: DATA165 Bit Offset */
#define JPEG_HUFFSYMB41_DATA165(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB41: DATA165 Bit Value */
#define JPEG_HUFFSYMB41_DATA166_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB41: DATA166 Bit Mask */
#define JPEG_HUFFSYMB41_DATA166_OFS                  16U                                          /*!< JPEG HUFFSYMB41: DATA166 Bit Offset */
#define JPEG_HUFFSYMB41_DATA166(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB41: DATA166 Bit Value */
#define JPEG_HUFFSYMB41_DATA167_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB41: DATA167 Bit Mask */
#define JPEG_HUFFSYMB41_DATA167_OFS                  24U                                          /*!< JPEG HUFFSYMB41: DATA167 Bit Offset */
#define JPEG_HUFFSYMB41_DATA167(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB41: DATA167 Bit Value */

 /* ===== JPEG HUFFSYMB42 Register definition ===== */
#define JPEG_HUFFSYMB42_DATA168_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB42: DATA168 Bit Mask */
#define JPEG_HUFFSYMB42_DATA168_OFS                  0U                                          /*!< JPEG HUFFSYMB42: DATA168 Bit Offset */
#define JPEG_HUFFSYMB42_DATA168(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB42: DATA168 Bit Value */
#define JPEG_HUFFSYMB42_DATA169_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB42: DATA169 Bit Mask */
#define JPEG_HUFFSYMB42_DATA169_OFS                  8U                                          /*!< JPEG HUFFSYMB42: DATA169 Bit Offset */
#define JPEG_HUFFSYMB42_DATA169(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB42: DATA169 Bit Value */
#define JPEG_HUFFSYMB42_DATA170_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB42: DATA170 Bit Mask */
#define JPEG_HUFFSYMB42_DATA170_OFS                  16U                                          /*!< JPEG HUFFSYMB42: DATA170 Bit Offset */
#define JPEG_HUFFSYMB42_DATA170(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB42: DATA170 Bit Value */
#define JPEG_HUFFSYMB42_DATA171_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB42: DATA171 Bit Mask */
#define JPEG_HUFFSYMB42_DATA171_OFS                  24U                                          /*!< JPEG HUFFSYMB42: DATA171 Bit Offset */
#define JPEG_HUFFSYMB42_DATA171(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB42: DATA171 Bit Value */

 /* ===== JPEG HUFFSYMB43 Register definition ===== */
#define JPEG_HUFFSYMB43_DATA172_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB43: DATA172 Bit Mask */
#define JPEG_HUFFSYMB43_DATA172_OFS                  0U                                          /*!< JPEG HUFFSYMB43: DATA172 Bit Offset */
#define JPEG_HUFFSYMB43_DATA172(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB43: DATA172 Bit Value */
#define JPEG_HUFFSYMB43_DATA173_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB43: DATA173 Bit Mask */
#define JPEG_HUFFSYMB43_DATA173_OFS                  8U                                          /*!< JPEG HUFFSYMB43: DATA173 Bit Offset */
#define JPEG_HUFFSYMB43_DATA173(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB43: DATA173 Bit Value */
#define JPEG_HUFFSYMB43_DATA174_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB43: DATA174 Bit Mask */
#define JPEG_HUFFSYMB43_DATA174_OFS                  16U                                          /*!< JPEG HUFFSYMB43: DATA174 Bit Offset */
#define JPEG_HUFFSYMB43_DATA174(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB43: DATA174 Bit Value */
#define JPEG_HUFFSYMB43_DATA175_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB43: DATA175 Bit Mask */
#define JPEG_HUFFSYMB43_DATA175_OFS                  24U                                          /*!< JPEG HUFFSYMB43: DATA175 Bit Offset */
#define JPEG_HUFFSYMB43_DATA175(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB43: DATA175 Bit Value */

 /* ===== JPEG HUFFSYMB44 Register definition ===== */
#define JPEG_HUFFSYMB44_DATA176_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB44: DATA176 Bit Mask */
#define JPEG_HUFFSYMB44_DATA176_OFS                  0U                                          /*!< JPEG HUFFSYMB44: DATA176 Bit Offset */
#define JPEG_HUFFSYMB44_DATA176(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB44: DATA176 Bit Value */
#define JPEG_HUFFSYMB44_DATA177_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB44: DATA177 Bit Mask */
#define JPEG_HUFFSYMB44_DATA177_OFS                  8U                                          /*!< JPEG HUFFSYMB44: DATA177 Bit Offset */
#define JPEG_HUFFSYMB44_DATA177(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB44: DATA177 Bit Value */
#define JPEG_HUFFSYMB44_DATA178_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB44: DATA178 Bit Mask */
#define JPEG_HUFFSYMB44_DATA178_OFS                  16U                                          /*!< JPEG HUFFSYMB44: DATA178 Bit Offset */
#define JPEG_HUFFSYMB44_DATA178(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB44: DATA178 Bit Value */
#define JPEG_HUFFSYMB44_DATA179_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB44: DATA179 Bit Mask */
#define JPEG_HUFFSYMB44_DATA179_OFS                  24U                                          /*!< JPEG HUFFSYMB44: DATA179 Bit Offset */
#define JPEG_HUFFSYMB44_DATA179(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB44: DATA179 Bit Value */

 /* ===== JPEG HUFFSYMB45 Register definition ===== */
#define JPEG_HUFFSYMB45_DATA180_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB45: DATA180 Bit Mask */
#define JPEG_HUFFSYMB45_DATA180_OFS                  0U                                          /*!< JPEG HUFFSYMB45: DATA180 Bit Offset */
#define JPEG_HUFFSYMB45_DATA180(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB45: DATA180 Bit Value */
#define JPEG_HUFFSYMB45_DATA181_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB45: DATA181 Bit Mask */
#define JPEG_HUFFSYMB45_DATA181_OFS                  8U                                          /*!< JPEG HUFFSYMB45: DATA181 Bit Offset */
#define JPEG_HUFFSYMB45_DATA181(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB45: DATA181 Bit Value */
#define JPEG_HUFFSYMB45_DATA182_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB45: DATA182 Bit Mask */
#define JPEG_HUFFSYMB45_DATA182_OFS                  16U                                          /*!< JPEG HUFFSYMB45: DATA182 Bit Offset */
#define JPEG_HUFFSYMB45_DATA182(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB45: DATA182 Bit Value */
#define JPEG_HUFFSYMB45_DATA183_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB45: DATA183 Bit Mask */
#define JPEG_HUFFSYMB45_DATA183_OFS                  24U                                          /*!< JPEG HUFFSYMB45: DATA183 Bit Offset */
#define JPEG_HUFFSYMB45_DATA183(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB45: DATA183 Bit Value */

 /* ===== JPEG HUFFSYMB46 Register definition ===== */
#define JPEG_HUFFSYMB46_DATA184_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB46: DATA184 Bit Mask */
#define JPEG_HUFFSYMB46_DATA184_OFS                  0U                                          /*!< JPEG HUFFSYMB46: DATA184 Bit Offset */
#define JPEG_HUFFSYMB46_DATA184(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB46: DATA184 Bit Value */
#define JPEG_HUFFSYMB46_DATA185_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB46: DATA185 Bit Mask */
#define JPEG_HUFFSYMB46_DATA185_OFS                  8U                                          /*!< JPEG HUFFSYMB46: DATA185 Bit Offset */
#define JPEG_HUFFSYMB46_DATA185(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB46: DATA185 Bit Value */
#define JPEG_HUFFSYMB46_DATA186_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB46: DATA186 Bit Mask */
#define JPEG_HUFFSYMB46_DATA186_OFS                  16U                                          /*!< JPEG HUFFSYMB46: DATA186 Bit Offset */
#define JPEG_HUFFSYMB46_DATA186(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB46: DATA186 Bit Value */
#define JPEG_HUFFSYMB46_DATA187_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB46: DATA187 Bit Mask */
#define JPEG_HUFFSYMB46_DATA187_OFS                  24U                                          /*!< JPEG HUFFSYMB46: DATA187 Bit Offset */
#define JPEG_HUFFSYMB46_DATA187(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB46: DATA187 Bit Value */

 /* ===== JPEG HUFFSYMB47 Register definition ===== */
#define JPEG_HUFFSYMB47_DATA188_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB47: DATA188 Bit Mask */
#define JPEG_HUFFSYMB47_DATA188_OFS                  0U                                          /*!< JPEG HUFFSYMB47: DATA188 Bit Offset */
#define JPEG_HUFFSYMB47_DATA188(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB47: DATA188 Bit Value */
#define JPEG_HUFFSYMB47_DATA189_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB47: DATA189 Bit Mask */
#define JPEG_HUFFSYMB47_DATA189_OFS                  8U                                          /*!< JPEG HUFFSYMB47: DATA189 Bit Offset */
#define JPEG_HUFFSYMB47_DATA189(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB47: DATA189 Bit Value */
#define JPEG_HUFFSYMB47_DATA190_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB47: DATA190 Bit Mask */
#define JPEG_HUFFSYMB47_DATA190_OFS                  16U                                          /*!< JPEG HUFFSYMB47: DATA190 Bit Offset */
#define JPEG_HUFFSYMB47_DATA190(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB47: DATA190 Bit Value */
#define JPEG_HUFFSYMB47_DATA191_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB47: DATA191 Bit Mask */
#define JPEG_HUFFSYMB47_DATA191_OFS                  24U                                          /*!< JPEG HUFFSYMB47: DATA191 Bit Offset */
#define JPEG_HUFFSYMB47_DATA191(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB47: DATA191 Bit Value */

 /* ===== JPEG HUFFSYMB48 Register definition ===== */
#define JPEG_HUFFSYMB48_DATA192_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB48: DATA192 Bit Mask */
#define JPEG_HUFFSYMB48_DATA192_OFS                  0U                                          /*!< JPEG HUFFSYMB48: DATA192 Bit Offset */
#define JPEG_HUFFSYMB48_DATA192(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB48: DATA192 Bit Value */
#define JPEG_HUFFSYMB48_DATA193_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB48: DATA193 Bit Mask */
#define JPEG_HUFFSYMB48_DATA193_OFS                  8U                                          /*!< JPEG HUFFSYMB48: DATA193 Bit Offset */
#define JPEG_HUFFSYMB48_DATA193(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB48: DATA193 Bit Value */
#define JPEG_HUFFSYMB48_DATA194_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB48: DATA194 Bit Mask */
#define JPEG_HUFFSYMB48_DATA194_OFS                  16U                                          /*!< JPEG HUFFSYMB48: DATA194 Bit Offset */
#define JPEG_HUFFSYMB48_DATA194(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB48: DATA194 Bit Value */
#define JPEG_HUFFSYMB48_DATA195_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB48: DATA195 Bit Mask */
#define JPEG_HUFFSYMB48_DATA195_OFS                  24U                                          /*!< JPEG HUFFSYMB48: DATA195 Bit Offset */
#define JPEG_HUFFSYMB48_DATA195(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB48: DATA195 Bit Value */

 /* ===== JPEG HUFFSYMB49 Register definition ===== */
#define JPEG_HUFFSYMB49_DATA196_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB49: DATA196 Bit Mask */
#define JPEG_HUFFSYMB49_DATA196_OFS                  0U                                          /*!< JPEG HUFFSYMB49: DATA196 Bit Offset */
#define JPEG_HUFFSYMB49_DATA196(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB49: DATA196 Bit Value */
#define JPEG_HUFFSYMB49_DATA197_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB49: DATA197 Bit Mask */
#define JPEG_HUFFSYMB49_DATA197_OFS                  8U                                          /*!< JPEG HUFFSYMB49: DATA197 Bit Offset */
#define JPEG_HUFFSYMB49_DATA197(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB49: DATA197 Bit Value */
#define JPEG_HUFFSYMB49_DATA198_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB49: DATA198 Bit Mask */
#define JPEG_HUFFSYMB49_DATA198_OFS                  16U                                          /*!< JPEG HUFFSYMB49: DATA198 Bit Offset */
#define JPEG_HUFFSYMB49_DATA198(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB49: DATA198 Bit Value */
#define JPEG_HUFFSYMB49_DATA199_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB49: DATA199 Bit Mask */
#define JPEG_HUFFSYMB49_DATA199_OFS                  24U                                          /*!< JPEG HUFFSYMB49: DATA199 Bit Offset */
#define JPEG_HUFFSYMB49_DATA199(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB49: DATA199 Bit Value */

 /* ===== JPEG HUFFSYMB50 Register definition ===== */
#define JPEG_HUFFSYMB50_DATA200_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB50: DATA200 Bit Mask */
#define JPEG_HUFFSYMB50_DATA200_OFS                  0U                                          /*!< JPEG HUFFSYMB50: DATA200 Bit Offset */
#define JPEG_HUFFSYMB50_DATA200(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB50: DATA200 Bit Value */
#define JPEG_HUFFSYMB50_DATA201_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB50: DATA201 Bit Mask */
#define JPEG_HUFFSYMB50_DATA201_OFS                  8U                                          /*!< JPEG HUFFSYMB50: DATA201 Bit Offset */
#define JPEG_HUFFSYMB50_DATA201(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB50: DATA201 Bit Value */
#define JPEG_HUFFSYMB50_DATA202_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB50: DATA202 Bit Mask */
#define JPEG_HUFFSYMB50_DATA202_OFS                  16U                                          /*!< JPEG HUFFSYMB50: DATA202 Bit Offset */
#define JPEG_HUFFSYMB50_DATA202(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB50: DATA202 Bit Value */
#define JPEG_HUFFSYMB50_DATA203_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB50: DATA203 Bit Mask */
#define JPEG_HUFFSYMB50_DATA203_OFS                  24U                                          /*!< JPEG HUFFSYMB50: DATA203 Bit Offset */
#define JPEG_HUFFSYMB50_DATA203(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB50: DATA203 Bit Value */

 /* ===== JPEG HUFFSYMB51 Register definition ===== */
#define JPEG_HUFFSYMB51_DATA204_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB51: DATA204 Bit Mask */
#define JPEG_HUFFSYMB51_DATA204_OFS                  0U                                          /*!< JPEG HUFFSYMB51: DATA204 Bit Offset */
#define JPEG_HUFFSYMB51_DATA204(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB51: DATA204 Bit Value */
#define JPEG_HUFFSYMB51_DATA205_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB51: DATA205 Bit Mask */
#define JPEG_HUFFSYMB51_DATA205_OFS                  8U                                          /*!< JPEG HUFFSYMB51: DATA205 Bit Offset */
#define JPEG_HUFFSYMB51_DATA205(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB51: DATA205 Bit Value */
#define JPEG_HUFFSYMB51_DATA206_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB51: DATA206 Bit Mask */
#define JPEG_HUFFSYMB51_DATA206_OFS                  16U                                          /*!< JPEG HUFFSYMB51: DATA206 Bit Offset */
#define JPEG_HUFFSYMB51_DATA206(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB51: DATA206 Bit Value */
#define JPEG_HUFFSYMB51_DATA207_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB51: DATA207 Bit Mask */
#define JPEG_HUFFSYMB51_DATA207_OFS                  24U                                          /*!< JPEG HUFFSYMB51: DATA207 Bit Offset */
#define JPEG_HUFFSYMB51_DATA207(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB51: DATA207 Bit Value */

 /* ===== JPEG HUFFSYMB52 Register definition ===== */
#define JPEG_HUFFSYMB52_DATA208_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB52: DATA208 Bit Mask */
#define JPEG_HUFFSYMB52_DATA208_OFS                  0U                                          /*!< JPEG HUFFSYMB52: DATA208 Bit Offset */
#define JPEG_HUFFSYMB52_DATA208(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB52: DATA208 Bit Value */
#define JPEG_HUFFSYMB52_DATA209_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB52: DATA209 Bit Mask */
#define JPEG_HUFFSYMB52_DATA209_OFS                  8U                                          /*!< JPEG HUFFSYMB52: DATA209 Bit Offset */
#define JPEG_HUFFSYMB52_DATA209(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB52: DATA209 Bit Value */
#define JPEG_HUFFSYMB52_DATA210_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB52: DATA210 Bit Mask */
#define JPEG_HUFFSYMB52_DATA210_OFS                  16U                                          /*!< JPEG HUFFSYMB52: DATA210 Bit Offset */
#define JPEG_HUFFSYMB52_DATA210(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB52: DATA210 Bit Value */
#define JPEG_HUFFSYMB52_DATA211_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB52: DATA211 Bit Mask */
#define JPEG_HUFFSYMB52_DATA211_OFS                  24U                                          /*!< JPEG HUFFSYMB52: DATA211 Bit Offset */
#define JPEG_HUFFSYMB52_DATA211(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB52: DATA211 Bit Value */

 /* ===== JPEG HUFFSYMB53 Register definition ===== */
#define JPEG_HUFFSYMB53_DATA212_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB53: DATA212 Bit Mask */
#define JPEG_HUFFSYMB53_DATA212_OFS                  0U                                          /*!< JPEG HUFFSYMB53: DATA212 Bit Offset */
#define JPEG_HUFFSYMB53_DATA212(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB53: DATA212 Bit Value */
#define JPEG_HUFFSYMB53_DATA213_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB53: DATA213 Bit Mask */
#define JPEG_HUFFSYMB53_DATA213_OFS                  8U                                          /*!< JPEG HUFFSYMB53: DATA213 Bit Offset */
#define JPEG_HUFFSYMB53_DATA213(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB53: DATA213 Bit Value */
#define JPEG_HUFFSYMB53_DATA214_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB53: DATA214 Bit Mask */
#define JPEG_HUFFSYMB53_DATA214_OFS                  16U                                          /*!< JPEG HUFFSYMB53: DATA214 Bit Offset */
#define JPEG_HUFFSYMB53_DATA214(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB53: DATA214 Bit Value */
#define JPEG_HUFFSYMB53_DATA215_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB53: DATA215 Bit Mask */
#define JPEG_HUFFSYMB53_DATA215_OFS                  24U                                          /*!< JPEG HUFFSYMB53: DATA215 Bit Offset */
#define JPEG_HUFFSYMB53_DATA215(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB53: DATA215 Bit Value */

 /* ===== JPEG HUFFSYMB54 Register definition ===== */
#define JPEG_HUFFSYMB54_DATA216_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB54: DATA216 Bit Mask */
#define JPEG_HUFFSYMB54_DATA216_OFS                  0U                                          /*!< JPEG HUFFSYMB54: DATA216 Bit Offset */
#define JPEG_HUFFSYMB54_DATA216(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB54: DATA216 Bit Value */
#define JPEG_HUFFSYMB54_DATA217_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB54: DATA217 Bit Mask */
#define JPEG_HUFFSYMB54_DATA217_OFS                  8U                                          /*!< JPEG HUFFSYMB54: DATA217 Bit Offset */
#define JPEG_HUFFSYMB54_DATA217(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB54: DATA217 Bit Value */
#define JPEG_HUFFSYMB54_DATA218_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB54: DATA218 Bit Mask */
#define JPEG_HUFFSYMB54_DATA218_OFS                  16U                                          /*!< JPEG HUFFSYMB54: DATA218 Bit Offset */
#define JPEG_HUFFSYMB54_DATA218(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB54: DATA218 Bit Value */
#define JPEG_HUFFSYMB54_DATA219_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB54: DATA219 Bit Mask */
#define JPEG_HUFFSYMB54_DATA219_OFS                  24U                                          /*!< JPEG HUFFSYMB54: DATA219 Bit Offset */
#define JPEG_HUFFSYMB54_DATA219(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB54: DATA219 Bit Value */

 /* ===== JPEG HUFFSYMB55 Register definition ===== */
#define JPEG_HUFFSYMB55_DATA220_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB55: DATA220 Bit Mask */
#define JPEG_HUFFSYMB55_DATA220_OFS                  0U                                          /*!< JPEG HUFFSYMB55: DATA220 Bit Offset */
#define JPEG_HUFFSYMB55_DATA220(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB55: DATA220 Bit Value */
#define JPEG_HUFFSYMB55_DATA221_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB55: DATA221 Bit Mask */
#define JPEG_HUFFSYMB55_DATA221_OFS                  8U                                          /*!< JPEG HUFFSYMB55: DATA221 Bit Offset */
#define JPEG_HUFFSYMB55_DATA221(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB55: DATA221 Bit Value */
#define JPEG_HUFFSYMB55_DATA222_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB55: DATA222 Bit Mask */
#define JPEG_HUFFSYMB55_DATA222_OFS                  16U                                          /*!< JPEG HUFFSYMB55: DATA222 Bit Offset */
#define JPEG_HUFFSYMB55_DATA222(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB55: DATA222 Bit Value */
#define JPEG_HUFFSYMB55_DATA223_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB55: DATA223 Bit Mask */
#define JPEG_HUFFSYMB55_DATA223_OFS                  24U                                          /*!< JPEG HUFFSYMB55: DATA223 Bit Offset */
#define JPEG_HUFFSYMB55_DATA223(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB55: DATA223 Bit Value */

 /* ===== JPEG HUFFSYMB56 Register definition ===== */
#define JPEG_HUFFSYMB56_DATA224_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB56: DATA224 Bit Mask */
#define JPEG_HUFFSYMB56_DATA224_OFS                  0U                                          /*!< JPEG HUFFSYMB56: DATA224 Bit Offset */
#define JPEG_HUFFSYMB56_DATA224(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB56: DATA224 Bit Value */
#define JPEG_HUFFSYMB56_DATA225_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB56: DATA225 Bit Mask */
#define JPEG_HUFFSYMB56_DATA225_OFS                  8U                                          /*!< JPEG HUFFSYMB56: DATA225 Bit Offset */
#define JPEG_HUFFSYMB56_DATA225(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB56: DATA225 Bit Value */
#define JPEG_HUFFSYMB56_DATA226_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB56: DATA226 Bit Mask */
#define JPEG_HUFFSYMB56_DATA226_OFS                  16U                                          /*!< JPEG HUFFSYMB56: DATA226 Bit Offset */
#define JPEG_HUFFSYMB56_DATA226(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB56: DATA226 Bit Value */
#define JPEG_HUFFSYMB56_DATA227_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB56: DATA227 Bit Mask */
#define JPEG_HUFFSYMB56_DATA227_OFS                  24U                                          /*!< JPEG HUFFSYMB56: DATA227 Bit Offset */
#define JPEG_HUFFSYMB56_DATA227(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB56: DATA227 Bit Value */

 /* ===== JPEG HUFFSYMB57 Register definition ===== */
#define JPEG_HUFFSYMB57_DATA228_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB57: DATA228 Bit Mask */
#define JPEG_HUFFSYMB57_DATA228_OFS                  0U                                          /*!< JPEG HUFFSYMB57: DATA228 Bit Offset */
#define JPEG_HUFFSYMB57_DATA228(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB57: DATA228 Bit Value */
#define JPEG_HUFFSYMB57_DATA229_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB57: DATA229 Bit Mask */
#define JPEG_HUFFSYMB57_DATA229_OFS                  8U                                          /*!< JPEG HUFFSYMB57: DATA229 Bit Offset */
#define JPEG_HUFFSYMB57_DATA229(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB57: DATA229 Bit Value */
#define JPEG_HUFFSYMB57_DATA230_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB57: DATA230 Bit Mask */
#define JPEG_HUFFSYMB57_DATA230_OFS                  16U                                          /*!< JPEG HUFFSYMB57: DATA230 Bit Offset */
#define JPEG_HUFFSYMB57_DATA230(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB57: DATA230 Bit Value */
#define JPEG_HUFFSYMB57_DATA231_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB57: DATA231 Bit Mask */
#define JPEG_HUFFSYMB57_DATA231_OFS                  24U                                          /*!< JPEG HUFFSYMB57: DATA231 Bit Offset */
#define JPEG_HUFFSYMB57_DATA231(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB57: DATA231 Bit Value */

 /* ===== JPEG HUFFSYMB58 Register definition ===== */
#define JPEG_HUFFSYMB58_DATA232_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB58: DATA232 Bit Mask */
#define JPEG_HUFFSYMB58_DATA232_OFS                  0U                                          /*!< JPEG HUFFSYMB58: DATA232 Bit Offset */
#define JPEG_HUFFSYMB58_DATA232(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB58: DATA232 Bit Value */
#define JPEG_HUFFSYMB58_DATA233_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB58: DATA233 Bit Mask */
#define JPEG_HUFFSYMB58_DATA233_OFS                  8U                                          /*!< JPEG HUFFSYMB58: DATA233 Bit Offset */
#define JPEG_HUFFSYMB58_DATA233(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB58: DATA233 Bit Value */
#define JPEG_HUFFSYMB58_DATA234_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB58: DATA234 Bit Mask */
#define JPEG_HUFFSYMB58_DATA234_OFS                  16U                                          /*!< JPEG HUFFSYMB58: DATA234 Bit Offset */
#define JPEG_HUFFSYMB58_DATA234(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB58: DATA234 Bit Value */
#define JPEG_HUFFSYMB58_DATA235_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB58: DATA235 Bit Mask */
#define JPEG_HUFFSYMB58_DATA235_OFS                  24U                                          /*!< JPEG HUFFSYMB58: DATA235 Bit Offset */
#define JPEG_HUFFSYMB58_DATA235(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB58: DATA235 Bit Value */

 /* ===== JPEG HUFFSYMB59 Register definition ===== */
#define JPEG_HUFFSYMB59_DATA236_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB59: DATA236 Bit Mask */
#define JPEG_HUFFSYMB59_DATA236_OFS                  0U                                          /*!< JPEG HUFFSYMB59: DATA236 Bit Offset */
#define JPEG_HUFFSYMB59_DATA236(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB59: DATA236 Bit Value */
#define JPEG_HUFFSYMB59_DATA237_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB59: DATA237 Bit Mask */
#define JPEG_HUFFSYMB59_DATA237_OFS                  8U                                          /*!< JPEG HUFFSYMB59: DATA237 Bit Offset */
#define JPEG_HUFFSYMB59_DATA237(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB59: DATA237 Bit Value */
#define JPEG_HUFFSYMB59_DATA238_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB59: DATA238 Bit Mask */
#define JPEG_HUFFSYMB59_DATA238_OFS                  16U                                          /*!< JPEG HUFFSYMB59: DATA238 Bit Offset */
#define JPEG_HUFFSYMB59_DATA238(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB59: DATA238 Bit Value */
#define JPEG_HUFFSYMB59_DATA239_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB59: DATA239 Bit Mask */
#define JPEG_HUFFSYMB59_DATA239_OFS                  24U                                          /*!< JPEG HUFFSYMB59: DATA239 Bit Offset */
#define JPEG_HUFFSYMB59_DATA239(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB59: DATA239 Bit Value */

 /* ===== JPEG HUFFSYMB60 Register definition ===== */
#define JPEG_HUFFSYMB60_DATA240_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB60: DATA240 Bit Mask */
#define JPEG_HUFFSYMB60_DATA240_OFS                  0U                                          /*!< JPEG HUFFSYMB60: DATA240 Bit Offset */
#define JPEG_HUFFSYMB60_DATA240(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB60: DATA240 Bit Value */
#define JPEG_HUFFSYMB60_DATA241_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB60: DATA241 Bit Mask */
#define JPEG_HUFFSYMB60_DATA241_OFS                  8U                                          /*!< JPEG HUFFSYMB60: DATA241 Bit Offset */
#define JPEG_HUFFSYMB60_DATA241(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB60: DATA241 Bit Value */
#define JPEG_HUFFSYMB60_DATA242_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB60: DATA242 Bit Mask */
#define JPEG_HUFFSYMB60_DATA242_OFS                  16U                                          /*!< JPEG HUFFSYMB60: DATA242 Bit Offset */
#define JPEG_HUFFSYMB60_DATA242(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB60: DATA242 Bit Value */
#define JPEG_HUFFSYMB60_DATA243_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB60: DATA243 Bit Mask */
#define JPEG_HUFFSYMB60_DATA243_OFS                  24U                                          /*!< JPEG HUFFSYMB60: DATA243 Bit Offset */
#define JPEG_HUFFSYMB60_DATA243(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB60: DATA243 Bit Value */

 /* ===== JPEG HUFFSYMB61 Register definition ===== */
#define JPEG_HUFFSYMB61_DATA244_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB61: DATA244 Bit Mask */
#define JPEG_HUFFSYMB61_DATA244_OFS                  0U                                          /*!< JPEG HUFFSYMB61: DATA244 Bit Offset */
#define JPEG_HUFFSYMB61_DATA244(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB61: DATA244 Bit Value */
#define JPEG_HUFFSYMB61_DATA245_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB61: DATA245 Bit Mask */
#define JPEG_HUFFSYMB61_DATA245_OFS                  8U                                          /*!< JPEG HUFFSYMB61: DATA245 Bit Offset */
#define JPEG_HUFFSYMB61_DATA245(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB61: DATA245 Bit Value */
#define JPEG_HUFFSYMB61_DATA246_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB61: DATA246 Bit Mask */
#define JPEG_HUFFSYMB61_DATA246_OFS                  16U                                          /*!< JPEG HUFFSYMB61: DATA246 Bit Offset */
#define JPEG_HUFFSYMB61_DATA246(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB61: DATA246 Bit Value */
#define JPEG_HUFFSYMB61_DATA247_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB61: DATA247 Bit Mask */
#define JPEG_HUFFSYMB61_DATA247_OFS                  24U                                          /*!< JPEG HUFFSYMB61: DATA247 Bit Offset */
#define JPEG_HUFFSYMB61_DATA247(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB61: DATA247 Bit Value */

 /* ===== JPEG HUFFSYMB62 Register definition ===== */
#define JPEG_HUFFSYMB62_DATA248_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB62: DATA248 Bit Mask */
#define JPEG_HUFFSYMB62_DATA248_OFS                  0U                                          /*!< JPEG HUFFSYMB62: DATA248 Bit Offset */
#define JPEG_HUFFSYMB62_DATA248(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB62: DATA248 Bit Value */
#define JPEG_HUFFSYMB62_DATA249_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB62: DATA249 Bit Mask */
#define JPEG_HUFFSYMB62_DATA249_OFS                  8U                                          /*!< JPEG HUFFSYMB62: DATA249 Bit Offset */
#define JPEG_HUFFSYMB62_DATA249(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB62: DATA249 Bit Value */
#define JPEG_HUFFSYMB62_DATA250_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB62: DATA250 Bit Mask */
#define JPEG_HUFFSYMB62_DATA250_OFS                  16U                                          /*!< JPEG HUFFSYMB62: DATA250 Bit Offset */
#define JPEG_HUFFSYMB62_DATA250(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB62: DATA250 Bit Value */
#define JPEG_HUFFSYMB62_DATA251_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB62: DATA251 Bit Mask */
#define JPEG_HUFFSYMB62_DATA251_OFS                  24U                                          /*!< JPEG HUFFSYMB62: DATA251 Bit Offset */
#define JPEG_HUFFSYMB62_DATA251(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB62: DATA251 Bit Value */

 /* ===== JPEG HUFFSYMB63 Register definition ===== */
#define JPEG_HUFFSYMB63_DATA252_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB63: DATA252 Bit Mask */
#define JPEG_HUFFSYMB63_DATA252_OFS                  0U                                          /*!< JPEG HUFFSYMB63: DATA252 Bit Offset */
#define JPEG_HUFFSYMB63_DATA252(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB63: DATA252 Bit Value */
#define JPEG_HUFFSYMB63_DATA253_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB63: DATA253 Bit Mask */
#define JPEG_HUFFSYMB63_DATA253_OFS                  8U                                          /*!< JPEG HUFFSYMB63: DATA253 Bit Offset */
#define JPEG_HUFFSYMB63_DATA253(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB63: DATA253 Bit Value */
#define JPEG_HUFFSYMB63_DATA254_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB63: DATA254 Bit Mask */
#define JPEG_HUFFSYMB63_DATA254_OFS                  16U                                          /*!< JPEG HUFFSYMB63: DATA254 Bit Offset */
#define JPEG_HUFFSYMB63_DATA254(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB63: DATA254 Bit Value */
#define JPEG_HUFFSYMB63_DATA255_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB63: DATA255 Bit Mask */
#define JPEG_HUFFSYMB63_DATA255_OFS                  24U                                          /*!< JPEG HUFFSYMB63: DATA255 Bit Offset */
#define JPEG_HUFFSYMB63_DATA255(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB63: DATA255 Bit Value */

 /* ===== JPEG HUFFSYMB64 Register definition ===== */
#define JPEG_HUFFSYMB64_DATA256_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB64: DATA256 Bit Mask */
#define JPEG_HUFFSYMB64_DATA256_OFS                  0U                                          /*!< JPEG HUFFSYMB64: DATA256 Bit Offset */
#define JPEG_HUFFSYMB64_DATA256(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB64: DATA256 Bit Value */
#define JPEG_HUFFSYMB64_DATA257_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB64: DATA257 Bit Mask */
#define JPEG_HUFFSYMB64_DATA257_OFS                  8U                                          /*!< JPEG HUFFSYMB64: DATA257 Bit Offset */
#define JPEG_HUFFSYMB64_DATA257(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB64: DATA257 Bit Value */
#define JPEG_HUFFSYMB64_DATA258_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB64: DATA258 Bit Mask */
#define JPEG_HUFFSYMB64_DATA258_OFS                  16U                                          /*!< JPEG HUFFSYMB64: DATA258 Bit Offset */
#define JPEG_HUFFSYMB64_DATA258(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB64: DATA258 Bit Value */
#define JPEG_HUFFSYMB64_DATA259_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB64: DATA259 Bit Mask */
#define JPEG_HUFFSYMB64_DATA259_OFS                  24U                                          /*!< JPEG HUFFSYMB64: DATA259 Bit Offset */
#define JPEG_HUFFSYMB64_DATA259(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB64: DATA259 Bit Value */

 /* ===== JPEG HUFFSYMB65 Register definition ===== */
#define JPEG_HUFFSYMB65_DATA260_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB65: DATA260 Bit Mask */
#define JPEG_HUFFSYMB65_DATA260_OFS                  0U                                          /*!< JPEG HUFFSYMB65: DATA260 Bit Offset */
#define JPEG_HUFFSYMB65_DATA260(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB65: DATA260 Bit Value */
#define JPEG_HUFFSYMB65_DATA261_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB65: DATA261 Bit Mask */
#define JPEG_HUFFSYMB65_DATA261_OFS                  8U                                          /*!< JPEG HUFFSYMB65: DATA261 Bit Offset */
#define JPEG_HUFFSYMB65_DATA261(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB65: DATA261 Bit Value */
#define JPEG_HUFFSYMB65_DATA262_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB65: DATA262 Bit Mask */
#define JPEG_HUFFSYMB65_DATA262_OFS                  16U                                          /*!< JPEG HUFFSYMB65: DATA262 Bit Offset */
#define JPEG_HUFFSYMB65_DATA262(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB65: DATA262 Bit Value */
#define JPEG_HUFFSYMB65_DATA263_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB65: DATA263 Bit Mask */
#define JPEG_HUFFSYMB65_DATA263_OFS                  24U                                          /*!< JPEG HUFFSYMB65: DATA263 Bit Offset */
#define JPEG_HUFFSYMB65_DATA263(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB65: DATA263 Bit Value */

 /* ===== JPEG HUFFSYMB66 Register definition ===== */
#define JPEG_HUFFSYMB66_DATA264_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB66: DATA264 Bit Mask */
#define JPEG_HUFFSYMB66_DATA264_OFS                  0U                                          /*!< JPEG HUFFSYMB66: DATA264 Bit Offset */
#define JPEG_HUFFSYMB66_DATA264(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB66: DATA264 Bit Value */
#define JPEG_HUFFSYMB66_DATA265_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB66: DATA265 Bit Mask */
#define JPEG_HUFFSYMB66_DATA265_OFS                  8U                                          /*!< JPEG HUFFSYMB66: DATA265 Bit Offset */
#define JPEG_HUFFSYMB66_DATA265(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB66: DATA265 Bit Value */
#define JPEG_HUFFSYMB66_DATA266_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB66: DATA266 Bit Mask */
#define JPEG_HUFFSYMB66_DATA266_OFS                  16U                                          /*!< JPEG HUFFSYMB66: DATA266 Bit Offset */
#define JPEG_HUFFSYMB66_DATA266(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB66: DATA266 Bit Value */
#define JPEG_HUFFSYMB66_DATA267_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB66: DATA267 Bit Mask */
#define JPEG_HUFFSYMB66_DATA267_OFS                  24U                                          /*!< JPEG HUFFSYMB66: DATA267 Bit Offset */
#define JPEG_HUFFSYMB66_DATA267(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB66: DATA267 Bit Value */

 /* ===== JPEG HUFFSYMB67 Register definition ===== */
#define JPEG_HUFFSYMB67_DATA268_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB67: DATA268 Bit Mask */
#define JPEG_HUFFSYMB67_DATA268_OFS                  0U                                          /*!< JPEG HUFFSYMB67: DATA268 Bit Offset */
#define JPEG_HUFFSYMB67_DATA268(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB67: DATA268 Bit Value */
#define JPEG_HUFFSYMB67_DATA269_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB67: DATA269 Bit Mask */
#define JPEG_HUFFSYMB67_DATA269_OFS                  8U                                          /*!< JPEG HUFFSYMB67: DATA269 Bit Offset */
#define JPEG_HUFFSYMB67_DATA269(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB67: DATA269 Bit Value */
#define JPEG_HUFFSYMB67_DATA270_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB67: DATA270 Bit Mask */
#define JPEG_HUFFSYMB67_DATA270_OFS                  16U                                          /*!< JPEG HUFFSYMB67: DATA270 Bit Offset */
#define JPEG_HUFFSYMB67_DATA270(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB67: DATA270 Bit Value */
#define JPEG_HUFFSYMB67_DATA271_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB67: DATA271 Bit Mask */
#define JPEG_HUFFSYMB67_DATA271_OFS                  24U                                          /*!< JPEG HUFFSYMB67: DATA271 Bit Offset */
#define JPEG_HUFFSYMB67_DATA271(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB67: DATA271 Bit Value */

 /* ===== JPEG HUFFSYMB68 Register definition ===== */
#define JPEG_HUFFSYMB68_DATA272_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB68: DATA272 Bit Mask */
#define JPEG_HUFFSYMB68_DATA272_OFS                  0U                                          /*!< JPEG HUFFSYMB68: DATA272 Bit Offset */
#define JPEG_HUFFSYMB68_DATA272(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB68: DATA272 Bit Value */
#define JPEG_HUFFSYMB68_DATA273_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB68: DATA273 Bit Mask */
#define JPEG_HUFFSYMB68_DATA273_OFS                  8U                                          /*!< JPEG HUFFSYMB68: DATA273 Bit Offset */
#define JPEG_HUFFSYMB68_DATA273(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB68: DATA273 Bit Value */
#define JPEG_HUFFSYMB68_DATA274_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB68: DATA274 Bit Mask */
#define JPEG_HUFFSYMB68_DATA274_OFS                  16U                                          /*!< JPEG HUFFSYMB68: DATA274 Bit Offset */
#define JPEG_HUFFSYMB68_DATA274(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB68: DATA274 Bit Value */
#define JPEG_HUFFSYMB68_DATA275_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB68: DATA275 Bit Mask */
#define JPEG_HUFFSYMB68_DATA275_OFS                  24U                                          /*!< JPEG HUFFSYMB68: DATA275 Bit Offset */
#define JPEG_HUFFSYMB68_DATA275(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB68: DATA275 Bit Value */

 /* ===== JPEG HUFFSYMB69 Register definition ===== */
#define JPEG_HUFFSYMB69_DATA276_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB69: DATA276 Bit Mask */
#define JPEG_HUFFSYMB69_DATA276_OFS                  0U                                          /*!< JPEG HUFFSYMB69: DATA276 Bit Offset */
#define JPEG_HUFFSYMB69_DATA276(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB69: DATA276 Bit Value */
#define JPEG_HUFFSYMB69_DATA277_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB69: DATA277 Bit Mask */
#define JPEG_HUFFSYMB69_DATA277_OFS                  8U                                          /*!< JPEG HUFFSYMB69: DATA277 Bit Offset */
#define JPEG_HUFFSYMB69_DATA277(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB69: DATA277 Bit Value */
#define JPEG_HUFFSYMB69_DATA278_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB69: DATA278 Bit Mask */
#define JPEG_HUFFSYMB69_DATA278_OFS                  16U                                          /*!< JPEG HUFFSYMB69: DATA278 Bit Offset */
#define JPEG_HUFFSYMB69_DATA278(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB69: DATA278 Bit Value */
#define JPEG_HUFFSYMB69_DATA279_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB69: DATA279 Bit Mask */
#define JPEG_HUFFSYMB69_DATA279_OFS                  24U                                          /*!< JPEG HUFFSYMB69: DATA279 Bit Offset */
#define JPEG_HUFFSYMB69_DATA279(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB69: DATA279 Bit Value */

 /* ===== JPEG HUFFSYMB70 Register definition ===== */
#define JPEG_HUFFSYMB70_DATA280_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB70: DATA280 Bit Mask */
#define JPEG_HUFFSYMB70_DATA280_OFS                  0U                                          /*!< JPEG HUFFSYMB70: DATA280 Bit Offset */
#define JPEG_HUFFSYMB70_DATA280(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB70: DATA280 Bit Value */
#define JPEG_HUFFSYMB70_DATA281_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB70: DATA281 Bit Mask */
#define JPEG_HUFFSYMB70_DATA281_OFS                  8U                                          /*!< JPEG HUFFSYMB70: DATA281 Bit Offset */
#define JPEG_HUFFSYMB70_DATA281(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB70: DATA281 Bit Value */
#define JPEG_HUFFSYMB70_DATA282_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB70: DATA282 Bit Mask */
#define JPEG_HUFFSYMB70_DATA282_OFS                  16U                                          /*!< JPEG HUFFSYMB70: DATA282 Bit Offset */
#define JPEG_HUFFSYMB70_DATA282(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB70: DATA282 Bit Value */
#define JPEG_HUFFSYMB70_DATA283_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB70: DATA283 Bit Mask */
#define JPEG_HUFFSYMB70_DATA283_OFS                  24U                                          /*!< JPEG HUFFSYMB70: DATA283 Bit Offset */
#define JPEG_HUFFSYMB70_DATA283(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB70: DATA283 Bit Value */

 /* ===== JPEG HUFFSYMB71 Register definition ===== */
#define JPEG_HUFFSYMB71_DATA284_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB71: DATA284 Bit Mask */
#define JPEG_HUFFSYMB71_DATA284_OFS                  0U                                          /*!< JPEG HUFFSYMB71: DATA284 Bit Offset */
#define JPEG_HUFFSYMB71_DATA284(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB71: DATA284 Bit Value */
#define JPEG_HUFFSYMB71_DATA285_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB71: DATA285 Bit Mask */
#define JPEG_HUFFSYMB71_DATA285_OFS                  8U                                          /*!< JPEG HUFFSYMB71: DATA285 Bit Offset */
#define JPEG_HUFFSYMB71_DATA285(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB71: DATA285 Bit Value */
#define JPEG_HUFFSYMB71_DATA286_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB71: DATA286 Bit Mask */
#define JPEG_HUFFSYMB71_DATA286_OFS                  16U                                          /*!< JPEG HUFFSYMB71: DATA286 Bit Offset */
#define JPEG_HUFFSYMB71_DATA286(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB71: DATA286 Bit Value */
#define JPEG_HUFFSYMB71_DATA287_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB71: DATA287 Bit Mask */
#define JPEG_HUFFSYMB71_DATA287_OFS                  24U                                          /*!< JPEG HUFFSYMB71: DATA287 Bit Offset */
#define JPEG_HUFFSYMB71_DATA287(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB71: DATA287 Bit Value */

 /* ===== JPEG HUFFSYMB72 Register definition ===== */
#define JPEG_HUFFSYMB72_DATA288_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB72: DATA288 Bit Mask */
#define JPEG_HUFFSYMB72_DATA288_OFS                  0U                                          /*!< JPEG HUFFSYMB72: DATA288 Bit Offset */
#define JPEG_HUFFSYMB72_DATA288(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB72: DATA288 Bit Value */
#define JPEG_HUFFSYMB72_DATA289_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB72: DATA289 Bit Mask */
#define JPEG_HUFFSYMB72_DATA289_OFS                  8U                                          /*!< JPEG HUFFSYMB72: DATA289 Bit Offset */
#define JPEG_HUFFSYMB72_DATA289(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB72: DATA289 Bit Value */
#define JPEG_HUFFSYMB72_DATA290_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB72: DATA290 Bit Mask */
#define JPEG_HUFFSYMB72_DATA290_OFS                  16U                                          /*!< JPEG HUFFSYMB72: DATA290 Bit Offset */
#define JPEG_HUFFSYMB72_DATA290(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB72: DATA290 Bit Value */
#define JPEG_HUFFSYMB72_DATA291_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB72: DATA291 Bit Mask */
#define JPEG_HUFFSYMB72_DATA291_OFS                  24U                                          /*!< JPEG HUFFSYMB72: DATA291 Bit Offset */
#define JPEG_HUFFSYMB72_DATA291(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB72: DATA291 Bit Value */

 /* ===== JPEG HUFFSYMB73 Register definition ===== */
#define JPEG_HUFFSYMB73_DATA292_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB73: DATA292 Bit Mask */
#define JPEG_HUFFSYMB73_DATA292_OFS                  0U                                          /*!< JPEG HUFFSYMB73: DATA292 Bit Offset */
#define JPEG_HUFFSYMB73_DATA292(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB73: DATA292 Bit Value */
#define JPEG_HUFFSYMB73_DATA293_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB73: DATA293 Bit Mask */
#define JPEG_HUFFSYMB73_DATA293_OFS                  8U                                          /*!< JPEG HUFFSYMB73: DATA293 Bit Offset */
#define JPEG_HUFFSYMB73_DATA293(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB73: DATA293 Bit Value */
#define JPEG_HUFFSYMB73_DATA294_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB73: DATA294 Bit Mask */
#define JPEG_HUFFSYMB73_DATA294_OFS                  16U                                          /*!< JPEG HUFFSYMB73: DATA294 Bit Offset */
#define JPEG_HUFFSYMB73_DATA294(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB73: DATA294 Bit Value */
#define JPEG_HUFFSYMB73_DATA295_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB73: DATA295 Bit Mask */
#define JPEG_HUFFSYMB73_DATA295_OFS                  24U                                          /*!< JPEG HUFFSYMB73: DATA295 Bit Offset */
#define JPEG_HUFFSYMB73_DATA295(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB73: DATA295 Bit Value */

 /* ===== JPEG HUFFSYMB74 Register definition ===== */
#define JPEG_HUFFSYMB74_DATA296_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB74: DATA296 Bit Mask */
#define JPEG_HUFFSYMB74_DATA296_OFS                  0U                                          /*!< JPEG HUFFSYMB74: DATA296 Bit Offset */
#define JPEG_HUFFSYMB74_DATA296(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB74: DATA296 Bit Value */
#define JPEG_HUFFSYMB74_DATA297_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB74: DATA297 Bit Mask */
#define JPEG_HUFFSYMB74_DATA297_OFS                  8U                                          /*!< JPEG HUFFSYMB74: DATA297 Bit Offset */
#define JPEG_HUFFSYMB74_DATA297(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB74: DATA297 Bit Value */
#define JPEG_HUFFSYMB74_DATA298_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB74: DATA298 Bit Mask */
#define JPEG_HUFFSYMB74_DATA298_OFS                  16U                                          /*!< JPEG HUFFSYMB74: DATA298 Bit Offset */
#define JPEG_HUFFSYMB74_DATA298(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB74: DATA298 Bit Value */
#define JPEG_HUFFSYMB74_DATA299_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB74: DATA299 Bit Mask */
#define JPEG_HUFFSYMB74_DATA299_OFS                  24U                                          /*!< JPEG HUFFSYMB74: DATA299 Bit Offset */
#define JPEG_HUFFSYMB74_DATA299(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB74: DATA299 Bit Value */

 /* ===== JPEG HUFFSYMB75 Register definition ===== */
#define JPEG_HUFFSYMB75_DATA300_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB75: DATA300 Bit Mask */
#define JPEG_HUFFSYMB75_DATA300_OFS                  0U                                          /*!< JPEG HUFFSYMB75: DATA300 Bit Offset */
#define JPEG_HUFFSYMB75_DATA300(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB75: DATA300 Bit Value */
#define JPEG_HUFFSYMB75_DATA301_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB75: DATA301 Bit Mask */
#define JPEG_HUFFSYMB75_DATA301_OFS                  8U                                          /*!< JPEG HUFFSYMB75: DATA301 Bit Offset */
#define JPEG_HUFFSYMB75_DATA301(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB75: DATA301 Bit Value */
#define JPEG_HUFFSYMB75_DATA302_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB75: DATA302 Bit Mask */
#define JPEG_HUFFSYMB75_DATA302_OFS                  16U                                          /*!< JPEG HUFFSYMB75: DATA302 Bit Offset */
#define JPEG_HUFFSYMB75_DATA302(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB75: DATA302 Bit Value */
#define JPEG_HUFFSYMB75_DATA303_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB75: DATA303 Bit Mask */
#define JPEG_HUFFSYMB75_DATA303_OFS                  24U                                          /*!< JPEG HUFFSYMB75: DATA303 Bit Offset */
#define JPEG_HUFFSYMB75_DATA303(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB75: DATA303 Bit Value */

 /* ===== JPEG HUFFSYMB76 Register definition ===== */
#define JPEG_HUFFSYMB76_DATA304_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB76: DATA304 Bit Mask */
#define JPEG_HUFFSYMB76_DATA304_OFS                  0U                                          /*!< JPEG HUFFSYMB76: DATA304 Bit Offset */
#define JPEG_HUFFSYMB76_DATA304(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB76: DATA304 Bit Value */
#define JPEG_HUFFSYMB76_DATA305_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB76: DATA305 Bit Mask */
#define JPEG_HUFFSYMB76_DATA305_OFS                  8U                                          /*!< JPEG HUFFSYMB76: DATA305 Bit Offset */
#define JPEG_HUFFSYMB76_DATA305(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB76: DATA305 Bit Value */
#define JPEG_HUFFSYMB76_DATA306_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB76: DATA306 Bit Mask */
#define JPEG_HUFFSYMB76_DATA306_OFS                  16U                                          /*!< JPEG HUFFSYMB76: DATA306 Bit Offset */
#define JPEG_HUFFSYMB76_DATA306(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB76: DATA306 Bit Value */
#define JPEG_HUFFSYMB76_DATA307_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB76: DATA307 Bit Mask */
#define JPEG_HUFFSYMB76_DATA307_OFS                  24U                                          /*!< JPEG HUFFSYMB76: DATA307 Bit Offset */
#define JPEG_HUFFSYMB76_DATA307(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB76: DATA307 Bit Value */

 /* ===== JPEG HUFFSYMB77 Register definition ===== */
#define JPEG_HUFFSYMB77_DATA308_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB77: DATA308 Bit Mask */
#define JPEG_HUFFSYMB77_DATA308_OFS                  0U                                          /*!< JPEG HUFFSYMB77: DATA308 Bit Offset */
#define JPEG_HUFFSYMB77_DATA308(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB77: DATA308 Bit Value */
#define JPEG_HUFFSYMB77_DATA309_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB77: DATA309 Bit Mask */
#define JPEG_HUFFSYMB77_DATA309_OFS                  8U                                          /*!< JPEG HUFFSYMB77: DATA309 Bit Offset */
#define JPEG_HUFFSYMB77_DATA309(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB77: DATA309 Bit Value */
#define JPEG_HUFFSYMB77_DATA310_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB77: DATA310 Bit Mask */
#define JPEG_HUFFSYMB77_DATA310_OFS                  16U                                          /*!< JPEG HUFFSYMB77: DATA310 Bit Offset */
#define JPEG_HUFFSYMB77_DATA310(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB77: DATA310 Bit Value */
#define JPEG_HUFFSYMB77_DATA311_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB77: DATA311 Bit Mask */
#define JPEG_HUFFSYMB77_DATA311_OFS                  24U                                          /*!< JPEG HUFFSYMB77: DATA311 Bit Offset */
#define JPEG_HUFFSYMB77_DATA311(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB77: DATA311 Bit Value */

 /* ===== JPEG HUFFSYMB78 Register definition ===== */
#define JPEG_HUFFSYMB78_DATA312_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB78: DATA312 Bit Mask */
#define JPEG_HUFFSYMB78_DATA312_OFS                  0U                                          /*!< JPEG HUFFSYMB78: DATA312 Bit Offset */
#define JPEG_HUFFSYMB78_DATA312(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB78: DATA312 Bit Value */
#define JPEG_HUFFSYMB78_DATA313_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB78: DATA313 Bit Mask */
#define JPEG_HUFFSYMB78_DATA313_OFS                  8U                                          /*!< JPEG HUFFSYMB78: DATA313 Bit Offset */
#define JPEG_HUFFSYMB78_DATA313(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB78: DATA313 Bit Value */
#define JPEG_HUFFSYMB78_DATA314_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB78: DATA314 Bit Mask */
#define JPEG_HUFFSYMB78_DATA314_OFS                  16U                                          /*!< JPEG HUFFSYMB78: DATA314 Bit Offset */
#define JPEG_HUFFSYMB78_DATA314(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB78: DATA314 Bit Value */
#define JPEG_HUFFSYMB78_DATA315_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB78: DATA315 Bit Mask */
#define JPEG_HUFFSYMB78_DATA315_OFS                  24U                                          /*!< JPEG HUFFSYMB78: DATA315 Bit Offset */
#define JPEG_HUFFSYMB78_DATA315(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB78: DATA315 Bit Value */

 /* ===== JPEG HUFFSYMB79 Register definition ===== */
#define JPEG_HUFFSYMB79_DATA316_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB79: DATA316 Bit Mask */
#define JPEG_HUFFSYMB79_DATA316_OFS                  0U                                          /*!< JPEG HUFFSYMB79: DATA316 Bit Offset */
#define JPEG_HUFFSYMB79_DATA316(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB79: DATA316 Bit Value */
#define JPEG_HUFFSYMB79_DATA317_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB79: DATA317 Bit Mask */
#define JPEG_HUFFSYMB79_DATA317_OFS                  8U                                          /*!< JPEG HUFFSYMB79: DATA317 Bit Offset */
#define JPEG_HUFFSYMB79_DATA317(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB79: DATA317 Bit Value */
#define JPEG_HUFFSYMB79_DATA318_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB79: DATA318 Bit Mask */
#define JPEG_HUFFSYMB79_DATA318_OFS                  16U                                          /*!< JPEG HUFFSYMB79: DATA318 Bit Offset */
#define JPEG_HUFFSYMB79_DATA318(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB79: DATA318 Bit Value */
#define JPEG_HUFFSYMB79_DATA319_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB79: DATA319 Bit Mask */
#define JPEG_HUFFSYMB79_DATA319_OFS                  24U                                          /*!< JPEG HUFFSYMB79: DATA319 Bit Offset */
#define JPEG_HUFFSYMB79_DATA319(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB79: DATA319 Bit Value */

 /* ===== JPEG HUFFSYMB80 Register definition ===== */
#define JPEG_HUFFSYMB80_DATA320_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB80: DATA320 Bit Mask */
#define JPEG_HUFFSYMB80_DATA320_OFS                  0U                                          /*!< JPEG HUFFSYMB80: DATA320 Bit Offset */
#define JPEG_HUFFSYMB80_DATA320(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB80: DATA320 Bit Value */
#define JPEG_HUFFSYMB80_DATA321_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB80: DATA321 Bit Mask */
#define JPEG_HUFFSYMB80_DATA321_OFS                  8U                                          /*!< JPEG HUFFSYMB80: DATA321 Bit Offset */
#define JPEG_HUFFSYMB80_DATA321(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB80: DATA321 Bit Value */
#define JPEG_HUFFSYMB80_DATA322_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB80: DATA322 Bit Mask */
#define JPEG_HUFFSYMB80_DATA322_OFS                  16U                                          /*!< JPEG HUFFSYMB80: DATA322 Bit Offset */
#define JPEG_HUFFSYMB80_DATA322(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB80: DATA322 Bit Value */
#define JPEG_HUFFSYMB80_DATA323_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB80: DATA323 Bit Mask */
#define JPEG_HUFFSYMB80_DATA323_OFS                  24U                                          /*!< JPEG HUFFSYMB80: DATA323 Bit Offset */
#define JPEG_HUFFSYMB80_DATA323(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB80: DATA323 Bit Value */

 /* ===== JPEG HUFFSYMB81 Register definition ===== */
#define JPEG_HUFFSYMB81_DATA324_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB81: DATA324 Bit Mask */
#define JPEG_HUFFSYMB81_DATA324_OFS                  0U                                          /*!< JPEG HUFFSYMB81: DATA324 Bit Offset */
#define JPEG_HUFFSYMB81_DATA324(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB81: DATA324 Bit Value */
#define JPEG_HUFFSYMB81_DATA325_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB81: DATA325 Bit Mask */
#define JPEG_HUFFSYMB81_DATA325_OFS                  8U                                          /*!< JPEG HUFFSYMB81: DATA325 Bit Offset */
#define JPEG_HUFFSYMB81_DATA325(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB81: DATA325 Bit Value */
#define JPEG_HUFFSYMB81_DATA326_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB81: DATA326 Bit Mask */
#define JPEG_HUFFSYMB81_DATA326_OFS                  16U                                          /*!< JPEG HUFFSYMB81: DATA326 Bit Offset */
#define JPEG_HUFFSYMB81_DATA326(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB81: DATA326 Bit Value */
#define JPEG_HUFFSYMB81_DATA327_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB81: DATA327 Bit Mask */
#define JPEG_HUFFSYMB81_DATA327_OFS                  24U                                          /*!< JPEG HUFFSYMB81: DATA327 Bit Offset */
#define JPEG_HUFFSYMB81_DATA327(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB81: DATA327 Bit Value */

 /* ===== JPEG HUFFSYMB82 Register definition ===== */
#define JPEG_HUFFSYMB82_DATA328_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB82: DATA328 Bit Mask */
#define JPEG_HUFFSYMB82_DATA328_OFS                  0U                                          /*!< JPEG HUFFSYMB82: DATA328 Bit Offset */
#define JPEG_HUFFSYMB82_DATA328(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB82: DATA328 Bit Value */
#define JPEG_HUFFSYMB82_DATA329_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB82: DATA329 Bit Mask */
#define JPEG_HUFFSYMB82_DATA329_OFS                  8U                                          /*!< JPEG HUFFSYMB82: DATA329 Bit Offset */
#define JPEG_HUFFSYMB82_DATA329(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB82: DATA329 Bit Value */
#define JPEG_HUFFSYMB82_DATA330_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB82: DATA330 Bit Mask */
#define JPEG_HUFFSYMB82_DATA330_OFS                  16U                                          /*!< JPEG HUFFSYMB82: DATA330 Bit Offset */
#define JPEG_HUFFSYMB82_DATA330(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB82: DATA330 Bit Value */
#define JPEG_HUFFSYMB82_DATA331_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB82: DATA331 Bit Mask */
#define JPEG_HUFFSYMB82_DATA331_OFS                  24U                                          /*!< JPEG HUFFSYMB82: DATA331 Bit Offset */
#define JPEG_HUFFSYMB82_DATA331(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB82: DATA331 Bit Value */

 /* ===== JPEG HUFFSYMB83 Register definition ===== */
#define JPEG_HUFFSYMB83_DATA332_MASK                 BITS(0,7)                                   /*!< JPEG HUFFSYMB83: DATA332 Bit Mask */
#define JPEG_HUFFSYMB83_DATA332_OFS                  0U                                          /*!< JPEG HUFFSYMB83: DATA332 Bit Offset */
#define JPEG_HUFFSYMB83_DATA332(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFSYMB83: DATA332 Bit Value */
#define JPEG_HUFFSYMB83_DATA333_MASK                 BITS(8,15)                                   /*!< JPEG HUFFSYMB83: DATA333 Bit Mask */
#define JPEG_HUFFSYMB83_DATA333_OFS                  8U                                          /*!< JPEG HUFFSYMB83: DATA333 Bit Offset */
#define JPEG_HUFFSYMB83_DATA333(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFSYMB83: DATA333 Bit Value */
#define JPEG_HUFFSYMB83_DATA334_MASK                 BITS(16,23)                                   /*!< JPEG HUFFSYMB83: DATA334 Bit Mask */
#define JPEG_HUFFSYMB83_DATA334_OFS                  16U                                          /*!< JPEG HUFFSYMB83: DATA334 Bit Offset */
#define JPEG_HUFFSYMB83_DATA334(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFSYMB83: DATA334 Bit Value */
#define JPEG_HUFFSYMB83_DATA335_MASK                 BITS(24,31)                                   /*!< JPEG HUFFSYMB83: DATA335 Bit Mask */
#define JPEG_HUFFSYMB83_DATA335_OFS                  24U                                          /*!< JPEG HUFFSYMB83: DATA335 Bit Offset */
#define JPEG_HUFFSYMB83_DATA335(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFSYMB83: DATA335 Bit Value */

 /* ===== JPEG DHTMEM0 Register definition ===== */
#define JPEG_DHTMEM0_DATA0_MASK                   BITS(0,7)                                   /*!< JPEG DHTMEM0: DATA0 Bit Mask */
#define JPEG_DHTMEM0_DATA0_OFS                    0U                                          /*!< JPEG DHTMEM0: DATA0 Bit Offset */
#define JPEG_DHTMEM0_DATA0(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM0: DATA0 Bit Value */
#define JPEG_DHTMEM0_DATA1_MASK                   BITS(8,15)                                   /*!< JPEG DHTMEM0: DATA1 Bit Mask */
#define JPEG_DHTMEM0_DATA1_OFS                    8U                                          /*!< JPEG DHTMEM0: DATA1 Bit Offset */
#define JPEG_DHTMEM0_DATA1(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM0: DATA1 Bit Value */
#define JPEG_DHTMEM0_DATA2_MASK                   BITS(16,23)                                   /*!< JPEG DHTMEM0: DATA2 Bit Mask */
#define JPEG_DHTMEM0_DATA2_OFS                    16U                                          /*!< JPEG DHTMEM0: DATA2 Bit Offset */
#define JPEG_DHTMEM0_DATA2(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM0: DATA2 Bit Value */
#define JPEG_DHTMEM0_DATA3_MASK                   BITS(24,31)                                   /*!< JPEG DHTMEM0: DATA3 Bit Mask */
#define JPEG_DHTMEM0_DATA3_OFS                    24U                                          /*!< JPEG DHTMEM0: DATA3 Bit Offset */
#define JPEG_DHTMEM0_DATA3(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM0: DATA3 Bit Value */

 /* ===== JPEG DHTMEM1 Register definition ===== */
#define JPEG_DHTMEM1_DATA4_MASK                   BITS(0,7)                                   /*!< JPEG DHTMEM1: DATA4 Bit Mask */
#define JPEG_DHTMEM1_DATA4_OFS                    0U                                          /*!< JPEG DHTMEM1: DATA4 Bit Offset */
#define JPEG_DHTMEM1_DATA4(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM1: DATA4 Bit Value */
#define JPEG_DHTMEM1_DATA5_MASK                   BITS(8,15)                                   /*!< JPEG DHTMEM1: DATA5 Bit Mask */
#define JPEG_DHTMEM1_DATA5_OFS                    8U                                          /*!< JPEG DHTMEM1: DATA5 Bit Offset */
#define JPEG_DHTMEM1_DATA5(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM1: DATA5 Bit Value */
#define JPEG_DHTMEM1_DATA6_MASK                   BITS(16,23)                                   /*!< JPEG DHTMEM1: DATA6 Bit Mask */
#define JPEG_DHTMEM1_DATA6_OFS                    16U                                          /*!< JPEG DHTMEM1: DATA6 Bit Offset */
#define JPEG_DHTMEM1_DATA6(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM1: DATA6 Bit Value */
#define JPEG_DHTMEM1_DATA7_MASK                   BITS(24,31)                                   /*!< JPEG DHTMEM1: DATA7 Bit Mask */
#define JPEG_DHTMEM1_DATA7_OFS                    24U                                          /*!< JPEG DHTMEM1: DATA7 Bit Offset */
#define JPEG_DHTMEM1_DATA7(regval)                (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM1: DATA7 Bit Value */

 /* ===== JPEG DHTMEM2 Register definition ===== */
#define JPEG_DHTMEM2_DATA8_MASK                   BITS(0,7)                                   /*!< JPEG DHTMEM2: DATA8 Bit Mask */
#define JPEG_DHTMEM2_DATA8_OFS                    0U                                          /*!< JPEG DHTMEM2: DATA8 Bit Offset */
#define JPEG_DHTMEM2_DATA8(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM2: DATA8 Bit Value */
#define JPEG_DHTMEM2_DATA9_MASK                   BITS(8,15)                                   /*!< JPEG DHTMEM2: DATA9 Bit Mask */
#define JPEG_DHTMEM2_DATA9_OFS                    8U                                          /*!< JPEG DHTMEM2: DATA9 Bit Offset */
#define JPEG_DHTMEM2_DATA9(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM2: DATA9 Bit Value */
#define JPEG_DHTMEM2_DATA10_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM2: DATA10 Bit Mask */
#define JPEG_DHTMEM2_DATA10_OFS                   16U                                          /*!< JPEG DHTMEM2: DATA10 Bit Offset */
#define JPEG_DHTMEM2_DATA10(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM2: DATA10 Bit Value */
#define JPEG_DHTMEM2_DATA11_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM2: DATA11 Bit Mask */
#define JPEG_DHTMEM2_DATA11_OFS                   24U                                          /*!< JPEG DHTMEM2: DATA11 Bit Offset */
#define JPEG_DHTMEM2_DATA11(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM2: DATA11 Bit Value */

 /* ===== JPEG DHTMEM3 Register definition ===== */
#define JPEG_DHTMEM3_DATA12_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM3: DATA12 Bit Mask */
#define JPEG_DHTMEM3_DATA12_OFS                   0U                                          /*!< JPEG DHTMEM3: DATA12 Bit Offset */
#define JPEG_DHTMEM3_DATA12(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM3: DATA12 Bit Value */
#define JPEG_DHTMEM3_DATA13_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM3: DATA13 Bit Mask */
#define JPEG_DHTMEM3_DATA13_OFS                   8U                                          /*!< JPEG DHTMEM3: DATA13 Bit Offset */
#define JPEG_DHTMEM3_DATA13(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM3: DATA13 Bit Value */
#define JPEG_DHTMEM3_DATA14_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM3: DATA14 Bit Mask */
#define JPEG_DHTMEM3_DATA14_OFS                   16U                                          /*!< JPEG DHTMEM3: DATA14 Bit Offset */
#define JPEG_DHTMEM3_DATA14(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM3: DATA14 Bit Value */
#define JPEG_DHTMEM3_DATA15_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM3: DATA15 Bit Mask */
#define JPEG_DHTMEM3_DATA15_OFS                   24U                                          /*!< JPEG DHTMEM3: DATA15 Bit Offset */
#define JPEG_DHTMEM3_DATA15(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM3: DATA15 Bit Value */

 /* ===== JPEG DHTMEM4 Register definition ===== */
#define JPEG_DHTMEM4_DATA16_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM4: DATA16 Bit Mask */
#define JPEG_DHTMEM4_DATA16_OFS                   0U                                          /*!< JPEG DHTMEM4: DATA16 Bit Offset */
#define JPEG_DHTMEM4_DATA16(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM4: DATA16 Bit Value */
#define JPEG_DHTMEM4_DATA17_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM4: DATA17 Bit Mask */
#define JPEG_DHTMEM4_DATA17_OFS                   8U                                          /*!< JPEG DHTMEM4: DATA17 Bit Offset */
#define JPEG_DHTMEM4_DATA17(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM4: DATA17 Bit Value */
#define JPEG_DHTMEM4_DATA18_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM4: DATA18 Bit Mask */
#define JPEG_DHTMEM4_DATA18_OFS                   16U                                          /*!< JPEG DHTMEM4: DATA18 Bit Offset */
#define JPEG_DHTMEM4_DATA18(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM4: DATA18 Bit Value */
#define JPEG_DHTMEM4_DATA19_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM4: DATA19 Bit Mask */
#define JPEG_DHTMEM4_DATA19_OFS                   24U                                          /*!< JPEG DHTMEM4: DATA19 Bit Offset */
#define JPEG_DHTMEM4_DATA19(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM4: DATA19 Bit Value */

 /* ===== JPEG DHTMEM5 Register definition ===== */
#define JPEG_DHTMEM5_DATA20_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM5: DATA20 Bit Mask */
#define JPEG_DHTMEM5_DATA20_OFS                   0U                                          /*!< JPEG DHTMEM5: DATA20 Bit Offset */
#define JPEG_DHTMEM5_DATA20(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM5: DATA20 Bit Value */
#define JPEG_DHTMEM5_DATA21_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM5: DATA21 Bit Mask */
#define JPEG_DHTMEM5_DATA21_OFS                   8U                                          /*!< JPEG DHTMEM5: DATA21 Bit Offset */
#define JPEG_DHTMEM5_DATA21(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM5: DATA21 Bit Value */
#define JPEG_DHTMEM5_DATA22_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM5: DATA22 Bit Mask */
#define JPEG_DHTMEM5_DATA22_OFS                   16U                                          /*!< JPEG DHTMEM5: DATA22 Bit Offset */
#define JPEG_DHTMEM5_DATA22(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM5: DATA22 Bit Value */
#define JPEG_DHTMEM5_DATA23_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM5: DATA23 Bit Mask */
#define JPEG_DHTMEM5_DATA23_OFS                   24U                                          /*!< JPEG DHTMEM5: DATA23 Bit Offset */
#define JPEG_DHTMEM5_DATA23(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM5: DATA23 Bit Value */

 /* ===== JPEG DHTMEM6 Register definition ===== */
#define JPEG_DHTMEM6_DATA24_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM6: DATA24 Bit Mask */
#define JPEG_DHTMEM6_DATA24_OFS                   0U                                          /*!< JPEG DHTMEM6: DATA24 Bit Offset */
#define JPEG_DHTMEM6_DATA24(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM6: DATA24 Bit Value */
#define JPEG_DHTMEM6_DATA25_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM6: DATA25 Bit Mask */
#define JPEG_DHTMEM6_DATA25_OFS                   8U                                          /*!< JPEG DHTMEM6: DATA25 Bit Offset */
#define JPEG_DHTMEM6_DATA25(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM6: DATA25 Bit Value */
#define JPEG_DHTMEM6_DATA26_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM6: DATA26 Bit Mask */
#define JPEG_DHTMEM6_DATA26_OFS                   16U                                          /*!< JPEG DHTMEM6: DATA26 Bit Offset */
#define JPEG_DHTMEM6_DATA26(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM6: DATA26 Bit Value */
#define JPEG_DHTMEM6_DATA27_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM6: DATA27 Bit Mask */
#define JPEG_DHTMEM6_DATA27_OFS                   24U                                          /*!< JPEG DHTMEM6: DATA27 Bit Offset */
#define JPEG_DHTMEM6_DATA27(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM6: DATA27 Bit Value */

 /* ===== JPEG DHTMEM7 Register definition ===== */
#define JPEG_DHTMEM7_DATA28_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM7: DATA28 Bit Mask */
#define JPEG_DHTMEM7_DATA28_OFS                   0U                                          /*!< JPEG DHTMEM7: DATA28 Bit Offset */
#define JPEG_DHTMEM7_DATA28(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM7: DATA28 Bit Value */
#define JPEG_DHTMEM7_DATA29_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM7: DATA29 Bit Mask */
#define JPEG_DHTMEM7_DATA29_OFS                   8U                                          /*!< JPEG DHTMEM7: DATA29 Bit Offset */
#define JPEG_DHTMEM7_DATA29(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM7: DATA29 Bit Value */
#define JPEG_DHTMEM7_DATA30_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM7: DATA30 Bit Mask */
#define JPEG_DHTMEM7_DATA30_OFS                   16U                                          /*!< JPEG DHTMEM7: DATA30 Bit Offset */
#define JPEG_DHTMEM7_DATA30(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM7: DATA30 Bit Value */
#define JPEG_DHTMEM7_DATA31_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM7: DATA31 Bit Mask */
#define JPEG_DHTMEM7_DATA31_OFS                   24U                                          /*!< JPEG DHTMEM7: DATA31 Bit Offset */
#define JPEG_DHTMEM7_DATA31(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM7: DATA31 Bit Value */

 /* ===== JPEG DHTMEM8 Register definition ===== */
#define JPEG_DHTMEM8_DATA32_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM8: DATA32 Bit Mask */
#define JPEG_DHTMEM8_DATA32_OFS                   0U                                          /*!< JPEG DHTMEM8: DATA32 Bit Offset */
#define JPEG_DHTMEM8_DATA32(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM8: DATA32 Bit Value */
#define JPEG_DHTMEM8_DATA33_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM8: DATA33 Bit Mask */
#define JPEG_DHTMEM8_DATA33_OFS                   8U                                          /*!< JPEG DHTMEM8: DATA33 Bit Offset */
#define JPEG_DHTMEM8_DATA33(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM8: DATA33 Bit Value */
#define JPEG_DHTMEM8_DATA34_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM8: DATA34 Bit Mask */
#define JPEG_DHTMEM8_DATA34_OFS                   16U                                          /*!< JPEG DHTMEM8: DATA34 Bit Offset */
#define JPEG_DHTMEM8_DATA34(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM8: DATA34 Bit Value */
#define JPEG_DHTMEM8_DATA35_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM8: DATA35 Bit Mask */
#define JPEG_DHTMEM8_DATA35_OFS                   24U                                          /*!< JPEG DHTMEM8: DATA35 Bit Offset */
#define JPEG_DHTMEM8_DATA35(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM8: DATA35 Bit Value */

 /* ===== JPEG DHTMEM9 Register definition ===== */
#define JPEG_DHTMEM9_DATA36_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM9: DATA36 Bit Mask */
#define JPEG_DHTMEM9_DATA36_OFS                   0U                                          /*!< JPEG DHTMEM9: DATA36 Bit Offset */
#define JPEG_DHTMEM9_DATA36(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM9: DATA36 Bit Value */
#define JPEG_DHTMEM9_DATA37_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM9: DATA37 Bit Mask */
#define JPEG_DHTMEM9_DATA37_OFS                   8U                                          /*!< JPEG DHTMEM9: DATA37 Bit Offset */
#define JPEG_DHTMEM9_DATA37(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM9: DATA37 Bit Value */
#define JPEG_DHTMEM9_DATA38_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM9: DATA38 Bit Mask */
#define JPEG_DHTMEM9_DATA38_OFS                   16U                                          /*!< JPEG DHTMEM9: DATA38 Bit Offset */
#define JPEG_DHTMEM9_DATA38(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM9: DATA38 Bit Value */
#define JPEG_DHTMEM9_DATA39_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM9: DATA39 Bit Mask */
#define JPEG_DHTMEM9_DATA39_OFS                   24U                                          /*!< JPEG DHTMEM9: DATA39 Bit Offset */
#define JPEG_DHTMEM9_DATA39(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM9: DATA39 Bit Value */

 /* ===== JPEG DHTMEM10 Register definition ===== */
#define JPEG_DHTMEM10_DATA40_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM10: DATA40 Bit Mask */
#define JPEG_DHTMEM10_DATA40_OFS                   0U                                          /*!< JPEG DHTMEM10: DATA40 Bit Offset */
#define JPEG_DHTMEM10_DATA40(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM10: DATA40 Bit Value */
#define JPEG_DHTMEM10_DATA41_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM10: DATA41 Bit Mask */
#define JPEG_DHTMEM10_DATA41_OFS                   8U                                          /*!< JPEG DHTMEM10: DATA41 Bit Offset */
#define JPEG_DHTMEM10_DATA41(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM10: DATA41 Bit Value */
#define JPEG_DHTMEM10_DATA42_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM10: DATA42 Bit Mask */
#define JPEG_DHTMEM10_DATA42_OFS                   16U                                          /*!< JPEG DHTMEM10: DATA42 Bit Offset */
#define JPEG_DHTMEM10_DATA42(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM10: DATA42 Bit Value */
#define JPEG_DHTMEM10_DATA43_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM10: DATA43 Bit Mask */
#define JPEG_DHTMEM10_DATA43_OFS                   24U                                          /*!< JPEG DHTMEM10: DATA43 Bit Offset */
#define JPEG_DHTMEM10_DATA43(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM10: DATA43 Bit Value */

 /* ===== JPEG DHTMEM11 Register definition ===== */
#define JPEG_DHTMEM11_DATA44_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM11: DATA44 Bit Mask */
#define JPEG_DHTMEM11_DATA44_OFS                   0U                                          /*!< JPEG DHTMEM11: DATA44 Bit Offset */
#define JPEG_DHTMEM11_DATA44(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM11: DATA44 Bit Value */
#define JPEG_DHTMEM11_DATA45_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM11: DATA45 Bit Mask */
#define JPEG_DHTMEM11_DATA45_OFS                   8U                                          /*!< JPEG DHTMEM11: DATA45 Bit Offset */
#define JPEG_DHTMEM11_DATA45(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM11: DATA45 Bit Value */
#define JPEG_DHTMEM11_DATA46_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM11: DATA46 Bit Mask */
#define JPEG_DHTMEM11_DATA46_OFS                   16U                                          /*!< JPEG DHTMEM11: DATA46 Bit Offset */
#define JPEG_DHTMEM11_DATA46(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM11: DATA46 Bit Value */
#define JPEG_DHTMEM11_DATA47_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM11: DATA47 Bit Mask */
#define JPEG_DHTMEM11_DATA47_OFS                   24U                                          /*!< JPEG DHTMEM11: DATA47 Bit Offset */
#define JPEG_DHTMEM11_DATA47(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM11: DATA47 Bit Value */

 /* ===== JPEG DHTMEM12 Register definition ===== */
#define JPEG_DHTMEM12_DATA48_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM12: DATA48 Bit Mask */
#define JPEG_DHTMEM12_DATA48_OFS                   0U                                          /*!< JPEG DHTMEM12: DATA48 Bit Offset */
#define JPEG_DHTMEM12_DATA48(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM12: DATA48 Bit Value */
#define JPEG_DHTMEM12_DATA49_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM12: DATA49 Bit Mask */
#define JPEG_DHTMEM12_DATA49_OFS                   8U                                          /*!< JPEG DHTMEM12: DATA49 Bit Offset */
#define JPEG_DHTMEM12_DATA49(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM12: DATA49 Bit Value */
#define JPEG_DHTMEM12_DATA50_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM12: DATA50 Bit Mask */
#define JPEG_DHTMEM12_DATA50_OFS                   16U                                          /*!< JPEG DHTMEM12: DATA50 Bit Offset */
#define JPEG_DHTMEM12_DATA50(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM12: DATA50 Bit Value */
#define JPEG_DHTMEM12_DATA51_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM12: DATA51 Bit Mask */
#define JPEG_DHTMEM12_DATA51_OFS                   24U                                          /*!< JPEG DHTMEM12: DATA51 Bit Offset */
#define JPEG_DHTMEM12_DATA51(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM12: DATA51 Bit Value */

 /* ===== JPEG DHTMEM13 Register definition ===== */
#define JPEG_DHTMEM13_DATA52_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM13: DATA52 Bit Mask */
#define JPEG_DHTMEM13_DATA52_OFS                   0U                                          /*!< JPEG DHTMEM13: DATA52 Bit Offset */
#define JPEG_DHTMEM13_DATA52(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM13: DATA52 Bit Value */
#define JPEG_DHTMEM13_DATA53_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM13: DATA53 Bit Mask */
#define JPEG_DHTMEM13_DATA53_OFS                   8U                                          /*!< JPEG DHTMEM13: DATA53 Bit Offset */
#define JPEG_DHTMEM13_DATA53(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM13: DATA53 Bit Value */
#define JPEG_DHTMEM13_DATA54_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM13: DATA54 Bit Mask */
#define JPEG_DHTMEM13_DATA54_OFS                   16U                                          /*!< JPEG DHTMEM13: DATA54 Bit Offset */
#define JPEG_DHTMEM13_DATA54(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM13: DATA54 Bit Value */
#define JPEG_DHTMEM13_DATA55_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM13: DATA55 Bit Mask */
#define JPEG_DHTMEM13_DATA55_OFS                   24U                                          /*!< JPEG DHTMEM13: DATA55 Bit Offset */
#define JPEG_DHTMEM13_DATA55(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM13: DATA55 Bit Value */

 /* ===== JPEG DHTMEM14 Register definition ===== */
#define JPEG_DHTMEM14_DATA56_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM14: DATA56 Bit Mask */
#define JPEG_DHTMEM14_DATA56_OFS                   0U                                          /*!< JPEG DHTMEM14: DATA56 Bit Offset */
#define JPEG_DHTMEM14_DATA56(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM14: DATA56 Bit Value */
#define JPEG_DHTMEM14_DATA57_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM14: DATA57 Bit Mask */
#define JPEG_DHTMEM14_DATA57_OFS                   8U                                          /*!< JPEG DHTMEM14: DATA57 Bit Offset */
#define JPEG_DHTMEM14_DATA57(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM14: DATA57 Bit Value */
#define JPEG_DHTMEM14_DATA58_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM14: DATA58 Bit Mask */
#define JPEG_DHTMEM14_DATA58_OFS                   16U                                          /*!< JPEG DHTMEM14: DATA58 Bit Offset */
#define JPEG_DHTMEM14_DATA58(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM14: DATA58 Bit Value */
#define JPEG_DHTMEM14_DATA59_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM14: DATA59 Bit Mask */
#define JPEG_DHTMEM14_DATA59_OFS                   24U                                          /*!< JPEG DHTMEM14: DATA59 Bit Offset */
#define JPEG_DHTMEM14_DATA59(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM14: DATA59 Bit Value */

 /* ===== JPEG DHTMEM15 Register definition ===== */
#define JPEG_DHTMEM15_DATA60_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM15: DATA60 Bit Mask */
#define JPEG_DHTMEM15_DATA60_OFS                   0U                                          /*!< JPEG DHTMEM15: DATA60 Bit Offset */
#define JPEG_DHTMEM15_DATA60(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM15: DATA60 Bit Value */
#define JPEG_DHTMEM15_DATA61_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM15: DATA61 Bit Mask */
#define JPEG_DHTMEM15_DATA61_OFS                   8U                                          /*!< JPEG DHTMEM15: DATA61 Bit Offset */
#define JPEG_DHTMEM15_DATA61(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM15: DATA61 Bit Value */
#define JPEG_DHTMEM15_DATA62_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM15: DATA62 Bit Mask */
#define JPEG_DHTMEM15_DATA62_OFS                   16U                                          /*!< JPEG DHTMEM15: DATA62 Bit Offset */
#define JPEG_DHTMEM15_DATA62(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM15: DATA62 Bit Value */
#define JPEG_DHTMEM15_DATA63_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM15: DATA63 Bit Mask */
#define JPEG_DHTMEM15_DATA63_OFS                   24U                                          /*!< JPEG DHTMEM15: DATA63 Bit Offset */
#define JPEG_DHTMEM15_DATA63(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM15: DATA63 Bit Value */

 /* ===== JPEG DHTMEM16 Register definition ===== */
#define JPEG_DHTMEM16_DATA64_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM16: DATA64 Bit Mask */
#define JPEG_DHTMEM16_DATA64_OFS                   0U                                          /*!< JPEG DHTMEM16: DATA64 Bit Offset */
#define JPEG_DHTMEM16_DATA64(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM16: DATA64 Bit Value */
#define JPEG_DHTMEM16_DATA65_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM16: DATA65 Bit Mask */
#define JPEG_DHTMEM16_DATA65_OFS                   8U                                          /*!< JPEG DHTMEM16: DATA65 Bit Offset */
#define JPEG_DHTMEM16_DATA65(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM16: DATA65 Bit Value */
#define JPEG_DHTMEM16_DATA66_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM16: DATA66 Bit Mask */
#define JPEG_DHTMEM16_DATA66_OFS                   16U                                          /*!< JPEG DHTMEM16: DATA66 Bit Offset */
#define JPEG_DHTMEM16_DATA66(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM16: DATA66 Bit Value */
#define JPEG_DHTMEM16_DATA67_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM16: DATA67 Bit Mask */
#define JPEG_DHTMEM16_DATA67_OFS                   24U                                          /*!< JPEG DHTMEM16: DATA67 Bit Offset */
#define JPEG_DHTMEM16_DATA67(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM16: DATA67 Bit Value */

 /* ===== JPEG DHTMEM17 Register definition ===== */
#define JPEG_DHTMEM17_DATA68_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM17: DATA68 Bit Mask */
#define JPEG_DHTMEM17_DATA68_OFS                   0U                                          /*!< JPEG DHTMEM17: DATA68 Bit Offset */
#define JPEG_DHTMEM17_DATA68(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM17: DATA68 Bit Value */
#define JPEG_DHTMEM17_DATA69_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM17: DATA69 Bit Mask */
#define JPEG_DHTMEM17_DATA69_OFS                   8U                                          /*!< JPEG DHTMEM17: DATA69 Bit Offset */
#define JPEG_DHTMEM17_DATA69(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM17: DATA69 Bit Value */
#define JPEG_DHTMEM17_DATA70_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM17: DATA70 Bit Mask */
#define JPEG_DHTMEM17_DATA70_OFS                   16U                                          /*!< JPEG DHTMEM17: DATA70 Bit Offset */
#define JPEG_DHTMEM17_DATA70(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM17: DATA70 Bit Value */
#define JPEG_DHTMEM17_DATA71_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM17: DATA71 Bit Mask */
#define JPEG_DHTMEM17_DATA71_OFS                   24U                                          /*!< JPEG DHTMEM17: DATA71 Bit Offset */
#define JPEG_DHTMEM17_DATA71(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM17: DATA71 Bit Value */

 /* ===== JPEG DHTMEM18 Register definition ===== */
#define JPEG_DHTMEM18_DATA72_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM18: DATA72 Bit Mask */
#define JPEG_DHTMEM18_DATA72_OFS                   0U                                          /*!< JPEG DHTMEM18: DATA72 Bit Offset */
#define JPEG_DHTMEM18_DATA72(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM18: DATA72 Bit Value */
#define JPEG_DHTMEM18_DATA73_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM18: DATA73 Bit Mask */
#define JPEG_DHTMEM18_DATA73_OFS                   8U                                          /*!< JPEG DHTMEM18: DATA73 Bit Offset */
#define JPEG_DHTMEM18_DATA73(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM18: DATA73 Bit Value */
#define JPEG_DHTMEM18_DATA74_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM18: DATA74 Bit Mask */
#define JPEG_DHTMEM18_DATA74_OFS                   16U                                          /*!< JPEG DHTMEM18: DATA74 Bit Offset */
#define JPEG_DHTMEM18_DATA74(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM18: DATA74 Bit Value */
#define JPEG_DHTMEM18_DATA75_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM18: DATA75 Bit Mask */
#define JPEG_DHTMEM18_DATA75_OFS                   24U                                          /*!< JPEG DHTMEM18: DATA75 Bit Offset */
#define JPEG_DHTMEM18_DATA75(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM18: DATA75 Bit Value */

 /* ===== JPEG DHTMEM19 Register definition ===== */
#define JPEG_DHTMEM19_DATA76_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM19: DATA76 Bit Mask */
#define JPEG_DHTMEM19_DATA76_OFS                   0U                                          /*!< JPEG DHTMEM19: DATA76 Bit Offset */
#define JPEG_DHTMEM19_DATA76(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM19: DATA76 Bit Value */
#define JPEG_DHTMEM19_DATA77_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM19: DATA77 Bit Mask */
#define JPEG_DHTMEM19_DATA77_OFS                   8U                                          /*!< JPEG DHTMEM19: DATA77 Bit Offset */
#define JPEG_DHTMEM19_DATA77(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM19: DATA77 Bit Value */
#define JPEG_DHTMEM19_DATA78_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM19: DATA78 Bit Mask */
#define JPEG_DHTMEM19_DATA78_OFS                   16U                                          /*!< JPEG DHTMEM19: DATA78 Bit Offset */
#define JPEG_DHTMEM19_DATA78(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM19: DATA78 Bit Value */
#define JPEG_DHTMEM19_DATA79_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM19: DATA79 Bit Mask */
#define JPEG_DHTMEM19_DATA79_OFS                   24U                                          /*!< JPEG DHTMEM19: DATA79 Bit Offset */
#define JPEG_DHTMEM19_DATA79(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM19: DATA79 Bit Value */

 /* ===== JPEG DHTMEM20 Register definition ===== */
#define JPEG_DHTMEM20_DATA80_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM20: DATA80 Bit Mask */
#define JPEG_DHTMEM20_DATA80_OFS                   0U                                          /*!< JPEG DHTMEM20: DATA80 Bit Offset */
#define JPEG_DHTMEM20_DATA80(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM20: DATA80 Bit Value */
#define JPEG_DHTMEM20_DATA81_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM20: DATA81 Bit Mask */
#define JPEG_DHTMEM20_DATA81_OFS                   8U                                          /*!< JPEG DHTMEM20: DATA81 Bit Offset */
#define JPEG_DHTMEM20_DATA81(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM20: DATA81 Bit Value */
#define JPEG_DHTMEM20_DATA82_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM20: DATA82 Bit Mask */
#define JPEG_DHTMEM20_DATA82_OFS                   16U                                          /*!< JPEG DHTMEM20: DATA82 Bit Offset */
#define JPEG_DHTMEM20_DATA82(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM20: DATA82 Bit Value */
#define JPEG_DHTMEM20_DATA83_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM20: DATA83 Bit Mask */
#define JPEG_DHTMEM20_DATA83_OFS                   24U                                          /*!< JPEG DHTMEM20: DATA83 Bit Offset */
#define JPEG_DHTMEM20_DATA83(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM20: DATA83 Bit Value */

 /* ===== JPEG DHTMEM21 Register definition ===== */
#define JPEG_DHTMEM21_DATA84_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM21: DATA84 Bit Mask */
#define JPEG_DHTMEM21_DATA84_OFS                   0U                                          /*!< JPEG DHTMEM21: DATA84 Bit Offset */
#define JPEG_DHTMEM21_DATA84(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM21: DATA84 Bit Value */
#define JPEG_DHTMEM21_DATA85_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM21: DATA85 Bit Mask */
#define JPEG_DHTMEM21_DATA85_OFS                   8U                                          /*!< JPEG DHTMEM21: DATA85 Bit Offset */
#define JPEG_DHTMEM21_DATA85(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM21: DATA85 Bit Value */
#define JPEG_DHTMEM21_DATA86_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM21: DATA86 Bit Mask */
#define JPEG_DHTMEM21_DATA86_OFS                   16U                                          /*!< JPEG DHTMEM21: DATA86 Bit Offset */
#define JPEG_DHTMEM21_DATA86(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM21: DATA86 Bit Value */
#define JPEG_DHTMEM21_DATA87_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM21: DATA87 Bit Mask */
#define JPEG_DHTMEM21_DATA87_OFS                   24U                                          /*!< JPEG DHTMEM21: DATA87 Bit Offset */
#define JPEG_DHTMEM21_DATA87(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM21: DATA87 Bit Value */

 /* ===== JPEG DHTMEM22 Register definition ===== */
#define JPEG_DHTMEM22_DATA88_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM22: DATA88 Bit Mask */
#define JPEG_DHTMEM22_DATA88_OFS                   0U                                          /*!< JPEG DHTMEM22: DATA88 Bit Offset */
#define JPEG_DHTMEM22_DATA88(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM22: DATA88 Bit Value */
#define JPEG_DHTMEM22_DATA89_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM22: DATA89 Bit Mask */
#define JPEG_DHTMEM22_DATA89_OFS                   8U                                          /*!< JPEG DHTMEM22: DATA89 Bit Offset */
#define JPEG_DHTMEM22_DATA89(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM22: DATA89 Bit Value */
#define JPEG_DHTMEM22_DATA90_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM22: DATA90 Bit Mask */
#define JPEG_DHTMEM22_DATA90_OFS                   16U                                          /*!< JPEG DHTMEM22: DATA90 Bit Offset */
#define JPEG_DHTMEM22_DATA90(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM22: DATA90 Bit Value */
#define JPEG_DHTMEM22_DATA91_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM22: DATA91 Bit Mask */
#define JPEG_DHTMEM22_DATA91_OFS                   24U                                          /*!< JPEG DHTMEM22: DATA91 Bit Offset */
#define JPEG_DHTMEM22_DATA91(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM22: DATA91 Bit Value */

 /* ===== JPEG DHTMEM23 Register definition ===== */
#define JPEG_DHTMEM23_DATA92_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM23: DATA92 Bit Mask */
#define JPEG_DHTMEM23_DATA92_OFS                   0U                                          /*!< JPEG DHTMEM23: DATA92 Bit Offset */
#define JPEG_DHTMEM23_DATA92(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM23: DATA92 Bit Value */
#define JPEG_DHTMEM23_DATA93_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM23: DATA93 Bit Mask */
#define JPEG_DHTMEM23_DATA93_OFS                   8U                                          /*!< JPEG DHTMEM23: DATA93 Bit Offset */
#define JPEG_DHTMEM23_DATA93(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM23: DATA93 Bit Value */
#define JPEG_DHTMEM23_DATA94_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM23: DATA94 Bit Mask */
#define JPEG_DHTMEM23_DATA94_OFS                   16U                                          /*!< JPEG DHTMEM23: DATA94 Bit Offset */
#define JPEG_DHTMEM23_DATA94(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM23: DATA94 Bit Value */
#define JPEG_DHTMEM23_DATA95_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM23: DATA95 Bit Mask */
#define JPEG_DHTMEM23_DATA95_OFS                   24U                                          /*!< JPEG DHTMEM23: DATA95 Bit Offset */
#define JPEG_DHTMEM23_DATA95(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM23: DATA95 Bit Value */

 /* ===== JPEG DHTMEM24 Register definition ===== */
#define JPEG_DHTMEM24_DATA96_MASK                  BITS(0,7)                                   /*!< JPEG DHTMEM24: DATA96 Bit Mask */
#define JPEG_DHTMEM24_DATA96_OFS                   0U                                          /*!< JPEG DHTMEM24: DATA96 Bit Offset */
#define JPEG_DHTMEM24_DATA96(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM24: DATA96 Bit Value */
#define JPEG_DHTMEM24_DATA97_MASK                  BITS(8,15)                                   /*!< JPEG DHTMEM24: DATA97 Bit Mask */
#define JPEG_DHTMEM24_DATA97_OFS                   8U                                          /*!< JPEG DHTMEM24: DATA97 Bit Offset */
#define JPEG_DHTMEM24_DATA97(regval)               (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM24: DATA97 Bit Value */
#define JPEG_DHTMEM24_DATA98_MASK                  BITS(16,23)                                   /*!< JPEG DHTMEM24: DATA98 Bit Mask */
#define JPEG_DHTMEM24_DATA98_OFS                   16U                                          /*!< JPEG DHTMEM24: DATA98 Bit Offset */
#define JPEG_DHTMEM24_DATA98(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM24: DATA98 Bit Value */
#define JPEG_DHTMEM24_DATA99_MASK                  BITS(24,31)                                   /*!< JPEG DHTMEM24: DATA99 Bit Mask */
#define JPEG_DHTMEM24_DATA99_OFS                   24U                                          /*!< JPEG DHTMEM24: DATA99 Bit Offset */
#define JPEG_DHTMEM24_DATA99(regval)               (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM24: DATA99 Bit Value */

 /* ===== JPEG DHTMEM25 Register definition ===== */
#define JPEG_DHTMEM25_DATA100_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM25: DATA100 Bit Mask */
#define JPEG_DHTMEM25_DATA100_OFS                  0U                                          /*!< JPEG DHTMEM25: DATA100 Bit Offset */
#define JPEG_DHTMEM25_DATA100(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM25: DATA100 Bit Value */
#define JPEG_DHTMEM25_DATA101_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM25: DATA101 Bit Mask */
#define JPEG_DHTMEM25_DATA101_OFS                  8U                                          /*!< JPEG DHTMEM25: DATA101 Bit Offset */
#define JPEG_DHTMEM25_DATA101(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM25: DATA101 Bit Value */
#define JPEG_DHTMEM25_DATA102_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM25: DATA102 Bit Mask */
#define JPEG_DHTMEM25_DATA102_OFS                  16U                                          /*!< JPEG DHTMEM25: DATA102 Bit Offset */
#define JPEG_DHTMEM25_DATA102(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM25: DATA102 Bit Value */
#define JPEG_DHTMEM25_DATA103_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM25: DATA103 Bit Mask */
#define JPEG_DHTMEM25_DATA103_OFS                  24U                                          /*!< JPEG DHTMEM25: DATA103 Bit Offset */
#define JPEG_DHTMEM25_DATA103(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM25: DATA103 Bit Value */

 /* ===== JPEG DHTMEM26 Register definition ===== */
#define JPEG_DHTMEM26_DATA104_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM26: DATA104 Bit Mask */
#define JPEG_DHTMEM26_DATA104_OFS                  0U                                          /*!< JPEG DHTMEM26: DATA104 Bit Offset */
#define JPEG_DHTMEM26_DATA104(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM26: DATA104 Bit Value */
#define JPEG_DHTMEM26_DATA105_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM26: DATA105 Bit Mask */
#define JPEG_DHTMEM26_DATA105_OFS                  8U                                          /*!< JPEG DHTMEM26: DATA105 Bit Offset */
#define JPEG_DHTMEM26_DATA105(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM26: DATA105 Bit Value */
#define JPEG_DHTMEM26_DATA106_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM26: DATA106 Bit Mask */
#define JPEG_DHTMEM26_DATA106_OFS                  16U                                          /*!< JPEG DHTMEM26: DATA106 Bit Offset */
#define JPEG_DHTMEM26_DATA106(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM26: DATA106 Bit Value */
#define JPEG_DHTMEM26_DATA107_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM26: DATA107 Bit Mask */
#define JPEG_DHTMEM26_DATA107_OFS                  24U                                          /*!< JPEG DHTMEM26: DATA107 Bit Offset */
#define JPEG_DHTMEM26_DATA107(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM26: DATA107 Bit Value */

 /* ===== JPEG DHTMEM27 Register definition ===== */
#define JPEG_DHTMEM27_DATA108_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM27: DATA108 Bit Mask */
#define JPEG_DHTMEM27_DATA108_OFS                  0U                                          /*!< JPEG DHTMEM27: DATA108 Bit Offset */
#define JPEG_DHTMEM27_DATA108(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM27: DATA108 Bit Value */
#define JPEG_DHTMEM27_DATA109_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM27: DATA109 Bit Mask */
#define JPEG_DHTMEM27_DATA109_OFS                  8U                                          /*!< JPEG DHTMEM27: DATA109 Bit Offset */
#define JPEG_DHTMEM27_DATA109(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM27: DATA109 Bit Value */
#define JPEG_DHTMEM27_DATA110_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM27: DATA110 Bit Mask */
#define JPEG_DHTMEM27_DATA110_OFS                  16U                                          /*!< JPEG DHTMEM27: DATA110 Bit Offset */
#define JPEG_DHTMEM27_DATA110(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM27: DATA110 Bit Value */
#define JPEG_DHTMEM27_DATA111_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM27: DATA111 Bit Mask */
#define JPEG_DHTMEM27_DATA111_OFS                  24U                                          /*!< JPEG DHTMEM27: DATA111 Bit Offset */
#define JPEG_DHTMEM27_DATA111(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM27: DATA111 Bit Value */

 /* ===== JPEG DHTMEM28 Register definition ===== */
#define JPEG_DHTMEM28_DATA112_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM28: DATA112 Bit Mask */
#define JPEG_DHTMEM28_DATA112_OFS                  0U                                          /*!< JPEG DHTMEM28: DATA112 Bit Offset */
#define JPEG_DHTMEM28_DATA112(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM28: DATA112 Bit Value */
#define JPEG_DHTMEM28_DATA113_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM28: DATA113 Bit Mask */
#define JPEG_DHTMEM28_DATA113_OFS                  8U                                          /*!< JPEG DHTMEM28: DATA113 Bit Offset */
#define JPEG_DHTMEM28_DATA113(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM28: DATA113 Bit Value */
#define JPEG_DHTMEM28_DATA114_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM28: DATA114 Bit Mask */
#define JPEG_DHTMEM28_DATA114_OFS                  16U                                          /*!< JPEG DHTMEM28: DATA114 Bit Offset */
#define JPEG_DHTMEM28_DATA114(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM28: DATA114 Bit Value */
#define JPEG_DHTMEM28_DATA115_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM28: DATA115 Bit Mask */
#define JPEG_DHTMEM28_DATA115_OFS                  24U                                          /*!< JPEG DHTMEM28: DATA115 Bit Offset */
#define JPEG_DHTMEM28_DATA115(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM28: DATA115 Bit Value */

 /* ===== JPEG DHTMEM29 Register definition ===== */
#define JPEG_DHTMEM29_DATA116_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM29: DATA116 Bit Mask */
#define JPEG_DHTMEM29_DATA116_OFS                  0U                                          /*!< JPEG DHTMEM29: DATA116 Bit Offset */
#define JPEG_DHTMEM29_DATA116(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM29: DATA116 Bit Value */
#define JPEG_DHTMEM29_DATA117_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM29: DATA117 Bit Mask */
#define JPEG_DHTMEM29_DATA117_OFS                  8U                                          /*!< JPEG DHTMEM29: DATA117 Bit Offset */
#define JPEG_DHTMEM29_DATA117(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM29: DATA117 Bit Value */
#define JPEG_DHTMEM29_DATA118_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM29: DATA118 Bit Mask */
#define JPEG_DHTMEM29_DATA118_OFS                  16U                                          /*!< JPEG DHTMEM29: DATA118 Bit Offset */
#define JPEG_DHTMEM29_DATA118(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM29: DATA118 Bit Value */
#define JPEG_DHTMEM29_DATA119_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM29: DATA119 Bit Mask */
#define JPEG_DHTMEM29_DATA119_OFS                  24U                                          /*!< JPEG DHTMEM29: DATA119 Bit Offset */
#define JPEG_DHTMEM29_DATA119(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM29: DATA119 Bit Value */

 /* ===== JPEG DHTMEM30 Register definition ===== */
#define JPEG_DHTMEM30_DATA120_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM30: DATA120 Bit Mask */
#define JPEG_DHTMEM30_DATA120_OFS                  0U                                          /*!< JPEG DHTMEM30: DATA120 Bit Offset */
#define JPEG_DHTMEM30_DATA120(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM30: DATA120 Bit Value */
#define JPEG_DHTMEM30_DATA121_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM30: DATA121 Bit Mask */
#define JPEG_DHTMEM30_DATA121_OFS                  8U                                          /*!< JPEG DHTMEM30: DATA121 Bit Offset */
#define JPEG_DHTMEM30_DATA121(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM30: DATA121 Bit Value */
#define JPEG_DHTMEM30_DATA122_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM30: DATA122 Bit Mask */
#define JPEG_DHTMEM30_DATA122_OFS                  16U                                          /*!< JPEG DHTMEM30: DATA122 Bit Offset */
#define JPEG_DHTMEM30_DATA122(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM30: DATA122 Bit Value */
#define JPEG_DHTMEM30_DATA123_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM30: DATA123 Bit Mask */
#define JPEG_DHTMEM30_DATA123_OFS                  24U                                          /*!< JPEG DHTMEM30: DATA123 Bit Offset */
#define JPEG_DHTMEM30_DATA123(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM30: DATA123 Bit Value */

 /* ===== JPEG DHTMEM31 Register definition ===== */
#define JPEG_DHTMEM31_DATA124_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM31: DATA124 Bit Mask */
#define JPEG_DHTMEM31_DATA124_OFS                  0U                                          /*!< JPEG DHTMEM31: DATA124 Bit Offset */
#define JPEG_DHTMEM31_DATA124(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM31: DATA124 Bit Value */
#define JPEG_DHTMEM31_DATA125_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM31: DATA125 Bit Mask */
#define JPEG_DHTMEM31_DATA125_OFS                  8U                                          /*!< JPEG DHTMEM31: DATA125 Bit Offset */
#define JPEG_DHTMEM31_DATA125(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM31: DATA125 Bit Value */
#define JPEG_DHTMEM31_DATA126_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM31: DATA126 Bit Mask */
#define JPEG_DHTMEM31_DATA126_OFS                  16U                                          /*!< JPEG DHTMEM31: DATA126 Bit Offset */
#define JPEG_DHTMEM31_DATA126(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM31: DATA126 Bit Value */
#define JPEG_DHTMEM31_DATA127_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM31: DATA127 Bit Mask */
#define JPEG_DHTMEM31_DATA127_OFS                  24U                                          /*!< JPEG DHTMEM31: DATA127 Bit Offset */
#define JPEG_DHTMEM31_DATA127(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM31: DATA127 Bit Value */

 /* ===== JPEG DHTMEM32 Register definition ===== */
#define JPEG_DHTMEM32_DATA128_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM32: DATA128 Bit Mask */
#define JPEG_DHTMEM32_DATA128_OFS                  0U                                          /*!< JPEG DHTMEM32: DATA128 Bit Offset */
#define JPEG_DHTMEM32_DATA128(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM32: DATA128 Bit Value */
#define JPEG_DHTMEM32_DATA129_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM32: DATA129 Bit Mask */
#define JPEG_DHTMEM32_DATA129_OFS                  8U                                          /*!< JPEG DHTMEM32: DATA129 Bit Offset */
#define JPEG_DHTMEM32_DATA129(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM32: DATA129 Bit Value */
#define JPEG_DHTMEM32_DATA130_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM32: DATA130 Bit Mask */
#define JPEG_DHTMEM32_DATA130_OFS                  16U                                          /*!< JPEG DHTMEM32: DATA130 Bit Offset */
#define JPEG_DHTMEM32_DATA130(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM32: DATA130 Bit Value */
#define JPEG_DHTMEM32_DATA131_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM32: DATA131 Bit Mask */
#define JPEG_DHTMEM32_DATA131_OFS                  24U                                          /*!< JPEG DHTMEM32: DATA131 Bit Offset */
#define JPEG_DHTMEM32_DATA131(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM32: DATA131 Bit Value */

 /* ===== JPEG DHTMEM33 Register definition ===== */
#define JPEG_DHTMEM33_DATA132_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM33: DATA132 Bit Mask */
#define JPEG_DHTMEM33_DATA132_OFS                  0U                                          /*!< JPEG DHTMEM33: DATA132 Bit Offset */
#define JPEG_DHTMEM33_DATA132(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM33: DATA132 Bit Value */
#define JPEG_DHTMEM33_DATA133_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM33: DATA133 Bit Mask */
#define JPEG_DHTMEM33_DATA133_OFS                  8U                                          /*!< JPEG DHTMEM33: DATA133 Bit Offset */
#define JPEG_DHTMEM33_DATA133(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM33: DATA133 Bit Value */
#define JPEG_DHTMEM33_DATA134_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM33: DATA134 Bit Mask */
#define JPEG_DHTMEM33_DATA134_OFS                  16U                                          /*!< JPEG DHTMEM33: DATA134 Bit Offset */
#define JPEG_DHTMEM33_DATA134(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM33: DATA134 Bit Value */
#define JPEG_DHTMEM33_DATA135_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM33: DATA135 Bit Mask */
#define JPEG_DHTMEM33_DATA135_OFS                  24U                                          /*!< JPEG DHTMEM33: DATA135 Bit Offset */
#define JPEG_DHTMEM33_DATA135(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM33: DATA135 Bit Value */

 /* ===== JPEG DHTMEM34 Register definition ===== */
#define JPEG_DHTMEM34_DATA136_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM34: DATA136 Bit Mask */
#define JPEG_DHTMEM34_DATA136_OFS                  0U                                          /*!< JPEG DHTMEM34: DATA136 Bit Offset */
#define JPEG_DHTMEM34_DATA136(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM34: DATA136 Bit Value */
#define JPEG_DHTMEM34_DATA137_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM34: DATA137 Bit Mask */
#define JPEG_DHTMEM34_DATA137_OFS                  8U                                          /*!< JPEG DHTMEM34: DATA137 Bit Offset */
#define JPEG_DHTMEM34_DATA137(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM34: DATA137 Bit Value */
#define JPEG_DHTMEM34_DATA138_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM34: DATA138 Bit Mask */
#define JPEG_DHTMEM34_DATA138_OFS                  16U                                          /*!< JPEG DHTMEM34: DATA138 Bit Offset */
#define JPEG_DHTMEM34_DATA138(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM34: DATA138 Bit Value */
#define JPEG_DHTMEM34_DATA139_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM34: DATA139 Bit Mask */
#define JPEG_DHTMEM34_DATA139_OFS                  24U                                          /*!< JPEG DHTMEM34: DATA139 Bit Offset */
#define JPEG_DHTMEM34_DATA139(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM34: DATA139 Bit Value */

 /* ===== JPEG DHTMEM35 Register definition ===== */
#define JPEG_DHTMEM35_DATA140_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM35: DATA140 Bit Mask */
#define JPEG_DHTMEM35_DATA140_OFS                  0U                                          /*!< JPEG DHTMEM35: DATA140 Bit Offset */
#define JPEG_DHTMEM35_DATA140(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM35: DATA140 Bit Value */
#define JPEG_DHTMEM35_DATA141_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM35: DATA141 Bit Mask */
#define JPEG_DHTMEM35_DATA141_OFS                  8U                                          /*!< JPEG DHTMEM35: DATA141 Bit Offset */
#define JPEG_DHTMEM35_DATA141(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM35: DATA141 Bit Value */
#define JPEG_DHTMEM35_DATA142_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM35: DATA142 Bit Mask */
#define JPEG_DHTMEM35_DATA142_OFS                  16U                                          /*!< JPEG DHTMEM35: DATA142 Bit Offset */
#define JPEG_DHTMEM35_DATA142(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM35: DATA142 Bit Value */
#define JPEG_DHTMEM35_DATA143_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM35: DATA143 Bit Mask */
#define JPEG_DHTMEM35_DATA143_OFS                  24U                                          /*!< JPEG DHTMEM35: DATA143 Bit Offset */
#define JPEG_DHTMEM35_DATA143(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM35: DATA143 Bit Value */

 /* ===== JPEG DHTMEM36 Register definition ===== */
#define JPEG_DHTMEM36_DATA144_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM36: DATA144 Bit Mask */
#define JPEG_DHTMEM36_DATA144_OFS                  0U                                          /*!< JPEG DHTMEM36: DATA144 Bit Offset */
#define JPEG_DHTMEM36_DATA144(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM36: DATA144 Bit Value */
#define JPEG_DHTMEM36_DATA145_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM36: DATA145 Bit Mask */
#define JPEG_DHTMEM36_DATA145_OFS                  8U                                          /*!< JPEG DHTMEM36: DATA145 Bit Offset */
#define JPEG_DHTMEM36_DATA145(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM36: DATA145 Bit Value */
#define JPEG_DHTMEM36_DATA146_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM36: DATA146 Bit Mask */
#define JPEG_DHTMEM36_DATA146_OFS                  16U                                          /*!< JPEG DHTMEM36: DATA146 Bit Offset */
#define JPEG_DHTMEM36_DATA146(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM36: DATA146 Bit Value */
#define JPEG_DHTMEM36_DATA147_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM36: DATA147 Bit Mask */
#define JPEG_DHTMEM36_DATA147_OFS                  24U                                          /*!< JPEG DHTMEM36: DATA147 Bit Offset */
#define JPEG_DHTMEM36_DATA147(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM36: DATA147 Bit Value */

 /* ===== JPEG DHTMEM37 Register definition ===== */
#define JPEG_DHTMEM37_DATA148_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM37: DATA148 Bit Mask */
#define JPEG_DHTMEM37_DATA148_OFS                  0U                                          /*!< JPEG DHTMEM37: DATA148 Bit Offset */
#define JPEG_DHTMEM37_DATA148(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM37: DATA148 Bit Value */
#define JPEG_DHTMEM37_DATA149_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM37: DATA149 Bit Mask */
#define JPEG_DHTMEM37_DATA149_OFS                  8U                                          /*!< JPEG DHTMEM37: DATA149 Bit Offset */
#define JPEG_DHTMEM37_DATA149(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM37: DATA149 Bit Value */
#define JPEG_DHTMEM37_DATA150_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM37: DATA150 Bit Mask */
#define JPEG_DHTMEM37_DATA150_OFS                  16U                                          /*!< JPEG DHTMEM37: DATA150 Bit Offset */
#define JPEG_DHTMEM37_DATA150(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM37: DATA150 Bit Value */
#define JPEG_DHTMEM37_DATA151_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM37: DATA151 Bit Mask */
#define JPEG_DHTMEM37_DATA151_OFS                  24U                                          /*!< JPEG DHTMEM37: DATA151 Bit Offset */
#define JPEG_DHTMEM37_DATA151(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM37: DATA151 Bit Value */

 /* ===== JPEG DHTMEM38 Register definition ===== */
#define JPEG_DHTMEM38_DATA152_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM38: DATA152 Bit Mask */
#define JPEG_DHTMEM38_DATA152_OFS                  0U                                          /*!< JPEG DHTMEM38: DATA152 Bit Offset */
#define JPEG_DHTMEM38_DATA152(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM38: DATA152 Bit Value */
#define JPEG_DHTMEM38_DATA153_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM38: DATA153 Bit Mask */
#define JPEG_DHTMEM38_DATA153_OFS                  8U                                          /*!< JPEG DHTMEM38: DATA153 Bit Offset */
#define JPEG_DHTMEM38_DATA153(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM38: DATA153 Bit Value */
#define JPEG_DHTMEM38_DATA154_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM38: DATA154 Bit Mask */
#define JPEG_DHTMEM38_DATA154_OFS                  16U                                          /*!< JPEG DHTMEM38: DATA154 Bit Offset */
#define JPEG_DHTMEM38_DATA154(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM38: DATA154 Bit Value */
#define JPEG_DHTMEM38_DATA155_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM38: DATA155 Bit Mask */
#define JPEG_DHTMEM38_DATA155_OFS                  24U                                          /*!< JPEG DHTMEM38: DATA155 Bit Offset */
#define JPEG_DHTMEM38_DATA155(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM38: DATA155 Bit Value */

 /* ===== JPEG DHTMEM39 Register definition ===== */
#define JPEG_DHTMEM39_DATA156_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM39: DATA156 Bit Mask */
#define JPEG_DHTMEM39_DATA156_OFS                  0U                                          /*!< JPEG DHTMEM39: DATA156 Bit Offset */
#define JPEG_DHTMEM39_DATA156(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM39: DATA156 Bit Value */
#define JPEG_DHTMEM39_DATA157_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM39: DATA157 Bit Mask */
#define JPEG_DHTMEM39_DATA157_OFS                  8U                                          /*!< JPEG DHTMEM39: DATA157 Bit Offset */
#define JPEG_DHTMEM39_DATA157(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM39: DATA157 Bit Value */
#define JPEG_DHTMEM39_DATA158_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM39: DATA158 Bit Mask */
#define JPEG_DHTMEM39_DATA158_OFS                  16U                                          /*!< JPEG DHTMEM39: DATA158 Bit Offset */
#define JPEG_DHTMEM39_DATA158(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM39: DATA158 Bit Value */
#define JPEG_DHTMEM39_DATA159_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM39: DATA159 Bit Mask */
#define JPEG_DHTMEM39_DATA159_OFS                  24U                                          /*!< JPEG DHTMEM39: DATA159 Bit Offset */
#define JPEG_DHTMEM39_DATA159(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM39: DATA159 Bit Value */

 /* ===== JPEG DHTMEM40 Register definition ===== */
#define JPEG_DHTMEM40_DATA160_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM40: DATA160 Bit Mask */
#define JPEG_DHTMEM40_DATA160_OFS                  0U                                          /*!< JPEG DHTMEM40: DATA160 Bit Offset */
#define JPEG_DHTMEM40_DATA160(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM40: DATA160 Bit Value */
#define JPEG_DHTMEM40_DATA161_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM40: DATA161 Bit Mask */
#define JPEG_DHTMEM40_DATA161_OFS                  8U                                          /*!< JPEG DHTMEM40: DATA161 Bit Offset */
#define JPEG_DHTMEM40_DATA161(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM40: DATA161 Bit Value */
#define JPEG_DHTMEM40_DATA162_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM40: DATA162 Bit Mask */
#define JPEG_DHTMEM40_DATA162_OFS                  16U                                          /*!< JPEG DHTMEM40: DATA162 Bit Offset */
#define JPEG_DHTMEM40_DATA162(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM40: DATA162 Bit Value */
#define JPEG_DHTMEM40_DATA163_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM40: DATA163 Bit Mask */
#define JPEG_DHTMEM40_DATA163_OFS                  24U                                          /*!< JPEG DHTMEM40: DATA163 Bit Offset */
#define JPEG_DHTMEM40_DATA163(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM40: DATA163 Bit Value */

 /* ===== JPEG DHTMEM41 Register definition ===== */
#define JPEG_DHTMEM41_DATA164_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM41: DATA164 Bit Mask */
#define JPEG_DHTMEM41_DATA164_OFS                  0U                                          /*!< JPEG DHTMEM41: DATA164 Bit Offset */
#define JPEG_DHTMEM41_DATA164(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM41: DATA164 Bit Value */
#define JPEG_DHTMEM41_DATA165_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM41: DATA165 Bit Mask */
#define JPEG_DHTMEM41_DATA165_OFS                  8U                                          /*!< JPEG DHTMEM41: DATA165 Bit Offset */
#define JPEG_DHTMEM41_DATA165(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM41: DATA165 Bit Value */
#define JPEG_DHTMEM41_DATA166_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM41: DATA166 Bit Mask */
#define JPEG_DHTMEM41_DATA166_OFS                  16U                                          /*!< JPEG DHTMEM41: DATA166 Bit Offset */
#define JPEG_DHTMEM41_DATA166(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM41: DATA166 Bit Value */
#define JPEG_DHTMEM41_DATA167_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM41: DATA167 Bit Mask */
#define JPEG_DHTMEM41_DATA167_OFS                  24U                                          /*!< JPEG DHTMEM41: DATA167 Bit Offset */
#define JPEG_DHTMEM41_DATA167(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM41: DATA167 Bit Value */

 /* ===== JPEG DHTMEM42 Register definition ===== */
#define JPEG_DHTMEM42_DATA168_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM42: DATA168 Bit Mask */
#define JPEG_DHTMEM42_DATA168_OFS                  0U                                          /*!< JPEG DHTMEM42: DATA168 Bit Offset */
#define JPEG_DHTMEM42_DATA168(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM42: DATA168 Bit Value */
#define JPEG_DHTMEM42_DATA169_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM42: DATA169 Bit Mask */
#define JPEG_DHTMEM42_DATA169_OFS                  8U                                          /*!< JPEG DHTMEM42: DATA169 Bit Offset */
#define JPEG_DHTMEM42_DATA169(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM42: DATA169 Bit Value */
#define JPEG_DHTMEM42_DATA170_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM42: DATA170 Bit Mask */
#define JPEG_DHTMEM42_DATA170_OFS                  16U                                          /*!< JPEG DHTMEM42: DATA170 Bit Offset */
#define JPEG_DHTMEM42_DATA170(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM42: DATA170 Bit Value */
#define JPEG_DHTMEM42_DATA171_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM42: DATA171 Bit Mask */
#define JPEG_DHTMEM42_DATA171_OFS                  24U                                          /*!< JPEG DHTMEM42: DATA171 Bit Offset */
#define JPEG_DHTMEM42_DATA171(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM42: DATA171 Bit Value */

 /* ===== JPEG DHTMEM43 Register definition ===== */
#define JPEG_DHTMEM43_DATA172_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM43: DATA172 Bit Mask */
#define JPEG_DHTMEM43_DATA172_OFS                  0U                                          /*!< JPEG DHTMEM43: DATA172 Bit Offset */
#define JPEG_DHTMEM43_DATA172(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM43: DATA172 Bit Value */
#define JPEG_DHTMEM43_DATA173_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM43: DATA173 Bit Mask */
#define JPEG_DHTMEM43_DATA173_OFS                  8U                                          /*!< JPEG DHTMEM43: DATA173 Bit Offset */
#define JPEG_DHTMEM43_DATA173(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM43: DATA173 Bit Value */
#define JPEG_DHTMEM43_DATA174_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM43: DATA174 Bit Mask */
#define JPEG_DHTMEM43_DATA174_OFS                  16U                                          /*!< JPEG DHTMEM43: DATA174 Bit Offset */
#define JPEG_DHTMEM43_DATA174(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM43: DATA174 Bit Value */
#define JPEG_DHTMEM43_DATA175_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM43: DATA175 Bit Mask */
#define JPEG_DHTMEM43_DATA175_OFS                  24U                                          /*!< JPEG DHTMEM43: DATA175 Bit Offset */
#define JPEG_DHTMEM43_DATA175(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM43: DATA175 Bit Value */

 /* ===== JPEG DHTMEM44 Register definition ===== */
#define JPEG_DHTMEM44_DATA176_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM44: DATA176 Bit Mask */
#define JPEG_DHTMEM44_DATA176_OFS                  0U                                          /*!< JPEG DHTMEM44: DATA176 Bit Offset */
#define JPEG_DHTMEM44_DATA176(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM44: DATA176 Bit Value */
#define JPEG_DHTMEM44_DATA177_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM44: DATA177 Bit Mask */
#define JPEG_DHTMEM44_DATA177_OFS                  8U                                          /*!< JPEG DHTMEM44: DATA177 Bit Offset */
#define JPEG_DHTMEM44_DATA177(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM44: DATA177 Bit Value */
#define JPEG_DHTMEM44_DATA178_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM44: DATA178 Bit Mask */
#define JPEG_DHTMEM44_DATA178_OFS                  16U                                          /*!< JPEG DHTMEM44: DATA178 Bit Offset */
#define JPEG_DHTMEM44_DATA178(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM44: DATA178 Bit Value */
#define JPEG_DHTMEM44_DATA179_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM44: DATA179 Bit Mask */
#define JPEG_DHTMEM44_DATA179_OFS                  24U                                          /*!< JPEG DHTMEM44: DATA179 Bit Offset */
#define JPEG_DHTMEM44_DATA179(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM44: DATA179 Bit Value */

 /* ===== JPEG DHTMEM45 Register definition ===== */
#define JPEG_DHTMEM45_DATA180_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM45: DATA180 Bit Mask */
#define JPEG_DHTMEM45_DATA180_OFS                  0U                                          /*!< JPEG DHTMEM45: DATA180 Bit Offset */
#define JPEG_DHTMEM45_DATA180(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM45: DATA180 Bit Value */
#define JPEG_DHTMEM45_DATA181_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM45: DATA181 Bit Mask */
#define JPEG_DHTMEM45_DATA181_OFS                  8U                                          /*!< JPEG DHTMEM45: DATA181 Bit Offset */
#define JPEG_DHTMEM45_DATA181(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM45: DATA181 Bit Value */
#define JPEG_DHTMEM45_DATA182_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM45: DATA182 Bit Mask */
#define JPEG_DHTMEM45_DATA182_OFS                  16U                                          /*!< JPEG DHTMEM45: DATA182 Bit Offset */
#define JPEG_DHTMEM45_DATA182(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM45: DATA182 Bit Value */
#define JPEG_DHTMEM45_DATA183_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM45: DATA183 Bit Mask */
#define JPEG_DHTMEM45_DATA183_OFS                  24U                                          /*!< JPEG DHTMEM45: DATA183 Bit Offset */
#define JPEG_DHTMEM45_DATA183(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM45: DATA183 Bit Value */

 /* ===== JPEG DHTMEM46 Register definition ===== */
#define JPEG_DHTMEM46_DATA184_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM46: DATA184 Bit Mask */
#define JPEG_DHTMEM46_DATA184_OFS                  0U                                          /*!< JPEG DHTMEM46: DATA184 Bit Offset */
#define JPEG_DHTMEM46_DATA184(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM46: DATA184 Bit Value */
#define JPEG_DHTMEM46_DATA185_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM46: DATA185 Bit Mask */
#define JPEG_DHTMEM46_DATA185_OFS                  8U                                          /*!< JPEG DHTMEM46: DATA185 Bit Offset */
#define JPEG_DHTMEM46_DATA185(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM46: DATA185 Bit Value */
#define JPEG_DHTMEM46_DATA186_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM46: DATA186 Bit Mask */
#define JPEG_DHTMEM46_DATA186_OFS                  16U                                          /*!< JPEG DHTMEM46: DATA186 Bit Offset */
#define JPEG_DHTMEM46_DATA186(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM46: DATA186 Bit Value */
#define JPEG_DHTMEM46_DATA187_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM46: DATA187 Bit Mask */
#define JPEG_DHTMEM46_DATA187_OFS                  24U                                          /*!< JPEG DHTMEM46: DATA187 Bit Offset */
#define JPEG_DHTMEM46_DATA187(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM46: DATA187 Bit Value */

 /* ===== JPEG DHTMEM47 Register definition ===== */
#define JPEG_DHTMEM47_DATA188_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM47: DATA188 Bit Mask */
#define JPEG_DHTMEM47_DATA188_OFS                  0U                                          /*!< JPEG DHTMEM47: DATA188 Bit Offset */
#define JPEG_DHTMEM47_DATA188(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM47: DATA188 Bit Value */
#define JPEG_DHTMEM47_DATA189_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM47: DATA189 Bit Mask */
#define JPEG_DHTMEM47_DATA189_OFS                  8U                                          /*!< JPEG DHTMEM47: DATA189 Bit Offset */
#define JPEG_DHTMEM47_DATA189(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM47: DATA189 Bit Value */
#define JPEG_DHTMEM47_DATA190_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM47: DATA190 Bit Mask */
#define JPEG_DHTMEM47_DATA190_OFS                  16U                                          /*!< JPEG DHTMEM47: DATA190 Bit Offset */
#define JPEG_DHTMEM47_DATA190(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM47: DATA190 Bit Value */
#define JPEG_DHTMEM47_DATA191_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM47: DATA191 Bit Mask */
#define JPEG_DHTMEM47_DATA191_OFS                  24U                                          /*!< JPEG DHTMEM47: DATA191 Bit Offset */
#define JPEG_DHTMEM47_DATA191(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM47: DATA191 Bit Value */

 /* ===== JPEG DHTMEM48 Register definition ===== */
#define JPEG_DHTMEM48_DATA192_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM48: DATA192 Bit Mask */
#define JPEG_DHTMEM48_DATA192_OFS                  0U                                          /*!< JPEG DHTMEM48: DATA192 Bit Offset */
#define JPEG_DHTMEM48_DATA192(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM48: DATA192 Bit Value */
#define JPEG_DHTMEM48_DATA193_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM48: DATA193 Bit Mask */
#define JPEG_DHTMEM48_DATA193_OFS                  8U                                          /*!< JPEG DHTMEM48: DATA193 Bit Offset */
#define JPEG_DHTMEM48_DATA193(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM48: DATA193 Bit Value */
#define JPEG_DHTMEM48_DATA194_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM48: DATA194 Bit Mask */
#define JPEG_DHTMEM48_DATA194_OFS                  16U                                          /*!< JPEG DHTMEM48: DATA194 Bit Offset */
#define JPEG_DHTMEM48_DATA194(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM48: DATA194 Bit Value */
#define JPEG_DHTMEM48_DATA195_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM48: DATA195 Bit Mask */
#define JPEG_DHTMEM48_DATA195_OFS                  24U                                          /*!< JPEG DHTMEM48: DATA195 Bit Offset */
#define JPEG_DHTMEM48_DATA195(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM48: DATA195 Bit Value */

 /* ===== JPEG DHTMEM49 Register definition ===== */
#define JPEG_DHTMEM49_DATA196_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM49: DATA196 Bit Mask */
#define JPEG_DHTMEM49_DATA196_OFS                  0U                                          /*!< JPEG DHTMEM49: DATA196 Bit Offset */
#define JPEG_DHTMEM49_DATA196(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM49: DATA196 Bit Value */
#define JPEG_DHTMEM49_DATA197_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM49: DATA197 Bit Mask */
#define JPEG_DHTMEM49_DATA197_OFS                  8U                                          /*!< JPEG DHTMEM49: DATA197 Bit Offset */
#define JPEG_DHTMEM49_DATA197(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM49: DATA197 Bit Value */
#define JPEG_DHTMEM49_DATA198_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM49: DATA198 Bit Mask */
#define JPEG_DHTMEM49_DATA198_OFS                  16U                                          /*!< JPEG DHTMEM49: DATA198 Bit Offset */
#define JPEG_DHTMEM49_DATA198(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM49: DATA198 Bit Value */
#define JPEG_DHTMEM49_DATA199_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM49: DATA199 Bit Mask */
#define JPEG_DHTMEM49_DATA199_OFS                  24U                                          /*!< JPEG DHTMEM49: DATA199 Bit Offset */
#define JPEG_DHTMEM49_DATA199(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM49: DATA199 Bit Value */

 /* ===== JPEG DHTMEM50 Register definition ===== */
#define JPEG_DHTMEM50_DATA200_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM50: DATA200 Bit Mask */
#define JPEG_DHTMEM50_DATA200_OFS                  0U                                          /*!< JPEG DHTMEM50: DATA200 Bit Offset */
#define JPEG_DHTMEM50_DATA200(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM50: DATA200 Bit Value */
#define JPEG_DHTMEM50_DATA201_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM50: DATA201 Bit Mask */
#define JPEG_DHTMEM50_DATA201_OFS                  8U                                          /*!< JPEG DHTMEM50: DATA201 Bit Offset */
#define JPEG_DHTMEM50_DATA201(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM50: DATA201 Bit Value */
#define JPEG_DHTMEM50_DATA202_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM50: DATA202 Bit Mask */
#define JPEG_DHTMEM50_DATA202_OFS                  16U                                          /*!< JPEG DHTMEM50: DATA202 Bit Offset */
#define JPEG_DHTMEM50_DATA202(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM50: DATA202 Bit Value */
#define JPEG_DHTMEM50_DATA203_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM50: DATA203 Bit Mask */
#define JPEG_DHTMEM50_DATA203_OFS                  24U                                          /*!< JPEG DHTMEM50: DATA203 Bit Offset */
#define JPEG_DHTMEM50_DATA203(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM50: DATA203 Bit Value */

 /* ===== JPEG DHTMEM51 Register definition ===== */
#define JPEG_DHTMEM51_DATA204_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM51: DATA204 Bit Mask */
#define JPEG_DHTMEM51_DATA204_OFS                  0U                                          /*!< JPEG DHTMEM51: DATA204 Bit Offset */
#define JPEG_DHTMEM51_DATA204(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM51: DATA204 Bit Value */
#define JPEG_DHTMEM51_DATA205_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM51: DATA205 Bit Mask */
#define JPEG_DHTMEM51_DATA205_OFS                  8U                                          /*!< JPEG DHTMEM51: DATA205 Bit Offset */
#define JPEG_DHTMEM51_DATA205(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM51: DATA205 Bit Value */
#define JPEG_DHTMEM51_DATA206_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM51: DATA206 Bit Mask */
#define JPEG_DHTMEM51_DATA206_OFS                  16U                                          /*!< JPEG DHTMEM51: DATA206 Bit Offset */
#define JPEG_DHTMEM51_DATA206(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM51: DATA206 Bit Value */
#define JPEG_DHTMEM51_DATA207_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM51: DATA207 Bit Mask */
#define JPEG_DHTMEM51_DATA207_OFS                  24U                                          /*!< JPEG DHTMEM51: DATA207 Bit Offset */
#define JPEG_DHTMEM51_DATA207(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM51: DATA207 Bit Value */

 /* ===== JPEG DHTMEM52 Register definition ===== */
#define JPEG_DHTMEM52_DATA208_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM52: DATA208 Bit Mask */
#define JPEG_DHTMEM52_DATA208_OFS                  0U                                          /*!< JPEG DHTMEM52: DATA208 Bit Offset */
#define JPEG_DHTMEM52_DATA208(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM52: DATA208 Bit Value */
#define JPEG_DHTMEM52_DATA209_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM52: DATA209 Bit Mask */
#define JPEG_DHTMEM52_DATA209_OFS                  8U                                          /*!< JPEG DHTMEM52: DATA209 Bit Offset */
#define JPEG_DHTMEM52_DATA209(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM52: DATA209 Bit Value */
#define JPEG_DHTMEM52_DATA210_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM52: DATA210 Bit Mask */
#define JPEG_DHTMEM52_DATA210_OFS                  16U                                          /*!< JPEG DHTMEM52: DATA210 Bit Offset */
#define JPEG_DHTMEM52_DATA210(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM52: DATA210 Bit Value */
#define JPEG_DHTMEM52_DATA211_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM52: DATA211 Bit Mask */
#define JPEG_DHTMEM52_DATA211_OFS                  24U                                          /*!< JPEG DHTMEM52: DATA211 Bit Offset */
#define JPEG_DHTMEM52_DATA211(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM52: DATA211 Bit Value */

 /* ===== JPEG DHTMEM53 Register definition ===== */
#define JPEG_DHTMEM53_DATA212_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM53: DATA212 Bit Mask */
#define JPEG_DHTMEM53_DATA212_OFS                  0U                                          /*!< JPEG DHTMEM53: DATA212 Bit Offset */
#define JPEG_DHTMEM53_DATA212(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM53: DATA212 Bit Value */
#define JPEG_DHTMEM53_DATA213_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM53: DATA213 Bit Mask */
#define JPEG_DHTMEM53_DATA213_OFS                  8U                                          /*!< JPEG DHTMEM53: DATA213 Bit Offset */
#define JPEG_DHTMEM53_DATA213(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM53: DATA213 Bit Value */
#define JPEG_DHTMEM53_DATA214_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM53: DATA214 Bit Mask */
#define JPEG_DHTMEM53_DATA214_OFS                  16U                                          /*!< JPEG DHTMEM53: DATA214 Bit Offset */
#define JPEG_DHTMEM53_DATA214(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM53: DATA214 Bit Value */
#define JPEG_DHTMEM53_DATA215_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM53: DATA215 Bit Mask */
#define JPEG_DHTMEM53_DATA215_OFS                  24U                                          /*!< JPEG DHTMEM53: DATA215 Bit Offset */
#define JPEG_DHTMEM53_DATA215(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM53: DATA215 Bit Value */

 /* ===== JPEG DHTMEM54 Register definition ===== */
#define JPEG_DHTMEM54_DATA216_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM54: DATA216 Bit Mask */
#define JPEG_DHTMEM54_DATA216_OFS                  0U                                          /*!< JPEG DHTMEM54: DATA216 Bit Offset */
#define JPEG_DHTMEM54_DATA216(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM54: DATA216 Bit Value */
#define JPEG_DHTMEM54_DATA217_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM54: DATA217 Bit Mask */
#define JPEG_DHTMEM54_DATA217_OFS                  8U                                          /*!< JPEG DHTMEM54: DATA217 Bit Offset */
#define JPEG_DHTMEM54_DATA217(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM54: DATA217 Bit Value */
#define JPEG_DHTMEM54_DATA218_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM54: DATA218 Bit Mask */
#define JPEG_DHTMEM54_DATA218_OFS                  16U                                          /*!< JPEG DHTMEM54: DATA218 Bit Offset */
#define JPEG_DHTMEM54_DATA218(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM54: DATA218 Bit Value */
#define JPEG_DHTMEM54_DATA219_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM54: DATA219 Bit Mask */
#define JPEG_DHTMEM54_DATA219_OFS                  24U                                          /*!< JPEG DHTMEM54: DATA219 Bit Offset */
#define JPEG_DHTMEM54_DATA219(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM54: DATA219 Bit Value */

 /* ===== JPEG DHTMEM55 Register definition ===== */
#define JPEG_DHTMEM55_DATA220_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM55: DATA220 Bit Mask */
#define JPEG_DHTMEM55_DATA220_OFS                  0U                                          /*!< JPEG DHTMEM55: DATA220 Bit Offset */
#define JPEG_DHTMEM55_DATA220(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM55: DATA220 Bit Value */
#define JPEG_DHTMEM55_DATA221_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM55: DATA221 Bit Mask */
#define JPEG_DHTMEM55_DATA221_OFS                  8U                                          /*!< JPEG DHTMEM55: DATA221 Bit Offset */
#define JPEG_DHTMEM55_DATA221(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM55: DATA221 Bit Value */
#define JPEG_DHTMEM55_DATA222_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM55: DATA222 Bit Mask */
#define JPEG_DHTMEM55_DATA222_OFS                  16U                                          /*!< JPEG DHTMEM55: DATA222 Bit Offset */
#define JPEG_DHTMEM55_DATA222(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM55: DATA222 Bit Value */
#define JPEG_DHTMEM55_DATA223_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM55: DATA223 Bit Mask */
#define JPEG_DHTMEM55_DATA223_OFS                  24U                                          /*!< JPEG DHTMEM55: DATA223 Bit Offset */
#define JPEG_DHTMEM55_DATA223(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM55: DATA223 Bit Value */

 /* ===== JPEG DHTMEM56 Register definition ===== */
#define JPEG_DHTMEM56_DATA224_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM56: DATA224 Bit Mask */
#define JPEG_DHTMEM56_DATA224_OFS                  0U                                          /*!< JPEG DHTMEM56: DATA224 Bit Offset */
#define JPEG_DHTMEM56_DATA224(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM56: DATA224 Bit Value */
#define JPEG_DHTMEM56_DATA225_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM56: DATA225 Bit Mask */
#define JPEG_DHTMEM56_DATA225_OFS                  8U                                          /*!< JPEG DHTMEM56: DATA225 Bit Offset */
#define JPEG_DHTMEM56_DATA225(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM56: DATA225 Bit Value */
#define JPEG_DHTMEM56_DATA226_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM56: DATA226 Bit Mask */
#define JPEG_DHTMEM56_DATA226_OFS                  16U                                          /*!< JPEG DHTMEM56: DATA226 Bit Offset */
#define JPEG_DHTMEM56_DATA226(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM56: DATA226 Bit Value */
#define JPEG_DHTMEM56_DATA227_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM56: DATA227 Bit Mask */
#define JPEG_DHTMEM56_DATA227_OFS                  24U                                          /*!< JPEG DHTMEM56: DATA227 Bit Offset */
#define JPEG_DHTMEM56_DATA227(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM56: DATA227 Bit Value */

 /* ===== JPEG DHTMEM57 Register definition ===== */
#define JPEG_DHTMEM57_DATA228_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM57: DATA228 Bit Mask */
#define JPEG_DHTMEM57_DATA228_OFS                  0U                                          /*!< JPEG DHTMEM57: DATA228 Bit Offset */
#define JPEG_DHTMEM57_DATA228(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM57: DATA228 Bit Value */
#define JPEG_DHTMEM57_DATA229_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM57: DATA229 Bit Mask */
#define JPEG_DHTMEM57_DATA229_OFS                  8U                                          /*!< JPEG DHTMEM57: DATA229 Bit Offset */
#define JPEG_DHTMEM57_DATA229(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM57: DATA229 Bit Value */
#define JPEG_DHTMEM57_DATA230_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM57: DATA230 Bit Mask */
#define JPEG_DHTMEM57_DATA230_OFS                  16U                                          /*!< JPEG DHTMEM57: DATA230 Bit Offset */
#define JPEG_DHTMEM57_DATA230(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM57: DATA230 Bit Value */
#define JPEG_DHTMEM57_DATA231_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM57: DATA231 Bit Mask */
#define JPEG_DHTMEM57_DATA231_OFS                  24U                                          /*!< JPEG DHTMEM57: DATA231 Bit Offset */
#define JPEG_DHTMEM57_DATA231(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM57: DATA231 Bit Value */

 /* ===== JPEG DHTMEM58 Register definition ===== */
#define JPEG_DHTMEM58_DATA232_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM58: DATA232 Bit Mask */
#define JPEG_DHTMEM58_DATA232_OFS                  0U                                          /*!< JPEG DHTMEM58: DATA232 Bit Offset */
#define JPEG_DHTMEM58_DATA232(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM58: DATA232 Bit Value */
#define JPEG_DHTMEM58_DATA233_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM58: DATA233 Bit Mask */
#define JPEG_DHTMEM58_DATA233_OFS                  8U                                          /*!< JPEG DHTMEM58: DATA233 Bit Offset */
#define JPEG_DHTMEM58_DATA233(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM58: DATA233 Bit Value */
#define JPEG_DHTMEM58_DATA234_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM58: DATA234 Bit Mask */
#define JPEG_DHTMEM58_DATA234_OFS                  16U                                          /*!< JPEG DHTMEM58: DATA234 Bit Offset */
#define JPEG_DHTMEM58_DATA234(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM58: DATA234 Bit Value */
#define JPEG_DHTMEM58_DATA235_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM58: DATA235 Bit Mask */
#define JPEG_DHTMEM58_DATA235_OFS                  24U                                          /*!< JPEG DHTMEM58: DATA235 Bit Offset */
#define JPEG_DHTMEM58_DATA235(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM58: DATA235 Bit Value */

 /* ===== JPEG DHTMEM59 Register definition ===== */
#define JPEG_DHTMEM59_DATA236_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM59: DATA236 Bit Mask */
#define JPEG_DHTMEM59_DATA236_OFS                  0U                                          /*!< JPEG DHTMEM59: DATA236 Bit Offset */
#define JPEG_DHTMEM59_DATA236(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM59: DATA236 Bit Value */
#define JPEG_DHTMEM59_DATA237_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM59: DATA237 Bit Mask */
#define JPEG_DHTMEM59_DATA237_OFS                  8U                                          /*!< JPEG DHTMEM59: DATA237 Bit Offset */
#define JPEG_DHTMEM59_DATA237(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM59: DATA237 Bit Value */
#define JPEG_DHTMEM59_DATA238_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM59: DATA238 Bit Mask */
#define JPEG_DHTMEM59_DATA238_OFS                  16U                                          /*!< JPEG DHTMEM59: DATA238 Bit Offset */
#define JPEG_DHTMEM59_DATA238(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM59: DATA238 Bit Value */
#define JPEG_DHTMEM59_DATA239_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM59: DATA239 Bit Mask */
#define JPEG_DHTMEM59_DATA239_OFS                  24U                                          /*!< JPEG DHTMEM59: DATA239 Bit Offset */
#define JPEG_DHTMEM59_DATA239(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM59: DATA239 Bit Value */

 /* ===== JPEG DHTMEM60 Register definition ===== */
#define JPEG_DHTMEM60_DATA240_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM60: DATA240 Bit Mask */
#define JPEG_DHTMEM60_DATA240_OFS                  0U                                          /*!< JPEG DHTMEM60: DATA240 Bit Offset */
#define JPEG_DHTMEM60_DATA240(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM60: DATA240 Bit Value */
#define JPEG_DHTMEM60_DATA241_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM60: DATA241 Bit Mask */
#define JPEG_DHTMEM60_DATA241_OFS                  8U                                          /*!< JPEG DHTMEM60: DATA241 Bit Offset */
#define JPEG_DHTMEM60_DATA241(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM60: DATA241 Bit Value */
#define JPEG_DHTMEM60_DATA242_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM60: DATA242 Bit Mask */
#define JPEG_DHTMEM60_DATA242_OFS                  16U                                          /*!< JPEG DHTMEM60: DATA242 Bit Offset */
#define JPEG_DHTMEM60_DATA242(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM60: DATA242 Bit Value */
#define JPEG_DHTMEM60_DATA243_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM60: DATA243 Bit Mask */
#define JPEG_DHTMEM60_DATA243_OFS                  24U                                          /*!< JPEG DHTMEM60: DATA243 Bit Offset */
#define JPEG_DHTMEM60_DATA243(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM60: DATA243 Bit Value */

 /* ===== JPEG DHTMEM61 Register definition ===== */
#define JPEG_DHTMEM61_DATA244_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM61: DATA244 Bit Mask */
#define JPEG_DHTMEM61_DATA244_OFS                  0U                                          /*!< JPEG DHTMEM61: DATA244 Bit Offset */
#define JPEG_DHTMEM61_DATA244(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM61: DATA244 Bit Value */
#define JPEG_DHTMEM61_DATA245_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM61: DATA245 Bit Mask */
#define JPEG_DHTMEM61_DATA245_OFS                  8U                                          /*!< JPEG DHTMEM61: DATA245 Bit Offset */
#define JPEG_DHTMEM61_DATA245(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM61: DATA245 Bit Value */
#define JPEG_DHTMEM61_DATA246_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM61: DATA246 Bit Mask */
#define JPEG_DHTMEM61_DATA246_OFS                  16U                                          /*!< JPEG DHTMEM61: DATA246 Bit Offset */
#define JPEG_DHTMEM61_DATA246(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM61: DATA246 Bit Value */
#define JPEG_DHTMEM61_DATA247_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM61: DATA247 Bit Mask */
#define JPEG_DHTMEM61_DATA247_OFS                  24U                                          /*!< JPEG DHTMEM61: DATA247 Bit Offset */
#define JPEG_DHTMEM61_DATA247(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM61: DATA247 Bit Value */

 /* ===== JPEG DHTMEM62 Register definition ===== */
#define JPEG_DHTMEM62_DATA248_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM62: DATA248 Bit Mask */
#define JPEG_DHTMEM62_DATA248_OFS                  0U                                          /*!< JPEG DHTMEM62: DATA248 Bit Offset */
#define JPEG_DHTMEM62_DATA248(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM62: DATA248 Bit Value */
#define JPEG_DHTMEM62_DATA249_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM62: DATA249 Bit Mask */
#define JPEG_DHTMEM62_DATA249_OFS                  8U                                          /*!< JPEG DHTMEM62: DATA249 Bit Offset */
#define JPEG_DHTMEM62_DATA249(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM62: DATA249 Bit Value */
#define JPEG_DHTMEM62_DATA250_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM62: DATA250 Bit Mask */
#define JPEG_DHTMEM62_DATA250_OFS                  16U                                          /*!< JPEG DHTMEM62: DATA250 Bit Offset */
#define JPEG_DHTMEM62_DATA250(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM62: DATA250 Bit Value */
#define JPEG_DHTMEM62_DATA251_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM62: DATA251 Bit Mask */
#define JPEG_DHTMEM62_DATA251_OFS                  24U                                          /*!< JPEG DHTMEM62: DATA251 Bit Offset */
#define JPEG_DHTMEM62_DATA251(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM62: DATA251 Bit Value */

 /* ===== JPEG DHTMEM63 Register definition ===== */
#define JPEG_DHTMEM63_DATA252_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM63: DATA252 Bit Mask */
#define JPEG_DHTMEM63_DATA252_OFS                  0U                                          /*!< JPEG DHTMEM63: DATA252 Bit Offset */
#define JPEG_DHTMEM63_DATA252(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM63: DATA252 Bit Value */
#define JPEG_DHTMEM63_DATA253_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM63: DATA253 Bit Mask */
#define JPEG_DHTMEM63_DATA253_OFS                  8U                                          /*!< JPEG DHTMEM63: DATA253 Bit Offset */
#define JPEG_DHTMEM63_DATA253(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM63: DATA253 Bit Value */
#define JPEG_DHTMEM63_DATA254_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM63: DATA254 Bit Mask */
#define JPEG_DHTMEM63_DATA254_OFS                  16U                                          /*!< JPEG DHTMEM63: DATA254 Bit Offset */
#define JPEG_DHTMEM63_DATA254(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM63: DATA254 Bit Value */
#define JPEG_DHTMEM63_DATA255_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM63: DATA255 Bit Mask */
#define JPEG_DHTMEM63_DATA255_OFS                  24U                                          /*!< JPEG DHTMEM63: DATA255 Bit Offset */
#define JPEG_DHTMEM63_DATA255(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM63: DATA255 Bit Value */

 /* ===== JPEG DHTMEM64 Register definition ===== */
#define JPEG_DHTMEM64_DATA256_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM64: DATA256 Bit Mask */
#define JPEG_DHTMEM64_DATA256_OFS                  0U                                          /*!< JPEG DHTMEM64: DATA256 Bit Offset */
#define JPEG_DHTMEM64_DATA256(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM64: DATA256 Bit Value */
#define JPEG_DHTMEM64_DATA257_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM64: DATA257 Bit Mask */
#define JPEG_DHTMEM64_DATA257_OFS                  8U                                          /*!< JPEG DHTMEM64: DATA257 Bit Offset */
#define JPEG_DHTMEM64_DATA257(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM64: DATA257 Bit Value */
#define JPEG_DHTMEM64_DATA258_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM64: DATA258 Bit Mask */
#define JPEG_DHTMEM64_DATA258_OFS                  16U                                          /*!< JPEG DHTMEM64: DATA258 Bit Offset */
#define JPEG_DHTMEM64_DATA258(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM64: DATA258 Bit Value */
#define JPEG_DHTMEM64_DATA259_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM64: DATA259 Bit Mask */
#define JPEG_DHTMEM64_DATA259_OFS                  24U                                          /*!< JPEG DHTMEM64: DATA259 Bit Offset */
#define JPEG_DHTMEM64_DATA259(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM64: DATA259 Bit Value */

 /* ===== JPEG DHTMEM65 Register definition ===== */
#define JPEG_DHTMEM65_DATA260_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM65: DATA260 Bit Mask */
#define JPEG_DHTMEM65_DATA260_OFS                  0U                                          /*!< JPEG DHTMEM65: DATA260 Bit Offset */
#define JPEG_DHTMEM65_DATA260(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM65: DATA260 Bit Value */
#define JPEG_DHTMEM65_DATA261_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM65: DATA261 Bit Mask */
#define JPEG_DHTMEM65_DATA261_OFS                  8U                                          /*!< JPEG DHTMEM65: DATA261 Bit Offset */
#define JPEG_DHTMEM65_DATA261(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM65: DATA261 Bit Value */
#define JPEG_DHTMEM65_DATA262_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM65: DATA262 Bit Mask */
#define JPEG_DHTMEM65_DATA262_OFS                  16U                                          /*!< JPEG DHTMEM65: DATA262 Bit Offset */
#define JPEG_DHTMEM65_DATA262(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM65: DATA262 Bit Value */
#define JPEG_DHTMEM65_DATA263_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM65: DATA263 Bit Mask */
#define JPEG_DHTMEM65_DATA263_OFS                  24U                                          /*!< JPEG DHTMEM65: DATA263 Bit Offset */
#define JPEG_DHTMEM65_DATA263(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM65: DATA263 Bit Value */

 /* ===== JPEG DHTMEM66 Register definition ===== */
#define JPEG_DHTMEM66_DATA264_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM66: DATA264 Bit Mask */
#define JPEG_DHTMEM66_DATA264_OFS                  0U                                          /*!< JPEG DHTMEM66: DATA264 Bit Offset */
#define JPEG_DHTMEM66_DATA264(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM66: DATA264 Bit Value */
#define JPEG_DHTMEM66_DATA265_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM66: DATA265 Bit Mask */
#define JPEG_DHTMEM66_DATA265_OFS                  8U                                          /*!< JPEG DHTMEM66: DATA265 Bit Offset */
#define JPEG_DHTMEM66_DATA265(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM66: DATA265 Bit Value */
#define JPEG_DHTMEM66_DATA266_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM66: DATA266 Bit Mask */
#define JPEG_DHTMEM66_DATA266_OFS                  16U                                          /*!< JPEG DHTMEM66: DATA266 Bit Offset */
#define JPEG_DHTMEM66_DATA266(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM66: DATA266 Bit Value */
#define JPEG_DHTMEM66_DATA267_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM66: DATA267 Bit Mask */
#define JPEG_DHTMEM66_DATA267_OFS                  24U                                          /*!< JPEG DHTMEM66: DATA267 Bit Offset */
#define JPEG_DHTMEM66_DATA267(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM66: DATA267 Bit Value */

 /* ===== JPEG DHTMEM67 Register definition ===== */
#define JPEG_DHTMEM67_DATA268_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM67: DATA268 Bit Mask */
#define JPEG_DHTMEM67_DATA268_OFS                  0U                                          /*!< JPEG DHTMEM67: DATA268 Bit Offset */
#define JPEG_DHTMEM67_DATA268(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM67: DATA268 Bit Value */
#define JPEG_DHTMEM67_DATA269_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM67: DATA269 Bit Mask */
#define JPEG_DHTMEM67_DATA269_OFS                  8U                                          /*!< JPEG DHTMEM67: DATA269 Bit Offset */
#define JPEG_DHTMEM67_DATA269(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM67: DATA269 Bit Value */
#define JPEG_DHTMEM67_DATA270_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM67: DATA270 Bit Mask */
#define JPEG_DHTMEM67_DATA270_OFS                  16U                                          /*!< JPEG DHTMEM67: DATA270 Bit Offset */
#define JPEG_DHTMEM67_DATA270(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM67: DATA270 Bit Value */
#define JPEG_DHTMEM67_DATA271_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM67: DATA271 Bit Mask */
#define JPEG_DHTMEM67_DATA271_OFS                  24U                                          /*!< JPEG DHTMEM67: DATA271 Bit Offset */
#define JPEG_DHTMEM67_DATA271(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM67: DATA271 Bit Value */

 /* ===== JPEG DHTMEM68 Register definition ===== */
#define JPEG_DHTMEM68_DATA272_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM68: DATA272 Bit Mask */
#define JPEG_DHTMEM68_DATA272_OFS                  0U                                          /*!< JPEG DHTMEM68: DATA272 Bit Offset */
#define JPEG_DHTMEM68_DATA272(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM68: DATA272 Bit Value */
#define JPEG_DHTMEM68_DATA273_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM68: DATA273 Bit Mask */
#define JPEG_DHTMEM68_DATA273_OFS                  8U                                          /*!< JPEG DHTMEM68: DATA273 Bit Offset */
#define JPEG_DHTMEM68_DATA273(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM68: DATA273 Bit Value */
#define JPEG_DHTMEM68_DATA274_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM68: DATA274 Bit Mask */
#define JPEG_DHTMEM68_DATA274_OFS                  16U                                          /*!< JPEG DHTMEM68: DATA274 Bit Offset */
#define JPEG_DHTMEM68_DATA274(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM68: DATA274 Bit Value */
#define JPEG_DHTMEM68_DATA275_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM68: DATA275 Bit Mask */
#define JPEG_DHTMEM68_DATA275_OFS                  24U                                          /*!< JPEG DHTMEM68: DATA275 Bit Offset */
#define JPEG_DHTMEM68_DATA275(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM68: DATA275 Bit Value */

 /* ===== JPEG DHTMEM69 Register definition ===== */
#define JPEG_DHTMEM69_DATA276_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM69: DATA276 Bit Mask */
#define JPEG_DHTMEM69_DATA276_OFS                  0U                                          /*!< JPEG DHTMEM69: DATA276 Bit Offset */
#define JPEG_DHTMEM69_DATA276(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM69: DATA276 Bit Value */
#define JPEG_DHTMEM69_DATA277_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM69: DATA277 Bit Mask */
#define JPEG_DHTMEM69_DATA277_OFS                  8U                                          /*!< JPEG DHTMEM69: DATA277 Bit Offset */
#define JPEG_DHTMEM69_DATA277(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM69: DATA277 Bit Value */
#define JPEG_DHTMEM69_DATA278_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM69: DATA278 Bit Mask */
#define JPEG_DHTMEM69_DATA278_OFS                  16U                                          /*!< JPEG DHTMEM69: DATA278 Bit Offset */
#define JPEG_DHTMEM69_DATA278(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM69: DATA278 Bit Value */
#define JPEG_DHTMEM69_DATA279_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM69: DATA279 Bit Mask */
#define JPEG_DHTMEM69_DATA279_OFS                  24U                                          /*!< JPEG DHTMEM69: DATA279 Bit Offset */
#define JPEG_DHTMEM69_DATA279(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM69: DATA279 Bit Value */

 /* ===== JPEG DHTMEM70 Register definition ===== */
#define JPEG_DHTMEM70_DATA280_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM70: DATA280 Bit Mask */
#define JPEG_DHTMEM70_DATA280_OFS                  0U                                          /*!< JPEG DHTMEM70: DATA280 Bit Offset */
#define JPEG_DHTMEM70_DATA280(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM70: DATA280 Bit Value */
#define JPEG_DHTMEM70_DATA281_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM70: DATA281 Bit Mask */
#define JPEG_DHTMEM70_DATA281_OFS                  8U                                          /*!< JPEG DHTMEM70: DATA281 Bit Offset */
#define JPEG_DHTMEM70_DATA281(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM70: DATA281 Bit Value */
#define JPEG_DHTMEM70_DATA282_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM70: DATA282 Bit Mask */
#define JPEG_DHTMEM70_DATA282_OFS                  16U                                          /*!< JPEG DHTMEM70: DATA282 Bit Offset */
#define JPEG_DHTMEM70_DATA282(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM70: DATA282 Bit Value */
#define JPEG_DHTMEM70_DATA283_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM70: DATA283 Bit Mask */
#define JPEG_DHTMEM70_DATA283_OFS                  24U                                          /*!< JPEG DHTMEM70: DATA283 Bit Offset */
#define JPEG_DHTMEM70_DATA283(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM70: DATA283 Bit Value */

 /* ===== JPEG DHTMEM71 Register definition ===== */
#define JPEG_DHTMEM71_DATA284_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM71: DATA284 Bit Mask */
#define JPEG_DHTMEM71_DATA284_OFS                  0U                                          /*!< JPEG DHTMEM71: DATA284 Bit Offset */
#define JPEG_DHTMEM71_DATA284(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM71: DATA284 Bit Value */
#define JPEG_DHTMEM71_DATA285_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM71: DATA285 Bit Mask */
#define JPEG_DHTMEM71_DATA285_OFS                  8U                                          /*!< JPEG DHTMEM71: DATA285 Bit Offset */
#define JPEG_DHTMEM71_DATA285(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM71: DATA285 Bit Value */
#define JPEG_DHTMEM71_DATA286_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM71: DATA286 Bit Mask */
#define JPEG_DHTMEM71_DATA286_OFS                  16U                                          /*!< JPEG DHTMEM71: DATA286 Bit Offset */
#define JPEG_DHTMEM71_DATA286(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM71: DATA286 Bit Value */
#define JPEG_DHTMEM71_DATA287_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM71: DATA287 Bit Mask */
#define JPEG_DHTMEM71_DATA287_OFS                  24U                                          /*!< JPEG DHTMEM71: DATA287 Bit Offset */
#define JPEG_DHTMEM71_DATA287(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM71: DATA287 Bit Value */

 /* ===== JPEG DHTMEM72 Register definition ===== */
#define JPEG_DHTMEM72_DATA288_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM72: DATA288 Bit Mask */
#define JPEG_DHTMEM72_DATA288_OFS                  0U                                          /*!< JPEG DHTMEM72: DATA288 Bit Offset */
#define JPEG_DHTMEM72_DATA288(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM72: DATA288 Bit Value */
#define JPEG_DHTMEM72_DATA289_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM72: DATA289 Bit Mask */
#define JPEG_DHTMEM72_DATA289_OFS                  8U                                          /*!< JPEG DHTMEM72: DATA289 Bit Offset */
#define JPEG_DHTMEM72_DATA289(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM72: DATA289 Bit Value */
#define JPEG_DHTMEM72_DATA290_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM72: DATA290 Bit Mask */
#define JPEG_DHTMEM72_DATA290_OFS                  16U                                          /*!< JPEG DHTMEM72: DATA290 Bit Offset */
#define JPEG_DHTMEM72_DATA290(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM72: DATA290 Bit Value */
#define JPEG_DHTMEM72_DATA291_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM72: DATA291 Bit Mask */
#define JPEG_DHTMEM72_DATA291_OFS                  24U                                          /*!< JPEG DHTMEM72: DATA291 Bit Offset */
#define JPEG_DHTMEM72_DATA291(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM72: DATA291 Bit Value */

 /* ===== JPEG DHTMEM73 Register definition ===== */
#define JPEG_DHTMEM73_DATA292_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM73: DATA292 Bit Mask */
#define JPEG_DHTMEM73_DATA292_OFS                  0U                                          /*!< JPEG DHTMEM73: DATA292 Bit Offset */
#define JPEG_DHTMEM73_DATA292(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM73: DATA292 Bit Value */
#define JPEG_DHTMEM73_DATA293_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM73: DATA293 Bit Mask */
#define JPEG_DHTMEM73_DATA293_OFS                  8U                                          /*!< JPEG DHTMEM73: DATA293 Bit Offset */
#define JPEG_DHTMEM73_DATA293(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM73: DATA293 Bit Value */
#define JPEG_DHTMEM73_DATA294_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM73: DATA294 Bit Mask */
#define JPEG_DHTMEM73_DATA294_OFS                  16U                                          /*!< JPEG DHTMEM73: DATA294 Bit Offset */
#define JPEG_DHTMEM73_DATA294(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM73: DATA294 Bit Value */
#define JPEG_DHTMEM73_DATA295_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM73: DATA295 Bit Mask */
#define JPEG_DHTMEM73_DATA295_OFS                  24U                                          /*!< JPEG DHTMEM73: DATA295 Bit Offset */
#define JPEG_DHTMEM73_DATA295(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM73: DATA295 Bit Value */

 /* ===== JPEG DHTMEM74 Register definition ===== */
#define JPEG_DHTMEM74_DATA296_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM74: DATA296 Bit Mask */
#define JPEG_DHTMEM74_DATA296_OFS                  0U                                          /*!< JPEG DHTMEM74: DATA296 Bit Offset */
#define JPEG_DHTMEM74_DATA296(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM74: DATA296 Bit Value */
#define JPEG_DHTMEM74_DATA297_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM74: DATA297 Bit Mask */
#define JPEG_DHTMEM74_DATA297_OFS                  8U                                          /*!< JPEG DHTMEM74: DATA297 Bit Offset */
#define JPEG_DHTMEM74_DATA297(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM74: DATA297 Bit Value */
#define JPEG_DHTMEM74_DATA298_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM74: DATA298 Bit Mask */
#define JPEG_DHTMEM74_DATA298_OFS                  16U                                          /*!< JPEG DHTMEM74: DATA298 Bit Offset */
#define JPEG_DHTMEM74_DATA298(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM74: DATA298 Bit Value */
#define JPEG_DHTMEM74_DATA299_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM74: DATA299 Bit Mask */
#define JPEG_DHTMEM74_DATA299_OFS                  24U                                          /*!< JPEG DHTMEM74: DATA299 Bit Offset */
#define JPEG_DHTMEM74_DATA299(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM74: DATA299 Bit Value */

 /* ===== JPEG DHTMEM75 Register definition ===== */
#define JPEG_DHTMEM75_DATA300_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM75: DATA300 Bit Mask */
#define JPEG_DHTMEM75_DATA300_OFS                  0U                                          /*!< JPEG DHTMEM75: DATA300 Bit Offset */
#define JPEG_DHTMEM75_DATA300(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM75: DATA300 Bit Value */
#define JPEG_DHTMEM75_DATA301_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM75: DATA301 Bit Mask */
#define JPEG_DHTMEM75_DATA301_OFS                  8U                                          /*!< JPEG DHTMEM75: DATA301 Bit Offset */
#define JPEG_DHTMEM75_DATA301(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM75: DATA301 Bit Value */
#define JPEG_DHTMEM75_DATA302_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM75: DATA302 Bit Mask */
#define JPEG_DHTMEM75_DATA302_OFS                  16U                                          /*!< JPEG DHTMEM75: DATA302 Bit Offset */
#define JPEG_DHTMEM75_DATA302(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM75: DATA302 Bit Value */
#define JPEG_DHTMEM75_DATA303_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM75: DATA303 Bit Mask */
#define JPEG_DHTMEM75_DATA303_OFS                  24U                                          /*!< JPEG DHTMEM75: DATA303 Bit Offset */
#define JPEG_DHTMEM75_DATA303(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM75: DATA303 Bit Value */

 /* ===== JPEG DHTMEM76 Register definition ===== */
#define JPEG_DHTMEM76_DATA304_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM76: DATA304 Bit Mask */
#define JPEG_DHTMEM76_DATA304_OFS                  0U                                          /*!< JPEG DHTMEM76: DATA304 Bit Offset */
#define JPEG_DHTMEM76_DATA304(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM76: DATA304 Bit Value */
#define JPEG_DHTMEM76_DATA305_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM76: DATA305 Bit Mask */
#define JPEG_DHTMEM76_DATA305_OFS                  8U                                          /*!< JPEG DHTMEM76: DATA305 Bit Offset */
#define JPEG_DHTMEM76_DATA305(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM76: DATA305 Bit Value */
#define JPEG_DHTMEM76_DATA306_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM76: DATA306 Bit Mask */
#define JPEG_DHTMEM76_DATA306_OFS                  16U                                          /*!< JPEG DHTMEM76: DATA306 Bit Offset */
#define JPEG_DHTMEM76_DATA306(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM76: DATA306 Bit Value */
#define JPEG_DHTMEM76_DATA307_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM76: DATA307 Bit Mask */
#define JPEG_DHTMEM76_DATA307_OFS                  24U                                          /*!< JPEG DHTMEM76: DATA307 Bit Offset */
#define JPEG_DHTMEM76_DATA307(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM76: DATA307 Bit Value */

 /* ===== JPEG DHTMEM77 Register definition ===== */
#define JPEG_DHTMEM77_DATA308_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM77: DATA308 Bit Mask */
#define JPEG_DHTMEM77_DATA308_OFS                  0U                                          /*!< JPEG DHTMEM77: DATA308 Bit Offset */
#define JPEG_DHTMEM77_DATA308(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM77: DATA308 Bit Value */
#define JPEG_DHTMEM77_DATA309_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM77: DATA309 Bit Mask */
#define JPEG_DHTMEM77_DATA309_OFS                  8U                                          /*!< JPEG DHTMEM77: DATA309 Bit Offset */
#define JPEG_DHTMEM77_DATA309(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM77: DATA309 Bit Value */
#define JPEG_DHTMEM77_DATA310_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM77: DATA310 Bit Mask */
#define JPEG_DHTMEM77_DATA310_OFS                  16U                                          /*!< JPEG DHTMEM77: DATA310 Bit Offset */
#define JPEG_DHTMEM77_DATA310(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM77: DATA310 Bit Value */
#define JPEG_DHTMEM77_DATA311_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM77: DATA311 Bit Mask */
#define JPEG_DHTMEM77_DATA311_OFS                  24U                                          /*!< JPEG DHTMEM77: DATA311 Bit Offset */
#define JPEG_DHTMEM77_DATA311(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM77: DATA311 Bit Value */

 /* ===== JPEG DHTMEM78 Register definition ===== */
#define JPEG_DHTMEM78_DATA312_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM78: DATA312 Bit Mask */
#define JPEG_DHTMEM78_DATA312_OFS                  0U                                          /*!< JPEG DHTMEM78: DATA312 Bit Offset */
#define JPEG_DHTMEM78_DATA312(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM78: DATA312 Bit Value */
#define JPEG_DHTMEM78_DATA313_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM78: DATA313 Bit Mask */
#define JPEG_DHTMEM78_DATA313_OFS                  8U                                          /*!< JPEG DHTMEM78: DATA313 Bit Offset */
#define JPEG_DHTMEM78_DATA313(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM78: DATA313 Bit Value */
#define JPEG_DHTMEM78_DATA314_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM78: DATA314 Bit Mask */
#define JPEG_DHTMEM78_DATA314_OFS                  16U                                          /*!< JPEG DHTMEM78: DATA314 Bit Offset */
#define JPEG_DHTMEM78_DATA314(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM78: DATA314 Bit Value */
#define JPEG_DHTMEM78_DATA315_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM78: DATA315 Bit Mask */
#define JPEG_DHTMEM78_DATA315_OFS                  24U                                          /*!< JPEG DHTMEM78: DATA315 Bit Offset */
#define JPEG_DHTMEM78_DATA315(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM78: DATA315 Bit Value */

 /* ===== JPEG DHTMEM79 Register definition ===== */
#define JPEG_DHTMEM79_DATA316_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM79: DATA316 Bit Mask */
#define JPEG_DHTMEM79_DATA316_OFS                  0U                                          /*!< JPEG DHTMEM79: DATA316 Bit Offset */
#define JPEG_DHTMEM79_DATA316(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM79: DATA316 Bit Value */
#define JPEG_DHTMEM79_DATA317_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM79: DATA317 Bit Mask */
#define JPEG_DHTMEM79_DATA317_OFS                  8U                                          /*!< JPEG DHTMEM79: DATA317 Bit Offset */
#define JPEG_DHTMEM79_DATA317(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM79: DATA317 Bit Value */
#define JPEG_DHTMEM79_DATA318_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM79: DATA318 Bit Mask */
#define JPEG_DHTMEM79_DATA318_OFS                  16U                                          /*!< JPEG DHTMEM79: DATA318 Bit Offset */
#define JPEG_DHTMEM79_DATA318(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM79: DATA318 Bit Value */
#define JPEG_DHTMEM79_DATA319_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM79: DATA319 Bit Mask */
#define JPEG_DHTMEM79_DATA319_OFS                  24U                                          /*!< JPEG DHTMEM79: DATA319 Bit Offset */
#define JPEG_DHTMEM79_DATA319(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM79: DATA319 Bit Value */

 /* ===== JPEG DHTMEM80 Register definition ===== */
#define JPEG_DHTMEM80_DATA320_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM80: DATA320 Bit Mask */
#define JPEG_DHTMEM80_DATA320_OFS                  0U                                          /*!< JPEG DHTMEM80: DATA320 Bit Offset */
#define JPEG_DHTMEM80_DATA320(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM80: DATA320 Bit Value */
#define JPEG_DHTMEM80_DATA321_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM80: DATA321 Bit Mask */
#define JPEG_DHTMEM80_DATA321_OFS                  8U                                          /*!< JPEG DHTMEM80: DATA321 Bit Offset */
#define JPEG_DHTMEM80_DATA321(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM80: DATA321 Bit Value */
#define JPEG_DHTMEM80_DATA322_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM80: DATA322 Bit Mask */
#define JPEG_DHTMEM80_DATA322_OFS                  16U                                          /*!< JPEG DHTMEM80: DATA322 Bit Offset */
#define JPEG_DHTMEM80_DATA322(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM80: DATA322 Bit Value */
#define JPEG_DHTMEM80_DATA323_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM80: DATA323 Bit Mask */
#define JPEG_DHTMEM80_DATA323_OFS                  24U                                          /*!< JPEG DHTMEM80: DATA323 Bit Offset */
#define JPEG_DHTMEM80_DATA323(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM80: DATA323 Bit Value */

 /* ===== JPEG DHTMEM81 Register definition ===== */
#define JPEG_DHTMEM81_DATA324_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM81: DATA324 Bit Mask */
#define JPEG_DHTMEM81_DATA324_OFS                  0U                                          /*!< JPEG DHTMEM81: DATA324 Bit Offset */
#define JPEG_DHTMEM81_DATA324(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM81: DATA324 Bit Value */
#define JPEG_DHTMEM81_DATA325_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM81: DATA325 Bit Mask */
#define JPEG_DHTMEM81_DATA325_OFS                  8U                                          /*!< JPEG DHTMEM81: DATA325 Bit Offset */
#define JPEG_DHTMEM81_DATA325(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM81: DATA325 Bit Value */
#define JPEG_DHTMEM81_DATA326_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM81: DATA326 Bit Mask */
#define JPEG_DHTMEM81_DATA326_OFS                  16U                                          /*!< JPEG DHTMEM81: DATA326 Bit Offset */
#define JPEG_DHTMEM81_DATA326(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM81: DATA326 Bit Value */
#define JPEG_DHTMEM81_DATA327_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM81: DATA327 Bit Mask */
#define JPEG_DHTMEM81_DATA327_OFS                  24U                                          /*!< JPEG DHTMEM81: DATA327 Bit Offset */
#define JPEG_DHTMEM81_DATA327(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM81: DATA327 Bit Value */

 /* ===== JPEG DHTMEM82 Register definition ===== */
#define JPEG_DHTMEM82_DATA328_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM82: DATA328 Bit Mask */
#define JPEG_DHTMEM82_DATA328_OFS                  0U                                          /*!< JPEG DHTMEM82: DATA328 Bit Offset */
#define JPEG_DHTMEM82_DATA328(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM82: DATA328 Bit Value */
#define JPEG_DHTMEM82_DATA329_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM82: DATA329 Bit Mask */
#define JPEG_DHTMEM82_DATA329_OFS                  8U                                          /*!< JPEG DHTMEM82: DATA329 Bit Offset */
#define JPEG_DHTMEM82_DATA329(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM82: DATA329 Bit Value */
#define JPEG_DHTMEM82_DATA330_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM82: DATA330 Bit Mask */
#define JPEG_DHTMEM82_DATA330_OFS                  16U                                          /*!< JPEG DHTMEM82: DATA330 Bit Offset */
#define JPEG_DHTMEM82_DATA330(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM82: DATA330 Bit Value */
#define JPEG_DHTMEM82_DATA331_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM82: DATA331 Bit Mask */
#define JPEG_DHTMEM82_DATA331_OFS                  24U                                          /*!< JPEG DHTMEM82: DATA331 Bit Offset */
#define JPEG_DHTMEM82_DATA331(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM82: DATA331 Bit Value */

 /* ===== JPEG DHTMEM83 Register definition ===== */
#define JPEG_DHTMEM83_DATA332_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM83: DATA332 Bit Mask */
#define JPEG_DHTMEM83_DATA332_OFS                  0U                                          /*!< JPEG DHTMEM83: DATA332 Bit Offset */
#define JPEG_DHTMEM83_DATA332(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM83: DATA332 Bit Value */
#define JPEG_DHTMEM83_DATA333_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM83: DATA333 Bit Mask */
#define JPEG_DHTMEM83_DATA333_OFS                  8U                                          /*!< JPEG DHTMEM83: DATA333 Bit Offset */
#define JPEG_DHTMEM83_DATA333(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM83: DATA333 Bit Value */
#define JPEG_DHTMEM83_DATA334_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM83: DATA334 Bit Mask */
#define JPEG_DHTMEM83_DATA334_OFS                  16U                                          /*!< JPEG DHTMEM83: DATA334 Bit Offset */
#define JPEG_DHTMEM83_DATA334(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM83: DATA334 Bit Value */
#define JPEG_DHTMEM83_DATA335_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM83: DATA335 Bit Mask */
#define JPEG_DHTMEM83_DATA335_OFS                  24U                                          /*!< JPEG DHTMEM83: DATA335 Bit Offset */
#define JPEG_DHTMEM83_DATA335(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM83: DATA335 Bit Value */

 /* ===== JPEG DHTMEM84 Register definition ===== */
#define JPEG_DHTMEM84_DATA336_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM84: DATA336 Bit Mask */
#define JPEG_DHTMEM84_DATA336_OFS                  0U                                          /*!< JPEG DHTMEM84: DATA336 Bit Offset */
#define JPEG_DHTMEM84_DATA336(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM84: DATA336 Bit Value */
#define JPEG_DHTMEM84_DATA337_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM84: DATA337 Bit Mask */
#define JPEG_DHTMEM84_DATA337_OFS                  8U                                          /*!< JPEG DHTMEM84: DATA337 Bit Offset */
#define JPEG_DHTMEM84_DATA337(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM84: DATA337 Bit Value */
#define JPEG_DHTMEM84_DATA338_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM84: DATA338 Bit Mask */
#define JPEG_DHTMEM84_DATA338_OFS                  16U                                          /*!< JPEG DHTMEM84: DATA338 Bit Offset */
#define JPEG_DHTMEM84_DATA338(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM84: DATA338 Bit Value */
#define JPEG_DHTMEM84_DATA339_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM84: DATA339 Bit Mask */
#define JPEG_DHTMEM84_DATA339_OFS                  24U                                          /*!< JPEG DHTMEM84: DATA339 Bit Offset */
#define JPEG_DHTMEM84_DATA339(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM84: DATA339 Bit Value */

 /* ===== JPEG DHTMEM85 Register definition ===== */
#define JPEG_DHTMEM85_DATA340_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM85: DATA340 Bit Mask */
#define JPEG_DHTMEM85_DATA340_OFS                  0U                                          /*!< JPEG DHTMEM85: DATA340 Bit Offset */
#define JPEG_DHTMEM85_DATA340(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM85: DATA340 Bit Value */
#define JPEG_DHTMEM85_DATA341_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM85: DATA341 Bit Mask */
#define JPEG_DHTMEM85_DATA341_OFS                  8U                                          /*!< JPEG DHTMEM85: DATA341 Bit Offset */
#define JPEG_DHTMEM85_DATA341(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM85: DATA341 Bit Value */
#define JPEG_DHTMEM85_DATA342_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM85: DATA342 Bit Mask */
#define JPEG_DHTMEM85_DATA342_OFS                  16U                                          /*!< JPEG DHTMEM85: DATA342 Bit Offset */
#define JPEG_DHTMEM85_DATA342(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM85: DATA342 Bit Value */
#define JPEG_DHTMEM85_DATA343_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM85: DATA343 Bit Mask */
#define JPEG_DHTMEM85_DATA343_OFS                  24U                                          /*!< JPEG DHTMEM85: DATA343 Bit Offset */
#define JPEG_DHTMEM85_DATA343(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM85: DATA343 Bit Value */

 /* ===== JPEG DHTMEM86 Register definition ===== */
#define JPEG_DHTMEM86_DATA344_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM86: DATA344 Bit Mask */
#define JPEG_DHTMEM86_DATA344_OFS                  0U                                          /*!< JPEG DHTMEM86: DATA344 Bit Offset */
#define JPEG_DHTMEM86_DATA344(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM86: DATA344 Bit Value */
#define JPEG_DHTMEM86_DATA345_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM86: DATA345 Bit Mask */
#define JPEG_DHTMEM86_DATA345_OFS                  8U                                          /*!< JPEG DHTMEM86: DATA345 Bit Offset */
#define JPEG_DHTMEM86_DATA345(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM86: DATA345 Bit Value */
#define JPEG_DHTMEM86_DATA346_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM86: DATA346 Bit Mask */
#define JPEG_DHTMEM86_DATA346_OFS                  16U                                          /*!< JPEG DHTMEM86: DATA346 Bit Offset */
#define JPEG_DHTMEM86_DATA346(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM86: DATA346 Bit Value */
#define JPEG_DHTMEM86_DATA347_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM86: DATA347 Bit Mask */
#define JPEG_DHTMEM86_DATA347_OFS                  24U                                          /*!< JPEG DHTMEM86: DATA347 Bit Offset */
#define JPEG_DHTMEM86_DATA347(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM86: DATA347 Bit Value */

 /* ===== JPEG DHTMEM87 Register definition ===== */
#define JPEG_DHTMEM87_DATA348_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM87: DATA348 Bit Mask */
#define JPEG_DHTMEM87_DATA348_OFS                  0U                                          /*!< JPEG DHTMEM87: DATA348 Bit Offset */
#define JPEG_DHTMEM87_DATA348(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM87: DATA348 Bit Value */
#define JPEG_DHTMEM87_DATA349_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM87: DATA349 Bit Mask */
#define JPEG_DHTMEM87_DATA349_OFS                  8U                                          /*!< JPEG DHTMEM87: DATA349 Bit Offset */
#define JPEG_DHTMEM87_DATA349(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM87: DATA349 Bit Value */
#define JPEG_DHTMEM87_DATA350_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM87: DATA350 Bit Mask */
#define JPEG_DHTMEM87_DATA350_OFS                  16U                                          /*!< JPEG DHTMEM87: DATA350 Bit Offset */
#define JPEG_DHTMEM87_DATA350(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM87: DATA350 Bit Value */
#define JPEG_DHTMEM87_DATA351_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM87: DATA351 Bit Mask */
#define JPEG_DHTMEM87_DATA351_OFS                  24U                                          /*!< JPEG DHTMEM87: DATA351 Bit Offset */
#define JPEG_DHTMEM87_DATA351(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM87: DATA351 Bit Value */

 /* ===== JPEG DHTMEM88 Register definition ===== */
#define JPEG_DHTMEM88_DATA352_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM88: DATA352 Bit Mask */
#define JPEG_DHTMEM88_DATA352_OFS                  0U                                          /*!< JPEG DHTMEM88: DATA352 Bit Offset */
#define JPEG_DHTMEM88_DATA352(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM88: DATA352 Bit Value */
#define JPEG_DHTMEM88_DATA353_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM88: DATA353 Bit Mask */
#define JPEG_DHTMEM88_DATA353_OFS                  8U                                          /*!< JPEG DHTMEM88: DATA353 Bit Offset */
#define JPEG_DHTMEM88_DATA353(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM88: DATA353 Bit Value */
#define JPEG_DHTMEM88_DATA354_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM88: DATA354 Bit Mask */
#define JPEG_DHTMEM88_DATA354_OFS                  16U                                          /*!< JPEG DHTMEM88: DATA354 Bit Offset */
#define JPEG_DHTMEM88_DATA354(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM88: DATA354 Bit Value */
#define JPEG_DHTMEM88_DATA355_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM88: DATA355 Bit Mask */
#define JPEG_DHTMEM88_DATA355_OFS                  24U                                          /*!< JPEG DHTMEM88: DATA355 Bit Offset */
#define JPEG_DHTMEM88_DATA355(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM88: DATA355 Bit Value */

 /* ===== JPEG DHTMEM89 Register definition ===== */
#define JPEG_DHTMEM89_DATA356_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM89: DATA356 Bit Mask */
#define JPEG_DHTMEM89_DATA356_OFS                  0U                                          /*!< JPEG DHTMEM89: DATA356 Bit Offset */
#define JPEG_DHTMEM89_DATA356(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM89: DATA356 Bit Value */
#define JPEG_DHTMEM89_DATA357_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM89: DATA357 Bit Mask */
#define JPEG_DHTMEM89_DATA357_OFS                  8U                                          /*!< JPEG DHTMEM89: DATA357 Bit Offset */
#define JPEG_DHTMEM89_DATA357(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM89: DATA357 Bit Value */
#define JPEG_DHTMEM89_DATA358_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM89: DATA358 Bit Mask */
#define JPEG_DHTMEM89_DATA358_OFS                  16U                                          /*!< JPEG DHTMEM89: DATA358 Bit Offset */
#define JPEG_DHTMEM89_DATA358(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM89: DATA358 Bit Value */
#define JPEG_DHTMEM89_DATA359_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM89: DATA359 Bit Mask */
#define JPEG_DHTMEM89_DATA359_OFS                  24U                                          /*!< JPEG DHTMEM89: DATA359 Bit Offset */
#define JPEG_DHTMEM89_DATA359(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM89: DATA359 Bit Value */

 /* ===== JPEG DHTMEM90 Register definition ===== */
#define JPEG_DHTMEM90_DATA360_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM90: DATA360 Bit Mask */
#define JPEG_DHTMEM90_DATA360_OFS                  0U                                          /*!< JPEG DHTMEM90: DATA360 Bit Offset */
#define JPEG_DHTMEM90_DATA360(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM90: DATA360 Bit Value */
#define JPEG_DHTMEM90_DATA361_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM90: DATA361 Bit Mask */
#define JPEG_DHTMEM90_DATA361_OFS                  8U                                          /*!< JPEG DHTMEM90: DATA361 Bit Offset */
#define JPEG_DHTMEM90_DATA361(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM90: DATA361 Bit Value */
#define JPEG_DHTMEM90_DATA362_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM90: DATA362 Bit Mask */
#define JPEG_DHTMEM90_DATA362_OFS                  16U                                          /*!< JPEG DHTMEM90: DATA362 Bit Offset */
#define JPEG_DHTMEM90_DATA362(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM90: DATA362 Bit Value */
#define JPEG_DHTMEM90_DATA363_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM90: DATA363 Bit Mask */
#define JPEG_DHTMEM90_DATA363_OFS                  24U                                          /*!< JPEG DHTMEM90: DATA363 Bit Offset */
#define JPEG_DHTMEM90_DATA363(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM90: DATA363 Bit Value */

 /* ===== JPEG DHTMEM91 Register definition ===== */
#define JPEG_DHTMEM91_DATA364_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM91: DATA364 Bit Mask */
#define JPEG_DHTMEM91_DATA364_OFS                  0U                                          /*!< JPEG DHTMEM91: DATA364 Bit Offset */
#define JPEG_DHTMEM91_DATA364(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM91: DATA364 Bit Value */
#define JPEG_DHTMEM91_DATA365_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM91: DATA365 Bit Mask */
#define JPEG_DHTMEM91_DATA365_OFS                  8U                                          /*!< JPEG DHTMEM91: DATA365 Bit Offset */
#define JPEG_DHTMEM91_DATA365(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM91: DATA365 Bit Value */
#define JPEG_DHTMEM91_DATA366_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM91: DATA366 Bit Mask */
#define JPEG_DHTMEM91_DATA366_OFS                  16U                                          /*!< JPEG DHTMEM91: DATA366 Bit Offset */
#define JPEG_DHTMEM91_DATA366(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM91: DATA366 Bit Value */
#define JPEG_DHTMEM91_DATA367_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM91: DATA367 Bit Mask */
#define JPEG_DHTMEM91_DATA367_OFS                  24U                                          /*!< JPEG DHTMEM91: DATA367 Bit Offset */
#define JPEG_DHTMEM91_DATA367(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM91: DATA367 Bit Value */

 /* ===== JPEG DHTMEM92 Register definition ===== */
#define JPEG_DHTMEM92_DATA368_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM92: DATA368 Bit Mask */
#define JPEG_DHTMEM92_DATA368_OFS                  0U                                          /*!< JPEG DHTMEM92: DATA368 Bit Offset */
#define JPEG_DHTMEM92_DATA368(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM92: DATA368 Bit Value */
#define JPEG_DHTMEM92_DATA369_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM92: DATA369 Bit Mask */
#define JPEG_DHTMEM92_DATA369_OFS                  8U                                          /*!< JPEG DHTMEM92: DATA369 Bit Offset */
#define JPEG_DHTMEM92_DATA369(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM92: DATA369 Bit Value */
#define JPEG_DHTMEM92_DATA370_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM92: DATA370 Bit Mask */
#define JPEG_DHTMEM92_DATA370_OFS                  16U                                          /*!< JPEG DHTMEM92: DATA370 Bit Offset */
#define JPEG_DHTMEM92_DATA370(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM92: DATA370 Bit Value */
#define JPEG_DHTMEM92_DATA371_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM92: DATA371 Bit Mask */
#define JPEG_DHTMEM92_DATA371_OFS                  24U                                          /*!< JPEG DHTMEM92: DATA371 Bit Offset */
#define JPEG_DHTMEM92_DATA371(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM92: DATA371 Bit Value */

 /* ===== JPEG DHTMEM93 Register definition ===== */
#define JPEG_DHTMEM93_DATA372_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM93: DATA372 Bit Mask */
#define JPEG_DHTMEM93_DATA372_OFS                  0U                                          /*!< JPEG DHTMEM93: DATA372 Bit Offset */
#define JPEG_DHTMEM93_DATA372(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM93: DATA372 Bit Value */
#define JPEG_DHTMEM93_DATA373_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM93: DATA373 Bit Mask */
#define JPEG_DHTMEM93_DATA373_OFS                  8U                                          /*!< JPEG DHTMEM93: DATA373 Bit Offset */
#define JPEG_DHTMEM93_DATA373(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM93: DATA373 Bit Value */
#define JPEG_DHTMEM93_DATA374_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM93: DATA374 Bit Mask */
#define JPEG_DHTMEM93_DATA374_OFS                  16U                                          /*!< JPEG DHTMEM93: DATA374 Bit Offset */
#define JPEG_DHTMEM93_DATA374(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM93: DATA374 Bit Value */
#define JPEG_DHTMEM93_DATA375_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM93: DATA375 Bit Mask */
#define JPEG_DHTMEM93_DATA375_OFS                  24U                                          /*!< JPEG DHTMEM93: DATA375 Bit Offset */
#define JPEG_DHTMEM93_DATA375(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM93: DATA375 Bit Value */

 /* ===== JPEG DHTMEM94 Register definition ===== */
#define JPEG_DHTMEM94_DATA376_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM94: DATA376 Bit Mask */
#define JPEG_DHTMEM94_DATA376_OFS                  0U                                          /*!< JPEG DHTMEM94: DATA376 Bit Offset */
#define JPEG_DHTMEM94_DATA376(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM94: DATA376 Bit Value */
#define JPEG_DHTMEM94_DATA377_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM94: DATA377 Bit Mask */
#define JPEG_DHTMEM94_DATA377_OFS                  8U                                          /*!< JPEG DHTMEM94: DATA377 Bit Offset */
#define JPEG_DHTMEM94_DATA377(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM94: DATA377 Bit Value */
#define JPEG_DHTMEM94_DATA378_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM94: DATA378 Bit Mask */
#define JPEG_DHTMEM94_DATA378_OFS                  16U                                          /*!< JPEG DHTMEM94: DATA378 Bit Offset */
#define JPEG_DHTMEM94_DATA378(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM94: DATA378 Bit Value */
#define JPEG_DHTMEM94_DATA379_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM94: DATA379 Bit Mask */
#define JPEG_DHTMEM94_DATA379_OFS                  24U                                          /*!< JPEG DHTMEM94: DATA379 Bit Offset */
#define JPEG_DHTMEM94_DATA379(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM94: DATA379 Bit Value */

 /* ===== JPEG DHTMEM95 Register definition ===== */
#define JPEG_DHTMEM95_DATA380_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM95: DATA380 Bit Mask */
#define JPEG_DHTMEM95_DATA380_OFS                  0U                                          /*!< JPEG DHTMEM95: DATA380 Bit Offset */
#define JPEG_DHTMEM95_DATA380(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM95: DATA380 Bit Value */
#define JPEG_DHTMEM95_DATA381_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM95: DATA381 Bit Mask */
#define JPEG_DHTMEM95_DATA381_OFS                  8U                                          /*!< JPEG DHTMEM95: DATA381 Bit Offset */
#define JPEG_DHTMEM95_DATA381(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM95: DATA381 Bit Value */
#define JPEG_DHTMEM95_DATA382_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM95: DATA382 Bit Mask */
#define JPEG_DHTMEM95_DATA382_OFS                  16U                                          /*!< JPEG DHTMEM95: DATA382 Bit Offset */
#define JPEG_DHTMEM95_DATA382(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM95: DATA382 Bit Value */
#define JPEG_DHTMEM95_DATA383_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM95: DATA383 Bit Mask */
#define JPEG_DHTMEM95_DATA383_OFS                  24U                                          /*!< JPEG DHTMEM95: DATA383 Bit Offset */
#define JPEG_DHTMEM95_DATA383(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM95: DATA383 Bit Value */

 /* ===== JPEG DHTMEM96 Register definition ===== */
#define JPEG_DHTMEM96_DATA384_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM96: DATA384 Bit Mask */
#define JPEG_DHTMEM96_DATA384_OFS                  0U                                          /*!< JPEG DHTMEM96: DATA384 Bit Offset */
#define JPEG_DHTMEM96_DATA384(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM96: DATA384 Bit Value */
#define JPEG_DHTMEM96_DATA385_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM96: DATA385 Bit Mask */
#define JPEG_DHTMEM96_DATA385_OFS                  8U                                          /*!< JPEG DHTMEM96: DATA385 Bit Offset */
#define JPEG_DHTMEM96_DATA385(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM96: DATA385 Bit Value */
#define JPEG_DHTMEM96_DATA386_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM96: DATA386 Bit Mask */
#define JPEG_DHTMEM96_DATA386_OFS                  16U                                          /*!< JPEG DHTMEM96: DATA386 Bit Offset */
#define JPEG_DHTMEM96_DATA386(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM96: DATA386 Bit Value */
#define JPEG_DHTMEM96_DATA387_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM96: DATA387 Bit Mask */
#define JPEG_DHTMEM96_DATA387_OFS                  24U                                          /*!< JPEG DHTMEM96: DATA387 Bit Offset */
#define JPEG_DHTMEM96_DATA387(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM96: DATA387 Bit Value */

 /* ===== JPEG DHTMEM97 Register definition ===== */
#define JPEG_DHTMEM97_DATA388_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM97: DATA388 Bit Mask */
#define JPEG_DHTMEM97_DATA388_OFS                  0U                                          /*!< JPEG DHTMEM97: DATA388 Bit Offset */
#define JPEG_DHTMEM97_DATA388(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM97: DATA388 Bit Value */
#define JPEG_DHTMEM97_DATA389_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM97: DATA389 Bit Mask */
#define JPEG_DHTMEM97_DATA389_OFS                  8U                                          /*!< JPEG DHTMEM97: DATA389 Bit Offset */
#define JPEG_DHTMEM97_DATA389(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM97: DATA389 Bit Value */
#define JPEG_DHTMEM97_DATA390_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM97: DATA390 Bit Mask */
#define JPEG_DHTMEM97_DATA390_OFS                  16U                                          /*!< JPEG DHTMEM97: DATA390 Bit Offset */
#define JPEG_DHTMEM97_DATA390(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM97: DATA390 Bit Value */
#define JPEG_DHTMEM97_DATA391_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM97: DATA391 Bit Mask */
#define JPEG_DHTMEM97_DATA391_OFS                  24U                                          /*!< JPEG DHTMEM97: DATA391 Bit Offset */
#define JPEG_DHTMEM97_DATA391(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM97: DATA391 Bit Value */

 /* ===== JPEG DHTMEM98 Register definition ===== */
#define JPEG_DHTMEM98_DATA392_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM98: DATA392 Bit Mask */
#define JPEG_DHTMEM98_DATA392_OFS                  0U                                          /*!< JPEG DHTMEM98: DATA392 Bit Offset */
#define JPEG_DHTMEM98_DATA392(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM98: DATA392 Bit Value */
#define JPEG_DHTMEM98_DATA393_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM98: DATA393 Bit Mask */
#define JPEG_DHTMEM98_DATA393_OFS                  8U                                          /*!< JPEG DHTMEM98: DATA393 Bit Offset */
#define JPEG_DHTMEM98_DATA393(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM98: DATA393 Bit Value */
#define JPEG_DHTMEM98_DATA394_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM98: DATA394 Bit Mask */
#define JPEG_DHTMEM98_DATA394_OFS                  16U                                          /*!< JPEG DHTMEM98: DATA394 Bit Offset */
#define JPEG_DHTMEM98_DATA394(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM98: DATA394 Bit Value */
#define JPEG_DHTMEM98_DATA395_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM98: DATA395 Bit Mask */
#define JPEG_DHTMEM98_DATA395_OFS                  24U                                          /*!< JPEG DHTMEM98: DATA395 Bit Offset */
#define JPEG_DHTMEM98_DATA395(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM98: DATA395 Bit Value */

 /* ===== JPEG DHTMEM99 Register definition ===== */
#define JPEG_DHTMEM99_DATA396_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM99: DATA396 Bit Mask */
#define JPEG_DHTMEM99_DATA396_OFS                  0U                                          /*!< JPEG DHTMEM99: DATA396 Bit Offset */
#define JPEG_DHTMEM99_DATA396(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM99: DATA396 Bit Value */
#define JPEG_DHTMEM99_DATA397_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM99: DATA397 Bit Mask */
#define JPEG_DHTMEM99_DATA397_OFS                  8U                                          /*!< JPEG DHTMEM99: DATA397 Bit Offset */
#define JPEG_DHTMEM99_DATA397(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM99: DATA397 Bit Value */
#define JPEG_DHTMEM99_DATA398_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM99: DATA398 Bit Mask */
#define JPEG_DHTMEM99_DATA398_OFS                  16U                                          /*!< JPEG DHTMEM99: DATA398 Bit Offset */
#define JPEG_DHTMEM99_DATA398(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM99: DATA398 Bit Value */
#define JPEG_DHTMEM99_DATA399_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM99: DATA399 Bit Mask */
#define JPEG_DHTMEM99_DATA399_OFS                  24U                                          /*!< JPEG DHTMEM99: DATA399 Bit Offset */
#define JPEG_DHTMEM99_DATA399(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM99: DATA399 Bit Value */

 /* ===== JPEG DHTMEM100 Register definition ===== */
#define JPEG_DHTMEM100_DATA400_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM100: DATA400 Bit Mask */
#define JPEG_DHTMEM100_DATA400_OFS                  0U                                          /*!< JPEG DHTMEM100: DATA400 Bit Offset */
#define JPEG_DHTMEM100_DATA400(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM100: DATA400 Bit Value */
#define JPEG_DHTMEM100_DATA401_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM100: DATA401 Bit Mask */
#define JPEG_DHTMEM100_DATA401_OFS                  8U                                          /*!< JPEG DHTMEM100: DATA401 Bit Offset */
#define JPEG_DHTMEM100_DATA401(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM100: DATA401 Bit Value */
#define JPEG_DHTMEM100_DATA402_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM100: DATA402 Bit Mask */
#define JPEG_DHTMEM100_DATA402_OFS                  16U                                          /*!< JPEG DHTMEM100: DATA402 Bit Offset */
#define JPEG_DHTMEM100_DATA402(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM100: DATA402 Bit Value */
#define JPEG_DHTMEM100_DATA403_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM100: DATA403 Bit Mask */
#define JPEG_DHTMEM100_DATA403_OFS                  24U                                          /*!< JPEG DHTMEM100: DATA403 Bit Offset */
#define JPEG_DHTMEM100_DATA403(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM100: DATA403 Bit Value */

 /* ===== JPEG DHTMEM101 Register definition ===== */
#define JPEG_DHTMEM101_DATA404_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM101: DATA404 Bit Mask */
#define JPEG_DHTMEM101_DATA404_OFS                  0U                                          /*!< JPEG DHTMEM101: DATA404 Bit Offset */
#define JPEG_DHTMEM101_DATA404(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM101: DATA404 Bit Value */
#define JPEG_DHTMEM101_DATA405_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM101: DATA405 Bit Mask */
#define JPEG_DHTMEM101_DATA405_OFS                  8U                                          /*!< JPEG DHTMEM101: DATA405 Bit Offset */
#define JPEG_DHTMEM101_DATA405(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM101: DATA405 Bit Value */
#define JPEG_DHTMEM101_DATA406_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM101: DATA406 Bit Mask */
#define JPEG_DHTMEM101_DATA406_OFS                  16U                                          /*!< JPEG DHTMEM101: DATA406 Bit Offset */
#define JPEG_DHTMEM101_DATA406(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM101: DATA406 Bit Value */
#define JPEG_DHTMEM101_DATA407_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM101: DATA407 Bit Mask */
#define JPEG_DHTMEM101_DATA407_OFS                  24U                                          /*!< JPEG DHTMEM101: DATA407 Bit Offset */
#define JPEG_DHTMEM101_DATA407(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM101: DATA407 Bit Value */

 /* ===== JPEG DHTMEM102 Register definition ===== */
#define JPEG_DHTMEM102_DATA408_MASK                 BITS(0,7)                                   /*!< JPEG DHTMEM102: DATA408 Bit Mask */
#define JPEG_DHTMEM102_DATA408_OFS                  0U                                          /*!< JPEG DHTMEM102: DATA408 Bit Offset */
#define JPEG_DHTMEM102_DATA408(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG DHTMEM102: DATA408 Bit Value */
#define JPEG_DHTMEM102_DATA409_MASK                 BITS(8,15)                                   /*!< JPEG DHTMEM102: DATA409 Bit Mask */
#define JPEG_DHTMEM102_DATA409_OFS                  8U                                          /*!< JPEG DHTMEM102: DATA409 Bit Offset */
#define JPEG_DHTMEM102_DATA409(regval)              (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< JPEG DHTMEM102: DATA409 Bit Value */
#define JPEG_DHTMEM102_DATA410_MASK                 BITS(16,23)                                   /*!< JPEG DHTMEM102: DATA410 Bit Mask */
#define JPEG_DHTMEM102_DATA410_OFS                  16U                                          /*!< JPEG DHTMEM102: DATA410 Bit Offset */
#define JPEG_DHTMEM102_DATA410(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG DHTMEM102: DATA410 Bit Value */
#define JPEG_DHTMEM102_DATA411_MASK                 BITS(24,31)                                   /*!< JPEG DHTMEM102: DATA411 Bit Mask */
#define JPEG_DHTMEM102_DATA411_OFS                  24U                                          /*!< JPEG DHTMEM102: DATA411 Bit Offset */
#define JPEG_DHTMEM102_DATA411(regval)              (BITS(24,31) & ((uint32_t)(regval) << 24))        /*!< JPEG DHTMEM102: DATA411 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_0 Register definition ===== */
#define JPEG_HUFFENC_AC_0_0_HCODE0_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 0: HCODE0 Bit Mask */
#define JPEG_HUFFENC_AC_0_0_HCODE0_OFS                   0U                                          /*!< JPEG HUFFENC AC 0 0: HCODE0 Bit Offset */
#define JPEG_HUFFENC_AC_0_0_HCODE0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 0: HCODE0 Bit Value */
#define JPEG_HUFFENC_AC_0_0_HLEN0_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 0: HLEN0 Bit Mask */
#define JPEG_HUFFENC_AC_0_0_HLEN0_OFS                    8U                                          /*!< JPEG HUFFENC AC 0 0: HLEN0 Bit Offset */
#define JPEG_HUFFENC_AC_0_0_HLEN0(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 0: HLEN0 Bit Value */
#define JPEG_HUFFENC_AC_0_0_HCODE1_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 0: HCODE1 Bit Mask */
#define JPEG_HUFFENC_AC_0_0_HCODE1_OFS                   16U                                          /*!< JPEG HUFFENC AC 0 0: HCODE1 Bit Offset */
#define JPEG_HUFFENC_AC_0_0_HCODE1(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 0: HCODE1 Bit Value */
#define JPEG_HUFFENC_AC_0_0_HLEN1_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 0: HLEN1 Bit Mask */
#define JPEG_HUFFENC_AC_0_0_HLEN1_OFS                    24U                                          /*!< JPEG HUFFENC AC 0 0: HLEN1 Bit Offset */
#define JPEG_HUFFENC_AC_0_0_HLEN1(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 0: HLEN1 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_1 Register definition ===== */
#define JPEG_HUFFENC_AC_0_1_HCODE2_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 1: HCODE2 Bit Mask */
#define JPEG_HUFFENC_AC_0_1_HCODE2_OFS                   0U                                          /*!< JPEG HUFFENC AC 0 1: HCODE2 Bit Offset */
#define JPEG_HUFFENC_AC_0_1_HCODE2(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 1: HCODE2 Bit Value */
#define JPEG_HUFFENC_AC_0_1_HLEN2_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 1: HLEN2 Bit Mask */
#define JPEG_HUFFENC_AC_0_1_HLEN2_OFS                    8U                                          /*!< JPEG HUFFENC AC 0 1: HLEN2 Bit Offset */
#define JPEG_HUFFENC_AC_0_1_HLEN2(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 1: HLEN2 Bit Value */
#define JPEG_HUFFENC_AC_0_1_HCODE3_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 1: HCODE3 Bit Mask */
#define JPEG_HUFFENC_AC_0_1_HCODE3_OFS                   16U                                          /*!< JPEG HUFFENC AC 0 1: HCODE3 Bit Offset */
#define JPEG_HUFFENC_AC_0_1_HCODE3(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 1: HCODE3 Bit Value */
#define JPEG_HUFFENC_AC_0_1_HLEN3_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 1: HLEN3 Bit Mask */
#define JPEG_HUFFENC_AC_0_1_HLEN3_OFS                    24U                                          /*!< JPEG HUFFENC AC 0 1: HLEN3 Bit Offset */
#define JPEG_HUFFENC_AC_0_1_HLEN3(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 1: HLEN3 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_2 Register definition ===== */
#define JPEG_HUFFENC_AC_0_2_HCODE4_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 2: HCODE4 Bit Mask */
#define JPEG_HUFFENC_AC_0_2_HCODE4_OFS                   0U                                          /*!< JPEG HUFFENC AC 0 2: HCODE4 Bit Offset */
#define JPEG_HUFFENC_AC_0_2_HCODE4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 2: HCODE4 Bit Value */
#define JPEG_HUFFENC_AC_0_2_HLEN4_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 2: HLEN4 Bit Mask */
#define JPEG_HUFFENC_AC_0_2_HLEN4_OFS                    8U                                          /*!< JPEG HUFFENC AC 0 2: HLEN4 Bit Offset */
#define JPEG_HUFFENC_AC_0_2_HLEN4(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 2: HLEN4 Bit Value */
#define JPEG_HUFFENC_AC_0_2_HCODE5_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 2: HCODE5 Bit Mask */
#define JPEG_HUFFENC_AC_0_2_HCODE5_OFS                   16U                                          /*!< JPEG HUFFENC AC 0 2: HCODE5 Bit Offset */
#define JPEG_HUFFENC_AC_0_2_HCODE5(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 2: HCODE5 Bit Value */
#define JPEG_HUFFENC_AC_0_2_HLEN5_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 2: HLEN5 Bit Mask */
#define JPEG_HUFFENC_AC_0_2_HLEN5_OFS                    24U                                          /*!< JPEG HUFFENC AC 0 2: HLEN5 Bit Offset */
#define JPEG_HUFFENC_AC_0_2_HLEN5(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 2: HLEN5 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_3 Register definition ===== */
#define JPEG_HUFFENC_AC_0_3_HCODE6_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 3: HCODE6 Bit Mask */
#define JPEG_HUFFENC_AC_0_3_HCODE6_OFS                   0U                                          /*!< JPEG HUFFENC AC 0 3: HCODE6 Bit Offset */
#define JPEG_HUFFENC_AC_0_3_HCODE6(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 3: HCODE6 Bit Value */
#define JPEG_HUFFENC_AC_0_3_HLEN6_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 3: HLEN6 Bit Mask */
#define JPEG_HUFFENC_AC_0_3_HLEN6_OFS                    8U                                          /*!< JPEG HUFFENC AC 0 3: HLEN6 Bit Offset */
#define JPEG_HUFFENC_AC_0_3_HLEN6(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 3: HLEN6 Bit Value */
#define JPEG_HUFFENC_AC_0_3_HCODE7_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 3: HCODE7 Bit Mask */
#define JPEG_HUFFENC_AC_0_3_HCODE7_OFS                   16U                                          /*!< JPEG HUFFENC AC 0 3: HCODE7 Bit Offset */
#define JPEG_HUFFENC_AC_0_3_HCODE7(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 3: HCODE7 Bit Value */
#define JPEG_HUFFENC_AC_0_3_HLEN7_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 3: HLEN7 Bit Mask */
#define JPEG_HUFFENC_AC_0_3_HLEN7_OFS                    24U                                          /*!< JPEG HUFFENC AC 0 3: HLEN7 Bit Offset */
#define JPEG_HUFFENC_AC_0_3_HLEN7(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 3: HLEN7 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_4 Register definition ===== */
#define JPEG_HUFFENC_AC_0_4_HCODE8_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 4: HCODE8 Bit Mask */
#define JPEG_HUFFENC_AC_0_4_HCODE8_OFS                   0U                                          /*!< JPEG HUFFENC AC 0 4: HCODE8 Bit Offset */
#define JPEG_HUFFENC_AC_0_4_HCODE8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 4: HCODE8 Bit Value */
#define JPEG_HUFFENC_AC_0_4_HLEN8_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 4: HLEN8 Bit Mask */
#define JPEG_HUFFENC_AC_0_4_HLEN8_OFS                    8U                                          /*!< JPEG HUFFENC AC 0 4: HLEN8 Bit Offset */
#define JPEG_HUFFENC_AC_0_4_HLEN8(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 4: HLEN8 Bit Value */
#define JPEG_HUFFENC_AC_0_4_HCODE9_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 4: HCODE9 Bit Mask */
#define JPEG_HUFFENC_AC_0_4_HCODE9_OFS                   16U                                          /*!< JPEG HUFFENC AC 0 4: HCODE9 Bit Offset */
#define JPEG_HUFFENC_AC_0_4_HCODE9(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 4: HCODE9 Bit Value */
#define JPEG_HUFFENC_AC_0_4_HLEN9_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 4: HLEN9 Bit Mask */
#define JPEG_HUFFENC_AC_0_4_HLEN9_OFS                    24U                                          /*!< JPEG HUFFENC AC 0 4: HLEN9 Bit Offset */
#define JPEG_HUFFENC_AC_0_4_HLEN9(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 4: HLEN9 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_5 Register definition ===== */
#define JPEG_HUFFENC_AC_0_5_HCODE10_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 5: HCODE10 Bit Mask */
#define JPEG_HUFFENC_AC_0_5_HCODE10_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 5: HCODE10 Bit Offset */
#define JPEG_HUFFENC_AC_0_5_HCODE10(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 5: HCODE10 Bit Value */
#define JPEG_HUFFENC_AC_0_5_HLEN10_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 5: HLEN10 Bit Mask */
#define JPEG_HUFFENC_AC_0_5_HLEN10_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 5: HLEN10 Bit Offset */
#define JPEG_HUFFENC_AC_0_5_HLEN10(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 5: HLEN10 Bit Value */
#define JPEG_HUFFENC_AC_0_5_HCODE11_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 5: HCODE11 Bit Mask */
#define JPEG_HUFFENC_AC_0_5_HCODE11_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 5: HCODE11 Bit Offset */
#define JPEG_HUFFENC_AC_0_5_HCODE11(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 5: HCODE11 Bit Value */
#define JPEG_HUFFENC_AC_0_5_HLEN11_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 5: HLEN11 Bit Mask */
#define JPEG_HUFFENC_AC_0_5_HLEN11_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 5: HLEN11 Bit Offset */
#define JPEG_HUFFENC_AC_0_5_HLEN11(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 5: HLEN11 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_6 Register definition ===== */
#define JPEG_HUFFENC_AC_0_6_HCODE12_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 6: HCODE12 Bit Mask */
#define JPEG_HUFFENC_AC_0_6_HCODE12_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 6: HCODE12 Bit Offset */
#define JPEG_HUFFENC_AC_0_6_HCODE12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 6: HCODE12 Bit Value */
#define JPEG_HUFFENC_AC_0_6_HLEN12_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 6: HLEN12 Bit Mask */
#define JPEG_HUFFENC_AC_0_6_HLEN12_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 6: HLEN12 Bit Offset */
#define JPEG_HUFFENC_AC_0_6_HLEN12(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 6: HLEN12 Bit Value */
#define JPEG_HUFFENC_AC_0_6_HCODE13_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 6: HCODE13 Bit Mask */
#define JPEG_HUFFENC_AC_0_6_HCODE13_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 6: HCODE13 Bit Offset */
#define JPEG_HUFFENC_AC_0_6_HCODE13(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 6: HCODE13 Bit Value */
#define JPEG_HUFFENC_AC_0_6_HLEN13_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 6: HLEN13 Bit Mask */
#define JPEG_HUFFENC_AC_0_6_HLEN13_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 6: HLEN13 Bit Offset */
#define JPEG_HUFFENC_AC_0_6_HLEN13(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 6: HLEN13 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_7 Register definition ===== */
#define JPEG_HUFFENC_AC_0_7_HCODE14_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 7: HCODE14 Bit Mask */
#define JPEG_HUFFENC_AC_0_7_HCODE14_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 7: HCODE14 Bit Offset */
#define JPEG_HUFFENC_AC_0_7_HCODE14(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 7: HCODE14 Bit Value */
#define JPEG_HUFFENC_AC_0_7_HLEN14_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 7: HLEN14 Bit Mask */
#define JPEG_HUFFENC_AC_0_7_HLEN14_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 7: HLEN14 Bit Offset */
#define JPEG_HUFFENC_AC_0_7_HLEN14(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 7: HLEN14 Bit Value */
#define JPEG_HUFFENC_AC_0_7_HCODE15_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 7: HCODE15 Bit Mask */
#define JPEG_HUFFENC_AC_0_7_HCODE15_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 7: HCODE15 Bit Offset */
#define JPEG_HUFFENC_AC_0_7_HCODE15(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 7: HCODE15 Bit Value */
#define JPEG_HUFFENC_AC_0_7_HLEN15_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 7: HLEN15 Bit Mask */
#define JPEG_HUFFENC_AC_0_7_HLEN15_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 7: HLEN15 Bit Offset */
#define JPEG_HUFFENC_AC_0_7_HLEN15(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 7: HLEN15 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_8 Register definition ===== */
#define JPEG_HUFFENC_AC_0_8_HCODE16_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 8: HCODE16 Bit Mask */
#define JPEG_HUFFENC_AC_0_8_HCODE16_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 8: HCODE16 Bit Offset */
#define JPEG_HUFFENC_AC_0_8_HCODE16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 8: HCODE16 Bit Value */
#define JPEG_HUFFENC_AC_0_8_HLEN16_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 8: HLEN16 Bit Mask */
#define JPEG_HUFFENC_AC_0_8_HLEN16_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 8: HLEN16 Bit Offset */
#define JPEG_HUFFENC_AC_0_8_HLEN16(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 8: HLEN16 Bit Value */
#define JPEG_HUFFENC_AC_0_8_HCODE17_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 8: HCODE17 Bit Mask */
#define JPEG_HUFFENC_AC_0_8_HCODE17_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 8: HCODE17 Bit Offset */
#define JPEG_HUFFENC_AC_0_8_HCODE17(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 8: HCODE17 Bit Value */
#define JPEG_HUFFENC_AC_0_8_HLEN17_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 8: HLEN17 Bit Mask */
#define JPEG_HUFFENC_AC_0_8_HLEN17_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 8: HLEN17 Bit Offset */
#define JPEG_HUFFENC_AC_0_8_HLEN17(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 8: HLEN17 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_9 Register definition ===== */
#define JPEG_HUFFENC_AC_0_9_HCODE18_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 9: HCODE18 Bit Mask */
#define JPEG_HUFFENC_AC_0_9_HCODE18_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 9: HCODE18 Bit Offset */
#define JPEG_HUFFENC_AC_0_9_HCODE18(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 9: HCODE18 Bit Value */
#define JPEG_HUFFENC_AC_0_9_HLEN18_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 9: HLEN18 Bit Mask */
#define JPEG_HUFFENC_AC_0_9_HLEN18_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 9: HLEN18 Bit Offset */
#define JPEG_HUFFENC_AC_0_9_HLEN18(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 9: HLEN18 Bit Value */
#define JPEG_HUFFENC_AC_0_9_HCODE19_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 9: HCODE19 Bit Mask */
#define JPEG_HUFFENC_AC_0_9_HCODE19_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 9: HCODE19 Bit Offset */
#define JPEG_HUFFENC_AC_0_9_HCODE19(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 9: HCODE19 Bit Value */
#define JPEG_HUFFENC_AC_0_9_HLEN19_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 9: HLEN19 Bit Mask */
#define JPEG_HUFFENC_AC_0_9_HLEN19_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 9: HLEN19 Bit Offset */
#define JPEG_HUFFENC_AC_0_9_HLEN19(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 9: HLEN19 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_10 Register definition ===== */
#define JPEG_HUFFENC_AC_0_10_HCODE20_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 10: HCODE20 Bit Mask */
#define JPEG_HUFFENC_AC_0_10_HCODE20_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 10: HCODE20 Bit Offset */
#define JPEG_HUFFENC_AC_0_10_HCODE20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 10: HCODE20 Bit Value */
#define JPEG_HUFFENC_AC_0_10_HLEN20_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 10: HLEN20 Bit Mask */
#define JPEG_HUFFENC_AC_0_10_HLEN20_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 10: HLEN20 Bit Offset */
#define JPEG_HUFFENC_AC_0_10_HLEN20(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 10: HLEN20 Bit Value */
#define JPEG_HUFFENC_AC_0_10_HCODE21_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 10: HCODE21 Bit Mask */
#define JPEG_HUFFENC_AC_0_10_HCODE21_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 10: HCODE21 Bit Offset */
#define JPEG_HUFFENC_AC_0_10_HCODE21(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 10: HCODE21 Bit Value */
#define JPEG_HUFFENC_AC_0_10_HLEN21_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 10: HLEN21 Bit Mask */
#define JPEG_HUFFENC_AC_0_10_HLEN21_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 10: HLEN21 Bit Offset */
#define JPEG_HUFFENC_AC_0_10_HLEN21(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 10: HLEN21 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_11 Register definition ===== */
#define JPEG_HUFFENC_AC_0_11_HCODE22_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 11: HCODE22 Bit Mask */
#define JPEG_HUFFENC_AC_0_11_HCODE22_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 11: HCODE22 Bit Offset */
#define JPEG_HUFFENC_AC_0_11_HCODE22(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 11: HCODE22 Bit Value */
#define JPEG_HUFFENC_AC_0_11_HLEN22_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 11: HLEN22 Bit Mask */
#define JPEG_HUFFENC_AC_0_11_HLEN22_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 11: HLEN22 Bit Offset */
#define JPEG_HUFFENC_AC_0_11_HLEN22(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 11: HLEN22 Bit Value */
#define JPEG_HUFFENC_AC_0_11_HCODE23_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 11: HCODE23 Bit Mask */
#define JPEG_HUFFENC_AC_0_11_HCODE23_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 11: HCODE23 Bit Offset */
#define JPEG_HUFFENC_AC_0_11_HCODE23(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 11: HCODE23 Bit Value */
#define JPEG_HUFFENC_AC_0_11_HLEN23_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 11: HLEN23 Bit Mask */
#define JPEG_HUFFENC_AC_0_11_HLEN23_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 11: HLEN23 Bit Offset */
#define JPEG_HUFFENC_AC_0_11_HLEN23(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 11: HLEN23 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_12 Register definition ===== */
#define JPEG_HUFFENC_AC_0_12_HCODE24_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 12: HCODE24 Bit Mask */
#define JPEG_HUFFENC_AC_0_12_HCODE24_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 12: HCODE24 Bit Offset */
#define JPEG_HUFFENC_AC_0_12_HCODE24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 12: HCODE24 Bit Value */
#define JPEG_HUFFENC_AC_0_12_HLEN24_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 12: HLEN24 Bit Mask */
#define JPEG_HUFFENC_AC_0_12_HLEN24_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 12: HLEN24 Bit Offset */
#define JPEG_HUFFENC_AC_0_12_HLEN24(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 12: HLEN24 Bit Value */
#define JPEG_HUFFENC_AC_0_12_HCODE25_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 12: HCODE25 Bit Mask */
#define JPEG_HUFFENC_AC_0_12_HCODE25_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 12: HCODE25 Bit Offset */
#define JPEG_HUFFENC_AC_0_12_HCODE25(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 12: HCODE25 Bit Value */
#define JPEG_HUFFENC_AC_0_12_HLEN25_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 12: HLEN25 Bit Mask */
#define JPEG_HUFFENC_AC_0_12_HLEN25_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 12: HLEN25 Bit Offset */
#define JPEG_HUFFENC_AC_0_12_HLEN25(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 12: HLEN25 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_13 Register definition ===== */
#define JPEG_HUFFENC_AC_0_13_HCODE26_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 13: HCODE26 Bit Mask */
#define JPEG_HUFFENC_AC_0_13_HCODE26_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 13: HCODE26 Bit Offset */
#define JPEG_HUFFENC_AC_0_13_HCODE26(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 13: HCODE26 Bit Value */
#define JPEG_HUFFENC_AC_0_13_HLEN26_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 13: HLEN26 Bit Mask */
#define JPEG_HUFFENC_AC_0_13_HLEN26_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 13: HLEN26 Bit Offset */
#define JPEG_HUFFENC_AC_0_13_HLEN26(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 13: HLEN26 Bit Value */
#define JPEG_HUFFENC_AC_0_13_HCODE27_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 13: HCODE27 Bit Mask */
#define JPEG_HUFFENC_AC_0_13_HCODE27_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 13: HCODE27 Bit Offset */
#define JPEG_HUFFENC_AC_0_13_HCODE27(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 13: HCODE27 Bit Value */
#define JPEG_HUFFENC_AC_0_13_HLEN27_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 13: HLEN27 Bit Mask */
#define JPEG_HUFFENC_AC_0_13_HLEN27_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 13: HLEN27 Bit Offset */
#define JPEG_HUFFENC_AC_0_13_HLEN27(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 13: HLEN27 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_14 Register definition ===== */
#define JPEG_HUFFENC_AC_0_14_HCODE28_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 14: HCODE28 Bit Mask */
#define JPEG_HUFFENC_AC_0_14_HCODE28_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 14: HCODE28 Bit Offset */
#define JPEG_HUFFENC_AC_0_14_HCODE28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 14: HCODE28 Bit Value */
#define JPEG_HUFFENC_AC_0_14_HLEN28_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 14: HLEN28 Bit Mask */
#define JPEG_HUFFENC_AC_0_14_HLEN28_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 14: HLEN28 Bit Offset */
#define JPEG_HUFFENC_AC_0_14_HLEN28(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 14: HLEN28 Bit Value */
#define JPEG_HUFFENC_AC_0_14_HCODE29_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 14: HCODE29 Bit Mask */
#define JPEG_HUFFENC_AC_0_14_HCODE29_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 14: HCODE29 Bit Offset */
#define JPEG_HUFFENC_AC_0_14_HCODE29(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 14: HCODE29 Bit Value */
#define JPEG_HUFFENC_AC_0_14_HLEN29_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 14: HLEN29 Bit Mask */
#define JPEG_HUFFENC_AC_0_14_HLEN29_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 14: HLEN29 Bit Offset */
#define JPEG_HUFFENC_AC_0_14_HLEN29(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 14: HLEN29 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_15 Register definition ===== */
#define JPEG_HUFFENC_AC_0_15_HCODE30_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 15: HCODE30 Bit Mask */
#define JPEG_HUFFENC_AC_0_15_HCODE30_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 15: HCODE30 Bit Offset */
#define JPEG_HUFFENC_AC_0_15_HCODE30(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 15: HCODE30 Bit Value */
#define JPEG_HUFFENC_AC_0_15_HLEN30_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 15: HLEN30 Bit Mask */
#define JPEG_HUFFENC_AC_0_15_HLEN30_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 15: HLEN30 Bit Offset */
#define JPEG_HUFFENC_AC_0_15_HLEN30(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 15: HLEN30 Bit Value */
#define JPEG_HUFFENC_AC_0_15_HCODE31_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 15: HCODE31 Bit Mask */
#define JPEG_HUFFENC_AC_0_15_HCODE31_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 15: HCODE31 Bit Offset */
#define JPEG_HUFFENC_AC_0_15_HCODE31(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 15: HCODE31 Bit Value */
#define JPEG_HUFFENC_AC_0_15_HLEN31_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 15: HLEN31 Bit Mask */
#define JPEG_HUFFENC_AC_0_15_HLEN31_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 15: HLEN31 Bit Offset */
#define JPEG_HUFFENC_AC_0_15_HLEN31(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 15: HLEN31 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_16 Register definition ===== */
#define JPEG_HUFFENC_AC_0_16_HCODE32_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 16: HCODE32 Bit Mask */
#define JPEG_HUFFENC_AC_0_16_HCODE32_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 16: HCODE32 Bit Offset */
#define JPEG_HUFFENC_AC_0_16_HCODE32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 16: HCODE32 Bit Value */
#define JPEG_HUFFENC_AC_0_16_HLEN32_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 16: HLEN32 Bit Mask */
#define JPEG_HUFFENC_AC_0_16_HLEN32_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 16: HLEN32 Bit Offset */
#define JPEG_HUFFENC_AC_0_16_HLEN32(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 16: HLEN32 Bit Value */
#define JPEG_HUFFENC_AC_0_16_HCODE33_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 16: HCODE33 Bit Mask */
#define JPEG_HUFFENC_AC_0_16_HCODE33_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 16: HCODE33 Bit Offset */
#define JPEG_HUFFENC_AC_0_16_HCODE33(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 16: HCODE33 Bit Value */
#define JPEG_HUFFENC_AC_0_16_HLEN33_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 16: HLEN33 Bit Mask */
#define JPEG_HUFFENC_AC_0_16_HLEN33_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 16: HLEN33 Bit Offset */
#define JPEG_HUFFENC_AC_0_16_HLEN33(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 16: HLEN33 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_17 Register definition ===== */
#define JPEG_HUFFENC_AC_0_17_HCODE34_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 17: HCODE34 Bit Mask */
#define JPEG_HUFFENC_AC_0_17_HCODE34_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 17: HCODE34 Bit Offset */
#define JPEG_HUFFENC_AC_0_17_HCODE34(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 17: HCODE34 Bit Value */
#define JPEG_HUFFENC_AC_0_17_HLEN34_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 17: HLEN34 Bit Mask */
#define JPEG_HUFFENC_AC_0_17_HLEN34_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 17: HLEN34 Bit Offset */
#define JPEG_HUFFENC_AC_0_17_HLEN34(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 17: HLEN34 Bit Value */
#define JPEG_HUFFENC_AC_0_17_HCODE35_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 17: HCODE35 Bit Mask */
#define JPEG_HUFFENC_AC_0_17_HCODE35_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 17: HCODE35 Bit Offset */
#define JPEG_HUFFENC_AC_0_17_HCODE35(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 17: HCODE35 Bit Value */
#define JPEG_HUFFENC_AC_0_17_HLEN35_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 17: HLEN35 Bit Mask */
#define JPEG_HUFFENC_AC_0_17_HLEN35_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 17: HLEN35 Bit Offset */
#define JPEG_HUFFENC_AC_0_17_HLEN35(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 17: HLEN35 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_18 Register definition ===== */
#define JPEG_HUFFENC_AC_0_18_HCODE36_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 18: HCODE36 Bit Mask */
#define JPEG_HUFFENC_AC_0_18_HCODE36_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 18: HCODE36 Bit Offset */
#define JPEG_HUFFENC_AC_0_18_HCODE36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 18: HCODE36 Bit Value */
#define JPEG_HUFFENC_AC_0_18_HLEN36_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 18: HLEN36 Bit Mask */
#define JPEG_HUFFENC_AC_0_18_HLEN36_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 18: HLEN36 Bit Offset */
#define JPEG_HUFFENC_AC_0_18_HLEN36(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 18: HLEN36 Bit Value */
#define JPEG_HUFFENC_AC_0_18_HCODE37_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 18: HCODE37 Bit Mask */
#define JPEG_HUFFENC_AC_0_18_HCODE37_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 18: HCODE37 Bit Offset */
#define JPEG_HUFFENC_AC_0_18_HCODE37(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 18: HCODE37 Bit Value */
#define JPEG_HUFFENC_AC_0_18_HLEN37_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 18: HLEN37 Bit Mask */
#define JPEG_HUFFENC_AC_0_18_HLEN37_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 18: HLEN37 Bit Offset */
#define JPEG_HUFFENC_AC_0_18_HLEN37(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 18: HLEN37 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_19 Register definition ===== */
#define JPEG_HUFFENC_AC_0_19_HCODE38_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 19: HCODE38 Bit Mask */
#define JPEG_HUFFENC_AC_0_19_HCODE38_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 19: HCODE38 Bit Offset */
#define JPEG_HUFFENC_AC_0_19_HCODE38(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 19: HCODE38 Bit Value */
#define JPEG_HUFFENC_AC_0_19_HLEN38_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 19: HLEN38 Bit Mask */
#define JPEG_HUFFENC_AC_0_19_HLEN38_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 19: HLEN38 Bit Offset */
#define JPEG_HUFFENC_AC_0_19_HLEN38(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 19: HLEN38 Bit Value */
#define JPEG_HUFFENC_AC_0_19_HCODE39_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 19: HCODE39 Bit Mask */
#define JPEG_HUFFENC_AC_0_19_HCODE39_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 19: HCODE39 Bit Offset */
#define JPEG_HUFFENC_AC_0_19_HCODE39(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 19: HCODE39 Bit Value */
#define JPEG_HUFFENC_AC_0_19_HLEN39_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 19: HLEN39 Bit Mask */
#define JPEG_HUFFENC_AC_0_19_HLEN39_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 19: HLEN39 Bit Offset */
#define JPEG_HUFFENC_AC_0_19_HLEN39(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 19: HLEN39 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_20 Register definition ===== */
#define JPEG_HUFFENC_AC_0_20_HCODE40_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 20: HCODE40 Bit Mask */
#define JPEG_HUFFENC_AC_0_20_HCODE40_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 20: HCODE40 Bit Offset */
#define JPEG_HUFFENC_AC_0_20_HCODE40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 20: HCODE40 Bit Value */
#define JPEG_HUFFENC_AC_0_20_HLEN40_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 20: HLEN40 Bit Mask */
#define JPEG_HUFFENC_AC_0_20_HLEN40_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 20: HLEN40 Bit Offset */
#define JPEG_HUFFENC_AC_0_20_HLEN40(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 20: HLEN40 Bit Value */
#define JPEG_HUFFENC_AC_0_20_HCODE41_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 20: HCODE41 Bit Mask */
#define JPEG_HUFFENC_AC_0_20_HCODE41_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 20: HCODE41 Bit Offset */
#define JPEG_HUFFENC_AC_0_20_HCODE41(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 20: HCODE41 Bit Value */
#define JPEG_HUFFENC_AC_0_20_HLEN41_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 20: HLEN41 Bit Mask */
#define JPEG_HUFFENC_AC_0_20_HLEN41_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 20: HLEN41 Bit Offset */
#define JPEG_HUFFENC_AC_0_20_HLEN41(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 20: HLEN41 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_21 Register definition ===== */
#define JPEG_HUFFENC_AC_0_21_HCODE42_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 21: HCODE42 Bit Mask */
#define JPEG_HUFFENC_AC_0_21_HCODE42_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 21: HCODE42 Bit Offset */
#define JPEG_HUFFENC_AC_0_21_HCODE42(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 21: HCODE42 Bit Value */
#define JPEG_HUFFENC_AC_0_21_HLEN42_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 21: HLEN42 Bit Mask */
#define JPEG_HUFFENC_AC_0_21_HLEN42_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 21: HLEN42 Bit Offset */
#define JPEG_HUFFENC_AC_0_21_HLEN42(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 21: HLEN42 Bit Value */
#define JPEG_HUFFENC_AC_0_21_HCODE43_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 21: HCODE43 Bit Mask */
#define JPEG_HUFFENC_AC_0_21_HCODE43_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 21: HCODE43 Bit Offset */
#define JPEG_HUFFENC_AC_0_21_HCODE43(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 21: HCODE43 Bit Value */
#define JPEG_HUFFENC_AC_0_21_HLEN43_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 21: HLEN43 Bit Mask */
#define JPEG_HUFFENC_AC_0_21_HLEN43_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 21: HLEN43 Bit Offset */
#define JPEG_HUFFENC_AC_0_21_HLEN43(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 21: HLEN43 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_22 Register definition ===== */
#define JPEG_HUFFENC_AC_0_22_HCODE44_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 22: HCODE44 Bit Mask */
#define JPEG_HUFFENC_AC_0_22_HCODE44_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 22: HCODE44 Bit Offset */
#define JPEG_HUFFENC_AC_0_22_HCODE44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 22: HCODE44 Bit Value */
#define JPEG_HUFFENC_AC_0_22_HLEN44_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 22: HLEN44 Bit Mask */
#define JPEG_HUFFENC_AC_0_22_HLEN44_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 22: HLEN44 Bit Offset */
#define JPEG_HUFFENC_AC_0_22_HLEN44(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 22: HLEN44 Bit Value */
#define JPEG_HUFFENC_AC_0_22_HCODE45_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 22: HCODE45 Bit Mask */
#define JPEG_HUFFENC_AC_0_22_HCODE45_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 22: HCODE45 Bit Offset */
#define JPEG_HUFFENC_AC_0_22_HCODE45(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 22: HCODE45 Bit Value */
#define JPEG_HUFFENC_AC_0_22_HLEN45_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 22: HLEN45 Bit Mask */
#define JPEG_HUFFENC_AC_0_22_HLEN45_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 22: HLEN45 Bit Offset */
#define JPEG_HUFFENC_AC_0_22_HLEN45(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 22: HLEN45 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_23 Register definition ===== */
#define JPEG_HUFFENC_AC_0_23_HCODE46_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 23: HCODE46 Bit Mask */
#define JPEG_HUFFENC_AC_0_23_HCODE46_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 23: HCODE46 Bit Offset */
#define JPEG_HUFFENC_AC_0_23_HCODE46(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 23: HCODE46 Bit Value */
#define JPEG_HUFFENC_AC_0_23_HLEN46_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 23: HLEN46 Bit Mask */
#define JPEG_HUFFENC_AC_0_23_HLEN46_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 23: HLEN46 Bit Offset */
#define JPEG_HUFFENC_AC_0_23_HLEN46(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 23: HLEN46 Bit Value */
#define JPEG_HUFFENC_AC_0_23_HCODE47_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 23: HCODE47 Bit Mask */
#define JPEG_HUFFENC_AC_0_23_HCODE47_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 23: HCODE47 Bit Offset */
#define JPEG_HUFFENC_AC_0_23_HCODE47(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 23: HCODE47 Bit Value */
#define JPEG_HUFFENC_AC_0_23_HLEN47_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 23: HLEN47 Bit Mask */
#define JPEG_HUFFENC_AC_0_23_HLEN47_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 23: HLEN47 Bit Offset */
#define JPEG_HUFFENC_AC_0_23_HLEN47(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 23: HLEN47 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_24 Register definition ===== */
#define JPEG_HUFFENC_AC_0_24_HCODE48_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 24: HCODE48 Bit Mask */
#define JPEG_HUFFENC_AC_0_24_HCODE48_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 24: HCODE48 Bit Offset */
#define JPEG_HUFFENC_AC_0_24_HCODE48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 24: HCODE48 Bit Value */
#define JPEG_HUFFENC_AC_0_24_HLEN48_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 24: HLEN48 Bit Mask */
#define JPEG_HUFFENC_AC_0_24_HLEN48_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 24: HLEN48 Bit Offset */
#define JPEG_HUFFENC_AC_0_24_HLEN48(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 24: HLEN48 Bit Value */
#define JPEG_HUFFENC_AC_0_24_HCODE49_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 24: HCODE49 Bit Mask */
#define JPEG_HUFFENC_AC_0_24_HCODE49_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 24: HCODE49 Bit Offset */
#define JPEG_HUFFENC_AC_0_24_HCODE49(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 24: HCODE49 Bit Value */
#define JPEG_HUFFENC_AC_0_24_HLEN49_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 24: HLEN49 Bit Mask */
#define JPEG_HUFFENC_AC_0_24_HLEN49_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 24: HLEN49 Bit Offset */
#define JPEG_HUFFENC_AC_0_24_HLEN49(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 24: HLEN49 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_25 Register definition ===== */
#define JPEG_HUFFENC_AC_0_25_HCODE50_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 25: HCODE50 Bit Mask */
#define JPEG_HUFFENC_AC_0_25_HCODE50_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 25: HCODE50 Bit Offset */
#define JPEG_HUFFENC_AC_0_25_HCODE50(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 25: HCODE50 Bit Value */
#define JPEG_HUFFENC_AC_0_25_HLEN50_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 25: HLEN50 Bit Mask */
#define JPEG_HUFFENC_AC_0_25_HLEN50_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 25: HLEN50 Bit Offset */
#define JPEG_HUFFENC_AC_0_25_HLEN50(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 25: HLEN50 Bit Value */
#define JPEG_HUFFENC_AC_0_25_HCODE51_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 25: HCODE51 Bit Mask */
#define JPEG_HUFFENC_AC_0_25_HCODE51_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 25: HCODE51 Bit Offset */
#define JPEG_HUFFENC_AC_0_25_HCODE51(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 25: HCODE51 Bit Value */
#define JPEG_HUFFENC_AC_0_25_HLEN51_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 25: HLEN51 Bit Mask */
#define JPEG_HUFFENC_AC_0_25_HLEN51_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 25: HLEN51 Bit Offset */
#define JPEG_HUFFENC_AC_0_25_HLEN51(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 25: HLEN51 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_26 Register definition ===== */
#define JPEG_HUFFENC_AC_0_26_HCODE52_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 26: HCODE52 Bit Mask */
#define JPEG_HUFFENC_AC_0_26_HCODE52_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 26: HCODE52 Bit Offset */
#define JPEG_HUFFENC_AC_0_26_HCODE52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 26: HCODE52 Bit Value */
#define JPEG_HUFFENC_AC_0_26_HLEN52_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 26: HLEN52 Bit Mask */
#define JPEG_HUFFENC_AC_0_26_HLEN52_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 26: HLEN52 Bit Offset */
#define JPEG_HUFFENC_AC_0_26_HLEN52(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 26: HLEN52 Bit Value */
#define JPEG_HUFFENC_AC_0_26_HCODE53_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 26: HCODE53 Bit Mask */
#define JPEG_HUFFENC_AC_0_26_HCODE53_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 26: HCODE53 Bit Offset */
#define JPEG_HUFFENC_AC_0_26_HCODE53(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 26: HCODE53 Bit Value */
#define JPEG_HUFFENC_AC_0_26_HLEN53_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 26: HLEN53 Bit Mask */
#define JPEG_HUFFENC_AC_0_26_HLEN53_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 26: HLEN53 Bit Offset */
#define JPEG_HUFFENC_AC_0_26_HLEN53(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 26: HLEN53 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_27 Register definition ===== */
#define JPEG_HUFFENC_AC_0_27_HCODE54_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 27: HCODE54 Bit Mask */
#define JPEG_HUFFENC_AC_0_27_HCODE54_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 27: HCODE54 Bit Offset */
#define JPEG_HUFFENC_AC_0_27_HCODE54(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 27: HCODE54 Bit Value */
#define JPEG_HUFFENC_AC_0_27_HLEN54_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 27: HLEN54 Bit Mask */
#define JPEG_HUFFENC_AC_0_27_HLEN54_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 27: HLEN54 Bit Offset */
#define JPEG_HUFFENC_AC_0_27_HLEN54(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 27: HLEN54 Bit Value */
#define JPEG_HUFFENC_AC_0_27_HCODE55_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 27: HCODE55 Bit Mask */
#define JPEG_HUFFENC_AC_0_27_HCODE55_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 27: HCODE55 Bit Offset */
#define JPEG_HUFFENC_AC_0_27_HCODE55(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 27: HCODE55 Bit Value */
#define JPEG_HUFFENC_AC_0_27_HLEN55_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 27: HLEN55 Bit Mask */
#define JPEG_HUFFENC_AC_0_27_HLEN55_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 27: HLEN55 Bit Offset */
#define JPEG_HUFFENC_AC_0_27_HLEN55(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 27: HLEN55 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_28 Register definition ===== */
#define JPEG_HUFFENC_AC_0_28_HCODE56_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 28: HCODE56 Bit Mask */
#define JPEG_HUFFENC_AC_0_28_HCODE56_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 28: HCODE56 Bit Offset */
#define JPEG_HUFFENC_AC_0_28_HCODE56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 28: HCODE56 Bit Value */
#define JPEG_HUFFENC_AC_0_28_HLEN56_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 28: HLEN56 Bit Mask */
#define JPEG_HUFFENC_AC_0_28_HLEN56_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 28: HLEN56 Bit Offset */
#define JPEG_HUFFENC_AC_0_28_HLEN56(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 28: HLEN56 Bit Value */
#define JPEG_HUFFENC_AC_0_28_HCODE57_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 28: HCODE57 Bit Mask */
#define JPEG_HUFFENC_AC_0_28_HCODE57_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 28: HCODE57 Bit Offset */
#define JPEG_HUFFENC_AC_0_28_HCODE57(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 28: HCODE57 Bit Value */
#define JPEG_HUFFENC_AC_0_28_HLEN57_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 28: HLEN57 Bit Mask */
#define JPEG_HUFFENC_AC_0_28_HLEN57_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 28: HLEN57 Bit Offset */
#define JPEG_HUFFENC_AC_0_28_HLEN57(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 28: HLEN57 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_29 Register definition ===== */
#define JPEG_HUFFENC_AC_0_29_HCODE58_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 29: HCODE58 Bit Mask */
#define JPEG_HUFFENC_AC_0_29_HCODE58_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 29: HCODE58 Bit Offset */
#define JPEG_HUFFENC_AC_0_29_HCODE58(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 29: HCODE58 Bit Value */
#define JPEG_HUFFENC_AC_0_29_HLEN58_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 29: HLEN58 Bit Mask */
#define JPEG_HUFFENC_AC_0_29_HLEN58_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 29: HLEN58 Bit Offset */
#define JPEG_HUFFENC_AC_0_29_HLEN58(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 29: HLEN58 Bit Value */
#define JPEG_HUFFENC_AC_0_29_HCODE59_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 29: HCODE59 Bit Mask */
#define JPEG_HUFFENC_AC_0_29_HCODE59_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 29: HCODE59 Bit Offset */
#define JPEG_HUFFENC_AC_0_29_HCODE59(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 29: HCODE59 Bit Value */
#define JPEG_HUFFENC_AC_0_29_HLEN59_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 29: HLEN59 Bit Mask */
#define JPEG_HUFFENC_AC_0_29_HLEN59_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 29: HLEN59 Bit Offset */
#define JPEG_HUFFENC_AC_0_29_HLEN59(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 29: HLEN59 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_30 Register definition ===== */
#define JPEG_HUFFENC_AC_0_30_HCODE60_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 30: HCODE60 Bit Mask */
#define JPEG_HUFFENC_AC_0_30_HCODE60_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 30: HCODE60 Bit Offset */
#define JPEG_HUFFENC_AC_0_30_HCODE60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 30: HCODE60 Bit Value */
#define JPEG_HUFFENC_AC_0_30_HLEN60_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 30: HLEN60 Bit Mask */
#define JPEG_HUFFENC_AC_0_30_HLEN60_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 30: HLEN60 Bit Offset */
#define JPEG_HUFFENC_AC_0_30_HLEN60(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 30: HLEN60 Bit Value */
#define JPEG_HUFFENC_AC_0_30_HCODE61_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 30: HCODE61 Bit Mask */
#define JPEG_HUFFENC_AC_0_30_HCODE61_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 30: HCODE61 Bit Offset */
#define JPEG_HUFFENC_AC_0_30_HCODE61(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 30: HCODE61 Bit Value */
#define JPEG_HUFFENC_AC_0_30_HLEN61_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 30: HLEN61 Bit Mask */
#define JPEG_HUFFENC_AC_0_30_HLEN61_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 30: HLEN61 Bit Offset */
#define JPEG_HUFFENC_AC_0_30_HLEN61(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 30: HLEN61 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_31 Register definition ===== */
#define JPEG_HUFFENC_AC_0_31_HCODE62_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 31: HCODE62 Bit Mask */
#define JPEG_HUFFENC_AC_0_31_HCODE62_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 31: HCODE62 Bit Offset */
#define JPEG_HUFFENC_AC_0_31_HCODE62(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 31: HCODE62 Bit Value */
#define JPEG_HUFFENC_AC_0_31_HLEN62_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 31: HLEN62 Bit Mask */
#define JPEG_HUFFENC_AC_0_31_HLEN62_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 31: HLEN62 Bit Offset */
#define JPEG_HUFFENC_AC_0_31_HLEN62(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 31: HLEN62 Bit Value */
#define JPEG_HUFFENC_AC_0_31_HCODE63_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 31: HCODE63 Bit Mask */
#define JPEG_HUFFENC_AC_0_31_HCODE63_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 31: HCODE63 Bit Offset */
#define JPEG_HUFFENC_AC_0_31_HCODE63(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 31: HCODE63 Bit Value */
#define JPEG_HUFFENC_AC_0_31_HLEN63_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 31: HLEN63 Bit Mask */
#define JPEG_HUFFENC_AC_0_31_HLEN63_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 31: HLEN63 Bit Offset */
#define JPEG_HUFFENC_AC_0_31_HLEN63(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 31: HLEN63 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_32 Register definition ===== */
#define JPEG_HUFFENC_AC_0_32_HCODE64_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 32: HCODE64 Bit Mask */
#define JPEG_HUFFENC_AC_0_32_HCODE64_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 32: HCODE64 Bit Offset */
#define JPEG_HUFFENC_AC_0_32_HCODE64(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 32: HCODE64 Bit Value */
#define JPEG_HUFFENC_AC_0_32_HLEN64_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 32: HLEN64 Bit Mask */
#define JPEG_HUFFENC_AC_0_32_HLEN64_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 32: HLEN64 Bit Offset */
#define JPEG_HUFFENC_AC_0_32_HLEN64(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 32: HLEN64 Bit Value */
#define JPEG_HUFFENC_AC_0_32_HCODE65_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 32: HCODE65 Bit Mask */
#define JPEG_HUFFENC_AC_0_32_HCODE65_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 32: HCODE65 Bit Offset */
#define JPEG_HUFFENC_AC_0_32_HCODE65(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 32: HCODE65 Bit Value */
#define JPEG_HUFFENC_AC_0_32_HLEN65_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 32: HLEN65 Bit Mask */
#define JPEG_HUFFENC_AC_0_32_HLEN65_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 32: HLEN65 Bit Offset */
#define JPEG_HUFFENC_AC_0_32_HLEN65(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 32: HLEN65 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_33 Register definition ===== */
#define JPEG_HUFFENC_AC_0_33_HCODE66_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 33: HCODE66 Bit Mask */
#define JPEG_HUFFENC_AC_0_33_HCODE66_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 33: HCODE66 Bit Offset */
#define JPEG_HUFFENC_AC_0_33_HCODE66(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 33: HCODE66 Bit Value */
#define JPEG_HUFFENC_AC_0_33_HLEN66_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 33: HLEN66 Bit Mask */
#define JPEG_HUFFENC_AC_0_33_HLEN66_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 33: HLEN66 Bit Offset */
#define JPEG_HUFFENC_AC_0_33_HLEN66(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 33: HLEN66 Bit Value */
#define JPEG_HUFFENC_AC_0_33_HCODE67_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 33: HCODE67 Bit Mask */
#define JPEG_HUFFENC_AC_0_33_HCODE67_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 33: HCODE67 Bit Offset */
#define JPEG_HUFFENC_AC_0_33_HCODE67(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 33: HCODE67 Bit Value */
#define JPEG_HUFFENC_AC_0_33_HLEN67_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 33: HLEN67 Bit Mask */
#define JPEG_HUFFENC_AC_0_33_HLEN67_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 33: HLEN67 Bit Offset */
#define JPEG_HUFFENC_AC_0_33_HLEN67(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 33: HLEN67 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_34 Register definition ===== */
#define JPEG_HUFFENC_AC_0_34_HCODE68_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 34: HCODE68 Bit Mask */
#define JPEG_HUFFENC_AC_0_34_HCODE68_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 34: HCODE68 Bit Offset */
#define JPEG_HUFFENC_AC_0_34_HCODE68(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 34: HCODE68 Bit Value */
#define JPEG_HUFFENC_AC_0_34_HLEN68_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 34: HLEN68 Bit Mask */
#define JPEG_HUFFENC_AC_0_34_HLEN68_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 34: HLEN68 Bit Offset */
#define JPEG_HUFFENC_AC_0_34_HLEN68(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 34: HLEN68 Bit Value */
#define JPEG_HUFFENC_AC_0_34_HCODE69_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 34: HCODE69 Bit Mask */
#define JPEG_HUFFENC_AC_0_34_HCODE69_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 34: HCODE69 Bit Offset */
#define JPEG_HUFFENC_AC_0_34_HCODE69(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 34: HCODE69 Bit Value */
#define JPEG_HUFFENC_AC_0_34_HLEN69_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 34: HLEN69 Bit Mask */
#define JPEG_HUFFENC_AC_0_34_HLEN69_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 34: HLEN69 Bit Offset */
#define JPEG_HUFFENC_AC_0_34_HLEN69(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 34: HLEN69 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_35 Register definition ===== */
#define JPEG_HUFFENC_AC_0_35_HCODE70_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 35: HCODE70 Bit Mask */
#define JPEG_HUFFENC_AC_0_35_HCODE70_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 35: HCODE70 Bit Offset */
#define JPEG_HUFFENC_AC_0_35_HCODE70(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 35: HCODE70 Bit Value */
#define JPEG_HUFFENC_AC_0_35_HLEN70_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 35: HLEN70 Bit Mask */
#define JPEG_HUFFENC_AC_0_35_HLEN70_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 35: HLEN70 Bit Offset */
#define JPEG_HUFFENC_AC_0_35_HLEN70(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 35: HLEN70 Bit Value */
#define JPEG_HUFFENC_AC_0_35_HCODE71_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 35: HCODE71 Bit Mask */
#define JPEG_HUFFENC_AC_0_35_HCODE71_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 35: HCODE71 Bit Offset */
#define JPEG_HUFFENC_AC_0_35_HCODE71(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 35: HCODE71 Bit Value */
#define JPEG_HUFFENC_AC_0_35_HLEN71_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 35: HLEN71 Bit Mask */
#define JPEG_HUFFENC_AC_0_35_HLEN71_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 35: HLEN71 Bit Offset */
#define JPEG_HUFFENC_AC_0_35_HLEN71(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 35: HLEN71 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_36 Register definition ===== */
#define JPEG_HUFFENC_AC_0_36_HCODE72_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 36: HCODE72 Bit Mask */
#define JPEG_HUFFENC_AC_0_36_HCODE72_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 36: HCODE72 Bit Offset */
#define JPEG_HUFFENC_AC_0_36_HCODE72(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 36: HCODE72 Bit Value */
#define JPEG_HUFFENC_AC_0_36_HLEN72_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 36: HLEN72 Bit Mask */
#define JPEG_HUFFENC_AC_0_36_HLEN72_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 36: HLEN72 Bit Offset */
#define JPEG_HUFFENC_AC_0_36_HLEN72(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 36: HLEN72 Bit Value */
#define JPEG_HUFFENC_AC_0_36_HCODE73_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 36: HCODE73 Bit Mask */
#define JPEG_HUFFENC_AC_0_36_HCODE73_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 36: HCODE73 Bit Offset */
#define JPEG_HUFFENC_AC_0_36_HCODE73(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 36: HCODE73 Bit Value */
#define JPEG_HUFFENC_AC_0_36_HLEN73_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 36: HLEN73 Bit Mask */
#define JPEG_HUFFENC_AC_0_36_HLEN73_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 36: HLEN73 Bit Offset */
#define JPEG_HUFFENC_AC_0_36_HLEN73(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 36: HLEN73 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_37 Register definition ===== */
#define JPEG_HUFFENC_AC_0_37_HCODE74_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 37: HCODE74 Bit Mask */
#define JPEG_HUFFENC_AC_0_37_HCODE74_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 37: HCODE74 Bit Offset */
#define JPEG_HUFFENC_AC_0_37_HCODE74(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 37: HCODE74 Bit Value */
#define JPEG_HUFFENC_AC_0_37_HLEN74_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 37: HLEN74 Bit Mask */
#define JPEG_HUFFENC_AC_0_37_HLEN74_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 37: HLEN74 Bit Offset */
#define JPEG_HUFFENC_AC_0_37_HLEN74(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 37: HLEN74 Bit Value */
#define JPEG_HUFFENC_AC_0_37_HCODE75_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 37: HCODE75 Bit Mask */
#define JPEG_HUFFENC_AC_0_37_HCODE75_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 37: HCODE75 Bit Offset */
#define JPEG_HUFFENC_AC_0_37_HCODE75(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 37: HCODE75 Bit Value */
#define JPEG_HUFFENC_AC_0_37_HLEN75_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 37: HLEN75 Bit Mask */
#define JPEG_HUFFENC_AC_0_37_HLEN75_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 37: HLEN75 Bit Offset */
#define JPEG_HUFFENC_AC_0_37_HLEN75(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 37: HLEN75 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_38 Register definition ===== */
#define JPEG_HUFFENC_AC_0_38_HCODE76_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 38: HCODE76 Bit Mask */
#define JPEG_HUFFENC_AC_0_38_HCODE76_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 38: HCODE76 Bit Offset */
#define JPEG_HUFFENC_AC_0_38_HCODE76(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 38: HCODE76 Bit Value */
#define JPEG_HUFFENC_AC_0_38_HLEN76_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 38: HLEN76 Bit Mask */
#define JPEG_HUFFENC_AC_0_38_HLEN76_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 38: HLEN76 Bit Offset */
#define JPEG_HUFFENC_AC_0_38_HLEN76(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 38: HLEN76 Bit Value */
#define JPEG_HUFFENC_AC_0_38_HCODE77_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 38: HCODE77 Bit Mask */
#define JPEG_HUFFENC_AC_0_38_HCODE77_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 38: HCODE77 Bit Offset */
#define JPEG_HUFFENC_AC_0_38_HCODE77(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 38: HCODE77 Bit Value */
#define JPEG_HUFFENC_AC_0_38_HLEN77_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 38: HLEN77 Bit Mask */
#define JPEG_HUFFENC_AC_0_38_HLEN77_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 38: HLEN77 Bit Offset */
#define JPEG_HUFFENC_AC_0_38_HLEN77(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 38: HLEN77 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_39 Register definition ===== */
#define JPEG_HUFFENC_AC_0_39_HCODE78_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 39: HCODE78 Bit Mask */
#define JPEG_HUFFENC_AC_0_39_HCODE78_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 39: HCODE78 Bit Offset */
#define JPEG_HUFFENC_AC_0_39_HCODE78(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 39: HCODE78 Bit Value */
#define JPEG_HUFFENC_AC_0_39_HLEN78_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 39: HLEN78 Bit Mask */
#define JPEG_HUFFENC_AC_0_39_HLEN78_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 39: HLEN78 Bit Offset */
#define JPEG_HUFFENC_AC_0_39_HLEN78(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 39: HLEN78 Bit Value */
#define JPEG_HUFFENC_AC_0_39_HCODE79_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 39: HCODE79 Bit Mask */
#define JPEG_HUFFENC_AC_0_39_HCODE79_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 39: HCODE79 Bit Offset */
#define JPEG_HUFFENC_AC_0_39_HCODE79(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 39: HCODE79 Bit Value */
#define JPEG_HUFFENC_AC_0_39_HLEN79_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 39: HLEN79 Bit Mask */
#define JPEG_HUFFENC_AC_0_39_HLEN79_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 39: HLEN79 Bit Offset */
#define JPEG_HUFFENC_AC_0_39_HLEN79(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 39: HLEN79 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_40 Register definition ===== */
#define JPEG_HUFFENC_AC_0_40_HCODE80_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 40: HCODE80 Bit Mask */
#define JPEG_HUFFENC_AC_0_40_HCODE80_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 40: HCODE80 Bit Offset */
#define JPEG_HUFFENC_AC_0_40_HCODE80(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 40: HCODE80 Bit Value */
#define JPEG_HUFFENC_AC_0_40_HLEN80_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 40: HLEN80 Bit Mask */
#define JPEG_HUFFENC_AC_0_40_HLEN80_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 40: HLEN80 Bit Offset */
#define JPEG_HUFFENC_AC_0_40_HLEN80(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 40: HLEN80 Bit Value */
#define JPEG_HUFFENC_AC_0_40_HCODE81_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 40: HCODE81 Bit Mask */
#define JPEG_HUFFENC_AC_0_40_HCODE81_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 40: HCODE81 Bit Offset */
#define JPEG_HUFFENC_AC_0_40_HCODE81(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 40: HCODE81 Bit Value */
#define JPEG_HUFFENC_AC_0_40_HLEN81_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 40: HLEN81 Bit Mask */
#define JPEG_HUFFENC_AC_0_40_HLEN81_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 40: HLEN81 Bit Offset */
#define JPEG_HUFFENC_AC_0_40_HLEN81(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 40: HLEN81 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_41 Register definition ===== */
#define JPEG_HUFFENC_AC_0_41_HCODE82_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 41: HCODE82 Bit Mask */
#define JPEG_HUFFENC_AC_0_41_HCODE82_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 41: HCODE82 Bit Offset */
#define JPEG_HUFFENC_AC_0_41_HCODE82(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 41: HCODE82 Bit Value */
#define JPEG_HUFFENC_AC_0_41_HLEN82_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 41: HLEN82 Bit Mask */
#define JPEG_HUFFENC_AC_0_41_HLEN82_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 41: HLEN82 Bit Offset */
#define JPEG_HUFFENC_AC_0_41_HLEN82(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 41: HLEN82 Bit Value */
#define JPEG_HUFFENC_AC_0_41_HCODE83_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 41: HCODE83 Bit Mask */
#define JPEG_HUFFENC_AC_0_41_HCODE83_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 41: HCODE83 Bit Offset */
#define JPEG_HUFFENC_AC_0_41_HCODE83(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 41: HCODE83 Bit Value */
#define JPEG_HUFFENC_AC_0_41_HLEN83_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 41: HLEN83 Bit Mask */
#define JPEG_HUFFENC_AC_0_41_HLEN83_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 41: HLEN83 Bit Offset */
#define JPEG_HUFFENC_AC_0_41_HLEN83(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 41: HLEN83 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_42 Register definition ===== */
#define JPEG_HUFFENC_AC_0_42_HCODE84_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 42: HCODE84 Bit Mask */
#define JPEG_HUFFENC_AC_0_42_HCODE84_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 42: HCODE84 Bit Offset */
#define JPEG_HUFFENC_AC_0_42_HCODE84(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 42: HCODE84 Bit Value */
#define JPEG_HUFFENC_AC_0_42_HLEN84_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 42: HLEN84 Bit Mask */
#define JPEG_HUFFENC_AC_0_42_HLEN84_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 42: HLEN84 Bit Offset */
#define JPEG_HUFFENC_AC_0_42_HLEN84(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 42: HLEN84 Bit Value */
#define JPEG_HUFFENC_AC_0_42_HCODE85_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 42: HCODE85 Bit Mask */
#define JPEG_HUFFENC_AC_0_42_HCODE85_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 42: HCODE85 Bit Offset */
#define JPEG_HUFFENC_AC_0_42_HCODE85(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 42: HCODE85 Bit Value */
#define JPEG_HUFFENC_AC_0_42_HLEN85_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 42: HLEN85 Bit Mask */
#define JPEG_HUFFENC_AC_0_42_HLEN85_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 42: HLEN85 Bit Offset */
#define JPEG_HUFFENC_AC_0_42_HLEN85(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 42: HLEN85 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_43 Register definition ===== */
#define JPEG_HUFFENC_AC_0_43_HCODE86_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 43: HCODE86 Bit Mask */
#define JPEG_HUFFENC_AC_0_43_HCODE86_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 43: HCODE86 Bit Offset */
#define JPEG_HUFFENC_AC_0_43_HCODE86(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 43: HCODE86 Bit Value */
#define JPEG_HUFFENC_AC_0_43_HLEN86_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 43: HLEN86 Bit Mask */
#define JPEG_HUFFENC_AC_0_43_HLEN86_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 43: HLEN86 Bit Offset */
#define JPEG_HUFFENC_AC_0_43_HLEN86(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 43: HLEN86 Bit Value */
#define JPEG_HUFFENC_AC_0_43_HCODE87_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 43: HCODE87 Bit Mask */
#define JPEG_HUFFENC_AC_0_43_HCODE87_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 43: HCODE87 Bit Offset */
#define JPEG_HUFFENC_AC_0_43_HCODE87(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 43: HCODE87 Bit Value */
#define JPEG_HUFFENC_AC_0_43_HLEN87_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 43: HLEN87 Bit Mask */
#define JPEG_HUFFENC_AC_0_43_HLEN87_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 43: HLEN87 Bit Offset */
#define JPEG_HUFFENC_AC_0_43_HLEN87(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 43: HLEN87 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_44 Register definition ===== */
#define JPEG_HUFFENC_AC_0_44_HCODE88_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 44: HCODE88 Bit Mask */
#define JPEG_HUFFENC_AC_0_44_HCODE88_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 44: HCODE88 Bit Offset */
#define JPEG_HUFFENC_AC_0_44_HCODE88(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 44: HCODE88 Bit Value */
#define JPEG_HUFFENC_AC_0_44_HLEN88_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 44: HLEN88 Bit Mask */
#define JPEG_HUFFENC_AC_0_44_HLEN88_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 44: HLEN88 Bit Offset */
#define JPEG_HUFFENC_AC_0_44_HLEN88(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 44: HLEN88 Bit Value */
#define JPEG_HUFFENC_AC_0_44_HCODE89_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 44: HCODE89 Bit Mask */
#define JPEG_HUFFENC_AC_0_44_HCODE89_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 44: HCODE89 Bit Offset */
#define JPEG_HUFFENC_AC_0_44_HCODE89(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 44: HCODE89 Bit Value */
#define JPEG_HUFFENC_AC_0_44_HLEN89_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 44: HLEN89 Bit Mask */
#define JPEG_HUFFENC_AC_0_44_HLEN89_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 44: HLEN89 Bit Offset */
#define JPEG_HUFFENC_AC_0_44_HLEN89(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 44: HLEN89 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_45 Register definition ===== */
#define JPEG_HUFFENC_AC_0_45_HCODE90_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 45: HCODE90 Bit Mask */
#define JPEG_HUFFENC_AC_0_45_HCODE90_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 45: HCODE90 Bit Offset */
#define JPEG_HUFFENC_AC_0_45_HCODE90(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 45: HCODE90 Bit Value */
#define JPEG_HUFFENC_AC_0_45_HLEN90_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 45: HLEN90 Bit Mask */
#define JPEG_HUFFENC_AC_0_45_HLEN90_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 45: HLEN90 Bit Offset */
#define JPEG_HUFFENC_AC_0_45_HLEN90(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 45: HLEN90 Bit Value */
#define JPEG_HUFFENC_AC_0_45_HCODE91_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 45: HCODE91 Bit Mask */
#define JPEG_HUFFENC_AC_0_45_HCODE91_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 45: HCODE91 Bit Offset */
#define JPEG_HUFFENC_AC_0_45_HCODE91(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 45: HCODE91 Bit Value */
#define JPEG_HUFFENC_AC_0_45_HLEN91_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 45: HLEN91 Bit Mask */
#define JPEG_HUFFENC_AC_0_45_HLEN91_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 45: HLEN91 Bit Offset */
#define JPEG_HUFFENC_AC_0_45_HLEN91(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 45: HLEN91 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_46 Register definition ===== */
#define JPEG_HUFFENC_AC_0_46_HCODE92_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 46: HCODE92 Bit Mask */
#define JPEG_HUFFENC_AC_0_46_HCODE92_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 46: HCODE92 Bit Offset */
#define JPEG_HUFFENC_AC_0_46_HCODE92(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 46: HCODE92 Bit Value */
#define JPEG_HUFFENC_AC_0_46_HLEN92_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 46: HLEN92 Bit Mask */
#define JPEG_HUFFENC_AC_0_46_HLEN92_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 46: HLEN92 Bit Offset */
#define JPEG_HUFFENC_AC_0_46_HLEN92(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 46: HLEN92 Bit Value */
#define JPEG_HUFFENC_AC_0_46_HCODE93_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 46: HCODE93 Bit Mask */
#define JPEG_HUFFENC_AC_0_46_HCODE93_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 46: HCODE93 Bit Offset */
#define JPEG_HUFFENC_AC_0_46_HCODE93(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 46: HCODE93 Bit Value */
#define JPEG_HUFFENC_AC_0_46_HLEN93_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 46: HLEN93 Bit Mask */
#define JPEG_HUFFENC_AC_0_46_HLEN93_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 46: HLEN93 Bit Offset */
#define JPEG_HUFFENC_AC_0_46_HLEN93(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 46: HLEN93 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_47 Register definition ===== */
#define JPEG_HUFFENC_AC_0_47_HCODE94_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 47: HCODE94 Bit Mask */
#define JPEG_HUFFENC_AC_0_47_HCODE94_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 47: HCODE94 Bit Offset */
#define JPEG_HUFFENC_AC_0_47_HCODE94(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 47: HCODE94 Bit Value */
#define JPEG_HUFFENC_AC_0_47_HLEN94_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 47: HLEN94 Bit Mask */
#define JPEG_HUFFENC_AC_0_47_HLEN94_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 47: HLEN94 Bit Offset */
#define JPEG_HUFFENC_AC_0_47_HLEN94(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 47: HLEN94 Bit Value */
#define JPEG_HUFFENC_AC_0_47_HCODE95_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 47: HCODE95 Bit Mask */
#define JPEG_HUFFENC_AC_0_47_HCODE95_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 47: HCODE95 Bit Offset */
#define JPEG_HUFFENC_AC_0_47_HCODE95(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 47: HCODE95 Bit Value */
#define JPEG_HUFFENC_AC_0_47_HLEN95_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 47: HLEN95 Bit Mask */
#define JPEG_HUFFENC_AC_0_47_HLEN95_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 47: HLEN95 Bit Offset */
#define JPEG_HUFFENC_AC_0_47_HLEN95(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 47: HLEN95 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_48 Register definition ===== */
#define JPEG_HUFFENC_AC_0_48_HCODE96_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 48: HCODE96 Bit Mask */
#define JPEG_HUFFENC_AC_0_48_HCODE96_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 48: HCODE96 Bit Offset */
#define JPEG_HUFFENC_AC_0_48_HCODE96(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 48: HCODE96 Bit Value */
#define JPEG_HUFFENC_AC_0_48_HLEN96_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 48: HLEN96 Bit Mask */
#define JPEG_HUFFENC_AC_0_48_HLEN96_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 48: HLEN96 Bit Offset */
#define JPEG_HUFFENC_AC_0_48_HLEN96(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 48: HLEN96 Bit Value */
#define JPEG_HUFFENC_AC_0_48_HCODE97_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 48: HCODE97 Bit Mask */
#define JPEG_HUFFENC_AC_0_48_HCODE97_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 48: HCODE97 Bit Offset */
#define JPEG_HUFFENC_AC_0_48_HCODE97(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 48: HCODE97 Bit Value */
#define JPEG_HUFFENC_AC_0_48_HLEN97_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 48: HLEN97 Bit Mask */
#define JPEG_HUFFENC_AC_0_48_HLEN97_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 48: HLEN97 Bit Offset */
#define JPEG_HUFFENC_AC_0_48_HLEN97(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 48: HLEN97 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_49 Register definition ===== */
#define JPEG_HUFFENC_AC_0_49_HCODE98_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 49: HCODE98 Bit Mask */
#define JPEG_HUFFENC_AC_0_49_HCODE98_OFS                  0U                                          /*!< JPEG HUFFENC AC 0 49: HCODE98 Bit Offset */
#define JPEG_HUFFENC_AC_0_49_HCODE98(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 49: HCODE98 Bit Value */
#define JPEG_HUFFENC_AC_0_49_HLEN98_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 49: HLEN98 Bit Mask */
#define JPEG_HUFFENC_AC_0_49_HLEN98_OFS                   8U                                          /*!< JPEG HUFFENC AC 0 49: HLEN98 Bit Offset */
#define JPEG_HUFFENC_AC_0_49_HLEN98(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 49: HLEN98 Bit Value */
#define JPEG_HUFFENC_AC_0_49_HCODE99_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 49: HCODE99 Bit Mask */
#define JPEG_HUFFENC_AC_0_49_HCODE99_OFS                  16U                                          /*!< JPEG HUFFENC AC 0 49: HCODE99 Bit Offset */
#define JPEG_HUFFENC_AC_0_49_HCODE99(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 49: HCODE99 Bit Value */
#define JPEG_HUFFENC_AC_0_49_HLEN99_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 49: HLEN99 Bit Mask */
#define JPEG_HUFFENC_AC_0_49_HLEN99_OFS                   24U                                          /*!< JPEG HUFFENC AC 0 49: HLEN99 Bit Offset */
#define JPEG_HUFFENC_AC_0_49_HLEN99(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 49: HLEN99 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_50 Register definition ===== */
#define JPEG_HUFFENC_AC_0_50_HCODE100_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 50: HCODE100 Bit Mask */
#define JPEG_HUFFENC_AC_0_50_HCODE100_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 50: HCODE100 Bit Offset */
#define JPEG_HUFFENC_AC_0_50_HCODE100(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 50: HCODE100 Bit Value */
#define JPEG_HUFFENC_AC_0_50_HLEN100_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 50: HLEN100 Bit Mask */
#define JPEG_HUFFENC_AC_0_50_HLEN100_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 50: HLEN100 Bit Offset */
#define JPEG_HUFFENC_AC_0_50_HLEN100(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 50: HLEN100 Bit Value */
#define JPEG_HUFFENC_AC_0_50_HCODE101_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 50: HCODE101 Bit Mask */
#define JPEG_HUFFENC_AC_0_50_HCODE101_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 50: HCODE101 Bit Offset */
#define JPEG_HUFFENC_AC_0_50_HCODE101(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 50: HCODE101 Bit Value */
#define JPEG_HUFFENC_AC_0_50_HLEN101_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 50: HLEN101 Bit Mask */
#define JPEG_HUFFENC_AC_0_50_HLEN101_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 50: HLEN101 Bit Offset */
#define JPEG_HUFFENC_AC_0_50_HLEN101(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 50: HLEN101 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_51 Register definition ===== */
#define JPEG_HUFFENC_AC_0_51_HCODE102_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 51: HCODE102 Bit Mask */
#define JPEG_HUFFENC_AC_0_51_HCODE102_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 51: HCODE102 Bit Offset */
#define JPEG_HUFFENC_AC_0_51_HCODE102(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 51: HCODE102 Bit Value */
#define JPEG_HUFFENC_AC_0_51_HLEN102_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 51: HLEN102 Bit Mask */
#define JPEG_HUFFENC_AC_0_51_HLEN102_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 51: HLEN102 Bit Offset */
#define JPEG_HUFFENC_AC_0_51_HLEN102(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 51: HLEN102 Bit Value */
#define JPEG_HUFFENC_AC_0_51_HCODE103_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 51: HCODE103 Bit Mask */
#define JPEG_HUFFENC_AC_0_51_HCODE103_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 51: HCODE103 Bit Offset */
#define JPEG_HUFFENC_AC_0_51_HCODE103(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 51: HCODE103 Bit Value */
#define JPEG_HUFFENC_AC_0_51_HLEN103_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 51: HLEN103 Bit Mask */
#define JPEG_HUFFENC_AC_0_51_HLEN103_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 51: HLEN103 Bit Offset */
#define JPEG_HUFFENC_AC_0_51_HLEN103(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 51: HLEN103 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_52 Register definition ===== */
#define JPEG_HUFFENC_AC_0_52_HCODE104_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 52: HCODE104 Bit Mask */
#define JPEG_HUFFENC_AC_0_52_HCODE104_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 52: HCODE104 Bit Offset */
#define JPEG_HUFFENC_AC_0_52_HCODE104(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 52: HCODE104 Bit Value */
#define JPEG_HUFFENC_AC_0_52_HLEN104_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 52: HLEN104 Bit Mask */
#define JPEG_HUFFENC_AC_0_52_HLEN104_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 52: HLEN104 Bit Offset */
#define JPEG_HUFFENC_AC_0_52_HLEN104(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 52: HLEN104 Bit Value */
#define JPEG_HUFFENC_AC_0_52_HCODE105_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 52: HCODE105 Bit Mask */
#define JPEG_HUFFENC_AC_0_52_HCODE105_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 52: HCODE105 Bit Offset */
#define JPEG_HUFFENC_AC_0_52_HCODE105(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 52: HCODE105 Bit Value */
#define JPEG_HUFFENC_AC_0_52_HLEN105_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 52: HLEN105 Bit Mask */
#define JPEG_HUFFENC_AC_0_52_HLEN105_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 52: HLEN105 Bit Offset */
#define JPEG_HUFFENC_AC_0_52_HLEN105(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 52: HLEN105 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_53 Register definition ===== */
#define JPEG_HUFFENC_AC_0_53_HCODE106_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 53: HCODE106 Bit Mask */
#define JPEG_HUFFENC_AC_0_53_HCODE106_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 53: HCODE106 Bit Offset */
#define JPEG_HUFFENC_AC_0_53_HCODE106(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 53: HCODE106 Bit Value */
#define JPEG_HUFFENC_AC_0_53_HLEN106_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 53: HLEN106 Bit Mask */
#define JPEG_HUFFENC_AC_0_53_HLEN106_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 53: HLEN106 Bit Offset */
#define JPEG_HUFFENC_AC_0_53_HLEN106(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 53: HLEN106 Bit Value */
#define JPEG_HUFFENC_AC_0_53_HCODE107_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 53: HCODE107 Bit Mask */
#define JPEG_HUFFENC_AC_0_53_HCODE107_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 53: HCODE107 Bit Offset */
#define JPEG_HUFFENC_AC_0_53_HCODE107(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 53: HCODE107 Bit Value */
#define JPEG_HUFFENC_AC_0_53_HLEN107_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 53: HLEN107 Bit Mask */
#define JPEG_HUFFENC_AC_0_53_HLEN107_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 53: HLEN107 Bit Offset */
#define JPEG_HUFFENC_AC_0_53_HLEN107(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 53: HLEN107 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_54 Register definition ===== */
#define JPEG_HUFFENC_AC_0_54_HCODE108_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 54: HCODE108 Bit Mask */
#define JPEG_HUFFENC_AC_0_54_HCODE108_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 54: HCODE108 Bit Offset */
#define JPEG_HUFFENC_AC_0_54_HCODE108(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 54: HCODE108 Bit Value */
#define JPEG_HUFFENC_AC_0_54_HLEN108_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 54: HLEN108 Bit Mask */
#define JPEG_HUFFENC_AC_0_54_HLEN108_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 54: HLEN108 Bit Offset */
#define JPEG_HUFFENC_AC_0_54_HLEN108(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 54: HLEN108 Bit Value */
#define JPEG_HUFFENC_AC_0_54_HCODE109_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 54: HCODE109 Bit Mask */
#define JPEG_HUFFENC_AC_0_54_HCODE109_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 54: HCODE109 Bit Offset */
#define JPEG_HUFFENC_AC_0_54_HCODE109(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 54: HCODE109 Bit Value */
#define JPEG_HUFFENC_AC_0_54_HLEN109_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 54: HLEN109 Bit Mask */
#define JPEG_HUFFENC_AC_0_54_HLEN109_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 54: HLEN109 Bit Offset */
#define JPEG_HUFFENC_AC_0_54_HLEN109(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 54: HLEN109 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_55 Register definition ===== */
#define JPEG_HUFFENC_AC_0_55_HCODE110_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 55: HCODE110 Bit Mask */
#define JPEG_HUFFENC_AC_0_55_HCODE110_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 55: HCODE110 Bit Offset */
#define JPEG_HUFFENC_AC_0_55_HCODE110(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 55: HCODE110 Bit Value */
#define JPEG_HUFFENC_AC_0_55_HLEN110_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 55: HLEN110 Bit Mask */
#define JPEG_HUFFENC_AC_0_55_HLEN110_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 55: HLEN110 Bit Offset */
#define JPEG_HUFFENC_AC_0_55_HLEN110(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 55: HLEN110 Bit Value */
#define JPEG_HUFFENC_AC_0_55_HCODE111_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 55: HCODE111 Bit Mask */
#define JPEG_HUFFENC_AC_0_55_HCODE111_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 55: HCODE111 Bit Offset */
#define JPEG_HUFFENC_AC_0_55_HCODE111(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 55: HCODE111 Bit Value */
#define JPEG_HUFFENC_AC_0_55_HLEN111_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 55: HLEN111 Bit Mask */
#define JPEG_HUFFENC_AC_0_55_HLEN111_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 55: HLEN111 Bit Offset */
#define JPEG_HUFFENC_AC_0_55_HLEN111(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 55: HLEN111 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_56 Register definition ===== */
#define JPEG_HUFFENC_AC_0_56_HCODE112_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 56: HCODE112 Bit Mask */
#define JPEG_HUFFENC_AC_0_56_HCODE112_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 56: HCODE112 Bit Offset */
#define JPEG_HUFFENC_AC_0_56_HCODE112(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 56: HCODE112 Bit Value */
#define JPEG_HUFFENC_AC_0_56_HLEN112_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 56: HLEN112 Bit Mask */
#define JPEG_HUFFENC_AC_0_56_HLEN112_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 56: HLEN112 Bit Offset */
#define JPEG_HUFFENC_AC_0_56_HLEN112(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 56: HLEN112 Bit Value */
#define JPEG_HUFFENC_AC_0_56_HCODE113_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 56: HCODE113 Bit Mask */
#define JPEG_HUFFENC_AC_0_56_HCODE113_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 56: HCODE113 Bit Offset */
#define JPEG_HUFFENC_AC_0_56_HCODE113(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 56: HCODE113 Bit Value */
#define JPEG_HUFFENC_AC_0_56_HLEN113_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 56: HLEN113 Bit Mask */
#define JPEG_HUFFENC_AC_0_56_HLEN113_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 56: HLEN113 Bit Offset */
#define JPEG_HUFFENC_AC_0_56_HLEN113(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 56: HLEN113 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_57 Register definition ===== */
#define JPEG_HUFFENC_AC_0_57_HCODE114_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 57: HCODE114 Bit Mask */
#define JPEG_HUFFENC_AC_0_57_HCODE114_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 57: HCODE114 Bit Offset */
#define JPEG_HUFFENC_AC_0_57_HCODE114(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 57: HCODE114 Bit Value */
#define JPEG_HUFFENC_AC_0_57_HLEN114_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 57: HLEN114 Bit Mask */
#define JPEG_HUFFENC_AC_0_57_HLEN114_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 57: HLEN114 Bit Offset */
#define JPEG_HUFFENC_AC_0_57_HLEN114(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 57: HLEN114 Bit Value */
#define JPEG_HUFFENC_AC_0_57_HCODE115_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 57: HCODE115 Bit Mask */
#define JPEG_HUFFENC_AC_0_57_HCODE115_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 57: HCODE115 Bit Offset */
#define JPEG_HUFFENC_AC_0_57_HCODE115(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 57: HCODE115 Bit Value */
#define JPEG_HUFFENC_AC_0_57_HLEN115_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 57: HLEN115 Bit Mask */
#define JPEG_HUFFENC_AC_0_57_HLEN115_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 57: HLEN115 Bit Offset */
#define JPEG_HUFFENC_AC_0_57_HLEN115(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 57: HLEN115 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_58 Register definition ===== */
#define JPEG_HUFFENC_AC_0_58_HCODE116_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 58: HCODE116 Bit Mask */
#define JPEG_HUFFENC_AC_0_58_HCODE116_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 58: HCODE116 Bit Offset */
#define JPEG_HUFFENC_AC_0_58_HCODE116(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 58: HCODE116 Bit Value */
#define JPEG_HUFFENC_AC_0_58_HLEN116_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 58: HLEN116 Bit Mask */
#define JPEG_HUFFENC_AC_0_58_HLEN116_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 58: HLEN116 Bit Offset */
#define JPEG_HUFFENC_AC_0_58_HLEN116(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 58: HLEN116 Bit Value */
#define JPEG_HUFFENC_AC_0_58_HCODE117_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 58: HCODE117 Bit Mask */
#define JPEG_HUFFENC_AC_0_58_HCODE117_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 58: HCODE117 Bit Offset */
#define JPEG_HUFFENC_AC_0_58_HCODE117(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 58: HCODE117 Bit Value */
#define JPEG_HUFFENC_AC_0_58_HLEN117_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 58: HLEN117 Bit Mask */
#define JPEG_HUFFENC_AC_0_58_HLEN117_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 58: HLEN117 Bit Offset */
#define JPEG_HUFFENC_AC_0_58_HLEN117(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 58: HLEN117 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_59 Register definition ===== */
#define JPEG_HUFFENC_AC_0_59_HCODE118_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 59: HCODE118 Bit Mask */
#define JPEG_HUFFENC_AC_0_59_HCODE118_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 59: HCODE118 Bit Offset */
#define JPEG_HUFFENC_AC_0_59_HCODE118(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 59: HCODE118 Bit Value */
#define JPEG_HUFFENC_AC_0_59_HLEN118_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 59: HLEN118 Bit Mask */
#define JPEG_HUFFENC_AC_0_59_HLEN118_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 59: HLEN118 Bit Offset */
#define JPEG_HUFFENC_AC_0_59_HLEN118(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 59: HLEN118 Bit Value */
#define JPEG_HUFFENC_AC_0_59_HCODE119_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 59: HCODE119 Bit Mask */
#define JPEG_HUFFENC_AC_0_59_HCODE119_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 59: HCODE119 Bit Offset */
#define JPEG_HUFFENC_AC_0_59_HCODE119(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 59: HCODE119 Bit Value */
#define JPEG_HUFFENC_AC_0_59_HLEN119_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 59: HLEN119 Bit Mask */
#define JPEG_HUFFENC_AC_0_59_HLEN119_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 59: HLEN119 Bit Offset */
#define JPEG_HUFFENC_AC_0_59_HLEN119(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 59: HLEN119 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_60 Register definition ===== */
#define JPEG_HUFFENC_AC_0_60_HCODE120_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 60: HCODE120 Bit Mask */
#define JPEG_HUFFENC_AC_0_60_HCODE120_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 60: HCODE120 Bit Offset */
#define JPEG_HUFFENC_AC_0_60_HCODE120(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 60: HCODE120 Bit Value */
#define JPEG_HUFFENC_AC_0_60_HLEN120_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 60: HLEN120 Bit Mask */
#define JPEG_HUFFENC_AC_0_60_HLEN120_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 60: HLEN120 Bit Offset */
#define JPEG_HUFFENC_AC_0_60_HLEN120(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 60: HLEN120 Bit Value */
#define JPEG_HUFFENC_AC_0_60_HCODE121_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 60: HCODE121 Bit Mask */
#define JPEG_HUFFENC_AC_0_60_HCODE121_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 60: HCODE121 Bit Offset */
#define JPEG_HUFFENC_AC_0_60_HCODE121(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 60: HCODE121 Bit Value */
#define JPEG_HUFFENC_AC_0_60_HLEN121_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 60: HLEN121 Bit Mask */
#define JPEG_HUFFENC_AC_0_60_HLEN121_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 60: HLEN121 Bit Offset */
#define JPEG_HUFFENC_AC_0_60_HLEN121(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 60: HLEN121 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_61 Register definition ===== */
#define JPEG_HUFFENC_AC_0_61_HCODE122_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 61: HCODE122 Bit Mask */
#define JPEG_HUFFENC_AC_0_61_HCODE122_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 61: HCODE122 Bit Offset */
#define JPEG_HUFFENC_AC_0_61_HCODE122(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 61: HCODE122 Bit Value */
#define JPEG_HUFFENC_AC_0_61_HLEN122_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 61: HLEN122 Bit Mask */
#define JPEG_HUFFENC_AC_0_61_HLEN122_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 61: HLEN122 Bit Offset */
#define JPEG_HUFFENC_AC_0_61_HLEN122(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 61: HLEN122 Bit Value */
#define JPEG_HUFFENC_AC_0_61_HCODE123_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 61: HCODE123 Bit Mask */
#define JPEG_HUFFENC_AC_0_61_HCODE123_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 61: HCODE123 Bit Offset */
#define JPEG_HUFFENC_AC_0_61_HCODE123(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 61: HCODE123 Bit Value */
#define JPEG_HUFFENC_AC_0_61_HLEN123_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 61: HLEN123 Bit Mask */
#define JPEG_HUFFENC_AC_0_61_HLEN123_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 61: HLEN123 Bit Offset */
#define JPEG_HUFFENC_AC_0_61_HLEN123(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 61: HLEN123 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_62 Register definition ===== */
#define JPEG_HUFFENC_AC_0_62_HCODE124_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 62: HCODE124 Bit Mask */
#define JPEG_HUFFENC_AC_0_62_HCODE124_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 62: HCODE124 Bit Offset */
#define JPEG_HUFFENC_AC_0_62_HCODE124(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 62: HCODE124 Bit Value */
#define JPEG_HUFFENC_AC_0_62_HLEN124_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 62: HLEN124 Bit Mask */
#define JPEG_HUFFENC_AC_0_62_HLEN124_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 62: HLEN124 Bit Offset */
#define JPEG_HUFFENC_AC_0_62_HLEN124(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 62: HLEN124 Bit Value */
#define JPEG_HUFFENC_AC_0_62_HCODE125_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 62: HCODE125 Bit Mask */
#define JPEG_HUFFENC_AC_0_62_HCODE125_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 62: HCODE125 Bit Offset */
#define JPEG_HUFFENC_AC_0_62_HCODE125(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 62: HCODE125 Bit Value */
#define JPEG_HUFFENC_AC_0_62_HLEN125_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 62: HLEN125 Bit Mask */
#define JPEG_HUFFENC_AC_0_62_HLEN125_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 62: HLEN125 Bit Offset */
#define JPEG_HUFFENC_AC_0_62_HLEN125(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 62: HLEN125 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_63 Register definition ===== */
#define JPEG_HUFFENC_AC_0_63_HCODE126_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 63: HCODE126 Bit Mask */
#define JPEG_HUFFENC_AC_0_63_HCODE126_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 63: HCODE126 Bit Offset */
#define JPEG_HUFFENC_AC_0_63_HCODE126(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 63: HCODE126 Bit Value */
#define JPEG_HUFFENC_AC_0_63_HLEN126_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 63: HLEN126 Bit Mask */
#define JPEG_HUFFENC_AC_0_63_HLEN126_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 63: HLEN126 Bit Offset */
#define JPEG_HUFFENC_AC_0_63_HLEN126(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 63: HLEN126 Bit Value */
#define JPEG_HUFFENC_AC_0_63_HCODE127_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 63: HCODE127 Bit Mask */
#define JPEG_HUFFENC_AC_0_63_HCODE127_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 63: HCODE127 Bit Offset */
#define JPEG_HUFFENC_AC_0_63_HCODE127(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 63: HCODE127 Bit Value */
#define JPEG_HUFFENC_AC_0_63_HLEN127_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 63: HLEN127 Bit Mask */
#define JPEG_HUFFENC_AC_0_63_HLEN127_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 63: HLEN127 Bit Offset */
#define JPEG_HUFFENC_AC_0_63_HLEN127(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 63: HLEN127 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_64 Register definition ===== */
#define JPEG_HUFFENC_AC_0_64_HCODE128_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 64: HCODE128 Bit Mask */
#define JPEG_HUFFENC_AC_0_64_HCODE128_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 64: HCODE128 Bit Offset */
#define JPEG_HUFFENC_AC_0_64_HCODE128(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 64: HCODE128 Bit Value */
#define JPEG_HUFFENC_AC_0_64_HLEN128_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 64: HLEN128 Bit Mask */
#define JPEG_HUFFENC_AC_0_64_HLEN128_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 64: HLEN128 Bit Offset */
#define JPEG_HUFFENC_AC_0_64_HLEN128(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 64: HLEN128 Bit Value */
#define JPEG_HUFFENC_AC_0_64_HCODE129_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 64: HCODE129 Bit Mask */
#define JPEG_HUFFENC_AC_0_64_HCODE129_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 64: HCODE129 Bit Offset */
#define JPEG_HUFFENC_AC_0_64_HCODE129(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 64: HCODE129 Bit Value */
#define JPEG_HUFFENC_AC_0_64_HLEN129_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 64: HLEN129 Bit Mask */
#define JPEG_HUFFENC_AC_0_64_HLEN129_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 64: HLEN129 Bit Offset */
#define JPEG_HUFFENC_AC_0_64_HLEN129(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 64: HLEN129 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_65 Register definition ===== */
#define JPEG_HUFFENC_AC_0_65_HCODE130_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 65: HCODE130 Bit Mask */
#define JPEG_HUFFENC_AC_0_65_HCODE130_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 65: HCODE130 Bit Offset */
#define JPEG_HUFFENC_AC_0_65_HCODE130(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 65: HCODE130 Bit Value */
#define JPEG_HUFFENC_AC_0_65_HLEN130_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 65: HLEN130 Bit Mask */
#define JPEG_HUFFENC_AC_0_65_HLEN130_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 65: HLEN130 Bit Offset */
#define JPEG_HUFFENC_AC_0_65_HLEN130(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 65: HLEN130 Bit Value */
#define JPEG_HUFFENC_AC_0_65_HCODE131_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 65: HCODE131 Bit Mask */
#define JPEG_HUFFENC_AC_0_65_HCODE131_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 65: HCODE131 Bit Offset */
#define JPEG_HUFFENC_AC_0_65_HCODE131(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 65: HCODE131 Bit Value */
#define JPEG_HUFFENC_AC_0_65_HLEN131_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 65: HLEN131 Bit Mask */
#define JPEG_HUFFENC_AC_0_65_HLEN131_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 65: HLEN131 Bit Offset */
#define JPEG_HUFFENC_AC_0_65_HLEN131(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 65: HLEN131 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_66 Register definition ===== */
#define JPEG_HUFFENC_AC_0_66_HCODE132_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 66: HCODE132 Bit Mask */
#define JPEG_HUFFENC_AC_0_66_HCODE132_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 66: HCODE132 Bit Offset */
#define JPEG_HUFFENC_AC_0_66_HCODE132(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 66: HCODE132 Bit Value */
#define JPEG_HUFFENC_AC_0_66_HLEN132_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 66: HLEN132 Bit Mask */
#define JPEG_HUFFENC_AC_0_66_HLEN132_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 66: HLEN132 Bit Offset */
#define JPEG_HUFFENC_AC_0_66_HLEN132(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 66: HLEN132 Bit Value */
#define JPEG_HUFFENC_AC_0_66_HCODE133_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 66: HCODE133 Bit Mask */
#define JPEG_HUFFENC_AC_0_66_HCODE133_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 66: HCODE133 Bit Offset */
#define JPEG_HUFFENC_AC_0_66_HCODE133(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 66: HCODE133 Bit Value */
#define JPEG_HUFFENC_AC_0_66_HLEN133_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 66: HLEN133 Bit Mask */
#define JPEG_HUFFENC_AC_0_66_HLEN133_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 66: HLEN133 Bit Offset */
#define JPEG_HUFFENC_AC_0_66_HLEN133(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 66: HLEN133 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_67 Register definition ===== */
#define JPEG_HUFFENC_AC_0_67_HCODE134_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 67: HCODE134 Bit Mask */
#define JPEG_HUFFENC_AC_0_67_HCODE134_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 67: HCODE134 Bit Offset */
#define JPEG_HUFFENC_AC_0_67_HCODE134(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 67: HCODE134 Bit Value */
#define JPEG_HUFFENC_AC_0_67_HLEN134_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 67: HLEN134 Bit Mask */
#define JPEG_HUFFENC_AC_0_67_HLEN134_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 67: HLEN134 Bit Offset */
#define JPEG_HUFFENC_AC_0_67_HLEN134(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 67: HLEN134 Bit Value */
#define JPEG_HUFFENC_AC_0_67_HCODE135_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 67: HCODE135 Bit Mask */
#define JPEG_HUFFENC_AC_0_67_HCODE135_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 67: HCODE135 Bit Offset */
#define JPEG_HUFFENC_AC_0_67_HCODE135(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 67: HCODE135 Bit Value */
#define JPEG_HUFFENC_AC_0_67_HLEN135_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 67: HLEN135 Bit Mask */
#define JPEG_HUFFENC_AC_0_67_HLEN135_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 67: HLEN135 Bit Offset */
#define JPEG_HUFFENC_AC_0_67_HLEN135(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 67: HLEN135 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_68 Register definition ===== */
#define JPEG_HUFFENC_AC_0_68_HCODE136_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 68: HCODE136 Bit Mask */
#define JPEG_HUFFENC_AC_0_68_HCODE136_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 68: HCODE136 Bit Offset */
#define JPEG_HUFFENC_AC_0_68_HCODE136(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 68: HCODE136 Bit Value */
#define JPEG_HUFFENC_AC_0_68_HLEN136_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 68: HLEN136 Bit Mask */
#define JPEG_HUFFENC_AC_0_68_HLEN136_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 68: HLEN136 Bit Offset */
#define JPEG_HUFFENC_AC_0_68_HLEN136(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 68: HLEN136 Bit Value */
#define JPEG_HUFFENC_AC_0_68_HCODE137_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 68: HCODE137 Bit Mask */
#define JPEG_HUFFENC_AC_0_68_HCODE137_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 68: HCODE137 Bit Offset */
#define JPEG_HUFFENC_AC_0_68_HCODE137(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 68: HCODE137 Bit Value */
#define JPEG_HUFFENC_AC_0_68_HLEN137_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 68: HLEN137 Bit Mask */
#define JPEG_HUFFENC_AC_0_68_HLEN137_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 68: HLEN137 Bit Offset */
#define JPEG_HUFFENC_AC_0_68_HLEN137(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 68: HLEN137 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_69 Register definition ===== */
#define JPEG_HUFFENC_AC_0_69_HCODE138_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 69: HCODE138 Bit Mask */
#define JPEG_HUFFENC_AC_0_69_HCODE138_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 69: HCODE138 Bit Offset */
#define JPEG_HUFFENC_AC_0_69_HCODE138(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 69: HCODE138 Bit Value */
#define JPEG_HUFFENC_AC_0_69_HLEN138_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 69: HLEN138 Bit Mask */
#define JPEG_HUFFENC_AC_0_69_HLEN138_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 69: HLEN138 Bit Offset */
#define JPEG_HUFFENC_AC_0_69_HLEN138(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 69: HLEN138 Bit Value */
#define JPEG_HUFFENC_AC_0_69_HCODE139_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 69: HCODE139 Bit Mask */
#define JPEG_HUFFENC_AC_0_69_HCODE139_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 69: HCODE139 Bit Offset */
#define JPEG_HUFFENC_AC_0_69_HCODE139(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 69: HCODE139 Bit Value */
#define JPEG_HUFFENC_AC_0_69_HLEN139_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 69: HLEN139 Bit Mask */
#define JPEG_HUFFENC_AC_0_69_HLEN139_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 69: HLEN139 Bit Offset */
#define JPEG_HUFFENC_AC_0_69_HLEN139(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 69: HLEN139 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_70 Register definition ===== */
#define JPEG_HUFFENC_AC_0_70_HCODE140_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 70: HCODE140 Bit Mask */
#define JPEG_HUFFENC_AC_0_70_HCODE140_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 70: HCODE140 Bit Offset */
#define JPEG_HUFFENC_AC_0_70_HCODE140(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 70: HCODE140 Bit Value */
#define JPEG_HUFFENC_AC_0_70_HLEN140_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 70: HLEN140 Bit Mask */
#define JPEG_HUFFENC_AC_0_70_HLEN140_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 70: HLEN140 Bit Offset */
#define JPEG_HUFFENC_AC_0_70_HLEN140(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 70: HLEN140 Bit Value */
#define JPEG_HUFFENC_AC_0_70_HCODE141_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 70: HCODE141 Bit Mask */
#define JPEG_HUFFENC_AC_0_70_HCODE141_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 70: HCODE141 Bit Offset */
#define JPEG_HUFFENC_AC_0_70_HCODE141(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 70: HCODE141 Bit Value */
#define JPEG_HUFFENC_AC_0_70_HLEN141_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 70: HLEN141 Bit Mask */
#define JPEG_HUFFENC_AC_0_70_HLEN141_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 70: HLEN141 Bit Offset */
#define JPEG_HUFFENC_AC_0_70_HLEN141(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 70: HLEN141 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_71 Register definition ===== */
#define JPEG_HUFFENC_AC_0_71_HCODE142_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 71: HCODE142 Bit Mask */
#define JPEG_HUFFENC_AC_0_71_HCODE142_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 71: HCODE142 Bit Offset */
#define JPEG_HUFFENC_AC_0_71_HCODE142(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 71: HCODE142 Bit Value */
#define JPEG_HUFFENC_AC_0_71_HLEN142_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 71: HLEN142 Bit Mask */
#define JPEG_HUFFENC_AC_0_71_HLEN142_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 71: HLEN142 Bit Offset */
#define JPEG_HUFFENC_AC_0_71_HLEN142(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 71: HLEN142 Bit Value */
#define JPEG_HUFFENC_AC_0_71_HCODE143_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 71: HCODE143 Bit Mask */
#define JPEG_HUFFENC_AC_0_71_HCODE143_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 71: HCODE143 Bit Offset */
#define JPEG_HUFFENC_AC_0_71_HCODE143(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 71: HCODE143 Bit Value */
#define JPEG_HUFFENC_AC_0_71_HLEN143_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 71: HLEN143 Bit Mask */
#define JPEG_HUFFENC_AC_0_71_HLEN143_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 71: HLEN143 Bit Offset */
#define JPEG_HUFFENC_AC_0_71_HLEN143(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 71: HLEN143 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_72 Register definition ===== */
#define JPEG_HUFFENC_AC_0_72_HCODE144_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 72: HCODE144 Bit Mask */
#define JPEG_HUFFENC_AC_0_72_HCODE144_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 72: HCODE144 Bit Offset */
#define JPEG_HUFFENC_AC_0_72_HCODE144(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 72: HCODE144 Bit Value */
#define JPEG_HUFFENC_AC_0_72_HLEN144_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 72: HLEN144 Bit Mask */
#define JPEG_HUFFENC_AC_0_72_HLEN144_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 72: HLEN144 Bit Offset */
#define JPEG_HUFFENC_AC_0_72_HLEN144(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 72: HLEN144 Bit Value */
#define JPEG_HUFFENC_AC_0_72_HCODE145_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 72: HCODE145 Bit Mask */
#define JPEG_HUFFENC_AC_0_72_HCODE145_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 72: HCODE145 Bit Offset */
#define JPEG_HUFFENC_AC_0_72_HCODE145(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 72: HCODE145 Bit Value */
#define JPEG_HUFFENC_AC_0_72_HLEN145_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 72: HLEN145 Bit Mask */
#define JPEG_HUFFENC_AC_0_72_HLEN145_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 72: HLEN145 Bit Offset */
#define JPEG_HUFFENC_AC_0_72_HLEN145(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 72: HLEN145 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_73 Register definition ===== */
#define JPEG_HUFFENC_AC_0_73_HCODE146_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 73: HCODE146 Bit Mask */
#define JPEG_HUFFENC_AC_0_73_HCODE146_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 73: HCODE146 Bit Offset */
#define JPEG_HUFFENC_AC_0_73_HCODE146(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 73: HCODE146 Bit Value */
#define JPEG_HUFFENC_AC_0_73_HLEN146_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 73: HLEN146 Bit Mask */
#define JPEG_HUFFENC_AC_0_73_HLEN146_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 73: HLEN146 Bit Offset */
#define JPEG_HUFFENC_AC_0_73_HLEN146(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 73: HLEN146 Bit Value */
#define JPEG_HUFFENC_AC_0_73_HCODE147_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 73: HCODE147 Bit Mask */
#define JPEG_HUFFENC_AC_0_73_HCODE147_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 73: HCODE147 Bit Offset */
#define JPEG_HUFFENC_AC_0_73_HCODE147(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 73: HCODE147 Bit Value */
#define JPEG_HUFFENC_AC_0_73_HLEN147_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 73: HLEN147 Bit Mask */
#define JPEG_HUFFENC_AC_0_73_HLEN147_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 73: HLEN147 Bit Offset */
#define JPEG_HUFFENC_AC_0_73_HLEN147(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 73: HLEN147 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_74 Register definition ===== */
#define JPEG_HUFFENC_AC_0_74_HCODE148_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 74: HCODE148 Bit Mask */
#define JPEG_HUFFENC_AC_0_74_HCODE148_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 74: HCODE148 Bit Offset */
#define JPEG_HUFFENC_AC_0_74_HCODE148(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 74: HCODE148 Bit Value */
#define JPEG_HUFFENC_AC_0_74_HLEN148_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 74: HLEN148 Bit Mask */
#define JPEG_HUFFENC_AC_0_74_HLEN148_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 74: HLEN148 Bit Offset */
#define JPEG_HUFFENC_AC_0_74_HLEN148(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 74: HLEN148 Bit Value */
#define JPEG_HUFFENC_AC_0_74_HCODE149_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 74: HCODE149 Bit Mask */
#define JPEG_HUFFENC_AC_0_74_HCODE149_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 74: HCODE149 Bit Offset */
#define JPEG_HUFFENC_AC_0_74_HCODE149(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 74: HCODE149 Bit Value */
#define JPEG_HUFFENC_AC_0_74_HLEN149_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 74: HLEN149 Bit Mask */
#define JPEG_HUFFENC_AC_0_74_HLEN149_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 74: HLEN149 Bit Offset */
#define JPEG_HUFFENC_AC_0_74_HLEN149(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 74: HLEN149 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_75 Register definition ===== */
#define JPEG_HUFFENC_AC_0_75_HCODE150_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 75: HCODE150 Bit Mask */
#define JPEG_HUFFENC_AC_0_75_HCODE150_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 75: HCODE150 Bit Offset */
#define JPEG_HUFFENC_AC_0_75_HCODE150(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 75: HCODE150 Bit Value */
#define JPEG_HUFFENC_AC_0_75_HLEN150_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 75: HLEN150 Bit Mask */
#define JPEG_HUFFENC_AC_0_75_HLEN150_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 75: HLEN150 Bit Offset */
#define JPEG_HUFFENC_AC_0_75_HLEN150(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 75: HLEN150 Bit Value */
#define JPEG_HUFFENC_AC_0_75_HCODE151_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 75: HCODE151 Bit Mask */
#define JPEG_HUFFENC_AC_0_75_HCODE151_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 75: HCODE151 Bit Offset */
#define JPEG_HUFFENC_AC_0_75_HCODE151(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 75: HCODE151 Bit Value */
#define JPEG_HUFFENC_AC_0_75_HLEN151_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 75: HLEN151 Bit Mask */
#define JPEG_HUFFENC_AC_0_75_HLEN151_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 75: HLEN151 Bit Offset */
#define JPEG_HUFFENC_AC_0_75_HLEN151(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 75: HLEN151 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_76 Register definition ===== */
#define JPEG_HUFFENC_AC_0_76_HCODE152_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 76: HCODE152 Bit Mask */
#define JPEG_HUFFENC_AC_0_76_HCODE152_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 76: HCODE152 Bit Offset */
#define JPEG_HUFFENC_AC_0_76_HCODE152(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 76: HCODE152 Bit Value */
#define JPEG_HUFFENC_AC_0_76_HLEN152_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 76: HLEN152 Bit Mask */
#define JPEG_HUFFENC_AC_0_76_HLEN152_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 76: HLEN152 Bit Offset */
#define JPEG_HUFFENC_AC_0_76_HLEN152(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 76: HLEN152 Bit Value */
#define JPEG_HUFFENC_AC_0_76_HCODE153_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 76: HCODE153 Bit Mask */
#define JPEG_HUFFENC_AC_0_76_HCODE153_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 76: HCODE153 Bit Offset */
#define JPEG_HUFFENC_AC_0_76_HCODE153(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 76: HCODE153 Bit Value */
#define JPEG_HUFFENC_AC_0_76_HLEN153_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 76: HLEN153 Bit Mask */
#define JPEG_HUFFENC_AC_0_76_HLEN153_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 76: HLEN153 Bit Offset */
#define JPEG_HUFFENC_AC_0_76_HLEN153(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 76: HLEN153 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_77 Register definition ===== */
#define JPEG_HUFFENC_AC_0_77_HCODE154_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 77: HCODE154 Bit Mask */
#define JPEG_HUFFENC_AC_0_77_HCODE154_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 77: HCODE154 Bit Offset */
#define JPEG_HUFFENC_AC_0_77_HCODE154(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 77: HCODE154 Bit Value */
#define JPEG_HUFFENC_AC_0_77_HLEN154_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 77: HLEN154 Bit Mask */
#define JPEG_HUFFENC_AC_0_77_HLEN154_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 77: HLEN154 Bit Offset */
#define JPEG_HUFFENC_AC_0_77_HLEN154(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 77: HLEN154 Bit Value */
#define JPEG_HUFFENC_AC_0_77_HCODE155_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 77: HCODE155 Bit Mask */
#define JPEG_HUFFENC_AC_0_77_HCODE155_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 77: HCODE155 Bit Offset */
#define JPEG_HUFFENC_AC_0_77_HCODE155(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 77: HCODE155 Bit Value */
#define JPEG_HUFFENC_AC_0_77_HLEN155_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 77: HLEN155 Bit Mask */
#define JPEG_HUFFENC_AC_0_77_HLEN155_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 77: HLEN155 Bit Offset */
#define JPEG_HUFFENC_AC_0_77_HLEN155(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 77: HLEN155 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_78 Register definition ===== */
#define JPEG_HUFFENC_AC_0_78_HCODE156_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 78: HCODE156 Bit Mask */
#define JPEG_HUFFENC_AC_0_78_HCODE156_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 78: HCODE156 Bit Offset */
#define JPEG_HUFFENC_AC_0_78_HCODE156(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 78: HCODE156 Bit Value */
#define JPEG_HUFFENC_AC_0_78_HLEN156_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 78: HLEN156 Bit Mask */
#define JPEG_HUFFENC_AC_0_78_HLEN156_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 78: HLEN156 Bit Offset */
#define JPEG_HUFFENC_AC_0_78_HLEN156(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 78: HLEN156 Bit Value */
#define JPEG_HUFFENC_AC_0_78_HCODE157_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 78: HCODE157 Bit Mask */
#define JPEG_HUFFENC_AC_0_78_HCODE157_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 78: HCODE157 Bit Offset */
#define JPEG_HUFFENC_AC_0_78_HCODE157(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 78: HCODE157 Bit Value */
#define JPEG_HUFFENC_AC_0_78_HLEN157_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 78: HLEN157 Bit Mask */
#define JPEG_HUFFENC_AC_0_78_HLEN157_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 78: HLEN157 Bit Offset */
#define JPEG_HUFFENC_AC_0_78_HLEN157(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 78: HLEN157 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_79 Register definition ===== */
#define JPEG_HUFFENC_AC_0_79_HCODE158_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 79: HCODE158 Bit Mask */
#define JPEG_HUFFENC_AC_0_79_HCODE158_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 79: HCODE158 Bit Offset */
#define JPEG_HUFFENC_AC_0_79_HCODE158(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 79: HCODE158 Bit Value */
#define JPEG_HUFFENC_AC_0_79_HLEN158_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 79: HLEN158 Bit Mask */
#define JPEG_HUFFENC_AC_0_79_HLEN158_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 79: HLEN158 Bit Offset */
#define JPEG_HUFFENC_AC_0_79_HLEN158(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 79: HLEN158 Bit Value */
#define JPEG_HUFFENC_AC_0_79_HCODE159_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 79: HCODE159 Bit Mask */
#define JPEG_HUFFENC_AC_0_79_HCODE159_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 79: HCODE159 Bit Offset */
#define JPEG_HUFFENC_AC_0_79_HCODE159(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 79: HCODE159 Bit Value */
#define JPEG_HUFFENC_AC_0_79_HLEN159_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 79: HLEN159 Bit Mask */
#define JPEG_HUFFENC_AC_0_79_HLEN159_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 79: HLEN159 Bit Offset */
#define JPEG_HUFFENC_AC_0_79_HLEN159(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 79: HLEN159 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_80 Register definition ===== */
#define JPEG_HUFFENC_AC_0_80_HCODE160_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 80: HCODE160 Bit Mask */
#define JPEG_HUFFENC_AC_0_80_HCODE160_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 80: HCODE160 Bit Offset */
#define JPEG_HUFFENC_AC_0_80_HCODE160(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 80: HCODE160 Bit Value */
#define JPEG_HUFFENC_AC_0_80_HLEN160_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 80: HLEN160 Bit Mask */
#define JPEG_HUFFENC_AC_0_80_HLEN160_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 80: HLEN160 Bit Offset */
#define JPEG_HUFFENC_AC_0_80_HLEN160(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 80: HLEN160 Bit Value */
#define JPEG_HUFFENC_AC_0_80_HCODE161_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 80: HCODE161 Bit Mask */
#define JPEG_HUFFENC_AC_0_80_HCODE161_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 80: HCODE161 Bit Offset */
#define JPEG_HUFFENC_AC_0_80_HCODE161(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 80: HCODE161 Bit Value */
#define JPEG_HUFFENC_AC_0_80_HLEN161_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 80: HLEN161 Bit Mask */
#define JPEG_HUFFENC_AC_0_80_HLEN161_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 80: HLEN161 Bit Offset */
#define JPEG_HUFFENC_AC_0_80_HLEN161(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 80: HLEN161 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_81 Register definition ===== */
#define JPEG_HUFFENC_AC_0_81_HCODE162_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 81: HCODE162 Bit Mask */
#define JPEG_HUFFENC_AC_0_81_HCODE162_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 81: HCODE162 Bit Offset */
#define JPEG_HUFFENC_AC_0_81_HCODE162(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 81: HCODE162 Bit Value */
#define JPEG_HUFFENC_AC_0_81_HLEN162_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 81: HLEN162 Bit Mask */
#define JPEG_HUFFENC_AC_0_81_HLEN162_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 81: HLEN162 Bit Offset */
#define JPEG_HUFFENC_AC_0_81_HLEN162(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 81: HLEN162 Bit Value */
#define JPEG_HUFFENC_AC_0_81_HCODE163_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 81: HCODE163 Bit Mask */
#define JPEG_HUFFENC_AC_0_81_HCODE163_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 81: HCODE163 Bit Offset */
#define JPEG_HUFFENC_AC_0_81_HCODE163(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 81: HCODE163 Bit Value */
#define JPEG_HUFFENC_AC_0_81_HLEN163_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 81: HLEN163 Bit Mask */
#define JPEG_HUFFENC_AC_0_81_HLEN163_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 81: HLEN163 Bit Offset */
#define JPEG_HUFFENC_AC_0_81_HLEN163(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 81: HLEN163 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_82 Register definition ===== */
#define JPEG_HUFFENC_AC_0_82_HCODE164_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 82: HCODE164 Bit Mask */
#define JPEG_HUFFENC_AC_0_82_HCODE164_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 82: HCODE164 Bit Offset */
#define JPEG_HUFFENC_AC_0_82_HCODE164(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 82: HCODE164 Bit Value */
#define JPEG_HUFFENC_AC_0_82_HLEN164_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 82: HLEN164 Bit Mask */
#define JPEG_HUFFENC_AC_0_82_HLEN164_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 82: HLEN164 Bit Offset */
#define JPEG_HUFFENC_AC_0_82_HLEN164(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 82: HLEN164 Bit Value */
#define JPEG_HUFFENC_AC_0_82_HCODE165_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 82: HCODE165 Bit Mask */
#define JPEG_HUFFENC_AC_0_82_HCODE165_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 82: HCODE165 Bit Offset */
#define JPEG_HUFFENC_AC_0_82_HCODE165(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 82: HCODE165 Bit Value */
#define JPEG_HUFFENC_AC_0_82_HLEN165_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 82: HLEN165 Bit Mask */
#define JPEG_HUFFENC_AC_0_82_HLEN165_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 82: HLEN165 Bit Offset */
#define JPEG_HUFFENC_AC_0_82_HLEN165(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 82: HLEN165 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_83 Register definition ===== */
#define JPEG_HUFFENC_AC_0_83_HCODE166_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 83: HCODE166 Bit Mask */
#define JPEG_HUFFENC_AC_0_83_HCODE166_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 83: HCODE166 Bit Offset */
#define JPEG_HUFFENC_AC_0_83_HCODE166(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 83: HCODE166 Bit Value */
#define JPEG_HUFFENC_AC_0_83_HLEN166_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 83: HLEN166 Bit Mask */
#define JPEG_HUFFENC_AC_0_83_HLEN166_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 83: HLEN166 Bit Offset */
#define JPEG_HUFFENC_AC_0_83_HLEN166(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 83: HLEN166 Bit Value */
#define JPEG_HUFFENC_AC_0_83_HCODE167_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 83: HCODE167 Bit Mask */
#define JPEG_HUFFENC_AC_0_83_HCODE167_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 83: HCODE167 Bit Offset */
#define JPEG_HUFFENC_AC_0_83_HCODE167(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 83: HCODE167 Bit Value */
#define JPEG_HUFFENC_AC_0_83_HLEN167_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 83: HLEN167 Bit Mask */
#define JPEG_HUFFENC_AC_0_83_HLEN167_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 83: HLEN167 Bit Offset */
#define JPEG_HUFFENC_AC_0_83_HLEN167(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 83: HLEN167 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_84 Register definition ===== */
#define JPEG_HUFFENC_AC_0_84_HCODE168_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 84: HCODE168 Bit Mask */
#define JPEG_HUFFENC_AC_0_84_HCODE168_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 84: HCODE168 Bit Offset */
#define JPEG_HUFFENC_AC_0_84_HCODE168(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 84: HCODE168 Bit Value */
#define JPEG_HUFFENC_AC_0_84_HLEN168_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 84: HLEN168 Bit Mask */
#define JPEG_HUFFENC_AC_0_84_HLEN168_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 84: HLEN168 Bit Offset */
#define JPEG_HUFFENC_AC_0_84_HLEN168(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 84: HLEN168 Bit Value */
#define JPEG_HUFFENC_AC_0_84_HCODE169_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 84: HCODE169 Bit Mask */
#define JPEG_HUFFENC_AC_0_84_HCODE169_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 84: HCODE169 Bit Offset */
#define JPEG_HUFFENC_AC_0_84_HCODE169(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 84: HCODE169 Bit Value */
#define JPEG_HUFFENC_AC_0_84_HLEN169_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 84: HLEN169 Bit Mask */
#define JPEG_HUFFENC_AC_0_84_HLEN169_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 84: HLEN169 Bit Offset */
#define JPEG_HUFFENC_AC_0_84_HLEN169(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 84: HLEN169 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_85 Register definition ===== */
#define JPEG_HUFFENC_AC_0_85_HCODE170_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 85: HCODE170 Bit Mask */
#define JPEG_HUFFENC_AC_0_85_HCODE170_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 85: HCODE170 Bit Offset */
#define JPEG_HUFFENC_AC_0_85_HCODE170(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 85: HCODE170 Bit Value */
#define JPEG_HUFFENC_AC_0_85_HLEN170_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 85: HLEN170 Bit Mask */
#define JPEG_HUFFENC_AC_0_85_HLEN170_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 85: HLEN170 Bit Offset */
#define JPEG_HUFFENC_AC_0_85_HLEN170(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 85: HLEN170 Bit Value */
#define JPEG_HUFFENC_AC_0_85_HCODE171_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 85: HCODE171 Bit Mask */
#define JPEG_HUFFENC_AC_0_85_HCODE171_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 85: HCODE171 Bit Offset */
#define JPEG_HUFFENC_AC_0_85_HCODE171(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 85: HCODE171 Bit Value */
#define JPEG_HUFFENC_AC_0_85_HLEN171_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 85: HLEN171 Bit Mask */
#define JPEG_HUFFENC_AC_0_85_HLEN171_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 85: HLEN171 Bit Offset */
#define JPEG_HUFFENC_AC_0_85_HLEN171(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 85: HLEN171 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_86 Register definition ===== */
#define JPEG_HUFFENC_AC_0_86_HCODE172_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 86: HCODE172 Bit Mask */
#define JPEG_HUFFENC_AC_0_86_HCODE172_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 86: HCODE172 Bit Offset */
#define JPEG_HUFFENC_AC_0_86_HCODE172(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 86: HCODE172 Bit Value */
#define JPEG_HUFFENC_AC_0_86_HLEN172_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 86: HLEN172 Bit Mask */
#define JPEG_HUFFENC_AC_0_86_HLEN172_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 86: HLEN172 Bit Offset */
#define JPEG_HUFFENC_AC_0_86_HLEN172(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 86: HLEN172 Bit Value */
#define JPEG_HUFFENC_AC_0_86_HCODE173_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 86: HCODE173 Bit Mask */
#define JPEG_HUFFENC_AC_0_86_HCODE173_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 86: HCODE173 Bit Offset */
#define JPEG_HUFFENC_AC_0_86_HCODE173(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 86: HCODE173 Bit Value */
#define JPEG_HUFFENC_AC_0_86_HLEN173_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 86: HLEN173 Bit Mask */
#define JPEG_HUFFENC_AC_0_86_HLEN173_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 86: HLEN173 Bit Offset */
#define JPEG_HUFFENC_AC_0_86_HLEN173(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 86: HLEN173 Bit Value */

 /* ===== JPEG HUFFENC_AC_0_87 Register definition ===== */
#define JPEG_HUFFENC_AC_0_87_HCODE174_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 0 87: HCODE174 Bit Mask */
#define JPEG_HUFFENC_AC_0_87_HCODE174_OFS                 0U                                          /*!< JPEG HUFFENC AC 0 87: HCODE174 Bit Offset */
#define JPEG_HUFFENC_AC_0_87_HCODE174(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 0 87: HCODE174 Bit Value */
#define JPEG_HUFFENC_AC_0_87_HLEN174_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 0 87: HLEN174 Bit Mask */
#define JPEG_HUFFENC_AC_0_87_HLEN174_OFS                  8U                                          /*!< JPEG HUFFENC AC 0 87: HLEN174 Bit Offset */
#define JPEG_HUFFENC_AC_0_87_HLEN174(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 0 87: HLEN174 Bit Value */
#define JPEG_HUFFENC_AC_0_87_HCODE175_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 0 87: HCODE175 Bit Mask */
#define JPEG_HUFFENC_AC_0_87_HCODE175_OFS                 16U                                          /*!< JPEG HUFFENC AC 0 87: HCODE175 Bit Offset */
#define JPEG_HUFFENC_AC_0_87_HCODE175(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 0 87: HCODE175 Bit Value */
#define JPEG_HUFFENC_AC_0_87_HLEN175_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 0 87: HLEN175 Bit Mask */
#define JPEG_HUFFENC_AC_0_87_HLEN175_OFS                  24U                                          /*!< JPEG HUFFENC AC 0 87: HLEN175 Bit Offset */
#define JPEG_HUFFENC_AC_0_87_HLEN175(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 0 87: HLEN175 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_0 Register definition ===== */
#define JPEG_HUFFENC_AC_1_0_HCODE0_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 0: HCODE0 Bit Mask */
#define JPEG_HUFFENC_AC_1_0_HCODE0_OFS                   0U                                          /*!< JPEG HUFFENC AC 1 0: HCODE0 Bit Offset */
#define JPEG_HUFFENC_AC_1_0_HCODE0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 0: HCODE0 Bit Value */
#define JPEG_HUFFENC_AC_1_0_HLEN0_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 0: HLEN0 Bit Mask */
#define JPEG_HUFFENC_AC_1_0_HLEN0_OFS                    8U                                          /*!< JPEG HUFFENC AC 1 0: HLEN0 Bit Offset */
#define JPEG_HUFFENC_AC_1_0_HLEN0(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 0: HLEN0 Bit Value */
#define JPEG_HUFFENC_AC_1_0_HCODE1_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 0: HCODE1 Bit Mask */
#define JPEG_HUFFENC_AC_1_0_HCODE1_OFS                   16U                                          /*!< JPEG HUFFENC AC 1 0: HCODE1 Bit Offset */
#define JPEG_HUFFENC_AC_1_0_HCODE1(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 0: HCODE1 Bit Value */
#define JPEG_HUFFENC_AC_1_0_HLEN1_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 0: HLEN1 Bit Mask */
#define JPEG_HUFFENC_AC_1_0_HLEN1_OFS                    24U                                          /*!< JPEG HUFFENC AC 1 0: HLEN1 Bit Offset */
#define JPEG_HUFFENC_AC_1_0_HLEN1(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 0: HLEN1 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_1 Register definition ===== */
#define JPEG_HUFFENC_AC_1_1_HCODE2_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 1: HCODE2 Bit Mask */
#define JPEG_HUFFENC_AC_1_1_HCODE2_OFS                   0U                                          /*!< JPEG HUFFENC AC 1 1: HCODE2 Bit Offset */
#define JPEG_HUFFENC_AC_1_1_HCODE2(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 1: HCODE2 Bit Value */
#define JPEG_HUFFENC_AC_1_1_HLEN2_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 1: HLEN2 Bit Mask */
#define JPEG_HUFFENC_AC_1_1_HLEN2_OFS                    8U                                          /*!< JPEG HUFFENC AC 1 1: HLEN2 Bit Offset */
#define JPEG_HUFFENC_AC_1_1_HLEN2(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 1: HLEN2 Bit Value */
#define JPEG_HUFFENC_AC_1_1_HCODE3_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 1: HCODE3 Bit Mask */
#define JPEG_HUFFENC_AC_1_1_HCODE3_OFS                   16U                                          /*!< JPEG HUFFENC AC 1 1: HCODE3 Bit Offset */
#define JPEG_HUFFENC_AC_1_1_HCODE3(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 1: HCODE3 Bit Value */
#define JPEG_HUFFENC_AC_1_1_HLEN3_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 1: HLEN3 Bit Mask */
#define JPEG_HUFFENC_AC_1_1_HLEN3_OFS                    24U                                          /*!< JPEG HUFFENC AC 1 1: HLEN3 Bit Offset */
#define JPEG_HUFFENC_AC_1_1_HLEN3(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 1: HLEN3 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_2 Register definition ===== */
#define JPEG_HUFFENC_AC_1_2_HCODE4_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 2: HCODE4 Bit Mask */
#define JPEG_HUFFENC_AC_1_2_HCODE4_OFS                   0U                                          /*!< JPEG HUFFENC AC 1 2: HCODE4 Bit Offset */
#define JPEG_HUFFENC_AC_1_2_HCODE4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 2: HCODE4 Bit Value */
#define JPEG_HUFFENC_AC_1_2_HLEN4_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 2: HLEN4 Bit Mask */
#define JPEG_HUFFENC_AC_1_2_HLEN4_OFS                    8U                                          /*!< JPEG HUFFENC AC 1 2: HLEN4 Bit Offset */
#define JPEG_HUFFENC_AC_1_2_HLEN4(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 2: HLEN4 Bit Value */
#define JPEG_HUFFENC_AC_1_2_HCODE5_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 2: HCODE5 Bit Mask */
#define JPEG_HUFFENC_AC_1_2_HCODE5_OFS                   16U                                          /*!< JPEG HUFFENC AC 1 2: HCODE5 Bit Offset */
#define JPEG_HUFFENC_AC_1_2_HCODE5(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 2: HCODE5 Bit Value */
#define JPEG_HUFFENC_AC_1_2_HLEN5_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 2: HLEN5 Bit Mask */
#define JPEG_HUFFENC_AC_1_2_HLEN5_OFS                    24U                                          /*!< JPEG HUFFENC AC 1 2: HLEN5 Bit Offset */
#define JPEG_HUFFENC_AC_1_2_HLEN5(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 2: HLEN5 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_3 Register definition ===== */
#define JPEG_HUFFENC_AC_1_3_HCODE6_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 3: HCODE6 Bit Mask */
#define JPEG_HUFFENC_AC_1_3_HCODE6_OFS                   0U                                          /*!< JPEG HUFFENC AC 1 3: HCODE6 Bit Offset */
#define JPEG_HUFFENC_AC_1_3_HCODE6(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 3: HCODE6 Bit Value */
#define JPEG_HUFFENC_AC_1_3_HLEN6_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 3: HLEN6 Bit Mask */
#define JPEG_HUFFENC_AC_1_3_HLEN6_OFS                    8U                                          /*!< JPEG HUFFENC AC 1 3: HLEN6 Bit Offset */
#define JPEG_HUFFENC_AC_1_3_HLEN6(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 3: HLEN6 Bit Value */
#define JPEG_HUFFENC_AC_1_3_HCODE7_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 3: HCODE7 Bit Mask */
#define JPEG_HUFFENC_AC_1_3_HCODE7_OFS                   16U                                          /*!< JPEG HUFFENC AC 1 3: HCODE7 Bit Offset */
#define JPEG_HUFFENC_AC_1_3_HCODE7(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 3: HCODE7 Bit Value */
#define JPEG_HUFFENC_AC_1_3_HLEN7_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 3: HLEN7 Bit Mask */
#define JPEG_HUFFENC_AC_1_3_HLEN7_OFS                    24U                                          /*!< JPEG HUFFENC AC 1 3: HLEN7 Bit Offset */
#define JPEG_HUFFENC_AC_1_3_HLEN7(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 3: HLEN7 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_4 Register definition ===== */
#define JPEG_HUFFENC_AC_1_4_HCODE8_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 4: HCODE8 Bit Mask */
#define JPEG_HUFFENC_AC_1_4_HCODE8_OFS                   0U                                          /*!< JPEG HUFFENC AC 1 4: HCODE8 Bit Offset */
#define JPEG_HUFFENC_AC_1_4_HCODE8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 4: HCODE8 Bit Value */
#define JPEG_HUFFENC_AC_1_4_HLEN8_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 4: HLEN8 Bit Mask */
#define JPEG_HUFFENC_AC_1_4_HLEN8_OFS                    8U                                          /*!< JPEG HUFFENC AC 1 4: HLEN8 Bit Offset */
#define JPEG_HUFFENC_AC_1_4_HLEN8(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 4: HLEN8 Bit Value */
#define JPEG_HUFFENC_AC_1_4_HCODE9_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 4: HCODE9 Bit Mask */
#define JPEG_HUFFENC_AC_1_4_HCODE9_OFS                   16U                                          /*!< JPEG HUFFENC AC 1 4: HCODE9 Bit Offset */
#define JPEG_HUFFENC_AC_1_4_HCODE9(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 4: HCODE9 Bit Value */
#define JPEG_HUFFENC_AC_1_4_HLEN9_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 4: HLEN9 Bit Mask */
#define JPEG_HUFFENC_AC_1_4_HLEN9_OFS                    24U                                          /*!< JPEG HUFFENC AC 1 4: HLEN9 Bit Offset */
#define JPEG_HUFFENC_AC_1_4_HLEN9(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 4: HLEN9 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_5 Register definition ===== */
#define JPEG_HUFFENC_AC_1_5_HCODE10_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 5: HCODE10 Bit Mask */
#define JPEG_HUFFENC_AC_1_5_HCODE10_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 5: HCODE10 Bit Offset */
#define JPEG_HUFFENC_AC_1_5_HCODE10(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 5: HCODE10 Bit Value */
#define JPEG_HUFFENC_AC_1_5_HLEN10_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 5: HLEN10 Bit Mask */
#define JPEG_HUFFENC_AC_1_5_HLEN10_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 5: HLEN10 Bit Offset */
#define JPEG_HUFFENC_AC_1_5_HLEN10(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 5: HLEN10 Bit Value */
#define JPEG_HUFFENC_AC_1_5_HCODE11_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 5: HCODE11 Bit Mask */
#define JPEG_HUFFENC_AC_1_5_HCODE11_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 5: HCODE11 Bit Offset */
#define JPEG_HUFFENC_AC_1_5_HCODE11(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 5: HCODE11 Bit Value */
#define JPEG_HUFFENC_AC_1_5_HLEN11_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 5: HLEN11 Bit Mask */
#define JPEG_HUFFENC_AC_1_5_HLEN11_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 5: HLEN11 Bit Offset */
#define JPEG_HUFFENC_AC_1_5_HLEN11(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 5: HLEN11 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_6 Register definition ===== */
#define JPEG_HUFFENC_AC_1_6_HCODE12_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 6: HCODE12 Bit Mask */
#define JPEG_HUFFENC_AC_1_6_HCODE12_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 6: HCODE12 Bit Offset */
#define JPEG_HUFFENC_AC_1_6_HCODE12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 6: HCODE12 Bit Value */
#define JPEG_HUFFENC_AC_1_6_HLEN12_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 6: HLEN12 Bit Mask */
#define JPEG_HUFFENC_AC_1_6_HLEN12_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 6: HLEN12 Bit Offset */
#define JPEG_HUFFENC_AC_1_6_HLEN12(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 6: HLEN12 Bit Value */
#define JPEG_HUFFENC_AC_1_6_HCODE13_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 6: HCODE13 Bit Mask */
#define JPEG_HUFFENC_AC_1_6_HCODE13_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 6: HCODE13 Bit Offset */
#define JPEG_HUFFENC_AC_1_6_HCODE13(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 6: HCODE13 Bit Value */
#define JPEG_HUFFENC_AC_1_6_HLEN13_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 6: HLEN13 Bit Mask */
#define JPEG_HUFFENC_AC_1_6_HLEN13_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 6: HLEN13 Bit Offset */
#define JPEG_HUFFENC_AC_1_6_HLEN13(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 6: HLEN13 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_7 Register definition ===== */
#define JPEG_HUFFENC_AC_1_7_HCODE14_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 7: HCODE14 Bit Mask */
#define JPEG_HUFFENC_AC_1_7_HCODE14_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 7: HCODE14 Bit Offset */
#define JPEG_HUFFENC_AC_1_7_HCODE14(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 7: HCODE14 Bit Value */
#define JPEG_HUFFENC_AC_1_7_HLEN14_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 7: HLEN14 Bit Mask */
#define JPEG_HUFFENC_AC_1_7_HLEN14_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 7: HLEN14 Bit Offset */
#define JPEG_HUFFENC_AC_1_7_HLEN14(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 7: HLEN14 Bit Value */
#define JPEG_HUFFENC_AC_1_7_HCODE15_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 7: HCODE15 Bit Mask */
#define JPEG_HUFFENC_AC_1_7_HCODE15_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 7: HCODE15 Bit Offset */
#define JPEG_HUFFENC_AC_1_7_HCODE15(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 7: HCODE15 Bit Value */
#define JPEG_HUFFENC_AC_1_7_HLEN15_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 7: HLEN15 Bit Mask */
#define JPEG_HUFFENC_AC_1_7_HLEN15_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 7: HLEN15 Bit Offset */
#define JPEG_HUFFENC_AC_1_7_HLEN15(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 7: HLEN15 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_8 Register definition ===== */
#define JPEG_HUFFENC_AC_1_8_HCODE16_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 8: HCODE16 Bit Mask */
#define JPEG_HUFFENC_AC_1_8_HCODE16_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 8: HCODE16 Bit Offset */
#define JPEG_HUFFENC_AC_1_8_HCODE16(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 8: HCODE16 Bit Value */
#define JPEG_HUFFENC_AC_1_8_HLEN16_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 8: HLEN16 Bit Mask */
#define JPEG_HUFFENC_AC_1_8_HLEN16_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 8: HLEN16 Bit Offset */
#define JPEG_HUFFENC_AC_1_8_HLEN16(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 8: HLEN16 Bit Value */
#define JPEG_HUFFENC_AC_1_8_HCODE17_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 8: HCODE17 Bit Mask */
#define JPEG_HUFFENC_AC_1_8_HCODE17_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 8: HCODE17 Bit Offset */
#define JPEG_HUFFENC_AC_1_8_HCODE17(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 8: HCODE17 Bit Value */
#define JPEG_HUFFENC_AC_1_8_HLEN17_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 8: HLEN17 Bit Mask */
#define JPEG_HUFFENC_AC_1_8_HLEN17_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 8: HLEN17 Bit Offset */
#define JPEG_HUFFENC_AC_1_8_HLEN17(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 8: HLEN17 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_9 Register definition ===== */
#define JPEG_HUFFENC_AC_1_9_HCODE18_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 9: HCODE18 Bit Mask */
#define JPEG_HUFFENC_AC_1_9_HCODE18_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 9: HCODE18 Bit Offset */
#define JPEG_HUFFENC_AC_1_9_HCODE18(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 9: HCODE18 Bit Value */
#define JPEG_HUFFENC_AC_1_9_HLEN18_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 9: HLEN18 Bit Mask */
#define JPEG_HUFFENC_AC_1_9_HLEN18_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 9: HLEN18 Bit Offset */
#define JPEG_HUFFENC_AC_1_9_HLEN18(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 9: HLEN18 Bit Value */
#define JPEG_HUFFENC_AC_1_9_HCODE19_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 9: HCODE19 Bit Mask */
#define JPEG_HUFFENC_AC_1_9_HCODE19_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 9: HCODE19 Bit Offset */
#define JPEG_HUFFENC_AC_1_9_HCODE19(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 9: HCODE19 Bit Value */
#define JPEG_HUFFENC_AC_1_9_HLEN19_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 9: HLEN19 Bit Mask */
#define JPEG_HUFFENC_AC_1_9_HLEN19_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 9: HLEN19 Bit Offset */
#define JPEG_HUFFENC_AC_1_9_HLEN19(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 9: HLEN19 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_10 Register definition ===== */
#define JPEG_HUFFENC_AC_1_10_HCODE20_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 10: HCODE20 Bit Mask */
#define JPEG_HUFFENC_AC_1_10_HCODE20_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 10: HCODE20 Bit Offset */
#define JPEG_HUFFENC_AC_1_10_HCODE20(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 10: HCODE20 Bit Value */
#define JPEG_HUFFENC_AC_1_10_HLEN20_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 10: HLEN20 Bit Mask */
#define JPEG_HUFFENC_AC_1_10_HLEN20_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 10: HLEN20 Bit Offset */
#define JPEG_HUFFENC_AC_1_10_HLEN20(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 10: HLEN20 Bit Value */
#define JPEG_HUFFENC_AC_1_10_HCODE21_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 10: HCODE21 Bit Mask */
#define JPEG_HUFFENC_AC_1_10_HCODE21_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 10: HCODE21 Bit Offset */
#define JPEG_HUFFENC_AC_1_10_HCODE21(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 10: HCODE21 Bit Value */
#define JPEG_HUFFENC_AC_1_10_HLEN21_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 10: HLEN21 Bit Mask */
#define JPEG_HUFFENC_AC_1_10_HLEN21_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 10: HLEN21 Bit Offset */
#define JPEG_HUFFENC_AC_1_10_HLEN21(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 10: HLEN21 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_11 Register definition ===== */
#define JPEG_HUFFENC_AC_1_11_HCODE22_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 11: HCODE22 Bit Mask */
#define JPEG_HUFFENC_AC_1_11_HCODE22_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 11: HCODE22 Bit Offset */
#define JPEG_HUFFENC_AC_1_11_HCODE22(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 11: HCODE22 Bit Value */
#define JPEG_HUFFENC_AC_1_11_HLEN22_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 11: HLEN22 Bit Mask */
#define JPEG_HUFFENC_AC_1_11_HLEN22_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 11: HLEN22 Bit Offset */
#define JPEG_HUFFENC_AC_1_11_HLEN22(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 11: HLEN22 Bit Value */
#define JPEG_HUFFENC_AC_1_11_HCODE23_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 11: HCODE23 Bit Mask */
#define JPEG_HUFFENC_AC_1_11_HCODE23_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 11: HCODE23 Bit Offset */
#define JPEG_HUFFENC_AC_1_11_HCODE23(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 11: HCODE23 Bit Value */
#define JPEG_HUFFENC_AC_1_11_HLEN23_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 11: HLEN23 Bit Mask */
#define JPEG_HUFFENC_AC_1_11_HLEN23_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 11: HLEN23 Bit Offset */
#define JPEG_HUFFENC_AC_1_11_HLEN23(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 11: HLEN23 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_12 Register definition ===== */
#define JPEG_HUFFENC_AC_1_12_HCODE24_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 12: HCODE24 Bit Mask */
#define JPEG_HUFFENC_AC_1_12_HCODE24_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 12: HCODE24 Bit Offset */
#define JPEG_HUFFENC_AC_1_12_HCODE24(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 12: HCODE24 Bit Value */
#define JPEG_HUFFENC_AC_1_12_HLEN24_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 12: HLEN24 Bit Mask */
#define JPEG_HUFFENC_AC_1_12_HLEN24_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 12: HLEN24 Bit Offset */
#define JPEG_HUFFENC_AC_1_12_HLEN24(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 12: HLEN24 Bit Value */
#define JPEG_HUFFENC_AC_1_12_HCODE25_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 12: HCODE25 Bit Mask */
#define JPEG_HUFFENC_AC_1_12_HCODE25_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 12: HCODE25 Bit Offset */
#define JPEG_HUFFENC_AC_1_12_HCODE25(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 12: HCODE25 Bit Value */
#define JPEG_HUFFENC_AC_1_12_HLEN25_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 12: HLEN25 Bit Mask */
#define JPEG_HUFFENC_AC_1_12_HLEN25_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 12: HLEN25 Bit Offset */
#define JPEG_HUFFENC_AC_1_12_HLEN25(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 12: HLEN25 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_13 Register definition ===== */
#define JPEG_HUFFENC_AC_1_13_HCODE26_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 13: HCODE26 Bit Mask */
#define JPEG_HUFFENC_AC_1_13_HCODE26_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 13: HCODE26 Bit Offset */
#define JPEG_HUFFENC_AC_1_13_HCODE26(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 13: HCODE26 Bit Value */
#define JPEG_HUFFENC_AC_1_13_HLEN26_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 13: HLEN26 Bit Mask */
#define JPEG_HUFFENC_AC_1_13_HLEN26_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 13: HLEN26 Bit Offset */
#define JPEG_HUFFENC_AC_1_13_HLEN26(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 13: HLEN26 Bit Value */
#define JPEG_HUFFENC_AC_1_13_HCODE27_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 13: HCODE27 Bit Mask */
#define JPEG_HUFFENC_AC_1_13_HCODE27_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 13: HCODE27 Bit Offset */
#define JPEG_HUFFENC_AC_1_13_HCODE27(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 13: HCODE27 Bit Value */
#define JPEG_HUFFENC_AC_1_13_HLEN27_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 13: HLEN27 Bit Mask */
#define JPEG_HUFFENC_AC_1_13_HLEN27_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 13: HLEN27 Bit Offset */
#define JPEG_HUFFENC_AC_1_13_HLEN27(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 13: HLEN27 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_14 Register definition ===== */
#define JPEG_HUFFENC_AC_1_14_HCODE28_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 14: HCODE28 Bit Mask */
#define JPEG_HUFFENC_AC_1_14_HCODE28_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 14: HCODE28 Bit Offset */
#define JPEG_HUFFENC_AC_1_14_HCODE28(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 14: HCODE28 Bit Value */
#define JPEG_HUFFENC_AC_1_14_HLEN28_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 14: HLEN28 Bit Mask */
#define JPEG_HUFFENC_AC_1_14_HLEN28_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 14: HLEN28 Bit Offset */
#define JPEG_HUFFENC_AC_1_14_HLEN28(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 14: HLEN28 Bit Value */
#define JPEG_HUFFENC_AC_1_14_HCODE29_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 14: HCODE29 Bit Mask */
#define JPEG_HUFFENC_AC_1_14_HCODE29_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 14: HCODE29 Bit Offset */
#define JPEG_HUFFENC_AC_1_14_HCODE29(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 14: HCODE29 Bit Value */
#define JPEG_HUFFENC_AC_1_14_HLEN29_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 14: HLEN29 Bit Mask */
#define JPEG_HUFFENC_AC_1_14_HLEN29_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 14: HLEN29 Bit Offset */
#define JPEG_HUFFENC_AC_1_14_HLEN29(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 14: HLEN29 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_15 Register definition ===== */
#define JPEG_HUFFENC_AC_1_15_HCODE30_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 15: HCODE30 Bit Mask */
#define JPEG_HUFFENC_AC_1_15_HCODE30_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 15: HCODE30 Bit Offset */
#define JPEG_HUFFENC_AC_1_15_HCODE30(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 15: HCODE30 Bit Value */
#define JPEG_HUFFENC_AC_1_15_HLEN30_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 15: HLEN30 Bit Mask */
#define JPEG_HUFFENC_AC_1_15_HLEN30_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 15: HLEN30 Bit Offset */
#define JPEG_HUFFENC_AC_1_15_HLEN30(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 15: HLEN30 Bit Value */
#define JPEG_HUFFENC_AC_1_15_HCODE31_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 15: HCODE31 Bit Mask */
#define JPEG_HUFFENC_AC_1_15_HCODE31_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 15: HCODE31 Bit Offset */
#define JPEG_HUFFENC_AC_1_15_HCODE31(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 15: HCODE31 Bit Value */
#define JPEG_HUFFENC_AC_1_15_HLEN31_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 15: HLEN31 Bit Mask */
#define JPEG_HUFFENC_AC_1_15_HLEN31_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 15: HLEN31 Bit Offset */
#define JPEG_HUFFENC_AC_1_15_HLEN31(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 15: HLEN31 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_16 Register definition ===== */
#define JPEG_HUFFENC_AC_1_16_HCODE32_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 16: HCODE32 Bit Mask */
#define JPEG_HUFFENC_AC_1_16_HCODE32_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 16: HCODE32 Bit Offset */
#define JPEG_HUFFENC_AC_1_16_HCODE32(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 16: HCODE32 Bit Value */
#define JPEG_HUFFENC_AC_1_16_HLEN32_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 16: HLEN32 Bit Mask */
#define JPEG_HUFFENC_AC_1_16_HLEN32_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 16: HLEN32 Bit Offset */
#define JPEG_HUFFENC_AC_1_16_HLEN32(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 16: HLEN32 Bit Value */
#define JPEG_HUFFENC_AC_1_16_HCODE33_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 16: HCODE33 Bit Mask */
#define JPEG_HUFFENC_AC_1_16_HCODE33_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 16: HCODE33 Bit Offset */
#define JPEG_HUFFENC_AC_1_16_HCODE33(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 16: HCODE33 Bit Value */
#define JPEG_HUFFENC_AC_1_16_HLEN33_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 16: HLEN33 Bit Mask */
#define JPEG_HUFFENC_AC_1_16_HLEN33_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 16: HLEN33 Bit Offset */
#define JPEG_HUFFENC_AC_1_16_HLEN33(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 16: HLEN33 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_17 Register definition ===== */
#define JPEG_HUFFENC_AC_1_17_HCODE34_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 17: HCODE34 Bit Mask */
#define JPEG_HUFFENC_AC_1_17_HCODE34_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 17: HCODE34 Bit Offset */
#define JPEG_HUFFENC_AC_1_17_HCODE34(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 17: HCODE34 Bit Value */
#define JPEG_HUFFENC_AC_1_17_HLEN34_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 17: HLEN34 Bit Mask */
#define JPEG_HUFFENC_AC_1_17_HLEN34_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 17: HLEN34 Bit Offset */
#define JPEG_HUFFENC_AC_1_17_HLEN34(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 17: HLEN34 Bit Value */
#define JPEG_HUFFENC_AC_1_17_HCODE35_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 17: HCODE35 Bit Mask */
#define JPEG_HUFFENC_AC_1_17_HCODE35_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 17: HCODE35 Bit Offset */
#define JPEG_HUFFENC_AC_1_17_HCODE35(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 17: HCODE35 Bit Value */
#define JPEG_HUFFENC_AC_1_17_HLEN35_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 17: HLEN35 Bit Mask */
#define JPEG_HUFFENC_AC_1_17_HLEN35_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 17: HLEN35 Bit Offset */
#define JPEG_HUFFENC_AC_1_17_HLEN35(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 17: HLEN35 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_18 Register definition ===== */
#define JPEG_HUFFENC_AC_1_18_HCODE36_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 18: HCODE36 Bit Mask */
#define JPEG_HUFFENC_AC_1_18_HCODE36_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 18: HCODE36 Bit Offset */
#define JPEG_HUFFENC_AC_1_18_HCODE36(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 18: HCODE36 Bit Value */
#define JPEG_HUFFENC_AC_1_18_HLEN36_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 18: HLEN36 Bit Mask */
#define JPEG_HUFFENC_AC_1_18_HLEN36_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 18: HLEN36 Bit Offset */
#define JPEG_HUFFENC_AC_1_18_HLEN36(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 18: HLEN36 Bit Value */
#define JPEG_HUFFENC_AC_1_18_HCODE37_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 18: HCODE37 Bit Mask */
#define JPEG_HUFFENC_AC_1_18_HCODE37_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 18: HCODE37 Bit Offset */
#define JPEG_HUFFENC_AC_1_18_HCODE37(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 18: HCODE37 Bit Value */
#define JPEG_HUFFENC_AC_1_18_HLEN37_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 18: HLEN37 Bit Mask */
#define JPEG_HUFFENC_AC_1_18_HLEN37_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 18: HLEN37 Bit Offset */
#define JPEG_HUFFENC_AC_1_18_HLEN37(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 18: HLEN37 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_19 Register definition ===== */
#define JPEG_HUFFENC_AC_1_19_HCODE38_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 19: HCODE38 Bit Mask */
#define JPEG_HUFFENC_AC_1_19_HCODE38_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 19: HCODE38 Bit Offset */
#define JPEG_HUFFENC_AC_1_19_HCODE38(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 19: HCODE38 Bit Value */
#define JPEG_HUFFENC_AC_1_19_HLEN38_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 19: HLEN38 Bit Mask */
#define JPEG_HUFFENC_AC_1_19_HLEN38_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 19: HLEN38 Bit Offset */
#define JPEG_HUFFENC_AC_1_19_HLEN38(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 19: HLEN38 Bit Value */
#define JPEG_HUFFENC_AC_1_19_HCODE39_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 19: HCODE39 Bit Mask */
#define JPEG_HUFFENC_AC_1_19_HCODE39_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 19: HCODE39 Bit Offset */
#define JPEG_HUFFENC_AC_1_19_HCODE39(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 19: HCODE39 Bit Value */
#define JPEG_HUFFENC_AC_1_19_HLEN39_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 19: HLEN39 Bit Mask */
#define JPEG_HUFFENC_AC_1_19_HLEN39_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 19: HLEN39 Bit Offset */
#define JPEG_HUFFENC_AC_1_19_HLEN39(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 19: HLEN39 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_20 Register definition ===== */
#define JPEG_HUFFENC_AC_1_20_HCODE40_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 20: HCODE40 Bit Mask */
#define JPEG_HUFFENC_AC_1_20_HCODE40_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 20: HCODE40 Bit Offset */
#define JPEG_HUFFENC_AC_1_20_HCODE40(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 20: HCODE40 Bit Value */
#define JPEG_HUFFENC_AC_1_20_HLEN40_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 20: HLEN40 Bit Mask */
#define JPEG_HUFFENC_AC_1_20_HLEN40_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 20: HLEN40 Bit Offset */
#define JPEG_HUFFENC_AC_1_20_HLEN40(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 20: HLEN40 Bit Value */
#define JPEG_HUFFENC_AC_1_20_HCODE41_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 20: HCODE41 Bit Mask */
#define JPEG_HUFFENC_AC_1_20_HCODE41_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 20: HCODE41 Bit Offset */
#define JPEG_HUFFENC_AC_1_20_HCODE41(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 20: HCODE41 Bit Value */
#define JPEG_HUFFENC_AC_1_20_HLEN41_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 20: HLEN41 Bit Mask */
#define JPEG_HUFFENC_AC_1_20_HLEN41_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 20: HLEN41 Bit Offset */
#define JPEG_HUFFENC_AC_1_20_HLEN41(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 20: HLEN41 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_21 Register definition ===== */
#define JPEG_HUFFENC_AC_1_21_HCODE42_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 21: HCODE42 Bit Mask */
#define JPEG_HUFFENC_AC_1_21_HCODE42_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 21: HCODE42 Bit Offset */
#define JPEG_HUFFENC_AC_1_21_HCODE42(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 21: HCODE42 Bit Value */
#define JPEG_HUFFENC_AC_1_21_HLEN42_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 21: HLEN42 Bit Mask */
#define JPEG_HUFFENC_AC_1_21_HLEN42_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 21: HLEN42 Bit Offset */
#define JPEG_HUFFENC_AC_1_21_HLEN42(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 21: HLEN42 Bit Value */
#define JPEG_HUFFENC_AC_1_21_HCODE43_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 21: HCODE43 Bit Mask */
#define JPEG_HUFFENC_AC_1_21_HCODE43_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 21: HCODE43 Bit Offset */
#define JPEG_HUFFENC_AC_1_21_HCODE43(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 21: HCODE43 Bit Value */
#define JPEG_HUFFENC_AC_1_21_HLEN43_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 21: HLEN43 Bit Mask */
#define JPEG_HUFFENC_AC_1_21_HLEN43_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 21: HLEN43 Bit Offset */
#define JPEG_HUFFENC_AC_1_21_HLEN43(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 21: HLEN43 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_22 Register definition ===== */
#define JPEG_HUFFENC_AC_1_22_HCODE44_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 22: HCODE44 Bit Mask */
#define JPEG_HUFFENC_AC_1_22_HCODE44_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 22: HCODE44 Bit Offset */
#define JPEG_HUFFENC_AC_1_22_HCODE44(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 22: HCODE44 Bit Value */
#define JPEG_HUFFENC_AC_1_22_HLEN44_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 22: HLEN44 Bit Mask */
#define JPEG_HUFFENC_AC_1_22_HLEN44_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 22: HLEN44 Bit Offset */
#define JPEG_HUFFENC_AC_1_22_HLEN44(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 22: HLEN44 Bit Value */
#define JPEG_HUFFENC_AC_1_22_HCODE45_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 22: HCODE45 Bit Mask */
#define JPEG_HUFFENC_AC_1_22_HCODE45_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 22: HCODE45 Bit Offset */
#define JPEG_HUFFENC_AC_1_22_HCODE45(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 22: HCODE45 Bit Value */
#define JPEG_HUFFENC_AC_1_22_HLEN45_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 22: HLEN45 Bit Mask */
#define JPEG_HUFFENC_AC_1_22_HLEN45_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 22: HLEN45 Bit Offset */
#define JPEG_HUFFENC_AC_1_22_HLEN45(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 22: HLEN45 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_23 Register definition ===== */
#define JPEG_HUFFENC_AC_1_23_HCODE46_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 23: HCODE46 Bit Mask */
#define JPEG_HUFFENC_AC_1_23_HCODE46_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 23: HCODE46 Bit Offset */
#define JPEG_HUFFENC_AC_1_23_HCODE46(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 23: HCODE46 Bit Value */
#define JPEG_HUFFENC_AC_1_23_HLEN46_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 23: HLEN46 Bit Mask */
#define JPEG_HUFFENC_AC_1_23_HLEN46_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 23: HLEN46 Bit Offset */
#define JPEG_HUFFENC_AC_1_23_HLEN46(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 23: HLEN46 Bit Value */
#define JPEG_HUFFENC_AC_1_23_HCODE47_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 23: HCODE47 Bit Mask */
#define JPEG_HUFFENC_AC_1_23_HCODE47_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 23: HCODE47 Bit Offset */
#define JPEG_HUFFENC_AC_1_23_HCODE47(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 23: HCODE47 Bit Value */
#define JPEG_HUFFENC_AC_1_23_HLEN47_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 23: HLEN47 Bit Mask */
#define JPEG_HUFFENC_AC_1_23_HLEN47_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 23: HLEN47 Bit Offset */
#define JPEG_HUFFENC_AC_1_23_HLEN47(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 23: HLEN47 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_24 Register definition ===== */
#define JPEG_HUFFENC_AC_1_24_HCODE48_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 24: HCODE48 Bit Mask */
#define JPEG_HUFFENC_AC_1_24_HCODE48_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 24: HCODE48 Bit Offset */
#define JPEG_HUFFENC_AC_1_24_HCODE48(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 24: HCODE48 Bit Value */
#define JPEG_HUFFENC_AC_1_24_HLEN48_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 24: HLEN48 Bit Mask */
#define JPEG_HUFFENC_AC_1_24_HLEN48_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 24: HLEN48 Bit Offset */
#define JPEG_HUFFENC_AC_1_24_HLEN48(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 24: HLEN48 Bit Value */
#define JPEG_HUFFENC_AC_1_24_HCODE49_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 24: HCODE49 Bit Mask */
#define JPEG_HUFFENC_AC_1_24_HCODE49_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 24: HCODE49 Bit Offset */
#define JPEG_HUFFENC_AC_1_24_HCODE49(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 24: HCODE49 Bit Value */
#define JPEG_HUFFENC_AC_1_24_HLEN49_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 24: HLEN49 Bit Mask */
#define JPEG_HUFFENC_AC_1_24_HLEN49_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 24: HLEN49 Bit Offset */
#define JPEG_HUFFENC_AC_1_24_HLEN49(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 24: HLEN49 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_25 Register definition ===== */
#define JPEG_HUFFENC_AC_1_25_HCODE50_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 25: HCODE50 Bit Mask */
#define JPEG_HUFFENC_AC_1_25_HCODE50_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 25: HCODE50 Bit Offset */
#define JPEG_HUFFENC_AC_1_25_HCODE50(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 25: HCODE50 Bit Value */
#define JPEG_HUFFENC_AC_1_25_HLEN50_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 25: HLEN50 Bit Mask */
#define JPEG_HUFFENC_AC_1_25_HLEN50_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 25: HLEN50 Bit Offset */
#define JPEG_HUFFENC_AC_1_25_HLEN50(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 25: HLEN50 Bit Value */
#define JPEG_HUFFENC_AC_1_25_HCODE51_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 25: HCODE51 Bit Mask */
#define JPEG_HUFFENC_AC_1_25_HCODE51_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 25: HCODE51 Bit Offset */
#define JPEG_HUFFENC_AC_1_25_HCODE51(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 25: HCODE51 Bit Value */
#define JPEG_HUFFENC_AC_1_25_HLEN51_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 25: HLEN51 Bit Mask */
#define JPEG_HUFFENC_AC_1_25_HLEN51_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 25: HLEN51 Bit Offset */
#define JPEG_HUFFENC_AC_1_25_HLEN51(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 25: HLEN51 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_26 Register definition ===== */
#define JPEG_HUFFENC_AC_1_26_HCODE52_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 26: HCODE52 Bit Mask */
#define JPEG_HUFFENC_AC_1_26_HCODE52_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 26: HCODE52 Bit Offset */
#define JPEG_HUFFENC_AC_1_26_HCODE52(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 26: HCODE52 Bit Value */
#define JPEG_HUFFENC_AC_1_26_HLEN52_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 26: HLEN52 Bit Mask */
#define JPEG_HUFFENC_AC_1_26_HLEN52_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 26: HLEN52 Bit Offset */
#define JPEG_HUFFENC_AC_1_26_HLEN52(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 26: HLEN52 Bit Value */
#define JPEG_HUFFENC_AC_1_26_HCODE53_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 26: HCODE53 Bit Mask */
#define JPEG_HUFFENC_AC_1_26_HCODE53_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 26: HCODE53 Bit Offset */
#define JPEG_HUFFENC_AC_1_26_HCODE53(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 26: HCODE53 Bit Value */
#define JPEG_HUFFENC_AC_1_26_HLEN53_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 26: HLEN53 Bit Mask */
#define JPEG_HUFFENC_AC_1_26_HLEN53_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 26: HLEN53 Bit Offset */
#define JPEG_HUFFENC_AC_1_26_HLEN53(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 26: HLEN53 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_27 Register definition ===== */
#define JPEG_HUFFENC_AC_1_27_HCODE54_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 27: HCODE54 Bit Mask */
#define JPEG_HUFFENC_AC_1_27_HCODE54_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 27: HCODE54 Bit Offset */
#define JPEG_HUFFENC_AC_1_27_HCODE54(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 27: HCODE54 Bit Value */
#define JPEG_HUFFENC_AC_1_27_HLEN54_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 27: HLEN54 Bit Mask */
#define JPEG_HUFFENC_AC_1_27_HLEN54_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 27: HLEN54 Bit Offset */
#define JPEG_HUFFENC_AC_1_27_HLEN54(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 27: HLEN54 Bit Value */
#define JPEG_HUFFENC_AC_1_27_HCODE55_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 27: HCODE55 Bit Mask */
#define JPEG_HUFFENC_AC_1_27_HCODE55_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 27: HCODE55 Bit Offset */
#define JPEG_HUFFENC_AC_1_27_HCODE55(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 27: HCODE55 Bit Value */
#define JPEG_HUFFENC_AC_1_27_HLEN55_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 27: HLEN55 Bit Mask */
#define JPEG_HUFFENC_AC_1_27_HLEN55_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 27: HLEN55 Bit Offset */
#define JPEG_HUFFENC_AC_1_27_HLEN55(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 27: HLEN55 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_28 Register definition ===== */
#define JPEG_HUFFENC_AC_1_28_HCODE56_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 28: HCODE56 Bit Mask */
#define JPEG_HUFFENC_AC_1_28_HCODE56_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 28: HCODE56 Bit Offset */
#define JPEG_HUFFENC_AC_1_28_HCODE56(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 28: HCODE56 Bit Value */
#define JPEG_HUFFENC_AC_1_28_HLEN56_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 28: HLEN56 Bit Mask */
#define JPEG_HUFFENC_AC_1_28_HLEN56_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 28: HLEN56 Bit Offset */
#define JPEG_HUFFENC_AC_1_28_HLEN56(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 28: HLEN56 Bit Value */
#define JPEG_HUFFENC_AC_1_28_HCODE57_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 28: HCODE57 Bit Mask */
#define JPEG_HUFFENC_AC_1_28_HCODE57_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 28: HCODE57 Bit Offset */
#define JPEG_HUFFENC_AC_1_28_HCODE57(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 28: HCODE57 Bit Value */
#define JPEG_HUFFENC_AC_1_28_HLEN57_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 28: HLEN57 Bit Mask */
#define JPEG_HUFFENC_AC_1_28_HLEN57_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 28: HLEN57 Bit Offset */
#define JPEG_HUFFENC_AC_1_28_HLEN57(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 28: HLEN57 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_29 Register definition ===== */
#define JPEG_HUFFENC_AC_1_29_HCODE58_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 29: HCODE58 Bit Mask */
#define JPEG_HUFFENC_AC_1_29_HCODE58_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 29: HCODE58 Bit Offset */
#define JPEG_HUFFENC_AC_1_29_HCODE58(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 29: HCODE58 Bit Value */
#define JPEG_HUFFENC_AC_1_29_HLEN58_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 29: HLEN58 Bit Mask */
#define JPEG_HUFFENC_AC_1_29_HLEN58_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 29: HLEN58 Bit Offset */
#define JPEG_HUFFENC_AC_1_29_HLEN58(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 29: HLEN58 Bit Value */
#define JPEG_HUFFENC_AC_1_29_HCODE59_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 29: HCODE59 Bit Mask */
#define JPEG_HUFFENC_AC_1_29_HCODE59_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 29: HCODE59 Bit Offset */
#define JPEG_HUFFENC_AC_1_29_HCODE59(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 29: HCODE59 Bit Value */
#define JPEG_HUFFENC_AC_1_29_HLEN59_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 29: HLEN59 Bit Mask */
#define JPEG_HUFFENC_AC_1_29_HLEN59_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 29: HLEN59 Bit Offset */
#define JPEG_HUFFENC_AC_1_29_HLEN59(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 29: HLEN59 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_30 Register definition ===== */
#define JPEG_HUFFENC_AC_1_30_HCODE60_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 30: HCODE60 Bit Mask */
#define JPEG_HUFFENC_AC_1_30_HCODE60_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 30: HCODE60 Bit Offset */
#define JPEG_HUFFENC_AC_1_30_HCODE60(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 30: HCODE60 Bit Value */
#define JPEG_HUFFENC_AC_1_30_HLEN60_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 30: HLEN60 Bit Mask */
#define JPEG_HUFFENC_AC_1_30_HLEN60_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 30: HLEN60 Bit Offset */
#define JPEG_HUFFENC_AC_1_30_HLEN60(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 30: HLEN60 Bit Value */
#define JPEG_HUFFENC_AC_1_30_HCODE61_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 30: HCODE61 Bit Mask */
#define JPEG_HUFFENC_AC_1_30_HCODE61_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 30: HCODE61 Bit Offset */
#define JPEG_HUFFENC_AC_1_30_HCODE61(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 30: HCODE61 Bit Value */
#define JPEG_HUFFENC_AC_1_30_HLEN61_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 30: HLEN61 Bit Mask */
#define JPEG_HUFFENC_AC_1_30_HLEN61_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 30: HLEN61 Bit Offset */
#define JPEG_HUFFENC_AC_1_30_HLEN61(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 30: HLEN61 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_31 Register definition ===== */
#define JPEG_HUFFENC_AC_1_31_HCODE62_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 31: HCODE62 Bit Mask */
#define JPEG_HUFFENC_AC_1_31_HCODE62_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 31: HCODE62 Bit Offset */
#define JPEG_HUFFENC_AC_1_31_HCODE62(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 31: HCODE62 Bit Value */
#define JPEG_HUFFENC_AC_1_31_HLEN62_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 31: HLEN62 Bit Mask */
#define JPEG_HUFFENC_AC_1_31_HLEN62_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 31: HLEN62 Bit Offset */
#define JPEG_HUFFENC_AC_1_31_HLEN62(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 31: HLEN62 Bit Value */
#define JPEG_HUFFENC_AC_1_31_HCODE63_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 31: HCODE63 Bit Mask */
#define JPEG_HUFFENC_AC_1_31_HCODE63_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 31: HCODE63 Bit Offset */
#define JPEG_HUFFENC_AC_1_31_HCODE63(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 31: HCODE63 Bit Value */
#define JPEG_HUFFENC_AC_1_31_HLEN63_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 31: HLEN63 Bit Mask */
#define JPEG_HUFFENC_AC_1_31_HLEN63_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 31: HLEN63 Bit Offset */
#define JPEG_HUFFENC_AC_1_31_HLEN63(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 31: HLEN63 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_32 Register definition ===== */
#define JPEG_HUFFENC_AC_1_32_HCODE64_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 32: HCODE64 Bit Mask */
#define JPEG_HUFFENC_AC_1_32_HCODE64_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 32: HCODE64 Bit Offset */
#define JPEG_HUFFENC_AC_1_32_HCODE64(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 32: HCODE64 Bit Value */
#define JPEG_HUFFENC_AC_1_32_HLEN64_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 32: HLEN64 Bit Mask */
#define JPEG_HUFFENC_AC_1_32_HLEN64_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 32: HLEN64 Bit Offset */
#define JPEG_HUFFENC_AC_1_32_HLEN64(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 32: HLEN64 Bit Value */
#define JPEG_HUFFENC_AC_1_32_HCODE65_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 32: HCODE65 Bit Mask */
#define JPEG_HUFFENC_AC_1_32_HCODE65_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 32: HCODE65 Bit Offset */
#define JPEG_HUFFENC_AC_1_32_HCODE65(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 32: HCODE65 Bit Value */
#define JPEG_HUFFENC_AC_1_32_HLEN65_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 32: HLEN65 Bit Mask */
#define JPEG_HUFFENC_AC_1_32_HLEN65_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 32: HLEN65 Bit Offset */
#define JPEG_HUFFENC_AC_1_32_HLEN65(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 32: HLEN65 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_33 Register definition ===== */
#define JPEG_HUFFENC_AC_1_33_HCODE66_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 33: HCODE66 Bit Mask */
#define JPEG_HUFFENC_AC_1_33_HCODE66_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 33: HCODE66 Bit Offset */
#define JPEG_HUFFENC_AC_1_33_HCODE66(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 33: HCODE66 Bit Value */
#define JPEG_HUFFENC_AC_1_33_HLEN66_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 33: HLEN66 Bit Mask */
#define JPEG_HUFFENC_AC_1_33_HLEN66_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 33: HLEN66 Bit Offset */
#define JPEG_HUFFENC_AC_1_33_HLEN66(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 33: HLEN66 Bit Value */
#define JPEG_HUFFENC_AC_1_33_HCODE67_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 33: HCODE67 Bit Mask */
#define JPEG_HUFFENC_AC_1_33_HCODE67_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 33: HCODE67 Bit Offset */
#define JPEG_HUFFENC_AC_1_33_HCODE67(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 33: HCODE67 Bit Value */
#define JPEG_HUFFENC_AC_1_33_HLEN67_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 33: HLEN67 Bit Mask */
#define JPEG_HUFFENC_AC_1_33_HLEN67_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 33: HLEN67 Bit Offset */
#define JPEG_HUFFENC_AC_1_33_HLEN67(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 33: HLEN67 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_34 Register definition ===== */
#define JPEG_HUFFENC_AC_1_34_HCODE68_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 34: HCODE68 Bit Mask */
#define JPEG_HUFFENC_AC_1_34_HCODE68_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 34: HCODE68 Bit Offset */
#define JPEG_HUFFENC_AC_1_34_HCODE68(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 34: HCODE68 Bit Value */
#define JPEG_HUFFENC_AC_1_34_HLEN68_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 34: HLEN68 Bit Mask */
#define JPEG_HUFFENC_AC_1_34_HLEN68_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 34: HLEN68 Bit Offset */
#define JPEG_HUFFENC_AC_1_34_HLEN68(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 34: HLEN68 Bit Value */
#define JPEG_HUFFENC_AC_1_34_HCODE69_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 34: HCODE69 Bit Mask */
#define JPEG_HUFFENC_AC_1_34_HCODE69_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 34: HCODE69 Bit Offset */
#define JPEG_HUFFENC_AC_1_34_HCODE69(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 34: HCODE69 Bit Value */
#define JPEG_HUFFENC_AC_1_34_HLEN69_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 34: HLEN69 Bit Mask */
#define JPEG_HUFFENC_AC_1_34_HLEN69_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 34: HLEN69 Bit Offset */
#define JPEG_HUFFENC_AC_1_34_HLEN69(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 34: HLEN69 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_35 Register definition ===== */
#define JPEG_HUFFENC_AC_1_35_HCODE70_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 35: HCODE70 Bit Mask */
#define JPEG_HUFFENC_AC_1_35_HCODE70_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 35: HCODE70 Bit Offset */
#define JPEG_HUFFENC_AC_1_35_HCODE70(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 35: HCODE70 Bit Value */
#define JPEG_HUFFENC_AC_1_35_HLEN70_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 35: HLEN70 Bit Mask */
#define JPEG_HUFFENC_AC_1_35_HLEN70_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 35: HLEN70 Bit Offset */
#define JPEG_HUFFENC_AC_1_35_HLEN70(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 35: HLEN70 Bit Value */
#define JPEG_HUFFENC_AC_1_35_HCODE71_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 35: HCODE71 Bit Mask */
#define JPEG_HUFFENC_AC_1_35_HCODE71_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 35: HCODE71 Bit Offset */
#define JPEG_HUFFENC_AC_1_35_HCODE71(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 35: HCODE71 Bit Value */
#define JPEG_HUFFENC_AC_1_35_HLEN71_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 35: HLEN71 Bit Mask */
#define JPEG_HUFFENC_AC_1_35_HLEN71_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 35: HLEN71 Bit Offset */
#define JPEG_HUFFENC_AC_1_35_HLEN71(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 35: HLEN71 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_36 Register definition ===== */
#define JPEG_HUFFENC_AC_1_36_HCODE72_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 36: HCODE72 Bit Mask */
#define JPEG_HUFFENC_AC_1_36_HCODE72_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 36: HCODE72 Bit Offset */
#define JPEG_HUFFENC_AC_1_36_HCODE72(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 36: HCODE72 Bit Value */
#define JPEG_HUFFENC_AC_1_36_HLEN72_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 36: HLEN72 Bit Mask */
#define JPEG_HUFFENC_AC_1_36_HLEN72_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 36: HLEN72 Bit Offset */
#define JPEG_HUFFENC_AC_1_36_HLEN72(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 36: HLEN72 Bit Value */
#define JPEG_HUFFENC_AC_1_36_HCODE73_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 36: HCODE73 Bit Mask */
#define JPEG_HUFFENC_AC_1_36_HCODE73_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 36: HCODE73 Bit Offset */
#define JPEG_HUFFENC_AC_1_36_HCODE73(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 36: HCODE73 Bit Value */
#define JPEG_HUFFENC_AC_1_36_HLEN73_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 36: HLEN73 Bit Mask */
#define JPEG_HUFFENC_AC_1_36_HLEN73_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 36: HLEN73 Bit Offset */
#define JPEG_HUFFENC_AC_1_36_HLEN73(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 36: HLEN73 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_37 Register definition ===== */
#define JPEG_HUFFENC_AC_1_37_HCODE74_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 37: HCODE74 Bit Mask */
#define JPEG_HUFFENC_AC_1_37_HCODE74_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 37: HCODE74 Bit Offset */
#define JPEG_HUFFENC_AC_1_37_HCODE74(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 37: HCODE74 Bit Value */
#define JPEG_HUFFENC_AC_1_37_HLEN74_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 37: HLEN74 Bit Mask */
#define JPEG_HUFFENC_AC_1_37_HLEN74_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 37: HLEN74 Bit Offset */
#define JPEG_HUFFENC_AC_1_37_HLEN74(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 37: HLEN74 Bit Value */
#define JPEG_HUFFENC_AC_1_37_HCODE75_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 37: HCODE75 Bit Mask */
#define JPEG_HUFFENC_AC_1_37_HCODE75_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 37: HCODE75 Bit Offset */
#define JPEG_HUFFENC_AC_1_37_HCODE75(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 37: HCODE75 Bit Value */
#define JPEG_HUFFENC_AC_1_37_HLEN75_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 37: HLEN75 Bit Mask */
#define JPEG_HUFFENC_AC_1_37_HLEN75_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 37: HLEN75 Bit Offset */
#define JPEG_HUFFENC_AC_1_37_HLEN75(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 37: HLEN75 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_38 Register definition ===== */
#define JPEG_HUFFENC_AC_1_38_HCODE76_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 38: HCODE76 Bit Mask */
#define JPEG_HUFFENC_AC_1_38_HCODE76_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 38: HCODE76 Bit Offset */
#define JPEG_HUFFENC_AC_1_38_HCODE76(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 38: HCODE76 Bit Value */
#define JPEG_HUFFENC_AC_1_38_HLEN76_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 38: HLEN76 Bit Mask */
#define JPEG_HUFFENC_AC_1_38_HLEN76_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 38: HLEN76 Bit Offset */
#define JPEG_HUFFENC_AC_1_38_HLEN76(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 38: HLEN76 Bit Value */
#define JPEG_HUFFENC_AC_1_38_HCODE77_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 38: HCODE77 Bit Mask */
#define JPEG_HUFFENC_AC_1_38_HCODE77_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 38: HCODE77 Bit Offset */
#define JPEG_HUFFENC_AC_1_38_HCODE77(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 38: HCODE77 Bit Value */
#define JPEG_HUFFENC_AC_1_38_HLEN77_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 38: HLEN77 Bit Mask */
#define JPEG_HUFFENC_AC_1_38_HLEN77_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 38: HLEN77 Bit Offset */
#define JPEG_HUFFENC_AC_1_38_HLEN77(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 38: HLEN77 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_39 Register definition ===== */
#define JPEG_HUFFENC_AC_1_39_HCODE78_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 39: HCODE78 Bit Mask */
#define JPEG_HUFFENC_AC_1_39_HCODE78_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 39: HCODE78 Bit Offset */
#define JPEG_HUFFENC_AC_1_39_HCODE78(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 39: HCODE78 Bit Value */
#define JPEG_HUFFENC_AC_1_39_HLEN78_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 39: HLEN78 Bit Mask */
#define JPEG_HUFFENC_AC_1_39_HLEN78_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 39: HLEN78 Bit Offset */
#define JPEG_HUFFENC_AC_1_39_HLEN78(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 39: HLEN78 Bit Value */
#define JPEG_HUFFENC_AC_1_39_HCODE79_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 39: HCODE79 Bit Mask */
#define JPEG_HUFFENC_AC_1_39_HCODE79_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 39: HCODE79 Bit Offset */
#define JPEG_HUFFENC_AC_1_39_HCODE79(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 39: HCODE79 Bit Value */
#define JPEG_HUFFENC_AC_1_39_HLEN79_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 39: HLEN79 Bit Mask */
#define JPEG_HUFFENC_AC_1_39_HLEN79_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 39: HLEN79 Bit Offset */
#define JPEG_HUFFENC_AC_1_39_HLEN79(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 39: HLEN79 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_40 Register definition ===== */
#define JPEG_HUFFENC_AC_1_40_HCODE80_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 40: HCODE80 Bit Mask */
#define JPEG_HUFFENC_AC_1_40_HCODE80_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 40: HCODE80 Bit Offset */
#define JPEG_HUFFENC_AC_1_40_HCODE80(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 40: HCODE80 Bit Value */
#define JPEG_HUFFENC_AC_1_40_HLEN80_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 40: HLEN80 Bit Mask */
#define JPEG_HUFFENC_AC_1_40_HLEN80_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 40: HLEN80 Bit Offset */
#define JPEG_HUFFENC_AC_1_40_HLEN80(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 40: HLEN80 Bit Value */
#define JPEG_HUFFENC_AC_1_40_HCODE81_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 40: HCODE81 Bit Mask */
#define JPEG_HUFFENC_AC_1_40_HCODE81_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 40: HCODE81 Bit Offset */
#define JPEG_HUFFENC_AC_1_40_HCODE81(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 40: HCODE81 Bit Value */
#define JPEG_HUFFENC_AC_1_40_HLEN81_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 40: HLEN81 Bit Mask */
#define JPEG_HUFFENC_AC_1_40_HLEN81_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 40: HLEN81 Bit Offset */
#define JPEG_HUFFENC_AC_1_40_HLEN81(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 40: HLEN81 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_41 Register definition ===== */
#define JPEG_HUFFENC_AC_1_41_HCODE82_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 41: HCODE82 Bit Mask */
#define JPEG_HUFFENC_AC_1_41_HCODE82_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 41: HCODE82 Bit Offset */
#define JPEG_HUFFENC_AC_1_41_HCODE82(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 41: HCODE82 Bit Value */
#define JPEG_HUFFENC_AC_1_41_HLEN82_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 41: HLEN82 Bit Mask */
#define JPEG_HUFFENC_AC_1_41_HLEN82_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 41: HLEN82 Bit Offset */
#define JPEG_HUFFENC_AC_1_41_HLEN82(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 41: HLEN82 Bit Value */
#define JPEG_HUFFENC_AC_1_41_HCODE83_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 41: HCODE83 Bit Mask */
#define JPEG_HUFFENC_AC_1_41_HCODE83_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 41: HCODE83 Bit Offset */
#define JPEG_HUFFENC_AC_1_41_HCODE83(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 41: HCODE83 Bit Value */
#define JPEG_HUFFENC_AC_1_41_HLEN83_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 41: HLEN83 Bit Mask */
#define JPEG_HUFFENC_AC_1_41_HLEN83_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 41: HLEN83 Bit Offset */
#define JPEG_HUFFENC_AC_1_41_HLEN83(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 41: HLEN83 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_42 Register definition ===== */
#define JPEG_HUFFENC_AC_1_42_HCODE84_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 42: HCODE84 Bit Mask */
#define JPEG_HUFFENC_AC_1_42_HCODE84_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 42: HCODE84 Bit Offset */
#define JPEG_HUFFENC_AC_1_42_HCODE84(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 42: HCODE84 Bit Value */
#define JPEG_HUFFENC_AC_1_42_HLEN84_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 42: HLEN84 Bit Mask */
#define JPEG_HUFFENC_AC_1_42_HLEN84_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 42: HLEN84 Bit Offset */
#define JPEG_HUFFENC_AC_1_42_HLEN84(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 42: HLEN84 Bit Value */
#define JPEG_HUFFENC_AC_1_42_HCODE85_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 42: HCODE85 Bit Mask */
#define JPEG_HUFFENC_AC_1_42_HCODE85_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 42: HCODE85 Bit Offset */
#define JPEG_HUFFENC_AC_1_42_HCODE85(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 42: HCODE85 Bit Value */
#define JPEG_HUFFENC_AC_1_42_HLEN85_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 42: HLEN85 Bit Mask */
#define JPEG_HUFFENC_AC_1_42_HLEN85_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 42: HLEN85 Bit Offset */
#define JPEG_HUFFENC_AC_1_42_HLEN85(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 42: HLEN85 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_43 Register definition ===== */
#define JPEG_HUFFENC_AC_1_43_HCODE86_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 43: HCODE86 Bit Mask */
#define JPEG_HUFFENC_AC_1_43_HCODE86_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 43: HCODE86 Bit Offset */
#define JPEG_HUFFENC_AC_1_43_HCODE86(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 43: HCODE86 Bit Value */
#define JPEG_HUFFENC_AC_1_43_HLEN86_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 43: HLEN86 Bit Mask */
#define JPEG_HUFFENC_AC_1_43_HLEN86_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 43: HLEN86 Bit Offset */
#define JPEG_HUFFENC_AC_1_43_HLEN86(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 43: HLEN86 Bit Value */
#define JPEG_HUFFENC_AC_1_43_HCODE87_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 43: HCODE87 Bit Mask */
#define JPEG_HUFFENC_AC_1_43_HCODE87_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 43: HCODE87 Bit Offset */
#define JPEG_HUFFENC_AC_1_43_HCODE87(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 43: HCODE87 Bit Value */
#define JPEG_HUFFENC_AC_1_43_HLEN87_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 43: HLEN87 Bit Mask */
#define JPEG_HUFFENC_AC_1_43_HLEN87_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 43: HLEN87 Bit Offset */
#define JPEG_HUFFENC_AC_1_43_HLEN87(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 43: HLEN87 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_44 Register definition ===== */
#define JPEG_HUFFENC_AC_1_44_HCODE88_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 44: HCODE88 Bit Mask */
#define JPEG_HUFFENC_AC_1_44_HCODE88_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 44: HCODE88 Bit Offset */
#define JPEG_HUFFENC_AC_1_44_HCODE88(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 44: HCODE88 Bit Value */
#define JPEG_HUFFENC_AC_1_44_HLEN88_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 44: HLEN88 Bit Mask */
#define JPEG_HUFFENC_AC_1_44_HLEN88_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 44: HLEN88 Bit Offset */
#define JPEG_HUFFENC_AC_1_44_HLEN88(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 44: HLEN88 Bit Value */
#define JPEG_HUFFENC_AC_1_44_HCODE89_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 44: HCODE89 Bit Mask */
#define JPEG_HUFFENC_AC_1_44_HCODE89_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 44: HCODE89 Bit Offset */
#define JPEG_HUFFENC_AC_1_44_HCODE89(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 44: HCODE89 Bit Value */
#define JPEG_HUFFENC_AC_1_44_HLEN89_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 44: HLEN89 Bit Mask */
#define JPEG_HUFFENC_AC_1_44_HLEN89_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 44: HLEN89 Bit Offset */
#define JPEG_HUFFENC_AC_1_44_HLEN89(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 44: HLEN89 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_45 Register definition ===== */
#define JPEG_HUFFENC_AC_1_45_HCODE90_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 45: HCODE90 Bit Mask */
#define JPEG_HUFFENC_AC_1_45_HCODE90_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 45: HCODE90 Bit Offset */
#define JPEG_HUFFENC_AC_1_45_HCODE90(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 45: HCODE90 Bit Value */
#define JPEG_HUFFENC_AC_1_45_HLEN90_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 45: HLEN90 Bit Mask */
#define JPEG_HUFFENC_AC_1_45_HLEN90_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 45: HLEN90 Bit Offset */
#define JPEG_HUFFENC_AC_1_45_HLEN90(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 45: HLEN90 Bit Value */
#define JPEG_HUFFENC_AC_1_45_HCODE91_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 45: HCODE91 Bit Mask */
#define JPEG_HUFFENC_AC_1_45_HCODE91_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 45: HCODE91 Bit Offset */
#define JPEG_HUFFENC_AC_1_45_HCODE91(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 45: HCODE91 Bit Value */
#define JPEG_HUFFENC_AC_1_45_HLEN91_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 45: HLEN91 Bit Mask */
#define JPEG_HUFFENC_AC_1_45_HLEN91_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 45: HLEN91 Bit Offset */
#define JPEG_HUFFENC_AC_1_45_HLEN91(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 45: HLEN91 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_46 Register definition ===== */
#define JPEG_HUFFENC_AC_1_46_HCODE92_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 46: HCODE92 Bit Mask */
#define JPEG_HUFFENC_AC_1_46_HCODE92_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 46: HCODE92 Bit Offset */
#define JPEG_HUFFENC_AC_1_46_HCODE92(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 46: HCODE92 Bit Value */
#define JPEG_HUFFENC_AC_1_46_HLEN92_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 46: HLEN92 Bit Mask */
#define JPEG_HUFFENC_AC_1_46_HLEN92_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 46: HLEN92 Bit Offset */
#define JPEG_HUFFENC_AC_1_46_HLEN92(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 46: HLEN92 Bit Value */
#define JPEG_HUFFENC_AC_1_46_HCODE93_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 46: HCODE93 Bit Mask */
#define JPEG_HUFFENC_AC_1_46_HCODE93_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 46: HCODE93 Bit Offset */
#define JPEG_HUFFENC_AC_1_46_HCODE93(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 46: HCODE93 Bit Value */
#define JPEG_HUFFENC_AC_1_46_HLEN93_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 46: HLEN93 Bit Mask */
#define JPEG_HUFFENC_AC_1_46_HLEN93_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 46: HLEN93 Bit Offset */
#define JPEG_HUFFENC_AC_1_46_HLEN93(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 46: HLEN93 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_47 Register definition ===== */
#define JPEG_HUFFENC_AC_1_47_HCODE94_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 47: HCODE94 Bit Mask */
#define JPEG_HUFFENC_AC_1_47_HCODE94_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 47: HCODE94 Bit Offset */
#define JPEG_HUFFENC_AC_1_47_HCODE94(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 47: HCODE94 Bit Value */
#define JPEG_HUFFENC_AC_1_47_HLEN94_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 47: HLEN94 Bit Mask */
#define JPEG_HUFFENC_AC_1_47_HLEN94_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 47: HLEN94 Bit Offset */
#define JPEG_HUFFENC_AC_1_47_HLEN94(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 47: HLEN94 Bit Value */
#define JPEG_HUFFENC_AC_1_47_HCODE95_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 47: HCODE95 Bit Mask */
#define JPEG_HUFFENC_AC_1_47_HCODE95_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 47: HCODE95 Bit Offset */
#define JPEG_HUFFENC_AC_1_47_HCODE95(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 47: HCODE95 Bit Value */
#define JPEG_HUFFENC_AC_1_47_HLEN95_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 47: HLEN95 Bit Mask */
#define JPEG_HUFFENC_AC_1_47_HLEN95_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 47: HLEN95 Bit Offset */
#define JPEG_HUFFENC_AC_1_47_HLEN95(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 47: HLEN95 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_48 Register definition ===== */
#define JPEG_HUFFENC_AC_1_48_HCODE96_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 48: HCODE96 Bit Mask */
#define JPEG_HUFFENC_AC_1_48_HCODE96_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 48: HCODE96 Bit Offset */
#define JPEG_HUFFENC_AC_1_48_HCODE96(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 48: HCODE96 Bit Value */
#define JPEG_HUFFENC_AC_1_48_HLEN96_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 48: HLEN96 Bit Mask */
#define JPEG_HUFFENC_AC_1_48_HLEN96_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 48: HLEN96 Bit Offset */
#define JPEG_HUFFENC_AC_1_48_HLEN96(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 48: HLEN96 Bit Value */
#define JPEG_HUFFENC_AC_1_48_HCODE97_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 48: HCODE97 Bit Mask */
#define JPEG_HUFFENC_AC_1_48_HCODE97_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 48: HCODE97 Bit Offset */
#define JPEG_HUFFENC_AC_1_48_HCODE97(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 48: HCODE97 Bit Value */
#define JPEG_HUFFENC_AC_1_48_HLEN97_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 48: HLEN97 Bit Mask */
#define JPEG_HUFFENC_AC_1_48_HLEN97_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 48: HLEN97 Bit Offset */
#define JPEG_HUFFENC_AC_1_48_HLEN97(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 48: HLEN97 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_49 Register definition ===== */
#define JPEG_HUFFENC_AC_1_49_HCODE98_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 49: HCODE98 Bit Mask */
#define JPEG_HUFFENC_AC_1_49_HCODE98_OFS                  0U                                          /*!< JPEG HUFFENC AC 1 49: HCODE98 Bit Offset */
#define JPEG_HUFFENC_AC_1_49_HCODE98(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 49: HCODE98 Bit Value */
#define JPEG_HUFFENC_AC_1_49_HLEN98_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 49: HLEN98 Bit Mask */
#define JPEG_HUFFENC_AC_1_49_HLEN98_OFS                   8U                                          /*!< JPEG HUFFENC AC 1 49: HLEN98 Bit Offset */
#define JPEG_HUFFENC_AC_1_49_HLEN98(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 49: HLEN98 Bit Value */
#define JPEG_HUFFENC_AC_1_49_HCODE99_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 49: HCODE99 Bit Mask */
#define JPEG_HUFFENC_AC_1_49_HCODE99_OFS                  16U                                          /*!< JPEG HUFFENC AC 1 49: HCODE99 Bit Offset */
#define JPEG_HUFFENC_AC_1_49_HCODE99(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 49: HCODE99 Bit Value */
#define JPEG_HUFFENC_AC_1_49_HLEN99_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 49: HLEN99 Bit Mask */
#define JPEG_HUFFENC_AC_1_49_HLEN99_OFS                   24U                                          /*!< JPEG HUFFENC AC 1 49: HLEN99 Bit Offset */
#define JPEG_HUFFENC_AC_1_49_HLEN99(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 49: HLEN99 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_50 Register definition ===== */
#define JPEG_HUFFENC_AC_1_50_HCODE100_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 50: HCODE100 Bit Mask */
#define JPEG_HUFFENC_AC_1_50_HCODE100_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 50: HCODE100 Bit Offset */
#define JPEG_HUFFENC_AC_1_50_HCODE100(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 50: HCODE100 Bit Value */
#define JPEG_HUFFENC_AC_1_50_HLEN100_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 50: HLEN100 Bit Mask */
#define JPEG_HUFFENC_AC_1_50_HLEN100_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 50: HLEN100 Bit Offset */
#define JPEG_HUFFENC_AC_1_50_HLEN100(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 50: HLEN100 Bit Value */
#define JPEG_HUFFENC_AC_1_50_HCODE101_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 50: HCODE101 Bit Mask */
#define JPEG_HUFFENC_AC_1_50_HCODE101_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 50: HCODE101 Bit Offset */
#define JPEG_HUFFENC_AC_1_50_HCODE101(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 50: HCODE101 Bit Value */
#define JPEG_HUFFENC_AC_1_50_HLEN101_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 50: HLEN101 Bit Mask */
#define JPEG_HUFFENC_AC_1_50_HLEN101_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 50: HLEN101 Bit Offset */
#define JPEG_HUFFENC_AC_1_50_HLEN101(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 50: HLEN101 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_51 Register definition ===== */
#define JPEG_HUFFENC_AC_1_51_HCODE102_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 51: HCODE102 Bit Mask */
#define JPEG_HUFFENC_AC_1_51_HCODE102_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 51: HCODE102 Bit Offset */
#define JPEG_HUFFENC_AC_1_51_HCODE102(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 51: HCODE102 Bit Value */
#define JPEG_HUFFENC_AC_1_51_HLEN102_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 51: HLEN102 Bit Mask */
#define JPEG_HUFFENC_AC_1_51_HLEN102_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 51: HLEN102 Bit Offset */
#define JPEG_HUFFENC_AC_1_51_HLEN102(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 51: HLEN102 Bit Value */
#define JPEG_HUFFENC_AC_1_51_HCODE103_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 51: HCODE103 Bit Mask */
#define JPEG_HUFFENC_AC_1_51_HCODE103_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 51: HCODE103 Bit Offset */
#define JPEG_HUFFENC_AC_1_51_HCODE103(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 51: HCODE103 Bit Value */
#define JPEG_HUFFENC_AC_1_51_HLEN103_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 51: HLEN103 Bit Mask */
#define JPEG_HUFFENC_AC_1_51_HLEN103_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 51: HLEN103 Bit Offset */
#define JPEG_HUFFENC_AC_1_51_HLEN103(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 51: HLEN103 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_52 Register definition ===== */
#define JPEG_HUFFENC_AC_1_52_HCODE104_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 52: HCODE104 Bit Mask */
#define JPEG_HUFFENC_AC_1_52_HCODE104_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 52: HCODE104 Bit Offset */
#define JPEG_HUFFENC_AC_1_52_HCODE104(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 52: HCODE104 Bit Value */
#define JPEG_HUFFENC_AC_1_52_HLEN104_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 52: HLEN104 Bit Mask */
#define JPEG_HUFFENC_AC_1_52_HLEN104_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 52: HLEN104 Bit Offset */
#define JPEG_HUFFENC_AC_1_52_HLEN104(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 52: HLEN104 Bit Value */
#define JPEG_HUFFENC_AC_1_52_HCODE105_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 52: HCODE105 Bit Mask */
#define JPEG_HUFFENC_AC_1_52_HCODE105_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 52: HCODE105 Bit Offset */
#define JPEG_HUFFENC_AC_1_52_HCODE105(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 52: HCODE105 Bit Value */
#define JPEG_HUFFENC_AC_1_52_HLEN105_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 52: HLEN105 Bit Mask */
#define JPEG_HUFFENC_AC_1_52_HLEN105_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 52: HLEN105 Bit Offset */
#define JPEG_HUFFENC_AC_1_52_HLEN105(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 52: HLEN105 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_53 Register definition ===== */
#define JPEG_HUFFENC_AC_1_53_HCODE106_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 53: HCODE106 Bit Mask */
#define JPEG_HUFFENC_AC_1_53_HCODE106_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 53: HCODE106 Bit Offset */
#define JPEG_HUFFENC_AC_1_53_HCODE106(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 53: HCODE106 Bit Value */
#define JPEG_HUFFENC_AC_1_53_HLEN106_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 53: HLEN106 Bit Mask */
#define JPEG_HUFFENC_AC_1_53_HLEN106_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 53: HLEN106 Bit Offset */
#define JPEG_HUFFENC_AC_1_53_HLEN106(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 53: HLEN106 Bit Value */
#define JPEG_HUFFENC_AC_1_53_HCODE107_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 53: HCODE107 Bit Mask */
#define JPEG_HUFFENC_AC_1_53_HCODE107_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 53: HCODE107 Bit Offset */
#define JPEG_HUFFENC_AC_1_53_HCODE107(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 53: HCODE107 Bit Value */
#define JPEG_HUFFENC_AC_1_53_HLEN107_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 53: HLEN107 Bit Mask */
#define JPEG_HUFFENC_AC_1_53_HLEN107_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 53: HLEN107 Bit Offset */
#define JPEG_HUFFENC_AC_1_53_HLEN107(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 53: HLEN107 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_54 Register definition ===== */
#define JPEG_HUFFENC_AC_1_54_HCODE108_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 54: HCODE108 Bit Mask */
#define JPEG_HUFFENC_AC_1_54_HCODE108_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 54: HCODE108 Bit Offset */
#define JPEG_HUFFENC_AC_1_54_HCODE108(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 54: HCODE108 Bit Value */
#define JPEG_HUFFENC_AC_1_54_HLEN108_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 54: HLEN108 Bit Mask */
#define JPEG_HUFFENC_AC_1_54_HLEN108_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 54: HLEN108 Bit Offset */
#define JPEG_HUFFENC_AC_1_54_HLEN108(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 54: HLEN108 Bit Value */
#define JPEG_HUFFENC_AC_1_54_HCODE109_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 54: HCODE109 Bit Mask */
#define JPEG_HUFFENC_AC_1_54_HCODE109_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 54: HCODE109 Bit Offset */
#define JPEG_HUFFENC_AC_1_54_HCODE109(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 54: HCODE109 Bit Value */
#define JPEG_HUFFENC_AC_1_54_HLEN109_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 54: HLEN109 Bit Mask */
#define JPEG_HUFFENC_AC_1_54_HLEN109_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 54: HLEN109 Bit Offset */
#define JPEG_HUFFENC_AC_1_54_HLEN109(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 54: HLEN109 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_55 Register definition ===== */
#define JPEG_HUFFENC_AC_1_55_HCODE110_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 55: HCODE110 Bit Mask */
#define JPEG_HUFFENC_AC_1_55_HCODE110_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 55: HCODE110 Bit Offset */
#define JPEG_HUFFENC_AC_1_55_HCODE110(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 55: HCODE110 Bit Value */
#define JPEG_HUFFENC_AC_1_55_HLEN110_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 55: HLEN110 Bit Mask */
#define JPEG_HUFFENC_AC_1_55_HLEN110_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 55: HLEN110 Bit Offset */
#define JPEG_HUFFENC_AC_1_55_HLEN110(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 55: HLEN110 Bit Value */
#define JPEG_HUFFENC_AC_1_55_HCODE111_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 55: HCODE111 Bit Mask */
#define JPEG_HUFFENC_AC_1_55_HCODE111_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 55: HCODE111 Bit Offset */
#define JPEG_HUFFENC_AC_1_55_HCODE111(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 55: HCODE111 Bit Value */
#define JPEG_HUFFENC_AC_1_55_HLEN111_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 55: HLEN111 Bit Mask */
#define JPEG_HUFFENC_AC_1_55_HLEN111_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 55: HLEN111 Bit Offset */
#define JPEG_HUFFENC_AC_1_55_HLEN111(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 55: HLEN111 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_56 Register definition ===== */
#define JPEG_HUFFENC_AC_1_56_HCODE112_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 56: HCODE112 Bit Mask */
#define JPEG_HUFFENC_AC_1_56_HCODE112_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 56: HCODE112 Bit Offset */
#define JPEG_HUFFENC_AC_1_56_HCODE112(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 56: HCODE112 Bit Value */
#define JPEG_HUFFENC_AC_1_56_HLEN112_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 56: HLEN112 Bit Mask */
#define JPEG_HUFFENC_AC_1_56_HLEN112_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 56: HLEN112 Bit Offset */
#define JPEG_HUFFENC_AC_1_56_HLEN112(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 56: HLEN112 Bit Value */
#define JPEG_HUFFENC_AC_1_56_HCODE113_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 56: HCODE113 Bit Mask */
#define JPEG_HUFFENC_AC_1_56_HCODE113_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 56: HCODE113 Bit Offset */
#define JPEG_HUFFENC_AC_1_56_HCODE113(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 56: HCODE113 Bit Value */
#define JPEG_HUFFENC_AC_1_56_HLEN113_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 56: HLEN113 Bit Mask */
#define JPEG_HUFFENC_AC_1_56_HLEN113_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 56: HLEN113 Bit Offset */
#define JPEG_HUFFENC_AC_1_56_HLEN113(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 56: HLEN113 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_57 Register definition ===== */
#define JPEG_HUFFENC_AC_1_57_HCODE114_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 57: HCODE114 Bit Mask */
#define JPEG_HUFFENC_AC_1_57_HCODE114_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 57: HCODE114 Bit Offset */
#define JPEG_HUFFENC_AC_1_57_HCODE114(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 57: HCODE114 Bit Value */
#define JPEG_HUFFENC_AC_1_57_HLEN114_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 57: HLEN114 Bit Mask */
#define JPEG_HUFFENC_AC_1_57_HLEN114_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 57: HLEN114 Bit Offset */
#define JPEG_HUFFENC_AC_1_57_HLEN114(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 57: HLEN114 Bit Value */
#define JPEG_HUFFENC_AC_1_57_HCODE115_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 57: HCODE115 Bit Mask */
#define JPEG_HUFFENC_AC_1_57_HCODE115_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 57: HCODE115 Bit Offset */
#define JPEG_HUFFENC_AC_1_57_HCODE115(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 57: HCODE115 Bit Value */
#define JPEG_HUFFENC_AC_1_57_HLEN115_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 57: HLEN115 Bit Mask */
#define JPEG_HUFFENC_AC_1_57_HLEN115_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 57: HLEN115 Bit Offset */
#define JPEG_HUFFENC_AC_1_57_HLEN115(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 57: HLEN115 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_58 Register definition ===== */
#define JPEG_HUFFENC_AC_1_58_HCODE116_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 58: HCODE116 Bit Mask */
#define JPEG_HUFFENC_AC_1_58_HCODE116_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 58: HCODE116 Bit Offset */
#define JPEG_HUFFENC_AC_1_58_HCODE116(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 58: HCODE116 Bit Value */
#define JPEG_HUFFENC_AC_1_58_HLEN116_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 58: HLEN116 Bit Mask */
#define JPEG_HUFFENC_AC_1_58_HLEN116_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 58: HLEN116 Bit Offset */
#define JPEG_HUFFENC_AC_1_58_HLEN116(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 58: HLEN116 Bit Value */
#define JPEG_HUFFENC_AC_1_58_HCODE117_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 58: HCODE117 Bit Mask */
#define JPEG_HUFFENC_AC_1_58_HCODE117_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 58: HCODE117 Bit Offset */
#define JPEG_HUFFENC_AC_1_58_HCODE117(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 58: HCODE117 Bit Value */
#define JPEG_HUFFENC_AC_1_58_HLEN117_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 58: HLEN117 Bit Mask */
#define JPEG_HUFFENC_AC_1_58_HLEN117_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 58: HLEN117 Bit Offset */
#define JPEG_HUFFENC_AC_1_58_HLEN117(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 58: HLEN117 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_59 Register definition ===== */
#define JPEG_HUFFENC_AC_1_59_HCODE118_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 59: HCODE118 Bit Mask */
#define JPEG_HUFFENC_AC_1_59_HCODE118_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 59: HCODE118 Bit Offset */
#define JPEG_HUFFENC_AC_1_59_HCODE118(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 59: HCODE118 Bit Value */
#define JPEG_HUFFENC_AC_1_59_HLEN118_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 59: HLEN118 Bit Mask */
#define JPEG_HUFFENC_AC_1_59_HLEN118_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 59: HLEN118 Bit Offset */
#define JPEG_HUFFENC_AC_1_59_HLEN118(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 59: HLEN118 Bit Value */
#define JPEG_HUFFENC_AC_1_59_HCODE119_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 59: HCODE119 Bit Mask */
#define JPEG_HUFFENC_AC_1_59_HCODE119_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 59: HCODE119 Bit Offset */
#define JPEG_HUFFENC_AC_1_59_HCODE119(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 59: HCODE119 Bit Value */
#define JPEG_HUFFENC_AC_1_59_HLEN119_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 59: HLEN119 Bit Mask */
#define JPEG_HUFFENC_AC_1_59_HLEN119_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 59: HLEN119 Bit Offset */
#define JPEG_HUFFENC_AC_1_59_HLEN119(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 59: HLEN119 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_60 Register definition ===== */
#define JPEG_HUFFENC_AC_1_60_HCODE120_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 60: HCODE120 Bit Mask */
#define JPEG_HUFFENC_AC_1_60_HCODE120_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 60: HCODE120 Bit Offset */
#define JPEG_HUFFENC_AC_1_60_HCODE120(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 60: HCODE120 Bit Value */
#define JPEG_HUFFENC_AC_1_60_HLEN120_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 60: HLEN120 Bit Mask */
#define JPEG_HUFFENC_AC_1_60_HLEN120_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 60: HLEN120 Bit Offset */
#define JPEG_HUFFENC_AC_1_60_HLEN120(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 60: HLEN120 Bit Value */
#define JPEG_HUFFENC_AC_1_60_HCODE121_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 60: HCODE121 Bit Mask */
#define JPEG_HUFFENC_AC_1_60_HCODE121_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 60: HCODE121 Bit Offset */
#define JPEG_HUFFENC_AC_1_60_HCODE121(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 60: HCODE121 Bit Value */
#define JPEG_HUFFENC_AC_1_60_HLEN121_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 60: HLEN121 Bit Mask */
#define JPEG_HUFFENC_AC_1_60_HLEN121_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 60: HLEN121 Bit Offset */
#define JPEG_HUFFENC_AC_1_60_HLEN121(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 60: HLEN121 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_61 Register definition ===== */
#define JPEG_HUFFENC_AC_1_61_HCODE122_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 61: HCODE122 Bit Mask */
#define JPEG_HUFFENC_AC_1_61_HCODE122_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 61: HCODE122 Bit Offset */
#define JPEG_HUFFENC_AC_1_61_HCODE122(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 61: HCODE122 Bit Value */
#define JPEG_HUFFENC_AC_1_61_HLEN122_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 61: HLEN122 Bit Mask */
#define JPEG_HUFFENC_AC_1_61_HLEN122_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 61: HLEN122 Bit Offset */
#define JPEG_HUFFENC_AC_1_61_HLEN122(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 61: HLEN122 Bit Value */
#define JPEG_HUFFENC_AC_1_61_HCODE123_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 61: HCODE123 Bit Mask */
#define JPEG_HUFFENC_AC_1_61_HCODE123_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 61: HCODE123 Bit Offset */
#define JPEG_HUFFENC_AC_1_61_HCODE123(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 61: HCODE123 Bit Value */
#define JPEG_HUFFENC_AC_1_61_HLEN123_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 61: HLEN123 Bit Mask */
#define JPEG_HUFFENC_AC_1_61_HLEN123_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 61: HLEN123 Bit Offset */
#define JPEG_HUFFENC_AC_1_61_HLEN123(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 61: HLEN123 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_62 Register definition ===== */
#define JPEG_HUFFENC_AC_1_62_HCODE124_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 62: HCODE124 Bit Mask */
#define JPEG_HUFFENC_AC_1_62_HCODE124_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 62: HCODE124 Bit Offset */
#define JPEG_HUFFENC_AC_1_62_HCODE124(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 62: HCODE124 Bit Value */
#define JPEG_HUFFENC_AC_1_62_HLEN124_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 62: HLEN124 Bit Mask */
#define JPEG_HUFFENC_AC_1_62_HLEN124_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 62: HLEN124 Bit Offset */
#define JPEG_HUFFENC_AC_1_62_HLEN124(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 62: HLEN124 Bit Value */
#define JPEG_HUFFENC_AC_1_62_HCODE125_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 62: HCODE125 Bit Mask */
#define JPEG_HUFFENC_AC_1_62_HCODE125_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 62: HCODE125 Bit Offset */
#define JPEG_HUFFENC_AC_1_62_HCODE125(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 62: HCODE125 Bit Value */
#define JPEG_HUFFENC_AC_1_62_HLEN125_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 62: HLEN125 Bit Mask */
#define JPEG_HUFFENC_AC_1_62_HLEN125_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 62: HLEN125 Bit Offset */
#define JPEG_HUFFENC_AC_1_62_HLEN125(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 62: HLEN125 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_63 Register definition ===== */
#define JPEG_HUFFENC_AC_1_63_HCODE126_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 63: HCODE126 Bit Mask */
#define JPEG_HUFFENC_AC_1_63_HCODE126_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 63: HCODE126 Bit Offset */
#define JPEG_HUFFENC_AC_1_63_HCODE126(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 63: HCODE126 Bit Value */
#define JPEG_HUFFENC_AC_1_63_HLEN126_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 63: HLEN126 Bit Mask */
#define JPEG_HUFFENC_AC_1_63_HLEN126_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 63: HLEN126 Bit Offset */
#define JPEG_HUFFENC_AC_1_63_HLEN126(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 63: HLEN126 Bit Value */
#define JPEG_HUFFENC_AC_1_63_HCODE127_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 63: HCODE127 Bit Mask */
#define JPEG_HUFFENC_AC_1_63_HCODE127_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 63: HCODE127 Bit Offset */
#define JPEG_HUFFENC_AC_1_63_HCODE127(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 63: HCODE127 Bit Value */
#define JPEG_HUFFENC_AC_1_63_HLEN127_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 63: HLEN127 Bit Mask */
#define JPEG_HUFFENC_AC_1_63_HLEN127_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 63: HLEN127 Bit Offset */
#define JPEG_HUFFENC_AC_1_63_HLEN127(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 63: HLEN127 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_64 Register definition ===== */
#define JPEG_HUFFENC_AC_1_64_HCODE128_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 64: HCODE128 Bit Mask */
#define JPEG_HUFFENC_AC_1_64_HCODE128_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 64: HCODE128 Bit Offset */
#define JPEG_HUFFENC_AC_1_64_HCODE128(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 64: HCODE128 Bit Value */
#define JPEG_HUFFENC_AC_1_64_HLEN128_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 64: HLEN128 Bit Mask */
#define JPEG_HUFFENC_AC_1_64_HLEN128_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 64: HLEN128 Bit Offset */
#define JPEG_HUFFENC_AC_1_64_HLEN128(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 64: HLEN128 Bit Value */
#define JPEG_HUFFENC_AC_1_64_HCODE129_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 64: HCODE129 Bit Mask */
#define JPEG_HUFFENC_AC_1_64_HCODE129_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 64: HCODE129 Bit Offset */
#define JPEG_HUFFENC_AC_1_64_HCODE129(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 64: HCODE129 Bit Value */
#define JPEG_HUFFENC_AC_1_64_HLEN129_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 64: HLEN129 Bit Mask */
#define JPEG_HUFFENC_AC_1_64_HLEN129_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 64: HLEN129 Bit Offset */
#define JPEG_HUFFENC_AC_1_64_HLEN129(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 64: HLEN129 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_65 Register definition ===== */
#define JPEG_HUFFENC_AC_1_65_HCODE130_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 65: HCODE130 Bit Mask */
#define JPEG_HUFFENC_AC_1_65_HCODE130_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 65: HCODE130 Bit Offset */
#define JPEG_HUFFENC_AC_1_65_HCODE130(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 65: HCODE130 Bit Value */
#define JPEG_HUFFENC_AC_1_65_HLEN130_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 65: HLEN130 Bit Mask */
#define JPEG_HUFFENC_AC_1_65_HLEN130_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 65: HLEN130 Bit Offset */
#define JPEG_HUFFENC_AC_1_65_HLEN130(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 65: HLEN130 Bit Value */
#define JPEG_HUFFENC_AC_1_65_HCODE131_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 65: HCODE131 Bit Mask */
#define JPEG_HUFFENC_AC_1_65_HCODE131_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 65: HCODE131 Bit Offset */
#define JPEG_HUFFENC_AC_1_65_HCODE131(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 65: HCODE131 Bit Value */
#define JPEG_HUFFENC_AC_1_65_HLEN131_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 65: HLEN131 Bit Mask */
#define JPEG_HUFFENC_AC_1_65_HLEN131_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 65: HLEN131 Bit Offset */
#define JPEG_HUFFENC_AC_1_65_HLEN131(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 65: HLEN131 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_66 Register definition ===== */
#define JPEG_HUFFENC_AC_1_66_HCODE132_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 66: HCODE132 Bit Mask */
#define JPEG_HUFFENC_AC_1_66_HCODE132_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 66: HCODE132 Bit Offset */
#define JPEG_HUFFENC_AC_1_66_HCODE132(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 66: HCODE132 Bit Value */
#define JPEG_HUFFENC_AC_1_66_HLEN132_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 66: HLEN132 Bit Mask */
#define JPEG_HUFFENC_AC_1_66_HLEN132_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 66: HLEN132 Bit Offset */
#define JPEG_HUFFENC_AC_1_66_HLEN132(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 66: HLEN132 Bit Value */
#define JPEG_HUFFENC_AC_1_66_HCODE133_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 66: HCODE133 Bit Mask */
#define JPEG_HUFFENC_AC_1_66_HCODE133_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 66: HCODE133 Bit Offset */
#define JPEG_HUFFENC_AC_1_66_HCODE133(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 66: HCODE133 Bit Value */
#define JPEG_HUFFENC_AC_1_66_HLEN133_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 66: HLEN133 Bit Mask */
#define JPEG_HUFFENC_AC_1_66_HLEN133_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 66: HLEN133 Bit Offset */
#define JPEG_HUFFENC_AC_1_66_HLEN133(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 66: HLEN133 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_67 Register definition ===== */
#define JPEG_HUFFENC_AC_1_67_HCODE134_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 67: HCODE134 Bit Mask */
#define JPEG_HUFFENC_AC_1_67_HCODE134_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 67: HCODE134 Bit Offset */
#define JPEG_HUFFENC_AC_1_67_HCODE134(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 67: HCODE134 Bit Value */
#define JPEG_HUFFENC_AC_1_67_HLEN134_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 67: HLEN134 Bit Mask */
#define JPEG_HUFFENC_AC_1_67_HLEN134_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 67: HLEN134 Bit Offset */
#define JPEG_HUFFENC_AC_1_67_HLEN134(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 67: HLEN134 Bit Value */
#define JPEG_HUFFENC_AC_1_67_HCODE135_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 67: HCODE135 Bit Mask */
#define JPEG_HUFFENC_AC_1_67_HCODE135_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 67: HCODE135 Bit Offset */
#define JPEG_HUFFENC_AC_1_67_HCODE135(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 67: HCODE135 Bit Value */
#define JPEG_HUFFENC_AC_1_67_HLEN135_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 67: HLEN135 Bit Mask */
#define JPEG_HUFFENC_AC_1_67_HLEN135_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 67: HLEN135 Bit Offset */
#define JPEG_HUFFENC_AC_1_67_HLEN135(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 67: HLEN135 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_68 Register definition ===== */
#define JPEG_HUFFENC_AC_1_68_HCODE136_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 68: HCODE136 Bit Mask */
#define JPEG_HUFFENC_AC_1_68_HCODE136_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 68: HCODE136 Bit Offset */
#define JPEG_HUFFENC_AC_1_68_HCODE136(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 68: HCODE136 Bit Value */
#define JPEG_HUFFENC_AC_1_68_HLEN136_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 68: HLEN136 Bit Mask */
#define JPEG_HUFFENC_AC_1_68_HLEN136_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 68: HLEN136 Bit Offset */
#define JPEG_HUFFENC_AC_1_68_HLEN136(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 68: HLEN136 Bit Value */
#define JPEG_HUFFENC_AC_1_68_HCODE137_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 68: HCODE137 Bit Mask */
#define JPEG_HUFFENC_AC_1_68_HCODE137_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 68: HCODE137 Bit Offset */
#define JPEG_HUFFENC_AC_1_68_HCODE137(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 68: HCODE137 Bit Value */
#define JPEG_HUFFENC_AC_1_68_HLEN137_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 68: HLEN137 Bit Mask */
#define JPEG_HUFFENC_AC_1_68_HLEN137_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 68: HLEN137 Bit Offset */
#define JPEG_HUFFENC_AC_1_68_HLEN137(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 68: HLEN137 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_69 Register definition ===== */
#define JPEG_HUFFENC_AC_1_69_HCODE138_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 69: HCODE138 Bit Mask */
#define JPEG_HUFFENC_AC_1_69_HCODE138_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 69: HCODE138 Bit Offset */
#define JPEG_HUFFENC_AC_1_69_HCODE138(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 69: HCODE138 Bit Value */
#define JPEG_HUFFENC_AC_1_69_HLEN138_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 69: HLEN138 Bit Mask */
#define JPEG_HUFFENC_AC_1_69_HLEN138_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 69: HLEN138 Bit Offset */
#define JPEG_HUFFENC_AC_1_69_HLEN138(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 69: HLEN138 Bit Value */
#define JPEG_HUFFENC_AC_1_69_HCODE139_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 69: HCODE139 Bit Mask */
#define JPEG_HUFFENC_AC_1_69_HCODE139_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 69: HCODE139 Bit Offset */
#define JPEG_HUFFENC_AC_1_69_HCODE139(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 69: HCODE139 Bit Value */
#define JPEG_HUFFENC_AC_1_69_HLEN139_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 69: HLEN139 Bit Mask */
#define JPEG_HUFFENC_AC_1_69_HLEN139_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 69: HLEN139 Bit Offset */
#define JPEG_HUFFENC_AC_1_69_HLEN139(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 69: HLEN139 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_70 Register definition ===== */
#define JPEG_HUFFENC_AC_1_70_HCODE140_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 70: HCODE140 Bit Mask */
#define JPEG_HUFFENC_AC_1_70_HCODE140_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 70: HCODE140 Bit Offset */
#define JPEG_HUFFENC_AC_1_70_HCODE140(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 70: HCODE140 Bit Value */
#define JPEG_HUFFENC_AC_1_70_HLEN140_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 70: HLEN140 Bit Mask */
#define JPEG_HUFFENC_AC_1_70_HLEN140_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 70: HLEN140 Bit Offset */
#define JPEG_HUFFENC_AC_1_70_HLEN140(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 70: HLEN140 Bit Value */
#define JPEG_HUFFENC_AC_1_70_HCODE141_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 70: HCODE141 Bit Mask */
#define JPEG_HUFFENC_AC_1_70_HCODE141_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 70: HCODE141 Bit Offset */
#define JPEG_HUFFENC_AC_1_70_HCODE141(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 70: HCODE141 Bit Value */
#define JPEG_HUFFENC_AC_1_70_HLEN141_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 70: HLEN141 Bit Mask */
#define JPEG_HUFFENC_AC_1_70_HLEN141_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 70: HLEN141 Bit Offset */
#define JPEG_HUFFENC_AC_1_70_HLEN141(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 70: HLEN141 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_71 Register definition ===== */
#define JPEG_HUFFENC_AC_1_71_HCODE142_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 71: HCODE142 Bit Mask */
#define JPEG_HUFFENC_AC_1_71_HCODE142_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 71: HCODE142 Bit Offset */
#define JPEG_HUFFENC_AC_1_71_HCODE142(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 71: HCODE142 Bit Value */
#define JPEG_HUFFENC_AC_1_71_HLEN142_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 71: HLEN142 Bit Mask */
#define JPEG_HUFFENC_AC_1_71_HLEN142_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 71: HLEN142 Bit Offset */
#define JPEG_HUFFENC_AC_1_71_HLEN142(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 71: HLEN142 Bit Value */
#define JPEG_HUFFENC_AC_1_71_HCODE143_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 71: HCODE143 Bit Mask */
#define JPEG_HUFFENC_AC_1_71_HCODE143_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 71: HCODE143 Bit Offset */
#define JPEG_HUFFENC_AC_1_71_HCODE143(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 71: HCODE143 Bit Value */
#define JPEG_HUFFENC_AC_1_71_HLEN143_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 71: HLEN143 Bit Mask */
#define JPEG_HUFFENC_AC_1_71_HLEN143_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 71: HLEN143 Bit Offset */
#define JPEG_HUFFENC_AC_1_71_HLEN143(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 71: HLEN143 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_72 Register definition ===== */
#define JPEG_HUFFENC_AC_1_72_HCODE144_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 72: HCODE144 Bit Mask */
#define JPEG_HUFFENC_AC_1_72_HCODE144_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 72: HCODE144 Bit Offset */
#define JPEG_HUFFENC_AC_1_72_HCODE144(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 72: HCODE144 Bit Value */
#define JPEG_HUFFENC_AC_1_72_HLEN144_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 72: HLEN144 Bit Mask */
#define JPEG_HUFFENC_AC_1_72_HLEN144_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 72: HLEN144 Bit Offset */
#define JPEG_HUFFENC_AC_1_72_HLEN144(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 72: HLEN144 Bit Value */
#define JPEG_HUFFENC_AC_1_72_HCODE145_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 72: HCODE145 Bit Mask */
#define JPEG_HUFFENC_AC_1_72_HCODE145_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 72: HCODE145 Bit Offset */
#define JPEG_HUFFENC_AC_1_72_HCODE145(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 72: HCODE145 Bit Value */
#define JPEG_HUFFENC_AC_1_72_HLEN145_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 72: HLEN145 Bit Mask */
#define JPEG_HUFFENC_AC_1_72_HLEN145_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 72: HLEN145 Bit Offset */
#define JPEG_HUFFENC_AC_1_72_HLEN145(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 72: HLEN145 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_73 Register definition ===== */
#define JPEG_HUFFENC_AC_1_73_HCODE146_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 73: HCODE146 Bit Mask */
#define JPEG_HUFFENC_AC_1_73_HCODE146_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 73: HCODE146 Bit Offset */
#define JPEG_HUFFENC_AC_1_73_HCODE146(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 73: HCODE146 Bit Value */
#define JPEG_HUFFENC_AC_1_73_HLEN146_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 73: HLEN146 Bit Mask */
#define JPEG_HUFFENC_AC_1_73_HLEN146_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 73: HLEN146 Bit Offset */
#define JPEG_HUFFENC_AC_1_73_HLEN146(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 73: HLEN146 Bit Value */
#define JPEG_HUFFENC_AC_1_73_HCODE147_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 73: HCODE147 Bit Mask */
#define JPEG_HUFFENC_AC_1_73_HCODE147_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 73: HCODE147 Bit Offset */
#define JPEG_HUFFENC_AC_1_73_HCODE147(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 73: HCODE147 Bit Value */
#define JPEG_HUFFENC_AC_1_73_HLEN147_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 73: HLEN147 Bit Mask */
#define JPEG_HUFFENC_AC_1_73_HLEN147_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 73: HLEN147 Bit Offset */
#define JPEG_HUFFENC_AC_1_73_HLEN147(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 73: HLEN147 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_74 Register definition ===== */
#define JPEG_HUFFENC_AC_1_74_HCODE148_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 74: HCODE148 Bit Mask */
#define JPEG_HUFFENC_AC_1_74_HCODE148_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 74: HCODE148 Bit Offset */
#define JPEG_HUFFENC_AC_1_74_HCODE148(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 74: HCODE148 Bit Value */
#define JPEG_HUFFENC_AC_1_74_HLEN148_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 74: HLEN148 Bit Mask */
#define JPEG_HUFFENC_AC_1_74_HLEN148_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 74: HLEN148 Bit Offset */
#define JPEG_HUFFENC_AC_1_74_HLEN148(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 74: HLEN148 Bit Value */
#define JPEG_HUFFENC_AC_1_74_HCODE149_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 74: HCODE149 Bit Mask */
#define JPEG_HUFFENC_AC_1_74_HCODE149_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 74: HCODE149 Bit Offset */
#define JPEG_HUFFENC_AC_1_74_HCODE149(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 74: HCODE149 Bit Value */
#define JPEG_HUFFENC_AC_1_74_HLEN149_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 74: HLEN149 Bit Mask */
#define JPEG_HUFFENC_AC_1_74_HLEN149_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 74: HLEN149 Bit Offset */
#define JPEG_HUFFENC_AC_1_74_HLEN149(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 74: HLEN149 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_75 Register definition ===== */
#define JPEG_HUFFENC_AC_1_75_HCODE150_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 75: HCODE150 Bit Mask */
#define JPEG_HUFFENC_AC_1_75_HCODE150_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 75: HCODE150 Bit Offset */
#define JPEG_HUFFENC_AC_1_75_HCODE150(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 75: HCODE150 Bit Value */
#define JPEG_HUFFENC_AC_1_75_HLEN150_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 75: HLEN150 Bit Mask */
#define JPEG_HUFFENC_AC_1_75_HLEN150_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 75: HLEN150 Bit Offset */
#define JPEG_HUFFENC_AC_1_75_HLEN150(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 75: HLEN150 Bit Value */
#define JPEG_HUFFENC_AC_1_75_HCODE151_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 75: HCODE151 Bit Mask */
#define JPEG_HUFFENC_AC_1_75_HCODE151_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 75: HCODE151 Bit Offset */
#define JPEG_HUFFENC_AC_1_75_HCODE151(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 75: HCODE151 Bit Value */
#define JPEG_HUFFENC_AC_1_75_HLEN151_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 75: HLEN151 Bit Mask */
#define JPEG_HUFFENC_AC_1_75_HLEN151_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 75: HLEN151 Bit Offset */
#define JPEG_HUFFENC_AC_1_75_HLEN151(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 75: HLEN151 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_76 Register definition ===== */
#define JPEG_HUFFENC_AC_1_76_HCODE152_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 76: HCODE152 Bit Mask */
#define JPEG_HUFFENC_AC_1_76_HCODE152_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 76: HCODE152 Bit Offset */
#define JPEG_HUFFENC_AC_1_76_HCODE152(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 76: HCODE152 Bit Value */
#define JPEG_HUFFENC_AC_1_76_HLEN152_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 76: HLEN152 Bit Mask */
#define JPEG_HUFFENC_AC_1_76_HLEN152_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 76: HLEN152 Bit Offset */
#define JPEG_HUFFENC_AC_1_76_HLEN152(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 76: HLEN152 Bit Value */
#define JPEG_HUFFENC_AC_1_76_HCODE153_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 76: HCODE153 Bit Mask */
#define JPEG_HUFFENC_AC_1_76_HCODE153_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 76: HCODE153 Bit Offset */
#define JPEG_HUFFENC_AC_1_76_HCODE153(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 76: HCODE153 Bit Value */
#define JPEG_HUFFENC_AC_1_76_HLEN153_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 76: HLEN153 Bit Mask */
#define JPEG_HUFFENC_AC_1_76_HLEN153_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 76: HLEN153 Bit Offset */
#define JPEG_HUFFENC_AC_1_76_HLEN153(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 76: HLEN153 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_77 Register definition ===== */
#define JPEG_HUFFENC_AC_1_77_HCODE154_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 77: HCODE154 Bit Mask */
#define JPEG_HUFFENC_AC_1_77_HCODE154_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 77: HCODE154 Bit Offset */
#define JPEG_HUFFENC_AC_1_77_HCODE154(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 77: HCODE154 Bit Value */
#define JPEG_HUFFENC_AC_1_77_HLEN154_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 77: HLEN154 Bit Mask */
#define JPEG_HUFFENC_AC_1_77_HLEN154_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 77: HLEN154 Bit Offset */
#define JPEG_HUFFENC_AC_1_77_HLEN154(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 77: HLEN154 Bit Value */
#define JPEG_HUFFENC_AC_1_77_HCODE155_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 77: HCODE155 Bit Mask */
#define JPEG_HUFFENC_AC_1_77_HCODE155_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 77: HCODE155 Bit Offset */
#define JPEG_HUFFENC_AC_1_77_HCODE155(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 77: HCODE155 Bit Value */
#define JPEG_HUFFENC_AC_1_77_HLEN155_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 77: HLEN155 Bit Mask */
#define JPEG_HUFFENC_AC_1_77_HLEN155_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 77: HLEN155 Bit Offset */
#define JPEG_HUFFENC_AC_1_77_HLEN155(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 77: HLEN155 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_78 Register definition ===== */
#define JPEG_HUFFENC_AC_1_78_HCODE156_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 78: HCODE156 Bit Mask */
#define JPEG_HUFFENC_AC_1_78_HCODE156_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 78: HCODE156 Bit Offset */
#define JPEG_HUFFENC_AC_1_78_HCODE156(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 78: HCODE156 Bit Value */
#define JPEG_HUFFENC_AC_1_78_HLEN156_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 78: HLEN156 Bit Mask */
#define JPEG_HUFFENC_AC_1_78_HLEN156_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 78: HLEN156 Bit Offset */
#define JPEG_HUFFENC_AC_1_78_HLEN156(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 78: HLEN156 Bit Value */
#define JPEG_HUFFENC_AC_1_78_HCODE157_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 78: HCODE157 Bit Mask */
#define JPEG_HUFFENC_AC_1_78_HCODE157_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 78: HCODE157 Bit Offset */
#define JPEG_HUFFENC_AC_1_78_HCODE157(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 78: HCODE157 Bit Value */
#define JPEG_HUFFENC_AC_1_78_HLEN157_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 78: HLEN157 Bit Mask */
#define JPEG_HUFFENC_AC_1_78_HLEN157_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 78: HLEN157 Bit Offset */
#define JPEG_HUFFENC_AC_1_78_HLEN157(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 78: HLEN157 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_79 Register definition ===== */
#define JPEG_HUFFENC_AC_1_79_HCODE158_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 79: HCODE158 Bit Mask */
#define JPEG_HUFFENC_AC_1_79_HCODE158_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 79: HCODE158 Bit Offset */
#define JPEG_HUFFENC_AC_1_79_HCODE158(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 79: HCODE158 Bit Value */
#define JPEG_HUFFENC_AC_1_79_HLEN158_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 79: HLEN158 Bit Mask */
#define JPEG_HUFFENC_AC_1_79_HLEN158_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 79: HLEN158 Bit Offset */
#define JPEG_HUFFENC_AC_1_79_HLEN158(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 79: HLEN158 Bit Value */
#define JPEG_HUFFENC_AC_1_79_HCODE159_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 79: HCODE159 Bit Mask */
#define JPEG_HUFFENC_AC_1_79_HCODE159_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 79: HCODE159 Bit Offset */
#define JPEG_HUFFENC_AC_1_79_HCODE159(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 79: HCODE159 Bit Value */
#define JPEG_HUFFENC_AC_1_79_HLEN159_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 79: HLEN159 Bit Mask */
#define JPEG_HUFFENC_AC_1_79_HLEN159_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 79: HLEN159 Bit Offset */
#define JPEG_HUFFENC_AC_1_79_HLEN159(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 79: HLEN159 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_80 Register definition ===== */
#define JPEG_HUFFENC_AC_1_80_HCODE160_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 80: HCODE160 Bit Mask */
#define JPEG_HUFFENC_AC_1_80_HCODE160_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 80: HCODE160 Bit Offset */
#define JPEG_HUFFENC_AC_1_80_HCODE160(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 80: HCODE160 Bit Value */
#define JPEG_HUFFENC_AC_1_80_HLEN160_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 80: HLEN160 Bit Mask */
#define JPEG_HUFFENC_AC_1_80_HLEN160_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 80: HLEN160 Bit Offset */
#define JPEG_HUFFENC_AC_1_80_HLEN160(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 80: HLEN160 Bit Value */
#define JPEG_HUFFENC_AC_1_80_HCODE161_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 80: HCODE161 Bit Mask */
#define JPEG_HUFFENC_AC_1_80_HCODE161_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 80: HCODE161 Bit Offset */
#define JPEG_HUFFENC_AC_1_80_HCODE161(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 80: HCODE161 Bit Value */
#define JPEG_HUFFENC_AC_1_80_HLEN161_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 80: HLEN161 Bit Mask */
#define JPEG_HUFFENC_AC_1_80_HLEN161_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 80: HLEN161 Bit Offset */
#define JPEG_HUFFENC_AC_1_80_HLEN161(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 80: HLEN161 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_81 Register definition ===== */
#define JPEG_HUFFENC_AC_1_81_HCODE162_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 81: HCODE162 Bit Mask */
#define JPEG_HUFFENC_AC_1_81_HCODE162_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 81: HCODE162 Bit Offset */
#define JPEG_HUFFENC_AC_1_81_HCODE162(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 81: HCODE162 Bit Value */
#define JPEG_HUFFENC_AC_1_81_HLEN162_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 81: HLEN162 Bit Mask */
#define JPEG_HUFFENC_AC_1_81_HLEN162_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 81: HLEN162 Bit Offset */
#define JPEG_HUFFENC_AC_1_81_HLEN162(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 81: HLEN162 Bit Value */
#define JPEG_HUFFENC_AC_1_81_HCODE163_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 81: HCODE163 Bit Mask */
#define JPEG_HUFFENC_AC_1_81_HCODE163_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 81: HCODE163 Bit Offset */
#define JPEG_HUFFENC_AC_1_81_HCODE163(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 81: HCODE163 Bit Value */
#define JPEG_HUFFENC_AC_1_81_HLEN163_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 81: HLEN163 Bit Mask */
#define JPEG_HUFFENC_AC_1_81_HLEN163_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 81: HLEN163 Bit Offset */
#define JPEG_HUFFENC_AC_1_81_HLEN163(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 81: HLEN163 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_82 Register definition ===== */
#define JPEG_HUFFENC_AC_1_82_HCODE164_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 82: HCODE164 Bit Mask */
#define JPEG_HUFFENC_AC_1_82_HCODE164_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 82: HCODE164 Bit Offset */
#define JPEG_HUFFENC_AC_1_82_HCODE164(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 82: HCODE164 Bit Value */
#define JPEG_HUFFENC_AC_1_82_HLEN164_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 82: HLEN164 Bit Mask */
#define JPEG_HUFFENC_AC_1_82_HLEN164_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 82: HLEN164 Bit Offset */
#define JPEG_HUFFENC_AC_1_82_HLEN164(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 82: HLEN164 Bit Value */
#define JPEG_HUFFENC_AC_1_82_HCODE165_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 82: HCODE165 Bit Mask */
#define JPEG_HUFFENC_AC_1_82_HCODE165_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 82: HCODE165 Bit Offset */
#define JPEG_HUFFENC_AC_1_82_HCODE165(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 82: HCODE165 Bit Value */
#define JPEG_HUFFENC_AC_1_82_HLEN165_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 82: HLEN165 Bit Mask */
#define JPEG_HUFFENC_AC_1_82_HLEN165_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 82: HLEN165 Bit Offset */
#define JPEG_HUFFENC_AC_1_82_HLEN165(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 82: HLEN165 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_83 Register definition ===== */
#define JPEG_HUFFENC_AC_1_83_HCODE166_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 83: HCODE166 Bit Mask */
#define JPEG_HUFFENC_AC_1_83_HCODE166_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 83: HCODE166 Bit Offset */
#define JPEG_HUFFENC_AC_1_83_HCODE166(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 83: HCODE166 Bit Value */
#define JPEG_HUFFENC_AC_1_83_HLEN166_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 83: HLEN166 Bit Mask */
#define JPEG_HUFFENC_AC_1_83_HLEN166_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 83: HLEN166 Bit Offset */
#define JPEG_HUFFENC_AC_1_83_HLEN166(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 83: HLEN166 Bit Value */
#define JPEG_HUFFENC_AC_1_83_HCODE167_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 83: HCODE167 Bit Mask */
#define JPEG_HUFFENC_AC_1_83_HCODE167_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 83: HCODE167 Bit Offset */
#define JPEG_HUFFENC_AC_1_83_HCODE167(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 83: HCODE167 Bit Value */
#define JPEG_HUFFENC_AC_1_83_HLEN167_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 83: HLEN167 Bit Mask */
#define JPEG_HUFFENC_AC_1_83_HLEN167_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 83: HLEN167 Bit Offset */
#define JPEG_HUFFENC_AC_1_83_HLEN167(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 83: HLEN167 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_84 Register definition ===== */
#define JPEG_HUFFENC_AC_1_84_HCODE168_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 84: HCODE168 Bit Mask */
#define JPEG_HUFFENC_AC_1_84_HCODE168_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 84: HCODE168 Bit Offset */
#define JPEG_HUFFENC_AC_1_84_HCODE168(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 84: HCODE168 Bit Value */
#define JPEG_HUFFENC_AC_1_84_HLEN168_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 84: HLEN168 Bit Mask */
#define JPEG_HUFFENC_AC_1_84_HLEN168_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 84: HLEN168 Bit Offset */
#define JPEG_HUFFENC_AC_1_84_HLEN168(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 84: HLEN168 Bit Value */
#define JPEG_HUFFENC_AC_1_84_HCODE169_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 84: HCODE169 Bit Mask */
#define JPEG_HUFFENC_AC_1_84_HCODE169_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 84: HCODE169 Bit Offset */
#define JPEG_HUFFENC_AC_1_84_HCODE169(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 84: HCODE169 Bit Value */
#define JPEG_HUFFENC_AC_1_84_HLEN169_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 84: HLEN169 Bit Mask */
#define JPEG_HUFFENC_AC_1_84_HLEN169_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 84: HLEN169 Bit Offset */
#define JPEG_HUFFENC_AC_1_84_HLEN169(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 84: HLEN169 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_85 Register definition ===== */
#define JPEG_HUFFENC_AC_1_85_HCODE170_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 85: HCODE170 Bit Mask */
#define JPEG_HUFFENC_AC_1_85_HCODE170_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 85: HCODE170 Bit Offset */
#define JPEG_HUFFENC_AC_1_85_HCODE170(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 85: HCODE170 Bit Value */
#define JPEG_HUFFENC_AC_1_85_HLEN170_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 85: HLEN170 Bit Mask */
#define JPEG_HUFFENC_AC_1_85_HLEN170_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 85: HLEN170 Bit Offset */
#define JPEG_HUFFENC_AC_1_85_HLEN170(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 85: HLEN170 Bit Value */
#define JPEG_HUFFENC_AC_1_85_HCODE171_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 85: HCODE171 Bit Mask */
#define JPEG_HUFFENC_AC_1_85_HCODE171_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 85: HCODE171 Bit Offset */
#define JPEG_HUFFENC_AC_1_85_HCODE171(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 85: HCODE171 Bit Value */
#define JPEG_HUFFENC_AC_1_85_HLEN171_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 85: HLEN171 Bit Mask */
#define JPEG_HUFFENC_AC_1_85_HLEN171_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 85: HLEN171 Bit Offset */
#define JPEG_HUFFENC_AC_1_85_HLEN171(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 85: HLEN171 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_86 Register definition ===== */
#define JPEG_HUFFENC_AC_1_86_HCODE172_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 86: HCODE172 Bit Mask */
#define JPEG_HUFFENC_AC_1_86_HCODE172_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 86: HCODE172 Bit Offset */
#define JPEG_HUFFENC_AC_1_86_HCODE172(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 86: HCODE172 Bit Value */
#define JPEG_HUFFENC_AC_1_86_HLEN172_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 86: HLEN172 Bit Mask */
#define JPEG_HUFFENC_AC_1_86_HLEN172_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 86: HLEN172 Bit Offset */
#define JPEG_HUFFENC_AC_1_86_HLEN172(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 86: HLEN172 Bit Value */
#define JPEG_HUFFENC_AC_1_86_HCODE173_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 86: HCODE173 Bit Mask */
#define JPEG_HUFFENC_AC_1_86_HCODE173_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 86: HCODE173 Bit Offset */
#define JPEG_HUFFENC_AC_1_86_HCODE173(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 86: HCODE173 Bit Value */
#define JPEG_HUFFENC_AC_1_86_HLEN173_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 86: HLEN173 Bit Mask */
#define JPEG_HUFFENC_AC_1_86_HLEN173_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 86: HLEN173 Bit Offset */
#define JPEG_HUFFENC_AC_1_86_HLEN173(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 86: HLEN173 Bit Value */

 /* ===== JPEG HUFFENC_AC_1_87 Register definition ===== */
#define JPEG_HUFFENC_AC_1_87_HCODE174_MASK                BITS(0,7)                                   /*!< JPEG HUFFENC AC 1 87: HCODE174 Bit Mask */
#define JPEG_HUFFENC_AC_1_87_HCODE174_OFS                 0U                                          /*!< JPEG HUFFENC AC 1 87: HCODE174 Bit Offset */
#define JPEG_HUFFENC_AC_1_87_HCODE174(regval)             (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC AC 1 87: HCODE174 Bit Value */
#define JPEG_HUFFENC_AC_1_87_HLEN174_MASK                 BITS(8,11)                                   /*!< JPEG HUFFENC AC 1 87: HLEN174 Bit Mask */
#define JPEG_HUFFENC_AC_1_87_HLEN174_OFS                  8U                                          /*!< JPEG HUFFENC AC 1 87: HLEN174 Bit Offset */
#define JPEG_HUFFENC_AC_1_87_HLEN174(regval)              (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC AC 1 87: HLEN174 Bit Value */
#define JPEG_HUFFENC_AC_1_87_HCODE175_MASK                BITS(16,23)                                   /*!< JPEG HUFFENC AC 1 87: HCODE175 Bit Mask */
#define JPEG_HUFFENC_AC_1_87_HCODE175_OFS                 16U                                          /*!< JPEG HUFFENC AC 1 87: HCODE175 Bit Offset */
#define JPEG_HUFFENC_AC_1_87_HCODE175(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC AC 1 87: HCODE175 Bit Value */
#define JPEG_HUFFENC_AC_1_87_HLEN175_MASK                 BITS(24,27)                                   /*!< JPEG HUFFENC AC 1 87: HLEN175 Bit Mask */
#define JPEG_HUFFENC_AC_1_87_HLEN175_OFS                  24U                                          /*!< JPEG HUFFENC AC 1 87: HLEN175 Bit Offset */
#define JPEG_HUFFENC_AC_1_87_HLEN175(regval)              (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC AC 1 87: HLEN175 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_0 Register definition ===== */
#define JPEG_HUFFENC_DC_0_0_HCODE0_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 0: HCODE0 Bit Mask */
#define JPEG_HUFFENC_DC_0_0_HCODE0_OFS                   0U                                          /*!< JPEG HUFFENC DC 0 0: HCODE0 Bit Offset */
#define JPEG_HUFFENC_DC_0_0_HCODE0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 0: HCODE0 Bit Value */
#define JPEG_HUFFENC_DC_0_0_HLEN0_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 0: HLEN0 Bit Mask */
#define JPEG_HUFFENC_DC_0_0_HLEN0_OFS                    8U                                          /*!< JPEG HUFFENC DC 0 0: HLEN0 Bit Offset */
#define JPEG_HUFFENC_DC_0_0_HLEN0(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 0: HLEN0 Bit Value */
#define JPEG_HUFFENC_DC_0_0_HCODE1_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 0: HCODE1 Bit Mask */
#define JPEG_HUFFENC_DC_0_0_HCODE1_OFS                   16U                                          /*!< JPEG HUFFENC DC 0 0: HCODE1 Bit Offset */
#define JPEG_HUFFENC_DC_0_0_HCODE1(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 0: HCODE1 Bit Value */
#define JPEG_HUFFENC_DC_0_0_HLEN1_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 0: HLEN1 Bit Mask */
#define JPEG_HUFFENC_DC_0_0_HLEN1_OFS                    24U                                          /*!< JPEG HUFFENC DC 0 0: HLEN1 Bit Offset */
#define JPEG_HUFFENC_DC_0_0_HLEN1(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 0: HLEN1 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_1 Register definition ===== */
#define JPEG_HUFFENC_DC_0_1_HCODE2_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 1: HCODE2 Bit Mask */
#define JPEG_HUFFENC_DC_0_1_HCODE2_OFS                   0U                                          /*!< JPEG HUFFENC DC 0 1: HCODE2 Bit Offset */
#define JPEG_HUFFENC_DC_0_1_HCODE2(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 1: HCODE2 Bit Value */
#define JPEG_HUFFENC_DC_0_1_HLEN2_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 1: HLEN2 Bit Mask */
#define JPEG_HUFFENC_DC_0_1_HLEN2_OFS                    8U                                          /*!< JPEG HUFFENC DC 0 1: HLEN2 Bit Offset */
#define JPEG_HUFFENC_DC_0_1_HLEN2(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 1: HLEN2 Bit Value */
#define JPEG_HUFFENC_DC_0_1_HCODE3_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 1: HCODE3 Bit Mask */
#define JPEG_HUFFENC_DC_0_1_HCODE3_OFS                   16U                                          /*!< JPEG HUFFENC DC 0 1: HCODE3 Bit Offset */
#define JPEG_HUFFENC_DC_0_1_HCODE3(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 1: HCODE3 Bit Value */
#define JPEG_HUFFENC_DC_0_1_HLEN3_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 1: HLEN3 Bit Mask */
#define JPEG_HUFFENC_DC_0_1_HLEN3_OFS                    24U                                          /*!< JPEG HUFFENC DC 0 1: HLEN3 Bit Offset */
#define JPEG_HUFFENC_DC_0_1_HLEN3(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 1: HLEN3 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_2 Register definition ===== */
#define JPEG_HUFFENC_DC_0_2_HCODE4_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 2: HCODE4 Bit Mask */
#define JPEG_HUFFENC_DC_0_2_HCODE4_OFS                   0U                                          /*!< JPEG HUFFENC DC 0 2: HCODE4 Bit Offset */
#define JPEG_HUFFENC_DC_0_2_HCODE4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 2: HCODE4 Bit Value */
#define JPEG_HUFFENC_DC_0_2_HLEN4_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 2: HLEN4 Bit Mask */
#define JPEG_HUFFENC_DC_0_2_HLEN4_OFS                    8U                                          /*!< JPEG HUFFENC DC 0 2: HLEN4 Bit Offset */
#define JPEG_HUFFENC_DC_0_2_HLEN4(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 2: HLEN4 Bit Value */
#define JPEG_HUFFENC_DC_0_2_HCODE5_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 2: HCODE5 Bit Mask */
#define JPEG_HUFFENC_DC_0_2_HCODE5_OFS                   16U                                          /*!< JPEG HUFFENC DC 0 2: HCODE5 Bit Offset */
#define JPEG_HUFFENC_DC_0_2_HCODE5(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 2: HCODE5 Bit Value */
#define JPEG_HUFFENC_DC_0_2_HLEN5_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 2: HLEN5 Bit Mask */
#define JPEG_HUFFENC_DC_0_2_HLEN5_OFS                    24U                                          /*!< JPEG HUFFENC DC 0 2: HLEN5 Bit Offset */
#define JPEG_HUFFENC_DC_0_2_HLEN5(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 2: HLEN5 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_3 Register definition ===== */
#define JPEG_HUFFENC_DC_0_3_HCODE6_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 3: HCODE6 Bit Mask */
#define JPEG_HUFFENC_DC_0_3_HCODE6_OFS                   0U                                          /*!< JPEG HUFFENC DC 0 3: HCODE6 Bit Offset */
#define JPEG_HUFFENC_DC_0_3_HCODE6(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 3: HCODE6 Bit Value */
#define JPEG_HUFFENC_DC_0_3_HLEN6_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 3: HLEN6 Bit Mask */
#define JPEG_HUFFENC_DC_0_3_HLEN6_OFS                    8U                                          /*!< JPEG HUFFENC DC 0 3: HLEN6 Bit Offset */
#define JPEG_HUFFENC_DC_0_3_HLEN6(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 3: HLEN6 Bit Value */
#define JPEG_HUFFENC_DC_0_3_HCODE7_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 3: HCODE7 Bit Mask */
#define JPEG_HUFFENC_DC_0_3_HCODE7_OFS                   16U                                          /*!< JPEG HUFFENC DC 0 3: HCODE7 Bit Offset */
#define JPEG_HUFFENC_DC_0_3_HCODE7(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 3: HCODE7 Bit Value */
#define JPEG_HUFFENC_DC_0_3_HLEN7_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 3: HLEN7 Bit Mask */
#define JPEG_HUFFENC_DC_0_3_HLEN7_OFS                    24U                                          /*!< JPEG HUFFENC DC 0 3: HLEN7 Bit Offset */
#define JPEG_HUFFENC_DC_0_3_HLEN7(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 3: HLEN7 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_4 Register definition ===== */
#define JPEG_HUFFENC_DC_0_4_HCODE8_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 4: HCODE8 Bit Mask */
#define JPEG_HUFFENC_DC_0_4_HCODE8_OFS                   0U                                          /*!< JPEG HUFFENC DC 0 4: HCODE8 Bit Offset */
#define JPEG_HUFFENC_DC_0_4_HCODE8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 4: HCODE8 Bit Value */
#define JPEG_HUFFENC_DC_0_4_HLEN8_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 4: HLEN8 Bit Mask */
#define JPEG_HUFFENC_DC_0_4_HLEN8_OFS                    8U                                          /*!< JPEG HUFFENC DC 0 4: HLEN8 Bit Offset */
#define JPEG_HUFFENC_DC_0_4_HLEN8(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 4: HLEN8 Bit Value */
#define JPEG_HUFFENC_DC_0_4_HCODE9_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 4: HCODE9 Bit Mask */
#define JPEG_HUFFENC_DC_0_4_HCODE9_OFS                   16U                                          /*!< JPEG HUFFENC DC 0 4: HCODE9 Bit Offset */
#define JPEG_HUFFENC_DC_0_4_HCODE9(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 4: HCODE9 Bit Value */
#define JPEG_HUFFENC_DC_0_4_HLEN9_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 4: HLEN9 Bit Mask */
#define JPEG_HUFFENC_DC_0_4_HLEN9_OFS                    24U                                          /*!< JPEG HUFFENC DC 0 4: HLEN9 Bit Offset */
#define JPEG_HUFFENC_DC_0_4_HLEN9(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 4: HLEN9 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_5 Register definition ===== */
#define JPEG_HUFFENC_DC_0_5_HCODE10_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 5: HCODE10 Bit Mask */
#define JPEG_HUFFENC_DC_0_5_HCODE10_OFS                  0U                                          /*!< JPEG HUFFENC DC 0 5: HCODE10 Bit Offset */
#define JPEG_HUFFENC_DC_0_5_HCODE10(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 5: HCODE10 Bit Value */
#define JPEG_HUFFENC_DC_0_5_HLEN10_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 5: HLEN10 Bit Mask */
#define JPEG_HUFFENC_DC_0_5_HLEN10_OFS                   8U                                          /*!< JPEG HUFFENC DC 0 5: HLEN10 Bit Offset */
#define JPEG_HUFFENC_DC_0_5_HLEN10(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 5: HLEN10 Bit Value */
#define JPEG_HUFFENC_DC_0_5_HCODE11_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 5: HCODE11 Bit Mask */
#define JPEG_HUFFENC_DC_0_5_HCODE11_OFS                  16U                                          /*!< JPEG HUFFENC DC 0 5: HCODE11 Bit Offset */
#define JPEG_HUFFENC_DC_0_5_HCODE11(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 5: HCODE11 Bit Value */
#define JPEG_HUFFENC_DC_0_5_HLEN11_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 5: HLEN11 Bit Mask */
#define JPEG_HUFFENC_DC_0_5_HLEN11_OFS                   24U                                          /*!< JPEG HUFFENC DC 0 5: HLEN11 Bit Offset */
#define JPEG_HUFFENC_DC_0_5_HLEN11(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 5: HLEN11 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_6 Register definition ===== */
#define JPEG_HUFFENC_DC_0_6_HCODE12_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 6: HCODE12 Bit Mask */
#define JPEG_HUFFENC_DC_0_6_HCODE12_OFS                  0U                                          /*!< JPEG HUFFENC DC 0 6: HCODE12 Bit Offset */
#define JPEG_HUFFENC_DC_0_6_HCODE12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 6: HCODE12 Bit Value */
#define JPEG_HUFFENC_DC_0_6_HLEN12_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 6: HLEN12 Bit Mask */
#define JPEG_HUFFENC_DC_0_6_HLEN12_OFS                   8U                                          /*!< JPEG HUFFENC DC 0 6: HLEN12 Bit Offset */
#define JPEG_HUFFENC_DC_0_6_HLEN12(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 6: HLEN12 Bit Value */
#define JPEG_HUFFENC_DC_0_6_HCODE13_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 6: HCODE13 Bit Mask */
#define JPEG_HUFFENC_DC_0_6_HCODE13_OFS                  16U                                          /*!< JPEG HUFFENC DC 0 6: HCODE13 Bit Offset */
#define JPEG_HUFFENC_DC_0_6_HCODE13(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 6: HCODE13 Bit Value */
#define JPEG_HUFFENC_DC_0_6_HLEN13_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 6: HLEN13 Bit Mask */
#define JPEG_HUFFENC_DC_0_6_HLEN13_OFS                   24U                                          /*!< JPEG HUFFENC DC 0 6: HLEN13 Bit Offset */
#define JPEG_HUFFENC_DC_0_6_HLEN13(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 6: HLEN13 Bit Value */

 /* ===== JPEG HUFFENC_DC_0_7 Register definition ===== */
#define JPEG_HUFFENC_DC_0_7_HCODE14_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 0 7: HCODE14 Bit Mask */
#define JPEG_HUFFENC_DC_0_7_HCODE14_OFS                  0U                                          /*!< JPEG HUFFENC DC 0 7: HCODE14 Bit Offset */
#define JPEG_HUFFENC_DC_0_7_HCODE14(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 0 7: HCODE14 Bit Value */
#define JPEG_HUFFENC_DC_0_7_HLEN14_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 0 7: HLEN14 Bit Mask */
#define JPEG_HUFFENC_DC_0_7_HLEN14_OFS                   8U                                          /*!< JPEG HUFFENC DC 0 7: HLEN14 Bit Offset */
#define JPEG_HUFFENC_DC_0_7_HLEN14(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 0 7: HLEN14 Bit Value */
#define JPEG_HUFFENC_DC_0_7_HCODE15_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 0 7: HCODE15 Bit Mask */
#define JPEG_HUFFENC_DC_0_7_HCODE15_OFS                  16U                                          /*!< JPEG HUFFENC DC 0 7: HCODE15 Bit Offset */
#define JPEG_HUFFENC_DC_0_7_HCODE15(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 0 7: HCODE15 Bit Value */
#define JPEG_HUFFENC_DC_0_7_HLEN15_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 0 7: HLEN15 Bit Mask */
#define JPEG_HUFFENC_DC_0_7_HLEN15_OFS                   24U                                          /*!< JPEG HUFFENC DC 0 7: HLEN15 Bit Offset */
#define JPEG_HUFFENC_DC_0_7_HLEN15(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 0 7: HLEN15 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_0 Register definition ===== */
#define JPEG_HUFFENC_DC_1_0_HCODE0_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 0: HCODE0 Bit Mask */
#define JPEG_HUFFENC_DC_1_0_HCODE0_OFS                   0U                                          /*!< JPEG HUFFENC DC 1 0: HCODE0 Bit Offset */
#define JPEG_HUFFENC_DC_1_0_HCODE0(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 0: HCODE0 Bit Value */
#define JPEG_HUFFENC_DC_1_0_HLEN0_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 0: HLEN0 Bit Mask */
#define JPEG_HUFFENC_DC_1_0_HLEN0_OFS                    8U                                          /*!< JPEG HUFFENC DC 1 0: HLEN0 Bit Offset */
#define JPEG_HUFFENC_DC_1_0_HLEN0(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 0: HLEN0 Bit Value */
#define JPEG_HUFFENC_DC_1_0_HCODE1_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 0: HCODE1 Bit Mask */
#define JPEG_HUFFENC_DC_1_0_HCODE1_OFS                   16U                                          /*!< JPEG HUFFENC DC 1 0: HCODE1 Bit Offset */
#define JPEG_HUFFENC_DC_1_0_HCODE1(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 0: HCODE1 Bit Value */
#define JPEG_HUFFENC_DC_1_0_HLEN1_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 0: HLEN1 Bit Mask */
#define JPEG_HUFFENC_DC_1_0_HLEN1_OFS                    24U                                          /*!< JPEG HUFFENC DC 1 0: HLEN1 Bit Offset */
#define JPEG_HUFFENC_DC_1_0_HLEN1(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 0: HLEN1 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_1 Register definition ===== */
#define JPEG_HUFFENC_DC_1_1_HCODE2_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 1: HCODE2 Bit Mask */
#define JPEG_HUFFENC_DC_1_1_HCODE2_OFS                   0U                                          /*!< JPEG HUFFENC DC 1 1: HCODE2 Bit Offset */
#define JPEG_HUFFENC_DC_1_1_HCODE2(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 1: HCODE2 Bit Value */
#define JPEG_HUFFENC_DC_1_1_HLEN2_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 1: HLEN2 Bit Mask */
#define JPEG_HUFFENC_DC_1_1_HLEN2_OFS                    8U                                          /*!< JPEG HUFFENC DC 1 1: HLEN2 Bit Offset */
#define JPEG_HUFFENC_DC_1_1_HLEN2(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 1: HLEN2 Bit Value */
#define JPEG_HUFFENC_DC_1_1_HCODE3_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 1: HCODE3 Bit Mask */
#define JPEG_HUFFENC_DC_1_1_HCODE3_OFS                   16U                                          /*!< JPEG HUFFENC DC 1 1: HCODE3 Bit Offset */
#define JPEG_HUFFENC_DC_1_1_HCODE3(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 1: HCODE3 Bit Value */
#define JPEG_HUFFENC_DC_1_1_HLEN3_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 1: HLEN3 Bit Mask */
#define JPEG_HUFFENC_DC_1_1_HLEN3_OFS                    24U                                          /*!< JPEG HUFFENC DC 1 1: HLEN3 Bit Offset */
#define JPEG_HUFFENC_DC_1_1_HLEN3(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 1: HLEN3 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_2 Register definition ===== */
#define JPEG_HUFFENC_DC_1_2_HCODE4_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 2: HCODE4 Bit Mask */
#define JPEG_HUFFENC_DC_1_2_HCODE4_OFS                   0U                                          /*!< JPEG HUFFENC DC 1 2: HCODE4 Bit Offset */
#define JPEG_HUFFENC_DC_1_2_HCODE4(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 2: HCODE4 Bit Value */
#define JPEG_HUFFENC_DC_1_2_HLEN4_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 2: HLEN4 Bit Mask */
#define JPEG_HUFFENC_DC_1_2_HLEN4_OFS                    8U                                          /*!< JPEG HUFFENC DC 1 2: HLEN4 Bit Offset */
#define JPEG_HUFFENC_DC_1_2_HLEN4(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 2: HLEN4 Bit Value */
#define JPEG_HUFFENC_DC_1_2_HCODE5_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 2: HCODE5 Bit Mask */
#define JPEG_HUFFENC_DC_1_2_HCODE5_OFS                   16U                                          /*!< JPEG HUFFENC DC 1 2: HCODE5 Bit Offset */
#define JPEG_HUFFENC_DC_1_2_HCODE5(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 2: HCODE5 Bit Value */
#define JPEG_HUFFENC_DC_1_2_HLEN5_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 2: HLEN5 Bit Mask */
#define JPEG_HUFFENC_DC_1_2_HLEN5_OFS                    24U                                          /*!< JPEG HUFFENC DC 1 2: HLEN5 Bit Offset */
#define JPEG_HUFFENC_DC_1_2_HLEN5(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 2: HLEN5 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_3 Register definition ===== */
#define JPEG_HUFFENC_DC_1_3_HCODE6_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 3: HCODE6 Bit Mask */
#define JPEG_HUFFENC_DC_1_3_HCODE6_OFS                   0U                                          /*!< JPEG HUFFENC DC 1 3: HCODE6 Bit Offset */
#define JPEG_HUFFENC_DC_1_3_HCODE6(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 3: HCODE6 Bit Value */
#define JPEG_HUFFENC_DC_1_3_HLEN6_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 3: HLEN6 Bit Mask */
#define JPEG_HUFFENC_DC_1_3_HLEN6_OFS                    8U                                          /*!< JPEG HUFFENC DC 1 3: HLEN6 Bit Offset */
#define JPEG_HUFFENC_DC_1_3_HLEN6(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 3: HLEN6 Bit Value */
#define JPEG_HUFFENC_DC_1_3_HCODE7_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 3: HCODE7 Bit Mask */
#define JPEG_HUFFENC_DC_1_3_HCODE7_OFS                   16U                                          /*!< JPEG HUFFENC DC 1 3: HCODE7 Bit Offset */
#define JPEG_HUFFENC_DC_1_3_HCODE7(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 3: HCODE7 Bit Value */
#define JPEG_HUFFENC_DC_1_3_HLEN7_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 3: HLEN7 Bit Mask */
#define JPEG_HUFFENC_DC_1_3_HLEN7_OFS                    24U                                          /*!< JPEG HUFFENC DC 1 3: HLEN7 Bit Offset */
#define JPEG_HUFFENC_DC_1_3_HLEN7(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 3: HLEN7 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_4 Register definition ===== */
#define JPEG_HUFFENC_DC_1_4_HCODE8_MASK                  BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 4: HCODE8 Bit Mask */
#define JPEG_HUFFENC_DC_1_4_HCODE8_OFS                   0U                                          /*!< JPEG HUFFENC DC 1 4: HCODE8 Bit Offset */
#define JPEG_HUFFENC_DC_1_4_HCODE8(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 4: HCODE8 Bit Value */
#define JPEG_HUFFENC_DC_1_4_HLEN8_MASK                   BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 4: HLEN8 Bit Mask */
#define JPEG_HUFFENC_DC_1_4_HLEN8_OFS                    8U                                          /*!< JPEG HUFFENC DC 1 4: HLEN8 Bit Offset */
#define JPEG_HUFFENC_DC_1_4_HLEN8(regval)                (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 4: HLEN8 Bit Value */
#define JPEG_HUFFENC_DC_1_4_HCODE9_MASK                  BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 4: HCODE9 Bit Mask */
#define JPEG_HUFFENC_DC_1_4_HCODE9_OFS                   16U                                          /*!< JPEG HUFFENC DC 1 4: HCODE9 Bit Offset */
#define JPEG_HUFFENC_DC_1_4_HCODE9(regval)               (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 4: HCODE9 Bit Value */
#define JPEG_HUFFENC_DC_1_4_HLEN9_MASK                   BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 4: HLEN9 Bit Mask */
#define JPEG_HUFFENC_DC_1_4_HLEN9_OFS                    24U                                          /*!< JPEG HUFFENC DC 1 4: HLEN9 Bit Offset */
#define JPEG_HUFFENC_DC_1_4_HLEN9(regval)                (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 4: HLEN9 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_5 Register definition ===== */
#define JPEG_HUFFENC_DC_1_5_HCODE10_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 5: HCODE10 Bit Mask */
#define JPEG_HUFFENC_DC_1_5_HCODE10_OFS                  0U                                          /*!< JPEG HUFFENC DC 1 5: HCODE10 Bit Offset */
#define JPEG_HUFFENC_DC_1_5_HCODE10(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 5: HCODE10 Bit Value */
#define JPEG_HUFFENC_DC_1_5_HLEN10_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 5: HLEN10 Bit Mask */
#define JPEG_HUFFENC_DC_1_5_HLEN10_OFS                   8U                                          /*!< JPEG HUFFENC DC 1 5: HLEN10 Bit Offset */
#define JPEG_HUFFENC_DC_1_5_HLEN10(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 5: HLEN10 Bit Value */
#define JPEG_HUFFENC_DC_1_5_HCODE11_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 5: HCODE11 Bit Mask */
#define JPEG_HUFFENC_DC_1_5_HCODE11_OFS                  16U                                          /*!< JPEG HUFFENC DC 1 5: HCODE11 Bit Offset */
#define JPEG_HUFFENC_DC_1_5_HCODE11(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 5: HCODE11 Bit Value */
#define JPEG_HUFFENC_DC_1_5_HLEN11_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 5: HLEN11 Bit Mask */
#define JPEG_HUFFENC_DC_1_5_HLEN11_OFS                   24U                                          /*!< JPEG HUFFENC DC 1 5: HLEN11 Bit Offset */
#define JPEG_HUFFENC_DC_1_5_HLEN11(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 5: HLEN11 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_6 Register definition ===== */
#define JPEG_HUFFENC_DC_1_6_HCODE12_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 6: HCODE12 Bit Mask */
#define JPEG_HUFFENC_DC_1_6_HCODE12_OFS                  0U                                          /*!< JPEG HUFFENC DC 1 6: HCODE12 Bit Offset */
#define JPEG_HUFFENC_DC_1_6_HCODE12(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 6: HCODE12 Bit Value */
#define JPEG_HUFFENC_DC_1_6_HLEN12_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 6: HLEN12 Bit Mask */
#define JPEG_HUFFENC_DC_1_6_HLEN12_OFS                   8U                                          /*!< JPEG HUFFENC DC 1 6: HLEN12 Bit Offset */
#define JPEG_HUFFENC_DC_1_6_HLEN12(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 6: HLEN12 Bit Value */
#define JPEG_HUFFENC_DC_1_6_HCODE13_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 6: HCODE13 Bit Mask */
#define JPEG_HUFFENC_DC_1_6_HCODE13_OFS                  16U                                          /*!< JPEG HUFFENC DC 1 6: HCODE13 Bit Offset */
#define JPEG_HUFFENC_DC_1_6_HCODE13(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 6: HCODE13 Bit Value */
#define JPEG_HUFFENC_DC_1_6_HLEN13_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 6: HLEN13 Bit Mask */
#define JPEG_HUFFENC_DC_1_6_HLEN13_OFS                   24U                                          /*!< JPEG HUFFENC DC 1 6: HLEN13 Bit Offset */
#define JPEG_HUFFENC_DC_1_6_HLEN13(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 6: HLEN13 Bit Value */

 /* ===== JPEG HUFFENC_DC_1_7 Register definition ===== */
#define JPEG_HUFFENC_DC_1_7_HCODE14_MASK                 BITS(0,7)                                   /*!< JPEG HUFFENC DC 1 7: HCODE14 Bit Mask */
#define JPEG_HUFFENC_DC_1_7_HCODE14_OFS                  0U                                          /*!< JPEG HUFFENC DC 1 7: HCODE14 Bit Offset */
#define JPEG_HUFFENC_DC_1_7_HCODE14(regval)              (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< JPEG HUFFENC DC 1 7: HCODE14 Bit Value */
#define JPEG_HUFFENC_DC_1_7_HLEN14_MASK                  BITS(8,11)                                   /*!< JPEG HUFFENC DC 1 7: HLEN14 Bit Mask */
#define JPEG_HUFFENC_DC_1_7_HLEN14_OFS                   8U                                          /*!< JPEG HUFFENC DC 1 7: HLEN14 Bit Offset */
#define JPEG_HUFFENC_DC_1_7_HLEN14(regval)               (BITS(8,11) & ((uint32_t)(regval) << 8))        /*!< JPEG HUFFENC DC 1 7: HLEN14 Bit Value */
#define JPEG_HUFFENC_DC_1_7_HCODE15_MASK                 BITS(16,23)                                   /*!< JPEG HUFFENC DC 1 7: HCODE15 Bit Mask */
#define JPEG_HUFFENC_DC_1_7_HCODE15_OFS                  16U                                          /*!< JPEG HUFFENC DC 1 7: HCODE15 Bit Offset */
#define JPEG_HUFFENC_DC_1_7_HCODE15(regval)              (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< JPEG HUFFENC DC 1 7: HCODE15 Bit Value */
#define JPEG_HUFFENC_DC_1_7_HLEN15_MASK                  BITS(24,27)                                   /*!< JPEG HUFFENC DC 1 7: HLEN15 Bit Mask */
#define JPEG_HUFFENC_DC_1_7_HLEN15_OFS                   24U                                          /*!< JPEG HUFFENC DC 1 7: HLEN15 Bit Offset */
#define JPEG_HUFFENC_DC_1_7_HLEN15(regval)               (BITS(24,27) & ((uint32_t)(regval) << 24))        /*!< JPEG HUFFENC DC 1 7: HLEN15 Bit Value */

 /* ===== JPEG MODE Register definition ===== */
#define JPEG_MODE_MEM_ORDER                    BIT(0)                                      /*!< 1’b0: RGB,1’b1:BGR */
#define JPEG_MODE_MEM_ORDER_OFS                0U                                          /*!< JPEG MODE: MEM_ORDER Bit Offset */
#define JPEG_MODE_MEM_ORDER_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< JPEG MODE: MEM_ORDER Bit Value */

 /* ===== JPEG IN_CFG0 Register definition ===== */
#define JPEG_IN_CFG0_START_ADDR_MASK              BITS(0,31)                                   /*!< JPEG IN CFG0: START_ADDR Bit Mask */
#define JPEG_IN_CFG0_START_ADDR_OFS               0U                                          /*!< JPEG IN CFG0: START_ADDR Bit Offset */
#define JPEG_IN_CFG0_START_ADDR(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG IN CFG0: START_ADDR Bit Value */

 /* ===== JPEG IN_CFG1 Register definition ===== */
#define JPEG_IN_CFG1_START_ADDRH_MASK             BITS(0,3)                                   /*!< JPEG IN CFG1: START_ADDRH Bit Mask */
#define JPEG_IN_CFG1_START_ADDRH_OFS              0U                                          /*!< JPEG IN CFG1: START_ADDRH Bit Offset */
#define JPEG_IN_CFG1_START_ADDRH(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG IN CFG1: START_ADDRH Bit Value */

 /* ===== JPEG OUT_CFG0 Register definition ===== */
#define JPEG_OUT_CFG0_START_ADDR_MASK              BITS(0,31)                                   /*!< JPEG OUT CFG0: START_ADDR Bit Mask */
#define JPEG_OUT_CFG0_START_ADDR_OFS               0U                                          /*!< JPEG OUT CFG0: START_ADDR Bit Offset */
#define JPEG_OUT_CFG0_START_ADDR(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< JPEG OUT CFG0: START_ADDR Bit Value */

 /* ===== JPEG OUT_CFG1 Register definition ===== */
#define JPEG_OUT_CFG1_START_ADDRH_MASK             BITS(0,3)                                   /*!< JPEG OUT CFG1: START_ADDRH Bit Mask */
#define JPEG_OUT_CFG1_START_ADDRH_OFS              0U                                          /*!< JPEG OUT CFG1: START_ADDRH Bit Offset */
#define JPEG_OUT_CFG1_START_ADDRH(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< JPEG OUT CFG1: START_ADDRH Bit Value */

/* ------------------------------------------------------------ Exported functions ------------------------------------------------------------ */

/**
 * @brief  Initialize the JPEG controller
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @return Err status
 */
ErrStatus jpeg_init(jpeg_handle_t *Jpegx);

/**
 * @brief  Decode a JPEG stream in polling mode
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataIn pointer to the input JPEG data buffer
 * @param  InDataLength size in bytes of the input buffer
 * @param  pDataOutMCU pointer to the decoded output data buffer
 * @param  OutDataLength size in bytes of the output buffer
 * @param  Timeout timeout in ms
 * @return Err status
 */
ErrStatus jpeg_decode(jpeg_handle_t *Jpegx, uint8_t *pDataIn, uint32_t InDataLength,
                      uint8_t *pDataOutMCU, uint32_t OutDataLength, uint32_t Timeout);

/**
 * @brief  JPEG interrupt request handler
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
void jpeg_irq_handler(jpeg_handle_t *Jpegx);

/**
 * @brief  Extract the image configuration from the JPEG header during the decoding
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pInfo pointer to a jpeg_config_t structure that receives the decoded header information
 * @return Err status
 */
ErrStatus jpeg_get_info(jpeg_handle_t *Jpegx, jpeg_config_t *pInfo);

/**
 * @brief  Set the JPEG encoding configuration
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pConf pointer to a jpeg_config_t structure that contains the encoding configuration
 * @return Err status
 */
ErrStatus jpeg_config_encoding(jpeg_handle_t *Jpegx, jpeg_config_t *pConf);

/**
 * @brief  Pause or resume the JPEG transfer, not implemented yet
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  XferSelection JPEG_PAUSE_RESUME_INPUT / JPEG_PAUSE_RESUME_OUTPUT / JPEG_PAUSE_RESUME_INPUT_OUTPUT
 * @return Err status
 */
ErrStatus jpeg_pause(jpeg_handle_t *Jpegx, uint32_t XferSelection);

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
                          uint8_t *pDataOut, uint32_t OutDataLength);

/**
 * @brief  Start JPEG decoding with DMA
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataIn pointer to the input JPEG data buffer
 * @param  InDataLength size in bytes of the input buffer
 * @param  pDataOutMCU pointer to the decoded output data buffer
 * @param  OutDataLength size in bytes of the output buffer
 * @return Err status
 */
ErrStatus jpeg_decode_dma(jpeg_handle_t *Jpegx, uint8_t *pDataIn, uint32_t InDataLength,
                          uint8_t *pDataOutMCU, uint32_t OutDataLength);

/* ------------------------------------------------------------ JPEG encode/decode callbacks ------------------------------------------------------------ */

/**
 * @brief  Image information ready callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pInfo pointer to a jpeg_config_t structure that contains the decoded header information
 */
void jpeg_info_ready_callback(jpeg_handle_t *Jpegx, jpeg_config_t *pInfo);

/**
 * @brief  Encoding complete callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
void jpeg_encode_cplt_callback(jpeg_handle_t *Jpegx);

/**
 * @brief  Decoding complete callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
void jpeg_decode_cplt_callback(jpeg_handle_t *Jpegx);

/**
 * @brief  Error callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 */
void jpeg_error_callback(jpeg_handle_t *Jpegx);

/**
 * @brief  New input data chunk callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  NbDecodedData number of bytes consumed from the previous chunk
 */
void jpeg_get_data_callback(jpeg_handle_t *Jpegx, uint32_t NbDecodedData);

/**
 * @brief  Decoded/encoded data ready callback, implement it in the user file when needed
 * @param  Jpegx pointer to a jpeg_handle_t structure that contains the configuration information for JPEG module
 * @param  pDataOut pointer to the output data buffer
 * @param  OutDataLength number of bytes available in the output buffer
 */
void jpeg_data_ready_callback(jpeg_handle_t *Jpegx, uint8_t *pDataOut, uint32_t OutDataLength);

/* ------------------------------------------------------------ Exported macro ------------------------------------------------------------ */

/** Clear the JPEG end-of-conversion and header-processing-done flags */
#define JPEG_CLEAR_FLAG(handle, flag)    (((handle)->Instance->CFR |= ((flag) & (JPEG_SR_EOCF | JPEG_SR_HPDF))))
/** Enable the given JPEG interrupt sources */
#define JPEG_ENABLE_IT(handle, it_flag)  ((handle)->Instance->CR |= (it_flag))
/** Disable the given JPEG interrupt sources */
#define JPEG_DISABLE_IT(handle, it_flag) MODIFY_REG((handle)->Instance->CR, (it_flag), 0UL)
/** Read the given JPEG status flag */
#define JPEG_GET_FLAG(handle, flag)      (((handle)->Instance->SR & (flag)))

#ifdef __cplusplus
}
#endif

#endif /* T0_JPEG_H */
