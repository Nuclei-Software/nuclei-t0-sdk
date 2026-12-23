# T0 Software Development Kit

[![Build SDK](https://github.com/Nuclei-Software/nuclei-t0-sdk/workflows/Build%20SDK/badge.svg)](https://github.com/Nuclei-Software/nuclei-t0-sdk/actions?query=workflow%3A%22Build+SDK%22)

**T0 Software Development Kit (t0-sdk)** is the bare-metal and RTOS software
stack for Nuclei's T0 ecosystem SoCs (the RV-T0 platform), derived from
**Nuclei SDK 0.9.0** and continuously synced with upstream Nuclei SDK releases.

It is built on the **NMSIS** framework and provides on-chip peripheral access
APIs (GPIO, UART, SPI, I2C, ...) together with four integrated RTOSes:
**FreeRTOS**, **UCOSII**, **RT-Thread** and **ThreadX**.

> The t0-sdk version numbers are independent from the Nuclei SDK version
> numbers; see the [Changelog](doc/source/changelog.rst) for which Nuclei SDK
> changes each t0-sdk release includes.

## Documentation

Detailed T0 bare-metal and RTOS usage instructions are maintained in the T0
online documentation; this repository contains an overview and the generated
driver API reference:

* [T0 documentation](https://doc.nucleisys.com/ecochip_t0)
* [T0 SDK Quickstart](https://doc.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html)
* [Nuclei SDK documentation](https://doc.nucleisys.com/nuclei_sdk)
* [RV-T0 product page](https://rvmcu.com/product/t0.html)
* [T0-SDK guide (this repo)](doc/source/intro.rst)

## Quick Start

### 1. Prepare the toolchain environment

Requirement: [Nuclei Studio >= 2026.10](https://nucleisys.com/download.php)
(which includes the matched Nuclei RISC-V Toolchain >= 2026.10, QEMU and
OpenOCD), and GNU Make >= 3.82 on Linux (or
[Windows Build Tools](https://nucleisys.com/download.php) on Windows).

Create `setup_config.sh` in the SDK root pointing to your toolchain, then
source `setup.sh` (Linux):

~~~shell
# setup_config.sh
NUCLEI_TOOL_ROOT=~/NucleiStudio_IDE_202610-lin64/NucleiStudio/toolchain
~~~

~~~shell
source setup.sh
~~~

On Windows, use `setup.bat` / `setup.ps1` with `setup_config.bat` /
`setup_config.ps1`.

### 2. Build an application

~~~shell
cd application/baremetal/helloworld
make SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm clean all
~~~

Or build from the SDK root without changing directory:

~~~shell
make PROGRAM=application/baremetal/helloworld SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm clean all
~~~

Pass `V=1` for verbose build output. When changing `SOC`, `CORE` or `DOWNLOAD`,
run `make clean` first.

### 3. Run on the board

~~~shell
make SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm upload
# or start OpenOCD and GDB in separate terminals
make SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm run_openocd
make SOC=t0_core0 BOARD=t0_eval CORE=n300fd DOWNLOAD=ilm run_gdb
~~~

See the [T0 SDK Quickstart](https://doc.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html)
for the full board setup and debugging flow. Example applications with TFLM
models must be built with `DOWNLOAD=ddr` (initialize DDR first), see
`Components/tflm/README.md`.

## Supported SoCs and Boards

All five T0 SoC variants share the `t0_eval` evaluation board:

| SoC directory           | Core    | ARCH       | ABI    | Note                              |
| ----------------------- | ------- | ---------- | ------ | --------------------------------- |
| `SoC/t0_core0`          | n300fd  | rv32imafdc | ilp32d | 32-bit control core (default SoC) |
| `SoC/t0_cluster1_core0` | ux900fd | rv64imafdc | lp64d  | 64-bit (S/U mode, no Vector)      |
| `SoC/t0_cluster1_core1` | ux900fd | rv64imafdc | lp64d  | 64-bit (S/U mode, no Vector)      |
| `SoC/t0_cluster2_core0` | ux900fd | rv64imafdc | lp64d  | 64-bit (S/U mode), Vector, SMP=2  |
| `SoC/t0_cluster2_core1` | ux900fd | rv64imafdc | lp64d  | 64-bit (S/U mode), Vector, SMP=2  |

Linker scripts for the supported download modes live in
`SoC/<soc>/Board/t0_eval/Source/GCC/`:

* `ilm` (`t0_core0`, `t0_cluster2_*` only), `flashxip2`, `flash2`, `sram`, `ddr`
* `ddr` requires initializing the DDR controller first (see
  `soc_test_cases/t0_core0/DDR_TOP/ddr_top0/`); large images such as the TFLM
  models must use `DOWNLOAD=ddr`.

## Repository Structure

~~~console
$NUCLEI_SDK_ROOT
├── application       baremetal and RTOS applications (FreeRTOS, RT-Thread, ThreadX, UCOSII)
├── Build             Makefile-based build system (toolchain, SoC, component support)
├── Components        middleware: TFLM, lwIP, FatFS, CHERRYUSB, CJSON, EEPROM,
│                     NOR_FLASH, PSRAM, SDMMC, SPI_SDCard
├── doc               Sphinx documentation and driver API reference
├── NMSIS             NMSIS headers and libraries (see NMSIS_VERSION)
├── OS                FreeRTOS, RT-Thread, ThreadX, UCOSII ports
├── SoC               five T0 SoC packages and the t0_eval board package
├── soc_test_cases    per-peripheral test cases for each SoC
├── test              core and ThreadX test suites
├── tools             helper scripts (nsdk_cli, benchmarks, ...)
├── Makefile          root Makefile to build/run/debug any application
├── npk.yml           NPK package description (for Nuclei Studio)
├── setup.sh / .bat / .ps1   toolchain environment setup scripts
└── LICENSE           Apache License 2.0
~~~

* **application**: bare-metal examples (`helloworld`, `empty`, `cpuinfo`,
  `demo_cache`, `demo_dsp`, `demo_eclic`, `demo_timer`, `lowpower`, `smphello`,
  `benchmark/*`) and RTOS demos (`freertos`, `rtthread`, `threadx`, `ucosii`,
  including SMP demos).
* **soc_test_cases**: peripheral test cases for each SoC (ADC, DAC, DDR_TOP,
  UDMA, FFT, G2D, JPEG, USB, XEC, XKAN, ...).
* **SoC**: for each SoC, `Common/` (drivers, headers, startup, linker scripts)
  and `Board/t0_eval/` (board support package and OpenOCD config). In each
  SoC include directory `nuclei_sdk_soc.h` is required; in each board include
  directory `nuclei_sdk_hal.h` is required.
* **Build**: Makefile-based build system. Key variables: `SOC`, `CORE`,
  `BOARD`, `DOWNLOAD`, `STDCLIB`, `RTOS`, `MIDDLEWARE`, `COMMON_FLAGS`,
  `CFLAGS`, `CXXFLAGS`, `ASMFLAGS`, `LDFLAGS`, `LIBDIRS`.
* **Components**: middleware ported to t0-sdk; more components will be added
  over time. TFLM includes NACC acceleration and 22 model examples.
* **doc**: Sphinx source and build scripts. Build HTML with `make html` in
  `doc/`, PDF with `make latexpdf` (`make preview` serves `doc/build/html`).

## How to Contribute

Contributions are welcome via merge requests / pull requests:

* Follow the commit message convention below.
* Run the checks locally before submitting:
  `python3 tools/scripts/nsdk_cli/check_npk.py -d .` and
  `python3 tools/scripts/nsdk_cli/check_cfgfiles.py -d .`
* Both GitLab CI (`.gitlab-ci.yml`) and GitHub Actions
  (`.github/workflows/build_sdk.yaml`) validate `npk.yml`/config files and
  build all five SoCs for every push/MR with `DOWNLOAD=ddr`.
* Sign off your commits (`git commit -s`).

### Git Commit Message Guide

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

## Build and Documentation Notes

* To pass extra compiler flags, set `COMMON_FLAGS` (all c/asm/cpp), `CFLAGS`
  (c only), `ASMFLAGS` (asm only) or `CXXFLAGS` (cpp only) in the application
  Makefile. Extra linker flags go to `LDFLAGS`, library directories to
  `LIBDIRS`.
* The `DOWNLOAD` modes supported and the default download mode may differ
  between examples; check the example `Makefile` / `npk.yml` and the board's
  `download_mode` choices before building.
* `LIBDIRS`, `V=1`, `SILENT=1`, `SIMULATION=1`, `SMP=...`, `BANNER=0`,
  `NOGC=1`, `AUTOVEC=0` and other build variables are documented in
  `Build/Makefile.base`.
* The preprovided applications and their Makefiles are the best startup
  examples for how to use t0-sdk.

## Toolchain Layout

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
│   ├── bin
│   ├── contrib
│   ├── distro-info
│   ├── OpenULINK
│   ├── scripts
│   └── share
├── qemu
│   └── bin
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
│   ├── bin
│   ├── contrib
│   ├── distro-info
│   ├── OpenULINK
│   ├── scripts
│   └── share
~~~

## License

t0-sdk is released under the Apache License 2.0, see [LICENSE](LICENSE).
