.. _ctest_t0_cluster1_core0_lgpio_lgpio0_irq_status_interrupt_zh:

irq_status_interrupt
====================

功能描述
--------------------

将 LGPIO0 pin 0 配置为高电平硬件中断输入。ISR 校验 LGPIO_GetIRQStatus() 返回的聚合状态，清除引脚中断标志，禁用中断，并释放主循环。

测试结果
-----------

在观察到并处理预期 IRQ 状态后，测试报告 pass。若中断未发生，当前代码会继续等待，而不会报告 fail。
