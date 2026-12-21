.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_xec_mac_loopback_hash_table:

Xec_mac_loopback_hash_table
===========================

Function description
--------------------

This example provides a description of how to use XEC Send ethernet frame and receive ethernet frame ,this case is in mac loopcak mode. and enable hash table to filter the received packets, only the MAC destination address which hit hash table can successfully receive, otherwise, the MAC_RX_ADDR_ERR register will counter the packets with error destination address.

Test result
-----------

only the MAC destination address which hit hash table successfully be received, and a comparison between the source and destination buffers is done to check that all data have been correctly transferred. If yes print pass ,if not printf fail.
