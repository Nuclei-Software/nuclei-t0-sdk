# Tflite-tools 使用详细说明

`Tflite-tools`提供Tflite模型相关的一些工具，其功能在 [《Nuclei AI SDK 使用评估指南》](Nuclei_NACC_SDK_Evaluation_Guide.md) 有简单提及，这篇文档用来补充`Tflite-tools`工具的细节。

以下测试是基于 `Ubuntu 20.04`测试。

[TOC]

## 1 Tflite-toos 功能

### 1.1 模型分析 (`analyze`)

对 `tflite` 模型进行静态分析，提供如下功能：

- 中间张量信息（尺寸、RAM 占用，排除权重）
- 算子执行调度表（每一步驻留内存）
- 内存占用绘图（逐算子输入/输出/其他张量）
- 峰值内存优化（通过重排算子顺序）
- 近似 MAC 计算与参数量统计

### 1.2 算子融合 (`fuse`)

将连续的 builtin 算子序列融合为自定义算子，支持的模式：

| 模式 key | 算子序列 | 融合结果 |
|----------|----------|----------|
| `fuse_pad_conv` | PAD → CONV_2D | PAD_CONV_2D |
| `fuse_pad_depthconv` | PAD → DEPTHWISE_CONV_2D | PAD_DEPTHWISE_CONV_2D |
| `fuse_pad_max_pool` | PAD → MAX_POOL_2D | PAD_MAX_POOL_2D |
| `fuse_pad_avg_pool` | PAD → AVERAGE_POOL_2D | PAD_AVERAGE_POOL_2D |
| `fuse_transpose_chain` | TRANSPOSE → TRANSPOSE → … | TRANSPOSE |

### 1.3 逐层调试 (`debug`)

对比 PC 端（TensorFlow）与 MCU 端（TFLM）的逐层推理结果，定位误差来源：

- **`layer-by-layer`** — 对比参考数据与 MCU 数据的逐层误差（MaxAbsErr / MeanAbsErr）
- **`toheader`** — 将逐层调试 .bin 数据转换为 C 头文件（供 MCU 端逐层断言使用），支持 `--layer` 只导出指定层
- **`to_soc_test_cases`** — 把libnacc中 NACC 算子的 DEBUG 日志转换成 `soc_test_cases/.../layerN/` 下的头文件，便于进行单元测试

### 1.4 推理代码生成 (`codegen`)

将一个 `.tflite` 模型生成一份初版 nuclei-sdk TFLM 推理工程，便于在 MCU 端快速上手：

- 模型 ：C 数组（`<name>_model_data.cc/.h`）
- 模型算子： 内联 op resolver 注册（`<name>_test.cc`）
- 推理测试程序（`<name>_test.cc`，填充随机输入 + 自动注册算子 + 输出处理）
- nuclei-sdk 构建文件（`Makefile`）

### 1.5 ONNX 转换 (`convert`)

Nuclei AI SDK 集成了 tflite-micro 框架，只支持量化好的tflite模型，基于 onnx2tf 可以将 ONNX 模型转换为 TFLite。

**注意：**onnx2tf 需要 Python ≥ 3.12 + numpy 2.x + TensorFlow 2.21，与 `requirements.txt`中的 `numpy<2` / TensorFlow 2.13 互斥，因此 `convert` 需要单独的环境。

### 1.6 PyTorch 转换 (`convert --framework pytorch`)

基于 LiteRT Torch（`litert-torch`，兼容旧包名 `ai-edge-torch`）把 PyTorch 模型转换为 TFLite，并用 PyTorch 的 PT2E 流程做量化：

- `--quantize none`：只转换，输出 FP32 模型
- `--quantize dynamic`：动态范围量化（权重 INT8，激活在运行时量化），**不需要校准数据**
- `--quantize int8`（默认）：静态全整型量化，需要校准数据

**注意：**`litert-torch` 需要 `torch ≥ 2.1`（Python ≥ 3.10），与 `requirements.txt` 的依赖互斥，需要按 `requirements-torch.txt` 单独建环境。

### 1.7 自动化压力测试 (`stress`)

把一批 `.tflite` 模型自动跑通"生成代码 → 上板运行 → QEMU 参考 → 逐值比对"的回归流程：

- **`run`** — 递归处理模型文件/目录：`codegen` → FPGA 板运行 → 抓串口日志 → QEMU 跑 golden → 比对，输出 PASS/FAIL 报表
- **`compare`** — 离线比对两份日志中的 Output tensor
- **`extract`** — 从日志中截取本次运行的 Output tensor 段

## 2 详细用法

命令行入口为 `tflite_cli.py`，采用子命令结构：

### 2.1 模型分析

```bash
# 命令格式：tflite_cli.py analyze [-h] -i INPUT_PATH [-o OUTPUT] [--optimize]
#            [--calc-macs] [--calc-size] [--csv CSV] [--plot PLOT]

# 查看 analyze 模块支持的命令
$ python tflite_cli.py analyze --help

# 打印模型分析
$ python tflite_cli.py analyze -i model.tflite

# 导出 CSV 分析 + 统计 MAC 与参数量
$ python tflite_cli.py analyze -i model.tflite --csv out/

# 绘制逐算子内存占用图
$ python tflite_cli.py analyze -i model.tflite --plot working_set.png

# 优化峰值内存并输出到新文件
$ python tflite_cli.py analyze -i model.tflite -o optimized.tflite --optimize
```

### 2.2 算子融合

```bash
# 命令格式：tflite_cli.py fuse [-h] -i INPUT_PATH [-o OUTPUT] [-p PATTERN [PATTERN ...]]

# 查看 fuse 模块支持的命令
$ python tflite_cli.py fuse --help

# 应用全部融合模式
$ python tflite_cli.py fuse -i model.tflite -o fused.tflite -p all

# 只应用指定模式
$ python tflite_cli.py fuse -i model.tflite -o fused.tflite -p fuse_pad_conv
```

### 2.3 逐层调试

完整工作流：

1. 生成参考数据：在Python 推理代码末尾调用`dump_layer_by_layer_data()` 生成 `ref.bin`。
2. MCU 端生成数据 ：在 TFLM 端调用 `DumpLayerByLayerData()` 生成 `mcu.bin`。
3. 对比：运行 `debug layer-by-layer`：

```bash
# 命令格式：tflite_cli.py debug [-h] {layer-by-layer,toheader,to_soc_test_cases} ...

# 查看 debug 模块支持的命令
$ python tflite_cli.py debug --help

# 逐层误差对比（默认 rtol=1e-5, atol=1e-8）
$ python tflite_cli.py debug layer-by-layer --ref ref.bin --test mcu.bin

# 自定义容差
$ python tflite_cli.py debug layer-by-layer --ref ref.bin --test mcu.bin --rtol 1e-3 --atol 1e-6
```

将参考/测试数据转为 C 数组，供 MCU 端逐层分析：

```bash
$ python tflite_cli.py debug toheader --ref ref.bin -o ref_data.h
$ python tflite_cli.py debug toheader --test mcu.bin -o mcu_data.h

# 只导出某一层（layer_number，0 起始），例如只导出 layer 2 的 tensor
$ python tflite_cli.py debug toheader --ref ref.bin -o ref_data_layer2.h --layer 2
```

**NACC 日志转 soc_test_cases ：**

`Components/tflm/libnacc/` 下的算子在 `DEBUG` 置 1 后会打印这一层算子的日志，经过脚本处理可以把它直接还原成
`soc_test_cases/ns_core0/NACC/nacc0/<用例>/layerN/` 下的头文件，这样可以进行单层测试仿真。

```bash
# 命令格式：tflite_cli.py debug to_soc_test_cases [-h] log [--out OUT] [--op OP]
#            [--values-per-line N] [--input-batches N] [--broadcast-num N]
#            [--broadcast-mode N] [--shape HxWxC] [--dry-run]

# 自动识别算子，写入该算子对应的 soc_test_cases 目录
$ python tflite_cli.py debug to_soc_test_cases run.log

# 指定输出目录（相对路径按 SDK 根目录解析，与当前工作目录无关）
$ python tflite_cli.py debug to_soc_test_cases run.log \
      --out soc_test_cases/ns_core0/NACC/nacc0/Nacc_avg_pool

# requantize / logistic 日志只有元素个数，用 --shape 给出真实形状
$ python tflite_cli.py debug to_soc_test_cases run.log --op logistic --shape 8x8x64

# 大数组每行 8 个值；只解析校验不生成
$ python tflite_cli.py debug to_soc_test_cases run.log --values-per-line 8
$ python tflite_cli.py debug to_soc_test_cases run.log --dry-run
```



### 2.4 推理代码生成

```bash
# 命令格式：tflite_cli.py codegen [-h] -i INPUT_PATH [-o OUTPUT]

# 查看 codegen 模块支持的命令
$ python tflite_cli.py codegen --help

# 生成到与模型同名的目录（如 model/）
$ python tflite_cli.py codegen -i model.tflite

# 指定输出目录
$ python tflite_cli.py codegen -i model.tflite -o my_project
```

生成结构：

```sh
model/
└── src/
    ├── Makefile                             # nuclei-sdk 构建文件
    ├── model_model_data.cc/.h               # 模型 C 数组
    └── model_test.cc                        # 推理测试（op resolver + 随机输入 + 输出处理）
```

`model_test.cc` 会自动解析模型的输入张量（形状与类型），并填充与输入尺寸一致的
伪随机数（例如输入为 `1×128×128×3` 时填充 49152 个随机值）；算子注册与输出打印也都内联在该文件中。

生成的工程用 nuclei-sdk 构建：

```bash
cd model/src
make NUCLEI_SDK_ROOT=/path/to/nuclei-aisdk   # 若生成目录不在 SDK 内，需显式指定 SDK 根目录
```

**注意：** 融合后的模型需要添加自定义算子，见`tflm/examples/yolov8n_fused`用例

### 2.5 ONNX 转换

onnx2tf 需要 `Python ≥ 3.12 + numpy 2.x + TensorFlow 2.21`:

**安装环境依赖：**

~~~sh
$ cd Components/tflm/tflite-tools 
$ python3.12 -m venv venv_onnx
$ source venv_onnx/bin/activate

# 安装python3.12
$ sudo apt update
$ sudo apt install python3.12 python3.12-venv python3.12-dev -y

# 1. 用内置模块强制升级/重装 pip
$ python3.12 -m ensurepip --upgrade

# 2. 重新安装依赖
$ python3.12 -m pip install -r requirements-onnx.txt
~~~



转换命令如下：

```bash
# 浮点模型：生成 FP32 / FP16 两个 .tflite
$ python3.12 tflite_cli.py convert -i model.onnx

# INT8 全整型量化：用 data/ 下的图片做校准，结果写入 model_tflite/
$ python3.12 tflite_cli.py convert -i model.onnx -o model_tflite --int8 --calib-dir data --calib-count 100

# 指定输出目录，并把推荐的模型另存为易记的文件名
$ python3.12 tflite_cli.py convert -i model.onnx -o model_tflite --int8 --calib-dir data \
    --tflite-out model_tflite/model_int8.tflite

# 已有 NHWC 校准数据（.npy，第一维为样本数）时跳过图片预处理
$ python3.12 tflite_cli.py convert -i model.onnx --int8 --calib-file calib_data.npy

# 转换后直接分析 / 生成推理工程
$ python3.12 tflite_cli.py analyze -i model_tflite/model_full_integer_quant.tflite
$ python3.12 tflite_cli.py codegen -i model_tflite/model_full_integer_quant.tflite -o model_proj
```

常用选项：

| 选项 | 说明 |
|---|---|
| `-i INPUT_PATH` | 输入 ONNX 文件 |
| `-o OUTPUT` | 输出目录（默认与 ONNX 同名的目录） |
| `--int8` | 生成全整型量化模型，必须配合 `--calib-dir` 或 `--calib-file` |
| `--calib-dir DIR` | 校准图片目录（jpg/jpeg/png/bmp） |
| `--calib-file FILE` | 直接指定 NHWC 校准 `.npy`（第一维为样本数） |
| `--calib-count N` | 参与校准的图片数量（默认 100） |
| `--ext EXT [...]` | 校准图片扩展名（默认 jpg jpeg png bmp） |
| `--scale S` | 像素值除以 S 后参与校准（默认 255，即归一化到 [0, 1]；`--scale 1` 保留 0~255） |
| `--mean` / `--std` | 逐通道均值/标准差，例如 `--mean 0.485 0.456 0.406 --std 0.229 0.224 0.225`（ImageNet 预处理） |
| `--quant-type` | `per-tensor`（默认）或 `per-channel` |
| `--tflite-out PATH` | 把推荐的 `.tflite` 复制到该路径（便于后续脚本引用固定文件名） |
| `--no-check` | 跳过 ONNX/TF 输出一致性检查（避免联网下载测试数据） |

说明：

- `--calib-dir` 只支持 NCHW 4 维、通道数为 1 或 3 的图像输入，图片会缩放到模型的
  高×宽；其它输入形状请用 `--calib-file` 提供 `[N, H, W, C]`（或与模型输入一致的
  样本形状）的 `.npy`。
- `--int8` 推荐的 `*_full_integer_quant.tflite` 输入/输出都是 INT8，适合直接喂给
  TFLM；`*_integer_quant.tflite` 的输入/输出仍是 FP32，需要自行做量化/反量化。
- 校准数据与随机测试数据都写在临时目录，转换结束后自动清理。

### 2.6 PyTorch 转换

PyTorch 转换需要单独的 `requirements-torch.txt` 环境（`litert-torch` + `torch ≥ 2.1`，Python ≥ 3.10；Python 环境准备方式同 2.5 节）：

~~~sh
$ cd Components/tflm/tflite-tools
$ python3.12 -m venv venv_torch
$ source venv_torch/bin/activate

$ python3.12 -m pip install -r requirements-torch.txt
~~~

支持的输入模型：

- `torch.export.save(...)` 保存的 `.pt2`（ExportedProgram），推荐使用：litert-torch 内部就是通过 `torch.export` 转换的；
- `torch.save(model, path)` 保存的完整 `nn.Module`；
- 不支持只含权重的 `state_dict`（缺少模型结构，无法导出计算图）；
- 不支持 TorchScript（`torch.jit.script/trace`）：litert-torch 会报
  `Exporting a ScriptModule is not supported`，请先用 `torch.export` 导出成 `.pt2`。

转换命令如下：

```bash
# 1) 浮点模型（只转换，不量化）
$ python3 tflite_cli.py convert -i model.pt --framework pytorch \
    --input-shape 1 3 32 32 --quantize none

# 2) 动态范围量化（权重 INT8，激活运行时量化，无需校准数据）
$ python3 tflite_cli.py convert -i model.pt --framework pytorch \
    --input-shape 1 3 32 32 --quantize dynamic -o model_dynamic.tflite

# 3) 静态 INT8 全整型量化：用 calib_images/ 下的图片做校准
$ python3 tflite_cli.py convert -i model.pt --framework pytorch \
    --input-shape 1 3 32 32 --quantize int8 --calib-dir calib_images --calib-count 100 \
    --tflite-out model_int8.tflite

# 4) 已有 NCHW 校准数据（.npy，第一维为样本数）时跳过图片预处理
$ python3 tflite_cli.py convert -i model.pt --framework pytorch \
    --input-shape 1 3 32 32 --calib-file calib_nchw.npy --calib-count 100 \
    --tflite-out model_int8.tflite

# 5) 转换后直接分析 / 生成推理工程
$ python3 tflite_cli.py analyze -i model_int8.tflite
$ python3 tflite_cli.py codegen -i model_int8.tflite -o model_proj
```

PyTorch 相关选项：

| 选项 | 说明 |
|---|---|
| `--framework pytorch` | 选择 PyTorch 输入（默认 `onnx`） |
| `--input-shape N C H W [...]` | 模型输入形状（PyTorch 必填），用于 trace 与 shape 推断 |
| `--input-dtype` | 输入 dtype：`float32`（默认）/ `float16` / `int32` / `int64` |
| `--quantize` | `int8`（默认，静态全整型）/ `dynamic`（动态范围）/ `none`（浮点） |
| `--calib-dir DIR` | 静态 INT8 校准图片目录（jpg/jpeg/png/bmp） |
| `--calib-file FILE` | 直接指定 NCHW `[N, C, H, W]` 校准 `.npy` |
| `--calib-count N` | 参与校准的图片数量（默认 100） |
| `--scale S` | 校准图片像素除以 S（默认 255，即归一化到 [0, 1]） |
| `--mean` / `--std` | 逐通道均值/标准差，按 `(pixel / scale - mean) / std` 预处理 |
| `--quant-type` | 权重量化粒度，PyTorch 默认 `per-channel`（ONNX 默认 `per-tensor`） |
| `-o OUTPUT` | 输出 `.tflite` 路径或目录；为目录时命名为 `<模型名>_<quant>.tflite` |
| `--tflite-out PATH` | 明确指定最终 `.tflite` 路径（优先级高于 `-o`） |
| `--no-check` | 跳过导出后的 TFLite 冒烟推理检查 |

说明：

- 静态 `int8` 必须提供 `--calib-dir` 或 `--calib-file`；`dynamic` 不需要校准数据。
- 校准数据采用 PyTorch 的 NCHW 布局，与 ONNX 转换使用的 `[N, H, W, C]` 不同。
- 量化采用 PyTorch PT2E 流程：`PT2EQuantizer` + `get_symmetric_quantization_config()`，激活 per-tensor、权重按 `--quant-type` 量化。
- 转换结束后默认用 `tf.lite.Interpreter` 加载并推理一次做冒烟检查，成功时打印输入 dtype 与输出 shape；`--no-check` 可关闭。
- 模型需要能被 `torch.export` 导出；不支持 TorchScript（`torch.jit.script/trace`），若 `torch.export` 失败请改用 `torch.export.export(...)` 保存为 `.pt2` 后再转换。
- `torch.load` 加载 `.pt` 时会执行 pickle，请只转换来源可信的模型文件。

### 2.7 自动化压力测试 (`stress`)

如果希望对NACC进行压测，可以使用 tflite-tools的 `stress` 模块。

其实现的流程为：对于某个已经量化好的模型，一方面运行在 FPGA或芯片上（带NACC加速），另一方面运行在qemu上（不带NACC加速），然后对比两者的输出，如果输出比对通过，说明NACC工作正常（注意存在合理误差）。

**注意：** 要注意如下参数要修改正确，FPGA log要通过串口工具或者脚本自动保存为文件

~~~python
# Leave it as None to require --fpga-log on the command line.
FPGA_LOG: Optional[Path] = “/path/to/fpga_log.log”

# 注意 GDBREMOTE 是否正确
FPGA_TEST_SCRIPT = (
    'time make SOC=ns_core0 CORE=n300f ARCH_EXT= GDBREMOTE="localhost:3333" '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 clean && '
    'time make SOC=ns_core0 CORE=n300f ARCH_EXT= GDBREMOTE="localhost:3333" '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 upload'
)

QEMU_TEST_SCRIPT = (
    'time make SOC=evalsoc CORE=n300f ARCH_EXT= '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=0 clean && '
    'time make SOC=evalsoc CORE=n300f ARCH_EXT= '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=0 run_qemu'
)
~~~



测试命令：

```bash
# 命令格式：tflite_cli.py stress [-h] {run,retest,compare,extract} ...

# 递归测试一个模型目录（codegen -> 上板 -> QEMU -> 比对）
# --fpga-log 指定 minicom 串口日志（也可在 stress.py 顶部直接给 FPGA_LOG 赋值）
$ python tflite_cli.py stress run ./models/ --fpga-log /path/to/uart.log

# 单个模型；只打印计划不执行
$ python tflite_cli.py stress run model.tflite
$ python tflite_cli.py stress run ./models/ --dry-run

# 复用已生成工程，跳过 codegen
$ python tflite_cli.py stress run ./generated_project --skip-codegen

# 自动复测：首轮结束后对 FAIL/ERROR 的模型再跑 --retry 轮（每轮只重跑仍未通过的）
$ python tflite_cli.py stress run ./models/ --retry 2

# 单独复测：读取上次报表 summary.json，只重跑 FAIL/ERROR 的模型，结果写入新的 *_retest 报表
$ python tflite_cli.py stress retest ./models/auto_test_reports/20261225_100000 \
      --fpga-log /path/to/uart.log --retry 1

# 离线对比两份日志 / 截取 Output tensor
$ python tflite_cli.py stress compare qemu.log fpga.log
$ python tflite_cli.py stress extract qemu.log -o qemu.golden.log

# 简写：也接受省略 stress 的旧写法（等价于 stress run/compare/extract）
$ python tflite_cli.py run ./models/ --fpga-log /path/to/uart.log
```

工作流程：

1. `tflite_cli.py codegen -i MODEL -o PROJECT` 生成工程；
2. 执行内置的 `FPGA_TEST_SCRIPT`（`make ... clean && make ... upload`）把工程下载到板子并运行；
3. 测试人员用 minicom 把串口输出重定向到日志文件（`--fpga-log` 或模块顶部 `FPGA_LOG`）；
4. 脚本按本次运行的 `NACC_RUN_ID` 截取 Output tensor 段（旧日志内容自动忽略）；
5. 执行内置的 `QEMU_TEST_SCRIPT`（`make ... clean && make ... run_qemu`）得到 golden 输出；
6. 逐值比对（默认精确相等，可用 `--atol` 放宽容差），在输入模型/目录下生成
   `auto_test_reports/<时间戳>/` 报表。

复测（FAIL/ERROR 重跑）：

- **`run --retry N`**：首轮全部跑完后，自动对状态为 `FAIL`/`ERROR` 的模型再跑，最多 N 轮；
  某轮全部 PASS 即提前停止。复测产物写到同一报表目录下的 `<NNN>_<模型>_retry<K>/` 子目录，
  `summary.json` / `summary.csv` 中的 `attempts` 记录最终重试次数。
- **`retest <报表>`**：离线复测。读取对应 `summary.json`，只挑出 `FAIL`/`ERROR` 的条目重新运行，
  结果写入同级的新目录 `<时间戳>_retest/`（可用 `--report-dir` 指定根目录，`--dry-run` 仅打印计划）。
  同样支持 `--retry N`、`--atol`、`--fpga-log`、`--skip-codegen`。
  `<报表>` 可以传：
  - 具体报表目录：`.../auto_test_reports/20261225_100000`
  - 报表根目录：`.../auto_test_reports`（自动使用 `latest` 链接，否则取最新时间戳的子目录，并打印所选目录）
  - `summary.json` 文件路径
  - 模型工作目录（如 `./stress`）：自动查找其中的 `auto_test_reports/` 并按上面的规则选取报表
  - 自动选取时会优先选择**仍含 `FAIL`/`ERROR` 的报表**（`--dry-run` 生成的空计划或全部通过的 retest 报表会被跳过），
    因此先 `--dry-run` 再正式复测不会误选到 dry-run 生成的报表；dry-run 也不会更新 `latest` 链接
- 只有 `FAIL`、`ERROR` 会被复测；`PASS` 和 `DRY-RUN` 不会重跑。
