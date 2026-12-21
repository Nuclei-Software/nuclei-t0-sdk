/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 in center-aligned mode 3. With an 8 MHz
    system clock, the prescaler is 800 and the counter clock is 10 kHz. In
    simulation, the prescaler is set to 0.

    The auto-reload value is 1000 timer counts. Channels 1 through 4 are assigned
    PWM1 mode with compare values of 200, 400, 600, and 800 timer counts, and
    compare interrupts are enabled for all four channels.

    The current output-configuration calls configure channels 1 and 2, followed
    by channel 4 twice. No channel 3 output-configuration call is made.

    Test result:
    The test prints "pass" after compare interrupts from channels 1 through 4
    have all been detected.
