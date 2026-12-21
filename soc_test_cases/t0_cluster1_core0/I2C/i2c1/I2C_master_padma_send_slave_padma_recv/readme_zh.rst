.. _ctest_t0_cluster1_core0_i2c_i2c1_i2c_master_padma_send_slave_padma_recv_zh:

I2C_master_padma_send_slave_padma_recv
======================================

功能描述
--------------------

本示例演示在 dma 模式下 I2C1 作为主机发送数据、I2C2 作为从机接收数据，并说明了如何使用 DMA 通道（1 到 4）将数据从 RAM 传输到 I2C1 的 tx 数据缓冲区，然后将 DMA 通道（1 到 4）配置为把存储在 "source_address" 中的 I2C2 tx 数据缓冲区内容传输到 RAM 中声明的接收缓冲区（destination_address）。

测试结果
-----------

如果 I2C2 接收到的数据与 I2C1 发送的数据相等，打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    连接 I2C1 SCL    到 I2C2 SCL 。
    连接 I2C1 SDA    到 I2C2 SDA 。
