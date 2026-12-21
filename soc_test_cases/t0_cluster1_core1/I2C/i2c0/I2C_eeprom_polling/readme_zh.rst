.. _ctest_t0_cluster1_core1_i2c_i2c0_i2c_eeprom_polling_zh:

I2C_eeprom_polling
==================

功能描述
--------------------

本示例演示 {per_inst} 在 cpu 模式下向 EEPROM 写入数据，然后从 EEPROM(24LC04B) 的同一地址读取数据。{per_inst} 向 EEPROM 写入一页数据（16 字节），等待 EEPROM 进入待机状态，然后从同一地址读回数据并进行比较。

测试结果
-----------

如果写入 EEPROM 的数据与从 EEPROM 读出的数据相同，打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    连接 I2C0 SCL    到 EEPROM SCL 。
    连接 I2C0 SDA    到 EEPROM SDA 。
    连接 GND         到 EEPROM GND 。
    连接 VCC         到 EEPROM VCC 。
