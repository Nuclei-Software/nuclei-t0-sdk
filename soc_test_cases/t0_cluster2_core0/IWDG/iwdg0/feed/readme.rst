.. _ctest_t0_cluster2_core0_iwdg_iwdg0_feed:

feed
====

Function description
--------------------

This demo shows how to reload the IWDG counter at regulate period. Configure wiwdgkr register to write 0x5555 to enable iwdg\_ PR and iwdg\_ Access authority of RLR register, configure iwdgpr for pre frequency division, configure the loaded value of RLR register, write 0xaaaa to load Kr register, and then write 0xcccc to start.

Test result
-----------

Feed the dog 5 times in a row,if success printf pass,if not system reset.
