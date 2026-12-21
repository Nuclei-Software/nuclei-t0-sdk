/* Includes ------------------------------------------------------------------ */
#include "main.h"
#include "usbd_core.h"
#include "usbd_cdc.h"
#include "usbd_hid.h"
#include "nuclei_sdk_hal.h"
#include "usb_device.h"
/* Private Macros ------------------------------------------------------------ */
#define USB_DEV_EP_READ_BUFFER_SIZE (0x400)
#define USB_DEV_EP_WIRTE_BUFFER_NUM (4)
#define USB_SEND_0_PACKEGE_AS_END   1
#define WCID_VENDOR_CODE              0x01

#ifndef USBD_CDC_USE_UART
    #define USB_DEV_EP_TX_FLAG_IDLE    (0U)
    #define USB_DEV_EP_TX_FLAG_BUSY    (1U)
    #define USB_DEV_EP_TX_FLAG_END     (2U)

#endif/*USBD_CDC_USE_UART*/

/* Private Variables --------------------------------------------------------- */

static struct usbd_interface s_cdc_ctl_intf[1];
static struct usbd_interface s_cdc_data_intf[1];
static volatile uint8_t s_configed_flag = 0U;
static volatile uint32_t s_read_num_cdc[USB_DEV_EP_WIRTE_BUFFER_NUM];
volatile uint8_t g_cdc_ep_tx_flag = USB_DEV_EP_TX_FLAG_IDLE;
static volatile struct cdc_line_coding s_cdc_line_code = {0};
static USB_NOCACHE_RAM_SECTION USB_MEM_ALIGNX uint8_t s_read_buffer_cdc[USB_DEV_EP_READ_BUFFER_SIZE];

#ifndef USBD_CDC_USE_UART
    static volatile uint8_t s_cdc_ep_buf_fill_index = 0U;
    static volatile uint8_t s_cdc_ep_buf_tx_index = 0U;
    static volatile uint8_t s_cdc_ep_buf_fill_num = 0U;
    static USB_NOCACHE_RAM_SECTION USB_MEM_ALIGNX uint8_t s_write_buffer_cdc[USB_DEV_EP_WIRTE_BUFFER_NUM][USB_DEV_EP_READ_BUFFER_SIZE];
#endif/*USBD_CDC_USE_UART*/

/* Public Variables ---------------------------------------------------------- */
/* Private Constants --------------------------------------------------------- */
/* Private function prototypes ----------------------------------------------- */
/* Private Function ---------------------------------------------------------- */

/*******************************************************START OF ChryUSB_Configurator Generation*************/
#ifndef WBVAL
    #define WBVAL(x) (unsigned char)((x) & 0xFF), (unsigned char)(((x) >> 8) & 0xFF)
#endif/*WBVAL*/

/*!< USBD CONFIG */
#define USBD_VERSION 0x0200
#define USBD_PRODUCT_VERSION 0x0001
#define USBD_VID 0x1234
#define USBD_PID 0x5678
#define USBD_MAX_POWER 0xfa
#define USBD_LANGID_STRING 1033
#define USBD_CONFIG_DESCRIPTOR_SIZE 75

/*!< USBD ENDPOINT CONFIG */

#define USBD_IF0_AL0_EP0_ADDR 0x83
#define USBD_IF0_AL0_EP0_SIZE 0x08
#define USBD_IF0_AL0_EP0_INTERVAL 0x0a

#define USBD_IF1_AL0_EP0_ADDR 0x01
#define USBD_IF1_AL0_EP0_SIZE 0x400
#define USBD_IF1_AL0_EP0_INTERVAL 0x00

#define USBD_IF1_AL0_EP1_ADDR 0x82
#define USBD_IF1_AL0_EP1_SIZE 0x400
#define USBD_IF1_AL0_EP1_INTERVAL 0x00

/*!< USBD Descriptor */
const unsigned char usbd_descriptor[] =
{
    /********************************************** Device Descriptor */
    0x12,                                       /*!< bLength */
    0x01,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0xef,                                       /*!< bDeviceClass */
    0x02,                                       /*!< bDeviceSubClass */
    0x01,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize */
    WBVAL(USBD_VID),                            /*!< idVendor */
    WBVAL(USBD_PID),                            /*!< idProduct */
    WBVAL(USBD_PRODUCT_VERSION),                /*!< bcdDevice */
    0x01,                                       /*!< iManufacturer */
    0x02,                                       /*!< iProduct */
    0x03,                                       /*!< iSerial */
    0x01,                                       /*!< bNumConfigurations */
    /********************************************** Config Descriptor */
    0x09,                                       /*!< bLength */
    0x02,                                       /*!< bDescriptorType */
    WBVAL(USBD_CONFIG_DESCRIPTOR_SIZE),         /*!< wTotalLength */
    0x02,                                       /*!< bNumInterfaces */
    0x01,                                       /*!< bConfigurationValue */
    0x00,                                       /*!< iConfiguration */
    0x80,                                       /*!< bmAttributes */
    USBD_MAX_POWER,                             /*!< bMaxPower */
    /********************************************** Interface Associate Descriptor */
    0x08,                                       /*!< bLength */
    0x0b,                                       /*!< bDescriptorType */
    0x00,                                       /*!< bFirstInterface */
    0x02,                                       /*!< bInterfaceCount */
    0x02,                                       /*!< bFunctionClass */
    0x02,                                       /*!< bFunctionSubClass */
    0x01,                                       /*!< bFunctionProtocol */
    0x00,                                       /*!< iFunction */
    /********************************************** Interface 0 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x00,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x01,                                       /*!< bNumEndpoints */
    0x02,                                       /*!< bInterfaceClass */
    0x02,                                       /*!< bInterfaceSubClass */
    0x01,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of CDC ACM Control */
    0x05,                                       /*!< bLength */
    0x24,                                       /*!< bDescriptorType */
    0x00,                                       /*!< bDescriptorSubtype */
    WBVAL(0x0110),                              /*!< bcdCDC */
    0x05,                                       /*!< bLength */
    0x24,                                       /*!< bDescriptorType */
    0x01,                                       /*!< bDescriptorSubtype */
    0x00,                                       /*!< bmCapabilities */
    0x01,                                       /*!< bDataInterface */
    0x04,                                       /*!< bLength */
    0x24,                                       /*!< bDescriptorType */
    0x02,                                       /*!< bDescriptorSubtype */
    0x02,                                       /*!< bmCapabilities */
    0x05,                                       /*!< bLength */
    0x24,                                       /*!< bDescriptorType */
    0x06,                                       /*!< bDescriptorSubtype */
    0x00,                                       /*!< bMasterInterface */
    0x01,                                       /*!< bSlaveInterface0 */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF0_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x03,                                       /*!< bmAttributes */
    WBVAL(USBD_IF0_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF0_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Interface 1 Alternate 0 Descriptor */
    0x09,                                       /*!< bLength */
    0x04,                                       /*!< bDescriptorType */
    0x01,                                       /*!< bInterfaceNumber */
    0x00,                                       /*!< bAlternateSetting */
    0x02,                                       /*!< bNumEndpoints */
    0x0a,                                       /*!< bInterfaceClass */
    0x00,                                       /*!< bInterfaceSubClass */
    0x00,                                       /*!< bInterfaceProtocol */
    0x00,                                       /*!< iInterface */
    /********************************************** Class Specific Descriptor of CDC ACM Data */
    /********************************************** Endpoint 0 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP0_ADDR,                      /*!< bEndpointAddress */
    0x02,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP0_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP0_INTERVAL,                  /*!< bInterval */
    /********************************************** Endpoint 1 Descriptor */
    0x07,                                       /*!< bLength */
    0x05,                                       /*!< bDescriptorType */
    USBD_IF1_AL0_EP1_ADDR,                      /*!< bEndpointAddress */
    0x02,                                       /*!< bmAttributes */
    WBVAL(USBD_IF1_AL0_EP1_SIZE),               /*!< wMaxPacketSize */
    USBD_IF1_AL0_EP1_INTERVAL,                  /*!< bInterval */
    /********************************************** Language ID String Descriptor */
    0x04,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    WBVAL(USBD_LANGID_STRING),                  /*!< wLangID0 */
    /********************************************** String 1 Descriptor */
    0x12,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    'N', 0x00,                                 /*!< 'N' wcChar0 */
    'U', 0x00,                                 /*!< 'U' wcChar1 */
    'C', 0x00,                                 /*!< 'C' wcChar2 */
    'L', 0x00,                                 /*!< 'L' wcChar3 */
    'E', 0x00,                                 /*!< 'E' wcChar4 */
    'I', 0x00,                                 /*!< 'I' wcChar5 */
    ' ', 0x00,                                 /*!< ' ' wcChar6 */
    ' ', 0x00,                                 /*!< ' ' wcChar7 */
    /********************************************** String 2 Descriptor */
    /*  CherryUSB CDC demo */
    0x38,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    'N', 0x00,                                 /*!< 'N' wcChar0 */
    'U', 0x00,                                 /*!< 'U' wcChar1 */
    'C', 0x00,                                 /*!< 'C' wcChar2 */
    'L', 0x00,                                 /*!< 'L' wcChar3 */
    'E', 0x00,                                 /*!< 'E' wcChar4 */
    'I', 0x00,                                 /*!< 'I' wcChar5 */
    ' ', 0x00,                                 /*!< ' ' wcChar6 */
    ' ', 0x00,                                 /*!< ' ' wcChar7 */
    0x20, 0x00,                                 /*!< ' ' wcChar8 */
    0x43, 0x00,                                 /*!< 'C' wcChar9 */
    0x68, 0x00,                                 /*!< 'h' wcChar10 */
    0x65, 0x00,                                 /*!< 'e' wcChar11 */
    0x72, 0x00,                                 /*!< 'r' wcChar12 */
    0x72, 0x00,                                 /*!< 'r' wcChar13 */
    0x79, 0x00,                                 /*!< 'y' wcChar14 */
    0x55, 0x00,                                 /*!< 'U' wcChar15 */
    0x53, 0x00,                                 /*!< 'S' wcChar16 */
    0x42, 0x00,                                 /*!< 'B' wcChar17 */
    0x20, 0x00,                                 /*!< ' ' wcChar18 */
    0x43, 0x00,                                 /*!< 'C' wcChar19 */
    0x44, 0x00,                                 /*!< 'D' wcChar20 */
    0x43, 0x00,                                 /*!< 'C' wcChar21 */
    0x20, 0x00,                                 /*!< ' ' wcChar22 */
    0x64, 0x00,                                 /*!< 'd' wcChar23 */
    0x65, 0x00,                                 /*!< 'e' wcChar24 */
    0x6d, 0x00,                                 /*!< 'm' wcChar25 */
    0x6f, 0x00,                                 /*!< 'o' wcChar26 */
    /********************************************** String 3 Descriptor */
    /* 202210201641 */
    0x1a,                                       /*!< bLength */
    0x03,                                       /*!< bDescriptorType */
    0x32, 0x00,                                 /*!< '2' wcChar0 */
    0x30, 0x00,                                 /*!< '0' wcChar1 */
    0x32, 0x00,                                 /*!< '2' wcChar2 */
    0x32, 0x00,                                 /*!< '2' wcChar3 */
    0x31, 0x00,                                 /*!< '1' wcChar4 */
    0x30, 0x00,                                 /*!< '0' wcChar5 */
    0x32, 0x00,                                 /*!< '2' wcChar6 */
    0x30, 0x00,                                 /*!< '0' wcChar7 */
    0x31, 0x00,                                 /*!< '1' wcChar8 */
    0x36, 0x00,                                 /*!< '6' wcChar9 */
    0x34, 0x00,                                 /*!< '4' wcChar10 */
    0x31, 0x00,                                 /*!< '1' wcChar11 */
    /********************************************** Device Qualifier Descriptor */
    0x0a,                                       /*!< bLength */
    0x06,                                       /*!< bDescriptorType */
    WBVAL(USBD_VERSION),                        /*!< bcdUSB */
    0x00,                                       /*!< bDeviceClass */
    0x00,                                       /*!< bDeviceSubClass */
    0x00,                                       /*!< bDeviceProtocol */
    0x40,                                       /*!< bMaxPacketSize0 */
    0x01,                                       /*!< bNumConfigurations */
    0x00,                                       /*!< bReserved */
    0x00
};
/*******************************************************END OF ChryUSB_Configurator Generation*************/

/* Private function prototypes ----------------------------------------------- */
void usbd_cdc_acm_bulk_out(uint8_t ep, uint32_t nbytes);
void usbd_cdc_acm_bulk_in(uint8_t ep, uint32_t nbytes);
void usbd_cdc_acm_int_in(uint8_t ep, uint32_t nbytes);

static struct usbd_endpoint s_cdc_out_ep =
{
    .ep_addr = USBD_IF1_AL0_EP0_ADDR,
    .ep_cb = usbd_cdc_acm_bulk_out
};

struct usbd_endpoint s_cdc_in_ep =
{
    .ep_addr = USBD_IF1_AL0_EP1_ADDR,
    .ep_cb = usbd_cdc_acm_bulk_in
};

static struct usbd_endpoint s_cdc_int_ep =
{
    .ep_addr = USBD_IF0_AL0_EP0_ADDR,
    .ep_cb = usbd_cdc_acm_int_in
};



const uint8_t ReportDescriptor1[]=
{
/* USER CODE BEGIN 0 */
    0x05, 0x01,                    // USAGE_PAGE (Generic Desktop)
    0x09, 0x00,                    // USAGE (Undefined)
    0xa1, 0x01,                    // COLLECTION (Application)
    0x09, 0x00,                    //   USAGE (Undefined)
    0x15, 0x00,                    //   LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00,              //   LOGICAL_MAXIMUM (255)
    0x95, 0x08,                    //   REPORT_COUNT (64)
    0x75, 0x40,                    //   REPORT_SIZE (8)
    0x81, 0x02,                    //   INPUT (Data,Var,Abs)
    0x09, 0x00,                    //   USAGE (Undefined)
    0x15, 0x00,                    //   LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00,              //   LOGICAL_MAXIMUM (255)
    0x95, 0x08,                    //   REPORT_COUNT (64)
    0x75, 0x40,                    //   REPORT_SIZE (8)
    0x91, 0x02,                    //   OUTPUT (Data,Var,Abs)
  /* USER CODE END 0 */
      0xC0    /*     END_COLLECTION	             */

};
uint32_t usb_send_flag=0;

void usbd_event_handler(uint8_t event)
{
    switch (event)
    {
        case USBD_EVENT_RESET:
            break;

        case USBD_EVENT_CONNECTED:
            break;

        case USBD_EVENT_DISCONNECTED:
            break;

        case USBD_EVENT_RESUME:
            break;

        case USBD_EVENT_SUSPEND:
            break;

        case USBD_EVENT_CONFIGURED:
        {
            usbd_ep_start_read(s_cdc_out_ep.ep_addr, s_read_buffer_cdc, USB_DEV_EP_READ_BUFFER_SIZE);
            s_configed_flag = 1;

            break;
        }

        case USBD_EVENT_SET_REMOTE_WAKEUP:
            break;

        case USBD_EVENT_CLR_REMOTE_WAKEUP:
            break;

        default:
            break;
    }
}
uint32_t get_acm_data=0;
void usbd_cdc_acm_bulk_in(uint8_t ep, uint32_t nbytes)
{
    int ret;

    if (get_acm_data)
    {
    }
    else
    {
#if USB_SEND_0_PACKEGE_AS_END

        if (nbytes)
        {
            ret = usbd_ep_start_write(s_cdc_in_ep.ep_addr, NULL, 0);

            if (ret == 0)
                g_cdc_ep_tx_flag = USB_DEV_EP_TX_FLAG_END;
            else
                USB_LOG_ERR("cdc ep write fail");
        }
        else
        {
            g_cdc_ep_tx_flag = USB_DEV_EP_TX_FLAG_IDLE;
        }

#else
        g_cdc_ep_tx_flag = USB_DEV_EP_TX_FLAG_IDLE;
#endif
    }
}

void usbd_cdc_acm_bulk_out(uint8_t ep, uint32_t nbytes)
{
    int ret;
    if (nbytes == 0)
        USB_LOG_ERR("ep read buf size too small");

    ret = usbd_ep_start_read(s_cdc_out_ep.ep_addr, s_read_buffer_cdc, nbytes);
        if (ret != 0)
        {
            USB_LOG_ERR("cdc ep read fail");
            return ;
        }
        else
            get_acm_data=1;

        usbd_ep_start_write(s_cdc_in_ep.ep_addr, s_read_buffer_cdc, nbytes);
}


void usbd_cdc_acm_int_in(uint8_t ep, uint32_t nbytes)
{
    // USB_LOG_RAW("cdc control");
}

void usbd_cdc_acm_set_line_coding(uint8_t intf, struct cdc_line_coding *line_coding)
{
    if (intf == 0)
    {
        s_cdc_line_code.bCharFormat = line_coding->bCharFormat;
        s_cdc_line_code.bParityType = line_coding->bParityType;
        s_cdc_line_code.bDataBits = line_coding->bDataBits;
        s_cdc_line_code.dwDTERate = line_coding->dwDTERate;
    }
}

void usbd_cdc_acm_get_line_coding(uint8_t intf, struct cdc_line_coding *line_coding)
{
    if (intf == 0)
    {
        line_coding->dwDTERate = s_cdc_line_code.dwDTERate;
        line_coding->bDataBits = s_cdc_line_code.bDataBits;
        line_coding->bParityType = s_cdc_line_code.bParityType;
        line_coding->bCharFormat = s_cdc_line_code.bCharFormat;
    }
}

/**
  * @brief            cdc hid winusb init
  * @pre              none
  * @param[in]        none
  * @retval           none
  */
void cdc_acm_descriptor_init(void)
{

    usb_udc_init((XUC_TypeDef *)USB_TOP0);
    usbd_desc_register(usbd_descriptor);

    usbd_add_interface(usbd_cdc_acm_init_intf(s_cdc_ctl_intf));
    usbd_add_interface(usbd_cdc_acm_init_intf(s_cdc_data_intf));
    usbd_add_endpoint(&s_cdc_out_ep);
    usbd_add_endpoint(&s_cdc_in_ep);
    usbd_add_endpoint(&s_cdc_int_ep);

    s_configed_flag = 0;
    usbd_initialize();
    usb_cfg_t u_cfg;
    u_cfg.mode = USB_DEVICE_MODE;
    u_cfg.phy_type = USB_PHY_TOP;
    u_cfg.speed = USB_HS_SPEED;
    usb_init((XUC_TypeDef *)USB_TOP0,&u_cfg);
    while (!s_configed_flag);
}




