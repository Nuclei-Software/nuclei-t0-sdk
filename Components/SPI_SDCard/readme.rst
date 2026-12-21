.. _design_components_spi_sdcard:

SPI_SDCard
==========

``Components/SPI_SDCard`` 提供 SPI 模式的 SD/MMC 卡驱动
（``spi_sdcard.c``、``spi_sdcard.h``），由配置为 SPI 主机的 QSPI 实例驱动。
``build.mk`` 将该组件目录添加到 ``C_SRCDIRS`` 和 ``INCDIRS``。

API（除特别说明外，成功返回 0，失败返回非 0）：

* ``uint8_t sd_init(QSPI_TypeDef *QSPIx)`` — 卡初始化
  （CMD0/CMD8/CMD55+CMD41/CMD58），可识别 MMC、SD V1、SD V2 和 SD V2HC，
  并将结果保存到全局变量 ``SD_TYPE``；初始化期间时钟为 ``/64``，之后切换到
  ``/8``。
* ``void sd_cs(QSPI_TypeDef *QSPIx, uint8_t p)`` — 控制片选
  （0 选中，1 释放）。
* ``uint32_t sd_get_sector_count(QSPI_TypeDef *QSPIx)`` — 512 字节扇区的
  数量。
* ``uint8_t sd_get_cid(QSPI_TypeDef *QSPIx, uint8_t *cid_data)`` 和
  ``uint8_t sd_get_csd(QSPI_TypeDef *QSPIx, uint8_t *csd_data)`` — 读取
  16 字节的 CID/CSD 寄存器。
* ``int msd0_get_card_info(QSPI_TypeDef *QSPIx, PMSD_CARDINFO g_sd_card_info)``
  — 将容量信息读入 ``MSD_CARDINFO`` 结构体；驱动内部也保存了一份全局
  ``g_sd_card_info``。
* ``uint8_t sd_receive_data(QSPI_TypeDef *QSPIx, uint8_t *data, uint16_t len)``
* ``uint8_t sd_send_block(QSPI_TypeDef *QSPIx, uint8_t *buf, uint8_t cmd)``
* ``uint8_t sd_read_disk(QSPI_TypeDef *QSPIx, uint8_t *buf, uint32_t sector, uint8_t cnt)``
  — CMD17/CMD18。
* ``uint8_t sd_write_disk(QSPI_TypeDef *QSPIx, uint8_t *buf, uint32_t sector, uint8_t cnt)``
  — CMD24/CMD25。
* ``void spi_set_speed(QSPI_TypeDef *QSPIx, uint8_t speed)`` — 设置 QSPI
  时钟分频。
* ``uint8_t spi_readwrite(QSPI_TypeDef *QSPIx, uint8_t Txdata)`` — 交换一个
  字节，返回接收到的字节。
* ``int sd_send_cmd(QSPI_TypeDef *QSPIx, uint8_t cmd, uint32_t arg, uint8_t crc)``
  — 返回 R1 响应，超时返回负值。

组件 README 中的使用步骤：

1. 配置 QSPI 引脚的 IOMUX：SCK 接卡的 CLK，CS 接卡的 CS，DQ0 接 MOSI，
   DQ1 接 MISO。
2. 将 QSPI 初始化为主机：单线协议、8 位数据、CPOL 低、CPHA 边沿 1、MSB
   在前、硬件 SSM，并设置 ``QSPI_CSMODE_MODE_HOLD``。
3. 调用 ``sd_init(QSPIx)``；检测到卡时返回 0。
4. 使用 ``sd_read_disk()`` / ``sd_write_disk()`` 访问卡，或通过 FatFs 磁盘
   I/O 层（``disk_initialize``、``disk_read``、``disk_write``）封装使用。

注意事项：

* 块大小固定为 512 字节（``MSD_BLOCKSIZE``）。
* ``sd_cs()`` 中片选硬编码为 QSPI CS0；如需其他 CS 线需修改该函数。
* 对 MMC / SD V1 / SD V2，``sector`` 为字节地址；对 SD V2HC 为块地址；
  驱动内部会进行换算。
* ``cnt`` 的类型为 ``uint8_t``，因此每次调用最多传输 255 个扇区。
* 该驱动为阻塞轮询方式（无 DMA 或中断路径），等待均为忙循环。
* QSPI 和引脚配置位于本组件之外。

参考测试用例：
``soc_test_cases/t0_core0/SPI/qspi3/spi_sdcard_fatfs``，使用
``MIDDLEWARE := FATFS SPI_SDCard``。
