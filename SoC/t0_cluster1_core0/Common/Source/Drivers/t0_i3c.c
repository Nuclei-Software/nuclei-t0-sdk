/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier Apache-2.0
  *
  * Licensed under the Apache License, Version 2.0 (the License); you may
  * not use this file except in compliance with the License.
  * You may obtain a copy of the License at
  *
  * www.apache.org/licenses/LICENSE-2.0
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an AS IS BASIS, WITHOUT
  * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  */
/*!
 * @file     t0_i3c.c
 * @brief    This file provides all the I3C firmware functions
 */

#include "t0_i3c.h"

#include "t0_p2m_udma.h"

typedef enum {
    I3C_START = 0,
    I3C_RESTART = 1,
} I3C_StartTypedef;

static I3C_StartTypedef s_i3c_restart_flag = I3C_START;

#define TIMECFG                            9
/* PRESC START_SETUP_TIME START_HOLD_TIME SDA_SETUP_TIME SDA_HOLD_TIME SCL_HIGH_PERIOD SCL_LOW_PERIOD STOP_SETUP_TIME
   BUS_FREE_TIME */

static uint16_t s_i3c_timing_cfg[I3C_SYS_CLK_MAX][I3C_SPEED_MAX][TIMECFG] = {
    { /* sys_clk = 8M*/
        {3, 9, 8, 1, 1, 9, 9, 8, 9},    /* i3c_speed = 100K */
        {1, 2, 2, 1, 1, 4, 4, 2, 3},    /* i3c_speed = 400K */
        {0, 2, 2, 1, 1, 3, 3, 2, 2},    /* i3c_speed = 1M */
        {}/* i3c_speed = 3.4M */
    },
    { /* sys_clk = 16M*/
        {4, 15, 13, 1, 1, 15, 15, 13, 16},
        {1,  4,  4, 1, 1,  9,  9,  4,  5},
        {0,  4,  4, 1, 1,  7,  7,  4,  5},
        {}
    },
    { /* sys_clk = 48M*/
        {9, 22, 19, 1, 1, 23, 23, 19, 23},
        {5,  4,  4, 1, 1,  9,  9,  4,  5},
        {3,  3,  3, 1, 1,  5,  5,  3,  4},
        {0,  8,  8, 1, 1,  4,  9,  8,  9}
    },
    { /* sys_clk = 100M*/
        {9, 47, 40, 2, 2, 49, 49, 40, 49},
        {5, 10, 10, 1, 1, 20, 20, 10, 11},
        {4,  5,  5, 1, 1,  9,  9,  5,  6},
        {1,  8,  8, 1, 1,  4,  8,  8,  9}
    }
};

static inline void i3c_role_cfg(I3C_TypeDef *I3Cx, I3C_ModeTypedef mode);
static inline void i3c_auto_end_en(I3C_TypeDef *I3Cx, ControlStatus status);
static inline void i3c_10_bit_addr_en(I3C_TypeDef *I3Cx, ControlStatus status);
static inline void i3c_sda_pull_en(I3C_TypeDef *I3Cx, ControlStatus status);
static inline void i3c_scl_pull_en(I3C_TypeDef *I3Cx, ControlStatus status);
static inline void i3c_control_en(I3C_TypeDef *I3Cx, ControlStatus status);
static inline void i3c_slave_addr_cfg(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init);

/**
  * @brief  Request a repeated START condition for the next transfer.
  */
/**
  * @brief  Request a repeated START condition for the next transfer.
  */
/**
  * @brief  Request a repeated START condition for the next transfer.
  */
void i3c_restart_cmd(void)
{
    s_i3c_restart_flag = I3C_RESTART;
}

/**
  * @brief I3C set rx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param rx_size i3c rx size
  */
void i3c_set_rx_size(I3C_TypeDef *I3Cx, uint32_t rx_size)
{

    I3Cx->RX_SIZE = rx_size;
}

/**
  * @brief I3C set rx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return size i3c rx size
  */
uint32_t i3c_get_rx_size(I3C_TypeDef *I3Cx)
{
    uint32_t rx_size = 0;
    rx_size = I3Cx->RX_SIZE;
    return rx_size;
}

/**
  * @brief I3C set tx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param tx_size i3c tx size
  */
void i3c_set_tx_size(I3C_TypeDef *I3Cx, uint32_t tx_size)
{
    I3Cx->TX_SIZE = tx_size;
}

/**
  * @brief I3C set tx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return size i3c tx size
  */
uint32_t i3c_get_tx_size(I3C_TypeDef *I3Cx)
{
    uint32_t tx_size = 0;
    tx_size = I3Cx->TX_SIZE;
    return tx_size;
}

/**
  * @brief I3C write enable
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_write_en(I3C_TypeDef *I3Cx)
{
    uint32_t reg = 0;
    reg = I3Cx->SETUP;
    reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP|I3C_SETUP_DIR_READ));
    I3Cx->SETUP = (reg );
}

/**
  * @brief I3C read enable
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_read_en(I3C_TypeDef *I3Cx)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;
    reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
    I3Cx->SETUP = (reg | I3C_SETUP_DIR_READ);
}

/**
  * @brief I3C timeout enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_time_out_en(I3C_TypeDef *I3Cx, ControlStatus status)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_TIME_OUT_ENABLE);

    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_TIME_OUT_ENABLE))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief I3C interrupt enable config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param interrupt
  *     \arg I3C_EOT_INT_IE_ENABLE
  *     \arg I3C_ARBITRATION_LOST_INT_IE_ENABLE
  *     \arg I3C_TXFIFO_WM_INT_IE_ENABLE
  *     \arg I3C_RXFIFO_WM_INT_IE_ENABLE
  *     \arg I3C_TIME_OUT_INT_IE_ENABLE
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_interrupt_en(I3C_TypeDef *I3Cx, uint32_t interrupt, ControlStatus status)
{

    if (ENABLE == status) {
        I3Cx->INT_IE |= interrupt;
    } else {
        I3Cx->INT_IE &= ~(interrupt);
    }
}

/**
  * @brief I3C interrupt clear
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param starus
  *     \arg I3C_INT_CLR_EOT
  *     \arg I3C_INT_CLR_ARBITRATION_LOST
  *     \arg I3C_INT_CLR_TIME_OUT
  */
void i3c_int_status_clear(I3C_TypeDef *I3Cx, uint32_t starus)
{
    I3Cx->STATUS |= starus;
}

/**
  * @brief I3C Interrupt enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param interrupt
  *     \arg I3C_INT_IE_EOT_ENABLE
  *     \arg I3C_INT_IE_ARBITRATION_LOST_INT_IE_ENABLE
  *     \arg I3C_INT_IE_TXFIFO_WM_ENABLE
  *     \arg I3C_INT_IE_RXFIFO_WM_ENABLE
  *     \arg I3C_INT_IE_TIME_OUT_INT_IE_ENABLE
  * @return status
  */
FlagStatus i3c_get_int_status(I3C_TypeDef *I3Cx, uint32_t interrupt)
{
    if (interrupt == ((I3Cx->INT_IE) & interrupt)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief I3C time out num config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param num time out number
  */
void i3c_time_out_cfg(I3C_TypeDef *I3Cx, uint16_t num)
{
    I3Cx->TIME_OUT = num;
}

/**
  * @brief I3C software reset
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_soft_reset_en(I3C_TypeDef *I3Cx)
{
    I3Cx->SETUP |= I3C_SETUP_SOFT_RESET;
    I3Cx->SETUP &= ~(I3C_SETUP_SOFT_RESET);
}

/**
  * @brief I3C get status
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg I3C_STATUS_BUSY
  *     \arg I3C_STATUS_ARB_LOST
  *     \arg I3C_STATUS_NACK
  *     \arg I3C_STATUS_EOT
  *     \arg I3C_STATUS_BYTE_ON_GOING
  *     \arg I3C_STATUS_TIME_OUT
  *     \arg I3C_STATUS_I3C_SLAVE_RECEIVE
  *     \arg I3C_STATUS_SLAVE_TRANSMIT
  *     \arg I3C_STATUS_TXFIFO_EMPTY
  *     \arg I3C_STATUS_TXFIFO_FULL
  *     \arg I3C_STATUS_RXFIFO_EMPTY
  *     \arg I3C_STATUS_RXFIFO_FULL
  *     \arg I3C_STATUS_TXFIFO_WM
  *     \arg I3C_STATUS_RXFIFO_WM
  *     \arg I3C_STATUS_ADDR_MATCH
  * @return FlagStatus
  */
FlagStatus i3c_get_status(I3C_TypeDef *I3Cx, uint32_t status)
{
    if (status == ((I3Cx->STATUS) & status)) {
        return SET;
    } else {
        return RESET;
    }
}

/**
  * @brief I3C clear status
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg I3C_STATUS_ARB_LOST
  *     \arg I3C_STATUS_EOT
  *     \arg I3C_STATUS_TIME_OUT
  *     \arg I3C_STATUS_ADDR_MATCH
  */
void i3c_status_clear(I3C_TypeDef *I3Cx, uint32_t status)
{
    I3Cx->STATUS |= status;
}

/**
  * @brief I3C send start commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_start(I3C_TypeDef *I3Cx)
{
    while (i3c_get_status(I3Cx, I3C_STATUS_BUSY)) {}

    uint32_t reg = 0;
    reg = I3Cx->SETUP;
    reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
    I3Cx->SETUP = (reg | I3C_SETUP_START);
}

/**
  * @brief I3C send restart commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_restart(I3C_TypeDef *I3Cx)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;
    reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
    I3Cx->SETUP = (reg | I3C_SETUP_START);

}

/**
  * @brief I3C send stop commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_stop(I3C_TypeDef *I3Cx)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;
    reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
    I3Cx->SETUP = (reg | I3C_SETUP_STOP);
}

/**
  * @brief I3C get stop send status
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_wait_stop_over(I3C_TypeDef *I3Cx)
{
    while (I3Cx->SETUP & I3C_SETUP_STOP) {}
}

/**
  * @brief I3C ACK ENABLE
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_ack(I3C_TypeDef *I3Cx, ControlStatus status)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~((I3C_SETUP_START)| I3C_SETUP_STOP |(I3C_SETUP_ACK))) ;
        I3Cx->SETUP = reg;
    } else {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_ACK);

    }
}

/**
  * @brief  Calculate the I3C timing parameters from the kernel clock and bus speed.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that contains the
  *         clock and speed configuration used for the calculation.
  */
void i3c_calc_time(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init)
{

    uint16_t sys_clk = 0;

    init->timecfg.presc = s_i3c_timing_cfg[sys_clk][init->speed][0];
    init->timecfg.start_setup_time = s_i3c_timing_cfg[sys_clk][init->speed][1];
    init->timecfg.start_hold_time = s_i3c_timing_cfg[sys_clk][init->speed][2];
    init->timecfg.sda_setup_time = s_i3c_timing_cfg[sys_clk][init->speed][3];
    init->timecfg.sda_hold_time = s_i3c_timing_cfg[sys_clk][init->speed][4];
    init->timecfg.scl_high_period = s_i3c_timing_cfg[sys_clk][init->speed][5];
    init->timecfg.scl_low_period = s_i3c_timing_cfg[sys_clk][init->speed][6];
    init->timecfg.stop_setup_time = s_i3c_timing_cfg[sys_clk][init->speed][7];
    init->timecfg.bus_free_time = s_i3c_timing_cfg[sys_clk][init->speed][8];
}

/**
  * @brief  Load the calculated timing parameters into the I3C timing registers.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that contains the
  *         timing configuration to be applied.
  */
void i3c_set_time(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init)
{
    I3Cx->TIMING = init->timecfg.presc;
    I3Cx->START_SETUP_TIME = init->timecfg.start_setup_time;
    I3Cx->START_HOLD_TIME = init->timecfg.start_hold_time;
    I3Cx->SDA_SETUP_TIME = init->timecfg.sda_setup_time;
    I3Cx->SDA_HOLD_TIME = init->timecfg.sda_hold_time;
    I3Cx->SCL_HIGH_PERIOD = init->timecfg.scl_high_period;
    I3Cx->SCL_LOW_PERIOD = init->timecfg.scl_low_period;
    I3Cx->STOP_SETUP_TIME = init->timecfg.stop_setup_time;
    I3Cx->BUS_FREE_TIME = init->timecfg.bus_free_time;
}
/**
  * @brief  Initializes the I3Cx peripheral according to the specified
  *         parameters in the I3C_InitStruct.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that
  *         contains the configuration information for the specified I3C peripheral.
  */
void i3c_init(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init)
{
    uint32_t presc = 0;
    i3c_soft_reset_en(I3Cx);
    i3c_control_en(I3Cx, ENABLE);
    i3c_role_cfg(I3Cx, init->role);

    switch (init->mode) {
        case I3C_MODE_I2C:
            i3c_mode_en(I3Cx, DISABLE);
            break;
        case I3C_MODE_I3C:
            i3c_mode_en(I3Cx, ENABLE);
            break;
        default:
            break;
    }

    i3c_auto_end_en(I3Cx, init->auto_end);

    if (ENABLE == init->time_cfg) {
        i3c_calc_time(I3Cx, init);
        i3c_set_time(I3Cx, init);
    } else {
        I3Cx->TIMING = 0x09;
    }

    i3c_slave_addr_cfg(I3Cx, init);

    i3c_10_bit_addr_en(I3Cx, init->addr_10bit);

    if (ENABLE == init->slave_info1.slave_addr_en) {
        I3Cx->SLAVE_ADDRESS1 = ((init->slave_info1.slave_addr_en << I3C_SLAVE_ADDRESS1_EN_OFS) |
                                (init->slave_info1.slave_addr_mask << I3C_SLAVE_ADDRESS1_MASK_OFS) |
                                (init->slave_info1.slave_addr << I3C_SLAVE_ADDRESS1_NUM_OFS));
    }
    if (ENABLE == init->slave_info2.slave_addr_en) {
        I3Cx->SLAVE_ADDRESS2 = ((init->slave_info2.slave_addr_en << I3C_SLAVE_ADDRESS2_EN_OFS) |
                                (init->slave_info2.slave_addr_mask << I3C_SLAVE_ADDRESS2_MASK_OFS) |
                                (init->slave_info2.slave_addr << I3C_SLAVE_ADDRESS2_NUM_OFS));
    }

    i3c_scl_pull_en(I3Cx, init->scl_pull);
    i3c_sda_pull_en(I3Cx, init->sda_pull);

    if (ENABLE == init->dma_mode) {
        i3c_dma_cfg(I3Cx, ENABLE);
    }
    i3c_dma_tx_date_size(I3Cx, init->dma_txdata_size);
    i3c_dma_rx_date_size(I3Cx, init->dma_rxdata_size);
}

/**
  * @brief I3C set rx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param rx_size i3c rx fifo watermark count
  */
void i3c_set_rx_fifo_wm_cnt(I3C_TypeDef *I3Cx, uint8_t rx_size)
{
    I3Cx->RXFIFO_WM = rx_size;
}

/**
  * @brief I3C get rx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return rx_size
  */
uint8_t i3c_get_rx_fifo_wm_cnt(I3C_TypeDef *I3Cx)
{
    uint8_t rx_size = 0;
    rx_size = I3Cx->RXFIFO_WM;
    return rx_size;
}

/**
  * @brief I3C set tx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param tx_size i3c tx fifo watermark count
  */
void i3c_set_tx_fifo_wm_cnt(I3C_TypeDef *I3Cx, uint8_t tx_size)
{
    I3Cx->TXFIFO_WM = tx_size;
}

/**
  * @brief I3C get tx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return tx_size
  */
uint8_t i3c_get_tx_fifo_wm_cnt(I3C_TypeDef *I3Cx)
{
    uint8_t tx_size = 0;
    tx_size = I3Cx->TXFIFO_WM;
    return tx_size;
}

/**
  * @brief I3C send slave addr
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param addr slave addr without r/w bit
  * @param dir
  *     \arg I3C_DIR_WRITE
  *     \arg I3C_DIR_READ
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 send slave addr timeout
  */
int8_t i3c_send_slave_addr(I3C_TypeDef *I3Cx, uint8_t addr, I3C_DIRTypedef dir, uint32_t timeout)
{
    uint8_t send_data = (addr << 1) | dir;
    switch (s_i3c_restart_flag) {
        case I3C_START:
            /* send dev_addr before start_cmd */
            I3Cx->TXDATA = send_data;
            /* send a start condition to I3C bus */
            i3c_start(I3Cx);
            break;
        case I3C_RESTART:
            /* send a start condition to I3C bus */
            i3c_restart(I3Cx);
            /* send dev_addr after start_cmd */
            I3Cx->TXDATA = send_data;
            s_i3c_restart_flag = I3C_START;
            break;
        default:
            break;
    }

    i3c_write_en(I3Cx);
    while (!i3c_get_status(I3Cx, I3C_STATUS_MASTER_STATE_WRITE)) {
        if (!timeout--) {
            return -1;
        }
    }
    /* wait for dev addr send over */
    while (i3c_get_status(I3Cx, I3C_STATUS_MASTER_STATE_WRITE)) {}

    return 0;
}

/**
  * @brief I3C write data to slave
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data write data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 write data timeout
  */
int8_t i3c_write(I3C_TypeDef *I3Cx, uint8_t data, uint32_t timeout)
{
    I3Cx->TXDATA = data;
    if (I3Cx->SETUP & I3C_SETUP_ROLE_MODE_SLAVE) {
        /* Slave mode */
        while (!i3c_get_status(I3Cx, I3C_STATUS_TXFIFO_EMPTY)) {
            if (!timeout--) {
                return -1;
            }
        }
    } else {
        /* Master mode */
        while (i3c_get_status(I3Cx, I3C_STATUS_TXFIFO_FULL)) {
            if (!timeout--) {
                return -1;
            }
        }
    }
    return 0;
}

/**
  * @brief I3C write data to slave one by one
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data write data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 write data timeout
  */
int8_t i3c_write_done(I3C_TypeDef *I3Cx, uint8_t data, uint32_t timeout)
{
    /* wait controller exit from ack stage*/
    while (I3C_CHECK_MST_STATE(I3Cx, I3C_STATUS_MASTER_STATE_ACK));

    i3c_set_tx_size(I3Cx, 1);
    I3Cx->TXDATA = data;
    i3c_write_en(I3Cx);
    /* wait for dev addr send over */
    while (!i3c_get_status(I3Cx, I3C_STATUS_EOT)) {
        if (!timeout--) {
            return -1;
        }
    }
    i3c_status_clear(I3Cx, I3C_STATUS_EOT);
    return 0;
}

/**
  * @brief I3C read data from slave
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data read data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 read data timeout
  */
uint8_t i3c_read(I3C_TypeDef *I3Cx, uint8_t *data, uint32_t timeout)
{
    if (I3Cx->SETUP & I3C_SETUP_ROLE_MODE_SLAVE) {
        /* Slave mode */
        while (!i3c_get_status(I3Cx, I3C_STATUS_SLAVE_TRANSMIT)) {
            if (!timeout--) {
                return -1;
            }
        }
    } else {
        /* Master mode */
        while (i3c_get_status(I3Cx, I3C_STATUS_RXFIFO_EMPTY)) {
            if (!timeout--) {
                return -1;
            }
        }
    }
    *data = I3Cx->RXDATA;
    return 0;
}

/* ---------------------------------------------------- TEST API ---------------------------------------------------- */
/**
  * @brief this api for master receive slave send test case
  * @param I3Cx_m master i3c
  * @param I3Cx_s slave i3c
  * @param slave_addr slave i3c slave addr
  * @param send slave i3c need to send data
  * @param recv master i3c receive data
  * @param len data length, len(send) == len(recv)
  */
void i3c_master_recv_slave_send_one_by_one(I3C_TypeDef *I3Cx_m,
                                           I3C_TypeDef *I3Cx_s,
                                           uint8_t slave_addr,
                                           uint8_t *send,
                                           uint8_t *recv,
                                           uint32_t len)
{
    /* send slave address to I3C bus */
    i3c_send_slave_addr(I3Cx_m, slave_addr, I3C_DIR_READ, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i3c_get_status(I3Cx_s, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_s,I3C_STATUS_ADDR_MATCH );
    while (!i3c_get_status(I3Cx_m, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_m,I3C_STATUS_ADDR_MATCH );
    /* enable ack and read_en */
    i3c_ack(I3Cx_m, ENABLE);
    i3c_read_en(I3Cx_m);
    for (int i = 0; i < len; i++) {
        if (i == len-1) {
            i3c_ack(I3Cx_m, DISABLE);
            i3c_stop(I3Cx_m);
        }
        /* send a data byte */
        I3Cx_s->TXDATA = send[i];
        /* wait slave send over and master recv complete */
        while (!i3c_get_status(I3Cx_s, I3C_STATUS_TXFIFO_EMPTY)) {}
        while (!i3c_get_status(I3Cx_m,I3C_STATUS_BYTE_DONE)) {}
        /* read a data from I3C_DATA */
        recv[i] = I3Cx_m->RXDATA;
    }
    /* send a stop condition to I3C bus */

    i3c_wait_stop_over(I3Cx_m);
}

/**
  * @brief this api for master send slave receive test case
  * @param I3Cx_m master i3c
  * @param I3Cx_s slave i3c
  * @param slave_addr slave i3c slave addr
  * @param send master i3c need to send data
  * @param recv slave i3c receive data
  * @param len data length, len(send) == len(recv)
  */
void i3c_master_send_slave_recv_one_by_one(I3C_TypeDef *I3Cx_m,
                                           I3C_TypeDef *I3Cx_s,
                                           uint8_t slave_addr,
                                           uint8_t *send,
                                           uint8_t *recv,
                                           uint32_t len)
{
    uint32_t addr;
    while (i3c_get_status(I3Cx_m, I3C_STATUS_BUSY)) {}
    /* send slave address to I3C bus */
    i3c_send_slave_addr(I3Cx_m, slave_addr, I3C_DIR_WRITE, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i3c_get_status(I3Cx_s, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_s, I3C_STATUS_ADDR_MATCH);
    while (!i3c_get_status(I3Cx_m, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_m,I3C_STATUS_ADDR_MATCH );

    /* master enable write */
    i3c_write_en(I3Cx_m);
    for (int i = 0; i < len; i++) {
        /* send a data byte */
        I3Cx_m->TXDATA = send[i];

        while (i3c_get_status(I3Cx_s, I3C_STATUS_RXFIFO_EMPTY)) {}
        /* read a data from I3C_DATA */
        recv[i] = I3Cx_s->RXDATA;
    }
    /* send a stop condition to I3C bus */
    i3c_stop(I3Cx_m);
    i3c_wait_stop_over(I3Cx_m);
}

/**
  * @brief this api for master receive slave send test in 10bit mode
  * @param I3Cx_m master i3c
  * @param I3Cx_s slave i3c
  * @param slave_addr slave i3c slave addr
  * @param send master i3c need to send data
  * @param recv slave i3c receive data
  * @param len data length, len(send) == len(recv)
  */
void i3c_master_recv_slave_send_10bit(I3C_TypeDef *I3Cx_m,
                                      I3C_TypeDef *I3Cx_s,
                                      uint16_t slave_addr,
                                      uint8_t *send,
                                      uint8_t *recv,
                                      uint32_t len)
{
    i3c_ack(I3Cx_m, DISABLE);

    /* send first slave address to I3C bus */
    i3c_send_slave_addr(I3Cx_m, ADDR_10BIT_1ST(slave_addr), I3C_DIR_WRITE, 0xFFFFFFFF);
    /* wait until I3C recv ack */
    while (!i3c_get_status(I3Cx_s, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_s, I3C_STATUS_ADDR_MATCH);
    while (!i3c_get_status(I3Cx_m, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_m, I3C_STATUS_ADDR_MATCH);

    /* send second slave address to I3C bus */
    i3c_write_done(I3Cx_m, ADDR_10BIT_2ND(slave_addr), 0xFFFFFFFF);
    while (i3c_get_status(I3Cx_m, I3C_STATUS_NACK)) {}

    /* send first slave address to I3C bus */
    i3c_restart_cmd();
    i3c_send_slave_addr(I3Cx_m, ADDR_10BIT_1ST(slave_addr), I3C_DIR_READ, 0xFFFFFFFF);
    /* wait until I3C recv ack */
    while (!i3c_get_status(I3Cx_s, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_s, I3C_STATUS_ADDR_MATCH);
    while (!i3c_get_status(I3Cx_m, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_m, I3C_STATUS_ADDR_MATCH);

    i3c_ack(I3Cx_m, ENABLE);
    i3c_read_en(I3Cx_m);
    for (int i = 0; i < len; i++) {
        if (i == len-1) {
            i3c_ack(I3Cx_m, DISABLE);
            i3c_stop(I3Cx_m);
        }
        /* send a data byte */
        I3Cx_s->TXDATA = send[i];
        /* wait slave send over and master recv complete */
        while (!i3c_get_status(I3Cx_s, I3C_STATUS_TXFIFO_EMPTY)) {}
        while (!i3c_get_status(I3Cx_m,I3C_STATUS_BYTE_DONE)) {}
        /* read a data from I3C_DATA */
        recv[i] = I3Cx_m->RXDATA;
    }
    i3c_wait_stop_over(I3Cx_m);
}

/**
  * @brief this api for master send slave receive test in 10bit mode
  * @param I3Cx_m master i3c
  * @param I3Cx_s slave i3c
  * @param slave_addr slave i3c slave addr
  * @param send master i3c need to send data
  * @param recv slave i3c receive data
  * @param len data length, len(send) == len(recv)
  */
void i3c_master_send_slave_recv_10bit(I3C_TypeDef *I3Cx_m,
                                      I3C_TypeDef *I3Cx_s,
                                      uint16_t slave_addr,
                                      uint8_t *send,
                                      uint8_t *recv,
                                      uint32_t len)
{
    uint32_t addr;
    while (i3c_get_status(I3Cx_m, I3C_STATUS_BUSY)) {}

    /* send first slave address to I3C bus */
    i3c_send_slave_addr(I3Cx_m, ADDR_10BIT_1ST(slave_addr), I3C_DIR_WRITE, 0xFFFFFFFF);
    /* wait for addr match */
    while (!i3c_get_status(I3Cx_s, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_s, I3C_STATUS_ADDR_MATCH);
    while (!i3c_get_status(I3Cx_m, I3C_STATUS_ADDR_MATCH)) {}
    i3c_status_clear(I3Cx_m,I3C_STATUS_ADDR_MATCH );

    /* send second slave address to I3C bus */
    i3c_write_done(I3Cx_m, ADDR_10BIT_2ND(slave_addr), 0xFFFFFFFF);
    while (i3c_get_status(I3Cx_m, I3C_STATUS_NACK)) {}

    /* master enable write */
    i3c_write_en(I3Cx_m);
    for (int i = 0; i < len; i++) {
        /* send a data byte */
        I3Cx_m->TXDATA = send[i];
        while (!i3c_get_status(I3Cx_m,I3C_STATUS_BYTE_DONE)) {}
        while (i3c_get_status(I3Cx_s, I3C_STATUS_RXFIFO_EMPTY)) {}
        /* read a data from I3C_DATA */
        recv[i] = I3Cx_s->RXDATA;

    }
    /* send a stop condition to I3C bus */
    i3c_stop(I3Cx_m);
    i3c_wait_stop_over(I3Cx_m);
}

/* -------------------------------------------------- PRIVATE API --------------------------------------------------- */
/**
  * @brief I3C slave addr config
  *
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param init pointer to a I3C_InitTypeDef structure that
  *         contains the configuration information for the specified I3C peripheral.
  */
static inline void i3c_slave_addr_cfg(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init)
{
    if (ENABLE == init->slave_info1.slave_addr_en) {
        I3Cx->SLAVE_ADDRESS1 = ((init->slave_info1.slave_addr_en << I3C_SLAVE_ADDRESS1_EN_OFS) |
                                (init->slave_info1.slave_addr_mask << I3C_SLAVE_ADDRESS1_MASK_OFS) |
                                (init->slave_info1.slave_addr << I3C_SLAVE_ADDRESS1_NUM_OFS));
    }
    if (ENABLE == init->slave_info2.slave_addr_en) {
        I3Cx->SLAVE_ADDRESS2 = ((init->slave_info2.slave_addr_en << I3C_SLAVE_ADDRESS2_EN_OFS) |
                                (init->slave_info2.slave_addr_mask << I3C_SLAVE_ADDRESS2_MASK_OFS) |
                                (init->slave_info2.slave_addr << I3C_SLAVE_ADDRESS2_NUM_OFS));
    }
}

/**
  * @brief I3C core mode enable/disable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void i3c_control_en(I3C_TypeDef *I3Cx, ControlStatus status)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_ENABLE);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_ENABLE))) ;

        I3Cx->SETUP = reg;

    }

    }

/**
  * @brief I3C SCL io pull enable/disable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void i3c_scl_pull_en(I3C_TypeDef *I3Cx, ControlStatus status)
{

    uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_SCL_PULLUP_ENABLE);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_SCL_PULLUP_ENABLE))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief I3C SDA io pull enable/disable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void i3c_sda_pull_en(I3C_TypeDef *I3Cx, ControlStatus status)
{
    uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_SDA_PULLUP_ENABLE);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_SDA_PULLUP_ENABLE))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief I3C auto end mode cfg
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void i3c_auto_end_en(I3C_TypeDef *I3Cx, ControlStatus status)
{
        uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_AUTO_END);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_AUTO_END))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief I3C 10bit addr mode enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
static inline void i3c_10_bit_addr_en(I3C_TypeDef *I3Cx, ControlStatus status)
{

        uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_10BIT_ADDR_ENABLE);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_10BIT_ADDR_ENABLE))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief I3C master mode
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param mode I3C role mode
  */
static inline void i3c_role_cfg(I3C_TypeDef *I3Cx, I3C_ModeTypedef mode)
{
    switch (mode) {
        case I3C_MASTER_MODE:
            I3Cx->SETUP |= I3C_SETUP_ROLE_MODE_MASTER;
            break;
        case I3C_SLAVE_MODE:
            I3Cx->SETUP |= I3C_SETUP_ROLE_MODE_SLAVE;
            break;
        default:

            break;
    }
}

/**
  * @brief I3C mode enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_mode_en(I3C_TypeDef *I3Cx, ControlStatus status)
{

     uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_MODE_ENABLE);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_MODE_ENABLE))) ;

        I3Cx->SETUP = reg;

    }
}

/* ---------------------------------------------------- udma API ---------------------------------------------------- */

/**
  * @brief  Initializes the UDMA enqueue channel.
  * @param  I3Cx: where x can be to select the I3C peripheral.
  * @param  Addr: channel UDMA transfer address of associated buffer.
  * @param  Size: channel UDMA transfer size of buffer.
  * @param  Config:  channel UDMA transfer configuration.
  * @param  Channel: Channel of the UDMA Request sources.
  *  This parameter can be one of the following values:
  *     \arg RX_CHANNEL
  *     \arg TX_CHANNEL
  *     \arg COMMAND_CHANNEL
  */
void i3c_udma_enqueue_channel(I3C_TypeDef *I3Cx, uint32_t *Addr, uint32_t Size, uint32_t Config, uint32_t Channel)
{
    /* Check the parameters */

    switch (Channel) {

        case (RX_CHANNEL):
            I3Cx->RX_SADDR = CAL_ADDR_LO(Addr);
            I3Cx->RX_SADDR_HI = CAL_ADDR_HI(Addr);
            I3Cx->RX_SIZE = Size;
            I3Cx->RX_CFG = Config;
            break;

        case (TX_CHANNEL):
            I3Cx->TX_SADDR = CAL_ADDR_LO(Addr);
            I3Cx->TX_SADDR_HI = CAL_ADDR_HI(Addr);
            I3Cx->TX_SIZE = Size;
            I3Cx->TX_CFG = Config;
            break;

        case (COMMAND_CHANNEL):
            I3Cx->CMD_SADDR = CAL_ADDR_LO(Addr);
            I3Cx->CMD_SADDR_HI = CAL_ADDR_HI(Addr);
            I3Cx->CMD_SIZE = Size;
            I3Cx->CMD_CFG = Config;
            break;
        default:
            break;
    }
}

/**
  * @brief I3C dma mode enable/disable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_dma_cfg(I3C_TypeDef *I3Cx, ControlStatus status)
{

        uint32_t reg = 0;
    reg = I3Cx->SETUP;

    if (ENABLE == status) {
        reg &= (~(I3C_SETUP_START|I3C_SETUP_STOP));
        I3Cx->SETUP = (reg | I3C_SETUP_WORK_MODE_DMA);
    } else {
        reg &= (~((I3C_SETUP_START)| (I3C_SETUP_WORK_MODE_DMA))) ;

        I3Cx->SETUP = reg;

    }
}

/**
  * @brief DMA tx data size config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param size tx data size
  */
void i3c_dma_tx_date_size(I3C_TypeDef *I3Cx, I3C_DmaDataSizeTypedef size)
{
    I3Cx->DMA_TX_DATASIZE = size;
}

/**
  * @brief DMA rx data size config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param size rx data size
  */
void i3c_dma_rx_date_size(I3C_TypeDef *I3Cx, I3C_DmaDataSizeTypedef size)
{
    I3Cx->DMA_RX_DATASIZE = size;
}

/**
  * @brief I3C master write DMA
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param slave_addr slave address
  * @param data write data
  * @param bytes write data bytes
  */
void i3c_master_write_bytes_dma(I3C_TypeDef *I3Cx, uint8_t slave_addr, uint8_t *data, uint32_t bytes)
{
    uint32_t dma_cmd[8] = {0};
    dma_cmd[0] = I3C_CMD_START;
    dma_cmd[1] = I3C_CMD_WRB((I3C_CMD_SLV_ADDR << 1) | I3C_DIR_WRITE);
    dma_cmd[2] = I3C_CMD_START;
    dma_cmd[3] = I3C_CMD_WRB((slave_addr << 1) | I3C_DIR_WRITE);
    dma_cmd[4] = I3C_CMD_RPT(bytes);
    dma_cmd[5] = I3C_CMD_WR_9BIT;
    dma_cmd[6] = I3C_CMD_STOP;
    dma_cmd[7] = I3C_CMD_EOT;
    i3c_udma_enqueue_channel(I3Cx, (uint32_t*)data, bytes, I3C_DMA_ENABLE, TX_CHANNEL);
    i3c_udma_enqueue_channel(I3Cx, (uint32_t*)dma_cmd, sizeof(dma_cmd), I3C_DMA_ENABLE, COMMAND_CHANNEL);
    while (0 == i3c_get_int_status(I3Cx, I3C_DMA_CMD_LOAD_STATUS));
    i3c_int_status_clear(I3Cx, I3C_DMA_CMD_LOAD_INT);
    while (0 == i3c_get_int_status(I3Cx, I3C_DMA_TX_LOAD_STATUS));
    i3c_int_status_clear(I3Cx, I3C_DMA_TX_LOAD_INT);
    while (i3c_get_int_status(I3Cx, I3C_DMA_MODE_STATUS)) {}
}

/**
  * @brief I3C master read DMA
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param slave_addr slave address
  * @param data read data
  * @param bytes read data bytes
  */
void i3c_master_read_bytes_dma(I3C_TypeDef *I3Cx, uint8_t slave_addr, uint8_t *data, uint32_t bytes)
{
    uint32_t dma_cmd[9] = {0};
    uint32_t dma_cmd_len;
    dma_cmd[0] = I3C_CMD_START;
    dma_cmd[1] = I3C_CMD_WRB((I3C_CMD_SLV_ADDR << 1) | I3C_DIR_WRITE);
    dma_cmd[2] = I3C_CMD_START;
    dma_cmd[3] = I3C_CMD_WRB((slave_addr << 1) | I3C_DIR_READ);
    if (bytes > 1) {
        dma_cmd[4] = I3C_CMD_RPT(bytes - 1);
        dma_cmd[5] = I3C_CMD_RD_NACK;
        dma_cmd[6] = I3C_CMD_RD_ACK;
        dma_cmd[7] = I3C_CMD_STOP;
        dma_cmd[8] = I3C_CMD_EOT;
        dma_cmd_len = 9;
    } else {
        dma_cmd[4] = I3C_CMD_RD_ACK;
        dma_cmd[5] = I3C_CMD_STOP;
        dma_cmd[6] = I3C_CMD_EOT;
        dma_cmd_len = 7;
    }
    i3c_udma_enqueue_channel(I3Cx, (uint32_t*)data, bytes, I3C_DMA_ENABLE, RX_CHANNEL);
    i3c_udma_enqueue_channel(I3Cx, (uint32_t*)dma_cmd, sizeof(uint32_t) * dma_cmd_len, I3C_DMA_ENABLE, COMMAND_CHANNEL);
    while (0 == i3c_get_int_status(I3Cx, I3C_DMA_CMD_LOAD_STATUS));
    i3c_int_status_clear(I3Cx, I3C_DMA_CMD_LOAD_INT);
    while (0 == i3c_get_int_status(I3Cx, I3C_DMA_RX_LOAD_STATUS));
    i3c_int_status_clear(I3Cx, I3C_DMA_RX_LOAD_INT);
    while (i3c_get_int_status(I3Cx, I3C_DMA_MODE_STATUS)) {}
}

/**
  * @brief  Clears the status of I3C channel in udma mode.
  * @param  I3Cx: where x can be 0, 1 to select the I3C peripheral.
  * @param  Channel: Channel of the DMA Request sources.
  *                  This parameter can be: COMMAND_CHANNEL,TX_CHANNEL or RX_CHANNEL.
  */
void i3c_udma_clear_channel(I3C_TypeDef *I3Cx, uint32_t Channel)
{
    switch (Channel) {
        case COMMAND_CHANNEL:
            I3Cx->CMD_CFG = I3C_DMA_CLEAR;
            break;
        case RX_CHANNEL:
            I3Cx->RX_CFG = I3C_DMA_CLEAR;
            break;
        case TX_CHANNEL:
            I3Cx->TX_CFG = I3C_DMA_CLEAR;
            break;
        default :
            break;
    }
}
