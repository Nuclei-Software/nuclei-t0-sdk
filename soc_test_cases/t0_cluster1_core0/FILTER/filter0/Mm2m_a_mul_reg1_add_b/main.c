#include <stdio.h>
#include "nuclei_sdk_hal.h"
#define FILTER_TX_CH0_ADDR_BASE           (0xf88000000 + 65536 - 0x100)
#define FILTER_TX_CH1_ADDR_BASE           (0xf88000000 + 65536 - 0x200)
#define FILTER_RX_ADDR_BASE               (0xf88000000 + 65536 - 0x300)

/* Tx0 channel data */
uint8_t src_data[] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
/* Tx1 channel data */
uint8_t src_data1[] = {0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09};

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
    uint32_t reg1 = 0x13;
    uint8_t state = 0;

    memory_init(src_data, sizeof(src_data), 0);
    memory_init(src_data1, sizeof(src_data1), 1);
    /* set Tx channel0 reg */
    FilterTXCHxTypeDef TxCH0Init = {0};
    TxCH0Init.NTXCHX                  = TX_CH0;
    TxCH0Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH0_ADDR_BASE)));
    TxCH0Init.TX_Channel_DataSize     = FILTER_TX_CH0_CFG_DATASIZE_8_BIT;
    TxCH0Init.TX_Channel_Mode         = FILTER_TX_CH0_CFG_MODE_LINEAR;
    TxCH0Init.TX_Channel_Kernel_Len   = 8;
    TxCH0Init.TX_Channel_Package_Len  = 1;
    TxCH0Init.TX_Channel_Distance_Len = 0;
    filter_txc_hx_init(FILTER0, &TxCH0Init);

    /* set Tx channel1 reg */
    FilterTXCHxTypeDef TxCH1Init = {0};
    TxCH1Init.NTXCHX = TX_CH1;
    TxCH1Init.TX_Channel_address      = CAL_ADDR(((uint64_t)(FILTER_TX_CH1_ADDR_BASE)));
    TxCH1Init.TX_Channel_DataSize     = FILTER_TX_CH1_CFG_DATASIZE_8_BIT;
    TxCH1Init.TX_Channel_Mode         = FILTER_TX_CH1_CFG_MODE_LINEAR;
    TxCH1Init.TX_Channel_Kernel_Len   = 8;
    TxCH1Init.TX_Channel_Package_Len  = 1;
    TxCH1Init.TX_Channel_Distance_Len = 0;
    filter_txc_hx_init(FILTER0, &TxCH1Init);

    /* set Rx channel reg */
    FilterRXTypeDef RxInit = {0};
    RxInit.RX_address         = CAL_ADDR(((uint64_t)(FILTER_RX_ADDR_BASE)));
    RxInit.RX_DataSize        = FILTER_RX_CFG_DATASIZE_8_BIT;
    RxInit.RX_Mode            = FILTER_RX_CFG_MODE_LINEAR;
    RxInit.RX_Kernel_Len      = 8;
    RxInit.RX_Package_Len     = 1;
    RxInit.RX_Distance_Len    = 0;
    filter_rxch_init(FILTER0, &RxInit);

    /* set Au cfg reg */
    FilterAUTypeDef auInit = {0};
    auInit.AU_Cfg_Signed   = FILTER_AU_CFG_USE_SIGNED_IS;
    auInit.AU_Cfg_ByPass   = FILTER_AU_CFG_BYPASS_NOT;
    auInit.AU_Cfg_Mode     = FILTER_AU_CFG_MODE_A_MUL_REG1_ADD_B;
    auInit.AU_REG0         = 0;
    auInit.AU_REG1         = reg1;
    filter_au_init(FILTER0, &auInit);

    /* set filter mode and start filter */
    filter_set_control_mode(FILTER0, FILTER_MODE_MODE_MA_MB_ALU_OUT);
    filter_start(FILTER0,ENABLE);

    /* wait until transfer done */
    while (!filter_get_flag(FILTER0, FILTER_STATUS_DONE)) {
        time++;
        if (time == 0x0000ffff) {     /* Wait timeout */
            simulation_fail();
            while (1);
        }
    }
    /* verify the result */
    for (int i = 0; i < 8; i++) {
        if (((uint8_t*)CAL_ADDR(FILTER_RX_ADDR_BASE))[i] != (((uint8_t*)CAL_ADDR(FILTER_TX_CH0_ADDR_BASE))[i] * reg1 + ((uint8_t*)CAL_ADDR(FILTER_TX_CH1_ADDR_BASE))[i])) {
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
