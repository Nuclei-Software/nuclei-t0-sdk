/*!
    \file  README.TXT
    \brief description of the LGPIO software-interrupt test
    \version 2021-3-18, V1.0.0
*/
Function description:
    Configure LGPIO0 pin 0 for high-level interrupt operation, then set its
    software-interrupt flag. The ISR checks and clears the flag, disables the
    interrupt, and releases the main loop.
Test result:
    The test reports pass after the software interrupt is handled. If the
    interrupt does not occur, the current code continues waiting and does not
    report fail.
