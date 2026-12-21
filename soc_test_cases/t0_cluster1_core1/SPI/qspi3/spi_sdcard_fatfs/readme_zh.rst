.. _ctest_t0_cluster1_core1_spi_qspi3_spi_sdcard_fatfs_zh:

spi_sdcard_fatfs
================

功能描述
--------------------

该示例用于测试 SPI 对 sdcard 的写入/读取以及挂载 fatfs 测试。

测试结果
-----------

如果终端显示预期的打印信息，并且文件成功复制为文件名 cp.txt，则视为执行成功，否则失败。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI3SCK 连接到 sdcard CLK。
    将 QSPI3CS 连接到 sdcard CS。
    将 QSPI3DQ0 连接到 sdcard MOSI。
    将 QSPI3DQ1 连接到 sdcard MISO。
