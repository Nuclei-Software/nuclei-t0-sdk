.. _ctest_t0_cluster2_core0_xec_gen2_xec_gen21_xec_mac_loopback_auto_pad:

Xec_mac_loopback_auto_pad
=========================

Function description
--------------------

This demo shows the function of automatically pad 0 for less than 64 byte packet to send if enable CRCE bit in MAC_CTRL_REG.

Test result
-----------

At the end of the transfer, if the received packet size is 64 byte, print pass ,if not print fail.
