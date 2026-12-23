.. _intro:

Introduction
============

The **T0 Software Development Kit (t0-sdk)** is the bare-metal and RTOS
software stack for Nuclei's T0 ecosystem SoCs (the RV-T0 platform). It is
derived from **Nuclei SDK 0.9.0** and will keep syncing with upstream
Nuclei SDK releases.

.. note::

   The t0-sdk version numbers are independent from the Nuclei SDK version
   numbers; they are not in a one-to-one correspondence. For which Nuclei SDK
   changes are included in a t0-sdk release, see the t0-sdk :ref:`changelog`.

For the general Nuclei SDK usage, build system and conventions, please refer to
the Nuclei SDK documentation. For the T0 chip itself (product overview,
datasheet, user manual, evaluation board and advanced development guides),
please refer to the T0 online documentation. The detailed bare-metal and RTOS
usage guide of the T0 SDK is also maintained there:

* T0 documentation: https://doc.nucleisys.com/ecochip_t0
* T0 SDK Quickstart (bare-metal and RTOS): https://doc.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html
* Nuclei SDK documentation: https://doc.nucleisys.com/nuclei_sdk
* T0-SDK source code (GitHub): https://github.com/Nuclei-Software/nuclei-t0-sdk
* RV-T0 product page: https://rvmcu.com/product/t0.html
* Nuclei SDK source: https://github.com/Nuclei-Software/nuclei-sdk

This manual only gives a brief overview of the t0-sdk contents and the driver
API reference; detailed bare-metal and RTOS usage instructions are maintained
in the T0 online documentation above.

Quick Start
-----------

To get started with t0-sdk on the T0 evaluation board, follow the
`T0 SDK Quickstart <https://doc.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html>`_
guide. In short:

* Get the source code: clone the repository with
  ``git clone https://github.com/Nuclei-Software/nuclei-t0-sdk.git``.
* Prepare the environment: install Nuclei Studio >= 2026.10 (which bundles the
  matching Nuclei RISC-V toolchain, QEMU and OpenOCD), create
  ``setup_config.sh`` / ``setup_config.bat`` with ``NUCLEI_TOOL_ROOT`` and
  source ``setup.sh`` / run ``setup.bat``.
* Build an application, for example:
  ``make SOC=t0_core0 DOWNLOAD=ilm clean all``
  in ``application/baremetal/helloworld/``. Selecting ``SOC`` automatically
  uses its default ``CORE`` and ``BOARD`` (``t0_core0`` defaults to
  ``CORE=n300fd`` and ``BOARD=t0_eval``), so they do not need to be passed
  explicitly.
* Download and run it on the ``t0_eval`` board with ``make ... upload`` or
  OpenOCD + GDB.

See the top-level ``README.md`` for the full requirements and the
`T0 SDK Quickstart <https://doc.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html>`_
for the complete bare-metal and RTOS development flow.

Target SoCs
-----------

t0-sdk supports five T0 SoC variants, all shipped with the ``t0_eval``
evaluation board:

* ``t0_core0``: N300 control core, ``rv32imafdc`` / ``ilp32d``
* ``t0_cluster1_core0`` / ``t0_cluster1_core1``: UX900 cluster cores,
  ``rv64imafdc`` / ``lp64d``
* ``t0_cluster2_core0`` / ``t0_cluster2_core1``: UX900 cluster cores with
  Vector extension and SMP=2, ``rv64imafdc`` / ``lp64d``

See the "Supported SoCs and Boards" table in the top-level ``README.md`` for
details.

Download Modes
--------------

Every SoC provides linker scripts for common ``DOWNLOAD`` modes under
``SoC/<soc>/Board/t0_eval/Source/GCC/`` (``gcc_<soc>_<DOWNLOAD>.ld``):

* ``ilm``: code is downloaded into ILM (on-chip instruction local memory) and
  runs in place; available on ``t0_core0`` and ``t0_cluster2_*`` (not on
  ``t0_cluster1_*``).
* ``flashxip2``: the flash connected to SPI2 is used in Flash XIP mode, code is
  downloaded into that flash and executes in place directly from flash.
* ``flash2``: the flash connected to SPI2 is used; after power-on the code is
  copied from flash to RAM (ILM) and executed there.
* ``sram``: code is downloaded to and runs from the on-chip system SRAM.
* ``ddr``: code is downloaded to and runs from DDR; the DDR controller must be
  initialized first (see ``soc_test_cases/t0_core0/DDR_TOP/ddr_top0/``).

``DOWNLOAD`` is just a name selecting ``gcc_<soc>_<DOWNLOAD>.ld``; what a mode
actually does is determined by the linker script contents. The provided linker
scripts can be adjusted for the actual board and application scenario; pass
``DOWNLOAD=<name>`` (and a matching ``gcc_<soc>_<name>.ld``) to select your own.

Contents
--------

* ``application/``: bare-metal and RTOS applications (FreeRTOS, RT-Thread,
  ThreadX, UCOSII), covering helloworld, benchmarks, cache/DSP/timer/eclic
  demos, low power and SMP examples.
* ``soc_test_cases/``: per-peripheral test cases for each SoC (ADC, DAC, DDR,
  UDMA, FFT, G2D, JPEG, USB, XEC, XKAN, etc.).
* ``SoC/``: SoC and board support packages, including startup code, drivers,
  linker scripts for every download mode (``ilm``, ``flashxip2``, ``flash2``,
  ``sram``, ``ddr``) and the ``t0_eval`` board package.
* ``NMSIS/``: NMSIS library (currently v1.6.0).
* ``OS/``: RTOS ports: FreeRTOS 11.2.0, RT-Thread 3.1.5, ThreadX 6.4.1 and
  UCOSII 2.93.00.
* ``Components/``: middleware ported for t0-sdk, including TFLM (TensorFlow
  Lite for Microcontrollers with NACC acceleration and 22 model examples),
  lwIP, FatFS, CHERRYUSB, CJSON, EEPROM, NOR_FLASH, PSRAM, SDMMC and
  SPI_SDCard. More components will be added over time.
* ``Build/``: the Makefile-based build system.
* ``doc/``: this Sphinx documentation, including the generated driver API
  reference for every SoC.

Requirements
------------

* Nuclei Studio >= 2026.10 (the IDE also bundles the matching toolchain, QEMU
  and OpenOCD)
* Nuclei RISC-V Toolchain >= 2026.10 (toolchain prefix ``riscv64-unknown-elf-``)
* GNU Make >= 3.82 on Linux, or Windows Build Tools on Windows

See the top-level ``README.md`` for the full requirements and quick build
instructions.
