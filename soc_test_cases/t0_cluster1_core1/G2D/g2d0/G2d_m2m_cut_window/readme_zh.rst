.. _ctest_t0_cluster1_core1_g2d_g2d0_g2d_m2m_cut_window_zh:

G2d_m2m_cut_window
==================

功能描述
--------------------

本演示展示如何将数据从内存传输到内存（M2M），需要将输入和输出配置为相同的帧格式：RGB565、RGB888、ARGB8888、ARGB1555、ARGB444。只需将源数据与 M2M 模式下带裁剪窗口（cut window）的程序运行结果进行比较。

测试结果
-----------

如果源数据与运行结果一致，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    none
