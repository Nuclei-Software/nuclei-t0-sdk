.. _ctest_t0_cluster2_core1_i2c_i3c0_i3c_eeprom_polling_zh:

I3C_eeprom_polling
==================

本示例演示在主机模式下对 Eeprom(24LC04B) 进行 I2C 读写。如果写入 eeprom 的数据与从 eeprom 读出的数据相同，printf pass，否则 printf fail。

连接 I3C0 SCL    到 Eeprom SCL 。 连接 I3C0 SDA    到 Eeprom SDA 。 连接 GND         到 Eeprom GND 。 连接 VCC         到 Eeprom VCC 。
