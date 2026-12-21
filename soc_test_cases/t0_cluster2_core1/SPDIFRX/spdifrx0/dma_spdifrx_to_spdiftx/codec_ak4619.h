/*!
 * @file     codec_ak4619.h
 * @brief    AK4619 audio codec register access through I2C
 */

#ifndef CODEC_AK4619_H
#define CODEC_AK4619_H

#include "t0_i2c.h"

typedef enum {
    AK4619_OK,
    AK4619_ERR,
} ak4619_result_t;

typedef struct {
    I2C_TypeDef *i2c;
    uint8_t      dev_addr;
} ak4619_handle_t;

/**
 * @brief  Initialize the AK4619 with the default register table
 * @param  handle pointer to ak4619_handle_t, the i2c field must be set before calling
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_init(ak4619_handle_t *handle);

/**
 * @brief  Read the AK4619 registers starting at addr
 * @param  handle pointer to ak4619_handle_t
 * @param  addr first register address, range [0x00, 0x14]
 * @param  data buffer that receives the read bytes
 * @param  number_of_byte number of bytes to be read
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_read_register(ak4619_handle_t *handle, uint8_t addr, uint8_t *data, uint8_t number_of_byte);

/**
 * @brief  Write one byte to the AK4619 register at addr
 * @param  handle pointer to ak4619_handle_t
 * @param  addr register address, range [0x00, 0x14]
 * @param  val value written to the register
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_write_register(ak4619_handle_t *handle, uint8_t addr, uint8_t val);

#endif /* CODEC_AK4619_H */
