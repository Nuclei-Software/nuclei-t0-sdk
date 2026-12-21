/**
 * @file main.c
 * @brief SAI dma i2s test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_libopt.h"
#include "t0_sdk_hal.h"
#include "codec_ak4619.h"

#define SAI_ARR_SIZE 4096

#define SAI_S0_BASE_B SAI0_S0_CFG_B_BASE
#define SAI_S0_BASE_A SAI0_S0_CFG_A_BASE

#define SAI_FIFO_RDAT 0x14

#define SAI_SRC_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 2535)

// uint8_t *src_base_addr = (uint8_t *)(SRC_DATA_ACC_ADDR_BASE);


uint32_t g_sai0_s0_b_receive_n = 0;
uint8_t g_sai_state0 = 1;


uint32_t g_sai_src_base_addr[SAI_ARR_SIZE];


/**
 * @brief Handle the ACC UDMA0 interrupt for the test.
 */
void acc_udma0_irq_handler(void)
{

    if (udma_pa2m_get_it_status(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_STAT) == SET) {
        g_sai_state0 = 0;

        UDMA_PAM2MTypeDef udma_pam2m_struct = {0};
        udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
        udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(SAI_S0_BASE_B + SAI_FIFO_RDAT);

        udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((g_sai_src_base_addr));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI((SAI_S0_BASE_B + SAI_FIFO_RDAT));
        udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((g_sai_src_base_addr));
#endif

        udma_pam2m_struct.UDMA_BufferSize = SAI_ARR_SIZE * 4;
        udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
        udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_32BIT;
        udma_pam2m_struct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
        udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_0_B_TX_DMA;


        udma_pam2m_init(SAI0_SAI_0_B_TX_DMA_DMA_CH, &udma_pam2m_struct);

        udma_pa2m_clear_it_status(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_CLEAR_STAT);
        udma_pa2m_it_config(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_EN, DISABLE);
    }
}


/**
 * @brief Configure DMA reception for the SAI test.
 */
void udma_config(void)
{

    UDMA_PAM2MTypeDef udma_pam2m_struct1 = {0};
    udma_pam2m_struct1.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct1.UDMA_DstBaseAddr = CAL_ADDR_LO((g_sai_src_base_addr));
    udma_pam2m_struct1.UDMA_SrcBaseAddr = CAL_ADDR_LO(SAI_S0_BASE_A + SAI_FIFO_RDAT);

#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct1.UDMA_DstBaseAddr_H = CAL_ADDR_HI((g_sai_src_base_addr));
    udma_pam2m_struct1.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((SAI_S0_BASE_A + SAI_FIFO_RDAT));
#endif
    udma_pam2m_struct1.UDMA_BufferSize = SAI_ARR_SIZE * 4;
    udma_pam2m_struct1.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct1.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct1.UDMA_Width = PA2M_MDWIDTH_32BIT;
    udma_pam2m_struct1.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    udma_pam2m_struct1.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_0_A_RX_DMA;


    udma_pam2m_init(SAI0_SAI_0_A_RX_DMA_DMA_CH, &udma_pam2m_struct1);
}


/**
 * @brief Configure pin multiplexing for the test peripherals.
 */
void iomux_config(void)
{

    /*********I2C******************/

    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SCL_IOF_IVAL, 78, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SCL_IOF_OVAL, 78, I2C2_SCL_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SDA_IOF_IVAL, 79, I2C2_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SDA_IOF_OVAL, 79, I2C2_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 78, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 79, I2C2_SDA_HS_SEL, 0, 0);

    /*********SAI_A_tx_master******************/
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_FS_IOF_OVAL, 16, SAI0_SAI0_A_FS_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_SCK_IOF_OVAL, 17, SAI0_SAI0_A_SCK_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_MCLK_IOF_OVAL, 18, SAI0_SAI0_A_MCLK_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI0_A_SD0_IOF_IVAL, 12, SAI0_SAI0_A_SD0_HS_SEL, 0, 0);


    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 16, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 17, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 18, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 12, 0, 0, 0);

    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_B_SD0_IOF_OVAL, 34, SAI0_SAI0_B_SD0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 34, 0, 0, 0);
}


/**
 * @brief Configure I2C2 for codec register access.
 */
void sai_i2c_config(void)
{
    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_100K;
    init.time_cfg = ENABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;

    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;

    i2c_init(I2C2, &init);
}


/**
 * @brief Run the dma i2s test.
 *
 * @return This test does not return.
 */
int main(void)
{
    uint32_t reg_value = 0;
    uint32_t reg;


#ifdef MISC_HAS_I2C2_HAS_CLK
    i2c2_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_I2C2_RST
    i2c2_set_rst(DISABLE);
    i2c2_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_SAI0_S0_INTF_CLK_DIV
    sai0_s0_intf_clk_div(3);
#endif

#ifdef MISC_HAS_I2C0_INTF_CLK_DIV
    i2c2_intf_clk_div(24);
#endif

#ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
#endif


#ifdef MISC_HAS_SAI0_RST
    sai0_set_rst(DISABLE);
    sai0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif


#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif

    /*interrupt enable*/
    __enable_irq();
    // memset((uint8_t *)src_base_addr, 0, ARR_SIZE*4 );


    iomux_config();

    udma_config();
    sai_i2c_config();


    ak4619_handle_t ak4619_handle_t = {0};
    ak4619_handle_t.i2c = I2C2;


    ak4619_init(&ak4619_handle_t);


    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, acc_udma0_irq_handler);
    udma_pa2m_it_config(SAI0_SAI_0_A_RX_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_EN, ENABLE);
    sai_init_t sai_cfg = {0};
    sai_frame_init_t sai_frame_cfg = {0};
    sai_slot_init_t sai_slot_cfg = {0};
    sai_clock_init_t sai_clock_cfg = {0};

    sai_cfg.synchro = SAI_AUDIOCTRL_SYNCEN_INNER_SYNCHRONOUS; // internal synchronization
    sai_cfg.clock_polarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;      // clock polarity, output FS on falling edge
    sai_cfg.port_num = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;       // sd0
    sai_cfg.protocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL; // i2s
    sai_cfg.mono_stereo_mode = SAI_AUDIOCTRL_MONO_DISABLE;      // stereo
    sai_cfg.first_bit = SAI_GEN_CFG0_LSBFIRST_DISABLE;         // left aligned
    sai_cfg.clock_strobing_edge = SAI_GEN_CFG0_CKSTR_ENABLE;    // data SCK active high
    sai_cfg.tri_state = SAI_GEN_CFG0_TRIS_ENABLE;              // tri-state


    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(63);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(31);
    sai_frame_cfg.fs_definition =
        SAI_GEN_CFG0_FSDEF_ENABLE; // frame sync definition: 0 = FS marks frame start, 1 = FS marks frame start + channel side
    // sai_frame_cfg.fs_offset = SAI_FS_FIRSTBIT;                    // frame sync offset, assert on first bit
    // sai_frame_cfg.fs_polarity = SAI_FS_ACTIVE_HIGH;
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE; // frame sync polarity, left channel active low
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;    // frame sync offset, assert on first bit


    sai_slot_cfg.first_bit_offset =
        SAI_GEN_CFG1_FBOFF(0); // first bit offset: defines the position of the first data bit in the slot
    sai_slot_cfg.slot_size = SAI_GEN_CFG1_SLOTSZ_32B;
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active =
        SAI_GEN_CFG1_SLOTEN_ACTIVE_0 |
        SAI_GEN_CFG1_SLOTEN_ACTIVE_1; // slot enable: each SLOTEN bit maps to slot 0..15 (up to 16 slots)
    sai_slot_cfg.data_size = SAI_GEN_CFG1_DS_32;
    sai_slot_cfg.frl_gt = SAI_GEN_CFG1_FRL_GT_VAL(0); // frame length comparison
    sai_slot_cfg.dma_state = SAI_FIFOCTRL_DMAEN_ENABLE;
    /* SAI0 A reg init */
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_SLAVE_TX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_1;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    sai_slot_cfg.restore_size = SAI_GEN_CFG1_DS_8;      // used for interrupt handling
    sai_clock_cfg.no_divider = SAI_CKCFG_NOMCK_DISABLE; // MCLK enable
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);        // MCLK divider

    sai_clock_init(SAI0_S0_CFG_B, &sai_clock_cfg);
    sai_init(SAI0_S0_CFG_B, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg); // tx
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);                        // MCLK divider
    sai_clock_init(SAI0_S0_CFG_A, &sai_clock_cfg);
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE; // frame sync polarity, left channel active low
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;    // frame sync offset, assert on first bit
    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(63);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(31);
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active =
        SAI_GEN_CFG1_SLOTEN_ACTIVE_0 |
        SAI_GEN_CFG1_SLOTEN_ACTIVE_1; // slot enable: each SLOTEN bit maps to slot 0..15 (up to 16 slots)
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_MASTER_RX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_ENABLE;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH(0);
    /* SAI1 A reg init */
    sai_init(SAI0_S0_CFG_A, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg); // rx


    /* SAI1 A start */
    sai_config(SAI0_S0_CFG_A, ENABLE);
    sai_config(SAI0_S0_CFG_B, ENABLE);

    while (1) {
    }
}
