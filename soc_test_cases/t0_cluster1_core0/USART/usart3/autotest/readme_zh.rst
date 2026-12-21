.. _ctest_t0_cluster1_core0_usart_usart3_autotest_zh:

autotest
========

功能描述：本示例为 cpu_send_cpu_receive，使用同一组 USART 进行测试，并配置和连接该组的 RX 与 TX。

测试结果：本示例展示 USART3 在 9 位模式下的自动测试。如果写入 USART3 TX 的数据与从 USART3 RX 读取的数据相同，则打印 "pass"，否则打印 "fail"。

IO 连接信息：将 USART3 TX 连接到 USART3 RX。
