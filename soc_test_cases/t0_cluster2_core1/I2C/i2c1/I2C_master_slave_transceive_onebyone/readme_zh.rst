.. _ctest_t0_cluster2_core1_i2c_i2c1_i2c_master_slave_transceive_onebyone_zh:

I2C_master_slave_transceive_onebyone
====================================

功能描述
--------------------

本示例演示在 cpu 模式下 I2C1 作为主机接收数据、I2C2 作为从机发送数据。

测试结果
-----------

如果 I2C1 接收到的数据与 I2C2 发送的数据相等，打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    连接 I2C1 SCL    到 I2C2 SCL 。
    连接 I2C1 SDA    到 I2C2 SDA 。
