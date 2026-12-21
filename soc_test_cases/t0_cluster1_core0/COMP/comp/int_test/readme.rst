.. _ctest_t0_cluster1_core0_comp_comp_int_test:

int_test
========

:Use: the comp driver t0_comp.h

Function description
--------------------

Comparator 1 is configured with the positive input from COMP1_INP1 and the negative input from the 1/2 VREF bridge, with the comparator output interrupt enabled (CR.ITEN). The interrupt is registered on the ECLIC with level trigger, the handler prints the status register SR on every comparator output event.

Test result
-----------

Sweep the COMP1_INP1 input voltage across 1/2 VREF, the interrupt service routine prints the SR register value on every output level change.

IO connection information
-------------------------

.. code-block:: text

    COMP1_INP1 input pad.
