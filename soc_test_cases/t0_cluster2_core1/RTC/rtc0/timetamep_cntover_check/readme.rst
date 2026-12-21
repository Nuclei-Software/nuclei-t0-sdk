.. _ctest_t0_cluster2_core1_rtc_rtc0_timetamep_cntover_check:

timetamep_cntover_check
=======================

Example Name: RTC Counter Overflow and Tamper Timestamp Check

Test Purpose
------------

Verify the overflow interrupt when the RTC counter is close to overflow, and verify the timestamp value captured by the tamper event. The interrupt routine compares the current RTC counter value with the captured timestamp second count.

Wiring Requirements
-------------------

Following the board schematic, connect the tamper trigger signal to the tamper channel input configured by this example. Confirm that the input pin multiplexing, the signal level and the common ground meet the requirements. The code does not explicitly configure the tamper pin IOMUX in this example.

Test Steps
----------

.. code-block:: text

    1. Start the program. The example sets the RTC counter to an initial value close to
       the upper limit and enables the overflow interrupt.
    2. While the counter is running, apply a trigger signal that matches the
       configuration to the tamper input.
    3. Wait for the RTC overflow interrupt and check the status, counter value and
       timestamp value printed on the serial port.

Expected Result
---------------

The interrupt is entered after the counter overflows. When the counter value compared in the interrupt equals the timestamp value, the program leaves the waiting state and calls simulation_pass().

Notes
-----

The test duration depends on the RTC clock and the prescaler. Confirm the tamper channel input conditions in the chip manual; if the event does not occur, first check the channel pin and the trigger signal.
