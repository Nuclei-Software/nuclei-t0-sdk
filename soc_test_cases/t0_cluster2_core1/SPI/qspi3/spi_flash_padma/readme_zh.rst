.. _ctest_t0_cluster2_core1_spi_qspi3_spi_flash_padma_zh:

spi_flash_padma
===============

功能描述
--------------------

该示例用于测试 SPI 在 1/2/4 线模式下对 flash 模型的擦除/写入/读取。

测试结果
-----------

测试结果通过 USART 打印输出 PASS/FAIL/TODO。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI3SCK 连接到 Flash SCK。
    将 QSPI3CS 连接到 Flash CS。
    将 QSPI3DQ0 连接到 Flash DQ0。
    将 QSPI3DQ1 连接到 Flash DQ1。
    将 QSPI3DQ2 连接到 Flash DQ2。
    将 QSPI3DQ3 连接到 Flash DQ3。
