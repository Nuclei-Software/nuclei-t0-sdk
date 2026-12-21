/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 in single-pulse mode. A falling edge on
    channel 1 is selected through TI1FP1 as the trigger, and channel 2 outputs
    the single pulse in PWM2 mode.

    With an 8 MHz system clock, the prescaler is 8 and the counter clock is
    1 MHz. In simulation, the prescaler is set to 0.

    Single-pulse width = (period - compare value) / counter clock
                       = (1500 - 500) / 1 MHz = 1 ms.
