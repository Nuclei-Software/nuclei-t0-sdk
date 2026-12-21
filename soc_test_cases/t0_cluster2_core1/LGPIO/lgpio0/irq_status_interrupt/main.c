/**
 * @file main.c
 * @brief Run the LGPIO irq_status_interrupt test.
 */

#include <stdio.h>
#include "t0_sdk_hal.h"
uint8_t g_lgpio_state = 1;

/**
 * @brief Handle the LGPIO interrupt and update the test state.
 */
void LGPIO0_IRQHandler(void)
{
    if (lgpio_get_irq_status(LGPIO0, LGPIO_PinSource0) == LGPIO_PinSource0) {
        printf("Enter gpio0_irqhandler\r\n");
        lgpio_intr_clear(LGPIO0, LGPIO_PinSource0, LGPIO_IT_HIGH);
        lgpio_intr_config(LGPIO0, LGPIO_PinSource0, LGPIO_IT_HIGH, DISABLE);
        g_lgpio_state = 0;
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
    iomux_ls_iof_pullup_cfg_disable(IOMUX_BASE, LGPIO0_IO_PORT_PINS_0_PAD_SEL, 0, 0, 0);
}


/**
 * @brief Run the LGPIO irq_status_interrupt test.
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

    __enable_irq();
    
    ECLIC_Register_IRQ(LGPIO0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, LGPIO0_IRQHandler);

    lgpio_iomux_config();

    lgpio_intr_config(LGPIO0, LGPIO_PinSource0, LGPIO_IT_HIGH, ENABLE);
    printf("config finish \r\n");

    delay_1ms(1);
    while (g_lgpio_state) {
    }
    simulation_pass();
    while (1) {
    }
}
