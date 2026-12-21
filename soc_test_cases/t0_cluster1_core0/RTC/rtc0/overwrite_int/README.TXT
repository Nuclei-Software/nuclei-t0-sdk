/*!
    \file  README.TXT
    \brief description of the RTC overflow-interrupt test
    \version 2021-6-1, V1.0.1
*/
Function description:
    Configure RTC0 near the counter limit and enable the counter-overflow
    interrupt.
Test result:
    The test reports pass after the overflow interrupt occurs. If the interrupt
    is not generated, the current code continues waiting and does not report
    fail.
