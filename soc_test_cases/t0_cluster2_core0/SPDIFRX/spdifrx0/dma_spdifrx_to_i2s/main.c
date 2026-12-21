/**
 * @file main.c
 * @brief SPDIFRX dma spdifrx to i2s test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_libopt.h"
#include "t0_sdk_hal.h"
#include "codec_ak4619.h"

#define SPDIFRX_ARR_SIZE 100
#define SPDIFRX_FIFO_RDAT 0x14
#define SPDIFRX_S0_BASE_B SAI0_S0_CFG_B_BASE

uint32_t g_spdifrx0_receive_buffer[200] = {0};
#define SPDIFRX_SRC_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 0x200)
#define DES_DATA_ACC_ADDR_BASE (0xf88000000 + 65536 - 0x100)

uint32_t g_sai0_s0_a_send_buffer[16] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                                        0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01};
uint32_t g_sai0_s0_a_send_n = 0;
uint8_t g_spdifrx_state1 = 0;

/**
 * @brief Compare two buffers element by element.
 *
 * @param src Source buffer containing at least length elements.
 * @param dst Comparison buffer containing at least length elements.
 * @param length Number of buffer elements to compare; zero compares no elements.
 *
 * @return SUCCESS if all compared elements match; ERROR on the first mismatch.
 */
ErrStatus spdifrx_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}


/**
 * @brief Configure pin multiplexing for the test peripherals.
 */
void iomux_config(void)
{

    /*********I2C2: SCL on P0_78, SDA on P0_79, control interface of the AK4619 codec*********/

    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SCL_IOF_IVAL, 78, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SCL_IOF_OVAL, 78, I2C2_SCL_HS_SEL, 0, 0);

    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C2_SDA_IOF_IVAL, 79, I2C2_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C2_SDA_IOF_OVAL, 79, I2C2_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 78, I2C2_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, 79, I2C2_SDA_HS_SEL, 0, 0);

    /*********SAI_A_master_rx: FS/SCK/MCLK output on P0_16/P0_17/P0_18, SD0 input on P0_12*********/
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_FS_IOF_OVAL, 16, SAI0_SAI0_A_FS_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_SCK_IOF_OVAL, 17, SAI0_SAI0_A_SCK_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_MCLK_IOF_OVAL, 18, SAI0_SAI0_A_MCLK_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SAI0_SAI0_A_SD0_IOF_IVAL, 12, SAI0_SAI0_A_SD0_HS_SEL, 0, 0);


    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 16, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 17, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 18, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 12, 0, 0, 0);

    /* SAI0 B slave tx: I2S data output to the codec SDTI on P0_34. */
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_B_SD0_IOF_OVAL, 34, SAI0_SAI0_B_SD0_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 34, 0, 0, 0);


    /*********SPDIFRX: data input on P0_03 (CR.INSEL=SPDIFRX_IN0)*********/
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SPDIFRX0_SPDIFRX_IN1_IOF_IVAL, 3, SPDIFRX0_SPDIFRX_IN1_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 3, 0, 0, 0);
}


/**
 * @brief Handle the ACC UDMA0 interrupt for the test.
 */
void acc_udma0_irq_handler(void)
{
    // printf("acc_udma0_irq_handler\n");
    if (udma_pa2m_get_it_status(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_STAT) == SET) {
        /* Half transfer interrupt: start the SAI0 B tx DMA to move the 100 words from the
           receive buffer to the SAI0 B tx FIFO in continuous mode */


        UDMA_PAM2MTypeDef udma_pam2m_struct = {0};
        udma_pam2m_struct.UDMA_TransEn = PA2M_TRANS_ENABLE;
        udma_pam2m_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(SPDIFRX_S0_BASE_B + SPDIFRX_FIFO_RDAT);

        udma_pam2m_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO((g_spdifrx0_receive_buffer));
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
        udma_pam2m_struct.UDMA_DstBaseAddr_H = CAL_ADDR_HI((SPDIFRX_S0_BASE_B + SPDIFRX_FIFO_RDAT));
        udma_pam2m_struct.UDMA_SrcBaseAddr_H = CAL_ADDR_HI((g_spdifrx0_receive_buffer));
#endif

        udma_pam2m_struct.UDMA_BufferSize = SPDIFRX_ARR_SIZE * 4;
        udma_pam2m_struct.UDMA_DstInc = PA2M_MDNA_DISABLE;
        udma_pam2m_struct.UDMA_SrcInc = PA2M_MSNA_ENABLE;
        udma_pam2m_struct.UDMA_Width = PA2M_MDWIDTH_32BIT;
        udma_pam2m_struct.UDMA_Mode = PA2M_MODE_CONTINUOUS;
        udma_pam2m_struct.UDMA_PER_SEL = UDMA_SEL_SAI0_SAI_0_B_TX_DMA;


        udma_pam2m_init(SAI0_SAI_0_B_TX_DMA_DMA_CH, &udma_pam2m_struct);


        udma_pa2m_clear_it_status(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
        udma_pa2m_it_config(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_EN, DISABLE);
    }
}


/**
 * @brief Run the dma spdifrx to i2s test.
 *
 * @return This test does not return.
 */
int main(void)
{
    uint32_t reg_value = 0;
    uint32_t reg;
#ifdef MISC_HAS_SAI0_HAS_CLK
    sai0_clk_en(ENABLE);
#endif

#ifdef MISC_HAS_SAI0_RST
    sai0_set_rst(DISABLE);
    sai0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_SAI0_S0_INTF_CLK_DIV
    sai0_s0_intf_clk_div(3);
#endif

#ifdef MISC_HAS_SPDIFRX0_INTF_CLK_DIV
    spdifrx0_intf_clk_div(2);
#endif

#ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
#endif

#ifdef MISC_HAS_SPDIFRX0_HAS_CLK
    spdifrx0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_SPDIFRX0_RST
    spdifrx0_set_rst(DISABLE);
    spdifrx0_set_rst(ENABLE);
#endif
#if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
#endif
    iomux_config();
    /*interrupt enable*/
    __enable_irq();


    ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, acc_udma0_irq_handler);

    udma_pa2m_it_config(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_STAT, ENABLE);
    sai_init_t sai_cfg = {0};
    sai_frame_init_t sai_frame_cfg = {0};
    sai_slot_init_t sai_slot_cfg = {0};
    sai_clock_init_t sai_clock_cfg = {0};

    sai_cfg.synchro = SAI_AUDIOCTRL_SYNCEN_INNER_SYNCHRONOUS; // inner synchronous (SYNCEN=1)
    sai_cfg.clock_polarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;      // clock polarity: FS output on falling edge
    sai_cfg.port_num = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;       // port 0 (SD0)
    sai_cfg.protocol = SAI_AUDIOCTRL_PRTCFG_FREE_PROTOCOL; // free protocol (used as I2S timing)
    sai_cfg.mono_stereo_mode = SAI_AUDIOCTRL_MONO_DISABLE;      // stereo mode
    sai_cfg.first_bit = SAI_GEN_CFG0_LSBFIRST_DISABLE;         // MSB first (not left aligned)
    sai_cfg.clock_strobing_edge = SAI_GEN_CFG0_CKSTR_ENABLE;    // change on SCK falling edge, sample on rising edge
    sai_cfg.tri_state = SAI_GEN_CFG0_TRIS_ENABLE;              // SD is Hi-Z when the slot is inactive


    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(63);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(31);
    sai_frame_cfg.fs_definition =
        SAI_GEN_CFG0_FSDEF_ENABLE; // FS definition=1: FS is start of frame + channel side (0: start frame only)
    // sai_frame_cfg.fs_offset = SAI_FS_FIRSTBIT;                    //frame sync offset, asserted on the first bit
    // sai_frame_cfg.fs_polarity = SAI_FS_ACTIVE_HIGH;
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE; // FS polarity=0: FS is active low
    /* FS offset = 1: FS is asserted one SCK before the first bit of slot 0 */
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;


    sai_slot_cfg.first_bit_offset =
        SAI_GEN_CFG1_FBOFF(0); // first bit offset: position of the first data bit inside the slot
    sai_slot_cfg.slot_size = SAI_GEN_CFG1_SLOTSZ_32B;
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active =
        SAI_GEN_CFG1_SLOTEN_ACTIVE_0 |
        SAI_GEN_CFG1_SLOTEN_ACTIVE_1; // slot enable: each SLOTEN bit maps to the slot 0~15 (up to 16 slots)
    sai_slot_cfg.data_size = SAI_GEN_CFG1_DS_24;
    sai_slot_cfg.frl_gt = SAI_GEN_CFG1_FRL_GT_VAL(0); // FRL_GT=0: frame length equals slotsz*nbslot
    sai_slot_cfg.dma_state = SAI_FIFOCTRL_DMAEN_ENABLE;
    /* SAI0 B reg init: slave tx, sends the SPDIFRX data to the codec in I2S format */
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_SLAVE_TX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_1;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    /* FIFO threshold field (DS_8 misused, FTH is SAI_FIFOCTRL_FTH_xxx) */
    sai_slot_cfg.restore_size = SAI_GEN_CFG1_DS_8;
    sai_clock_cfg.no_divider = SAI_CKCFG_NOMCK_DISABLE; // MCLK generator enabled
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);        // MCLK divider

    sai_clock_init(SAI0_S0_CFG_B, &sai_clock_cfg);
    sai_init(SAI0_S0_CFG_B, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg); // slave tx
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(4);                        // MCLK divider
    sai_clock_init(SAI0_S0_CFG_A, &sai_clock_cfg);
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE; // FS polarity=0: FS is active low
    /* FS offset = 1: FS is asserted one SCK before the first bit of slot 0 */
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;
    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(63);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(31);
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active =
        SAI_GEN_CFG1_SLOTEN_ACTIVE_0 |
        SAI_GEN_CFG1_SLOTEN_ACTIVE_1; // slot enable: each SLOTEN bit maps to the slot 0~15 (up to 16 slots)
    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_MASTER_RX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_NOSYNCIN;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_ENABLE;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH(0);
    /* SAI0 A reg init: master rx, generates MCLK/SCK/FS for the codec and receives the codec data */
    sai_init(SAI0_S0_CFG_A, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg); // master rx


    /* SAI0 A/B start */
    sai_config(SAI0_S0_CFG_A, ENABLE);
    sai_config(SAI0_S0_CFG_B, ENABLE);


    /* First DMA stage: SPDIFRX0 DR -> g_spdifrx0_receive_buffer, 100 words (400 bytes), continuous mode */
    UDMA_PAM2MTypeDef udma_pam2m_struct1 = {0};
    udma_pam2m_struct1.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct1.UDMA_BufferSize = 4 * SPDIFRX_ARR_SIZE;
    udma_pam2m_struct1.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct1.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct1.UDMA_Width = PA2M_MDWIDTH_32BIT;
    udma_pam2m_struct1.UDMA_Mode = PA2M_MODE_CONTINUOUS;
    udma_pam2m_struct1.UDMA_PER_SEL = UDMA_SEL_SPDIFRX0_SPDIFRX_DAT_DMA;
    udma_pam2m_struct1.UDMA_DstBaseAddr = CAL_ADDR_LO((g_spdifrx0_receive_buffer));
    udma_pam2m_struct1.UDMA_SrcBaseAddr = CAL_ADDR_LO(SPDIFRX0_BASE + SPDIFRX_FMT0_DR_OFFSET);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct1.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(SPDIFRX0_BASE + SPDIFRX_FMT0_DR_OFFSET);
    udma_pam2m_struct1.UDMA_DstBaseAddr_H = CAL_ADDR_HI(g_spdifrx0_receive_buffer);
#endif

    udma_pam2m_init(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_CH, &udma_pam2m_struct1);

    /* SPDIFRX0: stereo, LSB data format, parity and parity time error masked, NBTR=3,
       wait for activity enabled, input selected as IN0 */
    spdifrx_init_t spdifrx_cfg = {0};
    spdifrx_cfg.rx_dma = SPDIFRX_CR_RXDMAEN_ENABLE;
    spdifrx_cfg.audio_mode = SPDIFRX_CR_RXSTEO_ENABLE;
    spdifrx_cfg.rx_data_format = SPDIFRX_CR_DRFMT_LSB;
    spdifrx_cfg.parity = SPDIFRX_CR_PMSK_ENABLE;
    spdifrx_cfg.pt_msk = SPDIFRX_CR_PTMSK_ENABLE;
    spdifrx_cfg.v_msk = SPDIFRX_CR_VMSK_DISABLE;
    spdifrx_cfg.cu_msk = SPDIFRX_CR_CUMSK_DISABLE;

    spdifrx_cfg.cb_dma_en = SPDIFRX_CR_CBDMAEN_ENABLE;
    spdifrx_cfg.ch_sel = SPDIFRX_CR_CHSEL_ENABLE;
    spdifrx_cfg.nbtr = SPDIFRX_CR_NBTR_3;
    spdifrx_cfg.wfa = SPDIFRX_CR_WFA_ENABLE;
    spdifrx_cfg.in_sel = SPDIFRX_CR_INSEL_SPDIFRX_IN0;
    spdifrx_cfg.ck_sen = SPDIFRX_CR_CKSEN_ENABLE;
    spdifrx_cfg.ck_bkpen = SPDIFRX_CR_CKSBKPEN_ENABLE;

    spdifrx_init(SPDIFRX0, &spdifrx_cfg);

    spdifrx_cfg.rx_en = SPDIFRX_CR_SPDIFRXEN_SYNC;
    spdifrx_enable(SPDIFRX0, &spdifrx_cfg);


    /* Start SPDIFRX in SYNC mode to get synchronized, check SR.SYNCD(bit5) every 20ms;
       once synchronized RXEN is rewritten as ENABLE to enter the normal reception */
    while (1) {
        delay_1ms(20);
        if (REG32(SPDIFRX0_BASE + SPDIFRX_SR_OFFSET) & 0x20) {
            spdifrx_cfg.rx_en = SPDIFRX_CR_SPDIFRXEN_ENABLE;
            spdifrx_enable(SPDIFRX0, &spdifrx_cfg);
        }
    }

    while (1) {

        // printf("SR=0x%x,CSR=0X%x\r\n",REG32(SPDIFRX0_BASE + SPDIFRX_SR_OFFSET), REG32(SPDIFRX0_BASE +
        // SPDIFRX_CSR_OFFSET));


        //  if (UDMA_PA2M_GetITStatus(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET){
        //         printf("start\r\n");
        //     }
    }
}
