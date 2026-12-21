.. _ctest_t0_cluster1_core0_mailbox_core0_ppi_mailbox_read_write_test:

Mailbox_read_write_test
=======================

Function description
--------------------

This demo shows that for host cpu, first get linkable mailbox and to link, then write command to mailbox in and wait kernel read out to compare, finally host read command writed by kernel and to compare.

Note
----

Need to kernel & host cpu running the same case in parallel, the program distinguish which is kernel or host according the core id to running program.

Test result
-----------

If the host cpu link to mailbox and the data read out from mailbox in/out is same with the data writed to mailbox by host/kernel, then print pass, if not print fail.

IO connection information
-------------------------

.. code-block:: text

    None
