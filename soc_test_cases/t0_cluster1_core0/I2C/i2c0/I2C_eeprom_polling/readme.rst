.. _ctest_t0_cluster1_core0_i2c_i2c0_i2c_eeprom_polling:

I2C_eeprom_polling
==================

Function description
--------------------

This demo shows the {per_inst} write to EEPROM, and then read from EEPROM(24LC04B) at the same address in cpu mode. {per_inst} writes a page of data(16 bytes) to the EEPROM, waitting for the standby state of the EEPROM, and then reads back the data from the same address and compares it.

Test result
-----------

if write to EEPROM data is same to read data form EEPROM, print pass, if not print fail.

IO Connection information
-------------------------

.. code-block:: text

    Connect I2C0 SCL    to EEPROM SCL .
    Connect I2C0 SDA    to EEPROM SDA .
    Connect GND         to EEPROM GND .
    Connect VCC         to EEPROM VCC .
