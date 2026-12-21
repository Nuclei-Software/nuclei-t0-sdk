.. _ctest_t0_cluster2_core1_usart_usart3_transmitter_receiver_9bit_zh:

transmitter_receiver_9bit
=========================

功能描述：按照连接方式连接两组 USART，将字长配置为 9 位，通过 USART3_TX 发送数据，USART4_RX 接收数据并将其存入 USART4_buffer。同样，USART4_TX 发送数据，USART3_RX 接收数据并将其存入 USART3_buffer。

测试结果：如果写入 USART3 TX 的数据与从 USART4 RX 读取的数据相同，并且写入 USART4 TX 的数据与从 USART3 RX 读取的数据相同，则打印 "pass"，否则打印 "fail"。

IO 连接信息：将 USART3 TX 连接到 USART4 RX，将 USART3 RX 连接到 USART4 TX
