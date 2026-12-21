/**
 * @file    usb_device.c
 * @brief   CHERRYUSB device port implementation for the Nuclei XUC USB controller
 */
#include "usb_device.h"
USB_NOCACHE_RAM_SECTION xuc_udc_t g_xuc_udc;


volatile bool g_usb_zlp_flag = 0;
static volatile uint8_t s_usb_ep0_state = USB_EP0_STATE_SETUP;

/* Driver state */

int usb_dc_init(void)
{
    usb_activate_ep(g_xuc_udc.dev_xuc, 0, USB_EP_IN_OUT, 0x40, 0, 3);

    /* Clear pending interrupts, then enable the bus/endpoint interrupts */
    g_xuc_udc.dev_xuc->GLB_INT = 0x00000000;
    g_xuc_udc.dev_xuc->EP_INT = 0xFFFFFFFF;
    g_xuc_udc.dev_xuc->GLB_INT_EN = USB_GLB_INT_EN_SUSPEND | USB_GLB_INT_EN_RESUME |
                                   USB_GLB_INT_EN_RESET | USB_GLB_INT_EN_CONN |
                                   USB_GLB_INT_EN_DISCONN;
    g_xuc_udc.dev_xuc->EP_INT_EN = (0x1U << (ES_USB_PERH_EP_MAX_INDEX + 1)) - 1U;
    g_xuc_udc.dev_xuc->EP_INT_EN |= ((0x1U << (ES_USB_PERH_EP_MAX_INDEX + 1)) - 1U) << 16;

    //
    return 0;
}

int usb_dc_deinit(void)
{
    return 0;
}

void usb_udc_init(XUC_TypeDef *xuc)
{
    memset(&g_xuc_udc, 0 ,sizeof(g_xuc_udc));
    g_xuc_udc.dev_xuc = xuc;
}

int usbd_set_address(const uint8_t addr)
{
    if (addr == 0) {
        usb_set_dev_address(g_xuc_udc.dev_xuc,addr);
    }
    g_xuc_udc.dev_addr = addr;
    return 0;
}

uint8_t usbd_get_port_speed(const uint8_t port)
{
    (void)port;

    if (g_xuc_udc.dev_xuc->PHY_STATUS & USB_PHY_STATUS_HS_MODE) {
        return USB_SPEED_HIGH;
    }

    return USB_SPEED_FULL;
}

int usb_ep_data_avail(uint8_t ep_addr)
{
    uint16_t length;
    uint8_t ep_idx = USB_EP_GET_IDX(ep_addr);

    if (ep_idx == 0)
    {
        length = 64;
    }
    else
    {
        length=g_xuc_udc.in_ep[ep_idx].ep_mps;
    }
    return length;
}

int usbd_write_packet(uint8_t ep_addr, uint8_t *buffer, uint16_t mVarSetupLength)
{
    int old_ep_idx, cnt;
    uint8_t ep_idx = USB_EP_GET_IDX(ep_addr);
    uint8_t len;

    if (!buffer && mVarSetupLength){
        return -2;
    }

    if (!mVarSetupLength)
    {
        usb_fifo_write(g_xuc_udc.dev_xuc,ep_idx, mVarSetupLength,buffer);
        return 0;
    }

    cnt = usb_ep_data_avail(ep_idx);
    if (cnt)
    {
        cnt = MIN(cnt, mVarSetupLength);
        usb_fifo_write(g_xuc_udc.dev_xuc, ep_idx, cnt, buffer);
    }
    return cnt;
}

int usbd_ep_start_write(const uint8_t nEP, const uint8_t *data, uint32_t data_len)
{
    uint8_t ep_idx = USB_EP_GET_IDX(nEP);
    uint8_t old_ep_idx;

    if (!data && data_len)
        return -1;

    if (!g_xuc_udc.in_ep[ep_idx].ep_enable)
        return -2;

    g_xuc_udc.in_ep[ep_idx].xfer_buf = (uint8_t *)data;
    g_xuc_udc.in_ep[ep_idx].xfer_len = data_len;
    g_xuc_udc.in_ep[ep_idx].actual_xfer_len = 0;

    if (data_len == 0)
    {
        if (ep_idx == 0x00)
        {
            if (((g_xuc_udc.setup.bmRequestType & USB_REQUEST_DIR_MASK)== USB_REQUEST_DIR_OUT))
            {
                s_usb_ep0_state = USB_EP0_STATE_SETUP;
                return 0;
            }
            if (g_xuc_udc.setup.wLength == 0)
            {
                s_usb_ep0_state = USB_EP0_STATE_IN_STATUS;
            }else
            {
                s_usb_ep0_state = USB_EP0_STATE_IN_ZLP;
            }
            usb_fifo_write(g_xuc_udc.dev_xuc,ep_idx, data_len,data);
        }
        else
        {
            usb_fifo_write(g_xuc_udc.dev_xuc,ep_idx, data_len,data);
        }
        return 0;
    }
    data_len = MIN(data_len, g_xuc_udc.in_ep[ep_idx].ep_mps);

    usbd_write_packet(ep_idx, (uint8_t *)data, data_len);
    if (ep_idx == 0x00)
    {
        s_usb_ep0_state = USB_EP0_STATE_IN_DATA;
    }

    return data_len;
}

int usbd_ep_start_read(const uint8_t ep, uint8_t *data, uint32_t data_len)
{
    uint8_t ep_idx = USB_EP_GET_IDX(ep);
    uint8_t old_ep_idx;

    if (!data && data_len) {
        return -1;
    }
    if (!g_xuc_udc.out_ep[ep_idx].ep_enable) {
        return -2;
    }

    g_xuc_udc.out_ep[ep_idx].xfer_buf = data;
    g_xuc_udc.out_ep[ep_idx].xfer_len = data_len;
    g_xuc_udc.out_ep[ep_idx].actual_xfer_len = 0;

    if (data_len == 0) {
        if (ep_idx == 0) {
            s_usb_ep0_state = USB_EP0_STATE_SETUP;
        }
        return 0;
    }
    if (ep_idx == 0) {
        s_usb_ep0_state = USB_EP0_STATE_OUT_DATA;
    } else {
    }
    return 0;
}

int usbd_read_packet(uint8_t ep_addr, uint8_t *buffer, uint16_t len)
{
    uint16_t old_ep_idx, cnt;
    uint8_t ep_idx = USB_EP_GET_IDX(ep_addr);

    if (cnt)
    {
        cnt = MIN(cnt,len);
    }

    usb_fifo_read(g_xuc_udc.dev_xuc, ep_idx, len, buffer);
#ifdef DEBUG
    if (len==31){
        for (uint8_t k=0; k<len; k=k+1){
            printf("%0x ",buffer[k]);
        }
       printf("\n");
    }
#endif
    return cnt;
}


int usbd_ep_open(const struct usbd_endpoint_cfg *ep_cfg)
{
    uint8_t epnum = USB_EP_GET_IDX(ep_cfg->ep_addr);
    if (epnum == 0) {
        g_xuc_udc.out_ep[0].ep_mps = USB_CTRL_EP_MPS;
        g_xuc_udc.out_ep[0].ep_type = 0x00;
        g_xuc_udc.out_ep[0].ep_enable = true;
        g_xuc_udc.in_ep[0].ep_mps = USB_CTRL_EP_MPS;
        g_xuc_udc.in_ep[0].ep_type = 0x00;
        g_xuc_udc.in_ep[0].ep_enable = true;
        return 0;
    }

    if (USB_EP_DIR_IS_OUT(ep_cfg->ep_addr))
    {
        g_xuc_udc.out_ep[epnum].ep_mps = ep_cfg->ep_mps;
        g_xuc_udc.out_ep[epnum].ep_type = ep_cfg->ep_type;
        g_xuc_udc.out_ep[epnum].ep_enable = true;

    }
    else
    {
        g_xuc_udc.in_ep[epnum].ep_mps = ep_cfg->ep_mps;
        g_xuc_udc.in_ep[epnum].ep_type = ep_cfg->ep_type;
        g_xuc_udc.in_ep[epnum].ep_enable = true;

    }

    if (epnum == 0) {

    } else {
        if (USB_EP_DIR_IS_IN(ep_cfg->ep_addr)) //IN ENDPoint
        {
            usb_activate_ep(g_xuc_udc.dev_xuc, epnum, USB_EP_IN, ep_cfg->ep_mps,g_xuc_udc.fifo_size_offset,ep_cfg->ep_type);
        } else {
            usb_activate_ep(g_xuc_udc.dev_xuc, epnum, USB_EP_OUT, ep_cfg->ep_mps,g_xuc_udc.fifo_size_offset+0x64,ep_cfg->ep_type);
        }
    }
    g_xuc_udc.fifo_size_offset += ep_cfg->ep_mps / 8; /* 8 bits unit */
    return 0;
}

int usbd_ep_close(const uint8_t ep)
{
    return 0;
}

int usbd_reset_endpoint(const uint8_t ep)
{
    return 0;
}

int usbd_ep_clear_stall(const uint8_t ep)
{
    uint8_t ep_idx = USB_EP_GET_IDX(ep);

    XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, ep_idx) &= ~(USB_EP0_COM_CFG_TX_PKT_RDY |
                                                   USB_EP0_COM_CFG_RX_PKT_RDY |
                                                   USB_EP0_COM_CFG_SEND_STALL);
    XUC_EP_FIFO_SIZE_ADDR(g_xuc_udc.dev_xuc, ep_idx) |= USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO;
    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, ep_idx) = USB_EP1_DETAIL_INT_ST_SENT_STALL;

    if (ep_idx != 0) {
        /* Reset the data toggle to resync with the host */
        XUC_EP_CFG(g_xuc_udc.dev_xuc, ep_idx) |= USB_EP1_CFG_CLR_DATA_TOG;
    }

    g_xuc_udc.in_ep[ep_idx].xfer_len = 0;
    g_xuc_udc.in_ep[ep_idx].ep_stalled = 0;
    g_xuc_udc.out_ep[ep_idx].xfer_len = 0;
    g_xuc_udc.out_ep[ep_idx].ep_stalled = 0;

    if (ep_idx == 0) {
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
    }

    return 0;
}

int usbd_ep_set_stall(const uint8_t ep)
{
    uint8_t ep_idx = USB_EP_GET_IDX(ep);
    /*
     * While TxPktRdy is still set, the controller first sends out the data
     * left in the FIFO and only returns STALL on the next token, so the host
     * would not see the STALL at all. Discard the in-flight data and flush
     * the FIFO first.
     */
    XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, ep_idx) &= ~(USB_EP0_COM_CFG_TX_PKT_RDY |
                                                   USB_EP0_COM_CFG_RX_PKT_RDY);
    XUC_EP_FIFO_SIZE_ADDR(g_xuc_udc.dev_xuc, ep_idx) |= USB_EP0_FIFO_SIZE_ADDR_FLUSH_FIFO;

    XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, ep_idx) |= USB_EP0_COM_CFG_SEND_STALL;
    if (ep_idx == 0) {
        XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, 0) |= USB_EP0_COM_CFG_CLR_ERR_CNT_RCV_NAK;
    }

    g_xuc_udc.in_ep[ep_idx].xfer_len = 0;
    g_xuc_udc.in_ep[ep_idx].ep_stalled = 1;
    g_xuc_udc.out_ep[ep_idx].xfer_len = 0;
    g_xuc_udc.out_ep[ep_idx].ep_stalled = 1;

    if (ep_idx == 0) {
        /* Control transfer rejected, go back to SETUP and wait for the next one */
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
    }

    return 0;
}

int usbd_ep_is_stalled(const uint8_t ep, uint8_t *stalled)
{
    uint8_t ep_idx = USB_EP_GET_IDX(ep);

    *stalled = USB_EP_DIR_IS_IN(ep) ? g_xuc_udc.in_ep[ep_idx].ep_stalled
                                    : g_xuc_udc.out_ep[ep_idx].ep_stalled;
    return 0;
}

static void handle_ep0(void)
{
    uint32_t length, i;
    uint32_t ep_intr;
    uint32_t epnum;
    uint32_t epint;
    uint16_t read_count;

    uint32_t ep0_status = XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0);
    if (g_xuc_udc.dev_addr > 0) {
        length = g_xuc_udc.dev_xuc->GLB_CFG ;
        length &= ~USB_GLB_CFG_FUNC_ADDR_MASK;
        g_xuc_udc.dev_xuc->GLB_CFG = (length | USB_GLB_CFG_FUNC_ADDR(g_xuc_udc.dev_addr));
        g_xuc_udc.dev_addr = 0;
    }

    if (ep0_status==0)
    {
         g_xuc_udc.dev_xuc->EP_INT = USB_EP_INT_EP0;
    }

    /* STALL sent: drop this control transfer and go back to SETUP */
    if (ep0_status & USB_EP0_DETAIL_INT_ST_SENT_STALL)
    {
        XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_SENT_STALL;
        g_xuc_udc.in_ep[0].xfer_len = 0;
        g_xuc_udc.out_ep[0].xfer_len = 0;
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
    }

    switch (s_usb_ep0_state) {
        case USB_EP0_STATE_SETUP:
            if ((ep0_status &  USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY) ) {

                length = XUC_EP_RX_BYTES(g_xuc_udc.dev_xuc, 0)& 0x7FFF; // Rx FIFO size
                if (length != 0) {
                    if (length == 0x8) {
                        usbd_read_packet(0, (uint8_t *)&g_xuc_udc.setup, 8);

                        /* New SETUP received, clear the possibly leftover SEND_STALL */
                        XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, 0) &= ~USB_EP0_COM_CFG_SEND_STALL;
                        g_xuc_udc.in_ep[0].ep_stalled = 0;
                        g_xuc_udc.out_ep[0].ep_stalled = 0;

                        usbd_event_ep0_setup_complete_handler((uint8_t *)&g_xuc_udc.setup);
                    }
                }else{
                }
                XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY;
            }
                if (ep0_status & USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_CLR_TX_PKTRDY;
                }
                if (ep0_status & USB_EP0_DETAIL_INT_ST_CTRL_STATUS_END)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_CTRL_STATUS_END;
                }
            break;

        case USB_EP0_STATE_IN_DATA:
                if (g_xuc_udc.in_ep[0].xfer_len > g_xuc_udc.in_ep[0].ep_mps) {
                    g_xuc_udc.in_ep[0].actual_xfer_len += g_xuc_udc.in_ep[0].ep_mps;
                    g_xuc_udc.in_ep[0].xfer_len -= g_xuc_udc.in_ep[0].ep_mps;
                } else {
                    g_xuc_udc.in_ep[0].actual_xfer_len += g_xuc_udc.in_ep[0].xfer_len;
                    g_xuc_udc.in_ep[0].xfer_len = 0;
                }
                usbd_event_ep_in_complete_handler(0x80, g_xuc_udc.in_ep[0].actual_xfer_len);
                XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_DATA_NOT_RDY;
            break;
        case USB_EP0_STATE_OUT_DATA:
                if (ep0_status &  USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY){

                    read_count = XUC_EP_RX_BYTES(g_xuc_udc.dev_xuc, 0)& 0x7FFF; // Rx FIFO size
                    usbd_read_packet(0, g_xuc_udc.out_ep[0].xfer_buf, read_count);
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, 0) = USB_EP0_DETAIL_INT_ST_SET_RX_PKTRDY;
                    #ifdef DEBUG
                    for (i = debug; i < read_count; i++) {
                        printf("%x ", ((uint8_t *)(g_xuc_udc.out_ep[0].xfer_buf))[i]);
                    }
                    printf("\n");
                    #endif
                    g_xuc_udc.out_ep[0].xfer_buf += read_count;
                    g_xuc_udc.out_ep[0].actual_xfer_len += read_count;

                    if (read_count < g_xuc_udc.out_ep[0].ep_mps) {
                        usbd_event_ep_out_complete_handler(0x00, g_xuc_udc.out_ep[0].actual_xfer_len);
                        s_usb_ep0_state = USB_EP0_STATE_IN_STATUS;
                    }
                }
            break;
        case USB_EP0_STATE_IN_STATUS:
        case USB_EP0_STATE_IN_ZLP:
            usbd_event_ep_in_complete_handler(0x80, 0);
            s_usb_ep0_state = USB_EP0_STATE_SETUP;
            break;
    }
}

/* Connection Interrupt Status */
void usb_read_connection_interrupt(XUC_TypeDef * base)
{
    uint32_t val_0x10;
    XUC_TypeDef *xuc = (XUC_TypeDef *)base;
    val_0x10 = xuc->GLB_INT;

    if (val_0x10 & USB_GLB_INT_SUSPEND) {
        xuc->GLB_INT = USB_GLB_INT_SUSPEND;
    } else if (val_0x10 & USB_GLB_INT_RESUME) {
        xuc->GLB_INT = USB_GLB_INT_RESUME;
    } else if (val_0x10 & USB_GLB_INT_RESET) {
        xuc->GLB_INT = USB_GLB_INT_RESET;
        // memset(&g_xuc_udc, 0, sizeof(struct xuc_udc));
        // usb_udc_init(g_xuc_udc.dev_xuc);
        g_xuc_udc.fifo_size_offset = 0x128;
        usbd_event_reset_handler();
        s_usb_ep0_state = USB_EP0_STATE_SETUP;
    } else if (val_0x10 & USB_GLB_INT_SOF) {
        xuc->GLB_INT = USB_GLB_INT_SOF;
    } else if (val_0x10 & USB_GLB_INT_CONN) {
         xuc->GLB_INT = USB_GLB_INT_CONN;
    } else if (val_0x10 & USB_GLB_INT_DISCONN) {
        xuc->GLB_INT = USB_GLB_INT_DISCONN;
    }
}

/* Endpoint Interrupt Status */
uint32_t usb_read_dev_all_out_ep_interrupt(XUC_TypeDef * base)
{
    uint32_t val_0x8;
    XUC_TypeDef *xuc = (XUC_TypeDef *)base;
    val_0x8 = xuc->EP_INT;
    xuc->EP_INT = val_0x8;
    return val_0x8;
}

uint32_t usb_read_ep_detailed_int_status(XUC_TypeDef * base, uint32_t epnum)
{
    uint32_t val_0x128;
    XUC_TypeDef *xuc = (XUC_TypeDef *)base;
    val_0x128 = XUC_EP_DETAIL_INT_ST(xuc, epnum); // EP Detailed Interrupt Status
    return val_0x128;
}

typedef	union _REQUEST_PACK {
    unsigned char buffer[8];
    struct {
        unsigned char bmReuestType;
        unsigned char bRequest;
        uint16_t wValue;
        uint16_t wIndx;
        uint16_t wLength;
    } r;
} mREQUEST_PACKET, *mpREQUEST_PACKET;
mREQUEST_PACKET g_usb_request;
void USB_IRQHandler(void)
{
    uint32_t length, i;
    uint32_t ep_intr;
    uint32_t epnum;
    uint16_t tx_intr,rx_intr;
    uint32_t epint;
    uint32_t reg_dat;
    uint16_t write_count, read_count;
    usb_read_connection_interrupt(g_xuc_udc.dev_xuc);
    ep_intr = usb_read_dev_all_out_ep_interrupt(g_xuc_udc.dev_xuc);
    epnum = 0;
    tx_intr= ep_intr & 0xFFFF;
    rx_intr= (ep_intr>>16 & 0xFFFF);
    while (tx_intr != 0) {
        if ((tx_intr & 0x1U) != 0U) {
            if (epnum == 0 )
            {
                handle_ep0();
            }else{
                epint = usb_read_ep_detailed_int_status(g_xuc_udc.dev_xuc,epnum) ;

                if (epint&USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, epnum) = USB_EP1_DETAIL_INT_ST_CLR_TX_PKTRDY;
                }

                if (epint&USB_EP1_DETAIL_INT_ST_DATA_NOT_RDY)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, epnum) = USB_EP1_DETAIL_INT_ST_DATA_NOT_RDY;
                }

                if (epint&USB_EP1_DETAIL_INT_ST_TXFIFO_OVRFLOW)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, epnum) = USB_EP1_DETAIL_INT_ST_TXFIFO_OVRFLOW;
                }

                if (epint&USB_EP1_DETAIL_INT_ST_ISO_INSUFF_TX)
                {
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, epnum) = USB_EP1_DETAIL_INT_ST_ISO_INSUFF_TX;
                }

                if (g_xuc_udc.in_ep[epnum].xfer_len)
                {
                    if (g_xuc_udc.in_ep[epnum].xfer_len > g_xuc_udc.in_ep[epnum].ep_mps)
                    {
                        g_xuc_udc.in_ep[epnum].xfer_buf += g_xuc_udc.in_ep[epnum].ep_mps;
                        g_xuc_udc.in_ep[epnum].actual_xfer_len += g_xuc_udc.in_ep[epnum].ep_mps;
                        g_xuc_udc.in_ep[epnum].xfer_len -= g_xuc_udc.in_ep[epnum].ep_mps;
                    }
                    else
                    {
                        g_xuc_udc.in_ep[epnum].xfer_buf += g_xuc_udc.in_ep[epnum].xfer_len;
                        g_xuc_udc.in_ep[epnum].actual_xfer_len += g_xuc_udc.in_ep[epnum].xfer_len;
                        g_xuc_udc.in_ep[epnum].xfer_len = 0;
                    }
                }

                if (g_xuc_udc.in_ep[epnum].xfer_len == 0)
                {

                    usbd_event_ep_in_complete_handler(USB_EP_GET_ADDR(epnum, USB_EP_DIR_IN), g_xuc_udc.in_ep[epnum].actual_xfer_len);
                }
                else
                {
                    write_count = MIN(g_xuc_udc.in_ep[epnum].xfer_len, g_xuc_udc.in_ep[epnum].ep_mps);
                    usbd_write_packet(epnum, g_xuc_udc.in_ep[epnum].xfer_buf, write_count);
                }
            }
        }
        epnum++;
        tx_intr = tx_intr >> 1;
    }

    epnum = 0;
    while (rx_intr != 0) {
        if ((rx_intr & 0x1U) != 0U) {
            epint= usb_read_ep_detailed_int_status(g_xuc_udc.dev_xuc,epnum) ;
            if (epint & USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY ) {

                read_count = XUC_EP_RX_BYTES(g_xuc_udc.dev_xuc, epnum)&0x7FFF; // Rx FIFO size
                if (read_count <= g_xuc_udc.out_ep[epnum].xfer_len)
                {
                    usbd_read_packet(epnum, g_xuc_udc.out_ep[epnum].xfer_buf, read_count);
                    XUC_EP_DETAIL_INT_ST(g_xuc_udc.dev_xuc, epnum) = USB_EP1_DETAIL_INT_ST_SET_RX_PKTRDY;
                    reg_dat = XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, epnum);
                    reg_dat = reg_dat & (~USB_EP1_COM_CFG_RX_PKT_RDY);
                    XUC_EP_COM_CFG(g_xuc_udc.dev_xuc, epnum) = reg_dat;

                    g_xuc_udc.out_ep[epnum].xfer_buf += read_count;
                    g_xuc_udc.out_ep[epnum].actual_xfer_len += read_count;
                    g_xuc_udc.out_ep[epnum].xfer_len -= read_count;

                }
                else
                    USB_LOG_ERR("[ep %d]read_count(%d) > xfer_len(%d)\r\n",epnum,read_count,g_xuc_udc.out_ep[epnum].xfer_len);

                if ((read_count < g_xuc_udc.out_ep[epnum].ep_mps) || (g_xuc_udc.out_ep[epnum].xfer_len < g_xuc_udc.out_ep[epnum].ep_mps))
                {
                    usbd_event_ep_out_complete_handler(epnum, g_xuc_udc.out_ep[epnum].actual_xfer_len);
                }
            }
        }

        epnum++;
        rx_intr = rx_intr >> 1;
    }

}

/*
 * USB_TOP0 interrupt entry: the USB_TOP example registers the USB controller
 * interrupt on USB_TOP0_IRQn. The XUC0_IRQHandler flow is reused here, so the
 * behaviour is identical to registering XUC0_IRQn.
 */
void USB_TOP0_IRQHandler(void)
{
    USB_IRQHandler();
}

/* Also supports registrations that use the USB_TOP_IRQHandler name */
void XUC0_IRQHandler(void)
{
    USB_IRQHandler();
}
