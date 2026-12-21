
#ifndef _T0_TRNG_H_
#define _T0_TRNG_H_

/*!
 * \file     t0_trng.h
 * \brief    This file contains all the functions prototypes for the TRNG firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

/** 
  * @brief  Trng initialization structure definition
  */
typedef struct
{
  
  uint8_t       TRNG_Tick_Scale;    /*!< Set the period of a cycle */
  uint8_t       TRNG_Init_Time;     /*!< Set the duration of noise source initialization, Uint tick */
  uint8_t       TRNG_Pp_Rd_Th;      /*!< Timeout threshold of no read request(timeout for sleep), Unit tick */
  uint8_t       TRNG_Sleep_Opt;     /*!< sleep option */
  uint8_t       TRNG_Data_Ready_Cnt_Th;    /*!< OFIFO threshold that data is available to read */
  
  uint8_t       TRNG_Src_En;        /*!< select the trng oscillator source */
  uint8_t       TRNG_Cb_Pp;         /*!< Combine noise source output which go to post-processing into one bit by XOR operation */
  uint8_t       TRNG_Cb_Ht;         /*!< Combine noise source output which go to health test to one bit by XOR operation */
  uint8_t       TRNG_R0_En;         /*!< Ro Source Selecte of ro_grp0 */
  uint8_t       TRNG_R1_En;         /*!< Ro Source Selecte of ro_grp1 */
  uint8_t       TRNG_R2_En;         /*!< Ro Source Selecte of ro_grp2 */
  uint8_t       TRNG_R3_En;         /*!< Ro Source Selecte of ro_grp3 */

  uint8_t       TRNG_Vnc_En;        /*!< Von correction enable */ 
  uint8_t       TRNG_SimpFlip_En;   /*!< Simple flip enable */

  uint8_t       TRNG_Cond_En;        /*!< Conditioning component enable */ 
  uint8_t       TRNG_Dup_Chk_En;     /*!< Conditioning result duplicate check enable */
  uint8_t       TRNG_Cond_Keysize;   /*!< AES key size for conditioning */
  uint8_t       TRNG_Cond_Blk_Len;   /*!< Conditioning input length, unit 32bit */

} TRNG_InitTypeDef;

#define GRP0_ROTWEAK_OFFSET    0    /*!< Ro-group0 tweak offset */ 
#define GRP1_ROTWEAK_OFFSET    16   /*!< Ro-group1 tweak offset */
#define RO_ALL                 0xff /*!< ALL RO bits for TRNG_NOISRC_0 register */
#define RO_NUM_OFFSET          8    /*!< RO BITS OFFSET for TRNG_NOISRC_0 register */

#define TRNG_IP_VER_OFFSET                                             0x0 /*!< IP_VER */
#define TRNG_GIT_VER_OFFSET                                            0x4 /*!< GIT_VER */
#define TRNG_CAP_OFFSET                                                0x8 /*!< TRNG Capability */
#define TRNG_CTRL_OFFSET                                               0xc /*!< Control register */
#define TRNG_TIMER_OFFSET                                              0x10 /*!< Timer and threshold register */
#define TRNG_NOISRC_0_OFFSET                                           0x14 /*!< Noise source register 0 */
#define TRNG_NOISRC_1_OFFSET                                           0x18 /*!< Noise source register 1 */
#define TRNG_FIX_BIAS_OFFSET                                           0x24 /*!< Bias correction register */
#define TRNG_PP_CTRL_OFFSET                                            0x28 /*!< |post-process| control register */
#define TRNG_ST_OFFSET                                                 0x30 /*!< Status register */
#define TRNG_RCVE_OFFSET                                               0x34 /*!< Recoverable error flag register */
#define TRNG_FATE_OFFSET                                               0x38 /*!< Fatal error flag register */
#define TRNG_SWST_OFFSET                                               0x3c /*!< Software port status */
#define TRNG_SWIN_OFFSET                                               0x40 /*!< Software port for raw data input */
#define TRNG_DAT_V_NF_OFFSET                                           0x44 /*!< Non-FIPS Data valid register */
#define TRNG_DAT_NF_OFFSET                                             0x48 /*!< Non-FIPS Data register */
#define TRNG_DAT_V_OFFSET                                              0x4c /*!< Data valid register */
#define TRNG_DAT_OFFSET                                                0x50 /*!< Data register */
#define TRNG_RISCV_OFFSET                                              0x54 /*!< RISC-V seed CSR */
#define TRNG_INTEN_OFFSET                                              0x60 /*!< Interrupt enable register */
#define TRNG_INTSRC_OFFSET                                             0x64 /*!< Interrupt source register */
#define TRNG_INTST_OFFSET                                              0x68 /*!< Interrupt status register */
#define TRNG_INTSET_OFFSET                                             0x6c /*!< Interrupt set register */
#define TRNG_DBG_DAT_V_OFFSET                                          0x70 /*!< Data valid debug register */
#define TRNG_DBG_DAT_OFFSET                                            0x74 /*!< Data debug register */
#define TRNG_DBG_ST_OFFSET                                             0x78 /*!< Status debug register */
#define TRNG_DBG_HT_ST_OFFSET                                          0x7c /*!< Health test status debug register */
#define TRNG_DBG_HT_ST_FIPS_OFFSET                                     0x80 /*!< Health test status debug register - for AIS test suite */
#define TRNG_DBG_HT_ST_AIS_OFFSET                                      0x84 /*!< Health test status debug register - for FIPS test suite */
#define TRNG_DBG_CTRL_OFFSET                                           0x88 /*!< Control debug register */
#define TRNG_DBG_HTINJ_FIPS_OFFSET                                     0x8c /*!< Health test error injection debug register - for FIPS test suite */
#define TRNG_DBG_HTINJ_AIS_OFFSET                                      0x90 /*!< Health test error injection debug register - for AIS test suite */
#define TRNG_HT_CTRL_OFFSET                                            0xa0 /*!< Health test control register */
#define TRNG_BTPHDLEN_OFFSET                                           0xa4 /*!< Boot phase data length register */
#define TRNG_HT_WIN_OFFSET                                             0xa8 /*!< Health test window register */
#define TRNG_HTTH_REPCNT_OFFSET                                        0xb0 /*!< Repetition count health test - threshold register */
#define TRNG_HTTHLO_ADPPRP_OFFSET                                      0xb8 /*!< Adaptive proportion health test - low threshold register */
#define TRNG_HTTHHI_ADPPRP_OFFSET                                      0xbc /*!< Adaptive proportion health test - high threshold register */
#define TRNG_HTTHLO_MONBIT_OFFSET                                      0xc4 /*!< Monobit health test - low threshold register */
#define TRNG_HTTHHI_MONBIT_OFFSET                                      0xc8 /*!< Monobit health test - high threshold register */
#define TRNG_HTTH_RUNS_1_OFFSET                                        0xe4 /*!< Runs health test - run length 1 threshold register */
#define TRNG_HTTH_RUNS_2_OFFSET                                        0xe8 /*!< Runs health test - run length 2 threshold register */
#define TRNG_HTTH_RUNS_3_OFFSET                                        0xec /*!< Runs health test - run length 3 threshold register */
#define TRNG_HTTH_RUNS_4_OFFSET                                        0xf0 /*!< Runs health test - run length 4 threshold register */
#define TRNG_HTTH_RUNS_5_OFFSET                                        0xf4 /*!< Runs health test - run length 5 threshold register */
#define TRNG_HTTH_RUNS_6_OFFSET                                        0xf8 /*!< Runs health test - run length 6 threshold register */
#define TRNG_HTTHLO_POKER_OFFSET                                       0x100 /*!< Poker health test - low threshold register */
#define TRNG_HTTHHI_POKER_OFFSET                                       0x104 /*!< Poker health test - high threshold register */

 /* ===== TRNG IP_VER Register definition ===== */
#define TRNG_IP_VER_VER                          BITS(0,23)                
 
 /* ===== TRNG GIT_VER Register definition ===== */
#define TRNG_GIT_VER_VER                          BITS(0,31)                
 
 /* ===== TRNG CAP Register definition ===== */
#define TRNG_CAP_AUTO_BOOT_PH                 BIT(0)                                      /*!< Whether to start boot phase automatically right after reset release. When this bit is 1, reset value of TRNG_CTRL.trng_en and TRNG_CTRL.boot_ph_en are 1. - 1'd0: DISABLE: Disable - 1'd1: ENABLE: Enable */
#define TRNG_CAP_AUTO_BOOT_PH_DISABLE              ((uint32_t)(0) << 0)                                                   /*!< DISABLE */
#define TRNG_CAP_AUTO_BOOT_PH_ENABLE               ((uint32_t)(1) << 0)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG cap auto_boot_ph bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid auto_boot_ph bit.
  * @retval 1 This is a valid auto_boot_ph bit.
  */
#define IS_TRNG_CAP_AUTO_BOOT_PH(regval)           (\
                                     ((regval) == TRNG_CAP_AUTO_BOOT_PH_DISABLE             ) || \
                                     ((regval) == TRNG_CAP_AUTO_BOOT_PH_ENABLE              )  \
                                                 )

#define TRNG_CAP_SOURCE_IND                   BITS(8,15)                
 
 /* ===== TRNG CTRL Register definition ===== */
#define TRNG_CTRL_EN                           BIT(0)                                      /*!< TRNG enable - 1'd0: DISABLE: Stop TRNG. Gracefully stop TRNG and bring it to idle state. - 1'd1: ENABLE: Start TRNG. TRNG begins to work. */
#define TRNG_CTRL_EN_OFS                       0U                                          /*!< TRNG CTRL: EN Bit Offset */
#define TRNG_CTRL_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG CTRL: EN Bit Value */  
#define TRNG_CTRL_EN_DISABLE                        0x0UL                                                /*!< DISABLE */
#define TRNG_CTRL_EN_ENABLE                         BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG ctrl en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid en bit.
  * @retval 1 This is a valid en bit.
  */
#define IS_TRNG_CTRL_EN(regval)                     (\
                                               ((regval) == TRNG_CTRL_EN_DISABLE             ) || \
                                               ((regval) == TRNG_CTRL_EN_ENABLE              )  \
                                                 )

#define TRNG_CTRL_BOOT_PH_EN                   BIT(1)                                      /*!< Boot phase enable - 1'd0: DISABLE: Disable - 1'd1: ENABLE: Enable */
#define TRNG_CTRL_BOOT_PH_EN_OFS               1U                                          /*!< TRNG CTRL: BOOT_PH_EN Bit Offset */
#define TRNG_CTRL_BOOT_PH_EN_VAL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG CTRL: BOOT_PH_EN Bit Value */  
#define TRNG_CTRL_BOOT_PH_EN_DISABLE                0x0UL                                                /*!< DISABLE */
#define TRNG_CTRL_BOOT_PH_EN_ENABLE                 BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG ctrl boot_ph_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid boot_ph_en bit.
  * @retval 1 This is a valid boot_ph_en bit.
  */
#define IS_TRNG_CTRL_BOOT_PH_EN(regval)             (\
                                       ((regval) == TRNG_CTRL_BOOT_PH_EN_DISABLE             ) || \
                                       ((regval) == TRNG_CTRL_BOOT_PH_EN_ENABLE              )  \
                                                 )

#define TRNG_CTRL_DBG_MODE_EN                  BIT(2)                                      /*!< Debug mode enable - 1'd0: NORM_MODE: NORM_MODE. Normal mode - 1'd1: DBG_MODE: DBG_MODE. Debug mode */
#define TRNG_CTRL_DBG_MODE_EN_OFS              2U                                          /*!< TRNG CTRL: DBG_MODE_EN Bit Offset */
#define TRNG_CTRL_DBG_MODE_EN_VAL(regval)          (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TRNG CTRL: DBG_MODE_EN Bit Value */  
#define TRNG_CTRL_DBG_MODE_EN_NORM_MODE             0x0UL                                                /*!< NORM_MODE */
#define TRNG_CTRL_DBG_MODE_EN_DBG_MODE              BIT(2)                                                   /*!< DBG_MODE */

/**
  * @brief Check the TRNG ctrl dbg_mode_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid dbg_mode_en bit.
  * @retval 1 This is a valid dbg_mode_en bit.
  */
#define IS_TRNG_CTRL_DBG_MODE_EN(regval)            (\
                                      ((regval) == TRNG_CTRL_DBG_MODE_EN_NORM_MODE           ) || \
                                      ((regval) == TRNG_CTRL_DBG_MODE_EN_DBG_MODE            )  \
                                                 )

#define TRNG_CTRL_RAW_SEL                      BIT(4)                                      /*!< Raw data (soure) selection - 1'd0: RAW_NS: RAW_NS. Select noise source as raw data source. - 1'd1: RAW_SW: RAW_SW. Select software port as raw data source. The port for software data input is TRNG_DBG_SWIN. */
#define TRNG_CTRL_RAW_SEL_OFS                  4U                                          /*!< TRNG CTRL: RAW_SEL Bit Offset */
#define TRNG_CTRL_RAW_SEL_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TRNG CTRL: RAW_SEL Bit Value */  
#define TRNG_CTRL_RAW_SEL_RAW_NS                    0x0UL                                                /*!< RAW_NS */
#define TRNG_CTRL_RAW_SEL_RAW_SW                    BIT(4)                                                   /*!< RAW_SW */

/**
  * @brief Check the TRNG ctrl raw_sel bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid raw_sel bit.
  * @retval 1 This is a valid raw_sel bit.
  */
#define IS_TRNG_CTRL_RAW_SEL(regval)                (\
                                          ((regval) == TRNG_CTRL_RAW_SEL_RAW_NS              ) || \
                                          ((regval) == TRNG_CTRL_RAW_SEL_RAW_SW              )  \
                                                 )

#define TRNG_CTRL_STOP_OUTPUT                  BIT(5)                                      /*!< Stop/block OFIFO output and no data can be read from it. - 1'd0: DISABLE: Disable. User can read data from OFIFO. - 1'd1: ENABLE: Enable. User can't read data from OFIFO. */
#define TRNG_CTRL_STOP_OUTPUT_OFS              5U                                          /*!< TRNG CTRL: STOP_OUTPUT Bit Offset */
#define TRNG_CTRL_STOP_OUTPUT_VAL(regval)          (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TRNG CTRL: STOP_OUTPUT Bit Value */  
#define TRNG_CTRL_STOP_OUTPUT_DISABLE               0x0UL                                                /*!< DISABLE */
#define TRNG_CTRL_STOP_OUTPUT_ENABLE                BIT(5)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG ctrl stop_output bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid stop_output bit.
  * @retval 1 This is a valid stop_output bit.
  */
#define IS_TRNG_CTRL_STOP_OUTPUT(regval)            (\
                                      ((regval) == TRNG_CTRL_STOP_OUTPUT_DISABLE             ) || \
                                      ((regval) == TRNG_CTRL_STOP_OUTPUT_ENABLE              )  \
                                                 )

#define TRNG_CTRL_STOP_EXT_INF                 BIT(6)                                      /*!< Stop/block OFIFO output from going to external interfaces (i.e., RISC-V seed CSR interface and other peripheral interfaces). - 1'd0: DISABLE: Disable. External interfaces can read data from OFIFO. - 1'd1: ENABLE: Enable. External interfaces can't read data from OFIFO. */
#define TRNG_CTRL_STOP_EXT_INF_OFS             6U                                          /*!< TRNG CTRL: STOP_EXT_INF Bit Offset */
#define TRNG_CTRL_STOP_EXT_INF_VAL(regval)         (BIT(6) & ((uint32_t)(regval) << 6))        /*!< TRNG CTRL: STOP_EXT_INF Bit Value */  
#define TRNG_CTRL_STOP_EXT_INF_DISABLE              0x0UL                                                /*!< DISABLE */
#define TRNG_CTRL_STOP_EXT_INF_ENABLE               BIT(6)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG ctrl stop_ext_inf bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid stop_ext_inf bit.
  * @retval 1 This is a valid stop_ext_inf bit.
  */
#define IS_TRNG_CTRL_STOP_EXT_INF(regval)           (\
                                     ((regval) == TRNG_CTRL_STOP_EXT_INF_DISABLE             ) || \
                                     ((regval) == TRNG_CTRL_STOP_EXT_INF_ENABLE              )  \
                                                 )

#define TRNG_CTRL_CLR_CNT                      BIT(28)                                      /*!< Clear counters. (In current design this field is useless.) */
#define TRNG_CTRL_CLR_CNT_OFS                  28U                                          /*!< TRNG CTRL: CLR_CNT Bit Offset */
#define TRNG_CTRL_CLR_CNT_VAL(regval)              (BIT(28) & ((uint32_t)(regval) << 28))        /*!< TRNG CTRL: CLR_CNT Bit Value */  
#define TRNG_CTRL_CLR_FLAG                     BIT(29)                                      /*!< Clear flags. Related registers are TRNG_RECOV_ERR, TRNG_FATAL_ERR, and TRNG_INTSRC. */
#define TRNG_CTRL_CLR_FLAG_OFS                 29U                                          /*!< TRNG CTRL: CLR_FLAG Bit Offset */
#define TRNG_CTRL_CLR_FLAG_VAL(regval)             (BIT(29) & ((uint32_t)(regval) << 29))        /*!< TRNG CTRL: CLR_FLAG Bit Value */  
 
 /* ===== TRNG TIMER Register definition ===== */
#define TRNG_TIMER_TICK_SCALE_MASK              BITS(0,2)                                   /*!< TRNG TIMER: TICK_SCALE Bit Mask */  
#define TRNG_TIMER_TICK_SCALE_OFS               0U                                          /*!< TRNG TIMER: TICK_SCALE Bit Offset */
#define TRNG_TIMER_TICK_SCALE(regval)           (BITS(0,2) & ((uint32_t)(regval) << 0))        /*!< TRNG TIMER: TICK_SCALE Bit Value */  
#define TRNG_TIMER_INIT_T_MASK                  BITS(4,11)                                   /*!< TRNG TIMER: INIT_T Bit Mask */  
#define TRNG_TIMER_INIT_T_OFS                   4U                                          /*!< TRNG TIMER: INIT_T Bit Offset */
#define TRNG_TIMER_INIT_T(regval)               (BITS(4,11) & ((uint32_t)(regval) << 4))        /*!< TRNG TIMER: INIT_T Bit Value */  
#define TRNG_TIMER_SLEEP_OPT_MASK               BITS(12,13)                                   /*!< TRNG TIMER: SLEEP_OPT Bit Mask */  
#define TRNG_TIMER_SLEEP_OPT_OFS                12U                                          /*!< TRNG TIMER: SLEEP_OPT Bit Offset */
#define TRNG_TIMER_SLEEP_OPT(regval)            (BITS(12,13) & ((uint32_t)(regval) << 12))        /*!< TRNG TIMER: SLEEP_OPT Bit Value */  
#define TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV0             TRNG_TIMER_SLEEP_OPT(0)                                                 /*!< SLP_OPT_LEV0 */
#define TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV1             TRNG_TIMER_SLEEP_OPT(1)                                                 /*!< SLP_OPT_LEV1 */
#define TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV2             TRNG_TIMER_SLEEP_OPT(2)                                                 /*!< SLP_OPT_LEV2 */

/**
  * @brief Check the TRNG timer sleep_opt bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid sleep_opt bits.
  * @retval 1 This is a valid sleep_opt bits.
  */
#define IS_TRNG_TIMER_SLEEP_OPT(regval)              (\
                                        ((regval) == TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV0        ) || \
                                        ((regval) == TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV1        ) || \
                                        ((regval) == TRNG_TIMER_SLEEP_OPT_SLP_OPT_LEV2        )  \
                                                 )

#define TRNG_TIMER_PP_RD_TH_MASK                BITS(16,23)                                   /*!< TRNG TIMER: PP_RD_TH Bit Mask */  
#define TRNG_TIMER_PP_RD_TH_OFS                 16U                                          /*!< TRNG TIMER: PP_RD_TH Bit Offset */
#define TRNG_TIMER_PP_RD_TH(regval)             (BITS(16,23) & ((uint32_t)(regval) << 16))        /*!< TRNG TIMER: PP_RD_TH Bit Value */  
#define TRNG_TIMER_DATA_READY_CNT_TH_MASK       BITS(28,30)                                   /*!< TRNG TIMER: DATA_READY_CNT_TH Bit Mask */  
#define TRNG_TIMER_DATA_READY_CNT_TH_OFS        28U                                          /*!< TRNG TIMER: DATA_READY_CNT_TH Bit Offset */
#define TRNG_TIMER_DATA_READY_CNT_TH(regval)    (BITS(28,30) & ((uint32_t)(regval) << 28))        /*!< TRNG TIMER: DATA_READY_CNT_TH Bit Value */  
 
 /* ===== TRNG NOISRC_0 Register definition ===== */
#define TRNG_NOISRC_0_SRC_EN_MASK                  BITS(0,7)                                   /*!< TRNG NOISRC 0: SRC_EN Bit Mask */  
#define TRNG_NOISRC_0_SRC_EN_OFS                   0U                                          /*!< TRNG NOISRC 0: SRC_EN Bit Offset */
#define TRNG_NOISRC_0_SRC_EN(regval)               (BITS(0,7) & ((uint32_t)(regval) << 0))        /*!< TRNG NOISRC 0: SRC_EN Bit Value */  
#define TRNG_NOISRC_0_COMBINE_PP                   BIT(8)                                      /*!< Combine noise source output bits which go to |post-process| into one bit by XOR operation - 0: Not combine - 1: Combine */
#define TRNG_NOISRC_0_COMBINE_PP_OFS               8U                                          /*!< TRNG NOISRC 0: COMBINE_PP Bit Offset */
#define TRNG_NOISRC_0_COMBINE_PP_VAL(regval)           (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TRNG NOISRC 0: COMBINE_PP Bit Value */  
#define TRNG_NOISRC_0_COMBINE_HT                   BIT(9)                                      /*!< Combine noise source output bits which go to health test into one bit by XOR operation - 0: Not combine - 1: Combine (Warning: don't use value {combine_ht, combine_pp}=2'b10) */
#define TRNG_NOISRC_0_COMBINE_HT_OFS               9U                                          /*!< TRNG NOISRC 0: COMBINE_HT Bit Offset */
#define TRNG_NOISRC_0_COMBINE_HT_VAL(regval)           (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TRNG NOISRC 0: COMBINE_HT Bit Value */  
#define TRNG_NOISRC_0_RINGS_0_EN_MASK              BITS(16,22)                                   /*!< TRNG NOISRC 0: RINGS_0_EN Bit Mask */  
#define TRNG_NOISRC_0_RINGS_0_EN_OFS               16U                                          /*!< TRNG NOISRC 0: RINGS_0_EN Bit Offset */
#define TRNG_NOISRC_0_RINGS_0_EN(regval)           (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< TRNG NOISRC 0: RINGS_0_EN Bit Value */  
#define TRNG_NOISRC_0_RINGS_1_EN_MASK              BITS(24,30)                                   /*!< TRNG NOISRC 0: RINGS_1_EN Bit Mask */  
#define TRNG_NOISRC_0_RINGS_1_EN_OFS               24U                                          /*!< TRNG NOISRC 0: RINGS_1_EN Bit Offset */
#define TRNG_NOISRC_0_RINGS_1_EN(regval)           (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< TRNG NOISRC 0: RINGS_1_EN Bit Value */  
 
 /* ===== TRNG NOISRC_1 Register definition ===== */
#define TRNG_NOISRC_1_RINGS_2_EN_MASK              BITS(16,22)                                   /*!< TRNG NOISRC 1: RINGS_2_EN Bit Mask */  
#define TRNG_NOISRC_1_RINGS_2_EN_OFS               16U                                          /*!< TRNG NOISRC 1: RINGS_2_EN Bit Offset */
#define TRNG_NOISRC_1_RINGS_2_EN(regval)           (BITS(16,22) & ((uint32_t)(regval) << 16))        /*!< TRNG NOISRC 1: RINGS_2_EN Bit Value */  
#define TRNG_NOISRC_1_RINGS_3_EN_MASK              BITS(24,30)                                   /*!< TRNG NOISRC 1: RINGS_3_EN Bit Mask */  
#define TRNG_NOISRC_1_RINGS_3_EN_OFS               24U                                          /*!< TRNG NOISRC 1: RINGS_3_EN Bit Offset */
#define TRNG_NOISRC_1_RINGS_3_EN(regval)           (BITS(24,30) & ((uint32_t)(regval) << 24))        /*!< TRNG NOISRC 1: RINGS_3_EN Bit Value */  
 
 /* ===== TRNG FIX_BIAS Register definition ===== */
#define TRNG_FIX_BIAS_VNC_EN_MASK                  BITS(0,3)                                   /*!< TRNG FIX BIAS: VNC_EN Bit Mask */  
#define TRNG_FIX_BIAS_VNC_EN_OFS                   0U                                          /*!< TRNG FIX BIAS: VNC_EN Bit Offset */
#define TRNG_FIX_BIAS_VNC_EN(regval)               (BITS(0,3) & ((uint32_t)(regval) << 0))        /*!< TRNG FIX BIAS: VNC_EN Bit Value */  
#define TRNG_FIX_BIAS_VNC_EN_DISABLE                    TRNG_FIX_BIAS_VNC_EN(0)                                              /*!< DISABLE */
#define TRNG_FIX_BIAS_VNC_EN_ENABLE                     TRNG_FIX_BIAS_VNC_EN(1)                                              /*!< ENABLE */

/**
  * @brief Check the TRNG fix_bias vnc_en bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid vnc_en bits.
  * @retval 1 This is a valid vnc_en bits.
  */
#define IS_TRNG_FIX_BIAS_VNC_EN(regval)                 (\
                                           ((regval) == TRNG_FIX_BIAS_VNC_EN_DISABLE             ) || \
                                           ((regval) == TRNG_FIX_BIAS_VNC_EN_ENABLE              )  \
                                                 )

#define TRNG_FIX_BIAS_SIMPLE_FLIP_EN_MASK          BITS(4,7)                                   /*!< TRNG FIX BIAS: SIMPLE_FLIP_EN Bit Mask */  
#define TRNG_FIX_BIAS_SIMPLE_FLIP_EN_OFS           4U                                          /*!< TRNG FIX BIAS: SIMPLE_FLIP_EN Bit Offset */
#define TRNG_FIX_BIAS_SIMPLE_FLIP_EN(regval)       (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TRNG FIX BIAS: SIMPLE_FLIP_EN Bit Value */  
#define TRNG_FIX_BIAS_SIMPLE_FLIP_EN_DISABLE             TRNG_FIX_BIAS_SIMPLE_FLIP_EN(0)                                              /*!< DISABLE */
#define TRNG_FIX_BIAS_SIMPLE_FLIP_EN_ENABLE             TRNG_FIX_BIAS_SIMPLE_FLIP_EN(1)                                              /*!< ENABLE */

/**
  * @brief Check the TRNG fix_bias simple_flip_en bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid simple_flip_en bits.
  * @retval 1 This is a valid simple_flip_en bits.
  */
#define IS_TRNG_FIX_BIAS_SIMPLE_FLIP_EN(regval)         (\
                                   ((regval) == TRNG_FIX_BIAS_SIMPLE_FLIP_EN_DISABLE             ) || \
                                   ((regval) == TRNG_FIX_BIAS_SIMPLE_FLIP_EN_ENABLE              )  \
                                                 )

 /* ===== TRNG PP_CTRL Register definition ===== */
#define TRNG_PP_CTRL_COND_EN                      BIT(0)                                      /*!< Conditioning component enable - 1'd0: DISABLE: Disable - 1'd1: ENABLE: Enable */
#define TRNG_PP_CTRL_COND_EN_OFS                  0U                                          /*!< TRNG PP CTRL: COND_EN Bit Offset */
#define TRNG_PP_CTRL_COND_EN_VAL(regval)              (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG PP CTRL: COND_EN Bit Value */  
#define TRNG_PP_CTRL_COND_EN_DISABLE                   0x0UL                                             /*!< DISABLE */
#define TRNG_PP_CTRL_COND_EN_ENABLE                    BIT(0)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG pp_ctrl cond_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cond_en bit.
  * @retval 1 This is a valid cond_en bit.
  */
#define IS_TRNG_PP_CTRL_COND_EN(regval)                (\
                                          ((regval) == TRNG_PP_CTRL_COND_EN_DISABLE             ) || \
                                          ((regval) == TRNG_PP_CTRL_COND_EN_ENABLE              )  \
                                                 )

#define TRNG_PP_CTRL_COND_DUP_CHK_EN              BIT(1)                                      /*!< Enable conditioning result duplicate check. Only the first 64 bits of result are checked, not the whole result. It should be disabled in debug mode. - 1'd0: DISABLE: Disable - 1'd1: ENABLE: Enable */
#define TRNG_PP_CTRL_COND_DUP_CHK_EN_OFS          1U                                          /*!< TRNG PP CTRL: COND_DUP_CHK_EN Bit Offset */
#define TRNG_PP_CTRL_COND_DUP_CHK_EN_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG PP CTRL: COND_DUP_CHK_EN Bit Value */  
#define TRNG_PP_CTRL_COND_DUP_CHK_EN_DISABLE             0x0UL                                             /*!< DISABLE */
#define TRNG_PP_CTRL_COND_DUP_CHK_EN_ENABLE             BIT(1)                                                   /*!< ENABLE */

/**
  * @brief Check the TRNG pp_ctrl cond_dup_chk_en bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid cond_dup_chk_en bit.
  * @retval 1 This is a valid cond_dup_chk_en bit.
  */
#define IS_TRNG_PP_CTRL_COND_DUP_CHK_EN(regval)        (\
                                  ((regval) == TRNG_PP_CTRL_COND_DUP_CHK_EN_DISABLE             ) || \
                                  ((regval) == TRNG_PP_CTRL_COND_DUP_CHK_EN_ENABLE              )  \
                                                 )

#define TRNG_PP_CTRL_COND_KEYSIZE_MASK            BITS(4,5)                                   /*!< TRNG PP CTRL: COND_KEYSIZE Bit Mask */  
#define TRNG_PP_CTRL_COND_KEYSIZE_OFS             4U                                          /*!< TRNG PP CTRL: COND_KEYSIZE Bit Offset */
#define TRNG_PP_CTRL_COND_KEYSIZE(regval)         (BITS(4,5) & ((uint32_t)(regval) << 4))        /*!< TRNG PP CTRL: COND_KEYSIZE Bit Value */  
#define TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE128             TRNG_PP_CTRL_COND_KEYSIZE(0)                                               /*!< AES_KEYSIZE128 */
#define TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE192             TRNG_PP_CTRL_COND_KEYSIZE(1)                                               /*!< AES_KEYSIZE192 */
#define TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE256             TRNG_PP_CTRL_COND_KEYSIZE(2)                                               /*!< AES_KEYSIZE256 */

/**
  * @brief Check the TRNG pp_ctrl cond_keysize bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid cond_keysize bits.
  * @retval 1 This is a valid cond_keysize bits.
  */
#define IS_TRNG_PP_CTRL_COND_KEYSIZE(regval)           (\
                                     ((regval) == TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE128      ) || \
                                     ((regval) == TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE192      ) || \
                                     ((regval) == TRNG_PP_CTRL_COND_KEYSIZE_AES_KEYSIZE256      )  \
                                                 )

#define TRNG_PP_CTRL_COND_BLK_LEN_MASK            BITS(8,15)                                   /*!< TRNG PP CTRL: COND_BLK_LEN Bit Mask */  
#define TRNG_PP_CTRL_COND_BLK_LEN_OFS             8U                                          /*!< TRNG PP CTRL: COND_BLK_LEN Bit Offset */
#define TRNG_PP_CTRL_COND_BLK_LEN(regval)         (BITS(8,15) & ((uint32_t)(regval) << 8))        /*!< TRNG PP CTRL: COND_BLK_LEN Bit Value */  
 
 /* ===== TRNG ST Register definition ===== */
#define TRNG_ST_OFIFO_EMPTY                  BIT(0)                                      /*!< Empty flag of OFIFO - 0: Not empty - 1: Empty */
#define TRNG_ST_OFIFO_FULL                   BIT(1)                                      /*!< Full flag of OFIFO - 0: Not full - 1: Full */
#define TRNG_ST_AFIFO_EMPTY                  BIT(2)                                      /*!< Empty flag of asynchronous FIFO This is for debugging purpose only. - 0: Not empty - 1: Empty */
#define TRNG_ST_UNPK_FIFO_EMPTY              BIT(3)                                      /*!< Empty flag of unpacker FIFO - 0: Not empty - 1: Empty */
#define TRNG_ST_UNPK_FIFO_FULL               BIT(4)                                      /*!< Full flag of unpacker FIFO - 0: Not full - 1: Full */
#define TRNG_ST_FAILURE_OVERCAFIPS           BIT(8)                                      /*!< Failure of any FIPS health tests has been detected or been persisting in several previous windows. It will be cleared if all tests pass in a window. It implies that noise source is not stable at present. */
#define TRNG_ST_FAILURE_OVERCAAIS            BIT(9)                                      /*!< Failure of any AIS health tests has been detected or been persisting in several previous windows. It will be cleared if all tests pass in a window. It implies that noise source is not stable at present. */
#define TRNG_ST_OFIFO_DATA_CNT               BITS(16,19)                
#define TRNG_ST_BUSY                         BIT(24)                                      /*!< Busy flag of TRNG - 0: Idle - 1: Busy */
#define TRNG_ST_BTPH_CMPL_ST                 BIT(29)                                      /*!< Boot phase completion status. It is valid when btph_done=1. - 0: Failed - 1: Succeeded */
#define TRNG_ST_BTPH_DONE                    BIT(30)                                      /*!< Boot phase has finished. */
#define TRNG_ST_INIT_DONE                    BIT(31)                                      /*!< Noise source initialization is done. */
 
 /* ===== TRNG RCVE Register definition ===== */
#define TRNG_RCVE_OFIFO_OVERFLOW               BIT(0)                                      /*!< OFIFO overflow */
#define TRNG_RCVE_OFIFO_OVERFLOW_OFS           0U                                          /*!< TRNG RCVE: OFIFO_OVERFLOW Bit Offset */
#define TRNG_RCVE_OFIFO_OVERFLOW_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG RCVE: OFIFO_OVERFLOW Bit Value */  
#define TRNG_RCVE_OFIFO_UNDERFLOW              BIT(1)                                      /*!< OFIFO underflow. Register TRNG_DAT_NF / TRNG_DAT / TRNG_DBG_DAT is read when no data is avaliable. */
#define TRNG_RCVE_OFIFO_UNDERFLOW_OFS          1U                                          /*!< TRNG RCVE: OFIFO_UNDERFLOW Bit Offset */
#define TRNG_RCVE_OFIFO_UNDERFLOW_VAL(regval)      (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG RCVE: OFIFO_UNDERFLOW Bit Value */  
#define TRNG_RCVE_SWPORT_OVERFLOW              BIT(2)                                      /*!< Software port overflow. Register TRNG_SWPORT is written when it is not empty. It is also unpacker FIFO overflow. */
#define TRNG_RCVE_SWPORT_OVERFLOW_OFS          2U                                          /*!< TRNG RCVE: SWPORT_OVERFLOW Bit Offset */
#define TRNG_RCVE_SWPORT_OVERFLOW_VAL(regval)      (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TRNG RCVE: SWPORT_OVERFLOW Bit Value */  
#define TRNG_RCVE_TEST_RECOV                   BIT(31)                                      /*!< This is a software injected error through TRNG_DBG_CTRL.inj_err_code. This is for testing purpose only. It is not associated with any particular error. */
#define TRNG_RCVE_TEST_RECOV_OFS               31U                                          /*!< TRNG RCVE: TEST_RECOV Bit Offset */
#define TRNG_RCVE_TEST_RECOV_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< TRNG RCVE: TEST_RECOV Bit Value */  
 
 /* ===== TRNG FATE Register definition ===== */
#define TRNG_FATE_COND_DUP_ERR                 BIT(3)                                      /*!< Conditioning component produces duplicate results. It is associated with register TRNG_PP_CTRL.cond_dup_chk_en. */
#define TRNG_FATE_COND_DUP_ERR_OFS             3U                                          /*!< TRNG FATE: COND_DUP_ERR Bit Offset */
#define TRNG_FATE_COND_DUP_ERR_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TRNG FATE: COND_DUP_ERR Bit Value */  
#define TRNG_FATE_HEALTH_ALERT                 BIT(4)                                      /*!< Health test failure has reached threshold and an alert is triggered. */
#define TRNG_FATE_MAIN_FSM_ERR                 BIT(5)                                      /*!< Main FSM is in illegal state */
#define TRNG_FATE_COND_FSM_ERR                 BIT(6)                                      /*!< Conditioning FSM is in illegal state */
#define TRNG_FATE_BCDF_FSM_ERR                 BIT(7)                                      /*!< Block_Cipher_df FSM is in illegal state */
#define TRNG_FATE_HT_FSM_ERR_FIPS              BIT(8)                                      /*!< Health test FSM (FIPS) is in illegal state */
#define TRNG_FATE_HT_FSM_ERR_AIS               BIT(9)                                      /*!< Health test FSM (AIS) is in illegal state */
#define TRNG_FATE_TEST_FATAL                   BIT(31)                                      /*!< This is a software injected error through TRNG_DBG_CTRL.inj_err_code. This is for testing purpose only. It is not associated with any particular error. */
#define TRNG_FATE_TEST_FATAL_OFS               31U                                          /*!< TRNG FATE: TEST_FATAL Bit Offset */
#define TRNG_FATE_TEST_FATAL_VAL(regval)           (BIT(31) & ((uint32_t)(regval) << 31))        /*!< TRNG FATE: TEST_FATAL Bit Value */  
 
 /* ===== TRNG SWST Register definition ===== */
#define TRNG_SWST_SW_IN_EMPTY                  BIT(3)                                      /*!< It indicates that the previous data in TRNG_SWPORT.sw_din has been consumed and software is allowed to write next data. If writing next data when this bit is 0, probably it will be lost or previous data will be corrupted. - 1'd0: SWIN_EMPTY: SWIN_EMPTY. TRNG_SWPORT has no data. - 1'd1: SWIN_NOT_EMPTY: SWIN_NOT_EMPTY. TRNG_SWPORT still has data being processed. */
#define TRNG_SWST_SW_IN_EMPTY_SWIN_EMPTY             ((uint32_t)(0) << 3)                                                  /*!< SWIN_EMPTY */
#define TRNG_SWST_SW_IN_EMPTY_SWIN_NOT_EMPTY             ((uint32_t)(1) << 3)                                                  /*!< SWIN_NOT_EMPTY */

/**
  * @brief Check the TRNG swport_st sw_in_empty bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid sw_in_empty bit.
  * @retval 1 This is a valid sw_in_empty bit.
  */
#define IS_TRNG_SWPORT_ST_SW_IN_EMPTY(regval)            (\
                                      ((regval) == TRNG_SWST_SW_IN_EMPTY_SWIN_EMPTY          ) || \
                                      ((regval) == TRNG_SWST_SW_IN_EMPTY_SWIN_NOT_EMPTY      )  \
                                                 )

#define TRNG_SWST_PRE_WRITE_ST_SW              BIT(11)                                      /*!< Accumulative status of previous write data since last read to this register. It updates upon writing the associated data register. (This is a double-check measure. It may be ignored if user strictly sticks to the rule that poll on readiness before write.) - 0: Valid. - 1: Invalid. At least one item of write data is invalid (corrupted) since last read to this register. */
#define TRNG_SWST_PRE_WRITE_ST_SW_OFS          11U                                          /*!< TRNG SWST: PRE_WRITE_ST_SW Bit Offset */
#define TRNG_SWST_PRE_WRITE_ST_SW_VAL(regval)      (BIT(11) & ((uint32_t)(regval) << 11))        /*!< TRNG SWST: PRE_WRITE_ST_SW Bit Value */  
 
 /* ===== TRNG SWIN Register definition ===== */
#define TRNG_SWIN_SW_DIN_MASK                  BITS(0,31)                                   /*!< TRNG SWIN: SW_DIN Bit Mask */  
#define TRNG_SWIN_SW_DIN_OFS                   0U                                          /*!< TRNG SWIN: SW_DIN Bit Offset */
#define TRNG_SWIN_SW_DIN(regval)               (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< TRNG SWIN: SW_DIN Bit Value */  
 
 /* ===== TRNG DAT_V_NF Register definition ===== */
#define TRNG_DAT_V_NF_DATA_READY_NFIPS             BIT(1)                                      /*!< Indicate at least one random number is available for user to read in data register TRNG_DAT_NFIPS. It updates upon reading the associated data register. - 0: Not available - 1: Available */
#define TRNG_DAT_V_NF_PRE_READ_ST_NFIPS            BIT(9)                                      /*!< Accumulative status of previous read data since last read to this register. It updates upon reading the associated data register. (This is a double-check measure. It may be ignored if user strictly sticks to the rule that poll on data readiness before read.) - 0: Valid. - 1: Invalid. At least one item of read data is invalid (zero value) since last read to this register. */
#define TRNG_DAT_V_NF_PRE_READ_ST_NFIPS_OFS        9U                                          /*!< TRNG DAT V NF: PRE_READ_ST_NFIPS Bit Offset */
#define TRNG_DAT_V_NF_PRE_READ_ST_NFIPS_VAL(regval)    (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TRNG DAT V NF: PRE_READ_ST_NFIPS Bit Value */  
 
 /* ===== TRNG DAT_NF Register definition ===== */
#define TRNG_DAT_NF_DATA_NFIPS                   BITS(0,31)                
 
 /* ===== TRNG DAT_V Register definition ===== */
#define TRNG_DAT_V_DATA_READY                   BIT(0)                                      /*!< Indicate at least one random number is available for user to read in data register TRNG_DAT. It updates upon reading the associated data register. - 0: Not available - 1: Available */
#define TRNG_DAT_V_PRE_READ_ST                  BIT(8)                                      /*!< Accumulative status of previous read data since last read to this register. It updates upon reading the associated data register. (This is a double-check measure. It may be ignored if user strictly sticks to the rule that poll on data readiness before read.) - 0: Valid. - 1: Invalid. At least one item of read data is invalid (zero value) since last read to this register. */
#define TRNG_DAT_V_PRE_READ_ST_OFS              8U                                          /*!< TRNG DAT V: PRE_READ_ST Bit Offset */
#define TRNG_DAT_V_PRE_READ_ST_VAL(regval)          (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TRNG DAT V: PRE_READ_ST Bit Value */  
 
 /* ===== TRNG DAT Register definition ===== */
#define TRNG_DAT_DATA                         BITS(0,31)                
 
 /* ===== TRNG RISCV Register definition ===== */
#define TRNG_RISCV_ENTROPY                      BITS(0,15)                
#define TRNG_RISCV_OPST                         BITS(30,31)                
#define TRNG_RISCV_OPST_BIST                         ((uint32_t)(0) << 30)                                                 /*!< BIST */
#define TRNG_RISCV_OPST_WAIT                         ((uint32_t)(1) << 30)                                                 /*!< WAIT */
#define TRNG_RISCV_OPST_ES16                         ((uint32_t)(2) << 30)                                                 /*!< ES16 */
#define TRNG_RISCV_OPST_DEAD                         ((uint32_t)(3) << 30)                                                 /*!< DEAD */

/**
  * @brief Check the TRNG riscv opst bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid opst bits.
  * @retval 1 This is a valid opst bits.
  */
#define IS_TRNG_RISCV_OPST(regval)                   (\
                                             ((regval) == TRNG_RISCV_OPST_BIST                ) || \
                                             ((regval) == TRNG_RISCV_OPST_WAIT                ) || \
                                             ((regval) == TRNG_RISCV_OPST_ES16                ) || \
                                             ((regval) == TRNG_RISCV_OPST_DEAD                )  \
                                                 )

 /* ===== TRNG INTEN Register definition ===== */
#define TRNG_INTEN_DATA_READY                   BIT(0)                                      /*!< Interrupt enable corresponding to raw interrupt. Refer to TRNG_INTSRC for more details */
#define TRNG_INTEN_DATA_READY_OFS               0U                                          /*!< TRNG INTEN: DATA_READY Bit Offset */
#define TRNG_INTEN_DATA_READY_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG INTEN: DATA_READY Bit Value */  
#define TRNG_INTEN_SW_IN_EMPTY                  BIT(1)                                      /*!< Interrupt enable corresponding to raw interrupt. Refer to TRNG_INTSRC for more details */
#define TRNG_INTEN_SW_IN_EMPTY_OFS              1U                                          /*!< TRNG INTEN: SW_IN_EMPTY Bit Offset */
#define TRNG_INTEN_SW_IN_EMPTY_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG INTEN: SW_IN_EMPTY Bit Value */  
#define TRNG_INTEN_HEALTH_ALERT                 BIT(4)                                      /*!< Interrupt enable corresponding to raw interrupt. Refer to TRNG_INTSRC for more details */
#define TRNG_INTEN_HEALTH_ALERT_OFS             4U                                          /*!< TRNG INTEN: HEALTH_ALERT Bit Offset */
#define TRNG_INTEN_HEALTH_ALERT_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TRNG INTEN: HEALTH_ALERT Bit Value */  
#define TRNG_INTEN_RECOV_ERR                    BIT(5)                                      /*!< Interrupt enable corresponding to raw interrupt. Refer to TRNG_INTSRC for more details */
#define TRNG_INTEN_RECOV_ERR_OFS                5U                                          /*!< TRNG INTEN: RECOV_ERR Bit Offset */
#define TRNG_INTEN_RECOV_ERR_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TRNG INTEN: RECOV_ERR Bit Value */  
#define TRNG_INTEN_FATAL_ERR                    BIT(6)                                      /*!< Interrupt enable corresponding to raw interrupt. Refer to TRNG_INTSRC for more details */
#define TRNG_INTEN_FATAL_ERR_OFS                6U                                          /*!< TRNG INTEN: FATAL_ERR Bit Offset */
#define TRNG_INTEN_FATAL_ERR_VAL(regval)            (BIT(6) & ((uint32_t)(regval) << 6))        /*!< TRNG INTEN: FATAL_ERR Bit Value */  
 
 /* ===== TRNG INTSRC Register definition ===== */
#define TRNG_INTSRC_DATA_READY                   BIT(0)                                      /*!< Raw interrupt of data readiness. Number of data in OFIFO has reach threshold and data is ready for user to read through register. Threshold register is TRNG_TIMER.data_ready_cnt_th. It is associated with data register TRNG_DAT_NF / TRNG_DAT / TRNG_DBG_DAT. */
#define TRNG_INTSRC_DATA_READY_OFS               0U                                          /*!< TRNG INTSRC: DATA_READY Bit Offset */
#define TRNG_INTSRC_DATA_READY_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG INTSRC: DATA_READY Bit Value */  
#define TRNG_INTSRC_SW_IN_EMPTY                  BIT(1)                                      /*!< Raw interrupt of software port data input. Software is allowed to write next data. It is associated with register TRNG_SWST.sw_in_empty. */
#define TRNG_INTSRC_SW_IN_EMPTY_OFS              1U                                          /*!< TRNG INTSRC: SW_IN_EMPTY Bit Offset */
#define TRNG_INTSRC_SW_IN_EMPTY_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG INTSRC: SW_IN_EMPTY Bit Value */  
#define TRNG_INTSRC_HEALTH_ALERT                 BIT(4)                                      /*!< Raw interrupt of health alert. It asserts when health test alert is signaled. (If this bit is triggered by an event, it has RO attribute. It can't be cleared by W1C and is cleared by stopping TRNG. If this bit is triggered by writing TRNG_INTSET, it has W1C attribute. It can be cleared by W1C.) */
#define TRNG_INTSRC_RECOV_ERR                    BIT(5)                                      /*!< Raw interrupt of recoverable error. It asserts when a bit in register TRNG_RECOV_ERR is set. */
#define TRNG_INTSRC_RECOV_ERR_OFS                5U                                          /*!< TRNG INTSRC: RECOV_ERR Bit Offset */
#define TRNG_INTSRC_RECOV_ERR_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TRNG INTSRC: RECOV_ERR Bit Value */  
#define TRNG_INTSRC_FATAL_ERR                    BIT(6)                                      /*!< Raw interrupt of fatal error (excluding health alert). It asserts when a bit in register TRNG_FATAL_ERR is set. (If this bit is triggered by an event, it has RO attribute. It can't be cleared by W1C and is cleared by stopping TRNG. If this bit is triggered by writing TRNG_INTSET, it has W1C attribute. It can be cleared by W1C.) */
 
 /* ===== TRNG INTST Register definition ===== */
#define TRNG_INTST_DATA_READY                   BIT(0)                                      /*!< Interrupt status corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTST_SW_IN_EMPTY                  BIT(1)                                      /*!< Interrupt status corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTST_HEALTH_ALERT                 BIT(4)                                      /*!< Interrupt status corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTST_RECOV_ERR                    BIT(5)                                      /*!< Interrupt status corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTST_FATAL_ERR                    BIT(6)                                      /*!< Interrupt status corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
 
 /* ===== TRNG INTSET Register definition ===== */
#define TRNG_INTSET_DATA_READY                   BIT(0)                                      /*!< Interrupt injection corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTSET_DATA_READY_OFS               0U                                          /*!< TRNG INTSET: DATA_READY Bit Offset */
#define TRNG_INTSET_DATA_READY_VAL(regval)           (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG INTSET: DATA_READY Bit Value */  
#define TRNG_INTSET_SW_IN_EMPTY                  BIT(1)                                      /*!< Interrupt injection corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTSET_SW_IN_EMPTY_OFS              1U                                          /*!< TRNG INTSET: SW_IN_EMPTY Bit Offset */
#define TRNG_INTSET_SW_IN_EMPTY_VAL(regval)          (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG INTSET: SW_IN_EMPTY Bit Value */  
#define TRNG_INTSET_HEALTH_ALERT                 BIT(4)                                      /*!< Interrupt injection corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTSET_HEALTH_ALERT_OFS             4U                                          /*!< TRNG INTSET: HEALTH_ALERT Bit Offset */
#define TRNG_INTSET_HEALTH_ALERT_VAL(regval)         (BIT(4) & ((uint32_t)(regval) << 4))        /*!< TRNG INTSET: HEALTH_ALERT Bit Value */  
#define TRNG_INTSET_RECOV_ERR                    BIT(5)                                      /*!< Interrupt injection corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTSET_RECOV_ERR_OFS                5U                                          /*!< TRNG INTSET: RECOV_ERR Bit Offset */
#define TRNG_INTSET_RECOV_ERR_VAL(regval)            (BIT(5) & ((uint32_t)(regval) << 5))        /*!< TRNG INTSET: RECOV_ERR Bit Value */  
#define TRNG_INTSET_FATAL_ERR                    BIT(6)                                      /*!< Interrupt injection corresponding to raw interrupt. Refer to register TRNG_INTSRC for more details */
#define TRNG_INTSET_FATAL_ERR_OFS                6U                                          /*!< TRNG INTSET: FATAL_ERR Bit Offset */
#define TRNG_INTSET_FATAL_ERR_VAL(regval)            (BIT(6) & ((uint32_t)(regval) << 6))        /*!< TRNG INTSET: FATAL_ERR Bit Value */  
 
 /* ===== TRNG DBG_DAT_V Register definition ===== */
#define TRNG_DBG_DAT_V_SRC_DAT_VLD                  BIT(2)                                      /*!< Indicate at least one new data is available for user to read in data register TRNG_DBG_DAT. It updates upon reading the associated data register. This is used in debug mode only. - 0: Not available - 1: Available */
#define TRNG_DBG_DAT_V_PRE_READ_ST_SRC              BIT(10)                                      /*!< Accumulative status of previous read data since last read to this register. It updates upon reading the associated data register. (This is a double-check measure. It may be ignored if user strictly sticks to the rule that poll on data readiness before read.) - 0: Valid. - 1: Invalid. At least one item of read data is invalid (zero value) since last read to this register. */
#define TRNG_DBG_DAT_V_PRE_READ_ST_SRC_OFS          10U                                          /*!< TRNG DBG DAT V: PRE_READ_ST_SRC Bit Offset */
#define TRNG_DBG_DAT_V_PRE_READ_ST_SRC_VAL(regval)      (BIT(10) & ((uint32_t)(regval) << 10))        /*!< TRNG DBG DAT V: PRE_READ_ST_SRC Bit Value */  
 
 /* ===== TRNG DBG_DAT Register definition ===== */
#define TRNG_DBG_DAT_SRC_DAT                      BITS(0,31)                
 
 /* ===== TRNG DBG_ST Register definition ===== */
#define TRNG_DBG_ST_POST_PROC_FSM                BITS(0,3)                
#define TRNG_DBG_ST_POST_PROC_FSM_ST_IDLE             ((uint32_t)(0) << 0)                                                /*!< ST_IDLE */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_SLEP             ((uint32_t)(1) << 0)                                                /*!< ST_SLEP */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_INIT             ((uint32_t)(2) << 0)                                                /*!< ST_INIT */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_WAKE             ((uint32_t)(3) << 0)                                                /*!< ST_WAKE */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_BGEN             ((uint32_t)(4) << 0)                                                /*!< ST_BGEN */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_RGEN             ((uint32_t)(5) << 0)                                                /*!< ST_RGEN */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_STARTUP             ((uint32_t)(10) << 0)                                                /*!< ST_STARTUP */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_ALRT             ((uint32_t)(11) << 0)                                                /*!< ST_ALRT */
#define TRNG_DBG_ST_POST_PROC_FSM_ST_FERR             ((uint32_t)(12) << 0)                                                /*!< ST_FERR */

/**
  * @brief Check the TRNG dbg_st post_proc_fsm bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid post_proc_fsm bits.
  * @retval 1 This is a valid post_proc_fsm bits.
  */
#define IS_TRNG_DBG_ST_POST_PROC_FSM(regval)          (\
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_IDLE             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_SLEP             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_INIT             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_WAKE             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_BGEN             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_RGEN             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_STARTUP          ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_ALRT             ) || \
                                    ((regval) == TRNG_DBG_ST_POST_PROC_FSM_ST_FERR             )  \
                                                 )

#define TRNG_DBG_ST_COND_FSM                     BITS(4,7)                
#define TRNG_DBG_ST_BCDF_FSM                     BITS(8,11)                
#define TRNG_DBG_ST_HT_FSM_FIPS                  BITS(12,13)                
#define TRNG_DBG_ST_HT_FSM_FIPS_ST_OVCA               ((uint32_t)(0) << 12)                                                /*!< ST_OVCA */
#define TRNG_DBG_ST_HT_FSM_FIPS_ST_SUNY               ((uint32_t)(1) << 12)                                                /*!< ST_SUNY */
#define TRNG_DBG_ST_HT_FSM_FIPS_ST_ALRT               ((uint32_t)(2) << 12)                                                /*!< ST_ALRT */

/**
  * @brief Check the TRNG dbg_st ht_fsm_fips bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid ht_fsm_fips bits.
  * @retval 1 This is a valid ht_fsm_fips bits.
  */
#define IS_TRNG_DBG_ST_HT_FSM_FIPS(regval)            (\
                                      ((regval) == TRNG_DBG_ST_HT_FSM_FIPS_ST_OVCA             ) || \
                                      ((regval) == TRNG_DBG_ST_HT_FSM_FIPS_ST_SUNY             ) || \
                                      ((regval) == TRNG_DBG_ST_HT_FSM_FIPS_ST_ALRT             )  \
                                                 )

#define TRNG_DBG_ST_HT_FSM_AIS                   BITS(14,15)                
 
 /* ===== TRNG DBG_HT_ST Register definition ===== */
#define TRNG_DBG_HT_ST_BTPH_ATTEMPT                 BITS(24,27)                
 
 /* ===== TRNG DBG_HT_ST_FIPS Register definition ===== */
#define TRNG_DBG_HT_ST_FIPS_WIN_STAY_OVERCAST_FIPS         BITS(0,3)                
#define TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS             BITS(8,15)                
#define TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS_RSLT_SUCC             ((uint32_t)(0) << 8)                                        /*!< RSLT_SUCC */
#define TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS_RSLT_FAIL             ((uint32_t)(1) << 8)                                        /*!< RSLT_FAIL */

/**
  * @brief Check the TRNG dbg_ht_st_fips result_fail_fips bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid result_fail_fips bits.
  * @retval 1 This is a valid result_fail_fips bits.
  */
#define IS_TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS(regval)       (\
                                 ((regval) == TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS_RSLT_SUCC           ) || \
                                 ((regval) == TRNG_DBG_HT_ST_FIPS_RESULT_FAIL_FIPS_RSLT_FAIL           )  \
                                                 )

#define TRNG_DBG_HT_ST_FIPS_WIN_CNT_FIPS                 BITS(16,23)                
 
 /* ===== TRNG DBG_HT_ST_AIS Register definition ===== */
#define TRNG_DBG_HT_ST_AIS_WIN_STAY_OVERCAST_AIS         BITS(0,3)                
#define TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS              BITS(8,15)                
#define TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS_RSLT_SUCC             ((uint32_t)(0) << 8)                                         /*!< RSLT_SUCC */
#define TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS_RSLT_FAIL             ((uint32_t)(1) << 8)                                         /*!< RSLT_FAIL */

/**
  * @brief Check the TRNG dbg_ht_st_ais result_fail_ais bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid result_fail_ais bits.
  * @retval 1 This is a valid result_fail_ais bits.
  */
#define IS_TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS(regval)        (\
                                  ((regval) == TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS_RSLT_SUCC           ) || \
                                  ((regval) == TRNG_DBG_HT_ST_AIS_RESULT_FAIL_AIS_RSLT_FAIL           )  \
                                                 )

#define TRNG_DBG_HT_ST_AIS_WIN_CNT_AIS                  BITS(16,23)                
 
 /* ===== TRNG DBG_CTRL Register definition ===== */
#define TRNG_DBG_CTRL_STARTUP_TEST_DIS             BIT(0)                                      /*!< Startup test disable. It is valid in debug mode only. - 0: Startup test is enabled - 1: Startup test is disabled */
#define TRNG_DBG_CTRL_STARTUP_TEST_DIS_OFS         0U                                          /*!< TRNG DBG CTRL: STARTUP_TEST_DIS Bit Offset */
#define TRNG_DBG_CTRL_STARTUP_TEST_DIS_VAL(regval)     (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG DBG CTRL: STARTUP_TEST_DIS Bit Value */  
#define TRNG_DBG_CTRL_INJ_ERR_EN                   BIT(3)                                      /*!< Enable inj_err_code. - 0: Disable - 1: Enable */
#define TRNG_DBG_CTRL_INJ_ERR_EN_OFS               3U                                          /*!< TRNG DBG CTRL: INJ_ERR_EN Bit Offset */
#define TRNG_DBG_CTRL_INJ_ERR_EN_VAL(regval)           (BIT(3) & ((uint32_t)(regval) << 3))        /*!< TRNG DBG CTRL: INJ_ERR_EN Bit Value */  
#define TRNG_DBG_CTRL_INJ_ERR_CODE_MASK            BITS(4,9)                                   /*!< TRNG DBG CTRL: INJ_ERR_CODE Bit Mask */  
#define TRNG_DBG_CTRL_INJ_ERR_CODE_OFS             4U                                          /*!< TRNG DBG CTRL: INJ_ERR_CODE Bit Offset */
#define TRNG_DBG_CTRL_INJ_ERR_CODE(regval)         (BITS(4,9) & ((uint32_t)(regval) << 4))        /*!< TRNG DBG CTRL: INJ_ERR_CODE Bit Value */  
 
 /* ===== TRNG DBG_HTINJ_FIPS Register definition ===== */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_EN_FIPS                 BIT(0)                                      /*!< Error injection enable. It works even when all tests in test suite are not enabled. - 0: Disable - 1: Enable */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_EN_FIPS_OFS             0U                                          /*!< TRNG DBG HTINJ FIPS: HTEJ_EN_FIPS Bit Offset */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_EN_FIPS_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG DBG HTINJ FIPS: HTEJ_EN_FIPS Bit Value */  
#define TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS               BIT(1)                                      /*!< Its read value together with htej_en_fips forms status of the injection process; that is, status htej_st_fips[1:0] = {htej_st_1_fips, htej_en_fips}. - 2'd0: STI_IDLE: STI_IDLE. Idle state. - 2'd1: STI_WAIT: STI_WAIT. Wait for result of the first window to be altered. - 2'd2: STI_INJ: ST_INJ. Injection is ongoing. */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_IDLE             ((uint32_t)(0) << 1)                                        /*!< STI_IDLE */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_WAIT             ((uint32_t)(1) << 1)                                        /*!< STI_WAIT */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_INJ             ((uint32_t)(2) << 1)                                        /*!< STI_INJ */

/**
  * @brief Check the TRNG dbg_htej_fips htej_st_1_fips bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid htej_st_1_fips bit.
  * @retval 1 This is a valid htej_st_1_fips bit.
  */
#define IS_TRNG_DBG_HTEJ_FIPS_HTEJ_ST_1_FIPS(regval)         (\
                                   ((regval) == TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_IDLE            ) || \
                                   ((regval) == TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_WAIT            ) || \
                                   ((regval) == TRNG_DBG_HTINJ_FIPS_HTEJ_ST_1_FIPS_STI_INJ             )  \
                                                 )

#define TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS               BIT(2)                                      /*!< Specify the way of injection. - 1'd0: HTEJ_NOW: HTEJ_NOW. Begin injection right now, i.e., alter results from the current window. - 1'd1: HTEJ_ALN: HTEJ_ALN. Don't begin injection until aligned to window with win_cnt[3:0]=0, i.e., alter results from the neatest window with win_cnt[3:0]=0. */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_OFS           2U                                          /*!< TRNG DBG HTINJ FIPS: HTEJ_MODE_FIPS Bit Offset */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_VAL(regval)       (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TRNG DBG HTINJ FIPS: HTEJ_MODE_FIPS Bit Value */  
#define TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_HTEJ_NOW             0x0UL                                      /*!< HTEJ_NOW */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_HTEJ_ALN             BIT(2)                                                   /*!< HTEJ_ALN */

/**
  * @brief Check the TRNG dbg_htej_fips htej_mode_fips bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid htej_mode_fips bit.
  * @retval 1 This is a valid htej_mode_fips bit.
  */
#define IS_TRNG_DBG_HTEJ_FIPS_HTEJ_MODE_FIPS(regval)         (\
                                   ((regval) == TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_HTEJ_NOW            ) || \
                                   ((regval) == TRNG_DBG_HTINJ_FIPS_HTEJ_MODE_FIPS_HTEJ_ALN            )  \
                                                 )

#define TRNG_DBG_HTINJ_FIPS_HTEJ_LEN_FIPS_MASK           BITS(4,7)                                   /*!< TRNG DBG HTINJ FIPS: HTEJ_LEN_FIPS Bit Mask */  
#define TRNG_DBG_HTINJ_FIPS_HTEJ_LEN_FIPS_OFS            4U                                          /*!< TRNG DBG HTINJ FIPS: HTEJ_LEN_FIPS Bit Offset */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_LEN_FIPS(regval)        (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TRNG DBG HTINJ FIPS: HTEJ_LEN_FIPS Bit Value */  
#define TRNG_DBG_HTINJ_FIPS_HTEJ_IDX_FIPS                BITS(8,11)                
#define TRNG_DBG_HTINJ_FIPS_HTEJ_VEC_FIPS_MASK           BITS(16,31)                                   /*!< TRNG DBG HTINJ FIPS: HTEJ_VEC_FIPS Bit Mask */  
#define TRNG_DBG_HTINJ_FIPS_HTEJ_VEC_FIPS_OFS            16U                                          /*!< TRNG DBG HTINJ FIPS: HTEJ_VEC_FIPS Bit Offset */
#define TRNG_DBG_HTINJ_FIPS_HTEJ_VEC_FIPS(regval)        (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< TRNG DBG HTINJ FIPS: HTEJ_VEC_FIPS Bit Value */  
 
 /* ===== TRNG DBG_HTINJ_AIS Register definition ===== */
#define TRNG_DBG_HTINJ_AIS_HTEJ_EN_AIS                  BIT(0)                                      /*!< Refer to TRNG_DBG_HTEJ_FIPS for usage. */
#define TRNG_DBG_HTINJ_AIS_HTEJ_EN_AIS_OFS              0U                                          /*!< TRNG DBG HTINJ AIS: HTEJ_EN_AIS Bit Offset */
#define TRNG_DBG_HTINJ_AIS_HTEJ_EN_AIS_VAL(regval)          (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG DBG HTINJ AIS: HTEJ_EN_AIS Bit Value */  
#define TRNG_DBG_HTINJ_AIS_HTEJ_ST_1_AIS                BIT(1)                                      /*!< Refer to TRNG_DBG_HTEJ_FIPS for usage. */
#define TRNG_DBG_HTINJ_AIS_HTEJ_MODE_AIS                BIT(2)                                      /*!< Refer to TRNG_DBG_HTEJ_FIPS for usage. */
#define TRNG_DBG_HTINJ_AIS_HTEJ_MODE_AIS_OFS            2U                                          /*!< TRNG DBG HTINJ AIS: HTEJ_MODE_AIS Bit Offset */
#define TRNG_DBG_HTINJ_AIS_HTEJ_MODE_AIS_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2))        /*!< TRNG DBG HTINJ AIS: HTEJ_MODE_AIS Bit Value */  
#define TRNG_DBG_HTINJ_AIS_HTEJ_LEN_AIS_MASK            BITS(4,7)                                   /*!< TRNG DBG HTINJ AIS: HTEJ_LEN_AIS Bit Mask */  
#define TRNG_DBG_HTINJ_AIS_HTEJ_LEN_AIS_OFS             4U                                          /*!< TRNG DBG HTINJ AIS: HTEJ_LEN_AIS Bit Offset */
#define TRNG_DBG_HTINJ_AIS_HTEJ_LEN_AIS(regval)         (BITS(4,7) & ((uint32_t)(regval) << 4))        /*!< TRNG DBG HTINJ AIS: HTEJ_LEN_AIS Bit Value */  
#define TRNG_DBG_HTINJ_AIS_HTEJ_IDX_AIS                 BITS(8,11)                
#define TRNG_DBG_HTINJ_AIS_HTEJ_VEC_AIS_MASK            BITS(16,31)                                   /*!< TRNG DBG HTINJ AIS: HTEJ_VEC_AIS Bit Mask */  
#define TRNG_DBG_HTINJ_AIS_HTEJ_VEC_AIS_OFS             16U                                          /*!< TRNG DBG HTINJ AIS: HTEJ_VEC_AIS Bit Offset */
#define TRNG_DBG_HTINJ_AIS_HTEJ_VEC_AIS(regval)         (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< TRNG DBG HTINJ AIS: HTEJ_VEC_AIS Bit Value */  
 
 /* ===== TRNG HT_CTRL Register definition ===== */
#define TRNG_HT_CTRL_TEST_REPCNT_EN               BIT(0)                                      /*!< Repetition count health test enable */
#define TRNG_HT_CTRL_TEST_REPCNT_EN_OFS           0U                                          /*!< TRNG HT CTRL: TEST_REPCNT_EN Bit Offset */
#define TRNG_HT_CTRL_TEST_REPCNT_EN_VAL(regval)       (BIT(0) & ((uint32_t)(regval) << 0))        /*!< TRNG HT CTRL: TEST_REPCNT_EN Bit Value */  
#define TRNG_HT_CTRL_TEST_ADPPRP_EN               BIT(1)                                      /*!< Adaptive proportion health test enable */
#define TRNG_HT_CTRL_TEST_ADPPRP_EN_OFS           1U                                          /*!< TRNG HT CTRL: TEST_ADPPRP_EN Bit Offset */
#define TRNG_HT_CTRL_TEST_ADPPRP_EN_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1))        /*!< TRNG HT CTRL: TEST_ADPPRP_EN Bit Value */  
#define TRNG_HT_CTRL_TEST_MONBIT_EN               BIT(8)                                      /*!< Monobit health test enable */
#define TRNG_HT_CTRL_TEST_MONBIT_EN_OFS           8U                                          /*!< TRNG HT CTRL: TEST_MONBIT_EN Bit Offset */
#define TRNG_HT_CTRL_TEST_MONBIT_EN_VAL(regval)       (BIT(8) & ((uint32_t)(regval) << 8))        /*!< TRNG HT CTRL: TEST_MONBIT_EN Bit Value */  
#define TRNG_HT_CTRL_TEST_RUNS_EN                 BIT(9)                                      /*!< Runs health test enable */
#define TRNG_HT_CTRL_TEST_RUNS_EN_OFS             9U                                          /*!< TRNG HT CTRL: TEST_RUNS_EN Bit Offset */
#define TRNG_HT_CTRL_TEST_RUNS_EN_VAL(regval)         (BIT(9) & ((uint32_t)(regval) << 9))        /*!< TRNG HT CTRL: TEST_RUNS_EN Bit Value */  
#define TRNG_HT_CTRL_TEST_POKER_EN                BIT(10)                                      /*!< Poker health test enable */
#define TRNG_HT_CTRL_TEST_POKER_EN_OFS            10U                                          /*!< TRNG HT CTRL: TEST_POKER_EN Bit Offset */
#define TRNG_HT_CTRL_TEST_POKER_EN_VAL(regval)        (BIT(10) & ((uint32_t)(regval) << 10))        /*!< TRNG HT CTRL: TEST_POKER_EN Bit Value */  
#define TRNG_HT_CTRL_TEST_SCOPE                   BIT(12)                                      /*!< Specify the scope of health tests and thresholds - 1'd0: SCOPE_LINE: SCOPE_LINE. Test is performed on individual line and threshold is applied to individual line - 1'd1: SCOPE_AGGG: SCOPE_AGGG. Test is performed on all lines collectively and threshold is applied to all lines collectively. */
#define TRNG_HT_CTRL_TEST_SCOPE_OFS               12U                                          /*!< TRNG HT CTRL: TEST_SCOPE Bit Offset */
#define TRNG_HT_CTRL_TEST_SCOPE_VAL(regval)           (BIT(12) & ((uint32_t)(regval) << 12))        /*!< TRNG HT CTRL: TEST_SCOPE Bit Value */  
#define TRNG_HT_CTRL_TEST_SCOPE_SCOPE_LINE             0x0UL                                             /*!< SCOPE_LINE */
#define TRNG_HT_CTRL_TEST_SCOPE_SCOPE_AGGG             BIT(12)                                                  /*!< SCOPE_AGGG */

/**
  * @brief Check the TRNG ht_ctrl test_scope bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid test_scope bit.
  * @retval 1 This is a valid test_scope bit.
  */
#define IS_TRNG_HT_CTRL_TEST_SCOPE(regval)             (\
                                       ((regval) == TRNG_HT_CTRL_TEST_SCOPE_SCOPE_LINE          ) || \
                                       ((regval) == TRNG_HT_CTRL_TEST_SCOPE_SCOPE_AGGG          )  \
                                                 )

#define TRNG_HT_CTRL_FAIL2ALERT_TH_MASK           BITS(16,18)                                   /*!< TRNG HT CTRL: FAIL2ALERT_TH Bit Mask */  
#define TRNG_HT_CTRL_FAIL2ALERT_TH_OFS            16U                                          /*!< TRNG HT CTRL: FAIL2ALERT_TH Bit Offset */
#define TRNG_HT_CTRL_FAIL2ALERT_TH(regval)        (BITS(16,18) & ((uint32_t)(regval) << 16))        /*!< TRNG HT CTRL: FAIL2ALERT_TH Bit Value */  
 
 /* ===== TRNG BTPHDLEN Register definition ===== */
#define TRNG_BTPHDLEN_DATA_LEN_BTPH_MASK           BITS(16,21)                                   /*!< TRNG BTPHDLEN: DATA_LEN_BTPH Bit Mask */  
#define TRNG_BTPHDLEN_DATA_LEN_BTPH_OFS            16U                                          /*!< TRNG BTPHDLEN: DATA_LEN_BTPH Bit Offset */
#define TRNG_BTPHDLEN_DATA_LEN_BTPH(regval)        (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< TRNG BTPHDLEN: DATA_LEN_BTPH Bit Value */  
 
 /* ===== TRNG HT_WIN Register definition ===== */
#define TRNG_HT_WIN_WIN_FIPS_MASK                BITS(0,15)                                   /*!< TRNG HT WIN: WIN_FIPS Bit Mask */  
#define TRNG_HT_WIN_WIN_FIPS_OFS                 0U                                          /*!< TRNG HT WIN: WIN_FIPS Bit Offset */
#define TRNG_HT_WIN_WIN_FIPS(regval)             (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< TRNG HT WIN: WIN_FIPS Bit Value */  
#define TRNG_HT_WIN_WIN_AIS_MASK                 BITS(16,31)                                   /*!< TRNG HT WIN: WIN_AIS Bit Mask */  
#define TRNG_HT_WIN_WIN_AIS_OFS                  16U                                          /*!< TRNG HT WIN: WIN_AIS Bit Offset */
#define TRNG_HT_WIN_WIN_AIS(regval)              (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< TRNG HT WIN: WIN_AIS Bit Value */  
 
 /* ===== TRNG HTTH_REPCNT Register definition ===== */
#define TRNG_HTTH_REPCNT_REPCNT_TH_MASK               BITS(16,21)                                   /*!< TRNG HTTH REPCNT: REPCNT_TH Bit Mask */  
#define TRNG_HTTH_REPCNT_REPCNT_TH_OFS                16U                                          /*!< TRNG HTTH REPCNT: REPCNT_TH Bit Offset */
#define TRNG_HTTH_REPCNT_REPCNT_TH(regval)            (BITS(16,21) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH REPCNT: REPCNT_TH Bit Value */  
 
 /* ===== TRNG HTTHLO_ADPPRP Register definition ===== */
#define TRNG_HTTHLO_ADPPRP_ADPPRP_TH_LO_MASK            BITS(12,28)                                   /*!< TRNG HTTHLO ADPPRP: ADPPRP_TH_LO Bit Mask */  
#define TRNG_HTTHLO_ADPPRP_ADPPRP_TH_LO_OFS             12U                                          /*!< TRNG HTTHLO ADPPRP: ADPPRP_TH_LO Bit Offset */
#define TRNG_HTTHLO_ADPPRP_ADPPRP_TH_LO(regval)         (BITS(12,28) & ((uint32_t)(regval) << 12))        /*!< TRNG HTTHLO ADPPRP: ADPPRP_TH_LO Bit Value */  
 
 /* ===== TRNG HTTHHI_ADPPRP Register definition ===== */
#define TRNG_HTTHHI_ADPPRP_ADPPRP_TH_HI_MASK            BITS(12,29)                                   /*!< TRNG HTTHHI ADPPRP: ADPPRP_TH_HI Bit Mask */  
#define TRNG_HTTHHI_ADPPRP_ADPPRP_TH_HI_OFS             12U                                          /*!< TRNG HTTHHI ADPPRP: ADPPRP_TH_HI Bit Offset */
#define TRNG_HTTHHI_ADPPRP_ADPPRP_TH_HI(regval)         (BITS(12,29) & ((uint32_t)(regval) << 12))        /*!< TRNG HTTHHI ADPPRP: ADPPRP_TH_HI Bit Value */  
 
 /* ===== TRNG HTTHLO_MONBIT Register definition ===== */
#define TRNG_HTTHLO_MONBIT_MONBIT_TH_LO_MASK            BITS(12,28)                                   /*!< TRNG HTTHLO MONBIT: MONBIT_TH_LO Bit Mask */  
#define TRNG_HTTHLO_MONBIT_MONBIT_TH_LO_OFS             12U                                          /*!< TRNG HTTHLO MONBIT: MONBIT_TH_LO Bit Offset */
#define TRNG_HTTHLO_MONBIT_MONBIT_TH_LO(regval)         (BITS(12,28) & ((uint32_t)(regval) << 12))        /*!< TRNG HTTHLO MONBIT: MONBIT_TH_LO Bit Value */  
 
 /* ===== TRNG HTTHHI_MONBIT Register definition ===== */
#define TRNG_HTTHHI_MONBIT_MONBIT_TH_HI_MASK            BITS(12,29)                                   /*!< TRNG HTTHHI MONBIT: MONBIT_TH_HI Bit Mask */  
#define TRNG_HTTHHI_MONBIT_MONBIT_TH_HI_OFS             12U                                          /*!< TRNG HTTHHI MONBIT: MONBIT_TH_HI Bit Offset */
#define TRNG_HTTHHI_MONBIT_MONBIT_TH_HI(regval)         (BITS(12,29) & ((uint32_t)(regval) << 12))        /*!< TRNG HTTHHI MONBIT: MONBIT_TH_HI Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_1 Register definition ===== */
#define TRNG_HTTH_RUNS_1_RUNS_TH_LO_1_MASK            BITS(0,15)                                   /*!< TRNG HTTH RUNS 1: RUNS_TH_LO_1 Bit Mask */  
#define TRNG_HTTH_RUNS_1_RUNS_TH_LO_1_OFS             0U                                          /*!< TRNG HTTH RUNS 1: RUNS_TH_LO_1 Bit Offset */
#define TRNG_HTTH_RUNS_1_RUNS_TH_LO_1(regval)         (BITS(0,15) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 1: RUNS_TH_LO_1 Bit Value */  
#define TRNG_HTTH_RUNS_1_RUNS_TH_HI_1_MASK            BITS(16,31)                                   /*!< TRNG HTTH RUNS 1: RUNS_TH_HI_1 Bit Mask */  
#define TRNG_HTTH_RUNS_1_RUNS_TH_HI_1_OFS             16U                                          /*!< TRNG HTTH RUNS 1: RUNS_TH_HI_1 Bit Offset */
#define TRNG_HTTH_RUNS_1_RUNS_TH_HI_1(regval)         (BITS(16,31) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 1: RUNS_TH_HI_1 Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_2 Register definition ===== */
#define TRNG_HTTH_RUNS_2_RUNS_TH_LO_2_MASK            BITS(0,14)                                   /*!< TRNG HTTH RUNS 2: RUNS_TH_LO_2 Bit Mask */  
#define TRNG_HTTH_RUNS_2_RUNS_TH_LO_2_OFS             0U                                          /*!< TRNG HTTH RUNS 2: RUNS_TH_LO_2 Bit Offset */
#define TRNG_HTTH_RUNS_2_RUNS_TH_LO_2(regval)         (BITS(0,14) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 2: RUNS_TH_LO_2 Bit Value */  
#define TRNG_HTTH_RUNS_2_RUNS_TH_HI_2_MASK            BITS(16,30)                                   /*!< TRNG HTTH RUNS 2: RUNS_TH_HI_2 Bit Mask */  
#define TRNG_HTTH_RUNS_2_RUNS_TH_HI_2_OFS             16U                                          /*!< TRNG HTTH RUNS 2: RUNS_TH_HI_2 Bit Offset */
#define TRNG_HTTH_RUNS_2_RUNS_TH_HI_2(regval)         (BITS(16,30) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 2: RUNS_TH_HI_2 Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_3 Register definition ===== */
#define TRNG_HTTH_RUNS_3_RUNS_TH_LO_3_MASK            BITS(0,13)                                   /*!< TRNG HTTH RUNS 3: RUNS_TH_LO_3 Bit Mask */  
#define TRNG_HTTH_RUNS_3_RUNS_TH_LO_3_OFS             0U                                          /*!< TRNG HTTH RUNS 3: RUNS_TH_LO_3 Bit Offset */
#define TRNG_HTTH_RUNS_3_RUNS_TH_LO_3(regval)         (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 3: RUNS_TH_LO_3 Bit Value */  
#define TRNG_HTTH_RUNS_3_RUNS_TH_HI_3_MASK            BITS(16,29)                                   /*!< TRNG HTTH RUNS 3: RUNS_TH_HI_3 Bit Mask */  
#define TRNG_HTTH_RUNS_3_RUNS_TH_HI_3_OFS             16U                                          /*!< TRNG HTTH RUNS 3: RUNS_TH_HI_3 Bit Offset */
#define TRNG_HTTH_RUNS_3_RUNS_TH_HI_3(regval)         (BITS(16,29) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 3: RUNS_TH_HI_3 Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_4 Register definition ===== */
#define TRNG_HTTH_RUNS_4_RUNS_TH_LO_4_MASK            BITS(0,12)                                   /*!< TRNG HTTH RUNS 4: RUNS_TH_LO_4 Bit Mask */  
#define TRNG_HTTH_RUNS_4_RUNS_TH_LO_4_OFS             0U                                          /*!< TRNG HTTH RUNS 4: RUNS_TH_LO_4 Bit Offset */
#define TRNG_HTTH_RUNS_4_RUNS_TH_LO_4(regval)         (BITS(0,12) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 4: RUNS_TH_LO_4 Bit Value */  
#define TRNG_HTTH_RUNS_4_RUNS_TH_HI_4_MASK            BITS(16,28)                                   /*!< TRNG HTTH RUNS 4: RUNS_TH_HI_4 Bit Mask */  
#define TRNG_HTTH_RUNS_4_RUNS_TH_HI_4_OFS             16U                                          /*!< TRNG HTTH RUNS 4: RUNS_TH_HI_4 Bit Offset */
#define TRNG_HTTH_RUNS_4_RUNS_TH_HI_4(regval)         (BITS(16,28) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 4: RUNS_TH_HI_4 Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_5 Register definition ===== */
#define TRNG_HTTH_RUNS_5_RUNS_TH_LO_5_MASK            BITS(0,11)                                   /*!< TRNG HTTH RUNS 5: RUNS_TH_LO_5 Bit Mask */  
#define TRNG_HTTH_RUNS_5_RUNS_TH_LO_5_OFS             0U                                          /*!< TRNG HTTH RUNS 5: RUNS_TH_LO_5 Bit Offset */
#define TRNG_HTTH_RUNS_5_RUNS_TH_LO_5(regval)         (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 5: RUNS_TH_LO_5 Bit Value */  
#define TRNG_HTTH_RUNS_5_RUNS_TH_HI_5_MASK            BITS(16,27)                                   /*!< TRNG HTTH RUNS 5: RUNS_TH_HI_5 Bit Mask */  
#define TRNG_HTTH_RUNS_5_RUNS_TH_HI_5_OFS             16U                                          /*!< TRNG HTTH RUNS 5: RUNS_TH_HI_5 Bit Offset */
#define TRNG_HTTH_RUNS_5_RUNS_TH_HI_5(regval)         (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 5: RUNS_TH_HI_5 Bit Value */  
 
 /* ===== TRNG HTTH_RUNS_6 Register definition ===== */
#define TRNG_HTTH_RUNS_6_RUNS_TH_LO_6_MASK            BITS(0,11)                                   /*!< TRNG HTTH RUNS 6: RUNS_TH_LO_6 Bit Mask */  
#define TRNG_HTTH_RUNS_6_RUNS_TH_LO_6_OFS             0U                                          /*!< TRNG HTTH RUNS 6: RUNS_TH_LO_6 Bit Offset */
#define TRNG_HTTH_RUNS_6_RUNS_TH_LO_6(regval)         (BITS(0,11) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTH RUNS 6: RUNS_TH_LO_6 Bit Value */  
#define TRNG_HTTH_RUNS_6_RUNS_TH_HI_6_MASK            BITS(16,27)                                   /*!< TRNG HTTH RUNS 6: RUNS_TH_HI_6 Bit Mask */  
#define TRNG_HTTH_RUNS_6_RUNS_TH_HI_6_OFS             16U                                          /*!< TRNG HTTH RUNS 6: RUNS_TH_HI_6 Bit Offset */
#define TRNG_HTTH_RUNS_6_RUNS_TH_HI_6(regval)         (BITS(16,27) & ((uint32_t)(regval) << 16))        /*!< TRNG HTTH RUNS 6: RUNS_TH_HI_6 Bit Value */  
 
 /* ===== TRNG HTTHLO_POKER Register definition ===== */
#define TRNG_HTTHLO_POKER_POKER_TH_LO_MASK             BITS(0,28)                                   /*!< TRNG HTTHLO POKER: POKER_TH_LO Bit Mask */  
#define TRNG_HTTHLO_POKER_POKER_TH_LO_OFS              0U                                          /*!< TRNG HTTHLO POKER: POKER_TH_LO Bit Offset */
#define TRNG_HTTHLO_POKER_POKER_TH_LO(regval)          (BITS(0,28) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTHLO POKER: POKER_TH_LO Bit Value */  
 
 /* ===== TRNG HTTHHI_POKER Register definition ===== */
#define TRNG_HTTHHI_POKER_POKER_TH_HI_MASK             BITS(0,28)                                   /*!< TRNG HTTHHI POKER: POKER_TH_HI Bit Mask */  
#define TRNG_HTTHHI_POKER_POKER_TH_HI_OFS              0U                                          /*!< TRNG HTTHHI POKER: POKER_TH_HI Bit Offset */
#define TRNG_HTTHHI_POKER_POKER_TH_HI(regval)          (BITS(0,28) & ((uint32_t)(regval) << 0))        /*!< TRNG HTTHHI POKER: POKER_TH_HI Bit Value */  

/* Configuration function *****************************************************/
/**
* @brief  Init the TRNG configuration and work mode.
* 
* @param  trng the struct of TRNG peripheral
* @param  TRNG_InitStruct point to TRNG_InitTypeDef struct
*/
void trng_init(TRNG_TypeDef* trng, TRNG_InitTypeDef* TRNG_InitStruct);

/**
* @brief  Enables or disables the TRNG FUNCTION.
* 
* @param  trng the struct of TRNG peripheral
* @param  Trng_Fun TRNG FUNCTIONS.
*         This parameter can be any combination of the following values:
*            @arg TRNG_CTRL_EN: trng enable
*            @arg TRNG_CTRL_BOOT_PH_EN: boot phase enable
*            @arg TRNG_CTRL_DBG_MODE_EN: debug mode enable
*            @arg TRNG_CTRL_RAW_SEL: software port as raw data source
*            @arg TRNG_CTRL_STOP_OUTPUT: block OFIFO output
*            @arg TRNG_CTRL_STOP_EXT_INF: block OFIFO output to external interface
* @param  NewState new state of the TRNG FUNCTION.
*          This parameter can be: ENABLE or DISABLE.
*/
void trng_cmd(TRNG_TypeDef* trng, uint8_t Trng_Fun, ControlStatus NewState);

/**
* @brief  Enables or disables the TRNG Health Test.
* 
* @param  trng the struct of TRNG peripheral
* @param  Trng_Fun TRNG FUNCTIONS.
*         This parameter can be any combination of the following values:
*            @arg TRNG_HT_CTRL_TEST_REPCNT_EN: Repetition count health test enable enable
*            @arg TRNG_HT_CTRL_TEST_ADPPRP_EN: Adaptive proportion health test 
*            @arg TRNG_HT_CTRL_TEST_MONBIT_EN: Monobit health test enable
*            @arg TRNG_HT_CTRL_TEST_RUNS_EN: Runs health test enable
*            @arg TRNG_HT_CTRL_TEST_POKER_EN: Poker health test enable
* @param  NewState new state of the TRNG FUNCTION.
*          This parameter can be: ENABLE or DISABLE.
*/
void trng_health_cmd(TRNG_TypeDef* trng, uint32_t Trng_Fun, ControlStatus NewState);

/**
* @brief  Read the status of the source_ind field.
* 
* @param  trng the struct of TRNG peripheral
* @return the value of source_ind.
*/
uint8_t trng_noi_src0_stats(TRNG_TypeDef* trng);			


/* Interrupt Configuration function *****************************************************/
/**
* @brief  Enable or disable the four interrupt function.
* 
* @param  trng the struct of TRNG peripheral			
* @param  NewState
*           This parameter can be: 
*             @arg ENABLE: enable interrupt. 
*             @arg DISABLE: disable interrupt.
* @param  Trng_Int_Src
*           This parameter can be: 
*             @arg TRNG_INTEN_BUF_NOT_EMPTY: output buffer not empty interrupt. 
*             @arg TRNG_INTEN_BUF_FULL: output buffer full interrupt.
*             @arg TRNG_INTEN_HEALTH_0: health0 error interpupt.
*             @arg TRNG_INTEN_HEALTH_1: health1 error interpupt.
*/
void trng_it_config(TRNG_TypeDef* trng, ControlStatus NewState, uint8_t Trng_Int_Src);

/**
* @brief  Clear the interrupt statue bit.	
* 
* @param  trng the struct of TRNG peripheral		
* @param  Trng_Int_Src
*           This parameter can be: 
*             @arg TRNG_INTSRC_BUF_NOT_EMPTY: output buffer not empty interrupt. 
*             @arg TRNG_INTSRC_BUF_FULL: output buffer full interrupt.
*             @arg TRNG_INTSRC_HEALTH_0: health0 error interpupt.
*             @arg TRNG_INTSRC_HEALTH_1: health1 error interpupt.
*/
void trng_clear_it_pending_bit(TRNG_TypeDef* trng, uint8_t Trng_Int_Src);

/**
* @brief  Get the interrupt statue bits.
* 
* @param  trng the struct of TRNG peripheral			
* @return The value of interrupt statue bits
*/
uint8_t trng_get_it_status(TRNG_TypeDef* trng);

/**
* @brief  Launch an interrupt.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Int_Src specifies the interrupt to launch
*           This parameter can be: 
*             @arg TRNG_INTSET_BUF_NOT_EMPTY: output buffer not empty interrupt. 
*             @arg TRNG_INTSET_BUF_FULL: output buffer full interrupt.
*             @arg TRNG_INTSET_HEALTH_0: health0 error interpupt.
*             @arg TRNG_INTSET_HEALTH_1: health1 error interpupt.
*/
void trng_int_lan(TRNG_TypeDef* trng, uint8_t Trng_Int_Src);

/**
* @brief  Clear the set bit after launch an interrupt.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Int_Src specifies the interrupt to clear
*           This parameter can be: 
*             @arg TRNG_INTSET_BUF_NOT_EMPTY: output buffer not empty interrupt. 
*             @arg TRNG_INTSET_BUF_FULL: output buffer full interrupt.
*             @arg TRNG_INTSET_HEALTH_0: health0 error interpupt.
*             @arg TRNG_INTSET_HEALTH_1: health1 error interpupt.
*/
void trng_int_lan_clr(TRNG_TypeDef* trng, uint8_t Trng_Int_Src);


/* Get trng function flag  *****************************************************/
/**
* @brief  Get the Status of the TRNG.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Flag
*           This parameter can be:             
*             @arg TRNG_ST_BUF_EMPTY : OFIFO empty flag.
*             @arg TRNG_ST_BUF_FULL : OFIFO full flag.
*             @arg TRNG_ST_AFIFO_EMPTY : Asynchronous FIFO empty flag for debug purpose only.
* 
* @retval SET The specified flag is setted
* @retval RESET The specified flag is cleared
*/
FlagStatus trng_get_flag_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);

/**
* @brief  Get the status of the TRNG debug.			
* 
* @param  trng the struct of TRNG peripheral
* @param  Trng_Flag
*           This parameter can be: 
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_IDLE: Idle state. 
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_SLEP: Sleep state.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_INIT: Noise source initialization state.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_WAKE: Wakeup state when existing sleep.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_ROUT: Wait for user read request before timeout to sleep.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_RGEN: Generate a new random numbe.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_KGEN: Generate a new subkey.
*             @arg TRNG_DBG_ST_POST_PROC_FSM_ST_SHUT: Shutdown noise source before going to sleep.
*             @arg TRNG_DBG_ST_FAST_SUBKEY_EXPIRE_SPEEDUP: speedup subkey expiration.
* 
* @retval SET The specified flag is setted
* @retval RESET The specified flag is cleared 
*/
FlagStatus trng_get_debug_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);

/**
* @brief  Get init done status.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Flag
*           This parameter can be: 
*             @arg TRNG_CTRL_INIT_DONE: init done flag.
* 
* @retval SET Noise source initialization is done 
* @retval RESET Noise source initialization is not finish
*/
FlagStatus trng_get_init_done_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);

/**
* @brief  Get debug data valid status.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Flag
*           This parameter can be: 
*             @arg TRNG_DBG_DAT_V_SRC_DAT_VLD : dbg data avaliable flag.
*             @arg TRNG_DBG_DAT_V_PRE_READ_ST_SRC : dbg data valid flag.
* @retval SET Data is avaliable 
* @retval RESET Data is invalid
*/
FlagStatus trng_get_debug_data_valid_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);

/**
* @brief  Get data valid status.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Flag
*           This parameter can be: 
*             @arg TRNG_DAT_V_DATA_READY: randam data avaliable flag.
*             @arg TRNG_DAT_V_PRE_READ_ST: randam data valid flag.
* @retval SET Data is avaliable 
* @retval RESET Data is invalid
*/
FlagStatus trng_get_data_valid_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);

/**
* @brief  Get Recoverable Error Status of the TRNG.
* 
* @param  trng the struct of TRNG peripheral			
* @param  Trng_Flag
*           This parameter can be:             
*             @arg TRNG_RCVE_OFIFO_OVERFLOW : OFIFO overflow.
*             @arg TRNG_RCVE_OFIFO_UNDERFLOW : OFIFO underflow.
*             @arg TRNG_RCVE_SWPORT_OVERFLOW : software port overflow.
*             @arg TRNG_RCVE_TEST_RECOV: soft-injected error
* 
* @retval SET The specified Error Status is setted
* @retval RESET The specified Error Status is cleared
*/
FlagStatus trng_rcve_err_flag_status(TRNG_TypeDef* trng, uint32_t Trng_Flag);


/* Get trng random data *****************************************************/
/**
* @brief  Get the TRNG random data.
* 
* @param  trng the struct of TRNG peripheral
* 
* @return The TRNG random data.
*/
uint32_t trng_get_random_number(TRNG_TypeDef* trng);

/**
* @brief  Get the TRNG dbg random data.
* 
* @param  trng the struct of TRNG peripheral
* 			
* @return The TRNG dbg random data.
*/
uint32_t trng_get_dbg_number(TRNG_TypeDef* trng);


/* Get Versionn *****************************************************/
/**
* @brief  Get TRNG IP version
* 
* @param  trng the struct of TRNG peripheral
* 
* @return IP version number of the TRNG
*/
uint32_t  trng_get_ip_version(TRNG_TypeDef* trng);

/**
* @brief  Get TRNG Git version
* 
* @param  trng the struct of TRNG peripheral
* 
* @return Git version number of the TRNG
*/
uint32_t  trng_get_git_version(TRNG_TypeDef* trng);


#ifdef __cplusplus
}
#endif

#endif
/* _t0_TRNG_H */
 