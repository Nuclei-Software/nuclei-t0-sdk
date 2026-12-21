#!/bin/env python3
"""Parse a layer-by-layer debug data .bin file and generate a C header.

The binary uses the ModelTestData flatbuffer schema (produced by
DumpLayerByLayerData).  This script walks the flatbuffer to extract
every stored tensor and writes them as static const C arrays.

Usage:
    python parse_debug_data_to_header.py input.bin -o output.h
"""

import os
import re
import sys
import struct
import argparse
import numpy as np

# ── dtype enum → numpy / C mappings ──

TENSOR_TYPE_TO_DTYPE = {
    0: np.float32,
    1: np.float16,
    2: np.int32,
    3: np.uint8,
    4: np.int64,
    6: np.bool_,
    7: np.int16,
    9: np.int8,
    10: np.float64,
    15: np.uint32,
    16: np.uint16,
}

TENSOR_TYPE_TO_CTYPE = {
    0: 'float',
    1: 'uint16_t',
    2: 'int32_t',
    3: 'uint8_t',
    4: 'int64_t',
    6: 'uint8_t',
    7: 'int16_t',
    9: 'int8_t',
    10: 'double',
    15: 'uint32_t',
    16: 'uint16_t',
}

TENSOR_TYPE_NAME = {
    0: 'float32', 1: 'float16', 2: 'int32', 3: 'uint8',
    4: 'int64', 6: 'bool', 7: 'int16', 9: 'int8',
    10: 'float64', 15: 'uint32', 16: 'uint16',
}


# ── low-level flatbuffer primitives ──

def _i32(buf, off):
    return struct.unpack_from('<i', buf, off)[0]

def _u32(buf, off):
    return struct.unpack_from('<I', buf, off)[0]

def _u16(buf, off):
    return struct.unpack_from('<H', buf, off)[0]

def _u8(buf, off):
    return buf[off]


class Reader:
    def __init__(self, buf):
        self.buf = buf

    def table(self, pos):
        vrel = _i32(self.buf, pos)
        vt = pos - vrel
        vsize = _u16(self.buf, vt)
        objsize = _u16(self.buf, vt + 2)
        fields = {}
        nf = (vsize - 4) // 2
        for i in range(nf):
            fo = _u16(self.buf, vt + 4 + i * 2)
            if fo != 0:
                fields[i] = pos + fo
        return fields, objsize

    def _resolve(self, field_pos):
        return field_pos + _u32(self.buf, field_pos)

    def vec_offsets(self, field_pos):
        vp = self._resolve(field_pos)
        n = _u32(self.buf, vp)
        result = []
        for i in range(n):
            eu_pos = vp + 4 + i * 4
            result.append(eu_pos + _u32(self.buf, eu_pos))
        return result

    def vec_ints(self, field_pos):
        vp = self._resolve(field_pos)
        n = _u32(self.buf, vp)
        return [_i32(self.buf, vp + 4 + i * 4) for i in range(n)]

    def vec_bytes(self, field_pos):
        vp = self._resolve(field_pos)
        n = _u32(self.buf, vp)
        return self.buf[vp + 4: vp + 4 + n]


# ── high-level parse ──

def parse_debug_data(buf):
    """Parse a ModelTestData flatbuffer → list of per-tensor dicts."""
    reader = Reader(buf)
    root_uoff = _u32(buf, 0)
    root, _ = reader.table(root_uoff)
    tensors = []

    if 1 in root:
        for sg_off in reader.vec_offsets(root[1]):
            sg, _ = reader.table(sg_off)
            if 0 not in sg:
                continue
            for td_off in reader.vec_offsets(sg[0]):
                td, _ = reader.table(td_off)
                info = {}
                info['input_index'] = _u32(buf, td[0]) if 0 in td else 0xFFFFFFFF
                info['tensor_index'] = _u32(buf, td[1]) if 1 in td else 0
                info['shape'] = reader.vec_ints(td[2]) if 2 in td else []
                info['dtype'] = _u8(buf, td[3]) if 3 in td else 255
                info['data'] = reader.vec_bytes(td[4]) if 4 in td else b''
                info['num_bytes'] = _u32(buf, td[5]) if 5 in td else 0
                info['layer_number'] = _u32(buf, td[6]) if 6 in td else 0
                tensors.append(info)

    return tensors


# ── C code generation ──

def _format_float32(v):
    s = f'{v:.8g}f'
    if s[0] == '.':
        s = '0' + s
    elif s[0] == '-' and s[1] == '.':
        s = '-0' + s[1:]
    return s


def _make_header_guard(out_path):
    base = os.path.splitext(os.path.basename(out_path))[0]
    safe = re.sub(r'[^A-Za-z0-9_]', '_', base).upper()
    return safe + '_H'


def format_array_c(info):
    arr = np.frombuffer(info['data'],
                        dtype=TENSOR_TYPE_TO_DTYPE.get(info['dtype'], np.uint8))
    shape = info['shape']
    if shape and len(shape) > 0 and np.prod(shape) == len(arr):
        arr = arr.reshape(shape)
    flat = arr.flatten()

    ctype = TENSOR_TYPE_TO_CTYPE.get(info['dtype'], 'uint8_t')
    tname = TENSOR_TYPE_NAME.get(info['dtype'], f'type_{info["dtype"]}')
    var = f'tensor_{info["tensor_index"]}_layer_{info["layer_number"]}'
    shape_str = 'x'.join(str(s) for s in arr.shape)

    if info['dtype'] == 0:
        vals = ', '.join(_format_float32(v) for v in flat)
    elif info['dtype'] == 10:
        vals = ', '.join(f'{v:.16g}' for v in flat)
    elif info['dtype'] in (2, 4, 7, 9, 15, 16):
        vals = ', '.join(str(int(v)) for v in flat)
    elif info['dtype'] == 3:
        vals = ', '.join(str(int(v)) for v in flat)
    elif info['dtype'] == 6:
        vals = ', '.join('1' if v else '0' for v in flat)
    else:
        vals = ', '.join(str(v) for v in flat)

    lines = []
    io_tag = (f'  input[{info["input_index"]}]'
              if info['input_index'] != 0xFFFFFFFF else ' output')
    lines.append(f'// tensor_index={info["tensor_index"]},'
                 f' layer={info["layer_number"]},'
                 f'{io_tag},'
                 f' shape=[{shape_str}], dtype={tname}')
    lines.append(f'static const {ctype} {var}[] = {{')

    cur = '    '
    for tok in vals.split(', '):
        cand = cur + tok + ', '
        if len(cand) > 100:
            lines.append(cur.rstrip())
            cur = '    ' + tok + ', '
        else:
            cur = cand
    if cur.strip():
        lines.append(cur.rstrip(', '))
    lines.append('};')
    lines.append(f'static const int {var}_len = {len(flat)};')
    return '\n'.join(lines), var, ctype


def generate_header(tensors, out_path):
    entries = []
    for t in tensors:
        decl, name, ctype = format_array_c(t)
        entries.append((decl, name, t, ctype))

    guard = _make_header_guard(out_path)
    source = os.path.basename(out_path)

    with open(out_path, 'w') as f:
        f.write(f'// Auto-generated from debug data - do not edit\n')
        f.write(f'#ifndef {guard}\n')
        f.write(f'#define {guard}\n\n')
        f.write('#include <stdint.h>\n\n')

        for decl, _, _, _ in entries:
            f.write(decl)
            f.write('\n\n')

        f.write('// Lookup table\n')
        f.write('typedef struct {\n')
        f.write('    const char *name;\n')
        f.write('    int tensor_index;\n')
        f.write('    int layer_number;\n')
        f.write('    int is_input;\n')
        f.write('    int input_slot;\n')
        f.write('    const void *data;\n')
        f.write('    int length;\n')
        f.write('    int element_size;\n')
        f.write('} tensor_ref_t;\n\n')
        f.write('static const tensor_ref_t tensor_refs[] = {\n')
        for _, name, t, ctype in entries:
            is_inp = 1 if t['input_index'] != 0xFFFFFFFF else 0
            slot = t['input_index'] if t['input_index'] != 0xFFFFFFFF else -1
            f.write(f'    {{"{name}", {t["tensor_index"]}, {t["layer_number"]}, '
                    f'{is_inp}, {slot}, '
                    f'{name}, {name}_len, sizeof({ctype})}},\n')
        f.write('};\n\n')
        f.write(f'static const int tensor_refs_count = {len(entries)};\n\n')
        f.write(f'#endif // {guard}\n')

    print(f'Wrote {out_path}  ({len(entries)} tensors)')


# ── top-level entry (usable from tflite_cli) ──

def convert_bin_to_header(bin_path, out_path=None, layer=None):
    """Convert a .bin debug data file to a C header.

    Args:
        bin_path: Path to the input .bin file.
        out_path: Path to output .h file (default: <bin_path>.h).
        layer: If not None, only dump tensors whose layer_number equals this
            value. If None, dump every layer.

    Returns:
        Path to the generated header.
    """
    if out_path is None:
        out_path = os.path.splitext(bin_path)[0] + '.h'

    with open(bin_path, 'rb') as fh:
        buf = fh.read()
    print(f'Read {len(buf)} bytes from {bin_path}')

    tensors = parse_debug_data(buf)
    if layer is not None:
        available = sorted({t['layer_number'] for t in tensors})
        tensors = [t for t in tensors if t['layer_number'] == layer]
        if not tensors:
            layers = f"{available[0]}-{available[-1]}" if available else "none"
            raise ValueError(
                f"No tensors for layer {layer}; available layers: {layers}")
    print(f'Found {len(tensors)} tensor(s):')
    for t in tensors:
        io_tag = (f'  input[{t["input_index"]}]'
                  if t['input_index'] != 0xFFFFFFFF else ' output')
        print(f'  tensor={t["tensor_index"]}, layer={t["layer_number"]},'
              f'{io_tag},'
              f' shape={t["shape"]}, dtype={t["dtype"]},'
              f' num_bytes={t["num_bytes"]}')

    generate_header(tensors, out_path)
    return out_path


# ── standalone CLI ──

def main():
    parser = argparse.ArgumentParser(
        description='Convert layer-by-layer debug .bin to C header')
    parser.add_argument('input', help='input .bin file')
    parser.add_argument('-o', '--output', default=None,
                        help='output .h file (default: <input>.h)')
    parser.add_argument('--layer', type=int, default=None,
                        help='only dump tensors of this layer (default: all layers)')
    args = parser.parse_args()

    if not os.path.exists(args.input):
        print(f'ERROR: {args.input} not found')
        sys.exit(1)

    convert_bin_to_header(args.input, args.output, args.layer)


if __name__ == '__main__':
    main()
