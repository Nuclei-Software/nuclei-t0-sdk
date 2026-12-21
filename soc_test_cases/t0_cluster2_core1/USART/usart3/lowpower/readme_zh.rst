.. _ctest_t0_cluster2_core1_usart_usart3_lowpower_zh:

lowpower
========

功能描述：将 USART4 配置为低功耗地址唤醒，地址为 0x02。在 USART3 发送 9 位地址标记数据后，唤醒中断会释放主循环。

测试结果：测试检查唤醒标志以及最先接收到的三个 9 位值。若数值匹配则报告 pass，否则报告 fail。
