.. _ctest_t0_cluster2_core0_advanced_timer_advanced_timer2_autotest_zh:

autotest
========

功能描述
--------------------

该示例将 ADVANCED_TIMER2 通道 1 配置为 PWM2 模式，并使能互补通道 1N 输出。通道 1N 信号回环至通道 2 和通道 4 用于输入捕获。

测试结果
-----------

测试读取通道 2 和通道 4 的捕获寄存器。当捕获值之差为 500 个定时器计数时打印 "pass"，否则打印 "fail"。

IO 连接信息
-------------------------

.. code-block:: text

    ADVANCED_TIMER2_CH1N -> ADVANCED_TIMER2_CH2 ADVANCED_TIMER2_CH1N -> ADVANCED_TIMER2_CH4
