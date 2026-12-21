.. _ctest_t0_cluster1_core0_comp_comp_hyst_test:

hyst_test
=========

:Use: the comp driver t0_comp.h

Function description
--------------------

Comparator 1 is configured with the positive input from COMP1_INP1 (muxed from the COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> pad, iomux 85) and the negative input from the 1/2 VREF bridge, no hysteresis, normal polarity. The comparator output is routed to the COMP_COMP_OUT_3 pad. Intended to be used with an external ramp input to observe the hysteresis window of the comparator.

Test result
-----------

Sweep the positive input pad with a ramp voltage and observe the comparator output toggling on the COMP_COMP_OUT_3 pad.

IO connection information
-------------------------

.. code-block:: text

    COMP1_INP1_OPAMP1_VINP0_ADC_INP<31> input pad (iomux 85), COMP_COMP_OUT_3 output pad.
