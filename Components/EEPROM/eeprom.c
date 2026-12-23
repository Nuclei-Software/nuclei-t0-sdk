/*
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
 * @file     eeprom.c
 * @brief    This file provides all the I2C EEPROM access functions
 */

#include "eeprom.h"

volatile uint8_t g_eeprom_tx_dma_done_flag = 0;
volatile uint8_t g_eeprom_rx_dma_done_flag = 0;

/**
  * @brief wait until the status bit reaches the expected state
  * @param i2cx pointer to the I2C peripheral base address
  * @param status status bit to poll
  * @param expect expected state of the status bit
  * @return eeprom status
  */
static EEPROM_StateTypedef eeprom_wait_status(I2C_TypeDef *i2cx, uint32_t status, FlagStatus expect)
{
    uint32_t timeout = EEPROM_TIMEOUT_VAL;

    while (i2c_get_status(i2cx, status) != expect) {
        if (timeout-- == 0U) {
            return EEPROM_TIMEOUT;
        }
    }
    return EEPROM_OK;
}

/**
  * @brief release the I2C bus and clear the status after a failure
  * @param i2cx pointer to the I2C peripheral base address
  * @param state status to report to the caller
  * @return eeprom status
  */
static EEPROM_StateTypedef eeprom_release_bus(I2C_TypeDef *i2cx, EEPROM_StateTypedef state)
{
    i2c_stop(i2cx);
    i2c_wait_stop_over(i2cx);
    i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH | I2C_STATUS_EOT | I2C_STATUS_TIME_OUT);
    return state;
}

/**
  * @brief send the EEPROM internal address and wait for its ack
  * @param i2cx pointer to the I2C peripheral base address
  * @param address EEPROM's internal address
  * @return eeprom status
  */
static EEPROM_StateTypedef eeprom_send_addr(I2C_TypeDef *i2cx, uint16_t address)
{
    EEPROM_StateTypedef state;

#if (EEPROM_ADDR_BYTES == 2)
    /* Two-byte address devices receive the high address byte first. */
    state = i2c_write_done(i2cx, (uint8_t)((address >> 8) & EEPROM_ADDR_MASK_H), EEPROM_TIMEOUT_VAL);
    if (EEPROM_OK != state) {
        return state;
    }
    state = eeprom_wait_status(i2cx, I2C_STATUS_NACK, RESET);
    if (EEPROM_OK != state) {
        return state;
    }
#endif

    state = i2c_write_done(i2cx, (uint8_t)(address & EEPROM_ADDR_MASK_L), EEPROM_TIMEOUT_VAL);
    if (EEPROM_OK != state) {
        return state;
    }
    state = eeprom_wait_status(i2cx, I2C_STATUS_NACK, RESET);
    if (EEPROM_OK != state) {
        return state;
    }

    return EEPROM_OK;
}

/**
  * @brief  write one byte to the I2C EEPROM
  * @param  i2cx pointer to the I2C peripheral base address
  * @param p_buffer pointer to the buffer containing the data to be written to the EEPROM
  * @param write_address EEPROM's internal address to write to
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_byte_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address)
{
    EEPROM_StateTypedef state;

    i2c_ack(i2cx, DISABLE);

    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    /* wait until I2C recv ack */
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);

    state = eeprom_send_addr(i2cx, write_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    state = i2c_write(i2cx, *p_buffer, EEPROM_TIMEOUT_VAL);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    /* wait until I2C recv ack */
    state = eeprom_wait_status(i2cx, I2C_STATUS_NACK, RESET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    i2c_stop(i2cx);
    return i2c_wait_stop_over(i2cx);
}

/**
  * @brief write more than one byte to the EEPROM with a single write cycle
  * @param  i2cx pointer to the I2C peripheral base address
  * @param p_buffer pointer to the buffer containing the data to be written to the EEPROM
  * @param write_address EEPROM's internal address to write to
  * @param number_of_byte number of bytes to write to the EEPROM
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_page_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte)
{
    EEPROM_StateTypedef state;

    i2c_ack(i2cx, DISABLE);

    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    /* wait until I2C recv ack */
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);

    state = eeprom_send_addr(i2cx, write_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    /* set tx data num for enhance i2c efficiency(continuous data transmission) */
    i2c_set_tx_size(i2cx, number_of_byte);
    while (number_of_byte--) {
        /* send a data byte */
        state = i2c_write(i2cx, *p_buffer, EEPROM_TIMEOUT_VAL);
        if (EEPROM_OK != state) {
            return eeprom_release_bus(i2cx, state);
        }
        /* wait until I2C recv ack */
        state = eeprom_wait_status(i2cx, I2C_STATUS_NACK, RESET);
        if (EEPROM_OK != state) {
            return eeprom_release_bus(i2cx, state);
        }
        /* point to the next byte to be written */
        p_buffer++;
    }

    /* wait unit enf of transmit */
    state = eeprom_wait_status(i2cx, I2C_STATUS_EOT, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    /* send stop cmd */
    i2c_stop(i2cx);
    i2c_clear_status(i2cx, I2C_STATUS_EOT);
    return i2c_wait_stop_over(i2cx);
}

/**
  * @brief read data from the EEPROM
  * @param  i2cx pointer to the I2C peripheral base address
  * @param p_buffer pointer to the buffer that receives the data read from the EEPROM
  * @param read_address EEPROM's internal address to start reading from
  * @param number_of_byte number of bytes to reads from the EEPROM
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_buffer_read(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t read_address, uint16_t number_of_byte)
{
    uint32_t timeout = EEPROM_TIMEOUT_VAL;
    EEPROM_StateTypedef state;

    i2c_ack(i2cx, DISABLE);

    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    /* wait until I2C recv ack */
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);

    state = eeprom_send_addr(i2cx, read_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    i2c_restart_cmd();
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_READ, EEPROM_TIMEOUT_VAL);
    /* wait until I2C recv ack */
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);

    i2c_ack(i2cx, ENABLE);
    i2c_read_en(i2cx);
    while (number_of_byte) {
        /* send nack and stop to slave after last byte */
        if (1 == number_of_byte) {
            /* wait for controller exit from ack stage*/
            while (I2C_CHECK_MST_STATE(i2cx, I2C_STATUS_MASTER_STATE_ACK)) {
                if (timeout-- == 0U) {
                    return eeprom_release_bus(i2cx, EEPROM_TIMEOUT);
                }
            }
            i2c_ack(i2cx, DISABLE);
            i2c_stop(i2cx);
        }
        state = i2c_read(i2cx, p_buffer, EEPROM_TIMEOUT_VAL);
        if (EEPROM_OK != state) {
            return eeprom_release_bus(i2cx, state);
        }
        /* point to the next location where the byte read will be saved */
        p_buffer++;
        /* decrement the read bytes counter */
        number_of_byte--;
    }
    /* wait for stop_cmd send over */
    return i2c_wait_stop_over(i2cx);
}

/**
  * @brief wait for EEPROM standby state
  * @param i2cx pointer to the I2C peripheral base address
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_wait_standby_state(I2C_TypeDef *i2cx)
{
    uint32_t timeout = EEPROM_TIMEOUT_VAL;
    uint32_t attempt = 0;
    EEPROM_StateTypedef state;

    while (1) {
        /* wait until I2C bus is idle */
        state = eeprom_wait_status(i2cx, I2C_STATUS_BUSY, RESET);
        if (EEPROM_OK != state) {
            return eeprom_release_bus(i2cx, state);
        }
        i2c_ack(i2cx, DISABLE);

        /* send slave address to I2C bus, the EEPROM does not ack it while its
           internal write cycle is still running */
        i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, timeout);

        /* wait until I2C recv ack */
        attempt = 0xFFFF;
        while (!i2c_get_status(i2cx, I2C_STATUS_ADDR_MATCH)) {
            if (attempt-- == 0U) {
                break;
            }
        }

        if (i2c_get_status(i2cx, I2C_STATUS_ADDR_MATCH)) {
            i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);
            break;
        }

        /* send a stop cmd before the next attempt */
        i2c_stop(i2cx);
        state = i2c_wait_stop_over(i2cx);
        if (EEPROM_OK != state) {
            return eeprom_release_bus(i2cx, state);
        }
        i2c_clear_status(i2cx, I2C_STATUS_ADDR_MATCH);
        /* wait for 0x3f empty cycle */
        for (int i = 0; i < 0x3f; i++) {
            __NOP();
        }

        /* the EEPROM never came back to standby state */
        if (timeout-- == 0U) {
            return eeprom_release_bus(i2cx, EEPROM_TIMEOUT);
        }
    }

    /* send a stop cmd */
    i2c_stop(i2cx);
    return i2c_wait_stop_over(i2cx);
}

/**
  * @brief write buffer of data to the I2C EEPROM
  * @param  i2cx pointer to the I2C peripheral base address
  * @param p_buffer pointer to the buffer  containing the data to be written to the EEPROM
  * @param write_address EEPROM's internal address to write to
  * @param number_of_byte number of bytes to write to the EEPROM
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_buffer_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte)
{
    uint16_t number_of_page = 0, number_of_single = 0, address = 0, count = 0;
    EEPROM_StateTypedef state;

    address = write_address % EEPROM_PAGE_SIZE;
    count = EEPROM_PAGE_SIZE - address;
    number_of_page =  number_of_byte / EEPROM_PAGE_SIZE;
    number_of_single = number_of_byte % EEPROM_PAGE_SIZE;

    /* if write_address is EEPROM_PAGE_SIZE aligned  */
    if (0 == address) {
        while (number_of_page--) {
            state = eeprom_page_write(i2cx, p_buffer, write_address, EEPROM_PAGE_SIZE);
            if (EEPROM_OK != state) {
                return state;
            }
            state = eeprom_wait_standby_state(i2cx);
            if (EEPROM_OK != state) {
                return state;
            }
            write_address +=  EEPROM_PAGE_SIZE;
            p_buffer += EEPROM_PAGE_SIZE;
        }
        if (0 != number_of_single) {
            state = eeprom_page_write(i2cx, p_buffer, write_address, number_of_single);
            if (EEPROM_OK != state) {
                return state;
            }
            state = eeprom_wait_standby_state(i2cx);
            if (EEPROM_OK != state) {
                return state;
            }
        }
    } else {
        /* if write_address is not EEPROM_PAGE_SIZE aligned */
        if (number_of_byte < count) {
            state = eeprom_page_write(i2cx, p_buffer, write_address, number_of_byte);
            if (EEPROM_OK != state) {
                return state;
            }
            state = eeprom_wait_standby_state(i2cx);
            if (EEPROM_OK != state) {
                return state;
            }
        } else {
            number_of_byte -= count;
            number_of_page =  number_of_byte / EEPROM_PAGE_SIZE;
            number_of_single = number_of_byte % EEPROM_PAGE_SIZE;
            if (0 != count) {
                state = eeprom_page_write(i2cx, p_buffer, write_address, count);
                if (EEPROM_OK != state) {
                    return state;
                }
                state = eeprom_wait_standby_state(i2cx);
                if (EEPROM_OK != state) {
                    return state;
                }
                write_address += count;
                p_buffer += count;
            }
            /* write page */
            while (number_of_page--) {
                state = eeprom_page_write(i2cx, p_buffer, write_address, EEPROM_PAGE_SIZE);
                if (EEPROM_OK != state) {
                    return state;
                }
                state = eeprom_wait_standby_state(i2cx);
                if (EEPROM_OK != state) {
                    return state;
                }
                write_address +=  EEPROM_PAGE_SIZE;
                p_buffer += EEPROM_PAGE_SIZE;
            }
            /* write single */
            if (0 != number_of_single) {
                state = eeprom_page_write(i2cx, p_buffer, write_address, number_of_single);
                if (EEPROM_OK != state) {
                    return state;
                }
                state = eeprom_wait_standby_state(i2cx);
                if (EEPROM_OK != state) {
                    return state;
                }
            }
        }
    }
    return EEPROM_OK;
}

/**
  * @brief read data from the EEPROM via DMA
  * @param  i2cx pointer to the I2C peripheral base address
  * @param read_address EEPROM's internal address to start reading from
  * @param buffer_size tx data size
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_byte_read_dma(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size)
{
    uint32_t timeout = EEPROM_TIMEOUT_VAL;
    EEPROM_StateTypedef state = EEPROM_OK;

    i2c_ack(i2cx, DISABLE);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );

    /* send ram addr */
    state = eeprom_send_addr(i2cx, read_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    i2c_restart_cmd();
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_READ, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );

    i2c_ack(i2cx, ENABLE);
    i2c_auto_end_en(i2cx, ENABLE);
    i2c_set_rx_size(i2cx, buffer_size);
    i2c_rx_dma_start(i2cx, ENABLE);
    i2c_dma_cfg(i2cx, ENABLE);

    /* wait for trans completed */
    while (g_eeprom_rx_dma_done_flag == 1) {
        if (timeout-- == 0U) {
            state = EEPROM_TIMEOUT;
            break;
        }
    }
    if (EEPROM_OK == state) {
        state = eeprom_wait_status(i2cx, I2C_STATUS_EOT, SET);
    }

    i2c_clear_status(i2cx, I2C_STATUS_EOT);

    i2c_dma_cfg(i2cx, DISABLE);
    i2c_rx_dma_start(i2cx, DISABLE);
    i2c_auto_end_en(i2cx, DISABLE);

    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    return EEPROM_OK;
}

/**
  * @brief  write bytes to the EEPROM via DMA
  * @param  i2cx pointer to the I2C peripheral base address
  * @param write_address EEPROM's internal address to write to
  * @param buffer_size tx data size
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_byte_write_dma(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size)
{
    uint32_t timeout = EEPROM_TIMEOUT_VAL;
    EEPROM_StateTypedef state = EEPROM_OK;

    /* send a start condition to I2C bus */

    i2c_ack(i2cx, DISABLE);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );
    /* send ram addr */
    state = eeprom_send_addr(i2cx, write_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    /* dma mode */
    i2c_set_tx_size(i2cx, buffer_size);
    i2c_auto_end_en(i2cx, ENABLE);
    i2c_tx_dma_start(i2cx, ENABLE);
    i2c_dma_cfg(i2cx, ENABLE);

    /* wait dma complete trans */
    while (g_eeprom_tx_dma_done_flag == RESET) {
        if (timeout-- == 0U) {
            state = EEPROM_TIMEOUT;
            break;
        }
    }
    /* wait i2c complete trans */
    if (EEPROM_OK == state) {
        state = eeprom_wait_status(i2cx, I2C_STATUS_EOT, SET);
    }
    /* send stop cmd */

    i2c_clear_status(i2cx, I2C_STATUS_EOT);

    i2c_dma_cfg(i2cx, DISABLE);
    i2c_tx_dma_start(i2cx, DISABLE);
    i2c_auto_end_en(i2cx, DISABLE);

    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    return EEPROM_OK;
}

/**
  * @brief read data from the EEPROM via int
  * @param  i2cx pointer to the I2C peripheral base address
  * @param read_address EEPROM's internal address to start reading from
  * @param buffer_size tx data size
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_byte_read_int(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size)
{
    EEPROM_StateTypedef state;

    i2c_ack(i2cx, DISABLE);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );

    /* send ram addr */
    state = eeprom_send_addr(i2cx, read_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    i2c_restart_cmd();
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_READ, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );

    i2c_ack(i2cx, ENABLE);
    i2c_read_en(i2cx);

    i2c_set_rx_size(i2cx, buffer_size);
    i2c_set_rx_water_mark(i2cx, 0);
    i2c_interrupt_en(i2cx, I2C_INT_IE_RXFIFO_WM_ENABLE, ENABLE);

    /* wait i2c complete trans */
    state = eeprom_wait_status(i2cx, I2C_STATUS_EOT, SET);
    if (EEPROM_OK != state) {
        i2c_interrupt_en(i2cx, I2C_INT_IE_RXFIFO_WM_ENABLE, DISABLE);
        return eeprom_release_bus(i2cx, state);
    }
    /* send nack and stop cmd */
    i2c_ack(i2cx, DISABLE);
    i2c_stop(i2cx);
    i2c_clear_status(i2cx, I2C_STATUS_EOT);
    return i2c_wait_stop_over(i2cx);
}

/**
  * @brief  write bytes to the EEPROM via int
  * @param  i2cx pointer to the I2C peripheral base address
  * @param write_address EEPROM's internal address to write to
  * @param buffer_size tx data size
  * @return eeprom status
  */
EEPROM_StateTypedef eeprom_byte_write_int(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size)
{
    EEPROM_StateTypedef state;

    /* send a start condition to I2C bus */

    i2c_ack(i2cx, DISABLE);

    /* send slave address to I2C bus */
    i2c_send_slave_addr(i2cx, EEPROM_ADDR, I2C_DIR_WRITE, EEPROM_TIMEOUT_VAL);
    state = eeprom_wait_status(i2cx, I2C_STATUS_ADDR_MATCH, SET);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }
    i2c_clear_status(i2cx,I2C_STATUS_ADDR_MATCH );
    /* send ram addr */
    state = eeprom_send_addr(i2cx, write_address);
    if (EEPROM_OK != state) {
        return eeprom_release_bus(i2cx, state);
    }

    i2c_set_tx_size(i2cx, buffer_size);
    i2c_set_tx_water_mark(i2cx, 1);
    i2c_interrupt_en(i2cx, I2C_INT_IE_TXFIFO_WM_ENABLE, ENABLE);

    /* wait i2c complete trans */
    state = eeprom_wait_status(i2cx, I2C_STATUS_EOT, SET);
    if (EEPROM_OK != state) {
        i2c_interrupt_en(i2cx, I2C_INT_IE_TXFIFO_WM_ENABLE, DISABLE);
        return eeprom_release_bus(i2cx, state);
    }
    /* send stop cmd */
    i2c_stop(i2cx);
    i2c_clear_status(i2cx, I2C_STATUS_EOT);
    return i2c_wait_stop_over(i2cx);
}
