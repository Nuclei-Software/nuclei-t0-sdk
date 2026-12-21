TARGET = Host_MSC_stack

NUCLEI_SDK_ROOT = ../../../../..
RTOS = FreeRTOS
SRCDIRS = .

INCDIRS = .
MIDDLEWARE := CHERRYUSB FATFS

# CHERRYUSB/build.mk uses the make variable USB_MODE to select host/device sources
USB_MODE := host

COMMON_FLAGS += -DUSB_FATFS_ENABLE

include $(NUCLEI_SDK_ROOT)/Build/Makefile.base
