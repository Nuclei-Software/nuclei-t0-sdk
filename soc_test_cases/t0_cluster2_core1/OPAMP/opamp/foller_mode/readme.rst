.. _ctest_t0_cluster2_core1_opamp_opamp_foller_mode:

foller_mode
===========

:Use: the opamp driver t0_opamp.h

Function description
--------------------

Opamp 1 works in follower mode (VM_SEL = 0x3, the inverting input is connected to the opamp output internally), no gain network. The positive input is selected from the external vp pad via the OPAMP1_VP register, then the opamp is enabled. The vref must be powered up and trimmed before the opamp bias is valid.

Test result
-----------

Sweep the vp input pad voltage and observe the opamp output following the input with the gain of 1.

IO connection information
-------------------------

.. code-block:: text

    Opamp 1 vp input pad, opamp 1 output pad.
