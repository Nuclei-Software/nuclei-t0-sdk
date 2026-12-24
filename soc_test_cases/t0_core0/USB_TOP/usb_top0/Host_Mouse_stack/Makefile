TARGET = USB_TOP_usb_top0_Host_mouse_stack

NUCLEI_SDK_ROOT = ../../../../..
RTOS = FreeRTOS
SRCDIRS = .

INCDIRS = .
MIDDLEWARE := CHERRYUSB

# CHERRYUSB/build.mk uses the make variable USB_MODE to select host/device sources
USB_MODE := host

include $(NUCLEI_SDK_ROOT)/Build/Makefile.base
