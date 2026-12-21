"""

SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD

SPDX-License-Identifier: Apache-2.0

"""

import os
import re
import subprocess
import sys

from . import templates
from ..tflite_model import TFLiteModel
from ..tflite.TensorType import TensorType
from ..tflite import Model
from ..tflite.BuiltinOperator import BuiltinOperator

_GENERATOR_DIR = os.path.dirname(os.path.abspath(__file__))
_CC_ARRAYS_SCRIPT = os.path.join(_GENERATOR_DIR, "generate_cc_arrays.py")

_TENSOR_TYPE_NAMES = {v: k for k, v in TensorType.__dict__.items()
                      if not k.startswith("__")}

_OPCODE_NAMES = {v: k for k, v in BuiltinOperator.__dict__.items()
                 if not k.startswith("__")}

# TfLiteTensor::data union field name for each supported tensor type.
_DATA_FIELD = {
    "FLOAT32": "f",
    "FLOAT64": "f64",
    "INT8": "int8",
    "UINT8": "uint8",
    "INT16": "i16",
    "UINT16": "ui16",
    "INT32": "i32",
    "UINT32": "u32",
    "INT64": "i64",
    "UINT64": "u64",
    "BOOL": "b",
}

# Random value expression used to fill the input tensor.
_INPUT_VALUE_EXPR = {
    "FLOAT32": "static_cast<float>(rand()) / RAND_MAX",
    "FLOAT64": "static_cast<double>(rand()) / RAND_MAX",
    "INT8": "static_cast<int8_t>(rand())",
    "UINT8": "static_cast<uint8_t>(rand())",
    "INT16": "static_cast<int16_t>(rand())",
    "UINT16": "static_cast<uint16_t>(rand())",
    "INT32": "static_cast<int32_t>(rand())",
    "UINT32": "static_cast<uint32_t>(rand())",
    "INT64": "static_cast<int64_t>(rand())",
    "UINT64": "static_cast<uint64_t>(rand())",
    "BOOL": "(rand() & 1)",
}

# Custom operators produced by `tflite_cli.py fuse`, mapped to the fused kernels
# shipped with the Nuclei SDK: (header relative to the SDK include root, register
# function). Models without these opcodes are unaffected.
_CUSTOM_OP_KERNEL_DIR = "tensorflow/lite/micro/kernels/nmsis_nn"
_CUSTOM_OP_KERNELS = {
    "CONV_2D_SILU": ("fused_pad_conv2d_silu.h", "Register_CONV_2D_SILU"),
    "PAD_CONV_2D": ("fused_pad_conv2d.h", "Register_PAD_CONV_2D"),
    "PAD_DEPTHWISE_CONV_2D": ("fused_pad_depthwise_conv.h", "Register_PAD_DEPTHWISE_CONV_2D"),
    "PAD_MAX_POOL_2D": ("fused_pad_pooling.h", "Register_PAD_MAX_POOL_2D"),
    "PAD_AVERAGE_POOL_2D": ("fused_pad_pooling.h", "Register_PAD_AVERAGE_POOL_2D"),
}


# Resolver method names that do not follow the generic CamelCase rule above
# (key = generically formatted name, value = TFLM MicroMutableOpResolver name).
_ADD_OP_NAME_FIXUPS = {
    "BatchMatmul": "BatchMatMul",   # BATCH_MATMUL  -> AddBatchMatMul
    "Cumsum": "CumSum",             # CUMSUM        -> AddCumSum
    "Padv2": "PadV2",               # PADV2         -> AddPadV2
}


def _add_op_name(op_name):
    """Convert a builtin operator name (e.g. CONV_2D) to an Add method (AddConv2D)."""
    word = op_name.replace("TFLite", "")
    parts = re.split(r"_|-", word)
    formatted = ""
    for part in parts:
        if len(part) > 1:
            if part[0].isalpha():
                formatted += part[0].upper() + part[1:].lower()
            else:
                formatted += part.upper()
        else:
            formatted += part.upper()
    formatted = _ADD_OP_NAME_FIXUPS.get(formatted, formatted)
    formatted = formatted.replace("Lstm", "LSTM")
    return "Add" + formatted


def _extract_op_registrations(model_bytes):
    """Return (builtin_add_methods, custom_op_names) for the model's operators.

    Custom opcodes are only accepted when the Nuclei SDK ships a fused kernel for
    them (see ``_CUSTOM_OP_KERNELS``); anything else raises, since the generated
    project could not link.
    """
    model = Model.Model.GetRootAsModel(model_bytes, 0)
    subgraph = model.Subgraphs(0)

    op_names = set()
    custom_op_names = set()
    for i in range(subgraph.OperatorsLength()):
        op = subgraph.Operators(i)
        opcode = model.OperatorCodes(op.OpcodeIndex())

        custom_code = opcode.CustomCode()
        if custom_code is not None:
            name = custom_code.decode('utf-8')
            if name not in _CUSTOM_OP_KERNELS:
                raise RuntimeError(
                    f"Custom operator '{name}' has no fused kernel in the Nuclei "
                    f"SDK. Supported custom operators: "
                    f"{', '.join(sorted(_CUSTOM_OP_KERNELS))}. Register it "
                    f"manually in the generated op resolver."
                )
            custom_op_names.add(name)
            continue

        builtin_code = max(opcode.BuiltinCode(), opcode.DeprecatedBuiltinCode())
        name = _OPCODE_NAMES.get(builtin_code)
        if name is None:
            raise RuntimeError(f"Unknown builtin operator code: {builtin_code}")
        op_names.add(name)

    add_ops = [_add_op_name(name) for name in sorted(op_names)]
    return add_ops, sorted(custom_op_names)


def _extract_array_name(model_data_cc):
    with open(model_data_cc, "r") as file:
        cpp_content = file.read()

    match = re.search(r"const\s+unsigned\s+char\s+(\w+)\[\]", cpp_content)
    if not match:
        raise RuntimeError(f"Could not find model array name in {model_data_cc}")
    return match.group(1)


def _format_model_data_cc(model_data_cc):
    """Normalise hex values in the generated model data array to 4 digits."""
    with open(model_data_cc, "r+") as file:
        cpp_code = file.read()

        start_index = cpp_code.find("alignas(16) const unsigned char")
        end_index = cpp_code.find("};", start_index)

        array_string = cpp_code[start_index:end_index]
        elements = [element.strip() for element in array_string.split(",")]

        formatted_elements = []
        for element in elements:
            if len(element) == 3:
                if element == "0x0":
                    element = "0x00"
                else:
                    element = element[:2] + "0" + element[2:]
            formatted_elements.append(element)

        formatted_array_lines = []
        for i in range(0, len(formatted_elements), 12):
            line_elements = formatted_elements[i : i + 12]
            formatted_array_lines.append(", ".join(line_elements))

        formatted_array_string = ",\n".join(formatted_array_lines)

        formatted_cpp_code = (
            cpp_code[:start_index] + formatted_array_string + cpp_code[end_index:]
        )

        file.seek(0)
        file.truncate()
        file.write(formatted_cpp_code)


def _input_fill_info(input_tensor):
    """Return (shape_string, num_elements, data_field, value_expr) for the input."""
    type_name = _TENSOR_TYPE_NAMES.get(input_tensor.type)
    if type_name not in _DATA_FIELD:
        raise RuntimeError(
            f"Unsupported model input type '{type_name}' for random-input "
            f"generation. Supported types: {', '.join(sorted(_DATA_FIELD))}"
        )

    shape = [int(dim) for dim in input_tensor.shape]
    num_elements = 1
    for dim in shape:
        num_elements *= dim

    shape_string = ", ".join(str(dim) for dim in shape)
    return (
        shape_string,
        num_elements,
        _DATA_FIELD[type_name],
        _INPUT_VALUE_EXPR[type_name],
    )


def _output_block(output_tensor):
    """Return the C++ block that prints the model output."""
    type_name = _TENSOR_TYPE_NAMES.get(output_tensor.type)
    if type_name not in _DATA_FIELD:
        return f"  // {type_name} output is not pretty-printed by this generated code."

    field = _DATA_FIELD[type_name]
    return (
        "  int num_values = 1;\n"
        "  for (int i = 0; i < output->dims->size; ++i) {\n"
        "    num_values *= output->dims->data[i];\n"
        "  }\n"
        "  printf(\"Output tensor has %d values.\\n\", num_values);\n"
        "\n"
        "  const int kMaxPrint = 10000;\n"
        "  int to_print = num_values < kMaxPrint ? num_values : kMaxPrint;\n"
        "  printf(\"  showing first %d values:\\n\", to_print);\n"
        "  for (int i = 0; i < to_print; ++i) {\n"
        f"    printf(\"  [%d] = %f\\n\", i, static_cast<double>(output->data.{field}[i]));\n"
        "  }"
    )


def generate_inference_code(model_path, output_dir=None):
    """Generate an initial nuclei-sdk TFLM inference project from a .tflite model.

    Produces a project directory (named after the model by default) containing
    a `src/` component:

    - ``<name>_model_data.cc/.h`` — the model as a C array
    - ``<name>_test.cc`` — inference test (op resolver, random input, output handling)
    - ``Makefile`` — nuclei-sdk build file

    :param model_path: Path to the input .tflite model.
    :param output_dir: Output project directory. Defaults to the model name.
    :return: The absolute path of the generated project directory.
    """
    model_path = os.path.abspath(model_path)
    if not os.path.isfile(model_path):
        raise FileNotFoundError(f"Model not found: {model_path}")

    model_name = os.path.splitext(os.path.basename(model_path))[0]
    model_dir = os.path.dirname(model_path)

    if output_dir is None:
        output_dir = model_name
    output_dir = os.path.abspath(output_dir)

    src_dir = os.path.join(output_dir, "src")
    os.makedirs(src_dir, exist_ok=True)

    # Convert the model to a C array.
    subprocess.run(
        [sys.executable, _CC_ARRAYS_SCRIPT, src_dir, os.path.basename(model_path)],
        cwd=model_dir,
        check=True,
    )

    model_data_cc = os.path.join(src_dir, f"{model_name}_model_data.cc")
    array_name = _extract_array_name(model_data_cc)
    _format_model_data_cc(model_data_cc)

    # Determine operators and input / output tensor information.
    tflite_model = TFLiteModel.load_from_file(model_path)
    add_ops, custom_ops = _extract_op_registrations(tflite_model.model_bytes)
    if not tflite_model.model_graph.inputs:
        raise RuntimeError(f"Model has no input tensors: {model_path}")
    input_shape, input_elements, input_field, input_value_expr = \
        _input_fill_info(tflite_model.model_graph.inputs[0])
    output_block = _output_block(tflite_model.model_graph.outputs[0])

    # Makefile.
    makefile = templates.makefile_template.substitute(model_name=model_name)

    # Inference test program.
    add_calls = "\n".join(
        [f"  TF_LITE_ASSERT(op_resolver.{op}() == kTfLiteOk);" for op in add_ops]
        + [
            f"  TF_LITE_ASSERT(op_resolver.AddCustom(\"{name}\", "
            f"tflite::{_CUSTOM_OP_KERNELS[name][1]}()) == kTfLiteOk);"
            for name in custom_ops
        ]
    )
    extra_includes = "".join(
        f"#include \"{_CUSTOM_OP_KERNEL_DIR}/{_CUSTOM_OP_KERNELS[name][0]}\"\n"
        for name in custom_ops
    )
    test_cc = templates.test_template.substitute(
        model_name=model_name,
        array_name=array_name,
        num_ops=len(add_ops) + len(custom_ops),
        add_calls=add_calls,
        extra_includes=extra_includes,
        input_shape=input_shape,
        input_elements=input_elements,
        input_field=input_field,
        input_value_expr=input_value_expr,
        output_block=output_block,
    )

    with open(os.path.join(src_dir, "Makefile"), "w") as file:
        file.write(makefile)
    with open(os.path.join(src_dir, f"{model_name}_test.cc"), "w") as file:
        file.write(test_cc)

    return output_dir
