
#ifndef _T0_HASH_H_
#define _T0_HASH_H_

/*!
 * \file     t0_hash.h
 * \brief    This file contains all the functions prototypes for the HASH firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

#include "t0_pa2m_udma.h"

/**
  * @brief  HASH DMA init structure definition
  */
typedef struct {
    UDMA_PAM2MTypeDef            HASH_UDMA_PAM2M;    /*!< HASH DMA P2M Init Structure definition */
    UDMA_PA_CHxCfg_TypeDef*      HASH_TX_DMA_CH;     /*!< HASH TX DMA channel configure */
    UDMA_PA_CHx_IRQ_TypeDef*     HASH_TX_DMA_IRQ;    /*!< HASH TX DMA IRQ configure */                                                         
} HASH_DMAInitTypeDef;
/**
  * @brief  HASH Appending Data Method Structure definition
  */

typedef enum
{
    HASH_APPENDIND_DATA_INT_QUERY                = 0x01U,  /*!< Appending input data using interrupt query mode */
    HASH_APPENDIND_DATA_DMA                      = 0x02U   /*!< Appending input data using the DMA mode */
} HASH_AppendingModeTypeDef;

/**
  * @brief  HASH message digest context structure definition
  */
typedef struct {
    uint32_t total_len;                                      /*!< Total byte size of input message */
    uint8_t  *pBuf;                                          /*!< Point to data buffer for process */ 
    uint8_t  isFirstCfg;                                     /*!< Means the first block to process */                                                     
} HASH_DigestContextTypedef;

/**
  * @brief  HASH message HMAC context structure definition
  */
typedef struct {
    uint32_t total_len;                                      /*!< Total byte size of input message */
    uint8_t  *pBuf;                                           /*!< Point to data buffer for process */
    uint8_t  *pKeyBuf;                                        /*!< Point to key buffer for process */
    uint8_t  isFirstCfg;                                     /*!< Means the first block to process */                                                      
} HASH_HMACContextTypedef;

/** 
  * @brief   HASH Init structure definition
  */
typedef struct
{
  uint16_t HASH_DmaEn;         /*!< HASH DMA config*/
  uint16_t HASH_AlgoSelection; /*!< Algorithm selection */
  uint16_t HASH_AlgoMode;      /*!< HASH or HMAC. */
  uint16_t HASH_DataType;      /*!< 32-bit data, 16-bit data, 8-bit data or bit data swap selection. */
  uint16_t HASH_First_Seg;     /*!< HASH Bus TimeOut Set */
  uint16_t HASH_Last_Seg;      /*!< HASH Bus TimeOut Set */
  uint32_t HASH_TimeOut;       /*!< HASH Bus TimeOut Set */
} HASH_InitTypeDef;

/** 
  * @brief   HASH Segment Length Init structure definition
  */
typedef struct
{ 
  uint32_t HASH_Seg_TotalLen[4];  /*!< Total plain text length: 4 words */
  uint32_t HASH_Seg_CurrLen;      /*!< current plain text length */
} HASH_SegLenInitTypeDef;

/** 
  * @brief   HASH Key Init structure definition
  */
typedef struct
{ 
  uint32_t HASH_Key[32];  /*!< HASH Key duplicated use registers */
} HASH_KeyInitTypeDef;

/** 
  * @brief  HASH context swapping structure definition  
  */
typedef struct
{ 
  uint32_t HASH_H[16];        /*!< HASH digest register value backup */ 
  uint32_t HASH_INT_ENB;      /*!< HASH interrupt enable register value backup */
  uint32_t HASH_CTRL;         /*!< HASH Control register value backup */   
  uint32_t HASH_BLK_CNT;      /*!< HASH Block count register value backup */  
} HASH_Context;

/**
  * @brief  HASH handle Structure definition
  */
typedef struct {
    HASH_TypeDef                 *reg;               /*!< Register base address */
    HASH_DMAInitTypeDef          *HASH_DMA_Init;     /*!< DMA channel Init Configuration when using DMA */
    HASH_AppendingModeTypeDef    AppendingMode;      /*!< Appending data mode selection */ 
    HASH_DigestContextTypedef    *MsgDigestContext;  /*!< Message digest context */
    HASH_HMACContextTypedef      *MsgHmacContext;    /*!< Message HMAC context */
} HASH_HandleTypeDef;

#define HASH_RF_IP_VER_OFFSET                                             0x0 /*!< ip  version check register */
#define HASH_RF_SUPORT_OFFSET                                             0x8 /*!< Ip supported  algorithm check register */
#define HASH_RF_CTRL_OFFSET                                               0xc /*!< HASH calculation control register */
#define HASH_RF_CDAT_OFFSET                                               0x10 /*!< current sgment plain text length read from fifo, that writed  to fifo at the start of each data segment  */
#define HASH_RF_BLK_OFFSET                                                0x24 /*!< 512-bit or 1024-bit block size counter */
#define HASH_RF_TIM_OFFSET                                                0x28 /*!< time out register */
#define HASH_RF_INT_ENB_OFFSET                                            0x2c /*!< interrupt enable */
#define HASH_RF_INT_STA_OFFSET                                            0x30 /*!< interrupt status */
#define HASH_RF_STA_MSK_OFFSET                                            0x34 /*!< Enabled interrupt status */
#define HASH_RF_INT_CLR_OFFSET                                            0x38 /*!< interrupt clear */
#define HASH_RF_FIFO_OFFSET                                               0x3c /*!< fifo access register */
#define HASH_RF_SYS_STA_OFFSET                                            0x40 /*!< other status except interupt status */
#define HASH_RF_SFT_INI_OFFSET                                            0x44 /*!< ip initialize by software configure */
#define HASH_RF_AMPTY_OFFSET                                              0x48 /*!< In fifo almost empty threshold confrigure */
#define HASH_RF_K0_OFFSET                                                 0x50 /*!< key for hmac */
#define HASH_RF_K1_OFFSET                                                 0x54 /*!< key for hmac */
#define HASH_RF_K2_OFFSET                                                 0x58 /*!< key for hmac */
#define HASH_RF_K3_OFFSET                                                 0x5c /*!< key for hmac */
#define HASH_RF_K4_OFFSET                                                 0x60 /*!< key for hmac */
#define HASH_RF_K5_OFFSET                                                 0x64 /*!< key for hmac */
#define HASH_RF_K6_OFFSET                                                 0x68 /*!< key for hmac */
#define HASH_RF_K7_OFFSET                                                 0x6c /*!< key for hmac */
#define HASH_RF_K8_OFFSET                                                 0x70 /*!< key for hmac */
#define HASH_RF_K9_OFFSET                                                 0x74 /*!< key for hmac */
#define HASH_RF_K10_OFFSET                                                0x78 /*!< key for hmac */
#define HASH_RF_K11_OFFSET                                                0x7c /*!< key for hmac */
#define HASH_RF_K12_OFFSET                                                0x80 /*!< key for hmac */
#define HASH_RF_K13_OFFSET                                                0x84 /*!< key for hmac */
#define HASH_RF_K14_OFFSET                                                0x88 /*!< key for hmac */
#define HASH_RF_K15_OFFSET                                                0x8c /*!< key for hmac */
#define HASH_RF_K16_OFFSET                                                0x90 /*!< key for hmac */
#define HASH_RF_K17_OFFSET                                                0x94 /*!< key for hmac */
#define HASH_RF_K18_OFFSET                                                0x98 /*!< key for hmac */
#define HASH_RF_K19_OFFSET                                                0x9c /*!< key for hmac */
#define HASH_RF_K20_OFFSET                                                0xa0 /*!< key for hmac */
#define HASH_RF_K21_OFFSET                                                0xa4 /*!< key for hmac */
#define HASH_RF_K22_OFFSET                                                0xa8 /*!< key for hmac */
#define HASH_RF_K23_OFFSET                                                0xac /*!< key for hmac */
#define HASH_RF_K24_OFFSET                                                0xb0 /*!< key for hmac */
#define HASH_RF_K25_OFFSET                                                0xb4 /*!< key for hmac */
#define HASH_RF_K26_OFFSET                                                0xb8 /*!< key for hmac */
#define HASH_RF_K27_OFFSET                                                0xbc /*!< key for hmac */
#define HASH_RF_K28_OFFSET                                                0xc0 /*!< key for hmac */
#define HASH_RF_K29_OFFSET                                                0xc4 /*!< key for hmac */
#define HASH_RF_K30_OFFSET                                                0xc8 /*!< key for hmac */
#define HASH_RF_K31_OFFSET                                                0xcc /*!< key for hmac */
#define HASH_RF_H0_OFFSET                                                 0xd0 /*!< HASH digest */
#define HASH_RF_H1_OFFSET                                                 0xd4 /*!< HASH digest */
#define HASH_RF_H2_OFFSET                                                 0xd8 /*!< HASH digest */
#define HASH_RF_H3_OFFSET                                                 0xdc /*!< HASH digest */
#define HASH_RF_H4_OFFSET                                                 0xe0 /*!< HASH digest */
#define HASH_RF_H5_OFFSET                                                 0xe4 /*!< HASH digest */
#define HASH_RF_H6_OFFSET                                                 0xe8 /*!< HASH digest */
#define HASH_RF_H7_OFFSET                                                 0xec /*!< HASH digest */
#define HASH_RF_H8_OFFSET                                                 0xf0 /*!< HASH digest */
#define HASH_RF_H9_OFFSET                                                 0xf4 /*!< HASH digest */
#define HASH_RF_H10_OFFSET                                                0xf8 /*!< HASH digest */
#define HASH_RF_H11_OFFSET                                                0xfc /*!< HASH digest */
#define HASH_RF_H12_OFFSET                                                0x100 /*!< HASH digest */
#define HASH_RF_H13_OFFSET                                                0x104 /*!< HASH digest */
#define HASH_RF_H14_OFFSET                                                0x108 /*!< HASH digest */
#define HASH_RF_H15_OFFSET                                                0x10c /*!< HASH digest */
#define HASH_RF_TDAT0_OFFSET                                              0x200 /*!< Total plain text length  read from fifo,that writed to fifo at first start of data segment */
#define HASH_RF_TDAT1_OFFSET                                              0x204 /*!< Total plain text length  read from fifo,that writed to fifo at first start of data segment */
#define HASH_RF_TDAT2_OFFSET                                              0x208 /*!< Total plain text length  read from fifo,that writed to fifo at first start of data segment */
#define HASH_RF_TDAT3_OFFSET                                              0x20c /*!< Total plain text length  read from fifo,that writed to fifo at first start of data segment */

 /* ===== HASH RF IP_VER Register definition ===== */
#define HASH_RF_IP_VER_MICRO                        BITS(0,7)                
#define HASH_RF_IP_VER_MINOR                        BITS(8,15)                
#define HASH_RF_IP_VER_MAJOR                        BITS(16,23)                
 
 /* ===== HASH RF SUPORT Register definition ===== */
#define HASH_RF_SUPORT_ALG_SHA1                     BIT(0)                                      /*!< algorithm of sha1 selection - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SHA1_NOT_SUPPORT              ((uint32_t)(0) << 0)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SHA1_SUPPORT                  ((uint32_t)(1) << 0)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sha1 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sha1 bit.
  * @retval 1 This is a valid alg_sha1 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SHA1(regval)               (\
                                         ((regval) == HASH_RF_SUPORT_ALG_SHA1_NOT_SUPPORT         ) || \
                                         ((regval) == HASH_RF_SUPORT_ALG_SHA1_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_MD5                      BIT(1)                                      /*!< algorithm of md5 selection  - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_MD5_NOT_SUPPORT               ((uint32_t)(0) << 1)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_MD5_SUPPORT                   ((uint32_t)(1) << 1)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_md5 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_md5 bit.
  * @retval 1 This is a valid alg_md5 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_MD5(regval)                (\
                                          ((regval) == HASH_RF_SUPORT_ALG_MD5_NOT_SUPPORT         ) || \
                                          ((regval) == HASH_RF_SUPORT_ALG_MD5_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_SHA224                   BIT(2)                                      /*!< algorithm of sha224 selection  - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SHA224_NOT_SUPPORT             ((uint32_t)(0) << 2)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SHA224_SUPPORT                ((uint32_t)(1) << 2)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sha224 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sha224 bit.
  * @retval 1 This is a valid alg_sha224 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SHA224(regval)             (\
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA224_NOT_SUPPORT         ) || \
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA224_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_SHA256                   BIT(3)                                      /*!< algorithm of sha256 selection - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SHA256_NOT_SUPPORT             ((uint32_t)(0) << 3)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SHA256_SUPPORT                ((uint32_t)(1) << 3)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sha256 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sha256 bit.
  * @retval 1 This is a valid alg_sha256 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SHA256(regval)             (\
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA256_NOT_SUPPORT         ) || \
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA256_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_SHA512                   BIT(4)                                      /*!< algorithm of sha512 selection - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SHA512_NOT_SUPPORT             ((uint32_t)(0) << 4)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SHA512_SUPPORT                ((uint32_t)(1) << 4)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sha512 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sha512 bit.
  * @retval 1 This is a valid alg_sha512 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SHA512(regval)             (\
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA512_NOT_SUPPORT         ) || \
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA512_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_SM3                      BIT(5)                                      /*!< algorithm of sm3 selection  - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SM3_NOT_SUPPORT               ((uint32_t)(0) << 5)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SM3_SUPPORT                   ((uint32_t)(1) << 5)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sm3 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sm3 bit.
  * @retval 1 This is a valid alg_sm3 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SM3(regval)                (\
                                          ((regval) == HASH_RF_SUPORT_ALG_SM3_NOT_SUPPORT         ) || \
                                          ((regval) == HASH_RF_SUPORT_ALG_SM3_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_SHA384                   BIT(6)                                      /*!< algorithm of sha384 selection - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_SHA384_NOT_SUPPORT             ((uint32_t)(0) << 6)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_SHA384_SUPPORT                ((uint32_t)(1) << 6)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_sha384 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_sha384 bit.
  * @retval 1 This is a valid alg_sha384 bit.
  */
#define IS_HASH_RF_SUPORT_ALG_SHA384(regval)             (\
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA384_NOT_SUPPORT         ) || \
                                       ((regval) == HASH_RF_SUPORT_ALG_SHA384_SUPPORT             )  \
                                                 )

#define HASH_RF_SUPORT_ALG_WPL                      BIT(7)                                      /*!< algorithm of whirlpool selection - 1'b0: not_support: not support   - 1'b1: support: support */
#define HASH_RF_SUPORT_ALG_WPL_NOT_SUPPORT               ((uint32_t)(0) << 7)                                                /*!< NOT_SUPPORT */
#define HASH_RF_SUPORT_ALG_WPL_SUPPORT                   ((uint32_t)(1) << 7)                                                /*!< SUPPORT */

/**
  * @brief Check the HASH_RF suport alg_wpl bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid alg_wpl bit.
  * @retval 1 This is a valid alg_wpl bit.
  */
#define IS_HASH_RF_SUPORT_ALG_WPL(regval)                (\
                                          ((regval) == HASH_RF_SUPORT_ALG_WPL_NOT_SUPPORT         ) || \
                                          ((regval) == HASH_RF_SUPORT_ALG_WPL_SUPPORT             )  \
                                                 )

 /* ===== HASH RF CTRL Register definition ===== */
#define HASH_RF_CTRL_SUSPEND                      BIT(0)                                      /*!< suspend current hash or hmac calculation ,ip_init clear - 1'b0: disable: disable suspend - 1'b1: enable: enable suspend  */
#define HASH_RF_CTRL_SUSPEND_OFS                  0U                                          /*!< HASH RF CTRL: SUSPEND Bit Offset */
#define HASH_RF_CTRL_SUSPEND_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< HASH RF CTRL: SUSPEND Bit Value */  
#define HASH_RF_CTRL_SUSPEND_DISABLE                   0x0UL                                                /*!< DISABLE */
#define HASH_RF_CTRL_SUSPEND_ENABLE                    BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF ctrl suspend bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid suspend bit.
  * @retval 1 This is a valid suspend bit.
  */
#define IS_HASH_RF_CTRL_SUSPEND(regval)                (\
                                          ((regval) == HASH_RF_CTRL_SUSPEND_DISABLE             ) || \
                                          ((regval) == HASH_RF_CTRL_SUSPEND_ENABLE              )  \
                                                 )

#define HASH_RF_CTRL_RESUME                       BIT(1)                                      /*!< resume from suspend status, active high */
#define HASH_RF_CTRL_RESUME_OFS                   1U                                          /*!< HASH RF CTRL: RESUME Bit Offset */
#define HASH_RF_CTRL_RESUME_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< HASH RF CTRL: RESUME Bit Value */  
#define HASH_RF_CTRL_DMAEN                        BIT(2)                                      /*!< enable dma mode - 1'b0: disable: disable DMA - 1'b1: enable: enable DMA */
#define HASH_RF_CTRL_DMAEN_OFS                    2U                                          /*!< HASH RF CTRL: DMAEN Bit Offset */
#define HASH_RF_CTRL_DMAEN_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< HASH RF CTRL: DMAEN Bit Value */  
#define HASH_RF_CTRL_DMAEN_DISABLE                     0x0UL                                                /*!< DISABLE */
#define HASH_RF_CTRL_DMAEN_ENABLE                      BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF ctrl dmaen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dmaen bit.
  * @retval 1 This is a valid dmaen bit.
  */
#define IS_HASH_RF_CTRL_DMAEN(regval)                  (\
                                            ((regval) == HASH_RF_CTRL_DMAEN_DISABLE             ) || \
                                            ((regval) == HASH_RF_CTRL_DMAEN_ENABLE              )  \
                                                 )

#define HASH_RF_CTRL_DATATYPE_MASK                BITS(3,4)                                   /*!< HASH RF CTRL: DATATYPE Bit Mask */  
#define HASH_RF_CTRL_DATATYPE_OFS                 3U                                          /*!< HASH RF CTRL: DATATYPE Bit Offset */
#define HASH_RF_CTRL_DATATYPE(regval)             (BITS(3,4) & ((uint32_t)(regval) << 3))        /*!< HASH RF CTRL: DATATYPE Bit Value */  
#define HASH_RF_CTRL_DATATYPE_32_BIT_DATA              HASH_RF_CTRL_DATATYPE(0)                                                  /*!< 32_BIT_DATA */
#define HASH_RF_CTRL_DATATYPE_16_BIT_DATA_OR_HALF_WORD             HASH_RF_CTRL_DATATYPE(1)                                                  /*!< 16_BIT_DATA_OR_HALF_WORD */
#define HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES             HASH_RF_CTRL_DATATYPE(2)                                                  /*!< 8_BIT_DATA_OR_BYTES */
#define HASH_RF_CTRL_DATATYPE_BIT_DATA_OR_BIT_STRING             HASH_RF_CTRL_DATATYPE(3)                                                  /*!< BIT_DATA_OR_BIT_STRING */

/**
  * @brief Check the HASH_RF ctrl datatype bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid datatype bits.
  * @retval 1 This is a valid datatype bits.
  */
#define IS_HASH_RF_CTRL_DATATYPE(regval)               (\
                                         ((regval) == HASH_RF_CTRL_DATATYPE_32_BIT_DATA         ) || \
                                         ((regval) == HASH_RF_CTRL_DATATYPE_16_BIT_DATA_OR_HALF_WORD) || \
                                         ((regval) == HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES ) || \
                                         ((regval) == HASH_RF_CTRL_DATATYPE_BIT_DATA_OR_BIT_STRING)  \
                                                 )

#define HASH_RF_CTRL_MODE                         BIT(5)                                      /*!< configure to use hash function or hmac, - 1'b0: hash: hash mode   - 1'b1: hmac: hmac mode */
#define HASH_RF_CTRL_MODE_OFS                     5U                                          /*!< HASH RF CTRL: MODE Bit Offset */
#define HASH_RF_CTRL_MODE_VAL(regval)                 (BIT(5) & ((uint32_t)(regval) << 5))        /*!< HASH RF CTRL: MODE Bit Value */  
#define HASH_RF_CTRL_MODE_HASH                         0x0UL                                                /*!< HASH */
#define HASH_RF_CTRL_MODE_HMAC                         BIT(5)                                                   /*!< HMAC */

/**
  * @brief Check the HASH_RF ctrl mode bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mode bit.
  * @retval 1 This is a valid mode bit.
  */
#define IS_HASH_RF_CTRL_MODE(regval)                   (\
                                             ((regval) == HASH_RF_CTRL_MODE_HASH                ) || \
                                             ((regval) == HASH_RF_CTRL_MODE_HMAC                )  \
                                                 )

#define HASH_RF_CTRL_LAST                         BIT(6)                                      /*!< last segment data indication, - 1'b0: False:  not last segment   - 1'b1: True:  last segment */
#define HASH_RF_CTRL_LAST_OFS                     6U                                          /*!< HASH RF CTRL: LAST Bit Offset */
#define HASH_RF_CTRL_LAST_VAL(regval)                 (BIT(6) & ((uint32_t)(regval) << 6))        /*!< HASH RF CTRL: LAST Bit Value */  
#define HASH_RF_CTRL_LAST_FALSE                        0x0UL                                                /*!< FALSE */
#define HASH_RF_CTRL_LAST_TRUE                         BIT(6)                                                   /*!< TRUE */

/**
  * @brief Check the HASH_RF ctrl last bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid last bit.
  * @retval 1 This is a valid last bit.
  */
#define IS_HASH_RF_CTRL_LAST(regval)                   (\
                                             ((regval) == HASH_RF_CTRL_LAST_FALSE               ) || \
                                             ((regval) == HASH_RF_CTRL_LAST_TRUE                )  \
                                                 )

#define HASH_RF_CTRL_ALGO_MASK                    BITS(7,9)                                   /*!< HASH RF CTRL: ALGO Bit Mask */  
#define HASH_RF_CTRL_ALGO_OFS                     7U                                          /*!< HASH RF CTRL: ALGO Bit Offset */
#define HASH_RF_CTRL_ALGO(regval)                 (BITS(7,9) & ((uint32_t)(regval) << 7))        /*!< HASH RF CTRL: ALGO Bit Value */  
#define HASH_RF_CTRL_ALGO_SHA_1                        HASH_RF_CTRL_ALGO(0)                                                  /*!< SHA_1 */
#define HASH_RF_CTRL_ALGO_MD5                          HASH_RF_CTRL_ALGO(1)                                                  /*!< MD5 */
#define HASH_RF_CTRL_ALGO_SHA_224                      HASH_RF_CTRL_ALGO(2)                                                  /*!< SHA_224 */
#define HASH_RF_CTRL_ALGO_SHA_256                      HASH_RF_CTRL_ALGO(3)                                                  /*!< SHA_256 */
#define HASH_RF_CTRL_ALGO_SHA_512                      HASH_RF_CTRL_ALGO(4)                                                  /*!< SHA_512 */
#define HASH_RF_CTRL_ALGO_SM3                          HASH_RF_CTRL_ALGO(5)                                                  /*!< SM3 */
#define HASH_RF_CTRL_ALGO_SHA384                       HASH_RF_CTRL_ALGO(6)                                                  /*!< SHA384 */

/**
  * @brief Check the HASH_RF ctrl algo bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid algo bits.
  * @retval 1 This is a valid algo bits.
  */
#define IS_HASH_RF_CTRL_ALGO(regval)                   (\
                                             ((regval) == HASH_RF_CTRL_ALGO_SHA_1               ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_MD5                 ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_SHA_224             ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_SHA_256             ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_SHA_512             ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_SM3                 ) || \
                                             ((regval) == HASH_RF_CTRL_ALGO_SHA384              )  \
                                                 )

#define HASH_RF_CTRL_HSH_HMC_EN                   BIT(10)                                      /*!< hash or hmac enable configure - 1'b0: disable: disable - 1'b1: enable: enable */
#define HASH_RF_CTRL_HSH_HMC_EN_OFS               10U                                          /*!< HASH RF CTRL: HSH_HMC_EN Bit Offset */
#define HASH_RF_CTRL_HSH_HMC_EN_VAL(regval)           (BIT(10) & ((uint32_t)(regval) << 10))        /*!< HASH RF CTRL: HSH_HMC_EN Bit Value */  
#define HASH_RF_CTRL_HSH_HMC_EN_DISABLE                0x0UL                                                /*!< DISABLE */
#define HASH_RF_CTRL_HSH_HMC_EN_ENABLE                 BIT(10)                                                  /*!< ENABLE */

/**
  * @brief Check the HASH_RF ctrl hsh_hmc_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid hsh_hmc_en bit.
  * @retval 1 This is a valid hsh_hmc_en bit.
  */
#define IS_HASH_RF_CTRL_HSH_HMC_EN(regval)             (\
                                       ((regval) == HASH_RF_CTRL_HSH_HMC_EN_DISABLE             ) || \
                                       ((regval) == HASH_RF_CTRL_HSH_HMC_EN_ENABLE              )  \
                                                 )

#define HASH_RF_CTRL_FST_SEG                      BIT(11)                                      /*!< first segment indication - 1'b0: False: not first segnmet.   - 1'b1: True: first segment.  */
#define HASH_RF_CTRL_FST_SEG_OFS                  11U                                          /*!< HASH RF CTRL: FST_SEG Bit Offset */
#define HASH_RF_CTRL_FST_SEG_VAL(regval)              (BIT(11) & ((uint32_t)(regval) << 11))        /*!< HASH RF CTRL: FST_SEG Bit Value */  
#define HASH_RF_CTRL_FST_SEG_FALSE                     0x0UL                                                /*!< FALSE */
#define HASH_RF_CTRL_FST_SEG_TRUE                      BIT(11)                                                  /*!< TRUE */

/**
  * @brief Check the HASH_RF ctrl fst_seg bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fst_seg bit.
  * @retval 1 This is a valid fst_seg bit.
  */
#define IS_HASH_RF_CTRL_FST_SEG(regval)                (\
                                          ((regval) == HASH_RF_CTRL_FST_SEG_FALSE               ) || \
                                          ((regval) == HASH_RF_CTRL_FST_SEG_TRUE                )  \
                                                 )

#define HASH_RF_CTRL_H_TYPE_MASK                  BITS(12,13)                                   /*!< HASH RF CTRL: H_TYPE Bit Mask */  
#define HASH_RF_CTRL_H_TYPE_OFS                   12U                                          /*!< HASH RF CTRL: H_TYPE Bit Offset */
#define HASH_RF_CTRL_H_TYPE(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< HASH RF CTRL: H_TYPE Bit Value */  
#define HASH_RF_CTRL_H_TYPE_32_BIT_DATA                HASH_RF_CTRL_H_TYPE(0)                                                  /*!< 32_BIT_DATA */
#define HASH_RF_CTRL_H_TYPE_16_BIT_DATA_OR_HALF_WORD             HASH_RF_CTRL_H_TYPE(1)                                                  /*!< 16_BIT_DATA_OR_HALF_WORD */
#define HASH_RF_CTRL_H_TYPE_8_BIT_DATA_OR_BYTES             HASH_RF_CTRL_H_TYPE(2)                                                  /*!< 8_BIT_DATA_OR_BYTES */
#define HASH_RF_CTRL_H_TYPE_BIT_DATA_OR_BIT_STRING             HASH_RF_CTRL_H_TYPE(3)                                                  /*!< BIT_DATA_OR_BIT_STRING */

/**
  * @brief Check the HASH_RF ctrl h_type bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid h_type bits.
  * @retval 1 This is a valid h_type bits.
  */
#define IS_HASH_RF_CTRL_H_TYPE(regval)                 (\
                                           ((regval) == HASH_RF_CTRL_H_TYPE_32_BIT_DATA         ) || \
                                           ((regval) == HASH_RF_CTRL_H_TYPE_16_BIT_DATA_OR_HALF_WORD) || \
                                           ((regval) == HASH_RF_CTRL_H_TYPE_8_BIT_DATA_OR_BYTES ) || \
                                           ((regval) == HASH_RF_CTRL_H_TYPE_BIT_DATA_OR_BIT_STRING)  \
                                                 )

 /* ===== HASH RF CDAT Register definition ===== */
#define HASH_RF_CDAT_CALCLEN_MASK                 BITS(0,31)                                   /*!< HASH RF CDAT: CALCLEN Bit Mask */  
#define HASH_RF_CDAT_CALCLEN_OFS                  0U                                          /*!< HASH RF CDAT: CALCLEN Bit Offset */
#define HASH_RF_CDAT_CALCLEN(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF CDAT: CALCLEN Bit Value */  
 
 /* ===== HASH RF BLK Register definition ===== */
#define HASH_RF_BLK_CNT_MASK                     BITS(0,31)                                   /*!< HASH RF BLK: CNT Bit Mask */  
#define HASH_RF_BLK_CNT_OFS                      0U                                          /*!< HASH RF BLK: CNT Bit Offset */
#define HASH_RF_BLK_CNT(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF BLK: CNT Bit Value */  
 
 /* ===== HASH RF TIM Register definition ===== */
#define HASH_RF_TIM_OUT_MASK                     BITS(0,15)                                   /*!< HASH RF TIM: OUT Bit Mask */  
#define HASH_RF_TIM_OUT_OFS                      0U                                          /*!< HASH RF TIM: OUT Bit Offset */
#define HASH_RF_TIM_OUT(regval)                  (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< HASH RF TIM: OUT Bit Value */  
 
 /* ===== HASH RF INT_ENB Register definition ===== */
#define HASH_RF_INT_ENB_HSHIE                        BIT(0)                                      /*!< hash calculation finished interrupt enable, - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_HSHIE_OFS                    0U                                          /*!< HASH RF INT ENB: HSHIE Bit Offset */
#define HASH_RF_INT_ENB_HSHIE_VAL(regval)                (BIT(0) & ((uint32_t)(regval) << 0))        /*!< HASH RF INT ENB: HSHIE Bit Value */  
#define HASH_RF_INT_ENB_HSHIE_DISABLE                     0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_HSHIE_ENABLE                      BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb hshie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid hshie bit.
  * @retval 1 This is a valid hshie bit.
  */
#define IS_HASH_RF_INT_ENB_HSHIE(regval)                  (\
                                            ((regval) == HASH_RF_INT_ENB_HSHIE_DISABLE             ) || \
                                            ((regval) == HASH_RF_INT_ENB_HSHIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_FIFOREQIE                    BIT(1)                                      /*!< fifo write request interrupt enable - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_FIFOREQIE_OFS                1U                                          /*!< HASH RF INT ENB: FIFOREQIE Bit Offset */
#define HASH_RF_INT_ENB_FIFOREQIE_VAL(regval)            (BIT(1) & ((uint32_t)(regval) << 1))        /*!< HASH RF INT ENB: FIFOREQIE Bit Value */  
#define HASH_RF_INT_ENB_FIFOREQIE_DISABLE                 0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_FIFOREQIE_ENABLE                  BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb fiforeqie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid fiforeqie bit.
  * @retval 1 This is a valid fiforeqie bit.
  */
#define IS_HASH_RF_INT_ENB_FIFOREQIE(regval)              (\
                                        ((regval) == HASH_RF_INT_ENB_FIFOREQIE_DISABLE             ) || \
                                        ((regval) == HASH_RF_INT_ENB_FIFOREQIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_OVRFLWIE                     BIT(2)                                      /*!< fifo full terrupt enable, - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_OVRFLWIE_OFS                 2U                                          /*!< HASH RF INT ENB: OVRFLWIE Bit Offset */
#define HASH_RF_INT_ENB_OVRFLWIE_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< HASH RF INT ENB: OVRFLWIE Bit Value */  
#define HASH_RF_INT_ENB_OVRFLWIE_DISABLE                  0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_OVRFLWIE_ENABLE                   BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb ovrflwie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ovrflwie bit.
  * @retval 1 This is a valid ovrflwie bit.
  */
#define IS_HASH_RF_INT_ENB_OVRFLWIE(regval)               (\
                                         ((regval) == HASH_RF_INT_ENB_OVRFLWIE_DISABLE             ) || \
                                         ((regval) == HASH_RF_INT_ENB_OVRFLWIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_UNDFLWIE                     BIT(3)                                      /*!< fifo empty interrupt enable - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_UNDFLWIE_OFS                 3U                                          /*!< HASH RF INT ENB: UNDFLWIE Bit Offset */
#define HASH_RF_INT_ENB_UNDFLWIE_VAL(regval)             (BIT(3) & ((uint32_t)(regval) << 3))        /*!< HASH RF INT ENB: UNDFLWIE Bit Value */  
#define HASH_RF_INT_ENB_UNDFLWIE_DISABLE                  0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_UNDFLWIE_ENABLE                   BIT(3)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb undflwie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid undflwie bit.
  * @retval 1 This is a valid undflwie bit.
  */
#define IS_HASH_RF_INT_ENB_UNDFLWIE(regval)               (\
                                         ((regval) == HASH_RF_INT_ENB_UNDFLWIE_DISABLE             ) || \
                                         ((regval) == HASH_RF_INT_ENB_UNDFLWIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_TOUTIE                       BIT(4)                                      /*!< fifo require data without ack interrupt time out interrupt enable - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_TOUTIE_OFS                   4U                                          /*!< HASH RF INT ENB: TOUTIE Bit Offset */
#define HASH_RF_INT_ENB_TOUTIE_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< HASH RF INT ENB: TOUTIE Bit Value */  
#define HASH_RF_INT_ENB_TOUTIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_TOUTIE_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb toutie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid toutie bit.
  * @retval 1 This is a valid toutie bit.
  */
#define IS_HASH_RF_INT_ENB_TOUTIE(regval)                 (\
                                           ((regval) == HASH_RF_INT_ENB_TOUTIE_DISABLE             ) || \
                                           ((regval) == HASH_RF_INT_ENB_TOUTIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_DLENIE                       BIT(5)                                      /*!< data length error interrupt enable, when a segment ready, current segment data length =0 - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_DLENIE_OFS                   5U                                          /*!< HASH RF INT ENB: DLENIE Bit Offset */
#define HASH_RF_INT_ENB_DLENIE_VAL(regval)               (BIT(5) & ((uint32_t)(regval) << 5))        /*!< HASH RF INT ENB: DLENIE Bit Value */  
#define HASH_RF_INT_ENB_DLENIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_DLENIE_ENABLE                     BIT(5)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb dlenie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dlenie bit.
  * @retval 1 This is a valid dlenie bit.
  */
#define IS_HASH_RF_INT_ENB_DLENIE(regval)                 (\
                                           ((regval) == HASH_RF_INT_ENB_DLENIE_DISABLE             ) || \
                                           ((regval) == HASH_RF_INT_ENB_DLENIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_SEGIE                        BIT(6)                                      /*!< a segment calculation complete interrupt enable, - 1'b0: disable: disable   - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_SEGIE_OFS                    6U                                          /*!< HASH RF INT ENB: SEGIE Bit Offset */
#define HASH_RF_INT_ENB_SEGIE_VAL(regval)                (BIT(6) & ((uint32_t)(regval) << 6))        /*!< HASH RF INT ENB: SEGIE Bit Value */  
#define HASH_RF_INT_ENB_SEGIE_DISABLE                     0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_SEGIE_ENABLE                      BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb segie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid segie bit.
  * @retval 1 This is a valid segie bit.
  */
#define IS_HASH_RF_INT_ENB_SEGIE(regval)                  (\
                                            ((regval) == HASH_RF_INT_ENB_SEGIE_DISABLE             ) || \
                                            ((regval) == HASH_RF_INT_ENB_SEGIE_ENABLE              )  \
                                                 )

#define HASH_RF_INT_ENB_OPADIE                       BIT(7)                                      /*!< hmac opad  key  input request interrupt enable - 1'b0: disable: disable - 1'b1: enable: enable */
#define HASH_RF_INT_ENB_OPADIE_OFS                   7U                                          /*!< HASH RF INT ENB: OPADIE Bit Offset */
#define HASH_RF_INT_ENB_OPADIE_VAL(regval)               (BIT(7) & ((uint32_t)(regval) << 7))        /*!< HASH RF INT ENB: OPADIE Bit Value */  
#define HASH_RF_INT_ENB_OPADIE_DISABLE                    0x0UL                                             /*!< DISABLE */
#define HASH_RF_INT_ENB_OPADIE_ENABLE                     BIT(7)                                                   /*!< ENABLE */

/**
  * @brief Check the HASH_RF int_enb opadie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid opadie bit.
  * @retval 1 This is a valid opadie bit.
  */
#define IS_HASH_RF_INT_ENB_OPADIE(regval)                 (\
                                           ((regval) == HASH_RF_INT_ENB_OPADIE_DISABLE             ) || \
                                           ((regval) == HASH_RF_INT_ENB_OPADIE_ENABLE              )  \
                                                 )

 /* ===== HASH RF INT_STA Register definition ===== */
#define HASH_RF_INT_STA_HSHINT                       BIT(0)                                      /*!< hash calculation finished indication, active high */
#define HASH_RF_INT_STA_FIFOREQINT                   BIT(1)                                      /*!< fifo write request indication, active high */
#define HASH_RF_INT_STA_OVRFLWINT                    BIT(2)                                      /*!< fifo over flow inidcation after mask, active high */
#define HASH_RF_INT_STA_UNDFLWINT                    BIT(3)                                      /*!< fifo under flow indication, active high */
#define HASH_RF_INT_STA_TOUTINT                      BIT(4)                                      /*!< fifo under flow indication, active high */
#define HASH_RF_INT_STA_DLENINT                      BIT(5)                                      /*!< At the start of a segment data write to  input fifo, HASH begin to work , segment data length =0 detected  interrupt, active high */
#define HASH_RF_INT_STA_SEGINT                       BIT(6)                                      /*!< a segment calculation complete interrupt status, active high */
#define HASH_RF_INT_STA_OPADINT                      BIT(7)                                      /*!< hmac opad  key  input request interrupt */
 
 /* ===== HASH RF STA_MSK Register definition ===== */
#define HASH_RF_STA_MSK_HSHINTMSK                    BIT(0)                                      /*!< hash calculation finished indication after mask, active high */
#define HASH_RF_STA_MSK_FIFOREQINTMSK                BIT(1)                                      /*!< fifo write request indication after mask, active high */
#define HASH_RF_STA_MSK_OVRFLWINTMSK                 BIT(2)                                      /*!< fifo over flow inidcation after mask, active high */
#define HASH_RF_STA_MSK_UNDFLWINTMSK                 BIT(3)                                      /*!< fifo under flow indication after mask, active high */
#define HASH_RF_STA_MSK_TOUTINTMSK                   BIT(4)                                      /*!< fifo require data without ack interrupt after mask, active high */
#define HASH_RF_STA_MSK_DLENINTMSK                   BIT(5)                                      /*!< when a segment ready, data length =0 or not last seg blk_len =0 interrupt after mask, active high */
#define HASH_RF_STA_MSK_SEGINTMSK                    BIT(6)                                      /*!< a segment calculation complete interrupt after mask, active high */
#define HASH_RF_STA_MSK_OPADINTMSK                   BIT(7)                                      /*!< hmac opad  key  input request interrupt after mask, active high */
 
 /* ===== HASH RF INT_CLR Register definition ===== */
#define HASH_RF_INT_CLR_HSHINTC                      BIT(0)                                      /*!< hash calculation finished interrupt status clear */
#define HASH_RF_INT_CLR_HSHINTC_OFS                  0U                                          /*!< HASH RF INT CLR: HSHINTC Bit Offset */
#define HASH_RF_INT_CLR_HSHINTC_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< HASH RF INT CLR: HSHINTC Bit Value */  
#define HASH_RF_INT_CLR_OVRFLWINTC                   BIT(2)                                      /*!< fifo overflow interrupt status clear */
#define HASH_RF_INT_CLR_OVRFLWINTC_OFS               2U                                          /*!< HASH RF INT CLR: OVRFLWINTC Bit Offset */
#define HASH_RF_INT_CLR_OVRFLWINTC_VAL(regval)           (BIT(2) & ((uint32_t)(regval) << 2))        /*!< HASH RF INT CLR: OVRFLWINTC Bit Value */  
#define HASH_RF_INT_CLR_UNDFLWINTC                   BIT(3)                                      /*!< fifo underflow interrupt status clear */
#define HASH_RF_INT_CLR_UNDFLWINTC_OFS               3U                                          /*!< HASH RF INT CLR: UNDFLWINTC Bit Offset */
#define HASH_RF_INT_CLR_UNDFLWINTC_VAL(regval)           (BIT(3) & ((uint32_t)(regval) << 3))        /*!< HASH RF INT CLR: UNDFLWINTC Bit Value */  
#define HASH_RF_INT_CLR_TOUTINTC                     BIT(4)                                      /*!< fifo require data without ack interrupt status clear */
#define HASH_RF_INT_CLR_TOUTINTC_OFS                 4U                                          /*!< HASH RF INT CLR: TOUTINTC Bit Offset */
#define HASH_RF_INT_CLR_TOUTINTC_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< HASH RF INT CLR: TOUTINTC Bit Value */  
#define HASH_RF_INT_CLR_DLENINTC                     BIT(5)                                      /*!< when a segment ready, data length =0 or not last seg blk_len =0 interrupt status clear */
#define HASH_RF_INT_CLR_DLENINTC_OFS                 5U                                          /*!< HASH RF INT CLR: DLENINTC Bit Offset */
#define HASH_RF_INT_CLR_DLENINTC_VAL(regval)             (BIT(5) & ((uint32_t)(regval) << 5))        /*!< HASH RF INT CLR: DLENINTC Bit Value */  
#define HASH_RF_INT_CLR_SEGINTC                      BIT(6)                                      /*!< a segment calculation complete interrupt status clear */
#define HASH_RF_INT_CLR_SEGINTC_OFS                  6U                                          /*!< HASH RF INT CLR: SEGINTC Bit Offset */
#define HASH_RF_INT_CLR_SEGINTC_VAL(regval)              (BIT(6) & ((uint32_t)(regval) << 6))        /*!< HASH RF INT CLR: SEGINTC Bit Value */  
#define HASH_RF_INT_CLR_OPADINTC                     BIT(7)                                      /*!< hmac opad  key  input request interrupt status clear */
#define HASH_RF_INT_CLR_OPADINTC_OFS                 7U                                          /*!< HASH RF INT CLR: OPADINTC Bit Offset */
#define HASH_RF_INT_CLR_OPADINTC_VAL(regval)             (BIT(7) & ((uint32_t)(regval) << 7))        /*!< HASH RF INT CLR: OPADINTC Bit Value */  
 
 /* ===== HASH RF FIFO Register definition ===== */
#define HASH_RF_FIFO_DATA_MASK                    BITS(0,31)                                   /*!< HASH RF FIFO: DATA Bit Mask */  
#define HASH_RF_FIFO_DATA_OFS                     0U                                          /*!< HASH RF FIFO: DATA Bit Offset */
#define HASH_RF_FIFO_DATA(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF FIFO: DATA Bit Value */  
 
 /* ===== HASH RF SYS_STA Register definition ===== */
#define HASH_RF_SYS_STA_FLVL                         BITS(0,2)                
#define HASH_RF_SYS_STA_FLVL_FIFO_EMPTY                   ((uint32_t)(0) << 0)                                               /*!< FIFO_EMPTY */
#define HASH_RF_SYS_STA_FLVL_FIFO_LESS_1_4                ((uint32_t)(1) << 0)                                               /*!< FIFO_LESS_1_4 */
#define HASH_RF_SYS_STA_FLVL_FIFO_LESS_1_2                ((uint32_t)(2) << 0)                                               /*!< FIFO_LESS_1_2 */
#define HASH_RF_SYS_STA_FLVL_FIFO_LESS_3_4                ((uint32_t)(3) << 0)                                               /*!< FIFO_LESS_3_4 */
#define HASH_RF_SYS_STA_FLVL_FIFO_NOT_FULL                ((uint32_t)(4) << 0)                                               /*!< FIFO_NOT_FULL */
#define HASH_RF_SYS_STA_FLVL_FIFO_FULL                    ((uint32_t)(5) << 0)                                               /*!< FIFO_FULL */

/**
  * @brief Check the HASH_RF sys_sta flvl bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid flvl bits.
  * @retval 1 This is a valid flvl bits.
  */
#define IS_HASH_RF_SYS_STA_FLVL(regval)                   (\
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_EMPTY          ) || \
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_LESS_1_4       ) || \
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_LESS_1_2       ) || \
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_LESS_3_4       ) || \
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_NOT_FULL       ) || \
                                             ((regval) == HASH_RF_SYS_STA_FLVL_FIFO_FULL           )  \
                                                 )

#define HASH_RF_SYS_STA_BLKRDY                       BIT(4)                                      /*!< indicate if a block size data had been pushed to fifo,  when suspend and switch to other algorithm  should detect this bit , active high */
 
 /* ===== HASH RF SFT_INI Register definition ===== */
#define HASH_RF_SFT_INI_IP_INIT                      BIT(0)                                      /*!< Software Initialize message digest calculation,0: don't initialize 1: initialize Must first disable hsh_hmac_en and resume(if configured) ,then this configure can be valid . */
#define HASH_RF_SFT_INI_IP_INIT_OFS                  0U                                          /*!< HASH RF SFT INI: IP_INIT Bit Offset */
#define HASH_RF_SFT_INI_IP_INIT_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< HASH RF SFT INI: IP_INIT Bit Value */  
 
 /* ===== HASH RF AMPTY Register definition ===== */
#define HASH_RF_AMPTY_TH_MASK                      BITS(0,5)                                   /*!< HASH RF AMPTY: TH Bit Mask */  
#define HASH_RF_AMPTY_TH_OFS                       0U                                          /*!< HASH RF AMPTY: TH Bit Offset */
#define HASH_RF_AMPTY_TH(regval)                   (BITS(0,5) & ((uint32_t)(regval) << 0))        /*!< HASH RF AMPTY: TH Bit Value */  
 
 /* ===== HASH RF K0 Register definition ===== */
#define HASH_RF_K0_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K1 Register definition ===== */
#define HASH_RF_K1_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K2 Register definition ===== */
#define HASH_RF_K2_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K3 Register definition ===== */
#define HASH_RF_K3_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K4 Register definition ===== */
#define HASH_RF_K4_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K5 Register definition ===== */
#define HASH_RF_K5_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K6 Register definition ===== */
#define HASH_RF_K6_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K7 Register definition ===== */
#define HASH_RF_K7_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K8 Register definition ===== */
#define HASH_RF_K8_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K9 Register definition ===== */
#define HASH_RF_K9_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K10 Register definition ===== */
#define HASH_RF_K10_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K11 Register definition ===== */
#define HASH_RF_K11_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K12 Register definition ===== */
#define HASH_RF_K12_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K13 Register definition ===== */
#define HASH_RF_K13_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K14 Register definition ===== */
#define HASH_RF_K14_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K15 Register definition ===== */
#define HASH_RF_K15_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K16 Register definition ===== */
#define HASH_RF_K16_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K17 Register definition ===== */
#define HASH_RF_K17_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K18 Register definition ===== */
#define HASH_RF_K18_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K19 Register definition ===== */
#define HASH_RF_K19_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K20 Register definition ===== */
#define HASH_RF_K20_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K21 Register definition ===== */
#define HASH_RF_K21_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K22 Register definition ===== */
#define HASH_RF_K22_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K23 Register definition ===== */
#define HASH_RF_K23_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K24 Register definition ===== */
#define HASH_RF_K24_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K25 Register definition ===== */
#define HASH_RF_K25_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K26 Register definition ===== */
#define HASH_RF_K26_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K27 Register definition ===== */
#define HASH_RF_K27_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K28 Register definition ===== */
#define HASH_RF_K28_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K29 Register definition ===== */
#define HASH_RF_K29_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K30 Register definition ===== */
#define HASH_RF_K30_DAT                          BITS(0,31)                
 
 /* ===== HASH RF K31 Register definition ===== */
#define HASH_RF_K31_DAT                          BITS(0,31)                
 
 /* ===== HASH RF H0 Register definition ===== */
#define HASH_RF_H0_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H0: REG Bit Mask */  
#define HASH_RF_H0_REG_OFS                      0U                                          /*!< HASH RF H0: REG Bit Offset */
#define HASH_RF_H0_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H0: REG Bit Value */  
 
 /* ===== HASH RF H1 Register definition ===== */
#define HASH_RF_H1_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H1: REG Bit Mask */  
#define HASH_RF_H1_REG_OFS                      0U                                          /*!< HASH RF H1: REG Bit Offset */
#define HASH_RF_H1_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H1: REG Bit Value */  
 
 /* ===== HASH RF H2 Register definition ===== */
#define HASH_RF_H2_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H2: REG Bit Mask */  
#define HASH_RF_H2_REG_OFS                      0U                                          /*!< HASH RF H2: REG Bit Offset */
#define HASH_RF_H2_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H2: REG Bit Value */  
 
 /* ===== HASH RF H3 Register definition ===== */
#define HASH_RF_H3_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H3: REG Bit Mask */  
#define HASH_RF_H3_REG_OFS                      0U                                          /*!< HASH RF H3: REG Bit Offset */
#define HASH_RF_H3_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H3: REG Bit Value */  
 
 /* ===== HASH RF H4 Register definition ===== */
#define HASH_RF_H4_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H4: REG Bit Mask */  
#define HASH_RF_H4_REG_OFS                      0U                                          /*!< HASH RF H4: REG Bit Offset */
#define HASH_RF_H4_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H4: REG Bit Value */  
 
 /* ===== HASH RF H5 Register definition ===== */
#define HASH_RF_H5_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H5: REG Bit Mask */  
#define HASH_RF_H5_REG_OFS                      0U                                          /*!< HASH RF H5: REG Bit Offset */
#define HASH_RF_H5_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H5: REG Bit Value */  
 
 /* ===== HASH RF H6 Register definition ===== */
#define HASH_RF_H6_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H6: REG Bit Mask */  
#define HASH_RF_H6_REG_OFS                      0U                                          /*!< HASH RF H6: REG Bit Offset */
#define HASH_RF_H6_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H6: REG Bit Value */  
 
 /* ===== HASH RF H7 Register definition ===== */
#define HASH_RF_H7_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H7: REG Bit Mask */  
#define HASH_RF_H7_REG_OFS                      0U                                          /*!< HASH RF H7: REG Bit Offset */
#define HASH_RF_H7_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H7: REG Bit Value */  
 
 /* ===== HASH RF H8 Register definition ===== */
#define HASH_RF_H8_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H8: REG Bit Mask */  
#define HASH_RF_H8_REG_OFS                      0U                                          /*!< HASH RF H8: REG Bit Offset */
#define HASH_RF_H8_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H8: REG Bit Value */  
 
 /* ===== HASH RF H9 Register definition ===== */
#define HASH_RF_H9_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H9: REG Bit Mask */  
#define HASH_RF_H9_REG_OFS                      0U                                          /*!< HASH RF H9: REG Bit Offset */
#define HASH_RF_H9_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H9: REG Bit Value */  
 
 /* ===== HASH RF H10 Register definition ===== */
#define HASH_RF_H10_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H10: REG Bit Mask */  
#define HASH_RF_H10_REG_OFS                      0U                                          /*!< HASH RF H10: REG Bit Offset */
#define HASH_RF_H10_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H10: REG Bit Value */  
 
 /* ===== HASH RF H11 Register definition ===== */
#define HASH_RF_H11_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H11: REG Bit Mask */  
#define HASH_RF_H11_REG_OFS                      0U                                          /*!< HASH RF H11: REG Bit Offset */
#define HASH_RF_H11_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H11: REG Bit Value */  
 
 /* ===== HASH RF H12 Register definition ===== */
#define HASH_RF_H12_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H12: REG Bit Mask */  
#define HASH_RF_H12_REG_OFS                      0U                                          /*!< HASH RF H12: REG Bit Offset */
#define HASH_RF_H12_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H12: REG Bit Value */  
 
 /* ===== HASH RF H13 Register definition ===== */
#define HASH_RF_H13_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H13: REG Bit Mask */  
#define HASH_RF_H13_REG_OFS                      0U                                          /*!< HASH RF H13: REG Bit Offset */
#define HASH_RF_H13_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H13: REG Bit Value */  
 
 /* ===== HASH RF H14 Register definition ===== */
#define HASH_RF_H14_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H14: REG Bit Mask */  
#define HASH_RF_H14_REG_OFS                      0U                                          /*!< HASH RF H14: REG Bit Offset */
#define HASH_RF_H14_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H14: REG Bit Value */  
 
 /* ===== HASH RF H15 Register definition ===== */
#define HASH_RF_H15_REG_MASK                     BITS(0,31)                                   /*!< HASH RF H15: REG Bit Mask */  
#define HASH_RF_H15_REG_OFS                      0U                                          /*!< HASH RF H15: REG Bit Offset */
#define HASH_RF_H15_REG(regval)                  (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF H15: REG Bit Value */  
 
 /* ===== HASH RF TDAT0 Register definition ===== */
#define HASH_RF_TDAT0_TOTLEN0_MASK                 BITS(0,31)                                   /*!< HASH RF TDAT0: TOTLEN0 Bit Mask */  
#define HASH_RF_TDAT0_TOTLEN0_OFS                  0U                                          /*!< HASH RF TDAT0: TOTLEN0 Bit Offset */
#define HASH_RF_TDAT0_TOTLEN0(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF TDAT0: TOTLEN0 Bit Value */  
 
 /* ===== HASH RF TDAT1 Register definition ===== */
#define HASH_RF_TDAT1_TOTLEN1_MASK                 BITS(0,31)                                   /*!< HASH RF TDAT1: TOTLEN1 Bit Mask */  
#define HASH_RF_TDAT1_TOTLEN1_OFS                  0U                                          /*!< HASH RF TDAT1: TOTLEN1 Bit Offset */
#define HASH_RF_TDAT1_TOTLEN1(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF TDAT1: TOTLEN1 Bit Value */  
 
 /* ===== HASH RF TDAT2 Register definition ===== */
#define HASH_RF_TDAT2_TOTLEN2_MASK                 BITS(0,31)                                   /*!< HASH RF TDAT2: TOTLEN2 Bit Mask */  
#define HASH_RF_TDAT2_TOTLEN2_OFS                  0U                                          /*!< HASH RF TDAT2: TOTLEN2 Bit Offset */
#define HASH_RF_TDAT2_TOTLEN2(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF TDAT2: TOTLEN2 Bit Value */  
 
 /* ===== HASH RF TDAT3 Register definition ===== */
#define HASH_RF_TDAT3_TOTLEN3_MASK                 BITS(0,31)                                   /*!< HASH RF TDAT3: TOTLEN3 Bit Mask */  
#define HASH_RF_TDAT3_TOTLEN3_OFS                  0U                                          /*!< HASH RF TDAT3: TOTLEN3 Bit Offset */
#define HASH_RF_TDAT3_TOTLEN3(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< HASH RF TDAT3: TOTLEN3 Bit Value */  

/**
  * @brief  Get Hash specified digest value.
  * @param  HANDLE HASH handle
  * @param  NUM specifies the digest.
  *          This parameter can be 0 ~ 15:
  * @retval digest value of the appointed digest register
  */
#define HASH_DIGEST_REG(HANDLE, NUM)     (REG32((uint64_t)((uint64_t)(HANDLE) + HASH_RF_H0_OFFSET + (0x04*(NUM)))))

/**
* @brief  Initializes the HASH peripheral according to the specified parameters
*         in the HASH_InitStruct structure.
* @note   the hash processor is reset when calling this function so that the
*         HASH will be ready to compute the message digest of a new message.
*         There is no need to call HASH_Reset() function.
* 
* @param  hash the struct of hash peripheral           
* @param  HASH_InitStruct pointer to a HASH_InitTypeDef structure that contains
*         the configuration information for the HASH peripheral.
* @note   The field HASH_HMACKeyType in HASH_InitTypeDef must be filled only 
*          if the algorithm mode is HMAC. 
*/
void hash_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct);

/**
* @brief  Initializes the HASH segment status according to the specified parameters
*         in the HASH_InitStruct structure. 
* 
* @param  hash the struct of hash peripheral         
* @param  HASH_InitStruct pointer to a HASH_InitTypeDef structure that contains
*         the configuration information for the HASH peripheral.
*/
void hash_seg_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct);

/**
* @brief  Initializes the HASH Segment Length Registers according to the specified parameters
*         in the HASH_SegLenInitStruct structure.
* 
* @param  hash the struct of hash peripheral
* @param  HASH_InitStruct pointer to a HASH_InitTypeDef structure that contains
*         the configuration information for the HASH peripheral.
* @param  HASH_SegLenInitStruct pointer to a HASH_SenLenInitTypeDef structure that contains
*         the configuration information for the HASH Segment Length Config Registers.
*/
void hash_seg_len_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct, HASH_SegLenInitTypeDef* HASH_SegLenInitStruct);

/**
* @brief  Initializes the HASH Segment Current Length Registers according to the specified parameters
*         in the HASH_SegLenInitStruct structure.
* 
* @param  hash the struct of hash peripheral
* @param  HASH_SegLenInitStruct pointer to a HASH_SenLenInitTypeDef structure that contains
*         the configuration information for the HASH Segment Length Config Registers.
*/
void hash_seg_cur_len_init(HASH_TypeDef* hash, HASH_SegLenInitTypeDef* HASH_SegLenInitStruct);

/**
* @brief  Init HASH HardWare.
* 
* @param  hash the struct of hash peripheral
*/
void hash_ip_init(HASH_TypeDef* hash);

/**
* @brief  Enables or disables the HASH Module
* @note   The HASH Module is disabled by hardware after Disable.
* 
* @param  hash the struct of hash peripheral
* @param  NewState new state of the selected HASH Config.
*          This parameter can be: ENABLE or DISABLE.
*/
void hash_cmd(HASH_TypeDef* hash, FunctionalState NewState);

/**
* @brief  Enables or disables the HASH DMA mode
* 
* @param  hash the struct of hash peripheral
* @param  NewState new state of the selected HASH Config.
*          This parameter can be: ENABLE or DISABLE.
*/
void hash_dma_cmd(HASH_TypeDef* hash, FunctionalState NewState);


/**
* @brief  Save the Hash peripheral Context.
* 
* @param  hash the struct of hash peripheral 
* @param  HASH_ContextSave pointer to a HASH_Context structure that contains
*         the repository for current context.
*/
void hash_save_context(HASH_TypeDef* hash, HASH_Context* HASH_ContextSave);

/**
* @brief  Restore the Hash peripheral Context.
* 
* @param  hash the struct of hash peripheral 
* @param  HASH_ContextRestore pointer to a HASH_Context structure that contains
*         the repository for saved context.
*/
void hash_restore_context(HASH_TypeDef* hash, HASH_Context* HASH_ContextRestore);

/**
* @brief  HASH Module Suspend Set.
* 
* @param  hash the struct of hash peripheral
* @param  NewState ENABLE or DISABLE
*/
void hash_suspend(HASH_TypeDef* hash, FunctionalState NewState);

/**
* @brief  HASH Module Resume Set.
* 
* @param  hash the struct of hash peripheral
* @param  NewState ENABLE or DISABLE
*/
void hash_resume(HASH_TypeDef* hash, FunctionalState NewState);


/**
* @brief  Return the bits which stand for HASH Module support kinds what of Adlgo.
* 
* @param  hash the struct of hash peripheral
* 
* @return Return the bits which stand for a kind of Adlgo HASH Module supported.
*/
uint32_t hash_support_algo(HASH_TypeDef* hash);

/**
* @brief  Checks whether the specified HASH flag is set or not.
* 
* @param  hash the struct of hash peripheral
* 
* @return the value of sys_sta register
*/
uint32_t hash_sys_status(HASH_TypeDef* hash);

/**
* @brief  Return HASH BLK_CNT Register Value.
* 
* @param  hash the struct of hash peripheral
* 
* @return HASH BLK_CNT Register Value.
*/
uint32_t hash_seg_blk_cnt(HASH_TypeDef* hash);


/**
* @brief  Return Segment Length Parameter data in Registers.
* 
* @param  hash the struct of hash peripheral
* @param  Seg_Len Select which length to get.
*     @arg 0:  current plain text lengthh for Hash calculation
*     @arg 1:  Total plain text length of 0 32bits
*     @arg 2:  Total plain text length of 1 32bits
*     @arg 3:  Total plain text length of 2 32bits
*     @arg 4:  Total plain text length of 3 32bits
* 
* @return The Length of ALL or Current Segment
*/
uint32_t hash_seg_length(HASH_TypeDef* hash, uint8_t Seg_Len);


/**
* @brief  Writes data in the Data Input FIFO
* 
* @param  hash the struct of hash peripheral
* @param  Data new data write into FIFO.
*/
void hash_data_in(HASH_TypeDef* hash, uint32_t Data);

/**
* @brief  Read data from Data FIFO
* 
* @param  hash the struct of hash peripheral
* 
* @return Data from FIFO.
*/
uint32_t hash_data_out(HASH_TypeDef* hash);


/**
* @brief  Enables or disables the specified HASH interrupts.
* 
* @param  hash the struct of hash peripheral
* @param  HASH_IT specifies the HASH interrupt source to be enabled or disabled.
*          This parameter can be any combination of the following values:
*            @arg HASH_RF_INT_ENB_HSHIE: HASH Process All Done Interrupt.
*            @arg HASH_RF_INT_ENB_FIFOREQIE: HASH Write FIFO Request Interrupt.
*            @arg HASH_RF_INT_ENB_OVRFLWIE: HASH FIFO Overflow Interrupt.
*            @arg HASH_RF_INT_ENB_UNDFLWIE: HASH FIFO Underflow Interrupt.
*            @arg HASH_RF_INT_ENB_TOUTIE: HASH Bus TimeOut Interrupt.
*            @arg HASH_RF_INT_ENB_DLENIE: HASH Segment Length Config Err Interrupt.
*            @arg HASH_RF_INT_ENB_SEGIE: HASH Process Current Segment Done Interrupt.
*            @arg HASH_RF_INT_ENB_OPADIE: HASH hmac opad key input request Interrupt.
* @param  NewState new state of the specified HASH interrupt.
*           This parameter can be: ENABLE or DISABLE.
*/
void hash_it_config(HASH_TypeDef* hash,uint8_t HASH_IT, FunctionalState NewState);

/**
* @brief  Checks whether the specified HASH interrupt has occurred or not.
* 
* @param  hash the struct of hash peripheral
* @param  HASH_IT specifies the HASH interrupt source to check.
*          This parameter can be one of the following values:
*            @arg HASH_RF_INT_STA_HSHINT: HASH Process All Done Interrupt.
*            @arg HASH_RF_INT_STA_FIFOREQINT: HASH Write FIFO Request Interrupt.
*            @arg HASH_RF_INT_STA_OVRFLWINT: HASH FIFO Overflow Interrupt.
*            @arg HASH_RF_INT_STA_UNDFLWINT: HASH FIFO Underflow Interrupt.
*            @arg HASH_RF_INT_STA_TOUTINT: HASH Bus TimeOut Interrupt.
*            @arg HASH_RF_INT_STA_DLENINT: HASH Segment Length Config Err Interrupt.
*            @arg HASH_RF_INT_STA_SEGINT: HASH Process Current Segment Done Interrupt.
*            @arg HASH_RF_INT_STA_OPADINT: HASH hmac opad key input request Interrupt.
* 
* @retval SET The specified interrupt has occurred
* @retval RESET The specified interrupt has not occurred
*/
FlagStatus hash_get_it_status(HASH_TypeDef* hash, uint8_t HASH_IT);

/**
* @brief  Checks whether the specified HASH masked interrupt has occurred or not.
* 
* @param  hash the struct of hash peripheral
* @param  HASH_IT specifies the HASH interrupt source to check.
*          This parameter can be one of the following values:
*            @arg HASH_RF_STA_MSK_HSHINTMSK: HASH Process All Done Interrupt.
*            @arg HASH_RF_STA_MSK_FIFOREQINTMSK: HASH Write FIFO Request Interrupt.
*            @arg HASH_RF_STA_MSK_OVRFLWINTMSK: HASH FIFO Overflow Interrupt.
*            @arg HASH_RF_STA_MSK_UNDFLWINTMSK: HASH FIFO Underflow Interrupt.
*            @arg HASH_RF_STA_MSK_TOUTINTMSK: HASH Bus TimeOut Interrupt.
*            @arg HASH_RF_STA_MSK_DLENINTMSK: HASH Segment Length Config Err Interrupt.
*            @arg HASH_RF_STA_MSK_SEGINTMSK: HASH Process Current Segment Done Interrupt.
*            @arg HASH_RF_STA_MSK_OPADINTMSK: HASH hmac opad key input request Interrupt.
* 
* @retval SET The masked interrupt has occurred
* @retval RESET The masked interrupt has not occurred
*/
FlagStatus hash_get_mask_it_status(HASH_TypeDef* hash, uint8_t HASH_IT);

/**
* @brief  Clears the HASH interrupt pending bit(s).
* 
* @param  hash the struct of hash peripheral
* @param  HASH_IT specifies the HASH interrupt pending bit(s) to clear.
*          This parameter can be any combination of the following values:
*            @arg HASH_RF_INT_CLR_HSHINTC: HASH Process All Done Interrupt.
*            @arg HASH_RF_INT_CLR_OVRFLWINTC: HASH FIFO Overflow Interrupt.
*            @arg HASH_RF_INT_CLR_UNDFLWINTC: HASH FIFO Underflow Interrupt.
*            @arg HASH_RF_INT_CLR_TOUTINTC: HASH Bus TimeOut Interrupt.
*            @arg HASH_RF_INT_CLR_DLENINTC: HASH Segment Length Config Err Interrupt.
*            @arg HASH_RF_INT_CLR_SEGINTC: HASH Process Current Segment Done Interrupt.
*            @arg HASH_RF_INT_CLR_OPADINTC: HASH hmac opad key input request Interrupt.
*/
void hash_clear_it_pending_bit(HASH_TypeDef* hash, uint8_t HASH_IT);


/**
* @brief  Read result from H register
* 
* @param  hash the struct of hash peripheral
* @param  ouput point to the digest result buffer
* @param  len the total number of digest
*/
void hash_get_result(HASH_TypeDef* hash, uint32_t* ouput, uint32_t len);

/**
* @brief  Read reverse result from H register
* 
* @param  hash the struct of hash peripheral
* @param  ouput point to the digest reverse result buffer
* @param  len the total number of digest
*/
void hash_get_result_rev(HASH_TypeDef* hash, uint32_t* ouput, uint32_t len);


/**
* @brief  Get Hash RTL version
* 
* @param  hash the struct of hash peripheral
* 
* @return the version of the hash
*/
uint32_t hash_get_version(HASH_TypeDef* hash);


#ifdef __cplusplus
}
#endif
#endif 
/* _t0_HASH_H */
