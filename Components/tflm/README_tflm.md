# TFLM Component for T0-SDK

TensorFlow Lite for Microcontrollers (TFLM) is a port of TensorFlow Lite designed to run
machine learning models on DSPs, microcontrollers and other devices with limited memory.
This directory ships the TFLM component (runtime sources, NMSIS-NN / NACC optimized
kernels, NACC op wrappers in `libnacc/`) together with 22 model examples for
**T0-SDK**.

The TFLM component is packaged as `mwp-t0_sdk_tflm` and depends on `sdk-t0_sdk`.

## Components

| Directory | Description |
| --------- | ----------- |
| `tensorflow/` | TFLM runtime sources (compiled when `REBUILD_TFLM=1`) |
| `libnacc/` | NACC accelerator op wrappers (`USE_NACC_ALT=1`) |
| `signal/`, `third_party/` | TFLM third-party dependencies (kissfft, flatbuffers, gemmlowp, ruy) |
| `examples/` | Model examples, see `examples/` below |
| `tflite-tools/` | Host tools for model analysis, codegen, stress testing |
| `doc/` | Additional guides (`Nuclei_NACC_SDK_Evaluation_Guide.md`, `Tflite_Tools_Detail_Guide.md`) |

## Supported platforms

The examples build with the T0-SDK build system for the SoCs shipped in this SDK
(see the "Supported SoCs and Boards" table in the top-level `README.md`):

- `SoC/t0_core0` with CORE `n300fd` (rv32imafdc, ilp32d) — default `SOC`/`CORE` for the examples
- `SoC/t0_cluster1_core0` / `SoC/t0_cluster1_core1` with CORE `ux900fd` (rv64)
- `SoC/t0_cluster2_core0` / `SoC/t0_cluster2_core1` with CORE `ux900fd` (rv64, with Vector)

All of them use the `t0_eval` evaluation board (`BOARD=t0_eval`).

The example `Makefile`s default to `SOC=t0_core0`, `CORE=n300fd` and `DOWNLOAD=ddr`
(use the DDR boot flow on T0). The linker scripts live in
`SoC/<soc>/Board/t0_eval/Source/GCC/gcc_<soc>_<mode>.ld`; the download modes listed
in the board package (`SoC/<soc>/Board/t0_eval/npk.yml`) are `ilm`, `flashxip2`,
`flash2` and `sram` (`t0_cluster1_core0` / `t0_cluster1_core1` have no `ilm` mode).
Pass `SOC=`, `CORE=` or `DOWNLOAD=` on the make command line to override the
defaults, e.g. `make SOC=t0_core0 CORE=n300fd DOWNLOAD=flashxip2 clean all`.

## Use TFLM in Terminal

### 1. Setup tools and environment

Follow the T0 SDK quickstart guide:
https://doc.corp.nucleisys.com/ecochip_t0/zh_CN/html/sdk/quickstart/index.html

The T0-SDK requires Nuclei RISC-V Toolchain >= 2026.10 (prefix `riscv64-unknown-elf-`)
and GNU Make. `setup.sh` / `setup.bat` sets up `NUCLEI_TOOL_ROOT` from your own
`setup_config.sh` / `setup_config.bat`. See the top-level `README.md` for details.

### 2. Build an example

The model examples live in `Components/tflm/examples/<name>` (for most examples the
`Makefile` is in the `src/` subdirectory; `face_recognition`, `gesture-detection`,
`yolov5_digital_recognition` and `yolov5_lprnet` have it at the example root):

~~~shell
cd Components/tflm/examples/mnist/src
make SOC=t0_core0 CORE=n300fd DOWNLOAD=flashxip2 clean all
~~~

Build switches:

| Variable | Default | Description |
| -------- | ------- | ----------- |
| `REBUILD_TFLM` | `1` | `1`: compile TFLM runtime from source; `0`: link the prebuilt `libtensorflow-microlite_<nacc|ref>_<core>.a` under `Components/tflm/tensorflow/` (not shipped in this repo, so `REBUILD_TFLM=1` is required unless you build it first) |
| `USE_NACC_ALT` | `1` | `1`: use the NACC accelerator op wrappers in `libnacc/`; `0`: use the CPU/NMSIS-NN kernels |
| `ARCH_EXT` | empty | Extra ISA extensions, e.g. `bpv` / `bkpv` on cores supporting them |

To build for a 64-bit cluster core:

~~~shell
make SOC=t0_cluster1_core0 CORE=ux900fd DOWNLOAD=ilm clean all
~~~

### 3. Run on the T0 evaluation board

Configure the board and open a UART terminal (baudrate `115200`), then flash and run:

~~~shell
cd Components/tflm/examples/mnist/src
make SOC=t0_core0 CORE=n300fd DOWNLOAD=ilm clean all upload
~~~

Or start OpenOCD and GDB separately:

~~~shell
make SOC=t0_core0 CORE=n300fd DOWNLOAD=ilm run_openocd   # terminal 1
make SOC=t0_core0 CORE=n300fd DOWNLOAD=ilm run_gdb       # terminal 2
~~~

The banner is printed by `SoC/t0_core0/Common/Source/system_t0.c`, and the mnist example
prints results like:

~~~log
Nuclei SDK Build Time: May 26 2023, 11:05:15
Download Mode: ILM
CPU Frequency 100000000 Hz
CPU HartID: 0
...
Predict result is 5, precision: 0.99
Compare Pass
~~~

> The `run_qemu` targets in `Build/Makefile.rules` rely on `QEMU_MACHINE` / `QEMU_CPU` /
> `QEMU_ELF_OPT`, which are not provided by this SDK; use the evaluation board for
> running the examples.

### 4. Memory notes

T0 uses small on-chip memories by default (for `t0_core0`: ILM 64K and RAM 64K in `ilm`
mode; `sram` mode gives 64K sram + 128K ram; `flashxip2` / `flash2` add 16M flash).
Most model examples do not fit in `ilm`/`sram`; use a flash mode for larger models:

~~~shell
make SOC=t0_core0 CORE=n300fd DOWNLOAD=flashxip2 clean all
~~~

If you see a linker error such as `section .text will not fit in region ...`, the
selected download mode's memory is too small — switch `DOWNLOAD` to `flashxip2` or
`flash2`. The memory layout is defined in
`SoC/t0_core0/Board/t0_eval/Source/GCC/gcc_t0_core0_<mode>.ld`.

## Use TFLM in Nuclei Studio IDE

1. Use a Nuclei Studio release that supports T0 packages (>= 2023.10; see top-level
   `README.md`). The IDE bundles a matched Nuclei RISC-V Toolchain, QEMU and OpenOCD.
2. Import the T0-SDK NPK package (`sdk-t0_sdk`, top-level `npk.yml`) via the NPK
   package manager (Package Management in the IDE).
3. Import the TFLM component package (`mwp-t0_sdk_tflm`, `Components/tflm/npk.yml` in
   this repo, or the matching `npk-tflm` release).
4. Create a new Nuclei RISC-V C/C++ Project:
   - Select the T0 SoC and `t0_eval` board, e.g. `t0_core0` / `n300fd`.
   - Select the SDK corresponding to the SoC of the current subsystem.
   - Filter category **tflm application** to pick an example, set the configuration
     items and click Finish.
5. Build and run the application from the IDE.

**Note:** If you meet a memory overflow error when building a project, select a flash
download mode (`flashxip2` / `flash2`) in the project configuration, or build from
terminal with the `DOWNLOAD` shown above.

The available examples are under `Components/tflm/examples/`:
`ecg_mobilenet`, `ecg_mobilenet_int16`, `efficientnet`, `efficientnetv2`,
`face_recognition`, `fdmobilenet`, `gesture-detection`, `lprnet`, `mnist`,
`mnist_lstm_int16`, `mobilenetv1`, `mobilenetv2`, `resnet50v2`, `resnetv1`,
`st_yolo_lc_v1`, `st_yolo_x`, `tiny_yolo_v2`, `yoloface-50k`,
`yolov5_digital_recognition`, `yolov5_lprnet`, `yolov8n`, `yolov8n_fused`.

## Generated model arrays

The C model arrays below are generated from the `.tflite` files by `xxd -i` and are
**not** stored in git (they exceed GitHub's file size limit), so they must be
generated once after checkout before building or importing these examples:

- `examples/resnet50v2/src/resnet50_v2_224_int8.cc`
- `examples/tiny_yolo_v2/src/tiny_yolo_v2_224_int8.cc`

```shell
cd Components/tflm/examples/resnet50v2/src
xxd -i ../pretrained_models/resnet50_v2_224_int8.tflite > resnet50_v2_224_int8.cc

cd Components/tflm/examples/tiny_yolo_v2/src
xxd -i ../pretrained_models/coco_2017_person/tiny_yolo_v2_224_int8.tflite > tiny_yolo_v2_224_int8.cc
```

The generated `.cc` files are listed in `Components/tflm/.gitignore` so they do not
show up as untracked changes. The corresponding `.h` headers are tracked in git.
If these files are missing when importing `app-t0_sdk_tflm_resnet50v2` or
`app-t0_sdk_tflm_tiny_yolo_v2` in Nuclei Studio NPK, run the commands above first.
