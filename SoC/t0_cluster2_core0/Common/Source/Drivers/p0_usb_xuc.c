/**
 * @file    p0_usb_xuc.c
 * @brief   This file provides the XUC USB controller low level access functions
 */
#include "t0_xuc.h"
#include "t0_usb_top.h"
#define USB_DMA_EN


/**
 * @brief       Set USB device address (SetDeviceAddress)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param address Device address, range 0x00 ~ 0x7F
 * @note        Writes the FUNC_ADDR field of GLB_CFG: clears the old address
 *              first, then writes the new address.
 */
void usb_set_dev_address(XUC_TypeDef *xuc, uint8_t address)
{
    xuc->GLB_CFG &= ~USB_GLB_CFG_FUNC_ADDR_MASK;
    xuc->GLB_CFG |= USB_GLB_CFG_FUNC_ADDR(address);
}

/**
 * @brief       Configure DMA channel work mode, direction and associated endpoint
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param dma_mod DMA mode; DMA_MOD is set when non-zero
 * @param dma_ch  DMA channel number
 * @param ep     Associated endpoint number, written to the EPN_SEL field
 * @param dir    Transfer direction: 0 = memory write (FIFO->memory, OUT receive),
 *               1 = memory read (memory->FIFO, IN transmit)
 * @note        DMA interrupt is disabled during configuration; 0x109 is the DMA
 *              controller base configuration value.
 */
static void usb_dma_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uint8_t dir)
{
    XUC_DMA_INT_EN(xuc, dma_ch) = 1; // disable dma int
    XUC_DMA_CTRL(xuc, dma_ch) = 0x109
        | ((dma_mod) ? USB_IDMA_IDMA_CHNL0_CTRL_DMA_MOD : 0)
        | USB_IDMA_IDMA_CHNL0_CTRL_EPN_SEL(ep)
        | ((dir) ? USB_IDMA_IDMA_CHNL0_CTRL_DMA_DIR : 0);
}

/**
 * @brief       Configure and start a DMA write transfer (FIFO -> memory,
 *              i.e. receive data on the OUT direction)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param dma_mod DMA mode
 * @param dma_ch  DMA channel number
 * @param ep     Associated endpoint number
 * @param start_addr Destination memory address
 * @param dma_count Number of bytes to transfer
 * @note        Polls the DMA channel interrupt status bit (bit5) until the
 *              transfer completes.
 */
static void usb_dma_write_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uintptr_t start_addr, uint32_t dma_count)
{
    uint32_t dma_int_st;

    XUC_DMA_START_ADDR_L(xuc, dma_ch) = (uint32_t)start_addr;
    XUC_DMA_START_ADDR_H(xuc, dma_ch) = 0xf;
    XUC_DMA_COUNT(xuc, dma_ch) = dma_count;
    usb_dma_cfg(xuc, dma_mod, dma_ch, ep, 0);
    do
    {
        dma_int_st = XUC_DMA_INT_ST(xuc, dma_ch);
    }
    while ((dma_int_st & USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(32)) != USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(32));
}

/**
 * @brief       Configure and start a DMA read transfer (memory -> FIFO,
 *              i.e. transmit data on the IN direction)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param dma_mod DMA mode
 * @param dma_ch  DMA channel number
 * @param ep     Associated endpoint number
 * @param start_addr Source memory address
 * @param dma_count Number of bytes to transfer
 * @note        Polls the DMA channel interrupt status bit (bit5) until the
 *              transfer completes.
 */
static void usb_dma_read_cfg(XUC_TypeDef *xuc, uint8_t dma_mod, uint8_t dma_ch, uint8_t ep, uintptr_t start_addr, uint32_t dma_count)
{
    uint32_t dma_int_st;

    XUC_DMA_START_ADDR_L(xuc, dma_ch) = (uint32_t)start_addr;
    XUC_DMA_START_ADDR_H(xuc, dma_ch) = 0xf;
    XUC_DMA_COUNT(xuc, dma_ch) = dma_count;
    usb_dma_cfg(xuc, dma_mod, dma_ch, ep, 1);
    do
    {
        dma_int_st = XUC_DMA_INT_ST(xuc, dma_ch);
    }
    while ((dma_int_st & USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(32)) != USB_IDMA_DMA_CHNL0_INT_ST_INT_ST(32));
}

/**
 * @brief       Read data from the specified endpoint FIFO (EP OUT receive)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param nEP   Endpoint number
 * @param nBytes Number of bytes to read
 * @param pDst  Destination data buffer pointer
 * @note        Uses DMA mode by default (when USB_DMA_EN is defined); after
 *              reading, RxPktRdy is cleared by the CPU.
 */
void usb_fifo_read(XUC_TypeDef *xuc, int nEP, int nBytes, void * pDst)
{
    if (nBytes != 0) {
#ifndef USB_DMA_EN
        int nCount = nBytes;
        uint8_t *pby = (uint8_t *)pDst;
        int nAddr;

        nAddr = (uintptr_t)&xuc->EP0_FIFO_ENTRY + nEP * 0x40;
        pby = (uint8_t *)pDst;

        while (nCount) {
            *pby++ = REG8(nAddr);
            nCount--;
        }
#else

        usb_dma_write_cfg(xuc, 0, 0, nEP, (uintptr_t)pDst, nBytes);
#endif
    }
    /* CPU clr RxPktRdy */
    XUC_EP_COM_CFG(xuc, nEP) &= ~USB_EP0_COM_CFG_RX_PKT_RDY;
    return;
}

/**
 * @brief       Read data from the specified endpoint FIFO (DMA-specific
 *              interface, EP OUT receive)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param nEP   Endpoint number
 * @param nBytes Number of bytes to read
 * @param pDst  Destination data buffer pointer
 * @note        Uses DMA channel 1 to read; clears RxPktRdy after reading.
 */
void usb_fifo_read_dma(XUC_TypeDef *xuc, int nEP, int nBytes, void * pDst)
{
    if (nBytes != 0) {
#ifndef USB_DMA_EN
        int nCount = nBytes;
        uint8_t *pby = (uint8_t *)pDst;
        int nAddr;

        nAddr = (uintptr_t)&xuc->EP0_FIFO_ENTRY + nEP * 0x40;
        pby = (uint8_t *)pDst;

        while (nCount) {
            *pby++ = REG8(nAddr);
            nCount--;
        }
#else

        usb_dma_write_cfg(xuc, 1, 1, nEP, (uintptr_t)pDst, nBytes);
#endif
    }
    // /* CPU clr RxPktRdy */
    XUC_EP_COM_CFG(xuc, nEP) &= ~USB_EP0_COM_CFG_RX_PKT_RDY;
    return;
}

/**
 * @brief       Write data to the specified endpoint FIFO and trigger the
 *              transmission (EP IN transmit)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param nEP   Endpoint number
 * @param nBytes Number of bytes to send
 * @param pSrc  Source data buffer pointer (read only)
 * @note        Uses DMA mode by default (when USB_DMA_EN is defined); after
 *              the data is loaded, TxPktRdy is set and the code polls until
 *              the transmission completes (with timeout protection).
 */
void usb_fifo_write(XUC_TypeDef *xuc, int nEP, int nBytes, const void *pSrc)
{
    uint32_t count = 0xffff;
    if (nBytes != 0) {
#ifndef USB_DMA_EN
        int nCount = nBytes;
        const uint8_t *pby = (const uint8_t *)pSrc;
        int nAddr;

        nAddr = (uintptr_t)&xuc->EP0_FIFO_ENTRY + nEP * 0x40;
        pby = (const uint8_t *)pSrc;

        while (nCount) {
            REG8(nAddr) = *pby++;
            nCount--;
        }
#else
        usb_dma_read_cfg(xuc, 0, 0, nEP, (uintptr_t)pSrc, nBytes);
#endif
    }
    /* CPU set TxPktRdy set, CPU set this bit after loading packet into the FIFO */
    XUC_EP_COM_CFG(xuc, nEP) |= USB_EP0_COM_CFG_TX_PKT_RDY;
    /* wait for send complete */
    do {
        count --;
    }
    while (((XUC_EP_COM_CFG(xuc, nEP) & USB_EP0_COM_CFG_TX_PKT_RDY) == USB_EP0_COM_CFG_TX_PKT_RDY) && (count > 0));

    return;
}

/**
 * @brief       Reset the USB PHY
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Clears the RESET bit of PHY_CTRL first, delays 20 ms, then
 *              sets the bit again to complete one PHY reset sequence.
 */
void usb_send_reset(XUC_TypeDef *xuc)
{
    xuc->PHY_CTRL &= ~USB_PHY_CTRL_RESET; /* reset */
    delay_1ms(20);
    xuc->PHY_CTRL |= USB_PHY_CTRL_RESET;
}

/**
 * @brief       Get the current USB bus speed
 * @param xuc   Pointer to the USB XUC controller register structure
 * @return      Current speed value (GLB_CFG[3:0])
 */
uint32_t usb_get_speed(XUC_TypeDef *xuc)
{
    return xuc->GLB_CFG & BITS(0, 3);
}

/**
 * @brief       Get the number of valid data bytes in the receive FIFO of the
 *              specified endpoint
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param epnum Endpoint number
 * @return      Number of bytes pending in the receive FIFO
 */
uint16_t usb_ep_receive_fifo_byte_count(XUC_TypeDef *xuc, uint8_t epnum)
{
    return XUC_EP_RX_BYTES(xuc, epnum)&0x7FFF;
}

/**
 * @brief       Set the PHY type (internal PHY or external ULPI PHY)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param type  PHY type: USB_PHY_ULPI = PHY_TYPE cleared, select the inside
 *              USB 2.0 PHY; USB_PHY_INNER = PHY_TYPE set, select the outside
 *              USB 1.1 PHY
 * @note        Selected via the PHY_TYPE bit (BIT(7)) of PHY_CTRL.
 */
void usb_set_phy_type(XUC_TypeDef *xuc, uint32_t type)
{
    if (type == USB_PHY_ULPI) {
        xuc->PHY_CTRL &= ~USB_PHY_CTRL_PHY_TYPE; // select inside usb2.0 phy
    } else if (type == USB_PHY_INNER) {
        xuc->PHY_CTRL |= USB_PHY_CTRL_PHY_TYPE; // select outside usb1.1 phy
    }
}

/**
 * @brief       PHY initialization: soft connect, PHY type, session enable
 *              and XCLK reset release
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Configures the SOFT_CON, PHY_TYPE (BIT(7)) and SESSION bits in
 *              order, then performs a reset-release operation on XCLK_XRST_CFG.
 */
static void usb_phy_device_init(XUC_TypeDef *xuc)
{
    xuc->PHY_CTRL |= USB_PHY_CTRL_SOFT_CON;

    xuc->PHY_CTRL |= BIT(7); // select outside usb1.1 phy

    xuc->PHY_CTRL |= USB_PHY_CTRL_SESSION; /* start a session of transfer */
    xuc->XCLK_XRST_CFG &= ~USB_XCLK_XRST_CFG_CFG_PAD_XRSTN; // reset
    delay_1ms(1);
    xuc->XCLK_XRST_CFG |= USB_XCLK_XRST_CFG_CFG_PAD_XRSTN; // set
}

/**
 * @brief       Set the work mode of the USB controller: host mode or device mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param mode  Mode: USB_DEVICE_MODE = device mode, USB_HOST_MODE = host mode
 * @note        Device mode: clears the HOST_MODE bit of GLB_CFG and sets the
 *              SET_ID bit of OTG_CTRL; host mode does the opposite.
 */
void usb_set_current_mode(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode)
{
    if (mode == USB_DEVICE_MODE) {
        xuc->GLB_CFG &= ~USB_GLB_CFG_HOST_MODE; /* controller act as a dev */
        xuc->OTG_CTRL |= USB_OTG_CTRL_SET_ID;
    } else if (mode == USB_HOST_MODE) {
        xuc->GLB_CFG |= USB_GLB_CFG_HOST_MODE;  /* controller act as a host */
        xuc->OTG_CTRL &= ~USB_OTG_CTRL_SET_ID;
    }
}

/**
 * @brief       Set the device connect detection time
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Configures the WCON_TM_CFG field of PHY_TIM_CFG18, which
 *              determines the waiting time (x 2^16) for device connect detection.
 */
void usb_set_device_connect_time(XUC_TypeDef *xuc)
{
    xuc->PHY_TIM_CFG18 &= ~USB_PHY_TIM_CFG18_WCON_TM_CFG_MASK;
    xuc->PHY_TIM_CFG18 |= USB_PHY_TIM_CFG18_WCON_TM_CFG(1); // The time to check device connect x 2^16
}

/**
 * @brief       Calculate log2 of 2 (rounded down), used to convert the FIFO
 *              size into a log2 exponent
 * @param fifosize FIFO size (bytes)
 * @return      log2(fifosize), e.g. 1024 returns 10
 * @note        Internal utility function used by endpoint FIFO configuration.
 */
static uint32_t usb_log2(uint32_t fifosize)
{
    uint32_t res = 0;
    while (fifosize > 1) {
        fifosize = fifosize >> 1;
        res++;
    }
    return res;
}

/**
 * @brief       Activate and configure a USB endpoint (FIFO size, start address,
 *              direction, max packet size, etc.)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param epnum Endpoint number (0 is control endpoint EP0, others are data endpoints)
 * @param is_in Transfer direction: USB_EP_IN = IN (transmit), USB_EP_OUT = OUT (receive)
 * @param fifosize Endpoint FIFO size (bytes, minimum 8)
 * @param fifo_start_addr FIFO start address (aligned to 16 bytes)
 * @param ep_mode Endpoint transfer mode (USB_EP_MODE_ISOC/BULK/INT/CTRL)
 * @note        EP0 has a fixed max packet size of 0x40 and NAK_LIMIT is configured;
 *              for non-EP0 endpoints the ACT_RX bit is configured by direction,
 *              and the ISO-related bits are additionally enabled in isochronous mode.
 */
void usb_activate_ep(XUC_TypeDef *xuc, uint32_t epnum, uint32_t is_in, uint32_t fifosize, uint32_t fifo_start_addr, uint32_t ep_mode)
{
    uint32_t fifosize_log2;
    if (fifosize < 8)
        fifosize = 8;

    fifosize_log2 = usb_log2(fifosize);
    if (epnum == 0) {
        xuc->EP0_CFG &= ~USB_EP0_CFG_MAX_PAYLOAD_MASK;
        xuc->EP0_CFG |=  USB_EP0_CFG_MAX_PAYLOAD(0x40); // Maximum payload, full: 8, 16, 32, 64 high: 64
        xuc->EP0_FIFO_SIZE_ADDR = USB_EP0_FIFO_SIZE_ADDR_FIFO_START_ADDR(fifo_start_addr) | USB_EP0_FIFO_SIZE_ADDR_FIFO_SIZE(fifosize_log2);   // Do not casually modify this bit32
        XUC_EP_COM_CFG(xuc, epnum) |= USB_EP0_COM_CFG_NAK_LIMIT(0xff);
    } else {
        if (is_in == USB_EP_IN) {
            XUC_EP_CFG(xuc, epnum) &= ~USB_EP1_CFG_ACT_RX; // Tx
            XUC_EP_FIFO_SIZE_ADDR(xuc, epnum) = USB_EP1_FIFO_SIZE_ADDR_FIFO_START_ADDR(fifo_start_addr) | USB_EP1_FIFO_SIZE_ADDR_FIFO_SIZE(fifosize_log2);
            XUC_EP_EPX_TRAN(xuc, epnum) |= epnum<<20;
            if (ep_mode = USB_EP_MODE_ISOC)
                XUC_EP_CFG(xuc, epnum) |= USB_EP1_CFG_SEND_GET_ALLPKTS | USB_EP1_CFG_FORCE_DATA_TOG | USB_EP1_CFG_ISO_MODE;
        } else {
            XUC_EP_CFG(xuc, epnum) |= USB_EP1_CFG_ACT_RX; // Rx
            XUC_EP_CFG(xuc, epnum) |= USB_EP1_CFG_ACT_RX; // Rx
            XUC_EP_FIFO_SIZE_ADDR(xuc, epnum) = USB_EP1_FIFO_SIZE_ADDR_FIFO_START_ADDR(fifo_start_addr) | USB_EP1_FIFO_SIZE_ADDR_FIFO_SIZE(fifosize_log2);
            XUC_EP_EPX_TRAN(xuc, epnum) |= epnum<<20;
            if (ep_mode = USB_EP_MODE_ISOC)
                XUC_EP_CFG(xuc, epnum) |= USB_EP1_CFG_SEND_GET_ALLPKTS | USB_EP1_CFG_FORCE_DATA_TOG | USB_EP1_CFG_ISO_MODE;
        }
    }
}

/**
 * @brief       Set the USB transaction interval (same/different direction interval)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param val   Different-direction transfer interval (DIFF_DIR field)
 * @param val1  Same-direction transfer interval (SAME_DIR field)
 * @note        Writes to the TRANS_INTV register.
 */
void usb_set_transaction_interval(XUC_TypeDef *xuc, uint32_t val, uint32_t val1)
{
    xuc->TRANS_INTV |= USB_TRANS_INTV_SAME_DIR(val1) | USB_TRANS_INTV_DIFF_DIR(val); // Transaction Interval
}

/**
 * @brief       Set the EOF (end of frame) configuration value by speed mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param mode  Speed mode: USB_LS_SPEED / USB_FS_SPEED / USB_HS_SPEED
 * @param val   EOF configuration value
 * @note        Writes to the LS_EOF_CFG / FS_EOF_CFG / HS_EOF_CFG registers
 *              respectively.
 */
void usb_set_eof(XUC_TypeDef *xuc, uint32_t mode, uint32_t val)
{
    switch (mode)
    {
    case USB_LS_SPEED:
        xuc->LS_EOF_CFG = val;
        break;
    case USB_FS_SPEED:
        xuc->FS_EOF_CFG = val;
        break;
    case USB_HS_SPEED:
        xuc->HS_EOF_CFG = val;
        break;
    default:
        break;
    }
}

/**
 * @brief       PHY initialization (simplified version): configures soft connect,
 *              PHY type, session and FS PHY mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Similar to usb_phy_init but without the XCLK reset operation.
 */
void usb_phy_init(XUC_TypeDef *xuc)
{
    /* USB_OTG_ULPI_PHY */
    xuc->PHY_CTRL |= USB_PHY_CTRL_SOFT_CON; // select outside usb1.1 phy
    xuc->PHY_CTRL |= USB_PHY_CTRL_SESSION;
    xuc->XCLK_XRST_CFG = 0x0; // reset
    delay_1ms(1);
    xuc->XCLK_XRST_CFG = 0x1; // set
}

/**
 * @brief       Device soft connect, enables the D+ pull-up so that the host
 *              can recognize the device
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Sets the SOFT_CON bit of PHY_CTRL and the transfer resumes
 *              normally.
 */
void usb_dev_connect(XUC_TypeDef *xuc)
{
    xuc->PHY_CTRL |= USB_PHY_CTRL_SOFT_CON; // the transfer will normal going
}

/**
 * @brief       Configure the packet send interval in low speed (LS) mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Sets the FS_PHY_SPEED bit to low speed and configures
 *              CMD_SENT_INTV, TRANS_INTV (0x3FFFF) and LS_EOF_CFG.
 */
void usb_ls_pkt_interval_cfg(XUC_TypeDef *xuc)
{
    xuc->PHY_CTRL |= USB_PHY_CTRL_FS_PHY_SPEED; // set low_speed
    xuc->CMD_SENT_INTV = 0x20; // LS
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_DIFF_DIR_MASK;
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_SAME_DIR_MASK;
    xuc->TRANS_INTV |= USB_TRANS_INTV_DIFF_DIR(0x3FFFF) | USB_TRANS_INTV_SAME_DIR(0x3FFFF); //for LS
    xuc->LS_EOF_CFG = 0xb14; // LS
}

/**
 * @brief       Configure the packet send interval in full speed (FS) mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Configures CMD_SENT_INTV and TRANS_INTV (DIFF_DIR 0x1ff,
 *              SAME_DIR 0xff).
 */
void usb_fs_pkt_interval_cfg(XUC_TypeDef *xuc)
{
    xuc->CMD_SENT_INTV = 0x8; // FS
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_DIFF_DIR_MASK;
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_SAME_DIR_MASK;
    xuc->TRANS_INTV |= USB_TRANS_INTV_DIFF_DIR(0x1ff) | USB_TRANS_INTV_SAME_DIR(0xff); //for FS

}

/**
 * @brief       Configure the packet send interval in full speed (FS) mode
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Configures CMD_SENT_INTV and TRANS_INTV (DIFF_DIR 0x1ff,
 *              SAME_DIR 0xff).
 */
void usb_hs_pkt_interval_cfg(XUC_TypeDef *xuc)
{
    xuc->CMD_SENT_INTV = 0x5; // HS
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_DIFF_DIR_MASK;
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_SAME_DIR_MASK;
    xuc->TRANS_INTV |= USB_TRANS_INTV_DIFF_DIR(0x1ff) | USB_TRANS_INTV_SAME_DIR(0xff); //for FS
    xuc->MFRAME_CYCLES = (7489UL << 16 | 7499UL);
}

/**
 * @brief       Set the USB device work speed (full speed / high speed)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param speed Speed: USB_OTG_SPEED_FULL = full speed,
 *              USB_OTG_SPEED_HIGH = high speed
 * @note        Configures the HS_ENAB bit of PHY_CTRL and the frame period /
 *              deviation value of MFRAME_CYCLES.
 */
static void usb_set_speed(XUC_TypeDef *xuc, uint32_t speed)
{
    if (speed == USB_OTG_SPEED_FULL) {
        xuc->PHY_CTRL &= ~USB_PHY_CTRL_HS_ENAB;
        xuc->MFRAME_CYCLES |= USB_MFRAME_CYCLES_MFRAME_DEVIATION(59785) | USB_MFRAME_CYCLES_MFRAME_CYCLES(59999); // FS
    } else if (speed == USB_OTG_SPEED_HIGH) {
        xuc->PHY_CTRL |= USB_PHY_CTRL_HS_ENAB;
        xuc->MFRAME_CYCLES |= USB_MFRAME_CYCLES_MFRAME_DEVIATION(7489) | USB_MFRAME_CYCLES_MFRAME_CYCLES(7499); // HS
    }
}

/**
 * @brief       Read and clear USB connection-related global interrupts
 *              (weak function, can be overridden by the user)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Checks the suspend/resume/reset/babble/SOF/connect/disconnect/
 *              VBUS error/SRP detect/error detect interrupt flags of GLB_INT,
 *              prints the corresponding message and clears the interrupt bits
 *              by writing 1.
 */
__WEAK void usb_read_connection_interrupt(XUC_TypeDef *xuc)
{
    uint32_t g_usb_val_0x10 = xuc->GLB_INT;

    if (g_usb_val_0x10 & USB_GLB_INT_SUSPEND) {
        printf("suspend \n");
        xuc->GLB_INT = USB_GLB_INT_SUSPEND;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_RESUME) {
        xuc->GLB_INT = USB_GLB_INT_RESUME;
        printf("resume \n");
    }
    if (g_usb_val_0x10 & USB_GLB_INT_RESET) {
        printf("Reset int \n");
        xuc->GLB_INT = USB_GLB_INT_RESET;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_BABBLE) {
        xuc->GLB_INT = USB_GLB_INT_BABBLE;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_SOF) {
        xuc->GLB_INT = USB_GLB_INT_SOF;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_CONN) {
        printf("Connect int \n");
        xuc->GLB_INT = USB_GLB_INT_CONN;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_DISCONN) {
        printf("Disconnect int \n");
        xuc->GLB_INT = USB_GLB_INT_DISCONN;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_VBUS_ERR) {
        printf("Disconnect int \n");
        xuc->GLB_INT = USB_GLB_INT_VBUS_ERR;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_SRP_DET) {
        printf("Disconnect int \n");
        xuc->GLB_INT = USB_GLB_INT_SRP_DET;
    }
    if (g_usb_val_0x10 & USB_GLB_INT_ERR_DET) {
        printf("Disconnect int \n");
        xuc->GLB_INT = USB_GLB_INT_ERR_DET;
    }
}

/**
 * @brief       Read and clear the interrupt status of all OUT endpoints
 * @param xuc   Pointer to the USB XUC controller register structure
 * @return      Raw value of the EP_INT register (interrupt flags of each OUT endpoint)
 * @note        The interrupt flags are cleared by writing 1 after reading.
 */
uint32_t usb_read_dev_all_out_ep_interrupt11(XUC_TypeDef *xuc)
{
    uint32_t val_0x8;
    val_0x8 = xuc->EP_INT;
    xuc->EP_INT = val_0x8;
    return val_0x8;
}

/**
 * @brief       USB controller core initialization (PHY-related configuration)
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Selects the internal PHY (PHY_TYPE set), enables session, FS
 *              PHY mode and soft connect.
 */
void usb_core_init(XUC_TypeDef *xuc)
{
    xuc->PHY_CTRL |= USB_PHY_CTRL_SESSION;
    xuc->PHY_CTRL |= USB_PHY_CTRL_SOFT_CON;
}

/**
 * @brief       USB device mode (DCD) initialization
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Performs in order: PHY initialization, configure DIS_NYET of
 *              endpoint 2, disable SOF interrupt, enable TEST_MODE, set device
 *              mode, high speed and device connect detection time.
 */
void usb_dcd_init(XUC_TypeDef *xuc)
{
    printf("usb_dcd_init \r\n");

    usb_set_current_mode(xuc, USB_DEVICE_MODE);
    usb_set_speed(xuc, USB_OTG_SPEED_FULL);
    usb_phy_device_init(xuc);
    XUC_EP_CFG(xuc, 2) |= USB_EP1_CFG_DIS_NYET;
    xuc->GLB_INT_EN &= ~USB_GLB_INT_EN_SOF; // SOF int enable
    xuc->TEST_MODE |= USB_TEST_MODE_TEST_EN; // accelerate simulation of utmi control fsm, just for debug
    usb_set_device_connect_time(xuc);
}

/**
 * @brief       USB host mode initialization
 * @param xuc   Pointer to the USB XUC controller register structure
 * @note        Clears connect/endpoint interrupts, configures host mode, sets
 *              the transaction interval and frame period, activates control
 *              endpoint 0, initializes the PHY, and performs a reset-release
 *              on XCLK.
 */
void usb_host_init(XUC_TypeDef *xuc)
{
    uint32_t global_intr;
    uint32_t ep_intr;

    printf("usb_host_init \r\n");
    /* clear int */
    usb_read_connection_interrupt(xuc);

    xuc->OTG_CTRL &= ~(USB_OTG_CTRL_OTG_EN | USB_OTG_CTRL_SET_ID); // set host
    xuc->PHY_DEBUG &= ~USB_PHY_DEBUG_ULPI_OE_DLY;

    xuc->MFRAME_CYCLES = USB_MFRAME_CYCLES_MFRAME_DEVIATION(59785) | USB_MFRAME_CYCLES_MFRAME_CYCLES(59999); // FS
    xuc->OTG_CTRL &= ~(USB_OTG_CTRL_OTG_EN | USB_OTG_CTRL_SET_ID); // set host
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_DIFF_DIR_MASK;
    xuc->TRANS_INTV &= ~USB_TRANS_INTV_SAME_DIR_MASK;
    xuc->TRANS_INTV |= USB_TRANS_INTV_DIFF_DIR(0x1ff) | USB_TRANS_INTV_SAME_DIR(0x1ff); //for HS and FS

    xuc->FS_EOF_CFG = 0xFFF;  // FS EOF, to avoid babble interrupt

    usb_activate_ep(xuc, 0, USB_EP_IN_OUT, 0x40, 0, 2);

    usb_core_init(xuc);

    xuc->XCLK_XRST_CFG &= ~USB_XCLK_XRST_CFG_CFG_PAD_XRSTN; /* reset */
    delay_1ms(10);
    xuc->XCLK_XRST_CFG |= USB_XCLK_XRST_CFG_CFG_PAD_XRSTN; /* set */

    delay_1ms(1);
}

/**
 * @brief       PHY reset: drive XRSTN of XCLK_XRST_CFG(0xC0) low, then release
 * @param xuc      Pointer to the USB XUC controller register structure
 * @param delay_ms Reset hold time in ms, no waiting when it is 0
 */
static void usb_phy_pad_reset(XUC_TypeDef *xuc, uint32_t delay_ms)
{
    xuc->XCLK_XRST_CFG &= ~USB_XCLK_XRST_CFG_CFG_PAD_XRSTN;

    if (delay_ms) {
        delay_1ms(delay_ms);
    }

    xuc->XCLK_XRST_CFG |= USB_XCLK_XRST_CFG_CFG_PAD_XRSTN;
}

/**
 * @brief       Read-modify-write of PHY_CTRL(0xA0): clear clr, then set set
 * @param xuc Pointer to the USB XUC controller register structure
 * @param clr Bits to be cleared
 * @param set Bits to be set
 * @note        The bits maintained by the controller itself (RESET/RESUME at
 *              run time, SESSION in device mode) must be written back
 *              unchanged, so a read-modify-write is mandatory here.
 */
static void usb_phy_ctrl_rmw(XUC_TypeDef *xuc, uint32_t clr, uint32_t set)
{
    uint32_t v = xuc->PHY_CTRL;

    v &= ~clr;
    v |= set;
    xuc->PHY_CTRL = v;
}

/**
 * @brief       Program OTG_CTRL(0xA4) according to the role
 * @param xuc  Pointer to the USB XUC controller register structure
 * @param mode Work mode: a fixed host/device mode disables OTG and selects the
 *             role with SET_ID, DRD mode enables OTG
 */
static void usb_otg_set_role(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode)
{
    uint32_t v = xuc->OTG_CTRL;

    v &= ~(USB_OTG_CTRL_OTG_EN | USB_OTG_CTRL_SET_ID | USB_OTG_CTRL_HOST_REQ);

    if (mode == USB_DEVICE_MODE) {
        v |= USB_OTG_CTRL_SET_ID;
    } else if (mode == USB_DRD_MODE) {
        v |= USB_OTG_CTRL_OTG_EN;
    }

    xuc->OTG_CTRL = v;
}

/**
 * @brief       Inside USB 1.1 PHY initialization (p0_internal_phy_init + set_mode)
 * @param xuc  Pointer to the USB XUC controller register structure
 * @param mode Work mode: HOST / DEVICE / DRD
 * @note        The inside PHY only runs at full speed, HS_ENAB stays 0; the OTG
 *              capability is switched by OTG_CTRL.
 */
static void usb_inner_phy_init(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode)
{
    /* MODE programming: inside USB1.1 PHY, full speed, FS_PHY_MODE (TX_SE0) */
    xuc->TRANS_INTV = 0x3ff | (0x3ff << 16);
    xuc->CMD_SENT_INTV = 0x10;
    xuc->MFRAME_CYCLES = USB_PHY_TUNE_FS;
    xuc->FS_EOF_CFG = 0x5c58;
    xuc->LS_EOF_CFG = 0x5f58;

    usb_phy_ctrl_rmw(xuc,
                     USB_PHY_CTRL_SESSION | USB_PHY_CTRL_RESET |
                     USB_PHY_CTRL_HS_ENAB | USB_PHY_CTRL_SUSP_ENAB |
                     USB_PHY_CTRL_SUSPEND | USB_PHY_CTRL_RESUME |
                     USB_PHY_CTRL_FS_PHY_SPEED,
                     USB_PHY_CTRL_SOFT_CON | USB_PHY_CTRL_PHY_TYPE |
                     USB_PHY_CTRL_FS_PHY_MODE);

    /* The inside USB1.1 PHY does not support OTG */
    xuc->OTG_CTRL &= ~USB_OTG_CTRL_OTG_EN;

    usb_otg_set_role(xuc, mode);

    if (mode == USB_HOST_MODE) {
        usb_phy_ctrl_rmw(xuc,
                         USB_PHY_CTRL_HS_ENAB,
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_SOFT_CON |
                         USB_PHY_CTRL_FS_SUSPEND_REVERSE | USB_PHY_CTRL_CP_XCTRL |
                         USB_PHY_CTRL_PHY_TYPE | USB_PHY_CTRL_FS_PHY_MODE);
    } else if (mode == USB_DEVICE_MODE) {
        usb_phy_ctrl_rmw(xuc, USB_PHY_CTRL_HS_ENAB, 0);
        xuc->TEST_PACKET_INTVAL = USB_TEST_PKT_INTV_VAL;
        xuc->PHY_TIM_CFG17 = USB_PHY_MISC_VAL;
        xuc->MFRAME_CYCLES = USB_PHY_TUNE_INNER_HS;
        usb_phy_ctrl_rmw(xuc,
                         USB_PHY_CTRL_SOFT_CON,
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_PHY_TYPE |
                         USB_PHY_CTRL_FS_PHY_MODE);
    }

    usb_phy_pad_reset(xuc, USB_PHY_XRSTN_DELAY_MS);
}

/**
 * @brief       Outside ULPI (USB 2.0) PHY initialization (p0_ulpi_phy_init + set_mode)
 * @param xuc  Pointer to the USB XUC controller register structure
 * @param mode Work mode: HOST / DEVICE / DRD
 * @note        The outside PHY is high speed capable, HS_ENAB always stays set.
 */
static void usb_ulpi_phy_init(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode)
{
    /* MODE programming: outside USB2.0 PHY, high speed enabled */
    usb_phy_ctrl_rmw(xuc,
                     USB_PHY_CTRL_SESSION | USB_PHY_CTRL_RESET |
                     USB_PHY_CTRL_SUSP_ENAB | USB_PHY_CTRL_SUSPEND |
                     USB_PHY_CTRL_RESUME | USB_PHY_CTRL_PHY_TYPE |
                     USB_PHY_CTRL_FS_PHY_MODE,
                     USB_PHY_CTRL_SOFT_CON | USB_PHY_CTRL_HS_ENAB |
                     USB_PHY_CTRL_FS_SUSPEND_REVERSE | USB_PHY_CTRL_CP_XCTRL);

    /* A fixed host/device mode keeps OTG disabled */
    xuc->OTG_CTRL &= ~USB_OTG_CTRL_OTG_EN;

    xuc->MFRAME_CYCLES = USB_PHY_TUNE_ULPI_HS;

    usb_phy_pad_reset(xuc, USB_PHY_XRSTN_DELAY_MS);

    usb_otg_set_role(xuc, mode);

    if (mode == USB_HOST_MODE) {
        xuc->PHY_TIM_CFG17 = USB_PHY_MISC_VAL;
        xuc->MFRAME_CYCLES = USB_PHY_TUNE_FS;
        usb_phy_ctrl_rmw(xuc,
                         USB_PHY_CTRL_PHY_TYPE,
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_HS_ENAB |
                         USB_PHY_CTRL_SOFT_CON);
    } else if (mode == USB_DEVICE_MODE) {
        usb_phy_ctrl_rmw(xuc, USB_PHY_CTRL_HS_ENAB, 0);
        xuc->TEST_PACKET_INTVAL = USB_TEST_PKT_INTV_VAL;
        xuc->PHY_TIM_CFG17 = USB_PHY_MISC_VAL;
        xuc->MFRAME_CYCLES = USB_PHY_TUNE_ULPI_HS;
        usb_phy_ctrl_rmw(xuc,
                         USB_PHY_CTRL_SOFT_CON | USB_PHY_CTRL_PHY_TYPE,
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_HS_ENAB);
    }

    usb_phy_pad_reset(xuc, USB_PHY_XRSTN_DELAY_MS);
}

/**
 * @brief       Standalone USB TOP PHY initialization (p0_usb_top_phy_init + set_mode)
 * @param xuc  Pointer to the USB XUC controller register structure
 * @param mode Work mode: HOST / DEVICE / DRD
 * @note        The PHY analog parameters (CFG2/CFG4) of USB_TOP0_CFG_PHY are
 *              programmed first, then the controller side is programmed as in
 *              the internal mode (PHY_TYPE=1, FS_PHY_MODE=1), except that the
 *              speed is enabled as high speed.
 */
static void usb_top_phy_init(XUC_TypeDef *xuc, USB_OTG_ModeTypeDef mode)
{
    uint32_t v;
    /* CFG4.REFCLKSEL = 0 */
    v = USB_TOP_PHY_REGS->USB_CFG4;
    v &= ~USB_TOP_USB_CFG4_REFCLKSEL_MASK;
    USB_TOP_PHY_REGS->USB_CFG4 = v;

    // /* CFG2.SQRX_TUNE(4:7) = 0 */
    // v = USB_TOP_PHY_REGS->USB_CFG2;
    // v &= ~BITS(4, 7);
    // USB_TOP_PHY_REGS->USB_CFG2 = v;

    // /* CFG2.TXFSLSTUNE0 |= 0x4 */
    // v = USB_TOP_PHY_REGS->USB_CFG2;
    // v |= 0x4UL << 8;
    // USB_TOP_PHY_REGS->USB_CFG2 = v;
    /* USB_TOP control (0xAC) low 4 bits = 0xc (host) */

    // /* USB_TOP control (0xAC) low 4 bits = 0xe */
    // xuc->PHY_CFG = (xuc->PHY_CFG & ~0xfUL) | 0xeUL;

    xuc->PHY_TIM_CFG17 = USB_PHY_MISC_VAL;
    xuc->CMD_SENT_INTV = 0x2;
    xuc->TRANS_INTV = 0x3ff | (0x3ff << 16);

    usb_otg_set_role(xuc, mode);

    if (mode == USB_HOST_MODE) {
        xuc->PHY_TIM_CFG17 = USB_PHY_MISC_VAL;
        xuc->PHY_CFG = (xuc->PHY_CFG & ~0xfUL) | 0xcUL;
        xuc->MFRAME_CYCLES = USB_PHY_TUNE_FS;
        usb_phy_ctrl_rmw(xuc,
                         0,
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_HS_ENAB |
                         USB_PHY_CTRL_PHY_TYPE | USB_PHY_CTRL_SOFT_CON);
    } else if (mode == USB_DEVICE_MODE) {
        xuc->TEST_PACKET_INTVAL = USB_TEST_PKT_INTV_VAL;
        xuc->MFRAME_CYCLES = USB_PHY_TUNE_INNER_HS;
        usb_phy_ctrl_rmw(xuc,
                         BIT(7),
                         USB_PHY_CTRL_SESSION | USB_PHY_CTRL_HS_ENAB |
                          USB_PHY_CTRL_SOFT_CON);
    }

    usb_phy_pad_reset(xuc, USB_PHY_XRSTN_DELAY_MS);
}

/**
 * @brief       Total USB initialization: work mode, PHY type and controller
 * @param xuc   Pointer to the USB XUC controller register structure
 * @param cfg   Pointer to the USB configuration structure (usb_cfg_t), which
 *              carries the work mode (host/device) and the PHY type
 * @note        Register programming follows Linux drivers/usb/xuc/p0_phy.c
 *              (init + set_mode) and p0.c p0_xuc_init(): PHY init first, then
 *              the controller-side packet interval / endpoint interrupt mask,
 *              device connect detection time and control endpoint 0. The bus
 *              speed is decided by the PHY type and role, cfg->speed is not
 *              used to override the PHY tuning. If cfg is NULL, the function
 *              does nothing and returns.
 */
void usb_init(XUC_TypeDef *xuc, usb_cfg_t *cfg)
{
    if ((xuc == NULL) || (cfg == NULL)) {
        return;
    }

    /* Set host / device work mode */
    usb_set_current_mode(xuc, cfg->mode);

    /* PHY initialization: internal USB1.1 / external ULPI / USB TOP PHY */
    switch (cfg->phy_type) {
    case USB_PHY_ULPI:
        usb_ulpi_phy_init(xuc, cfg->mode);
        break;
    case USB_PHY_TOP:
        usb_top_phy_init(xuc, cfg->mode);
        break;
    case USB_PHY_INNER:
    default:
        usb_inner_phy_init(xuc, cfg->mode);
        break;
    }

    /* Controller side: packet interval and endpoint interrupt mask */
    xuc->CMD_SENT_INTV = 0x2;
    xuc->TRANS_INTV = 0x3ff | (0x3ff << 16);

    /* Device connect detection time */
    usb_set_device_connect_time(xuc);

    /* Activate control endpoint 0 (max packet size 0x40) */
    usb_activate_ep(xuc, 0, USB_EP_IN_OUT, 0x40, 0, USB_EP_MODE_CTRL);

    /*
     * Soft connect (pull-up D+). The Linux p0_phy.c set_mode(DEVICE) leaves
     * SOFT_CON=0 (soft disconnect) and relies on the controller start path to
     * raise it later; the bare-metal port has no separate start step, so do it
     * here (equivalent to the old usb_phy_init() tail). Without it the device
     * stays disconnected and no USB interrupt will ever be generated.
     */
    xuc->PHY_CTRL |= USB_PHY_CTRL_SOFT_CON;
}
