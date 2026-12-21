.. _ctest_t0_cluster2_core1_xec_gen2_xec_gen21_xec_mac_loopback_cmb:

Xec_mac_loopback_cmb
====================

Function description
--------------------

This demo shows the function of Command Word Management(cmb), cmb is used to upload the TPD consumer index into the host memory by DMAW operation, so the software driver don't need to polling the tpd_cons_idx by APB, it can get the value in the host memory directly.

Test result
-----------

every one packet be DMAR to host memory, the CMB will upload the TPD consumer index into CMB_BASE_ADDR by CMB DMAW, if it is, print pass, if not print fail.
