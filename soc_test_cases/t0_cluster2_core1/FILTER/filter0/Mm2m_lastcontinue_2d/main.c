#include <stdio.h>
#include "nuclei_sdk_hal.h"
#define FILTER_TX_CH0_ADDR_BASE           (0xf88000000 + 65536 - 0x100)
#define FILTER_TX_CH1_ADDR_BASE           (0xf88000000 + 65536 - 0x200)
#define FILTER_RX_ADDR_BASE               (0xf88000000 + 65536 - 0x300)

#define FILTER_RX_LAST_CONTINUE_DATA_ADDR_OFFSET       0x40
/* Tx0 channel data */
uint32_t src_data[] = {0x11, 0x12, 0x00, 0x00,
                       0x13, 0x14, 0x00, 0x00,
                       0x15, 0x16, 0x00, 0x00,
                       0x17, 0x18, 0x00, 0x00,
                       0x19, 0x20};
/* last continue data for Tx0 channle*/                    
uint32_t src_data2[] = {0x01, 0x02};

/* Tx1 channel data */
uint32_t src_data1[] = {0x21, 0x22, 0x00, 0x00,
                        0x23, 0x24, 0x00, 0x00,
                        0x25, 0x26, 0x00, 0x00,
                        0x27, 0x28, 0x00, 0x00,
                        0x29, 0x30};
/* last continue data for Tx1 channle*/
uint32_t src_data3[] = {0x02,0x03};

/* Rx channel data */
uint32_t dst_data[9] = {0};
/* Rx channel data with last continue data */
uint32_t dst_data2[15] = {0};

void memory_init(uint32_t *buf, uint32_t len, uint8_t tx)
{
    uint32_t i = 0;
    if (tx == 0) {
        for (; i < len; i++) {
            REG32(CAL_ADDR(FILTER_TX_CH0_ADDR_BASE + i * 4)) = buf[i];  
        }
    } else {
        for (; i < len; i++) {
            REG32(CAL_ADDR(FILTER_TX_CH1_ADDR_BASE + i * 4)) = buf[i];  
        }
    }
}

void main(void)
{
    #ifdef MISC_HAS_FILTER0_HAS_CLK
    filter0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_FILTER0_RST
    filter0_set_rst(DISABLE);
    filter0_set_rst(ENABLE);
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    MFlushInvalDCache();
    #endif
    #if defined(__DCACHE_PRESENT) && __DCACHE_PRESENT == 1
    DisableDCache();
    #endif
    uint32_t time = 0;
    uint32_t LeftA, LeftB;
    uint8_t state = 0;

    memory_init(src_data, 18, 0);
    memory_init(src_data1, 18, 1);
    /* set Tx channel0 reg */
    FilterTXCHxTypeDef TxCH0Init = {0};
    TxCH0Init.NTXCHX                  = TX_CH0;
    TxCH0Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH0_ADDR_BASE)));
    TxCH0Init.TX_Channel_DataSize     = FILTER_TX_CH0_CFG_DATASIZE_32_BIT;
    TxCH0Init.TX_Channel_Mode         = FILTER_TX_CH0_CFG_MODE_2D;
    TxCH0Init.TX_Channel_Kernel_Len   = 3;
    TxCH0Init.TX_Channel_Package_Len  = 0x12;
    TxCH0Init.TX_Channel_Distance_Len = 4;
    filter_txc_hx_init(FILTER0, &TxCH0Init);

    /* set Tx channel1 reg */
    FilterTXCHxTypeDef TxCH1Init = {0};
    TxCH1Init.NTXCHX                   = TX_CH1;
    TxCH1Init.TX_Channel_address       = CAL_ADDR(((uint64_t)(FILTER_TX_CH1_ADDR_BASE)));
    TxCH1Init.TX_Channel_DataSize      = FILTER_TX_CH1_CFG_DATASIZE_32_BIT;
    TxCH1Init.TX_Channel_Mode          = FILTER_TX_CH1_CFG_MODE_2D;
    TxCH1Init.TX_Channel_Kernel_Len    = 3;
    TxCH1Init.TX_Channel_Package_Len   = 0x12;
    TxCH1Init.TX_Channel_Distance_Len  = 4;
    filter_txc_hx_init(FILTER0, &TxCH1Init);

    /* set Rx channel reg */
    FilterRXTypeDef RxInit = {0};
    RxInit.RX_address         = CAL_ADDR(((uint64_t)(FILTER_RX_ADDR_BASE)));
    RxInit.RX_DataSize     = FILTER_RX_CFG_DATASIZE_32_BIT;
    RxInit.RX_Mode         = FILTER_RX_CFG_MODE_LINEAR;
    RxInit.RX_Kernel_Len   = 4;
    RxInit.RX_Package_Len  = 0;
    RxInit.RX_Distance_Len = 0;
    filter_rxch_init(FILTER0, &RxInit);

    /* set Au cfg reg */
    FilterAUTypeDef auInit = {0};
    auInit.AU_Cfg_Signed    = FILTER_AU_CFG_USE_SIGNED_NOT;
    auInit.AU_Cfg_ByPass    = FILTER_AU_CFG_BYPASS_NOT;
    auInit.AU_Cfg_Mode      = FILTER_AU_CFG_MODE_A_MUL_B_ACCUMULATION;
    auInit.AU_REG0          = 0;
    auInit.AU_REG1          = 0;
    filter_au_init(FILTER0, &auInit);

    /* set filter mode and start filter */
    filter_set_control_mode(FILTER0, FILTER_MODE_MODE_MA_MB_ALU_OUT);
    filter_start(FILTER0, ENABLE);
    /* wait until transfer done */
    while (!filter_get_flag(FILTER0, FILTER_STATUS_DONE)) {
        time++;
        if (time == 0x000000ff) {
           simulation_fail();
           while (1);
        }
    }
    time = 0;
    filter_clear_flag(FILTER0, FILTER_STATUS_DONE);

    /* enable last continue */
    filter_enable_last_continue(FILTER0, TX_CH0, ENABLE);
    filter_enable_last_continue(FILTER0, TX_CH1, ENABLE);
    /* get last data length */
    LeftA = filter_read_last_tx0_left_data(FILTER0);
    LeftB = filter_read_last_tx1_left_data(FILTER0);
    /*Judge the size of remaining data*/
    if ((LeftA != 2) || (LeftB != 2)) {
        printf("Tx0 left: %d, Tx1 left: %d \r\n", LeftA, LeftB);
        simulation_fail();
        while (1);
    }

    /* last continue data configure */
    TxCH0Init.TX_Channel_Kernel_Len    = 2;
    TxCH0Init.TX_Channel_Package_Len   = 0x4;
    TxCH0Init.TX_Channel_Distance_Len  = 2;
    memory_init(src_data2, 2, 0);
    TxCH0Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH0_ADDR_BASE)));
    filter_txc_hx_init(FILTER0, &TxCH0Init);

    TxCH1Init.TX_Channel_Kernel_Len    = 2;
    TxCH1Init.TX_Channel_Package_Len   = 0x4;
    TxCH1Init.TX_Channel_Distance_Len  = 2;
    memory_init(src_data3, 2, 1);
    TxCH1Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH1_ADDR_BASE)));
    filter_txc_hx_init(FILTER0, &TxCH1Init);
    RxInit.RX_address         = CAL_ADDR(((uint64_t)(FILTER_RX_ADDR_BASE + FILTER_RX_LAST_CONTINUE_DATA_ADDR_OFFSET)));
    RxInit.RX_Kernel_Len = 2;
    filter_rxch_init(FILTER0, &RxInit);

    filter_start(FILTER0, ENABLE);

    while (!filter_get_flag(FILTER0, FILTER_STATUS_DONE)) {
        time++;
        if (time == 0x000000ff) {
            simulation_fail();
            while (1);
        }
    }

    /* computer filter result by software without last data */
    uint32_t verfiy[6];
    uint8_t k = 0;
    for (int i = 0; i < 16; i += 4) {
        uint32_t dat1 = src_data[i] * src_data1[i];
        uint32_t dat2 = src_data[i+1] * src_data1[i+1];
        uint32_t dat3 = src_data[i+2] * src_data1[i+2];
        verfiy[k++] = dat1 + dat2 + dat3;
    }
    /* compare the hardware result with the soft */
    for (int i = 0; i < 4; i++) {
        if (((uint32_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i] != verfiy[i]) {
            state = 1;
            break;
        }
    }
    if (state) {
        simulation_fail();
        while (1);
    }

    /* computer filter result by software for last continue data */
    uint8_t src_data2_[2+2];
    uint8_t src_data31[2+2];
    for (int i = 0;i < 2;i++) {
        src_data2_[i] = src_data[16+i];
        src_data31[i] = src_data1[16+i];
    }
    for (int i = 0;i < 2 ;i++) {
        src_data2_[i+2] = src_data2[i];
        src_data31[i+2] = src_data3[i];
    }

    k = 0;
    for (int i = 0; i < 4; i+=2) {
        uint32_t dat1 = src_data2_[i] * src_data31[i];
        uint32_t dat2 = src_data2_[i+1] * src_data31[i+1];
        verfiy[4 + k] = dat1 + dat2;
        k++;
    }
    /* compare the hardware result with the soft */
    for (int i = 0; i < 2; i++) {
        if (((uint32_t*)(CAL_ADDR(FILTER_RX_ADDR_BASE + FILTER_RX_LAST_CONTINUE_DATA_ADDR_OFFSET)))[i] != verfiy[4 + i]) {
            state = 1;
            break;
        }
    }

    if (state == 0)
        simulation_pass();
    else
        simulation_fail();

    while (1);
}
