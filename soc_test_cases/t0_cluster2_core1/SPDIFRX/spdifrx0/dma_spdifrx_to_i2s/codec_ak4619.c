/*!
 * @file     codec_ak4619.c
 * @brief    AK4619 audio codec register access through I2C
 */

#include "codec_ak4619.h"
#include "t0.h"

#define I2C_ADDR 0x10 // I2C slave address (0x10<<1) and RW bit (W=0)

#define DISABLE_DC 1
#define DISABLE_ADC_MIC_GAIN 1

// Datasheet: 9.14. Register Map
#define NUM_REG 21
static const uint8_t config[NUM_REG] = {
    0b00110111, // 0x00 Power Management (all Normal Operation)PMAD/PMDA are ADC/DAC power enable modules
#if 1
    0b00001100, // 0x01 Audio I/F: TDM=0, DCF=000=I2S, DSL=11=32bit, BCKP=0=falling LRCK
#else
    0b11111110, // 0x01 Audio I/F: TDM=1, DCF=111=MSB justified, DSL=11=32bit, BCKP=1=rising LRCK
#endif
    0b00000000, // 0x02 Reset Control =~ Audio I/F Format 2 (SLOT=0, DIDL=11=32-Bit, DODL=00=24-Bit)
    0b00000000, // 0x03 System Clock Setting (FS=000 = MCLK=256*fs, BICK=128*fs, fs=48khz )
#if DISABLE_ADC_MIC_GAIN
    0b00100010, // 0x04 MIC AMP Gain (0010 = 0dB, 0010 = 0dB)
    0b00100010, // 0x05 MIC AMP Gain (0010 = 0dB, 0010 = 0dB)
#else
#if 0 // 3db
    0b00110011, // 0x04 MIC AMP Gain (0011 = 3dB.....)
    0b00110011, // 0x05 MIC AMP Gain
#else // 6db
    0b01000100, // 0x04 MIC AMP Gain (0100 = 6dB.....)
    0b01000100, // 0x05 MIC AMP Gain
#endif
#endif
    0b00110000, // 0x06 ADC1 Lch Digital Volume (0011 = 0dB)
    0b00110000, // 0x07 ADC1 Rch Digital Volume (0011 = 0dB)
    0b00110000, // 0x08 ADC2 Lch Digital Volume (0011 = 0dB)
    0b00110000, // 0x09 ADC2 Rch Digital Volume (0011 = 0dB)
    0b00000000, // 0x0A ADC Digital Filter Setting (both Short Delay Sharp Roll-Off Filter), filter mode selection
    0b01010101, // 0x0B ADC Analog Input Setting (all Single-Ended, 1 = AIN1L, AIN1R, AIN4L, AIN4R), analog input mode selection
    0b00000000, // 0x0C Reserved
#if DISABLE_DC
    0b00000110, // 0x0D ADC Mute & HPF: ADC1/2 soft mute off, ADC1/2 HPF = 1 (disable),
                //      AD1HPFN: high-pass filter enable for DC offset removal
#else
    0b00000000, // 0x0D ADC Mute & HPF: ADC1/2 soft mute off, ADC1/2 HPF = 0 (enable)
#endif
    0b00000101, // 0x0E DAC1 Lch Digital Volume (0x18 = 0dB)
    0b00000101, // 0x0F DAC1 Rch Digital Volume (0x18 = 0dB)
    0b00011000, // 0x10 DAC2 Lch Digital Volume (0x18 = 0dB)
    0b00011000, // 0x11 DAC2 Rch Digital Volume (0x18 = 0dB)
    0b00000100, // 0x12 DAC Input Select: DAC1 = SDIN1, DAC2 = SDIN2 (ADC can bypass to DAC)
    0b00000101, // 0x13 DAC De-Emphasis Setting (filter off)
    0b00000010  // 0x14 DAC Mute & Filter Setting(SPAD conversion rate 0, DAC/2 soft mute disabled, filter mode selection)
};

/**
 * @brief  Initialize the AK4619 with the default register table
 * @param  handle pointer to ak4619_handle_t, the i2c field must be set before calling
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_init(ak4619_handle_t *handle)
{
    for (int i = 0; i < NUM_REG; i++) {
        if (ak4619_write_register(handle, i, config[i]) != AK4619_OK) {
            return AK4619_ERR;
        }

        delay_1ms(4);
    }

    return AK4619_OK;
}

/**
 * @brief  Read the AK4619 registers starting at addr
 * @param  handle pointer to ak4619_handle_t
 * @param  addr first register address, range [0x00, 0x14]
 * @param  data buffer that receives the read bytes
 * @param  number_of_byte number of bytes to be read
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_read_register(ak4619_handle_t *handle, uint8_t addr, uint8_t *data, uint8_t number_of_byte)
{
    I2C_TypeDef *I2Cx = handle->i2c;
    // I2C_StateTypedef state;

    // state = i2c_start(I2Cx);
    // if (state != I2C_OK) return AK4619_ERR;

    // state = i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_WRITE, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // state = i2c_write_done(I2Cx, addr, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // i2c_restart(I2Cx);

    // state = i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_READ, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // i2c_ack(I2Cx, DISABLE);

    // state = i2c_read(I2Cx, data, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // i2c_stop(I2Cx);
    // i2c_wait_stop_over(I2Cx);

    // return AK4619_OK;


    uint32_t timeout = 0xFFFFFFFF;
    i2c_ack(I2Cx, DISABLE);

    i2c_start(I2Cx);

    i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_WRITE, timeout);
    /* wait until I2C recv ack */
    while (!i2c_get_status(I2Cx, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2Cx, I2C_STATUS_ADDR_MATCH);

    i2c_write_done(I2Cx, addr, timeout);
    while (i2c_get_status(I2Cx, I2C_STATUS_NACK)) {}

    i2c_restart_cmd();
    i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_READ, timeout);
    /* wait until I2C recv ack */
    while (!i2c_get_status(I2Cx, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2Cx, I2C_STATUS_ADDR_MATCH);

    i2c_ack(I2Cx, ENABLE);
    i2c_read_en(I2Cx);
    while (number_of_byte) {
        /* send nack and stop to slave after last byte */
        if (1 == number_of_byte) {
            /* wait for controller exit from ack stage*/
            while (I2C_CHECK_MST_STATE(I2Cx, I2C_STATUS_MASTER_STATE_ACK));
            i2c_ack(I2Cx, DISABLE);
            i2c_stop(I2Cx);
        }
        i2c_read(I2Cx, data, timeout);
        /* point to the next location where the byte read will be saved */
        data++;
        /* decrement the read bytes counter */
        number_of_byte--;
    }
    /* wait for stop_cmd send over */
    i2c_wait_stop_over(I2Cx);

    return AK4619_OK;
}

/**
 * @brief  Write one byte to the AK4619 register at addr
 * @param  handle pointer to ak4619_handle_t
 * @param  addr register address, range [0x00, 0x14]
 * @param  val value written to the register
 * @return AK4619_OK on success, AK4619_ERR on failure
 */
ak4619_result_t ak4619_write_register(ak4619_handle_t *handle, uint8_t addr, uint8_t val)
{
    I2C_TypeDef *I2Cx = handle->i2c;
    // I2C_StateTypedef state;

    // state = i2c_start(I2Cx);
    // if (state != I2C_OK) return AK4619_ERR;

    // state = i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_WRITE, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // state = i2c_write_done(I2Cx, addr, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // state = i2c_write_done(I2Cx, val, 250);
    // if (state != I2C_OK) return AK4619_ERR;

    // i2c_stop(I2Cx);
    // i2c_wait_stop_over(I2Cx);

    // return AK4619_OK;


    uint32_t timeout = 0xFFFFFFFF;
    i2c_ack(I2Cx, DISABLE);


    i2c_start(I2Cx);
    i2c_send_slave_addr(I2Cx, I2C_ADDR, I2C_DIR_WRITE, timeout);

    /* wait until I2C recv ack */
    while (!i2c_get_status(I2Cx, I2C_STATUS_ADDR_MATCH)) {}
    i2c_clear_status(I2Cx, I2C_STATUS_ADDR_MATCH);
    i2c_write_done(I2Cx, addr, timeout);
    while (i2c_get_status(I2Cx, I2C_STATUS_NACK)) {}

    i2c_write(I2Cx, val, timeout);
    /* wait until I2C recv ack */
    while (i2c_get_status(I2Cx, I2C_STATUS_NACK)) {}
    i2c_stop(I2Cx);
    i2c_wait_stop_over(I2Cx);

    return AK4619_OK;


}
