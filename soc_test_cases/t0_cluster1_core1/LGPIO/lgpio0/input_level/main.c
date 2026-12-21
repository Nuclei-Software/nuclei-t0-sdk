/**
 * @file main.c
 * @brief Run the LGPIO input_level test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

#define LGPIO_LED_COUNT 2
static uint32_t s_lgpio_clock_select[] = {0, 1};

/**
 * @brief Configure the LGPIO test pin multiplexing.
 */
void lgpio_iomux_config(void)
{
    lgpio_mask_bit(LGPIO0,0xffffffff,1);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, LGPIO0_IO_PORT_PINS_0_IOF_IVAL, LGPIO0_IO_PORT_PINS_0_PAD_SEL, LGPIO0_IO_PORT_PINS_0_HS_SEL, 0, 0);
    iomux_ls_iof_ival_cfg(IOMUX_BASE, LGPIO0_IO_PORT_PINS_1_IOF_IVAL, LGPIO0_IO_PORT_PINS_1_PAD_SEL, LGPIO0_IO_PORT_PINS_0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, LGPIO0_IO_PORT_PINS_0_PAD_SEL, LGPIO0_IO_PORT_PINS_0_HS_SEL, 0, 0);
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, LGPIO0_IO_PORT_PINS_1_PAD_SEL, LGPIO0_IO_PORT_PINS_1_HS_SEL, 0, 0);
}


/**
 * @brief Run the LGPIO input_level test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
    uint32_t status0 = 0;
    uint32_t status1 = 0;

#ifdef MISC_HAS_LGPIO0_HAS_CLK
    lgpio0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_LGPIO0_RST
    lgpio0_set_rst(DISABLE);
    lgpio0_set_rst(ENABLE);
#endif

    lgpio_iomux_config();

    printf("test start \r\n");
    for (int i = 0; i < 100; i++) {
        if (0 != lgpio_read_input_data_bit(LGPIO0, 1 << s_lgpio_clock_select[0])) {
            status0 = 1;
        } else {
            status0 = 0;
        }
        if (0 != lgpio_read_input_data_bit(LGPIO0, 1 << s_lgpio_clock_select[1])) {
            status1 = 1;
        } else {
            status1 = 0;
        }
        if (status0 & status1) {
            simulation_pass();
            while (1) {
            }
        }
    }
    while (1) {
    }
}
