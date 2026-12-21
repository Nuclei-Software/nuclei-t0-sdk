.. _ctest_t0_cluster2_core0_usart_usart3_multiprocessor_zh:

multiprocessor
==============

功能描述：将 USART3 和 USART4 配置为 9 位多处理器通信。USART4 使用地址标记唤醒，7 位地址为 0x02。USART3 发送十个 9 位值，其中第一个为地址帧 0x102。

测试结果：当最先接收到的三个值分别为 0x102、0x11 和 0x22 时，当前测试报告 pass；否则报告 fail。
