.. _ctest_t0_cluster2_core0_rtc_rtc0_timetamep_pad_check:

timetamep_pad_check
===================

Example Name: Tamper-Triggered RTC Timestamp Check

Test Purpose
------------

Verify whether RTC0 captures the current counter value when a tamper event is detected, and whether the counter and the timestamp can be read and compared through the timestamp interrupt.

Wiring Requirements
-------------------

This example configures the pin multiplexing of TAMP_IN_0 and TAMP_OUT_0. Connect the tamper input/output following the board schematic. If an anti-tamper closed loop is used, TAMP_OUT_0 can be connected to TAMP_IN_0 and the tamper event can be created by opening the loop. Confirm the actual pin mapping and the electrical conditions.

Test Steps
----------

.. code-block:: text

    1. Run the program. The RTC counter starts counting from 0x100, and active tamper,
       filtering and the tamper timestamp are configured.
    2. After confirming that the closed loop is connected properly, open the tamper loop
       or apply an input trigger signal that matches the configuration.
    3. Observe the status printed by the timestamp interrupt, the RTC counter value and
       the captured timestamp value.

Expected Result
---------------

The tamper event triggers the timestamp interrupt. Once the counter value comparison in the interrupt handler is satisfied, the program calls simulation_pass().

Notes
-----

The test result depends on the tamper event actually reaching the input. If only the timestamp function is to be verified without a closed loop, drive the correct tamper input pin directly with a signal source.
