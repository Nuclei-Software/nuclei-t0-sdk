# CHERRYUSB build.mk
#
# USB role selection: choose "device" (default) or "host" before including
# this file. Each role compiles only the sources it needs.
#
#   make USB_MODE=host ...
# or in the consuming Makefile:
#   USB_MODE := host
#   include $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/build.mk

USB_MODE ?= device

ifeq ($(USB_MODE),host)
# ============================ HOST mode ============================
# Optional classes: only build them when the matching
# CONFIG_USBHOST_MAX_VIDEO_CLASS / CONFIG_USBHOST_MAX_AUDIO_CLASS in
# usb_config.h is greater than 0, otherwise the class instance array is
# zero length and the class file is dead code.
USB_HOST_VIDEO ?= 0
USB_HOST_AUDIO ?= 0

C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/core/usbh_core.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/port/nuclei/usbh_xuc.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/osal/usb_osal_freertos.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/hid/usbh_hid.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/hub/usbh_hub.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/msc/usbh_msc.c

ifeq ($(USB_HOST_VIDEO),1)
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/video/usbh_video.c
endif

ifeq ($(USB_HOST_AUDIO),1)
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/audio/usbh_audio.c
endif
else
# =========================== DEVICE mode ==========================
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/core/usbd_core.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/port/nuclei/usb_device.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/cdc/usbd_cdc.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/printer/usbd_printer.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/msc/usbd_msc.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/video/usbd_video.c
C_SRCS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/hid/usbd_hid.c
endif

# Include paths (shared by both roles; headers only, no compilation cost)
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/osal
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/core
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/common
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/hid
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/core
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/port/nuclei
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/cdc
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/printer
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/msc
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/hub
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/video
INCDIRS += $(NUCLEI_SDK_MIDDLEWARE)/CHERRYUSB/class/audio
