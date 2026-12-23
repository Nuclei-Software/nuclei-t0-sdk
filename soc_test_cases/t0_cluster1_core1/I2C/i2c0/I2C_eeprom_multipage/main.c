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
 * @file    main.c
 * @brief   24LC32A multi-page write and continuous read test on I2C0.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"
#include "eeprom.h"

#define TEST_BUFFER_SIZE                   (255U)
#define TEST_PATTERN_SEED                  (0x5AU)

static uint8_t g_eeprom_tx_buffer[TEST_BUFFER_SIZE];
static uint8_t g_eeprom_rx_buffer[TEST_BUFFER_SIZE];

/**
 * @brief Configure I2C0 as a 100 kHz master.
 */
static void eeprom_i2c_config(void)
{
    I2C_InitTypeDef init = {0};

    init.speed = I2C_SPEED_100K;
    init.time_cfg = DISABLE;
    init.auto_end = DISABLE;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    i2c_init(I2C0, &init);
}

/**
 * @brief Initialize the I2C0 clock, reset and board IOMUX.
 */
static void eeprom_i2c0_init(void)
{
#ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
#endif

    board_i2c0_init();
    eeprom_i2c_config();
}

/**
 * @brief Write one address range and read it back in one continuous transfer.
 *
 * @param start_address EEPROM internal start address.
 * @param length Number of bytes to verify.
 * @param pattern_salt Seed that distinguishes overlapping test runs.
 * @return 1 on success, 0 on failure.
 */
static uint8_t eeprom_multipage_test(uint16_t start_address, uint16_t length,
                                     uint8_t pattern_salt)
{
    EEPROM_StateTypedef state;
    uint16_t current_address;
    uint16_t index;

    if (length > TEST_BUFFER_SIZE) {
        printf("invalid test length %u\r\n", (unsigned int)length);
        return 0;
    }

    for (index = 0; index < length; index++) {
        current_address = start_address + index;
        g_eeprom_tx_buffer[index] = (uint8_t)(TEST_PATTERN_SEED + pattern_salt +
                                              current_address +
                                              (current_address >> 8));
        g_eeprom_rx_buffer[index] = 0x00U;
    }

    printf("write %u bytes at 0x%04x ...\r\n",
           (unsigned int)length, (unsigned int)start_address);
    state = eeprom_buffer_write(I2C0, g_eeprom_tx_buffer, start_address, length);
    if (EEPROM_OK != state) {
        printf("write failed, state %d\r\n", (int)state);
        return 0;
    }

    printf("continuous read ...\r\n");
    state = eeprom_buffer_read(I2C0, g_eeprom_rx_buffer, start_address, length);
    if (EEPROM_OK != state) {
        printf("read failed, state %d\r\n", (int)state);
        return 0;
    }

    for (index = 0; index < length; index++) {
        if (g_eeprom_tx_buffer[index] != g_eeprom_rx_buffer[index]) {
            printf("mismatch at EEPROM address 0x%04x: expected 0x%02x, got 0x%02x\r\n",
                   (unsigned int)(start_address + index),
                   (unsigned int)g_eeprom_tx_buffer[index],
                   (unsigned int)g_eeprom_rx_buffer[index]);
            return 0;
        }
    }

    printf("range 0x%04x - 0x%04x passed\r\n",
           (unsigned int)start_address,
           (unsigned int)(start_address + length - 1U));
    return 1;
}

/**
 * @brief Run unaligned, cross-block and last-page test vectors.
 */
int main(void)
{
    uint8_t passed = 1U;

    eeprom_i2c0_init();

    /* Reproduce consecutive writes from address 0 across four full pages. */
    passed &= eeprom_multipage_test(0x0000U, 4U * EEPROM_PAGE_SIZE, 0x00U);

    /* Start inside a page, then write complete pages and a tail chunk. */
    passed &= eeprom_multipage_test(0x0013U, 100U, 0x11U);

    /* Cross the 0x03FF -> 0x0400 internal block boundary with 255 bytes. */
    passed &= eeprom_multipage_test(0x03F1U, 255U, 0x22U);

    /* Access the highest 64 bytes of the 4 Kbyte device. */
    passed &= eeprom_multipage_test(0x0FC0U, 64U, 0x33U);

    if (!passed) {
        printf("24LC32A multi-page test failed\r\n");
        simulation_fail();
        while (1) {
        }
    }

    printf("24LC32A multi-page test passed\r\n");
    simulation_pass();
    while (1) {
    }

    return 0;
}
