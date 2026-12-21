/*!
    \file  README.TXT
    \brief description of the LGPIO input-level test
    \version 2021-5-26, V1.0.1
*/
Function description:
    Configure LGPIO0 pin 0 and pin 1 as inputs and poll both input levels up to
    100 times.
Test result:
    The test reports pass when both inputs are high in the same polling
    iteration. If that condition is not observed, the current code enters an
    infinite wait and does not report fail.
Note:
    The source expects the input levels to be provided externally.
