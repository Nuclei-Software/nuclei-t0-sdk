/**
 * @file main.c
 * @brief Run the LGPIO lgpio_evasion_mode test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"

static uint32_t s_lgpio_pin_source[3] = {LGPIO_PinSource0, LGPIO_PinSource1};
uint32_t g_lgpio_irq_status = 0;

/**
 * @brief Handle the LGPIO interrupt and update the test state.
 */
void LGPIO0_IRQHandler(void)
{
    if ((lgpio_get_intr_status(LGPIO0, s_lgpio_pin_source[0], LGPIO_IT_RISE) == s_lgpio_pin_source[0]) &&
        ((LGPIO0->PAD_GRP0_RISE_IE & s_lgpio_pin_source[0]) == s_lgpio_pin_source[0])) {
        lgpio_intr_clear(LGPIO0, s_lgpio_pin_source[0], LGPIO_IT_RISE);
        g_lgpio_irq_status++;
    }
}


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
 * @brief Run the LGPIO lgpio_evasion_mode test.
 *
 * @return Does not return; reports the result and waits indefinitely.
 */
int main(void)
{
#ifdef MISC_HAS_LGPIO0_HAS_CLK
    lgpio0_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_LGPIO0_RST
    lgpio0_set_rst(DISABLE);
    lgpio0_set_rst(ENABLE);
#endif

    lgpio_iomux_config();

    lgpio_intr_clear(LGPIO0, s_lgpio_pin_source[0], LGPIO_IT_RISE);

    lgpio_write_bit(LGPIO0, s_lgpio_pin_source[1], 0);
    lgpio_mode(LGPIO0, s_lgpio_pin_source[1], PP);
    lgpio_pull_mode(LGPIO0, s_lgpio_pin_source[1], PDE);

    delay_1ms(1);

    __enable_irq();

    ECLIC_Register_IRQ(LGPIO0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, LGPIO0_IRQHandler);

    lgpio_intr_config(LGPIO0, s_lgpio_pin_source[0], LGPIO_IT_RISE, ENABLE);

    delay_1ms(1);

    lgpio_write_bit(LGPIO0, s_lgpio_pin_source[1], 1);
    lgpio_mode(LGPIO0, s_lgpio_pin_source[1], PP);
    lgpio_pull_mode(LGPIO0, s_lgpio_pin_source[1], PDE);

    delay_1ms(10);

    if (g_lgpio_irq_status == 2) {
        simulation_fail();
    } else {
        simulation_pass();
    }
    while (1) {
    };
}
