/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 to generate four edge-aligned PWM1
    outputs. With an 8 MHz system clock, the prescaler is 8, the counter clock
    is 1 MHz, and the PWM frequency is approximately 62.5 Hz. In simulation,
    the prescaler is set to 0.

    Channel 1 duty cycle = (4000 / 16000) * 100 = 25%.
    Channel 2 duty cycle = (4000 / 16000) * 100 = 25%.
    Channel 3 duty cycle = (8000 / 16000) * 100 = 50%.
    Channel 4 duty cycle = (8000 / 16000) * 100 = 50%.

    Channels 1 and 3 also configure the fast-output delay setting to 500 timer
    counts.
