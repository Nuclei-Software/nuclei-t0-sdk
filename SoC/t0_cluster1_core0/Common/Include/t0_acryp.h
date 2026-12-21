
#ifndef _T0_ACRYP_H_
#define _T0_ACRYP_H_

/*!
 * \file     t0_acryp.h
 * \brief    This file contains all the functions prototypes for the ACRYP firmware
 */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "t0.h"

typedef uint32_t mpi_uint;
typedef int32_t mpi_sint;

/** 
  * @brief  MPI structure definition
  */
typedef struct mpi
{
    int s;                        /*!< Sign: -1 if the mpi is negative, 1 otherwise */
    uint32_t n;                   /*!< total # of limbs */
    mpi_uint *p;                  /*!< pointer to limbs */
} mpi;

/** 
  * @brief  MMAC coefficient control structure definition
  */
typedef struct
{
    uint8_t diven;        /*!< shift option: left shift of addends or right shift of sum. */
    uint8_t c0;           /*!< Encoding of shift coefficient c0. It controls the left shift of a0. */
    uint8_t c1;           /*!< Encoding of shift coefficient c1. It controls the left shift of a1. */
    uint8_t c2;           /*!< Encoding of shift coefficient c2/c3. It controls the left shift of a2/sum. */
    uint8_t mmac_op0;     /*!< Operation between a0 and a1: subtract or add. */
    uint8_t mmac_op1;     /*!< Operation between a1 and a2: subtract or add. */     
    uint8_t two_terms;    /*!< indicate whether 2 terms are presented in OP_MMAC */
} mac_coefficient_t;

#define BIGNUM_P        (1)        /*!< big number is unsigned */
#define BIGNUM_N        (-1)       /*!< big number is signed */
#define MONTGOMERY_CURVE_25519             (0UL)    /*!< Montgomery curve 25519 */
#define MONTGOMERY_CURVE_448               (1UL)    /*!< Montgomery curve 448 */

#define ACRYP_INNER_AVLAIABLE_RAM_SIZE      (1544)

#define ACRYP_RF_IP_VER_OFFSET                                             0x0 /*!< IP version */
#define ACRYP_RF_GIT_VER_OFFSET                                            0x4 /*!< Gitlab version of IP */
#define ACRYP_RF_OPCODE_OFFSET                                             0x8 /*!< Operation code register */
#define ACRYP_RF_MMACCTRL_OFFSET                                           0xc /*!< MMAC control register */
#define ACRYP_RF_CTRLOPT_OFFSET                                            0x10 /*!< Control option register */
#define ACRYP_RF_CONTEXT2_OFFSET                                           0x14 /*!< Context register 2 */
#define ACRYP_RF_CONTEXT0_OFFSET                                           0x18 /*!< Context register 0 */
#define ACRYP_RF_VARADDR0_OFFSET                                           0x1c /*!< Variable address register 0 */
#define ACRYP_RF_VARADDR1_OFFSET                                           0x20 /*!< Variable address register 1 */
#define ACRYP_RF_VARADDR2_OFFSET                                           0x24 /*!< Variable address register 2 */
#define ACRYP_RF_KEYT_OFFSET                                               0x28 /*!< Key register */
#define ACRYP_RF_DATALEN_OFFSET                                            0x2c /*!< Data length register */
#define ACRYP_RF_KEYSIZE_OFFSET                                            0x30 /*!< Key size register */
#define ACRYP_RF_GET_U_L_OFFSET                                            0x34 /*!< Get u register L */
#define ACRYP_RF_INTST_OFFSET                                              0x3c /*!< Interrupt status register */
#define ACRYP_RF_INTEN_OFFSET                                              0x40 /*!< Interrupt enable register */
#define ACRYP_RF_VARSIZE_OFFSET                                            0x44 /*!< Internal variable size register */
#define ACRYP_RF_INVSHFCNT_OFFSET                                          0x48 /*!< Modular inversion shift count register */
#define ACRYP_RF_CONTEXT1_OFFSET                                           0x4c /*!< Context register 1  */

 /* ===== ACRYP RF IP_VER Register definition ===== */
#define ACRYP_RF_IP_VER_VAL                          BITS(0,23)                
 
 /* ===== ACRYP RF GIT_VER Register definition ===== */
#define ACRYP_RF_GIT_VER_VAL                          BITS(0,31)                
 
 /* ===== ACRYP RF OPCODE Register definition ===== */
#define ACRYP_RF_OPCODE_CMD_MASK                     BITS(0,4)                                   /*!< ACRYP RF OPCODE: CMD Bit Mask */  
#define ACRYP_RF_OPCODE_CMD_OFS                      0U                                          /*!< ACRYP RF OPCODE: CMD Bit Offset */
#define ACRYP_RF_OPCODE_CMD(regval)                  (BITS(0,4) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF OPCODE: CMD Bit Value */  
#define ACRYP_RF_OPCODE_CMD_OP_MONTMULT                   ACRYP_RF_OPCODE_CMD(1)                                                /*!< OP_MONTMULT */
#define ACRYP_RF_OPCODE_CMD_OP_MEXP                       ACRYP_RF_OPCODE_CMD(2)                                                /*!< OP_MEXP */
#define ACRYP_RF_OPCODE_CMD_OP_MUL                        ACRYP_RF_OPCODE_CMD(3)                                                /*!< OP_MUL */
#define ACRYP_RF_OPCODE_CMD_OP_INV                        ACRYP_RF_OPCODE_CMD(4)                                                /*!< OP_INV */
#define ACRYP_RF_OPCODE_CMD_OP_INV_N0                     ACRYP_RF_OPCODE_CMD(5)                                                /*!< OP_INV_N0 */
#define ACRYP_RF_OPCODE_CMD_OP_MOD                        ACRYP_RF_OPCODE_CMD(6)                                                /*!< OP_MOD */
#define ACRYP_RF_OPCODE_CMD_OP_MMAC                       ACRYP_RF_OPCODE_CMD(9)                                                /*!< OP_MMAC */
#define ACRYP_RF_OPCODE_CMD_OP_KMUL                       ACRYP_RF_OPCODE_CMD(10)                                                /*!< OP_KMUL */
#define ACRYP_RF_OPCODE_CMD_OP_GFP_PADD                   ACRYP_RF_OPCODE_CMD(11)                                                /*!< OP_GFP_PADD */
#define ACRYP_RF_OPCODE_CMD_OP_GFP_PDBL                   ACRYP_RF_OPCODE_CMD(12)                                                /*!< OP_GFP_PDBL */
#define ACRYP_RF_OPCODE_CMD_OP_GF2_PADD                   ACRYP_RF_OPCODE_CMD(13)                                                /*!< OP_GF2_PADD */
#define ACRYP_RF_OPCODE_CMD_OP_GF2_PDBL                   ACRYP_RF_OPCODE_CMD(14)                                                /*!< OP_GF2_PDBL */
#define ACRYP_RF_OPCODE_CMD_OP_PTC                        ACRYP_RF_OPCODE_CMD(15)                                                /*!< OP_PTC */
#define ACRYP_RF_OPCODE_CMD_OP_MMCURVE                    ACRYP_RF_OPCODE_CMD(16)                                                /*!< OP_MMCURVE */
#define ACRYP_RF_OPCODE_CMD_OP_ED25519KMUL                ACRYP_RF_OPCODE_CMD(17)                                                /*!< OP_ED25519KMUL */
#define ACRYP_RF_OPCODE_CMD_OP_ED448KMUL                  ACRYP_RF_OPCODE_CMD(18)                                                /*!< OP_ED448KMUL */
#define ACRYP_RF_OPCODE_CMD_OP_ED25519PADD                ACRYP_RF_OPCODE_CMD(19)                                                /*!< OP_ED25519PADD */
#define ACRYP_RF_OPCODE_CMD_OP_ED448PADD                  ACRYP_RF_OPCODE_CMD(20)                                                /*!< OP_ED448PADD */
#define ACRYP_RF_OPCODE_CMD_OP_ED_PTC                     ACRYP_RF_OPCODE_CMD(21)                                                /*!< OP_ED_PTC */

/**
  * @brief Check the ACRYP_RF opcode cmd bits parameters.
  * @param regval bits value to be checked.
  * @retval 0 This is not a valid cmd bits.
  * @retval 1 This is a valid cmd bits.
  */
#define IS_ACRYP_RF_OPCODE_CMD(regval)                    (                                              ((regval) == ACRYP_RF_OPCODE_CMD_OP_MONTMULT         ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_MEXP             ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_MUL              ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_INV              ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_INV_N0           ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_MOD              ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_MMAC             ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_KMUL             ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_GFP_PADD         ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_GFP_PDBL         ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_GF2_PADD         ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_GF2_PDBL         ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_PTC              ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_MMCURVE          ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_ED25519KMUL      ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_ED448KMUL        ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_ED25519PADD      ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_ED448PADD        ) ||                                               ((regval) == ACRYP_RF_OPCODE_CMD_OP_ED_PTC           )                                                   )

 /* ===== ACRYP RF MMACCTRL Register definition ===== */
#define ACRYP_RF_MMACCTRL_TWO_TERM                     BIT(0)                                      /*!< Indicate whether 2 or 3 terms are presented in OP_MMAC - 1'd0: MMAC_3TERMS: MMAC_3TERMS. */
#define ACRYP_RF_MMACCTRL_TWO_TERM_OFS                 0U                                          /*!< ACRYP RF MMACCTRL: TWO_TERM Bit Offset */
#define ACRYP_RF_MMACCTRL_TWO_TERM_VAL(regval)             (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF MMACCTRL: TWO_TERM Bit Value */  
#define ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS              0x0UL                                            /*!< MMAC_3TERMS */
#define ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS              BIT(0)                                                   /*!< MMAC_2TERMS */

/**
  * @brief Check the ACRYP_RF mmacctrl two_term bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid two_term bit.
  * @retval 1 This is a valid two_term bit.
  */
#define IS_ACRYP_RF_MMACCTRL_TWO_TERM(regval)               (                                         ((regval) == ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS         ) ||                                          ((regval) == ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS         )                                                   )

#define ACRYP_RF_MMACCTRL_MMAC_OP0                     BIT(1)                                      /*!< Operation between a0 and a1 - 1'd0: MMAC_SUB: MMAC_SUB. Subtract  - 1'd1: MMAC_ADD: MMAC_ADD. Add */
#define ACRYP_RF_MMACCTRL_MMAC_OP0_OFS                 1U                                          /*!< ACRYP RF MMACCTRL: MMAC_OP0 Bit Offset */
#define ACRYP_RF_MMACCTRL_MMAC_OP0_VAL(regval)             (BIT(1) & ((uint32_t)(regval) << 1))        /*!< ACRYP RF MMACCTRL: MMAC_OP0 Bit Value */  
#define ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_SUB                 0x0UL                                            /*!< MMAC_SUB */
#define ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_ADD                 BIT(1)                                                   /*!< MMAC_ADD */

/**
  * @brief Check the ACRYP_RF mmacctrl mmac_op0 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mmac_op0 bit.
  * @retval 1 This is a valid mmac_op0 bit.
  */
#define IS_ACRYP_RF_MMACCTRL_MMAC_OP0(regval)               (                                         ((regval) == ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_SUB            ) ||                                          ((regval) == ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_ADD            )                                                   )

#define ACRYP_RF_MMACCTRL_MMAC_OP1                     BIT(2)                                      /*!< Operation between a1 and a2. It is available when two_term = MMAC_3TERMS. - 1'd0: MMAC_SUB: MMAC_SUB. Subtract  - 1'd1: MMAC_ADD: MMAC_ADD. Add */
#define ACRYP_RF_MMACCTRL_MMAC_OP1_OFS                 2U                                          /*!< ACRYP RF MMACCTRL: MMAC_OP1 Bit Offset */
#define ACRYP_RF_MMACCTRL_MMAC_OP1_VAL(regval)             (BIT(2) & ((uint32_t)(regval) << 2))        /*!< ACRYP RF MMACCTRL: MMAC_OP1 Bit Value */  
#define ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_SUB                 0x0UL                                            /*!< MMAC_SUB */
#define ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_ADD                 BIT(2)                                                   /*!< MMAC_ADD */

/**
  * @brief Check the ACRYP_RF mmacctrl mmac_op1 bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mmac_op1 bit.
  * @retval 1 This is a valid mmac_op1 bit.
  */
#define IS_ACRYP_RF_MMACCTRL_MMAC_OP1(regval)               (                                         ((regval) == ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_SUB            ) ||                                          ((regval) == ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_ADD            )                                                   )

#define ACRYP_RF_MMACCTRL_DIVEN                        BIT(3)                                      /*!< Shift option - 1'd0: MMAC_LSHF_EN: MMAC_LSHF_EN. Enable left shift of addends. - 1'd1: MMAC_RSHF_EN: MMAC_RSHF_EN. Enable right shift of sum. */
#define ACRYP_RF_MMACCTRL_DIVEN_OFS                    3U                                          /*!< ACRYP RF MMACCTRL: DIVEN Bit Offset */
#define ACRYP_RF_MMACCTRL_DIVEN_VAL(regval)                (BIT(3) & ((uint32_t)(regval) << 3))        /*!< ACRYP RF MMACCTRL: DIVEN Bit Value */  
#define ACRYP_RF_MMACCTRL_DIVEN_MMAC_LSHF_EN                0x0UL                                            /*!< MMAC_LSHF_EN */
#define ACRYP_RF_MMACCTRL_DIVEN_MMAC_RSHF_EN                BIT(3)                                                   /*!< MMAC_RSHF_EN */

/**
  * @brief Check the ACRYP_RF mmacctrl diven bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid diven bit.
  * @retval 1 This is a valid diven bit.
  */
#define IS_ACRYP_RF_MMACCTRL_DIVEN(regval)                  (                                            ((regval) == ACRYP_RF_MMACCTRL_DIVEN_MMAC_LSHF_EN        ) ||                                             ((regval) == ACRYP_RF_MMACCTRL_DIVEN_MMAC_RSHF_EN        )                                                   )

#define ACRYP_RF_MMACCTRL_COE0_ENC_MASK                BITS(4,9)                                   /*!< ACRYP RF MMACCTRL: COE0_ENC Bit Mask */  
#define ACRYP_RF_MMACCTRL_COE0_ENC_OFS                 4U                                          /*!< ACRYP RF MMACCTRL: COE0_ENC Bit Offset */
#define ACRYP_RF_MMACCTRL_COE0_ENC(regval)             (BITS(4,9) & ((uint32_t)(regval) << 4))        /*!< ACRYP RF MMACCTRL: COE0_ENC Bit Value */  
#define ACRYP_RF_MMACCTRL_COE1_ENC_MASK                BITS(12,17)                                   /*!< ACRYP RF MMACCTRL: COE1_ENC Bit Mask */  
#define ACRYP_RF_MMACCTRL_COE1_ENC_OFS                 12U                                          /*!< ACRYP RF MMACCTRL: COE1_ENC Bit Offset */
#define ACRYP_RF_MMACCTRL_COE1_ENC(regval)             (BITS(12,17) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF MMACCTRL: COE1_ENC Bit Value */  
#define ACRYP_RF_MMACCTRL_COE2_ENC_MASK                BITS(20,25)                                   /*!< ACRYP RF MMACCTRL: COE2_ENC Bit Mask */  
#define ACRYP_RF_MMACCTRL_COE2_ENC_OFS                 20U                                          /*!< ACRYP RF MMACCTRL: COE2_ENC Bit Offset */
#define ACRYP_RF_MMACCTRL_COE2_ENC(regval)             (BITS(20,25) & ((uint32_t)(regval) << 20))        /*!< ACRYP RF MMACCTRL: COE2_ENC Bit Value */  
#define ACRYP_RF_MMACCTRL_OPA_ZERO                     BIT(28)                                      /*!< Force zero - 1'd1: MMAC_FORCE_O: MMAC_FORCE_O. Force the first addend (a0) zero. - 1'd0: MMAC_NOT_FORCE_O: MMAC_NOT_FORCE_O. Do not force zero */
#define ACRYP_RF_MMACCTRL_OPA_ZERO_OFS                 28U                                          /*!< ACRYP RF MMACCTRL: OPA_ZERO Bit Offset */
#define ACRYP_RF_MMACCTRL_OPA_ZERO_VAL(regval)             (BIT(28) & ((uint32_t)(regval) << 28))        /*!< ACRYP RF MMACCTRL: OPA_ZERO Bit Value */  
#define ACRYP_RF_MMACCTRL_OPA_ZERO_MMAC_FORCE_O             BIT(28)                                                  /*!< MMAC_FORCE_O */
#define ACRYP_RF_MMACCTRL_OPA_ZERO_MMAC_NOT_FORCE_O             0x0UL                                            /*!< MMAC_NOT_FORCE_O */

/**
  * @brief Check the ACRYP_RF mmacctrl opa_zero bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid opa_zero bit.
  * @retval 1 This is a valid opa_zero bit.
  */
#define IS_ACRYP_RF_MMACCTRL_OPA_ZERO(regval)               (                                         ((regval) == ACRYP_RF_MMACCTRL_OPA_ZERO_MMAC_FORCE_O        ) ||                                          ((regval) == ACRYP_RF_MMACCTRL_OPA_ZERO_MMAC_NOT_FORCE_O    )                                                   )

 /* ===== ACRYP RF CTRLOPT Register definition ===== */
#define ACRYP_RF_CTRLOPT_NORMALIZE                    BIT(0)                                      /*!< Option of Montgomery Multiplication (OP_MontMult) - 1'd0: MM_MULT: MM_MULT. Ordinary OP_MontMult. - 1'd1: MM_EXIT: MM_EXIT. Execute OP_MontMult with the 2nd operand being 1. This is used to exit from Montgomery form. */
#define ACRYP_RF_CTRLOPT_NORMALIZE_OFS                0U                                          /*!< ACRYP RF CTRLOPT: NORMALIZE Bit Offset */
#define ACRYP_RF_CTRLOPT_NORMALIZE_VAL(regval)            (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF CTRLOPT: NORMALIZE Bit Value */  
#define ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT                 0x0UL                                             /*!< MM_MULT */
#define ACRYP_RF_CTRLOPT_NORMALIZE_MM_EXIT                 BIT(0)                                                   /*!< MM_EXIT */

/**
  * @brief Check the ACRYP_RF ctrlopt normalize bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid normalize bit.
  * @retval 1 This is a valid normalize bit.
  */
#define IS_ACRYP_RF_CTRLOPT_NORMALIZE(regval)              (                                        ((regval) == ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT             ) ||                                         ((regval) == ACRYP_RF_CTRLOPT_NORMALIZE_MM_EXIT             )                                                   )

#define ACRYP_RF_CTRLOPT_MOD_OPT                      BIT(4)                                      /*!< Option of big number modulo operation (OP_MOD) - 1'd0: MOD_NORM: MOD_NORM. Ordinary OP_MOD. - 1'd1: MOD_SHORT_REDU: MOD_SHORT_REDU. Short reduction. */
#define ACRYP_RF_CTRLOPT_MOD_OPT_OFS                  4U                                          /*!< ACRYP RF CTRLOPT: MOD_OPT Bit Offset */
#define ACRYP_RF_CTRLOPT_MOD_OPT_VAL(regval)              (BIT(4) & ((uint32_t)(regval) << 4))        /*!< ACRYP RF CTRLOPT: MOD_OPT Bit Value */  
#define ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM                  0x0UL                                             /*!< MOD_NORM */
#define ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU             BIT(4)                                                   /*!< MOD_SHORT_REDU */

/**
  * @brief Check the ACRYP_RF ctrlopt mod_opt bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid mod_opt bit.
  * @retval 1 This is a valid mod_opt bit.
  */
#define IS_ACRYP_RF_CTRLOPT_MOD_OPT(regval)                (                                          ((regval) == ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM            ) ||                                           ((regval) == ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU      )                                                   )

#define ACRYP_RF_CTRLOPT_PTC                          BIT(8)                                      /*!< Specify what representation the result is in. It is an option for OP_kMUL/OP_ED25519kMUL/ OP_ED448kMUL. - 1'd0: C_AFF: C_AFF. point is in affine coordinates - 1'd1: C_PRJ: C_PRJ. Point is in projective coordinates and Montgomery form. Specifically, projective coordinates is Jacobian coordinates for |GF(p)| and Lopez-Dahab coordinates for |GF(2^m)|. */
#define ACRYP_RF_CTRLOPT_PTC_OFS                      8U                                          /*!< ACRYP RF CTRLOPT: PTC Bit Offset */
#define ACRYP_RF_CTRLOPT_PTC_VAL(regval)                  (BIT(8) & ((uint32_t)(regval) << 8))        /*!< ACRYP RF CTRLOPT: PTC Bit Value */  
#define ACRYP_RF_CTRLOPT_PTC_C_AFF                         0x0UL                                             /*!< C_AFF */
#define ACRYP_RF_CTRLOPT_PTC_C_PRJ                         BIT(8)                                                   /*!< C_PRJ */

/**
  * @brief Check the ACRYP_RF ctrlopt ptc bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid ptc bit.
  * @retval 1 This is a valid ptc bit.
  */
#define IS_ACRYP_RF_CTRLOPT_PTC(regval)                    (                                              ((regval) == ACRYP_RF_CTRLOPT_PTC_C_AFF               ) ||                                               ((regval) == ACRYP_RF_CTRLOPT_PTC_C_PRJ               )                                                   )

 /* ===== ACRYP RF CONTEXT2 Register definition ===== */
#define ACRYP_RF_CONTEXT2_ADDR_B_MASK                  BITS(0,10)                                   /*!< ACRYP RF CONTEXT2: ADDR_B Bit Mask */  
#define ACRYP_RF_CONTEXT2_ADDR_B_OFS                   0U                                          /*!< ACRYP RF CONTEXT2: ADDR_B Bit Offset */
#define ACRYP_RF_CONTEXT2_ADDR_B(regval)               (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF CONTEXT2: ADDR_B Bit Value */  
#define ACRYP_RF_CONTEXT2_ADDR_A_MASK                  BITS(12,22)                                   /*!< ACRYP RF CONTEXT2: ADDR_A Bit Mask */  
#define ACRYP_RF_CONTEXT2_ADDR_A_OFS                   12U                                          /*!< ACRYP RF CONTEXT2: ADDR_A Bit Offset */
#define ACRYP_RF_CONTEXT2_ADDR_A(regval)               (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF CONTEXT2: ADDR_A Bit Value */  
 
 /* ===== ACRYP RF CONTEXT0 Register definition ===== */
#define ACRYP_RF_CONTEXT0_ADDR_N_MASK                  BITS(0,10)                                   /*!< ACRYP RF CONTEXT0: ADDR_N Bit Mask */  
#define ACRYP_RF_CONTEXT0_ADDR_N_OFS                   0U                                          /*!< ACRYP RF CONTEXT0: ADDR_N Bit Offset */
#define ACRYP_RF_CONTEXT0_ADDR_N(regval)               (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF CONTEXT0: ADDR_N Bit Value */  
#define ACRYP_RF_CONTEXT0_ADDR_R2_MASK                 BITS(12,22)                                   /*!< ACRYP RF CONTEXT0: ADDR_R2 Bit Mask */  
#define ACRYP_RF_CONTEXT0_ADDR_R2_OFS                  12U                                          /*!< ACRYP RF CONTEXT0: ADDR_R2 Bit Offset */
#define ACRYP_RF_CONTEXT0_ADDR_R2(regval)              (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF CONTEXT0: ADDR_R2 Bit Value */  
#define ACRYP_RF_CONTEXT0_FIELD                        BIT(24)                                      /*!< Specify the underlying field for operations - 1'd0: FIELD_GF2: FIELD_GF2. |GF(2^m)| - 1'd1: FIELD_GFP: FIELD_GFP. |GF(p)| */
#define ACRYP_RF_CONTEXT0_FIELD_OFS                    24U                                          /*!< ACRYP RF CONTEXT0: FIELD Bit Offset */
#define ACRYP_RF_CONTEXT0_FIELD_VAL(regval)                (BIT(24) & ((uint32_t)(regval) << 24))        /*!< ACRYP RF CONTEXT0: FIELD Bit Value */  
#define ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2                   0x0UL                                            /*!< FIELD_GF2 */
#define ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP                   BIT(24)                                                  /*!< FIELD_GFP */

/**
  * @brief Check the ACRYP_RF context0 field bit parameters.
  * @param regval bit value to be checked.
  * @retval 0 This is not a valid field bit.
  * @retval 1 This is a valid field bit.
  */
#define IS_ACRYP_RF_CONTEXT0_FIELD(regval)                  (                                            ((regval) == ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2           ) ||                                             ((regval) == ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP           )                                                   )

 /* ===== ACRYP RF VARADDR0 Register definition ===== */
#define ACRYP_RF_VARADDR0_ADDR1_MASK                   BITS(0,10)                                   /*!< ACRYP RF VARADDR0: ADDR1 Bit Mask */  
#define ACRYP_RF_VARADDR0_ADDR1_OFS                    0U                                          /*!< ACRYP RF VARADDR0: ADDR1 Bit Offset */
#define ACRYP_RF_VARADDR0_ADDR1(regval)                (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF VARADDR0: ADDR1 Bit Value */  
#define ACRYP_RF_VARADDR0_ADDR2_MASK                   BITS(12,22)                                   /*!< ACRYP RF VARADDR0: ADDR2 Bit Mask */  
#define ACRYP_RF_VARADDR0_ADDR2_OFS                    12U                                          /*!< ACRYP RF VARADDR0: ADDR2 Bit Offset */
#define ACRYP_RF_VARADDR0_ADDR2(regval)                (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF VARADDR0: ADDR2 Bit Value */  
 
 /* ===== ACRYP RF VARADDR1 Register definition ===== */
#define ACRYP_RF_VARADDR1_ADDR3_MASK                   BITS(0,10)                                   /*!< ACRYP RF VARADDR1: ADDR3 Bit Mask */  
#define ACRYP_RF_VARADDR1_ADDR3_OFS                    0U                                          /*!< ACRYP RF VARADDR1: ADDR3 Bit Offset */
#define ACRYP_RF_VARADDR1_ADDR3(regval)                (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF VARADDR1: ADDR3 Bit Value */  
#define ACRYP_RF_VARADDR1_ADDR4_MASK                   BITS(12,22)                                   /*!< ACRYP RF VARADDR1: ADDR4 Bit Mask */  
#define ACRYP_RF_VARADDR1_ADDR4_OFS                    12U                                          /*!< ACRYP RF VARADDR1: ADDR4 Bit Offset */
#define ACRYP_RF_VARADDR1_ADDR4(regval)                (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF VARADDR1: ADDR4 Bit Value */  
 
 /* ===== ACRYP RF VARADDR2 Register definition ===== */
#define ACRYP_RF_VARADDR2_ADDR5_MASK                   BITS(0,10)                                   /*!< ACRYP RF VARADDR2: ADDR5 Bit Mask */  
#define ACRYP_RF_VARADDR2_ADDR5_OFS                    0U                                          /*!< ACRYP RF VARADDR2: ADDR5 Bit Offset */
#define ACRYP_RF_VARADDR2_ADDR5(regval)                (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF VARADDR2: ADDR5 Bit Value */  
#define ACRYP_RF_VARADDR2_ADDR6_MASK                   BITS(12,22)                                   /*!< ACRYP RF VARADDR2: ADDR6 Bit Mask */  
#define ACRYP_RF_VARADDR2_ADDR6_OFS                    12U                                          /*!< ACRYP RF VARADDR2: ADDR6 Bit Offset */
#define ACRYP_RF_VARADDR2_ADDR6(regval)                (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF VARADDR2: ADDR6 Bit Value */  
 
 /* ===== ACRYP RF KEYT Register definition ===== */
#define ACRYP_RF_KEYT_K_T1_MASK                    BITS(0,10)                                   /*!< ACRYP RF KEYT: K_T1 Bit Mask */  
#define ACRYP_RF_KEYT_K_T1_OFS                     0U                                          /*!< ACRYP RF KEYT: K_T1 Bit Offset */
#define ACRYP_RF_KEYT_K_T1(regval)                 (BITS(0,10) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF KEYT: K_T1 Bit Value */  
#define ACRYP_RF_KEYT_T2_MASK                      BITS(12,22)                                   /*!< ACRYP RF KEYT: T2 Bit Mask */  
#define ACRYP_RF_KEYT_T2_OFS                       12U                                          /*!< ACRYP RF KEYT: T2 Bit Offset */
#define ACRYP_RF_KEYT_T2(regval)                   (BITS(12,22) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF KEYT: T2 Bit Value */  
 
 /* ===== ACRYP RF DATALEN Register definition ===== */
#define ACRYP_RF_DATALEN_LEN_A_MASK                   BITS(0,9)                                   /*!< ACRYP RF DATALEN: LEN_A Bit Mask */  
#define ACRYP_RF_DATALEN_LEN_A_OFS                    0U                                          /*!< ACRYP RF DATALEN: LEN_A Bit Offset */
#define ACRYP_RF_DATALEN_LEN_A(regval)                (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF DATALEN: LEN_A Bit Value */  
#define ACRYP_RF_DATALEN_LEN_B_MASK                   BITS(12,21)                                   /*!< ACRYP RF DATALEN: LEN_B Bit Mask */  
#define ACRYP_RF_DATALEN_LEN_B_OFS                    12U                                          /*!< ACRYP RF DATALEN: LEN_B Bit Offset */
#define ACRYP_RF_DATALEN_LEN_B(regval)                (BITS(12,21) & ((uint32_t)(regval) << 12))        /*!< ACRYP RF DATALEN: LEN_B Bit Value */  
 
 /* ===== ACRYP RF KEYSIZE Register definition ===== */
#define ACRYP_RF_KEYSIZE_ECC_RSA_MASK                 BITS(0,13)                                   /*!< ACRYP RF KEYSIZE: ECC_RSA Bit Mask */  
#define ACRYP_RF_KEYSIZE_ECC_RSA_OFS                  0U                                          /*!< ACRYP RF KEYSIZE: ECC_RSA Bit Offset */
#define ACRYP_RF_KEYSIZE_ECC_RSA(regval)              (BITS(0,13) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF KEYSIZE: ECC_RSA Bit Value */  
 
 /* ===== ACRYP RF GET_U_L Register definition ===== */
#define ACRYP_RF_GET_U_L_UL_MASK                      BITS(0,31)                                   /*!< ACRYP RF GET U L: UL Bit Mask */  
#define ACRYP_RF_GET_U_L_UL_OFS                       0U                                          /*!< ACRYP RF GET U L: UL Bit Offset */
#define ACRYP_RF_GET_U_L_UL(regval)                   (BITS(0,31) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF GET U L: UL Bit Value */  
 
 /* ===== ACRYP RF INTST Register definition ===== */
#define ACRYP_RF_INTST_STA                          BIT(0)                                      /*!< Interrupt status. Write 0 to clear */
#define ACRYP_RF_INTST_STA_OFS                      0U                                          /*!< ACRYP RF INTST: STA Bit Offset */
#define ACRYP_RF_INTST_STA_VAL(regval)                  (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF INTST: STA Bit Value */  
 
 /* ===== ACRYP RF INTEN Register definition ===== */
#define ACRYP_RF_INTEN_EN                           BIT(0)                                      /*!< Interrupt enable - 0: interrupt enable - 1: interrupt disable */
#define ACRYP_RF_INTEN_EN_OFS                       0U                                          /*!< ACRYP RF INTEN: EN Bit Offset */
#define ACRYP_RF_INTEN_EN_VAL(regval)                   (BIT(0) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF INTEN: EN Bit Value */  
 
 /* ===== ACRYP RF VARSIZE Register definition ===== */
#define ACRYP_RF_VARSIZE_SIZE_MASK                    BITS(0,9)                                   /*!< ACRYP RF VARSIZE: SIZE Bit Mask */  
#define ACRYP_RF_VARSIZE_SIZE_OFS                     0U                                          /*!< ACRYP RF VARSIZE: SIZE Bit Offset */
#define ACRYP_RF_VARSIZE_SIZE(regval)                 (BITS(0,9) & ((uint32_t)(regval) << 0))        /*!< ACRYP RF VARSIZE: SIZE Bit Value */  
 
 /* ===== ACRYP RF INVSHFCNT Register definition ===== */
#define ACRYP_RF_INVSHFCNT_GCNT                         BITS(0,12)                
 
 /* ===== ACRYP RF CONTEXT1 Register definition ===== */
#define ACRYP_RF_CONTEXT1_N_M2_MASK                    BITS(0,10)                                   /*!< ACRYP RF CONTEXT1: N_M2 Bit Mask */
#define ACRYP_RF_CONTEXT1_N_M2_OFS                     0U                                           /*!< ACRYP RF CONTEXT1: N_M2 Bit Offset */
#define ACRYP_RF_CONTEXT1_N_M2(regval)                 (BITS(0,10) & ((uint32_t)(regval) << 0))     /*!< ACRYP RF CONTEXT1: N_M2 Bit Value */  

/******************************************************************************************/

/**
* @brief  ACRYP mpi struct init.
* 
* @param  X point to mpi struct
*/
void acryp_mpi_init(mpi *X);

/**
* @brief  ACRYP mpi struct set.
* 
* @param  X point to mpi struct
* @param  s sign status
* @param  n mpi number
* @param  p mpi data
*/
void acryp_mpi_set(mpi *X, int s, uint32_t n, uint32_t* p);

/**
* @brief  ACRYP OP MMAC background configuration.
* 
* @param  acryp the struct of acryp peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  datalen OP MMAC length.
*/
void acryp_background_config_opmmac(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen);

/**
* @brief  ACRYP OP MMAC coefficient common configuration.
* 
* @param  mac_coe point to mmac coefficient struct.
*         This parameter can the following values:
* @param  operand_num number of terms are presented in OP_MMAC.
*            @arg ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS: 2 terms.
*            @arg ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS: 3 terms.
* @param  frist_operand mmac first operand.
*         This parameter can the following values:
*            @arg ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_SUB: subtract.
*            @arg ACRYP_RF_MMACCTRL_MMAC_OP0_MMAC_ADD: add.
* @param  second_operand mmac second operand.
*            @arg ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_SUB: subtract.
*            @arg ACRYP_RF_MMACCTRL_MMAC_OP1_MMAC_ADD: add.
* @note only operand_num = ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS, the second_operand is avaliable. 
*/
void acryp_op_mmac_config(mac_coefficient_t *mac_coe, uint8_t operand_num, uint8_t frist_operand, uint8_t second_operand);

/**
* @brief  ACRYP OP MMAC function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mac_coe point to mmac coefficient struct.
* @param  Addr_x mmac first operand ACRYP sram offset address.
* @param  Addr_y mmac second operand ACRYP sram offset address. 
* @param  Addr_z mmac third operand ACRYP sram offset address. 
* @param  Addr_s mmac result ACRYP sram offset address. 
* 
* @retval 0 function completion
*/
uint8_t acryp_op_mmac_func(ACRYP_TypeDef* acryp, mac_coefficient_t* mac_coe, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_s);

/**
* @brief  ACRYP OP MOD background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  datalen_a the lenght of OP MOD operand a in word.
* @param  datalen_b the lenght of OP MOD operand b in word.
*/
void acryp_background_config_opmod(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen_a, uint32_t datalen_b);

/**
* @brief  ACRYP OP MOD function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_a the sram offset address of operand a for OP MOD.
* @param  Addr_b the sram offset address of operand b for OP MOD.
* @param  mod_type: OP MOD type.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM: Ordinary OP_MOD.
*            @arg ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU: Short reduction.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_mod_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t mod_type);

/**
* @brief  ACRYP OP INV background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  datalen OP INV length.
*/
void acryp_background_config_opinv(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen);

/**
* @brief  ACRYP OP INV function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_x OP INV operand x ACRYP sram offset address.
* @param  Addr_y OP INV operand y ACRYP sram offset address.
* @param  Addr_A OP INV para A ACRYP sram offset address.
* @param  Addr_v OP INV para v ACRYP sram offset address.
* @param  Addr_a OP INV para a ACRYP sram offset address.
* @param  Addr_b OP INV para b ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_inv_func(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_A, uint32_t Addr_v, uint32_t Addr_a, uint32_t Addr_b);

/**
* @brief  ACRYP OP MUL background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  datalen_a OP MUL operand a length.
* @param  datalen_b OP MUL operand b length.
*/
void acryp_background_config_opmul(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen_a, uint32_t datalen_b);

/**
* @brief  ACRYP OP MUL function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_a OP MUL operand a ACRYP sram offset address.
* @param  Addr_b OP MUL operand b ACRYP sram offset address.
* @param  Addr_s OP MUL result ACRYP sram offset address.
* @retval 0 function completion
*/
uint8_t acryp_op_mul_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_s);

/**
* @brief  ACRYP OP INV_N0 background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  datalen OP INV_N0 length.
*/
void acryp_background_config_opinv_n0(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen);

/**
* @brief  ACRYP OP INV_N0 function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_n OP INV_N0 operand n ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_invn0_func(ACRYP_TypeDef* acryp, uint32_t Addr_n);

/**
* @brief  ACRYP OP INV_N0 function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_n OP INV_N0 operand n ACRYP sram offset address.
* @param  Addr_rr OP INV_N0 operand rr ACRYP sram offset address.
*/
void acryp_rrmodn_addr_config(ACRYP_TypeDef* acryp, uint32_t Addr_n, uint32_t Addr_rr);

/**
* @brief  ACRYP OP MONTMULT background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  mpi_n OP MONTMULT operand n mpi.
* @param  mpi_rr OP MONTMULT operand rr mpi.
* 
* @retval 0 function completion
*/
uint8_t acryp_montmult_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr);

/**
* @brief  ACRYP OP MONTMULT function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_a OP MONTMULT operand a ACRYP sram offset address.
* @param  Addr_b OP MONTMULT operand b ACRYP sram offset address.
* @param  Addr_s OP MONTMULT result ACRYP sram offset address.
* @param  montmult_type ACRYP OP MONTMULT type.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT: Ordinary OP_MontMult.
*            @arg ACRYP_RF_CTRLOPT_NORMALIZE_MM_EXIT: Used to exit from Montgomery form.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_montmult_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_s, uint32_t montmult_type);

/**
* @brief  ACRYP OP MEXP function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_e OP MONTMULT operand e mpi.
* @param  mpi_n OP MONTMULT operand n mpi.
* @param  Addr_s OP MONTMULT result ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_mexp_func(ACRYP_TypeDef* acryp, mpi* mpi_e, mpi* mpi_n, uint32_t Addr_s);

/**
* @brief  ACRYP ECC SHORT_WEISTRASS background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  len_n ECC SHORT_WEISTRASS n length.
* @param  Addr_n ECC SHORT_WEISTRASS n ACRYP sram offset address.
* @param  Addr_rr ECC SHORT_WEISTRASS rr ACRYP sram offset address.
* @param  Addr_a ECC SHORT_WEISTRASS a ACRYP sram offset address.
* @param  Addr_b ECC SHORT_WEISTRASS b ACRYP sram offset address.
* @param  Addr_n_m2 ECC SHORT_WEISTRASS n_m2 ACRYP sram offset address.
*/
void acryp_ecc_sw_background_config(ACRYP_TypeDef* acryp, uint32_t field, uint32_t len_n, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_n_m2);

/**
* @brief  ACRYP ECC EDWARD or MONTMULT background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  len_n ECC EDWARD or MONTMULT n length.
* @param  Addr_n ECC EDWARD or MONTMULT n ACRYP sram offset address.
* @param  Addr_rr ECC EDWARD or MONTMULT rr ACRYP sram offset address.
* @param  Addr_d ECC EDWARD or MONTMULT d ACRYP sram offset address.
* @param  Addr_n_m2 ECC EDWARD or MONTMULT n_m2 ACRYP sram offset address.
*/
void acryp_ecc_ed_mm_background_config(ACRYP_TypeDef* acryp, uint32_t field, uint32_t len_n, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_d, uint32_t Addr_n_m2);

/**
* @brief  ACRYP ECC SHORT_WEISTRASS background init.
* 
* @param  acryp: Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  mpi_n ECC SHORT_WEISTRASS n mpi.
* @param  mpi_rr ECC SHORT_WEISTRASS rr mpi.
* @param  mpi_a ECC SHORT_WEISTRASS a mpi.
* @param  mpi_b ECC SHORT_WEISTRASS b mpi.
* @param  mpi_n_m2 ECC SHORT_WEISTRASS n_m2 mpi.
* @retval 0 function completion
*/
uint8_t acryp_ecc_sw_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr, mpi* mpi_a, mpi* mpi_b, mpi* mpi_n_m2);

/**
* @brief  ACRYP ECC EDWARD or MONTMULT background init.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  mpi_n ECC EDWARD or MONTMULT n mpi.
* @param  mpi_rr ECC EDWARD or MONTMULT rr mpi.
* @param  mpi_d ECC EDWARD or MONTMULT d mpi.
* @param  mpi_n_m2 ECC EDWARD or MONTMULT n_m2 mpi.
* 
* @retval 0 function completion
*/
uint8_t acryp_ecc_ed_mm_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr, mpi* mpi_d, mpi* mpi_n_m2);

/**
* @brief  ACRYP OP SHORT_WEISTRASS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_x OP SHORT_WEISTRASS kmul operand x mpi.
* @param  mpi_y OP SHORT_WEISTRASS kmul operand y mpi.
* @param  mpi_z OP SHORT_WEISTRASS kmul operand z mpi.
* @param  mpi_key OP SHORT_WEISTRASS kmul operand key mpi.
* @param  result_form specify what representation the result is in.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_PTC_C_AFF: point is in affine coordinates.
*            @arg ACRYP_RF_CTRLOPT_PTC_C_PRJ: Point is in projective coordinates and Montgomery form.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form);

/**
* @brief  ACRYP OP SHORT_WEISTRASS point_add function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_px OP SHORT_WEISTRASS point add operand px mpi.
* @param  mpi_py OP SHORT_WEISTRASS point add operand py mpi.
* @param  mpi_pz OP SHORT_WEISTRASS point add operand pz mpi.
* @param  mpi_qx OP SHORT_WEISTRASS point add operand qx mpi.
* @param  mpi_qy OP SHORT_WEISTRASS point add operand qy mpi.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* 
* @retval 0 function completion
*/
uint8_t acryp_op_point_add_func(ACRYP_TypeDef* acryp, mpi* mpi_px, mpi* mpi_py, mpi* mpi_pz, mpi* mpi_qx, mpi* mpi_qy, uint32_t field);

/**
* @brief  ACRYP OP SHORT_WEISTRASS double function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_px OP SHORT_WEISTRASS double px ACRYP sram offset address.
* @param  Addr_py OP SHORT_WEISTRASS double py ACRYP sram offset address.
* @param  Addr_pz OP SHORT_WEISTRASS double pz ACRYP sram offset address.
* @param  Addr_qx OP SHORT_WEISTRASS double qx ACRYP sram offset address.
* @param  Addr_qy OP SHORT_WEISTRASS double qy ACRYP sram offset address.
* @param  Addr_qz OP SHORT_WEISTRASS double qz ACRYP sram offset address.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* 
* @retval 0 function completion
*/
uint8_t acryp_op_double_func(ACRYP_TypeDef* acryp, uint32_t Addr_px, uint32_t Addr_py, uint32_t Addr_pz, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t Addr_qz, uint32_t field);

/**
* @brief  ACRYP OP SHORT_WEISTRASS Coordinate transformation (PTC) function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_xjr OP SHORT_WEISTRASS PTC xjr ACRYP sram offset address.
* @param  Addr_yjr OP SHORT_WEISTRASS PTC yjr ACRYP sram offset address.
* @param  Addr_zjr OP SHORT_WEISTRASS PTC zjr ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ptc_func(ACRYP_TypeDef* acryp, uint32_t Addr_xjr, uint32_t Addr_yjr, uint32_t Addr_zjr);

/**
* @brief  ACRYP OP MONTMULT kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_x OP MONTMULT kmul operand x mpi.
* @param  mpi_y OP MONTMULT kmul operand y mpi.
* @param  mpi_z OP MONTMULT kmul operand z mpi.
* @param  mpi_key OP MONTMULT kmul operand key mpi.
* @param  result_form specify what representation the result is in.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_PTC_C_AFF: point is in affine coordinates.
*            @arg ACRYP_RF_CTRLOPT_PTC_C_PRJ: Point is in projective coordinates and Montgomery form.
* @retval 0 function completion
*/
uint8_t acryp_op_mmcurve_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form);

/**
* @brief  ACRYP OP EDWARDS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_x OP EDWARDS kmul operand x mpi.
* @param  mpi_y OP EDWARDS kmul operand y mpi.
* @param  mpi_z OP EDWARDS kmul operand z mpi.
* @param  mpi_key OP EDWARDS kmul operand key mpi.
* @param  result_form specify what representation the result is in.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_PTC_C_AFF: point is in affine coordinates.
*            @arg ACRYP_RF_CTRLOPT_PTC_C_PRJ: Point is in projective coordinates and Montgomery form.
* @param  edwards_curve ACRYP EDWARDS curve type.
*         This parameter can the following values:
*            @arg MONTGOMERY_CURVE_25519: Montgomery curve 25519.
*            @arg MONTGOMERY_CURVE_448: Montgomery curve 448.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_curve_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form, uint8_t edwards_curve);

/**
* @brief  ACRYP OP EDWARDS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  mpi_gx OP EDWARDS kmul operand gx mpi.
* @param  mpi_gy OP EDWARDS kmul operand gy mpi.
* @param  mpi_gz OP EDWARDS kmul operand gz mpi.
* @param  mpi_gt OP EDWARDS kmul operand gt mpi.
* @param  mpi_qx OP EDWARDS kmul operand qx mpi.
* @param  mpi_qy OP EDWARDS kmul operand qy mpi.
* @param  mpi_qz OP EDWARDS kmul operand qz mpi.
* @param  mpi_qt OP EDWARDS kmul operand qt mpi.
* @param  edwards_curve ACRYP EDWARDS curve type.
*         This parameter can the following values:
*            @arg MONTGOMERY_CURVE_25519: Montgomery curve 25519.
*            @arg MONTGOMERY_CURVE_448: Montgomery curve 448.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_curve_add_func(ACRYP_TypeDef* acryp, mpi* mpi_gx, mpi* mpi_gy, mpi* mpi_gz, mpi* mpi_gt, mpi* mpi_qx, mpi* mpi_qy, mpi* mpi_qz, mpi* mpi_qt, uint8_t edwards_curve);

/**
* @brief  ACRYP OP EDWARDS Coordinate transformation (PTC) function.
* 
* @param  acryp Select the ACRYP peripheral.
* @param  mpi_gx OP EDWARDS PTC gx mpi.
* @param  mpi_gy OP EDWARDS PTC gy mpi.
* @param  mpi_gz OP EDWARDS PTC gz mpi.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_ptc_func(ACRYP_TypeDef* acryp, mpi* mpi_gx, mpi* mpi_gy, mpi* mpi_gz);

/**
* @brief  ACRYP OP SHORT_WEISTRASS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_x OP SHORT_WEISTRASS kmul operand x ACRYP sram offset address.
* @param  Addr_y OP SHORT_WEISTRASS kmul operand y ACRYP sram offset address.
* @param  Addr_z OP SHORT_WEISTRASS kmul operand z ACRYP sram offset address.
* @param  Addr_key OP SHORT_WEISTRASS kmul operand key ACRYP sram offset address.
* @param  N_len_key OP SHORT_WEISTRASS kmul operand key length in word.
* @param  result_form specify what representation the result is in.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_PTC_C_AFF: point is in affine coordinates.
*            @arg ACRYP_RF_CTRLOPT_PTC_C_PRJ: Point is in projective coordinates and Montgomery form.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_kmul_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_key, uint32_t N_len_key, uint32_t result_form);

/**
* @brief  ACRYP OP SHORT_WEISTRASS point_add function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_px OP SHORT_WEISTRASS point add operand px ACRYP sram offset address.
* @param  Addr_py OP SHORT_WEISTRASS point add operand py ACRYP sram offset address.
* @param  Addr_pz OP SHORT_WEISTRASS point add operand pz ACRYP sram offset address.
* @param  Addr_qx OP SHORT_WEISTRASS point add operand qx ACRYP sram offset address.
* @param  Addr_qy OP SHORT_WEISTRASS point add operand qy ACRYP sram offset address.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* 
* @retval 0 function completion
*/
uint8_t acryp_op_point_add_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_px, uint32_t Addr_py, uint32_t Addr_pz, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t field);

/**
* @brief  ACRYP ECC SHORT_WEISTRASS background init.
* 
* @param  acryp: Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  Addr_n ECC SHORT_WEISTRASS n ACRYP sram offset address.
* @param  Addr_rr ECC SHORT_WEISTRASS rr ACRYP sram offset address.
* @param  Addr_a ECC SHORT_WEISTRASS a ACRYP sram offset address.
* @param  Addr_b ECC SHORT_WEISTRASS b ACRYP sram offset address.
* @param  Addr_n_m2 ECC SHORT_WEISTRASS n_m2 ACRYP sram offset address.
* @param  len_n ECC SHORT_WEISTRASS n length in word.
* @retval 0 function completion
*/
uint8_t acryp_ecc_sw_background_init_addr(ACRYP_TypeDef* acryp, uint32_t field, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_n_m2, uint32_t len_n);


/**
* @brief  ACRYP OP EDWARDS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_x OP EDWARDS kmul operand x ACRYP sram offset address.
* @param  Addr_y OP EDWARDS kmul operand y ACRYP sram offset address.
* @param  Addr_z OP EDWARDS kmul operand z ACRYP sram offset address.
* @param  Addr_key OP EDWARDS kmul operand key ACRYP sram offset address.
* @param  N_len_key OP EDWARDS kmul operand key length in word.
* @param  result_form specify what representation the result is in.
*         This parameter can the following values:
*            @arg ACRYP_RF_CTRLOPT_PTC_C_AFF: point is in affine coordinates.
*            @arg ACRYP_RF_CTRLOPT_PTC_C_PRJ: Point is in projective coordinates and Montgomery form.
* @param  edwards_curve ACRYP EDWARDS curve type.
*         This parameter can the following values:
*            @arg MONTGOMERY_CURVE_25519: Montgomery curve 25519.
*            @arg MONTGOMERY_CURVE_448: Montgomery curve 448.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_curve_kmul_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_key, uint8_t N_len_key, uint32_t result_form, uint8_t edwards_curve);

/**
* @brief  ACRYP OP EDWARDS Coordinate transformation (PTC) function.
* 
* @param  acryp Select the ACRYP peripheral.
* @param  Addr_gx OP EDWARDS PTC gx ACRYP sram offset address.
* @param  Addr_gy OP EDWARDS PTC gy ACRYP sram offset address.
* @param  Addr_gz OP EDWARDS PTC gz ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_ptc_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_gx, uint32_t Addr_gy, uint32_t Addr_gz);

/**
* @brief  ACRYP OP EDWARDS kmul function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_gx OP EDWARDS kmul operand gx ACRYP sram offset address.
* @param  Addr_gy OP EDWARDS kmul operand gy ACRYP sram offset address.
* @param  Addr_gz OP EDWARDS kmul operand gz ACRYP sram offset address.
* @param  Addr_gt OP EDWARDS kmul operand gt ACRYP sram offset address.
* @param  Addr_qx OP EDWARDS kmul operand qx ACRYP sram offset address.
* @param  Addr_qy OP EDWARDS kmul operand qy ACRYP sram offset address.
* @param  Addr_qz OP EDWARDS kmul operand qz ACRYP sram offset address.
* @param  Addr_qt OP EDWARDS kmul operand qt ACRYP sram offset address.
* @param  edwards_curve ACRYP EDWARDS curve type.
*         This parameter can the following values:
*            @arg MONTGOMERY_CURVE_25519: Montgomery curve 25519.
*            @arg MONTGOMERY_CURVE_448: Montgomery curve 448.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_ed_curve_add_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_gx, uint32_t Addr_gy, uint32_t Addr_gz, uint32_t Addr_gt, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t Addr_qz, uint32_t Addr_qt, uint8_t edwards_curve);

/**
* @brief  ACRYP OP MEXP function.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  Addr_e OP MONTMULT operand e ACRYP sram offset address.
* @param  N_len_e OP MONTMULT operand e length in word.
* @param  Addr_n OP MONTMULT operand n ACRYP sram offset address.
* @param  Addr_s OP MONTMULT result ACRYP sram offset address.
* 
* @retval 0 function completion
*/
uint8_t acryp_op_mexp_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_e, uint8_t N_len_e, uint32_t Addr_n, uint32_t Addr_s);

/**
* @brief  ACRYP OP MONTMULT background configuration.
* 
* @param  acryp Select the ACRYP peripheral.
*         This parameter can the following values:
*         ACRYP0.
* @param  field specify the field for operation.
*         This parameter can the following values:
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
*            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
* @param  Addr_n OP MONTMULT operand n ACRYP sram offset address.
* @param  Addr_rr OP MONTMULT operand rr ACRYP sram offset address.
* @param  len_n OP MONTMULT operand n length in word.
* @param  len_rr OP MONTMULT operand rr length in word.
* 
* @retval 0 function completion
*/
uint8_t acryp_montmult_background_init_addr(ACRYP_TypeDef* acryp, uint32_t field, uint32_t Addr_n, uint32_t Addr_rr, uint32_t len_n, uint32_t len_rr);

/**
  * @brief  ACRYP ECC EDWARD or MONTMULT background init.
  *
  * @param  acryp Select the ACRYP peripheral.
  *         This parameter can the following values:
  *         ACRYP0.
  * @param  field specify the field for operation.
  *         This parameter can the following values:
  *            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
  *            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
  * @param  Addr_n ECC EDWARD or MONTMULT n ACRYP sram offset address.
  * @param  Addr_rr ECC EDWARD or MONTMULT rr ACRYP sram offset address.
  * @param  Addr_d ECC EDWARD or MONTMULT d ACRYP sram offset address.
  * @param  Addr_n_m2 ECC EDWARD or MONTMULT n_m2 ACRYP sram offset address.
  * @param  len_n ECC EDWARD or MONTMULT n length in word.
  *
  * @retval 0 function completion
  */
uint8_t acryp_ecc_ed_mm_background_init_bak(ACRYP_TypeDef* acryp, 
                                      uint32_t field, 
                                      uint32_t Addr_n, 
                                      uint32_t Addr_rr, 
                                      uint32_t Addr_d, 
                                      uint32_t Addr_n_m2,
                                      uint32_t len_n);

/**
* @brief  Enables or disables the ACRYP interrupts.
* 
* @param  acryp the struct of ACRYP peripheral
* @param  NewState This parameter can be: ENABLE or DISABLE. 
*/
void acryp_it_config(ACRYP_TypeDef* acryp, ControlStatus NewState);

/**
* @brief  Get the interrupt statue.	
* 
* @param  acryp the struct of ACRYP peripheral
* 
* @retval SET The interrupt has occurred
* @retval RESET The interrupt has not occurred
*/
FlagStatus acryp_get_it_status(ACRYP_TypeDef* acryp);

/**
* @brief  Clear the interrupt statue.	
* 
* @param  acryp the struct of ACRYP peripheral
*/
void acryp_clear_it_status(ACRYP_TypeDef* acryp);

/**
* @brief  Get ACRYP RTL version
* 
* @param  acryp the struct of ACRYP peripheral
* 
* @return the version of the ACRYP
*/
uint32_t  acryp_get_ip_version(ACRYP_TypeDef* acryp);

/**
* @brief  Get ACRYP gitlab version
* 
* @param  acryp the struct of ACRYP peripheral
* 
* @return the gitlab version of the ACRYP
*/
uint32_t  acryp_get_git_version(ACRYP_TypeDef* acryp);


#ifdef __cplusplus
}
#endif
#endif
