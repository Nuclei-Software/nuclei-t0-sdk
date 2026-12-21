
#ifndef _T0_FRTDEC_H_
#define _T0_FRTDEC_H_

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

#define FRTDEC_DECRYPTION_REGION_0            0         /*!< Select region0 */
#define FRTDEC_DECRYPTION_REGION_1            1         /*!< Select region1 */
#define FRTDEC_DECRYPTION_REGION_2            2         /*!< Select region2 */
#define FRTDEC_DECRYPTION_REGION_3            3         /*!< Select region3 */
#define FRTDEC_RF_RXCFGR_KEYCRC_OFS           8         /*!< FRTDEC RF RXCFGR: KEYCRC Bit Offset */
#define FRTDEC_RF_STARTADDR_VAL(regval)       (BITS(12,27) & ((uint32_t)(regval) << 12))    /*!< FRTDEC RF_STARTADDR: STARTADDR Bits Value */
#define FRTDEC_RF_ENDADDR_VAL(regval)         (BITS(12,27) & ((uint32_t)(regval) << 12))    /*!< FRTDEC RF_ENDADDR: ENDADDR Bits Value */

/**
  * @brief   FRTDEC Init structure definition
  */
typedef struct {
    
    uint32_t    Op_Mode;               /*!< Configure operating mode */
    uint32_t    Fm_Ver;                /*!< Configure region firmware version */
    uint32_t    Start_Addr;            /*!< Configure region start address */
    uint32_t    End_Addr;              /*!< Configure region end address */
    uint32_t    Nonce0;                /*!< Configure region nonce, bits[31:0] */
    uint32_t    Nonce1;                /*!< Configure region nonce, bits[63:32] */
    uint8_t     *Key;                  /*!< Configure key, 128bits */
    uint8_t     Region_Num;            /*!< Select region */
} FRTDEC_RegionConfigTypedef;

#define FRTDEC_RF_IP_VER_OFFSET                                             0x0 /*!< IP Version Number */
#define FRTDEC_RF_GIT_VER_OFFSET                                            0x4 /*!< Git Version Number */
#define FRTDEC_RF_CR_OFFSET                                                 0x8 /*!< FRTDEC control register */
#define FRTDEC_RF_R0CFGR_OFFSET                                             0x10 /*!< FRTDEC region 0 configuration register */
#define FRTDEC_RF_R0STARTADDR_OFFSET                                        0x14 /*!< FRTDEC region 0 start address register */
#define FRTDEC_RF_R0ENDADDR_OFFSET                                          0x18 /*!< FRTDEC region 0 end address register */
#define FRTDEC_RF_R0NONCER0_OFFSET                                          0x1c /*!< FRTDEC region 0 nonce register 0 */
#define FRTDEC_RF_R0NONCER1_OFFSET                                          0x20 /*!< FRTDEC region 0 nonce register 1 */
#define FRTDEC_RF_R0KEYR0_OFFSET                                            0x24 /*!< FRTDEC region 0 key register 0 */
#define FRTDEC_RF_R0KEYR1_OFFSET                                            0x28 /*!< FRTDEC region 0  key register 1 */
#define FRTDEC_RF_R0KEYR2_OFFSET                                            0x2c /*!< FRTDEC region 0  key register 2 */
#define FRTDEC_RF_R0KEYR3_OFFSET                                            0x30 /*!< FRTDEC region 0  key register 3 */
#define FRTDEC_RF_R1CFGR_OFFSET                                             0x40 /*!< FRTDEC region 1 configuration register */
#define FRTDEC_RF_R1STARTADDR_OFFSET                                        0x44 /*!< FRTDEC region 1 start address register */
#define FRTDEC_RF_R1ENDADDR_OFFSET                                          0x48 /*!< FRTDEC region 1 end address register */
#define FRTDEC_RF_R1NONCER0_OFFSET                                          0x4c /*!< FRTDEC region 1 nonce register 0 */
#define FRTDEC_RF_R1NONCER1_OFFSET                                          0x50 /*!< FRTDEC region 1 nonce register 1 */
#define FRTDEC_RF_R1KEYR0_OFFSET                                            0x54 /*!< FRTDEC region 1 key register 0 */
#define FRTDEC_RF_R1KEYR1_OFFSET                                            0x58 /*!< FRTDEC region 1  key register 1 */
#define FRTDEC_RF_R1KEYR2_OFFSET                                            0x5c /*!< FRTDEC region 1  key register 2 */
#define FRTDEC_RF_R1KEYR3_OFFSET                                            0x60 /*!< FRTDEC region 1  key register 3 */
#define FRTDEC_RF_R2CFGR_OFFSET                                             0x70 /*!< FRTDEC region 2 configuration register */
#define FRTDEC_RF_R2STARTADDR_OFFSET                                        0x74 /*!< FRTDEC region 2 start address register */
#define FRTDEC_RF_R2ENDADDR_OFFSET                                          0x78 /*!< FRTDEC region 2 end address register */
#define FRTDEC_RF_R2NONCER0_OFFSET                                          0x7c /*!< FRTDEC region 2 nonce register 0 */
#define FRTDEC_RF_R2NONCER1_OFFSET                                          0x80 /*!< FRTDEC region 2 nonce register 1 */
#define FRTDEC_RF_R2KEYR0_OFFSET                                            0x84 /*!< FRTDEC region 2 key register 0 */
#define FRTDEC_RF_R2KEYR1_OFFSET                                            0x88 /*!< FRTDEC region 2  key register 1 */
#define FRTDEC_RF_R2KEYR2_OFFSET                                            0x8c /*!< FRTDEC region 2  key register 2 */
#define FRTDEC_RF_R2KEYR3_OFFSET                                            0x90 /*!< FRTDEC region 2  key register 3 */
#define FRTDEC_RF_R3CFGR_OFFSET                                             0xa0 /*!< FRTDEC region 3 configuration register */
#define FRTDEC_RF_R3STARTADDR_OFFSET                                        0xa4 /*!< FRTDEC region 3 start address register */
#define FRTDEC_RF_R3ENDADDR_OFFSET                                          0xa8 /*!< FRTDEC region 3 end address register */
#define FRTDEC_RF_R3NONCER0_OFFSET                                          0xac /*!< FRTDEC region 3 nonce register 0 */
#define FRTDEC_RF_R3NONCER1_OFFSET                                          0xb0 /*!< FRTDEC region 3 nonce register 1 */
#define FRTDEC_RF_R3KEYR0_OFFSET                                            0xb4 /*!< FRTDEC region 3 key register 0 */
#define FRTDEC_RF_R3KEYR1_OFFSET                                            0xb8 /*!< FRTDEC region 3  key register 1 */
#define FRTDEC_RF_R3KEYR2_OFFSET                                            0xbc /*!< FRTDEC region 3  key register 2 */
#define FRTDEC_RF_R3KEYR3_OFFSET                                            0xc0 /*!< FRTDEC region 3  key register 3 */
#define FRTDEC_RF_ISR_OFFSET                                                0x100 /*!< FRTDEC interrupt status register */
#define FRTDEC_RF_IER_OFFSET                                                0x104 /*!< FRTDEC interrupt enable register */

 /* ===== FRTDEC RF IP_VER Register definition ===== */
#define FRTDEC_RF_IP_VER_VAL                          BITS(0,23)                
 
 /* ===== FRTDEC RF GIT_VER Register definition ===== */
#define FRTDEC_RF_GIT_VER_VAL                          BITS(0,31)                
 
 /* ===== FRTDEC RF CR Register definition ===== */
#define FRTDEC_RF_CR_ALGO_SEL                     BIT(0)                                      /*!< algorithm select,,,,,,,, - 1'b0: AES: select aes algorithm.,,,,,,,,,,,,,,,, - 1'b1: SM4: select sm4 algorithm. */
#define FRTDEC_RF_CR_ALGO_SEL_OFS                 0U                                          /*!< FRTDEC RF CR: ALGO_SEL Bit Offset */
#define FRTDEC_RF_CR_ALGO_SEL_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF CR: ALGO_SEL Bit Value */  
#define FRTDEC_RF_CR_ALGO_SEL_AES                      0x0UL                                                  /*!< AES */
#define FRTDEC_RF_CR_ALGO_SEL_SM4                      BIT(0)                                                   /*!< SM4 */

/**
  * @brief Check the FRTDEC_RF frtdec_cr algo_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid algo_sel bit.
  * @retval 1 This is a valid algo_sel bit.
  */
#define IS_FRTDEC_RF_FRTDEC_CR_ALGO_SEL(regval)               (\
                                         ((regval) == FRTDEC_RF_CR_ALGO_SEL_AES                 ) || \
                                         ((regval) == FRTDEC_RF_CR_ALGO_SEL_SM4                 )  \
                                                 )

 /* ===== FRTDEC RF R0CFGR Register definition ===== */
#define FRTDEC_RF_R0CFGR_REG_EN                       BIT(0)                                      /*!< region on-the-fly decryption enable,,,,,,,, - 1'b0: DISABLE: On-the-fly decryption is disabled for this region.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: On-the-fly decryption is enabled for this region. Data are XORed with the corresponding keystream.,,,,,,,,,,,,,,,, Note: When this bit is set region context (version, key, nonce) must be valid or garbage will be decrypted. */
#define FRTDEC_RF_R0CFGR_REG_EN_OFS                   0U                                          /*!< FRTDEC RF R0CFGR: REG_EN Bit Offset */
#define FRTDEC_RF_R0CFGR_REG_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0CFGR: REG_EN Bit Value */  
#define FRTDEC_RF_R0CFGR_REG_EN_DISABLE                    0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R0CFGR_REG_EN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r0cfgr reg_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reg_en bit.
  * @retval 1 This is a valid reg_en bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R0CFGR_REG_EN(regval)                 (\
                                           ((regval) == FRTDEC_RF_R0CFGR_REG_EN_DISABLE             ) || \
                                           ((regval) == FRTDEC_RF_R0CFGR_REG_EN_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R0CFGR_CFGLOCK                      BIT(1)                                      /*!< region config lock,,,,,,,, - 1'b0: DISABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are allowed.,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are ignored until next FRTDEC reset.,,,,,,,,,,,,,, This bit-field is set once. if this bit is set it can only be reset to “0” if FRTDEC is reset. Setting this bit forces KEYLOCK bit to “1”. */
#define FRTDEC_RF_R0CFGR_CFGLOCK_OFS                  1U                                          /*!< FRTDEC RF R0CFGR: CFGLOCK Bit Offset */
#define FRTDEC_RF_R0CFGR_CFGLOCK_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF R0CFGR: CFGLOCK Bit Value */  
#define FRTDEC_RF_R0CFGR_CFGLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R0CFGR_CFGLOCK_ENABLE                    BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r0cfgr cfglock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cfglock bit.
  * @retval 1 This is a valid cfglock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R0CFGR_CFGLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R0CFGR_CFGLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R0CFGR_CFGLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R0CFGR_KEYLOCK                      BIT(2)                                      /*!< region key lock,,,,,,,, - 1'b0: DISABLE: Writes to this region KEYRx registers are allowed.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region KEYRx registers are ignored until next FRTDEC reset. KEYCRC bitfield is locked.,,,,,,,,,,,,,,,, This bitfield is set once, i.e. if this bit is set it can only be reset to “0” if the FRTDEC is reset. */
#define FRTDEC_RF_R0CFGR_KEYLOCK_OFS                  2U                                          /*!< FRTDEC RF R0CFGR: KEYLOCK Bit Offset */
#define FRTDEC_RF_R0CFGR_KEYLOCK_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF R0CFGR: KEYLOCK Bit Value */  
#define FRTDEC_RF_R0CFGR_KEYLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R0CFGR_KEYLOCK_ENABLE                    BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r0cfgr keylock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keylock bit.
  * @retval 1 This is a valid keylock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R0CFGR_KEYLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R0CFGR_KEYLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R0CFGR_KEYLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R0CFGR_MODE_MASK                    BITS(4,5)                                   /*!< FRTDEC RF R0CFGR: MODE Bit Mask */  
#define FRTDEC_RF_R0CFGR_MODE_OFS                     4U                                          /*!< FRTDEC RF R0CFGR: MODE Bit Offset */
#define FRTDEC_RF_R0CFGR_MODE(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FRTDEC RF R0CFGR: MODE Bit Value */  
#define FRTDEC_RF_R0CFGR_MODE_INSTRUCTION_ONLY             FRTDEC_RF_R0CFGR_MODE(0)                                                /*!< INSTRUCTION_ONLY */
#define FRTDEC_RF_R0CFGR_MODE_DATA_ONLY                    FRTDEC_RF_R0CFGR_MODE(1)                                                /*!< DATA_ONLY */
#define FRTDEC_RF_R0CFGR_MODE_BOTH                         FRTDEC_RF_R0CFGR_MODE(2)                                                /*!< BOTH */

/**
  * @brief Check the FRTDEC_RF frtdec_r0cfgr mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FRTDEC_RF_FRTDEC_R0CFGR_MODE(regval)                   (\
                                             ((regval) == FRTDEC_RF_R0CFGR_MODE_INSTRUCTION_ONLY    ) || \
                                             ((regval) == FRTDEC_RF_R0CFGR_MODE_DATA_ONLY           ) || \
                                             ((regval) == FRTDEC_RF_R0CFGR_MODE_BOTH                )  \
                                                 )

#define FRTDEC_RF_R0CFGR_KEYCRC                       BITS(8,15)                
#define FRTDEC_RF_R0CFGR_VER_MASK                     BITS(16,31)                                   /*!< FRTDEC RF R0CFGR: VER Bit Mask */  
#define FRTDEC_RF_R0CFGR_VER_OFS                      16U                                          /*!< FRTDEC RF R0CFGR: VER Bit Offset */
#define FRTDEC_RF_R0CFGR_VER(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< FRTDEC RF R0CFGR: VER Bit Value */  
 
 /* ===== FRTDEC RF R0STARTADDR Register definition ===== */
#define FRTDEC_RF_R0STARTADDR_STARTADDR_MASK               BITS(0,31)                                   /*!< FRTDEC RF R0STARTADDR: STARTADDR Bit Mask */  
#define FRTDEC_RF_R0STARTADDR_STARTADDR_OFS                0U                                          /*!< FRTDEC RF R0STARTADDR: STARTADDR Bit Offset */
#define FRTDEC_RF_R0STARTADDR_STARTADDR(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0STARTADDR: STARTADDR Bit Value */  
 
 /* ===== FRTDEC RF R0ENDADDR Register definition ===== */
#define FRTDEC_RF_R0ENDADDR_ENDADDR_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R0ENDADDR: ENDADDR Bit Mask */  
#define FRTDEC_RF_R0ENDADDR_ENDADDR_OFS                  0U                                          /*!< FRTDEC RF R0ENDADDR: ENDADDR Bit Offset */
#define FRTDEC_RF_R0ENDADDR_ENDADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0ENDADDR: ENDADDR Bit Value */  
 
 /* ===== FRTDEC RF R0NONCER0 Register definition ===== */
#define FRTDEC_RF_R0NONCER0_NONCER0_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R0NONCER0: NONCER0 Bit Mask */  
#define FRTDEC_RF_R0NONCER0_NONCER0_OFS                  0U                                          /*!< FRTDEC RF R0NONCER0: NONCER0 Bit Offset */
#define FRTDEC_RF_R0NONCER0_NONCER0(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0NONCER0: NONCER0 Bit Value */  
 
 /* ===== FRTDEC RF R0NONCER1 Register definition ===== */
#define FRTDEC_RF_R0NONCER1_NONCER1_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R0NONCER1: NONCER1 Bit Mask */  
#define FRTDEC_RF_R0NONCER1_NONCER1_OFS                  0U                                          /*!< FRTDEC RF R0NONCER1: NONCER1 Bit Offset */
#define FRTDEC_RF_R0NONCER1_NONCER1(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0NONCER1: NONCER1 Bit Value */  
 
 /* ===== FRTDEC RF R0KEYR0 Register definition ===== */
#define FRTDEC_RF_R0KEYR0_KEY0_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R0KEYR0: KEY0 Bit Mask */  
#define FRTDEC_RF_R0KEYR0_KEY0_OFS                     0U                                          /*!< FRTDEC RF R0KEYR0: KEY0 Bit Offset */
#define FRTDEC_RF_R0KEYR0_KEY0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0KEYR0: KEY0 Bit Value */  
 
 /* ===== FRTDEC RF R0KEYR1 Register definition ===== */
#define FRTDEC_RF_R0KEYR1_KEY1_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R0KEYR1: KEY1 Bit Mask */  
#define FRTDEC_RF_R0KEYR1_KEY1_OFS                     0U                                          /*!< FRTDEC RF R0KEYR1: KEY1 Bit Offset */
#define FRTDEC_RF_R0KEYR1_KEY1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0KEYR1: KEY1 Bit Value */  
 
 /* ===== FRTDEC RF R0KEYR2 Register definition ===== */
#define FRTDEC_RF_R0KEYR2_KEY2_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R0KEYR2: KEY2 Bit Mask */  
#define FRTDEC_RF_R0KEYR2_KEY2_OFS                     0U                                          /*!< FRTDEC RF R0KEYR2: KEY2 Bit Offset */
#define FRTDEC_RF_R0KEYR2_KEY2(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0KEYR2: KEY2 Bit Value */  
 
 /* ===== FRTDEC RF R0KEYR3 Register definition ===== */
#define FRTDEC_RF_R0KEYR3_KEY3_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R0KEYR3: KEY3 Bit Mask */  
#define FRTDEC_RF_R0KEYR3_KEY3_OFS                     0U                                          /*!< FRTDEC RF R0KEYR3: KEY3 Bit Offset */
#define FRTDEC_RF_R0KEYR3_KEY3(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R0KEYR3: KEY3 Bit Value */  
 
 /* ===== FRTDEC RF R1CFGR Register definition ===== */
#define FRTDEC_RF_R1CFGR_REG_EN                       BIT(0)                                      /*!< region on-the-fly decryption enable,,,,,,,, - 1'b0: DISABLE: On-the-fly decryption is disabled for this region.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: On-the-fly decryption is enabled for this region. Data are XORed with the corresponding keystream.,,,,,,,,,,,,,,,, Note: When this bit is set region context (version, key, nonce) must be valid or garbage will be decrypted. */
#define FRTDEC_RF_R1CFGR_REG_EN_OFS                   0U                                          /*!< FRTDEC RF R1CFGR: REG_EN Bit Offset */
#define FRTDEC_RF_R1CFGR_REG_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1CFGR: REG_EN Bit Value */  
#define FRTDEC_RF_R1CFGR_REG_EN_DISABLE                    0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R1CFGR_REG_EN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r1cfgr reg_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reg_en bit.
  * @retval 1 This is a valid reg_en bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R1CFGR_REG_EN(regval)                 (\
                                           ((regval) == FRTDEC_RF_R1CFGR_REG_EN_DISABLE             ) || \
                                           ((regval) == FRTDEC_RF_R1CFGR_REG_EN_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R1CFGR_CFGLOCK                      BIT(1)                                      /*!< region config lock,,,,,,,, - 1'b0: DISABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are allowed.,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are ignored until next FRTDEC reset.,,,,,,,,,,,,,, This bit-field is set once. if this bit is set it can only be reset to “0” if FRTDEC is reset. Setting this bit forces KEYLOCK bit to “1”. */
#define FRTDEC_RF_R1CFGR_CFGLOCK_OFS                  1U                                          /*!< FRTDEC RF R1CFGR: CFGLOCK Bit Offset */
#define FRTDEC_RF_R1CFGR_CFGLOCK_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF R1CFGR: CFGLOCK Bit Value */  
#define FRTDEC_RF_R1CFGR_CFGLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R1CFGR_CFGLOCK_ENABLE                    BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r1cfgr cfglock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cfglock bit.
  * @retval 1 This is a valid cfglock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R1CFGR_CFGLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R1CFGR_CFGLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R1CFGR_CFGLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R1CFGR_KEYLOCK                      BIT(2)                                      /*!< region key lock,,,,,,,, - 1'b0: DISABLE: Writes to this region KEYRx registers are allowed.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region KEYRx registers are ignored until next FRTDEC reset. KEYCRC bitfield is locked.,,,,,,,,,,,,,,,, This bitfield is set once, i.e. if this bit is set it can only be reset to “0” if the FRTDEC is reset. */
#define FRTDEC_RF_R1CFGR_KEYLOCK_OFS                  2U                                          /*!< FRTDEC RF R1CFGR: KEYLOCK Bit Offset */
#define FRTDEC_RF_R1CFGR_KEYLOCK_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF R1CFGR: KEYLOCK Bit Value */  
#define FRTDEC_RF_R1CFGR_KEYLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R1CFGR_KEYLOCK_ENABLE                    BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r1cfgr keylock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keylock bit.
  * @retval 1 This is a valid keylock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R1CFGR_KEYLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R1CFGR_KEYLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R1CFGR_KEYLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R1CFGR_MODE_MASK                    BITS(4,5)                                   /*!< FRTDEC RF R1CFGR: MODE Bit Mask */  
#define FRTDEC_RF_R1CFGR_MODE_OFS                     4U                                          /*!< FRTDEC RF R1CFGR: MODE Bit Offset */
#define FRTDEC_RF_R1CFGR_MODE(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FRTDEC RF R1CFGR: MODE Bit Value */  
#define FRTDEC_RF_R1CFGR_MODE_INSTRUCTION_ONLY             FRTDEC_RF_R1CFGR_MODE(0)                                                /*!< INSTRUCTION_ONLY */
#define FRTDEC_RF_R1CFGR_MODE_DATA_ONLY                    FRTDEC_RF_R1CFGR_MODE(1)                                                /*!< DATA_ONLY */
#define FRTDEC_RF_R1CFGR_MODE_BOTH                         FRTDEC_RF_R1CFGR_MODE(2)                                                /*!< BOTH */

/**
  * @brief Check the FRTDEC_RF frtdec_r1cfgr mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FRTDEC_RF_FRTDEC_R1CFGR_MODE(regval)                   (\
                                             ((regval) == FRTDEC_RF_R1CFGR_MODE_INSTRUCTION_ONLY    ) || \
                                             ((regval) == FRTDEC_RF_R1CFGR_MODE_DATA_ONLY           ) || \
                                             ((regval) == FRTDEC_RF_R1CFGR_MODE_BOTH                )  \
                                                 )

#define FRTDEC_RF_R1CFGR_KEYCRC                       BITS(8,15)                
#define FRTDEC_RF_R1CFGR_VER_MASK                     BITS(16,31)                                   /*!< FRTDEC RF R1CFGR: VER Bit Mask */  
#define FRTDEC_RF_R1CFGR_VER_OFS                      16U                                          /*!< FRTDEC RF R1CFGR: VER Bit Offset */
#define FRTDEC_RF_R1CFGR_VER(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< FRTDEC RF R1CFGR: VER Bit Value */  
 
 /* ===== FRTDEC RF R1STARTADDR Register definition ===== */
#define FRTDEC_RF_R1STARTADDR_STARTADDR_MASK               BITS(0,31)                                   /*!< FRTDEC RF R1STARTADDR: STARTADDR Bit Mask */  
#define FRTDEC_RF_R1STARTADDR_STARTADDR_OFS                0U                                          /*!< FRTDEC RF R1STARTADDR: STARTADDR Bit Offset */
#define FRTDEC_RF_R1STARTADDR_STARTADDR(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1STARTADDR: STARTADDR Bit Value */  
 
 /* ===== FRTDEC RF R1ENDADDR Register definition ===== */
#define FRTDEC_RF_R1ENDADDR_ENDADDR_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R1ENDADDR: ENDADDR Bit Mask */  
#define FRTDEC_RF_R1ENDADDR_ENDADDR_OFS                  0U                                          /*!< FRTDEC RF R1ENDADDR: ENDADDR Bit Offset */
#define FRTDEC_RF_R1ENDADDR_ENDADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1ENDADDR: ENDADDR Bit Value */  
 
 /* ===== FRTDEC RF R1NONCER0 Register definition ===== */
#define FRTDEC_RF_R1NONCER0_NONCER0_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R1NONCER0: NONCER0 Bit Mask */  
#define FRTDEC_RF_R1NONCER0_NONCER0_OFS                  0U                                          /*!< FRTDEC RF R1NONCER0: NONCER0 Bit Offset */
#define FRTDEC_RF_R1NONCER0_NONCER0(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1NONCER0: NONCER0 Bit Value */  
 
 /* ===== FRTDEC RF R1NONCER1 Register definition ===== */
#define FRTDEC_RF_R1NONCER1_NONCER1_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R1NONCER1: NONCER1 Bit Mask */  
#define FRTDEC_RF_R1NONCER1_NONCER1_OFS                  0U                                          /*!< FRTDEC RF R1NONCER1: NONCER1 Bit Offset */
#define FRTDEC_RF_R1NONCER1_NONCER1(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1NONCER1: NONCER1 Bit Value */  
 
 /* ===== FRTDEC RF R1KEYR0 Register definition ===== */
#define FRTDEC_RF_R1KEYR0_KEY0_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R1KEYR0: KEY0 Bit Mask */  
#define FRTDEC_RF_R1KEYR0_KEY0_OFS                     0U                                          /*!< FRTDEC RF R1KEYR0: KEY0 Bit Offset */
#define FRTDEC_RF_R1KEYR0_KEY0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1KEYR0: KEY0 Bit Value */  
 
 /* ===== FRTDEC RF R1KEYR1 Register definition ===== */
#define FRTDEC_RF_R1KEYR1_KEY1_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R1KEYR1: KEY1 Bit Mask */  
#define FRTDEC_RF_R1KEYR1_KEY1_OFS                     0U                                          /*!< FRTDEC RF R1KEYR1: KEY1 Bit Offset */
#define FRTDEC_RF_R1KEYR1_KEY1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1KEYR1: KEY1 Bit Value */  
 
 /* ===== FRTDEC RF R1KEYR2 Register definition ===== */
#define FRTDEC_RF_R1KEYR2_KEY2_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R1KEYR2: KEY2 Bit Mask */  
#define FRTDEC_RF_R1KEYR2_KEY2_OFS                     0U                                          /*!< FRTDEC RF R1KEYR2: KEY2 Bit Offset */
#define FRTDEC_RF_R1KEYR2_KEY2(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1KEYR2: KEY2 Bit Value */  
 
 /* ===== FRTDEC RF R1KEYR3 Register definition ===== */
#define FRTDEC_RF_R1KEYR3_KEY3_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R1KEYR3: KEY3 Bit Mask */  
#define FRTDEC_RF_R1KEYR3_KEY3_OFS                     0U                                          /*!< FRTDEC RF R1KEYR3: KEY3 Bit Offset */
#define FRTDEC_RF_R1KEYR3_KEY3(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R1KEYR3: KEY3 Bit Value */  
 
 /* ===== FRTDEC RF R2CFGR Register definition ===== */
#define FRTDEC_RF_R2CFGR_REG_EN                       BIT(0)                                      /*!< region on-the-fly decryption enable,,,,,,,, - 1'b0: DISABLE: On-the-fly decryption is disabled for this region.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: On-the-fly decryption is enabled for this region. Data are XORed with the corresponding keystream.,,,,,,,,,,,,,,,, Note: When this bit is set region context (version, key, nonce) must be valid or garbage will be decrypted. */
#define FRTDEC_RF_R2CFGR_REG_EN_OFS                   0U                                          /*!< FRTDEC RF R2CFGR: REG_EN Bit Offset */
#define FRTDEC_RF_R2CFGR_REG_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2CFGR: REG_EN Bit Value */  
#define FRTDEC_RF_R2CFGR_REG_EN_DISABLE                    0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R2CFGR_REG_EN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r2cfgr reg_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reg_en bit.
  * @retval 1 This is a valid reg_en bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R2CFGR_REG_EN(regval)                 (\
                                           ((regval) == FRTDEC_RF_R2CFGR_REG_EN_DISABLE             ) || \
                                           ((regval) == FRTDEC_RF_R2CFGR_REG_EN_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R2CFGR_CFGLOCK                      BIT(1)                                      /*!< region config lock,,,,,,,, - 1'b0: DISABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are allowed.,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are ignored until next FRTDEC reset.,,,,,,,,,,,,,, This bit-field is set once. if this bit is set it can only be reset to “0” if FRTDEC is reset. Setting this bit forces KEYLOCK bit to “1”. */
#define FRTDEC_RF_R2CFGR_CFGLOCK_OFS                  1U                                          /*!< FRTDEC RF R2CFGR: CFGLOCK Bit Offset */
#define FRTDEC_RF_R2CFGR_CFGLOCK_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF R2CFGR: CFGLOCK Bit Value */  
#define FRTDEC_RF_R2CFGR_CFGLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R2CFGR_CFGLOCK_ENABLE                    BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r2cfgr cfglock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cfglock bit.
  * @retval 1 This is a valid cfglock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R2CFGR_CFGLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R2CFGR_CFGLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R2CFGR_CFGLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R2CFGR_KEYLOCK                      BIT(2)                                      /*!< region key lock,,,,,,,, - 1'b0: DISABLE: Writes to this region KEYRx registers are allowed.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region KEYRx registers are ignored until next FRTDEC reset. KEYCRC bitfield is locked.,,,,,,,,,,,,,,,, This bitfield is set once, i.e. if this bit is set it can only be reset to “0” if the FRTDEC is reset. */
#define FRTDEC_RF_R2CFGR_KEYLOCK_OFS                  2U                                          /*!< FRTDEC RF R2CFGR: KEYLOCK Bit Offset */
#define FRTDEC_RF_R2CFGR_KEYLOCK_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF R2CFGR: KEYLOCK Bit Value */  
#define FRTDEC_RF_R2CFGR_KEYLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R2CFGR_KEYLOCK_ENABLE                    BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r2cfgr keylock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keylock bit.
  * @retval 1 This is a valid keylock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R2CFGR_KEYLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R2CFGR_KEYLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R2CFGR_KEYLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R2CFGR_MODE_MASK                    BITS(4,5)                                   /*!< FRTDEC RF R2CFGR: MODE Bit Mask */  
#define FRTDEC_RF_R2CFGR_MODE_OFS                     4U                                          /*!< FRTDEC RF R2CFGR: MODE Bit Offset */
#define FRTDEC_RF_R2CFGR_MODE(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FRTDEC RF R2CFGR: MODE Bit Value */  
#define FRTDEC_RF_R2CFGR_MODE_INSTRUCTION_ONLY             FRTDEC_RF_R2CFGR_MODE(0)                                                /*!< INSTRUCTION_ONLY */
#define FRTDEC_RF_R2CFGR_MODE_DATA_ONLY                    FRTDEC_RF_R2CFGR_MODE(1)                                                /*!< DATA_ONLY */
#define FRTDEC_RF_R2CFGR_MODE_BOTH                         FRTDEC_RF_R2CFGR_MODE(2)                                                /*!< BOTH */

/**
  * @brief Check the FRTDEC_RF frtdec_r2cfgr mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FRTDEC_RF_FRTDEC_R2CFGR_MODE(regval)                   (\
                                             ((regval) == FRTDEC_RF_R2CFGR_MODE_INSTRUCTION_ONLY    ) || \
                                             ((regval) == FRTDEC_RF_R2CFGR_MODE_DATA_ONLY           ) || \
                                             ((regval) == FRTDEC_RF_R2CFGR_MODE_BOTH                )  \
                                                 )

#define FRTDEC_RF_R2CFGR_KEYCRC                       BITS(8,15)                
#define FRTDEC_RF_R2CFGR_VER_MASK                     BITS(16,31)                                   /*!< FRTDEC RF R2CFGR: VER Bit Mask */  
#define FRTDEC_RF_R2CFGR_VER_OFS                      16U                                          /*!< FRTDEC RF R2CFGR: VER Bit Offset */
#define FRTDEC_RF_R2CFGR_VER(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< FRTDEC RF R2CFGR: VER Bit Value */  
 
 /* ===== FRTDEC RF R2STARTADDR Register definition ===== */
#define FRTDEC_RF_R2STARTADDR_STARTADDR_MASK               BITS(0,31)                                   /*!< FRTDEC RF R2STARTADDR: STARTADDR Bit Mask */  
#define FRTDEC_RF_R2STARTADDR_STARTADDR_OFS                0U                                          /*!< FRTDEC RF R2STARTADDR: STARTADDR Bit Offset */
#define FRTDEC_RF_R2STARTADDR_STARTADDR(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2STARTADDR: STARTADDR Bit Value */  
 
 /* ===== FRTDEC RF R2ENDADDR Register definition ===== */
#define FRTDEC_RF_R2ENDADDR_ENDADDR_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R2ENDADDR: ENDADDR Bit Mask */  
#define FRTDEC_RF_R2ENDADDR_ENDADDR_OFS                  0U                                          /*!< FRTDEC RF R2ENDADDR: ENDADDR Bit Offset */
#define FRTDEC_RF_R2ENDADDR_ENDADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2ENDADDR: ENDADDR Bit Value */  
 
 /* ===== FRTDEC RF R2NONCER0 Register definition ===== */
#define FRTDEC_RF_R2NONCER0_NONCER0_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R2NONCER0: NONCER0 Bit Mask */  
#define FRTDEC_RF_R2NONCER0_NONCER0_OFS                  0U                                          /*!< FRTDEC RF R2NONCER0: NONCER0 Bit Offset */
#define FRTDEC_RF_R2NONCER0_NONCER0(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2NONCER0: NONCER0 Bit Value */  
 
 /* ===== FRTDEC RF R2NONCER1 Register definition ===== */
#define FRTDEC_RF_R2NONCER1_NONCER1_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R2NONCER1: NONCER1 Bit Mask */  
#define FRTDEC_RF_R2NONCER1_NONCER1_OFS                  0U                                          /*!< FRTDEC RF R2NONCER1: NONCER1 Bit Offset */
#define FRTDEC_RF_R2NONCER1_NONCER1(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2NONCER1: NONCER1 Bit Value */  
 
 /* ===== FRTDEC RF R2KEYR0 Register definition ===== */
#define FRTDEC_RF_R2KEYR0_KEY0_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R2KEYR0: KEY0 Bit Mask */  
#define FRTDEC_RF_R2KEYR0_KEY0_OFS                     0U                                          /*!< FRTDEC RF R2KEYR0: KEY0 Bit Offset */
#define FRTDEC_RF_R2KEYR0_KEY0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2KEYR0: KEY0 Bit Value */  
 
 /* ===== FRTDEC RF R2KEYR1 Register definition ===== */
#define FRTDEC_RF_R2KEYR1_KEY1_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R2KEYR1: KEY1 Bit Mask */  
#define FRTDEC_RF_R2KEYR1_KEY1_OFS                     0U                                          /*!< FRTDEC RF R2KEYR1: KEY1 Bit Offset */
#define FRTDEC_RF_R2KEYR1_KEY1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2KEYR1: KEY1 Bit Value */  
 
 /* ===== FRTDEC RF R2KEYR2 Register definition ===== */
#define FRTDEC_RF_R2KEYR2_KEY2_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R2KEYR2: KEY2 Bit Mask */  
#define FRTDEC_RF_R2KEYR2_KEY2_OFS                     0U                                          /*!< FRTDEC RF R2KEYR2: KEY2 Bit Offset */
#define FRTDEC_RF_R2KEYR2_KEY2(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2KEYR2: KEY2 Bit Value */  
 
 /* ===== FRTDEC RF R2KEYR3 Register definition ===== */
#define FRTDEC_RF_R2KEYR3_KEY3_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R2KEYR3: KEY3 Bit Mask */  
#define FRTDEC_RF_R2KEYR3_KEY3_OFS                     0U                                          /*!< FRTDEC RF R2KEYR3: KEY3 Bit Offset */
#define FRTDEC_RF_R2KEYR3_KEY3(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R2KEYR3: KEY3 Bit Value */  
 
 /* ===== FRTDEC RF R3CFGR Register definition ===== */
#define FRTDEC_RF_R3CFGR_REG_EN                       BIT(0)                                      /*!< region on-the-fly decryption enable,,,,,,,, - 1'b0: DISABLE: On-the-fly decryption is disabled for this region.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: On-the-fly decryption is enabled for this region. Data are XORed with the corresponding keystream.,,,,,,,,,,,,,,,, Note: When this bit is set region context (version, key, nonce) must be valid or garbage will be decrypted. */
#define FRTDEC_RF_R3CFGR_REG_EN_OFS                   0U                                          /*!< FRTDEC RF R3CFGR: REG_EN Bit Offset */
#define FRTDEC_RF_R3CFGR_REG_EN_VAL(regval)               (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3CFGR: REG_EN Bit Value */  
#define FRTDEC_RF_R3CFGR_REG_EN_DISABLE                    0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R3CFGR_REG_EN_ENABLE                     BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r3cfgr reg_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid reg_en bit.
  * @retval 1 This is a valid reg_en bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R3CFGR_REG_EN(regval)                 (\
                                           ((regval) == FRTDEC_RF_R3CFGR_REG_EN_DISABLE             ) || \
                                           ((regval) == FRTDEC_RF_R3CFGR_REG_EN_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R3CFGR_CFGLOCK                      BIT(1)                                      /*!< region config lock,,,,,,,, - 1'b0: DISABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are allowed.,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region CFGR1, STARTADDR, ENDADDR and NONCERx registers are ignored until next FRTDEC reset.,,,,,,,,,,,,,, This bit-field is set once. if this bit is set it can only be reset to “0” if FRTDEC is reset. Setting this bit forces KEYLOCK bit to “1”. */
#define FRTDEC_RF_R3CFGR_CFGLOCK_OFS                  1U                                          /*!< FRTDEC RF R3CFGR: CFGLOCK Bit Offset */
#define FRTDEC_RF_R3CFGR_CFGLOCK_VAL(regval)              (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF R3CFGR: CFGLOCK Bit Value */  
#define FRTDEC_RF_R3CFGR_CFGLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R3CFGR_CFGLOCK_ENABLE                    BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r3cfgr cfglock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cfglock bit.
  * @retval 1 This is a valid cfglock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R3CFGR_CFGLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R3CFGR_CFGLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R3CFGR_CFGLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R3CFGR_KEYLOCK                      BIT(2)                                      /*!< region key lock,,,,,,,, - 1'b0: DISABLE: Writes to this region KEYRx registers are allowed.,,,,,,,,,,,,,,,, - 1'b1: ENABLE: Writes to this region KEYRx registers are ignored until next FRTDEC reset. KEYCRC bitfield is locked.,,,,,,,,,,,,,,,, This bitfield is set once, i.e. if this bit is set it can only be reset to “0” if the FRTDEC is reset. */
#define FRTDEC_RF_R3CFGR_KEYLOCK_OFS                  2U                                          /*!< FRTDEC RF R3CFGR: KEYLOCK Bit Offset */
#define FRTDEC_RF_R3CFGR_KEYLOCK_VAL(regval)              (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF R3CFGR: KEYLOCK Bit Value */  
#define FRTDEC_RF_R3CFGR_KEYLOCK_DISABLE                   0x0UL                                              /*!< DISABLE */
#define FRTDEC_RF_R3CFGR_KEYLOCK_ENABLE                    BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_r3cfgr keylock bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keylock bit.
  * @retval 1 This is a valid keylock bit.
  */
#define IS_FRTDEC_RF_FRTDEC_R3CFGR_KEYLOCK(regval)                (\
                                          ((regval) == FRTDEC_RF_R3CFGR_KEYLOCK_DISABLE             ) || \
                                          ((regval) == FRTDEC_RF_R3CFGR_KEYLOCK_ENABLE              )  \
                                                 )

#define FRTDEC_RF_R3CFGR_MODE_MASK                    BITS(4,5)                                   /*!< FRTDEC RF R3CFGR: MODE Bit Mask */  
#define FRTDEC_RF_R3CFGR_MODE_OFS                     4U                                          /*!< FRTDEC RF R3CFGR: MODE Bit Offset */
#define FRTDEC_RF_R3CFGR_MODE(regval)                 (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< FRTDEC RF R3CFGR: MODE Bit Value */  
#define FRTDEC_RF_R3CFGR_MODE_INSTRUCTION_ONLY             FRTDEC_RF_R3CFGR_MODE(0)                                                /*!< INSTRUCTION_ONLY */
#define FRTDEC_RF_R3CFGR_MODE_DATA_ONLY                    FRTDEC_RF_R3CFGR_MODE(1)                                                /*!< DATA_ONLY */
#define FRTDEC_RF_R3CFGR_MODE_BOTH                         FRTDEC_RF_R3CFGR_MODE(2)                                                /*!< BOTH */

/**
  * @brief Check the FRTDEC_RF frtdec_r3cfgr mode bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid mode bits.
  * @retval 1 This is a valid mode bits.
  */
#define IS_FRTDEC_RF_FRTDEC_R3CFGR_MODE(regval)                   (\
                                             ((regval) == FRTDEC_RF_R3CFGR_MODE_INSTRUCTION_ONLY    ) || \
                                             ((regval) == FRTDEC_RF_R3CFGR_MODE_DATA_ONLY           ) || \
                                             ((regval) == FRTDEC_RF_R3CFGR_MODE_BOTH                )  \
                                                 )

#define FRTDEC_RF_R3CFGR_KEYCRC                       BITS(8,15)                
#define FRTDEC_RF_R3CFGR_VER_MASK                     BITS(16,31)                                   /*!< FRTDEC RF R3CFGR: VER Bit Mask */  
#define FRTDEC_RF_R3CFGR_VER_OFS                      16U                                          /*!< FRTDEC RF R3CFGR: VER Bit Offset */
#define FRTDEC_RF_R3CFGR_VER(regval)                  (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< FRTDEC RF R3CFGR: VER Bit Value */  
 
 /* ===== FRTDEC RF R3STARTADDR Register definition ===== */
#define FRTDEC_RF_R3STARTADDR_STARTADDR_MASK               BITS(0,31)                                   /*!< FRTDEC RF R3STARTADDR: STARTADDR Bit Mask */  
#define FRTDEC_RF_R3STARTADDR_STARTADDR_OFS                0U                                          /*!< FRTDEC RF R3STARTADDR: STARTADDR Bit Offset */
#define FRTDEC_RF_R3STARTADDR_STARTADDR(regval)            (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3STARTADDR: STARTADDR Bit Value */  
 
 /* ===== FRTDEC RF R3ENDADDR Register definition ===== */
#define FRTDEC_RF_R3ENDADDR_ENDADDR_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R3ENDADDR: ENDADDR Bit Mask */  
#define FRTDEC_RF_R3ENDADDR_ENDADDR_OFS                  0U                                          /*!< FRTDEC RF R3ENDADDR: ENDADDR Bit Offset */
#define FRTDEC_RF_R3ENDADDR_ENDADDR(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3ENDADDR: ENDADDR Bit Value */  
 
 /* ===== FRTDEC RF R3NONCER0 Register definition ===== */
#define FRTDEC_RF_R3NONCER0_NONCER0_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R3NONCER0: NONCER0 Bit Mask */  
#define FRTDEC_RF_R3NONCER0_NONCER0_OFS                  0U                                          /*!< FRTDEC RF R3NONCER0: NONCER0 Bit Offset */
#define FRTDEC_RF_R3NONCER0_NONCER0(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3NONCER0: NONCER0 Bit Value */  
 
 /* ===== FRTDEC RF R3NONCER1 Register definition ===== */
#define FRTDEC_RF_R3NONCER1_NONCER1_MASK                 BITS(0,31)                                   /*!< FRTDEC RF R3NONCER1: NONCER1 Bit Mask */  
#define FRTDEC_RF_R3NONCER1_NONCER1_OFS                  0U                                          /*!< FRTDEC RF R3NONCER1: NONCER1 Bit Offset */
#define FRTDEC_RF_R3NONCER1_NONCER1(regval)              (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3NONCER1: NONCER1 Bit Value */  
 
 /* ===== FRTDEC RF R3KEYR0 Register definition ===== */
#define FRTDEC_RF_R3KEYR0_KEY0_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R3KEYR0: KEY0 Bit Mask */  
#define FRTDEC_RF_R3KEYR0_KEY0_OFS                     0U                                          /*!< FRTDEC RF R3KEYR0: KEY0 Bit Offset */
#define FRTDEC_RF_R3KEYR0_KEY0(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3KEYR0: KEY0 Bit Value */  
 
 /* ===== FRTDEC RF R3KEYR1 Register definition ===== */
#define FRTDEC_RF_R3KEYR1_KEY1_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R3KEYR1: KEY1 Bit Mask */  
#define FRTDEC_RF_R3KEYR1_KEY1_OFS                     0U                                          /*!< FRTDEC RF R3KEYR1: KEY1 Bit Offset */
#define FRTDEC_RF_R3KEYR1_KEY1(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3KEYR1: KEY1 Bit Value */  
 
 /* ===== FRTDEC RF R3KEYR2 Register definition ===== */
#define FRTDEC_RF_R3KEYR2_KEY2_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R3KEYR2: KEY2 Bit Mask */  
#define FRTDEC_RF_R3KEYR2_KEY2_OFS                     0U                                          /*!< FRTDEC RF R3KEYR2: KEY2 Bit Offset */
#define FRTDEC_RF_R3KEYR2_KEY2(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3KEYR2: KEY2 Bit Value */  
 
 /* ===== FRTDEC RF R3KEYR3 Register definition ===== */
#define FRTDEC_RF_R3KEYR3_KEY3_MASK                    BITS(0,31)                                   /*!< FRTDEC RF R3KEYR3: KEY3 Bit Mask */  
#define FRTDEC_RF_R3KEYR3_KEY3_OFS                     0U                                          /*!< FRTDEC RF R3KEYR3: KEY3 Bit Offset */
#define FRTDEC_RF_R3KEYR3_KEY3(regval)                 (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF R3KEYR3: KEY3 Bit Value */  
 
 /* ===== FRTDEC RF ISR Register definition ===== */
#define FRTDEC_RF_ISR_SEIF                         BIT(0)                                      /*!< Security Error Interrupt Flag status,,,,,,,, This bit is set by hardware and read only by application. Bit is set when at least one security error has been detected (illegal access to keys, illegal write on locked configuration).,,,,,,,,,,,,,,, Bit is cleared by application write 1’b1 in this bit. Write 1’b0 by application has no effect.,,,,,,,,,,,,,,,, - 1'b0: Not_Error: Not_Error:  No security error status. No interrupt pending.,,,,,,,,,,,,,,,, - 1'b1: Error: Error: Security error flag status, with interrupt pending. Actual interrupt generation is dependent on FRTDEC_IER corresponding bit SEIE. */
#define FRTDEC_RF_ISR_SEIF_OFS                     0U                                          /*!< FRTDEC RF ISR: SEIF Bit Offset */
#define FRTDEC_RF_ISR_SEIF_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF ISR: SEIF Bit Value */  
#define FRTDEC_RF_ISR_SEIF_NOT_ERROR                    0x0UL                                                 /*!< NOT_ERROR */
#define FRTDEC_RF_ISR_SEIF_ERROR                        BIT(0)                                                   /*!< ERROR */

/**
  * @brief Check the FRTDEC_RF frtdec_isr seif bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid seif bit.
  * @retval 1 This is a valid seif bit.
  */
#define IS_FRTDEC_RF_FRTDEC_ISR_SEIF(regval)                   (\
                                             ((regval) == FRTDEC_RF_ISR_SEIF_NOT_ERROR           ) || \
                                             ((regval) == FRTDEC_RF_ISR_SEIF_ERROR               )  \
                                                 )

#define FRTDEC_RF_ISR_XONEIF                       BIT(1)                                      /*!< Execute-only execute-Never Error Interrupt Flag status,,,,,,,, This bit is set by hardware and read only by application. Bit is set when a read access and not an instruction fetch is detected on any ,,,,,,,,,,,,,,,, encrypted region with MODE bits set to 00 or 11. It is also set when an instruction fetch and not a read access is detected on any encrypted region with MODE bits set to 01.,,,,,,,,,,,,,,,, Bit is cleared by application write 1’b1 in this bit. Write 1’b0 by application has no effect.,,,,,,,,,,,,,,,, - 1'b0: Not_Error: Not_Error: No execute-only error status. No interrupt pending.,,,,,,,,,,,,,,,, - 1'b1: Error: Error: Read access detected on one region with MODE bits set to 00 or 11, or execute access detected on one region with MODE bits set to 01. ,,,,,,,,,,,,,,, FRTDEC returns a zeroed value for the illegal access, and an optional interrupt is generated if bit XONEIE is set to “1” in FRTDEC_IER register. */
#define FRTDEC_RF_ISR_XONEIF_OFS                   1U                                          /*!< FRTDEC RF ISR: XONEIF Bit Offset */
#define FRTDEC_RF_ISR_XONEIF_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF ISR: XONEIF Bit Value */  
#define FRTDEC_RF_ISR_XONEIF_NOT_ERROR                  0x0UL                                                 /*!< NOT_ERROR */
#define FRTDEC_RF_ISR_XONEIF_ERROR                      BIT(1)                                                   /*!< ERROR */

/**
  * @brief Check the FRTDEC_RF frtdec_isr xoneif bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid xoneif bit.
  * @retval 1 This is a valid xoneif bit.
  */
#define IS_FRTDEC_RF_FRTDEC_ISR_XONEIF(regval)                 (\
                                           ((regval) == FRTDEC_RF_ISR_XONEIF_NOT_ERROR           ) || \
                                           ((regval) == FRTDEC_RF_ISR_XONEIF_ERROR               )  \
                                                 )

#define FRTDEC_RF_ISR_KEIF                         BIT(2)                                      /*!< Key Error Interrupt Flag status,,,,,,,, This bit is set by hardware and read only by application. Bit is set when a read access occurs on any encrypted region following the reset of the key registers by an abort event (tamper ,,,,,,,,,,,,,,,, detection, unauthorized debugger connection, untrusted boot, RDP level regression).,,,,,,,,,,,,, Bit is cleared by application write 1’b1 in this bit. Write 1’b0 by application has no effect.,,,,,,,,,,,,,,,, - 1'b0: Not_Error: Not_Error: FRTDEC is operating properly.,,,,,,,,,,,,,,,, - 1'b1: Error: Error: Read access detected on an enabled encrypted region following an abort event. FRTDEC ,,,,,,,,,,,,,,,, returns a zeroed value for the read, and an optional interrupt is generated if bit KEIE is set to ,,,,,,,,,,,,,,, “1” in FRTDEC_IER register.,,,,,,,,,,,,,,,, After KEIF is set any subsequent read to any enabled encrypted region returns a zeroed value. ,,,,,,,,,,,,,,,, This state remains until FRTDEC keys are initialized again. */
#define FRTDEC_RF_ISR_KEIF_OFS                     2U                                          /*!< FRTDEC RF ISR: KEIF Bit Offset */
#define FRTDEC_RF_ISR_KEIF_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF ISR: KEIF Bit Value */  
#define FRTDEC_RF_ISR_KEIF_NOT_ERROR                    0x0UL                                                 /*!< NOT_ERROR */
#define FRTDEC_RF_ISR_KEIF_ERROR                        BIT(2)                                                   /*!< ERROR */

/**
  * @brief Check the FRTDEC_RF frtdec_isr keif bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keif bit.
  * @retval 1 This is a valid keif bit.
  */
#define IS_FRTDEC_RF_FRTDEC_ISR_KEIF(regval)                   (\
                                             ((regval) == FRTDEC_RF_ISR_KEIF_NOT_ERROR           ) || \
                                             ((regval) == FRTDEC_RF_ISR_KEIF_ERROR               )  \
                                                 )

 /* ===== FRTDEC RF IER Register definition ===== */
#define FRTDEC_RF_IER_SEIE                         BIT(0)                                      /*!< Security Error Interrupt Enable ,,,,,,,, - 1'b0: Disable: Disable:  Interrupt generation on security error SEIF is disabled (masked).,,,,,,,,,,,,,,,, - 1'b1: Enable: Enable:  Interrupt generation on security error SEIF is enabled (not masked). */
#define FRTDEC_RF_IER_SEIE_OFS                     0U                                          /*!< FRTDEC RF IER: SEIE Bit Offset */
#define FRTDEC_RF_IER_SEIE_VAL(regval)                 (BIT(0) & ((uint32_t)(regval) << 0))        /*!< FRTDEC RF IER: SEIE Bit Value */  
#define FRTDEC_RF_IER_SEIE_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define FRTDEC_RF_IER_SEIE_ENABLE                       BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_ier seie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid seie bit.
  * @retval 1 This is a valid seie bit.
  */
#define IS_FRTDEC_RF_FRTDEC_IER_SEIE(regval)                   (\
                                             ((regval) == FRTDEC_RF_IER_SEIE_DISABLE             ) || \
                                             ((regval) == FRTDEC_RF_IER_SEIE_ENABLE              )  \
                                                 )

#define FRTDEC_RF_IER_XONEIE                       BIT(1)                                      /*!< Execute-only execute-Never Error Interrupt Enable,,,,,,,, - 1'b0: Disable: Disable: Interrupt generation on execute-only error XONEIF is disabled (masked).,,,,,,,,,,,,,,,, - 1'b1: Enable: Enable: Interrupt generation on execute-only error XONEIF is enabled (not masked). */
#define FRTDEC_RF_IER_XONEIE_OFS                   1U                                          /*!< FRTDEC RF IER: XONEIE Bit Offset */
#define FRTDEC_RF_IER_XONEIE_VAL(regval)               (BIT(1) & ((uint32_t)(regval) << 1))        /*!< FRTDEC RF IER: XONEIE Bit Value */  
#define FRTDEC_RF_IER_XONEIE_DISABLE                    0x0UL                                                 /*!< DISABLE */
#define FRTDEC_RF_IER_XONEIE_ENABLE                     BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_ier xoneie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid xoneie bit.
  * @retval 1 This is a valid xoneie bit.
  */
#define IS_FRTDEC_RF_FRTDEC_IER_XONEIE(regval)                 (\
                                           ((regval) == FRTDEC_RF_IER_XONEIE_DISABLE             ) || \
                                           ((regval) == FRTDEC_RF_IER_XONEIE_ENABLE              )  \
                                                 )

#define FRTDEC_RF_IER_KEIE                         BIT(2)                                      /*!< Key Error Interrupt Enable,,,,,,,, - 1'b0: Disable: Disable:  Interrupt generation on key error flag KEIF is disabled (masked).,,,,,,,,,,,,,,,, - 1'b1: Enable: Enable: Interrupt generation on key error flag KEIF is enabled (not masked). */
#define FRTDEC_RF_IER_KEIE_OFS                     2U                                          /*!< FRTDEC RF IER: KEIE Bit Offset */
#define FRTDEC_RF_IER_KEIE_VAL(regval)                 (BIT(2) & ((uint32_t)(regval) << 2))        /*!< FRTDEC RF IER: KEIE Bit Value */  
#define FRTDEC_RF_IER_KEIE_DISABLE                      0x0UL                                                 /*!< DISABLE */
#define FRTDEC_RF_IER_KEIE_ENABLE                       BIT(2)                                                   /*!< ENABLE */

/**
  * @brief Check the FRTDEC_RF frtdec_ier keie bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid keie bit.
  * @retval 1 This is a valid keie bit.
  */
#define IS_FRTDEC_RF_FRTDEC_IER_KEIE(regval)                   (\
                                             ((regval) == FRTDEC_RF_IER_KEIE_DISABLE             ) || \
                                             ((regval) == FRTDEC_RF_IER_KEIE_ENABLE              )  \
                                                 )

/**
  * @brief  Configure FRTDEC algorithm.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  algo specifies the FRTDEC algorithm.
  *          This parameter can be one of the following values:
  *            @arg FRTDEC_RF_CR_ALGO_SEL_AES: Security error interrupt.
  *            @arg FRTDEC_RF_CR_ALGO_SEL_SM4: Execute-only execute-never error interrupt.
  */
void frtdec_algo_config(FRTDEC_TypeDef* FRTDEC, uint32_t algo);

/**
  * @brief  FRTDEC region configuration.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  cfg the struct of the FRTDEC region configuration
  */
void frtdec_region_config(FRTDEC_TypeDef* FRTDEC, FRTDEC_RegionConfigTypedef *cfg);

/**
  * @brief  Write region key register.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  key_num specifies the key number, range from 0 to 3.
  * @param  key_value the value writed to key register.
  */
void frtdec_write_key(FRTDEC_TypeDef* FRTDEC, uint8_t region_num, uint8_t key_num, uint32_t key_value);

/**
  * @brief  Write region configure register.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  config_value the value writed to configure register.
  */
void frtdec_write_region_config(FRTDEC_TypeDef* FRTDEC, uint8_t region_num, uint32_t config_value);


/**
  * @brief  Enables or disables the specified FRTDEC region.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region.
  *            @arg ENABLE: Enable the specified region.
  *            @arg DISABLE: Disable the specified region.
  */
void frtdec_region_cmd(FRTDEC_TypeDef* FRTDEC, uint8_t region_num, FunctionalState NewState);

/**
  * @brief  Locks or unlocks the specified FRTDEC region configuration.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region configuration.
  *            @arg ENABLE: Locks the specified region configuration.
  *            @arg DISABLE: Unlocks the specified region configuration.
  */
void frtdec_region_cfg_lock_ctrl(FRTDEC_TypeDef* FRTDEC, uint8_t region_num, FunctionalState NewState);

/**
  * @brief  Locks or unlocks the specified FRTDEC region key.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region key.
  *            @arg ENABLE: Locks the specified region key.
  *            @arg DISABLE: Unlocks the specified region key.
  */
void frtdec_region_key_lock_ctrl(FRTDEC_TypeDef* FRTDEC, uint8_t region_num, FunctionalState NewState);

/**
  * @brief  Read the specified FRTDEC region 8-bit key CRC.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  *
  * @return 8-bit key CRC
  */
uint8_t frtdec_get_key_crc(FRTDEC_TypeDef* FRTDEC, uint8_t region_num);

/**
  * @brief  Calculate Key 8-bits CRC by software.
  *
  * @param  keyin point to key buffer.
  *
  * @return 8-bit key CRC
  */
uint8_t frtdec_cal_key_crc(uint32_t *keyin);

/**
  * @brief  Get the IV value.
  *
  * @param  cfg the struct of the FRTDEC region configuration.
  * @param  IV IV result buffer.
  */
void frtdec_get_iv(FRTDEC_RegionConfigTypedef *cfg, uint8_t IV[16]);


/**
  * @brief  Enables or disables the specified FRTDEC interrupts.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  it_source specifies the FRTDEC interrupt source to be enabled or disabled.
  *          This parameter can be any combination of the following values:
  *            @arg FRTDEC_RF_IER_SEIE: Security error interrupt.
  *            @arg FRTDEC_RF_IER_XONEIE: Execute-only execute-never error interrupt.
  *            @arg FRTDEC_RF_IER_KEIE: Key error interrupt.
  * @param  NewState new state of the specified FRTDEC interrupt.
  *            @arg ENABLE: Enable the specified interrupt.
  *            @arg DISABLE: Disable the specified interrupt.
  */
void frtdec_it_config(FRTDEC_TypeDef* FRTDEC, uint32_t it_source, FunctionalState NewState);

/**
  * @brief  Checks whether the specified FRTDEC interrupt has occurred or not.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  it_source specifies the FRTDEC interrupt source to check.
  *          This parameter can be one of the following values:
  *            @arg FRTDEC_RF_ISR_SEIF: Security error interrupt flag status.
  *            @arg FRTDEC_RF_ISR_XONEIF: Execute-only execute-never error interrupt flag status.
  *            @arg FRTDEC_RF_ISR_KEIF: Key error interrupt flag status.
  *
  * @retval SET The specified interrupt has occurred
  * @retval RESET The specified interrupt has not occurred
  */
FlagStatus frtdec_get_it_status(FRTDEC_TypeDef* FRTDEC, uint32_t it_source);

/**
  * @brief  Clear the specified FRTDEC interrupt status.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  it_source specifies the FRTDEC interrupt source to clear.
  *          This parameter can be combine of the following values:
  *            @arg FRTDEC_RF_ISR_SEIF: Security error interrupt flag status.
  *            @arg FRTDEC_RF_ISR_XONEIF: Execute-only execute-never error interrupt flag status.
  *            @arg FRTDEC_RF_ISR_KEIF: Key error interrupt flag status.
  */
void frtdec_clear_it_status(FRTDEC_TypeDef* FRTDEC, uint32_t it_source);


/**
  * @brief  Get FRTDEC RTL version
  *
  * @param  frtdec the struct of FRTDEC peripheral
  *
  * @return The RTL version of the FRTDEC
  */
uint32_t frtdec_get_ip_version(FRTDEC_TypeDef* FRTDEC);

/**
  * @brief  Get FRTDEC git version
  *
  * @param  frtdec the struct of FRTDEC peripheral
  *
  * @return The git version of the FRTDEC
  */
uint32_t frtdec_get_git_version(FRTDEC_TypeDef* FRTDEC);


#ifdef __cplusplus
}
#endif

#endif
 