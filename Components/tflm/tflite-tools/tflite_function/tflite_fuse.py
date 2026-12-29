#!/usr/bin/env python3
"""
tflite_fuse.py - TFLite operator fusion tool

Implements operator fusion patterns for TFLite models, converting sequences of
builtin operators into fused custom operators for more efficient inference.

Usage:
    # Through the tflite-tools CLI (recommended)
    python tflite_cli.py fuse -i input.tflite -o output.tflite [-p PATTERN ...]

    # As a module
    python -m tflite_function.tflite_fuse input.tflite output.tflite
    from tflite_function.tflite_fuse import fuse_model, FUSE_PATTERNS
    fused = fuse_model(model)
"""

import sys
import struct
from collections import OrderedDict
from typing import Optional, List

# Import project's TFLite bindings
from . import tflite
from .tflite import Model as model_fb
from .tflite.BuiltinOperator import BuiltinOperator
from .tflite.OperatorCode import OperatorCodeT
from .tflite.Conv2DOptions import Conv2DOptionsT
from .tflite.DepthwiseConv2DOptions import DepthwiseConv2DOptionsT
from .tflite.Pool2DOptions import Pool2DOptionsT
from .tflite.Padding import Padding

# =============================================================================
# Fusion pattern definitions
# =============================================================================
# Each pattern is:
#   "pattern_key": {
#       "enabled": True,
#       "name": "CUSTOM_OP_NAME",     # name of the fused custom operator
#       "pattern": ["OP1", "OP2", ...], # sequence of builtin operator names to match
#       "desc": "human-readable description",
#   }
# When a pattern matches:
#   - The LAST op in the sequence is converted to a CUSTOM operator
#   - Parameters are encoded into customOptions (binary blob)
#   - All preceding ops in the sequence are removed from the operator list
FUSE_PATTERNS = OrderedDict({
    "fuse_pad_conv_silu": {
        "enabled": False,
        "name": "CONV_2D_SILU",
        "pattern": ["PAD", "CONV_2D", "LOGISTIC", "MUL"],
        "desc": "Pad -> Conv2D -> Logistic -> Mul",
    },
    "fuse_conv_silu": {
        "enabled": False,
        "name": "CONV_2D_SILU",
        "pattern": ["CONV_2D", "LOGISTIC", "MUL"],
        "desc": "Conv2D -> Logistic -> Mul",
    },
    "fuse_pad_conv": {
        "enabled": True,
        "name": "PAD_CONV_2D",
        "pattern": ["PAD", "CONV_2D"],
        "desc": "Pad -> Conv2D",
    },
    "fuse_pad_depthconv": {
        "enabled": True,
        "name": "PAD_DEPTHWISE_CONV_2D",
        "pattern": ["PAD", "DEPTHWISE_CONV_2D"],
        "desc": "Pad -> DepthwiseConv2D",
    },
    "fuse_pad_max_pool": {
        "enabled": True,
        "name": "PAD_MAX_POOL_2D",
        "pattern": ["PAD", "MAX_POOL_2D"],
        "desc": "Pad -> MaxPool2D",
    },
    "fuse_pad_avg_pool": {
        "enabled": True,
        "name": "PAD_AVERAGE_POOL_2D",
        "pattern": ["PAD", "AVERAGE_POOL_2D"],
        "desc": "Pad -> AvgPool2D",
    },
    "fuse_transpose_chain": {
        "enabled": True,
        "name": "TRANSPOSE",
        "pattern": ["TRANSPOSE"],
        "desc": "Fuse consecutive TRANSPOSE into single TRANSPOSE",
    },
})

# Map operator name strings to BuiltinOperator enum values
OP_NAME_TO_CODE = {
    "PAD": BuiltinOperator.PAD,
    "CONV_2D": BuiltinOperator.CONV_2D,
    "LOGISTIC": BuiltinOperator.LOGISTIC,
    "MUL": BuiltinOperator.MUL,
    "DEPTHWISE_CONV_2D": BuiltinOperator.DEPTHWISE_CONV_2D,
    "MAX_POOL_2D": BuiltinOperator.MAX_POOL_2D,
    "AVERAGE_POOL_2D": BuiltinOperator.AVERAGE_POOL_2D,
    "ADD": BuiltinOperator.ADD,
    "TRANSPOSE": BuiltinOperator.TRANSPOSE,
}

OP_CODE_TO_NAME = {v: k for k, v in OP_NAME_TO_CODE.items()}

# =============================================================================
# Helper functions
# =============================================================================

def get_builtin_code(op, op_codes) -> Optional[int]:
    """Get the builtin operator code for an operator."""
    op_idx = op.opcodeIndex
    if op_idx >= len(op_codes):
        return None
    return op_codes[op_idx].builtinCode


def parse_padding_from_tensor(pad_tensor, buffers) -> Optional[List[int]]:
    """
    Parse the padding values from a PAD operator's second input tensor.

    Returns [pad_top, pad_bottom, pad_left, pad_right] as a list of ints.
    """
    buffer_idx = pad_tensor.buffer
    if buffer_idx >= len(buffers):
        return None
    buffer_data = buffers[buffer_idx].data
    if buffer_data is None or len(buffer_data) < 32:
        return None

    def bytes_to_int32_le(byte_list: bytearray, offset: int) -> int:
        return (byte_list[offset] |
                (byte_list[offset + 1] << 8) |
                (byte_list[offset + 2] << 16) |
                (byte_list[offset + 3] << 24))

    int32_vals = []
    for i in range(0, 32, 4):
        int32_vals.append(bytes_to_int32_le(buffer_data, i))

    # Format: [batch0, batch1, top, bottom, left, right, channel0, channel1]
    # We extract [top, bottom, left, right]
    return [int32_vals[2], int32_vals[3], int32_vals[4], int32_vals[5]]


def calculate_padding_from_conv(conv_opts: Conv2DOptionsT,
                                input_shape: List[int],
                                weight_shape: List[int]) -> List[int]:
    """
    Calculate the padding values based on Conv2D parameters when no explicit
    PAD operator exists (i.e., the model uses SAME/VALID padding).

    Returns [pad_top, pad_bottom, pad_left, pad_right].
    """
    input_height = input_shape[1]
    input_width = input_shape[2]
    kernel_h = weight_shape[1]
    kernel_w = weight_shape[2]

    padding_type = conv_opts.padding
    stride_h = conv_opts.strideH
    stride_w = conv_opts.strideW
    dilation_h = conv_opts.dilationHFactor
    dilation_w = conv_opts.dilationWFactor

    pad_top, pad_bottom, pad_left, pad_right = 0, 0, 0, 0

    if padding_type == Padding.SAME:
        effective_k_h = (kernel_h - 1) * dilation_h + 1
        effective_k_w = (kernel_w - 1) * dilation_w + 1
        out_height = (input_height + stride_h - 1) // stride_h
        out_width = (input_width + stride_w - 1) // stride_w
        pad_along_height = max((out_height - 1) * stride_h + effective_k_h - input_height, 0)
        pad_along_width = max((out_width - 1) * stride_w + effective_k_w - input_width, 0)
        pad_top = pad_along_height // 2
        pad_bottom = pad_along_height - pad_top
        pad_left = pad_along_width // 2
        pad_right = pad_along_width - pad_left

    return [pad_top, pad_bottom, pad_left, pad_right]


def create_custom_options(pad_vals: List[int], conv_opts: Conv2DOptionsT) -> bytearray:
    """
    Pack padding values and Conv2D options into a binary blob for customOptions.

    Format (all little-endian):
        pad_top, pad_bottom, pad_left, pad_right: 4 x int32
        strideH, strideW: 2 x int32
        fusedActivationFunction: 1 x int32
        dilationHFactor, dilationWFactor: 2 x int32
        quantizedBiasType: 1 x int32
    """
    top, bottom, left, right = pad_vals
    fmt = '<iiii ii i ii i'
    pack_data = struct.pack(
        fmt,
        top, bottom, left, right,
        conv_opts.strideH, conv_opts.strideW,
        conv_opts.fusedActivationFunction,
        conv_opts.dilationHFactor, conv_opts.dilationWFactor,
        conv_opts.quantizedBiasType,
    )
    return bytearray(pack_data)


def create_depthwise_custom_options(pad_vals: List[int],
                                    depthwise_opts: DepthwiseConv2DOptionsT) -> bytearray:
    """
    Pack padding values and DepthwiseConv2D options into a binary blob.

    Format (all little-endian):
        pad_top, pad_bottom, pad_left, pad_right: 4 x int32
        strideH, strideW: 2 x int32
        fusedActivationFunction: 1 x int32
        dilationHFactor, dilationWFactor: 2 x int32
        depthMultiplier: 1 x int32
    """
    top, bottom, left, right = pad_vals
    fmt = '<iiii ii i ii i'
    pack_data = struct.pack(
        fmt,
        top, bottom, left, right,
        depthwise_opts.strideH, depthwise_opts.strideW,
        depthwise_opts.fusedActivationFunction,
        depthwise_opts.dilationHFactor, depthwise_opts.dilationWFactor,
        depthwise_opts.depthMultiplier,
    )
    return bytearray(pack_data)


def create_pool_custom_options(pad_vals: List[int],
                               pool_opts: Pool2DOptionsT) -> bytearray:
    """
    Pack padding values and Pool2D options into a binary blob.

    Format (all little-endian):
        pad_top, pad_bottom, pad_left, pad_right: 4 x int32
        strideH, strideW: 2 x int32
        fusedActivationFunction: 1 x int32
        filterHeight, filterWidth: 2 x int32
    """
    top, bottom, left, right = pad_vals
    fmt = '<iiii ii i ii'
    pack_data = struct.pack(
        fmt,
        top, bottom, left, right,
        pool_opts.strideH, pool_opts.strideW,
        pool_opts.fusedActivationFunction,
        pool_opts.filterHeight, pool_opts.filterWidth,
    )
    return bytearray(pack_data)


def register_custom_operator(op_codes, custom_op_name: str) -> int:
    """
    Register a CUSTOM operator with the given name in the operator codes list.
    Returns the index of the (existing or newly created) operator code entry.
    """
    for idx, code in enumerate(op_codes):
        if (code.builtinCode == BuiltinOperator.CUSTOM and
                code.customCode == custom_op_name):
            return idx

    new_code = OperatorCodeT()
    new_code.builtinCode = BuiltinOperator.CUSTOM
    new_code.customCode = custom_op_name
    op_codes.append(new_code)
    return len(op_codes) - 1


# =============================================================================
# Transpose chain fusion helpers
# =============================================================================

def _parse_perm_from_tensor(tensor, buffers) -> Optional[List[int]]:
    """
    Parse the perm parameter from a TRANSPOSE operator's second input tensor.

    The perm is stored as a 1-D int32 constant tensor in a buffer.
    Returns the perm as a list of ints.
    """
    buffer_idx = tensor.buffer
    if buffer_idx >= len(buffers):
        return None
    buffer_data = buffers[buffer_idx].data
    if buffer_data is None or len(buffer_data) == 0:
        return None

    def bytes_to_int32_le(byte_list, offset):
        return (byte_list[offset] |
                (byte_list[offset + 1] << 8) |
                (byte_list[offset + 2] << 16) |
                (byte_list[offset + 3] << 24))

    n_elems = len(buffer_data) // 4
    perm = []
    for i in range(n_elems):
        perm.append(bytes_to_int32_le(buffer_data, i * 4))
    return perm


def _compose_perms(p1: List[int], p2: List[int]) -> List[int]:
    """
    Compose two perm sequences: apply p1 then p2.
    Result perm[i] = p1[p2[i]].
    This is equivalent to: new_shape[i] = shape[result[i]].
    """
    return [p1[p2[i]] for i in range(len(p1))]


def _create_perm_tensor_and_buffer(tensors, buffers, perm, tensor_type, name_suffix=""):
    """
    Create a new 1-D int32 constant tensor and buffer containing the perm data.

    Args:
        tensors: List of TensorT objects (appended to)
        buffers: List of BufferT objects (appended to)
        perm: List[int] of perm values
        tensor_type: int, the TensorType enum value for the data (e.g. TensorType.INT32)
        name_suffix: str, optional suffix for the tensor name

    Returns:
        int: Index of the newly created tensor
    """
    from .tflite.Tensor import TensorT

    # Create the buffer with int32 data serialized as bytes (little-endian)
    buf_data = bytearray()
    for val in perm:
        buf_data += struct.pack('<i', val)

    new_buffer = tflite.Buffer.BufferT()
    new_buffer.data = list(buf_data)
    new_buffer.size = 0
    new_buffer.offset = 0
    buffers.append(new_buffer)

    # Create the tensor
    new_tensor = TensorT()
    new_tensor.shape = [len(perm)]
    new_tensor.type = tensor_type
    new_tensor.buffer = len(buffers) - 1
    new_tensor.name = "perm" + name_suffix
    new_tensor.isVariable = False
    new_tensor.hasRank = True
    tensors.append(new_tensor)

    return len(tensors) - 1


# =============================================================================
# Transpose chain fusion
# =============================================================================

def _check_transpose_chain_no_branch(operators, start_idx, chain_len, tensors):
    """
    Check that each TRANSPOSE in the chain has no branch (fan-out).
    Each intermediate TRANSPOSE's output should only be consumed by
    the next TRANSPOSE in the chain.
    """
    for j in range(chain_len - 1):
        op = operators[start_idx + j]
        output_idx = op.outputs[0]

        # The next operator in the chain must consume this output
        next_op = operators[start_idx + j + 1]
        if output_idx not in next_op.inputs:
            return False

        # Check that no other operator outside the chain uses this output
        for k, other_op in enumerate(operators):
            # Skip all operators within the chain
            if start_idx <= k < start_idx + chain_len:
                continue
            if output_idx in other_op.inputs:
                return False

    return True


def _apply_transpose_chain_fusion(model):
    """
    Fuse consecutive TRANSPOSE operators into a single TRANSPOSE.

    For a chain: T1(perm1) -> T2(perm2) -> ... -> TN(permN)
    The fused perm[i] = perm1[perm2[...permN[i]]].

    The operator name (TRANSPOSE) remains unchanged; only the perm
    parameter is updated to reflect the combined permutation.
    Only chains without branches (fan-out) are fused.
    """
    subgraph = model.subgraphs[0]
    operators = subgraph.operators
    op_codes = model.operatorCodes
    tensors = subgraph.tensors
    buffers = model.buffers

    fused_count = 0
    i = 0

    while i < len(operators):
        code = get_builtin_code(operators[i], op_codes)
        if code == BuiltinOperator.TRANSPOSE:
            # Find the extent of consecutive TRANSPOSE ops
            chain_start = i
            chain_len = 1
            while (i + chain_len < len(operators) and
                   get_builtin_code(operators[i + chain_len], op_codes) == BuiltinOperator.TRANSPOSE):
                chain_len += 1

            if chain_len >= 2 and _check_transpose_chain_no_branch(operators, chain_start, chain_len, tensors):
                # Parse all perms in the chain
                perms = []
                for j in range(chain_len):
                    perm_tensor = tensors[operators[chain_start + j].inputs[1]]
                    perm = _parse_perm_from_tensor(perm_tensor, buffers)
                    if perm is None:
                        break
                    perms.append(perm)

                if len(perms) == chain_len:
                    # Compose perms: combined = p1[p2[...pn[i]]]
                    combined_perm = perms[-1]
                    for j in range(chain_len - 2, -1, -1):
                        combined_perm = _compose_perms(perms[j], combined_perm)

                    # Create new tensor and buffer for the fused perm
                    from .tflite.TensorType import TensorType
                    new_perm_tensor_idx = _create_perm_tensor_and_buffer(
                        tensors, buffers, combined_perm, TensorType.INT32,
                        f"_chain_{chain_start}"
                    )

                    # Modify the last TRANSPOSE in the chain
                    last_op = operators[chain_start + chain_len - 1]
                    first_op = operators[chain_start]

                    # Update inputs:
                    #   input[0] = original data input (from first TRANSPOSE's input[0])
                    #   input[1] = new fused perm tensor
                    last_op.inputs[0] = first_op.inputs[0]
                    last_op.inputs[1] = new_perm_tensor_idx

                    # Remove all preceding TRANSPOSE ops (except the last one)
                    for remove_offset in range(chain_len - 2, -1, -1):
                        operators.pop(chain_start + remove_offset)

                    fused_count += 1
                    # Continue at the same position (fused op is now at chain_start)
                    continue

        i += 1

    return fused_count


# =============================================================================
# Pattern matching and fusion
# =============================================================================

def _match_pattern_at(operators, op_codes, pattern, start_idx):
    """
    Check if the operators starting at start_idx match the given pattern.

    Args:
        operators: List of OperatorT objects
        op_codes: List of OperatorCodeT objects
        pattern: List of operator name strings (e.g. ["PAD", "CONV_2D"])
        start_idx: Starting index in the operators list

    Returns:
        Tuple of (bool, list of builtin codes) where bool indicates if the
        pattern matched, and list contains the builtin codes at those positions.
    """
    pattern_len = len(pattern)
    if start_idx + pattern_len > len(operators):
        return False, []

    codes = []
    for j in range(pattern_len):
        op = operators[start_idx + j]
        code = get_builtin_code(op, op_codes)
        if code is None:
            return False, []
        expected_code = OP_NAME_TO_CODE.get(pattern[j])
        if expected_code is None or code != expected_code:
            return False, []
        codes.append(code)

    return True, codes


def _check_chain_connectivity(operators, start_idx, pattern_len):
    """
    Verify that the operators in the matched pattern form a valid chain,
    i.e., each operator's output feeds into the next operator's main input.

    For patterns ending with MUL, the MUL takes two inputs:
    one from the Conv2D output and one from the LOGISTIC output.
    """
    if pattern_len == 2:
        # Pad -> Conv: Pad's output must feed into Conv's input[0]
        op0 = operators[start_idx]
        op1 = operators[start_idx + 1]
        return (len(op0.outputs) > 0 and len(op1.inputs) > 0 and
                op0.outputs[0] == op1.inputs[0])

    elif pattern_len == 3:
        # Conv -> Logistic -> Mul in chain
        op0 = operators[start_idx]      # Conv
        op1 = operators[start_idx + 1]  # Logistic
        op2 = operators[start_idx + 2]  # Mul

        # Conv output -> Logistic input
        if not (len(op0.outputs) > 0 and len(op1.inputs) > 0 and
                op0.outputs[0] == op1.inputs[0]):
            return False

        # Logistic output + Conv output -> Mul inputs (order can vary)
        log_out_idx = op1.outputs[0]
        conv_out_idx = op0.outputs[0]
        mul_in0 = op2.inputs[0]
        mul_in1 = op2.inputs[1]

        return ((mul_in0 == conv_out_idx and mul_in1 == log_out_idx) or
                (mul_in1 == conv_out_idx and mul_in0 == log_out_idx))

    elif pattern_len == 4:
        # Pad -> Conv -> Logistic -> Mul
        op0 = operators[start_idx]      # Pad
        op1 = operators[start_idx + 1]  # Conv
        op2 = operators[start_idx + 2]  # Logistic
        op3 = operators[start_idx + 3]  # Mul

        # Pad output -> Conv input
        if not (len(op0.outputs) > 0 and len(op1.inputs) > 0 and
                op0.outputs[0] == op1.inputs[0]):
            return False

        # Conv output -> Logistic input
        if not (len(op1.outputs) > 0 and len(op2.inputs) > 0 and
                op1.outputs[0] == op2.inputs[0]):
            return False

        # Conv output + Logistic output -> Mul inputs (order can vary)
        conv_out_idx = op1.outputs[0]
        log_out_idx = op2.outputs[0]
        mul_in0 = op3.inputs[0]
        mul_in1 = op3.inputs[1]

        return ((mul_in0 == conv_out_idx and mul_in1 == log_out_idx) or
                (mul_in1 == conv_out_idx and mul_in0 == log_out_idx))

    return False


def _default_options_for_code(builtin_code):
    """Return a default options object for the given builtin operator code."""
    if builtin_code == BuiltinOperator.CONV_2D:
        return Conv2DOptionsT()
    if builtin_code == BuiltinOperator.DEPTHWISE_CONV_2D:
        return DepthwiseConv2DOptionsT()
    if builtin_code in (BuiltinOperator.MAX_POOL_2D, BuiltinOperator.AVERAGE_POOL_2D):
        return Pool2DOptionsT()
    return None


def _pack_custom_options(builtin_code, pad_vals, opts):
    """Pack padding values and op-specific options into a customOptions blob."""
    if builtin_code == BuiltinOperator.CONV_2D:
        return create_custom_options(pad_vals, opts)
    if builtin_code == BuiltinOperator.DEPTHWISE_CONV_2D:
        return create_depthwise_custom_options(pad_vals, opts)
    if builtin_code in (BuiltinOperator.MAX_POOL_2D, BuiltinOperator.AVERAGE_POOL_2D):
        return create_pool_custom_options(pad_vals, opts)
    return None


def _apply_fusion(model, pattern_key, pattern_config):
    """
    Apply a single fusion pattern to the model.

    Args:
        model: ModelT object to modify in-place
        pattern_key: Key in FUSE_PATTERNS
        pattern_config: Pattern configuration dict

    Returns:
        Number of fusions applied for this pattern
    """
    subgraph = model.subgraphs[0]
    operators = subgraph.operators
    op_codes = model.operatorCodes
    tensors = subgraph.tensors
    buffers = model.buffers

    pattern = pattern_config["pattern"]
    custom_op_name = pattern_config["name"]
    pattern_len = len(pattern)

    # Special case: TRANSPOSE chain fusion (consecutive TRANSPOSE ops merged into one)
    if pattern == ["TRANSPOSE"] and pattern_key == "fuse_transpose_chain":
        return _apply_transpose_chain_fusion(model)

    fused_count = 0
    i = 0

    while i < len(operators):
        # Try to match the pattern at position i
        matched, codes = _match_pattern_at(operators, op_codes, pattern, i)

        if matched and _check_chain_connectivity(operators, i, pattern_len):
            # Pattern matched - apply fusion
            first_op = operators[i]       # First op in pattern (e.g., Pad or Conv)
            main_op = None                # The conv/pool op within the pattern
            last_op = operators[i + pattern_len - 1]  # Last op (target to convert)

            # Determine which op carries the fused parameters based on pattern
            if pattern_len == 2:
                # Pad -> Op: the main op is at index 1
                main_op = operators[i + 1]
            elif pattern_len == 3:
                # Conv -> Logistic -> Mul: Conv is at index 0
                main_op = operators[i]
            elif pattern_len == 4:
                # Pad -> Conv -> Logistic -> Mul: Conv is at index 1
                main_op = operators[i + 1]

            main_code = get_builtin_code(main_op, op_codes)

            # Extract the op-specific options
            main_opts = main_op.builtinOptions if main_op.builtinOptions else _default_options_for_code(main_code)
            if main_opts is None:
                i += 1
                continue

            # Determine padding values
            if pattern[0] == "PAD":
                # There is a PAD operator before the main op - extract explicit padding
                pad_tensor_idx = first_op.inputs[1]
                pad_vals = parse_padding_from_tensor(tensors[pad_tensor_idx], buffers)
                if pad_vals is None:
                    # Cannot parse padding, skip this match
                    i += 1
                    continue
            else:
                # No PAD - calculate padding from Conv params
                input_tensor = tensors[main_op.inputs[0]]
                weight_tensor = tensors[main_op.inputs[1]]
                input_shape = input_tensor.shape
                weight_shape = weight_tensor.shape
                pad_vals = calculate_padding_from_conv(main_opts, input_shape, weight_shape)

            # Register the custom operator
            custom_op_idx = register_custom_operator(op_codes, custom_op_name)

            # Create custom options binary blob (format depends on the op type)
            custom_bin = _pack_custom_options(main_code, pad_vals, main_opts)
            if custom_bin is None:
                i += 1
                continue

            # Convert the last operator in the pattern to a CUSTOM operator
            last_op.opcodeIndex = custom_op_idx
            last_op.customOptions = custom_bin
            last_op.customOptionsFormat = 0
            last_op.builtinOptions = None
            last_op.builtinOptionsType = 0

            # Reconstruct inputs for the fused operator:
            #   - If first op is PAD: use Pad's input[0] as the main input
            #   - Followed by the main op's weight, bias, and any intermediate outputs
            if pattern[0] == "PAD":
                new_inputs = [first_op.inputs[0]]
            else:
                new_inputs = []

            # Add the main op's remaining inputs (skip the first input which is
            # the data tensor, since we may have replaced it with Pad's output).
            # Pool ops only have a single input, so this adds nothing for them.
            if pattern_len == 2:
                # Pad -> Op: new inputs = [Pad.in] + main_op.inputs[1:]
                new_inputs += list(main_op.inputs[1:])
            elif pattern_len == 3:
                # Conv -> Logistic -> Mul
                # Need: [Conv.in, Conv.w, Conv.b, Conv.out, Log.out]
                new_inputs = list(main_op.inputs) + [main_op.outputs[0], operators[i + 1].outputs[0]]
            elif pattern_len == 4:
                # Pad -> Conv -> Logistic -> Mul
                # Need: [Pad.in, Conv.w, Conv.b, Conv.out, Log.out]
                new_inputs += list(main_op.inputs[1:]) + [main_op.outputs[0], operators[i + 2].outputs[0]]

            last_op.inputs = new_inputs

            # Remove all preceding operators in the pattern (except the last one)
            # Remove from back to front to maintain correct indices
            for remove_offset in range(pattern_len - 2, -1, -1):
                operators.pop(i + remove_offset)

            fused_count += 1
            # Continue checking the same position (the fused op is now at index i)
            continue

        i += 1

    return fused_count


def fuse_model(model, patterns=None):
    """
    Apply all enabled fusion patterns to the model.

    Args:
        model: ModelT object (loaded from .tflite file)
        patterns: Optional dict of patterns to use (defaults to FUSE_PATTERNS)

    Returns:
        The modified ModelT object (same object, modified in-place)
    """
    if patterns is None:
        patterns = FUSE_PATTERNS

    total_fused = 0
    total_ops_before = len(model.subgraphs[0].operators)

    for pattern_key, pattern_config in patterns.items():
        if not pattern_config.get("enabled", True):
            print(f"[SKIP] Pattern '{pattern_key}' is disabled.")
            continue

        ops_before = len(model.subgraphs[0].operators)
        count = _apply_fusion(model, pattern_key, pattern_config)
        ops_after = len(model.subgraphs[0].operators)

        if count > 0:
            total_fused += count
            print(f"[FUSE] Pattern '{pattern_key}' ({pattern_config['desc']}): "
                  f"{count} fusions applied (ops: {ops_before} -> {ops_after})")
        else:
            print(f"[INFO] Pattern '{pattern_key}' ({pattern_config['desc']}): "
                  f"no matches found.")

    print(f"\n[RESULT] Total fusions: {total_fused}")
    print(f"[RESULT] Operators: {total_ops_before} -> {len(model.subgraphs[0].operators)}")

    return model


# =============================================================================
# I/O functions (convenience wrappers)
# =============================================================================

def read_tflite_model(file_path: str) -> model_fb.ModelT:
    """Read a TFLite model file and return a ModelT object."""
    with open(file_path, 'rb') as f:
        buf = bytearray(f.read())
    model_root = model_fb.Model.GetRootAsModel(buf, 0)
    return model_fb.ModelT.InitFromObj(model_root)


def write_tflite_model(model_t: model_fb.ModelT, file_path: str):
    """Serialize a ModelT object to a .tflite file."""
    import flatbuffers
    builder = flatbuffers.Builder(1024 * 1024)
    model_offset = model_t.Pack(builder)
    builder.Finish(model_offset, file_identifier=b'TFL3')
    with open(file_path, 'wb') as f:
        f.write(builder.Output())
    print(f"[INFO] Model saved to: {file_path}")


# =============================================================================
# Main entry point
# =============================================================================

def main():
    if len(sys.argv) != 3:
        print("Usage: python tflite_fuse.py <input.tflite> <output.tflite>")
        print("")
        print("Fusion patterns:")
        for key, cfg in FUSE_PATTERNS.items():
            status = "enabled" if cfg.get("enabled", True) else "disabled"
            print(f"  {key}: {' -> '.join(cfg['pattern'])} => {cfg['name']} [{status}]")
        sys.exit(1)

    in_path = sys.argv[1]
    out_path = sys.argv[2]

    print(f"Loading model: {in_path}")
    model = read_tflite_model(in_path)

    print(f"Original operator count: {len(model.subgraphs[0].operators)}")
    print("")

    model = fuse_model(model)

    write_tflite_model(model, out_path)
    print("\nDone!")


if __name__ == "__main__":
    main()
