#!/bin/env python3
"""Compare mnist_test_data.bin (from C++ TFLM) with mnist_ref_data.bin (from TF Lite).

Parses both flatbuffer files in ModelTestData format, matches tensors by
(subgraph_index, layer_number, tensor_index), and reports per-layer accuracy
metrics.
"""

import os
import sys
import struct
import numpy as np

# Tensor types enum matching layer_by_layer_schema_generated.h
TENSOR_TYPE_TO_NUMPY = {
    0:  np.float32,
    1:  np.float16,
    2:  np.int32,
    3:  np.uint8,
    4:  np.int64,
    5:  np.bytes_,
    6:  np.bool_,
    7:  np.int16,
    8:  np.complex64,
    9:  np.int8,
    10: np.float64,
    11: np.complex128,
    12: np.uint64,
    13: None,
    14: None,
    15: np.uint32,
    16: np.uint16,
    17: np.int8,    # INT4
    18: np.float16, # BFLOAT16
}

TENSOR_TYPE_NAME = {
    0: 'FLOAT32', 1: 'FLOAT16', 2: 'INT32', 3: 'UINT8', 4: 'INT64',
    5: 'STRING', 6: 'BOOL', 7: 'INT16', 8: 'COMPLEX64', 9: 'INT8',
    10: 'FLOAT64', 11: 'COMPLEX128', 12: 'UINT64', 13: 'RESOURCE',
    14: 'VARIANT', 15: 'UINT32', 16: 'UINT16', 17: 'INT4', 18: 'BFLOAT16',
}


def read_u32(buf, offset):
    return struct.unpack_from('<I', buf, offset)[0]


def read_i32(buf, offset):
    return struct.unpack_from('<i', buf, offset)[0]


def read_i16(buf, offset):
    return struct.unpack_from('<h', buf, offset)[0]


def read_u16(buf, offset):
    return struct.unpack_from('<H', buf, offset)[0]


def read_i8(buf, offset):
    return struct.unpack_from('<b', buf, offset)[0]


def read_offset(buf, offset):
    """Read a flatbuffer uoffset and return absolute offset."""
    return offset + read_u32(buf, offset)


def get_table_field(buf, table_root, vtable_slot):
    """Read an offset field from a flatbuffer table.

    Returns absolute offset, or 0 if absent/empty.
    """
    soffset = read_i32(buf, table_root)
    vtable_off = table_root - soffset
    vtable_size = read_u16(buf, vtable_off)

    field_pos = 4 + vtable_slot * 2
    if field_pos + 2 > vtable_size:
        return 0
    field_off = read_u16(buf, vtable_off + field_pos)
    if field_off == 0:
        return 0

    # Read the stored offset value; if it's 0, the vector/table is empty
    stored_val = read_u32(buf, table_root + field_off)
    if stored_val == 0:
        return 0
    return table_root + field_off + stored_val


def get_table_field_int(buf, table_root, vtable_slot, default=0):
    """Read a scalar int field from a flatbuffer table (uint32)."""
    soffset = read_i32(buf, table_root)
    vtable_off = table_root - soffset
    vtable_size = read_u16(buf, vtable_off)

    field_pos = 4 + vtable_slot * 2
    if field_pos + 2 > vtable_size:
        return default
    field_off = read_u16(buf, vtable_off + field_pos)
    if field_off == 0:
        return default

    return read_u32(buf, table_root + field_off)


def get_table_field_byte(buf, table_root, vtable_slot, default=0):
    """Read a scalar int8 field from a flatbuffer table."""
    soffset = read_i32(buf, table_root)
    vtable_off = table_root - soffset
    vtable_size = read_u16(buf, vtable_off)

    field_pos = 4 + vtable_slot * 2
    if field_pos + 2 > vtable_size:
        return default
    field_off = read_u16(buf, vtable_off + field_pos)
    if field_off == 0:
        return default

    return read_i8(buf, table_root + field_off)


def read_vector_offsets(buf, vec_offset):
    """Read a flatbuffer vector of offsets. Returns list of absolute offsets."""
    if vec_offset == 0:
        return []
    length = read_u32(buf, vec_offset)
    offsets = []
    for i in range(length):
        offsets.append(read_offset(buf, vec_offset + 4 + i * 4))
    return offsets


def read_int_vector(buf, vec_offset):
    """Read a flatbuffer vector of int32. Returns list of ints."""
    if vec_offset == 0:
        return []
    length = read_u32(buf, vec_offset)
    return [read_i32(buf, vec_offset + 4 + i * 4) for i in range(length)]


def read_byte_vector(buf, vec_offset):
    """Read a flatbuffer vector of uint8. Returns bytes."""
    if vec_offset == 0:
        return b''
    length = read_u32(buf, vec_offset)
    return bytes(buf[vec_offset + 4:vec_offset + 4 + length])


def parse_tensor_data(buf, td_offset):
    """Parse a TensorData table.

    Slots: 0=input_index, 1=tensor_index, 2=shape, 3=dtype, 4=data,
           5=num_bytes, 6=layer_number
    """
    return {
        'input_index':  get_table_field_int(buf, td_offset, 0, 0xFFFFFFFF),
        'tensor_index': get_table_field_int(buf, td_offset, 1),
        'shape':        read_int_vector(buf, get_table_field(buf, td_offset, 2)),
        'dtype':        get_table_field_byte(buf, td_offset, 3),
        'data':         read_byte_vector(buf, get_table_field(buf, td_offset, 4)),
        'num_bytes':    get_table_field_int(buf, td_offset, 5),
        'layer_number': get_table_field_int(buf, td_offset, 6),
    }


def parse_subgraph_data(buf, sg_offset):
    """Parse a SubgraphData table. Slots: 0=outputs, 1=subgraph_index."""
    outputs_off = get_table_field(buf, sg_offset, 0)
    subgraph_index = get_table_field_int(buf, sg_offset, 1)
    td_offsets = read_vector_offsets(buf, outputs_off)
    return {
        'subgraph_index': subgraph_index,
        'outputs': [parse_tensor_data(buf, off) for off in td_offsets],
    }


def parse_model_test_data(buf):
    """Parse a ModelTestData flatbuffer. Slots: 0=input_data, 1=subgraph_data."""
    if len(buf) < 4:
        raise ValueError("Buffer too small")

    root_offset = read_u32(buf, 0)

    input_data_off = get_table_field(buf, root_offset, 0)
    subgraph_data_off = get_table_field(buf, root_offset, 1)

    sg_offsets = read_vector_offsets(buf, subgraph_data_off)
    subgraph_data = [parse_subgraph_data(buf, off) for off in sg_offsets]

    td_offsets = read_vector_offsets(buf, input_data_off)
    input_data = [parse_tensor_data(buf, off) for off in td_offsets]

    return {'input_data': input_data, 'subgraph_data': subgraph_data}


def numpy_from_tensor(tensor_dict):
    """Convert a parsed TensorData dict to a numpy array."""
    dtype = TENSOR_TYPE_TO_NUMPY.get(tensor_dict['dtype'], np.uint8)
    if dtype is None:
        return None
    arr = np.frombuffer(tensor_dict['data'], dtype=dtype)
    shape = tensor_dict['shape']
    if shape and len(shape) > 0 and np.prod(shape) == len(arr):
        arr = arr.reshape(shape)
    return arr


def get_operator_names(model_path):
    """Return a list of operator (opcode) names indexed by layer number.

    Parses the .tflite model to map each operator's opcode to its name
    (e.g. CONV_2D, DEPTHWISE_CONV_2D, DEQUANTIZE, or the custom code).
    """
    from . import tflite as _tflite_pkg
    if 'tflite' not in sys.modules:
        sys.modules['tflite'] = _tflite_pkg
    from .tflite import Model
    from .tflite.BuiltinOperator import BuiltinOperator

    # Reverse builtin code -> name lookup.
    builtin_names = {v: k for k, v in BuiltinOperator.__dict__.items()
                     if not k.startswith('_') and isinstance(v, int)}

    with open(model_path, 'rb') as f:
        buf = bytearray(f.read())

    model = Model.Model.GetRootAsModel(buf, 0)

    opcode_names = []
    for i in range(model.OperatorCodesLength()):
        oc = model.OperatorCodes(i)
        custom = oc.CustomCode()
        if custom:
            opcode_names.append(custom.decode('utf-8'))
        else:
            code = oc.BuiltinCode()
            opcode_names.append(builtin_names.get(code, f'BUILTIN_{code}'))

    subgraph = model.Subgraphs(0)
    names = []
    for i in range(subgraph.OperatorsLength()):
        op = subgraph.Operators(i)
        idx = op.OpcodeIndex()
        names.append(opcode_names[idx] if idx < len(opcode_names)
                     else f'opcode_{idx}')
    return names


def compare_files(test_path, ref_path, model_path=None, rtol=1e-5, atol=1e-8):
    """Compare two ModelTestData flatbuffer files layer by layer.

    Args:
        test_path: MCU-generated .bin file.
        ref_path:  Reference .bin file.
        model_path: Optional .tflite model file used to look up operator names
                    (adds an Operator column when provided).
        rtol, atol: Relative/absolute tolerances.
    """
    with open(test_path, 'rb') as f:
        test_buf = f.read()
    with open(ref_path, 'rb') as f:
        ref_buf = f.read()

    print(f"Test file: {test_path} ({len(test_buf)} bytes)")
    print(f"Ref  file: {ref_path}  ({len(ref_buf)} bytes)")

    # Optional operator-name lookup.
    op_names = []
    if model_path is not None:
        try:
            op_names = get_operator_names(model_path)
            print(f"Model file: {model_path} ({len(op_names)} operators)")
        except Exception as e:  # noqa: BLE001
            print(f"WARNING: failed to parse model {model_path}: {e}")

    test_data = parse_model_test_data(test_buf)
    ref_data = parse_model_test_data(ref_buf)

    n_test = sum(len(sg['outputs']) for sg in test_data['subgraph_data'])
    n_ref = sum(len(sg['outputs']) for sg in ref_data['subgraph_data'])
    print(f"\nTensor entries: test={n_test}, ref={n_ref}")

    # Build lookup: (subgraph_index, layer_number, tensor_index, input_index) -> tensor
    def build_lookup(parsed):
        lookup = {}
        for sg in parsed['subgraph_data']:
            for t in sg['outputs']:
                key = (sg['subgraph_index'], t['layer_number'],
                       t['tensor_index'], t['input_index'])
                lookup[key] = t
        return lookup

    test_lookup = build_lookup(test_data)
    ref_lookup = build_lookup(ref_data)

    all_keys = sorted(set(list(test_lookup.keys()) + list(ref_lookup.keys())))

    total_layers = 0
    passed_layers = 0
    only_ref_layers = 0
    only_test_layers = 0
    total_elements = 0
    max_abs_error_overall = 0.0

    sep = '=' * 120
    print(f"\n{sep}")
    print(f"{'Layer':<6} {'Operator':<20} {'TensorIdx':<10} {'I/O':<8} {'Shape':<22} {'Dtype':<10} {'MaxAbsErr':<14} {'MeanAbsErr':<14} {'Status'}")
    print(f"{'-' * 120}")

    for key in all_keys:
        sg_idx, layer_num, tensor_idx, input_idx = key
        test_tensor = test_lookup.get(key)
        ref_tensor = ref_lookup.get(key)

        op_name = op_names[layer_num] if layer_num < len(op_names) else '---'
        # label: input[slot] or output
        io_label = f"in[{input_idx}]" if input_idx != 0xFFFFFFFF else "out"

        if test_tensor is None:
            only_ref_layers += 1
            print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {'---':<22} {'---':<10} {'---':<14} {'---':<14} {'ONLY IN REF'}")
            continue
        if ref_tensor is None:
            only_test_layers += 1
            print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {'---':<22} {'---':<10} {'---':<14} {'---':<14} {'ONLY IN TEST'}")
            continue

        total_layers += 1

        test_arr = numpy_from_tensor(test_tensor)
        ref_arr = numpy_from_tensor(ref_tensor)

        dtype_name = TENSOR_TYPE_NAME.get(test_tensor['dtype'], f"UNK({test_tensor['dtype']})")
        shape_str = str(test_tensor['shape'])

        if test_arr is None or ref_arr is None:
            print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {shape_str:<22} {dtype_name:<10} {'---':<14} {'---':<14} SKIP")
            continue

        if test_arr.shape != ref_arr.shape:
            print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {shape_str:<22} {dtype_name:<10} {'---':<14} {'---':<14} "
                  f"SHAPE MISMATCH: t{test_arr.shape} r{ref_arr.shape}")
            continue

        try:
            t_float = test_arr.astype(np.float64).flatten()
            r_float = ref_arr.astype(np.float64).flatten()
        except (ValueError, TypeError):
            print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {shape_str:<22} {dtype_name:<10} {'---':<14} {'---':<14} CANNOT CONVERT")
            continue

        abs_diff = np.abs(t_float - r_float)
        max_err = float(np.max(abs_diff))
        mean_err = float(np.mean(abs_diff))

        total_elements += len(t_float)
        if max_err > max_abs_error_overall:
            max_abs_error_overall = max_err

        # Determine pass/fail
        ref_range = np.max(np.abs(r_float)) + 1e-10
        rel_err = max_err / ref_range
        if max_err <= atol or rel_err <= rtol:
            status = "PASS"
            passed_layers += 1
        else:
            status = f"FAIL (rel_err={rel_err:.2e}, max_err={max_err:.6e})"

        print(f"  {layer_num:<4} {op_name:<20} {tensor_idx:<10} {io_label:<8} {shape_str:<22} {dtype_name:<10} {max_err:<14.6e} {mean_err:<14.6e} {status}")

    print(f"{sep}")
    print(f"\nSummary: {passed_layers}/{total_layers} layers passed")
    if only_ref_layers or only_test_layers:
        print(f"Missing entries: {only_ref_layers} only in ref, "
              f"{only_test_layers} only in test")
    print(f"Total elements compared: {total_elements}")
    print(f"Overall max absolute error: {max_abs_error_overall:.6e}")

    if total_layers == 0 and not only_ref_layers and not only_test_layers:
        print("\nNo layers could be compared")
        return 1

    problems = (total_layers - passed_layers) + only_ref_layers + only_test_layers
    if problems == 0:
        print("\nAll layers match!")
        return 0

    print(f"\n{problems} layer(s) failed or missing")
    return 1


if __name__ == '__main__':
    import argparse

    parser = argparse.ArgumentParser(
        description='Compare layer-by-layer debug data (reference vs MCU).')
    parser.add_argument('--ref', required=True,
                        help='reference layer-by-layer data file (.bin)')
    parser.add_argument('--test', required=True,
                        help='MCU-generated layer-by-layer data file (.bin)')
    parser.add_argument('--model', default=None,
                        help='optional .tflite model file to show operator names')
    parser.add_argument('--rtol', type=float, default=1e-5,
                        help='relative tolerance (default: 1e-5)')
    parser.add_argument('--atol', type=float, default=1e-8,
                        help='absolute tolerance (default: 1e-8)')
    args = parser.parse_args()

    for label, path in (('ref', args.ref), ('test', args.test)):
        if not os.path.exists(path):
            parser.error(f'{label} file not found: {path}')

    sys.exit(compare_files(args.test, args.ref, model_path=args.model,
                           rtol=args.rtol, atol=args.atol))
