/*!
    \file  README.TXT
    \brief description of the RTC divider test
    \version 2021-5-31, V1.0.1
*/
Function description:
    Configure RTC0 with a prescaler value of 0xFFF and enable the second
    interrupt. The current code prints the counter and alarm values; it does not
    read or print the configured divider value.
Test result:
    The test reports pass after the second interrupt occurs. It does not enable
    or wait for a counter-overflow interrupt.
