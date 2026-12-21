.. _ctest_t0_cluster1_core1_usart_usart3_lin_send_receive_zh:

lin_send_receive
================

功能描述：将 USART3 和 USART4 配置为 LIN 工作模式，波特率 115200，8 个数据位，无校验，2 个停止位。USART3 发送间隔场（break）、0x55 同步字节、受保护标识符、八个数据字节以及校验和。USART4 通过接收中断解析该帧。

测试结果：当校验和以及接收到的全部八个数据字节与发送帧匹配时，测试报告 pass；否则报告 fail。
