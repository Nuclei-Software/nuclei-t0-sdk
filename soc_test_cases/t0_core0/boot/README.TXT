/*!
    \file  README.TXT
    \brief description of the t0_core0 boot program
    \version 2026-12-17, V1.0.0
*/
Function description:
    This program runs on t0_core0 after bootrom. It initializes LPDDR4
    (synced with the lpddr4_1600_t0_evb ctest), configures SDIO0/XUC0/USB_TOP
    clocks and pin mux through board init APIs, sets the cluster1 and cluster2
    boot addresses, and releases cluster2 from reset.

Test result:
    ddr init ok
    sdio iomux init ok
    cluster2 freq is 400M ok,
    cluster2 boot addr is 0xfb8080000

build cmd:
    make clean dasm bin upload SOC=t0_core0 DOWNLOAD=flashxip2
