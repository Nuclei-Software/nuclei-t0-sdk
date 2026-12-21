.. _ctest_t0_cluster2_core0_opamp_opamp_pga_mode:

PGA_mode
========

:Use: the opamp driver t0_opamp.h

Function description
--------------------

Opamp 1 works in PGA mode (VM_SEL = 0x2, the internal programmable gain feedback network is used) with the gain setting 9 (PGA_GAIN = 0x9). The positive input is selected from the external vp pad via the OPAMP1_VP register, then the opamp is enabled.

Test result
-----------

Sweep the vp input pad voltage and observe the opamp output amplified by the programmed gain.

IO connection information
-------------------------

.. code-block:: text

    Opamp 1 vp input pad, opamp 1 output pad.
