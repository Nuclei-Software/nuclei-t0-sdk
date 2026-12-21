.. _ctest_t0_cluster2_core0_opamp_opamp_pga_invert_mode:

PGA_invert_mode
===============

:Use: the opamp driver t0_opamp.h

Function description
--------------------

Opamp 1 works in PGA inverting configuration (VM_SEL = 0x2, PGA_GAIN = 0), the positive input is selected from the external vp pad via the OPAMP1_VP register, then the opamp is enabled.

Test result
-----------

Sweep the vp input pad voltage and observe the inverting opamp output on the output pad.

IO connection information
-------------------------

.. code-block:: text

    Opamp 1 vp input pad, opamp 1 output pad.
