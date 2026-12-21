#include "nuclei_sdk_hal.h"

#ifndef _XUC_H
#define _XUC_H

#ifdef __cplusplus
extern "C" {
#endif

#define XUC_COM_CFG_BASE                    XUC0_BASE

// typedef enum {
//     USB_OTG_SPEED_FULL = 0U,
//     USB_OTG_SPEED_HIGH = 1U,
//     USB_OTG_SPEED_LOW = 2U,
// } USB_Speed;

// enum Epdir {
//     USB_EP_OUT = 0,
//     USB_EP_IN = 1,
//     USB_EP0 = 2,
// };

// typedef enum
// {
//   USB_DEVICE_MODE  = 0,
//   USB_HOST_MODE    = 1,
//   USB_DRD_MODE     = 2
// } USB_OTG_ModeTypeDef;

#ifndef BYTE
typedef unsigned char BYTE;
#endif
#ifndef WORD
typedef unsigned short WORD;
#endif

// #define MIN(a, b) ((a) < (b) ? (a) : (b))

#ifndef	DEF_USB_PID_SETUP
#define	DEF_USB_PID_NULL	0x00
#define	DEF_USB_PID_SOF		0x05
#define	DEF_USB_PID_SETUP	0x0D
#define	DEF_USB_PID_IN		0x09
#define	DEF_USB_PID_OUT		0x01
#define	DEF_USB_PID_ACK		0x02
#define	DEF_USB_PID_NAK		0x0A
#define	DEF_USB_PID_STALL	0x0E
#define	DEF_USB_PID_DATA0	0x03
#define	DEF_USB_PID_DATA1	0x0B
#define	DEF_USB_PID_PRE		0x0C
#endif

#ifndef	USB_INT_EP0_SETUP
#define	USB_INT_EP0_SETUP	0x0C
#define	USB_INT_EP0_OUT		0x00

#define	USB_INT_EP1_OUT		0x01
#define	USB_INT_EP1_IN		0x09
#define	USB_INT_EP2_OUT		0x02
#define	USB_INT_EP2_IN		0x0A
#endif

#ifndef	USB_INT_RET_ACK
#define	USB_INT_RET_ACK		DEF_USB_PID_ACK
#define	USB_INT_RET_NAK		DEF_USB_PID_NAK
#define	USB_INT_RET_STALL	DEF_USB_PID_STALL
#define	USB_INT_RET_DATA0	DEF_USB_PID_DATA0
#define	USB_INT_RET_DATA1	DEF_USB_PID_DATA1
#define	USB_INT_RET_TOUT	0x00
#define	USB_INT_RET_TOUT1	0x04
#define	USB_INT_RET_TOUT2	0x08
#define	USB_INT_RET_TOUT3	0x0C
#endif

#ifndef	USB_INT_SUCCESS
#define	USB_INT_SUCCESS		0x14
#define	USB_INT_CONNECT		0x15
#define	USB_INT_DISCONNECT	0x16
#define	USB_INT_BUF_OVER	0x17
#define	USB_INT_DISK_ERR	0x1F
#endif
#ifndef	USB_INT_CONNECT_LS
#define	USB_INT_CONNECT_LS	0x13
#endif

typedef struct _USB_SETUP_REQ {
    uint8_t	bType;
    uint8_t	bReq;
    uint8_t	wValueL;
    uint8_t	wValueH;
    uint8_t	wIndexL;
    uint8_t	wIndexH;
    uint8_t	wLengthL;
    uint8_t	wLengthH;
} USB_SETUP_REQ, *PUSB_SETUP_REQ;

typedef struct _USB_DEVICE_DESCRIPTOR {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bcdUSBL;
    uint8_t bcdUSBH;
    uint8_t bDeviceClass;
    uint8_t bDeviceSubClass;
    uint8_t bDeviceProtocol;
    uint8_t bMaxPacketSize0;
    uint8_t idVendorL;
    uint8_t idVendorH;
    uint8_t idProductL;
    uint8_t idProductH;
    uint8_t bcdDeviceL;
    uint8_t bcdDeviceH;
    uint8_t iManufacturer;
    uint8_t iProduct;
    uint8_t iSerialNumber;
    uint8_t bNumConfigurations;
} USB_DEV_DESCR, *PUSB_DEV_DESCR;

typedef struct _USB_CONFIG_DESCRIPTOR {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t wTotalLengthL;
    uint8_t wTotalLengthH;
    uint8_t bNumInterfaces;
    uint8_t bConfigurationValue;
    uint8_t iConfiguration;
    uint8_t bmAttributes;
    uint8_t MaxPower;
} USB_CFG_DESCR, *PUSB_CFG_DESCR;

typedef struct _USB_INTERF_DESCRIPTOR {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bInterfaceNumber;
    uint8_t bAlternateSetting;
    uint8_t bNumEndpoints;
    uint8_t bInterfaceClass;
    uint8_t bInterfaceSubClass;
    uint8_t bInterfaceProtocol;
    uint8_t iInterface;
} USB_ITF_DESCR, *PUSB_ITF_DESCR;

typedef struct _USB_ENDPOINT_DESCRIPTOR {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bEndpointAddress;
    uint8_t bmAttributes;
    uint8_t wMaxPacketSize;
    uint8_t wMaxPacketSize1;
    uint8_t bInterval;
} USB_ENDP_DESCR, *PUSB_ENDP_DESCR;

typedef struct _USB_CONFIG_DESCRIPTOR_LONG {
    USB_CFG_DESCR	cfg_descr;
    USB_ITF_DESCR	itf_descr;
    USB_ENDP_DESCR	endp_descr[4];
} USB_CFG_DESCR_LONG, *PUSB_CFG_DESCR_LONG;

#ifndef	DEF_USB_REQ_TYPE
#define	DEF_USB_REQ_READ		0x80
#define	DEF_USB_REQ_WRITE		0x00
#define	DEF_USB_REQ_TYPE		0x60
#define	DEF_USB_REQ_STAND		0x00
#define	DEF_USB_REQ_CLASS		0x20
#define	DEF_USB_REQ_VENDOR		0x40
#define	DEF_USB_REQ_RESERVE		0x60
#endif

#ifndef	DEF_USB_GET_DESCR
#define	DEF_USB_CLR_FEATURE		0x01
#define	DEF_USB_SET_FEATURE		0x03
#define	DEF_USB_GET_STATUS		0x00
#define	DEF_USB_SET_ADDRESS		0x05
#define	DEF_USB_GET_DESCR		0x06
#define	DEF_USB_SET_DESCR		0x07
#define	DEF_USB_GET_CONFIG		0x08
#define	DEF_USB_SET_CONFIG		0x09
#define	DEF_USB_GET_INTERF		0x0A
#define	DEF_USB_SET_INTERF		0x0B
#define	DEF_USB_SYNC_FRAME		0x0C
#endif

#ifndef	USB_DEVICE_DESCR_TYPE
#define	USB_DEVICE_DESCR_TYPE		0x01
#define	USB_CONFIG_DESCR_TYPE		0x02
#define	USB_STRING_DESCR_TYPE		0x03
#define	USB_INTERF_DESCR_TYPE		0x04
#define	USB_ENDP_DESCR_TYPE			0x05
#define	USB_POWER_DESCR_TYPE		0x06
#define	USB_HID_DESCR_TYPE			0x21
#define	USB_REPORT_DESCR_TYPE		0x22
#define	USB_PHYSIC_DESCR_TYPE		0x23
#endif

#ifndef	USB_ENDP_TYPE_MASK
#define	USB_ENDP_DIR_MASK			0x80
#define	USB_ENDP_TYPE_MASK			0x03
#define	USB_ENDP_TYPE_CTRL			0x00
#define	USB_ENDP_TYPE_ISOCH			0x01
#define	USB_ENDP_TYPE_BULK			0x02
#define	USB_ENDP_TYPE_INTER			0x03
#endif

#ifndef	USB_DEV_CLASS_HUB
#define	USB_DEV_CLASS_RESERVED		0x00
#define	USB_DEV_CLASS_AUDIO			0x01
#define	USB_DEV_CLASS_COMMUNIC		0x02
#define	USB_DEV_CLASS_HUMAN_IF		0x03
#define	USB_DEV_CLASS_MONITOR		0x04
#define	USB_DEV_CLASS_PHYSIC_IF		0x05
#define	USB_DEV_CLASS_POWER			0x06
#define	USB_DEV_CLASS_PRINTER		0x07
#define	USB_DEV_CLASS_STORAGE		0x08
#define	USB_DEV_CLASS_HUB			0x09
#define	USB_DEV_CLASS_VEN_SPEC		0xFF
#endif

#define	DEFAULT_ENDP0_SIZE	0x40

#ifndef BIG_ENDIAN
#undef BIG_ENDIAN
#endif

#define NUM_ITF   2
#define NUM_EDP   3

#undef BIG_ENDIAN
#ifdef BIG_ENDIAN
#define USB_BO_CBW_SIG 0x55534243
#define USB_BO_CSW_SIG 0x55534253
#else
#define USB_BO_CBW_SIG 0x43425355
#define USB_BO_CSW_SIG 0x53425355
#endif

#define USB_BO_CBW_SIZE 0x1F
#define USB_BO_CSW_SIZE 0x0D


typedef struct EDP_INFO_{
    uint8_t EDPNum;
    uint8_t Attributes;
    uint8_t Tog;
    uint8_t MaxPacket;
} EDP_INFO,*PEDP_INFO;
typedef struct INTER_INFO_{
    uint8_t ITFNum;
    uint8_t Class;
    uint8_t SubClass;
    uint8_t Protocol;
    uint16_t HID_Desc_Len;
    uint8_t NumEndpoints;
    EDP_INFO Endp[NUM_EDP];
} INTER_INFO;

typedef struct DEV_INFO_{
    uint8_t DeviceStatus;
    uint8_t InitFailTimes;
    uint8_t DeviceSpeed;
    uint8_t DeviceAddress;
    uint8_t Ep0MaxPacket;
    uint8_t ConfigurationValue;
    uint8_t NumInterfaces;
    INTER_INFO ITF[NUM_ITF];
} DEV_INFO;

typedef union _BULK_ONLY_CMD {
    struct {
        uint32_t mCBW_Sig;
        uint32_t mCBW_Tag;
        uint32_t mCBW_DataLen;
        uint8_t	mCBW_Flag;
        uint8_t	mCBW_LUN;
        uint8_t	mCBW_CB_Len;
        uint8_t	mCBW_CB_Buf[16];
    } mCBW;
    struct {
        uint32_t mCSW_Sig;
        uint32_t mCSW_Tag;
        uint32_t mCSW_Residue;
        uint8_t	mCSW_Status;
    } mCSW;
} BULK_ONLY_CMD, *PBULK_ONLY_CMD;

typedef struct _INQUIRY_DATA {
    uint8_t	DeviceType;
    uint8_t	RemovableMedia;
    uint8_t	Versions;
    uint8_t	DataFormatAndEtc;
    uint8_t	AdditionalLength;
    uint8_t	Reserved1;
    uint8_t	Reserved2;
    uint8_t	MiscFlag;
    uint8_t	VendorIdStr[8];
    uint8_t	ProductIdStr[16];
    uint8_t	ProductRevStr[4];
} INQUIRY_DATA, *P_INQUIRY_DATA;

typedef enum _UDISK_State
{
    DiskInfo,
    DiskCapacity,
    DiskFormatCapacity,
    Write_Sec,
    ReadSec,
    Undef,
} UDISK_State;

#define Success          0x14
#define Failure          0xff

#define DefEp0MaxPacket  0x40

/* Function prototypes */
void FIFORead(int, int, void*);
void FIFOWrite(int, int, void*);
void USBReset(void);
void InitialiseDesc(void);
void Endpoint0(int);

#ifdef __cplusplus
}
#endif

#endif
