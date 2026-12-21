/**
 * @file main.c
 * @brief SAI sai0a master tx int sai0b slave rx int test.
 */


#include <stdio.h>
#include "t0_sdk_hal.h"

#define SAI0_S2_BASE_A SAI0_S2_CFG_A_BASE
#define SAI0_S1_BASE_B SAI0_S1_CFG_B_BASE

#define SAI_ARR_SIZE 16
#define SAI_FIFO_RDAT 0x14
uint8_t g_sai0_s0_a_send_buffer[SAI_ARR_SIZE] = {0x12, 0x34, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21,
                                                 0x12, 0x34, 0x56, 0x78, 0x87, 0x65, 0x43, 0x21};
uint8_t g_sai0_s0_b_receive_buffer[SAI_ARR_SIZE] = {0};

uint16_t g_sai0_s0_a_send_n = 0, g_sai0_s0_b_receive_n = 0;

uint8_t g_sai_state0 = 1;

/**
 * @brief Handle the SAI0 SAI2 A INTR interrupt for the test.
 */
void sai_a_intr_irq_handler(void)
{
    /*send over,disable the INT*/
    if (SAI_ARR_SIZE <= g_sai0_s0_a_send_n) {
        sai_it_config(SAI0_S2_CFG_A, SAI_INTR_ENB_OVRUDRIE_ENABLE, DISABLE);
        sai_it_config(SAI0_S2_CFG_A, SAI_INTR_ENB_FREQIE_ENABLE, DISABLE);
    }
    /*FREQ INT state set,send the data*/
    if (sai_get_it_status(SAI0_S2_CFG_A, SAI_MSK_FREQINTMSK) == SET) {

        sai_clear_it_status(SAI0_S2_CFG_A, SAI_MSK_FREQINTMSK);
    }
}


/**
 * @brief Handle the SAI0 SAI1 B INTR interrupt for the test.
 */
void sai_b_intr_irq_handler(void)
{
    /*receive over,disable the INT and SAI1 A*/
    if (SAI_ARR_SIZE == g_sai0_s0_b_receive_n) {
        sai_it_config(SAI0_S1_CFG_B, SAI_INTR_ENB_OVRUDRIE_ENABLE, DISABLE);
        sai_it_config(SAI0_S1_CFG_B, SAI_INTR_ENB_FREQIE_ENABLE, DISABLE);
    }
    /*FREQ INT state set,receive the data*/
    if (sai_get_it_status(SAI0_S1_CFG_B, SAI_MSK_FREQINTMSK) == SET) {

        g_sai0_s0_b_receive_buffer[g_sai0_s0_b_receive_n++] = REG32(SAI0_S1_BASE_B + SAI_FIFO_RDAT);
        sai_clear_it_status(SAI0_S1_CFG_B, SAI_MSK_FREQINTMSK);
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
 * @brief Run the sai0a master tx int sai0b slave rx int test.
 */
void main(void)
{
    uint8_t arrvalue = 0;
    uint32_t reg_value = 0;
    uint32_t reg;

#ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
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

    /*SAI1 A interrupt request*/
    ECLIC_Register_IRQ(SAI0_SAI2_A_INTR_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 3, 3,
                       sai_a_intr_irq_handler);
    /*SAI2 A interrupt request*/
    ECLIC_Register_IRQ(SAI0_SAI1_B_INTR_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1,
                       sai_b_intr_irq_handler);

    sai_init_t sai_cfg = {0};
    sai_frame_init_t sai_frame_cfg = {0};
    sai_slot_init_t sai_slot_cfg = {0};
    sai_clock_init_t sai_clock_cfg = {0};
    sai_cfg.synchro = SAI_AUDIOCTRL_SYNCEN_ASYNCH;
    sai_cfg.clock_polarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_cfg.port_num = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;
    sai_cfg.protocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL;
    sai_cfg.mono_stereo_mode = SAI_AUDIOCTRL_MONO_DISABLE;
    sai_cfg.first_bit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_cfg.clock_strobing_edge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_cfg.tri_state = SAI_GEN_CFG0_TRIS_DISABLE;
    sai_cfg.pdm_data = SAI_AUDIOCTRL_REST_OF_FRL(0);

    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(15);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(7);
    sai_frame_cfg.fs_definition = SAI_GEN_CFG0_FSDEF_ENABLE;
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE;
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;

    sai_slot_cfg.first_bit_offset = SAI_GEN_CFG1_FBOFF(0);
    sai_slot_cfg.slot_size = SAI_GEN_CFG1_SLOTSZ_DATASIZE;
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active = SAI_GEN_CFG1_SLOTEN_ACTIVE_0 | SAI_GEN_CFG1_SLOTEN_ACTIVE_1;
    sai_slot_cfg.data_size = SAI_GEN_CFG1_DS_8;
    sai_slot_cfg.frl_gt = (SAI_GEN_CFG1_FRL_GT_VAL(0));
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_MASTER_TX;

    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_ENABLE;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH_SIZE_8;
    sai_clock_cfg.no_divider = SAI_CKCFG_NOMCK_DISABLE; // MCLK enable
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);        // MCLK divider
    sai_clock_init(SAI0_S2_CFG_A, &sai_clock_cfg);
    /*SAI1 A reg init*/
    sai_init(SAI0_S2_CFG_A, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg);
    /*SAI2 A reg init*/
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_SLAVE_RX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH(0);
    sai_clock_cfg.no_divider = SAI_CKCFG_NOMCK_DISABLE; // MCLK enable
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);        // MCLK divider
    sai_clock_init(SAI0_S2_CFG_A, &sai_clock_cfg);
    sai_init(SAI0_S1_CFG_B, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg);

    /* SAI1 A INT enable */
    sai_it_config(SAI0_S2_CFG_A, SAI_INTR_ENB_OVRUDRIE_ENABLE | SAI_INTR_ENB_FREQIE_ENABLE, ENABLE);
    /* SAI2 A INT enable */
    sai_it_config(SAI0_S1_CFG_B, SAI_INTR_ENB_OVRUDRIE_ENABLE | SAI_INTR_ENB_FREQIE_ENABLE, ENABLE);
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    REG32(SAI0_S2_BASE_A + SAI_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
    /* SAI2 A start */
    sai_config(SAI0_S1_CFG_B, ENABLE);
    /* SAI1 A start */
    sai_config(SAI0_S2_CFG_A, ENABLE);
    /*SAI2 A send ARR_SIZE number data*/
    while (g_sai0_s0_b_receive_n < SAI_ARR_SIZE) {
    }
    /*SAI1 A receive ARR_SIZE number data*/
    while (g_sai0_s0_a_send_n < SAI_ARR_SIZE) {
    }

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
            g_sai_state0 = 0;
        }
    }

    if (g_sai_state0) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    }
}
