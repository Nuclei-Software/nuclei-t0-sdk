.. _ctest_t0_cluster2_core1_frtdec_qspi_xip2_frtdec_frtdec_aes_decrypt_data_only_zh:

Frtdec_aes_decrypt_data_only
============================

功能描述
--------------------

本示例演示使用 aes 算法进行 frtdec 操作，且仅数据访问采用解密模式：先通过普通模式使用 SPI 将密文写入 region 0，然后对该区域使能实时解密（on-the-fly decryption），最后通过 SPI_XIP 读出数据，并验证解密数据是否正确。

测试结果
-----------

如果解密数据与参考值一致，则打印 pass，否则打印 fail。

IO 连接信息
-------------------------

.. code-block:: text

    none
