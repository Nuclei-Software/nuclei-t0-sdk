.. _ctest_t0_cluster2_core1_usart_usart3_half_duplex_zh:

half_duplex
===========

功能描述：本示例展示 USART3 与 USART4 在半双工模式下的工作。

测试结果：如果写入 USART3 TX 的数据与从 USART4 RX 读取的数据相同，并且写入 USART4 TX 的数据与从 USART3 RX 读取的数据相同，则打印 "pass"，否则打印 "fail"。

注意：USART 可配置为遵循单线半双工协议。在单线半双工模式下，TX 和 RX 引脚在内部相连。半双工与全双工通信之间的选择由 USART_SETUP 中的控制位 HDSEL 决定。

IO 连接信息：将 USART3_Tx 连接到 USART4_Tx
