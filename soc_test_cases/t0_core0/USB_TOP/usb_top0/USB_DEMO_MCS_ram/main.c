#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "usbd_core.h"
#include "usbd_hid.h"
#include "main.h"

extern void USB_TOP0_IRQHandler(void);
extern void msc_ram_init(void);

int main()
{
    printf("[USB_TOP0] USB Device MSC: RAM disk demo\r\n");

    /* Mark the non-cacheable memory region for USB DMA buffers */
    board_init_pmp();

    /* Enable the controller clock and release reset */
    usb_top0_clk_en(ENABLE);
    usb_top0_set_rst(DISABLE);
    usb_top0_set_rst(ENABLE);

    /* Configure PHY and core clock dividers */
    usb_top0_clk_div(2);
    usb_top_clkcore_div(19);
    usb_top_clk_init();

    /* Enable interrupts and register the controller IRQ handler */
    __enable_irq();
    ECLIC_Register_IRQ(USB_TOP0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                       ECLIC_LEVEL_TRIGGER, 3, 1,
                       USB_TOP0_IRQHandler);

    /* Initialize the RAM disk backing store */
    msc_ram_init();

    /* USB events are handled in the interrupt */
    while (1) {
    }

    return 0;
}
