#include "t0_cryp_algo.h"
#include <stdlib.h>

/**
  * @brief  Padding data for last block
  *
  * @param  Input pointer to the Input buffer.
  * @param  pad_len padding data length.
  * @param  padding_mode padding mode.
  *         This parameter can be one of the following values:
  *            @arg CRYP_ISO_10126_PADDING_MODE : Last data is padding length, others is random
  *            @arg CRYP_PKCS7_PADDING_MODE : padding data all are padding length for block size is less than 32.
  *            @arg CRYP_PKCS5_PADDING_MODE : padding data all are padding length for block size is 8.
  *            @arg CRYP_ZEROS_PADDING_MODE : padding data all are zero
  *            @arg CRYP_ANSIX923_PADDING_MODE: Last data is padding length, others is zero
  */
static void padding_data(uint8_t *Input, uint8_t pad_len, uint8_t padding_mode)
{
    if (padding_mode == CRYP_ANSIX923_PADDING_MODE) {
        if (pad_len == 1) {
            Input[0] = 1;
            return;
        }
        int i = 0;
        for (i = 0; i < (pad_len - 1); i++) {
            Input[i] = 0;
        } 
        Input[i] = pad_len;
    } else if ((padding_mode == CRYP_PKCS7_PADDING_MODE) || (padding_mode == CRYP_PKCS5_PADDING_MODE)) {
        for (int i = 0; i < pad_len; i++) {
            Input[i] = pad_len;
        }
    } else if (padding_mode == CRYP_ISO_10126_PADDING_MODE) {
        if (pad_len == 1) {
            Input[0] = 1;
            return;
        }
        int i = 0;
        for (i = 0; i < (pad_len - 1); i++) {
            srand(__get_rv_cycle()  | __get_rv_instret() | __RV_CSR_READ(CSR_MCYCLE));
            Input[i] = rand() % 256;
        }
        Input[i] = pad_len;
    } else {
        for (int i = 0; i < pad_len; i++) {
            Input[i] = 0;
        }
    }
}

/**
  * @brief  Encrypt or decrypt, the appending data mode is polling method
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  * @param  block_len the length of one complete block.
  * @param  op_fifo input & output fifo operation.
  *         This parameter can be one of the following values:
  *            @arg 0 : only write input fifo data
  *            @arg 1 : only read output fifo data.
  *            @arg 2 : write input & read output fifo data.
  *            @arg 3 : write input & read output fifo data for suspend operation.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus cryp_polling_appending_data(CRYP_HandleTypeDef* hcryp, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t block_len, uint8_t op_fifo)
{
    uint32_t counter = 0;
    uint32_t realLen = CRYP_LEN_INTEGER(Ilength, block_len);
    uint64_t inputaddr = (uint64_t)(Input);
    uint64_t outputaddr = (uint64_t)(Output);
    uint8_t lastLen = Ilength % block_len;
    uint8_t temp[16] = {0};
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    if (op_fifo > 3) {
        return ERROR;
    }

    /* Padding one block length */
    if ((lastLen == 0) && (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
        realLen += block_len;
    }
    for (int i = 0; i < realLen; i += block_len) {
        /* One incomplete block, pad 0 */
        if ((lastLen != 0) && (Ilength < block_len)) {
            int j;
            for (j = 0; j < Ilength; j++) {
                temp[j] = Input[j];
            }
            padding_data(&temp[j], block_len - lastLen, hcryp->PaddingMode);
            inputaddr = (uint64_t)(temp);
        /* Last block, pad 0 when less than block size */
        } else if ((i == (realLen - block_len)) && (lastLen != 0) && (Ilength > block_len)) {
            int j;
            for (j = i; j < Ilength; j++) {
                temp[j - i] = Input[j];
            }
            padding_data(&temp[j - i], block_len - lastLen, hcryp->PaddingMode);          
            inputaddr = (uint64_t)(temp);
        } else if ((i == (realLen - block_len)) && (lastLen == 0)) {
            if (hcryp->PaddingMode != CRYP_NO_PADDING_MODE) {
                padding_data(temp, block_len, hcryp->PaddingMode); 
                inputaddr = (uint64_t)(temp);
            }
        }
        
        /* Write input fifo */
        if ((op_fifo == 0) || (op_fifo == 2) || (op_fifo == 3)) {
            /* Wait until input fifo empty flag is set */
            do {
                bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_IFEM);
            } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
            if (bit_status != SET) {
                return ERROR;
            }

            /* Write the Input block in the IN FIFO */
            for (int j = 0; j < block_len/4; j++) {
                cryp_data_in(hcryp->reg, REG32(inputaddr));
                inputaddr += 4;
                if (op_fifo == 3) {
                    /* suspend when one block not finish */
                    cryp_suspend(hcryp->reg, ENABLE);
                }
            } 
            if (op_fifo == 0) { /* only write in fifo */
                continue;
            }
            if (op_fifo == 2) {
                /* Wait until the complete message has been processed */
                counter = 0;
                do {
                    bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
                    counter++;
                } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));
                if (bit_status != RESET) {
                    return ERROR;
                }
            }
        }

        if (op_fifo == 0) {
            cryp_cmd(hcryp->reg, DISABLE);
            continue;
        } else if (op_fifo == 3) {
            while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_INFSTOPWR));
        }

        /* Wait until output fifo not empty flag is set */
        counter = 0;
        do {
            bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_OFNE);
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
        if (bit_status != SET) {
            return ERROR;
        }
        /* Read the Output block from the Output FIFO */
        for (int j = 0; j < block_len/4; j++) {
            REG32(outputaddr) = cryp_data_out(hcryp->reg);
            outputaddr += 4;
        } 
        if (op_fifo == 3) {
            while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_NBRDY));
        }
    }
    return err_status;
}

/**
  * @brief  Encrypt or decrypt, the appending data mode is interrupt query method
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  * @param  block_len the length of one complete block.
  * @param  op_fifo input & output fifo operation.
  *         This parameter can be one of the following values:
  *            @arg 0 : only write input fifo data
  *            @arg 1 : only read output fifo data.
  *            @arg 2 : write input & read output fifo data.
  *            @arg 3 : write input & read output fifo data for suspend operation.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus cryp_interrupt_query_appending_data(CRYP_HandleTypeDef* hcryp, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t block_len, uint8_t op_fifo)
{
    uint32_t counter = 0;
    uint32_t realLen = CRYP_LEN_INTEGER(Ilength, block_len);
    uint64_t inputaddr = (uint64_t)(Input);
    uint64_t outputaddr = (uint64_t)(Output);
    uint8_t lastLen = Ilength % block_len;
    uint8_t temp[16] = {0};
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    if (op_fifo > 3) {
        return ERROR;
    }
    /* Padding one block length */
    if ((lastLen == 0) && (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
        realLen += block_len;
    }
    cryp_it_config(hcryp->reg, ENABLE, CRYP_RF_IMSCR_INIM);
    cryp_it_config(hcryp->reg, ENABLE, CRYP_RF_IMSCR_OUTIM);
    for (int i = 0; i < realLen; i += block_len) {
        /* One incomplete block, pad 0 */
        if ((lastLen != 0) && (Ilength < block_len)) {
            int j;
            for (j = 0; j < Ilength; j++) {
                temp[j] = Input[j];
            }
            padding_data(&temp[j], block_len - lastLen, hcryp->PaddingMode);
            inputaddr = (uint64_t)(temp);
        /* Last block, pad 0 when less than block size */
        } else if ((i == (realLen - block_len)) && (lastLen != 0) && (Ilength > block_len)) {
            int j;
            for (j = i; j < Ilength; j++) {
                temp[j - i] = Input[j];
            }
            padding_data(&temp[j - i], block_len - lastLen, hcryp->PaddingMode);          
            inputaddr = (uint64_t)(temp);
        } else if ((i == (realLen - block_len)) && (lastLen == 0)) {
            if (hcryp->PaddingMode != CRYP_NO_PADDING_MODE) {
                padding_data(temp, block_len, hcryp->PaddingMode); 
                inputaddr = (uint64_t)(temp);
            }
        }

        /* Write input fifo */
        if ((op_fifo == 0) || (op_fifo == 2) || (op_fifo == 3)) {
            /* Wait until input FIFO not almost full interrupt flag is set */
            counter = 0;
            do {
                bit_status = cryp_get_it_status(hcryp->reg, CRYP_RF_RISR_INRIS);
                counter++;
            } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
            if (bit_status != SET) {
                err_status = ERROR;
                break;
            }
            cryp_clear_it_pending_bit(hcryp->reg, CRYP_RF_CLR_ERR_DIN); 

            /* Write the Input block in the IN FIFO */
            for (int j = 0; j < block_len/4; j++) {
                cryp_data_in(hcryp->reg, REG32(inputaddr));
                inputaddr += 4;
                if (op_fifo == 3) {
                    /* suspend when one block not finish */
                    cryp_suspend(hcryp->reg, ENABLE);
                }
            } 
            if (op_fifo == 0) {
                continue;
            }

            if (op_fifo == 2) {
                /* Wait until the complete message has been processed */
                counter = 0;
                do {
                    bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
                    counter++;
                } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));
                if (bit_status != RESET) {
                    return ERROR;
                }
            }
        } 
        
        if (op_fifo == 0) {
            continue;
        } else if (op_fifo == 3) {
            while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_INFSTOPWR));
        }

        /* Wait until output fifo not almost empty interrupt flag is set */
        counter = 0;
        do {
            bit_status = cryp_get_it_status(hcryp->reg, CRYP_RF_RISR_OUTRIS);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
        if (bit_status != SET) {
            err_status = ERROR;
            break;
        }
        cryp_clear_it_pending_bit(hcryp->reg, CRYP_RF_CLR_ERR_DOUT);

        /* Read the Output block from the Output FIFO */
        for (int j = 0; j < block_len/4; j++) {
            REG32(outputaddr) = cryp_data_out(hcryp->reg);
            outputaddr += 4;
        } 
        if (op_fifo == 3) {
            while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_NBRDY));
        } 
    }

    cryp_it_config(hcryp->reg, DISABLE, CRYP_RF_IMSCR_INIM);
    cryp_it_config(hcryp->reg, DISABLE, CRYP_RF_IMSCR_OUTIM);
    return err_status;
}

/**
  * @brief  Encrypt or decrypt, the appending data mode is DMA method
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  * @param  block_len the length of one complete block.
  * @param  op_fifo input & output fifo operation.
  *         This parameter can be one of the following values:
  *            @arg 0 : only write input fifo data
  *            @arg 1 : only read output fifo data.
  *            @arg 2 : write input & read output fifo data.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus cryp_dma_appending_data(CRYP_HandleTypeDef* hcryp, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t block_len, uint8_t op_fifo)
{
    uint32_t counter = 0;
    uint32_t realLen = CRYP_LEN_INTEGER(Ilength, block_len);
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    if (op_fifo > 2) {
        return ERROR;
    }

    if (op_fifo == 0) {     
        /* Write the Input block in the IN FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Input);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((Input));
    #endif       
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_tx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, ENABLE);
        
        counter = 0;
        do {
            bit_status = udma_pa2m_get_it_status(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
        if (bit_status != SET) {
            err_status = ERROR;
        }
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE); 
    } else if (op_fifo == 1) {
        /* Read the Output block from the Output FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(Output);
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32((&(hcryp->reg->DOUT)));
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((Output));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DOUT)));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_rx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, ENABLE);
        counter = 0;
        do {
            bit_status = udma_pa2m_get_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));

        if (bit_status != SET) {
            err_status = ERROR;
        }
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT); 
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);
    } else {
        /* Write the Input block in the IN FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Input);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((Input));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_tx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, ENABLE);

        /* Read the Output block from the Output FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(Output);
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32((&(hcryp->reg->DOUT)));
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((Output));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DOUT)));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_rx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, ENABLE);

        counter = 0;
        do {
            bit_status = udma_pa2m_get_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));

        if (bit_status != SET) {
            err_status = ERROR;
        }
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT); 
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE); 
    }
    return err_status;
}

/**
  * @brief  Encrypt or decrypt, the appending data mode is DMA method
  *
  * @note  Un-blocking meaning, need to check whether transfer done
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  * @param  block_len the length of one complete block.
  * @param  op_fifo input & output fifo operation.
  *         This parameter can be one of the following values:
  *            @arg 0 : only write input fifo data
  *            @arg 1 : only read output fifo data.
  *            @arg 2 : write input & read output fifo data.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
static ErrStatus cryp_dma_appending_data_unblock(CRYP_HandleTypeDef* hcryp, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t block_len, uint8_t op_fifo)
{
    uint32_t realLen = CRYP_LEN_INTEGER(Ilength, block_len);

    if (op_fifo > 2) {
        return ERROR;
    }

    if (op_fifo == 0) {     
        /* Write the Input block in the IN FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Input);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((Input));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_tx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, ENABLE); 
    } else if (op_fifo == 1) {
        /* Read the Output block from the Output FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(Output);
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32((&(hcryp->reg->DOUT)));
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((Output));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DOUT)));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_rx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, ENABLE);
    } else {
        /* Write the Input block in the IN FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32(Input);
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DIN)));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((Input));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_tx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_TX_DMA_CH, ENABLE);

        /* Read the Output block from the Output FIFO */
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr = ADDR32(Output);
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr = ADDR32((&(hcryp->reg->DOUT)));
    #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstBaseAddr_H = CAL_ADDR_HI((Output));
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((&(hcryp->reg->DOUT)));
    #endif
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_DstInc = PA2M_MDNA_ENABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_SrcInc = PA2M_MSNA_DISABLE;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_PER_SEL = hcryp->CRYP_DMAInit->pa2m_rx_per_sel;
        hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M.UDMA_BufferSize = realLen;
        udma_pam2m_init(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, &hcryp->CRYP_DMAInit->CRYP_UDMA_PAM2M);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);
        udma_pa2m_cmd(hcryp->CRYP_DMAInit->CRYP_RX_DMA_CH, ENABLE); 
    }
    return SUCCESS;
}

/**
  * @brief  Get DMA transfer status when appending data is DMA method
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  dir
  *         This parameter can be one of the following values:
  *            @arg 0 : Get CRYP_TX_DMA full transfer irq status
  *            @arg 1 : Get CRYP_RX_DMA full transfer irq status.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_dma_status_get(CRYP_HandleTypeDef* hcryp, uint8_t dir)
{
    uint32_t counter = 0;
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    if (dir == 1) { 
        do {
            bit_status = udma_pa2m_get_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));

        if (bit_status != SET) {
            err_status = ERROR;
        }
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT); 
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_RX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);    
         
    } else {
        do {
            bit_status = udma_pa2m_get_it_status(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            counter++;
        } while ((counter != CRYP_TIMEOUT) && (bit_status != SET));
        if (bit_status != SET) {
            err_status = ERROR;
        }
        udma_pa2m_clear_it_status(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
        udma_pa2m_it_config(hcryp->CRYP_DMAInit->CRYP_TX_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);  
    }
    return err_status;
}

/**
  * @brief  Generate DecryptKey used AES/SM4 in CBC or ECB Mode
  *
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  algo algorithm select.
  *         This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGO_AES : AES algorithm.
  *            @arg CRYP_RF_CR_ALGO_SM4 : SM4 algorithm.
  * @param  keyaddr key values for generating DecryptKey.
  * @param  Keysize key length.
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit, only for AES algorithm.
  *            @arg 256 : Key length 256bit, only for AES algorithm.
  * @param  key_prepare pointer to the returned buffer storing the DecryptKey.
  */
void cryp_key_prepare(CRYP_HandleTypeDef* hcryp, uint32_t algo, uint8_t * keyaddr, uint16_t Keysize, uint8_t * key_prepare)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint8_t i = 0, pre_status = 0;	
    
    cryp_cmd(hcryp->reg, DISABLE);
    /* Crypto structures initialisation*/
    CRYP_InitStructure.CRYP_Algo = algo;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_DKEY_PREP;
    CRYP_InitStructure.CRYP_AlgoDir = 0;
    CRYP_InitStructure.CRYP_DataType = 0;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    CRYP_InitStructure.CRYP_OdatType  = 0;

    CRYP_InitStructure.CRYP_Din_Cnt = 0;
    CRYP_InitStructure.CRYP_Dout_Cnt = 0;
    CRYP_InitStructure.CRYP_Rlen  = 0;
    CRYP_InitStructure.CRYP_To_Th = 0;
    CRYP_InitStructure.CRYP_Ofifo_aempty_th = 0;
    CRYP_InitStructure.CRYP_Infifo_afull_th = 0;
    
    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Disable mdrst and Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);
    /* Wait until key prepare finish */
    do {
        pre_status = cryp_get_it_status(hcryp->reg, CRYP_RF_RISR_KEYPRPIS);
    } while(pre_status == RESET);	
    cryp_clear_it_pending_bit(hcryp->reg, CRYP_RF_CLR_KEYPRPIC);
    
    cryp_cmd(hcryp->reg, DISABLE);
    /* Read the Output block from the Output FIFO */
    for (i = 0; i < (Keysize / 32); i++) { 
        REG32(key_prepare) = __REV(cryp_get_key(hcryp->reg, i));
        key_prepare += 4;
    }
}

/**
  * @brief  Encrypt and decrypt using AES in CBC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  keyaddr Keys used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_aes_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV1[0] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[1] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[2] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[3] = __REV(*InitVectors);

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CBC;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }   
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Key initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        }
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    } 

    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);     

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using AES in ECB Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  keyaddr Keys used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_aes_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_ECB;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }  
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        }
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    } 

    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);     

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }       
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using AES in CTR Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  keyaddr Keys used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_aes_ctr(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(*InitVectors);

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CTR;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } 
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);     

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using AES in CCM Mode.
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Nonce the nounce used for AES algorithm. It shall be unique for each processing.
  * @param  NonceSize length of the Nonce, must be a 7, 8, 9, 10, 11, 12 or 13.
  * @param  Key pointer to the key buffer.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer in bytes
  * @param  Header pointer to the header buffer.
  * @param  HLength length of the header buffer in bytes.
  * @param  HBuffer pointer to temporary buffer used to append the header
  *         HBuffer size must be equal to Hlength + 21
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the authentication TAG buffer.
  * @param  TAGSize the size of the TAG (called also MAC).
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_ccm(CRYP_HandleTypeDef* hcryp, 
                       uint8_t Mode,
                       uint8_t* Nonce, uint32_t NonceSize,
                       uint8_t *Key, uint16_t Keysize,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength, uint8_t *HBuffer,
                       uint8_t *Output,
                       uint8_t *AuthTAG, uint32_t TAGSize)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    uint64_t keyaddr    = (uint64_t)(Key);
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t tagaddr = (uint64_t)(AuthTAG);
    uint32_t headersize = HLength;
    uint32_t headersizeRlen = 0;
    uint32_t plainRealLength = 0;
    uint32_t loopcounter = 0;
    uint32_t counter = 0;
    uint32_t bufferidx = 0;
    uint32_t __attribute__ ((aligned (4))) temptag[4] = {0}; /* temporary TAG (MAC) */ 
    uint8_t blockb0[16] = {0};/* Block B0 */
    uint8_t ctr[16] = {0}; /* Counter */
    uint64_t ctraddr = (uint64_t)(ctr);
    uint64_t b0addr = (uint64_t)(blockb0);
    
    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;
    
    cryp_cmd(hcryp->reg, DISABLE);
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(ILength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* integer to multiple of 16 bytes */
    plainRealLength = CRYP_LEN_INTEGER(ILength, 16);
    /************************ Formatting the header block ***********************/
    if (headersize != 0) {
        
        /* Check that the associated data (or header) length is lower than 2^16 - 2^8 = 65536 - 256 = 65280 */
        if (headersize < 65280) {
            HBuffer[bufferidx++] = (uint8_t) ((headersize >> 8) & 0xFF);
            HBuffer[bufferidx++] = (uint8_t) ((headersize) & 0xFF);
            headersize += 2;
            
        } else {
            /* header is encoded as 0xff || 0xfe || [headersize]32, i.e., six octets */
            HBuffer[bufferidx++] = 0xFF;
            HBuffer[bufferidx++] = 0xFE;
            HBuffer[bufferidx++] = headersize & 0xff000000;
            HBuffer[bufferidx++] = headersize & 0x00ff0000;
            HBuffer[bufferidx++] = headersize & 0x0000ff00;
            HBuffer[bufferidx++] = headersize & 0x000000ff;
            headersize += 6;
            
        }
        /* Copy the header buffer in internal buffer "HBuffer" */
        for (loopcounter = 0; loopcounter < headersize; loopcounter++) {
            HBuffer[bufferidx++] = Header[loopcounter];
        }
        /* Check if the header size is modulo 16 */
        if ((headersize % 16) != 0) {
            /* Padd the header buffer with 0s till the HBuffer length is modulo 16 */
            for (loopcounter = headersize; loopcounter <= ((headersize/16) + 1) * 16; loopcounter++) {
                HBuffer[loopcounter] = 0;
            }
            /* Set the header size to modulo 16 */
            headersizeRlen = headersize % 16;
            headersize = ((headersize/16) + 1) * 16;
        }
        /* set the pointer headeraddr to HBuffer */
        headeraddr = (uint64_t)(HBuffer);
    }
    /************************* Formatting the block B0 **************************/
    if (headersize != 0) {
        blockb0[0] = 0x40;
    }
    /* Flags byte */
    blockb0[0] |= 0u | (((( (uint8_t) TAGSize - 2) / 2) & 0x07 ) << 3 ) | ( ( (uint8_t) (15 - NonceSize) - 1) & 0x07);

    for (loopcounter = 0; loopcounter < NonceSize; loopcounter++) {
        blockb0[loopcounter+1] = Nonce[loopcounter];
    }
    for ( ; loopcounter < 13; loopcounter++) {
        blockb0[loopcounter+1] = 0;
    }

    blockb0[14] = ((ILength >> 8) & 0xFF);
    blockb0[15] = (ILength & 0xFF);

    /************************* Formatting the initial counter *******************/
    /* Byte 0:
        Bits 7 and 6 are reserved and shall be set to 0
        Bits 3, 4, and 5 shall also be set to 0, to ensure that all the counter blocks
        are distinct from B0
        Bits 0, 1, and 2 contain the same encoding of q as in B0
    */
    ctr[0] = blockb0[0] & 0x07;
    /* byte 1 to NonceSize is the IV (Nonce) */
    for (loopcounter = 1; loopcounter < NonceSize + 1; loopcounter++) {
        ctr[loopcounter] = blockb0[loopcounter];
    }
    /* Set the LSB to 1 */
    
    ctr[15] = 0x00;             

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = (__REV(REG32(ctraddr)));
    b0addr = (uint64_t)(blockb0);
    CRYP_IVInitStructure.CRYP_IV1[0] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[1] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[2] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[3] = (__REV(REG32(b0addr)));
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);

    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);
    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);
    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    /***************************** header phase *******************************/
    if (headersize != 0) {
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize / 4;
        CRYP_InitStructure.CRYP_Rlen = headersizeRlen;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        cryp_cmd(hcryp->reg, DISABLE);
    }
    
    /**************************** payload phase *******************************/
    if (ILength != 0) {
        CRYP_InitStructure.CRYP_Dout_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Din_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Rlen = ILength % 16;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select payload phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, ILength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, ILength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, ILength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, ILength, Output, 16, 2);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        cryp_cmd(hcryp->reg, DISABLE);
    }
    
    /***************************** final phase ********************************/
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 0;
    CRYP_InitStructure.CRYP_Rlen = 0;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);
    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        err_status = cryp_interrupt_query_appending_data(hcryp, Input, 16, (uint8_t*)(temptag), 16, 1); 
    } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
        err_status = cryp_dma_appending_data(hcryp, Input, 16, (uint8_t*)(tagaddr), 16, 1);
    } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
        err_status = cryp_dma_appending_data_unblock(hcryp, Input, 16, (uint8_t*)(tagaddr), 16, 1);
    } else {
        err_status = cryp_polling_appending_data(hcryp, Input, 16, (uint8_t*)(temptag), 16, 1);
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        return err_status;
    }
    /* Copy temporary authentication TAG in user TAG buffer */
    for(loopcounter = 0; (loopcounter < TAGSize); loopcounter++) {
        /* Set the authentication TAG buffer */
        *((uint8_t*)(tagaddr)+loopcounter) = *((uint8_t*)(temptag)+loopcounter);
    }

    return err_status;
}

/**
  * @brief  Suspend after encrypt or decrypt one block
  *
  * @note can not use DMA to append data.
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  algo algorithm selection.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGO_DES: DES algorithm
  *            @arg CRYP_RF_CR_ALGO_TDES: TDES algorithm
  *            @arg CRYP_RF_CR_ALGO_AES: AES algorithm
  *            @arg CRYP_RF_CR_ALGO_SM4: SM4 algorithm
  * @param  algo_mode algorithm mode selection.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGOMODE_ECB: ECB mode
  *            @arg CRYP_RF_CR_ALGOMODE_CBC: CBC mode
  *            @arg CRYP_RF_CR_ALGOMODE_CTR: CTR mode, only for AES & SM4 algorithm
  *            @arg CRYP_RF_CR_ALGOMODE_GCM: GCM mode, only for AES & SM4 algorithm
  *            @arg CRYP_RF_CR_ALGOMODE_GCM: CCM mode, only for AES & SM4 algorithm
  * @param  CRYP_ContextRestore pointer to CRYP_Restore_Contents structure for restoring.
  * @param  InitVectors: Initialisation Vectors.
  * @param  keyaddr Key used for encrypt or decrypt.
  * @param  Keysize key length.
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @note For DES algorithm is invalid, and TDES algorithm has no option 256
  * @param  Input: pointer to the Input buffer.
  * @param  Ilength: length of the Input buffer.
  * @param  Output: pointer to the returned buffer.
  * @param  blockLen: one block length in bytes .
  *           AES & SM4 algorithm is 16, TDES & DES is 8
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_suspend_operation(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t algo, uint32_t algo_mode, CRYP_Restore_Contents *CRYP_ContextRestore, 
                                 uint32_t *InitVectors, uint8_t *keyaddr, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t blockLen)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint32_t i = 0;
    uint32_t counter = 0; 
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV1[0] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[1] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[2] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV1[3] = __REV(*InitVectors);

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo = algo;
    CRYP_InitStructure.CRYP_AlgoMode = algo_mode;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    cryp_cmd(hcryp->reg, DISABLE);
    /* thimeout threshold, 255 is disable this function */
    CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
    /* almost empty threshold in word of OUT FIFO(8 words deep)*/
    CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
    /* almost full threshold in word of IN FIFO(8 words deep) */
    CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
    /* Crypto structures initialisation*/
    cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);

    /* Key initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        if (algo == CRYP_RF_CR_ALGO_DES) {
            CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));   
        } else if (algo == CRYP_RF_CR_ALGO_TDES) {
            CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
            if (Keysize == 192) { /* three independent keys */
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            } else {              /* two independent keys: K1 = K3, K1 & K2 are independent */
                keyaddr -= 12;
                CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            } 
        } else {
            CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
            if (Keysize == 192) {
                CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
            } else if (Keysize == 256) {
                CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
                keyaddr += 4;
                CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
            } else {
                CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
            }
        }
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        if (((algo == CRYP_RF_CR_ALGO_AES) || (algo == CRYP_RF_CR_ALGO_SM4)) && (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT)) {
            cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        }
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);

    /* start */
    if (Ilength != 0) {
        CRYP_InitStructure.CRYP_Dout_Cnt = blockLen / 4;
        CRYP_InitStructure.CRYP_Din_Cnt = blockLen / 4;
        CRYP_InitStructure.CRYP_Rlen = Ilength % blockLen;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, blockLen, Output, blockLen, 3); 
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, blockLen, Output, blockLen, 3);
        }
        cryp_cmd(hcryp->reg, DISABLE);
    } else {
        err_status = ERROR;
    }
    cryp_suspend_save_content(hcryp->reg, CRYP_ContextRestore, &CRYP_KeyInitStructure); 
    return err_status;
}

/**
  * @brief  Resume to continue encrypt or decrypt
  *
  * @note can not use DMA to append data.
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  CRYP_ContextRestore pointer to CRYP_Restore_Contents structure for restoring.
  * @param  Input: pointer to the Input buffer.
  * @param  Ilength: length of the Input buffer.
  * @param  Output: pointer to the returned buffer.
  * @param  blockLen: one block length in bytes
  *           AES & SM4 algorithm is 16, TDES & DES is 8
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_resume_operation(CRYP_HandleTypeDef* hcryp, CRYP_Restore_Contents *CRYP_ContextRestore, uint8_t *Input, uint32_t Ilength, uint8_t *Output, uint8_t blockLen)
{
    uint32_t i = 0;
    uint32_t counter = 0; 
    FlagStatus bit_status = 0;
    ErrStatus err_status = SUCCESS;

    /* resume */
    CRYP_ContextRestore->CRYP_DIN_CNT = CRYP_LEN_INTEGER(Ilength, blockLen) / 4;
    CRYP_ContextRestore->CRYP_DOUT_CNT = CRYP_LEN_INTEGER(Ilength, blockLen) / 4;
    CRYP_ContextRestore->CRYP_RLEN = Ilength % 4;
    cryp_resume_to_continue(hcryp->reg, CRYP_ContextRestore);

    /* continue start */
    if (Ilength != 0) {
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, blockLen, 2); 
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, blockLen, 2);
        }
        cryp_cmd(hcryp->reg, DISABLE);
    } else {
        err_status = ERROR;
    } 
    return err_status;
}

/**
  * @brief  Encrypt and decrypt using AES in GCM Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  key Key used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_gcm(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint32_t *InitVectors, uint32_t *key,
                         uint16_t Keysize, uint8_t *Input, uint32_t ILength,
                         uint8_t *Header, uint32_t HLength,
                         uint8_t *Output, uint8_t *AuthTAG)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint64_t headerlength = HLength * 8;    /* header length in bits */
    uint64_t inputlength = ILength * 8;     /* input length in bits */
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t keyaddr    = (uint64_t)(key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    uint32_t headersize = HLength;
    uint32_t headerReallen = 0;
    uint32_t plainRealLength = 0; 
    uint32_t loopcounter = 0;
    uint32_t counter = 0;
    uint32_t __attribute__ ((aligned (4))) temp[4] = {0};
    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;

    cryp_cmd(hcryp->reg, DISABLE);

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(REG32(ivaddr));

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_GCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(ILength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    /* integer to multiple of 16 bytes */
    plainRealLength = CRYP_LEN_INTEGER(ILength, 16);
    headersize = CRYP_LEN_INTEGER(HLength, 16);

    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);
    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);
    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    /***************************** header phase *******************************/
    if (HLength != 0) {
        CRYP_InitStructure.CRYP_Rlen = HLength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize / 4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /**************************** payload phase *******************************/
    if (ILength != 0) {
        CRYP_InitStructure.CRYP_Rlen = ILength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Din_Cnt = plainRealLength / 4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select payload phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, ILength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, ILength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, ILength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, ILength, Output, 16, 2);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /***************************** final phase ********************************/
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 4;
    CRYP_InitStructure.CRYP_Rlen = 0;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);

    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);
    temp[0] = __REV(headerlength >> 32);
    temp[1] = __REV(headerlength);
    temp[2] = __REV(inputlength >> 32);
    temp[3] = __REV(inputlength);

    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(temp), 16, (uint8_t*)(AuthTAG), 16, 2);

    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    return err_status;
}

/**
  * @brief  Generate authentication code using AES in GMAC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter only can be the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  * @param  InitVectors Initialisation Vectors used for AES algorithm.
  * @param  key Key used for AES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  *            @arg 256 : Key length 256bit.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_aes_gmac(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint32_t *InitVectors, uint32_t *key,
                         uint16_t Keysize, uint8_t *Header, uint32_t HLength, uint8_t *AuthTAG)
{
    if (Mode != CRYP_RF_CR_ALGODIR_ENCRYPT) {
        return ERROR;
    }
    
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint64_t headerlength = HLength * 8;    /* header length in bits */
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t keyaddr    = (uint64_t)(key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    uint32_t headersize = HLength;
    uint32_t loopcounter = 0;
    uint32_t counter = 0;
    uint32_t __attribute__ ((aligned (4))) temp[4] = {0};
    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;

    cryp_cmd(hcryp->reg, DISABLE);

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(REG32(ivaddr));

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_AES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_GCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(HLength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));    
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[6] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[7] = __REV(REG32(keyaddr));    
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else if (Keysize == 256) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_256BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    headersize = CRYP_LEN_INTEGER(HLength, 16);
    
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);
    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);
    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    /***************************** header phase *******************************/
    if (HLength != 0) {
        CRYP_InitStructure.CRYP_Rlen = HLength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize / 4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);

        /* Enable Crypto processor */
        cryp_md_rst(hcryp->reg, DISABLE);
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /***************************** final phase ********************************/
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 4;
    CRYP_InitStructure.CRYP_Rlen = 0;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);

    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);

    temp[0] = __REV(headerlength >> 32);
    temp[1] = __REV(headerlength);
    temp[2] = 0;
    temp[3] = 0;
    
    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(temp), 16, AuthTAG, 16, 2);

    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    return err_status;
}

/**
  * @brief  Encrypt and decrypt using SM4 in CBC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for SM4 algorithm.
  * @param  keyaddr Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_sm4_cbc(CRYP_HandleTypeDef* hcryp, uint32_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef SM4_CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef SM4_CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    /* CRYP Initialization Vectors */
    SM4_CRYP_IVInitStructure.CRYP_IV1[0] = __REV(*InitVectors);
    InitVectors += 1;
    SM4_CRYP_IVInitStructure.CRYP_IV1[1] = __REV(*InitVectors);
    InitVectors += 1;
    SM4_CRYP_IVInitStructure.CRYP_IV1[2] = __REV(*InitVectors);
    InitVectors += 1;
    SM4_CRYP_IVInitStructure.CRYP_IV1[3] = __REV(*InitVectors);

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CBC;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } 
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &SM4_CRYP_KeyInitStructure);
        SM4_CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        SM4_CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        SM4_CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        SM4_CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &SM4_CRYP_KeyInitStructure);
    } else {
        
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        }
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &SM4_CRYP_IVInitStructure);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
  
    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
      
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using SM4 in CTR Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for SM4 algorithm.
  * @param  keyaddr Keys used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_sm4_ctr(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(*InitVectors);
    InitVectors += 1;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(*InitVectors);

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CTR;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } 
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp); 
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
        
    if (Ilength != 0) {

        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using SM4 in CCM Mode.
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Nonce the nounce used for SM4 algorithm. It shall be unique for each processing.
  * @param  NonceSize length of the Nonce, must be a 7, 8, 9, 10, 11, 12 or 13.
  * @param  Key Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer in bytes.
  * @param  Header pointer to the header buffer.
  * @param  HLength length of the header buffer in bytes.
  * @param  HBuffer pointer to temporary buffer used to append the header
  *         HBuffer size must be equal to Hlength + 21
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the authentication TAG buffer.
  * @param  TAGSize the size of the TAG (called also MAC).
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_sm4_ccm(CRYP_HandleTypeDef* hcryp, 
                       uint8_t Mode,
                       uint8_t* Nonce, uint32_t NonceSize,
                       uint8_t *Key,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength, uint8_t *HBuffer,
                       uint8_t *Output,
                       uint8_t *AuthTAG, uint32_t TAGSize)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    uint32_t counter = 0;
    uint64_t keyaddr    = (uint64_t)(Key);
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t tagaddr = (uint64_t)(AuthTAG);
    uint32_t headersize = HLength;
    uint32_t headersizeRlen = 0;
    uint32_t plainRealLength = 0;
    uint32_t loopcounter = 0;
    uint32_t bufferidx = 0;
    uint32_t __attribute__ ((aligned (4))) temptag[4] = {0}; /* temporary TAG (MAC) */ 
    uint8_t blockb0[16] = {0};/* Block B0 */
    uint8_t ctr[16] = {0}; /* Counter */
    uint64_t ctraddr = (uint64_t)(ctr);
    uint64_t b0addr = (uint64_t)(blockb0);

    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;
    
    cryp_cmd(hcryp->reg, DISABLE);

    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(ILength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* integer to multiple of 16 bytes */
    plainRealLength = CRYP_LEN_INTEGER(ILength, 16);

    /************************ Formatting the header block ***********************/
    if (headersize != 0) {
        /* Check that the associated data (or header) length is lower than 2^16 - 2^8 = 65536 - 256 = 65280 */
        if (headersize < 65280) {
            HBuffer[bufferidx++] = (uint8_t) ((headersize >> 8) & 0xFF);
            HBuffer[bufferidx++] = (uint8_t) ((headersize) & 0xFF);
            headersize += 2;
            
        } else {
            /* header is encoded as 0xff || 0xfe || [headersize]32, i.e., six octets */
            HBuffer[bufferidx++] = 0xFF;
            HBuffer[bufferidx++] = 0xFE;
            HBuffer[bufferidx++] = headersize & 0xff000000;
            HBuffer[bufferidx++] = headersize & 0x00ff0000;
            HBuffer[bufferidx++] = headersize & 0x0000ff00;
            HBuffer[bufferidx++] = headersize & 0x000000ff;
            headersize += 6;
            
        }
        /* Copy the header buffer in internal buffer "HBuffer" */
        for (loopcounter = 0; loopcounter < headersize; loopcounter++) {
            HBuffer[bufferidx++] = Header[loopcounter];
        }
        /* Check if the header size is modulo 16 */
        if ((headersize % 16) != 0) {
            /* Padd the header buffer with 0s till the HBuffer length is modulo 16 */
            for (loopcounter = headersize; loopcounter <= ((headersize/16) + 1) * 16; loopcounter++) {
                HBuffer[loopcounter] = 0;
            }
            /* Set the header size to modulo 16 */
            headersize = ((headersize/16) + 1) * 16;
            headersizeRlen = headersize % 16;
        }
        /* set the pointer headeraddr to HBuffer */
        headeraddr = (uint64_t)(HBuffer);
    }
    /************************* Formatting the block B0 **************************/
    if (headersize != 0) {
        blockb0[0] = 0x40;
    }
    /* Flags byte */
    blockb0[0] |= 0u | (((( (uint8_t) TAGSize - 2) / 2) & 0x07 ) << 3 ) | ( ( (uint8_t) (15 - NonceSize) - 1) & 0x07);

    for (loopcounter = 0; loopcounter < NonceSize; loopcounter++) {
        blockb0[loopcounter+1] = Nonce[loopcounter];
    }
    for ( ; loopcounter < 13; loopcounter++) {
        blockb0[loopcounter+1] = 0;
    }

    blockb0[14] = ((ILength >> 8) & 0xFF);
    blockb0[15] = (ILength & 0xFF);

    /************************* Formatting the initial counter *******************/
    /* Byte 0:
        Bits 7 and 6 are reserved and shall be set to 0
        Bits 3, 4, and 5 shall also be set to 0, to ensure that all the counter blocks
        are distinct from B0
        Bits 0, 1, and 2 contain the same encoding of q as in B0
    */
    ctr[0] = blockb0[0] & 0x07;
    /* byte 1 to NonceSize is the IV (Nonce) */
    for (loopcounter = 1; loopcounter < NonceSize + 1; loopcounter++) {
        ctr[loopcounter] = blockb0[loopcounter];
    }
    /* Set the LSB to 1 */
    
    ctr[15] = 0x00;             

    /* Key Initialisation */
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = (__REV(REG32(ctraddr)));
    ctraddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = (__REV(REG32(ctraddr)));
    b0addr = (uint64_t)(blockb0);
    CRYP_IVInitStructure.CRYP_IV1[0] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[1] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[2] = (__REV(REG32(b0addr)));
    b0addr += 4;
    CRYP_IVInitStructure.CRYP_IV1[3] = (__REV(REG32(b0addr)));
    /* CRYP Initialization Vectors */
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);

    /*------------------ AES CRYP_RF_CR_ALGODIR_ENCRYPT ------------------*/
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);

    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg,ENABLE);

    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);
    /***************************** header phase *******************************/
    if (headersize != 0) {
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize / 4;
        CRYP_InitStructure.CRYP_Rlen = headersizeRlen;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);

        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        cryp_cmd(hcryp->reg, DISABLE);
    }
    /**************************** payload phase *******************************/
    if (ILength != 0) {
        CRYP_InitStructure.CRYP_Dout_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Din_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Rlen = ILength % 16;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select payload phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);

        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, ILength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, ILength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, ILength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, ILength, Output, 16, 2);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        cryp_cmd(hcryp->reg, DISABLE);
    }
    /***************************** final phase ********************************/
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 0;
    CRYP_InitStructure.CRYP_Rlen = 0;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);
    /* Enable Crypto processor */
    cryp_cmd(hcryp->reg, ENABLE);

    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        err_status = cryp_interrupt_query_appending_data(hcryp, Input, 16, (uint8_t*)(temptag), 16, 1); 
    } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
        err_status = cryp_dma_appending_data(hcryp, Input, 16, (uint8_t*)(tagaddr), 16, 1);
    } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
        err_status = cryp_dma_appending_data_unblock(hcryp, Input, 16, (uint8_t*)(tagaddr), 16, 1);
    } else {
        err_status = cryp_polling_appending_data(hcryp, Input, 16, (uint8_t*)(temptag), 16, 1);
    }

    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        return err_status;
    }

    /* Copy temporary authentication TAG in user TAG buffer */
    for(loopcounter = 0; (loopcounter < TAGSize); loopcounter++) {
        /* Set the authentication TAG buffer */
        *((uint8_t*)(tagaddr)+loopcounter) = *((uint8_t*)(temptag)+loopcounter);
    }

    return err_status;
}

/**
  * @brief  Encrypt and decrypt using SM4 in GCM Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for SM4 algorithm.
  * @param  key Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  ILength length of the Input buffer.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  Output pointer to the returned buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_sm4_gcm(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint32_t *InitVectors, uint32_t *key,
                       uint8_t *Input, uint32_t ILength,
                       uint8_t *Header, uint32_t HLength,
                       uint8_t *Output, uint8_t *AuthTAG)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint64_t headerlength = HLength * 8;    /* header length in bits */
    uint64_t inputlength = ILength * 8;     /* input length in bits */
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t keyaddr    = (uint64_t)(key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    uint32_t headersize = HLength;
    uint32_t headersizeRlen = 0;
    uint32_t plainRealLength = 0; 
    uint32_t loopcounter = 0;
    uint32_t counter = 0;
    uint32_t __attribute__ ((aligned (4))) temp[4] = {0};
    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(REG32(ivaddr));

    cryp_cmd(hcryp->reg, DISABLE);
    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_GCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(ILength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
    
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    /* integer to multiple of 16 bytes */
    plainRealLength = CRYP_LEN_INTEGER(ILength, 16);
    headersize = CRYP_LEN_INTEGER(HLength, 16);
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);
    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);
    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    /***************************** header phase *******************************/
    if (HLength != 0) {
        CRYP_InitStructure.CRYP_Rlen = HLength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize/4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);

        /* Enable Crypto processor */
        cryp_md_rst(hcryp->reg, DISABLE);
        cryp_cmd(hcryp->reg, ENABLE);

        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, Output, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /**************************** payload phase *******************************/
    if (ILength != 0) {
        CRYP_InitStructure.CRYP_Rlen = ILength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = plainRealLength / 4;
        CRYP_InitStructure.CRYP_Din_Cnt = plainRealLength / 4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select payload phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_PAYLOAD_PH);
        /* Enable Crypto processor */
        cryp_md_rst(hcryp->reg, DISABLE);
        cryp_cmd(hcryp->reg, ENABLE);

        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, ILength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, ILength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, ILength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, ILength, Output, 16, 2);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /***************************** final phase ********************************/
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 4;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);

    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);

    temp[0] = __REV(headerlength >> 32);
    temp[1] = __REV(headerlength);
    temp[2] = __REV(inputlength >> 32);
    temp[3] = __REV(inputlength);

    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(temp), 16, AuthTAG, 16, 2);

    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    return err_status;
}

/**
  * @brief  Generate authentication code using SM4 in GMAC Mode
  *
   @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  InitVectors Initialisation Vectors used for SM4 algorithm.
  * @param  key Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Header pointer to the additional authenticated buffer.
  * @param  HLength length of the additional authenticated buffer.
  * @param  AuthTAG pointer to the AuthTAG buffer.
  *
  * @return An ErrStatus enumeration value:
  *          - SUCCESS: Operation done
  *          - ERROR: Operation failed
  */
ErrStatus cryp_sm4_gmac(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint32_t *InitVectors, uint32_t *key, uint8_t *Header, uint32_t HLength, uint8_t *AuthTAG)
{
    if (Mode != CRYP_RF_CR_ALGODIR_ENCRYPT) {
        return ERROR;
    }
    
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint64_t headerlength = HLength * 8;    /* header length in bits */
    uint64_t headeraddr = (uint64_t)(Header);
    uint64_t keyaddr    = (uint64_t)(key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    uint32_t headersize = HLength;
    uint32_t loopcounter = 0;
    uint32_t counter = 0;
    uint32_t __attribute__ ((aligned (4))) temp[4] = {0};
    ErrStatus err_status = SUCCESS;
    FlagStatus bit_status = 0;

    cryp_cmd(hcryp->reg, DISABLE);

    /* CRYP Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV0[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[1] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[2] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV0[3] = __REV(REG32(ivaddr));

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_GCM;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;

    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(HLength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    headersize = CRYP_LEN_INTEGER(HLength, 16);

    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);
    cryp_init(hcryp->reg, &CRYP_InitStructure);

    /***************************** Init phase *********************************/
    /* Select init phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_INIT_PH);
    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);
    counter = 0;
    do {
        bit_status = cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_CORE_BUSY);
        counter++;
    } while ((counter != CRYP_TIMEOUT) && (bit_status != RESET));

    if (bit_status == SET) {
        return ERROR;
    }
    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    /***************************** header phase *******************************/
    if (HLength != 0) {
        CRYP_InitStructure.CRYP_Rlen = HLength % 16;
        CRYP_InitStructure.CRYP_Dout_Cnt = 0;
        CRYP_InitStructure.CRYP_Din_Cnt = headersize / 4;
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Select header phase */
        cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_AAD_PH);

        /* Enable Crypto processor */
        cryp_md_rst(hcryp->reg, DISABLE);
        cryp_cmd(hcryp->reg, ENABLE);

        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        } else {
            err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(headeraddr), headersize, NULL, 16, 0);
        }
        while (RESET == cryp_get_flag_status(hcryp->reg, CRYP_RF_SR_DONE));
        /* Disable Crypto processor */
        cryp_cmd(hcryp->reg, DISABLE);
    }

    /***************************** final phase ********************************/
    /* CRYP Initialization Vectors */
    cryp_iv_init_gcm_ccm(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Dout_Cnt = 4;
    CRYP_InitStructure.CRYP_Din_Cnt = 4;
    cryp_init(hcryp->reg, &CRYP_InitStructure);
    /* Select final phase */
    cryp_phase_config(hcryp->reg, CRYP_RF_CR_GCM_CCMPH_FINAL_PH);

    /* Enable Crypto processor */
    cryp_md_rst(hcryp->reg, DISABLE);
    cryp_cmd(hcryp->reg, ENABLE);

    temp[0] = __REV(headerlength >> 32);
    temp[1] = __REV(headerlength);
    temp[2] = 0;
    temp[3] = 0;

    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
    /* DMA disable */
    cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    err_status = cryp_polling_appending_data(hcryp, (uint8_t*)(temp), 16, AuthTAG, 16, 2);

    /* Disable Crypto processor */
    cryp_cmd(hcryp->reg, DISABLE);

    return err_status;
}

/**
  * @brief  Encrypt and decrypt using SM4 in ECB Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  keyaddr Key used for SM4 algorithm, the length of the key must be 128bits.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_sm4_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode,uint8_t *keyaddr, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);

    /* CRYP Initialization Structure */
    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_SM4;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_ECB;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    /* Algorithm dir encrypt or decrypt */
    CRYP_InitStructure.CRYP_AlgoDir = Mode; 

    /* Crypto structures initialisation*/
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        /* Select User COnfigure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, &CRYP_KeyInitStructure);
    } else {
        cryp_config_key_size(hcryp->reg, CRYP_RF_CR_KEYSIZE_128BIT);
        
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        }
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    /* Flush IN/OUT FIFOs */
    cryp_fifo_flush(hcryp->reg);
        
    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 16) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 16) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 16) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 16) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 16;

        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 16, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 16, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 16, 2);
        }
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using DES in ECB Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *           This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Key Key used for DES algorithm.
  * @param  Ilength length of the Input buffer.
  * @param  Input pointer to the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_des_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t Key[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0}; 
    uint64_t keyaddr = (uint64_t)(Key);
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* Key Initialisation */
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, & CRYP_KeyInitStructure);
    } else {
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    } 

    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_DES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_ECB;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(2);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } 
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
    /* Flush IN/OUT FIFO */
    cryp_fifo_flush(hcryp->reg);

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 8) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 8) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 8) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 8;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 8, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 8, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        }       
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0; 
}

/**
  * @brief  Encrypt and decrypt using TDES in CBC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *           This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  Key Key used for TDES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  * @param  InitVectors Initialisation Vectors used for TDES algorithm.
  * @param  Input pointer to the Input buffer.
  * @param  Ilength length of the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_tdes_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *Key, uint16_t Keysize, uint8_t InitVectors[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    CRYP_IVInitTypeDef TDES_CRYP_IVInitStructure = {0};
    uint64_t keyaddr    = (uint64_t)(Key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* Key Initialisation */
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) { /* three independent keys */
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
        } else {              /* two independent keys: K1 = K3, K1 & K2 are independent */
            keyaddr -= 12;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
        }
        
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, & CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }
    
    /* Initialization Vectors */
    TDES_CRYP_IVInitStructure.CRYP_IV1[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    TDES_CRYP_IVInitStructure.CRYP_IV1[1] = __REV(REG32(ivaddr));
    cryp_iv_init(hcryp->reg, &TDES_CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_TDES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CBC;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(2);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } 
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
    
    /* Flush IN/OUT FIFO */
    cryp_fifo_flush(hcryp->reg);
  
    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 8) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 8) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 8) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 8;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 8, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 8, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        }       
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}

/**
  * @brief  Encrypt and decrypt using TDES in ECB Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *           This parameter can be one of the following values:
  *            @arg MODE_ENCRYPT: Encryption
  *            @arg MODE_DECRYPT: Decryption
  * @param  Key Key used for TDES algorithm.
  * @param  Keysize length of the Key
  *         This parameter can be one of the following values:
  *            @arg 128 : Key length 128bit.
  *            @arg 192 : Key length 192bit.
  * @param  Ilength length of the Input buffer.
  * @param  Input pointer to the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_tdes_ecb(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t *Key, uint16_t Keysize, uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    uint64_t keyaddr    = (uint64_t)(Key);
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* Key Initialisation */
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[2] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[3] = __REV(REG32(keyaddr));
        if (Keysize == 192) { /* three independent keys */
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
        } else {              /* two independent keys: K1 = K3, K1 & K2 are independent */
            keyaddr -= 12;
            CRYP_KeyInitStructure.CRYP_Key[4] = __REV(REG32(keyaddr));
            keyaddr += 4;
            CRYP_KeyInitStructure.CRYP_Key[5] = __REV(REG32(keyaddr));
        }
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, & CRYP_KeyInitStructure);
    } else {
        if (Keysize == 192) {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_192BIT;
        } else {
            CRYP_InitStructure.CRYP_KeySize = CRYP_RF_CR_KEYSIZE_128BIT;
        }
        cryp_config_key_size(hcryp->reg, CRYP_InitStructure.CRYP_KeySize);
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    }

    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_TDES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_ECB;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(2);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    CRYP_InitStructure.CRYP_AlgoDir = Mode;

    /* Flush IN/OUT FIFO */
    cryp_fifo_flush(hcryp->reg);

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 8) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 8) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 8) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 8;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 8, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 8, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        }       
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0; 
}

/**
  * @brief  Encrypt and decrypt using DES in CBC Mode
  *
  * @note   Appending data mode including CPU polling, CPU interrupt query & DMA if has
  * @param  hcryp pointer to a CRYP_HandleTypeDef structure that contains
  *         the configuration information for CRYP module
  * @param  Mode encryption or decryption Mode.
  *          This parameter can be one of the following values:
  *            @arg CRYP_RF_CR_ALGODIR_ENCRYPT: Encryption
  *            @arg CRYP_RF_CR_ALGODIR_DECRYPT: Decryption
  * @param  Key Key used for DES algorithm.
  * @param  InitVectors Initialisation Vectors used for DES algorithm.
  * @param  Ilength length of the Input buffer
  * @param  Input pointer to the Input buffer.
  * @param  Output pointer to the returned buffer.
  *
  * @retval 0  operation done
  * @retval 1 Error, in encrypt algorithm, if the padding mode is no padding, the length of input buffer must be the multiple of block size
  * @retval 2 Error, in decrypt algorithm, the padding mode is no padding, and the length of input buffer must be the multiple of block size
  * @retval 3 Error, Input buffer length is zero
  * @retval 4 Error, timeout
  */
uint8_t cryp_des_cbc(CRYP_HandleTypeDef* hcryp, uint8_t Mode, uint8_t Key[8], uint8_t InitVectors[8], uint8_t *Input, uint32_t Ilength, uint8_t *Output)
{
    CRYP_InitTypeDef CRYP_InitStructure = {0};
    CRYP_KeyInitTypeDef CRYP_KeyInitStructure = {0};
    CRYP_IVInitTypeDef CRYP_IVInitStructure = {0};
    uint64_t keyaddr    = (uint64_t)(Key);
    uint64_t ivaddr     = (uint64_t)(InitVectors);
    ErrStatus err_status = SUCCESS;

    cryp_cmd(hcryp->reg, DISABLE);
    /* Key Initialisation */
    if (hcryp->key_slt.key_src == CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY) {
        cryp_key_struct_init(hcryp->reg, &CRYP_KeyInitStructure);
        CRYP_KeyInitStructure.CRYP_Key[0] = __REV(REG32(keyaddr));
        keyaddr += 4;
        CRYP_KeyInitStructure.CRYP_Key[1] = __REV(REG32(keyaddr));
        /* Select User Configure Key Mode */
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_init(hcryp->reg, & CRYP_KeyInitStructure);
    } else {
        
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_CFG_KEY, hcryp->key_slt.key_grp);
        cryp_key_selection(hcryp->reg, CRYP_RF_EFUSE_KEY_KEY_SEL_USE_FUSE_KEY, hcryp->key_slt.key_grp);
    } 

    /* Initialization Vectors */
    CRYP_IVInitStructure.CRYP_IV1[0] = __REV(REG32(ivaddr));
    ivaddr += 4;
    CRYP_IVInitStructure.CRYP_IV1[1] = __REV(REG32(ivaddr));
    cryp_iv_init(hcryp->reg, &CRYP_IVInitStructure);

    CRYP_InitStructure.CRYP_Algo  = CRYP_RF_CR_ALGO_DES;
    CRYP_InitStructure.CRYP_AlgoMode = CRYP_RF_CR_ALGOMODE_CBC;
    CRYP_InitStructure.CRYP_DataType = CRYP_RF_CR_IDATYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_OdatType = CRYP_RF_CR_ODATTYPE_BYTE_SWAP;
    CRYP_InitStructure.CRYP_Gcm_Ccmph = 0;
    /* Appending data mode */
    if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(2);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(1);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    } else if ((hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) || (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK)) {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(0xff);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, ENABLE);
        /* DMA enable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, ENABLE);    
    } else {
        /* thimeout threshold, 255 is disable this function */
        CRYP_InitStructure.CRYP_To_Th = CRYP_RF_TH_TO_TH(Ilength / 4);
        /* almost empty threshold in word of OUT FIFO(8 words deep)*/
        CRYP_InitStructure.CRYP_Ofifo_aempty_th = CRYP_RF_TH_OUTFIFO_AEMPTY_TH(4);
        /* almost full threshold in word of IN FIFO(8 words deep) */
        CRYP_InitStructure.CRYP_Infifo_afull_th = CRYP_RF_TH_INFIFO_AFULL_TH(4);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DIEN, DISABLE);
        /* DMA disable */
        cryp_dma_cmd(hcryp->reg, CRYP_RF_DMAEN_DOEN, DISABLE);
    }
    CRYP_InitStructure.CRYP_AlgoDir = Mode;
  
    /* Flush IN/OUT FIFO */
    cryp_fifo_flush(hcryp->reg);

    if (Ilength != 0) {
        if (Mode == CRYP_RF_CR_ALGODIR_ENCRYPT) {
            if ((Ilength % 8) && (hcryp->PaddingMode == CRYP_NO_PADDING_MODE)) {
                return 1;
            } else if (hcryp->PaddingMode == CRYP_NO_PADDING_MODE) {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
            } else if (Ilength % 8) {
                CRYP_InitStructure.CRYP_Dout_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
                CRYP_InitStructure.CRYP_Din_Cnt = CRYP_LEN_INTEGER(Ilength, 8) / 4;
            } else {
                CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4  + 4;
                CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4 + 4;
            }
        } else {
            if ((Ilength % 8) || (hcryp->PaddingMode != CRYP_NO_PADDING_MODE)) {
                return 2;
            }
            CRYP_InitStructure.CRYP_Dout_Cnt = Ilength / 4 ;
            CRYP_InitStructure.CRYP_Din_Cnt = Ilength / 4;
        }
        CRYP_InitStructure.CRYP_Rlen = Ilength % 8;
        /* Crypto Init for CRYP_RF_CR_ALGODIR_DECRYPT process */
        cryp_init(hcryp->reg, &CRYP_InitStructure);
        /* Enable Crypto processor */
        cryp_cmd(hcryp->reg, ENABLE);
        if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_INT_QUERY) {
            err_status = cryp_interrupt_query_appending_data(hcryp, Input, Ilength, Output, 8, 2); 
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA) {
            err_status = cryp_dma_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        } else if (hcryp->AppendingMode == CRYP_APPENDIND_DATA_DMA_UNBLOCK) {
            err_status = cryp_dma_appending_data_unblock(hcryp, Input, Ilength, Output, 8, 2);
        } else {
            err_status = cryp_polling_appending_data(hcryp, Input, Ilength, Output, 8, 2);
        }       
        if (hcryp->AppendingMode != CRYP_APPENDIND_DATA_DMA_UNBLOCK)
            cryp_cmd(hcryp->reg, DISABLE);
    } else {
        return 3;
    }
    if (err_status == ERROR) {
        return 4;
    }
    return 0;
}
