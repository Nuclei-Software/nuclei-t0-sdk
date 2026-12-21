.. _ctest_t0_cluster2_core1_udma_acc_udma0_m2m_repeat_mode_zh:

M2m_repeat_mode
===============

功能描述
--------------------

该示例演示内存到内存重复模式（repeat mode）下的 DMA 通信，源内存和目的内存随数据搬运采用递增地址模式。但是每次传输时，源和目的的起始地址是固定的。

测试结果
-----------

通信完成后统计次数，如果目的 buffer 与源数据一致，且重复次数等于设定的次数，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    None
