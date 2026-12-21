#include "main.h"
#include "usbd_core.h"
#include "usbd_hid.h"
#include "nuclei_sdk_hal.h"
#include "usb_device.h"

static struct usbd_interface s_hid_custom_intf[1];
static volatile uint8_t s_configed_flag = 0U;

uint8_t send_buf[64];
#define   HID_CUSTOM_REPORT_DESC_SIZE 33
/*!< USBD CONFIG */
#define USBD_VERSION 0x0200
#define USBD_PRODUCT_VERSION 0x0001
#define USBD_VID 0x1234
#define USBD_PID 0x5678
#define USBD_MAX_POWER 0xfa
#define USBD_LANGID_STRING 1033
#define USBD_CONFIG_DESCRIPTOR_SIZE 41

/*!< USBD ENDPOINT CONFIG */

#define USBD_IF0_AL0_EP0_ADDR 0x00
#define USBD_IF0_AL0_EP0_SIZE 0x40
#define USBD_IF0_AL0_EP0_INTERVAL 0x01

#define USBD_IF0_AL0_EP1_ADDR 0x81
#define USBD_IF0_AL0_EP1_SIZE 0x40
#define USBD_IF0_AL0_EP1_INTERVAL 0x01

#define USBD_IF0_AL0_EP2_ADDR 0x02
#define USBD_IF0_AL0_EP2_SIZE 0x40
#define USBD_IF0_AL0_EP2_INTERVAL 0x01

/*!< USBD HID CONFIG */
#define USBD_HID_VERSION 0x0111
#define USBD_HID_COUNTRY_CODE 0
#define USBD_IF0_AL0_HID_REPORT_DESC_SIZE 2


#define CUSTOMHID_SIZ_DEVICE_DESC               18
#define CUSTOMHID_SIZ_CONFIG_DESC               41
#define CUSTOMHID_SIZ_REPORT_DESC               33
#define CUSTOMHID_SIZ_STRING_LANGID             4
#define CUSTOMHID_SIZ_STRING_VENDOR             50
#define CUSTOMHID_SIZ_STRING_PRODUCT            32
#define CUSTOMHID_SIZ_STRING_SERIAL             22


// Some macros used in usb_desc.c are defined in usb_desc.h as follows
#define USB_DEVICE_DESCRIPTOR_TYPE              0x01   // Device descriptor type
#define USB_CONFIGURATION_DESCRIPTOR_TYPE       0x02   // Configuration descriptor type
#define USB_STRING_DESCRIPTOR_TYPE              0x03   // String descriptor type
#define USB_INTERFACE_DESCRIPTOR_TYPE           0x04   // Interface descriptor type
#define USB_ENDPOINT_DESCRIPTOR_TYPE            0x05   // Endpoint descriptor type

#define HID_DESCRIPTOR_TYPE                     0x21   // HID descriptor type
#define CUSTOMHID_SIZ_HID_DESC                  0x09   // HID descriptor length
#define CUSTOMHID_OFF_HID_DESC                  0x12   // HID descriptor offset in the configuration descriptor set array


const unsigned char usbd_descriptor[] =
{
    0x12,                       /* bLength: length of the device descriptor, 18 bytes */
    0x01, /* bDescriptorType: type, device descriptor ID is 0x01 */
    0x00,                       /* bcdUSB: USB version is 2.0 */
    0x02,
    0x00,                       /* bDeviceClass: device class code */
    0x00,                       /* bDeviceSubClass: device subclass code */
    0x00,                       /* bDeviceProtocol: device protocol */
    0x40,                       /* bMaxPacketSize: maximum packet size is 64 bytes */
    // 0x81,
    // 0x2F,                       /* idVendor = 0x2F81 */
    // 0x09,
    // 0x72,                       /* idProduct = 0x7209 */
   0x83,                       /*idVendor (0x0483)*/
   0x54,
   0x50,                       /*idProduct = 0x5750*/
   0x57,


    0x00,                       /* bcdDevice: device version is 2.00 */
    0x02,
    1,                          /* iManufacturer: index of the manufacturer string */
    2,                          /* iProduct: index of the product string */
    3,                          /* iSerialNumber: index of the device serial number string */
    0x01,                        /* bNumConfiguration: device has 1 configuration */

    0x09, 		  /* bLength: length of the configuration descriptor, 9 bytes */
    USB_CONFIGURATION_DESCRIPTOR_TYPE, 	/* bDescriptorType: type, configuration descriptor type ID is 0x02 */
    CUSTOMHID_SIZ_CONFIG_DESC,	   		/* wTotalLength: total length of the configuration descriptor set is 41 bytes */
    0x00,
    0x01,         /* bNumInterfaces: number of interfaces supported by the configuration, 1 */
    0x01,         /* bConfigurationValue: value of this configuration */
    0x00,         /* iConfiguration: string index for this configuration; 0 means no string */
    0xC0,         /* bmAttributes: device characteristics; 0xc0 means self-powered and remote wakeup not supported
             D7: reserved, must be 1; D6: self-powered; D5: remote wakeup supported; D4~D0: reserved, set to 0 */
   0x32,       /* Maximum current drawn from the bus is 100 mA */
    // 0x96,         /* MaxPower: current the device draws from the bus in 2 mA units; 0x96 means 300 mA */

    /**************  HID interface descriptor ****************/
    0x09,         /* bLength: length of the interface descriptor, 9 bytes */
    USB_INTERFACE_DESCRIPTOR_TYPE,/* bDescriptorType: interface descriptor type is 0x04 */
    0x00,         /* bInterfaceNumber: interface number */
    0x00,         /* bAlternateSetting: alternate setting number of the interface */
      0x02,         /* bNumEndpoints: number of endpoints used by this interface, excluding endpoint 0 */
    0x03,         /* bInterfaceClass: interface class is HID */
    0x00,         /* bInterfaceSubClass: interface subclass, 1=BOOT, 0=no boot */
    0x00,         /* nInterfaceProtocol: interface protocol, 0=none, 1=keyboard, 2=mouse */
    0,            /* iInterface: string index of this interface */

    /***************** HID descriptor ********************/
    0x09,         /* bLength: length of the HID descriptor, 9 bytes */
    HID_DESCRIPTOR_TYPE, /* bDescriptorType: HID descriptor type is 0x21 */
    0x11,         /* bcdHID: HID protocol version is 1.1 */
    0x01,
    0x00,         /* bCountryCode: country code */
    0x01,         /* bNumDescriptors: number of subordinate descriptors */
    0x22,         /* bDescriptorType: type of the subordinate descriptor */
    CUSTOMHID_SIZ_REPORT_DESC,/* wItemLength: length of the subordinate descriptor */
    0x00,

    /******************** Input endpoint descriptor ******************/
    0x07,         /* bLength: length of the endpoint descriptor, 7 bytes */
    USB_ENDPOINT_DESCRIPTOR_TYPE, /* bDescriptorType: endpoint descriptor type is 0x21 */
    0x81,         /* bEndpointAddress: address of this endpoint (IN); D7: 0=OUT, 1=IN; D6~D4: reserved; D3~D0: endpoint number */
    0x03,         /* bmAttributes: endpoint attribute is interrupt endpoint.
             D0~D1: transfer type: 0(control), 1(isochronous), 2(bulk), 3(interrupt)
             Non-isochronous endpoints: D2~D7 reserved as 0
             Isochronous endpoints:
             D2~D3: synchronization type: 0(no sync), 1(asynchronous), 2(adaptive), 3(synchronous)
             D4~D5: usage: 0(data endpoint), 1(feedback endpoint), 2(implicit feedback data endpoint), 3(reserved); D6~D7: reserved */
    0x40,         /* wMaxPacketSize: maximum packet size supported by this endpoint is 64 bytes */
    0x00,
    0x01,         /* bInterval: polling interval (1 ms) */

    /******************** Output endpoint descriptor ******************/
    0x07,		  /* Endpoint descriptor length is 7 bytes */
    USB_ENDPOINT_DESCRIPTOR_TYPE,	/* bDescriptorType: endpoint descriptor type is 0x21 */
    0x02,		  /* bEndpointAddress: address of this endpoint (OUT); D7: 0=OUT, 1=IN; D6~D4: reserved; D3~D0: endpoint number */
    0x03,		  /* bmAttributes: endpoint attribute is interrupt endpoint */
    0x40,		  /* wMaxPacketSize: maximum packet size supported by this endpoint is 64 bytes */
    0x00,
    0x01,		  /* bInterval: polling interval (1 ms) */

    /********************************************** Language ID String Descriptor */
    0x04,
    0x03,
    0x09,
    0x04,
    /********************************************** String 1 Descriptor */
    CUSTOMHID_SIZ_STRING_VENDOR, 	/* bLength: length of the vendor string descriptor */
    USB_STRING_DESCRIPTOR_TYPE,  	/* bDescriptorType: string descriptor type is 0x03 */
    'N', 0,
    'U', 0,
    'C', 0,
    'L', 0,
    'E', 0,
    'I', 0,
    'S', 0,
    'Y', 0,
    'S', 0,
    ' ', 0,
    ' ', 0,
    'S', 0,
    'O', 0,
    'C', 0,
    ' ', 0,
    'S', 0,
    'o', 0,
    'l', 0,
    'u', 0,
    't', 0,
    'i', 0,
    'o', 0,
    'n', 0,
    's', 0,	 /* custom */

    /********************************************** String 2 Descriptor */
    CUSTOMHID_SIZ_STRING_PRODUCT,   /* bLength: product string descriptor */
    USB_STRING_DESCRIPTOR_TYPE,     /* bDescriptorType: string descriptor type is 0x03 */
    'X', 0,
    'L', 0,
    'K', 0,
    'J', 0,
    ' ', 0,
    'C', 0,
    'u', 0,
    's', 0,
    't', 0,
    'o', 0,
    'm', 0,
    ' ', 0,
    'H', 0,
    'I', 0,
    'D', 0, 	/* custom */
    /********************************************** String 3 Descriptor */

    CUSTOMHID_SIZ_STRING_SERIAL,    /* bLength: product serial number */
    USB_STRING_DESCRIPTOR_TYPE,     /* bDescriptorType: string descriptor type is 0x03 */
    'X', 0,
    'L', 0,
    'K', 0,
    'J', 0,
    'F', 0,
    '1', 0,
    '0', 0,
    '3', 0,
    'R', 0,
    'B', 0,  /* custom */
    /********************************************** Device Qualifier Descriptor */
  0x0a,
  0x06,
  0x00,
  0x02,
  0x00,
  0x00,
  0x00,
  0x40,
  0x01,
  0x00,
};

/* Private function prototypes ----------------------------------------------- */
static void usbd_hid_custom_in_callback(uint8_t ep, uint32_t nbytes);
static void usbd_hid_custom_out_callback(uint8_t ep, uint32_t nbytes);

static struct usbd_endpoint s_custom_out_ep =
{
    .ep_cb = usbd_hid_custom_out_callback,
    .ep_addr = USBD_IF0_AL0_EP2_ADDR
};

static struct usbd_endpoint s_custom_in_ep =
{
    .ep_cb = usbd_hid_custom_in_callback,
    .ep_addr = USBD_IF0_AL0_EP1_ADDR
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
    0x95, 0x40,                    //   REPORT_COUNT (64)
    0x75, 0x08,                    //   REPORT_SIZE (8)
    0x81, 0x02,                    //   INPUT (Data,Var,Abs)
    0x09, 0x00,                    //   USAGE (Undefined)
    0x15, 0x00,                    //   LOGICAL_MINIMUM (0)
    0x26, 0xff, 0x00,              //   LOGICAL_MAXIMUM (255)
    0x95, 0x40,                    //   REPORT_COUNT (64)
    0x75, 0x08,                    //   REPORT_SIZE (8)
    0x91, 0x02,                    //   OUTPUT (Data,Var,Abs)
  /* USER CODE END 0 */
      0xC0    /*     END_COLLECTION	             */

};
uint32_t usb_send_flag=0;
static void usbd_hid_custom_in_callback(uint8_t ep, uint32_t nbytes)
{

}


uint32_t count=0;
static void usbd_hid_custom_out_callback(uint8_t ep, uint32_t nbytes)
{
    int ret;

    usbd_ep_start_read(s_custom_out_ep.ep_addr, send_buf, nbytes);

    usbd_ep_start_write(s_custom_in_ep.ep_addr, send_buf, nbytes);

}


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

            usbd_ep_start_read(s_custom_out_ep.ep_addr, send_buf, 64);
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


/**
  * @brief            cdc hid winusb init
  * @pre              none
  * @param[in]        none
  * @retval           none
  */
void hid_descriptor_init(XUC_TypeDef *xuc)
{

    usb_udc_init(xuc);
    usbd_desc_register(usbd_descriptor);

    usbd_add_interface(usbd_hid_init_intf(s_hid_custom_intf, ReportDescriptor1, HID_CUSTOM_REPORT_DESC_SIZE));
    usbd_add_endpoint(&s_custom_in_ep);
    usbd_add_endpoint(&s_custom_out_ep);

    // s_configed_flag = 0;
    usbd_initialize();


    usb_cfg_t u_cfg;
    u_cfg.mode = USB_DEVICE_MODE;
    u_cfg.phy_type = USB_PHY_INNER;
    u_cfg.speed = USB_FS_SPEED;
    usb_init(XUC0,&u_cfg);

    // usb_dcd_init(xuc);
    printf("s_configed_flag:%x\r\n",s_configed_flag);
    while (!s_configed_flag){
    }
    printf("s_configed_flag:%x\r\n",s_configed_flag);
}





