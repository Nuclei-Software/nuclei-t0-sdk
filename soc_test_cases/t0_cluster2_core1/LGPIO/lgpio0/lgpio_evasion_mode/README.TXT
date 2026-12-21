/*!
    \file  README.TXT
    \brief description of the LGPIO evasion-mode test
    \version 2021-3-18, V1.0.0
*/
Function description:
    Configure LGPIO0 pin 0 as a rising-edge interrupt input and pin 1 as an
    output. The test drives pin 1 low and then high while counting pin 0
    interrupts.
Test result:
    The current code does not read or compare the input and output levels. It
    reports fail only when the interrupt count equals 2; counts of 0, 1, or more
    than 2 report pass.
Note:
    The source code does not establish or verify a physical connection between
    pin 0 and pin 1.
