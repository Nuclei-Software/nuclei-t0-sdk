/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/* Includes ------------------------------------------------------------------*/
#include "t0_qspi.h"
#include "t0.h"
#include "t0_conf.h"

/**
 * @file     t0_qspi.c
 * @brief    This file contains all the functions prototypes for the QSPI firmware
  */

/* QSPI registers Masks */
#define QSPI_CR_CLEAR_MASK                 (BITS(0,6))
#define QSPI_CSMODE_CLEAR_MASK             (BITS(0,1))
#define QSPI_FMT_CLEAR_MASK                (BITS(0,21))
#define QSPI_FORCE_CLEAR_MASK              (BITS(0,4))
/* QSPI_TX_MARK */
#define QSPI_TX_MASK                       BITS(0,2)
/* QSPI_RX_MARK */
#define QSPI_RX_MASK                       BITS(0,2)
/* QSPI_DELAY0 Mask*/
#define QSPI_DELAY0_CSSCK_MASK             BITS(0,7)
#define QSPI_DELAY0_SCKCS_MASK             BITS(16,23)
/* QSPI_DELAY1 Mask*/
#define QSPI_DELAY1_INTERCS_MASK           BITS(0,7)
#define QSPI_DELAY1_INTERXFR_MASK          BITS(16,23)
/* QSPI rxedge Mask*/
#define QSPI_RXEDGE_MASK                   BIT(0)

/**
  * @brief      Initialize QSPI parameter.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_Struct QSPI parameter initialization stuct members of the structure.
  */
void qspi_init(QSPI_TypeDef *QSPIx, QSPI_InitTypeDef *QSPI_Struct)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_SPI_SCKDIV_PRESCALER(QSPI_Struct->SCKDIV));
    assert_param(IS_QSPI_SPI_SCKMODE_CPOL(QSPI_Struct->CPOL));
    assert_param(IS_QSPI_SPI_SCKMODE_CPHA(QSPI_Struct->CPHA));
    assert_param(IS_QSPI_SPI_CSMODE_MODE(QSPI_Struct->CSMode));
    assert_param(IS_QSPI_SPI_FMT_ENDIAN(QSPI_Struct->Endian));
    assert_param(IS_QSPI_SPI_FMT_LEN(QSPI_Struct->DataSize));
    assert_param(IS_QSPI_SPI_FMT_PROTO(QSPI_Struct->ProtolMode));
    assert_param(IS_QSPI_SPI_CR_MODE(QSPI_Struct->DevMode));
    assert_param(IS_QSPI_SPI_CR_SSM(QSPI_Struct->SSM));

    uint32_t reg = 0U;
    uint32_t reg_cr = 0U;
    /* Set  SCKDIV register according to QSPI BaudRatePrescaler value */
    QSPIx->SCKDIV = QSPI_Struct->SCKDIV;
    /* Configure QSPIx  CPOL bit */
    QSPIx->SCKMODE |= QSPI_Struct->CPOL;
    /* Configure QSPIx  CPHA bit */
    QSPIx->SCKMODE |= QSPI_Struct->CPHA;

    /* Configure QSPIx CS mode */
    reg = QSPIx->CSMODE;
    reg &= ~QSPI_CSMODE_CLEAR_MASK;
    reg |= (QSPI_Struct->CSMode);
    QSPIx->CSMODE = reg;

    /* Configure QSPIx force*/
    reg = 0;
    reg = QSPIx->FORCE;
    reg &= ~QSPI_FORCE_CLEAR_MASK;
    reg |= QSPI_Struct->Force;
    QSPIx->FORCE = reg;

    /* Configure QSPIx direction, first transmitted ,datasize ,Protol*/
    reg = 0;
    reg = QSPIx->FMT;
    reg &= ~QSPI_FMT_CLEAR_MASK;
    reg |= (QSPI_Struct->Endian | QSPI_Struct->DataSize | QSPI_Struct->ProtolMode);
    QSPIx->FMT = reg;

    /* Configure QSPIxMSTR bits and SSM bits according to  DevMode and  SSM value*/
    reg_cr = QSPIx->CR;
    reg_cr &= ~ QSPI_CR_CLEAR_MASK;
    reg_cr |= (QSPI_Struct->DevMode | QSPI_Struct->SSM | QSPI_CR_CSOE_ENABLE | QSPI_CR_CSI_OFF );
    reg_cr |= (QSPI_Struct->TxDmaCont | QSPI_Struct->RxDmaCont);
    if (QSPI_CR_DMA_TX_ENABLE == QSPI_Struct->Tx_DMA) qspi_tx_dma_start(QSPIx, ENABLE);
    if (QSPI_CR_DMA_RX_ENABLE == QSPI_Struct->Rx_DMA) qspi_rx_dma_start(QSPIx, ENABLE);
    QSPIx->CR = reg_cr;

}

/**
  * @brief  Fills each QSPI_InitTypeDef member with its default value.
  * @param  QSPI_Struct pointer to a QSPI_InitTypeDef structure which will be initialized.
  */
void qspi_struct_init(QSPI_InitTypeDef *QSPI_Struct)
{
/* ---------------------------------- Reset QSPI init structure parameters values ----------------------------------- */
    /* Initialize the ProtolMode member */
    QSPI_Struct->ProtolMode =QSPI_FMT_PROTO_SINGLE;

    /* initialize the DevMode member */
    QSPI_Struct->DevMode =QSPI_CR_MODE_MASTER;

    /* initialize the DataSize member */
    QSPI_Struct->DataSize =QSPI_FMT_LEN_8B;
    /* Initialize the CPOL member */
    QSPI_Struct->CPOL =QSPI_SCKMODE_CPOL_LOW ;
    /* Initialize the CPHA member */
    QSPI_Struct->CPHA =QSPI_SCKMODE_CPHA_EDGE1;
    /* Initialize the SSM member */
    QSPI_Struct->SSM =QSPI_CR_SSM_HARD;
    /* Initialize the SCKDIV member */
    QSPI_Struct->SCKDIV =QSPI_SCKDIV_PRESCALER_4;
    /* Initialize the Endian member */
    QSPI_Struct->Endian =QSPI_FMT_ENDIAN_MSB;
    /* Initialize the CSModet member */
    QSPI_Struct->CSMode =QSPI_CSMODE_MODE_AUTO;
    /* Initialize the Force member */
    QSPI_Struct->Force = 0;
    QSPI_Struct->Tx_DMA =QSPI_CR_DMA_TX_DISABLE;
    QSPI_Struct->Rx_DMA =QSPI_CR_DMA_RX_DISABLE;
    QSPI_Struct->TxDmaCont =QSPI_CR_DMA_TCONTINOUS_MODE_DISABLE;
    QSPI_Struct->RxDmaCont =QSPI_CR_DMA_RCONTINOUS_MODE_DISABLE;
}

/**
  * @brief      Configures QSPI CS in slave mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx CS signal.
  *                     This parameter can be ENABLE or DISABLE.
  */
void qspi_ssm_switch(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status == ENABLE) {
        /* Set cs enabled */
        QSPIx->CR &= (~QSPI_CR_CSI_OFF);
    } else {
        /* Set cs disabled */
        QSPIx->CR |=QSPI_CR_CSI_OFF;
    }
}

/**
  * @brief      Configures QSPI frame size .
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  FrameSize QSPI transmit one frame size.
  */
void qspi_frame_size_config(QSPI_TypeDef *QSPIx, uint32_t FrameSize)
{
    uint32_t value = QSPIx->FMT;
    value &= ~QSPI_FMT_LEN_MASK;

    QSPIx->FMT = (value | (FrameSize << QSPI_FMT_LEN_OFS));
}

/**
  * @brief      just QSPI bus width.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  BusWidth spi bus width.
  */
void qspi_bus_width_switch(QSPI_TypeDef *QSPIx, uint32_t BusWidth)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    uint32_t value = QSPIx->FMT;
    value &= ~QSPI_FMT_PROTO_MASK;

    if (QSPI_FMT_PROTO_SINGLE == BusWidth) {
        QSPIx->FMT = value | QSPI_FMT_PROTO_SINGLE;
    } else if (QSPI_FMT_PROTO_DUAL == BusWidth) {
        QSPIx->FMT = value | QSPI_FMT_PROTO_DUAL;
    } else if (QSPI_FMT_PROTO_QUAD == BusWidth) {
         QSPIx->FMT = value | QSPI_FMT_PROTO_QUAD;
    }
}

/**
  * @brief      just QSPI force enable.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  HrStatus spi hold/reset Status.
  * @param  WpStatus spi write protect Status.
  */
void qspi_force_enable(QSPI_TypeDef *QSPIx, ControlStatus HrStatus, ControlStatus WpStatus)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_FUNCTIONAL_STATE(HrStatus));
    assert_param(IS_FUNCTIONAL_STATE(WpStatus));

    if (HrStatus == DISABLE) {
        QSPIx->FORCE &= ~QSPI_FORCE_EN;
    } else {
        QSPIx->FORCE |= QSPI_FORCE_EN;
    }

    if (WpStatus == DISABLE) {
        QSPIx->FORCE &= ~QSPI_FORCE_WP;
    } else {
        QSPIx->FORCE |= QSPI_FORCE_WP;
    }
}

/**
  * @brief      Configures QSPI ddr mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx CS signal.
  *                     This parameter can be ENABLE or DISABLE.
  */
void qspi_ddr_mode_enable(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status == ENABLE) {
        QSPIx->CR |=QSPI_CR_DDR_ENABLE;
    } else {
        QSPIx->CR &= (~QSPI_CR_DDR_ENABLE);
    }
}

/**
  * @brief      Configures QSPI Sample Point.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param SamplePoint Usage scenario: default value of 0, indicating a delay of 3 time units on top of the standard
  * sampling point in SDR mode, with a delay unit of the bus clock
  */
void qspi_rx_sdr_sample_config(QSPI_TypeDef *QSPIx, uint32_t SamplePoint)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    QSPIx->SDR_SCKSAMPLE = QSPI_SDR_SCKSAMPLE_SDR_SCKSAMPLE(SamplePoint);
}

/**
  * @brief      Configures QSPI  TX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Mark Interruption thresholds
  */
void qspi_txmark_config(QSPI_TypeDef *QSPIx, uint32_t Mark)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_TX_RX_WATERMARK(Mark));

    /* Set TX Interruption thresholds bit value */
    QSPIx->TX_MARK = Mark & QSPI_TX_MASK;
}

/**
  * @brief      Configures QSPI RX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Mark Interruption thresholds.
  */
void qspi_rxmark_config(QSPI_TypeDef *QSPIx, uint32_t Mark)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_TX_RX_WATERMARK(Mark));

    /* Set RX Interruption thresholds bit value */
    QSPIx->RX_MARK = Mark & QSPI_RX_MASK;
}

/**
  * @brief      Configures QSPI  TX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Size tx size
  */
void qspi_txsize_config(QSPI_TypeDef *QSPIx, uint32_t Size)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Set TX Interruption thresholds bit value */
    QSPIx->TSIZE = Size & QSPI_TSIZE_NUM_MASK;
}

/**
  * @brief      Configures QSPI RX water mark.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Size rx size
  */
void qspi_rxsize_config(QSPI_TypeDef *QSPIx, uint32_t Size)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Set RX Interruption thresholds bit value */
    QSPIx->RSIZE = Size & QSPI_RSIZE_NUM_MASK;
}

/**
  * @brief      Configures QSPI Direction
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Direction QSPI_FMT_DIR_TX,QSPI_FMT_DIR_RX.
  *  This parameter can be one of the following values
  *     \arg QSPI_FMT_DIR_TX Selects Tx transmission direction.
  *     \arg QSPI_FMT_DIR_RX Selects Rx receive direction.
  */
void qspi_direction_config(QSPI_TypeDef *QSPIx, uint32_t Direction)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_SPI_FMT_DIR(Direction));

    if (Direction ==QSPI_FMT_DIR_TX) {
        /* Set the Tx/Rx mode */
        QSPIx->FMT |=QSPI_FMT_DIR_TX;
    } else {
        /* Set the Rx only mode */
        QSPIx->FMT &= (~QSPI_FMT_DIR_TX);
    }
}

/**
  * @brief      Enables or disables QSPI interrupts.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IE specifies the QSPI interrupt source to be enabled or disabled.
  *  This parameter can be one of the following values
  *     \arg QSPI_IE_TX
  *     \arg QSPI_IE_RX
  *     \arg QSPI_IE_TX_UDR
  *     \arg QSPI_IE_RX_OVR
  *     \arg QSPI_IE_RX_UDR
  *     \arg QSPI_IE_TX_OVR
  *     \arg QSPI_IE_DONE
  *     \arg QSPI_IE_TX_DONE
  *     \arg QSPI_IE_RX_DONE
  * @param  Status new state of the QSPIx peripheral.
  *                    This parameter can be ENABLE or DISABLE.
  */
void qspi_it_config(QSPI_TypeDef *QSPIx, uint32_t QSPI_IE, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        /* Enable the selected QSPI interrupt */
        QSPIx->IE |= QSPI_IE;
    } else {
        /* Disable the selected QSPI interrupt */
        QSPIx->IE &= ~QSPI_IE;
    }
}

/**
  * @brief      Enables or disables QSPI interrupts.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IE specifies the QSPI interrupt source to be enabled or disabled.
  *     \arg QSPI_IE_TX
  *     \arg QSPI_IE_RX
  *     \arg QSPI_IE_TX_UDR
  *     \arg QSPI_IE_RX_OVR
  *     \arg QSPI_IE_RX_UDR
  *     \arg QSPI_IE_TX_OVR
  *     \arg QSPI_IE_DONE
  *     \arg QSPI_IE_TX_DONE
  *     \arg QSPI_IE_RX_DONE
  * @return The specified QSPI interrupt Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_it_config(QSPI_TypeDef *QSPIx, uint32_t QSPI_IE)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_CONFIG_IE(QSPI_IE));

    if (QSPIx->IE & QSPI_IE) {
        /* QSPI_IT is set */
        return SET;
    } else {
        /* QSPI_IT is reset */
        return RESET;
    }
}

/**
  * @brief     Enables or disables the QSPI Half-duplex mode.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  */
void qspi_hds_cmd(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_FUNCTIONAL_STATE(Status));

    if (Status) {
        /* Enable Half-duplex mode */
        QSPIx->FMT |= (QSPI_FMT_PROTO_HDS | QSPI_FMT_PROTO_HI);
    } else {
        /* Disable Half-duplex mode */
        QSPIx->FMT &= ~(QSPI_FMT_PROTO_HDS | QSPI_FMT_PROTO_HI);
    }
}

/**
  * @brief     Checks whether the specified QSPI interrupt has occurred or not.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_IP specifies the QSPI interrupt source to check.
  *     \arg QSPI_IP_TX
  *     \arg QSPI_IP_RX
  * @return The specified QSPI interrupt Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_ip_status(QSPI_TypeDef *QSPIx, uint32_t QSPI_IP)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Check the Status of the specified QSPI interrupt */
    if (QSPIx->IP & QSPI_IP) {
        /* QSPI_IP is set */
        return SET;
    } else {
        /* QSPI_IP is reset */
        return RESET;
    }
}

/**
  * @brief      Checks whether the specified QSPI flag is set or not.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_FLAG specifies the QSPI flag to check.
  *    \arg QSPI_STATUS_BUSY
  *    \arg QSPI_STATUS_RX_OVR
  *    \arg QSPI_STATUS_TX_UDR
  *    \arg QSPI_STATUS_TX_FULL
  *    \arg QSPI_STATUS_RX_EMPTY
  *    \arg QSPI_STATUS_RX_UDR
  *    \arg QSPI_STATUS_TX_OVR
  *    \arg QSPI_STATUS_TX_EMPTY
  *    \arg QSPI_STATUS_RX_FULL
  *    \arg QSPI_STATUS_DONE
  *    \arg QSPI_STATUS_TX_DONE
  *    \arg QSPI_STATUS_RX_DONE
  * @return The specified QSPI flag Status,
  *          the value can be SET or RESET.
  */
FlagStatus qspi_get_flag(QSPI_TypeDef *QSPIx, uint32_t QSPI_FLAG)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Check the Status of the specified QSPI flag */
    if ((QSPIx->STATUS & QSPI_FLAG) != RESET) {
        /* QSPI_FLAG is set */
        return SET;
    } else {
        /* QSPI_FLAG is reset */
        return RESET;
    }
}

/**
  * @brief      Clears the specified QSPI flag.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  QSPI_FLAG specifies the QSPI flag to clears.
  *    \arg QSPI_STATUS_RX_OVR
  *    \arg QSPI_STATUS_TX_UDR
  *    \arg QSPI_STATUS_RX_UDR
  *    \arg QSPI_STATUS_TX_OVR
  *    \arg QSPI_STATUS_DONE
  *    \arg QSPI_STATUS_TX_DONE
  *    \arg QSPI_STATUS_RX_DONE
  */
void qspi_clear_flag(QSPI_TypeDef *QSPIx, uint32_t QSPI_FLAG)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Clear the selected QSPI flag */
    QSPIx->STATUS = QSPI_FLAG;
}

/**
  * @brief      Configures QSPI CS mode for the selected QSPI.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  CsMode specifies the chip select signal mode.
  *     \arg AUTO CS is automatically controlled by the hardware.
  *     \arg HOLD CS is controlled by CSID¡¢CSDef¡¢CSMode and QSPI_FCTRL.
  *     \arg OFF CS is controlled by CSID¡¢CSDef and CSMode.
  */
void qspi_cs_mode_config(QSPI_TypeDef *QSPIx, uint32_t CsMode)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_SPI_CSMODE_MODE(CsMode));

    /* Set CSmode */
    QSPIx->CSMODE = CsMode;
}

/**
  * @brief      Configures QSPI CSID value.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  CsID configures the value of CSID.
  */
void qspi_csid_config(QSPI_TypeDef *QSPIx, uint32_t CsID)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_SPI_CSID_NUM(CsID));

    /* Set new CSID bit value */
    QSPIx->CSID = CsID;
}

/**
  * @brief      Configures QSPI delay0
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param Sckcs Specifies how many cycles are still valid at least after the last SCK clock edge, after the end of
  * sending data.
  * @param Cssck Specifies how many cycles are still valid at least after the last SCK clock edge, before the end of
  * sending data.
*/
void qspi_delay0_config(QSPI_TypeDef *QSPIx, uint32_t Sckcs, uint32_t Cssck)
{
    uint32_t tmp = 0;

    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    tmp |= ((Sckcs << 16) & QSPI_DELAY0_SCKCS_MASK);
    tmp |= (Cssck & QSPI_DELAY0_CSSCK_MASK);
    QSPIx->DELAY0 = tmp;
}

/**
  * @brief      Configures QSPI delay1
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Intercs Specifies Minimum CS inactive time.
  * @param  Interxfr Specifies Maximum interframe delay.
  * \note       This only happen if QSPI_SCKMODE is configured to HOLD or OFF modes.
  */
void qspi_delay1_config(QSPI_TypeDef *QSPIx, uint32_t Intercs, uint32_t Interxfr)
{
    uint32_t tmp = 0;

    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    tmp |= (Interxfr << 16);
    tmp |= Intercs;
    QSPIx->DELAY1 = tmp;
}

/**
  * @brief      Transmits a Data through the QSPIx peripheral.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @param  Data Data to be transmitted.
  */
void qspi_send_data(QSPI_TypeDef *QSPIx, uint32_t Data)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    assert_param(IS_QSPI_DATA(Data));

    /* Write in the TXDATA register the data to be sent */
    QSPIx->TXDATA = Data;
}

/**
  * @brief      QSPI receive data function.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return The value of the received data.
  */
uint32_t qspi_receive_data(QSPI_TypeDef *QSPIx)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));

    /* Return the data in the RXDATA register */
    return (uint32_t)(QSPIx->RXDATA);
}

/**
  * @brief      Read Tx FIFO Entry.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return the num of fifo entry.
  */
uint32_t qspi_tx_read_entry(QSPI_TypeDef *QSPIx)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    return QSPIx->FIFO_NUM & BITS(0, 15);
}

/**
  * @brief      Read Rx FIFO Entry.
  * @param  QSPIx where x can be to select the QSPI peripheral number.
  * @return the num of fifo entry.
  */
uint32_t qspi_rx_read_entry(QSPI_TypeDef *QSPIx)
{
    /* Check the parameters */
    assert_param(IS_QSPI_ALL_PERIPH(QSPIx));
    return (QSPIx->FIFO_NUM & BITS(16, 31)) >> 16;
}

/**
  * @brief  Transmit and Receive an amount of data in blocking mode(just support single line mode).
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  pTxData pointer to transmission data buffer
  * @param  pRxData pointer to reception data buffer
  * @return FlagStatus
  */
void qspi_transmit_receive(QSPI_TypeDef *QSPIx, uint8_t *pTxData, uint8_t *pRxData)
{
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_TX_FULL)) {}
    QSPIx->TXDATA = *pTxData;
    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_BUSY)) {}

    while (SET == qspi_get_flag(QSPIx, QSPI_STATUS_RX_EMPTY)) {}
    *pRxData = (uint32_t)(QSPIx->RXDATA);
}

/**
  * @brief  Configure Chip Select
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  csid Chip select data line
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  * @return None
  */
void qspi_cs_enable(QSPI_TypeDef *QSPIx, uint8_t csid, ControlStatus Status)
{
    if (ENABLE == Status) {
        QSPIx->CSID |= csid;
    } else {
        QSPIx->CSID &= (~csid);
    }
}

/**
  * @brief  Configure rx fifo receive data enable
  * @param  QSPIx pointer to a QSPI_HandleTypeDef structure that contains
  *                the configuration information for QSPI module.
  * @param  Status new state of the QSPIx peripheral.
  *            This parameter can be ENABLE or DISABLE.
  * @return None
  */
void qspi_rx_fifo_enable(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    if (ENABLE == Status) {
        QSPIx->CR |= QSPI_CR_RECEIVE_DATA_ENABLE;
    } else {
        QSPIx->CR &= (~QSPI_CR_RECEIVE_DATA_ENABLE);
    }
}

/**
  * @brief QSPI tx dma start enable
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param Status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void qspi_tx_dma_start(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    if (ENABLE == Status) {
        QSPIx->CR |= QSPI_CR_DMA_TX_ENABLE;
    } else {
        QSPIx->CR &= ~(QSPI_CR_DMA_TX_ENABLE);
    }
}

/**
  * @brief QSPI rx dma start enable
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param Status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void qspi_rx_dma_start(QSPI_TypeDef *QSPIx, ControlStatus Status)
{
    if (ENABLE == Status) {
        QSPIx->CR |= QSPI_CR_DMA_RX_ENABLE;
    } else {
        QSPIx->CR &= ~(QSPI_CR_DMA_RX_ENABLE);
    }
}

/**
  * @brief QSPI data width config
  * @param QSPIx where x can be to select the QSPI peripheral.
  * @param DateWidth data width.
  */
void qspi_data_width_config(QSPI_TypeDef *QSPIx, uint32_t DateWidth)
{
    uint32_t tmp_reg;
    tmp_reg = QSPIx->FMT;
    tmp_reg &= (~QSPI_FMT_LEN_MASK);
    tmp_reg |= DateWidth;
    QSPIx->FMT = tmp_reg;
}
