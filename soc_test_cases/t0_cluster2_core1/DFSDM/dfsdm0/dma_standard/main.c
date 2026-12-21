/**
 * @file main.c
 * @brief Run the DFSDM dma_standard test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define DFSDM_SRC_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 502)
#define DFSDM_DES_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 1004)

#define DFSDM_SRC_DATA_ACC_ADDR_BASE1 (0xf88000000 + 65536 - 1506)
#define DFSDM_DES_DATA_ACC_ADDR_BASE1 (0xf88000000 + 65536 - 2008)

#define DFSDM_ARR_SIZE 100
#define DFSDM_S0_BASE_A SAI0_S0_CFG_A_BASE
#define DFSDM_FIFO_DP 4
#define DFSDM_SPI_CS_ON (qspi_cs_mode_config(QSPI6, QSPI_CSMODE_MODE_HOLD))
#define DFSDM_SPI_CS_OFF (qspi_cs_mode_config(QSPI6, QSPI_CSMODE_MODE_OFF))

uint32_t g_dfsdm_dfsdm0_buffer_ref[10] = {0x1bc,  0x2845, 0x6348, 0x6d72, 0x71c8,
                                          0x7422, 0x6ecc, 0x7398, 0x71d4, 0x6d0e};

uint32_t g_dfsdm_pdm_buffer8[800] = {
    0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x55, 0x55, 0xb5, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0x55,
    0x55, 0x55, 0xd5, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00, 0x5a, 0x00, 0x55,
    0x00, 0xaa, 0x00, 0x56, 0x55, 0xb5, 0xaa, 0xaa, 0x55, 0x55, 0xad, 0xaa, 0x5a, 0x55, 0xad, 0xaa, 0x56, 0x55, 0xab,
    0xaa, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00, 0x6a, 0x00, 0xab, 0x00, 0x55, 0xab, 0x6a,
    0x55, 0xab, 0x5a, 0xd5, 0xaa, 0x56, 0xb5, 0xaa, 0x55, 0xad, 0x5a, 0xd5, 0xaa, 0x55, 0xad, 0x56, 0x55, 0xab, 0xaa,
    0x55, 0x00, 0xb5, 0x00, 0x55, 0x00, 0x56, 0x00, 0x6a, 0x00, 0xaa, 0x55, 0xab, 0x56, 0xad, 0x5a, 0xad, 0x5a, 0xb5,
    0x6a, 0xd5, 0xaa, 0xd5, 0xaa, 0x55, 0xab, 0x56, 0xab, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xab, 0x00, 0xad, 0x00,
    0xad, 0x00, 0xad, 0x00, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad,
    0x5a, 0xad, 0x5a, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x5a, 0x00, 0x5a, 0x00, 0x5a, 0x00, 0x5a, 0x00, 0x5a, 0xb5,
    0x5a, 0xb5, 0x6a, 0xb5, 0x6a, 0xd5, 0x6a, 0xd5, 0xaa, 0xd5, 0xaa, 0x55, 0xab, 0x56, 0xab, 0x56, 0x56, 0x55, 0xab,
    0xaa, 0x55, 0x00, 0x5a, 0x00, 0x6a, 0x00, 0xaa, 0x00, 0xab, 0x00, 0xad, 0x5a, 0xb5, 0x6a, 0xd5, 0xaa, 0x56, 0xad,
    0x6a, 0xd5, 0xaa, 0x55, 0xad, 0x6a, 0xd5, 0xaa, 0x56, 0xb5, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0x6a,
    0x00, 0xab, 0x00, 0x55, 0x00, 0x6a, 0x55, 0xab, 0x6a, 0x55, 0xad, 0xaa, 0x56, 0xd5, 0xaa, 0x6a, 0x55, 0xad, 0xaa,
    0x5a, 0x55, 0xad, 0xaa, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00, 0xb5, 0x00, 0xaa,
    0x56, 0x55, 0x55, 0xab, 0xaa, 0xaa, 0x5a, 0x55, 0x55, 0x55, 0xb5, 0xaa, 0xaa, 0xaa, 0xaa, 0x5a, 0x55, 0x56, 0x55,
    0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0xab, 0x00, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
    0xaa, 0x54, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x95, 0xaa, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00,
    0x4a, 0x00, 0x55, 0x00, 0xa5, 0x00, 0xaa, 0x2a, 0x55, 0x55, 0x95, 0xaa, 0xaa, 0x4a, 0x55, 0x55, 0xaa, 0xaa, 0x52,
    0x55, 0xa5, 0xaa, 0x4a, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00,
    0x4a, 0x55, 0xa9, 0x2a, 0x55, 0xa5, 0x2a, 0x55, 0xa5, 0x2a, 0x55, 0xa9, 0x2a, 0x55, 0xa9, 0x52, 0x95, 0xaa, 0x56,
    0x55, 0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x55, 0x55, 0xb5, 0xaa, 0xaa,
    0xaa, 0xaa, 0xaa, 0x55, 0x55, 0x55, 0xd5, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa,
    0x00, 0x5a, 0x00, 0x55, 0x00, 0xaa, 0x00, 0x56, 0x55, 0xb5, 0xaa, 0xaa, 0x55, 0x55, 0xad, 0xaa, 0x5a, 0x55, 0xad,
    0xaa, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00, 0x6a, 0x00, 0xab,
    0x00, 0x55, 0xab, 0x6a, 0x55, 0xab, 0x5a, 0xd5, 0xaa, 0x56, 0xb5, 0xaa, 0x55, 0xad, 0x5a, 0xd5, 0xaa, 0x55, 0xad,
    0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xb5, 0x00, 0x55, 0x00, 0x56, 0x00, 0x6a, 0x00, 0xaa, 0x55, 0xab, 0x56, 0xad,
    0x5a, 0xad, 0x5a, 0xb5, 0x6a, 0xd5, 0xaa, 0xd5, 0xaa, 0x55, 0xab, 0x56, 0xab, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00,
    0xab, 0x00, 0xad, 0x00, 0xad, 0x00, 0xad, 0x00, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad,
    0x5a, 0xad, 0x5a, 0xad, 0x5a, 0xad, 0x5a, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x5a, 0x00, 0x5a, 0x00, 0x5a, 0x00,
    0x5a, 0x00, 0x5a, 0xb5, 0x5a, 0xb5, 0x6a, 0xb5, 0x6a, 0xd5, 0x6a, 0xd5, 0xaa, 0xd5, 0xaa, 0x55, 0xab, 0x56, 0xab,
    0x56, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x5a, 0x00, 0x6a, 0x00, 0xaa, 0x00, 0xab, 0x00, 0xad, 0x5a, 0xb5, 0x6a,
    0xd5, 0xaa, 0x56, 0xad, 0x6a, 0xd5, 0xaa, 0x55, 0xad, 0x6a, 0xd5, 0xaa, 0x56, 0xb5, 0x56, 0x55, 0xab, 0xaa, 0x55,
    0x00, 0x55, 0x00, 0x6a, 0x00, 0xab, 0x00, 0x55, 0x00, 0x6a, 0x55, 0xab, 0x6a, 0x55, 0xad, 0xaa, 0x56, 0xd5, 0xaa,
    0x6a, 0x55, 0xad, 0xaa, 0x5a, 0x55, 0xad, 0xaa, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0xaa, 0x00, 0x55,
    0x00, 0xb5, 0x00, 0xaa, 0x56, 0x55, 0x55, 0xab, 0xaa, 0xaa, 0x5a, 0x55, 0x55, 0x55, 0xb5, 0xaa, 0xaa, 0xaa, 0xaa,
    0x5a, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0x55, 0x00, 0xab, 0x00, 0xaa, 0xaa, 0xaa,
    0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0x54, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x95, 0xaa, 0x56, 0x55, 0xab, 0xaa,
    0x55, 0x00, 0xaa, 0x00, 0x4a, 0x00, 0x55, 0x00, 0xa5, 0x00, 0xaa, 0x2a, 0x55, 0x55, 0x95, 0xaa, 0xaa, 0x4a, 0x55,
    0x55, 0xaa, 0xaa, 0x52, 0x55, 0xa5, 0xaa, 0x4a, 0x55, 0x56, 0x55, 0xab, 0xaa, 0x55, 0x00, 0xaa, 0x00, 0x55, 0x00,
    0xaa, 0x00, 0x55, 0x00, 0x4a, 0x55, 0xa9, 0x2a, 0x55, 0xa5, 0x2a, 0x55, 0xa5, 0x2a, 0x55, 0xa9, 0x2a, 0x55, 0xa9,
    0x52, 0x95, 0xaa, 0x56, 0x55, 0xab, 0xaa, 0x55
};

uint32_t g_dfsdm_state1 = 0;

#define DFSDM_SATURATE(N, L, H) (((N) < (L)) ? (L) : (((N) > (H)) ? (H) : (N)))

uint32_t g_dfsdm_dma_left_rec_half_buff_cplt = 0;
uint32_t g_dfsdm_dma_left_rec_buff_cplt = 0;
uint32_t g_dfsdm_dma_right_rec_half_buff_cplt = 0;
uint32_t g_dfsdm_dma_right_rec_buff_cplt = 0;
uint32_t g_dfsdm_playback_started = 0;

uint32_t g_dfsdm_play_buff[1024];

/**
 * @brief Handle the ACC UDMA0 interrupt.
 */
void ACC_UDMA0_IRQHandler(void)
{
    /*------------------------------LEFT----------------------------------*/
    if (udma_pa2m_get_it_status(DFSDM0_DFSDM_DMA0_DMA_IRQ, PA2M_HTRANS_IRQ_STAT) == SET) {
        if (g_dfsdm_state1 == 0) {
            g_dfsdm_state1 = 1;
        }

        g_dfsdm_dma_left_rec_half_buff_cplt = 1;

        udma_pa2m_clear_it_status(DFSDM0_DFSDM_DMA0_DMA_IRQ, PA2M_HTRANS_IRQ_CLEAR_STAT);
    }

    if (udma_pa2m_get_it_status(DFSDM0_DFSDM_DMA0_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET) {
        if (g_dfsdm_state1 == 0) {
            g_dfsdm_state1 = 1;
        }

        g_dfsdm_dma_left_rec_buff_cplt = 1;

        udma_pa2m_clear_it_status(DFSDM0_DFSDM_DMA0_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
    }

    // /*------------------------------RIGTH----------------------------------*/
    //     if (UDMA_PA2M_GetITStatus(DFSDM0_DFSDM_DMA1_DMA_IRQ, PA2M_HTRANS_IRQ_STAT) == SET) {
    //         if(state1==0){
    //             state1 =1;
    //         }

    //         DmaRightRecHalfBuffCplt = 1;

    //         UDMA_PA2M_ClearITStatus(DFSDM0_DFSDM_DMA1_DMA_IRQ, PA2M_HTRANS_IRQ_CLEAR_STAT);
    //     }
    //     if (UDMA_PA2M_GetITStatus(DFSDM0_DFSDM_DMA1_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET) {
    //         if(state1==0){
    //             state1 =1;
    //         }

    //         DmaRightRecBuffCplt = 1;

    //         UDMA_PA2M_ClearITStatus(DFSDM0_DFSDM_DMA1_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
    //     }
}


/**
 * @brief Compare two byte buffers.
 *
 * @param src Source byte buffer.
 * @param dst Destination byte buffer to compare.
 * @param length Number of bytes to compare.
 *
 * @return SUCCESS if all compared bytes match; ERROR otherwise.
 */
ErrStatus dfsdm_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}





/**
 * @brief Run the DFSDM dma_standard test.
 */
void main(void)
{
#ifdef MISC_HAS_DFSDM0_HAS_CLK
    dfsdm0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_DFSDM0_INTF_CLK_DIV
    dfsdm0_intf_clk_div(3);
#endif

#ifdef MISC_HAS_DFSDM0_RST
    dfsdm0_set_rst(DISABLE);
    dfsdm0_set_rst(ENABLE);
#endif

    DisableDCache();

    uint32_t *left_rec_buffer = (uint32_t *)(DFSDM_DES_DATA_ACC_ADDR_BASE);
    memset((uint32_t *)left_rec_buffer, 0, DFSDM_ARR_SIZE);

    uint32_t *right_rec_buffer = (uint32_t *)(DFSDM_DES_DATA_ACC_ADDR_BASE1);
    memset((uint32_t *)right_rec_buffer, 0, DFSDM_ARR_SIZE);

    uint32_t reg_value = 0;
    uint32_t reg;

    /*interrupt enable*/
    __enable_irq();


    // /**************LEFT************************/
    UDMA_PAM2MTypeDef dma_config1 = {0};
    dma_config1.UDMA_TransEn = PA2M_TRANS_ENABLE;
    dma_config1.UDMA_BufferSize = 4 * 10;
    dma_config1.UDMA_DstInc = PA2M_MDNA_ENABLE;
    dma_config1.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    dma_config1.UDMA_Width = PA2M_MDWIDTH_32BIT;
    dma_config1.UDMA_Mode = PA2M_MODE_NORMAL;
    dma_config1.UDMA_PER_SEL = UDMA_SEL_DFSDM0_DFSDM_DMA0;
    dma_config1.UDMA_DstBaseAddr = CAL_ADDR_LO((left_rec_buffer));
    dma_config1.UDMA_SrcBaseAddr = CAL_ADDR_LO(DFSDM0_BASE + 0x11c);

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    dma_config1.UDMA_DstBaseAddr_H = CAL_ADDR_HI(left_rec_buffer);
    dma_config1.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(DFSDM0_BASE + 0x11c);
#endif

    udma_pam2m_init(DFSDM0_DFSDM_DMA0_DMA_CH, &dma_config1);

    /**************RIGHT************************/
    //     UDMA_PAM2MTypeDef UDMA_PAM2MStruct2={0};
    //     UDMA_PAM2MStruct2.UDMA_TransEn = PA2M_TRANS_ENABLE;
    //     UDMA_PAM2MStruct2.UDMA_BufferSize = 4*10;
    //     UDMA_PAM2MStruct2.UDMA_DstInc = PA2M_MDNA_ENABLE;
    //     UDMA_PAM2MStruct2.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    //     UDMA_PAM2MStruct2.UDMA_Width = PA2M_MDWIDTH_32BIT;
    //     UDMA_PAM2MStruct2.UDMA_Mode = PA2M_MODE_NORMAL;
    //     UDMA_PAM2MStruct2.UDMA_PER_SEL = UDMA_SEL_DFSDM0_DFSDM_DMA1;
    //     UDMA_PAM2MStruct2.UDMA_DstBaseAddr = CAL_ADDR_LO((RightRecBuff));
    //     UDMA_PAM2MStruct2.UDMA_SrcBaseAddr = CAL_ADDR_LO(DFSDM0_BASE + 0x19c);
    // #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    //     UDMA_PAM2MStruct2.UDMA_DstBaseAddr_H = CAL_ADDR_HI(RightRecBuff);
    //     UDMA_PAM2MStruct2.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(DFSDM0_BASE + 0x19c);
    // #endif

    //     udma_pam2m_init(DFSDM0_DFSDM_DMA1_DMA_CH, &UDMA_PAM2MStruct2);

    /* DMA interrupt request */
    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, ACC_UDMA0_IRQHandler);
    udma_pa2m_it_config(DFSDM0_DFSDM_DMA0_DMA_IRQ, PA2M_HTRANS_IRQ_STAT | PA2M_FTRANS_IRQ_STAT, ENABLE);
    // udma_pa2m_it_config(DFSDM0_DFSDM_DMA1_DMA_IRQ, PA2M_HTRANS_IRQ_STAT|PA2M_FTRANS_IRQ_STAT, ENABLE);

    /*LEFT*/
    DFSDM_Filter_HandleTypeDef hdfsdm0_filter0_left = {0};
    hdfsdm0_filter0_left.Instance = DFSDM0_Filter0;
    hdfsdm0_filter0_left.Init.RegularParam.Trigger = DFSDM_FILTER_SW_TRIGGER;
    hdfsdm0_filter0_left.Init.RegularParam.FastMode = ENABLE;
    hdfsdm0_filter0_left.Init.RegularParam.DmaMode = ENABLE;
    hdfsdm0_filter0_left.Init.FilterParam.SincOrder = DFSDM_FLT0FCR_FORD(4);
    hdfsdm0_filter0_left.Init.FilterParam.Oversampling = 32;
    hdfsdm0_filter0_left.Init.FilterParam.IntOversampling = 1;
    dfsdm_filter_init(&hdfsdm0_filter0_left);

    // /*RIGHT*/
    // DFSDM_Filter_HandleTypeDef hdfsdm0_filter0_right={0};
    // hdfsdm0_filter0_right.Instance = DFSDM0_Filter1;
    // hdfsdm0_filter0_right.Init.RegularParam.Trigger = DFSDM_FILTER_SYNC_TRIGGER;
    // hdfsdm0_filter0_right.Init.RegularParam.FastMode = ENABLE;
    // hdfsdm0_filter0_right.Init.RegularParam.DmaMode = ENABLE;
    // hdfsdm0_filter0_right.Init.FilterParam.SincOrder = DFSDM_FLT0FCR_FORD(4);
    // hdfsdm0_filter0_right.Init.FilterParam.Oversampling = 64;
    // hdfsdm0_filter0_right.Init.FilterParam.IntOversampling = 1;
    // HAL_DFSDM_FilterInit(&hdfsdm0_filter0_right) ;

    /*LEFT*/
    DFSDM_Channel_HandleTypeDef hdfsdm0_channel1_left = {0};
    hdfsdm0_channel1_left.Instance = DFSDM0_Channel1;
    hdfsdm0_channel1_left.Init.OutputClock.Activation = ENABLE;
    hdfsdm0_channel1_left.Init.OutputClock.Selection = DFSDM_CH0CFGR1_CKOUTSRC_ENABLED;
    hdfsdm0_channel1_left.Init.OutputClock.Divider = 8;
    hdfsdm0_channel1_left.Init.Input.Multiplexer = DFSDM_CH0CFGR1_DATMPX_CPU_DMA;
    hdfsdm0_channel1_left.Init.Input.DataPacking = DFSDM_CH0CFGR1_DATPACK_STANDARD;
    hdfsdm0_channel1_left.Init.Input.Pins = DFSDM_CH0CFGR1_CHINSEL_DISABLED;
    hdfsdm0_channel1_left.Init.SerialInterface.Type = DFSDM_CH0CFGR1_SITP_RISING;
    hdfsdm0_channel1_left.Init.SerialInterface.SpiClock = DFSDM_CH0CFGR1_SPICKSEL_EXTERNAL;
    hdfsdm0_channel1_left.Init.Awd.FilterOrder = DFSDM_CH0AWSCDR_AWFORD(0);
    hdfsdm0_channel1_left.Init.Awd.Oversampling = 1;
    hdfsdm0_channel1_left.Init.Offset = 0x0;
    hdfsdm0_channel1_left.Init.RightBitShift = 12;
    dfsdm_channel_init(&hdfsdm0_channel1_left);
    // /*RIGHT*/
    // DFSDM_Channel_HandleTypeDef hdfsdm0_channel0_right={0};
    // hdfsdm0_channel0_right.Instance = DFSDM0_Channel0;
    // hdfsdm0_channel0_right.Init.OutputClock.Activation = ENABLE;
    // hdfsdm0_channel0_right.Init.OutputClock.Selection = DFSDM_CH0CFGR1_CKOUTSRC_ENABLED;
    // hdfsdm0_channel0_right.Init.OutputClock.Divider = 8;
    // hdfsdm0_channel0_right.Init.Input.Multiplexer = DFSDM_CH0CFGR1_DATMPX_CPU_DMA;
    // hdfsdm0_channel0_right.Init.Input.DataPacking = DFSDM_CH0CFGR1_DATPACK_STANDARD;
    // hdfsdm0_channel0_right.Init.Input.Pins = DFSDM_CH0CFGR1_CHINSEL_ENABLED;
    // hdfsdm0_channel0_right.Init.SerialInterface.Type = DFSDM_CH0CFGR1_SITP_FALLING;
    // hdfsdm0_channel0_right.Init.SerialInterface.SpiClock = DFSDM_CH0CFGR1_SPICKSEL_EXTERNAL;
    // hdfsdm0_channel0_right.Init.Awd.FilterOrder = DFSDM_CH0AWSCDR_AWFORD(0);
    // hdfsdm0_channel0_right.Init.Awd.Oversampling = 1;
    // hdfsdm0_channel0_right.Init.Offset = 0x0;
    // hdfsdm0_channel0_right.Init.RightBitShift = 8;
    // HAL_DFSDM_ChannelInit(&hdfsdm0_channel0_right) ;

    // HAL_DFSDM_FilterConfigRegChannel(&hdfsdm0_filter0_right, DFSDM_CHANNEL_0, DFSDM_CONTINUOUS_CONV_ON) ;
    // DFSDM_RegConvStart(&hdfsdm0_filter0_right);
    dfsdm_filter_config_reg_channel(&hdfsdm0_filter0_left, DFSDM_CHANNEL_1, DFSDM_CONTINUOUS_CONV_ON);
    dfsdm_reg_conv_start(&hdfsdm0_filter0_left);

    //     UDMA_PAM2MTypeDef UDMA_PAM2MStruct2={0};
    //     UDMA_PAM2MStruct2.UDMA_TransEn = PA2M_TRANS_ENABLE;
    //     UDMA_PAM2MStruct2.UDMA_BufferSize = 4*400;
    //     UDMA_PAM2MStruct2.UDMA_DstInc = PA2M_MDNA_DISABLE;
    //     UDMA_PAM2MStruct2.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    //     UDMA_PAM2MStruct2.UDMA_Width = PA2M_MDWIDTH_32BIT;
    //     UDMA_PAM2MStruct2.UDMA_Mode = PA2M_MODE_NORMAL;
    //     UDMA_PAM2MStruct2.UDMA_PER_SEL = UDMA_SEL_DFSDM0_DFSDM_DMA0;
    //     UDMA_PAM2MStruct2.UDMA_DstBaseAddr = CAL_ADDR_LO(DFSDM0_BASE + 0x30);
    //     UDMA_PAM2MStruct2.UDMA_SrcBaseAddr = CAL_ADDR_LO((pdmBuffer8));

    // #if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    //     UDMA_PAM2MStruct2.UDMA_DstBaseAddr_H =  CAL_ADDR_HI(DFSDM0_BASE + 0x30);
    //     UDMA_PAM2MStruct2.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((pdmBuffer8));
    // #endif

    //     udma_pam2m_init(DFSDM0_DFSDM_DMA0_DMA_CH, &UDMA_PAM2MStruct2);

    UDMA_InitTypeDef dma_config;
    udma_m2m_struct_init(&dma_config);
    dma_config.UDMA_DstBaseAddr = CAL_ADDR_LO(DFSDM0_BASE + 0x30);
    dma_config.UDMA_SrcBaseAddr = CAL_ADDR_LO((g_dfsdm_pdm_buffer8));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    dma_config.UDMA_DstBaseAddr_h = CAL_ADDR_HI(DFSDM0_BASE + 0x30);
    dma_config.UDMA_SrcBaseAddr_h = CAL_ADDR_HI((g_dfsdm_pdm_buffer8));
#endif

    dma_config.UDMA_BufferSize = 4 * 800;
    dma_config.UDMA_DstInc = UDMA_MDNA_DISABLE;
    dma_config.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    dma_config.UDMA_SrcWidth = UDMA_MSWIDTH_32BIT;
    dma_config.UDMA_DstWidth = UDMA_MDWIDTH_32BIT;
    dma_config.UDMA_Mode = UDMA_MODE_NORMAL;
    dma_config.UDMA_Priority = UDMA_PRIORITY_LOW;

    udma_m2m_init(ACC_UDMA0_M2M_CH0, &dma_config);
    // udma_m2m_it_config(ACC_UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
    udma_m2m_cmd(ACC_UDMA0_M2M_CH0, ENABLE);

    // for(uint16_t i=0;i<800;i++){
    //     HAL_DFSDM_Channel_DATAINR(&hdfsdm0_channel1_left,pdmBuffer8[i]);
    // }

    while (1) {
        if ((g_dfsdm_dma_left_rec_buff_cplt == 1)) {
            /* Store values on Play buff */
            for (uint32_t i = 0; i < 50; i++) {
                g_dfsdm_play_buff[i] = left_rec_buffer[i] >> 8;
            }
            for (uint16_t i = 0; i < 11; i++) {
                if (g_dfsdm_dfsdm0_buffer_ref[i] != g_dfsdm_play_buff[i]) {
                    simulation_fail();
                }
                // printf(" PlayBuff[%d]: %x\n", i, PlayBuff[i]);
            }
            simulation_pass();

            g_dfsdm_dma_left_rec_buff_cplt = 0;
            while (1) {
            }
        }
    }
}
