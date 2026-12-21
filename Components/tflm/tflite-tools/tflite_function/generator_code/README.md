# generator_code

将 `.tflite` 模型生成一份初版 nuclei-sdk TFLM 推理工程。

## 用法

通过 `tflite_cli.py` 的 `codegen` 子命令调用（推荐）：

```bash
python tflite_cli.py codegen -i model.tflite [-o output_dir]
```

也可作为 Python API 使用：

```python
from tflite_function import generate_inference_code

generate_inference_code("model.tflite", "my_project")
```

## 生成内容

```
model/
└── src/
    ├── Makefile               # nuclei-sdk 构建文件
    ├── model_model_data.cc/.h # 模型 C 数组
    └── model_test.cc          # 推理测试（op resolver + 随机输入 + 输出处理）
```

`model_test.cc` 会解析模型的输入张量（形状与类型），填充与输入尺寸一致的伪随机数；
解析模型的算子，内联生成 `TF_LITE_ASSERT(op_resolver.AddXxx() == kTfLiteOk);` 注册调用；
输出打印部分结果。

## 目录说明

- `generate_cc_arrays.py` — 将模型转换为 C 数组
- `templates.py` — nuclei-sdk 工程模板
- `main.py` — 生成逻辑入口（`generate_inference_code()`，含算子解析与 op resolver 展开）
