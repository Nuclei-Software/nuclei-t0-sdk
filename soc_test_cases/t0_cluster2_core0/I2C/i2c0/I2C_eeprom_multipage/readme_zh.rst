.. _ctest_t0_cluster2_core0_i2c_i2c0_i2c_eeprom_multipage_zh:

I2C_eeprom_multipage
====================

功能描述
--------------------

本示例演示 {per_inst} 在 cpu 模式下对 EEPROM（24LC32A，4 Kbyte，32 字节页）进行多页写入与连续读取。{per_inst} 调用 ``eeprom_buffer_write`` 将任意长度的数据按页写入 EEPROM，等待 EEPROM 进入待机状态，然后调用 ``eeprom_buffer_read`` 从同一地址范围连续读回数据并进行比较。

为覆盖非对齐起始地址、跨页、跨越内部块边界（0x03FF -> 0x0400）以及器件最后一页等场景，依次验证以下地址范围：

- 0x0000，128 字节（4 个整页）
- 0x0013，100 字节（从页内起始）
- 0x03F1，255 字节（跨越 0x03FF -> 0x0400 块边界）
- 0x0FC0，64 字节（4 Kbyte 器件的最高地址字节）

测试结果
-----------

如果写入 EEPROM 的每个字节都与从 EEPROM 读回的字节一致，打印 ``24LC32A multi-page test passed``，否则打印 ``24LC32A multi-page test failed``。

IO 连接信息
-------------------------

.. code-block:: text

    连接 I2C0 SCL    到 EEPROM SCL 。
    连接 I2C0 SDA    到 EEPROM SDA 。
    连接 GND         到 EEPROM GND 。
    连接 VCC         到 EEPROM VCC 。
