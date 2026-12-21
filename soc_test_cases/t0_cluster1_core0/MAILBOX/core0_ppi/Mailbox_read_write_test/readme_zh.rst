.. _ctest_t0_cluster1_core0_mailbox_core0_ppi_mailbox_read_write_test_zh:

Mailbox_read_write_test
=======================

功能描述
--------------------

本示例演示如下流程：主机 cpu 首先获取可链接的 mailbox 并建立链接，然后向 mailbox in 写入命令并等待内核读出后比较，最后由主机读取内核写入的命令并比较。

注意
----

需要内核与主机 cpu 并行运行同一个用例，程序根据运行程序的 core id 区分是内核还是主机。

测试结果
-----------

若主机 cpu 成功链接到 mailbox，且从 mailbox in/out 读出的数据与主机/内核写入 mailbox 的数据相同，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    无
