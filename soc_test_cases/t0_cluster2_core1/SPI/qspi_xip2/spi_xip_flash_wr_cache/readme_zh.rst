.. _ctest_t0_cluster2_core1_spi_qspi_xip2_spi_xip_flash_wr_cache_zh:

spi_xip_flash_wr_cache
======================

功能描述
--------------------

该示例用于测试 SPI_XIP 在 xip 模式下对 flash 模型的擦除/写入/读取。

测试结果
-----------

测试结果通过 USART 打印输出 PASS/FAIL/TODO。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI_XIP2SCK 连接到 Flash SCK。
    将 QSPI_XIP2CS 连接到 Flash CS。
    将 QSPI_XIP2DQ0 连接到 Flash DQ0。
    将 QSPI_XIP2DQ1 连接到 Flash DQ1。
    将 QSPI_XIP2DQ2 连接到 Flash DQ2。
    将 QSPI_XIP2DQ3 连接到 Flash DQ3。
