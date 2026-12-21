.. _ctest_t0_cluster2_core0_usart_usart3_transmitter_receiver_size_zh:

transmitter_receiver_size
=========================

功能描述：本示例展示 USART3 与 USART4 在普通模式下的发送。将 USART_RXTX_Size 配置为一个数值。当发送数据达到该值时，将产生 USART_RXTX_Size 标志，同时比较接收数据与发送数据。

测试结果：如果写入 USART3 TX 的数据与从 USART4 RX 读取的数据相同，并且写入 USART4 TX 的数据与从 USART3 RX 读取的数据相同，则打印 "pass"，否则打印 "fail"。

IO 连接信息：将 USART3 TX 连接到 USART4 RX，将 USART3 RX 连接到 USART4 TX
