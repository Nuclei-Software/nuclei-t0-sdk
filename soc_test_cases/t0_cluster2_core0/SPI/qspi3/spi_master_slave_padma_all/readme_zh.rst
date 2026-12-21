.. _ctest_t0_cluster2_core0_spi_qspi3_spi_master_slave_padma_all_zh:

spi_master_slave_padma_all
==========================

功能描述
--------------------

该示例展示在 UDMA 模式下主机发送从机接收以及主机接收从机发送数据。

测试结果
-----------

如果接收数据与发送数据相等，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    将 QSPI3 SCK 连接到 QSPI4 SCK。
    将 QSPI3 CS 连接到 QSPI4 CS。
    将 QSPI3 DQ0 连接到 QSPI4 DQ0。
    将 QSPI3 DQ1 连接到 QSPI4 DQ1。
