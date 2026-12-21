/*!
    \file  README.TXT
    \brief description of the LGPIO hardware-interrupt test
    \version 2021-5-26, V1.0.1
*/
Function description:
    Configure LGPIO0 pin 0 as a high-level hardware interrupt input. The ISR
    checks the pin interrupt status, clears the flag, disables the interrupt,
    and releases the main loop.
Test result:
    The test reports pass after the expected interrupt is handled. If the
    interrupt does not occur, the current code continues waiting and does not
    report fail.
