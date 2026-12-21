.. _design_components_cherryusb:

CHERRYUSB
=========

``Components/CHERRYUSB`` 包含 CherryUSB USB 设备与主机协议栈，以及 Nuclei
移植文件和 FreeRTOS OSAL。

目录结构：

* ``core/`` — 设备侧的 ``usbd_core.c`` 和主机侧的 ``usbh_core.c``。
* ``port/nuclei/`` — Nuclei USB 移植层（设备侧 ``usb_device.c``，主机侧
  ``usbh_xuc.c``）。
* ``class/`` — 类驱动，包括 ``cdc``、``hid``、``msc``、``printer``、
  ``video``、``audio`` 和 ``hub``。
* ``osal/`` — 操作系统抽象层，包括 ``usb_osal_freertos.c``。
* ``common/`` — USB 定义与公共辅助代码。
* ``demo/`` — CherryUSB 示例源码和配置模板。
* ``cherryusb_config_template.h`` — 配置模板
  （``CHERRYUSB_VERSION`` 为 ``0x001001``）；同时定义了
  ``USB_NOCACHE_RAM_SECTION`` 为 ``__attribute__((section(".noncacheable")))``。
* ``README.md`` / ``README_zh.md`` — 协议栈文档。

构建选择由 ``Components/CHERRYUSB/build.mk`` 中的 ``USB_MODE`` 控制：

* ``USB_MODE ?= device`` （默认）：
  添加 ``core/usbd_core.c``、``port/nuclei/usb_device.c``、
  ``class/cdc/usbd_cdc.c``、``class/printer/usbd_printer.c``、
  ``class/msc/usbd_msc.c``、``class/video/usbd_video.c`` 和
  ``class/hid/usbd_hid.c``。
* ``USB_MODE=host``：
  添加 ``core/usbh_core.c``、``port/nuclei/usbh_xuc.c``、
  ``osal/usb_osal_freertos.c``、``class/hid/usbh_hid.c``、
  ``class/hub/usbh_hub.c`` 和 ``class/msc/usbh_msc.c``。
  可选的类源码由 ``USB_HOST_VIDEO ?= 0`` （``class/video/usbh_video.c``）和
  ``USB_HOST_AUDIO ?= 0`` （``class/audio/usbh_audio.c``）控制；将对应变量
  设为 ``1`` 即可编译该类驱动。

两种模式都会添加以下头文件目录：``osal``、``core``、``common``、
``class/hid``、``class/core``、``port/nuclei``、``class/cdc``、
``class/printer``、``class/msc``、``class/hub``、``class/video`` 和
``class/audio``。

根据组件 README，设备协议栈支持全速/高速 USB 2.0 和 SuperSpeed USB 3.0，
支持复合设备、CDC、HID、MSC、UVC、UAC、DFU、MIDI、RNDIS、WINUSB 以及厂商
自定义类；主机协议栈支持 CDC、HID、MSC、UVC、UAC、RNDIS 和厂商自定义类，
并支持最多 7 级的多级 hub。由于主机移植层使用 ``usb_osal_freertos.c``，主机
示例需在 Makefile 中设置 ``RTOS = FreeRTOS``。

``soc_test_cases/t0_core0/`` 下的参考测试用例：

* ``USB_TOP/usb_top0/USB_DEMO_CDC_Stack`` — 设备 CDC，
  ``MIDDLEWARE := CHERRYUSB``，``USB_MODE := device``。
* ``USB_TOP/usb_top0/USB_DEMO_HID_Echo_Stack`` — 设备 HID。
* ``USB_TOP/usb_top0/USB_DEMO_MCS_ram`` — 带 RAM 磁盘的设备 MSC。
* ``USB_TOP/usb_top0/Host_Mouse_stack`` — 主机 HID 鼠标，
  ``RTOS = FreeRTOS``，``USB_MODE := host``。
* ``USB_TOP/usb_top0/Host_MSC_stack`` — 主机 MSC + FatFs，
  ``MIDDLEWARE := CHERRYUSB FATFS``，``USB_MODE := host``，
  ``COMMON_FLAGS += -DUSB_FATFS_ENABLE``。
* 相同的测试目录在 ``XUC/xuc0/`` 下也存在。
