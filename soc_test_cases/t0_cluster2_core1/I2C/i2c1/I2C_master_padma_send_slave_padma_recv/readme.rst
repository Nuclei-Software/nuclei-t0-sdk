.. _ctest_t0_cluster2_core1_i2c_i2c1_i2c_master_padma_send_slave_padma_recv:

I2C_master_padma_send_slave_padma_recv
======================================

Function description
--------------------

This demo shows the I2C1 master transmitting and I2C2 slave receiving in dma mode,and that provides a description of how to use DMA channel(1 to 4) from RAM to I2C1 tx data buffer, and then DMA Channel(1 to 4) is configured to transfer the contents of I2C2 tx data buffer stored in "source_address" to the reception buffer declared in RAM(destination_address).

Test result
-----------

If the data of I2C2 received is equal to I2C1 transmitted, print pass, if not print fail.

IO Connection information
-------------------------

.. code-block:: text

    Connect I2C1 SCL    to I2C2 SCL .
    Connect I2C1 SDA    to I2C2 SDA .
