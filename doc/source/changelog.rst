.. _changelog:

Changelog
=========

V0.9.0-dev
----------

First development release of the T0 SDK (version 0.9.0-dev), based on
**Nuclei SDK 0.9.0** (tag ``0.9.0``). This release is still under development.

.. note::

   Version numbers of t0-sdk and Nuclei SDK are not in a one-to-one
   correspondence; refer to the entries below to see which Nuclei SDK changes
   this release includes.

SoC and Board
*************

* Add five T0 SoC packages: ``t0_core0`` (N300, rv32imafdc/ilp32d) and
  ``t0_cluster1_core0``, ``t0_cluster1_core1``, ``t0_cluster2_core0``,
  ``t0_cluster2_core1`` (UX900, rv64imafdc/lp64d).
* Add the ``t0_eval`` evaluation board package for every SoC, with OpenOCD
  configuration and board initialization.
* Add linker scripts for the ``flashxip2``, ``flash2``, ``sram`` and ``ddr``
  download modes (plus ``ilm`` on SoCs that provide ILM).
* Add the ``ddr`` download mode; carve the 1 MB ``noncacheable`` region at the
  top of the DDR low 128 MB (0x7F00000-0x8000000) with the ``.noncacheable``
  section and ``__noncacheable_base``/``__noncacheable_size`` symbols.
* Set ``cmodel`` to ``medany`` for the rv64 cluster SoCs and configure
  ``cpu_series`` in the SoC ``npk.yml`` files.
* Provide full peripheral drivers for the T0 SoCs (UDMA, XEC, XKAN, XUC,
  ACRYP, CRYP, HASH, JPEG, G2D, DISP, DCMI, DAC, ADC, FFT, CORDIC, FILTER,
  audio and serial interfaces, timers, etc.).
* Rename the USB driver source ``p0_usb_xuc.c`` to ``t0_usb_xuc.c``.
* Add the ``t0_core0`` and cluster ``soc_test_cases/`` peripheral test suites.

NMSIS
*****

* Sync the NMSIS library to v1.6.0.

Build System
************

* Add the Makefile-based build system (``Build/Makefile.*``) with
  ``SOC``/``CORE``/``BOARD``/``DOWNLOAD``/``STDCLIB``/``SMP`` configuration
  variables and component middleware support.
* Add ``setup.sh``, ``setup.bat`` and ``setup.ps1`` environment setup scripts.
* Add NPK package support (``npk.yml``) for Nuclei Studio >= 2026.10.

OS
**

* Port FreeRTOS 11.2.0, RT-Thread 3.1.5, ThreadX 6.4.1 and UCOSII 2.93.00 to
  the T0 SoCs, including SMP support for the cluster cores.
* Add the bare-metal and RTOS example applications under ``application/``.

Components
**********

* Add the TFLM component (``mwp-t0_sdk_tflm`` v0.6.0): TFLM runtime, NMSIS-NN
  and NACC kernels, 22 model examples with DDR memory layout and the
  ``gen_model_arrays.py`` helper to generate model C arrays from ``.tflite``
  files.
* Add middleware components: lwIP, FatFS, CHERRYUSB, CJSON, EEPROM, NOR_FLASH,
  PSRAM, SDMMC and SPI_SDCard.

Documentation and CI
********************

* Add the Sphinx documentation under ``doc/`` with per-SoC driver API
  chapters generated from Doxygen comments, HTML and PDF (LaTeX) output.
* Add GitLab CI jobs: ``sdk_check_npk`` (npk.yml and json/yaml config file
  checks), parallel ``build_t0`` builds for all five SoCs and ``build_doc``.
* Add GitHub Actions workflow ``Build SDK`` with ``check_npk`` and a five-SoC
  build matrix, plus a ``Build SDK`` badge in ``README.md``.
