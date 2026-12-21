
#ifndef _T0_CRYP_H_
#define _T0_CRYP_H_

/*!
 * \file     t0_cryp.h
 * \brief    This file contains all the functions prototypes for the CRYP firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

#include "t0_pa2m_udma.h"

#define    CRYP_RF_SR_IFLEVEL_OFS    11U        /*!< CRYP RF SR: IFLEVEL Bit Offset */
#define    CRYP_RF_SR_OFLEVEL_OFS    15U        /*!< CRYP RF SR: OFLEVEL Bit Offset */

/**
  * @brief  CRYP Appending Data Method Structure definition
  */

typedef enum
{
    CRYP_APPENDIND_DATA_POLLING_MODE             = 0x00U,  /*!< Appending data using polling mode */
    CRYP_APPENDIND_DATA_INT_QUERY                = 0x01U,  /*!< Appending data using interrupt query mode */
    CRYP_APPENDIND_DATA_DMA                      = 0x02U,  /*!< Appending data using the DMA mode */
    CRYP_APPENDIND_DATA_DMA_UNBLOCK              = 0x03U   /*!< Appending data using the DMA un-block mode */
} CRYP_AppendingModeTypeDef;

/**
  * @brief  CRYP Appending Data Method Structure definition
  */

typedef enum
{
    CRYP_NO_PADDING_MODE                         = 0x00U,  /*!< No padding mode, plaintext & ciphertest length multiple of block size, decrypt algorithm must select this mode */
    CRYP_PKCS7_PADDING_MODE                      = 0x01U,  /*!< PKCS7 padding mode: padding data all are padding length for block size is less than 32, and must be encrypt algorithm */
    CRYP_PKCS5_PADDING_MODE                      = 0x02U,  /*!< PKCS5 padding mode: padding data all are padding length for block size is 8, and must be encrypt algorithm */
    CRYP_ZEROS_PADDING_MODE                      = 0x03U,  /*!< Zeros padding mode: padding data all are zero, and must be encrypt algorithm */
    CRYP_ISO_10126_PADDING_MODE                  = 0x04U,  /*!< ISO 10126 padding mode: last data is padding length, others is random, and must be encrypt algorithm */
    CRYP_ANSIX923_PADDING_MODE                   = 0x05U   /*!< ANSI X9.23 padding mode: last data is padding length, others is zero, and must be encrypt algorithm */
} CRYP_PaddingModeTypeDef;

/** 
  * @brief   CRYP Init structure definition
  */
typedef struct
{ 
    ControlStatus   CRYP_AlgoDir;    /*!< encryp or decryp */
    uint32_t        CRYP_AlgoMode;   /*!< mode select ECB CBC CTR GCM and so on */
    uint32_t        CRYP_DataType;   /*!< selection the little/bit data mode write to infifo */
    uint32_t        CRYP_KeySize;    /*!< key initial length config */
    uint32_t        CRYP_Gcm_Ccmph;  /*!< gcm or ccm_phase configure */
    uint32_t        CRYP_Algo;       /*!< Algo selection */
    uint32_t        CRYP_OdatType;   /*!< setting of big/little end of the date read from outfifo */
  
    uint32_t        CRYP_Din_Cnt;    /*!< the data word count remained which need to be encry or decry */
  
    uint32_t        CRYP_Dout_Cnt;   /*!< the data word count remained which need to be read out from ofifo */
  
    uint8_t         CRYP_Rlen;       /*!< config the number of valid bytes in the last block */
  
    uint32_t        CRYP_To_Th;      /*!< Infifo or outfifo bus time out threshold set */
    uint32_t        CRYP_Ofifo_aempty_th;  /*!< Outfifo almost empty threshold */
    uint32_t        CRYP_Infifo_afull_th;  /*!< Infifo almost full threshold */
} CRYP_InitTypeDef;

/** 
  * @brief   CRYP Key(s) structure definition
  */
typedef struct
{ 
    uint32_t CRYP_Key[8];  /*!< Key0 ~ Key7 */
} CRYP_KeyInitTypeDef;

/** 
  * @brief   CRYP Initialization Vectors (IV) structure definition
  */
typedef struct
{ 
    uint32_t CRYP_IV0[4];  /*!< Init Vector 0 Word0~Word3 */
    uint32_t CRYP_IV1[4];  /*!< Init Vector 1 Word0~Word3 */
} CRYP_IVInitTypeDef;

typedef struct {
    uint8_t key_src;       /*!< Configure or efuse key selection */
    uint8_t key_grp;       /*!< Efuse key group selection */
} CRYP_KeySelTypedef;

/** 
  * @brief   CRYP Initialization GCM Ghsah tag structure definition
  */
typedef struct
{
    uint32_t CRYP_Gcm_W0;  /*!< Init GCMCCM_CTX0 Word */
    uint32_t CRYP_Gcm_W1;  /*!< Init GCMCCM_CTX1 Word */
    uint32_t CRYP_Gcm_W2;  /*!< Init GCMCCM_CTX2 Word */
    uint32_t CRYP_Gcm_W3;  /*!< Init GCMCCM_CTX3 Word */
} CRYP_GcmInitTypeDef;

/** 
  * @brief  CRYP context swapping structure definition  
  */ 
typedef struct
{ 
    uint32_t CR_CurrentConfig;    /*!< Current Configuration Value of Control Register */
    uint32_t CRYP_IV0_0;          /*!< Current Configuration Value of Vector 0 Word0 Register */
    uint32_t CRYP_IV0_1;          /*!< Current Configuration Value of Vector 0 Word1 Register */
    uint32_t CRYP_IV0_2;          /*!< Current Configuration Value of Vector 0 Word2 Register */
    uint32_t CRYP_IV0_3;          /*!< Current Configuration Value of Vector 0 Word3 Register */
    uint32_t CRYP_IV1_0;          /*!< Current Configuration Value of Vector 1 Word0 Register */
    uint32_t CRYP_IV1_1;          /*!< Current Configuration Value of Vector 1 Word1 Register */
    uint32_t CRYP_IV1_2;          /*!< Current Configuration Value of Vector 1 Word2 Register */
    uint32_t CRYP_IV1_3;          /*!< Current Configuration Value of Vector 1 Word3 Register */ 
    uint32_t CRYP_K0;             /*!< Current Configuration Value of KEY0 Register */
    uint32_t CRYP_K1;             /*!< Current Configuration Value of KEY1 Register */
    uint32_t CRYP_K2;             /*!< Current Configuration Value of KEY2 Register */
    uint32_t CRYP_K3;             /*!< Current Configuration Value of KEY3 Register */
    uint32_t CRYP_K4;             /*!< Current Configuration Value of KEY4 Register */
    uint32_t CRYP_K5;             /*!< Current Configuration Value of KEY5 Register */
    uint32_t CRYP_K6;             /*!< Current Configuration Value of KEY6 Register */
    uint32_t CRYP_K7;             /*!< Current Configuration Value of KEY7 Register */
    uint32_t GCMCCM_CTX[4];       /*!< Current Configuration Value of GCMCCM_CTX0~3 Register */
} CRYP_Context;

/** 
  * @brief  CRYP suspend back-up contents structure definition  
  */ 
typedef struct
{
    uint32_t CRYP_K0;        /*!< Current Configuration Value of KEY0 Register */
    uint32_t CRYP_K1;        /*!< Current Configuration Value of KEY1 Register */
    uint32_t CRYP_K2;        /*!< Current Configuration Value of KEY2 Register */
    uint32_t CRYP_K3;        /*!< Current Configuration Value of KEY3 Register */
    uint32_t CRYP_K4;        /*!< Current Configuration Value of KEY4 Register */
    uint32_t CRYP_K5;        /*!< Current Configuration Value of KEY5 Register */
    uint32_t CRYP_K6;        /*!< Current Configuration Value of KEY6 Register */
    uint32_t CRYP_K7;        /*!< Current Configuration Value of KEY7 Register */
    uint32_t CRYP_IV0_0;     /*!< Current Configuration Value of Vector 0 Word0 Register */
    uint32_t CRYP_IV0_1;     /*!< Current Configuration Value of Vector 0 Word1 Register */
    uint32_t CRYP_IV0_2;     /*!< Current Configuration Value of Vector 0 Word2 Register */
    uint32_t CRYP_IV0_3;     /*!< Current Configuration Value of Vector 0 Word3 Register */
    uint32_t CRYP_IV1_0;     /*!< Current Configuration Value of Vector 1 Word0 Register */
    uint32_t CRYP_IV1_1;     /*!< Current Configuration Value of Vector 1 Word1 Register */
    uint32_t CRYP_IV1_2;     /*!< Current Configuration Value of Vector 1 Word2 Register */
    uint32_t CRYP_IV1_3;     /*!< Current Configuration Value of Vector 1 Word3 Register */
    uint32_t CRYP_DIN_CNT;   /*!< Current Configuration Value of Remaining Data Count for Input Register */
    uint32_t CRYP_DOUT_CNT;  /*!< Current Configuration Value of Remaining Data Count for Output Register */
    uint32_t GCMCCM_CTX[4];  /*!< Current Configuration Value of GCMCCM_CTX0~3 Register */
    /*!< IMSCR */
    uint32_t CRYP_IMSCR;     /*!< Current Configuration Value of Input Mask Control Register */
    /*!< RLEN */
    uint32_t CRYP_RLEN;      /*!< Current Configuration Value of Valid Bytes for Last Block Register */
    /*!< TH */
    uint32_t CRYP_TH;        /*!< Current Configuration Value of Threshold Register */
    /*!< DMAEN */
    uint32_t CRYP_DMAEN;     /*!< Current Configuration Value of DMA Enable Register */
    /*!< CR */
    uint32_t CRYP_CR;        /*!< Current Configuration Value of Control Register */
} CRYP_Restore_Contents;

/**
  * @brief  CRYP DMA init structure definition
  */
typedef struct {
    UDMA_PAM2MTypeDef            CRYP_UDMA_PAM2M;    /*!< CRYP DMA P2M Init Structure definition */
    UDMA_PA_CHxCfg_TypeDef*      CRYP_TX_DMA_CH;     /*!< CRYP TX DMA channel configure */
    UDMA_PA_CHxCfg_TypeDef*      CRYP_RX_DMA_CH;     /*!< CRYP RX DMA channel configure */
    UDMA_PA_CHx_IRQ_TypeDef*     CRYP_TX_DMA_IRQ;    /*!< CRYP TX DMA IRQ configure */
    UDMA_PA_CHx_IRQ_TypeDef*     CRYP_RX_DMA_IRQ;    /*!< CRYP RX DMA IRQ configure */ 
    uint32_t                     pa2m_rx_per_sel;    /*!< CRYP RX DMA Periphral Selection */ 
    uint32_t                     pa2m_tx_per_sel;    /*!< CRYP TX DMA Periphral Selection */                                                        
} CRYP_DMAInitTypeDef;

/**
  * @brief  CRYP handle Structure definition
  */
typedef struct {
    CRYP_TypeDef                 *reg;               /*!< Register base address */
    CRYP_KeySelTypedef           key_slt;            /*!< Key & efuse key group selection */
    CRYP_DMAInitTypeDef          *CRYP_DMAInit;      /*!< CRYP init structure definition */
    CRYP_AppendingModeTypeDef    AppendingMode;      /*!< Appending data mode enum selection */
    CRYP_PaddingModeTypeDef      PaddingMode;        /*!< Padding data mode enum selection */
                                                       
} CRYP_HandleTypeDef;

#define CRYP_RF_IP_VER_OFFSET                                             0x0 /*!< IP Version Number */
#define CRYP_RF_CR_OFFSET                                                 0x8 /*!< Control register */
#define CRYP_RF_FLUSH_OFFSET                                              0xc /*!< In fifo and out fifo flush configure */
#define CRYP_RF_DIN_CNT_OFFSET                                            0x10 /*!< Remaining data count for input */
#define CRYP_RF_DOUT_CNT_OFFSET                                           0x14 /*!< Remaining data count for output  */
#define CRYP_RF_RLEN_OFFSET                                               0x18 /*!< Configure of aditional data length mod 16  */
#define CRYP_RF_TH_OFFSET                                                 0x1c /*!< Time out threshold configure */
#define CRYP_RF_SR_OFFSET                                                 0x20 /*!< Busy status of algorithm core */
#define CRYP_RF_DIN_OFFSET                                                0x24 /*!< Data in fifo */
#define CRYP_RF_DOUT_OFFSET                                               0x28 /*!< Data after encrypt or decrypt from fifo */
#define CRYP_RF_DMAEN_OFFSET                                              0x2c /*!< In/out fifo fill dma mode configure */
#define CRYP_RF_IMSCR_OFFSET                                              0x30 /*!< Interrupt enable configure */
#define CRYP_RF_RISR_OFFSET                                               0x34 /*!< Interrupt status */
#define CRYP_RF_MISR_OFFSET                                               0x38 /*!< Interrupt status after enable mask */
#define CRYP_RF_CLR_OFFSET                                                0x3c /*!< Interrupt status clear configure */
#define CRYP_RF_K0_OFFSET                                                 0x40 /*!< Key registers */
#define CRYP_RF_K1_OFFSET                                                 0x44 /*!< Key registers */
#define CRYP_RF_K2_OFFSET                                                 0x48 /*!< Key registers */
#define CRYP_RF_K3_OFFSET                                                 0x4c /*!< Key registers */
#define CRYP_RF_K4_OFFSET                                                 0x50 /*!< Key registers */
#define CRYP_RF_K5_OFFSET                                                 0x54 /*!< Key registers */
#define CRYP_RF_K6_OFFSET                                                 0x58 /*!< Key registers */
#define CRYP_RF_K7_OFFSET                                                 0x5c /*!< Key registers */
#define CRYP_RF_IV0_0_OFFSET                                              0x60 /*!< Initial vector 0 configure */
#define CRYP_RF_IV0_1_OFFSET                                              0x64 /*!< Initial vector 0 configure */
#define CRYP_RF_IV0_2_OFFSET                                              0x68 /*!< Initial vector 0 configure */
#define CRYP_RF_IV0_3_OFFSET                                              0x6c /*!< Initial vector 0 configure */
#define CRYP_RF_IV1_0_OFFSET                                              0x70 /*!< Initial vector 1 configure */
#define CRYP_RF_IV1_1_OFFSET                                              0x74 /*!< Initial vector 1 configure */
#define CRYP_RF_IV1_2_OFFSET                                              0x78 /*!< Initial vector 1 configure */
#define CRYP_RF_IV1_3_OFFSET                                              0x7c /*!< Initial vector 1 configure */
#define CRYP_RF_GCMCCM_CTX0_OFFSET                                        0x80 /*!< Ghash initial vector of GCM/CCM mode */
#define CRYP_RF_GCMCCM_CTX1_OFFSET                                        0x84 /*!< Ghash initial vector of GCM/CCM mode */
#define CRYP_RF_GCMCCM_CTX2_OFFSET                                        0x88 /*!< Ghash initial vector of GCM/CCM mode */
#define CRYP_RF_GCMCCM_CTX3_OFFSET                                        0x8c /*!< Ghash initial vector of GCM/CCM mode */
#define CRYP_RF_EFUSE_KEY_OFFSET                                          0x90 /*!< Efuse key use control */
#define CRYP_RF_EFKEGP_OFFSET                                             0x94 /*!< Efuse key group select */
#define CRYP_RF_CRYP_START_OFFSET                                         0x98 /*!< cryp sart configure */

 /* ===== CRYP RF IP_VER Register definition ===== */
#define CRYP_RF_IP_VER_IP_VER                       BITS(0,23)                
 
 /* ===== CRYP RF CR Register definition ===== */
#define CRYP_RF_CR_ALGODIR                      BIT(0)                                      /*!< Algorithm dir encrypt or decrypt - 1'b0: encrypt  - 1'b1: decrypt */
#define CRYP_RF_CR_ALGODIR_OFS                  0U                                          /*!< CRYP RF CR: ALGODIR Bit Offset */
#define CRYP_RF_CR_ALGODIR_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF CR: ALGODIR Bit Value */  
#define CRYP_RF_CR_ALGODIR_ENCRYPT                   0x0UL                                                  /*!< ENCRYPT */
#define CRYP_RF_CR_ALGODIR_DECRYPT                   BIT(0)                                                   /*!< DECRYPT */

/**
  * @brief Check the CRYP_RF cryp_cr algodir bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid algodir bit.
  * @retval 1 This is a valid algodir bit.
  */
#define IS_CRYP_RF_CRYP_CR_ALGODIR(regval)                (\
                                          ((regval) == CRYP_RF_CR_ALGODIR_ENCRYPT             ) || \
                                          ((regval) == CRYP_RF_CR_ALGODIR_DECRYPT             )  \
                                                 )

#define CRYP_RF_CR_ALGOMODE_MASK                BITS(1,3)                                   /*!< CRYP RF CR: ALGOMODE Bit Mask */  
#define CRYP_RF_CR_ALGOMODE_OFS                 1U                                          /*!< CRYP RF CR: ALGOMODE Bit Offset */
#define CRYP_RF_CR_ALGOMODE(regval)             (BITS(1,3) & ((uint32_t)(regval) << 1))        /*!< CRYP RF CR: ALGOMODE Bit Value */  
#define CRYP_RF_CR_ALGOMODE_DKEY_PREP                CRYP_RF_CR_ALGOMODE(0)                                                    /*!< DKEY_PREP */
#define CRYP_RF_CR_ALGOMODE_ECB                      CRYP_RF_CR_ALGOMODE(1)                                                    /*!< ECB */
#define CRYP_RF_CR_ALGOMODE_CBC                      CRYP_RF_CR_ALGOMODE(2)                                                    /*!< CBC */
#define CRYP_RF_CR_ALGOMODE_CTR                      CRYP_RF_CR_ALGOMODE(3)                                                    /*!< CTR */
#define CRYP_RF_CR_ALGOMODE_GCM                      CRYP_RF_CR_ALGOMODE(4)                                                    /*!< GCM */
#define CRYP_RF_CR_ALGOMODE_RESERVE                  CRYP_RF_CR_ALGOMODE(5)                                                    /*!< RESERVE */
#define CRYP_RF_CR_ALGOMODE_CCM                      CRYP_RF_CR_ALGOMODE(6)                                                    /*!< CCM */

/**
  * @brief Check the CRYP_RF cryp_cr algomode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid algomode bits.
  * @retval 1 This is a valid algomode bits.
  */
#define IS_CRYP_RF_CRYP_CR_ALGOMODE(regval)               (\
                                         ((regval) == CRYP_RF_CR_ALGOMODE_DKEY_PREP           ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_ECB                 ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_CBC                 ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_CTR                 ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_GCM                 ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_RESERVE             ) || \
                                         ((regval) == CRYP_RF_CR_ALGOMODE_CCM                 )  \
                                                 )

#define CRYP_RF_CR_IDATYPE_MASK                 BITS(4,5)                                   /*!< CRYP RF CR: IDATYPE Bit Mask */  
#define CRYP_RF_CR_IDATYPE_OFS                  4U                                          /*!< CRYP RF CR: IDATYPE Bit Offset */
#define CRYP_RF_CR_IDATYPE(regval)              (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< CRYP RF CR: IDATYPE Bit Value */  
#define CRYP_RF_CR_IDATYPE_SWAP_NONE                 CRYP_RF_CR_IDATYPE(0)                                                    /*!< SWAP_NONE */
#define CRYP_RF_CR_IDATYPE_HALF_WORD_SWAP             CRYP_RF_CR_IDATYPE(1)                                                    /*!< HALF_WORD_SWAP */
#define CRYP_RF_CR_IDATYPE_BYTE_SWAP                 CRYP_RF_CR_IDATYPE(2)                                                    /*!< BYTE_SWAP */
#define CRYP_RF_CR_IDATYPE_BIT_SWAP                  CRYP_RF_CR_IDATYPE(3)                                                    /*!< BIT_SWAP */

/**
  * @brief Check the CRYP_RF cryp_cr idatype bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid idatype bits.
  * @retval 1 This is a valid idatype bits.
  */
#define IS_CRYP_RF_CRYP_CR_IDATYPE(regval)                (\
                                          ((regval) == CRYP_RF_CR_IDATYPE_SWAP_NONE           ) || \
                                          ((regval) == CRYP_RF_CR_IDATYPE_HALF_WORD_SWAP      ) || \
                                          ((regval) == CRYP_RF_CR_IDATYPE_BYTE_SWAP           ) || \
                                          ((regval) == CRYP_RF_CR_IDATYPE_BIT_SWAP            )  \
                                                 )

#define CRYP_RF_CR_KEYSIZE_MASK                 BITS(6,7)                                   /*!< CRYP RF CR: KEYSIZE Bit Mask */  
#define CRYP_RF_CR_KEYSIZE_OFS                  6U                                          /*!< CRYP RF CR: KEYSIZE Bit Offset */
#define CRYP_RF_CR_KEYSIZE(regval)              (BITS(6,7) & ((uint32_t)(regval) << 6))        /*!< CRYP RF CR: KEYSIZE Bit Value */  
#define CRYP_RF_CR_KEYSIZE_128BIT                    CRYP_RF_CR_KEYSIZE(0)                                                    /*!< 128BIT */
#define CRYP_RF_CR_KEYSIZE_192BIT                    CRYP_RF_CR_KEYSIZE(1)                                                    /*!< 192BIT */
#define CRYP_RF_CR_KEYSIZE_256BIT                    CRYP_RF_CR_KEYSIZE(2)                                                    /*!< 256BIT */
#define CRYP_RF_CR_KEYSIZE_RESERVE                   CRYP_RF_CR_KEYSIZE(3)                                                    /*!< RESERVE */

/**
  * @brief Check the CRYP_RF cryp_cr keysize bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid keysize bits.
  * @retval 1 This is a valid keysize bits.
  */
#define IS_CRYP_RF_CRYP_CR_KEYSIZE(regval)                (\
                                          ((regval) == CRYP_RF_CR_KEYSIZE_128BIT              ) || \
                                          ((regval) == CRYP_RF_CR_KEYSIZE_192BIT              ) || \
                                          ((regval) == CRYP_RF_CR_KEYSIZE_256BIT              ) || \
                                          ((regval) == CRYP_RF_CR_KEYSIZE_RESERVE             )  \
                                                 )

#define CRYP_RF_CR_GCM_CCMPH_MASK               BITS(10,11)                                   /*!< CRYP RF CR: GCM_CCMPH Bit Mask */  
#define CRYP_RF_CR_GCM_CCMPH_OFS                10U                                          /*!< CRYP RF CR: GCM_CCMPH Bit Offset */
#define CRYP_RF_CR_GCM_CCMPH(regval)            (BITS(10,11) & ((uint32_t)(regval) << 10))        /*!< CRYP RF CR: GCM_CCMPH Bit Value */  
#define CRYP_RF_CR_GCM_CCMPH_INIT_PH                 CRYP_RF_CR_GCM_CCMPH(0)                                                    /*!< INIT_PH */
#define CRYP_RF_CR_GCM_CCMPH_AAD_PH                  CRYP_RF_CR_GCM_CCMPH(1)                                                    /*!< AAD_PH */
#define CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH              CRYP_RF_CR_GCM_CCMPH(2)                                                    /*!< PAYLOAD_PH */
#define CRYP_RF_CR_GCM_CCMPH_FINAL_PH                CRYP_RF_CR_GCM_CCMPH(3)                                                    /*!< FINAL_PH */

/**
  * @brief Check the CRYP_RF cryp_cr gcm_ccmph bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid gcm_ccmph bits.
  * @retval 1 This is a valid gcm_ccmph bits.
  */
#define IS_CRYP_RF_CRYP_CR_GCM_CCMPH(regval)              (\
                                        ((regval) == CRYP_RF_CR_GCM_CCMPH_INIT_PH             ) || \
                                        ((regval) == CRYP_RF_CR_GCM_CCMPH_AAD_PH              ) || \
                                        ((regval) == CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH          ) || \
                                        ((regval) == CRYP_RF_CR_GCM_CCMPH_FINAL_PH            )  \
                                                 )

#define CRYP_RF_CR_ALGO_MASK                    BITS(12,13)                                   /*!< CRYP RF CR: ALGO Bit Mask */  
#define CRYP_RF_CR_ALGO_OFS                     12U                                          /*!< CRYP RF CR: ALGO Bit Offset */
#define CRYP_RF_CR_ALGO(regval)                 (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< CRYP RF CR: ALGO Bit Value */  
#define CRYP_RF_CR_ALGO_DES                          CRYP_RF_CR_ALGO(0)                                                    /*!< DES */
#define CRYP_RF_CR_ALGO_TDES                         CRYP_RF_CR_ALGO(1)                                                    /*!< TDES */
#define CRYP_RF_CR_ALGO_AES                          CRYP_RF_CR_ALGO(2)                                                    /*!< AES */
#define CRYP_RF_CR_ALGO_SM4                          CRYP_RF_CR_ALGO(3)                                                    /*!< SM4 */

/**
  * @brief Check the CRYP_RF cryp_cr algo bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid algo bits.
  * @retval 1 This is a valid algo bits.
  */
#define IS_CRYP_RF_CRYP_CR_ALGO(regval)                   (\
                                             ((regval) == CRYP_RF_CR_ALGO_DES                 ) || \
                                             ((regval) == CRYP_RF_CR_ALGO_TDES                ) || \
                                             ((regval) == CRYP_RF_CR_ALGO_AES                 ) || \
                                             ((regval) == CRYP_RF_CR_ALGO_SM4                 )  \
                                                 )

#define CRYP_RF_CR_SUSPEND                      BIT(14)                                      /*!< Suspend processing enable - 1'b0: disable: is do not suspend  - 1'b1: enable: is pause processing and keep the scene */
#define CRYP_RF_CR_SUSPEND_OFS                  14U                                          /*!< CRYP RF CR: SUSPEND Bit Offset */
#define CRYP_RF_CR_SUSPEND_VAL(regval)              (BIT(14) & ((uint32_t)(regval) << 14))        /*!< CRYP RF CR: SUSPEND Bit Value */  
#define CRYP_RF_CR_SUSPEND_DISABLE                   0x0UL                                                  /*!< DISABLE */
#define CRYP_RF_CR_SUSPEND_ENABLE                    BIT(14)                                                  /*!< ENABLE */

/**
  * @brief Check the CRYP_RF cryp_cr suspend bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid suspend bit.
  * @retval 1 This is a valid suspend bit.
  */
#define IS_CRYP_RF_CRYP_CR_SUSPEND(regval)                (\
                                          ((regval) == CRYP_RF_CR_SUSPEND_DISABLE             ) || \
                                          ((regval) == CRYP_RF_CR_SUSPEND_ENABLE              )  \
                                                 )

#define CRYP_RF_CR_ODATTYPE_MASK                BITS(15,16)                                   /*!< CRYP RF CR: ODATTYPE Bit Mask */  
#define CRYP_RF_CR_ODATTYPE_OFS                 15U                                          /*!< CRYP RF CR: ODATTYPE Bit Offset */
#define CRYP_RF_CR_ODATTYPE(regval)             (BITS(15,16) & ((uint32_t)(regval) << 15))        /*!< CRYP RF CR: ODATTYPE Bit Value */  
#define CRYP_RF_CR_ODATTYPE_SWAP_NONE                CRYP_RF_CR_ODATTYPE(0)                                                    /*!< SWAP_NONE */
#define CRYP_RF_CR_ODATTYPE_HALF_WORD_SWAP             CRYP_RF_CR_ODATTYPE(1)                                                    /*!< HALF_WORD_SWAP */
#define CRYP_RF_CR_ODATTYPE_BYTE_SWAP                CRYP_RF_CR_ODATTYPE(2)                                                    /*!< BYTE_SWAP */
#define CRYP_RF_CR_ODATTYPE_BIT_SWAP                 CRYP_RF_CR_ODATTYPE(3)                                                    /*!< BIT_SWAP */

/**
  * @brief Check the CRYP_RF cryp_cr odattype bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid odattype bits.
  * @retval 1 This is a valid odattype bits.
  */
#define IS_CRYP_RF_CRYP_CR_ODATTYPE(regval)               (\
                                         ((regval) == CRYP_RF_CR_ODATTYPE_SWAP_NONE           ) || \
                                         ((regval) == CRYP_RF_CR_ODATTYPE_HALF_WORD_SWAP      ) || \
                                         ((regval) == CRYP_RF_CR_ODATTYPE_BYTE_SWAP           ) || \
                                         ((regval) == CRYP_RF_CR_ODATTYPE_BIT_SWAP            )  \
                                                 )

 /* ===== CRYP RF FLUSH Register definition ===== */
#define CRYP_RF_FLUSH_FIFOFLUSH                    BIT(0)                                      /*!< in and out fifo clear enable: when write 1 fluash in fifo and out fifo.   Should first write 1 then write 0  to flush */
#define CRYP_RF_FLUSH_FIFOFLUSH_OFS                0U                                          /*!< CRYP RF FLUSH: FIFOFLUSH Bit Offset */
#define CRYP_RF_FLUSH_FIFOFLUSH_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF FLUSH: FIFOFLUSH Bit Value */  
 
 /* ===== CRYP RF DIN_CNT Register definition ===== */
#define CRYP_RF_DIN_CNT_REM_DIN_CNT_MASK             BITS(0,31)                                   /*!< CRYP RF DIN CNT: REM_DIN_CNT Bit Mask */  
#define CRYP_RF_DIN_CNT_REM_DIN_CNT_OFS              0U                                          /*!< CRYP RF DIN CNT: REM_DIN_CNT Bit Offset */
#define CRYP_RF_DIN_CNT_REM_DIN_CNT(regval)          (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF DIN CNT: REM_DIN_CNT Bit Value */  
 
 /* ===== CRYP RF DOUT_CNT Register definition ===== */
#define CRYP_RF_DOUT_CNT_REM_DOUT_CNT_MASK            BITS(0,31)                                   /*!< CRYP RF DOUT CNT: REM_DOUT_CNT Bit Mask */  
#define CRYP_RF_DOUT_CNT_REM_DOUT_CNT_OFS             0U                                          /*!< CRYP RF DOUT CNT: REM_DOUT_CNT Bit Offset */
#define CRYP_RF_DOUT_CNT_REM_DOUT_CNT(regval)         (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF DOUT CNT: REM_DOUT_CNT Bit Value */  
 
 /* ===== CRYP RF RLEN Register definition ===== */
#define CRYP_RF_RLEN_RLEN_MASK                    BITS(0,3)                                   /*!< CRYP RF RLEN: RLEN Bit Mask */  
#define CRYP_RF_RLEN_RLEN_OFS                     0U                                          /*!< CRYP RF RLEN: RLEN Bit Offset */
#define CRYP_RF_RLEN_RLEN(regval)                 (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< CRYP RF RLEN: RLEN Bit Value */  
 
 /* ===== CRYP RF TH Register definition ===== */
#define CRYP_RF_TH_TO_TH_MASK                   BITS(0,7)                                   /*!< CRYP RF TH: TO_TH Bit Mask */  
#define CRYP_RF_TH_TO_TH_OFS                    0U                                          /*!< CRYP RF TH: TO_TH Bit Offset */
#define CRYP_RF_TH_TO_TH(regval)                (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< CRYP RF TH: TO_TH Bit Value */  
#define CRYP_RF_TH_OUTFIFO_AEMPTY_TH_MASK       BITS(8,10)                                   /*!< CRYP RF TH: OUTFIFO_AEMPTY_TH Bit Mask */  
#define CRYP_RF_TH_OUTFIFO_AEMPTY_TH_OFS        8U                                          /*!< CRYP RF TH: OUTFIFO_AEMPTY_TH Bit Offset */
#define CRYP_RF_TH_OUTFIFO_AEMPTY_TH(regval)    (BITS(8,10) & ((uint32_t)(regval) << 8))        /*!< CRYP RF TH: OUTFIFO_AEMPTY_TH Bit Value */  
#define CRYP_RF_TH_INFIFO_AFULL_TH_MASK         BITS(12,14)                                   /*!< CRYP RF TH: INFIFO_AFULL_TH Bit Mask */  
#define CRYP_RF_TH_INFIFO_AFULL_TH_OFS          12U                                          /*!< CRYP RF TH: INFIFO_AFULL_TH Bit Offset */
#define CRYP_RF_TH_INFIFO_AFULL_TH(regval)      (BITS(12,14) & ((uint32_t)(regval) << 12))        /*!< CRYP RF TH: INFIFO_AFULL_TH Bit Value */  
 
 /* ===== CRYP RF SR Register definition ===== */
#define CRYP_RF_SR_CORE_BUSY                    BIT(0)                                      /*!< busy status of algorithm core  - 1'b0: false: algorithm core is idle.  - 1'b1: true: algorithm core is busy. */
#define CRYP_RF_SR_CORE_BUSY_FALSE                   ((uint32_t)(0) << 0)                                                    /*!< FALSE */
#define CRYP_RF_SR_CORE_BUSY_TRUE                    ((uint32_t)(1) << 0)                                                    /*!< TRUE */

/**
  * @brief Check the CRYP_RF cryp_sr core_busy bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid core_busy bit.
  * @retval 1 This is a valid core_busy bit.
  */
#define IS_CRYP_RF_CRYP_SR_CORE_BUSY(regval)              (\
                                        ((regval) == CRYP_RF_SR_CORE_BUSY_FALSE               ) || \
                                        ((regval) == CRYP_RF_SR_CORE_BUSY_TRUE                )  \
                                                 )

#define CRYP_RF_SR_DONE                         BIT(1)                                      /*!< task completion flag */
#define CRYP_RF_SR_ERR_DOUT_LONGER              BIT(2)                                      /*!< error flag of longer output data. Actual length of output data is longer than what CRYP_DOUT_CNT specifies */
#define CRYP_RF_SR_ERR_DIN_LONGER               BIT(3)                                      /*!< error flag of longer input data. Actual length of input data is longer than what CRYP_DIN_CNT specifies */
#define CRYP_RF_SR_OF_NAE                       BIT(4)                                      /*!< output FIFO not almost empty flag */
#define CRYP_RF_SR_IF_NAF                       BIT(5)                                      /*!< input FIFO not almost full flag */
#define CRYP_RF_SR_OFFU                         BIT(6)                                      /*!< output FIFO full flag */
#define CRYP_RF_SR_OFNE                         BIT(7)                                      /*!< output FIFO not empty flag */
#define CRYP_RF_SR_IFNF                         BIT(8)                                      /*!< input FIFO not full flag */
#define CRYP_RF_SR_IFEM                         BIT(9)                                      /*!< input FIFO empty flag */
#define CRYP_RF_SR_NBRDY                        BIT(10)                                      /*!< block number  is integer times of block size */
#define CRYP_RF_SR_IFLEVEL                      BITS(11,13)                
#define CRYP_RF_SR_OFLEVEL                      BITS(15,17)                
#define CRYP_RF_SR_INFSTOPWR                    BIT(18)                                      /*!< when suspend configured infio stop write flag - 1'b0: allow_write_infifo   - 1'b1: not_allow_write_infifo */
#define CRYP_RF_SR_INFSTOPWR_ALLOW_WRITE_INFIFO             ((uint32_t)(0) << 18)                                                    /*!< ALLOW_WRITE_INFIFO */
#define CRYP_RF_SR_INFSTOPWR_NOT_ALLOW_WRITE_INFIFO             ((uint32_t)(1) << 18)                                                    /*!< NOT_ALLOW_WRITE_INFIFO */

/**
  * @brief Check the CRYP_RF cryp_sr infstopwr bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid infstopwr bit.
  * @retval 1 This is a valid infstopwr bit.
  */
#define IS_CRYP_RF_CRYP_SR_INFSTOPWR(regval)              (\
                                        ((regval) == CRYP_RF_SR_INFSTOPWR_ALLOW_WRITE_INFIFO  ) || \
                                        ((regval) == CRYP_RF_SR_INFSTOPWR_NOT_ALLOW_WRITE_INFIFO)  \
                                                 )

 /* ===== CRYP RF DIN Register definition ===== */
#define CRYP_RF_DIN_DATAIN_MASK                  BITS(0,31)                                   /*!< CRYP RF DIN: DATAIN Bit Mask */  
#define CRYP_RF_DIN_DATAIN_OFS                   0U                                          /*!< CRYP RF DIN: DATAIN Bit Offset */
#define CRYP_RF_DIN_DATAIN(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF DIN: DATAIN Bit Value */  
 
 /* ===== CRYP RF DOUT Register definition ===== */
#define CRYP_RF_DOUT_DATAOUT                      BITS(0,31)                
 
 /* ===== CRYP RF DMAEN Register definition ===== */
#define CRYP_RF_DMAEN_DOEN                         BIT(0)                                      /*!< out fifo  data out dma mode enable.   - 1'b0: disable: out fifo data out dma mode disable - 1'b1: enable: out fifo data out dma mode enable */
#define CRYP_RF_DMAEN_DOEN_OFS                     0U                                          /*!< CRYP RF DMAEN: DOEN Bit Offset */
#define CRYP_RF_DMAEN_DOEN_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF DMAEN: DOEN Bit Value */  
#define CRYP_RF_DMAEN_DOEN_DISABLE                      0x0UL                                               /*!< DISABLE */
#define CRYP_RF_DMAEN_DOEN_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the CRYP_RF cryp_dmaen doen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid doen bit.
  * @retval 1 This is a valid doen bit.
  */
#define IS_CRYP_RF_CRYP_DMAEN_DOEN(regval)                   (\
                                             ((regval) == CRYP_RF_DMAEN_DOEN_DISABLE             ) || \
                                             ((regval) == CRYP_RF_DMAEN_DOEN_ENABLE              )  \
                                                 )

#define CRYP_RF_DMAEN_DIEN                         BIT(1)                                      /*!< in fifo fill data dma mode enable.   - 1'b0: disable: in infifo fill data dma mode disable - 1'b1: enable:  in infifo fill data dma mode enable */
#define CRYP_RF_DMAEN_DIEN_OFS                     1U                                          /*!< CRYP RF DMAEN: DIEN Bit Offset */
#define CRYP_RF_DMAEN_DIEN_VAL(regval)                 (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CRYP RF DMAEN: DIEN Bit Value */  
#define CRYP_RF_DMAEN_DIEN_DISABLE                      0x0UL                                               /*!< DISABLE */
#define CRYP_RF_DMAEN_DIEN_ENABLE                       BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the CRYP_RF cryp_dmaen dien bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dien bit.
  * @retval 1 This is a valid dien bit.
  */
#define IS_CRYP_RF_CRYP_DMAEN_DIEN(regval)                   (\
                                             ((regval) == CRYP_RF_DMAEN_DIEN_DISABLE             ) || \
                                             ((regval) == CRYP_RF_DMAEN_DIEN_ENABLE              )  \
                                                 )

 /* ===== CRYP RF IMSCR Register definition ===== */
#define CRYP_RF_IMSCR_OUTOIM                       BIT(0)                                      /*!< raw interrupt of icb read timeout enable control: - 1'b0: it_mask:  disable icb read timeout interrupt  - 1'b1: it_not_mask:  enable icb read timeout interrupt */
#define CRYP_RF_IMSCR_OUTOIM_OFS                   0U                                          /*!< CRYP RF IMSCR: OUTOIM Bit Offset */
#define CRYP_RF_IMSCR_OUTOIM_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IMSCR: OUTOIM Bit Value */  
#define CRYP_RF_IMSCR_OUTOIM_IT_MASK                    0x0UL                                               /*!< IT_MASK */
#define CRYP_RF_IMSCR_OUTOIM_IT_NOT_MASK                BIT(0)                                                   /*!< IT_NOT_MASK */

/**
  * @brief Check the CRYP_RF cryp_imscr outoim bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid outoim bit.
  * @retval 1 This is a valid outoim bit.
  */
#define IS_CRYP_RF_CRYP_IMSCR_OUTOIM(regval)                 (\
                                           ((regval) == CRYP_RF_IMSCR_OUTOIM_IT_MASK             ) || \
                                           ((regval) == CRYP_RF_IMSCR_OUTOIM_IT_NOT_MASK         )  \
                                                 )

#define CRYP_RF_IMSCR_INTOIM                       BIT(1)                                      /*!< raw interrupt of icb write timeout enable control: - 1'b0: it_mask: disable icb write timeout interrupt - 1'b1: it_not_mask: enable icb write timeout interrupt */
#define CRYP_RF_IMSCR_INTOIM_OFS                   1U                                          /*!< CRYP RF IMSCR: INTOIM Bit Offset */
#define CRYP_RF_IMSCR_INTOIM_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CRYP RF IMSCR: INTOIM Bit Value */  
#define CRYP_RF_IMSCR_INTOIM_IT_MASK                    0x0UL                                               /*!< IT_MASK */
#define CRYP_RF_IMSCR_INTOIM_IT_NOT_MASK                BIT(1)                                                   /*!< IT_NOT_MASK */

/**
  * @brief Check the CRYP_RF cryp_imscr intoim bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid intoim bit.
  * @retval 1 This is a valid intoim bit.
  */
#define IS_CRYP_RF_CRYP_IMSCR_INTOIM(regval)                 (\
                                           ((regval) == CRYP_RF_IMSCR_INTOIM_IT_MASK             ) || \
                                           ((regval) == CRYP_RF_IMSCR_INTOIM_IT_NOT_MASK         )  \
                                                 )

#define CRYP_RF_IMSCR_OUTIM                        BIT(2)                                      /*!< raw interrrupt of output FIFO enable control: - 1'b0: it_mask:  output fifo not almost enpty interrupt disable - 1'b1: it_not_mask: output fifo not almost enpty interrupt enable */
#define CRYP_RF_IMSCR_OUTIM_OFS                    2U                                          /*!< CRYP RF IMSCR: OUTIM Bit Offset */
#define CRYP_RF_IMSCR_OUTIM_VAL(regval)                (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CRYP RF IMSCR: OUTIM Bit Value */  
#define CRYP_RF_IMSCR_OUTIM_IT_MASK                     0x0UL                                               /*!< IT_MASK */
#define CRYP_RF_IMSCR_OUTIM_IT_NOT_MASK                 BIT(2)                                                   /*!< IT_NOT_MASK */

/**
  * @brief Check the CRYP_RF cryp_imscr outim bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid outim bit.
  * @retval 1 This is a valid outim bit.
  */
#define IS_CRYP_RF_CRYP_IMSCR_OUTIM(regval)                  (\
                                            ((regval) == CRYP_RF_IMSCR_OUTIM_IT_MASK             ) || \
                                            ((regval) == CRYP_RF_IMSCR_OUTIM_IT_NOT_MASK         )  \
                                                 )

#define CRYP_RF_IMSCR_INIM                         BIT(3)                                      /*!< raw interrrupt of input FIFO enable control: - 1'b0: it_mask:   input fifo not almost full interrupt disable - 1'b1: it_not_mask: input fifo not almost full interrupt enable */
#define CRYP_RF_IMSCR_INIM_OFS                     3U                                          /*!< CRYP RF IMSCR: INIM Bit Offset */
#define CRYP_RF_IMSCR_INIM_VAL(regval)                 (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CRYP RF IMSCR: INIM Bit Value */  
#define CRYP_RF_IMSCR_INIM_IT_MASK                      0x0UL                                               /*!< IT_MASK */
#define CRYP_RF_IMSCR_INIM_IT_NOT_MASK                  BIT(3)                                                   /*!< IT_NOT_MASK */

/**
  * @brief Check the CRYP_RF cryp_imscr inim bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid inim bit.
  * @retval 1 This is a valid inim bit.
  */
#define IS_CRYP_RF_CRYP_IMSCR_INIM(regval)                   (\
                                             ((regval) == CRYP_RF_IMSCR_INIM_IT_MASK             ) || \
                                             ((regval) == CRYP_RF_IMSCR_INIM_IT_NOT_MASK         )  \
                                                 )

#define CRYP_RF_IMSCR_KEYPRPIM                     BIT(4)                                      /*!< raw interrrupt of key prepare finish enable control: - 1'b0: it_mask:  key prepare finish interrupt disable - 1'b1: it_not_mask: key prepare finish interrupt enable */
#define CRYP_RF_IMSCR_KEYPRPIM_OFS                 4U                                          /*!< CRYP RF IMSCR: KEYPRPIM Bit Offset */
#define CRYP_RF_IMSCR_KEYPRPIM_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CRYP RF IMSCR: KEYPRPIM Bit Value */  
#define CRYP_RF_IMSCR_KEYPRPIM_IT_MASK                  0x0UL                                               /*!< IT_MASK */
#define CRYP_RF_IMSCR_KEYPRPIM_IT_NOT_MASK              BIT(4)                                                   /*!< IT_NOT_MASK */

/**
  * @brief Check the CRYP_RF cryp_imscr keyprpim bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keyprpim bit.
  * @retval 1 This is a valid keyprpim bit.
  */
#define IS_CRYP_RF_CRYP_IMSCR_KEYPRPIM(regval)               (\
                                         ((regval) == CRYP_RF_IMSCR_KEYPRPIM_IT_MASK             ) || \
                                         ((regval) == CRYP_RF_IMSCR_KEYPRPIM_IT_NOT_MASK         )  \
                                                 )

 /* ===== CRYP RF RISR Register definition ===== */
#define CRYP_RF_RISR_OUTORIS                      BIT(0)                                      /*!< raw interrupt of icb read timeout */
#define CRYP_RF_RISR_INTORIS                      BIT(1)                                      /*!< raw interrupt of icb write timeout */
#define CRYP_RF_RISR_OUTRIS                       BIT(2)                                      /*!< raw interrrupt of output FIFO. It is the same as CRYP_SR.OF_NAE */
#define CRYP_RF_RISR_INRIS                        BIT(3)                                      /*!< raw interrrupt of input FIFO. It is the same as CRYP_SR.IF_NAF */
#define CRYP_RF_RISR_KEYPRPIS                     BIT(4)                                      /*!< raw interrrupt of key prepare finish */
 
 /* ===== CRYP RF MISR Register definition ===== */
#define CRYP_RF_MISR_OUTOMIS                      BIT(0)                                      /*!< raw interrupt of outfifo icb timeout after enable */
#define CRYP_RF_MISR_INTOMIS                      BIT(1)                                      /*!< raw interrupt of infifo icb  timeout after enable */
#define CRYP_RF_MISR_OUTMIS                       BIT(2)                                      /*!< raw interrrupt of output FIFO  not almost empty after enable */
#define CRYP_RF_MISR_INMIS                        BIT(3)                                      /*!< raw interrrupt of input FIFO not almost full after enable */
#define CRYP_RF_MISR_KEYPRPMIS                    BIT(4)                                      /*!< raw interrrupt of key prepare finish after enable */
 
 /* ===== CRYP RF CLR Register definition ===== */
#define CRYP_RF_CLR_DOUT_TOUT                    BIT(0)                                      /*!< outfifo bus request time out clear write only read back always 0 */
#define CRYP_RF_CLR_DOUT_TOUT_OFS                0U                                          /*!< CRYP RF CLR: DOUT_TOUT Bit Offset */
#define CRYP_RF_CLR_DOUT_TOUT_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF CLR: DOUT_TOUT Bit Value */  
#define CRYP_RF_CLR_DIN_TOUT                     BIT(1)                                      /*!< Infifo bus request timeout clear write only read back always 0 */
#define CRYP_RF_CLR_DIN_TOUT_OFS                 1U                                          /*!< CRYP RF CLR: DIN_TOUT Bit Offset */
#define CRYP_RF_CLR_DIN_TOUT_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< CRYP RF CLR: DIN_TOUT Bit Value */  
#define CRYP_RF_CLR_ERR_DOUT                     BIT(2)                                      /*!< error flag of actual longer output data status clear write only read back always 0 */
#define CRYP_RF_CLR_ERR_DOUT_OFS                 2U                                          /*!< CRYP RF CLR: ERR_DOUT Bit Offset */
#define CRYP_RF_CLR_ERR_DOUT_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< CRYP RF CLR: ERR_DOUT Bit Value */  
#define CRYP_RF_CLR_ERR_DIN                      BIT(3)                                      /*!< error flag of actual longer input data  status clear write only read back always 0 */
#define CRYP_RF_CLR_ERR_DIN_OFS                  3U                                          /*!< CRYP RF CLR: ERR_DIN Bit Offset */
#define CRYP_RF_CLR_ERR_DIN_VAL(regval)              (BIT(3) & ((uint32_t)(regval) << 3))        /*!< CRYP RF CLR: ERR_DIN Bit Value */  
#define CRYP_RF_CLR_KEYPRPIC                     BIT(4)                                      /*!< key prepare finish interrupt clear */
#define CRYP_RF_CLR_KEYPRPIC_OFS                 4U                                          /*!< CRYP RF CLR: KEYPRPIC Bit Offset */
#define CRYP_RF_CLR_KEYPRPIC_VAL(regval)             (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CRYP RF CLR: KEYPRPIC Bit Value */  
 
 /* ===== CRYP RF K0 Register definition ===== */
#define CRYP_RF_K0_K0_MASK                      BITS(0,31)                                   /*!< CRYP RF K0: K0 Bit Mask */  
#define CRYP_RF_K0_K0_OFS                       0U                                          /*!< CRYP RF K0: K0 Bit Offset */
#define CRYP_RF_K0_K0(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K0: K0 Bit Value */  
 
 /* ===== CRYP RF K1 Register definition ===== */
#define CRYP_RF_K1_K1_MASK                      BITS(0,31)                                   /*!< CRYP RF K1: K1 Bit Mask */  
#define CRYP_RF_K1_K1_OFS                       0U                                          /*!< CRYP RF K1: K1 Bit Offset */
#define CRYP_RF_K1_K1(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K1: K1 Bit Value */  
 
 /* ===== CRYP RF K2 Register definition ===== */
#define CRYP_RF_K2_K2_MASK                      BITS(0,31)                                   /*!< CRYP RF K2: K2 Bit Mask */  
#define CRYP_RF_K2_K2_OFS                       0U                                          /*!< CRYP RF K2: K2 Bit Offset */
#define CRYP_RF_K2_K2(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K2: K2 Bit Value */  
 
 /* ===== CRYP RF K3 Register definition ===== */
#define CRYP_RF_K3_K3_MASK                      BITS(0,31)                                   /*!< CRYP RF K3: K3 Bit Mask */  
#define CRYP_RF_K3_K3_OFS                       0U                                          /*!< CRYP RF K3: K3 Bit Offset */
#define CRYP_RF_K3_K3(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K3: K3 Bit Value */  
 
 /* ===== CRYP RF K4 Register definition ===== */
#define CRYP_RF_K4_K4_MASK                      BITS(0,31)                                   /*!< CRYP RF K4: K4 Bit Mask */  
#define CRYP_RF_K4_K4_OFS                       0U                                          /*!< CRYP RF K4: K4 Bit Offset */
#define CRYP_RF_K4_K4(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K4: K4 Bit Value */  
 
 /* ===== CRYP RF K5 Register definition ===== */
#define CRYP_RF_K5_K5_MASK                      BITS(0,31)                                   /*!< CRYP RF K5: K5 Bit Mask */  
#define CRYP_RF_K5_K5_OFS                       0U                                          /*!< CRYP RF K5: K5 Bit Offset */
#define CRYP_RF_K5_K5(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K5: K5 Bit Value */  
 
 /* ===== CRYP RF K6 Register definition ===== */
#define CRYP_RF_K6_K6_MASK                      BITS(0,31)                                   /*!< CRYP RF K6: K6 Bit Mask */  
#define CRYP_RF_K6_K6_OFS                       0U                                          /*!< CRYP RF K6: K6 Bit Offset */
#define CRYP_RF_K6_K6(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K6: K6 Bit Value */  
 
 /* ===== CRYP RF K7 Register definition ===== */
#define CRYP_RF_K7_K7_MASK                      BITS(0,31)                                   /*!< CRYP RF K7: K7 Bit Mask */  
#define CRYP_RF_K7_K7_OFS                       0U                                          /*!< CRYP RF K7: K7 Bit Offset */
#define CRYP_RF_K7_K7(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF K7: K7 Bit Value */  
 
 /* ===== CRYP RF IV0_0 Register definition ===== */
#define CRYP_RF_IV0_0_IV0_0_MASK                   BITS(0,31)                                   /*!< CRYP RF IV0 0: IV0_0 Bit Mask */  
#define CRYP_RF_IV0_0_IV0_0_OFS                    0U                                          /*!< CRYP RF IV0 0: IV0_0 Bit Offset */
#define CRYP_RF_IV0_0_IV0_0(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV0 0: IV0_0 Bit Value */  
 
 /* ===== CRYP RF IV0_1 Register definition ===== */
#define CRYP_RF_IV0_1_IV0_1_MASK                   BITS(0,31)                                   /*!< CRYP RF IV0 1: IV0_1 Bit Mask */  
#define CRYP_RF_IV0_1_IV0_1_OFS                    0U                                          /*!< CRYP RF IV0 1: IV0_1 Bit Offset */
#define CRYP_RF_IV0_1_IV0_1(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV0 1: IV0_1 Bit Value */  
 
 /* ===== CRYP RF IV0_2 Register definition ===== */
#define CRYP_RF_IV0_2_IV0_2_MASK                   BITS(0,31)                                   /*!< CRYP RF IV0 2: IV0_2 Bit Mask */  
#define CRYP_RF_IV0_2_IV0_2_OFS                    0U                                          /*!< CRYP RF IV0 2: IV0_2 Bit Offset */
#define CRYP_RF_IV0_2_IV0_2(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV0 2: IV0_2 Bit Value */  
 
 /* ===== CRYP RF IV0_3 Register definition ===== */
#define CRYP_RF_IV0_3_IV0_3_MASK                   BITS(0,31)                                   /*!< CRYP RF IV0 3: IV0_3 Bit Mask */  
#define CRYP_RF_IV0_3_IV0_3_OFS                    0U                                          /*!< CRYP RF IV0 3: IV0_3 Bit Offset */
#define CRYP_RF_IV0_3_IV0_3(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV0 3: IV0_3 Bit Value */  
 
 /* ===== CRYP RF IV1_0 Register definition ===== */
#define CRYP_RF_IV1_0_IV1_0_MASK                   BITS(0,31)                                   /*!< CRYP RF IV1 0: IV1_0 Bit Mask */  
#define CRYP_RF_IV1_0_IV1_0_OFS                    0U                                          /*!< CRYP RF IV1 0: IV1_0 Bit Offset */
#define CRYP_RF_IV1_0_IV1_0(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV1 0: IV1_0 Bit Value */  
 
 /* ===== CRYP RF IV1_1 Register definition ===== */
#define CRYP_RF_IV1_1_IV1_1_MASK                   BITS(0,31)                                   /*!< CRYP RF IV1 1: IV1_1 Bit Mask */  
#define CRYP_RF_IV1_1_IV1_1_OFS                    0U                                          /*!< CRYP RF IV1 1: IV1_1 Bit Offset */
#define CRYP_RF_IV1_1_IV1_1(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV1 1: IV1_1 Bit Value */  
 
 /* ===== CRYP RF IV1_2 Register definition ===== */
#define CRYP_RF_IV1_2_IV1_2_MASK                   BITS(0,31)                                   /*!< CRYP RF IV1 2: IV1_2 Bit Mask */  
#define CRYP_RF_IV1_2_IV1_2_OFS                    0U                                          /*!< CRYP RF IV1 2: IV1_2 Bit Offset */
#define CRYP_RF_IV1_2_IV1_2(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV1 2: IV1_2 Bit Value */  
 
 /* ===== CRYP RF IV1_3 Register definition ===== */
#define CRYP_RF_IV1_3_IV1_3_MASK                   BITS(0,31)                                   /*!< CRYP RF IV1 3: IV1_3 Bit Mask */  
#define CRYP_RF_IV1_3_IV1_3_OFS                    0U                                          /*!< CRYP RF IV1 3: IV1_3 Bit Offset */
#define CRYP_RF_IV1_3_IV1_3(regval)                (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF IV1 3: IV1_3 Bit Value */  
 
 /* ===== CRYP RF GCMCCM_CTX0 Register definition ===== */
#define CRYP_RF_GCMCCM_CTX0_CTX0_MASK                    BITS(0,31)                                   /*!< CRYP RF GCMCCM CTX0: CTX0 Bit Mask */  
#define CRYP_RF_GCMCCM_CTX0_CTX0_OFS                     0U                                          /*!< CRYP RF GCMCCM CTX0: CTX0 Bit Offset */
#define CRYP_RF_GCMCCM_CTX0_CTX0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF GCMCCM CTX0: CTX0 Bit Value */  
 
 /* ===== CRYP RF GCMCCM_CTX1 Register definition ===== */
#define CRYP_RF_GCMCCM_CTX1_CTX1_MASK                    BITS(0,31)                                   /*!< CRYP RF GCMCCM CTX1: CTX1 Bit Mask */  
#define CRYP_RF_GCMCCM_CTX1_CTX1_OFS                     0U                                          /*!< CRYP RF GCMCCM CTX1: CTX1 Bit Offset */
#define CRYP_RF_GCMCCM_CTX1_CTX1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF GCMCCM CTX1: CTX1 Bit Value */  
 
 /* ===== CRYP RF GCMCCM_CTX2 Register definition ===== */
#define CRYP_RF_GCMCCM_CTX2_CTX2_MASK                    BITS(0,31)                                   /*!< CRYP RF GCMCCM CTX2: CTX2 Bit Mask */  
#define CRYP_RF_GCMCCM_CTX2_CTX2_OFS                     0U                                          /*!< CRYP RF GCMCCM CTX2: CTX2 Bit Offset */
#define CRYP_RF_GCMCCM_CTX2_CTX2(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF GCMCCM CTX2: CTX2 Bit Value */  
 
 /* ===== CRYP RF GCMCCM_CTX3 Register definition ===== */
#define CRYP_RF_GCMCCM_CTX3_CTX3_MASK                    BITS(0,31)                                   /*!< CRYP RF GCMCCM CTX3: CTX3 Bit Mask */  
#define CRYP_RF_GCMCCM_CTX3_CTX3_OFS                     0U                                          /*!< CRYP RF GCMCCM CTX3: CTX3 Bit Offset */
#define CRYP_RF_GCMCCM_CTX3_CTX3(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< CRYP RF GCMCCM CTX3: CTX3 Bit Value */  
 
 /* ===== CRYP RF EFUSE_KEY Register definition ===== */
#define CRYP_RF_EFUSE_KEY_KEY_SEL                      BIT(0)                                      /*!< Key select. must configure gp_sel first, then configure key_sel - 1'b0: use_cfg_key: use configure key by software  - 1'b1: use_fuse_key: use efuse key */
#define CRYP_RF_EFUSE_KEY_KEY_SEL_OFS                  0U                                          /*!< CRYP RF EFUSE KEY: KEY_SEL Bit Offset */
#define CRYP_RF_EFUSE_KEY_KEY_SEL_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF EFUSE KEY: KEY_SEL Bit Value */  
#define CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY               0x0UL                                           /*!< USE_CFG_KEY */
#define CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY              BIT(0)                                                   /*!< USE_FUSE_KEY */

/**
  * @brief Check the CRYP_RF cryp_efuse key_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid key_sel bit.
  * @retval 1 This is a valid key_sel bit.
  */
#define IS_CRYP_RF_CRYP_EFUSE_KEY_SEL(regval)                (\
                                          ((regval) == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY         ) || \
                                          ((regval) == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY        )  \
                                                 )

 /* ===== CRYP RF EFKEGP Register definition ===== */
#define CRYP_RF_EFKEGP_GP_SEL_MASK                  BITS(4,6)                                   /*!< CRYP RF EFKEGP: GP_SEL Bit Mask */  
#define CRYP_RF_EFKEGP_GP_SEL_OFS                   4U                                          /*!< CRYP RF EFKEGP: GP_SEL Bit Offset */
#define CRYP_RF_EFKEGP_GP_SEL(regval)               (BITS(4,6) & ((uint32_t)(regval) << 4))        /*!< CRYP RF EFKEGP: GP_SEL Bit Value */  
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP0                    CRYP_RF_EFKEGP_GP_SEL(0)                                                /*!< SEL_GP0 */
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP1                    CRYP_RF_EFKEGP_GP_SEL(1)                                                /*!< SEL_GP1 */
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP2                    CRYP_RF_EFKEGP_GP_SEL(2)                                                /*!< SEL_GP2 */
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP3                    CRYP_RF_EFKEGP_GP_SEL(3)                                                /*!< SEL_GP3 */
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP4                    CRYP_RF_EFKEGP_GP_SEL(4)                                                /*!< SEL_GP4 */
#define CRYP_RF_EFKEGP_GP_SEL_SEL_GP5                    CRYP_RF_EFKEGP_GP_SEL(5)                                                /*!< SEL_GP5 */

/**
  * @brief Check the CRYP_RF cryp_gps gp_sel bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid gp_sel bits.
  * @retval 1 This is a valid gp_sel bits.
  */
#define IS_CRYP_RF_CRYP_GPS_GP_SEL(regval)                 (\
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP0             ) || \
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP1             ) || \
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP2             ) || \
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP3             ) || \
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP4             ) || \
                                           ((regval) == CRYP_RF_EFKEGP_GP_SEL_SEL_GP5             )  \
                                                 )

 /* ===== CRYP RF CRYP_START Register definition ===== */
#define CRYP_RF_CRYP_START_MODRST                       BIT(0)                                      /*!< mode control module soft reset  - 1'b0: release-reset:release initial reset - 1'b1: reset: initial reset  */
#define CRYP_RF_CRYP_START_MODRST_OFS                   0U                                          /*!< CRYP RF CRYP START: MODRST Bit Offset */
#define CRYP_RF_CRYP_START_MODRST_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< CRYP RF CRYP START: MODRST Bit Value */  
#define CRYP_RF_CRYP_START_MODRST_RELEASE_RESET              0x0UL                                          /*!< RELEASE_RESET */
#define CRYP_RF_CRYP_START_MODRST_RESET                      BIT(0)                                                   /*!< RESET */

/**
  * @brief Check the CRYP_RF cryp_str modrst bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid modrst bit.
  * @retval 1 This is a valid modrst bit.
  */
#define IS_CRYP_RF_CRYP_STR_MODRST(regval)                 (\
                                           ((regval) == CRYP_RF_CRYP_START_MODRST_RELEASE_RESET       ) || \
                                           ((regval) == CRYP_RF_CRYP_START_MODRST_RESET               )  \
                                                 )

#define CRYP_RF_CRYP_START_CRYPEN                       BIT(4)                                      /*!< encrypt and decrypt enable - 1'b0: disable: disable encrypt or decryopt  - 1'b1: enable: enable encrypt or decryopt */
#define CRYP_RF_CRYP_START_CRYPEN_OFS                   4U                                          /*!< CRYP RF CRYP START: CRYPEN Bit Offset */
#define CRYP_RF_CRYP_START_CRYPEN_VAL(regval)               (BIT(4) & ((uint32_t)(regval) << 4))        /*!< CRYP RF CRYP START: CRYPEN Bit Value */  
#define CRYP_RF_CRYP_START_CRYPEN_DISABLE                    0x0UL                                          /*!< DISABLE */
#define CRYP_RF_CRYP_START_CRYPEN_ENABLE                     BIT(4)                                                   /*!< ENABLE */

/**
  * @brief Check the CRYP_RF cryp_str crypen bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid crypen bit.
  * @retval 1 This is a valid crypen bit.
  */
#define IS_CRYP_RF_CRYP_STR_CRYPEN(regval)                 (\
                                           ((regval) == CRYP_RF_CRYP_START_CRYPEN_DISABLE             ) || \
                                           ((regval) == CRYP_RF_CRYP_START_CRYPEN_ENABLE              )  \
                                                 )

/**
  * @brief  Get CRYP Key0~7 register value.
  * @param  HANDLE CRYP handle
  * @param  NUM specifies the KEY register number.
  *             This parameter can be 0~7
  * @return key value of the appointed key register
  */
#define CRYP_KEY_GET(HANDLE, NUM)     (REG32((uint32_t)((uint32_t)(HANDLE) + CRYP_RF_K0_OFFSET + (0x04*(NUM)))))

/*CRYP Configuration function *****************************************************/
/**
* @brief  Init the CRYP configuration and work mode.
* 
* @param  cryp the struct of CRYP peripheral
* 
* @param  CRYP_InitStruct pointer to a CRYP_InitTypeDef structure that contains
*         the initial configuration parameters.
*/
void cryp_init(CRYP_TypeDef* cryp, CRYP_InitTypeDef* CRYP_InitStruct);

/**
* @brief  Enables or disables the CRYP peripheral.
* 
* @param  cryp the struct of CRYP peripheral
* @param  NewState This parameter can be: ENABLE or DISABLE.
*/
void cryp_cmd(CRYP_TypeDef* cryp, ControlStatus NewState);

/**
* @brief  Enables or disables the CRYP suspend.
* 
* @param  cryp the struct of CRYP peripheral
* @param  NewState This parameter can be: ENABLE or DISABLE.
*/
void cryp_suspend(CRYP_TypeDef* cryp, FunctionalState NewState);

/**
* @brief  Enables or disables the CRYP mode soft reset.
* 
* @param  cryp the struct of CRYP peripheral
* @param  NewState This parameter can be: ENABLE or DISABLE.
*/
void cryp_md_rst(CRYP_TypeDef* cryp, FunctionalState NewState);


/**
* @brief  Configure the key size.
* 
* @param  cryp the struct of CRYP peripheral
* @param  Keysize length of the Key
*         This parameter can be one of the following values:
*            @arg CRYP_RF_CR_KEYSIZE_128BIT : Key length 128bit.
*            @arg CRYP_RF_CR_KEYSIZE_192BIT : Key length 192bit.
*            @arg CRYP_RF_CR_KEYSIZE_256BIT : Key length 256bit.
*/
void cryp_config_key_size(CRYP_TypeDef* cryp, uint32_t Keysize);

/**
* @brief  Initializes the CRYP Keys according to the specified parameters in the CRYP_KeyInitStruct.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_KeyInitStruct pointer to a CRYP_KeyInitTypeDef structure that
*                            contains the configuration information for the CRYP Keys.
*/
void cryp_key_init(CRYP_TypeDef* cryp, CRYP_KeyInitTypeDef* CRYP_KeyInitStruct);

/**
* @brief  Initializes the CRYP Initialization Vectors(IV) according to the specified parameters in the CRYP_IVInitStruct.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_IVInitStruct pointer to a CRYP_IVInitTypeDef structure that contains
*                           the configuration information for the CRYP Initialization Vectors(IV).
*/
void cryp_iv_init(CRYP_TypeDef* cryp, CRYP_IVInitTypeDef* CRYP_IVInitStruct);

/**
* @brief  Initializes the CRYP Initialization Vectors(IV) GCM mode according to the specified parameters in the CRYP_IVInitStruct.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_IVInitStruct pointer to a CRYP_IVInitTypeDef structure that contains
*                           the configuration information for the CRYP Initialization Vectors(IV) GCM or CCM.
*/
void cryp_iv_init_gcm_ccm(CRYP_TypeDef* cryp, CRYP_IVInitTypeDef* CRYP_IVInitStruct);

/**
* @brief  Select CRYP KEY Source.
* 
* @param  cryp the struct of CRYP peripheral                    
* @param  CRYP_KSEL This parameter can be: 
*     @arg CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY : Using KEYS in Configuration. 
*     @arg CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY : Using KEYS in EFUSE_KEY.
* @param  key_grp This parameter can be: 
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP0 : Select group0 of 128/192/256 key in 768bits. 
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP1 : Select group1 of 128/192/256 key in 768bits.
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP2 : Select group2 of 128/192/256 key in 768bits.
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP3 : Select group3 of 128/192 key in 768bits.
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP4 : Select group4 of 128 key in 768bits.
*     @arg CRYP_RF_EFKEGP_GP_SEL_SEL_GP5 : Select group5 of 128 key in 768bits.
*/
void cryp_key_selection(CRYP_TypeDef* cryp, uint8_t CRYP_KSEL,uint8_t key_grp);

/**
* @brief  Configures the AES-CCM and AES-GCM phases
* 
* @note   This function is used only with AES-CCM or AES-GCM Algorithms 
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_Phase specifies the CRYP AES-CCM and AES-GCM phase to be configured.
*                    This parameter can be one of the following values:
*     @arg CRYP_RF_CR_GCM_CCMPH_INIT_PH: Initialization phase
*     @arg CRYP_RF_CR_GCM_CCMPH_AAD_PH: Header phase
*     @arg CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH: Payload phase
*     @arg CRYP_RF_CR_GCM_CCMPH_FINAL_PH: Final phase 
*/
void cryp_phase_config(CRYP_TypeDef* cryp, uint32_t CRYP_Phase);

/**
* @brief  Fills each CRYP_GcmInitStruct member with its default value.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_GcmInitStruct pointer to a CRYP_GcmInitStruct structure 
*                            which will be initialized.
*/
void cryp_gcm_struct_init(CRYP_TypeDef* cryp, CRYP_GcmInitTypeDef* CRYP_GcmInitStruct);

/* CRYP Data processing function **************************************************/
/**
* @brief  Writes data in the Data Input register (DIN).
* 
* @note   After the DIN register has been read once or several times, 
*         the FIFO must be flushed (using CRYP_FIFOFlush() function). 
* 
* @param  cryp the struct of CRYP peripheral 
* @param  Data data to write in Data Input register
*/
void cryp_data_in(CRYP_TypeDef* cryp, uint32_t Data);

/**
* @brief  Returns the last data entered into the output FIFO.
* 
* @param  cryp the struct of CRYP peripheral
* 
* @return Last data entered into the output FIFO.
*/
uint32_t cryp_data_out(CRYP_TypeDef* cryp);

/**
* @brief  Return the prepared Key Value for Encrypt
* 
* @param  cryp the struct of CRYP peripheral
* @param  num number of the key
* 
* @return key value of the appointed key register
*/
uint32_t cryp_get_key(CRYP_TypeDef* cryp, uint8_t num);

/**
* @brief  Flushes the IN and OUT FIFOs (that is read and write pointers of the
*          FIFOs are reset)
* 
* @note   The FIFOs must be flushed only when BUSY flag is reset.
* 
* @param  cryp the struct of CRYP peripheral
*/
void cryp_fifo_flush(CRYP_TypeDef* cryp);


/* CRYP DMA interface function **************************************************/
/**
* @brief  Enables or disables the CRYP DMA interface.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_DMAReq specifies the CRYP DMA transfer request to be enabled or disabled.
*                     This parameter can be any combination of the following values:
*      @arg CRYP_RF_DMAEN_DOEN: DMA for outgoing(Tx) data transfer
*      @arg CRYP_RF_DMAEN_DIEN: DMA for incoming(Rx) data transfer
* @param  NewState This parameter can be: ENABLE or DISABLE.
*/
void cryp_dma_cmd(CRYP_TypeDef* cryp, uint8_t CRYP_DMReq,ControlStatus NewStatus);


/* CRYP Interrupt and flags management function *****************************************************/
/**
* @brief  Enables or disables the specified CRYP interrupts.
* 
* @param  cryp the struct of CRYP peripheral
* @param  NewState This parameter can be: ENABLE or DISABLE.
* @param  CRYP_IT specifies the CRYP interrupt source to be enabled or disabled.
*                 This parameter can be: 
*     @arg CRYP_RF_IMSCR_OUTOIM : read Ofifo timeout interrupt. 
*     @arg CRYP_RF_IMSCR_INTOIM : write Ififo timeout interrupt. 
*     @arg CRYP_RF_IMSCR_OUTIM : Ofifo not almost empty interrupt. 
*     @arg CRYP_RF_IMSCR_INIM : Ififo not almost full interrupt.  
*     @arg CRYP_RF_IMSCR_KEYPRPIM : key prepare ready interrupt. 
*/
void cryp_it_config(CRYP_TypeDef* cryp, ControlStatus NewState, uint8_t CRYP_IT);

/**
* @brief  Clear the interrupt statue bit.	
* 
* @param  cryp the struct of CRYP peripheral		
* @param  CRYP_IT This parameter can be: 
*     @arg CRYP_RF_CLR_DOUT_TOUT : read Ofifo timeout interrupt. 
*     @arg CRYP_RF_CLR_DIN_TOUT : write Ififo timeout interrupt. 
*     @arg CRYP_RF_CLR_ERR_DOUT : Ofifo not almost empty interrupt. 
*     @arg CRYP_RF_CLR_ERR_DIN : Ififo not almost full interrupt.  
*     @arg CRYP_RF_CLR_KEYPRPIC : key prepare ready interrupt.
*/
void cryp_clear_it_pending_bit(CRYP_TypeDef* cryp, uint8_t CRYP_IT);

/**
* @brief  Get the interrupt statue bit.	
* 
* @param  cryp the struct of CRYP peripheral		
* @param  CRYP_IT This parameter can be: 
*     @arg CRYP_RF_RISR_OUTORIS : read Ofifo timeout interrupt. 
*     @arg CRYP_RF_RISR_INTORIS : write Ififo timeout interrupt. 
*     @arg CRYP_RF_RISR_OUTRIS : Ofifo not almost empty interrupt. 
*     @arg CRYP_RF_RISR_INRIS : Ififo not almost full interrupt.  
*     @arg CRYP_RF_RISR_KEYPRPIS : key prepare ready interrupt. 
* 
* @retval SET The specified interrupt has occurred
* @retval RESET The specified interrupt has not occurred
*/
uint8_t cryp_get_it_status(CRYP_TypeDef* cryp, uint8_t CRYP_IT);

/**
* @brief  Get the interrupt Mask statue bit.  
* 
* @param  cryp the struct of CRYP peripheral                    
* @param  CRYP_IT This parameter can be: 
*     @arg CRYP_RF_MISR_OUTOMIS : read Ofifo timeout interrupt. 
*     @arg CRYP_RF_MISR_INTOMIS : write Ififo timeout interrupt. 
*     @arg CRYP_RF_MISR_OUTMIS : Ofifo not almost empty interrupt. 
*     @arg CRYP_RF_MISR_INMIS : Ififo not almost full interrupt. 
*     @arg CRYP_RF_MISR_KEYPRPMIS : key prepare ready interrupt. 
* 
* @retval SET The masked interrupt has occurred
* @retval RESET The masked interrupt has not occurred
*/
uint8_t cryp_get_itm_status(CRYP_TypeDef* cryp, uint8_t CRYP_IT);

/**
* @brief  Get the flag of the CRYP.	
* 
* @param  cryp the struct of CRYP peripheral		
* @param  CRYP_FLAG This parameter can be: 
*     @arg CRYP_RF_SR_CORE_BUSY  : CRYP IP is busy.
*     @arg CRYP_RF_SR_DONE  : CRYP Work Done.
*     @arg CRYP_RF_SR_ERR_DOUT_LONGER : CRYP data will be process is longer than CRYP_DIN_CNT.
*     @arg CRYP_RF_SR_ERR_DIN_LONGER : CRYP data will be process is longer than CRYP_DOUT_CNT.
*     @arg CRYP_RF_SR_OF_NAE : CRYP Ofifo not almost empty.
*     @arg CRYP_RF_SR_IF_NAF : CRYP Ififo not almost full.
*     @arg CRYP_RF_SR_OFFU  : CRYP Ofifo full.
*     @arg CRYP_RF_SR_OFNE  : CRYP Ofifo not empty.
*     @arg CRYP_RF_SR_IFNF  : CRYP Ififo not full.
*     @arg CRYP_RF_SR_IFEM  : CRYP Ififo empty.
*     @arg CRYP_RF_SR_NBRDY : block number  is integer times of block size.
*     @arg CRYP_RF_SR_INFSTOPWR : CRYP not allow write infifo.
* 
* @retval SET The specified flag is setted
* @retval RESET The specified flag is cleared
*/
FlagStatus cryp_get_flag_status(CRYP_TypeDef* cryp, uint32_t CRYP_FLAG);

/**
* @brief  Fills each CRYP_KeyInitStruct member with its default value.
* 
* @param  cryp the struct of CRYP peripheral
* @param  CRYP_KeyInitStruct pointer to a CRYP_KeyInitTypeDef structure 
*         which will be initialized.
*/
void cryp_key_struct_init(CRYP_TypeDef* cryp, CRYP_KeyInitTypeDef* CRYP_KeyInitStruct);


/* CRYP suspend/resume function *****************************************************/
/**
* @brief  CRYP resume operations.
* @note   Since teh DMA transfer is stopped in CRYP_SaveContext() function,
*         after restoring the context, you have to enable the DMA again (if the
*         DMA was previously used).
* 
* @param  cryp the struct of CRYP peripheral    
* @param  CRYP_ContentsRestore pointer to a CRYP_Restore_Contents structure that contains
*         the contents that resume needed.
*/
void cryp_resume_to_continue(CRYP_TypeDef* cryp, CRYP_Restore_Contents* CRYP_ContentsRestore);

/**
  * @brief  CRYP store contents when suspend. 
  * @note   This function shows suspending the currrent message in order to send a higher prority message, After 
  *         suspending, you have to back-up the datas that resume needed.
  *
  * @param  cryp the struct of CRYP peripheral  
  * @param  CRYP_Contents pointer to a CRYP_Restore_Contents structure that contains
  *         the contents that resume needed.
  * @param  CRYP_KeyInitStruct pointer to a CRYP_KeyInitTypeDef structure that 
  *         contains the configuration information for the CRYP Keys. 
  * 
  * @retval ERROR Operation fail
  * @retval SUCCESS  Operation success 
  */
ErrStatus cryp_suspend_save_content(CRYP_TypeDef* cryp, CRYP_Restore_Contents* CRYP_Contents, CRYP_KeyInitTypeDef* CRYP_KeyInitStruct);

/**
* @brief  Get CRYP RTL version
* 
* @param  cryp the struct of CRYP peripheral
* 
* @return the version of the CRYP
*/
uint32_t  cryp_get_version(CRYP_TypeDef* cryp);


/**
* @brief  Get the space state of the CRYP I/Ofifo.
* 
* @param  cryp the struct of CRYP peripheral			
* @param  CRYP_FLAG This parameter can be: 
*     @arg CRYP_RF_SR_IFLEVEL : Status of Ififo. 
*     @arg CRYP_RF_SR_OFLEVEL : Status of Ofifo.
* 
* @retval 0 fifo is empty
* @retval 1 fifo is filling 1 word
* @retval 7 fifo is filling 7 words
*/
uint8_t cryp_get_fifo_status(CRYP_TypeDef* cryp, uint32_t CRYP_FLAG);


#ifdef __cplusplus
}
#endif
#endif
