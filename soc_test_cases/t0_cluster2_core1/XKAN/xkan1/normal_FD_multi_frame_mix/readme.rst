.. _ctest_t0_cluster2_core1_xkan_xkan1_normal_fd_multi_frame_mix:

normal_FD_multi_frame_mix
=========================

Function description
--------------------

This demo shows the {per_inst} communication with {per1_inst} through CAN2.0A and CAN2.0B data frame protocol in normal mode via mix mode. and then compares the consistency of the sent and received data.

Test result
-----------

If the sent and received data are equal, print pass, if not print fail.

IO Connection information
-------------------------

.. code-block:: text

    |----------------|   |-------------------|   |-------------------|   |---------------|
    |             TX <---> TX           CANH <--->CANH            TX <---> TX            |
    |      XKAN1     |   |     XKAN1_phy     |   |     XKAN2_phy     |   |      XKAN2    |
    |             RX <---> RX           CANL <--->CANL            RX <---> RX            |
    |----------------|   |-------------------|   |-------------------|   |---------------|
