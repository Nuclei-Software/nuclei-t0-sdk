.. _ctest_t0_cluster1_core1_udma_acc_udma0_m2m_continue_mode_zh:

M2m_continue_mode
=================

功能描述
--------------------

该示例演示内存到内存连续模式（continue mode）下的 DMA 通信，源内存和目的内存均采用递增地址模式。

测试结果
-----------

通信完成后统计次数，如果目的 buffer 与源数据一致，且完成次数达到 100 次，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    None
