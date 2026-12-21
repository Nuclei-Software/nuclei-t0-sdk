.. _ctest_t0_cluster2_core0_spi_qspi3_spi_psram_zh:

spi_psram
=========

功能描述
--------------------

该示例用于测试 SPI 在 spi 或 xip 模式下对 psram 模型的写入/读取。

测试结果
-----------

测试结果通过 USART 打印输出 PASS/FAIL/TODO。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI3SCK 连接到 psram SCK。
    将 QSPI3CS 连接到 psram CS。
    将 QSPI3DQ0 连接到 psram DQ0。
    将 QSPI3DQ1 连接到 psram DQ1。
