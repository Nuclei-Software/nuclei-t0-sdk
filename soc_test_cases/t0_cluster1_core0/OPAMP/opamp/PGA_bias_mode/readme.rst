.. _ctest_t0_cluster1_core0_opamp_opamp_pga_bias_mode:

PGA_bias_mode
=============

:Use: the opamp driver t0_opamp.h

Function description
--------------------

Opamp 1 works in PGA mode (VM_SEL = 0x2) with the internal bias network and no extra gain (PGA_GAIN = 0). The positive input is selected from the external vp pad via the OPAMP1_VP register, then the opamp is enabled.

Test result
-----------

Sweep the vp input pad voltage and observe the opamp output of the internal bias network configuration.

IO connection information
-------------------------

.. code-block:: text

    Opamp 1 vp input pad, opamp 1 output pad.
