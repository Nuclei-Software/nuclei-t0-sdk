/* Includes ------------------------------------------------------------------*/
#include "t0_frtdec.h"

/**
  * @brief  FRTDEC region configuration.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  cfg the struct of the FRTDEC region configuration
  */
void frtdec_region_config(FRTDEC_TypeDef* frtdec, FRTDEC_RegionConfigTypedef *cfg)
{
    uint64_t keyaddr = (uint64_t)(cfg->Key);
    uint32_t temp = 0;

    temp = (cfg->Op_Mode | FRTDEC_RF_R0CFGR_VER(cfg->Fm_Ver));
    switch (cfg->Region_Num) {
        case FRTDEC_DECRYPTION_REGION_0:           
            frtdec->R0CFGR = temp;
            frtdec->R0STARTADDR = cfg->Start_Addr;
            frtdec->R0ENDADDR = cfg->End_Addr;
            frtdec->R0NONCER0 = cfg->Nonce0;
            frtdec->R0NONCER1 = cfg->Nonce1;
            frtdec->R0KEYR0 = __REV(REG32(keyaddr + 12));
            frtdec->R0KEYR1 = __REV(REG32(keyaddr + 8));
            frtdec->R0KEYR2 = __REV(REG32(keyaddr + 4));
            frtdec->R0KEYR3 = __REV(REG32(keyaddr));
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            frtdec->R1CFGR = temp;
            frtdec->R1STARTADDR = cfg->Start_Addr;
            frtdec->R1ENDADDR = cfg->End_Addr;
            frtdec->R1NONCER0 = cfg->Nonce0;
            frtdec->R1NONCER1 = cfg->Nonce1;
            frtdec->R1KEYR0 = __REV(REG32(keyaddr + 12));
            frtdec->R1KEYR1 = __REV(REG32(keyaddr + 8));
            frtdec->R1KEYR2 = __REV(REG32(keyaddr + 4));
            frtdec->R1KEYR3 = __REV(REG32(keyaddr));
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            frtdec->R2CFGR = temp;
            frtdec->R2STARTADDR = cfg->Start_Addr;
            frtdec->R2ENDADDR = cfg->End_Addr;
            frtdec->R2NONCER0 = cfg->Nonce0;
            frtdec->R2NONCER1 = cfg->Nonce1;
            frtdec->R2KEYR0 = __REV(REG32(keyaddr + 12));
            frtdec->R2KEYR1 = __REV(REG32(keyaddr + 8));
            frtdec->R2KEYR2 = __REV(REG32(keyaddr + 4));
            frtdec->R2KEYR3 = __REV(REG32(keyaddr));
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            frtdec->R3CFGR = temp;
            frtdec->R3STARTADDR = cfg->Start_Addr;
            frtdec->R3ENDADDR = cfg->End_Addr;
            frtdec->R3NONCER0 = cfg->Nonce0;
            frtdec->R3NONCER1 = cfg->Nonce1;
            frtdec->R3KEYR0 = __REV(REG32(keyaddr + 12));
            frtdec->R3KEYR1 = __REV(REG32(keyaddr + 8));
            frtdec->R3KEYR2 = __REV(REG32(keyaddr + 4));
            frtdec->R3KEYR3 = __REV(REG32(keyaddr));
            break;
        default:
            break;
    }
}

/**
  * @brief  Write region key register.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  key_num specifies the key number, range from 0 to 3.
  * @param  key_value the value writed to key register.
  */
void frtdec_write_key(FRTDEC_TypeDef* frtdec, uint8_t region_num, uint8_t key_num, uint32_t key_value)
{
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:           
            switch (key_num) {
                case 0:
                    frtdec->R0KEYR0 = key_value;
                    break;
                case 1:
                    frtdec->R0KEYR1 = key_value;
                    break;
                case 2:
                    frtdec->R0KEYR2 = key_value;
                    break;
                case 3:
                    frtdec->R0KEYR3 = key_value;
                    break;
                default :
                    break;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            switch (key_num) {
                case 0:
                    frtdec->R1KEYR0 = key_value;
                    break;
                case 1:
                    frtdec->R1KEYR1 = key_value;
                    break;
                case 2:
                    frtdec->R1KEYR2 = key_value;
                    break;
                case 3:
                    frtdec->R1KEYR3 = key_value;
                    break;
                default :
                    break;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            switch (key_num) {
                case 0:
                    frtdec->R2KEYR0 = key_value;
                    break;
                case 1:
                    frtdec->R2KEYR1 = key_value;
                    break;
                case 2:
                    frtdec->R2KEYR2 = key_value;
                    break;
                case 3:
                    frtdec->R2KEYR3 = key_value;
                    break;
                default :
                    break;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            switch (key_num) {
                case 0:
                    frtdec->R3KEYR0 = key_value;
                    break;
                case 1:
                    frtdec->R3KEYR1 = key_value;
                    break;
                case 2:
                    frtdec->R3KEYR2 = key_value;
                    break;
                case 3:
                    frtdec->R3KEYR3 = key_value;
                    break;
                default :
                    break;
            }
            break;
        default:
            break;
    }
}

/**
  * @brief  Write region configure register.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  config_value the value writed to configure register.
  */
void frtdec_write_region_config(FRTDEC_TypeDef* frtdec, uint8_t region_num, uint32_t config_value)
{  
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:          
            frtdec->R0CFGR = config_value;
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            frtdec->R1CFGR = config_value;
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            frtdec->R2CFGR = config_value;
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            frtdec->R3CFGR = config_value;
            break;
        default:
            break;
    }
}

/**
  * @brief  Configure FRTDEC algorithm.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  algo specifies the FRTDEC algorithm.
  *          This parameter can be one of the following values:
  *            @arg FRTDEC_RF_CR_ALGO_SEL_AES: Security error interrupt.
  *            @arg FRTDEC_RF_CR_ALGO_SEL_SM4: Execute-only execute-never error interrupt.
  */
void frtdec_algo_config(FRTDEC_TypeDef* frtdec, uint32_t algo)
{
    frtdec->CR = algo;    
}

/**
  * @brief  Enables or disables the specified FRTDEC region.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region.
  *            @arg ENABLE: Enable the specified region.
  *            @arg DISABLE: Disable the specified region.
  */
void frtdec_region_cmd(FRTDEC_TypeDef* frtdec, uint8_t region_num, FunctionalState NewState)
{
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:
            if (DISABLE == NewState) {
                frtdec->R0CFGR &= ~FRTDEC_RF_R0CFGR_REG_EN_ENABLE;  
            } else {
                frtdec->R0CFGR |= FRTDEC_RF_R0CFGR_REG_EN_ENABLE;
            }           
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            if (DISABLE == NewState) {
                frtdec->R1CFGR &= ~FRTDEC_RF_R1CFGR_REG_EN_ENABLE;  
            } else {
                frtdec->R1CFGR |= FRTDEC_RF_R1CFGR_REG_EN_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            if (DISABLE == NewState) {
                frtdec->R2CFGR &= ~FRTDEC_RF_R2CFGR_REG_EN_ENABLE;  
            } else {
                frtdec->R2CFGR |= FRTDEC_RF_R2CFGR_REG_EN_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            if (DISABLE == NewState) {
                frtdec->R3CFGR &= ~FRTDEC_RF_R3CFGR_REG_EN_ENABLE;  
            } else {
                frtdec->R3CFGR |= FRTDEC_RF_R3CFGR_REG_EN_ENABLE;
            }
            break;
        default:
            break;
    }    
}

/**
  * @brief  Locks or unlocks the specified FRTDEC region configuration.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region configuration.
  *            @arg ENABLE: Locks the specified region configuration.
  *            @arg DISABLE: Unlocks the specified region configuration.
  */
void frtdec_region_cfg_lock_ctrl(FRTDEC_TypeDef* frtdec, uint8_t region_num, FunctionalState NewState)
{
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:
            if (DISABLE == NewState) {
                frtdec->R0CFGR &= ~FRTDEC_RF_R0CFGR_CFGLOCK_ENABLE;  
            } else {
                frtdec->R0CFGR |= FRTDEC_RF_R0CFGR_CFGLOCK_ENABLE;
            }           
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            if (DISABLE == NewState) {
                frtdec->R1CFGR &= ~FRTDEC_RF_R1CFGR_CFGLOCK_ENABLE;  
            } else {
                frtdec->R1CFGR |= FRTDEC_RF_R1CFGR_CFGLOCK_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            if (DISABLE == NewState) {
                frtdec->R2CFGR &= ~FRTDEC_RF_R2CFGR_CFGLOCK_ENABLE;  
            } else {
                frtdec->R2CFGR |= FRTDEC_RF_R2CFGR_CFGLOCK_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            if (DISABLE == NewState) {
                frtdec->R3CFGR &= ~FRTDEC_RF_R3CFGR_CFGLOCK_ENABLE;  
            } else {
                frtdec->R3CFGR |= FRTDEC_RF_R3CFGR_CFGLOCK_ENABLE;
            }
            break;
        default:
            break;
    }    
}

/**
  * @brief  Locks or unlocks the specified FRTDEC region key.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  * @param  NewState new state of the specified FRTDEC region key.
  *            @arg ENABLE: Locks the specified region key.
  *            @arg DISABLE: Unlocks the specified region key.
  */
void frtdec_region_key_lock_ctrl(FRTDEC_TypeDef* frtdec, uint8_t region_num, FunctionalState NewState)
{
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:
            if (DISABLE == NewState) {
                frtdec->R0CFGR &= ~FRTDEC_RF_R0CFGR_KEYLOCK_ENABLE;  
            } else {
                frtdec->R0CFGR |= FRTDEC_RF_R0CFGR_KEYLOCK_ENABLE;
            }           
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            if (DISABLE == NewState) {
                frtdec->R1CFGR &= ~FRTDEC_RF_R1CFGR_KEYLOCK_ENABLE;  
            } else {
                frtdec->R1CFGR |= FRTDEC_RF_R1CFGR_KEYLOCK_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            if (DISABLE == NewState) {
                frtdec->R2CFGR &= ~FRTDEC_RF_R2CFGR_KEYLOCK_ENABLE;  
            } else {
                frtdec->R2CFGR |= FRTDEC_RF_R2CFGR_KEYLOCK_ENABLE;
            }
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            if (DISABLE == NewState) {
                frtdec->R3CFGR &= ~FRTDEC_RF_R3CFGR_KEYLOCK_ENABLE;  
            } else {
                frtdec->R3CFGR |= FRTDEC_RF_R3CFGR_KEYLOCK_ENABLE;
            }
            break;
        default:
            break;
    }    
}

/**
  * @brief  Read the specified FRTDEC region 8-bit key CRC.
  *
  * @param  frtdec the struct of FRTDEC peripheral
  * @param  region_num specifies the FRTDEC region, range from 0 to 3.
  *
  * @return 8-bit key CRC
  */
uint8_t frtdec_get_key_crc(FRTDEC_TypeDef* frtdec, uint8_t region_num)
{
    uint8_t temp = 0;
    switch (region_num) {
        case FRTDEC_DECRYPTION_REGION_0:
            temp = frtdec->R0CFGR >> FRTDEC_RF_RXCFGR_KEYCRC_OFS;           
            break;
        case FRTDEC_DECRYPTION_REGION_1:
            temp = frtdec->R1CFGR >> FRTDEC_RF_RXCFGR_KEYCRC_OFS;
            break;
        case FRTDEC_DECRYPTION_REGION_2:
            temp = frtdec->R2CFGR >> FRTDEC_RF_RXCFGR_KEYCRC_OFS;
            break;
        case FRTDEC_DECRYPTION_REGION_3:
            temp = frtdec->R3CFGR >> FRTDEC_RF_RXCFGR_KEYCRC_OFS;
            break;
        default:
            break;
    }
    return temp; 
}

/**
  * @brief  Calculate Key 8-bits CRC by software.
  *
  * @param  keyin point to key buffer.
  *
  * @return 8-bit key CRC
  */
uint8_t frtdec_cal_key_crc(uint32_t *keyin)
{
    uint32_t keyval = 0;
    const uint8_t CRC7_POLY = 0x7; 
    uint8_t i, j, k = 0, crc = 0x0; 
    
    for (j = 0; j < 4; j++) { 
        keyval = __REV(*(keyin + 3 - j)); 
        for (i = 0; i < 32; i++) { 
            k = (((crc >> 7) ^ (keyval >> (31-i))&0xF)) & 1; 
            crc <<= 1; 
            if (k) { 
                crc ^= CRC7_POLY; 
            } 
        } 
    } 
    crc ^= 0x55;
    return crc;
}

/**
  * @brief  Get the IV value.
  *
  * @param  cfg the struct of the FRTDEC region configuration.
  * @param  IV IV result buffer.
  */
void frtdec_get_iv(FRTDEC_RegionConfigTypedef *cfg, uint8_t IV[16])
{
    IV[0] = cfg->Nonce1 >> 24; 
    IV[1] = cfg->Nonce1 >> 16;
    IV[2] = cfg->Nonce1 >> 8;
    IV[3] = cfg->Nonce1 >> 0;
    IV[4] = cfg->Nonce0 >> 24; 
    IV[5] = cfg->Nonce0 >> 16;
    IV[6] = cfg->Nonce0 >> 8;
    IV[7] = cfg->Nonce0 >> 0;
    IV[8] = 0;
    IV[9] = 0; 
    IV[10] = cfg->Fm_Ver >> 8;
    IV[11] = cfg->Fm_Ver >> 0; 
    IV[12] = ((cfg->Region_Num << 4) & 0xF0) | ((uint8_t)(cfg->Start_Addr >> 28) & 0x0F);
    IV[13] = cfg->Start_Addr >> 20; 
    IV[14] = cfg->Start_Addr >> 12; 
    IV[15] = cfg->Start_Addr >> 4;  
}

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
void frtdec_it_config(FRTDEC_TypeDef* frtdec, uint32_t it_source, FunctionalState NewState)
{
    if (NewState != DISABLE) {
        /* Enable the selected FRTDEC interrupt */
        frtdec->IER |= it_source;
    } else {
        /* Disable the selected FRTDEC interrupt */
        frtdec->IER &= ~it_source;
    }
}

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
FlagStatus frtdec_get_it_status(FRTDEC_TypeDef* frtdec, uint32_t it_source)
{
    FlagStatus bitstatus = RESET;

    if ((frtdec->ISR & it_source)) {
        /* FRTDEC_IT is set */
        bitstatus = SET;
    } else {
        /* FRTDEC_IT is reset */
        bitstatus = RESET;
    }

    /* Return the FRTDEC_IT status */
    return bitstatus;
}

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
void frtdec_clear_it_status(FRTDEC_TypeDef* frtdec, uint32_t it_source)
{
    frtdec->ISR |= it_source;
}

/**
  * @brief  Get FRTDEC RTL version
  *
  * @param  frtdec the struct of FRTDEC peripheral
  *
  * @return The RTL version of the FRTDEC
  */
uint32_t frtdec_get_ip_version(FRTDEC_TypeDef* frtdec)
{
    return frtdec->IP_VER & FRTDEC_RF_IP_VER_VAL;
}

/**
  * @brief  Get FRTDEC git version
  *
  * @param  frtdec the struct of FRTDEC peripheral
  *
  * @return The git version of the FRTDEC
  */
uint32_t frtdec_get_git_version(FRTDEC_TypeDef* frtdec)
{
    return frtdec->GIT_VER;
}
