.. _ctest_t0_cluster1_core0_usart_usart3_transmitter_receiver_int_zh:

transmitter_receiver_int
========================

功能描述：将 USART3 和 USART4 的 TX watermark depth 配置为 1，RX watermark depth 配置为 0。TX 中断填充发送 FIFO，RX 中断在每个方向收集八个字节。

测试结果：仅当两个接收缓冲区分别与对向发送的数据匹配时，测试报告 pass；否则报告 fail。
