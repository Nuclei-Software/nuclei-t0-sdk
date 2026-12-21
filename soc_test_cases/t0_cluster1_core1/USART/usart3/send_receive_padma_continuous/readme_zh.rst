.. _ctest_t0_cluster1_core1_usart_usart3_send_receive_padma_continuous_zh:

send_receive_padma_continuous
=============================

功能描述：将 USART3 TX 和 USART4 RX 配置为连续 PA-DMA 操作。测试等待 TX 和 RX DMA 完成中断均至少发生三次，然后停止连续操作。

测试结果：将接收数据与发送数据比较一次。若数据匹配则报告 pass；否则测试报告 fail。
