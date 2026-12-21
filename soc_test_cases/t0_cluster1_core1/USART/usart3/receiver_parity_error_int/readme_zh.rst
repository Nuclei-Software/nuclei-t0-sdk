.. _ctest_t0_cluster1_core1_usart_usart3_receiver_parity_error_int_zh:

receiver_parity_error_int
=========================

功能描述：将 USART3 配置为偶校验，将 USART4 配置为奇校验。USART3 发送十个字节，从而触发 USART4 的奇偶校验错误中断。

测试结果：当 USART4 的奇偶校验错误中断处理函数已执行十次并禁用该中断后，测试报告 pass。否则继续等待。
