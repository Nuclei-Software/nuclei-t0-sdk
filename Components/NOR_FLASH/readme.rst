.. _design_components_nor_flash:

NOR_FLASH
=========

``Components/NOR_FLASH`` 提供 SPI NOR Flash 驱动（``nor_flash.c``、
``nor_flash.h``），基于 **W25Q256** 芯片。如使用其他 Flash 芯片，需要调整
驱动中的配置。``build.mk`` 将该组件目录添加到 ``C_SRCDIRS`` 和 ``INCDIRS``。

驱动 API（均以 ``QSPI_TypeDef *QSPIx`` 实例作为参数）：

* ``void spi_nor_flash_init(QSPI_TypeDef *QSPIx)``
* ``uint16_t spi_nor_flash_read_id(QSPI_TypeDef *QSPIx)``
* ``uint32_t spi_nor_flash_read_jedec_id(QSPI_TypeDef *QSPIx)``
* ``uint8_t spi_nor_flash_read_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo)``
* ``void spi_nor_flash_enter4_byte_mode(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_exit4_byte_mode(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_write_sr(QSPI_TypeDef *QSPIx, uint8_t RegNo, uint8_t Status)``
* ``void spi_nor_flash_write_enable(QSPI_TypeDef *QSPIx)`` /
  ``void spi_nor_flash_write_disable(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_write_check(QSPI_TypeDef *QSPIx, ...)``
* ``void spi_nor_flash_read(QSPI_TypeDef *QSPIx, ...)``
* ``void spi_nor_flash_write(QSPI_TypeDef *QSPIx, ...)``
* ``void spi_nor_flash_write_page(QSPI_TypeDef *QSPIx, ...)``
* ``void spi_nor_flash_erase_chip(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_erase_sector(QSPI_TypeDef *QSPIx, uint32_t Addr)``
* ``void spi_nor_flash_wait_busy(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_power_down(QSPI_TypeDef *QSPIx)`` /
  ``void spi_nor_flash_wakeup(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_cs(QSPI_TypeDef *QSPIx, uint8_t CsMode)``
* ``void spi_nor_flash_enable_quad_mode_wq25xx(QSPI_TypeDef *QSPIx)``
* ``void spi_nor_flash_enable_quad_mode_mx25xx(QSPI_TypeDef *QSPIx)``
* ``uint8_t spi_read_byte(QSPI_TypeDef *QSPIx)`` /
  ``void spi_write_byte(QSPI_TypeDef *QSPIx, uint8_t TxData)``

参考测试用例：``soc_test_cases/t0_core0/SPI/qspi3/spi_flash_cpu``、
``spi_flash_ddr_wr``、``spi_flash_fatfs`` （与 ``FATFS`` 组合）以及
``spi_flash_padma``。
