.. _ctest_t0_cluster2_core0_cordic_cordic0_arctn_zh:

arctn
=====

功能描述
--------------------

该测试将 CORDIC0 配置为反正切函数，迭代 12 次，scale 为 0，每次计算输入 1 个 Q1.31 字，输出 1 个 Q1.31 字。

测试结果
-----------

该测试将 15 个结果与 ``atan(x) / pi`` 进行比较，若每个结果都在 2^-11 的容差范围内则报告 pass，否则报告 fail。
