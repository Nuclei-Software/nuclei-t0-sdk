/*!
    \file  README.TXT
    \brief description of the RTC counter test
    \version 2021-5-31, V1.0.1
*/
Function description:
    Configure RTC0 second and counter-overflow interrupts. The interrupt handler
    reads the counter on each second interrupt and records both interrupt types.
    The current code does not print the value returned by RTC_CounterGet().
Test result:
    The test reports pass only after both the second interrupt and the counter
    overflow interrupt have occurred. Otherwise, it continues waiting without a
    timeout-based fail path.
