.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_xec_mac_loopback_broadcast_addr:

Xec_mac_loopback_broadcast_addr
===============================

Function description
--------------------

This demo shows the function of Broadcast address filter, send 3 packets including Broadcast address, unicast address and multicast address, only the packet with Broadcast address can successfully received and forwarded to the host memory, the packet with unicast address is confirmed to the packet with error destination address, the packet with multicast address is received but not forwarded to the host memory.

Test result
-----------

At the end of the transfer, only the packet with Broadcast address can successfully received and forwarded to the host memory, if it is, print pass ,if not print fail.
