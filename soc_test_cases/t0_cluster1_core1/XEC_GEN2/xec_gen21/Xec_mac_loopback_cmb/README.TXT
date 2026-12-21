/*!
    \file  README.TXT
    \brief description of the XEC Send and receive in mac loopback mode
    \version 2022-09-29, V1.0.0
*/

Function description:
    This demo shows the function of Command Word Management(cmb), cmb is used to upload the TPD consumer index into the host memory by DMAW
operation, so the software driver don't need to polling the tpd_cons_idx by APB, it can get the value in the host memory directly. 
Test result:
    every one packet be DMAR to host memory, the CMB will upload the TPD consumer index into CMB_BASE_ADDR by CMB DMAW, if it is,
print pass, if not print fail.