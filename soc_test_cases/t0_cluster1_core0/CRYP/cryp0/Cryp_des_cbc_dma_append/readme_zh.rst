.. _ctest_t0_cluster1_core0_cryp_cryp0_cryp_des_cbc_dma_append_zh:

Cryp_des_cbc_dma_append
=======================

功能描述
--------------------

本示例演示使用 DES 或 TDES 算法并选择 CBC 模式进行加密与解密，采用 DMA 模式追加数据。首先对明文进行加密得到密文数据，然后对密文数据进行解密得到解密数据。

测试结果
-----------

如果加密数据与标准值一致，且解密结果与明文数据一致，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    none
