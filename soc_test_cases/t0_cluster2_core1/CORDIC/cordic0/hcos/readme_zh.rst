.. _ctest_t0_cluster2_core1_cordic_cordic0_hcos_zh:

hcos
====

功能描述
--------------------

该测试将 CORDIC0 配置为双曲余弦函数，迭代 24 次，scale 为 1，每次计算输入 1 个字，输出 2 个字。

测试结果
-----------

该测试以 ``1e-5`` 的容差验证 ``exp(2 * x)`` 与 ``2 * (cosh(x) + sinh(x))``，若所有结果都在容差范围内则报告 pass，否则报告 fail。
