#include <stdio.h>
#include "nuclei_sdk_hal.h"

#define ACC_UDMA0_REPEAT_TRAN_NUMS    4
#define ACC_UDMA0_TRANSFER_BYTE_NUMS  64

static uint8_t __attribute__ ((aligned (64), section(".noncacheable"))) s_udma_src_buffer[256] = {0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,
                            0x12,0x5a,0xa5,0xaa,0x55,0xa5,0x12,0x56,0x34,0x78,0x12,0x78,0x12,0x78,0x34,0x78,};
static uint8_t __attribute__ ((aligned (64), section(".noncacheable"))) s_udma_dst_buffer[256] = {0};

volatile uint8_t g_udma_state1 = 0;
void ACC_UDMA0_IRQHandler(void)
{
    static uint32_t s_udma_int_cnt = 0;

    if (udma_m2m_get_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ) == SET) {
        udma_m2m_clear_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ);
        s_udma_int_cnt++;

        if (s_udma_int_cnt >= ACC_UDMA0_REPEAT_TRAN_NUMS) {
            udma_m2m_it_config(ACC_UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, DISABLE);
            udma_m2m_cmd(ACC_UDMA0_M2M_CH0, DISABLE);
            g_udma_state1 = 1;
        } else {
            udma_m2m_cmd(ACC_UDMA0_M2M_CH0, ENABLE);
        }
    } else if (udma_m2m_get_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_HTRANS_IRQ) == SET) {
        udma_m2m_clear_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_HTRANS_IRQ);
    } else if (udma_m2m_get_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_ERR_IRQ) == SET) {
        udma_m2m_clear_it_status(ACC_UDMA0_CH0_M2M_IRQ, UDMA_ERR_IRQ);
    }
}

void main(void)
{
    /* Mark the non-cacheable memory region for UDMA M2M buffers */
    board_init_pmp();
    
    #ifdef MISC_HAS_ACC_UDMA0_HAS_CLK
    acc_udma0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_ACC_UDMA0_RST
    acc_udma0_set_rst(DISABLE);
    acc_udma0_set_rst(ENABLE);
    #endif
    #ifdef MISC_HAS_ACC_UDMA0_CLK_DIV
    acc_udma0_clk_div(10);
    #endif

    int32_t ret_val = 0;
    uint8_t cmp_status = 0;

    UDMA_InitTypeDef udma_init_struct = {0};
    udma_m2m_struct_init(&udma_init_struct);
    udma_init_struct.UDMA_DstBaseAddr = CAL_ADDR_LO(s_udma_dst_buffer);
    udma_init_struct.UDMA_SrcBaseAddr = CAL_ADDR_LO(s_udma_src_buffer);
    udma_init_struct.UDMA_DstBaseAddr_h = CAL_ADDR_HI(s_udma_dst_buffer);
    udma_init_struct.UDMA_SrcBaseAddr_h = CAL_ADDR_HI(s_udma_src_buffer);
    udma_init_struct.UDMA_BufferSize = ACC_UDMA0_TRANSFER_BYTE_NUMS;
    udma_init_struct.UDMA_DstInc = UDMA_MDNA_ENABLE;
    udma_init_struct.UDMA_SrcInc = UDMA_MSNA_ENABLE;
    udma_init_struct.UDMA_SrcWidth = UDMA_MSWIDTH_32BIT;
    udma_init_struct.UDMA_DstWidth = UDMA_MDWIDTH_8BIT;
    udma_init_struct.UDMA_Mode = UDMA_MODE_REPEAT;
    udma_init_struct.UDMA_Priority = UDMA_PRIORITY_HIGH;
    /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt UDMA_IRQn */
    ret_val = ECLIC_Register_IRQ(ACC_UDMA0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                                  ECLIC_LEVEL_TRIGGER, 1, 0,
                                                  ACC_UDMA0_IRQHandler);
    if (ret_val == -1) {
        simulation_fail();
        while (1) {}
    }
    udma_m2m_init(ACC_UDMA0_M2M_CH0, &udma_init_struct);
    /* Every transmission, moving the data from the same source address to same destination address */
    udma_m2m_rpt_config(ACC_UDMA0_M2M_CH0, ACC_UDMA0_REPEAT_TRAN_NUMS, UDMA_RPT_SAUM_SUB_MODE, ACC_UDMA0_TRANSFER_BYTE_NUMS, UDMA_RPT_DAUM_SUB_MODE, ACC_UDMA0_TRANSFER_BYTE_NUMS);
    udma_m2m_it_config(ACC_UDMA0_CH0_M2M_IRQ, UDMA_FTRANS_IRQ, ENABLE);
    udma_m2m_cmd(ACC_UDMA0_M2M_CH0, ENABLE);

    while (!g_udma_state1) {}
    for (int i = 0; i < ACC_UDMA0_TRANSFER_BYTE_NUMS; i++) {
        if (s_udma_dst_buffer[i] != s_udma_src_buffer[i]) {
            printf("des[%d]: %x\r\n", i, s_udma_dst_buffer[i]);
            simulation_fail();
            while (1) {}
        }
    }

    /* repeat mode, address not accumulation check */
    for (int i = 0; i < ACC_UDMA0_TRANSFER_BYTE_NUMS; i++) {
        if (s_udma_dst_buffer[i] != s_udma_src_buffer[3 * ACC_UDMA0_TRANSFER_BYTE_NUMS + i]) {
            cmp_status = 1;
        }
    }

    if (cmp_status) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {}
}
