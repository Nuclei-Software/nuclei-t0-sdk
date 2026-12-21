.. _ctest_t0_cluster1_core0_lgpio_lgpio0_autotest_zh:

autotest
========

功能描述
--------------------

本示例演示 LGPIO 自动测试。配置两个 gpio_pins：LGPO_PIN0 作为输入，LGPO_PIN1 作为输出，并按 IO 连接信息进行连接。

测试结果
-----------

通过向 LGPIO1 的输出端口写入数据并从 LGPIO0 的输入端口读取数据来进行判断：若输出 IO 与输入 IO 相同则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    将 LGPIO0_0 连接到 LGPIO0_1
