/**
  * Copyright (c) 2019 Nuclei Limited. All rights reserved.
  *
  * SPDX-License-Identifier: Apache-2.0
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
 * @file     t0_i3c.h
 * @brief    This file contains all the function prototypes for the I3C firmware
 */

#include "t0.h"

#ifndef T0_I3C_H
#define T0_I3C_H

#ifdef __cplusplus
extern "C" {
#endif

/* macro define for 10bit mode */
#define ADDR_10BIT_HIGH_MASK               0x300
#define ADDR_10BIT_LOW_MASK                0xFF
#define ADDR_FIX                           0x78

#define ADDR_10BIT_1ST(x)   ({  \
                            typeof(x) _x = (x); \
                            ((_x & ADDR_10BIT_HIGH_MASK) >> 8 | ADDR_FIX);})

#define ADDR_10BIT_2ND(x)   ({  \
                              typeof(x) _x = (x); \
                              _x & ADDR_10BIT_LOW_MASK;})

/* for general address call */
#define ADDR_GENERAL_ADDR1ST               0x00
#define ADDR_GENERAL_RSTCMD                0x06

#define I3C_CMD_START                      (0x00000000)                 /*!< I3C DMA CMD:I3C Start of Transfer
                                                                             command */
#define I3C_CMD_STOP                       (0x10000000)                 /*!< I3C DMA CMD:I3C End of Transfer command */
#define I3C_CMD_RD_ACK                     (0x20000000)                 /*!< I3C DMA CMD:I3C receive data and
                                                                             acknowledge command */
#define I3C_CMD_RD_NACK                    (0x30000000)                 /*!< I3C DMA CMD:I3C receive data and not
                                                                             acknowledge command */
#define I3C_CMD_WR                         (0x40000000)                 /*!< I3C DMA CMD:I3C send data and wait
                                                                             acknowledge command */
#define I3C_CMD_WAIT(icb_clk_num)          (0x50000000 | (icb_clk_num & 0xFF)) /*!< I3C DMA CMD:I3C wait dummy cycles
                                                                                    command */
#define I3C_CMD_RPT(rpeat_num)             (0x60000000 | (rpeat_num & 0xFFFF)) /*!< I3C DMA CMD:I3C next command
                                                                                    repeat command */
#define I3C_CMD_CFG(clk_div)               (0x70000000 | (clk_div & 0xFFFF)) /*!< I3C DMA CMD:I3C configuration
                                                                                  command */
#define I3C_CMD_WAIT_EV(event)             (0x08000000 | (event & 0xF)) /*!< I3C DMA CMD:I3C wait uDMA external event
                                                                             command */
#define I3C_CMD_WRB(data)                  (0x38000000 | (data & 0xFF)) /*!< I3C DMA CMD:I3C write byte command */
#define I3C_CMD_EOT                        (0x48000000)                 /*!< I3C DMA CMD:Signal end of transfer */
#define I3C_CMD_WR_9BIT                    (0x68000000)                 /*!< I3C DMA CMD:I3C write byte command + T */

#define I3C_CMD_SLV_ADDR                   (0x7E)

/**
  * @brief  I3C return status Define
  */
typedef enum {
    I3C_OK            = 0,
    I3C_FAIL          = 1
} I3C_StateTypedef;

/**
  * @brief  I3C Speed Define
  */
typedef enum {
    I3C_SPEED_100K    = 0,
    I3C_SPEED_400K    = 1,
    I3C_SPEED_1M      = 2,
    I3C_SPEED_4M      = 3,
    I3C_SPEED_MAX
} I3C_SpeedTypedef;

/**
  * @brief  System clk Define
  */
typedef enum {
    I3C_SYS_CLK_8M    = 0,
    I3C_SYS_CLK_16M   = 1,
    I3C_SYS_CLK_32M   = 2,
    I3C_SYS_CLK_100M  = 3,
    I3C_SYS_CLK_MAX
} I3C_SysClkTypedef;

/**
  * @brief  I3C Data Direction Define
  */
typedef enum {
    I3C_DIR_WRITE                       = 0, /*!< I3C Write Flag */
    I3C_DIR_READ                        = 1, /*!< I3C Read Flag */
} I3C_DIRTypedef;

/**
  * @brief  I3C Role Define
  */
typedef enum {
    I3C_MASTER_MODE                     = 0, /*!< I3C Master mode */
    I3C_SLAVE_MODE                      = 1, /*!< I3C Slave mode */
} I3C_RoleTypedef;

/**
  * @brief  I3C Mode Define
  */
typedef enum {
    I3C_MODE_I3C                     = 0, /*!< I3C mode */
    I3C_MODE_I2C                     = 1, /*!< I2C mode */
} I3C_ModeTypedef;

/**
  * @brief  I3C Interrupt Define
  */
typedef enum {
    I3C_EOT_INT                  = 0x1 << 0, /*!< last transfer interrupt */
    I3C_ARB_LOST_INT             = 0x1 << 1, /*!< atribtion lost interrupt */
    I3C_TXE_INT                  = 0x1 << 2, /*!< tx empty interrupt */
    I3C_RXF_INT                  = 0x1 << 3, /*!< rx full interrupt */
    I3C_TIMEOUT_INT              = 0x1 << 4, /*!< time out interrupt */
    I3C_SIR_INT                  = 0x1 << 5, /*!< sir ibi interrupt */
    I3C_DMA_CMD_LOAD_INT         = 0x1 << 6, /*!< dma cmd load interrupt */
    I3C_DMA_RX_LOAD_INT          = 0x1 << 7, /*!< dma rx load interrupt */
    I3C_DMA_TX_LOAD_INT          = 0x1 << 8, /*!< dma tx load interrupt */
} I3C_IntTypedef;

/**
  * @brief  I3C Time Cfg Struct Define
  */
typedef struct {
    uint16_t presc;
    uint16_t start_setup_time;
    uint16_t start_hold_time;
    uint16_t sda_setup_time;
    uint16_t sda_hold_time;
    uint16_t scl_high_period;
    uint16_t scl_low_period;
    uint16_t stop_setup_time;
    uint16_t bus_free_time;
} I3C_TimeCfgTypedef;

/**
  * @brief  I3C Slave Addr Struct Define
  */
typedef struct {
    uint16_t slave_addr;
    uint16_t slave_addr_mask;
    ControlStatus slave_addr_en;
} I3C_SlvAddrTypedef;

/**
  * @brief  I3C Status Flag Define
  */
typedef enum {
    I3C_BUSY_STATUS             = 0x1 << 0,  /*!< I3C bus busy status flag */
    I3C_ARB_LOST_STATUS         = 0x1 << 1,  /*!< I3C arbitration lost status flag */
    I3C_ACK_STATUS              = 0x1 << 2,  /*!< Status of I3C ack flag in transfer */
    I3C_EOT_STATUS              = 0x1 << 3,  /*!< end of transfer */
    I3C_BYTE_ON_GOING_STATUS    = 0x1 << 4,  /*!< byte transmit/reciver finish */
    I3C_TIMEOUT_STATUS          = 0x1 << 5,  /*!< TIMEOUT: Timeout error */
    I3C_SLAVE_SIR_REQ_STATUS    = 0x1 << 6,  /*!< Slave interrupt request */
    I3C_SLAVE_HJR_REQ_STATUS    = 0x1 << 7,  /*!< Slave hot join request */
    I3C_SLAVE_SMR_REQ_STATUS    = 0x1 << 8,  /*!< Secondary master request */
    I3C_SLAVE_WRITED_STATUS     = 0x1 << 9,  /*!< I3C write flag in slave mode */
    I3C_SLAVE_READED_STATUS     = 0x1 << 10, /*!< I3C read flag in slave mode */
    I3C_SLAVE_TXE_STATUS        = 0x1 << 11, /*!< Data register empty (slave in transmitter mode) */
    I3C_TXE_STATUS              = 0x1 << 12, /*!< txfifo empty flag */
    I3C_TXF_STATUS              = 0x1 << 13, /*!< txfifo full flag */
    I3C_SLAVE_RXF_STATUS        = 0x1 << 14, /*!< Data register full (slave in receiver mode) */
    I3C_RXE_STATUS              = 0x1 << 15, /*!< rxfifo empty flag */
    I3C_RXF_STATUS              = 0x1 << 16, /*!< rxfifo full flag */
    I3C_BUS_CONFICT_STATUS      = 0x1 << 17, /*!< SDA bus conflict in i3c mode, that is master and slave dirve SDA
                                                  line at the same time */
    I3C_CMD_TX_CFG_EN_STATUS    = 0x1 << 18, /*!< Indicating channel status, asserted after cmd_tx_cfg_en_ctrl is
                                                  programmed, de-asserted when the transfer is done or stopped by
                                                  cmd_tx_cfg_en_clr */
    I3C_DATA_TX_CFG_EN_STATUS   = 0x1 << 19, /*!< Indicating channel status, asserted after cmd_tx_cfg_en_ctrl is
                                                  programmed, de-asserted when the transfer is done or stopped by
                                                  cmd_tx_cfg_en_clr */
    I3C_DATA_RX_CFG_EN_STATUS   = 0x1 << 20, /*!< Indicating channel status, asserted after data_rx_cfg_en_ctrl is
                                                  programmed, de-asserted when the transfer is done or stopped by
                                                  data_rx_cfg_en_clr */
    I3C_DMA_MODE_STATUS         = 0x1 << 21, /*!< indicate the i3c is worked in dma mode */
    I3C_DMA_CMD_LOAD_STATUS     = 0x1 << 22, /*!< dma cmd channel load status */
    I3C_DMA_RX_LOAD_STATUS      = 0x1 << 23, /*!< dma rx channel load status */
    I3C_DMA_TX_LOAD_STATUS      = 0x1 << 24, /*!< dma tx channel load status */
} I3C_StatusTypedef;

/**
  * @brief  I3C Dma Config Define
  */
typedef enum {
    I3C_DMA_CONTINUE             = 0x1 << 0, /*!< I3C DMA Continue Config */
    I3C_DMA_ENABLE               = 0x1 << 1, /*!< I3C DMA Enable Config */
    I3C_DMA_PENDING              = 0x1 << 2, /*!< I3C DMA Pending Config */
    I3C_DMA_CLEAR                = 0x1 << 3, /*!< I3C DMA Clear Config */
} I3C_DmaTypedef;
/**
  * @brief  I3C Dma Data Size Define
  */
typedef enum {
    I3C_DMA_DATA_SIZE_BYTE       = 0x0, /*!< I3C DMA Data Size Byte */
    I3C_DMA_DATA_SIZE_WORD       = 0x2, /*!< I3C DMA Data Size Word */
} I3C_DmaDataSizeTypedef;

/**
  * @brief  I3C Init Struct Define
  */
typedef struct
{
    uint8_t speed;                      /*!< I3C speed config */
    I3C_RoleTypedef role;               /*!< I3C role config */
    I3C_ModeTypedef mode;               /*!< I3C mode config */
    ControlStatus time_cfg;             /*!< I3C auto_end en */
    ControlStatus auto_end;             /*!< I3C auto_end en */
    ControlStatus scl_pull;             /*!< SCL line pull up */
    ControlStatus sda_pull;             /*!< SDA line pull up */
    ControlStatus dma_mode;             /*!< dma mode config */
    ControlStatus addr_10bit;           /*!< 10bit_addr config */

    I3C_SlvAddrTypedef slave_info1;     /*!< Slave addr1 config */
    I3C_SlvAddrTypedef slave_info2;
    I3C_TimeCfgTypedef timecfg;             /*!< i3c time cfg struct */
    I3C_DmaDataSizeTypedef dma_txdata_size; /*!< dma txdata size */
    I3C_DmaDataSizeTypedef dma_rxdata_size; /*!< dma rxdata size */
} I3C_InitTypeDef;

#define I3C_STATUS_OFFSET                  0x24  /*!< I2C status register */
#define I3C_TIMING_OFFSET                  0x28  /*!< Timing prescaler */
#define I3C_SETUP_OFFSET                   0x2c  /*!< I2C setup configure register */
#define I3C_TXDATA_OFFSET                  0x30  /*!< Transmit data register */
#define I3C_RXDATA_OFFSET                  0x34  /*!< Receive data register */
#define I3C_INT_IE_OFFSET                  0x38  /*!< Interrupt enable register */
#define I3C_SLAVE_ADDRESS1_OFFSET          0x3c  /*!< Slave address */
#define I3C_SLAVE_ADDRESS2_OFFSET          0x44  /*!< Slave address */
#define I3C_TIME_OUT_OFFSET                0x48  /*!< SCL time out number */
#define I3C_PID_LOW_OFFSET                 0x4c  /*!< Slave's provisional ID[31:0] */
#define I3C_PID_HIGH_OFFSET                0x50  /*!< Slave's provisional ID[47:32] */
#define I3C_MASTER_BCR_OFFSET              0x54  /*!< I3C Master Bus Characteristics Register */
#define I3C_MASTER_DCR_OFFSET              0x58  /*!< I3C Master Device Characteristics Register */
#define I3C_TSCO_OFFSET                    0x5c  /*!< I3C set up timing */
#define I3C_DMA_RX_DATASIZE_OFFSET         0x64  /*!< The datasize of dma rx channel */
#define I3C_DMA_TX_DATASIZE_OFFSET         0x68  /*!< The datasize of dma tx channe */
#define I3C_TXFIFO_WM_OFFSET               0x7c  /*!< The TXFIFO watermark level */
#define I3C_RXFIFO_WM_OFFSET               0x80  /*!< The RXFIFO watermark level */
#define I3C_DEBUG_OFFSET                   0x98  /*!< The I2C internal signal for systerm debug */
#define I3C_IP_VERSION_OFFSET              0x9c  /*!< The IP Version of I2C-Controller */
#define I3C_START_SETUP_TIME_OFFSET        0xa0  /*!< The START setup time */
#define I3C_START_HOLD_TIME_OFFSET         0xa4  /*!< The START hold time */
#define I3C_SDA_SETUP_TIME_OFFSET          0xa8  /*!< The SDA setup time */
#define I3C_SDA_HOLD_TIME_OFFSET           0xac  /*!< The SDA hold time */
#define I3C_SCL_HIGH_PERIOD_OFFSET         0xb0  /*!< SCL high period (master mode) */
#define I3C_SCL_LOW_PERIOD_OFFSET          0xb4  /*!< SCL low period (master mode) */
#define I3C_STOP_SETUP_TIME_OFFSET         0xb8  /*!< The STOP setup time */
#define I3C_BUS_FREE_TIME_OFFSET           0xbc  /*!< The bus free time between a STOP and START condition */
#define I3C_RX_SADDR_OFFSET                0xc0  /*!< RX buffer base address */
#define I3C_RX_SADDR_HI_OFFSET             0xc4  /*!< RX buffer high base address */
#define I3C_RX_SIZE_OFFSET                 0xc8  /*!< RX buffer size bitfield in bytes */
#define I3C_RX_CFG_OFFSET                  0xcc  /*!< RX channel configuration */
#define I3C_TX_SADDR_OFFSET                0xd0  /*!< TX buffer base address */
#define I3C_TX_SADDR_HI_OFFSET             0xd4  /*!< TX buffer high base address */
#define I3C_TX_SIZE_OFFSET                 0xd8  /*!< TX buffer size bitfield in bytes */
#define I3C_TX_CFG_OFFSET                  0xdc  /*!< TX channel configuration field */
#define I3C_CMD_SADDR_OFFSET               0xe0  /*!< CMD buffer base address bitfield */
#define I3C_CMD_SADDR_HI_OFFSET            0xe4  /*!< CMD buffer high base address bitfield */
#define I3C_CMD_SIZE_OFFSET                0xe8  /*!< CMD buffer size bitfield in bytes */
#define I3C_CMD_CFG_OFFSET                 0xec  /*!< CMD channel configuration field */
#define I3C_I2C_ADVANCED_SETUP_OFFSET      0x100 /*!< I2C advanced feature setup configure register */
#define I3C_I2C_ADVANCED_STATUS_OFFSET     0x104 /*!< I2C advanced feature status register */

 /* ===== I3C STATUS Register definition ===== */
#define I3C_STATUS_BUSY                    BIT(0)  /*!< The i2c bus busy status flag 0: I2C-bus is idle 1: I2C-bus
                                                        data-transfer is on progress */
#define I3C_STATUS_ARB_LOST                BIT(1)  /*!< I2C arbitration lost status flag 0: no arbitration lost error
                                                        1: arbitration lost error */
#define I3C_STATUS_ARB_LOST_OFS            1U      /*!< I3C STATUS: ARB_LOST Bit Offset */
#define I3C_STATUS_ARB_LOST_VAL(regval)    (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C STATUS: ARB_LOST Bit Value */
#define I3C_STATUS_NACK                    BIT(2)  /*!< The ack status bit in data transfer phase (not include
                                                        address phase) of i2c-bus. 0: Detect ACK in i2c bus 1: Detect
                                                        NACK in i2c bus Note: this status bit will be cleared by
                                                        soft-ware when write 1 to this bit or cleared by stop
                                                        condition in i2c bus. */
#define I3C_STATUS_NACK_OFS                2U      /*!< I3C STATUS: NACK Bit Offset */
#define I3C_STATUS_NACK_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2)) /*!< I3C STATUS: NACK Bit Value */
#define I3C_STATUS_EOT                     BIT(3)  /*!< The end of transfer NOTE:This bit needs to be cleared after
                                                        restart transmission in pec mode in slave write mode. */
#define I3C_STATUS_EOT_OFS                 3U      /*!< I3C STATUS: EOT Bit Offset */
#define I3C_STATUS_EOT_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C STATUS: EOT Bit Value */
#define I3C_STATUS_BYTE_DONE               BIT(4)  /*!< This bit is set by hardware when the byte is transmitted or
                                                        received by master. This is bit will be cleared by soft-ware
                                                        when write 1. Note: this bit is used in master mode only. */
#define I3C_STATUS_TIME_OUT                BIT(5)  /*!< This bit is assert when the length of low level in SCL line
                                                        is bigger than config number */
#define I3C_STATUS_TIME_OUT_OFS            5U      /*!< I3C STATUS: TIME_OUT Bit Offset */
#define I3C_STATUS_TIME_OUT_VAL(regval)    (BIT(5) & ((uint32_t)(regval) << 5)) /*!< I3C STATUS: TIME_OUT Bit Value */
#define I3C_STATUS_SIR_IRQ                 BIT(6)  /*!< I3C Slave Interrupt Request interrupt */
#define I3C_STATUS_SIR_IRQ_OFS             6U      /*!< I3C STATUS: SIR_IRQ Bit Offset */
#define I3C_STATUS_SIR_IRQ_VAL(regval)     (BIT(6) & ((uint32_t)(regval) << 6)) /*!< I3C STATUS: SIR_IRQ Bit Value */
#define I3C_STATUS_HJR_IRQ                 BIT(7)  /*!< I3C Hot Join Request interrupt */
#define I3C_STATUS_HJR_IRQ_OFS             7U      /*!< I3C STATUS: HJR_IRQ Bit Offset */
#define I3C_STATUS_HJR_IRQ_VAL(regval)     (BIT(7) & ((uint32_t)(regval) << 7)) /*!< I3C STATUS: HJR_IRQ Bit Value */
#define I3C_STATUS_SMR_IRQ                 BIT(8)  /*!< I3C Secondary Master Request interrupt */
#define I3C_STATUS_SMR_IRQ_OFS             8U      /*!< I3C STATUS: SMR_IRQ Bit Offset */
#define I3C_STATUS_SMR_IRQ_VAL(regval)     (BIT(8) & ((uint32_t)(regval) << 8)) /*!< I3C STATUS: SMR_IRQ Bit Value */
#define I3C_STATUS_SLAVE_RECEIVE           BIT(9)  /*!< The slave receive mode 1: master send write operate to slave,
                                                        so slave will read from master soon. 0: no master write
                                                        operate happen. Note:this bit is only used in I2C slave mode */
#define I3C_STATUS_SLAVE_TRANSMIT          BIT(10) /*!< The slave transmit mode 1: master send read operate to slave,
                                                        so slave will write to master soon. 0: no master read operate
                                                        happen. Note:this bit is only used in I2C slave mode */
#define I3C_STATUS_EOT_IRQ                 BIT(11) /*!< I3C dma cmd eot interrupt */
#define I3C_STATUS_EOT_IRQ_OFS             11U     /*!< I3C STATUS: EOT_IRQ Bit Offset */
#define I3C_STATUS_EOT_IRQ_VAL(regval)     (BIT(11) & ((uint32_t)(regval) << 11)) /*!< I3C STATUS: EOT_IRQ Bit Value */
#define I3C_STATUS_TXFIFO_EMPTY            BIT(12) /*!< This bit assert when tx-fifo is empty */
#define I3C_STATUS_TXFIFO_FULL             BIT(13) /*!< This bit assert when tx-fifo is full */
#define I3C_STATUS_BUS_CONFLICT            BIT(14) /*!< The I3C-BUS conflict when multi master drive bus */
#define I3C_STATUS_RXFIFO_EMPTY            BIT(15) /*!< This bit assert when rx-fifo is empty */
#define I3C_STATUS_RXFIFO_FULL             BIT(16) /*!< This bit assert when rx-fifo is full */
#define I3C_STATUS_I3C_RD64_BYTE_DONE      BIT(17) /*!< Indicate the byte done while reading 64-bit data in I3C mode */
#define I3C_STATUS_I3C_RD64_BYTE_DONE_OFS  17U     /*!< I3C STATUS: I3C_RD64_BYTE_DONE Bit Offset */
#define I3C_STATUS_I3C_RD64_BYTE_DONE_VAL(regval)   (BIT(17) & ((uint32_t)(regval) << 17))
        /*!< I3C STATUS: I3C_RD64_BYTE_DONE Bit Value */
#define I3C_STATUS_CFG_CMD_EN              BIT(18) /*!< The cmd channel enable hand shaked signal, which come from
                                                        DMA-Core */
#define I3C_STATUS_CFG_TX_EN               BIT(19) /*!< The tx channel enable hand shaked signal, which come from
                                                        DMA-Core */
#define I3C_STATUS_CFG_RX_EN               BIT(20) /*!< The rx channel enable hand shaked signal, which come from
                                                        DMA-Core */
#define I3C_STATUS_DMA_MODE_STATUS         BIT(21) /*!< Indicate the i3c is worked in dma mode This bit assert when
                                                        there is data transfer or receive with DMA */
#define I3C_STATUS_DMA_CMD_LOAD_STATUS     BIT(22) /*!< Indicate the cmd shadow setting is load to main register
                                                        successful */
#define I3C_STATUS_DMA_CMD_LOAD_STATUS_OFS 22U     /*!< I3C STATUS: DMA_CMD_LOAD_STATUS Bit Offset */
#define I3C_STATUS_DMA_CMD_LOAD_STATUS_VAL(regval)  (BIT(22) & ((uint32_t)(regval) << 22))
        /*!< I3C STATUS: DMA_CMD_LOAD_STATUS Bit Value */
#define I3C_STATUS_DMA_RX_LOAD_STATUS      BIT(23) /*!< Indicate the rx shadow setting is load to main register
                                                        successful */
#define I3C_STATUS_DMA_RX_LOAD_STATUS_OFS  23U     /*!< I3C STATUS: DMA_RX_LOAD_STATUS Bit Offset */
#define I3C_STATUS_DMA_RX_LOAD_STATUS_VAL(regval)   (BIT(23) & ((uint32_t)(regval) << 23))
        /*!< I3C STATUS: DMA_RX_LOAD_STATUS Bit Value */
#define I3C_STATUS_DMA_TX_LOAD_STATUS      BIT(24) /*!< Indicate the tx shadow setting is load to main register
                                                        successful */
#define I3C_STATUS_DMA_TX_LOAD_STATUS_OFS  24U     /*!< I3C STATUS: DMA_TX_LOAD_STATUS Bit Offset */
#define I3C_STATUS_DMA_TX_LOAD_STATUS_VAL(regval)   (BIT(24) & ((uint32_t)(regval) << 24))
        /*!< I3C STATUS: DMA_TX_LOAD_STATUS Bit Value */
#define I3C_STATUS_TXFIFO_WM               BIT(25)               /*!< TX-FIFO watermark status bit */
#define I3C_STATUS_RXFIFO_WM               BIT(26)               /*!< RX-FIFO watermark status bit */
#define I3C_STATUS_ADDR_MATCH              BIT(27)               /*!< The ack status in addr-phase of i2c-bus, this
                                                                      bit can be used in master and slave mode. 0:
                                                                      The address is not match by slave and send
                                                                      response nack on i2c-bus 1: The address is
                                                                      match by slave and send response ack i2c-bus */
#define I3C_STATUS_ADDR_MATCH_OFS          27U                   /*!< I3C STATUS: ADDR_MATCH Bit Offset */
#define I3C_STATUS_ADDR_MATCH_VAL(regval)  (BIT(27) & ((uint32_t)(regval) << 27)) /*!< I3C STATUS: ADDR_MATCH Bit
                                                                                       Value */
#define I3C_STATUS_BUS_ERROR               BIT(28)               /*!< The bit is set to 1 when bus error occur */
#define I3C_STATUS_BUS_ERROR_OFS           28U                   /*!< I3C STATUS: BUS_ERROR Bit Offset */
#define I3C_STATUS_BUS_ERROR_VAL(regval)   (BIT(28) & ((uint32_t)(regval) << 28)) /*!< I3C STATUS: BUS_ERROR Bit
                                                                                       Value */
#define I3C_STATUS_MASTER_STATE            BITS(29,31)
#define I3C_STATUS_MASTER_STATE_IDLE       ((uint32_t)(0) << 29) /*!< IDLE */
#define I3C_STATUS_MASTER_STATE_START      ((uint32_t)(1) << 29) /*!< START */
#define I3C_STATUS_MASTER_STATE_READ       ((uint32_t)(2) << 29) /*!< READ */
#define I3C_STATUS_MASTER_STATE_WRITE      ((uint32_t)(3) << 29) /*!< WRITE */
#define I3C_STATUS_MASTER_STATE_ACK        ((uint32_t)(4) << 29) /*!< ACK */
#define I3C_STATUS_MASTER_STATE_WAIT       ((uint32_t)(5) << 29) /*!< WAIT */
#define I3C_STATUS_MASTER_STATE_STOP       ((uint32_t)(6) << 29) /*!< STOP */

/**
  * @brief Check the I3C status master_state bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid master_state bits.
  *      - 1 This is a valid master_state bits.
  */
#define IS_I3C_STATUS_MASTER_STATE(regval)           (\
                                     ((regval) == I3C_STATUS_MASTER_STATE_IDLE                ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_START               ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_READ                ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_WRITE               ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_ACK                 ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_WAIT                ) || \
                                     ((regval) == I3C_STATUS_MASTER_STATE_STOP                )  \
                                                 )

 /* ===== I3C TIMING Register definition ===== */
#define I3C_TIMING_PRESC_MASK              BITS(0,31) /*!< I3C TIMING: PRESC Bit Mask */
#define I3C_TIMING_PRESC_OFS               0U         /*!< I3C TIMING: PRESC Bit Offset */
#define I3C_TIMING_PRESC(regval)           (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C TIMING: PRESC Bit Value */

 /* ===== I3C SETUP Register definition ===== */
#define I3C_SETUP_WORK_MODE                BIT(0) /*!< I2C-Core work mode selected -1'b0: cpu mode -1'b1: dma mode */
#define I3C_SETUP_WORK_MODE_OFS            0U     /*!< I3C SETUP: WORK_MODE Bit Offset */
#define I3C_SETUP_WORK_MODE_VAL(regval)    (BIT(0) & ((uint32_t)(regval) << 0)) /*!< I3C SETUP: WORK_MODE Bit Value */
#define I3C_SETUP_WORK_MODE_CPU            0x0UL  /*!< CPU */
#define I3C_SETUP_WORK_MODE_DMA            BIT(0) /*!< DMA */

/**
  * @brief Check the I3C i2c_setup work_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid work_mode bit.
  *      - 1 This is a valid work_mode bit.
  */
#define IS_I3C_I2C_SETUP_WORK_MODE(regval)              (\
                                        ((regval) == I3C_SETUP_WORK_MODE_CPU                 ) || \
                                        ((regval) == I3C_SETUP_WORK_MODE_DMA                 )  \
                                                 )

#define I3C_SETUP_ENABLE                   BIT(1) /*!< I2C-Core enable in cpu mode 0: i2c-core disable 1: i2c-core
                                                       enable */
#define I3C_SETUP_ENABLE_OFS               1U     /*!< I3C SETUP: ENABLE Bit Offset */
#define I3C_SETUP_ENABLE_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C SETUP: ENABLE Bit Value */
#define I3C_SETUP_START                    BIT(2) /*!< Send start condition in I2C-bus 0: start condition in I2C-bus
                                                       is finish 1: send start condition in I2C-bus */
#define I3C_SETUP_START_OFS                2U     /*!< I3C SETUP: START Bit Offset */
#define I3C_SETUP_START_VAL(regval)        (BIT(2) & ((uint32_t)(regval) << 2)) /*!< I3C SETUP: START Bit Value */
#define I3C_SETUP_STOP                     BIT(3) /*!< Send stop condition in I2C-bus 0: stop condition in I2C-bus is
                                                       finish 1: send stop condition in I2C-bus */
#define I3C_SETUP_STOP_OFS                 3U     /*!< I3C SETUP: STOP Bit Offset */
#define I3C_SETUP_STOP_VAL(regval)         (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C SETUP: STOP Bit Value */
#define I3C_SETUP_DIR                      BIT(4) /*!< Transfer direction (master mode) -1'b0: write: Master requests
                                                       a write transfer. -1'b1: read: Master requests a read
                                                       transfer. Note: Changing this bit when the START bit is set is
                                                       not allowed. */
#define I3C_SETUP_DIR_OFS                  4U     /*!< I3C SETUP: DIR Bit Offset */
#define I3C_SETUP_DIR_VAL(regval)          (BIT(4) & ((uint32_t)(regval) << 4)) /*!< I3C SETUP: DIR Bit Value */
#define I3C_SETUP_DIR_WRITE                0x0UL  /*!< WRITE */
#define I3C_SETUP_DIR_READ                 BIT(4) /*!< READ */

/**
  * @brief Check the I3C i2c_setup dir bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dir bit.
  *      - 1 This is a valid dir bit.
  */
#define IS_I3C_I2C_SETUP_DIR(regval)                    (\
                                              ((regval) == I3C_SETUP_DIR_WRITE               ) || \
                                              ((regval) == I3C_SETUP_DIR_READ                )  \
                                                 )

#define I3C_SETUP_ACK                      BIT(6) /*!< The ack bit for hand shake which used in master or slave mode,
                                                       this bit is cleared by start or stop condition after each
                                                       transfer. 0: ack 1: nack */
#define I3C_SETUP_ACK_OFS                  6U     /*!< I3C SETUP: ACK Bit Offset */
#define I3C_SETUP_ACK_VAL(regval)          (BIT(6) & ((uint32_t)(regval) << 6)) /*!< I3C SETUP: ACK Bit Value */
#define I3C_SETUP_SOFT_RESET               BIT(7) /*!< The soft-reset command to I2C-Core logic, the soft-ware write
                                                       this bit high to generate a sync Note: The soft-reset is a
                                                       pulse and this bit is write-only field */
#define I3C_SETUP_SOFT_RESET_OFS           7U     /*!< I3C SETUP: SOFT_RESET Bit Offset */
#define I3C_SETUP_SOFT_RESET_VAL(regval)   (BIT(7) & ((uint32_t)(regval) << 7)) /*!< I3C SETUP: SOFT_RESET Bit Value */
#define I3C_SETUP_TIME_OUT                 BIT(8) /*!< The SCL line timeout enable -1'b0: disable SCL timeout -1'b1:
                                                       enable SCL timeout */
#define I3C_SETUP_TIME_OUT_OFS             8U     /*!< I3C SETUP: TIME_OUT Bit Offset */
#define I3C_SETUP_TIME_OUT_VAL(regval)     (BIT(8) & ((uint32_t)(regval) << 8)) /*!< I3C SETUP: TIME_OUT Bit Value */
#define I3C_SETUP_TIME_OUT_DISABLE         0x0UL  /*!< DISABLE */
#define I3C_SETUP_TIME_OUT_ENABLE          BIT(8) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup time_out bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid time_out bit.
  *      - 1 This is a valid time_out bit.
  */
#define IS_I3C_I2C_SETUP_TIME_OUT(regval)               (\
                                         ((regval) == I3C_SETUP_TIME_OUT_DISABLE             ) || \
                                         ((regval) == I3C_SETUP_TIME_OUT_ENABLE              )  \
                                                 )

#define I3C_SETUP_10BIT_ADDR               BIT(9) /*!< The 10-bit address mode enable -1'b0: disable 10-bit address
                                                       mode(7-bit mode) -1'b1: enable 10-bit address mode */
#define I3C_SETUP_10BIT_ADDR_OFS           9U     /*!< I3C SETUP: 10BIT_ADDR Bit Offset */
#define I3C_SETUP_10BIT_ADDR_VAL(regval)   (BIT(9) & ((uint32_t)(regval) << 9)) /*!< I3C SETUP: 10BIT_ADDR Bit Value */
#define I3C_SETUP_10BIT_ADDR_DISABLE       0x0UL  /*!< DISABLE */
#define I3C_SETUP_10BIT_ADDR_ENABLE        BIT(9) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup 10bit_addr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid 10bit_addr bit.
  *      - 1 This is a valid 10bit_addr bit.
  */
#define IS_I3C_I2C_SETUP_10BIT_ADDR(regval)             (\
                                       ((regval) == I3C_SETUP_10BIT_ADDR_DISABLE             ) || \
                                       ((regval) == I3C_SETUP_10BIT_ADDR_ENABLE              )  \
                                                 )

#define I3C_SETUP_RD_64BIT                 BIT(10) /*!< This bit only used in i3c mode, when set this bit, the design
                                                        will Send 64 clk in SCL bus,and keep SDA line high -1'b0:
                                                        Disable I3C-Master Read 8 bytes from slave -1'b1: Enable
                                                        I3C-Master Read 8 bytes from slave */
#define I3C_SETUP_RD_64BIT_OFS             10U     /*!< I3C SETUP: RD_64BIT Bit Offset */
#define I3C_SETUP_RD_64BIT_VAL(regval)     (BIT(10) & ((uint32_t)(regval) << 10)) /*!< I3C SETUP: RD_64BIT Bit Value */
#define I3C_SETUP_RD_64BIT_DISABLE         0x0UL   /*!< DISABLE */
#define I3C_SETUP_RD_64BIT_ENABLE          BIT(10) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup rd_64bit bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rd_64bit bit.
  *      - 1 This is a valid rd_64bit bit.
  */
#define IS_I3C_I2C_SETUP_RD_64BIT(regval)               (\
                                         ((regval) == I3C_SETUP_RD_64BIT_DISABLE             ) || \
                                         ((regval) == I3C_SETUP_RD_64BIT_ENABLE              )  \
                                                 )

#define I3C_SETUP_ROLE_MODE                BIT(11) /*!< The I2C-Controller is worked in Slave or Master mode -1'b0:
                                                        Master mode -1'b1: Slave mode */
#define I3C_SETUP_ROLE_MODE_OFS            11U     /*!< I3C SETUP: ROLE_MODE Bit Offset */
#define I3C_SETUP_ROLE_MODE_VAL(regval)    (BIT(11) & ((uint32_t)(regval) << 11)) /*!< I3C SETUP: ROLE_MODE Bit Value */
#define I3C_SETUP_ROLE_MODE_MASTER         0x0UL   /*!< MASTER */
#define I3C_SETUP_ROLE_MODE_SLAVE          BIT(11) /*!< SLAVE */

/**
  * @brief Check the I3C i2c_setup role_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid role_mode bit.
  *      - 1 This is a valid role_mode bit.
  */
#define IS_I3C_I2C_SETUP_ROLE_MODE(regval)              (\
                                        ((regval) == I3C_SETUP_ROLE_MODE_MASTER              ) || \
                                        ((regval) == I3C_SETUP_ROLE_MODE_SLAVE               )  \
                                                 )

#define I3C_SETUP_MODE                     BIT(12) /*!< Enable IP is working in the MIPI_I3C mode or I2C mode only.
                                                        -1'b0: Disable the mipi_i3c controller. -1'b1: Enable the
                                                        mipi_i3c controller. */
#define I3C_SETUP_MODE_OFS                 12U     /*!< I3C SETUP: MODE Bit Offset */
#define I3C_SETUP_MODE_VAL(regval)         (BIT(12) & ((uint32_t)(regval) << 12)) /*!< I3C SETUP: MODE Bit Value */
#define I3C_SETUP_MODE_DISABLE             0x0UL   /*!< DISABLE */
#define I3C_SETUP_MODE_ENABLE              BIT(12) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid mode bit.
  *      - 1 This is a valid mode bit.
  */
#define IS_I3C_I2C_SETUP_MODE(regval)                   (\
                                             ((regval) == I3C_SETUP_MODE_DISABLE             ) || \
                                             ((regval) == I3C_SETUP_MODE_ENABLE              )  \
                                                 )

#define I3C_SETUP_PUSH_PULL_MODE           BIT(13) /*!< The SDA line push-pull enable -1'b0: OD: the SDA line is work
                                                        in open-drain mode -1'b1: PP: the SDA line is work in
                                                        push-pull mode */
#define I3C_SETUP_PUSH_PULL_MODE_OFS       13U     /*!< I3C SETUP: PUSH_PULL_MODE Bit Offset */
#define I3C_SETUP_PUSH_PULL_MODE_VAL(regval)    (BIT(13) & ((uint32_t)(regval) << 13)) /*!< I3C SETUP: PUSH_PULL_MODE
                                                                                            Bit Value */
#define I3C_SETUP_PUSH_PULL_MODE_OD        0x0UL   /*!< OD */
#define I3C_SETUP_PUSH_PULL_MODE_PP        BIT(13) /*!< PP */

/**
  * @brief Check the I3C i2c_setup push_pull_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid push_pull_mode bit.
  *      - 1 This is a valid push_pull_mode bit.
  */
#define IS_I3C_I2C_SETUP_PUSH_PULL_MODE(regval)         (\
                                   ((regval) == I3C_SETUP_PUSH_PULL_MODE_OD                  ) || \
                                   ((regval) == I3C_SETUP_PUSH_PULL_MODE_PP                  )  \
                                                 )

#define I3C_SETUP_SCL_PULLUP               BIT(14) /*!< The SCL line pull-up enable -1'b0: disable pullup resistor in
                                                        scl bus -1'b1: enable pullup resistor in scl bus */
#define I3C_SETUP_SCL_PULLUP_OFS           14U     /*!< I3C SETUP: SCL_PULLUP Bit Offset */
#define I3C_SETUP_SCL_PULLUP_VAL(regval)   (BIT(14) & ((uint32_t)(regval) << 14)) /*!< I3C SETUP: SCL_PULLUP Bit
                                                                                       Value */
#define I3C_SETUP_SCL_PULLUP_DISABLE       0x0UL   /*!< DISABLE */
#define I3C_SETUP_SCL_PULLUP_ENABLE        BIT(14) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup scl_pullup bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid scl_pullup bit.
  *      - 1 This is a valid scl_pullup bit.
  */
#define IS_I3C_I2C_SETUP_SCL_PULLUP(regval)             (\
                                       ((regval) == I3C_SETUP_SCL_PULLUP_DISABLE             ) || \
                                       ((regval) == I3C_SETUP_SCL_PULLUP_ENABLE              )  \
                                                 )

#define I3C_SETUP_SDA_PULLUP               BIT(15) /*!< The SDA line pull-up enable -1'b0: disable pullup resistor in
                                                        sda bus -1'b1: enable pullup resistor in sda bus */
#define I3C_SETUP_SDA_PULLUP_OFS           15U     /*!< I3C SETUP: SDA_PULLUP Bit Offset */
#define I3C_SETUP_SDA_PULLUP_VAL(regval)   (BIT(15) & ((uint32_t)(regval) << 15)) /*!< I3C SETUP: SDA_PULLUP Bit
                                                                                       Value */
#define I3C_SETUP_SDA_PULLUP_DISABLE       0x0UL   /*!< DISABLE */
#define I3C_SETUP_SDA_PULLUP_ENABLE        BIT(15) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup sda_pullup bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid sda_pullup bit.
  *      - 1 This is a valid sda_pullup bit.
  */
#define IS_I3C_I2C_SETUP_SDA_PULLUP(regval)             (\
                                       ((regval) == I3C_SETUP_SDA_PULLUP_DISABLE             ) || \
                                       ((regval) == I3C_SETUP_SDA_PULLUP_ENABLE              )  \
                                                 )

#define I3C_SETUP_PARITY_MODE              BIT(16) /*!< Parity-bit on the SDA line -1'b0: DISABLE: Not send/receive
                                                        parity-bit after last bit of byte -1'b1: ENABLE: Send/Receive
                                                        parity-bit after last bit of Byte */
#define I3C_SETUP_PARITY_MODE_OFS          16U     /*!< I3C SETUP: PARITY_MODE Bit Offset */
#define I3C_SETUP_PARITY_MODE_VAL(regval)  (BIT(16) & ((uint32_t)(regval) << 16)) /*!< I3C SETUP: PARITY_MODE Bit
                                                                                       Value */
#define I3C_SETUP_PARITY_MODE_DISABLE      0x0UL   /*!< DISABLE */
#define I3C_SETUP_PARITY_MODE_ENABLE       BIT(16) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_setup parity_mode bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid parity_mode bit.
  *      - 1 This is a valid parity_mode bit.
  */
#define IS_I3C_I2C_SETUP_PARITY_MODE(regval)            (\
                                      ((regval) == I3C_SETUP_PARITY_MODE_DISABLE             ) || \
                                      ((regval) == I3C_SETUP_PARITY_MODE_ENABLE              )  \
                                                 )

#define I3C_SETUP_DNF_NUM_MASK             BITS(18,21) /*!< I3C SETUP: DNF_NUM Bit Mask */
#define I3C_SETUP_DNF_NUM_OFS              18U         /*!< I3C SETUP: DNF_NUM Bit Offset */
#define I3C_SETUP_DNF_NUM(regval)          (BITS(18,21) & ((uint32_t)(regval) << 18)) /*!< I3C SETUP: DNF_NUM Bit
                                                                                           Value */
#define I3C_SETUP_AUTO_END                 BIT(22)     /*!< Automatic end mode (master mode) 0: software end mode:
                                                            The STOP condition in i2c-bus is asserted by soft-ware
                                                            send stop-command(i2c_setup[3]). 1: Automatic end mode: a
                                                            STOP condition is automatically sent when TX_SIZE or
                                                            RX_SIZE data are transferred or received. */
#define I3C_SETUP_AUTO_END_OFS             22U         /*!< I3C SETUP: AUTO_END Bit Offset */
#define I3C_SETUP_AUTO_END_VAL(regval)     (BIT(22) & ((uint32_t)(regval) << 22)) /*!< I3C SETUP: AUTO_END Bit Value */

 /* ===== I3C TXDATA Register definition ===== */
#define I3C_TXDATA_TXDATA_MASK             BITS(0,7) /*!< I3C TXDATA: TXDATA Bit Mask */
#define I3C_TXDATA_TXDATA_OFS              0U        /*!< I3C TXDATA: TXDATA Bit Offset */
#define I3C_TXDATA_TXDATA(regval)          (BITS(0,7) & ((uint32_t)(regval) << 0)) /*!< I3C TXDATA: TXDATA Bit Value */

 /* ===== I3C RXDATA Register definition ===== */
#define I3C_RXDATA_RXDATA                  BITS(0,31)

 /* ===== I3C INT_IE Register definition ===== */
#define I3C_INT_IE_EOT                     BIT(0) /*!< The last transfer interrupt enable -1'b0: disable -1'b1:
                                                       enable */
#define I3C_INT_IE_EOT_OFS                 0U     /*!< I3C INT IE: EOT Bit Offset */
#define I3C_INT_IE_EOT_VAL(regval)         (BIT(0) & ((uint32_t)(regval) << 0)) /*!< I3C INT IE: EOT Bit Value */
#define I3C_INT_IE_EOT_DISABLE             0x0UL  /*!< DISABLE */
#define I3C_INT_IE_EOT_ENABLE              BIT(0) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie eot bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid eot bit.
  *      - 1 This is a valid eot bit.
  */
#define IS_I3C_INT_IE_EOT(regval)                    (\
                                              ((regval) == I3C_INT_IE_EOT_DISABLE             ) || \
                                              ((regval) == I3C_INT_IE_EOT_ENABLE              )  \
                                                 )

#define I3C_INT_IE_ARBITRATION_LOST        BIT(1) /*!< Atribtion lost interrupt enable -1'b0: disable -1'b1: enable */
#define I3C_INT_IE_ARBITRATION_LOST_OFS    1U     /*!< I3C INT IE: ARBITRATION_LOST Bit Offset */
#define I3C_INT_IE_ARBITRATION_LOST_VAL(regval) (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C INT IE:
                                                                                          ARBITRATION_LOST Bit Value */
#define I3C_INT_IE_ARBITRATION_LOST_DISABLE 0x0UL /*!< DISABLE */
#define I3C_INT_IE_ARBITRATION_LOST_ENABLE BIT(1) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie arbitration_lost bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid arbitration_lost bit.
  *      - 1 This is a valid arbitration_lost bit.
  */
#define IS_I3C_INT_IE_ARBITRATION_LOST(regval)       (\
                                 ((regval) == I3C_INT_IE_ARBITRATION_LOST_DISABLE             ) || \
                                 ((regval) == I3C_INT_IE_ARBITRATION_LOST_ENABLE              )  \
                                                 )

#define I3C_INT_IE_TXFIFO_WM               BIT(2) /*!< I2C TX-FIFO WM interrupt enable -1'b0: disable -1'b1: enable */
#define I3C_INT_IE_TXFIFO_WM_OFS           2U     /*!< I3C INT IE: TXFIFO_WM Bit Offset */
#define I3C_INT_IE_TXFIFO_WM_VAL(regval)   (BIT(2) & ((uint32_t)(regval) << 2)) /*!< I3C INT IE: TXFIFO_WM Bit Value */
#define I3C_INT_IE_TXFIFO_WM_DISABLE       0x0UL  /*!< DISABLE */
#define I3C_INT_IE_TXFIFO_WM_ENABLE        BIT(2) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie txfifo_wm bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid txfifo_wm bit.
  *      - 1 This is a valid txfifo_wm bit.
  */
#define IS_I3C_INT_IE_TXFIFO_WM(regval)              (\
                                        ((regval) == I3C_INT_IE_TXFIFO_WM_DISABLE             ) || \
                                        ((regval) == I3C_INT_IE_TXFIFO_WM_ENABLE              )  \
                                                 )

#define I3C_INT_IE_RXFIFO_WM               BIT(3) /*!< I2C RX-FIFO WM interrupt enable -1'b0: disable -1'b1: enable */
#define I3C_INT_IE_RXFIFO_WM_OFS           3U     /*!< I3C INT IE: RXFIFO_WM Bit Offset */
#define I3C_INT_IE_RXFIFO_WM_VAL(regval)   (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C INT IE: RXFIFO_WM Bit Value */
#define I3C_INT_IE_RXFIFO_WM_DISABLE       0x0UL  /*!< DISABLE */
#define I3C_INT_IE_RXFIFO_WM_ENABLE        BIT(3) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie rxfifo_wm bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rxfifo_wm bit.
  *      - 1 This is a valid rxfifo_wm bit.
  */
#define IS_I3C_INT_IE_RXFIFO_WM(regval)              (\
                                        ((regval) == I3C_INT_IE_RXFIFO_WM_DISABLE             ) || \
                                        ((regval) == I3C_INT_IE_RXFIFO_WM_ENABLE              )  \
                                                 )

#define I3C_INT_IE_TIME_OUT                BIT(4) /*!< SCL line time out interrupt enable -1'b0: disable -1'b1:
                                                       enable */
#define I3C_INT_IE_TIME_OUT_OFS            4U     /*!< I3C INT IE: TIME_OUT Bit Offset */
#define I3C_INT_IE_TIME_OUT_VAL(regval)    (BIT(4) & ((uint32_t)(regval) << 4)) /*!< I3C INT IE: TIME_OUT Bit Value */
#define I3C_INT_IE_TIME_OUT_DISABLE        0x0UL  /*!< DISABLE */
#define I3C_INT_IE_TIME_OUT_ENABLE         BIT(4) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie time_out bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid time_out bit.
  *      - 1 This is a valid time_out bit.
  */
#define IS_I3C_INT_IE_TIME_OUT(regval)               (\
                                         ((regval) == I3C_INT_IE_TIME_OUT_DISABLE             ) || \
                                         ((regval) == I3C_INT_IE_TIME_OUT_ENABLE              )  \
                                                 )

#define I3C_INT_IE_ADDR_MATCH              BIT(5) /*!< The address matched interrupt enable: -1'b0: disable -1'b1:
                                                       enable */
#define I3C_INT_IE_ADDR_MATCH_OFS          5U     /*!< I3C INT IE: ADDR_MATCH Bit Offset */
#define I3C_INT_IE_ADDR_MATCH_VAL(regval)  (BIT(5) & ((uint32_t)(regval) << 5)) /*!< I3C INT IE: ADDR_MATCH Bit Value */
#define I3C_INT_IE_ADDR_MATCH_DISABLE      0x0UL  /*!< DISABLE */
#define I3C_INT_IE_ADDR_MATCH_ENABLE       BIT(5) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie addr_match bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid addr_match bit.
  *      - 1 This is a valid addr_match bit.
  */
#define IS_I3C_INT_IE_ADDR_MATCH(regval)             (\
                                       ((regval) == I3C_INT_IE_ADDR_MATCH_DISABLE             ) || \
                                       ((regval) == I3C_INT_IE_ADDR_MATCH_ENABLE              )  \
                                                 )

#define I3C_INT_IE_NACK_RECEPTION          BIT(6) /*!< The nack reception interrupt enable: -1'b0: disable -1'b1:
                                                       enable */
#define I3C_INT_IE_NACK_RECEPTION_OFS      6U     /*!< I3C INT IE: NACK_RECEPTION Bit Offset */
#define I3C_INT_IE_NACK_RECEPTION_VAL(regval)   (BIT(6) & ((uint32_t)(regval) << 6)) /*!< I3C INT IE: NACK_RECEPTION
                                                                                          Bit Value */
#define I3C_INT_IE_NACK_RECEPTION_DISABLE  0x0UL  /*!< DISABLE */
#define I3C_INT_IE_NACK_RECEPTION_ENABLE   BIT(6) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie nack_reception bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid nack_reception bit.
  *      - 1 This is a valid nack_reception bit.
  */
#define IS_I3C_INT_IE_NACK_RECEPTION(regval)         (\
                                   ((regval) == I3C_INT_IE_NACK_RECEPTION_DISABLE             ) || \
                                   ((regval) == I3C_INT_IE_NACK_RECEPTION_ENABLE              )  \
                                                 )

#define I3C_INT_IE_INT                     BIT(7) /*!< The I3C interrupt enable -1'b0: disable -1'b1: enable Which
                                                       include: 1.Hot-Join-Request 2.Slave-Interrupt-Request
                                                       3.Secondary-Master-Request */
#define I3C_INT_IE_INT_OFS                 7U     /*!< I3C INT IE: INT Bit Offset */
#define I3C_INT_IE_INT_VAL(regval)         (BIT(7) & ((uint32_t)(regval) << 7)) /*!< I3C INT IE: INT Bit Value */
#define I3C_INT_IE_INT_DISABLE             0x0UL  /*!< DISABLE */
#define I3C_INT_IE_INT_ENABLE              BIT(7) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie int bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid int bit.
  *      - 1 This is a valid int bit.
  */
#define IS_I3C_INT_IE_INT(regval)                    (\
                                              ((regval) == I3C_INT_IE_INT_DISABLE             ) || \
                                              ((regval) == I3C_INT_IE_INT_ENABLE              )  \
                                                 )

#define I3C_INT_IE_ERROR                   BIT(8) /*!< The error interrupts enable -1'b0: disable -1'b1: enable */
#define I3C_INT_IE_ERROR_OFS               8U     /*!< I3C INT IE: ERROR Bit Offset */
#define I3C_INT_IE_ERROR_VAL(regval)       (BIT(8) & ((uint32_t)(regval) << 8)) /*!< I3C INT IE: ERROR Bit Value */
#define I3C_INT_IE_ERROR_DISABLE           0x0UL  /*!< DISABLE */
#define I3C_INT_IE_ERROR_ENABLE            BIT(8) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie error bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid error bit.
  *      - 1 This is a valid error bit.
  */
#define IS_I3C_INT_IE_ERROR(regval)                  (\
                                            ((regval) == I3C_INT_IE_ERROR_DISABLE             ) || \
                                            ((regval) == I3C_INT_IE_ERROR_ENABLE              )  \
                                                 )

#define I3C_INT_IE_SBC                     BIT(9) /*!< The slave byte control transfer done interrupts enable -1'b0:
                                                       disable -1'b1: enable */
#define I3C_INT_IE_SBC_OFS                 9U     /*!< I3C INT IE: SBC Bit Offset */
#define I3C_INT_IE_SBC_VAL(regval)         (BIT(9) & ((uint32_t)(regval) << 9)) /*!< I3C INT IE: SBC Bit Value */
#define I3C_INT_IE_SBC_DISABLE             0x0UL  /*!< DISABLE */
#define I3C_INT_IE_SBC_ENABLE              BIT(9) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie sbc bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid sbc bit.
  *      - 1 This is a valid sbc bit.
  */
#define IS_I3C_INT_IE_SBC(regval)                    (\
                                              ((regval) == I3C_INT_IE_SBC_DISABLE             ) || \
                                              ((regval) == I3C_INT_IE_SBC_ENABLE              )  \
                                                 )

#define I3C_INT_IE_PEC                     BIT(10) /*!< The PEC byte transfer done interrupts enable -1'b0: disable
                                                        -1'b1: enable */
#define I3C_INT_IE_PEC_OFS                 10U     /*!< I3C INT IE: PEC Bit Offset */
#define I3C_INT_IE_PEC_VAL(regval)         (BIT(10) & ((uint32_t)(regval) << 10)) /*!< I3C INT IE: PEC Bit Value */
#define I3C_INT_IE_PEC_DISABLE             0x0UL   /*!< DISABLE */
#define I3C_INT_IE_PEC_ENABLE              BIT(10) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie pec bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid pec bit.
  *      - 1 This is a valid pec bit.
  */
#define IS_I3C_INT_IE_PEC(regval)                    (\
                                              ((regval) == I3C_INT_IE_PEC_DISABLE             ) || \
                                              ((regval) == I3C_INT_IE_PEC_ENABLE              )  \
                                                 )

#define I3C_INT_IE_DMA_CMD_LOAD            BIT(11) /*!< DMA command channel load status interrupt enable -1'b0:
                                                        disable -1'b1: enable */
#define I3C_INT_IE_DMA_CMD_LOAD_OFS        11U     /*!< I3C INT IE: DMA_CMD_LOAD Bit Offset */
#define I3C_INT_IE_DMA_CMD_LOAD_VAL(regval) (BIT(11) & ((uint32_t)(regval) << 11)) /*!< I3C INT IE: DMA_CMD_LOAD Bit
                                                                                        Value */
#define I3C_INT_IE_DMA_CMD_LOAD_DISABLE    0x0UL   /*!< DISABLE */
#define I3C_INT_IE_DMA_CMD_LOAD_ENABLE     BIT(11) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie dma_cmd_load bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_cmd_load bit.
  *      - 1 This is a valid dma_cmd_load bit.
  */
#define IS_I3C_INT_IE_DMA_CMD_LOAD(regval)           (\
                                     ((regval) == I3C_INT_IE_DMA_CMD_LOAD_DISABLE             ) || \
                                     ((regval) == I3C_INT_IE_DMA_CMD_LOAD_ENABLE              )  \
                                                 )

#define I3C_INT_IE_DMA_RX_LOAD             BIT(12) /*!< DMA rx channel load status interrupt enable -1'b0: disable
                                                        -1'b1: enable */
#define I3C_INT_IE_DMA_RX_LOAD_OFS         12U     /*!< I3C INT IE: DMA_RX_LOAD Bit Offset */
#define I3C_INT_IE_DMA_RX_LOAD_VAL(regval) (BIT(12) & ((uint32_t)(regval) << 12)) /*!< I3C INT IE: DMA_RX_LOAD Bit
                                                                                       Value */
#define I3C_INT_IE_DMA_RX_LOAD_DISABLE     0x0UL   /*!< DISABLE */
#define I3C_INT_IE_DMA_RX_LOAD_ENABLE      BIT(12) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie dma_rx_load bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_rx_load bit.
  *      - 1 This is a valid dma_rx_load bit.
  */
#define IS_I3C_INT_IE_DMA_RX_LOAD(regval)            (\
                                      ((regval) == I3C_INT_IE_DMA_RX_LOAD_DISABLE             ) || \
                                      ((regval) == I3C_INT_IE_DMA_RX_LOAD_ENABLE              )  \
                                                 )

#define I3C_INT_IE_DMA_TX_LOAD             BIT(13) /*!< DMA tx channel load status interrupt enable -1'b0: disable
                                                        -1'b1: enable */
#define I3C_INT_IE_DMA_TX_LOAD_OFS         13U     /*!< I3C INT IE: DMA_TX_LOAD Bit Offset */
#define I3C_INT_IE_DMA_TX_LOAD_VAL(regval) (BIT(13) & ((uint32_t)(regval) << 13)) /*!< I3C INT IE: DMA_TX_LOAD Bit
                                                                                       Value */
#define I3C_INT_IE_DMA_TX_LOAD_DISABLE     0x0UL   /*!< DISABLE */
#define I3C_INT_IE_DMA_TX_LOAD_ENABLE      BIT(13) /*!< ENABLE */

/**
  * @brief Check the I3C int_ie dma_tx_load bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid dma_tx_load bit.
  *      - 1 This is a valid dma_tx_load bit.
  */
#define IS_I3C_INT_IE_DMA_TX_LOAD(regval)            (\
                                      ((regval) == I3C_INT_IE_DMA_TX_LOAD_DISABLE             ) || \
                                      ((regval) == I3C_INT_IE_DMA_TX_LOAD_ENABLE              )  \
                                                 )

 /* ===== I3C SLAVE_ADDRESS1 Register definition ===== */
#define I3C_SLAVE_ADDRESS1_NUM_MASK        BITS(0,9)   /*!< I3C SLAVE ADDRESS1: NUM Bit Mask */
#define I3C_SLAVE_ADDRESS1_NUM_OFS         0U          /*!< I3C SLAVE ADDRESS1: NUM Bit Offset */
#define I3C_SLAVE_ADDRESS1_NUM(regval)     (BITS(0,9) & ((uint32_t)(regval) << 0)) /*!< I3C SLAVE ADDRESS1: NUM Bit
                                                                                        Value */
#define I3C_SLAVE_ADDRESS1_MASK_MASK       BITS(10,19) /*!< I3C SLAVE ADDRESS1: MASK Bit Mask */
#define I3C_SLAVE_ADDRESS1_MASK_OFS        10U         /*!< I3C SLAVE ADDRESS1: MASK Bit Offset */
#define I3C_SLAVE_ADDRESS1_MASK(regval)    (BITS(10,19) & ((uint32_t)(regval) << 10)) /*!< I3C SLAVE ADDRESS1: MASK
                                                                                           Bit Value */
#define I3C_SLAVE_ADDRESS1_EN              BIT(31)     /*!< The slave address1 enable 0: The slave address1 disabled.
                                                            The slave will send NACK at i2c address phase. 1: The
                                                            slave address1 enabled. The slave will send ACK when
                                                            receive address is mapping with slave address1. */
#define I3C_SLAVE_ADDRESS1_EN_OFS          31U         /*!< I3C SLAVE ADDRESS1: EN Bit Offset */
#define I3C_SLAVE_ADDRESS1_EN_VAL(regval)  (BIT(31) & ((uint32_t)(regval) << 31)) /*!< I3C SLAVE ADDRESS1: EN Bit
                                                                                       Value */

 /* ===== I3C SLAVE_ADDRESS2 Register definition ===== */
#define I3C_SLAVE_ADDRESS2_NUM_MASK        BITS(0,9)   /*!< I3C SLAVE ADDRESS2: NUM Bit Mask */
#define I3C_SLAVE_ADDRESS2_NUM_OFS         0U          /*!< I3C SLAVE ADDRESS2: NUM Bit Offset */
#define I3C_SLAVE_ADDRESS2_NUM(regval)     (BITS(0,9) & ((uint32_t)(regval) << 0)) /*!< I3C SLAVE ADDRESS2: NUM Bit
                                                                                        Value */
#define I3C_SLAVE_ADDRESS2_MASK_MASK       BITS(10,19) /*!< I3C SLAVE ADDRESS2: MASK Bit Mask */
#define I3C_SLAVE_ADDRESS2_MASK_OFS        10U         /*!< I3C SLAVE ADDRESS2: MASK Bit Offset */
#define I3C_SLAVE_ADDRESS2_MASK(regval)    (BITS(10,19) & ((uint32_t)(regval) << 10)) /*!< I3C SLAVE ADDRESS2: MASK
                                                                                           Bit Value */
#define I3C_SLAVE_ADDRESS2_EN              BIT(31)     /*!< The slave address2 enable 0: The slave address2 disabled.
                                                            The slave will send NACK at i2c address phase. 1: The
                                                            slave address2 enabled. The slave will send ACK when
                                                            receive address is mapping with slave address2. */
#define I3C_SLAVE_ADDRESS2_EN_OFS          31U         /*!< I3C SLAVE ADDRESS2: EN Bit Offset */
#define I3C_SLAVE_ADDRESS2_EN_VAL(regval)  (BIT(31) & ((uint32_t)(regval) << 31)) /*!< I3C SLAVE ADDRESS2: EN Bit
                                                                                       Value */

 /* ===== I3C TIME_OUT Register definition ===== */
#define I3C_TIME_OUT_NUM_MASK              BITS(0,15) /*!< I3C TIME OUT: NUM Bit Mask */
#define I3C_TIME_OUT_NUM_OFS               0U         /*!< I3C TIME OUT: NUM Bit Offset */
#define I3C_TIME_OUT_NUM(regval)           (BITS(0,15) & ((uint32_t)(regval) << 0)) /*!< I3C TIME OUT: NUM Bit Value */

 /* ===== I3C PID_LOW Register definition ===== */
#define I3C_PID_LOW_LOW                    BITS(0,31)

 /* ===== I3C PID_HIGH Register definition ===== */
#define I3C_PID_HIGH_HIGH                  BITS(0,31)

 /* ===== I3C MASTER_BCR Register definition ===== */
#define I3C_MASTER_BCR_VALUE_MASK          BITS(0,7) /*!< I3C MASTER BCR: VALUE Bit Mask */
#define I3C_MASTER_BCR_VALUE_OFS           0U        /*!< I3C MASTER BCR: VALUE Bit Offset */
#define I3C_MASTER_BCR_VALUE(regval)       (BITS(0,7) & ((uint32_t)(regval) << 0)) /*!< I3C MASTER BCR: VALUE Bit
                                                                                        Value */

 /* ===== I3C MASTER_DCR Register definition ===== */
#define I3C_MASTER_DCR_VALUE_MASK          BITS(0,7) /*!< I3C MASTER DCR: VALUE Bit Mask */
#define I3C_MASTER_DCR_VALUE_OFS           0U        /*!< I3C MASTER DCR: VALUE Bit Offset */
#define I3C_MASTER_DCR_VALUE(regval)       (BITS(0,7) & ((uint32_t)(regval) << 0)) /*!< I3C MASTER DCR: VALUE Bit
                                                                                        Value */

 /* ===== I3C TSCO Register definition ===== */
#define I3C_TSCO_VALUE_MASK                BITS(0,31) /*!< I3C TSCO: VALUE Bit Mask */
#define I3C_TSCO_VALUE_OFS                 0U         /*!< I3C TSCO: VALUE Bit Offset */
#define I3C_TSCO_VALUE(regval)             (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C TSCO: VALUE Bit Value */

 /* ===== I3C DMA_RX_DATASIZE Register definition ===== */
#define I3C_DMA_RX_DATASIZE_TYPE_MASK      BITS(0,1)                   /*!< I3C DMA RX DATASIZE: TYPE Bit Mask */
#define I3C_DMA_RX_DATASIZE_TYPE_OFS       0U                          /*!< I3C DMA RX DATASIZE: TYPE Bit Offset */
#define I3C_DMA_RX_DATASIZE_TYPE(regval)   (BITS(0,1) & ((uint32_t)(regval) << 0)) /*!< I3C DMA RX DATASIZE: TYPE Bit
                                                                                        Value */
#define I3C_DMA_RX_DATASIZE_TYPE_BYTE      I3C_DMA_RX_DATASIZE_TYPE(0) /*!< BYTE */
#define I3C_DMA_RX_DATASIZE_TYPE_WORD      I3C_DMA_RX_DATASIZE_TYPE(2) /*!< WORD */

/**
  * @brief Check the I3C dma_rx_datasize type bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid type bits.
  *      - 1 This is a valid type bits.
  */
#define IS_I3C_DMA_RX_DATASIZE_TYPE(regval)                   (\
                                             ((regval) == I3C_DMA_RX_DATASIZE_TYPE_BYTE                ) || \
                                             ((regval) == I3C_DMA_RX_DATASIZE_TYPE_WORD                )  \
                                                 )

 /* ===== I3C DMA_TX_DATASIZE Register definition ===== */
#define I3C_DMA_TX_DATASIZE_TYPE_MASK      BITS(0,1)                   /*!< I3C DMA TX DATASIZE: TYPE Bit Mask */
#define I3C_DMA_TX_DATASIZE_TYPE_OFS       0U                          /*!< I3C DMA TX DATASIZE: TYPE Bit Offset */
#define I3C_DMA_TX_DATASIZE_TYPE(regval)   (BITS(0,1) & ((uint32_t)(regval) << 0)) /*!< I3C DMA TX DATASIZE: TYPE Bit
                                                                                        Value */
#define I3C_DMA_TX_DATASIZE_TYPE_BYTE      I3C_DMA_TX_DATASIZE_TYPE(0) /*!< BYTE */
#define I3C_DMA_TX_DATASIZE_TYPE_WORD      I3C_DMA_TX_DATASIZE_TYPE(2) /*!< WORD */

/**
  * @brief Check the I3C dma_tx_datasize type bits parameters.
  * @param regval bits value to be checked.
  * @return
  *      - 0 This is not a valid type bits.
  *      - 1 This is a valid type bits.
  */
#define IS_I3C_DMA_TX_DATASIZE_TYPE(regval)                   (\
                                             ((regval) == I3C_DMA_TX_DATASIZE_TYPE_BYTE                ) || \
                                             ((regval) == I3C_DMA_TX_DATASIZE_TYPE_WORD                )  \
                                                 )

 /* ===== I3C TXFIFO_WM Register definition ===== */
#define I3C_TXFIFO_WM_CNT_MASK             BITS(0,3) /*!< I3C TXFIFO WM: CNT Bit Mask */
#define I3C_TXFIFO_WM_CNT_OFS              0U        /*!< I3C TXFIFO WM: CNT Bit Offset */
#define I3C_TXFIFO_WM_CNT(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0)) /*!< I3C TXFIFO WM: CNT Bit Value */

 /* ===== I3C RXFIFO_WM Register definition ===== */
#define I3C_RXFIFO_WM_CNT_MASK             BITS(0,3) /*!< I3C RXFIFO WM: CNT Bit Mask */
#define I3C_RXFIFO_WM_CNT_OFS              0U        /*!< I3C RXFIFO WM: CNT Bit Offset */
#define I3C_RXFIFO_WM_CNT(regval)          (BITS(0,3) & ((uint32_t)(regval) << 0)) /*!< I3C RXFIFO WM: CNT Bit Value */

 /* ===== I3C DEBUG Register definition ===== */
#define I3C_DEBUG_STATUS                   BITS(0,14)

 /* ===== I3C IP_VERSION Register definition ===== */
#define I3C_IP_VERSION_VERSION_NUM         BITS(0,31)

 /* ===== I3C START_SETUP_TIME Register definition ===== */
#define I3C_START_SETUP_TIME_VALUE_MASK    BITS(0,31) /*!< I3C START SETUP TIME: VALUE Bit Mask */
#define I3C_START_SETUP_TIME_VALUE_OFS     0U         /*!< I3C START SETUP TIME: VALUE Bit Offset */
#define I3C_START_SETUP_TIME_VALUE(regval) (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C START SETUP TIME: VALUE
                                                                                         Bit Value */

 /* ===== I3C START_HOLD_TIME Register definition ===== */
#define I3C_START_HOLD_TIME_VALUE_MASK     BITS(0,31) /*!< I3C START HOLD TIME: VALUE Bit Mask */
#define I3C_START_HOLD_TIME_VALUE_OFS      0U         /*!< I3C START HOLD TIME: VALUE Bit Offset */
#define I3C_START_HOLD_TIME_VALUE(regval)  (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C START HOLD TIME: VALUE
                                                                                         Bit Value */

 /* ===== I3C SDA_SETUP_TIME Register definition ===== */
#define I3C_SDA_SETUP_TIME_VALUE_MASK      BITS(0,31) /*!< I3C SDA SETUP TIME: VALUE Bit Mask */
#define I3C_SDA_SETUP_TIME_VALUE_OFS       0U         /*!< I3C SDA SETUP TIME: VALUE Bit Offset */
#define I3C_SDA_SETUP_TIME_VALUE(regval)   (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C SDA SETUP TIME: VALUE
                                                                                         Bit Value */

 /* ===== I3C SDA_HOLD_TIME Register definition ===== */
#define I3C_SDA_HOLD_TIME_VALUE_MASK       BITS(0,31) /*!< I3C SDA HOLD TIME: VALUE Bit Mask */
#define I3C_SDA_HOLD_TIME_VALUE_OFS        0U         /*!< I3C SDA HOLD TIME: VALUE Bit Offset */
#define I3C_SDA_HOLD_TIME_VALUE(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C SDA HOLD TIME: VALUE Bit
                                                                                         Value */

 /* ===== I3C SCL_HIGH_PERIOD Register definition ===== */
#define I3C_SCL_HIGH_PERIOD_VALUE_MASK     BITS(0,31) /*!< I3C SCL HIGH PERIOD: VALUE Bit Mask */
#define I3C_SCL_HIGH_PERIOD_VALUE_OFS      0U         /*!< I3C SCL HIGH PERIOD: VALUE Bit Offset */
#define I3C_SCL_HIGH_PERIOD_VALUE(regval)  (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C SCL HIGH PERIOD: VALUE
                                                                                         Bit Value */

 /* ===== I3C SCL_LOW_PERIOD Register definition ===== */
#define I3C_SCL_LOW_PERIOD_VALUE_MASK      BITS(0,31) /*!< I3C SCL LOW PERIOD: VALUE Bit Mask */
#define I3C_SCL_LOW_PERIOD_VALUE_OFS       0U         /*!< I3C SCL LOW PERIOD: VALUE Bit Offset */
#define I3C_SCL_LOW_PERIOD_VALUE(regval)   (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C SCL LOW PERIOD: VALUE
                                                                                         Bit Value */

 /* ===== I3C STOP_SETUP_TIME Register definition ===== */
#define I3C_STOP_SETUP_TIME_VALUE_MASK     BITS(0,31) /*!< I3C STOP SETUP TIME: VALUE Bit Mask */
#define I3C_STOP_SETUP_TIME_VALUE_OFS      0U         /*!< I3C STOP SETUP TIME: VALUE Bit Offset */
#define I3C_STOP_SETUP_TIME_VALUE(regval)  (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C STOP SETUP TIME: VALUE
                                                                                         Bit Value */

 /* ===== I3C BUS_FREE_TIME Register definition ===== */
#define I3C_BUS_FREE_TIME_VALUE_MASK       BITS(0,31) /*!< I3C BUS FREE TIME: VALUE Bit Mask */
#define I3C_BUS_FREE_TIME_VALUE_OFS        0U         /*!< I3C BUS FREE TIME: VALUE Bit Offset */
#define I3C_BUS_FREE_TIME_VALUE(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C BUS FREE TIME: VALUE Bit
                                                                                         Value */

 /* ===== I3C RX_SADDR Register definition ===== */
#define I3C_RX_SADDR_RX_SADDR_MASK         BITS(0,31) /*!< I3C RX SADDR: RX_SADDR Bit Mask */
#define I3C_RX_SADDR_RX_SADDR_OFS          0U         /*!< I3C RX SADDR: RX_SADDR Bit Offset */
#define I3C_RX_SADDR_RX_SADDR(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C RX SADDR: RX_SADDR Bit
                                                                                         Value */

 /* ===== I3C RX_SADDR_HI Register definition ===== */
#define I3C_RX_SADDR_HI_RX_SADDR_MASK      BITS(0,31) /*!< I3C RX SADDR HI: RX_SADDR Bit Mask */
#define I3C_RX_SADDR_HI_RX_SADDR_OFS       0U         /*!< I3C RX SADDR HI: RX_SADDR Bit Offset */
#define I3C_RX_SADDR_HI_RX_SADDR(regval)   (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C RX SADDR HI: RX_SADDR
                                                                                         Bit Value */

 /* ===== I3C RX_SIZE Register definition ===== */
#define I3C_RX_SIZE_RX_SIZE_MASK           BITS(0,19) /*!< I3C RX SIZE: RX_SIZE Bit Mask */
#define I3C_RX_SIZE_RX_SIZE_OFS            0U         /*!< I3C RX SIZE: RX_SIZE Bit Offset */
#define I3C_RX_SIZE_RX_SIZE(regval)        (BITS(0,19) & ((uint32_t)(regval) << 0)) /*!< I3C RX SIZE: RX_SIZE Bit
                                                                                         Value */

 /* ===== I3C RX_CFG Register definition ===== */
#define I3C_RX_CFG_RX_CONTINUOUS           BIT(0) /*!< RX channel continuous mode bitfield -1'b0: disable -1'b1:
                                                       enable */
#define I3C_RX_CFG_RX_CONTINUOUS_OFS       0U     /*!< I3C RX CFG: RX_CONTINUOUS Bit Offset */
#define I3C_RX_CFG_RX_CONTINUOUS_VAL(regval)    (BIT(0) & ((uint32_t)(regval) << 0)) /*!< I3C RX CFG: RX_CONTINUOUS
                                                                                          Bit Value */
#define I3C_RX_CFG_RX_CONTINUOUS_DISABLE   0x0UL  /*!< DISABLE */
#define I3C_RX_CFG_RX_CONTINUOUS_ENABLE    BIT(0) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_rx_cfg rx_continuous bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_continuous bit.
  *      - 1 This is a valid rx_continuous bit.
  */
#define IS_I3C_I2C_RX_CFG_RX_CONTINUOUS(regval)          (\
                                    ((regval) == I3C_RX_CFG_RX_CONTINUOUS_DISABLE             ) || \
                                    ((regval) == I3C_RX_CFG_RX_CONTINUOUS_ENABLE              )  \
                                                 )

#define I3C_RX_CFG_RX_EN                   BIT(1) /*!< RX channel enable and start transfer bitfield: -1'b0: disable
                                                       -1'b1: enable */
#define I3C_RX_CFG_RX_EN_OFS               1U     /*!< I3C RX CFG: RX_EN Bit Offset */
#define I3C_RX_CFG_RX_EN_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C RX CFG: RX_EN Bit Value */
#define I3C_RX_CFG_RX_EN_DISABLE           0x0UL  /*!< DISABLE */
#define I3C_RX_CFG_RX_EN_ENABLE            BIT(1) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_rx_cfg rx_en bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_en bit.
  *      - 1 This is a valid rx_en bit.
  */
#define IS_I3C_I2C_RX_CFG_RX_EN(regval)                  (\
                                            ((regval) == I3C_RX_CFG_RX_EN_DISABLE             ) || \
                                            ((regval) == I3C_RX_CFG_RX_EN_ENABLE              )  \
                                                 )

#define I3C_RX_CFG_RX_PENDING              BIT(2)               /*!< RX transfer pending in queue status flag: -1'b0:
                                                                     no_pending: no pending transfer in the queue
                                                                     -1'b1: pending transfer in the queue */
#define I3C_RX_CFG_RX_PENDING_NO_PENDING   ((uint32_t)(0) << 2) /*!< NO_PENDING */
#define I3C_RX_CFG_RX_PENDING_PENDING      ((uint32_t)(1) << 2) /*!< PENDING */

/**
  * @brief Check the I3C i2c_rx_cfg rx_pending bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_pending bit.
  *      - 1 This is a valid rx_pending bit.
  */
#define IS_I3C_I2C_RX_CFG_RX_PENDING(regval)             (\
                                       ((regval) == I3C_RX_CFG_RX_PENDING_NO_PENDING          ) || \
                                       ((regval) == I3C_RX_CFG_RX_PENDING_PENDING             )  \
                                                 )

#define I3C_RX_CFG_RX_CLR                  BIT(3) /*!< RX channel clear and stop transfer: -1'b0: disable -1'b1:
                                                       enable stop and clear the on-going transfer Note: This flag
                                                       will fall when clear done. */
#define I3C_RX_CFG_RX_CLR_OFS              3U     /*!< I3C RX CFG: RX_CLR Bit Offset */
#define I3C_RX_CFG_RX_CLR_VAL(regval)      (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C RX CFG: RX_CLR Bit Value */
#define I3C_RX_CFG_RX_CLR_DISABLE          0x0UL  /*!< DISABLE */
#define I3C_RX_CFG_RX_CLR_ENABLE           BIT(3) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_rx_cfg rx_clr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid rx_clr bit.
  *      - 1 This is a valid rx_clr bit.
  */
#define IS_I3C_I2C_RX_CFG_RX_CLR(regval)                 (\
                                           ((regval) == I3C_RX_CFG_RX_CLR_DISABLE             ) || \
                                           ((regval) == I3C_RX_CFG_RX_CLR_ENABLE              )  \
                                                 )

 /* ===== I3C TX_SADDR Register definition ===== */
#define I3C_TX_SADDR_TX_SADDR_MASK         BITS(0,31) /*!< I3C TX SADDR: TX_SADDR Bit Mask */
#define I3C_TX_SADDR_TX_SADDR_OFS          0U         /*!< I3C TX SADDR: TX_SADDR Bit Offset */
#define I3C_TX_SADDR_TX_SADDR(regval)      (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C TX SADDR: TX_SADDR Bit
                                                                                         Value */

 /* ===== I3C TX_SADDR_HI Register definition ===== */
#define I3C_TX_SADDR_HI_TX_SADDR_MASK      BITS(0,31) /*!< I3C TX SADDR HI: TX_SADDR Bit Mask */
#define I3C_TX_SADDR_HI_TX_SADDR_OFS       0U         /*!< I3C TX SADDR HI: TX_SADDR Bit Offset */
#define I3C_TX_SADDR_HI_TX_SADDR(regval)   (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C TX SADDR HI: TX_SADDR
                                                                                         Bit Value */

 /* ===== I3C TX_SIZE Register definition ===== */
#define I3C_TX_SIZE_TX_SIZE_MASK           BITS(0,19) /*!< I3C TX SIZE: TX_SIZE Bit Mask */
#define I3C_TX_SIZE_TX_SIZE_OFS            0U         /*!< I3C TX SIZE: TX_SIZE Bit Offset */
#define I3C_TX_SIZE_TX_SIZE(regval)        (BITS(0,19) & ((uint32_t)(regval) << 0)) /*!< I3C TX SIZE: TX_SIZE Bit
                                                                                         Value */

 /* ===== I3C TX_CFG Register definition ===== */
#define I3C_TX_CFG_TX_CONTINUOUS           BIT(0) /*!< TX channel continuous mode bitfield -1'b0: disable -1'b1:
                                                       enable */
#define I3C_TX_CFG_TX_CONTINUOUS_OFS       0U     /*!< I3C TX CFG: TX_CONTINUOUS Bit Offset */
#define I3C_TX_CFG_TX_CONTINUOUS_VAL(regval)    (BIT(0) & ((uint32_t)(regval) << 0)) /*!< I3C TX CFG: TX_CONTINUOUS
                                                                                          Bit Value */
#define I3C_TX_CFG_TX_CONTINUOUS_DISABLE   0x0UL  /*!< DISABLE */
#define I3C_TX_CFG_TX_CONTINUOUS_ENABLE    BIT(0) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_tx_cfg tx_continuous bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_continuous bit.
  *      - 1 This is a valid tx_continuous bit.
  */
#define IS_I3C_I2C_TX_CFG_TX_CONTINUOUS(regval)          (\
                                    ((regval) == I3C_TX_CFG_TX_CONTINUOUS_DISABLE             ) || \
                                    ((regval) == I3C_TX_CFG_TX_CONTINUOUS_ENABLE              )  \
                                                 )

#define I3C_TX_CFG_TX_EN                   BIT(1) /*!< TX channel enable and start transfer bitfield: -1'b0: disable
                                                       -1'b1: enable */
#define I3C_TX_CFG_TX_EN_OFS               1U     /*!< I3C TX CFG: TX_EN Bit Offset */
#define I3C_TX_CFG_TX_EN_VAL(regval)       (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C TX CFG: TX_EN Bit Value */
#define I3C_TX_CFG_TX_EN_DISABLE           0x0UL  /*!< DISABLE */
#define I3C_TX_CFG_TX_EN_ENABLE            BIT(1) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_tx_cfg tx_en bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_en bit.
  *      - 1 This is a valid tx_en bit.
  */
#define IS_I3C_I2C_TX_CFG_TX_EN(regval)                  (\
                                            ((regval) == I3C_TX_CFG_TX_EN_DISABLE             ) || \
                                            ((regval) == I3C_TX_CFG_TX_EN_ENABLE              )  \
                                                 )

#define I3C_TX_CFG_TX_PENDING              BIT(2)               /*!< RX transfer pending in queue status flag: -1'b0:
                                                                     no_pending no pending transfer in the queue
                                                                     -1'b1: pending transfer in the queue */
#define I3C_TX_CFG_TX_PENDING_NO_PENDING   ((uint32_t)(0) << 2) /*!< NO_PENDING */
#define I3C_TX_CFG_TX_PENDING_PENDING      ((uint32_t)(1) << 2) /*!< PENDING */

/**
  * @brief Check the I3C i2c_tx_cfg tx_pending bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_pending bit.
  *      - 1 This is a valid tx_pending bit.
  */
#define IS_I3C_I2C_TX_CFG_TX_PENDING(regval)             (\
                                       ((regval) == I3C_TX_CFG_TX_PENDING_NO_PENDING          ) || \
                                       ((regval) == I3C_TX_CFG_TX_PENDING_PENDING             )  \
                                                 )

#define I3C_TX_CFG_TX_CLR                  BIT(3) /*!< TX channel clear and stop transfer: -1'b0: disable -1'b1:
                                                       enable stop and clear the on-going transfer Note: This flag
                                                       will fall when clear done. */
#define I3C_TX_CFG_TX_CLR_OFS              3U     /*!< I3C TX CFG: TX_CLR Bit Offset */
#define I3C_TX_CFG_TX_CLR_VAL(regval)      (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C TX CFG: TX_CLR Bit Value */
#define I3C_TX_CFG_TX_CLR_DISABLE          0x0UL  /*!< DISABLE */
#define I3C_TX_CFG_TX_CLR_ENABLE           BIT(3) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_tx_cfg tx_clr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tx_clr bit.
  *      - 1 This is a valid tx_clr bit.
  */
#define IS_I3C_I2C_TX_CFG_TX_CLR(regval)                 (\
                                           ((regval) == I3C_TX_CFG_TX_CLR_DISABLE             ) || \
                                           ((regval) == I3C_TX_CFG_TX_CLR_ENABLE              )  \
                                                 )

 /* ===== I3C CMD_SADDR Register definition ===== */
#define I3C_CMD_SADDR_CMD_SADDR_MASK       BITS(0,31) /*!< I3C CMD SADDR: CMD_SADDR Bit Mask */
#define I3C_CMD_SADDR_CMD_SADDR_OFS        0U         /*!< I3C CMD SADDR: CMD_SADDR Bit Offset */
#define I3C_CMD_SADDR_CMD_SADDR(regval)    (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C CMD SADDR: CMD_SADDR Bit
                                                                                         Value */

 /* ===== I3C CMD_SADDR_HI Register definition ===== */
#define I3C_CMD_SADDR_HI_CMD_SADDR_MASK    BITS(0,31) /*!< I3C CMD SADDR HI: CMD_SADDR Bit Mask */
#define I3C_CMD_SADDR_HI_CMD_SADDR_OFS     0U         /*!< I3C CMD SADDR HI: CMD_SADDR Bit Offset */
#define I3C_CMD_SADDR_HI_CMD_SADDR(regval) (BITS(0,31) & ((uint32_t)(regval) << 0)) /*!< I3C CMD SADDR HI: CMD_SADDR
                                                                                         Bit Value */

 /* ===== I3C CMD_SIZE Register definition ===== */
#define I3C_CMD_SIZE_CMD_SIZE_MASK         BITS(0,19) /*!< I3C CMD SIZE: CMD_SIZE Bit Mask */
#define I3C_CMD_SIZE_CMD_SIZE_OFS          0U         /*!< I3C CMD SIZE: CMD_SIZE Bit Offset */
#define I3C_CMD_SIZE_CMD_SIZE(regval)      (BITS(0,19) & ((uint32_t)(regval) << 0)) /*!< I3C CMD SIZE: CMD_SIZE Bit
                                                                                         Value */

 /* ===== I3C CMD_CFG Register definition ===== */
#define I3C_CMD_CFG_CMD_CONTINUOUS         BIT(0) /*!< CMD channel continuous mode bitfield -1'b0: disable -1'b1:
                                                       enable */
#define I3C_CMD_CFG_CMD_CONTINUOUS_OFS     0U     /*!< I3C CMD CFG: CMD_CONTINUOUS Bit Offset */
#define I3C_CMD_CFG_CMD_CONTINUOUS_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0)) /*!< I3C CMD CFG: CMD_CONTINUOUS
                                                                                          Bit Value */
#define I3C_CMD_CFG_CMD_CONTINUOUS_DISABLE 0x0UL  /*!< DISABLE */
#define I3C_CMD_CFG_CMD_CONTINUOUS_ENABLE  BIT(0) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_cmd_cfg cmd_continuous bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cmd_continuous bit.
  *      - 1 This is a valid cmd_continuous bit.
  */
#define IS_I3C_I2C_CMD_CFG_CMD_CONTINUOUS(regval)         (\
                                   ((regval) == I3C_CMD_CFG_CMD_CONTINUOUS_DISABLE             ) || \
                                   ((regval) == I3C_CMD_CFG_CMD_CONTINUOUS_ENABLE              )  \
                                                 )

#define I3C_CMD_CFG_CMD_EN                 BIT(1) /*!< CMD channel enable and start transfer bitfield: -1'b0: disable
                                                       -1'b1: enable */
#define I3C_CMD_CFG_CMD_EN_OFS             1U     /*!< I3C CMD CFG: CMD_EN Bit Offset */
#define I3C_CMD_CFG_CMD_EN_VAL(regval)     (BIT(1) & ((uint32_t)(regval) << 1)) /*!< I3C CMD CFG: CMD_EN Bit Value */
#define I3C_CMD_CFG_CMD_EN_DISABLE         0x0UL  /*!< DISABLE */
#define I3C_CMD_CFG_CMD_EN_ENABLE          BIT(1) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_cmd_cfg cmd_en bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cmd_en bit.
  *      - 1 This is a valid cmd_en bit.
  */
#define IS_I3C_I2C_CMD_CFG_CMD_EN(regval)                 (\
                                           ((regval) == I3C_CMD_CFG_CMD_EN_DISABLE             ) || \
                                           ((regval) == I3C_CMD_CFG_CMD_EN_ENABLE              )  \
                                                 )

#define I3C_CMD_CFG_CMD_PENDING            BIT(2)               /*!< CMD transfer pending in queue status flag:
                                                                     -1'b0: disable no pending transfer in the queue
                                                                     -1'b1: enable pending transfer in the queue */
#define I3C_CMD_CFG_CMD_PENDING_DISABLE    ((uint32_t)(0) << 2) /*!< DISABLE */
#define I3C_CMD_CFG_CMD_PENDING_ENABLE     ((uint32_t)(1) << 2) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_cmd_cfg cmd_pending bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cmd_pending bit.
  *      - 1 This is a valid cmd_pending bit.
  */
#define IS_I3C_I2C_CMD_CFG_CMD_PENDING(regval)            (\
                                      ((regval) == I3C_CMD_CFG_CMD_PENDING_DISABLE             ) || \
                                      ((regval) == I3C_CMD_CFG_CMD_PENDING_ENABLE              )  \
                                                 )

#define I3C_CMD_CFG_CMD_CLR                BIT(3) /*!< CMD channel clear and stop transfer: -1'b0: disable -1'b1:
                                                       ebable stop and clear the on-going transfer */
#define I3C_CMD_CFG_CMD_CLR_OFS            3U     /*!< I3C CMD CFG: CMD_CLR Bit Offset */
#define I3C_CMD_CFG_CMD_CLR_VAL(regval)    (BIT(3) & ((uint32_t)(regval) << 3)) /*!< I3C CMD CFG: CMD_CLR Bit Value */
#define I3C_CMD_CFG_CMD_CLR_DISABLE        0x0UL  /*!< DISABLE */
#define I3C_CMD_CFG_CMD_CLR_EBABLE         BIT(3) /*!< EBABLE */

/**
  * @brief Check the I3C i2c_cmd_cfg cmd_clr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid cmd_clr bit.
  *      - 1 This is a valid cmd_clr bit.
  */
#define IS_I3C_I2C_CMD_CFG_CMD_CLR(regval)                (\
                                          ((regval) == I3C_CMD_CFG_CMD_CLR_DISABLE             ) || \
                                          ((regval) == I3C_CMD_CFG_CMD_CLR_EBABLE              )  \
                                                 )

 /* ===== I3C I2C_ADVANCED_SETUP Register definition ===== */
#define I3C_I2C_ADVANCED_SETUP_WKUPEN      BIT(0) /*!< The i2c wake up enable from low power mode: -1'b0:disable
                                                       wakeup from low power mode. -1'b1:enable wakeup from low power
                                                       mode. */
#define I3C_I2C_ADVANCED_SETUP_WKUPEN_OFS  0U     /*!< I3C I2C ADVANCED SETUP: WKUPEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_WKUPEN_VAL(regval)   (BIT(0) & ((uint32_t)(regval) << 0))
        /*!< I3C I2C ADVANCED SETUP: WKUPEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_WKUPEN_DISABLE   0x0UL  /*!< DISABLE */
#define I3C_I2C_ADVANCED_SETUP_WKUPEN_ENABLE    BIT(0) /*!< ENABLE */

/**
  * @brief Check the I3C i2c_advanced_setup wkupen bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid wkupen bit.
  *      - 1 This is a valid wkupen bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_WKUPEN(regval)                 (\
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_WKUPEN_DISABLE             ) || \
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_WKUPEN_ENABLE              )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_SBCEN       BIT(1) /*!< The slave device byte control mode enable: -1'b0:disable slave
                                                       device byte control mode. -1'b1:enable slave device byte
                                                       control mode. */
#define I3C_I2C_ADVANCED_SETUP_SBCEN_OFS   1U     /*!< I3C I2C ADVANCED SETUP: SBCEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_SBCEN_VAL(regval)    (BIT(1) & ((uint32_t)(regval) << 1))
        /*!< I3C I2C ADVANCED SETUP: SBCEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_SBCEN_DISABLE    0x0UL /*!< DISABLE */
#define I3C_I2C_ADVANCED_SETUP_SBCEN_ENABLE BIT(1)    /*!< ENABLE */

/**
  * @brief Check the I3C i2c_advanced_setup sbcen bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid sbcen bit.
  *      - 1 This is a valid sbcen bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_SBCEN(regval)                  (\
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SBCEN_DISABLE             ) || \
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SBCEN_ENABLE              )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_PECEN       BIT(2) /*!< The packet error check enable: -1'b0:disable packet error
                                                       check. -1'b1:enable packet error check. */
#define I3C_I2C_ADVANCED_SETUP_PECEN_OFS   2U     /*!< I3C I2C ADVANCED SETUP: PECEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_PECEN_VAL(regval)    (BIT(2) & ((uint32_t)(regval) << 2))
        /*!< I3C I2C ADVANCED SETUP: PECEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_PECEN_DISABLE    0x0UL /*!< DISABLE */
#define I3C_I2C_ADVANCED_SETUP_PECEN_ENABLE BIT(2)    /*!< ENABLE */

/**
  * @brief Check the I3C i2c_advanced_setup pecen bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid pecen bit.
  *      - 1 This is a valid pecen bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_PECEN(regval)                  (\
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_PECEN_DISABLE             ) || \
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_PECEN_ENABLE              )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_PECIRQ      BIT(3) /*!< The packet error check byte request flag -1'b0:turn off the
                                                       transmission of packet error check byte. -1'b1:request the
                                                       transmission of packet error check byte. Note: writting 0 is
                                                       invalid. this bit is invalid when continuous=1 this bit is
                                                       invalid when sbc=1 This bit is cleared by hardware when PEC
                                                       transmission is completed. */
#define I3C_I2C_ADVANCED_SETUP_PECIRQ_OFS  3U     /*!< I3C I2C ADVANCED SETUP: PECIRQ Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_PECIRQ_VAL(regval)   (BIT(3) & ((uint32_t)(regval) << 3))
        /*!< I3C I2C ADVANCED SETUP: PECIRQ Bit Value */
#define I3C_I2C_ADVANCED_SETUP_PECIRQ_TURN 0x0UL       /*!< TURN */
#define I3C_I2C_ADVANCED_SETUP_PECIRQ_REQUEST   BIT(3) /*!< REQUEST */

/**
  * @brief Check the I3C i2c_advanced_setup pecirq bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid pecirq bit.
  *      - 1 This is a valid pecirq bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_PECIRQ(regval)                 (\
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_PECIRQ_TURN                ) || \
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_PECIRQ_REQUEST             )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_SMDEN       BIT(4) /*!< The SMBus default address enable: -1'b1:enable default
                                                       address. -1'b0:disable default address. */
#define I3C_I2C_ADVANCED_SETUP_SMDEN_OFS   4U     /*!< I3C I2C ADVANCED SETUP: SMDEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_SMDEN_VAL(regval)    (BIT(4) & ((uint32_t)(regval) << 4))
        /*!< I3C I2C ADVANCED SETUP: SMDEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_SMDEN_ENABLE BIT(4)    /*!< ENABLE */
#define I3C_I2C_ADVANCED_SETUP_SMDEN_DISABLE    0x0UL /*!< DISABLE */

/**
  * @brief Check the I3C i2c_advanced_setup smden bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid smden bit.
  *      - 1 This is a valid smden bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_SMDEN(regval)                  (\
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SMDEN_ENABLE              ) || \
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SMDEN_DISABLE             )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_SMHEN       BIT(5) /*!< The SMBus host address enable: -1'b1:enable host address.
                                                       -1'b0:disable host address. */
#define I3C_I2C_ADVANCED_SETUP_SMHEN_OFS   5U     /*!< I3C I2C ADVANCED SETUP: SMHEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_SMHEN_VAL(regval)    (BIT(5) & ((uint32_t)(regval) << 5))
        /*!< I3C I2C ADVANCED SETUP: SMHEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_SMHEN_ENABLE BIT(5)    /*!< ENABLE */
#define I3C_I2C_ADVANCED_SETUP_SMHEN_DISABLE    0x0UL /*!< DISABLE */

/**
  * @brief Check the I3C i2c_advanced_setup smhen bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid smhen bit.
  *      - 1 This is a valid smhen bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_SMHEN(regval)                  (\
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SMHEN_ENABLE              ) || \
                                            ((regval) == I3C_I2C_ADVANCED_SETUP_SMHEN_DISABLE             )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_TIDLEN      BIT(6) /*!< The SMBus IDLE timeout or SCL low timeout enable: -1'b1:IDLE
                                                       timeout -1'b0:SCL low timeout */
#define I3C_I2C_ADVANCED_SETUP_TIDLEN_OFS  6U     /*!< I3C I2C ADVANCED SETUP: TIDLEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_TIDLEN_VAL(regval)   (BIT(6) & ((uint32_t)(regval) << 6))
        /*!< I3C I2C ADVANCED SETUP: TIDLEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_TIDLEN_IDLE BIT(6) /*!< IDLE */
#define I3C_I2C_ADVANCED_SETUP_TIDLEN_SCL  0x0UL  /*!< SCL */

/**
  * @brief Check the I3C i2c_advanced_setup tidlen bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid tidlen bit.
  *      - 1 This is a valid tidlen bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_TIDLEN(regval)                 (\
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_TIDLEN_IDLE                ) || \
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_TIDLEN_SCL                 )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_TEXTEN      BIT(7) /*!< The SMBus stretch SCL low timeout enable: -1'b1:enable
                                                       -1'b0:disable */
#define I3C_I2C_ADVANCED_SETUP_TEXTEN_OFS  7U     /*!< I3C I2C ADVANCED SETUP: TEXTEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_TEXTEN_VAL(regval)   (BIT(7) & ((uint32_t)(regval) << 7))
        /*!< I3C I2C ADVANCED SETUP: TEXTEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_TEXTEN_ENABLE    BIT(7) /*!< ENABLE */
#define I3C_I2C_ADVANCED_SETUP_TEXTEN_DISABLE   0x0UL  /*!< DISABLE */

/**
  * @brief Check the I3C i2c_advanced_setup texten bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid texten bit.
  *      - 1 This is a valid texten bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_TEXTEN(regval)                 (\
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_TEXTEN_ENABLE              ) || \
                                           ((regval) == I3C_I2C_ADVANCED_SETUP_TEXTEN_DISABLE             )  \
                                                 )

#define I3C_I2C_ADVANCED_SETUP_TEXT_NUM_MASK    BITS(8,19) /*!< I3C I2C ADVANCED SETUP: TEXT_NUM Bit Mask */
#define I3C_I2C_ADVANCED_SETUP_TEXT_NUM_OFS 8U             /*!< I3C I2C ADVANCED SETUP: TEXT_NUM Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_TEXT_NUM(regval) (BITS(8,19) & ((uint32_t)(regval) << 8))
        /*!< I3C I2C ADVANCED SETUP: TEXT_NUM Bit Value */
#define I3C_I2C_ADVANCED_SETUP_ALERTEN     BIT(20) /*!< The SMBus alert transfer enable: -1'b1:enable -1'b0:disable */
#define I3C_I2C_ADVANCED_SETUP_ALERTEN_OFS 20U     /*!< I3C I2C ADVANCED SETUP: ALERTEN Bit Offset */
#define I3C_I2C_ADVANCED_SETUP_ALERTEN_VAL(regval)  (BIT(20) & ((uint32_t)(regval) << 20))
        /*!< I3C I2C ADVANCED SETUP: ALERTEN Bit Value */
#define I3C_I2C_ADVANCED_SETUP_ALERTEN_ENABLE   BIT(20) /*!< ENABLE */
#define I3C_I2C_ADVANCED_SETUP_ALERTEN_DISABLE  0x0UL   /*!< DISABLE */

/**
  * @brief Check the I3C i2c_advanced_setup alerten bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid alerten bit.
  *      - 1 This is a valid alerten bit.
  */
#define IS_I3C_I2C_ADVANCED_SETUP_ALERTEN(regval)                (\
                                          ((regval) == I3C_I2C_ADVANCED_SETUP_ALERTEN_ENABLE              ) || \
                                          ((regval) == I3C_I2C_ADVANCED_SETUP_ALERTEN_DISABLE             )  \
                                                 )

 /* ===== I3C I2C_ADVANCED_STATUS Register definition ===== */
#define I3C_I2C_ADVANCED_STATUS_PECERR     BIT(0) /*!< The packet error check status: -1'b0:correct PEC.
                                                       -1'b1:incorrect PEC. */
#define I3C_I2C_ADVANCED_STATUS_PECERR_OFS 0U     /*!< I3C I2C ADVANCED STATUS: PECERR Bit Offset */
#define I3C_I2C_ADVANCED_STATUS_PECERR_VAL(regval)  (BIT(0) & ((uint32_t)(regval) << 0))
        /*!< I3C I2C ADVANCED STATUS: PECERR Bit Value */

/**
  * @brief Check the I3C i2c_advanced_status pecerr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid pecerr bit.
  *      - 1 This is a valid pecerr bit.
  */
#define IS_I3C_I2C_ADVANCED_STATUS_PECERR(regval)                 (\
                                                 )

#define I3C_I2C_ADVANCED_STATUS_PECBYTE    BITS(1,8)
#define I3C_I2C_ADVANCED_STATUS_ALERT_STUS BIT(9)  /*!< The SMBus alert status: -1'b1:smbus alert detected
                                                        -1'b0:smbus not alert detected */
#define I3C_I2C_ADVANCED_STATUS_ALERT_STUS_OFS  9U /*!< I3C I2C ADVANCED STATUS: ALERT_STUS Bit Offset */
#define I3C_I2C_ADVANCED_STATUS_ALERT_STUS_VAL(regval)  (BIT(9) & ((uint32_t)(regval) << 9))
        /*!< I3C I2C ADVANCED STATUS: ALERT_STUS Bit Value */

/**
  * @brief Check the I3C i2c_advanced_status alert_stus bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid alert_stus bit.
  *      - 1 This is a valid alert_stus bit.
  */
#define IS_I3C_I2C_ADVANCED_STATUS_ALERT_STUS(regval)             (\
                                                 )

#define I3C_I2C_ADVANCED_STATUS_SBC_TCR    BIT(10) /*!< Slave byte control transfer done flag: -1'b1:transfer done
                                                        -1'b0:transfer not done */
#define I3C_I2C_ADVANCED_STATUS_SBC_TCR_OFS 10U    /*!< I3C I2C ADVANCED STATUS: SBC_TCR Bit Offset */
#define I3C_I2C_ADVANCED_STATUS_SBC_TCR_VAL(regval) (BIT(10) & ((uint32_t)(regval) << 10))
        /*!< I3C I2C ADVANCED STATUS: SBC_TCR Bit Value */

/**
  * @brief Check the I3C i2c_advanced_status sbc_tcr bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid sbc_tcr bit.
  *      - 1 This is a valid sbc_tcr bit.
  */
#define IS_I3C_I2C_ADVANCED_STATUS_SBC_TCR(regval)                (\
                                                 )

#define I3C_I2C_ADVANCED_STATUS_PEC_BYTE_TC BIT(11) /*!< PEC byte control transfer done flag: -1'b1:transfer done
                                                         -1'b0:transfer not done */
#define I3C_I2C_ADVANCED_STATUS_PEC_BYTE_TC_OFS 11U /*!< I3C I2C ADVANCED STATUS: PEC_BYTE_TC Bit Offset */
#define I3C_I2C_ADVANCED_STATUS_PEC_BYTE_TC_VAL(regval) (BIT(11) & ((uint32_t)(regval) << 11))
        /*!< I3C I2C ADVANCED STATUS: PEC_BYTE_TC Bit Value */

/**
  * @brief Check the I3C i2c_advanced_status pec_byte_tc bit parameters.
  * @param regval bit value to be checked.
  * @return
  *      - 0 This is not a valid pec_byte_tc bit.
  *      - 1 This is a valid pec_byte_tc bit.
  */
#define IS_I3C_I2C_ADVANCED_STATUS_PEC_BYTE_TC(regval)            (\
                                                 )

/* I3C control enable status input parameter check */
#define IS_I3C_CONTROLSTATUS(status)       (((status) == DISABLE) || ((status) == ENABLE))
#define IS_I3C_SPEED(speed)  \
                             (((speed) == I3C_SPEED_100K) || ((speed) == I3C_SPEED_400K) || ((speed) == I3C_SPEED_1M) \
                             || ((speed) == I3C_SPEED_4M))
#define ROUND(x)                           ((int)((x) + 0.5))
#define I3C_CHECK_MST_STATE(I3Cx, MST_STATE)    (((I3Cx)->STATUS & I3C_STATUS_MASTER_STATE) == MST_STATE)
/* ===== I3C exported functions ===== */
/**
  * @brief  Request a repeated START condition for the next transfer.
  */
/* ===== I3C exported functions ===== */
/**
  * @brief  Request a repeated START condition for the next transfer.
  */
/* ===== I3C exported functions ===== */
/**
  * @brief  Request a repeated START condition for the next transfer.
  */
void i3c_restart_cmd(void);

/**
  * @brief I3C set rx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param rx_size i3c rx size
  */
void i3c_set_rx_size(I3C_TypeDef *I3Cx, uint32_t rx_size);

/**
  * @brief I3C set rx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return size i3c rx size
  */
uint32_t i3c_get_rx_size(I3C_TypeDef *I3Cx);

/**
  * @brief I3C set tx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param tx_size i3c tx size
  */
void i3c_set_tx_size(I3C_TypeDef *I3Cx, uint32_t tx_size);

/**
  * @brief I3C set tx size
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return size i3c tx size
  */
uint32_t i3c_get_tx_size(I3C_TypeDef *I3Cx);

/**
  * @brief I3C write enable
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_write_en(I3C_TypeDef *I3Cx);

/**
  * @brief I3C read enable
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_read_en(I3C_TypeDef *I3Cx);

/**
  * @brief I3C timeout enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_time_out_en(I3C_TypeDef *I3Cx, ControlStatus status);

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
void i3c_interrupt_en(I3C_TypeDef *I3Cx, uint32_t interrupt, ControlStatus status);

/**
  * @brief I3C interrupt clear
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param starus
  *     \arg I3C_INT_CLR_EOT
  *     \arg I3C_INT_CLR_ARBITRATION_LOST
  *     \arg I3C_INT_CLR_TIME_OUT
  */
void i3c_int_status_clear(I3C_TypeDef *I3Cx, uint32_t starus);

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
FlagStatus i3c_get_int_status(I3C_TypeDef *I3Cx, uint32_t interrupt);

/**
  * @brief I3C time out num config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param num time out number
  */
void i3c_time_out_cfg(I3C_TypeDef *I3Cx, uint16_t num);

/**
  * @brief I3C software reset
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_soft_reset_en(I3C_TypeDef *I3Cx);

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
FlagStatus i3c_get_status(I3C_TypeDef *I3Cx, uint32_t status);

/**
  * @brief I3C clear status
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg I3C_STATUS_ARB_LOST
  *     \arg I3C_STATUS_EOT
  *     \arg I3C_STATUS_TIME_OUT
  *     \arg I3C_STATUS_ADDR_MATCH
  */
void i3c_status_clear(I3C_TypeDef *I3Cx, uint32_t status);

/**
  * @brief I3C send start commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_start(I3C_TypeDef *I3Cx);

/**
  * @brief I3C send restart commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_restart(I3C_TypeDef *I3Cx);

/**
  * @brief I3C send stop commond
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_stop(I3C_TypeDef *I3Cx);

/**
  * @brief I3C get stop send status
  * @param I3Cx where x can be to select the I3C peripheral.
  */
void i3c_wait_stop_over(I3C_TypeDef *I3Cx);

/**
  * @brief I3C ACK ENABLE
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_ack(I3C_TypeDef *I3Cx, ControlStatus status);

/**
  * @brief  Calculate the I3C timing parameters from the kernel clock and bus speed.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that contains the
  *         clock and speed configuration used for the calculation.
  */
void i3c_calc_time(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init);

/**
  * @brief  Load the calculated timing parameters into the I3C timing registers.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that contains the
  *         timing configuration to be applied.
  */
void i3c_set_time(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init);

/**
  * @brief  Initializes the I3Cx peripheral according to the specified
  *         parameters in the I3C_InitStruct.
  * @param  I3Cx where x can be to select the I3C peripheral.
  * @param  init pointer to a I3C_InitTypeDef structure that
  *         contains the configuration information for the specified I3C peripheral.
  */
void i3c_init(I3C_TypeDef *I3Cx, I3C_InitTypeDef *init);

/**
  * @brief I3C set rx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param rx_size i3c rx fifo watermark count
  */
void i3c_set_rx_fifo_wm_cnt(I3C_TypeDef *I3Cx, uint8_t rx_size);

/**
  * @brief I3C get rx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return rx_size
  */
uint8_t i3c_get_rx_fifo_wm_cnt(I3C_TypeDef *I3Cx);

/**
  * @brief I3C set tx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param tx_size i3c tx fifo watermark count
  */
void i3c_set_tx_fifo_wm_cnt(I3C_TypeDef *I3Cx, uint8_t tx_size);

/**
  * @brief I3C get tx fifo watermark count
  * @param I3Cx where x can be to select the I3C peripheral.
  * @return tx_size
  */
uint8_t i3c_get_tx_fifo_wm_cnt(I3C_TypeDef *I3Cx);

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
int8_t i3c_send_slave_addr(I3C_TypeDef *I3Cx, uint8_t addr, I3C_DIRTypedef dir, uint32_t timeout);

/**
  * @brief I3C write data to slave
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data write data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 write data timeout
  */
int8_t i3c_write(I3C_TypeDef *I3Cx, uint8_t data, uint32_t timeout);

/**
  * @brief I3C write data to slave one by one
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data write data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 write data timeout
  */
int8_t i3c_write_done(I3C_TypeDef *I3Cx, uint8_t data, uint32_t timeout);

/**
  * @brief I3C read data from slave
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param data read data
  * @param timeout wait status times
  * @return
  *      - 0 ok
  *      - -1 read data timeout
  */
uint8_t i3c_read(I3C_TypeDef *I3Cx, uint8_t *data, uint32_t timeout);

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
                                           uint32_t len);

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
                                           uint32_t len);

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
                                      uint32_t len);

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
                                      uint32_t len);

/**
  * @brief I3C mode enable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_mode_en(I3C_TypeDef *I3Cx, ControlStatus status);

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
void i3c_udma_enqueue_channel(I3C_TypeDef *I3Cx, uint32_t *Addr, uint32_t Size, uint32_t Config, uint32_t Channel);

/**
  * @brief I3C dma mode enable/disable
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param status
  *     \arg ENABLE
  *     \arg DISABLE
  */
void i3c_dma_cfg(I3C_TypeDef *I3Cx, ControlStatus status);

/**
  * @brief DMA tx data size config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param size tx data size
  */
void i3c_dma_tx_date_size(I3C_TypeDef *I3Cx, I3C_DmaDataSizeTypedef size);

/**
  * @brief DMA rx data size config
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param size rx data size
  */
void i3c_dma_rx_date_size(I3C_TypeDef *I3Cx, I3C_DmaDataSizeTypedef size);

/**
  * @brief I3C master write DMA
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param slave_addr slave address
  * @param data write data
  * @param bytes write data bytes
  */
void i3c_master_write_bytes_dma(I3C_TypeDef *I3Cx, uint8_t slave_addr, uint8_t *data, uint32_t bytes);

/**
  * @brief I3C master read DMA
  * @param I3Cx where x can be to select the I3C peripheral.
  * @param slave_addr slave address
  * @param data read data
  * @param bytes read data bytes
  */
void i3c_master_read_bytes_dma(I3C_TypeDef *I3Cx, uint8_t slave_addr, uint8_t *data, uint32_t bytes);

/**
  * @brief  Clears the status of I3C channel in udma mode.
  * @param  I3Cx: where x can be 0, 1 to select the I3C peripheral.
  * @param  Channel: Channel of the DMA Request sources.
  *                  This parameter can be: COMMAND_CHANNEL,TX_CHANNEL or RX_CHANNEL.
  */
void i3c_udma_clear_channel(I3C_TypeDef *I3Cx, uint32_t Channel);

#ifdef __cplusplus
}
#endif

#endif /* _t0_I3C_H */
