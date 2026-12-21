/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 channel 1 in frozen output-compare mode
    and enables the channel 1 compare interrupt.

    With an 8 MHz system clock, the prescaler is 400 and the counter clock is
    20 kHz. The auto-reload value is 65535 and the channel 1 compare value is
    4000. In simulation, the prescaler is set to 0.

    Test result:
    The first channel 1 compare event occurs after approximately 0.2 seconds
    when the counter reaches 4000. The interrupt handler sets the test status,
    and the test then reports "pass".

    Because the compare register remains fixed at 4000, subsequent compare
    events occur only after the counter wraps through the full auto-reload
    period; this is not a continuous 5 Hz time base.
