.. _ctest_t0_cluster1_core1_iwdg_iwdg0_reset:

reset
=====

Function description
--------------------

On hart 0, the first run configures and starts IWDG0 without reloading it, causing a watchdog reset. After restart, the test checks and clears the IWDG reset flag.

Test result
-----------

Hart 0 reports pass when the reset flag is set after the watchdog reset and becomes clear after it is cleared. Other harts report pass only when the IWDG reset flag remains clear; otherwise, they report fail.
