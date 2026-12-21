/**
 * @file main.c
 * @brief Run the LGPIO autotest test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

static uint32_t s_lgpio_clock_select[] = {0, 1};

/**
 * @brief Configure the LGPIO test pin multiplexing.
 */
void lgpio_iomux_config(void)
{
    lgpio_mask_bit(LGPIO0,0xffffffff,1);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, LGPIO0_IO_PORT_PINS_0_IOF_IVAL, LGPIO0_IO_PORT_PINS_0_PAD_SEL,
                          LGPIO0_IO_PORT_PINS_0_HS_SEL, 0, 0);
    iomux_ls_iof_oval_cfg(IOMUX_BASE, LGPIO0_IO_PORT_PINS_1_IOF_OVAL, LGPIO0_IO_PORT_PINS_1_PAD_SEL,
                          LGPIO0_IO_PORT_PINS_1_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, LGPIO0_IO_PORT_PINS_0_PAD_SEL, 0, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, LGPIO0_IO_PORT_PINS_1_PAD_SEL, 0, 0, 0);
}


/**
 * @brief Run the LGPIO autotest test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
    uint8_t status_inout = 0;

#ifdef MISC_HAS_LGPIO0_HAS_CLK
    lgpio0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_LGPIO0_RST
    lgpio0_set_rst(DISABLE);
    lgpio0_set_rst(ENABLE);
#endif

    lgpio_iomux_config();
    
    lgpio_mode(LGPIO0, 1 << s_lgpio_clock_select[1], PP);
    lgpio_write_bit(LGPIO0, 1 << s_lgpio_clock_select[1], 1);
    if (0 != lgpio_read_input_data_bit(LGPIO0, 1 << s_lgpio_clock_select[0])) {
        status_inout += 1;
    } else {
        status_inout += 2;
    }

    lgpio_write_bit(LGPIO0, 1 << s_lgpio_clock_select[1], 0);
    if (0 == lgpio_read_input_data_bit(LGPIO0, 1 << s_lgpio_clock_select[0])) {
        status_inout += 3;
    } else {
        status_inout += 4;
    }

    if (4 == status_inout) {
        simulation_pass();
    } else {
        simulation_fail();
    }

    while (1) {
    };
}
