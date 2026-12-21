#!/bin/env python3
"""Generate mnist_ref_data.bin from the MNIST TFLite model using TF Lite runtime.

This script runs the model with experimental_preserve_all_tensors=True, extracts
every operator's output tensor data, and serializes it as a flatbuffer compatible
with ModelTestData (the same format produced by mnist_test.cc).
"""

import os
import sys
import cv2
import numpy as np
import flatbuffers

# Use TF's built-in TFLite schema for parsing the model flatbuffer
from tensorflow.lite.python import schema_py_generated as tflite_schema_fb

# ── Tensor type mapping ──

TENSOR_TYPE_ENUM = {
    'float32': 0, 'float16': 1, 'int32': 2, 'uint8': 3, 'int64': 4,
    'bytes': 5, 'bool': 6, 'int16': 7, 'complex64': 8, 'int8': 9,
    'float64': 10, 'complex128': 11, 'uint64': 12, 'uint32': 15, 'uint16': 16,
}

def _dtype_to_enum(dtype):
    """Convert numpy dtype to TensorTypes enum value."""
    name = np.dtype(dtype).name
    return TENSOR_TYPE_ENUM.get(name, 0)


# Default assets of the standalone entry point (SDK MNIST example).
_MNIST_EXAMPLE_DIR = os.path.normpath(os.path.join(
    os.path.dirname(os.path.abspath(__file__)), '..', '..', 'examples', 'mnist'))
DEFAULT_MODEL_PATH = os.path.join(_MNIST_EXAMPLE_DIR, 'pretrained_models',
                                  'st_mnist_v1_28_tfs_int8.tflite')
DEFAULT_IMAGE_PATH = os.path.join(_MNIST_EXAMPLE_DIR, 'script',
                                  '47_label_5.png')

# Build reverse lookup for BuiltinOperator enum values -> names
_BUILTIN_OP_REVERSE = {}
for _name in dir(tflite_schema_fb.BuiltinOperator()):
    if _name.isupper() and not _name.startswith('_'):
        _val = getattr(tflite_schema_fb.BuiltinOperator(), _name)
        if isinstance(_val, int):
            _BUILTIN_OP_REVERSE[_val] = _name


def _builtin_op_name(code):
    """Get the name string for a builtin operator code."""
    return _BUILTIN_OP_REVERSE.get(code, f'BUILTIN_{code}')


# ── FlatBuffer serialization (ModelTestData format) ──

def serialize_to_flatbuffer(subgraph_tensors, output_path):
    """Serialize per-operator tensor data to flatbuffer .bin file.

    Args:
        subgraph_tensors: list of dicts per subgraph:
            {'subgraph_index': int,
             'outputs': [{'tensor_index': int, 'shape': list, 'dtype': np.dtype,
                          'data': bytes, 'layer_number': int}, ...]}
        output_path: path to write the .bin file
    """
    builder = flatbuffers.Builder(4096)

    def _make_offset_vector(builder, offsets):
        """Create a vector of table offsets."""
        builder.StartVector(4, len(offsets), 4)
        for off in reversed(offsets):
            builder.PrependUOffsetTRelative(off)
        return builder.EndVector()

    subgraph_offsets = []
    for sg in subgraph_tensors:
        tensor_offsets = []
        for out in sg['outputs']:
            dtype_val = _dtype_to_enum(out['dtype'])
            shape_arr = np.array(out['shape'], dtype=np.int32)

            shape_vec = builder.CreateNumpyVector(shape_arr)
            data_vec = builder.CreateByteVector(out['data'])

            # TensorData: VT_INPUT_INDEX=4, VT_TENSOR_INDEX=6, VT_SHAPE=8,
            #             VT_DTYPE=10, VT_DATA=12, VT_NUM_BYTES=14, VT_LAYER_NUMBER=16
            builder.StartObject(7)
            builder.PrependUint32Slot(0, out['input_index'], 0)  # -1=output, >=0=input slot
            builder.PrependUint32Slot(1, out['tensor_index'], 0)
            builder.PrependUOffsetTRelativeSlot(2, shape_vec, 0)
            builder.PrependByteSlot(3, dtype_val, 255)  # dtype (int8), default=255 ensures always stored
            builder.PrependUOffsetTRelativeSlot(4, data_vec, 0)
            builder.PrependUint32Slot(5, len(out['data']), 0)  # num_bytes
            builder.PrependUint32Slot(6, out['layer_number'], 0)
            tensor_off = builder.EndObject()
            tensor_offsets.append(tensor_off)

        # SubgraphData: VT_OUTPUTS=4, VT_SUBGRAPH_INDEX=6
        outputs_vec = _make_offset_vector(builder, tensor_offsets)
        builder.StartObject(2)
        builder.PrependUOffsetTRelativeSlot(0, outputs_vec, 0)
        builder.PrependUint32Slot(1, sg['subgraph_index'], 0)
        sg_off = builder.EndObject()
        subgraph_offsets.append(sg_off)

    subgraph_vec = _make_offset_vector(builder, subgraph_offsets)

    # ModelTestData: VT_INPUT_DATA=4, VT_SUBGRAPH_DATA=6
    builder.StartObject(2)
    builder.PrependUOffsetTRelativeSlot(0, 0, 0)         # input_data = empty
    builder.PrependUOffsetTRelativeSlot(1, subgraph_vec, 0)
    root = builder.EndObject()

    builder.Finish(root)

    with open(output_path, 'wb') as f:
        f.write(builder.Output())

    print(f"Written {len(builder.Output())} bytes to {output_path}")


# ── Model execution ──

def load_image(image_path, input_shape=None):
    """Load and preprocess an image for the model's input tensor.

    The image is resized to the model input height/width and converted to
    grayscale (1 channel) or RGB (3 channels). Without ``input_shape`` the
    28x28x1 layout of the MNIST examples is used.
    """
    # cv2.imread cannot open non-ASCII paths on Windows; read the bytes first.
    img = cv2.imdecode(np.fromfile(image_path, dtype=np.uint8),
                       cv2.IMREAD_COLOR)
    if img is None:
        raise FileNotFoundError(f"Cannot read image: {image_path}")

    height, width, channels = 28, 28, 1
    if input_shape is not None and len(input_shape) == 4:
        _, height, width, channels = (int(dim) for dim in input_shape)

    if channels == 1:
        arr = cv2.resize(cv2.cvtColor(img, cv2.COLOR_BGR2GRAY), (width, height))
        arr = np.expand_dims(arr.astype(np.uint8), axis=-1)
    elif channels == 3:
        arr = cv2.resize(cv2.cvtColor(img, cv2.COLOR_BGR2RGB), (width, height))
        arr = arr.astype(np.uint8)
    else:
        raise ValueError(
            f"Unsupported model input channels: {channels} (expected 1 or 3)")

    arr = np.expand_dims(arr, axis=0)
    print(f"Input shape: {arr.shape}, dtype: {arr.dtype}")
    return arr


def enumerate_operator_io(model_path):
    """Use TF's schema to enumerate all operators and their input/output
    tensor indices.

    Returns: list of dicts with 'name', 'inputs' and 'outputs'
             (each a list of tensor indices).
    """
    with open(model_path, 'rb') as f:
        buf = f.read()

    model = tflite_schema_fb.Model.GetRootAs(buf, 0)
    if model.SubgraphsLength() == 0:
        return []

    subgraph = model.Subgraphs(0)

    # Build opcode name lookup
    opcode_names = []
    for i in range(model.OperatorCodesLength()):
        oc = model.OperatorCodes(i)
        builtin = oc.BuiltinCode()
        custom = oc.CustomCode()
        if custom:
            opcode_names.append(custom.decode('utf-8'))
        else:
            opcode_names.append(_builtin_op_name(builtin))

    result = []
    for i in range(subgraph.OperatorsLength()):
        op = subgraph.Operators(i)
        opcode_idx = op.OpcodeIndex()
        if opcode_idx < len(opcode_names):
            name = opcode_names[opcode_idx]
        else:
            name = f'opcode_{opcode_idx}'

        inputs = [op.Inputs(j) for j in range(op.InputsLength())]
        outputs = [op.Outputs(j) for j in range(op.OutputsLength())]
        result.append({'name': name, 'inputs': inputs, 'outputs': outputs})

    return result


def dump_layer_by_layer_data(interpreter, model_path, output_path, with_inputs=False):
    """Dump per-operator tensor data from an already-invoked TF Lite interpreter.

    Call this at the end of your inference code, after you have set the input
    tensor(s) and called ``interpreter.invoke()``.  It walks every operator in
    the model, records each operator's output (and optionally input) tensors,
    and serializes them into a ModelTestData flatbuffer (.bin) that can be
    compared against MCU-generated data with the layer-by-layer debugger.

    Important:
        The interpreter MUST be created with
        ``experimental_preserve_all_tensors=True``, otherwise intermediate
        tensors are freed after ``invoke()`` and this function raises
        ``ValueError: Tensor data is null``.

    Args:
        interpreter: A ``tf.lite.Interpreter`` that has been allocated and
                     invoked at least once (created with
                     ``experimental_preserve_all_tensors=True``).
        model_path:  Path to the .tflite model file (used to enumerate the
                     operators and their tensor indices).
        output_path: Path to write the output .bin flatbuffer.
        with_inputs: If True, also record each operator's input tensors
                     (default: False, outputs only).
    """
    # Enumerate operators from the model schema
    op_details = enumerate_operator_io(model_path)
    print(f"\nFound {len(op_details)} operators")

    # Build tensor detail lookup
    all_tensor_details = {d['index']: d for d in interpreter.get_tensor_details()}

    def _collect_tensor(tensor_idx, input_slot):
        """Return a TensorData dict for *tensor_idx*, or None if not found."""
        if tensor_idx not in all_tensor_details:
            return None
        td = interpreter.get_tensor(tensor_idx)
        arr = td if isinstance(td, np.ndarray) else np.array(td)
        return {
            'tensor_index': tensor_idx,
            'input_index': input_slot,      # 0xFFFFFFFF for outputs
            'shape': list(arr.shape),
            'dtype': arr.dtype,
            'data': arr.tobytes(),
        }

    outputs = []
    for op_idx, op in enumerate(op_details):
        # ── inputs (only when requested) ──
        if with_inputs:
            for slot, inp_idx in enumerate(op['inputs']):
                entry = _collect_tensor(inp_idx, slot)
                if entry is None:
                    print(f"  Layer {op_idx}: {op['name']:<20} "
                          f"  input[{slot}] tensor={inp_idx} NOT FOUND, skipping")
                    continue
                entry['layer_number'] = op_idx
                print(f"  Layer {op_idx}: {op['name']:<20} "
                      f"  input[{slot}] tensor={inp_idx}, "
                      f"shape={entry['shape']}, dtype={entry['dtype']}")
                outputs.append(entry)

        # ── outputs ──
        for out_idx in op['outputs']:
            entry = _collect_tensor(out_idx, 0xFFFFFFFF)
            if entry is None:
                print(f"  Layer {op_idx}: {op['name']:<20} "
                      f"  output tensor={out_idx} NOT FOUND, skipping")
                continue
            entry['layer_number'] = op_idx
            print(f"  Layer {op_idx}: {op['name']:<20} "
                  f"  output tensor={out_idx}, "
                  f"shape={entry['shape']}, dtype={entry['dtype']}")
            outputs.append(entry)

    subgraph_tensors = [{'subgraph_index': 0, 'outputs': outputs}]

    serialize_to_flatbuffer(subgraph_tensors, output_path)


def generate_ref_data(model_path, image_path, output_path, with_inputs=False):
    """Run the model and extract per-operator tensor data.

    Args:
        model_path:  path to the .tflite model file
        image_path:  path to the input PNG image
        output_path: path to write the output .bin flatbuffer
        with_inputs: if True, also record each operator's input tensors
                     (default: False, outputs only)
    """
    import tensorflow as tf

    interpreter = tf.lite.Interpreter(
        model_path=model_path,
        experimental_preserve_all_tensors=True,
    )
    interpreter.allocate_tensors()

    input_details = interpreter.get_input_details()
    output_details = interpreter.get_output_details()

    print(f"Input:  index={input_details[0]['index']}, shape={input_details[0]['shape']}, dtype={input_details[0]['dtype']}")
    print(f"Output: index={output_details[0]['index']}, shape={output_details[0]['shape']}, dtype={output_details[0]['dtype']}")

    # Load and set input
    input_dtype = input_details[0]['dtype']
    if input_dtype != np.uint8:
        raise ValueError(
            f"Unsupported model input dtype: {np.dtype(input_dtype).name} "
            "(image preprocessing only produces uint8 input)")
    input_data = load_image(image_path, input_details[0]['shape'])
    interpreter.set_tensor(input_details[0]['index'], input_data)

    # Invoke
    interpreter.invoke()

    # Dump per-operator data
    dump_layer_by_layer_data(interpreter, model_path, output_path,
                             with_inputs=with_inputs)

    # Final prediction
    output_arr = interpreter.get_tensor(output_details[0]['index'])
    print(f"\nFinal output: {np.squeeze(output_arr)[:10]}...")
    print(f"Prediction: {np.argmax(output_arr)}")


if __name__ == '__main__':
    import argparse

    parser = argparse.ArgumentParser(
        description='Generate per-operator reference data from a TFLite model.')
    parser.add_argument('-m', '--model', default=DEFAULT_MODEL_PATH,
                        help='input .tflite model (default: SDK MNIST example)')
    parser.add_argument('--image', default=DEFAULT_IMAGE_PATH,
                        help='input image (default: SDK MNIST sample image)')
    parser.add_argument('-o', '--output', default='mnist_ref_data.bin',
                        help='output .bin file (default: mnist_ref_data.bin)')
    parser.add_argument('--with-inputs', action='store_true',
                        help='Also record each operator\'s input tensors '
                             '(default: outputs only)')
    args = parser.parse_args()

    for label, path in (('Model', args.model), ('Image', args.image)):
        if not os.path.isfile(path):
            parser.error(f'{label.lower()} not found: {path}')

    print(f"Model:  {args.model}")
    print(f"Image:  {args.image}")
    print(f"Output: {args.output}")
    print(f"Inputs: {'on' if args.with_inputs else 'off (outputs only)'}")

    generate_ref_data(args.model, args.image, args.output,
                      with_inputs=args.with_inputs)
