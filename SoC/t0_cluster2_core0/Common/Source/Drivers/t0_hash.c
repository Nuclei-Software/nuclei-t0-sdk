#include "t0_hash.h"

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
void hash_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct)
{
    uint32_t temp;

    /* Configure the Algorithm used, algorithm mode and the datatype */
    temp = hash->CTRL;
    temp &= ~ (HASH_RF_CTRL_DMAEN | HASH_RF_CTRL_ALGO_MASK | HASH_RF_CTRL_DATATYPE_MASK | HASH_RF_CTRL_LAST | HASH_RF_CTRL_MODE | HASH_RF_CTRL_FST_SEG);
    temp |= (HASH_InitStruct->HASH_DmaEn | HASH_InitStruct->HASH_AlgoSelection | HASH_InitStruct->HASH_AlgoMode | HASH_InitStruct->HASH_DataType | HASH_InitStruct->HASH_Last_Seg | HASH_InitStruct->HASH_First_Seg);
    hash->CTRL = temp; 

    /* Set Bus TimeOut Parameter */ 
    hash->TIM &= ~HASH_RF_TIM_OUT_MASK;
    hash->TIM |= HASH_InitStruct->HASH_TimeOut; 
}

/**
  * @brief  Initializes the HASH segment status according to the specified parameters
  *         in the HASH_InitStruct structure. 
  *
  * @param  hash the struct of hash peripheral         
  * @param  HASH_InitStruct pointer to a HASH_InitTypeDef structure that contains
  *         the configuration information for the HASH peripheral.
  */
void hash_seg_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct)
{
    /* Configure the Algorithm used, algorithm mode and the datatype */
    hash->CTRL &= ~ ( HASH_RF_CTRL_LAST | HASH_RF_CTRL_FST_SEG);
    hash->CTRL |= (HASH_InitStruct->HASH_Last_Seg | HASH_InitStruct->HASH_First_Seg);
}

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
void hash_seg_len_init(HASH_TypeDef* hash, HASH_InitTypeDef* HASH_InitStruct, HASH_SegLenInitTypeDef* HASH_SegLenInitStruct)
{
    if (HASH_InitStruct->HASH_AlgoSelection == HASH_RF_CTRL_ALGO_SHA_512 || HASH_InitStruct->HASH_AlgoSelection == HASH_RF_CTRL_ALGO_SHA384) {
        hash->TDAT0 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[0];
        hash->TDAT1 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[1];
        hash->TDAT2 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[2];
        hash->TDAT3 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[3];
    } else {
        hash->TDAT0 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[0];
        hash->TDAT1 = HASH_SegLenInitStruct->HASH_Seg_TotalLen[1];
    }

    hash->CDAT = HASH_SegLenInitStruct->HASH_Seg_CurrLen;
}

/**
  * @brief  Initializes the HASH Segment Current Length Registers according to the specified parameters
  *         in the HASH_SegLenInitStruct structure.
  *
  * @param  hash the struct of hash peripheral
  * @param  HASH_SegLenInitStruct pointer to a HASH_SenLenInitTypeDef structure that contains
  *         the configuration information for the HASH Segment Length Config Registers.
  */
void hash_seg_cur_len_init(HASH_TypeDef* hash, HASH_SegLenInitTypeDef* HASH_SegLenInitStruct)
{
    hash->CDAT = HASH_SegLenInitStruct->HASH_Seg_CurrLen;
}

/**
  * @brief  HASH Module Suspend Set.
  *
  * @param  hash the struct of hash peripheral
  * @param  NewState ENABLE or DISABLE
  */
void hash_suspend(HASH_TypeDef* hash, FunctionalState NewState)
{
    /* Set the HASH Suspend function */
    if (NewState != DISABLE)
        hash->CTRL |= HASH_RF_CTRL_SUSPEND;
    else
        hash->CTRL &= ~HASH_RF_CTRL_SUSPEND;
}

/**
  * @brief  HASH Module Resume Set.
  *
  * @param  hash the struct of hash peripheral
  * @param  NewState ENABLE or DISABLE
  */
void hash_resume(HASH_TypeDef* hash, FunctionalState NewState)
{
    /* Set the HASH Resume function */
    if (NewState != DISABLE)
        hash->CTRL |= HASH_RF_CTRL_RESUME;
    else
        hash->CTRL &= ~HASH_RF_CTRL_RESUME;
}

/**
  * @brief  Return the bits which stand for HASH Module support kinds what of Adlgo.
  *
  * @param  hash the struct of hash peripheral
  *
  * @return Return the bits which stand for a kind of Adlgo HASH Module supported.
  */
uint32_t hash_support_algo(HASH_TypeDef* hash)
{
    return hash->SUPORT;
}

/**
  * @brief  Init HASH HardWare.
  *
  * @param  hash the struct of hash peripheral
  */
void hash_ip_init(HASH_TypeDef* hash)
{
    hash->SFT_INI |= HASH_RF_SFT_INI_IP_INIT;
}

/**
  * @brief  Enables or disables the HASH Module
  * @note   The HASH Module is disabled by hardware after Disable.
  *
  * @param  hash the struct of hash peripheral
  * @param  NewState new state of the selected HASH Config.
  *          This parameter can be: ENABLE or DISABLE.
  */
void hash_cmd(HASH_TypeDef* hash, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the HASH */
        hash->CTRL |= HASH_RF_CTRL_HSH_HMC_EN;
    } else {
        /* Disable the hash */
        hash->CTRL &= ~HASH_RF_CTRL_HSH_HMC_EN;
    }
}

/**
  * @brief  Enables or disables the HASH DMA mode
  *
  * @param  hash the struct of hash peripheral
  * @param  NewState new state of the selected HASH Config.
  *          This parameter can be: ENABLE or DISABLE.
  */
void hash_dma_cmd(HASH_TypeDef* hash, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the DMA mode */
        hash->CTRL |= HASH_RF_CTRL_DMAEN;
    } else {
        /* Disable the DMA mode */
        hash->CTRL &= ~HASH_RF_CTRL_DMAEN;
    }
}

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
uint32_t hash_seg_length(HASH_TypeDef* hash, uint8_t Seg_Len)
{
    /* Write in the DIN register a new data */
    switch (Seg_Len) { 
        case 0:{return hash->CDAT;break;}
        case 1:{return hash->TDAT0;break;}
        case 2:{return hash->TDAT1;break;}
        case 3:{return hash->TDAT2;break;}
        case 4:{return hash->TDAT3;break;}
        default:{return hash->CDAT;break;}
    }
}

/**
  * @brief  Return HASH BLK_CNT Register Value.
  *
  * @param  hash the struct of hash peripheral
  *
  * @return HASH BLK_CNT Register Value.
  */
uint32_t hash_seg_blk_cnt(HASH_TypeDef* hash)
{
    return hash->BLK;
}

/**
  * @brief  Writes data in the Data Input FIFO
  *
  * @param  hash the struct of hash peripheral
  * @param  Data new data write into FIFO.
  */
void hash_data_in(HASH_TypeDef* hash, uint32_t Data)
{
    /* Write in the DIN register a new data */
    hash->FIFO = Data;
}

/**
  * @brief  Read data from Data FIFO
  *
  * @param  hash the struct of hash peripheral
  *
  * @return Data from FIFO.
  */
uint32_t hash_data_out(HASH_TypeDef* hash)
{
    /* Write in the DIN register a new data */
    return  hash->FIFO;
}

/**
  * @brief  Save the Hash peripheral Context.
  *
  * @param  hash the struct of hash peripheral 
  * @param  HASH_ContextSave pointer to a HASH_Context structure that contains
  *         the repository for current context.
  */
void hash_save_context(HASH_TypeDef* hash, HASH_Context* HASH_ContextSave)
{
    uint8_t i = 0;
  
    /* save context registers */
    HASH_ContextSave->HASH_INT_ENB = hash->INT_ENB;  
    HASH_ContextSave->HASH_CTRL = hash->CTRL & (~(HASH_RF_CTRL_SUSPEND | HASH_RF_CTRL_HSH_HMC_EN));      
    HASH_ContextSave->HASH_BLK_CNT  = hash->BLK;     
    for (i=0; i<=15;i++) {
        
        HASH_ContextSave->HASH_H[i] = HASH_DIGEST_REG(hash, i);
    }   
}

/**
  * @brief  Restore the Hash peripheral Context.
  *
  * @param  hash the struct of hash peripheral 
  * @param  HASH_ContextRestore pointer to a HASH_Context structure that contains
  *         the repository for saved context.
  */
void hash_restore_context(HASH_TypeDef* hash, HASH_Context* HASH_ContextRestore)  
{
    uint8_t i = 0;

    /* Initialize the hash processor */
    hash->SFT_INI |= HASH_RF_SFT_INI_IP_INIT; 
  
    /* restore context registers */
    hash->INT_ENB = HASH_ContextRestore->HASH_INT_ENB;   
    hash->BLK = HASH_ContextRestore->HASH_BLK_CNT;     
    hash->CTRL = HASH_ContextRestore->HASH_CTRL;
  
    /* continue restoring context registers */     
    for (i=0; i<=15;i++) {
        
        HASH_DIGEST_REG(hash, i) = HASH_ContextRestore->HASH_H[i];
    }   
}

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
void hash_it_config(HASH_TypeDef* hash, uint8_t HASH_IT, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the selected HASH interrupt */
        hash->INT_ENB |= HASH_IT;
    } else {
        /* Disable the selected hash interrupt */
        hash->INT_ENB &= (uint8_t) ~HASH_IT;
    }
}

/**
  * @brief  Checks whether the specified HASH flag is set or not.
  *
  * @param  hash the struct of hash peripheral
  *
  * @return the value of sys_sta register
  */
uint32_t hash_sys_status(HASH_TypeDef* hash)
{
    /* Return the HASH status */
    return hash->SYS_STA;
}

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
FlagStatus hash_get_it_status(HASH_TypeDef* hash, uint8_t HASH_IT)
{
    FlagStatus bitstatus = RESET;
    uint32_t tmpreg = 0;

    if ((hash->INT_STA & HASH_IT) != RESET) {
        /* HASH_IT is set */
        bitstatus = SET;
    } else {
        /* HASH_IT is reset */
        bitstatus = RESET;
    }

    /* Return the HASH_IT status */
    return bitstatus;
}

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
FlagStatus hash_get_mask_it_status(HASH_TypeDef* hash, uint8_t HASH_IT)
{
    FlagStatus bitstatus = RESET;
    uint32_t tmpreg = 0;

    if ((hash->STA_MSK & HASH_IT) != RESET) {
        /* HASH_IT is set */
        bitstatus = SET;
    } else {
        /* HASH_IT is reset */
        bitstatus = RESET;
    }

    /* Return the HASH_IT status */
    return bitstatus;
}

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
void hash_clear_it_pending_bit(HASH_TypeDef* hash, uint8_t HASH_IT)
{
    /* Clear the selected HASH interrupt pending bit */
    hash->INT_CLR |= (uint8_t)HASH_IT;
}

/**
  * @brief  Get Hash RTL version
  *
  * @param  hash the struct of hash peripheral
  *
  * @return the version of the hash
  */
uint32_t hash_get_version(HASH_TypeDef* hash)
{
    return hash->IP_VER;
}

/**
  * @brief  Read result from H register
  *
  * @param  hash the struct of hash peripheral
  * @param  ouput point to the digest result buffer
  * @param  len the total number of digest
  */
void hash_get_result(HASH_TypeDef* hash, uint32_t* ouput, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        *ouput = (HASH_DIGEST_REG(hash, i));
        ouput += 1;
    }
}

/**
  * @brief  Read reverse result from H register
  *
  * @param  hash the struct of hash peripheral
  * @param  ouput point to the digest reverse result buffer
  * @param  len the total number of digest
  */
void hash_get_result_rev(HASH_TypeDef* hash, uint32_t* ouput, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        *ouput = __REV(HASH_DIGEST_REG(hash, i));
        ouput += 1;
    }
}
