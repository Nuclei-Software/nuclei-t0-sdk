.. _ctest_t0_cluster2_core1_usart_usart3_hw_flow_ctl_zh:

hw_flow_ctl
===========

功能描述：本示例展示 USART3 与 USART4 在硬件流控模式下的工作。当 CTSE=1 时，一旦 CTS 输入发生翻转，硬件会自动置位状态位（CTS_RISE_FLAG 和 CTS_FALL_FLAG）。该状态位指示接收方何时准备好或未准备好进行通信。

测试结果：如果写入 USART3 TX 的数据与从 USART4 RX 读取的数据相同，并且写入 USART4 TX 的数据与从 USART3 RX 读取的数据相同，则打印 "pass"，否则打印 "fail"。

IO 连接信息：将 USART3 TX 连接到 USART4 RX，将 USART3 RX 连接到 USART4 TX，将 USART3 CTS 连接到 USART4 RTS，将 USART3 RTS 连接到 USART4 CTS
