/*!
    \file  readme.txt
    \brief description of the advanced timer ctest

    \version 2019-6-5, V1.0.0
*/
    Function description:
    This demo configures ADVANCED_TIMER2 channel 1 and channel 1N as a
    complementary PWM pair with dead-time insertion.

    With an 8 MHz system clock, the prescaler is 8 and the counter clock is
    1 MHz. The effective clock division is CKD2. The period is 1000 timer counts
    and the compare value is 500 timer counts, producing an approximately 50%
    duty cycle. In simulation, the prescaler is set to 0.

    The dead-time generator value is 0x40. Automatic output is enabled, the
    break polarity is configured active low, the lock is disabled, and the
    break input itself is disabled by this test.

    Test result:
    The test completes after applying the configured PWM and dead-time settings.
