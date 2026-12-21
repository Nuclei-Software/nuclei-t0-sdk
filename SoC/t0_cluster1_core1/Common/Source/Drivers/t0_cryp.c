
/* Includes ------------------------------------------------------------------*/
#include "t0_cryp.h"

/*!
 * \file     t0_cryp.c
 * \brief    This file contains all the functions prototypes for the CRYP firmware
 */

/**
  * @brief  Init the CRYP configuration and work mode.
  *
  * @param  cryp the struct of CRYP peripheral
  *
  * @param  CRYP_InitStruct pointer to a CRYP_InitTypeDef structure that contains
  *         the initial configuration parameters.
  */
void cryp_init(CRYP_TypeDef* cryp, CRYP_InitTypeDef* CRYP_InitStruct)
{
    uint32_t tmp_reg = cryp->CR;

    tmp_reg = 0;
    /* Set encry or decry function */
    tmp_reg |=  CRYP_InitStruct->CRYP_AlgoDir;
    /* Select the mode of cryp */
    tmp_reg |= CRYP_InitStruct->CRYP_AlgoMode;
    /* Select the end mode of data write into ififo */
    tmp_reg |= CRYP_InitStruct->CRYP_DataType;
    /* Set the key initial length */
    tmp_reg |= CRYP_InitStruct->CRYP_KeySize;
    /* config gcm or ccm_phase */
    tmp_reg |= CRYP_InitStruct->CRYP_Gcm_Ccmph;   
    /* select Algo */
    tmp_reg |= CRYP_InitStruct->CRYP_Algo;
    /* set the end mode of outfifo read out data */
    tmp_reg |= CRYP_InitStruct->CRYP_OdatType;
    cryp->CR = tmp_reg;

    /* set data word count remained which need to be encry or decry */
    cryp->DIN_CNT = CRYP_InitStruct->CRYP_Din_Cnt;
    /* set data word count remained which need to be read out from ofifo */
    cryp->DOUT_CNT = CRYP_InitStruct->CRYP_Dout_Cnt;
    /* config the number of valid bytes in the last block */
    cryp->RLEN = CRYP_InitStruct->CRYP_Rlen;

    tmp_reg = CRYP_InitStruct->CRYP_To_Th;
    /* Set Outfifo almost empty threshold */
    tmp_reg |= CRYP_InitStruct->CRYP_Ofifo_aempty_th;
    /* Set Infifo almost full threshold */
    tmp_reg |=  CRYP_InitStruct->CRYP_Infifo_afull_th;

    cryp->TH = tmp_reg;
}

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
void cryp_config_key_size(CRYP_TypeDef* cryp, uint32_t Keysize)
{
    cryp->CR &= ~CRYP_RF_CR_KEYSIZE_MASK;
    cryp->CR |= Keysize;
}

/**
  * @brief  Initializes the CRYP Keys according to the specified parameters in the CRYP_KeyInitStruct.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_KeyInitStruct pointer to a CRYP_KeyInitTypeDef structure that
  *                            contains the configuration information for the CRYP Keys.
  */
void cryp_key_init(CRYP_TypeDef* cryp, CRYP_KeyInitTypeDef* CRYP_KeyInitStruct)
{
    /* Key Initialisation */
    cryp->K0 = CRYP_KeyInitStruct->CRYP_Key[0];
    cryp->K1 = CRYP_KeyInitStruct->CRYP_Key[1];
    cryp->K2 = CRYP_KeyInitStruct->CRYP_Key[2];
    cryp->K3 = CRYP_KeyInitStruct->CRYP_Key[3];
    cryp->K4 = CRYP_KeyInitStruct->CRYP_Key[4];
    cryp->K5 = CRYP_KeyInitStruct->CRYP_Key[5];
    cryp->K6 = CRYP_KeyInitStruct->CRYP_Key[6];
    cryp->K7 = CRYP_KeyInitStruct->CRYP_Key[7];
}

/**
  * @brief  Fills each CRYP_KeyInitStruct member with its default value.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_KeyInitStruct pointer to a CRYP_KeyInitTypeDef structure 
  *         which will be initialized.
  */
void cryp_key_struct_init(CRYP_TypeDef* cryp, CRYP_KeyInitTypeDef* CRYP_KeyInitStruct)
{
    CRYP_KeyInitStruct->CRYP_Key[0]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[1]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[2]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[3]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[4]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[5]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[6]  = 0;
    CRYP_KeyInitStruct->CRYP_Key[7]  = 0;
}

/**
  * @brief  Return the prepared Key Value for Encrypt
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  num number of the key
  *
  * @return key value of the appointed key register
  */
uint32_t cryp_get_key(CRYP_TypeDef* cryp, uint8_t num)
{
    /* Get Key Value */
    return CRYP_KEY_GET(cryp, num);
}

/**
  * @brief  Initializes the CRYP Initialization Vectors(IV) according to the specified parameters in the CRYP_IVInitStruct.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_IVInitStruct pointer to a CRYP_IVInitTypeDef structure that contains
  *                           the configuration information for the CRYP Initialization Vectors(IV).
  */
void cryp_iv_init(CRYP_TypeDef* cryp, CRYP_IVInitTypeDef* CRYP_IVInitStruct)
{
    cryp->IV0_0 = CRYP_IVInitStruct->CRYP_IV0[0];
    cryp->IV0_1 = CRYP_IVInitStruct->CRYP_IV0[1];
    cryp->IV0_2 = CRYP_IVInitStruct->CRYP_IV0[2];
    cryp->IV0_3 = CRYP_IVInitStruct->CRYP_IV0[3];
    cryp->IV1_0 = CRYP_IVInitStruct->CRYP_IV1[0];
    cryp->IV1_1 = CRYP_IVInitStruct->CRYP_IV1[1];
    cryp->IV1_2 = CRYP_IVInitStruct->CRYP_IV1[2];
    cryp->IV1_3 = CRYP_IVInitStruct->CRYP_IV1[3];
}

/**
  * @brief  Initializes the CRYP Initialization Vectors(IV) GCM mode according to the specified parameters in the CRYP_IVInitStruct.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_IVInitStruct pointer to a CRYP_IVInitTypeDef structure that contains
  *                           the configuration information for the CRYP Initialization Vectors(IV) GCM or CCM.
  */
void cryp_iv_init_gcm_ccm(CRYP_TypeDef* cryp, CRYP_IVInitTypeDef* CRYP_IVInitStruct)
{
    cryp->IV0_0 = CRYP_IVInitStruct->CRYP_IV0[0];
    cryp->IV0_1 = CRYP_IVInitStruct->CRYP_IV0[1];
    cryp->IV0_2 = CRYP_IVInitStruct->CRYP_IV0[2];
    cryp->IV0_3 = CRYP_IVInitStruct->CRYP_IV0[3];
}

/**
  * @brief  Fills each CRYP_GcmInitStruct member with its default value.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_GcmInitStruct pointer to a CRYP_GcmInitStruct structure 
  *                            which will be initialized.
  */
void cryp_gcm_struct_init(CRYP_TypeDef* cryp, CRYP_GcmInitTypeDef* CRYP_GcmInitStruct)
{
    CRYP_GcmInitStruct->CRYP_Gcm_W0  = 0;
    CRYP_GcmInitStruct->CRYP_Gcm_W1  = 0;
    CRYP_GcmInitStruct->CRYP_Gcm_W2  = 0;
    CRYP_GcmInitStruct->CRYP_Gcm_W3  = 0;

}

/**
  * @brief  Initializes the CRYP Initialization GCM Chash tag according to the
  *         specified parameters in the CRYP_GcmnitStruct.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  CRYP_GcmInitStruct pointer to a CRYP_GcmInitTypeDef structure that contains
  *                            the configuration information for the CRYP Initialization Vectors(IV).
  */
void cryp_gcmccm_init(CRYP_TypeDef* cryp, CRYP_GcmInitTypeDef* CRYP_GcmInitStruct)
{
    cryp->GCMCCM_CTX0 = CRYP_GcmInitStruct->CRYP_Gcm_W0;
    cryp->GCMCCM_CTX1 = CRYP_GcmInitStruct->CRYP_Gcm_W1;
    cryp->GCMCCM_CTX2 = CRYP_GcmInitStruct->CRYP_Gcm_W2;
    cryp->GCMCCM_CTX3 = CRYP_GcmInitStruct->CRYP_Gcm_W3;
}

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
void cryp_phase_config(CRYP_TypeDef* cryp, uint32_t CRYP_Phase)
{ 
    uint32_t tempcr = 0;

    /* Get the CR register */
    tempcr = cryp->CR;
  
    /* Reset the phase configuration bits: GCMP_CCMPH */
    tempcr &= (uint32_t)(~CRYP_RF_CR_GCM_CCMPH_MASK);
    /* Set the selected phase */
    tempcr |= (uint32_t)CRYP_Phase;

    /* Set the CR register */ 
    cryp->CR = tempcr;    
}

/**
  * @brief  Flushes the IN and OUT FIFOs (that is read and write pointers of the
  *          FIFOs are reset)
  *
  * @note   The FIFOs must be flushed only when BUSY flag is reset.
  *
  * @param  cryp the struct of CRYP peripheral
  */
void cryp_fifo_flush(CRYP_TypeDef* cryp)
{
    /* Reset the read and write pointers of the FIFOs */
    cryp->FLUSH |= CRYP_RF_FLUSH_FIFOFLUSH;
    cryp->FLUSH &= ~CRYP_RF_FLUSH_FIFOFLUSH;
}

/**
  * @brief  Enables or disables the CRYP peripheral.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  */
void cryp_cmd(CRYP_TypeDef* cryp, FunctionalState NewState)
{
    uint32_t tmp=0;

    tmp = cryp->CRYP_START;
    if (NewState != DISABLE) {
        /* Enable the Cryptographic processor */
        tmp |= CRYP_RF_CRYP_START_CRYPEN_ENABLE;
        tmp &= (~CRYP_RF_CRYP_START_MODRST_RESET);
        cryp->CRYP_START = tmp;
    } else {
        /* Disable the Cryptographic processor */
        tmp &= (~CRYP_RF_CRYP_START_CRYPEN_ENABLE);
        tmp |= CRYP_RF_CRYP_START_MODRST_RESET;
        cryp->CRYP_START = tmp;
    }
}

/**
  * @brief  Enables or disables the CRYP suspend.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  */
void cryp_suspend(CRYP_TypeDef* cryp, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        cryp->CR |= CRYP_RF_CR_SUSPEND_ENABLE;
    } else {
        cryp->CR &= (~CRYP_RF_CR_SUSPEND_ENABLE);
    }
}

/**
  * @brief  Enables or disables the CRYP mode soft reset.
  *
  * @param  cryp the struct of CRYP peripheral
  * @param  NewState This parameter can be: ENABLE or DISABLE.
  */
void cryp_md_rst(CRYP_TypeDef* cryp, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        cryp->CRYP_START |= CRYP_RF_CRYP_START_MODRST_RESET;
    } else  {
        cryp->CRYP_START &= (~CRYP_RF_CRYP_START_MODRST_RESET);
    }
}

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
void cryp_dma_cmd(CRYP_TypeDef* cryp, uint8_t CRYP_DMAReq, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the selected CRYP DMA request */
        cryp->DMAEN |= CRYP_DMAReq;
    } else {
        /* Disable the selected cryp DMA request */
        cryp->DMAEN &= (uint8_t)~CRYP_DMAReq;
    }
}

/**
  * @brief  Writes data in the Data Input register (DIN).
  *
  * @note   After the DIN register has been read once or several times, 
  *         the FIFO must be flushed (using cryp_fifo_flush() function). 
  *
  * @param  cryp the struct of CRYP peripheral 
  * @param  Data data to write in Data Input register
  */
void cryp_data_in(CRYP_TypeDef* cryp, uint32_t Data)
{
    cryp->DIN = Data;
}

/**
  * @brief  Returns the last data entered into the output FIFO.
  *
  * @param  cryp the struct of CRYP peripheral
  *
  * @return Last data entered into the output FIFO.
  */
uint32_t cryp_data_out(CRYP_TypeDef* cryp)
{
    return cryp->DOUT;
}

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
void cryp_it_config(CRYP_TypeDef* cryp, ControlStatus NewState, uint8_t CRYP_IT)
{
    if (NewState != DISABLE) {
        /* Enable the CRYP interrupt */
        cryp->IMSCR |= CRYP_IT;
    } else {
        /* Disable the cryp interrupt */
        cryp->IMSCR &= ~CRYP_IT;
    }
}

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
void cryp_clear_it_pending_bit(CRYP_TypeDef* cryp, uint8_t CRYP_IT)
{
    /* Clear the selected CRYP interrupt pending bit */
    cryp->CLR |= CRYP_IT;
}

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
uint8_t cryp_get_it_status(CRYP_TypeDef* cryp, uint8_t CRYP_IT)
{
    uint8_t bitstatus;
    /* Check the status of interrupt */
    if ((cryp->RISR & CRYP_IT) != (uint8_t)RESET) {
        bitstatus = SET;
    } else {
        bitstatus = RESET;
    }
    /* Return the CRYP_IT status */
    return bitstatus;
}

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
uint8_t cryp_get_itm_status(CRYP_TypeDef* cryp, uint8_t CRYP_IT)
{ 
    uint8_t bitstatus;
    /* Check the status of interrupt */
    if ((cryp->MISR & CRYP_IT) != (uint8_t)RESET) { 
        bitstatus = SET;
    } else { 
        bitstatus = RESET;
    }
    /* Return the CRYP_IT status */
    return bitstatus;
}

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
FlagStatus cryp_get_flag_status(CRYP_TypeDef* cryp, uint32_t CRYP_FLAG)
{
    FlagStatus bitstatus = RESET;

    if ((cryp->SR & CRYP_FLAG) != (uint8_t)RESET) {
        bitstatus = SET;
    } else { 
        bitstatus = RESET;
    }

    return  bitstatus;
}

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
uint8_t cryp_get_fifo_status(CRYP_TypeDef* cryp, uint32_t CRYP_FLAG)
{
    uint8_t fifo_status = 0;

    if (CRYP_RF_SR_IFLEVEL == CRYP_FLAG) {
        fifo_status = (cryp->SR >> CRYP_RF_SR_IFLEVEL_OFS) & 0xFF;
    } else if (CRYP_RF_SR_OFLEVEL == CRYP_FLAG) { 
        fifo_status = (cryp->SR >> CRYP_RF_SR_OFLEVEL_OFS) & 0xFF;
    } else {
        fifo_status = -1;  
    }

    return  fifo_status;
}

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
void cryp_key_selection(CRYP_TypeDef* cryp, uint8_t CRYP_KSEL, uint8_t key_grp)
{
    if (CRYP_KSEL == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp->EFUSE_KEY = CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY;
    } else if (CRYP_KSEL == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY) {
        cryp->EFKEGP = key_grp;
        cryp->EFUSE_KEY = CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY;
    }
}

#define MAX_TIMEOUT   ((uint16_t)0xFFFF)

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
ErrStatus cryp_suspend_save_content(CRYP_TypeDef* cryp, CRYP_Restore_Contents* CRYP_Contents,
                              CRYP_KeyInitTypeDef* CRYP_KeyInitStruct)
{
    uint32_t checkmask = 0, bitstatus;    
    ErrStatus status = ERROR;
  
    /* back-up the datas that resume needed */
    /* save the CONTROL register value, which SUSPEND and CRYPEN bits are cleared to 0*/
    CRYP_Contents->CRYP_CR = cryp->CR;
    bitstatus = (uint32_t)(~(CRYP_RF_CR_SUSPEND_ENABLE | CRYP_RF_CRYP_START_CRYPEN_ENABLE));
    CRYP_Contents->CRYP_CR &= bitstatus;
    /* save The key value */
    CRYP_Contents->CRYP_K0 = CRYP_KeyInitStruct->CRYP_Key[0]; 
    CRYP_Contents->CRYP_K1 = CRYP_KeyInitStruct->CRYP_Key[1]; 
    CRYP_Contents->CRYP_K2 = CRYP_KeyInitStruct->CRYP_Key[2]; 
    CRYP_Contents->CRYP_K3 = CRYP_KeyInitStruct->CRYP_Key[3]; 
    CRYP_Contents->CRYP_K4 = CRYP_KeyInitStruct->CRYP_Key[4]; 
    CRYP_Contents->CRYP_K5 = CRYP_KeyInitStruct->CRYP_Key[5]; 
    CRYP_Contents->CRYP_K6 = CRYP_KeyInitStruct->CRYP_Key[6]; 
    CRYP_Contents->CRYP_K7 = CRYP_KeyInitStruct->CRYP_Key[7];

    /* save The IV value */
    CRYP_Contents->CRYP_IV0_0 = cryp->IV0_0;
    CRYP_Contents->CRYP_IV0_1 = cryp->IV0_1;
    CRYP_Contents->CRYP_IV0_2 = cryp->IV0_2;
    CRYP_Contents->CRYP_IV0_3 = cryp->IV0_3;
    CRYP_Contents->CRYP_IV1_0 = cryp->IV1_0;
    CRYP_Contents->CRYP_IV1_1 = cryp->IV1_1;
    CRYP_Contents->CRYP_IV1_2 = cryp->IV1_2;
    CRYP_Contents->CRYP_IV1_3 = cryp->IV1_3;

    /* save the access address of CRYP IN FIFO register value */
    CRYP_Contents->CRYP_DIN_CNT = cryp->DIN;
    /* save the access address of CRYP OUT FIFO register value */
    CRYP_Contents->CRYP_DOUT_CNT = cryp->DOUT;
    /* save GCM OR CCM TAT BACK UP OF CRYP register value */
    CRYP_Contents->GCMCCM_CTX[0] = cryp->GCMCCM_CTX0;
    CRYP_Contents->GCMCCM_CTX[1] = cryp->GCMCCM_CTX1;
    CRYP_Contents->GCMCCM_CTX[2] = cryp->GCMCCM_CTX2;
    CRYP_Contents->GCMCCM_CTX[3] = cryp->GCMCCM_CTX3;
    /* save the INTERRUPT MASK CONTROL register value */
    CRYP_Contents->CRYP_IMSCR = cryp->IMSCR;
    /* save the VALID BYTES FOR LAST BLOCK register value */
    CRYP_Contents->CRYP_RLEN = cryp->RLEN;
    /* save the THRESHOLD register value */
    CRYP_Contents->CRYP_TH = cryp->TH;
    /* save the DMA ENABLE register value */
    CRYP_Contents->CRYP_DMAEN = cryp->DMAEN;
  
    /* set the MDRST bit to 1 */
    cryp->CRYP_START |= CRYP_RF_CRYP_START_MODRST_RESET;

    status = SUCCESS;
    return status;
}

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
void cryp_resume_to_continue(CRYP_TypeDef* cryp, CRYP_Restore_Contents* CRYP_ContentsRestore)  
{
    /* setting the FIFOFLUSH to 1 */
    cryp->FLUSH |= CRYP_RF_FLUSH_FIFOFLUSH;
    /* then claer the FIFOFLUSH to 0 */
    cryp->FLUSH &= ~CRYP_RF_FLUSH_FIFOFLUSH;

    cryp->K0 = CRYP_ContentsRestore->CRYP_K0; 
    cryp->K1 = CRYP_ContentsRestore->CRYP_K1; 
    cryp->K2 = CRYP_ContentsRestore->CRYP_K2; 
    cryp->K3 = CRYP_ContentsRestore->CRYP_K3;
    cryp->K4 = CRYP_ContentsRestore->CRYP_K4; 
    cryp->K5 = CRYP_ContentsRestore->CRYP_K5;
    cryp->K6 = CRYP_ContentsRestore->CRYP_K6;
    cryp->K7 = CRYP_ContentsRestore->CRYP_K7;

    cryp->IV0_0 = CRYP_ContentsRestore->CRYP_IV0_0;
    cryp->IV0_1 = CRYP_ContentsRestore->CRYP_IV0_1;
    cryp->IV0_2 = CRYP_ContentsRestore->CRYP_IV0_2;
    cryp->IV0_3 = CRYP_ContentsRestore->CRYP_IV0_3;

    cryp->IV1_0 = CRYP_ContentsRestore->CRYP_IV1_0;
    cryp->IV1_1 = CRYP_ContentsRestore->CRYP_IV1_1;
    cryp->IV1_2 = CRYP_ContentsRestore->CRYP_IV1_2;
    cryp->IV1_3 = CRYP_ContentsRestore->CRYP_IV1_3;
  
    /* Restore the content of DIN CNT register */
    cryp->DIN_CNT = CRYP_ContentsRestore->CRYP_DIN_CNT;
    /* Restore the content of DOUT CNT register */
    cryp->DOUT_CNT = CRYP_ContentsRestore->CRYP_DOUT_CNT;
    /* Restore the content of GCMCCM CTX registers */
    cryp->GCMCCM_CTX0 = CRYP_ContentsRestore->GCMCCM_CTX[0];
    cryp->GCMCCM_CTX1 = CRYP_ContentsRestore->GCMCCM_CTX[1];
    cryp->GCMCCM_CTX2 = CRYP_ContentsRestore->GCMCCM_CTX[2];
    cryp->GCMCCM_CTX3 = CRYP_ContentsRestore->GCMCCM_CTX[3];
    /* Restore the content of IMSCR register */
    cryp->IMSCR = CRYP_ContentsRestore->CRYP_IMSCR;
    /* Restore the content of RLEN register */
    cryp->RLEN = CRYP_ContentsRestore->CRYP_RLEN;
    /* Restore the content of TH register */
    cryp->TH = CRYP_ContentsRestore->CRYP_TH;
    /* Restore the content of DMAEN register */
    cryp->DMAEN = CRYP_ContentsRestore->CRYP_DMAEN;
    /* Restore the content of CR register with CRYPEN bit is setted to 0 and MDRST bit is setted to 1*/
    cryp->CR = CRYP_ContentsRestore->CRYP_CR;
    cryp->CRYP_START = CRYP_RF_CRYP_START_MODRST_RESET & (~CRYP_RF_CRYP_START_CRYPEN_ENABLE); 
}

/**
  * @brief  Get CRYP RTL version
  *
  * @param  cryp the struct of CRYP peripheral
  *
  * @return the version of the CRYP
  */
uint32_t  cryp_get_version(CRYP_TypeDef* cryp)
{
    return cryp->IP_VER;
}
