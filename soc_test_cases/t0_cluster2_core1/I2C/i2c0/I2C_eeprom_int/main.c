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

#include <stdio.h>
#include "t0_sdk_hal.h"
#include "eeprom.h"

#define PAGE_SIZE                          (16)
#define EEP_FIRST_PAGE                     (0x00)

uint8_t g_i2c_buffer_write[PAGE_SIZE] = {0};
uint8_t g_i2c_buffer_read[PAGE_SIZE] = {0};

volatile int g_i2c_send_index = 0;
volatile int g_i2c_recv_index = 0;
/**
 * @brief handles the I2C0 interrupt
 *        once tx_fifo_depth <  tx_watermark, it will trigger an interrupt
 */
void i2c0_irq_handler(void)
{
    if (i2c_get_int_status(I2C0, I2C_INT_IE_TXFIFO_WM_ENABLE) && i2c_get_status(I2C0, I2C_STATUS_TXFIFO_WM)) {
        I2C0->TXDATA = g_i2c_buffer_write[g_i2c_send_index];
        i2c_write_en(I2C0);
        g_i2c_send_index ++;
        if (g_i2c_send_index == PAGE_SIZE) {
            i2c_interrupt_en(I2C0, I2C_INT_IE_TXFIFO_WM_ENABLE, DISABLE);
            i2c_set_tx_water_mark(I2C0, 0);
        }
    }
    if (i2c_get_int_status(I2C0, I2C_INT_IE_RXFIFO_WM_ENABLE) && i2c_get_status(I2C0, I2C_STATUS_RXFIFO_WM)) {
        i2c_read_en(I2C0);
        g_i2c_buffer_read[g_i2c_recv_index] = I2C0->RXDATA;
        g_i2c_recv_index ++;
        if (g_i2c_recv_index == PAGE_SIZE) {
            i2c_interrupt_en(I2C0, I2C_INT_IE_RXFIFO_WM_ENABLE, DISABLE);
        }
    }
}

/**
  * @brief memory compare function
  *
  * @param src source data pointer
  * @param dst destination data pointer
  * @param length the compare data length
  *
  * @return ErrStatus: ERROR or SUCCESS
  */
ErrStatus i2c_memory_compare(uint8_t *src, uint8_t *dst, uint16_t length)
{
    while (length--) {
        if (*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

void iomux_config(void)
{
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C0_SCL_IOF_IVAL, I2C0_SCL_PAD_SEL, I2C0_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C0_SCL_IOF_OVAL, I2C0_SCL_PAD_SEL, I2C0_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, I2C0_SDA_IOF_IVAL, I2C0_SDA_PAD_SEL, I2C0_SDA_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, I2C0_SDA_IOF_OVAL, I2C0_SDA_PAD_SEL, I2C0_SDA_HS_SEL, 0, 0);

    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C0_SCL_PAD_SEL, I2C0_SCL_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg(IOMUX_BASE, I2C0_SDA_PAD_SEL, I2C0_SDA_HS_SEL, 0, 0);
}

/**
  * @brief cofigure the I2C0 interfaces
  */
void i2c_config(void)
{
    i2c0_intf_clk_div(24);

    I2C_InitTypeDef init = {0};
    init.speed = I2C_SPEED_400K;
    init.ker_clk = I2C_SYS_CLK_8M;
    init.time_cfg = ENABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C0, &init);
}

/**
  * @brief I2C read and write functions
  *
  * @return None
  */
void i2c_eeprom_int_test()
{
    /* EEPROM data write */
    eeprom_byte_write_int(I2C0, EEP_FIRST_PAGE, PAGE_SIZE);

    eeprom_wait_standby_state(I2C0);

    /* EEPROM data read */
    eeprom_byte_read_int(I2C0, EEP_FIRST_PAGE, PAGE_SIZE);
}

/**
  * @brief main
  *
  * @return int
  */
int main(void)
{

    #ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
    #endif

    #ifdef CFG_SIMULATION
    #ifdef MISC_HAS_I2C0_CLK_DIV

    #endif
    #endif

    /* initialize g_i2c_buffer_write */
    for (int i = 0;i < PAGE_SIZE; i++) {
        g_i2c_buffer_write[i] = i;
    }

    iomux_config();

    /* configure I2C */
    i2c_config();

      /* Global interrupt enable*/
    __enable_irq();
    /*register interrupt I2C0_IRQn */
    ECLIC_Register_IRQ(I2C0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                                    ECLIC_LEVEL_TRIGGER, 1, 0,
                                    i2c0_irq_handler);

    /* I2C0-eeprom read-write polling test*/
    i2c_eeprom_int_test();

    /* compare the read buffer and write buffer */
    if (SUCCESS != i2c_memory_compare(g_i2c_buffer_write, g_i2c_buffer_read , PAGE_SIZE)) {
        simulation_fail();
    } else {
        simulation_pass();
    }

    while (1) {}
}
