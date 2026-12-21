.. _ctest_t0_cluster2_core1_udma_acc_udma0_m2m_lla_zh:

M2m_lla
=======

功能描述
--------------------

该示例演示链表（linked-list）功能：使能并配置链表后，在重复模式下完成最后一次传输后，将根据链表配置启动新的传输。

测试结果
-----------

通信完成后，如果目的 buffer 与最后一次的源数据一致，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    None
