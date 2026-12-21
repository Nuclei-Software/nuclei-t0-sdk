.. _ctest_t0_cluster2_core0_frtdec_qspi_xip2_frtdec_frtdec_aes_decrypt_data_only:

Frtdec_aes_decrypt_data_only
============================

Function description
--------------------

This demo shows the frtdec operation with aes algorithm, and only data accesses are decrypted mode, the ciphertext writed to region 0 by SPI using normal mode, then enable this region on-the-fly-decryption, finally read out data by SPI_XIP, finally verify the decryption data is correct or not.

Test result
-----------

if the decryption data is same as the reference, then print pass, if not print fail.

IO connection information
-------------------------

.. code-block:: text

    none
