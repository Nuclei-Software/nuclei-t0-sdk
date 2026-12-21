.. _ctest_t0_cluster1_core0_udma_acc_udma0_m2m_burst_zh:

M2m_burst
=========

功能描述
--------------------

该示例演示内存到内存模式下的突发传输（burst transfer）功能。源地址和目的地址自动递增，DMA 在普通模式下以突发传输方式工作。

测试结果
-----------

如果 DMA 写入 buffer 的数据与源数据一致，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    None
