#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "usbd_core.h"
#include "usbd_hid.h"
#include "main.h"

#define CONFIG_USBDEV_EP_NUM  6

typedef enum {
    USB_EP0_STATE_SETUP = 0x0,      /**< SETUP DATA */
    USB_EP0_STATE_IN_DATA = 0x1,    /**< IN DATA */
    USB_EP0_STATE_OUT_DATA = 0x3,   /**< OUT DATA */
    USB_EP0_STATE_IN_STATUS = 0x4,  /**< IN status */
    USB_EP0_STATE_OUT_STATUS = 0x5, /**< OUT status */
    USB_EP0_STATE_IN_ZLP = 0x6,     /**< OUT status */
    USB_EP0_STATE_STALL = 0x7,      /**< STALL status */
} ep0_state_t;

/* Endpoint state */
struct musb_ep_state {
    uint16_t ep_mps;    /* Endpoint max packet size */
    uint8_t ep_type;    /* Endpoint type */
    uint8_t ep_stalled; /* Endpoint stall flag */
    uint8_t ep_enable;  /* Endpoint enable */
    uint8_t *xfer_buf;
    uint32_t xfer_len;
    uint32_t actual_xfer_len;
};

extern void XUC0_IRQHandler(void);

/**
 * @brief Run the XUC0 USB device CDC virtual COM port demo.
 */
int main()
{
    printf("[XUC0] USB Device CDC: virtual COM port demo\r\n");

    /* Mark the non-cacheable memory region for USB DMA buffers */
    board_init_pmp();

    /* Configure the controller PHY and clocks */
    xuc_clk_phy_div(7);
    xuc_clk_init();

    /* Enable the controller clock and release reset */
    xuc0_clk_en(ENABLE);
    xuc0_set_rst(DISABLE);
    xuc0_set_rst(ENABLE);

    /* Enable interrupts and register the controller IRQ handler */
    __enable_irq();
    ECLIC_Register_IRQ(XUC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT,
                       ECLIC_LEVEL_TRIGGER, 3, 1,
                       XUC0_IRQHandler);

    /* Initialize CDC ACM descriptors */
    cdc_acm_descriptor_init();

    /* USB events are handled in the interrupt */
    while (1) {
    }

    return 0;
}
