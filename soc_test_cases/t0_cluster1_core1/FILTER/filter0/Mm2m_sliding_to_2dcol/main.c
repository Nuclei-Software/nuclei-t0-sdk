#include <stdio.h>
#include "nuclei_sdk_hal.h"
#define FILTER_TX_CH0_ADDR_BASE           (0xf88000000 + 65536 - 0x100)
#define FILTER_TX_CH1_ADDR_BASE           (0xf88000000 + 65536 - 0x200)
#define FILTER_RX_ADDR_BASE               (0xf88000000 + 65536 - 0x300)

/* Tx0 channel data */
uint8_t src_data[] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c};
/* Tx1 channel data */
uint8_t src_data1[] = {0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d};

/* Rx channel data */
uint8_t dst_data[8] = {0};

void memory_init(uint8_t *buf, uint32_t len, uint8_t tx)
{
    uint32_t i = 0;
    if (tx == 0) {
        for (; i < len; i++) {
            REG8(CAL_ADDR(FILTER_TX_CH0_ADDR_BASE + i)) = buf[i];  
        }
    } else {
        for (; i < len; i++) {
            REG8(CAL_ADDR(FILTER_TX_CH1_ADDR_BASE + i)) = buf[i];  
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
    uint8_t state = 0;

    memory_init(src_data, sizeof(src_data), 0);
    memory_init(src_data1, sizeof(src_data1), 1);
    /* set Tx channel0 reg */
    FilterTXCHxTypeDef TxCH0Init = {0};
    TxCH0Init.NTXCHX                  = TX_CH0;
    TxCH0Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH0_ADDR_BASE)));
    TxCH0Init.TX_Channel_DataSize     = FILTER_TX_CH0_CFG_DATASIZE_8_BIT;
    TxCH0Init.TX_Channel_Mode         = FILTER_TX_CH0_CFG_MODE_SLIDING;
    TxCH0Init.TX_Channel_Kernel_Len   = 3;
    TxCH0Init.TX_Channel_Package_Len  = 12;
    TxCH0Init.TX_Channel_Distance_Len = 0;
    filter_txc_hx_init(FILTER0, &TxCH0Init);

    /* set Tx channel1 reg */
    FilterTXCHxTypeDef TxCH1Init = {0};
    TxCH1Init.NTXCHX = TX_CH1;
    TxCH1Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH1_ADDR_BASE)));
    TxCH1Init.TX_Channel_DataSize     = FILTER_TX_CH1_CFG_DATASIZE_8_BIT;
    TxCH1Init.TX_Channel_Mode         = FILTER_TX_CH1_CFG_MODE_SLIDING;
    TxCH1Init.TX_Channel_Kernel_Len   = 3;
    TxCH1Init.TX_Channel_Package_Len  = 12;
    TxCH1Init.TX_Channel_Distance_Len = 0;
    filter_txc_hx_init(FILTER0, &TxCH1Init);

    /* set Rx channel reg */
    FilterRXTypeDef RxInit = {0};
    RxInit.RX_address         = CAL_ADDR(((uint64_t)(FILTER_RX_ADDR_BASE)));
    RxInit.RX_DataSize              = FILTER_RX_CFG_DATASIZE_8_BIT;
    RxInit.RX_Mode                  = FILTER_RX_CFG_MODE_2D_COL;
    RxInit.RX_Kernel_Len            = 6;
    RxInit.RX_Package_Len           = 5;
    RxInit.RX_Distance_Len          = 5;
    filter_rxch_init(FILTER0,&RxInit);

    /* set Au cfg reg */
    FilterAUTypeDef auInit = {0};
    auInit.AU_Cfg_Signed  = FILTER_AU_CFG_USE_SIGNED_IS;
    auInit.AU_Cfg_ByPass  = FILTER_AU_CFG_BYPASS_NOT;
    auInit.AU_Cfg_Mode    = FILTER_AU_CFG_MODE_A_ADD_B;
    auInit.AU_REG0        = 0;
    auInit.AU_REG1        = 0;
    filter_au_init(FILTER0, &auInit);

    /* set filter mode and start filter */
    filter_set_control_mode(FILTER0, FILTER_MODE_MODE_MA_MB_ALU_OUT);
    filter_start(FILTER0, ENABLE);

    /* wait until transfer done */
    while (!filter_get_flag(FILTER0, FILTER_STATUS_DONE)) {
        time++;
        if (time == 0x0000ffff) {
            simulation_fail();
            while (1);
        }
    }

    /* computer filter result by software */
    uint8_t verfiy[30];
    uint8_t k = 0;
    for (int i=0; i<10; i++) {
        uint8_t dat1 = src_data[i] + src_data1[i];
        uint8_t dat2 = src_data[i+1] + src_data1[i+1];
        uint8_t dat3 = src_data[i+2] + src_data1[i+2];

        verfiy[k] = dat1;
        verfiy[k+1] = dat2;
        verfiy[k+2] = dat3;
        
        k += 3;
    }
    /* verify the result */
    for (int i=0; i<5; i++) {
        if (((verfiy[i*6] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i]) &&              (verfiy[i*6+1] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i+5*1]) &&              (verfiy[i*6+2] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i+5*2]) &&              (verfiy[i*6+3] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i+5*3]) &&              (verfiy[i*6+4] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i+5*4]) &&              (verfiy[i*6+5] == ((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i+5*5])) == 0) {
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
