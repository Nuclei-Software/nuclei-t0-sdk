.. _ctest_t0_cluster1_core0_lgpio_lgpio0_software_interrupt_zh:

software_interrupt
==================

功能描述
--------------------

将 LGPIO0 pin 0 配置为高电平中断操作，然后设置其软件中断标志。ISR 检查并清除该标志，禁用中断，并释放主循环。

测试结果
-----------

在处理完软件中断后，测试报告 pass。若中断未发生，当前代码会继续等待，而不会报告 fail。
