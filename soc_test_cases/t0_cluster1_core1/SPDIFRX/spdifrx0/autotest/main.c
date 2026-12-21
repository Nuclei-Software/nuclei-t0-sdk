/**
 * @file main.c
 * @brief SPDIFRX autotest test.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "t0_sdk_hal.h"

#define SPDIFRX_ARR_SIZE 200
#define SPDIFRX_FIFO_RDAT 0x14
#define SPDIFRX_S0_BASE_A SAI0_S0_CFG_A_BASE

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
    /*********SAI_SPDIF_TX: SAI0 A SD0 output on P0_05 (iof 5)******************/
    iomux_ls_iof_oval_cfg(IOMUX_BASE, SAI0_SAI0_A_SD0_IOF_OVAL, 5, SAI0_SAI0_A_SD0_HS_SEL, 0, 0);

    /*********SPDIFRX: data input on P0_04 (iof 4, CR.INSEL=SPDIFRX_IN0)*********/
    iomux_ls_iof_ival_cfg(IOMUX_BASE, SPDIFRX0_SPDIFRX_IN1_IOF_IVAL, 4, SPDIFRX0_SPDIFRX_IN1_HS_SEL, 0, 0);

    /* Disable the pull-up of the two loopback pads. */
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 4, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, 5, 0, 0, 0);
}


/**
 * @brief Run the autotest test.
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
    sai0_s0_intf_clk_div(0);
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


    /* Enable the interrupt of the SPDIFRX0 rx DMA channel, the FTRANS flag is polled below. */
    udma_pa2m_it_config(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_HTRANS_IRQ_STAT, ENABLE);
    sai_init_t sai_cfg = {0};
    sai_frame_init_t sai_frame_cfg = {0};
    sai_slot_init_t sai_slot_cfg = {0};
    sai_clock_init_t sai_clock_cfg = {0};

    /* SAI0 A: SPDIF tx master, 32-bit frame with 16 bits FS active, 32-bit slot,
       24-bit data, mono, LSB first, no MCLK output, MCKDIV=32. */
    sai_cfg.synchro = SAI_AUDIOCTRL_SYNCEN_ASYNCH;
    sai_cfg.clock_polarity = SAI_AUDIOCTRL_CKPOL_NEGEDGE;
    sai_cfg.port_num = SAI_AUDIOCTRL_PORTN_PORT0_ENABLE;
    sai_cfg.protocol = SAI_AUDIOCTRL_PRTCFG_SPDIF_PROTOCOL;
    sai_cfg.mono_stereo_mode = SAI_AUDIOCTRL_MONO_ENABLE;
    sai_cfg.first_bit = SAI_GEN_CFG0_LSBFIRST_ENABLE;
    sai_cfg.clock_strobing_edge = SAI_GEN_CFG0_CKSTR_ENABLE;
    sai_cfg.tri_state = SAI_GEN_CFG0_TRIS_ENABLE;
    sai_cfg.pdm_data = SAI_AUDIOCTRL_REST_OF_FRL(0);

    sai_frame_cfg.frame_length = SAI_GEN_CFG0_FRL(31);
    sai_frame_cfg.active_frame_length = SAI_GEN_CFG0_FSALL(15);
    sai_frame_cfg.fs_definition = SAI_GEN_CFG0_FSDEF_ENABLE;
    sai_frame_cfg.fs_polarity = SAI_GEN_CFG0_FSPOL_DISABLE;
    sai_frame_cfg.fs_offset = SAI_GEN_CFG0_FSOFF_ENABLE;

    sai_slot_cfg.first_bit_offset = SAI_GEN_CFG1_FBOFF(0);
    sai_slot_cfg.slot_size = SAI_GEN_CFG1_SLOTSZ_32B;
    sai_slot_cfg.slot_number = SAI_GEN_CFG1_NBSLOT(1);
    sai_slot_cfg.slot_active = SAI_GEN_CFG1_SLOTEN_ACTIVE_0 | SAI_GEN_CFG1_SLOTEN_ACTIVE_1;
    sai_slot_cfg.data_size = SAI_GEN_CFG1_DS_24;

    sai_cfg.audio_mode = SAI_AUDIOCTRL_MODE_MASTER_TX;
    sai_cfg.sync_in = SAI_AUDIOCTRL_SYNCIN_1;
    sai_cfg.sync_out = SAI_AUDIOCTRL_SYNCOUT_DISABLE;
    sai_slot_cfg.restore_size = SAI_FIFOCTRL_FTH_SIZE_8;
    sai_clock_cfg.no_divider = SAI_CKCFG_NOMCK_ENABLE;
    sai_clock_cfg.mck_div = SAI_CKCFG_MCKDIV(32);

    sai_clock_init(SAI0_S0_CFG_A, &sai_clock_cfg);
    sai_init(SAI0_S0_CFG_A, &sai_cfg, &sai_frame_cfg, &sai_slot_cfg);
    sai_config(SAI0_S0_CFG_A, ENABLE);

    uint8_t *dst_base_addr = (uint8_t *)(SPDIFRX_SRC_DATA_ACC_ADDR_BASE);
    memset((uint8_t *)dst_base_addr, 0, SPDIFRX_ARR_SIZE * 4);

    /* UDMA PA2M: transfer 200 words from the SPDIFRX0 data register to the ACC SRAM buffer
       at 0xF8800000+0x10000-0x200, one shot (normal mode). */
    UDMA_PAM2MTypeDef udma_pam2m_struct1 = {0};
    udma_pam2m_struct1.UDMA_TransEn = PA2M_TRANS_ENABLE;
    udma_pam2m_struct1.UDMA_BufferSize = 4 * 200;
    udma_pam2m_struct1.UDMA_DstInc = PA2M_MDNA_ENABLE;
    udma_pam2m_struct1.UDMA_SrcInc = PA2M_MSNA_DISABLE;
    udma_pam2m_struct1.UDMA_Width = PA2M_MDWIDTH_32BIT;
    udma_pam2m_struct1.UDMA_Mode = PA2M_MODE_NORMAL;
    udma_pam2m_struct1.UDMA_PER_SEL = UDMA_SEL_SPDIFRX0_SPDIFRX_DAT_DMA;
    udma_pam2m_struct1.UDMA_DstBaseAddr = CAL_ADDR_LO((dst_base_addr));
    udma_pam2m_struct1.UDMA_SrcBaseAddr = CAL_ADDR_LO(SPDIFRX0_BASE + SPDIFRX_FMT0_DR_OFFSET);
#if defined(SOC_ADDRESS_HIGH_VALID) && SOC_ADDRESS_HIGH_VALID == 1
    udma_pam2m_struct1.UDMA_SrcBaseAddr_H = CAL_ADDR_HI(SPDIFRX0_BASE + SPDIFRX_FMT0_DR_OFFSET);
    udma_pam2m_struct1.UDMA_DstBaseAddr_H = CAL_ADDR_HI(dst_base_addr);
#endif

    udma_pam2m_init(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_CH, &udma_pam2m_struct1);

    spdifrx_init_t spdifrx_cfg = {0};
    spdifrx_cfg.rx_dma = SPDIFRX_CR_RXDMAEN_ENABLE;
    spdifrx_cfg.audio_mode = SPDIFRX_CR_RXSTEO_ENABLE;
    spdifrx_cfg.rx_data_format = SPDIFRX_CR_DRFMT_LSB;
    spdifrx_cfg.parity = SPDIFRX_CR_PMSK_DISABLE;
    spdifrx_cfg.v_msk = SPDIFRX_CR_VMSK_DISABLE;
    spdifrx_cfg.cu_msk = SPDIFRX_CR_CUMSK_DISABLE;
    spdifrx_cfg.pt_msk = SPDIFRX_CR_PTMSK_DISABLE;
    spdifrx_cfg.cb_dma_en = SPDIFRX_CR_CBDMAEN_ENABLE;
    spdifrx_cfg.ch_sel = SPDIFRX_CR_CHSEL_ENABLE;
    spdifrx_cfg.nbtr = SPDIFRX_CR_NBTR_3;
    spdifrx_cfg.wfa = SPDIFRX_CR_WFA_ENABLE;
    spdifrx_cfg.in_sel = SPDIFRX_CR_INSEL_SPDIFRX_IN0;
    spdifrx_cfg.ck_sen = SPDIFRX_CR_CKSEN_ENABLE;
    spdifrx_cfg.ck_bkpen = SPDIFRX_CR_CKSBKPEN_ENABLE;

    spdifrx_init(SPDIFRX0, &spdifrx_cfg);

    spdifrx_cfg.rx_en = SPDIFRX_CR_SPDIFRXEN_ENABLE;
    spdifrx_enable(SPDIFRX0, &spdifrx_cfg);
    uint32_t h = 0;
    while (1) {
        /* INT_STATUS[10:8] is the SAI0 A tx FIFO fill level: 5 = FIFO full, 4 = over 3/4.
           A new word is only pushed when the level is 3/4 or lower (0~3). */
        if (((((SAI0_S0_CFG_A->INT_STATUS) >> 8) == 5) | ((SAI0_S0_CFG_A->INT_STATUS) >> 8 == 4))) {

        } else {
            /* Send the 15-word pattern 0x01~0x08,0x08~0x02 in a loop (index 0~14 of the buffer). */
            REG32(SPDIFRX_S0_BASE_A + SPDIFRX_FIFO_RDAT) = g_sai0_s0_a_send_buffer[g_sai0_s0_a_send_n++];
            if (g_sai0_s0_a_send_n == 15) {
                g_sai0_s0_a_send_n = 0;
            }
        }
        if (udma_pa2m_get_it_status(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT) == SET) {
            printf("start\r\n");
            /* Full transfer done: copy the 200 received words to the comparison buffer. */
            memcpy((uint8_t *)g_spdifrx0_receive_buffer, (uint8_t *)dst_base_addr, SPDIFRX_ARR_SIZE * 4);
            udma_pa2m_clear_it_status(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_STAT);
            udma_pa2m_it_config(SPDIFRX0_SPDIFRX_DAT_DMA_DMA_IRQ, PA2M_FTRANS_IRQ_EN, DISABLE);
            /* Search the 0x01,0x02 pair, then compare the following 15 words (masked with
               0x0FFFFFFF) with the pattern sent by SAI0 A. */
            for (uint32_t i = 0; i < 200; i++) {
                printf("%x\r\n", g_spdifrx0_receive_buffer[i] & 0xFFFFFFF);
                if (((g_spdifrx0_receive_buffer[i] & 0xFFFFFFF) == 1) &
                    ((g_spdifrx0_receive_buffer[i + 1] & 0xFFFFFFF) == 2)) {
                    uint32_t j = 0;
                    j = i;
                    for (uint32_t h = 0; h < 15; h++) {
                        if (g_sai0_s0_a_send_buffer[h] != (g_spdifrx0_receive_buffer[j++] & 0xFFFFFFF)) {
                            g_spdifrx_state1 = 1;
                        }
                    }
                    if (g_spdifrx_state1) {
                        simulation_fail();
                    } else {
                        simulation_pass();
                    }
                    while (1) {
                    }
                }
            }
            while (1) {
            }
        }
    }
}
