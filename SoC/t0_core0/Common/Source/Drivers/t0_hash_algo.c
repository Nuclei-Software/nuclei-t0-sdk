#include <stdio.h>
#include <stdlib.h>
#include "t0_hash_algo.h"
#include <string.h>

#define HASH_APPEND_HASH_DIGEST_LAST_BLOCK           0
#define HASH_APPEND_HASH_KEY                         1
#define HASH_APPEND_HMAC_KEY                         2
#define HASH_APPEND_HMAC_MESSAGE                     3
#define HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK       4
#define HASH_APPEND_HASH_DIGEST_FOR_SUSPEND          5

/**
  * @brief  Compute the HASH digest, the data are filled by software
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  keyNorLen 64 or 128, short key maximum length.
  * @param  Op hash or hmac operation
  *         This parameter can be one of the following values:
  *            @arg HASH_APPEND_HASH_DIGEST_LAST_BLOCK : hash last message
  *            @arg HASH_APPEND_HASH_KEY : hash key for long key.
  *            @arg HASH_APPEND_HMAC_KEY : hmac key in the end.
  *            @arg HASH_APPEND_HMAC_MESSAGE : hmac message.
  *            @arg HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK : hash multiple message, but not the last message
  *            @arg HASH_APPEND_HASH_DIGEST_FOR_SUSPEND : hash multiple message for suspend function
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus hash_soft_appending_data(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilength, uint8_t keyNorLen, uint8_t Op)
{
    uint32_t counter = 0;
    uint32_t len_last = 0;
    uint32_t len_for = 0;
    uint32_t data_lst = 0;
    uint32_t len_pad_for = 0;
    FlagStatus status = SET;

    if (Op > HASH_APPEND_HASH_DIGEST_FOR_SUSPEND) {
        return ERROR;
    }

    /* Enable HASH */
    hash_cmd(hHash->reg, ENABLE);
    /* Write the Input block in the IN FIFO */
    len_last = Ilength % 4;
    len_for = Ilength / 4;
 
    /* Write data into fifo */
    for (uint32_t i = 0; i < len_for; i += 1) {
        /* Only sta.fiforeqint == 1,you can write data to fifo */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_FIFOREQINT);
        } while (status == RESET);
        hash_data_in(hHash->reg, REG32(Input + i * 4));
        
    }
    /* Write the last data into fifo */
    if (len_last == 1) {
        data_lst = (uint32_t)(0xff&(REG8(Input + len_for * 4))) ; 
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_FIFOREQINT);
        } while (status == RESET);
        hash_data_in(hHash->reg, data_lst);
    } else if (len_last == 2) {
        data_lst = (uint32_t)(0xffff&(REG16(Input + len_for * 4))) ; 
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_FIFOREQINT);
        } while (status == RESET);
        hash_data_in(hHash->reg, data_lst);
    } else if (len_last == 3) {
        data_lst = (uint32_t)(0xffffff&(REG32(Input + len_for * 4))) ; 
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_FIFOREQINT);
        } while (status == RESET);
        hash_data_in(hHash->reg, data_lst);
    }

    /* Hash key */
    if ((Op == HASH_APPEND_HASH_KEY) || (Op == HASH_APPEND_HMAC_KEY)) {
        if (Ilength <= keyNorLen) {
            len_pad_for = len_last ? ((keyNorLen / 4) - len_for - 1) : ((keyNorLen / 4) - len_for);
            if (len_pad_for) {
                for (uint32_t i = 0; i < len_pad_for; i += 1) { 
                    do {
                        status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_FIFOREQINT);
                    } while (status == RESET);
                    hash_data_in(hHash->reg, 0);  
                }
            }
            if (Op == HASH_APPEND_HMAC_KEY) {
                /* wait until calculation finished */
                do {
                    status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_HSHINT);
                } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET)); 
                if (status == RESET) {
                    return ERROR;
                }    
            }
            return SUCCESS;
        } else {
            /* wait until calculation finished */
            do {
                status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_HSHINT);
            } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET));
            if (status == RESET) {
                return ERROR;
            }
            return SUCCESS;
        }
    }
    counter = 0;
    if (Op == HASH_APPEND_HMAC_MESSAGE) { 
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_OPADINT);
        } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET));    
    } else if (Op == HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK) {       
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_CLR_SEGINTC);
        } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET)); 
    } else if (Op == HASH_APPEND_HASH_DIGEST_LAST_BLOCK) {       
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_HSHINT);
        } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET)); 
    }
    if (status == RESET) {
        return ERROR;
    }

    return SUCCESS;
}

/**
  * @brief  Compute the HASH digest, the data are filled by DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  keyNorLen 64 or 128, short key maximum length.
  * @param  Op hash or hmac operation
  *         This parameter can be one of the following values:
  *            @arg HASH_APPEND_HASH_DIGEST_LAST_BLOCK : hash message
  *            @arg HASH_APPEND_HASH_KEY : hash key for long key.
  *            @arg HASH_APPEND_HMAC_KEY : hmac key.
  *            @arg HASH_APPEND_HMAC_MESSAGE : hmac message.
  *            @arg HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK : hash multiple message, but not the last message
  *            @arg HASH_APPEND_HASH_DIGEST_FOR_SUSPEND : hash multiple message for suspend function
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus hash_dma_appending_data(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilength, uint8_t keyNorLen, uint8_t Op)
{
    uint32_t counter = 0;
    uint32_t i = 0;
    uint32_t __attribute__ ((aligned (4))) keybak[32] = {0,};
    int32_t len_last;
    uint32_t len_for;
    FlagStatus status = SET;

    if (Op > HASH_APPEND_HASH_DIGEST_FOR_SUSPEND) {
        return ERROR;
    }

    if (((Op == HASH_APPEND_HASH_KEY) || (Op == HASH_APPEND_HMAC_KEY)) && (Ilength < keyNorLen)) {
        len_last = Ilength % 4;
        len_for = Ilength / 4;

        for (i = 0; i < len_for; i += 1) {       
            keybak[i] = REG32(Input);
            Input += 4;
        }

        if (len_last == 1) {
            keybak[i] = (uint32_t)(0xff&(REG8(Input))) ; 
        } else if (len_last == 2) {
            keybak[i] = (uint32_t)(0xffff&(REG16(Input))) ; 
        } else if (len_last == 3) {
            keybak[i] = (uint32_t)(0xffffff&(REG32(Input))) ; 
        }
        Ilength = keyNorLen;
        hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(keybak);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(keybak);
    #endif
    } else {
        hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Input);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(Input);
    #endif
    }
    hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32((&hHash->reg->FIFO));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&hHash->reg->FIFO));
#endif
    hash_dma_cmd(hHash->reg, ENABLE);
    hHash->HASH_DMA_Init->HASH_UDMA_PAM2M.UDMA_BufferSize = HASH_LEN_INTEGER(Ilength, 4);
    udma_pam2m_init(hHash->HASH_DMA_Init->HASH_TX_DMA_CH, &hHash->HASH_DMA_Init->HASH_UDMA_PAM2M);
    udma_pa2m_it_config(hHash->HASH_DMA_Init->HASH_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
    hash_cmd(hHash->reg, ENABLE);
    udma_pa2m_cmd(hHash->HASH_DMA_Init->HASH_TX_DMA_CH, ENABLE);
    
    /* wait until calculation finished */
    do {
        status = udma_pa2m_get_it_status(hHash->HASH_DMA_Init->HASH_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
        counter++;
    } while ((counter != HASH_ALGO_TIMEOUT) && (status == RESET)); 
    udma_pa2m_clear_it_status(hHash->HASH_DMA_Init->HASH_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
    udma_pa2m_it_config(hHash->HASH_DMA_Init->HASH_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);
    udma_pa2m_cmd(hHash->HASH_DMA_Init->HASH_TX_DMA_CH, DISABLE);
    hash_dma_cmd(hHash->reg, DISABLE);

    /* HMAC function */
    if (((Op == HASH_APPEND_HASH_KEY) && (Ilength > keyNorLen)) || (Op == HASH_APPEND_HMAC_KEY) || (Op == HASH_APPEND_HASH_DIGEST_LAST_BLOCK)) {
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_HSHINT);
        } while ((counter != HASH_ALGO_TIMEOUT) && (status == RESET)); 
        if (status == RESET) {
            return ERROR;
        }
        return SUCCESS;
    } else if (Op == HASH_APPEND_HMAC_MESSAGE) {
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_STA_OPADINT);
        } while ((counter != HASH_ALGO_TIMEOUT) && (status == RESET)); 
    } else if (Op == HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK) {       
        /* wait until calculation finished */
        do {
            status = hash_get_it_status(hHash->reg, HASH_RF_INT_CLR_SEGINTC);
        } while ((counter++ != HASH_ALGO_TIMEOUT) && (status == RESET)); 
    } 

    if (status == RESET) {
        return ERROR;
    }

    return SUCCESS;
}

/**
  * @brief Compute the HASH MD5 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_md5(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[4])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_MD5;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
  
    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 4; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);   
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SHA1 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sha1(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[5])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_1;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);

    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 5; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SHA256 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sha256(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[8])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_256;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);

    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 8; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SHA224 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sha224(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[7])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_224;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
  
    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 7; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);   
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SHA384 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sha384(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[12])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA384;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);

    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 12; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SHA512 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sha512(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[16])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_512;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
  
    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 16; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief HASH writing segment data one by one
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen current segment length to write in byte
  * @param Total totoal message length in byte
  * @param num the number of segment, 0 means first segment, 1 means second segment, etc. and 0xFFFFFFFF means the last segment
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_multi_segment(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Input, uint32_t Ilen, uint64_t Total, uint32_t num, uint32_t Output[16])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint8_t op = HASH_APPEND_HASH_DIGEST_LAST_BLOCK;
    uint8_t len = 0;
    uint8_t block_len = 0;
    ErrStatus err_flg = 0;

    if (num == 0) {
        /* HASH Configuration */
        HASH_InitStructure.HASH_AlgoSelection = algo;
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_InitStructure.HASH_DmaEn = 0;
        HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
        HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
        HASH_InitStructure.HASH_Last_Seg = 0;
        HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
        op = HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK;
    } else if (num == 0xFFFFFFFF) {
        /* HASH Configuration */
        HASH_InitStructure.HASH_AlgoSelection = algo;
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_InitStructure.HASH_DmaEn = 0;
        HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
        HASH_InitStructure.HASH_First_Seg = 0;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
        HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
        op = HASH_APPEND_HASH_DIGEST_LAST_BLOCK;
    } else {
        /* HASH Configuration */
        HASH_InitStructure.HASH_AlgoSelection = algo;
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_InitStructure.HASH_DmaEn = 0;
        HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
        HASH_InitStructure.HASH_First_Seg = 0;
        HASH_InitStructure.HASH_Last_Seg = 0;
        HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
        op = HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK;
    }
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    /* HASH Length Configuration */
    if (num == 0) {   /* first segment */
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = (uint32_t)Total;            /* lower 32bits */
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = (uint32_t)(Total >> 32);
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    } else {
        hHash->reg->CDAT = Ilen;
    }

    switch (algo) {
        case HASH_RF_CTRL_ALGO_MD5:
            len = 4;
            block_len = HASH_MD5_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_1:
            len = 5;
            block_len = HASH_SHA1_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_224:
            len = 7;
            block_len = HASH_SHA224_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SM3:
            len = 8;
            block_len = HASH_SM3_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_256:
            len = 8;
            block_len = HASH_SHA256_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA384:
            len = 12;
            block_len = HASH_SHA384_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_512:
            len = 16;
            block_len = HASH_SHA512_BLOCK_SIZE;
            break;
        default:
            return ERROR;
    }

    /* HASH Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, block_len, op);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), block_len, op);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < len; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief HASH suspend after writing one block
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param HASH_ContextSave point to the structure of HASH_Context contains for storing the needed parameters
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen one block length to write in byte
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_suspend_operation(HASH_HandleTypeDef* hHash, uint16_t algo, HASH_Context* HASH_ContextSave, uint8_t *Input, uint32_t Ilen)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t counter = 0;
    uint32_t ret = 0;
    uint8_t block_len = 0;
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = algo;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);

    if ((algo == HASH_RF_CTRL_ALGO_SHA_512) || (algo == HASH_RF_CTRL_ALGO_SHA384)) {
        block_len = 128;
    } else {
        block_len = 64;
    }
  
    /* HASH Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, block_len, block_len, HASH_APPEND_HASH_DIGEST_FOR_SUSPEND);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, block_len, block_len, HASH_APPEND_HASH_DIGEST_FOR_SUSPEND);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }
    hash_suspend(hHash->reg, ENABLE);
    /* wait until current block writed to fifo */
    while ((counter != HASH_ALGO_TIMEOUT) && (ret == 0)) {
        counter++;
        ret = hash_sys_status(hHash->reg) & BIT(4);
    }
    if (ret == 0) {
        return ERROR;
    } else {
        hash_save_context(hHash->reg, HASH_ContextSave);   
    }
    return SUCCESS;
}

/**
  * @brief HASH resume after suspending
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param HASH_ContextRestore point to the structure of HASH_Context contains parameters used for resume
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen current block length to write in byte
  * @param Total_len message total length to write in byte
  * @param Output calculated result buffer
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_resume_operation(HASH_HandleTypeDef* hHash, uint16_t algo, HASH_Context* HASH_ContextRestore, uint8_t *Input, uint32_t Ilen, uint32_t Total_len, uint32_t Output[16])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint8_t block_len = 0;
    uint8_t len = 0;
    ErrStatus err_flg = 0;

    hash_restore_context(hHash->reg, HASH_ContextRestore);
    HASH_InitStructure.HASH_AlgoSelection = algo;
    /* HASH Length Configuration */
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Total_len;       
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Total_len;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);

    switch (algo) {
        case HASH_RF_CTRL_ALGO_MD5:
            len = 4;
            block_len = HASH_MD5_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_1:
            len = 5;
            block_len = HASH_SHA1_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_224:
            len = 7;
            block_len = HASH_SHA224_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SM3:
            len = 8;
            block_len = HASH_SM3_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_256:
            len = 8;
            block_len = HASH_SHA256_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA384:
            len = 12;
            block_len = HASH_SHA384_BLOCK_SIZE;
            break;
        case HASH_RF_CTRL_ALGO_SHA_512:
            len = 16;
            block_len = HASH_SHA512_BLOCK_SIZE;
            break;
        default:
            return ERROR;
    }

    hash_resume(hHash->reg, ENABLE);

    /* HASH Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, block_len, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), block_len, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < len; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

/**
  * @brief Compute the HASH SM3 digest, the data are filled by software or DMA
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_sm3(HASH_HandleTypeDef* hHash, uint8_t *Input, uint32_t Ilen, uint32_t Output[8])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SM3;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
  
    /* Interrupt Configuration */
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, HASH_LEN_INTEGER(Ilen, 4), HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }

    if (err_flg == ERROR) {
        return ERROR;
    }

    for (int i = 0; i < 8; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;
}

ErrStatus hmac_hash_key(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Key, uint32_t Keylen, uint8_t block_size, uint8_t digest_len, uint8_t *out)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    ErrStatus err_flg = 0;

    if (Keylen > block_size) {
        HASH_InitStructure.HASH_AlgoSelection = algo;
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_InitStructure.HASH_DmaEn = 0;
        HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
        HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
        HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, block_size, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, block_size, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        hash_get_result_rev(hHash->reg, (uint32_t*)(out), digest_len);
        for (int i = digest_len * 4; i < block_size; i++) {
            out[i] = 0;
        }
    } else {
        for (int i = 0; i < Keylen; i++) {
            out[i] = Key[i];
        }
        for (int i = Keylen; i < block_size; i++) {
            out[i] = 0;
        }
    }
    
    return SUCCESS;
}

/**
  * @brief  Compute the HMAC SHA1 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sha1(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[5])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[16] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_1;
    if (Keylen > HASH_SHA1_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SHA1_BLOCK_SIZE) {    
        for (int i = 0; i < 5; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA1_BLOCK_SIZE, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA1_BLOCK_SIZE, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SHA1_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA1_BLOCK_SIZE, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA1_BLOCK_SIZE, HASH_SHA1_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 5; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;   
}

/**
  * @brief  Compute the HMAC MD5 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_md5(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[4])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[16] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_MD5;
    /* Long key, need to hash key */
    if (Keylen > HASH_MD5_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_MD5_BLOCK_SIZE) {    
        for (int i = 0; i < 4; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_MD5_BLOCK_SIZE, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_MD5_BLOCK_SIZE, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_MD5_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_MD5_BLOCK_SIZE, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_MD5_BLOCK_SIZE, HASH_MD5_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 4; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;  
}

/**
  * @brief  Compute the HMAC SHA224 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sha224(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[7])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[16] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_224;
    if (Keylen > HASH_SHA224_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SHA224_BLOCK_SIZE) {    
        for (int i = 0; i < 7; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA224_BLOCK_SIZE, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA224_BLOCK_SIZE, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SHA224_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA224_BLOCK_SIZE, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA224_BLOCK_SIZE, HASH_SHA224_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 7; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;  
}

/**
  * @brief  Compute the HMAC SHA256 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sha256(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[8])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[16] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_256;
    if (Keylen > HASH_SHA256_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SHA256_BLOCK_SIZE) {    
        for (int i = 0; i < 8; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA256_BLOCK_SIZE, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA256_BLOCK_SIZE, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SHA256_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA256_BLOCK_SIZE, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA256_BLOCK_SIZE, HASH_SHA256_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 8; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;  
}

/**
  * @brief  Compute the HMAC SHA384 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sha384(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[12])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[32] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA384;
    if (Keylen > HASH_SHA384_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SHA384_BLOCK_SIZE) {    
        for (int i = 0; i < 12; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA384_BLOCK_SIZE, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA384_BLOCK_SIZE, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SHA384_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA384_BLOCK_SIZE, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA384_BLOCK_SIZE, HASH_SHA384_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 12; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS; 
}

/**
  * @brief  Compute the HMAC SHA512 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sha512(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[16])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[32] = {0};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SHA_512;
    if (Keylen > HASH_SHA512_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SHA512_BLOCK_SIZE) {    
        for (int i = 0; i < 16; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA512_BLOCK_SIZE, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA512_BLOCK_SIZE, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SHA512_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA512_BLOCK_SIZE, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SHA512_BLOCK_SIZE, HASH_SHA512_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 16; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);   
    }
    return SUCCESS; 
}

/**
  * @brief  Compute the HMAC SM3 digest, the data are filled by software or DMA.
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param  Key pointer to the Key used for HMAC.
  * @param  Keylen length of the Key used for HMAC.  
  * @param  Input pointer to the Input buffer to be treated.
  * @param  Ilen length of the Input buffer.
  * @param  Output the returned digest
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hmac_sm3(HASH_HandleTypeDef* hHash, uint8_t *Key, uint32_t Keylen, uint8_t *Input, uint32_t Ilen, uint32_t Output[8])
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0};
    uint32_t __attribute__ ((aligned (4))) keybak[16] = {0,};
    ErrStatus err_flg = 0;

    /* HASH Configuration */
    HASH_InitStructure.HASH_AlgoSelection = HASH_RF_CTRL_ALGO_SM3;
    if (Keylen > HASH_SM3_BLOCK_SIZE) {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
    } else {
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
    }
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
    HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_ip_init(hHash->reg);
    
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
       
    /* Write the hash key in the IN FIFO for long key */
    if (Keylen > HASH_SM3_BLOCK_SIZE) {    
        for (int i = 0; i < 8; i++) {
            keybak[i] = __REV(HASH_DIGEST_REG(hHash->reg, i));
        }
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Ilen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Ilen;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SM3_BLOCK_SIZE, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SM3_BLOCK_SIZE, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
    }

    /* Write the Input block in the IN FIFO */
    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, Input, Ilen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, Input, Ilen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }

    /* Write key data into fifo again */
    if (Keylen <= HASH_SM3_BLOCK_SIZE) {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }   
    } else {
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(keybak), HASH_SM3_BLOCK_SIZE, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(keybak), HASH_SM3_BLOCK_SIZE, HASH_SM3_BLOCK_SIZE, HASH_APPEND_HMAC_KEY);
        } else {
            return ERROR;
        }
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    for (int i = 0; i < 8; i++) {
        Output[i] = HASH_DIGEST_REG(hHash->reg, i);    
    }
    return SUCCESS;  
}

/**
  * @brief HASH Operation init
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  *
  */
void hash_operation_init(HASH_HandleTypeDef* hHash, uint8_t *buf)
{
    hHash->MsgDigestContext->isFirstCfg = 0;
    hHash->MsgDigestContext->total_len = 0;
    hHash->MsgDigestContext->pBuf = buf;
}

/**
  * @brief Appending message for HASH operation
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param Input the address of source data will be writed to FIFO
  * @param Ilen data length of the input buffer in byte
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hash_update(HASH_HandleTypeDef* hHash, uint32_t algo, uint8_t *Input, uint32_t Ilen, uint8_t block_size)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    uint32_t blocks = 0;
    uint8_t left = 0;
    uint8_t fill = 0;
    ErrStatus err_flg = 0;

    HASH_InitStructure.HASH_AlgoSelection = algo;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;

    left = hHash->MsgDigestContext->total_len % block_size;
    fill = block_size - left;
    hHash->MsgDigestContext->total_len += Ilen;

    if (left && (Ilen >= fill)) { 
        if (!hHash->MsgDigestContext->isFirstCfg) {
            hHash->MsgDigestContext->isFirstCfg = 1;
            HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
            HASH_InitStructure.HASH_Last_Seg = 0;
        } else {
            HASH_InitStructure.HASH_First_Seg = 0;
            HASH_InitStructure.HASH_Last_Seg = 0;
        }
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = block_size;
        hash_ip_init(hHash->reg);
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_seg_cur_len_init(hHash->reg, &HASH_SegLenInitStruct);

        memcpy((uint8_t*)(hHash->MsgDigestContext->pBuf + left), (uint8_t*)(Input), fill);
        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, hHash->MsgDigestContext->pBuf, block_size, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, hHash->MsgDigestContext->pBuf, block_size, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        Input += fill;
        Ilen -= fill;
        left = 0;
    } 

    blocks = (Ilen / block_size) * block_size;
    while (Ilen >= block_size) {
        if (!hHash->MsgDigestContext->isFirstCfg) {
            hHash->MsgDigestContext->isFirstCfg = 1;
            HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
            HASH_InitStructure.HASH_Last_Seg = 0;
        } else {
            HASH_InitStructure.HASH_First_Seg = 0;
            HASH_InitStructure.HASH_Last_Seg = 0;
        }
        hash_ip_init(hHash->reg);
        hash_init(hHash->reg, &HASH_InitStructure);
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = blocks;
        hash_seg_cur_len_init(hHash->reg, &HASH_SegLenInitStruct);

        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, (uint8_t*)(Input), blocks, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, (uint8_t*)(Input), blocks, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        Input += blocks;
        Ilen -= blocks; 
    }
    if (Ilen > 0) {
        memcpy((uint8_t*)(hHash->MsgDigestContext->pBuf + left), (uint8_t*)(Input), Ilen);
    }

    return SUCCESS;
}

/**
  * @brief Appending last message and get the digest
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  * @param Output the address of digest data buffer
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  * @param digest_len output digest word length
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
  *            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
  *            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
  *            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
  *            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
  *            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
  *            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
  * @param rev_flg output word endian switch flag
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hash_finish(HASH_HandleTypeDef* hHash, uint32_t algo, uint32_t *Output, uint8_t block_size, uint8_t digest_len, uint8_t rev_flg)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    uint8_t used = 0;
    ErrStatus err_flg = 0;

    used = hHash->MsgDigestContext->total_len % block_size;

    HASH_InitStructure.HASH_AlgoSelection = algo;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = hHash->MsgDigestContext->total_len;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = used;
 
    if (!hHash->MsgDigestContext->isFirstCfg) {
        hHash->MsgDigestContext->isFirstCfg = 1;
        HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    } else {
        HASH_InitStructure.HASH_First_Seg = 0;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    }
    hash_ip_init(hHash->reg);
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if ((hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) || (!used)) {
        err_flg = hash_soft_appending_data(hHash, hHash->MsgDigestContext->pBuf, used, block_size, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else if ((hHash->AppendingMode == HASH_APPENDIND_DATA_DMA)) {
        err_flg = hash_dma_appending_data(hHash, hHash->MsgDigestContext->pBuf, HASH_LEN_INTEGER(used, 4), block_size, HASH_APPEND_HASH_DIGEST_LAST_BLOCK);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    
    if (rev_flg) {
        hash_get_result_rev(hHash->reg, Output, digest_len);
    } else {
        hash_get_result(hHash->reg, Output, digest_len);
    }
    return SUCCESS;
}

/**
  * @brief HMAC Operation init
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HMAC module
  *
  */
void hmac_operetion_init(HASH_HandleTypeDef* hHash, uint8_t *buf, uint8_t *keyBuf)
{
    hHash->MsgHmacContext->isFirstCfg = 0;
    hHash->MsgHmacContext->total_len = 0;
    hHash->MsgHmacContext->pBuf = buf;
    hHash->MsgHmacContext->pKeyBuf = keyBuf;
}

/**
  * @brief Key pre-operation for HMAC calculation
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param Key the address of key data buffer
  * @param Keylen data length of the key data in byte
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  * @param digest_len output digest word length
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
  *            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
  *            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
  *            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
  *            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
  *            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
  *            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hmac_starts(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Key, uint32_t Keylen, uint8_t block_size, uint8_t digest_len)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    ErrStatus err_flg = 0;

    if (Keylen > block_size) {
        HASH_InitStructure.HASH_AlgoSelection = algo;
        HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HASH;
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = Keylen;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
        HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
        HASH_InitStructure.HASH_DmaEn = 0;
        HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
        HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
        HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
        hash_init(hHash->reg, &HASH_InitStructure);
        hash_ip_init(hHash->reg);
        hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            err_flg = hash_soft_appending_data(hHash, Key, Keylen, block_size, HASH_APPEND_HASH_KEY);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            err_flg = hash_dma_appending_data(hHash, Key, Keylen, block_size, HASH_APPEND_HASH_KEY);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        hash_get_result_rev(hHash->reg, (uint32_t*)(hHash->MsgHmacContext->pKeyBuf), digest_len);
        for (int i = digest_len * 4; i < block_size; i++) {
            hHash->MsgHmacContext->pKeyBuf[i] = 0;
        }
    } else {
        for (int i = 0; i < Keylen; i++) {
            hHash->MsgHmacContext->pKeyBuf[i] = Key[i];
        }
        for (int i = Keylen; i < block_size; i++) {
            hHash->MsgHmacContext->pKeyBuf[i] = 0;
        }
    }
    
    return SUCCESS;
}

/**
  * @brief Appending message for HMAC calculation
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param Input the address of input message data buffer
  * @param Ilen data length of the input message data in byte
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hmac_update(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t *Input, uint32_t Ilen, uint8_t block_size)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    uint32_t blocks = 0;
    uint8_t left = 0;
    uint8_t fill = 0;
    ErrStatus err_flg = 0;

    HASH_InitStructure.HASH_AlgoSelection = algo;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;

    left = hHash->MsgHmacContext->total_len % block_size;
    fill = block_size - left;
    hHash->MsgHmacContext->total_len += Ilen;
    if (left && (Ilen >= fill)) { 
        if (!hHash->MsgHmacContext->isFirstCfg) {
            hHash->MsgHmacContext->isFirstCfg = 1;
            HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
            HASH_InitStructure.HASH_Last_Seg = 0;   
        } else {
            HASH_InitStructure.HASH_First_Seg = 0;
            HASH_InitStructure.HASH_Last_Seg = 0;   
        }
        hash_ip_init(hHash->reg);
        hash_init(hHash->reg, &HASH_InitStructure);  
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = block_size;
        hash_seg_cur_len_init(hHash->reg, &HASH_SegLenInitStruct);

        memcpy((uint8_t*)(hHash->MsgHmacContext->pBuf + left), (uint8_t*)(Input), fill);
        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            if (hHash->MsgHmacContext->isFirstCfg == 1) {
                hHash->MsgHmacContext->isFirstCfg = 2;
                err_flg = hash_soft_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
            }
            err_flg = hash_soft_appending_data(hHash, hHash->MsgHmacContext->pBuf, block_size, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            if (hHash->MsgHmacContext->isFirstCfg == 1) {
                hHash->MsgHmacContext->isFirstCfg = 2;
                err_flg = hash_dma_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
            }
            err_flg = hash_dma_appending_data(hHash, hHash->MsgHmacContext->pBuf, block_size, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        Input += fill;
        Ilen -= fill;
        left = 0;
    } 

    blocks = (Ilen / block_size) * block_size;
    while (Ilen >= block_size) {
        if (!hHash->MsgHmacContext->isFirstCfg) {
            hHash->MsgHmacContext->isFirstCfg = 1;
            HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
            HASH_InitStructure.HASH_Last_Seg = 0;    
        } else {
            HASH_InitStructure.HASH_First_Seg = 0;
            HASH_InitStructure.HASH_Last_Seg = 0;          
        }
        hash_ip_init(hHash->reg);
        hash_init(hHash->reg, &HASH_InitStructure);
        HASH_SegLenInitStruct.HASH_Seg_CurrLen = blocks;
        hash_seg_cur_len_init(hHash->reg, &HASH_SegLenInitStruct);

        hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
        /* Write the key in the IN FIFO */
        if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
            if (hHash->MsgHmacContext->isFirstCfg == 1) {
                hHash->MsgHmacContext->isFirstCfg = 2;
                err_flg = hash_soft_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
            }
            err_flg = hash_soft_appending_data(hHash, Input, blocks, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
            if (hHash->MsgHmacContext->isFirstCfg == 1) {
                hHash->MsgHmacContext->isFirstCfg = 2;
                err_flg = hash_dma_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
            }
            err_flg = hash_soft_appending_data(hHash, Input, blocks, block_size, HASH_APPEND_HASH_DIGEST_NOT_LAST_BLOCK);
        } else {
            return ERROR;
        }
        if (err_flg == ERROR) {
            return ERROR;
        }
        Input += blocks;
        Ilen -= blocks; 
    }
    if (Ilen > 0) {
        memcpy((uint8_t*)(hHash->MsgHmacContext->pBuf + left), (uint8_t*)(Input), Ilen);
    }
    return SUCCESS;
}

/**
  * @brief Appending last block message for HMAC calculation
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param algo algorithm selection
  *         This parameter can be one of the following values:
  *            @arg HASH_RF_CTRL_ALGO_SHA_1 : SHA1 algorithm
  *            @arg HASH_RF_CTRL_ALGO_MD5 : MD5 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_224 : SHA224 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_256 : SHA256 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA_512 : SHA512 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SM3 : SM3 algorithm
  *            @arg HASH_RF_CTRL_ALGO_SHA384 : SHA384 algorithm
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hmac_finish(HASH_HandleTypeDef* hHash, uint16_t algo, uint8_t block_size)
{
    HASH_InitTypeDef HASH_InitStructure = {0};
    HASH_SegLenInitTypeDef HASH_SegLenInitStruct = {0}; 
    uint8_t used = 0;
    ErrStatus err_flg = 0;

    used = (hHash->MsgHmacContext->total_len % block_size);
    
    HASH_InitStructure.HASH_AlgoSelection = algo;
    HASH_InitStructure.HASH_AlgoMode = HASH_RF_CTRL_MODE_HMAC;
    HASH_InitStructure.HASH_DmaEn = 0;
    HASH_InitStructure.HASH_DataType = HASH_RF_CTRL_DATATYPE_8_BIT_DATA_OR_BYTES;
    HASH_InitStructure.HASH_TimeOut = HASH_ALGO_TIMEOUT;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[0] = hHash->MsgHmacContext->total_len;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[1] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[2] = 0;
    HASH_SegLenInitStruct.HASH_Seg_TotalLen[3] = 0;
    HASH_SegLenInitStruct.HASH_Seg_CurrLen = used;
 
    if (!hHash->MsgHmacContext->isFirstCfg) {
        hHash->MsgHmacContext->isFirstCfg = 1;
        HASH_InitStructure.HASH_First_Seg = HASH_RF_CTRL_FST_SEG_TRUE;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;
    } else {
        HASH_InitStructure.HASH_First_Seg = 0;
        HASH_InitStructure.HASH_Last_Seg = HASH_RF_CTRL_LAST_TRUE;   
    }
    hash_ip_init(hHash->reg);
    hash_init(hHash->reg, &HASH_InitStructure);
    hash_seg_len_init(hHash->reg, &HASH_InitStructure, &HASH_SegLenInitStruct);
    hash_it_config(hHash->reg, HASH_RF_INT_ENB_TOUTIE, DISABLE);
    /* Write the key in the IN FIFO */
    if ((hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) || (!used)) {
        if (hHash->MsgHmacContext->isFirstCfg == 1) {
            hHash->MsgHmacContext->isFirstCfg = 2;
            err_flg = hash_soft_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
        }
        err_flg = hash_soft_appending_data(hHash, hHash->MsgHmacContext->pBuf, used, block_size, HASH_APPEND_HMAC_MESSAGE);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        if (hHash->MsgHmacContext->isFirstCfg == 1) {
            hHash->MsgHmacContext->isFirstCfg = 2;
            err_flg = hash_dma_appending_data(hHash, hHash->MsgHmacContext->pKeyBuf, block_size, block_size, 5);
        }
        err_flg = hash_dma_appending_data(hHash, hHash->MsgHmacContext->pBuf, HASH_LEN_INTEGER(used, 4), block_size, HASH_APPEND_HMAC_MESSAGE);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    
    return SUCCESS;
}

/**
  * @brief Key end operation to get HMAC result
  *
  * @param hHash pointer to a HASH_HandleTypeDef structure that contains
  *         the configuration information for HASH module
  * @param Output point to output buffer
  * @param block_size block size
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_BLOCK_SIZE : SHA512 block size
  *            @arg HASH_SHA384_BLOCK_SIZE : SHA384 block size
  *            @arg HASH_SHA256_BLOCK_SIZE : SHA256 block size
  *            @arg HASH_SHA224_BLOCK_SIZE : SHA224 block size
  *            @arg HASH_SHA1_BLOCK_SIZE : SHA1 block size
  *            @arg HASH_MD5_BLOCK_SIZE : MD5 block size
  *            @arg HASH_SM3_BLOCK_SIZE : SM3 block size
  * @param digest_len output digest word length
  *         This parameter can be one of the following values:
  *            @arg HASH_SHA512_DIGEST_WORD_SIZE : SHA512 digest word length
  *            @arg HASH_SHA384_DIGEST_WORD_SIZE : SHA384 digest word length
  *            @arg HASH_SHA256_DIGEST_WORD_SIZE : SHA256 digest word length
  *            @arg HASH_SHA224_DIGEST_WORD_SIZE : SHA224 digest word length
  *            @arg HASH_SHA1_DIGEST_WORD_SIZE : SHA1 digest word length
  *            @arg HASH_MD5_DIGEST_WORD_SIZE : MD5 digest word length
  *            @arg HASH_SM3_DIGEST_WORD_SIZE : SM3 digest word length
  * @param rev_flg output word endian switch flag
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus hash_hmac_ends(HASH_HandleTypeDef* hHash, uint8_t *Output, uint8_t block_size, uint8_t digest_len, uint8_t rev_flg)
{
    ErrStatus err_flg = 0;

    if (hHash->AppendingMode == HASH_APPENDIND_DATA_INT_QUERY) {
        err_flg = hash_soft_appending_data(hHash, (uint8_t*)(hHash->MsgHmacContext->pKeyBuf), block_size, block_size, HASH_APPEND_HMAC_KEY);
    } else if (hHash->AppendingMode == HASH_APPENDIND_DATA_DMA) {
        err_flg = hash_dma_appending_data(hHash, (uint8_t*)(hHash->MsgHmacContext->pKeyBuf), block_size, block_size, HASH_APPEND_HMAC_KEY);
    } else {
        return ERROR;
    }
    if (err_flg == ERROR) {
        return ERROR;
    }
    if (rev_flg) {
        hash_get_result_rev(hHash->reg, (uint32_t*)(Output), digest_len);
    } else {
        hash_get_result(hHash->reg, (uint32_t*)(Output), digest_len);
    }
    return SUCCESS;
}
