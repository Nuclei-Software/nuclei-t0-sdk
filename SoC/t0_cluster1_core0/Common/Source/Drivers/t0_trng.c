/* Includes ------------------------------------------------------------------*/
#include "t0_trng.h"

/*!
 * \file     t0_trng.c
 * \brief    This file contains all the functions prototypes for the TRNG firmware
 */

/**
  * @brief  Init the TRNG configuration and work mode.
  *
  * @param  trng the struct of TRNG peripheral
  * @param  TRNG_InitStruct point to TRNG_InitTypeDef struct
  */
void trng_init(TRNG_TypeDef* trng, TRNG_InitTypeDef* TRNG_InitStruct)
{
  
    trng->CTRL &= ~( TRNG_CTRL_RAW_SEL | TRNG_CTRL_STOP_OUTPUT | TRNG_CTRL_BOOT_PH_EN | TRNG_CTRL_DBG_MODE_EN);
    
    trng->TIMER &= ~(TRNG_TIMER_TICK_SCALE_MASK | TRNG_TIMER_INIT_T_MASK |TRNG_TIMER_SLEEP_OPT_MASK | TRNG_TIMER_PP_RD_TH_MASK | TRNG_TIMER_DATA_READY_CNT_TH_MASK);
    trng->TIMER |= (TRNG_InitStruct->TRNG_Tick_Scale << TRNG_TIMER_TICK_SCALE_OFS); 
    trng->TIMER |= (TRNG_InitStruct->TRNG_Init_Time  << TRNG_TIMER_INIT_T_OFS);
    trng->TIMER |= (TRNG_InitStruct->TRNG_Sleep_Opt  << TRNG_TIMER_SLEEP_OPT_OFS);
    trng->TIMER |= TRNG_TIMER_DATA_READY_CNT_TH(TRNG_InitStruct->TRNG_Data_Ready_Cnt_Th);
    trng->TIMER |= TRNG_TIMER_PP_RD_TH(TRNG_InitStruct->TRNG_Pp_Rd_Th);
  
    trng->NOISRC_0 &= ~(TRNG_NOISRC_0_SRC_EN_MASK | TRNG_NOISRC_0_COMBINE_PP | TRNG_NOISRC_0_COMBINE_HT | TRNG_NOISRC_0_RINGS_0_EN_MASK | TRNG_NOISRC_0_RINGS_1_EN_MASK);
    trng->NOISRC_0 |= (TRNG_InitStruct->TRNG_Src_En << TRNG_NOISRC_0_SRC_EN_OFS);
    trng->NOISRC_0 |= (TRNG_InitStruct->TRNG_Cb_Pp << TRNG_NOISRC_0_COMBINE_PP_OFS);
    trng->NOISRC_0 |= (TRNG_InitStruct->TRNG_Cb_Ht << TRNG_NOISRC_0_COMBINE_HT_OFS);
    trng->NOISRC_0 |= (TRNG_InitStruct->TRNG_R0_En  << TRNG_NOISRC_0_RINGS_0_EN_OFS);
    trng->NOISRC_0 |= (TRNG_InitStruct->TRNG_R1_En  << TRNG_NOISRC_0_RINGS_1_EN_OFS);

    trng->NOISRC_1 &= ~(TRNG_NOISRC_1_RINGS_2_EN_MASK | TRNG_NOISRC_1_RINGS_3_EN_MASK);
    trng->NOISRC_1 |=(TRNG_InitStruct->TRNG_R2_En  << TRNG_NOISRC_1_RINGS_2_EN_OFS);
    trng->NOISRC_1 |=(TRNG_InitStruct->TRNG_R3_En  << TRNG_NOISRC_1_RINGS_3_EN_OFS);
    
    trng->PP_CTRL &= ~(TRNG_PP_CTRL_COND_EN | TRNG_PP_CTRL_COND_DUP_CHK_EN | TRNG_PP_CTRL_COND_KEYSIZE_MASK | TRNG_PP_CTRL_COND_BLK_LEN_MASK);
    trng->PP_CTRL |= (TRNG_PP_CTRL_COND_EN_VAL(TRNG_InitStruct->TRNG_Cond_En) | TRNG_PP_CTRL_COND_DUP_CHK_EN_VAL(TRNG_InitStruct->TRNG_Dup_Chk_En) | TRNG_PP_CTRL_COND_KEYSIZE(TRNG_InitStruct->TRNG_Cond_Keysize) | TRNG_PP_CTRL_COND_BLK_LEN(TRNG_InitStruct->TRNG_Cond_Blk_Len));
    
    trng->FIX_BIAS &= ~(TRNG_FIX_BIAS_VNC_EN_MASK | TRNG_FIX_BIAS_SIMPLE_FLIP_EN_MASK);
    trng->FIX_BIAS |= (TRNG_InitStruct->TRNG_Vnc_En << TRNG_FIX_BIAS_VNC_EN_OFS);
    trng->FIX_BIAS |= (TRNG_InitStruct->TRNG_SimpFlip_En << TRNG_FIX_BIAS_SIMPLE_FLIP_EN_OFS);

    trng->HT_CTRL |= (TRNG_HT_CTRL_TEST_POKER_EN | TRNG_HT_CTRL_TEST_REPCNT_EN | TRNG_HT_CTRL_TEST_ADPPRP_EN | TRNG_HT_CTRL_TEST_MONBIT_EN | TRNG_HT_CTRL_TEST_RUNS_EN | TRNG_HT_CTRL_FAIL2ALERT_TH(2));
    trng->HT_CTRL &= (~TRNG_HT_CTRL_TEST_SCOPE);

    trng->HTTH_REPCNT |= TRNG_HTTH_REPCNT_REPCNT_TH(62);

    trng->HTTHLO_ADPPRP &=~TRNG_HTTHLO_ADPPRP_ADPPRP_TH_LO_MASK;
    trng->HTTHLO_ADPPRP |= TRNG_HTTHLO_ADPPRP_ADPPRP_TH_LO(14);

    trng->HTTHHI_ADPPRP &=~TRNG_HTTHHI_ADPPRP_ADPPRP_TH_HI_MASK;
    trng->HTTHHI_ADPPRP |= TRNG_HTTHHI_ADPPRP_ADPPRP_TH_HI(1010);

    trng->HTTHLO_MONBIT &=~ TRNG_HTTHLO_MONBIT_MONBIT_TH_LO_MASK;
    trng->HTTHLO_MONBIT |= TRNG_HTTHLO_MONBIT_MONBIT_TH_LO(9654);

    trng->HTTHHI_MONBIT &=~ TRNG_HTTHHI_MONBIT_MONBIT_TH_HI_MASK;    
    trng->HTTHHI_MONBIT |= TRNG_HTTHHI_MONBIT_MONBIT_TH_HI(10346);

    trng->HTTHLO_POKER &=~ TRNG_HTTHLO_POKER_POKER_TH_LO_MASK;
    trng->HTTHLO_POKER |= TRNG_HTTHLO_POKER_POKER_TH_LO(1562821);

    trng->HTTHHI_POKER &=~ TRNG_HTTHHI_POKER_POKER_TH_HI_MASK;
    trng->HTTHHI_POKER |= TRNG_HTTHHI_POKER_POKER_TH_HI(1580438);
}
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
void trng_cmd(TRNG_TypeDef* trng, uint8_t Trng_Fun, ControlStatus NewState)
{
    if ( NewState != DISABLE ) {
        trng->CTRL |= Trng_Fun;
    } else {
        trng->CTRL &= ~Trng_Fun;
    }
}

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
void trng_health_cmd(TRNG_TypeDef* trng, uint32_t Trng_Fun, ControlStatus NewState)
{
    if ( NewState != DISABLE ) {
        trng->HT_CTRL |= Trng_Fun;
    } else {
        trng->HT_CTRL &= ~Trng_Fun;
    }
}

/**
  * @brief  Read the status of the source_ind field.
  *
  * @param  trng the struct of TRNG peripheral
  * @return the value of source_ind.
  */
uint8_t trng_noi_src0_stats(TRNG_TypeDef* trng)
{
    uint8_t ro_statues;

    ro_statues = (trng->NOISRC_0 >> RO_NUM_OFFSET) & RO_ALL;
    return ro_statues;
}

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
void trng_it_config(TRNG_TypeDef* trng, ControlStatus NewState, uint8_t Trng_Int_Src)
{
    if ( NewState != DISABLE ) {
        /* Enable the TRNG interrupt */
        trng->INTEN |= Trng_Int_Src;
    } else {
        /* Disable the TRNG interrupt */
        trng->INTEN &= Trng_Int_Src;
    }
}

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
void trng_clear_it_pending_bit(TRNG_TypeDef* trng, uint8_t Trng_Int_Src)
{
    /* Clear the selected TRNG interrupt pending bit */
    trng->INTSRC |= Trng_Int_Src;
}

/**
  * @brief  Get the interrupt statue bits.
  *
  * @param  trng the struct of TRNG peripheral			
  * @return The value of interrupt statue bits
  */
uint8_t trng_get_it_status(TRNG_TypeDef* trng)
{
    uint8_t bitstatus = 0;
    /* Check the status of FIFO_NEMP interrupt */
    if (( trng->INTST & TRNG_INTST_DATA_READY ) != (uint8_t)RESET ) {
        bitstatus |= TRNG_INTST_DATA_READY;
    } else {
        bitstatus &= ~TRNG_INTST_DATA_READY;
    }

    /* Check the status of FIFO_FULL interrupt */
    if (( trng->INTST & TRNG_INTST_SW_IN_EMPTY ) != (uint8_t)RESET ) {
        bitstatus |= TRNG_INTST_SW_IN_EMPTY;
    } else {
        bitstatus &= ~TRNG_INTST_SW_IN_EMPTY;
    }

    /* Check the status of HLTH_CHK1 interrupt */
    if (( trng->INTST & TRNG_INTST_HEALTH_ALERT ) != (uint8_t)RESET ) {
        bitstatus |= TRNG_INTST_HEALTH_ALERT;
    } else {
        bitstatus &= ~TRNG_INTST_HEALTH_ALERT;
    }

    if (( trng->INTST & TRNG_INTST_RECOV_ERR ) != (uint8_t)RESET ) {
        bitstatus |= TRNG_INTST_RECOV_ERR;
    } else {
        bitstatus &= ~TRNG_INTST_RECOV_ERR;
    }

    if (( trng->INTST & TRNG_INTST_FATAL_ERR ) != (uint8_t)RESET ) {
        bitstatus |= TRNG_INTST_FATAL_ERR;
    } else {
        bitstatus &= ~TRNG_INTST_FATAL_ERR;
    }

    /* Return the Trng_Int_Src status */
    return bitstatus;
}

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
void trng_int_lan(TRNG_TypeDef* trng, uint8_t Trng_Int_Src)
{
    trng->INTSET |= Trng_Int_Src;
}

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
void trng_int_lan_clr(TRNG_TypeDef* trng, uint8_t Trng_Int_Src)
{
    trng->INTSET &= ~Trng_Int_Src;
}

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
FlagStatus trng_get_init_done_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->ST & TRNG_ST_INIT_DONE ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return bitstatus;
}

/**
  * @brief  Get trng status.
  *
  * @param  trng the struct of TRNG peripheral			
  * @param  Trng_Flag
  *           This parameter can be: 
  *             @arg TRNG_ST_OFIFO_EMPTY: OFIFO is empty flag.
  *             @arg TRNG_ST_OFIFO_FULL: OFIFO is full flag.
  *             @arg TRNG_ST_AFIFO_EMPTY: asynchronous FIFO is empty flag, only used in debug mode.
  *             @arg TRNG_ST_UNPK_FIFO_EMPTY: unpacker FIFO is empty flag.
  *             @arg TRNG_ST_UNPK_FIFO_FULL: unpacker FIFO is full flag.
  *             @arg TRNG_ST_FAILURE_OVERCAFIPS: Failure of any FIPS health tests flag.
  *             @arg TRNG_ST_FAILURE_OVERCAAIS: Failure of any AIS health tests flag.
  *             @arg TRNG_ST_BUSY: trng is busy flag.
  *             @arg TRNG_ST_BTPH_CMPL_ST: Boot phase completion status flag, is valid when TRNG_ST_BTPH_DONE is set. 
  *             @arg TRNG_ST_BTPH_DONE: Boot phase has finished flag.
  *             @arg TRNG_ST_INIT_DONE: OFIFO is empty flag.
  *
  * @retval SET Noise source initialization is done 
  * @retval RESET Noise source initialization is not finish
  */
FlagStatus trng_get_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->ST & TRNG_ST_INIT_DONE ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return bitstatus;
}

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
FlagStatus trng_get_data_valid_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->DAT_V & Trng_Flag ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return bitstatus;
}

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
FlagStatus trng_get_debug_data_valid_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->DBG_DAT_V & Trng_Flag ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return bitstatus;
}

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
FlagStatus trng_get_flag_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->ST & Trng_Flag ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return  bitstatus;
}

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
FlagStatus trng_rcve_err_flag_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    FlagStatus bitstatus = RESET;

    if ( trng->RCVE & Trng_Flag ) {
        bitstatus = SET;
    } else {
	    bitstatus = RESET;
    }
    return  bitstatus;
}

/**
  * @brief  Get the TRNG random data.
  *
  * @param  trng the struct of TRNG peripheral
  *
  * @return The TRNG random data.
  */
uint32_t trng_get_random_number(TRNG_TypeDef* trng)
{
    /* Return the 32 bit random number from the TRNG_DAT register */
    return trng->DAT;
}

/**
  * @brief  Get the TRNG dbg random data.
  *
  * @param  trng the struct of TRNG peripheral
  *			
  * @return The TRNG dbg random data.
  */
uint32_t trng_get_dbg_number(TRNG_TypeDef* trng)
{
    /* Return the 32 bit random number from the DBG_DAT register */
    return trng->DBG_DAT;
}

/**
  * @brief  Get TRNG IP version
  *
  * @param  trng the struct of TRNG peripheral
  *
  * @return IP version number of the TRNG
  */
uint32_t  trng_get_ip_version(TRNG_TypeDef* trng)
{
    return trng->IP_VER;
}

/**
  * @brief  Get TRNG Git version
  *
  * @param  trng the struct of TRNG peripheral
  *
  * @return Git version number of the TRNG
  */
uint32_t  trng_get_git_version(TRNG_TypeDef* trng)
{
    return trng->GIT_VER;
}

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
FlagStatus trng_get_debug_status(TRNG_TypeDef* trng, uint32_t Trng_Flag)
{
    if (trng->DBG_ST & Trng_Flag) {
        return SET;
    } else {
        return RESET;
    }
}
