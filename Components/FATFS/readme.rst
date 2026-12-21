.. _design_components_fatfs:

FATFS
=====

``Components/FATFS`` 提供 FatFs 通用 FAT 文件系统模块 **R0.14b**
（``ff.h`` 中 ``FF_DEFINED`` 为 ``86631``）。该目录包含 ``ff.c``、
``ffsystem.c``、``ffunicode.c``、``ff.h``、``diskio.h`` 以及上游的
``00history.txt`` / ``00readme.txt``。``build.mk`` 仅将该组件目录添加到
``C_SRCDIRS`` 和 ``INCDIRS``。

FatFs 是通用文件系统层，不包含底层磁盘 I/O 模块。使用 ``FATFS`` 的应用或
测试必须提供：

* ``ffconf.h`` — 由 ``ff.h`` 包含的 FatFs 配置（``Components/FATFS`` 中
  不提供）。
* 磁盘 I/O 实现：``diskio.c`` 或 ``user_diskio.c``，实现 FatFs 所需的
  ``disk_initialize`` / ``disk_status`` / ``disk_read`` / ``disk_write`` /
  ``disk_ioctl`` 适配层，并绑定到 ``NOR_FLASH``、``SPI_SDCard`` 或 ``SDMMC``
  等存储驱动。

参考测试用例：

* ``soc_test_cases/t0_core0/SPI/qspi3/spi_flash_fatfs`` —
  ``MIDDLEWARE := FATFS NOR_FLASH``；提供 ``ffconf.h`` 和
  ``user_diskio.c``。
* ``soc_test_cases/t0_core0/SPI/qspi3/spi_sdcard_fatfs`` —
  ``MIDDLEWARE := FATFS SPI_SDCard``；提供 ``ffconf.h`` 和
  ``user_diskio.c``。
* ``soc_test_cases/t0_core0/SDIO/sdio0/sdcard_copy`` —
  ``MIDDLEWARE := FATFS SDMMC``；提供 ``ffconf.h`` 和 ``diskio.c``。
* ``soc_test_cases/t0_core0/HS_SDIO/hs_sdio0/emmc_copy`` —
  ``MIDDLEWARE := FATFS SDMMC``。
* ``soc_test_cases/t0_core0/USB_TOP/usb_top0/Host_MSC_stack`` —
  ``MIDDLEWARE := CHERRYUSB FATFS``，并定义 ``-DUSB_FATFS_ENABLE``；提供
  ``ffconf.h`` 和 ``diskio.c``。
