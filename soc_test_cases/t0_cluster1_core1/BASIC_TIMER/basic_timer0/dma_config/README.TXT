/*!
    \file  README.TXT
    \brief description of the basic timer ctest
    \version 2021-5-24, V1.0.1
*/
    Function description:
    This test configures BASIC_TIMER0 update interrupts and HSM UDMA transfers
    triggered by BASIC_TIMER0 update events. The timer clock divider is 100, the
    period is 0x100, and the prescaler is 0 in simulation or 2000 otherwise.

    DMA continuously transfers the two 32-bit reload values 400 and 800 to the
    BASIC_TIMER0 auto-reload register. The DMA source address increments, the
    destination address remains fixed, and continuous mode is enabled.

    Test result:
    The interrupt handler disables the timer after the third update interrupt.
    The test then reports "pass"; no explicit fail path is implemented.
