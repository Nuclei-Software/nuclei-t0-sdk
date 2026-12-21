#include "t0_acryp.h"
#include "string.h"

/*!
 * \file     t0_acryp.c
 * \brief    This file contains all the functions prototypes for the ACRYP firmware
 */

/**
  * @brief  ACRYP mpi struct init.
  *
  * @param  X point to mpi struct
  */
void acryp_mpi_init(mpi *X)
{
    X->s = BIGNUM_P;  /* unsigned */
    X->n = 0;
    X->p = NULL;
}

/**
  * @brief  ACRYP mpi struct set.
  *
  * @param  X point to mpi struct
  * @param  s sign status
  * @param  n mpi number
  * @param  p mpi data
  */
void acryp_mpi_set(mpi *X, int s, uint32_t n, uint32_t* p)
{
    X->s = s;
    X->n = n;
    X->p = p;
}

/**
  * @brief  ACRYP Accelerated Computation of RR mod N.
  *
  * @param  acryp Select the ACRYP peripheral.
  *         This parameter can the following values:
  *         ACRYP0.
  * @param  Addr_rr ECC EDWARD or MONTMULT rr ACRYP sram offset address.
  * @param  Addr_n ECC EDWARD or MONTMULT n ACRYP sram offset address.
  * @param  len_n ECC EDWARD or MONTMULT n length in word.
  * @param  method Accelerated Computation Methods including 0, 1, 2, 3; 0 is normal method without acceleration
  * @param  field specify the field for operation.
  *         This parameter can the following values:
  *            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2: GF(2^m).
  *            @arg ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP: GF(p).
  *
  * @retval 0 function completion
  */
static void acryp_rrmodn_fast(ACRYP_TypeDef* acryp, uint32_t Addr_rr, uint32_t Addr_n, uint32_t len_n, uint8_t method, uint32_t field)
{
    uint32_t n_wlen = len_n + ((field == ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP) ? 1 : 0);
    if (method < 0 || method > 3)
        method = 3;
    uint32_t Addr_t0 = Addr_rr + n_wlen;
    /* ------------- initialization --------------- */
    
    uint32_t r_grow0_blen = 0;

    switch (method) {
        case 0: r_grow0_blen = n_wlen << 5;  break;  
        case 1: r_grow0_blen = 1;  break;
        case 2: r_grow0_blen = 32;  break;
        case 3: r_grow0_blen = n_wlen;  break;
        default: r_grow0_blen = n_wlen;

    }
    uint32_t r_grow0_blen_l_mask = ~(0xffffffff << 5);
    int r_grow0_blen_l = r_grow0_blen & r_grow0_blen_l_mask;
    int r_grow0_blen_h = r_grow0_blen>>5;
    int r_extail0_wlen = n_wlen + r_grow0_blen_h;
    int r_ext_wlen = r_extail0_wlen + 1 + ((field == ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP) && (r_grow0_blen_l == r_grow0_blen_l_mask));

    for (int i = 0; i < r_ext_wlen; i++) {
        ADDR32P(ACRYP0_RAM_BASE)[Addr_rr + i] = 0;
    }

    ADDR32P(ACRYP0_RAM_BASE)[Addr_rr + r_extail0_wlen] = (1 << r_grow0_blen_l);

    if (field == ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP)
        acryp_background_config_opmod(acryp, field, r_ext_wlen - 1, n_wlen - 1);
    else
        acryp_background_config_opmod(acryp, field, r_ext_wlen, n_wlen);
    acryp_op_mod_func(acryp, Addr_rr, Addr_n, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_NORM);

    if ( method == 0) {
        return;
    }    

    memcpy(ADDR8P(&ADDR32P(ACRYP0_RAM_BASE)[Addr_t0]), ADDR8P(&ADDR32P(ACRYP0_RAM_BASE)[Addr_rr]), n_wlen * 4);
    
    uint32_t mask = 0x20000;
    int leading1_pos = 0;
    for ( int i = 16; i >= 0; i--) {
        mask >>= 1;
        if (n_wlen & mask) {
            leading1_pos = i;
            break;
        }
    } 
    
    if ((method == 1) || (method == 2)) {
        for (int i = 0; i < leading1_pos; i++) {
            mask >>= 1;
            
            acryp_op_montmult_func(acryp, Addr_rr, Addr_rr, Addr_rr, ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT);
            if(n_wlen & mask) {
                
                acryp_op_montmult_func(acryp, Addr_rr, Addr_t0, Addr_rr, ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT);
            }
        }
    }

    if ((method == 1) || (method == 3)) {
        for (int i = 0; i < 5; i++) {
            
            acryp_op_montmult_func(acryp, Addr_rr, Addr_rr, Addr_rr, ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT);
        }
    }

    if (field == ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP) {
        acryp_background_config_opmod(acryp, ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP, n_wlen - 1, n_wlen - 1);
        acryp_op_mod_func(acryp, Addr_rr, Addr_n, ACRYP_RF_CTRLOPT_MOD_OPT_MOD_SHORT_REDU);
    }
}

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
void acryp_background_config_opmmac(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);

    acryp->CONTEXT0 |= field;
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(datalen);
}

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
void acryp_op_mmac_config(mac_coefficient_t* mac_coe, uint8_t operand_num, uint8_t frist_operand, uint8_t second_operand)
{
    if (operand_num == ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_3TERMS) {
        mac_coe->two_terms = 0;
        mac_coe->mmac_op0 = frist_operand;
        mac_coe->mmac_op1 = second_operand;
    } else if (operand_num == ACRYP_RF_MMACCTRL_TWO_TERM_MMAC_2TERMS) {
        mac_coe->two_terms = 1;
        mac_coe->mmac_op0 = frist_operand;
        mac_coe->mmac_op1 = 0;
    }

    mac_coe->diven = 0;
    mac_coe->c0 = 1;
    mac_coe->c1 = 1;
    mac_coe->c2 = 1;

}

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
uint8_t acryp_op_mmac_func(ACRYP_TypeDef* acryp, mac_coefficient_t* mac_coe, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_s)
{
    uint8_t log2_a = 0;
    uint8_t log2_b = 0;
    uint8_t log2_c = 0;
    uint8_t Data_a = mac_coe->c0;
    uint8_t Data_b = mac_coe->c1;
    uint8_t Data_c = mac_coe->c2;
    uint8_t op0 = mac_coe->mmac_op0;
    uint8_t op1 = mac_coe->mmac_op1;
    uint8_t two_opers = mac_coe->two_terms;
    uint8_t diven = mac_coe->diven;

    switch (Data_a) {
        case 1: log2_a = 0; break;
        case 2: log2_a = 1; break;
        case 4: log2_a = 2; break;
        case 8: log2_a = 3; break;
        case 16:log2_a = 4; break;
        case 32:log2_a = 5; break;
        default:break;
    }
    switch (Data_b) {
        case 1: log2_b = 0; break;
        case 2: log2_b = 1; break;
        case 4: log2_b = 2; break;
        case 8: log2_b = 3; break;
        case 16:log2_b = 4; break;
        case 32:log2_b = 5; break;
        default:break;
    }
    switch (Data_c) {
        case 1: log2_c = 0; break;
        case 2: log2_c = 1; break;
        case 4: log2_c = 2; break;
        case 8: log2_c = 3; break;
        case 16:log2_c = 4; break;
        case 32:log2_c = 5; break;
        default:break;
    }

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->MMACCTRL &= ~(ACRYP_RF_MMACCTRL_TWO_TERM | ACRYP_RF_MMACCTRL_MMAC_OP0 | ACRYP_RF_MMACCTRL_MMAC_OP1 | ACRYP_RF_MMACCTRL_DIVEN |                          ACRYP_RF_MMACCTRL_COE0_ENC_MASK | ACRYP_RF_MMACCTRL_COE1_ENC_MASK | ACRYP_RF_MMACCTRL_COE2_ENC_MASK | ACRYP_RF_MMACCTRL_OPA_ZERO);

    acryp->MMACCTRL |= two_opers | op0 << ACRYP_RF_MMACCTRL_MMAC_OP0_OFS | op1 << ACRYP_RF_MMACCTRL_MMAC_OP1_OFS | diven << ACRYP_RF_MMACCTRL_DIVEN_OFS |                        log2_a << ACRYP_RF_MMACCTRL_COE0_ENC_OFS | log2_b << ACRYP_RF_MMACCTRL_COE1_ENC_OFS | log2_c << ACRYP_RF_MMACCTRL_COE2_ENC_OFS;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);

    if (two_opers == 0) {
        acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s) | ACRYP_RF_VARADDR1_ADDR4(Addr_z);
    } else {
        acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s);
    }
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MMAC;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
void acryp_background_config_opmod(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen_a, uint32_t datalen_b)
{
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_FIELD);

    acryp->CONTEXT0 |= field;
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(datalen_b) | ACRYP_RF_DATALEN_LEN_B(datalen_a);
}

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
uint8_t acryp_op_mod_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t mod_type)
{
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->CTRLOPT &= ~ACRYP_RF_CTRLOPT_MOD_OPT;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a) | ACRYP_RF_VARADDR0_ADDR2(Addr_b);
    acryp->CTRLOPT |= mod_type;
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MOD;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
void acryp_background_config_opinv(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen)
{
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);

    acryp->CONTEXT0 |= field;
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(datalen);
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(datalen + 1);
}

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
uint8_t acryp_op_inv_func(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_A, uint32_t Addr_v, uint32_t Addr_a, uint32_t Addr_b)
{
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_a) | ACRYP_RF_VARADDR1_ADDR4(Addr_b);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_A) | ACRYP_RF_VARADDR2_ADDR6(Addr_v);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
void acryp_background_config_opmul(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen_a, uint32_t datalen_b)
{
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);

    acryp->CONTEXT0 |= field;
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(datalen_a) | ACRYP_RF_DATALEN_LEN_B(datalen_b);
}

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
uint8_t acryp_op_mul_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_s)
{
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a) | ACRYP_RF_VARADDR0_ADDR2(Addr_b);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MUL;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
void acryp_background_config_opinv_n0(ACRYP_TypeDef* acryp, uint32_t field, uint32_t datalen)
{
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);

    acryp->CONTEXT0 |= field;
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(datalen);
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(datalen + 1);
}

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
uint8_t acryp_op_invn0_func(ACRYP_TypeDef* acryp, uint32_t Addr_n)
{
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK);
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

/**
  * @brief  ACRYP OP INV_N0 function.
  *
  * @param  acryp Select the ACRYP peripheral.
  *         This parameter can the following values:
  *         ACRYP0.
  * @param  Addr_n OP INV_N0 operand n ACRYP sram offset address.
  * @param  Addr_rr OP INV_N0 operand rr ACRYP sram offset address.
  */
void acryp_rrmodn_addr_config(ACRYP_TypeDef* acryp, uint32_t Addr_n, uint32_t Addr_rr)
{
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK);
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n) | ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);
}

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
uint8_t acryp_montmult_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr)
{
    uint32_t len_n = mpi_n->n;

    uint32_t Addr_n = (uint32_t)(ADDR32(mpi_n->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_rr = (uint32_t)(ADDR32(mpi_rr->p) - ACRYP0_RAM_BASE)/4;

    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n) | ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;
    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);

    return 0;
}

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
uint8_t acryp_montmult_background_init_addr(ACRYP_TypeDef* acryp, uint32_t field, uint32_t Addr_n, uint32_t Addr_rr, uint32_t len_n, uint32_t len_rr)
{
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n) | ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;
    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);
    
    return 0;
}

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
uint8_t acryp_op_montmult_func(ACRYP_TypeDef* acryp, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_s, uint32_t montmult_type)
{
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->CTRLOPT &= ~ACRYP_RF_CTRLOPT_NORMALIZE;

    if (montmult_type == ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT) {
        acryp->CTRLOPT |= ACRYP_RF_CTRLOPT_NORMALIZE_MM_MULT;
        acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a) | ACRYP_RF_VARADDR0_ADDR2(Addr_b);
    } else if (montmult_type == ACRYP_RF_CTRLOPT_NORMALIZE_MM_EXIT) {
        acryp->CTRLOPT |= ACRYP_RF_CTRLOPT_NORMALIZE_MM_EXIT;
        acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a);
    }
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MONTMULT;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_mexp_func(ACRYP_TypeDef* acryp, mpi* mpi_e, mpi* mpi_n, uint32_t Addr_s)
{
    uint8_t N_len_e = mpi_e->n;

    uint32_t Addr_e = (uint32_t)(ADDR32(mpi_e->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_n = (uint32_t)(ADDR32(mpi_n->p) - ACRYP0_RAM_BASE)/4;

    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->KEYSIZE = N_len_e * 32;
    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_e) | ACRYP_RF_VARADDR0_ADDR2(Addr_n);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MEXP;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_mexp_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_e, uint8_t N_len_e, uint32_t Addr_n, uint32_t Addr_s)
{
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->KEYSIZE = N_len_e * 32;
    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_e) | ACRYP_RF_VARADDR0_ADDR2(Addr_n);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_s);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MEXP;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
void acryp_ecc_sw_background_config(ACRYP_TypeDef* acryp, uint32_t field, uint32_t len_n, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_n_m2)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);

    /*config datalen*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*config n rr*/
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n) | ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr) | field;

    /*config a b*/
    acryp->CONTEXT2 &= ~(ACRYP_RF_CONTEXT2_ADDR_B_MASK | ACRYP_RF_CONTEXT2_ADDR_A_MASK);
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_b) | ACRYP_RF_CONTEXT2_ADDR_A(Addr_a);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);
}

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
void acryp_ecc_ed_mm_background_config(ACRYP_TypeDef* acryp, uint32_t field, uint32_t len_n, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_d, uint32_t Addr_n_m2)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);

    /*config datalen*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*config n rr*/
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n) | ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr) | field;

    /*config d*/
    acryp->CONTEXT2 &= ~ACRYP_RF_CONTEXT2_ADDR_B_MASK;
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_d);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);
}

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
uint8_t acryp_ecc_sw_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr, mpi* mpi_a, mpi* mpi_b, mpi* mpi_n_m2)
{
    uint32_t len_n = mpi_n->n;

    uint32_t Addr_n = (uint32_t)(ADDR32(mpi_n->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_rr = (uint32_t)(ADDR32(mpi_rr->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_a = (uint32_t)(ADDR32(mpi_a->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_b = (uint32_t)(ADDR32(mpi_b->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_n_m2 = (uint32_t)(ADDR32(mpi_n_m2->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;
    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*only tell ACRYP R2 addr*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);

    /*Montmult a * R2*/
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a) | ACRYP_RF_VARADDR0_ADDR2(Addr_rr);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_a);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MONTMULT;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*Montmult b * R2*/
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_b) | ACRYP_RF_VARADDR0_ADDR2(Addr_rr);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_b);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MONTMULT;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    acryp->CONTEXT2 &= ~(ACRYP_RF_CONTEXT2_ADDR_B_MASK | ACRYP_RF_CONTEXT2_ADDR_A_MASK);
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_b) | ACRYP_RF_CONTEXT2_ADDR_A(Addr_a);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);

    return 0;
}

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
uint8_t acryp_ecc_sw_background_init_addr(ACRYP_TypeDef* acryp, uint32_t field, uint32_t Addr_n, uint32_t Addr_rr, uint32_t Addr_a, uint32_t Addr_b, uint32_t Addr_n_m2, uint32_t len_n)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;
    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*only tell ACRYP R2 addr*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);

    /*Montmult a * R2*/
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_a) | ACRYP_RF_VARADDR0_ADDR2(Addr_rr);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_a);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MONTMULT;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*Montmult b * R2*/
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_b) | ACRYP_RF_VARADDR0_ADDR2(Addr_rr);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_b);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MONTMULT;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    acryp->CONTEXT2 &= ~(ACRYP_RF_CONTEXT2_ADDR_B_MASK | ACRYP_RF_CONTEXT2_ADDR_A_MASK);
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_b) | ACRYP_RF_CONTEXT2_ADDR_A(Addr_a);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);

    return 0;
}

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
uint8_t acryp_ecc_ed_mm_background_init(ACRYP_TypeDef* acryp, uint32_t field, mpi* mpi_n, mpi* mpi_rr, mpi* mpi_d, mpi* mpi_n_m2)
{
    uint32_t len_n = mpi_n->n;

    uint32_t Addr_n = (uint32_t)(ADDR32(mpi_n->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_rr = (uint32_t)(ADDR32(mpi_rr->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_d = (uint32_t)(ADDR32(mpi_d->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_n_m2 = (uint32_t)(ADDR32(mpi_n_m2->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;

    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*only tell ACRYP R2 addr*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);

    /*config d*/
    acryp->CONTEXT2 &= ~ACRYP_RF_CONTEXT2_ADDR_B_MASK;
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_d);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);

    return 0;
}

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
                                      uint32_t len_n)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->CONTEXT0 &= ~(ACRYP_RF_CONTEXT0_ADDR_N_MASK | ACRYP_RF_CONTEXT0_ADDR_R2_MASK | ACRYP_RF_CONTEXT0_FIELD);
    acryp->CONTEXT0 |= field;
    acryp->VARSIZE = ACRYP_RF_VARSIZE_SIZE(len_n + 1);

    /*INV_N0 background*/
    acryp->DATALEN &= ~(ACRYP_RF_DATALEN_LEN_A_MASK | ACRYP_RF_DATALEN_LEN_B_MASK);
    acryp->DATALEN |= ACRYP_RF_DATALEN_LEN_A(len_n);

    /*INV_N0 process*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_N(Addr_n);
    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_INV_N0;

    /* Wait Until OP_INVN0 done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    /*only tell ACRYP R2 addr*/
    acryp->CONTEXT0 |= ACRYP_RF_CONTEXT0_ADDR_R2(Addr_rr);

    /*RRmodN process*/
    acryp_rrmodn_fast(acryp, Addr_rr, Addr_n, len_n, 3, field);

    /*config d*/
    acryp->CONTEXT2 &= ~ACRYP_RF_CONTEXT2_ADDR_B_MASK;
    acryp->CONTEXT2 |= ACRYP_RF_CONTEXT2_ADDR_B(Addr_d);

    /*config n_m2*/
    acryp->CONTEXT1 &= ~ACRYP_RF_CONTEXT1_N_M2_MASK;
    acryp->CONTEXT1 |= ACRYP_RF_CONTEXT1_N_M2(Addr_n_m2);

    return 0;
}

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
uint8_t acryp_op_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form)
{
    uint8_t N_len_key = mpi_key->n;

    uint32_t Addr_x = (uint32_t)(ADDR32(mpi_x->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_y = (uint32_t)(ADDR32(mpi_y->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_z = (uint32_t)(ADDR32(mpi_z->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_key = (uint32_t)(ADDR32(mpi_key->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->KEYT &= ~ACRYP_RF_KEYT_K_T1_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_z);
    acryp->KEYSIZE |= (uint32_t)(N_len_key * 32);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_key);
    acryp->CTRLOPT |= result_form;

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_KMUL;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_kmul_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_key, uint32_t N_len_key, uint32_t result_form)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->KEYT &= ~ACRYP_RF_KEYT_K_T1_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_z);
    acryp->KEYSIZE |= (uint32_t)(N_len_key * 32);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_key);
    acryp->CTRLOPT |= result_form;

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_KMUL;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_point_add_func(ACRYP_TypeDef* acryp, mpi* mpi_px, mpi* mpi_py, mpi* mpi_pz, mpi* mpi_qx, mpi* mpi_qy, uint32_t field)
{
    uint32_t Addr_px = (uint32_t)(ADDR32(mpi_px->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_py = (uint32_t)(ADDR32(mpi_py->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_pz = (uint32_t)(ADDR32(mpi_pz->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qx = (uint32_t)(ADDR32(mpi_qx->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qy = (uint32_t)(ADDR32(mpi_qy->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_px) | ACRYP_RF_VARADDR0_ADDR2(Addr_py);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_pz) | ACRYP_RF_VARADDR1_ADDR4(Addr_qx);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_qy);

    if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2 == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GF2_PADD;
    } else if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GFP_PADD;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_point_add_func_addr(ACRYP_TypeDef* acryp, uint32_t Addr_px, uint32_t Addr_py, uint32_t Addr_pz, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t field)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_px) | ACRYP_RF_VARADDR0_ADDR2(Addr_py);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_pz) | ACRYP_RF_VARADDR1_ADDR4(Addr_qx);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_qy);

    if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2 == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GF2_PADD;
    } else if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GFP_PADD;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_double_func(ACRYP_TypeDef* acryp, uint32_t Addr_px, uint32_t Addr_py, uint32_t Addr_pz, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t Addr_qz, uint32_t field)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_px) | ACRYP_RF_VARADDR0_ADDR2(Addr_py);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_pz) | ACRYP_RF_VARADDR1_ADDR4(Addr_qx);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_qy) | ACRYP_RF_VARADDR2_ADDR6(Addr_qz);

    if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GF2 == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GF2_PDBL;
    } else if (ACRYP_RF_CONTEXT0_FIELD_FIELD_GFP == field) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_GFP_PDBL;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ptc_func(ACRYP_TypeDef* acryp, uint32_t Addr_xjr, uint32_t Addr_yjr, uint32_t Addr_zjr)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_xjr) | ACRYP_RF_VARADDR0_ADDR2(Addr_yjr);
    acryp->VARADDR1 = ACRYP_RF_VARADDR1_ADDR3(Addr_zjr);

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_PTC;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_mmcurve_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form)
{
    uint8_t N_len_key = mpi_key->n;

    uint32_t Addr_x = (uint32_t)(ADDR32(mpi_x->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_y = (uint32_t)(ADDR32(mpi_y->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_z = (uint32_t)(ADDR32(mpi_z->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_key = (uint32_t)(ADDR32(mpi_key->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->KEYT &= ~ACRYP_RF_KEYT_K_T1_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_z);
    acryp->KEYSIZE |= (uint32_t)(N_len_key * 32);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_key);
    acryp->CTRLOPT |= result_form;

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_MMCURVE;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_curve_kmul_func(ACRYP_TypeDef* acryp, mpi* mpi_x, mpi* mpi_y, mpi* mpi_z, mpi* mpi_key, uint32_t result_form, uint8_t edwards_curve)
{
    uint8_t N_len_key = mpi_key->n;

    uint32_t Addr_x = (uint32_t)(ADDR32(mpi_x->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_y = (uint32_t)(ADDR32(mpi_y->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_z = (uint32_t)(ADDR32(mpi_z->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_key = (uint32_t)(ADDR32(mpi_key->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~ACRYP_RF_VARADDR1_ADDR3_MASK;
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->KEYT &= ~ACRYP_RF_KEYT_K_T1_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_z);
    acryp->KEYSIZE |= (uint32_t)(N_len_key * 32);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_key);
    acryp->CTRLOPT |= result_form;

    if (MONTGOMERY_CURVE_25519 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED25519KMUL;
    } else if (MONTGOMERY_CURVE_448 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED448KMUL;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_curve_kmul_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_x, uint32_t Addr_y, uint32_t Addr_z, uint32_t Addr_key, uint8_t N_len_key, uint32_t result_form, uint8_t edwards_curve)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~ACRYP_RF_VARADDR1_ADDR3_MASK;
    acryp->KEYSIZE &= ~ACRYP_RF_KEYSIZE_ECC_RSA_MASK;
    acryp->KEYT &= ~ACRYP_RF_KEYT_K_T1_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_x) | ACRYP_RF_VARADDR0_ADDR2(Addr_y);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_z);
    acryp->KEYSIZE |= (uint32_t)(N_len_key * 32);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_key);
    acryp->CTRLOPT |= result_form;

    if (MONTGOMERY_CURVE_25519 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED25519KMUL;
    } else if (MONTGOMERY_CURVE_448 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED448KMUL;
    }
    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_curve_add_func(ACRYP_TypeDef* acryp, mpi* mpi_gx, mpi* mpi_gy, mpi* mpi_gz, mpi* mpi_gt, mpi* mpi_qx, mpi* mpi_qy, mpi* mpi_qz, mpi* mpi_qt, uint8_t edwards_curve)
{
    uint32_t Addr_gx = (uint32_t)(ADDR32(mpi_gx->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_gy = (uint32_t)(ADDR32(mpi_gy->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_gz = (uint32_t)(ADDR32(mpi_gz->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_gt = (uint32_t)(ADDR32(mpi_gt->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qx = (uint32_t)(ADDR32(mpi_qx->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qy = (uint32_t)(ADDR32(mpi_qy->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qz = (uint32_t)(ADDR32(mpi_qz->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_qt = (uint32_t)(ADDR32(mpi_qt->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);
    acryp->KEYT &= ~(ACRYP_RF_KEYT_K_T1_MASK | ACRYP_RF_KEYT_T2_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_gx) | ACRYP_RF_VARADDR0_ADDR2(Addr_gy);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_gz) | ACRYP_RF_VARADDR1_ADDR4(Addr_qx);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_qy) | ACRYP_RF_VARADDR2_ADDR6(Addr_qz);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_gt) | ACRYP_RF_KEYT_T2(Addr_qt);

    if (MONTGOMERY_CURVE_25519 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED25519PADD;
    } else if (MONTGOMERY_CURVE_448 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED448PADD;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_curve_add_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_gx, uint32_t Addr_gy, uint32_t Addr_gz, uint32_t Addr_gt, uint32_t Addr_qx, uint32_t Addr_qy, uint32_t Addr_qz, uint32_t Addr_qt, uint8_t edwards_curve)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~(ACRYP_RF_VARADDR1_ADDR3_MASK | ACRYP_RF_VARADDR1_ADDR4_MASK);
    acryp->VARADDR2 &= ~(ACRYP_RF_VARADDR2_ADDR5_MASK | ACRYP_RF_VARADDR2_ADDR6_MASK);
    acryp->KEYT &= ~(ACRYP_RF_KEYT_K_T1_MASK | ACRYP_RF_KEYT_T2_MASK);

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_gx) | ACRYP_RF_VARADDR0_ADDR2(Addr_gy);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_gz) | ACRYP_RF_VARADDR1_ADDR4(Addr_qx);
    acryp->VARADDR2 |= ACRYP_RF_VARADDR2_ADDR5(Addr_qy) | ACRYP_RF_VARADDR2_ADDR6(Addr_qz);
    acryp->KEYT |= ACRYP_RF_KEYT_K_T1(Addr_gt) | ACRYP_RF_KEYT_T2(Addr_qt);

    if (MONTGOMERY_CURVE_25519 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED25519PADD;
    } else if (MONTGOMERY_CURVE_448 == edwards_curve) {
        acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED448PADD;
    }

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_ptc_func(ACRYP_TypeDef* acryp, mpi* mpi_gx, mpi* mpi_gy, mpi* mpi_gz)
{
    uint32_t Addr_gx = (uint32_t)(ADDR32(mpi_gx->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_gy = (uint32_t)(ADDR32(mpi_gy->p) - ACRYP0_RAM_BASE)/4;
    uint32_t Addr_gz = (uint32_t)(ADDR32(mpi_gz->p) - ACRYP0_RAM_BASE)/4;

    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~ACRYP_RF_VARADDR1_ADDR3_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_gx) | ACRYP_RF_VARADDR0_ADDR2(Addr_gy);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_gz);

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED_PTC;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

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
uint8_t acryp_op_ed_ptc_func_bak(ACRYP_TypeDef* acryp, uint32_t Addr_gx, uint32_t Addr_gy, uint32_t Addr_gz)
{
    acryp->CTRLOPT &= ~(ACRYP_RF_CTRLOPT_NORMALIZE | ACRYP_RF_CTRLOPT_MOD_OPT | ACRYP_RF_CTRLOPT_PTC);
    acryp->VARADDR0 &= ~(ACRYP_RF_VARADDR0_ADDR1_MASK | ACRYP_RF_VARADDR0_ADDR2_MASK);
    acryp->VARADDR1 &= ~ACRYP_RF_VARADDR1_ADDR3_MASK;

    acryp->VARADDR0 |= ACRYP_RF_VARADDR0_ADDR1(Addr_gx) | ACRYP_RF_VARADDR0_ADDR2(Addr_gy);
    acryp->VARADDR1 |= ACRYP_RF_VARADDR1_ADDR3(Addr_gz);

    acryp->OPCODE = ACRYP_RF_OPCODE_CMD_OP_ED_PTC;

    /* Wait Until Process done */
    while (acryp->INTST != ACRYP_RF_INTST_STA);

    return 0;
}

/**
  * @brief  Enables or disables the ACRYP interrupts.
  *
  * @param  acryp the struct of ACRYP peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE. 
  */
void acryp_it_config(ACRYP_TypeDef* acryp, ControlStatus NewState)
{
    if (NewState != DISABLE) {
        /* Enable the ACRYP interrupt */
        acryp->INTEN |= ACRYP_RF_INTEN_EN;
    } else {
        /* Disable the acryp interrupt */
        acryp->INTEN &= ~ACRYP_RF_INTEN_EN;
    }
}

/**
  * @brief  Clear the interrupt statue.	
  *
  * @param  acryp the struct of ACRYP peripheral
  */
void acryp_clear_it_status(ACRYP_TypeDef* acryp)
{
    acryp->INTST |= ACRYP_RF_INTST_STA;
}

/**
  * @brief  Get the interrupt statue.	
  *
  * @param  acryp the struct of ACRYP peripheral
  *
  * @retval SET The interrupt has occurred
  * @retval RESET The interrupt has not occurred
  */
FlagStatus acryp_get_it_status(ACRYP_TypeDef* acryp)
{
    /* Check the status of interrupt */
    if (acryp->INTST & ACRYP_RF_INTST_STA) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief  Get ACRYP RTL version
  *
  * @param  acryp the struct of ACRYP peripheral
  *
  * @return the version of the ACRYP
  */
uint32_t  acryp_get_ip_version(ACRYP_TypeDef* acryp)
{
    return acryp->IP_VER & ACRYP_RF_IP_VER_VAL;
}

/**
  * @brief  Get ACRYP gitlab version
  *
  * @param  acryp the struct of ACRYP peripheral
  *
  * @return the gitlab version of the ACRYP
  */
uint32_t  acryp_get_git_version(ACRYP_TypeDef* acryp)
{
    return acryp->GIT_VER;
}
