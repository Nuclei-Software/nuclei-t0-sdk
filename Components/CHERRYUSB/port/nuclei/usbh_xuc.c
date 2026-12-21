/**
 * @file    usbh_xuc.c
 * @brief   CHERRYUSB host port implementation for the Nuclei XUC USB controller
 */
#include "usbh_xuc.h"

#define USBH_XUC_EP_DETAIL_INT_MASK                                       \
    (USB_EP1_DETAIL_INT_EN_RCV_STALL | USB_EP1_DETAIL_INT_EN_NO_RSP_ERR | \
     USB_EP1_DETAIL_INT_EN_NAK_TIMEOUT |                                  \
     USB_EP1_DETAIL_INT_EN_INT_RCV_NAK |                                  \
     USB_EP1_DETAIL_INT_EN_ISO_TIMEOUT |                                  \
     USB_EP1_DETAIL_INT_EN_SET_RX_PKTRDY |                                \
     USB_EP1_DETAIL_INT_EN_CLR_TX_PKTRDY)

/* g_xuc_hcd instance, struct xuc_hcd is declared in usbh_xuc.h */
struct xuc_hcd g_xuc_hcd;

static volatile uint8_t s_usb_ep0_state = USB_EP0_STATE_SETUP;

/* Enable endpoint interrupts and the per-endpoint detail interrupts */
static void usbh_xuc_ep_int_enable(XUC_TypeDef *xuc)
{
    uint32_t ep_int_mask;

    if (xuc == NULL) {
        return;
    }

    /* bit0 = EP0, bit1~4 = EP1~EP4 TX, bit17~20 = EP1~EP4 RX */
    ep_int_mask = (0x1u << (ES_USB_PERH_EP_MAX_INDEX + 1)) - 1u;
    xuc->EP_INT_EN = ep_int_mask | (ep_int_mask << 16);

    for (uint8_t i = 0; i <= ES_USB_PERH_EP_MAX_INDEX; i++) {
        XUC_EP_DETAIL_INT_EN(xuc, i) |= USBH_XUC_EP_DETAIL_INT_MASK;
    }
}

static uint8_t usbh_get_port_speed(XUC_TypeDef *xuc, const uint8_t port)
{
    uint8_t speed = USB_SPEED_UNKNOWN;

    uint32_t reg_val = xuc->PHY_STATUS;
    if (reg_val & USB_PHY_STATUS_HS_MODE) {
        return USB_SPEED_HIGH;
    } else if (reg_val & USB_PHY_STATUS_FS_DEV) {
        return USB_SPEED_FULL;
    } else if (reg_val & USB_PHY_STATUS_LS_DEV) {
        return USB_SPEED_LOW;
    }
    return speed;
}
static int usbh_reset_port(XUC_TypeDef *xuc, const uint8_t port)
{
    g_xuc_hcd.port_pe = 0;
    xuc->PHY_CTRL |= USB_PHY_CTRL_RESET; // phyRst
    usb_osal_msleep(20);
    xuc->PHY_CTRL &= ~USB_PHY_CTRL_RESET; // phyRst
    usb_osal_msleep(20);
    g_xuc_hcd.port_pe = 1;
    return 0;
}

void xuc_hcd_init(XUC_TypeDef *xuc)
{
    memset(&g_xuc_hcd, 0 ,sizeof(g_xuc_hcd));
    g_xuc_hcd.xuc = xuc;

    /* Enable endpoint interrupts once the controller instance is bound */
    usbh_xuc_ep_int_enable(xuc);
}

uint16_t xuc_usbh_get_pipe_info_ep_mps(XUC_TypeDef *xuc, struct xuc_pipe * p)
{
    if (p)
        return p->ep_mps;
    else
        return 0;
}

 void usb_hc_low_level_init(XUC_TypeDef *xuc)
{
}

 void usb_hc_low_level_deinit(XUC_TypeDef *xuc)
{
}

int usbh_roothub_control_xuc(XUC_TypeDef *xuc, struct usb_setup_packet *setup, uint8_t *buf)
{
    uint8_t nports;
    uint8_t port;
    uint32_t status;

    nports = CONFIG_USBHOST_MAX_RHPORTS;
    port = setup->wIndex;
    if (setup->bmRequestType & USB_REQUEST_RECIPIENT_DEVICE) {
        switch (setup->bRequest) {
            case HUB_REQUEST_CLEAR_FEATURE:
                switch (setup->wValue) {
                    case HUB_FEATURE_HUB_C_LOCALPOWER:
                        break;
                    case HUB_FEATURE_HUB_C_OVERCURRENT:
                        break;
                    default:
                        return -EPIPE;
                }
                break;
            case HUB_REQUEST_SET_FEATURE:
                switch (setup->wValue) {
                    case HUB_FEATURE_HUB_C_LOCALPOWER:
                        break;
                    case HUB_FEATURE_HUB_C_OVERCURRENT:
                        break;
                    default:
                        return -EPIPE;
                }
                break;
            case HUB_REQUEST_GET_DESCRIPTOR:
                break;
            case HUB_REQUEST_GET_STATUS:
                memset(buf, 0, 4);
                break;
            default:
                break;
        }
    } else if (setup->bmRequestType & USB_REQUEST_RECIPIENT_OTHER) {
        switch (setup->bRequest) {
            case HUB_REQUEST_CLEAR_FEATURE:
                if (!port || port > nports) {
                    return -EPIPE;
                }

                switch (setup->wValue) {
                    case HUB_PORT_FEATURE_ENABLE:
                        break;
                    case HUB_PORT_FEATURE_SUSPEND:
                    case HUB_PORT_FEATURE_C_SUSPEND:
                        break;
                    case HUB_PORT_FEATURE_POWER:
                        break;
                    case HUB_PORT_FEATURE_C_CONNECTION:
                        g_xuc_hcd.port_csc = 0;
                        break;
                    case HUB_PORT_FEATURE_C_ENABLE:
                        g_xuc_hcd.port_pec = 0;
                        break;
                    case HUB_PORT_FEATURE_C_OVER_CURREN:
                        break;
                    case HUB_PORT_FEATURE_C_RESET:
                        break;
                    default:
                        return -EPIPE;
                }
                break;
            case HUB_REQUEST_SET_FEATURE:
                if (!port || port > nports) {
                    return -EPIPE;
                }

                switch (setup->wValue) {
                    case HUB_PORT_FEATURE_SUSPEND:
                        break;
                    case HUB_PORT_FEATURE_POWER:
                        break;
                    case HUB_PORT_FEATURE_RESET:
                        usbh_reset_port(xuc, port);
                        break;

                    default:
                        return -EPIPE;
                }
                break;
            case HUB_REQUEST_GET_STATUS:
                if (!port || port > nports) {
                    return -EPIPE;
                }

                status = 0;
                if (g_xuc_hcd.port_csc) {
                    status |= (1 << HUB_PORT_FEATURE_C_CONNECTION);
                }
                if (g_xuc_hcd.port_pec) {
                    status |= (1 << HUB_PORT_FEATURE_C_ENABLE);
                }

                if (g_xuc_hcd.port_pe) {
                    status |= (1 << HUB_PORT_FEATURE_CONNECTION);
                    status |= (1 << HUB_PORT_FEATURE_ENABLE);
                    if (usbh_get_port_speed(xuc, port) == USB_SPEED_LOW) {
                        status |= (1 << HUB_PORT_FEATURE_LOWSPEED);
                    } else if (usbh_get_port_speed(xuc, port) == USB_SPEED_HIGH) {
                        status |= (1 << HUB_PORT_FEATURE_HIGHSPEED);
                    }
                }

                memcpy(buf, &status, 4);
                break;
            default:
                break;
        }
    }
    return 0;
}

int usbh_pipe_alloc_xuc(XUC_TypeDef *xuc, usbh_pipe_t *pipe, const struct usbh_endpoint_cfg *ep_cfg)
{
    struct xuc_pipe *ppipe;
    uint8_t old_ep_index;
    uint8_t ep_idx;
    usb_osal_sem_t waitsem;

    ep_idx = ep_cfg->ep_addr & 0x7f;

    if (ep_idx > ES_USB_PERH_EP_MAX_INDEX) {
        return -ENOMEM;
    }

    if (ep_cfg->ep_addr & 0x80) {
        ppipe = &g_xuc_hcd.pipe_pool[ep_idx][1];
    } else {
        ppipe = &g_xuc_hcd.pipe_pool[ep_idx][0];
    }

    /* store variables */
    waitsem = ppipe->waitsem;

    memset(ppipe, 0, sizeof(struct xuc_pipe));

    ppipe->ep_addr = ep_cfg->ep_addr;
    ppipe->ep_type = ep_cfg->ep_type;
    ppipe->ep_mps = ep_cfg->ep_mps;
    ppipe->ep_interval = ep_cfg->ep_interval;
    ppipe->speed = ep_cfg->hport->speed;
    ppipe->dev_addr = ep_cfg->hport->dev_addr;
    ppipe->hport = ep_cfg->hport;

    if (ep_cfg->ep_type == USB_ENDPOINT_TYPE_CONTROL)
    {

    }
    else
    {
        if ((ep_cfg->ep_mps) > ES_USB_HOST_DEFAULT_FIFO_SIZE)
        {
            USB_LOG_ERR("please change usb_fifo");
        }
        else
        {

        }
    }
    /* restore variable */
    ppipe->inuse = true;
    ppipe->waitsem = waitsem;

    *pipe = (usbh_pipe_t)ppipe;
    return 0;
}

int usbh_ep_pipe_reconfigure_xuc(XUC_TypeDef *xuc, usbh_pipe_t pipe, uint8_t dev_addr, uint8_t ep_mps, uint8_t mult)
{
    struct xuc_pipe *ppipe = (struct xuc_pipe *)pipe;

    ppipe->dev_addr = dev_addr;
    ppipe->ep_mps = ep_mps;

    return 0;
}

int usbh_pipe_free_xuc(XUC_TypeDef *xuc, usbh_pipe_t pipe)
{
    struct xuc_pipe *ppipe;
    struct usbh_urb *urb;

    ppipe = (struct xuc_pipe *)pipe;

    if (!ppipe) {
        return -EINVAL;
    }

    urb = ppipe->urb;

    if (urb) {
        usbh_kill_urb_xuc(xuc, urb);
    }

    return 0;
}

int usbh_kill_urb_xuc(XUC_TypeDef *xuc, struct usbh_urb *urb)
{
    struct xuc_pipe *pipe;

    if (!urb) {
        return -EINVAL;
    }

    pipe = urb->pipe;

    if (!pipe) {
        return -EINVAL;
    }

    if (pipe->waiter) {
        pipe->waiter = false;
        urb->errorcode = -ESHUTDOWN;
        usb_osal_sem_give(pipe->waitsem);
    }
    return 0;
}

uint32_t usb_log2(XUC_TypeDef *xuc, uint32_t fifosize)
{
    uint32_t res = 0;
    while (fifosize > 1) {
        fifosize = fifosize >> 1;
        res++;
    }
    return res;
}
void usb_host_ep_config(XUC_TypeDef *xuc, uint32_t epnum, uint32_t is_in, uint32_t fifosize, uint32_t FIFOStartAddr,uint32_t hs_ls,uint32_t ep_mode)
{
    uint32_t fifosize_log2;

    if (fifosize < 8)
        fifosize = 8;

    fifosize_log2 = usb_log2(xuc, fifosize);
    if (epnum == 0) {
        xuc->EP0_CFG |=  fifosize << 16; // Maximum payload, low: 8 full: 8, 16, 32, 64 high: 64
        xuc->EP0_FIFO_SIZE_ADDR = USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO | FIFOStartAddr << 4 | fifosize_log2 << 0;
        if (hs_ls == USB_OTG_SPEED_FULL) {
            XUC_EP_COM_CFG(xuc, epnum) |= 0xff << 8 | 2 << 6;
        } else if (hs_ls == USB_OTG_SPEED_HIGH) {
            XUC_EP_COM_CFG(xuc, epnum) |= 0xff << 8 | 1 << 6;
        }
    } else {
        if (is_in == USB_EP_IN) {
            XUC_EP_CFG(xuc, epnum) |= USB_EP1_CFG_ACT_RX;  // Rx
        } else {
            XUC_EP_CFG(xuc, epnum) &= ~USB_EP1_CFG_ACT_RX; // Tx
        }
        XUC_EP_FIFO_SIZE_ADDR(xuc, epnum) = USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO | FIFOStartAddr << 4 | fifosize_log2 << 0;
        /* TxRxMaxPayload mode: int */
        if (hs_ls == USB_OTG_SPEED_FULL) {
            XUC_EP_EPX_TRAN(xuc, epnum) = 0x40 | ep_mode << 16 | epnum << 20;
            XUC_EP_COM_CFG(xuc, epnum) |= 0xff << 8 | 2 << 6;
        } else if (hs_ls == USB_OTG_SPEED_HIGH) {
            XUC_EP_EPX_TRAN(xuc, epnum) = 0x200 | ep_mode << 16 | epnum << 20;
            XUC_EP_COM_CFG(xuc, epnum) |= 0xff << 8 | 1 << 6;
        }
    }
    FIFOStartAddr += fifosize / 8; /* 8 byte unit */
}

void xuc_control_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, struct usb_setup_packet *setup, uint8_t *buffer, uint32_t buflen)
{
    uint8_t old_ep_index;
    usb_set_dev_address(xuc,pipe->dev_addr);
    xuc->EP0_CFG |= USB_EP0_CFG_SETUP_PKT;              /* SetupPkt */
    usb_fifo_write(xuc,0, 8, (uint8_t *)setup);
    xuc->EP0_CFG &= ~USB_EP0_CFG_SETUP_PKT;             /* SetupPkt finish */

}

uint8_t xuc_cfg_speed(XUC_TypeDef *xuc, uint8_t speed)
{
    switch (speed){
        case 1:
            return 3;
        case 2:
         return 2;
        case 3:
            return 1;
        default :
            return 0;
    }
}

void xuc_intr_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen)
{
    uint8_t ep_idx;
    uint8_t old_ep_index;
    ep_idx = pipe->ep_addr & 0x7f;
    usb_set_dev_address(xuc,pipe->dev_addr);

    if (pipe->ep_addr & 0x80)
    {
        XUC_EP_CFG(xuc, ep_idx) |= USB_EP1_CFG_ACT_RX;  // Rx
        XUC_EP_FIFO_SIZE_ADDR(xuc, ep_idx) =  0x40 << 4 | usb_log2(xuc, 4) << 0;
        XUC_EP_EPX_TRAN(xuc, ep_idx) = 0x40 | 3 << 16 | ep_idx << 20 | (pipe->ep_interval << 24);
        XUC_EP_COM_CFG(xuc, ep_idx) |= 0x1f << 8 | (xuc_cfg_speed(xuc, pipe->speed) << 6) ;  //int port
        XUC_EP_COM_CFG(xuc, ep_idx) |= USB_EP1_COM_CFG_REQ_IN; /* reqIN */
    }
    else
    {
        usb_activate_ep(xuc,ep_idx,2,8,8,3);
        if (buflen > pipe->ep_mps)
            buflen = pipe->ep_mps;
        XUC_EP_EPX_TRAN(xuc, ep_idx) |= 3<<16; //Interrupt
        XUC_EP_COM_CFG(xuc, ep_idx) |= pipe->ep_interval<<8;  //NAK_LIMIT
        usb_fifo_write(xuc,ep_idx ,buflen ,buffer);
    }
}

void xuc_iso_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen)
{
    uint8_t ep_idx;
    uint32_t reg_tmp;
    ep_idx = pipe->ep_addr & 0x7f;

    if (pipe->ep_addr & 0x80)
    {
        XUC_EP_CFG(xuc, ep_idx) |= USB_EP1_CFG_ACT_RX;  // Rx
        XUC_EP_EPX_TRAN(xuc, ep_idx) = pipe->ep_mps | 2<<12 | 1 << 16 | ep_idx << 20 | 6 <<24; //Isochronous
        XUC_EP_FIFO_SIZE_ADDR(xuc, ep_idx) =  10<< 4 | usb_log2(xuc, pipe->ep_mps ) << 0;

        XUC_EP_CFG(xuc, ep_idx) |= USB_EP1_CFG_AUTO_REQ;  // auto req
        reg_tmp =  XUC_EP_COM_CFG(xuc, ep_idx) ;
        reg_tmp &= ~BITS(6,7);
        reg_tmp |= USB_EP1_COM_CFG_TARGET_SPEED_HIGH_SPEED;
        reg_tmp |= 0x1f<<8 |  USB_EP1_COM_CFG_REQ_IN;
        XUC_EP_COM_CFG(xuc, ep_idx) = reg_tmp;
    }
    else
    {
        XUC_EP_CFG(xuc, ep_idx) &= ~USB_EP1_CFG_ACT_RX; // Tx
        XUC_EP_FIFO_SIZE_ADDR(xuc, ep_idx) = USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO | 1024 << 4 | usb_log2(xuc, 4) << 0;
        XUC_EP_EPX_TRAN(xuc, ep_idx) = 0x400 | 1 << 16 | ep_idx << 20;
        XUC_EP_COM_CFG(xuc, ep_idx) |= xuc_cfg_speed(xuc,pipe->speed) <<6| pipe->ep_interval<<8;  //NAK_LIMIT
        if (buflen > pipe->ep_mps)
            buflen = pipe->ep_mps;
        usb_fifo_write(xuc,ep_idx ,buflen ,buffer);
    }
}

void xuc_bulk_pipe_init(XUC_TypeDef *xuc, struct xuc_pipe *pipe, uint8_t *buffer, uint32_t buflen)
{
    uint8_t ep_idx;
    ep_idx = pipe->ep_addr & 0x7f;
    usb_set_dev_address(xuc,pipe->dev_addr);
    if (pipe->ep_addr & 0x80)    //in
    {
        XUC_EP_CFG(xuc, ep_idx) |= USB_EP1_CFG_ACT_RX;  // Rx
        XUC_EP_FIFO_SIZE_ADDR(xuc, ep_idx) =   72 << 4 | usb_log2(xuc, 0x200) << 0;
        XUC_EP_EPX_TRAN(xuc, ep_idx) = 0x200 | 2 << 16 | ep_idx << 20 ;
        XUC_EP_COM_CFG(xuc, ep_idx) |=  0x1f << 8 | (xuc_cfg_speed(xuc,pipe->speed) << 6) ; ;
        XUC_EP_COM_CFG(xuc, ep_idx) |= USB_EP1_COM_CFG_REQ_IN; /* reqIN */
    }
    else    //out
    {
        XUC_EP_CFG(xuc, ep_idx) &= ~USB_EP1_CFG_ACT_RX; // Tx
        XUC_EP_FIFO_SIZE_ADDR(xuc, ep_idx) =  8 << 4 | usb_log2(xuc, 0x200) << 0;
        XUC_EP_EPX_TRAN(xuc, ep_idx) = 0x200 | 2 << 16 | ep_idx << 20;
        XUC_EP_COM_CFG(xuc, ep_idx) |= 0x1f << 8 | (xuc_cfg_speed(xuc,pipe->speed) << 6) ;;
        /* Host OUT endpoints do not use the PING flow */
        XUC_EP_COM_CFG(xuc, ep_idx) &= ~USB_EP1_COM_CFG_DIS_PING;
        if (buflen > pipe->ep_mps)
            buflen = pipe->ep_mps;

        usb_fifo_write(xuc,ep_idx ,buflen ,buffer);
    }
}

int usbh_submit_urb_xuc(XUC_TypeDef *xuc, struct usbh_urb *urb)
{
    struct xuc_pipe *pipe;
    size_t flags;
    int ret = 0;

    if (!urb) {
        USB_LOG_INFO("[=]%s urb is null\r\n", __func__);
        return -EINVAL;
    }

    pipe = urb->pipe;

    if (!pipe) {
        USB_LOG_INFO("[=]%s pipe is null\r\n", __func__);
        return -EINVAL;
    }

    if (!pipe->hport->connected) {
        return -ENODEV;
    }

    if (pipe->urb) {
        return -EBUSY;
    }

    flags = usb_osal_enter_critical_section();

    pipe->waiter = false;
    pipe->xfrd = 0;
    pipe->urb = urb;
    urb->errorcode = -EBUSY;
    urb->actual_length = 0;

    if (urb->timeout > 0) {
        pipe->waiter = true;
    }
    usb_osal_leave_critical_section(flags);
    switch (pipe->ep_type) {
        case USB_ENDPOINT_TYPE_CONTROL:
            s_usb_ep0_state = USB_EP0_STATE_SETUP;
            xuc_control_pipe_init(xuc, pipe, urb->setup, urb->transfer_buffer, urb->transfer_buffer_length);
            break;
        case USB_ENDPOINT_TYPE_BULK:
            xuc_bulk_pipe_init(xuc, pipe, urb->transfer_buffer, urb->transfer_buffer_length);
            break;
        case USB_ENDPOINT_TYPE_INTERRUPT:
            xuc_intr_pipe_init(xuc, pipe, urb->transfer_buffer, urb->transfer_buffer_length);
            break;
        case USB_ENDPOINT_TYPE_ISOCHRONOUS:
            pipe->iso_frame_idx = 0;
            xuc_iso_pipe_init(xuc, pipe, urb->transfer_buffer, urb->transfer_buffer_length);
            break;
        default:
            break;
    }
    if (urb->timeout > 0) {
        /* wait until timeout or sem give */
        ret = usb_osal_sem_take(pipe->waitsem, urb->timeout);
        if (ret < 0) {
            goto errout_timeout;
        }
        ret = urb->errorcode;
    }
    return ret;
errout_timeout:
    pipe->waiter = false;

    /* Detach the urb, otherwise every later submit on this pipe returns -EBUSY */
    if (pipe->urb == urb) {
        pipe->urb = NULL;
    }
    urb->errorcode = ret;

    /* Drop the leftovers of this transfer in the controller */
    XUC_EP_FIFO_SIZE_ADDR(xuc, pipe->ep_addr & 0x7f) |= USB_EP1_FIFO_SIZE_ADDR_FLUSH_FIFO;
    XUC_EP_DETAIL_INT_ST(xuc, pipe->ep_addr & 0x7f) = USBH_XUC_EP_DETAIL_INT_MASK;

    usbh_kill_urb_xuc(xuc, urb);
    return ret;
}

int usb_hc_init_xuc(XUC_TypeDef *xuc)
{
    /* Called from the usbh_hub thread, the instance must be bound first */
    if (xuc == NULL) {
        return -EINVAL;
    }
    /* pipe_pool is indexed by 0..ES_USB_PERH_EP_MAX_INDEX */
    for (uint8_t i = 0; i <= ES_USB_PERH_EP_MAX_INDEX; i++) {
        g_xuc_hcd.pipe_pool[i][0].waitsem = usb_osal_sem_create(0);
        g_xuc_hcd.pipe_pool[i][1].waitsem = usb_osal_sem_create(0);
    }

    usb_hc_low_level_init(xuc);

    /* Enable endpoint interrupts again in case they were reset meanwhile */
    usbh_xuc_ep_int_enable(xuc);

    return 0;
}

static inline void xuc_pipe_waitup(XUC_TypeDef *xuc, struct xuc_pipe *pipe)
{
    struct usbh_urb *urb;

    urb = pipe->urb;
    pipe->urb = NULL;

    if (urb == NULL) {
        return;
    }

    if (pipe->waiter) {
        pipe->waiter = false;
        usb_osal_sem_give_from_isr(pipe->waitsem);
    }

    if (urb->complete) {
        if (urb->errorcode < 0) {
            urb->complete(urb->arg, urb->errorcode);
        } else {
            urb->complete(urb->arg, urb->actual_length);
        }
    }
}
void handle_ep0(XUC_TypeDef *xuc)
{
    struct xuc_pipe *pipe;
    struct usbh_urb *urb;
    uint32_t size;

    uint32_t ep0_status = XUC_EP_DETAIL_INT_ST(xuc, 0);
    if (ep0_status==0)
    {
        xuc->EP_INT = USB_EP_INT_EP0;
        return ;
    }

    pipe = (struct xuc_pipe *)&g_xuc_hcd.pipe_pool[0][0];
    urb = pipe->urb;
    if (urb == NULL) {
        /* No pending control transfer, clear the status to stop the interrupt storm */
        XUC_EP_DETAIL_INT_ST(xuc, 0) = ep0_status;
        xuc->EP_INT = USB_EP_INT_EP0;
        return;
    }

    if (ep0_status & USB_EP0_DETAIL_INT_ST_RCV_STALL)
    {
        XUC_EP_DETAIL_INT_ST(xuc, 0) = USB_EP0_DETAIL_INT_ST_RCV_STALL;
        printf("recv stall............\r\n");
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
        urb->errorcode = -EPERM;
        xuc_pipe_waitup(xuc, pipe);
        return;
    }
    if (ep0_status & USB_EP0_DETAIL_INT_ST_NO_RSP_ERR)
    {
        XUC_EP_DETAIL_INT_ST(xuc, 0) = USB_EP0_DETAIL_INT_ST_NO_RSP_ERR;
        printf("recv ERROR..........\r\n");
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
        urb->errorcode = -EIO;
        xuc_pipe_waitup(xuc, pipe);
        return;
    }

    if (ep0_status & USB_EP0_DETAIL_INT_ST_NAK_TIMEOUT)
    {
        XUC_EP_DETAIL_INT_ST(xuc, 0) = USB_EP0_DETAIL_INT_ST_NAK_TIMEOUT;
        printf("nak timelimt..........\r\n");
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
        urb->errorcode = -EIO;
        xuc_pipe_waitup(xuc, pipe);
        return;
    }

    if (ep0_status & USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY)
    {
        XUC_EP_DETAIL_INT_ST(xuc, 0) = USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY;
    }
    if (ep0_status & USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY)
    {

    }

    switch (s_usb_ep0_state) {
        case USB_EP0_STATE_SETUP:
            urb->actual_length += 8;
            if (urb->transfer_buffer_length) {
                if (urb->setup->bmRequestType & 0x80) {
                    s_usb_ep0_state = USB_EP0_STATE_IN_DATA;
                    XUC_EP_COM_CFG(xuc, 0) |= USB_EP0_COM_CFG_REQ_IN; /* reqIN */
                } else {
                    s_usb_ep0_state = USB_EP0_STATE_OUT_DATA;
                    size = urb->transfer_buffer_length;
                    if (size > pipe->ep_mps) {
                        size = pipe->ep_mps;
                    }
                    xuc->EP0_CFG &= ~USB_EP0_CFG_SETUP_PKT;
                    usb_fifo_write(xuc,0 ,size,urb->transfer_buffer );
                    urb->transfer_buffer += size;
                    urb->transfer_buffer_length -= size;
                    urb->actual_length += size;
                }
            }
            else {
                s_usb_ep0_state = USB_EP0_STATE_IN_STATUS;
                xuc->EP0_CFG |= USB_EP0_CFG_STATUS_PKT;          /* status StatusPkt */
                xuc->EP0_COM_CFG |= USB_EP0_COM_CFG_REQ_IN;          /* reqIN */
            }
            break;
        case USB_EP0_STATE_IN_DATA:

            if (ep0_status & USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY)
            {
                size = urb->transfer_buffer_length;
                if (size > pipe->ep_mps) {
                    size = pipe->ep_mps;
                }
                xuc->EP0_CFG &= ~USB_EP0_CFG_STATUS_PKT;
                size = MIN(size, (xuc->EP0_RX_BYTES));
                usb_fifo_read(xuc,0, size, urb->transfer_buffer);

                XUC_EP_DETAIL_INT_ST(xuc, 0) = 0x100000;


                urb->transfer_buffer += size;
                urb->transfer_buffer_length -= size;
                urb->actual_length += size;

                if ((size < pipe->ep_mps) || (urb->transfer_buffer_length == 0)) {
                    s_usb_ep0_state = USB_EP0_STATE_OUT_STATUS;
                    xuc->EP0_CFG &= ~USB_EP0_CFG_SETUP_PKT;  //for hig speed
                    xuc->EP0_CFG |= USB_EP0_CFG_STATUS_PKT;
                     usb_fifo_write(xuc,0 ,0 ,NULL);
                     xuc->EP0_CFG &= ~USB_EP0_CFG_STATUS_PKT;
                } else {
                    xuc->EP0_CFG &= ~USB_EP0_CFG_STATUS_PKT;
                    XUC_EP_COM_CFG(xuc, 0) |= USB_EP0_COM_CFG_REQ_IN; /* reqIN */
                }
            }
            break;
        case USB_EP0_STATE_OUT_DATA:

            if (urb->transfer_buffer_length > 0) {
                size = urb->transfer_buffer_length;
                if (size > pipe->ep_mps) {
                    size = pipe->ep_mps;
                }
                usb_fifo_write(xuc,0 ,size ,urb->transfer_buffer);
                urb->transfer_buffer += size;
                urb->transfer_buffer_length -= size;
                urb->actual_length += size;
            } else {
                s_usb_ep0_state = USB_EP0_STATE_IN_STATUS;
                xuc->EP0_COM_CFG |= USB_EP0_COM_CFG_REQ_IN;          /* reqIN */
                xuc->EP0_CFG |= USB_EP0_CFG_STATUS_PKT;          /* status StatusPkt */

            }
            break;
        case USB_EP0_STATE_OUT_STATUS:

            urb->errorcode = 0;
            xuc_pipe_waitup(xuc, pipe);
            break;
        case USB_EP0_STATE_IN_STATUS:
             if ((ep0_status) & (USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY) || (xuc->EP0_CFG & USB_EP0_CFG_STATUS_PKT))
             {
                xuc->EP0_CFG &= ~USB_EP0_CFG_STATUS_PKT;
                XUC_EP_DETAIL_INT_ST(xuc, 0) = USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY;
                urb->errorcode = 0;
                xuc_pipe_waitup(xuc, pipe);
            }
            break;
    }
}

void USB_host_ReadConnectionInterrupt(XUC_TypeDef *xuc)
{
    uint32_t val_0x10;
    uint32_t is_host;

    val_0x10 = xuc->GLB_INT;
    if (val_0x10 == 0) {
        return;
    }

    is_host = (xuc->GLB_CFG & USB_GLB_CFG_HOST_MODE) ? 1U : 0U;

    /* Host mode: connect/disconnect drive the roothub, they must not be
     * shadowed by a reset/babble bit that is still pending in GLB_INT */
    if (is_host && (val_0x10 & (USB_GLB_INT_CONN | USB_GLB_INT_DISCONN))) {
        if (val_0x10 & USB_GLB_INT_DISCONN) {
            xuc->GLB_INT = USB_GLB_INT_DISCONN;

            g_xuc_hcd.port_csc = 1;
            g_xuc_hcd.port_pec = 1;
            g_xuc_hcd.port_pe = 0;
            xuc->GLB_INT = 0x1f8;
            usbh_roothub_thread_wakeup(1);
            usb_host_init(xuc);

            printf("Disconnect int \n");
        } else {
            xuc->GLB_INT = USB_GLB_INT_CONN;
            g_xuc_hcd.port_csc = 1;
            g_xuc_hcd.port_pec = 1;
            g_xuc_hcd.port_pe = 1;

            usbh_roothub_thread_wakeup(1);
        }
        return;
    }

    if (val_0x10 & USB_GLB_INT_SUSPEND) {
        xuc->GLB_INT = USB_GLB_INT_SUSPEND;
    } else if (val_0x10 & USB_GLB_INT_RESUME) {
        xuc->GLB_INT = USB_GLB_INT_RESUME;
    } else if (val_0x10 & USB_GLB_INT_RESET) {
        xuc->GLB_INT = USB_GLB_INT_RESET;
        printf("Reset int \n");
        // memset(&g_xuc_udc, 0, sizeof(struct xuc_udc));
        // g_xuc_udc.fifo_size_offset = 0x128;
        // usbd_event_reset_handler();
        /* A reset event only re-arms the device EP0 state machine */
        if (!is_host) {
            s_usb_ep0_state = USB_EP0_STATE_SETUP;
        }
    } else if (val_0x10 & USB_GLB_INT_BABBLE) {
        xuc->GLB_INT = USB_GLB_INT_BABBLE;
    } else if (val_0x10 & USB_GLB_INT_SOF) {
        xuc->GLB_INT = USB_GLB_INT_SOF;
        xuc->GLB_INT_EN &= ~USB_GLB_INT_EN_SOF; // SOF int disable
    } else if (val_0x10 & USB_GLB_INT_CONN) {
         xuc->GLB_INT = USB_GLB_INT_CONN;
        g_xuc_hcd.port_csc = 1;
        g_xuc_hcd.port_pec = 1;
        g_xuc_hcd.port_pe = 1;

        usbh_roothub_thread_wakeup(1);
    } else if (val_0x10 & USB_GLB_INT_DISCONN) {
        xuc->GLB_INT = USB_GLB_INT_DISCONN;

        g_xuc_hcd.port_csc = 1;
        g_xuc_hcd.port_pec = 1;
        g_xuc_hcd.port_pe = 0;
        xuc->GLB_INT = 0x1f8;
        usbh_roothub_thread_wakeup(1);

        // xuc0_clk_en(ENABLE);
        // xuc0_set_rst(DISABLE);
        // xuc0_set_rst(ENABLE);
        usb_host_init(xuc);

        printf("Disconnect int \n");
    }else if (val_0x10 & USB_GLB_INT_VBUS_ERR){
        xuc->GLB_INT = USB_GLB_INT_VBUS_ERR;
    }else if (val_0x10 & USB_GLB_INT_SRP_DET){
        xuc->GLB_INT = USB_GLB_INT_SRP_DET;
    }else if (val_0x10 & USB_GLB_INT_ERR_DET){
        xuc->GLB_INT = USB_GLB_INT_ERR_DET;
    }
}
/* Endpoint Interrupt Status */
uint32_t usb_read_dev_all_out_ep_interrupt(XUC_TypeDef *xuc)
{
    uint32_t val_0x8;
    val_0x8 = xuc->EP_INT;
    xuc->EP_INT = val_0x8 ;
    return val_0x8;
}

uint32_t usb_read_ep_detailed_int_status(XUC_TypeDef *xuc, uint32_t epnum)
{
    uint32_t val_0x128;
    val_0x128 = XUC_EP_DETAIL_INT_ST(xuc, epnum); // EP Detailed Interrupt Status
    return val_0x128;
}
void USB_IRQHandler(void)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    uint8_t old_ep_idx;
    uint8_t ep_idx;
    uint8_t status;
    struct xuc_pipe *pipe;
    struct usbh_urb *urb;
    uint32_t length, i;
    uint32_t ep_intr;
    uint32_t epnum;
    uint16_t tx_intr,rx_intr;
    uint32_t epint;
    uint16_t write_count, read_count;

    USB_host_ReadConnectionInterrupt(xuc);
    ep_intr = usb_read_dev_all_out_ep_interrupt(xuc);

    epnum = 0;
    tx_intr= ep_intr & 0xFFFF;
    rx_intr= (ep_intr>>16 & 0xFFFF);
    while (tx_intr != 0) {
        if ((tx_intr & 0x1U) != 0U) {
            if (epnum == 0U)
            {
                handle_ep0(xuc);
            }
            else
            {
                epint= usb_read_ep_detailed_int_status(xuc,epnum) ;
                pipe = &g_xuc_hcd.pipe_pool[epnum][0];
                urb = pipe->urb;

                if (urb == NULL) {
                    /* Late interrupt without pending urb, only clear the status */
                    XUC_EP_DETAIL_INT_ST(xuc, epnum) = epint;
                    if (usb_read_ep_detailed_int_status(xuc,epnum)==0) {
                        xuc->EP_INT = (USB_EP_INT_EP0 << epnum);
                    }
                    goto usbh_tx_ep_next;
                }

                if (epint & USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY;
                }

                if (epint & USB_EP1_DETAIL_INT_ST_NO_RSP_ERR)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_NO_RSP_ERR;
                    urb->errorcode = -EIO;
                }
                else if (epint & USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT;
                    urb->errorcode = -EBUSY;
                }
                else if (epint & USB_EP1_DETAIL_INT_ST_RCV_STALL)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_RCV_STALL;
                    urb->errorcode = -EPERM;
                }else
                {
                    uint32_t size = urb->transfer_buffer_length;

                    if (size > pipe->ep_mps) {
                        size = pipe->ep_mps;
                    }
                    urb->transfer_buffer += size;
                    urb->transfer_buffer_length -= size;
                    urb->actual_length += size;

                    if (urb->transfer_buffer_length == 0)
                    {
                        urb->errorcode = 0;
                    }
                    else
                    {
                        usb_fifo_write(xuc, epnum,size ,urb->transfer_buffer );
                    }
                }

                if (((urb->errorcode) != (-EBUSY))||((urb->transfer_buffer_length) == 0))
                {
                    xuc_pipe_waitup(xuc, pipe);
                }

                if (usb_read_ep_detailed_int_status(xuc,epnum)==0)
                {
                    xuc->EP_INT = (USB_EP_INT_EP0 << epnum);
                }

            }
usbh_tx_ep_next: ;
        }
        epnum++;
        tx_intr = tx_intr >> 1;
    }

    epnum = 0;
    while (rx_intr != 0) {
        if ((rx_intr & 0x1U) != 0U) {
                epint= usb_read_ep_detailed_int_status(xuc,epnum) ;
                pipe = &g_xuc_hcd.pipe_pool[epnum][1];
                urb = pipe->urb;

                if (urb == NULL) {
                    /* Late interrupt without pending urb, only clear the status */
                    XUC_EP_DETAIL_INT_ST(xuc, epnum) = epint;
                    if (usb_read_ep_detailed_int_status(xuc,epnum)==0) {
                        xuc->EP_INT = (USB_EP_INT_RSVD_16_16 << epnum);
                    }
                    goto usbh_rx_ep_next;
                }

                if (epint & USB_EP1_DETAIL_INT_ST_NO_RSP_ERR)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_NO_RSP_ERR;
                    urb->errorcode = -EIO;
                }
                else if (epint & USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_NAK_TIMEOUT;
                    urb->errorcode = -EBUSY;
                }
                else if (epint & USB_EP1_DETAIL_INT_ST_RCV_STALL)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_RCV_STALL;
                    urb->errorcode = -EPERM;
                }else if (epint & USB_EP1_DETAIL_INT_ST_INT_RCV_NAK)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_INT_RCV_NAK;
                    XUC_EP_COM_CFG(xuc, epnum) |= USB_EP1_COM_CFG_REQ_IN;          /* reqIN */
                    // urb->errorcode = -EPERM;
                }else if (epint & USB_EP1_DETAIL_INT_ST_ISO_TIMEOUT)
                {
                    XUC_EP_DETAIL_INT_ST(xuc, epnum)=USB_EP1_DETAIL_INT_ST_ISO_TIMEOUT;
                    urb->errorcode = -EPERM;
                }
                else
                {
                    uint32_t size = XUC_EP_RX_BYTES(xuc, epnum)&0x7FFF;
                    if (size > pipe->ep_mps)
                        size = pipe->ep_mps;

                    size = MIN(size, (urb->transfer_buffer_length));
                    usb_fifo_read(xuc,epnum, size, urb->transfer_buffer);
                    if ((XUC_EP_DETAIL_INT_ST(xuc, epnum) & USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY) == USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY )
                        XUC_EP_DETAIL_INT_ST(xuc, epnum) = USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY;

                    urb->transfer_buffer += size;
                    urb->transfer_buffer_length -= size;
                    urb->actual_length += size;

                    if ((size < pipe->ep_mps) || ((urb->transfer_buffer_length) < (pipe->ep_mps)))
                        urb->errorcode = 0;
                    else
                        XUC_EP_COM_CFG(xuc, epnum) |= USB_EP1_COM_CFG_REQ_IN;          /* reqIN */
                }

                if (((urb->errorcode) != (-EBUSY))||((urb->transfer_buffer_length) < (pipe->ep_mps)))
                {
                    xuc_pipe_waitup(xuc, pipe);
                }

                if (usb_read_ep_detailed_int_status(xuc,epnum)==0)
                {
                     xuc->EP_INT = (USB_EP_INT_RSVD_16_16 << epnum);
                }
            }
usbh_rx_ep_next: ;

        epnum++;
        rx_intr = rx_intr >> 1;
    }
}

int usb_hc_init(void)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;
    return usb_hc_init_xuc(xuc);
}

int usbh_roothub_control(struct usb_setup_packet *setup, uint8_t *buf)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_roothub_control_xuc(xuc, setup, buf);
}

int usbh_ep_pipe_reconfigure(usbh_pipe_t pipe, uint8_t dev_addr, uint8_t ep_mps, uint8_t mult)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_ep_pipe_reconfigure_xuc(xuc, pipe, dev_addr, ep_mps, mult);
}

int usbh_pipe_alloc(usbh_pipe_t *pipe, const struct usbh_endpoint_cfg *ep_cfg)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_pipe_alloc_xuc(xuc, pipe, ep_cfg);
}

int usbh_pipe_free(usbh_pipe_t pipe)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_pipe_free_xuc(xuc, pipe);
}

int usbh_submit_urb(struct usbh_urb *urb)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_submit_urb_xuc(xuc, urb);
}

int usbh_kill_urb(struct usbh_urb *urb)
{
    XUC_TypeDef *xuc = g_xuc_hcd.xuc;;
    return usbh_kill_urb_xuc(xuc, urb);
}

/*
 * USB_TOP0 interrupt entry: the USB_TOP example registers the USB controller
 * interrupt on USB_TOP0_IRQn. The XUC0_IRQHandler flow is reused here, so the
 * behaviour is identical to registering XUC0_IRQn.
 */

void XUC0_IRQHandler(void){
    USB_IRQHandler();
}

void USB_TOP0_IRQHandler(void){
    USB_IRQHandler();
}
