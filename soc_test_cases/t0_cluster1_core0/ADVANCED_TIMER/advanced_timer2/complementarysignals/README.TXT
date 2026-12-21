/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 to generate three complementary PWM
    signal pairs. With an 8 MHz system clock, the prescaler is 400, the counter
    clock is 20 kHz, and the PWM frequency is 1.25 Hz. In simulation, the
    prescaler is set to 0.

    The channel 1, channel 2, and channel 3 compare values produce duty cycles
    of approximately 25%, 50%, and 75%, respectively. Their complementary
    outputs produce the inverse duty cycles.
