.. _ctest_t0_core0_pcrc_pcrc0_crc16_zh:

Crc16
=====

功能描述
--------------------

该测试将 PCRC0 配置为对 63 字节测试数据数组计算 16 位 CRC 值。依次运行 CRC16-IBM、CRC16-MAXIM、CRC16-USB、CRC16-MODBUS、CRC16-CCITT、CRC16-CCITT-FALSE、CRC16-X25、CRC16-XMODEM 和 CRC16-DNP 变体，每个变体使用各自的初始值、输入/输出反转和结果异或配置。对于每个变体，测试检查 IDR 寄存器复位值为 0xFFFF，将硬件结果与软件参考 ``pcrc_checksum16`` 比较，并把 IDR 值写回作为 INIT 值，检查硬件是否能复现结果。

测试结果
-----------

测试打印每个变体的计算值和参考值。若所有硬件结果均与软件参考及基于 IDR 的重新计算结果一致则报告 pass，否则报告 fail。
