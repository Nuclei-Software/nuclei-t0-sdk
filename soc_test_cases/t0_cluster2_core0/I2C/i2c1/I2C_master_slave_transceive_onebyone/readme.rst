.. _ctest_t0_cluster2_core0_i2c_i2c1_i2c_master_slave_transceive_onebyone:

I2C_master_slave_transceive_onebyone
====================================

Function description
--------------------

This demo shows the I2C1 master receiving and I2C2 slave transmitting in cpu mode.

Test result
-----------

If the data of I2C1 received is equal to I2C2 transmitted, print pass, if not print fail.

IO Connection information
-------------------------

.. code-block:: text

    Connect I2C1 SCL    to I2C2 SCL .
    Connect I2C1 SDA    to I2C2 SDA .
