/**
 * @file main.c
 * @brief SAI sai0a master tx dma sai0b slave rx dma pcm test.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define SAI0_S2_BASE_A SAI0_S2_CFG_A_BASE
#define SAI0_S1_BASE_B SAI0_S1_CFG_B_BASE

#define SAI_ARR_SIZE 32
#define SAI_FIFO_RDAT 0x14

#define SAI_SRC_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 0x200)
#define DES_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 0x100)

uint8_t g_sai0_s0_a_send_buffer[SAI_ARR_SIZE] = {0x12, 0x34, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21, 0x12, 0x34, 0x56,
                                                 0x78, 0x87, 0x65, 0x43, 0x21, 0x12, 0x34, 0x56, 0x78, 0x87, 0x65,
                                                 0x43, 0x21, 0x12, 0x34, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21};
uint8_t g_sai0_s0_b_receive_buffer[SAI_ARR_SIZE] = {0};

uint8_t g_sai_state0 = 1;
uint8_t g_sai_mute = 1;

/**
 * @brief Handle the ACC UDMA0 interrupt for the test.
 */
void acc_udma0_irq_handler(void)
{
    if (udma_pa2m_get_it_status(SAI0_SAI_1_B_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET) {
        g_sai_state0 = 0;
        udma_pa2m_clear_it_status(SAI0_SAI_1_B_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_CLEAR_STAT);
    }
}


/**
 * @brief Configure pin multiplexing for the test peripherals.
 */
void iomux_config(void)
{
    /*********SAI_A_tx_master******************/
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI2_A_FS_IOF_OVAL, 89, SAI0_SAI2_A_FS_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI2_A_SCK_IOF_OVAL, 90, SAI0_SAI2_A_SCK_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI2_A_MCLK_IOF_OVAL, 91, SAI0_SAI2_A_MCLK_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI2_A_SD0_IOF_OVAL, 92, SAI0_SAI2_A_SD0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 89, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 90, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 91, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 92, 0, 0, 0);


    /*********SAI_B_rx_slave******************/
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI1_B_FS_IOF_IVAL, 64, SAI0_SAI1_B_FS_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI1_B_SCK_IOF_IVAL, 65, SAI0_SAI1_B_SCK_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI1_B_MCLK_IOF_IVAL, 66, SAI0_SAI2_A_MCLK_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI1_B_SD0_IOF_IVAL, 67, SAI0_SAI1_B_SD0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 64, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 65, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 66, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 67, 0, 0, 0);
}


/**
 * @brief Run the sai0a master tx dma sai0b slave rx dma pcm test.
 */
void main(void)
{
#ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA1_HAS_CLK
    acc_udma1_clk_en(ENABLE);
    acc_udma1_set_rst(DISABLE);
    acc_udma1_set_rst(ENABLE);
#endif
#ifdef MISC_HAS_SAI0_RST
    sai0_set_rst(DISABLE);
    sai0_set_rst(ENABLE);
#endif

#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    iomux_config();

    /*interrupt enable*/
    __enable_irq();
    uint8_t arrvalue = 0;
    uint8_t *dst_base_addr = (uint8_t *)(DES_DATA_ACC_ADDR_BASE);
    uint8_t *src_base_addr = (uint8_t *)(SAI_SRC_DATA_ACC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, SAI_ARR_SIZE);
    memcpy((uint8_t *)src_base_addr, (uint8_t *)g_sai0_s0_a_send_buffer, SAI_ARR_SIZE);

    UDMA_PAM2MTypeDef udma_pam2m_struct = {0};
    udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct.UDMA_BufferSize = SAI_ARR_SIZE;
    udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
    udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
    udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_2_A_TX_DMA;
    udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(SAI0_S2_BASE_A + SAI_FIFO_RDAT);
    udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((src_base_addr));

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI((SAI0_S2_BASE_A + SAI_FIFO_RDAT));
    udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((src_base_addr));
#endif

    udma_pam2m_init(SAI0_SAI_2_A_TX_DMA_DMA_CH, &udma_pam2m_struct);

    UDMA_PAM2MTypeDef udma_pam2m_struct2 = {0};
    udma_pam2m_struct2.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct2.UDMA_BufferSize = SAI_ARR_SIZE;
    udma_pam2m_struct2.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct2.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct2.UDMA_Width = PA2M_MDWIDTH_8BIT;
    udma_pam2m_struct2.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct2.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_1_B_RX_DMA;
    udma_pam2m_struct2.UDMA_DstBaseAddr = CAL_ADDR_LO((dst_base_addr));
    udma_pam2m_struct2.UDMA_SrcBaseAddr = CAL_ADDR_LO(SAI0_S1_BASE_B + SAI_FIFO_RDAT);

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct2.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((SAI0_S1_BASE_B + SAI_FIFO_RDAT));
    udma_pam2m_struct2.UDMA_DstBaseAddr_H = CAL_ADDR_HI((dst_base_addr));
#endif

    udma_pam2m_init(SAI0_SAI_1_B_RX_DMA_DMA_CH, &udma_pam2m_struct2);

    /* DMA interrupt request*/
    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, acc_udma0_irq_handler);
    udma_pa2m_it_config(SAI0_SAI_1_B_RX_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, ENABLE);

    sai_init_t sai_cfg = {0};
    sai_frame_init_t sai_frame_cfg = {0};
    sai_slot_init_t sai_slot_cfg = {0};

    sai_cfg.synchro = SAI_AUDIOCTRL_SYNCEN_ASYNCH;
    sai_cfg.clock_polarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_cfg.port_num = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;
    sai_cfg.protocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL;
    sai_cfg.mono_stereo_mode = SAI_AUDIOCTRL_MONO_DISABLE;
    sai_cfg.first_bit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_cfg.clock_strobing_edge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_cfg.tri_state = SAI_GEN_CFG0_TRIS_DISABLE;
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_MASTER_TX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_ENABLE;

    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(15);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(0);
    sai_frame_cfg.fs_definition = SAI_GEN_CFG0_FSDEF_DISABLE;
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_ENABLE;
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;

    sai_slot_cfg.first_bit_offset = SAI_GEN_CFG1_FBOFF(0);
    sai_slot_cfg.slot_size = SAI_GEN_CFG1_SLOTSZ_DATASIZE;
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active = SAI_GEN_CFG1_SLOTEN_ACTIVE_0 | SAI_GEN_CFG1_SLOTEN_ACTIVE_1;
    sai_slot_cfg.data_size = SAI_GEN_CFG1_DS_8;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH_SIZE_8;
    sai_slot_cfg.dma_state = SAI_FIFOCTRL_DMAEN_ENABLE;

    /* SAI1 A reg init */
    sai_init(SAI0_S2_CFG_A, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg);
    /* SAI2 A reg init */
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_SLAVE_RX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    sai_init(SAI0_S1_CFG_B, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg);

    /* SAI0 S0 B start */
    sai_config(SAI0_S1_CFG_B, ENABLE);
    /* SAI0 S0 A start */
    sai_config(SAI0_S2_CFG_A, ENABLE);

    while (g_sai_state0) {
    }
    memcpy((uint8_t *)g_sai0_s0_b_receive_buffer, (uint8_t *)dst_base_addr, SAI_ARR_SIZE);
    /*compare the result*/
    for (uint32_t i = 0; i < SAI_ARR_SIZE; i++) {
        if (g_sai0_s0_b_receive_buffer[i] == 0x12) {
            arrvalue = i;
            break;
        }
    }
    for (uint32_t i = 0; i < SAI_ARR_SIZE - arrvalue; i++) {
        if (g_sai0_s0_a_send_buffer[i] != g_sai0_s0_b_receive_buffer[i + arrvalue]) {
            printf("SAI0_S0_B_Receive_buffer[%d]: 0x%x\r\n", i, g_sai0_s0_b_receive_buffer[i]);
            g_sai_state0 = 1;
        }
    }

    if (g_sai_state0) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {
    }
}
