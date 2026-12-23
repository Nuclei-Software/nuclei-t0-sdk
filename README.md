# T0 Software Development Kit

[![Build SDK](https://github.com/Nuclei-Software/nuclei-t0-sdk/workflows/Build%20SDK/badge.svg)](https://github.com/Nuclei-Software/nuclei-t0-sdk/actions?query=workflow%3A%22Build+SDK%22)

**T0 Software Development Kit(t0-sdk)** is developed for developing and evaluating software on the T0 series chip.

This SDK is built based on the **NMSIS** framework. Users can access all the APIs provided by **NMSIS**, and also the on-chip peripheral access APIs provided by t0-sdk, such as GPIO, UART, SPI and I2C etc.

Four RTOSes are integrated in t0-sdk: **FreeRTOS**, **UCOSII**, **RT-Thread** and **ThreadX**, which can be found in the *OS* folder.

## Requirements

* Ubuntu Linux >= 16.04 LTS or Windows >= 7
  - **Linux**: GNU Make >= 3.82
  - **Windows**: [Windows Build Tools](https://nucleisys.com/download.php)
* [Nuclei Studio >= 2026.10](https://nucleisys.com/download.php)
  - Nuclei Studio can import the t0-sdk NPK package to provide IDE project wizard create/build/debug.
  - Nuclei Studio also contains a matched release of Nuclei RISC-V Toolchain / QEMU / OpenOCD, so downloading the IDE is enough.
* Nuclei RISC-V Toolchain >= 2026.10 (toolchain prefix `riscv64-unknown-elf-`)

## Supported SoCs and Boards

t0-sdk ships five T0 SoC variants, all of them share a single evaluation board `t0_eval`:

| SoC directory         | Core    | ARCH          | ABI     | Note                              |
| --------------------- | ------- | ------------- | ------- | --------------------------------- |
| `SoC/t0_core0`        | n300fd  | rv32imafdc    | ilp32d  | 32-bit control core (default SoC) |
| `SoC/t0_cluster1_core0` | ux900fd | rv64imafdc    | lp64d   | 64-bit (S/U mode, no Vector)      |
| `SoC/t0_cluster1_core1` | ux900fd | rv64imafdc    | lp64d   | 64-bit (S/U mode, no Vector)      |
| `SoC/t0_cluster2_core0` | ux900fd | rv64imafdc    | lp64d   | 64-bit (S/U mode), Vector, SMP=2  |
| `SoC/t0_cluster2_core1` | ux900fd | rv64imafdc    | lp64d   | 64-bit (S/U mode), Vector, SMP=2  |

The board package is placed in `SoC/<variant>/Board/t0_eval/`.

## Directory Structure

~~~console
$NUCLEI_SDK_ROOT
├── application
│   ├── baremetal          (helloworld, empty, cpuinfo, demo_*, lowpower, smphello, benchmark)
│   ├── freertos           (demo, smpdemo)
│   ├── rtthread           (demo, msh)
│   ├── threadx            (demo, smpdemo)
│   └── ucosii             (demo)
├── Build
│   ├── gmsl
│   ├── toolchain
│   ├── Makefile.base
│   ├── Makefile.components
│   ├── Makefile.conf
│   ├── Makefile.core
│   ├── Makefile.files
│   ├── Makefile.misc
│   ├── Makefile.rtos
│   ├── Makefile.rules
│   ├── Makefile.soc
│   └── Makefile.toolchain
├── Components
│   ├── CHERRYUSB
│   ├── CJSON
│   ├── EEPROM
│   ├── FATFS
│   ├── LWIP
│   ├── NOR_FLASH
│   ├── PSRAM
│   ├── SDMMC
│   ├── SPI_SDCard
│   └── tflm
├── doc
│   ├── _ext
│   ├── source
│   ├── Makefile
│   └── requirements.txt
├── NMSIS
│   ├── Core
│   ├── DSP
│   ├── NN
│   └── Library
├── OS
│   ├── FreeRTOS
│   ├── RTThread
│   ├── ThreadX
│   └── UCOSII
├── SoC
│   ├── t0_cluster1_core0
│   ├── t0_cluster1_core1
│   ├── t0_cluster2_core0
│   ├── t0_cluster2_core1
│   └── t0_core0
├── test
│   ├── core
│   └── threadx
├── tools
│   └── scripts
├── LICENSE
├── Makefile
├── NMSIS_VERSION
├── npk.yml
├── README.md
├── setup.bat
├── setup.ps1
├── setup.sh
└── soc_test_cases
~~~

* **application**

  Application softwares for t0-sdk. Divided into 5 parts:
  - **baremetal**: applications without any OS, in *application/baremetal/* (helloworld, empty, cpuinfo, demo_*, lowpower, smphello and benchmark/).
  - **freertos**: applications using FreeRTOS, in *application/freertos/* (demo, smpdemo).
  - **rtthread**: applications using RT-Thread, in *application/rtthread/* (demo, msh).
  - **threadx**: applications using ThreadX, in *application/threadx/* (demo, smpdemo).
  - **ucosii**: applications using UCOSII, in *application/ucosii/* (demo).

* **Build**

  Core part of the build system based on Makefile.

* **Components**

  Reusable component libraries: **CHERRYUSB**, **CJSON**, **EEPROM**, **FATFS**, **LWIP**, **NOR_FLASH**, **PSRAM**, **SDMMC**, **SPI_SDCard** and **tflm**.

* **doc**

  Sphinx API reference source and build scripts. Run `make html` in *doc/* to build the driver API HTML pages, or `make latexpdf` to generate the API PDF (`make api_pdf` generates a standalone fpdf2-based PDF).

* **NMSIS**

  NMSIS header files used across t0-sdk. Check *[NMSIS_VERSION](NMSIS_VERSION)* for the current NMSIS version.

* **OS**

  Four RTOS packages: **FreeRTOS**, **RTThread**, **ThreadX** and **UCOSII**.

* **SoC**

  Supported SoCs. The directory name for SoC and its boards is always lower case. In each SoC's include directory, *nuclei_sdk_soc.h* must be provided and include the SoC header file, for example, *SoC/t0_core0/Common/Include/nuclei_sdk_soc.h*. In each SoC board's include directory, *nuclei_sdk_hal.h* must be provided and include the board header file, for example, *SoC/t0_core0/Board/t0_eval/Include/nuclei_sdk_hal.h*.

* **test**

  Test code (core tests, threadx tests).

* **tools**

  Helper scripts.

* **LICENSE**

  t0-sdk license file.

* **NMSIS_VERSION**

  Current NMSIS version.

* **Makefile**

  External Makefile to build / run / debug an application without cd-ing into the application directory, e.g. *application/baremetal/helloworld/*.

* **setup.sh** / **setup.bat**

  Environment setup scripts. You need to create your own `setup_config.sh` / `setup_config.bat`.

## How to use

Please refer to the SDK documentation in the `doc/` folder or the online quickstart guide:

* [T0 SDK Quickstart](https://doc.corp.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html)

## Toolchain layout

In **$NUCLEI_TOOL_ROOT** (Linux):

~~~
${NUCLEI_TOOL_ROOT}
├── gcc
│   ├── bin
│   ├── include
│   ├── lib
│   ├── libexec
│   ├── riscv64-unknown-elf
│   └── share
├── openocd
    ├── bin
    ├── contrib
    ├── distro-info
    ├── OpenULINK
    ├── scripts
    └── share

~~~

In **%NUCLEI_TOOL_ROOT%** (Windows):

~~~
%NUCLEI_TOOL_ROOT%
├── build-tools
│   ├── bin
│   ├── gnu-mcu-eclipse
│   └── licenses
├── gcc
│   ├── bin
│   ├── include
│   ├── lib
│   ├── libexec
│   ├── riscv64-unknown-elf
│   └── share
├── openocd
    ├── bin
    ├── contrib
    ├── distro-info
    ├── OpenULINK
    ├── scripts
    └── share

~~~

## Notes

* t0-sdk only supports Nuclei RISC-V Toolchain >= 2026.10. The toolchain prefix is `riscv64-unknown-elf-`.
* When you change **SOC**, **CORE** or **DOWNLOAD**, run `make clean` first.
* To pass extra compiler flags, set **COMMON_FLAGS** (all c/asm/cpp), **CFLAGS** (c only), **ASMFLAGS** (asm only) or **CXXFLAGS** (cpp only) in the application Makefile.
* To pass extra linker flags, use **LDFLAGS**; to add library directories, use **LIBDIRS**.
* The **DOWNLOAD** mode supported and the default download mode may differ between examples, check the example's `Makefile` / `npk.yml` (and the board's `download_mode` choices) before building.
* Every SoC provides linker scripts for `ilm` (not on `t0_cluster1_*`), `flashxip2`, `flash2`, `sram` and `ddr` download modes in `SoC/<soc>/Board/t0_eval/Source/GCC/`. The `ddr` mode requires initializing the DDR controller first (see `soc_test_cases/t0_core0/DDR_TOP/ddr_top0/`), and large examples such as the TFLM models must be built and run with `DOWNLOAD=ddr` (see `Components/tflm/README_tflm.md`).
* Pass `V=1` to show verbose compiling info. Sample output:
  ~~~console
  $ make SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm V=1 all
  Current Configuration: TOOLCHAIN=nuclei_gnu RISCV_ARCH=rv32imafdc RISCV_ABI=ilp32d RISCV_TUNE=nuclei-300-series RISCV_CMODEL=medlow SOC=t0_core0 BOARD=t0_eval CORE=n300fd ARCH_EXT= DOWNLOAD=ilm STDCLIB=newlib_nano SMP= BOOT_HARTID=0
  ~~~
* The preprovided applications and their Makefiles are the best startup examples for how to use t0-sdk.

## Git Commit Message Guide

Follow the guidance of [How to Write a Git Commit Message](https://chris.beams.io/posts/git-commit/):

* Use the present tense ("Add feature" not "Added feature")
* Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
* Limit the first line to 80 characters or less
* Refer to issues and pull requests using `#`
* Start the subject with a category name and a colon:

  - `soc`: changes related to SoC
  - `board`: changes related to board support packages
  - `nmsis`: changes related to NMSIS
  - `build`: changes related to build system
  - `components`: changes related to components
  - `library`: changes related to libraries
  - `rtos`: changes related to RTOSes
  - `test`: changes related to test cases
  - `doc`: changes related to documentation
  - `ci`: changes related to CI
  - `application`: changes related to applications
  - `misc`: changes not categorized
  - `env`: changes related to environment

  If the change is specific to a sub-module, include its path after the category,
  e.g. `components/tflm: add gen_model_arrays.py`.

## Documentation

API reference documentation is generated from the driver Doxygen comments in the *doc/* folder.

Build the API HTML pages with:

~~~shell
cd doc
make html
~~~

Then open *doc/build/html/index.html* in a browser.

Build the API PDF with:

~~~shell
cd doc
make latexpdf
~~~

The PDF is written to *doc/build/latex/*.pdf*.
