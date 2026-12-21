.. _ctest_t0_cluster2_core1_cryp_cryp0_cryp_aes_gmac_dma_append:

Cryp_aes_gmac_dma_append
========================

Function description
--------------------

This demo shows the encrypt and decrypt using AES algorithm and selecting GCM mode, appending data using the CPU in polling mode. first encrypt plaintext to get Encrypt data, then use the decrypt the encrypt data to get decrypt data.

Test result
-----------

If the encryption data is same as the standard & the decryption result is same as the plaintext data, then print pass, if not print fail.

IO connection information
-------------------------

.. code-block:: text

    none
