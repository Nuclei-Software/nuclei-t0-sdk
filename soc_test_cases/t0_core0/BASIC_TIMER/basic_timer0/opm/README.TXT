/*!
    \file  README.TXT
    \brief description of the basic timer ctest
    \version 2021-5-24, V1.0.1
*/
    Function description:
    This test configures BASIC_TIMER0 in one-pulse mode with update interrupts.
    The timer clock divider is 100, the period is 0x500, and the prescaler is 0
    in simulation or 200000 otherwise.

    Test result:
    The test waits for a BASIC_TIMER0 update interrupt and then reports "pass".
    No timeout-based fail path is implemented.
