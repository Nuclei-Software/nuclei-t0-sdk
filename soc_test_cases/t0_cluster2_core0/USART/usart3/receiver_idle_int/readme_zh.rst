.. _ctest_t0_cluster2_core0_usart_usart3_receiver_idle_int_zh:

receiver_idle_int
=================

功能描述：将 USART4 配置为接收器空闲中断。USART3 发送一个字节 0xA5。

测试结果：当 USART4 的空闲中断处理函数已执行两次并禁用该中断后，测试报告 pass。否则继续等待。
