.. _ctest_t0_core0_sai_sai0_sai0a_master_tx_int_sai0b_slave_rx_int_zh:

sai0a_master_tx_int_sai0b_slave_rx_int
======================================

功能描述
--------------------

该测试将 SAI0 SAI2 A 配置为主机发送，SAI1 B 配置为从机接收，采用标准格式。两个模块均使用 8 位数据，每帧 2 个时隙，缓冲区大小为 16 字节。发送数据在启动前预先加载到 FIFO。使能 SAI FIFO 频率中断和上溢/下溢中断，接收 ISR 逐字节读取数据。

测试结果
-----------

接收缓冲区从第一个 ``0x12`` 值开始对齐，并与对应的发送数据比较。数据一致则报告 pass，否则报告 fail。
