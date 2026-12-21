/**
 * @file    usbh_xuc.h
 * @brief   CHERRYUSB host port declarations for the Nuclei XUC USB controller
 */
#ifndef _USBH_XUC_H
#define _USBH_XUC_H

#include "usbh_core.h"
#include "nuclei_sdk_hal.h"
#include "usbh_hub.h"

#define ES_USB_PERH_EP_MAX_INDEX     (4U)
#define ES_USB_HOST_DEFAULT_FIFO_SIZE (1024U)
#define ES_USB_HOST_DEFAULT_FIFO_SIZE_PARA ALD_USB_FIFO_SZ_1024
#define ES_USB_HOST_FIFO_STATIC_USED  (ES_USB_PERH_EP_MAX_INDEX * ES_USB_HOST_DEFAULT_FIFO_SIZE)

typedef enum {
    USB_EP0_STATE_SETUP = 0x0,      /**< SETUP DATA */
    USB_EP0_STATE_IN_DATA = 0x1,    /**< IN DATA */
    USB_EP0_STATE_OUT_DATA = 0x3,   /**< OUT DATA */
    USB_EP0_STATE_IN_STATUS = 0x4,  /**< IN status */
    USB_EP0_STATE_OUT_STATUS = 0x5, /**< OUT status */
} ep0_state_t;

struct xuc_pipe {
    uint8_t dev_addr;
    uint8_t ep_addr;
    uint8_t ep_type;
    uint8_t ep_interval;
    uint8_t speed;
    uint16_t ep_mps;
    bool inuse;
    uint32_t xfrd;
    volatile bool waiter;
    usb_osal_sem_t waitsem;
    struct usbh_hubport *hport;
    struct usbh_urb *urb;
    uint32_t iso_frame_idx;
};

struct xuc_hcd {
    XUC_TypeDef *xuc;
    volatile bool port_csc;
    volatile bool port_pec;
    volatile bool port_pe;
    struct xuc_pipe pipe_pool[ES_USB_PERH_EP_MAX_INDEX + 1][2]; /* Support Bidirectional ep */
};

#define XUC_EP_DETAIL_INT_ST(xuc, ep)   (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_DETAIL_INT_ST  + ((ep) * 0x40)))
#define XUC_EP_DETAIL_INT_EN(xuc, ep)   (*(volatile uint32_t *)((uintptr_t)&(xuc)->EP0_DETAIL_INT_EN  + ((ep) * 0x40)))

/* All functions access registers through the XUC_TypeDef *xuc pointer, no globals */

/**
 * @brief Initialize the XUC host controller
 *
 * @param xuc Pointer to the XUC controller registers
 */
void xuc_hcd_init(XUC_TypeDef *xuc);

/**
 * @brief Get the max packet size of one host pipe
 *
 * @param xuc Pointer to the XUC controller registers
 * @param p   Host pipe
 * @return Max packet size in bytes
 */
uint16_t xuc_usbh_get_pipe_info_ep_mps(XUC_TypeDef *xuc, struct xuc_pipe *p);

/**
 * @brief Low level host controller initialization
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_hc_low_level_init(XUC_TypeDef *xuc);

/**
 * @brief Low level host controller de-initialization
 *
 * @param xuc Pointer to the XUC controller registers
 */
void usb_hc_low_level_deinit(XUC_TypeDef *xuc);

/**
 * @brief Handle a root hub control request
 *
 * @param xuc   Pointer to the XUC controller registers
 * @param setup Setup packet
 * @param buf   Data buffer
 * @return 0 on success, negative on failure
 */
int usbh_roothub_control_xuc(XUC_TypeDef *xuc, struct usb_setup_packet *setup, uint8_t *buf);

/**
 * @brief Allocate a host pipe for one endpoint
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param pipe   Allocated pipe handle
 * @param ep_cfg Endpoint configuration
 * @return 0 on success, negative on failure
 */
int usbh_pipe_alloc_xuc(XUC_TypeDef *xuc, usbh_pipe_t *pipe, const struct usbh_endpoint_cfg *ep_cfg);

/**
 * @brief Reconfigure an existing host pipe
 *
 * @param xuc      Pointer to the XUC controller registers
 * @param pipe     Host pipe
 * @param dev_addr Device address
 * @param ep_mps   Max packet size
 * @param mult     Transactions per microframe
 * @return 0 on success, negative on failure
 */
int usbh_ep_pipe_reconfigure_xuc(XUC_TypeDef *xuc, usbh_pipe_t pipe, uint8_t dev_addr, uint8_t ep_mps, uint8_t mult);

/**
 * @brief Free a host pipe
 *
 * @param xuc  Pointer to the XUC controller registers
 * @param pipe Host pipe
 * @return 0 on success, negative on failure
 */
int usbh_pipe_free_xuc(XUC_TypeDef *xuc, usbh_pipe_t pipe);

/**
 * @brief Cancel a queued URB
 *
 * @param xuc Pointer to the XUC controller registers
 * @param urb URB to cancel
 * @return 0 on success, negative on failure
 */
int usbh_kill_urb_xuc(XUC_TypeDef *xuc, struct usbh_urb *urb);

/**
 * @brief Convert a FIFO depth to the hardware log2 encoded value
 *
 * @param xuc      Pointer to the XUC controller registers
 * @param fifosize FIFO depth
 * @return Log2 encoded FIFO depth
 */
uint32_t usb_log2(XUC_TypeDef *xuc, uint32_t fifosize);

/**
 * @brief Configure one host endpoint
 *
 * @param xuc           Pointer to the XUC controller registers
 * @param epnum         Endpoint number
 * @param is_in         Direction, 0 = OUT, 1 = IN
 * @param fifosize      FIFO depth
 * @param FIFOStartAddr FIFO start address
 * @param hs_ls         Speed, 0 = full speed, 1 = high speed
 * @param ep_mode       Endpoint transfer type
 */
void usb_host_ep_config(XUC_TypeDef *xuc, uint32_t epnum, uint32_t is_in, uint32_t fifosize, uint32_t FIFOStartAddr, uint32_t hs_ls, uint32_t ep_mode);

/**
 * @brief Initialize a control pipe
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param pipe   Host pipe
 * @param setup  Setup packet
 * @param buffer Data buffer
 * @param buflen Data length in bytes
 */
void xuc_control_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, struct usb_setup_packet *setup, uint8_t *buffer, uint32_t buflen);

/**
 * @brief Switch the host controller bus speed
 *
 * @param xuc   Pointer to the XUC controller registers
 * @param speed 0 = full speed, 1 = high speed
 * @return Configured speed
 */
uint8_t xuc_cfg_speed(XUC_TypeDef *xuc, uint8_t speed);

/**
 * @brief Initialize an interrupt pipe
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param pipe   Host pipe
 * @param buffer Data buffer
 * @param buflen Data length in bytes
 */
void xuc_intr_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen);

/**
 * @brief Initialize an isochronous pipe
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param pipe   Host pipe
 * @param buffer Data buffer
 * @param buflen Data length in bytes
 */
void xuc_iso_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen);

/**
 * @brief Initialize a bulk pipe
 *
 * @param xuc    Pointer to the XUC controller registers
 * @param pipe   Host pipe
 * @param buffer Data buffer
 * @param buflen Data length in bytes
 */
void xuc_bulk_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen);

/**
 * @brief Submit a URB to the host controller
 *
 * @param xuc Pointer to the XUC controller registers
 * @param urb URB to submit
 * @return 0 on success, negative on failure
 */
int usbh_submit_urb_xuc(XUC_TypeDef *xuc, struct usbh_urb *urb);

/**
 * @brief Initialize the host controller for CHERRYUSB
 *
 * @param xuc Pointer to the XUC controller registers
 * @return 0 on success, negative on failure
 */
int usb_hc_init_xuc(XUC_TypeDef *xuc);

/**
 * @brief Handle the endpoint 0 state machine
 *
 * @param xuc Pointer to the XUC controller registers
 */
void handle_ep0(XUC_TypeDef *xuc);

/**
 * @brief Read and clear the host connection related global interrupts
 *
 * @param xuc Pointer to the XUC controller registers
 */
void USB_host_ReadConnectionInterrupt(XUC_TypeDef *xuc);

/**
 * @brief Read the OUT endpoint interrupt flags of all endpoints
 *
 * @param xuc Pointer to the XUC controller registers
 * @return Bitmap of pending OUT endpoint interrupts
 */
uint32_t usb_read_dev_all_out_ep_interrupt(XUC_TypeDef *xuc);

/**
 * @brief Read the detailed interrupt status of one endpoint
 *
 * @param xuc   Pointer to the XUC controller registers
 * @param epnum Endpoint number
 * @return Detailed interrupt status bitmap
 */
uint32_t usb_read_ep_detailed_int_status(XUC_TypeDef *xuc, uint32_t epnum);

/**
 * @brief USB interrupt entry registered on XUC0_IRQn
 */
extern void XUC0_IRQHandler(void);

/**
 * @brief USB interrupt entry registered on USB_TOP0_IRQn
 */
extern void USB_TOP0_IRQHandler(void);

/**
 * @brief CHERRYUSB fixed-signature host init callback
 *
 * @return 0 on success, negative on failure
 */
int usb_hc_init(void);

/**
 * @brief CHERRYUSB fixed-signature root hub control callback
 *
 * @param setup Setup packet
 * @param buf   Data buffer
 * @return 0 on success, negative on failure
 */
int usbh_roothub_control(struct usb_setup_packet *setup, uint8_t *buf);

/**
 * @brief CHERRYUSB fixed-signature pipe reconfigure callback
 *
 * @param pipe     Host pipe
 * @param dev_addr Device address
 * @param ep_mps   Max packet size
 * @param mult     Transactions per microframe
 * @return 0 on success, negative on failure
 */
int usbh_ep_pipe_reconfigure(usbh_pipe_t pipe, uint8_t dev_addr, uint8_t ep_mps, uint8_t mult);

/**
 * @brief CHERRYUSB fixed-signature pipe allocation callback
 *
 * @param pipe   Allocated pipe handle
 * @param ep_cfg Endpoint configuration
 * @return 0 on success, negative on failure
 */
int usbh_pipe_alloc(usbh_pipe_t *pipe, const struct usbh_endpoint_cfg *ep_cfg);

/**
 * @brief CHERRYUSB fixed-signature pipe free callback
 *
 * @param pipe Host pipe
 * @return 0 on success, negative on failure
 */
int usbh_pipe_free(usbh_pipe_t pipe);

/**
 * @brief CHERRYUSB fixed-signature URB submit callback
 *
 * @param urb URB to submit
 * @return 0 on success, negative on failure
 */
int usbh_submit_urb(struct usbh_urb *urb);

/**
 * @brief CHERRYUSB fixed-signature URB cancel callback
 *
 * @param urb URB to cancel
 * @return 0 on success, negative on failure
 */
int usbh_kill_urb(struct usbh_urb *urb);

#endif
