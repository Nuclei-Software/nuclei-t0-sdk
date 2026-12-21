.. _ctest_t0_cluster1_core1_mdios_mdios0_interrupt_test:

interrupt_test
==============

Function description
--------------------

This example is verify the MDIO interface between MAC & PHY, MAC will be used as a MDIO master to read or write the PHY's register, first write PHY's register, then read out to compare the value with the original writed value.

Test result
-----------

If the data is same, then PASS, otherwise fail.
