.. _ctest_t0_cluster1_core1_iwdg_iwdg0_reset_zh:

reset
=====

功能描述
--------------------

在 hart 0 上，首次运行配置并启动 IWDG0 而不进行重载，从而触发看门狗复位。重启后，测试检查并清除 IWDG 复位标志。

测试结果
-----------

当看门狗复位后复位标志置位、且清除后该标志变为清零时，hart 0 报告 pass。其他 hart 仅当 IWDG 复位标志保持清零时报告 pass，否则报告 fail。
