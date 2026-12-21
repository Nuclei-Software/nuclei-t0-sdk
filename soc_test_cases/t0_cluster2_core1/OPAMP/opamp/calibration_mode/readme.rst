.. _ctest_t0_cluster2_core1_opamp_opamp_calibration_mode:

calibration_mode
================

:Use: the opamp driver t0_opamp.h

Function description
--------------------

Opamp 1 self calibration is performed by the driver function OPAMP_CalConfig, with the user trim mode enabled the dichotomy sweep is applied on the n and p mosfet offset trim fields of the OTR register, the trim result is stored in OTR. The OTR value is printed before and after the calibration. Then the opamp is configured to PGA mode with gain 9 for normal operation.

Test result
-----------

The OTR value printed after the calibration is the trim offset pair of the n and p mosfets, the opamp works with the trimmed offset in PGA mode afterwards.

IO connection information
-------------------------

.. code-block:: text

    Opamp 1 vp input pad, opamp 1 output pad.
