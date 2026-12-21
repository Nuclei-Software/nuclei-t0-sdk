.. _ctest_t0_cluster1_core1_usart_usart3_receiver_overflow_int_zh:

receiver_overflow_int
=====================

功能描述：本示例展示 USART3 与 USART4 在溢出中断模式下的发送。要触发接收溢出中断，需要将中断配置为溢出模式。除了以忙等待方式发送外，还可以连续发送数据以使接收数据溢出。

测试结果：如果 USART4 的溢出中断处理函数执行两次（随后禁用中断），则打印 "pass"，否则打印 "fail"。

IO 连接信息：将 USART3 TX 连接到 USART4 RX，将 USART3 RX 连接到 USART4 TX
