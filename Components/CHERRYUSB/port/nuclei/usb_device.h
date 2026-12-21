/**
 * @file    usb_device.h
 * @brief   CHERRYUSB device port declarations for the Nuclei XUC USB controller
 */
#ifndef _USBD_NUCLEI_XUC_H
#define _USBD_NUCLEI_XUC_H

#include "nuclei_sdk_hal.h"
#include "usbd_core.h"

/* XUC hardware endpoint index: EP0 + EP1 ~ EP7 */
#define ES_USB_PERH_EP_MAX_INDEX     (7U)

#define USB_EP_OUT 0
#define USB_EP_IN  1
#define USB_EP_IN_OUT  1

typedef enum {
    USB_EP0_STATE_SETUP = 0x0,      /**< SETUP stage */
    USB_EP0_STATE_IN_DATA = 0x1,    /**< Control IN data stage */
    USB_EP0_STATE_OUT_DATA = 0x3,   /**< Control OUT data stage */
    USB_EP0_STATE_IN_STATUS = 0x4,  /**< Control IN status stage (ZLP) */
    USB_EP0_STATE_OUT_STATUS = 0x5, /**< Control OUT status stage */
    USB_EP0_STATE_IN_ZLP = 0x6,     /**< Zero-length packet padding after the data stage */
    USB_EP0_STATE_STALL = 0x7,      /**< STALL has been sent */
} ep0_state_t;

/* Endpoint state: same actual/length semantics as Linux struct xuc_request */
struct xuc_ep_state {
    uint16_t ep_mps;        /* Endpoint max packet size */
    uint8_t ep_type;        /* Endpoint type */
    uint8_t ep_stalled;     /* Endpoint stall flag */
    uint8_t ep_enable;      /* Endpoint enable */
    uint8_t xfer_busy;      /* 1: a transfer is armed or pending, 0: idle */
    uint8_t *xfer_buf;      /* Pointer to the current packet buffer */
    uint32_t xfer_len;      /* Length still to be transferred */
    uint32_t actual_xfer_len; /* Length already transferred */
};

typedef struct xuc_udc {
    volatile uint8_t dev_addr;          /* Pending SET_ADDRESS address, applied after the status stage */
    volatile uint32_t fifo_size_offset; /* FIFO start address of the next endpoint, in 8-byte units */
    XUC_TypeDef *dev_xuc;
    __attribute__((aligned(32))) struct usb_setup_packet setup;
    struct xuc_ep_state in_ep[ES_USB_PERH_EP_MAX_INDEX + 1];  /*!< IN endpoint parameters*/
    struct xuc_ep_state out_ep[ES_USB_PERH_EP_MAX_INDEX + 1]; /*!< OUT endpoint parameters */
} xuc_udc_t;

/**
 * @brief Initialize the XUC USB device controller for CHERRYUSB
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_udc_init(XUC_TypeDef *xuc);

/**
 * @brief Reset one endpoint: clear FIFO leftovers, STALL and in-flight state
 *
 * @param ep Endpoint address
 * @return 0 on success
 */
int usbd_reset_endpoint(const uint8_t ep);

/**
 * @brief Read and clear the USB connection related global interrupts
 *
 * @param base Pointer to the XUC controller registers
 */
void usb_read_connection_interrupt(XUC_TypeDef *base);

/**
 * @brief Read the OUT endpoint interrupt flags of all endpoints
 *
 * @param base Pointer to the XUC controller registers
 * @return Bitmap of pending OUT endpoint interrupts
 */
uint32_t usb_read_dev_all_out_ep_interrupt(XUC_TypeDef *base);

/**
 * @brief Read the detailed interrupt status of one endpoint
 *
 * @param base  Pointer to the XUC controller registers
 * @param epnum Endpoint number
 * @return Detailed interrupt status bitmap
 */
uint32_t usb_read_ep_detailed_int_status(XUC_TypeDef *base, uint32_t epnum);

/**
 * @brief USB interrupt entry registered on XUC0_IRQn
 */
extern void XUC0_IRQHandler(void);

/**
 * @brief USB interrupt entry registered on USB_TOP0_IRQn
 */
extern void USB_TOP0_IRQHandler(void);

#endif
