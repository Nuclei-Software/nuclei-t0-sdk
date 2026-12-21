.. _ctest_t0_cluster2_core0_usart_usart3_synchronous_zh:

synchronous
===========

功能描述：将 USART3 配置为同步主机，QSPI6 配置为从机，波特率 115200，8 个数据位，无校验，1 个停止位。通过轮询将 11 个字节从 USART3 TX 传输到 QSPI6 RX，并将 11 个字节从 QSPI6 TX 传输到 USART3 RX。

测试结果：仅当两个接收缓冲区分别与对向发送的数据匹配时，测试报告 pass；否则报告 fail。
