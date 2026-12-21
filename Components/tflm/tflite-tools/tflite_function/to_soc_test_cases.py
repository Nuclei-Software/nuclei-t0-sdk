#!/usr/bin/env python3
"""Convert one NACC DEBUG log into a complete layerN soc test case.

This is the ``debug to_soc_test_cases`` helper of tflite-tools.


Every NACC kernel under Components/tflm/libnacc prints a self-contained block
of text when DEBUG is set to 1, for example from riscv_convolve_wrapper_s8.c:

    nacc layer = 1
    input_dim = 130x130x16
    filter_dims = 32x3x3x16
    output_dims = 65x65x32
    ...
    basic_input(130x130x16):
    0x81,
    ...
    basic_weights(32x3x3x16):
    ...
    basic_output_mult(32):
    ...
    basic_output_shift(32):
    ...
    basic_bias(32):
    ...
    output(65x65x32):
    ...
    Nacc regs:
    reg_addr = 0, reg = ...

The scalar path prints the same block with "c <op> layer = <n>" instead of
"nacc <op> layer = <n>"; its output section is the golden reference.

One log file holds exactly one layer.  The operator is detected from the block
title ("nacc dwconv layer", "nacc avg pool layer", "nacc element add layer",
...) and the headers are written to

    <out>/layer<N>/
        config_data.h
        simple_conv_input_data_store.h
        simple_conv_kernel_data_store.h      (when the op has weights)
        simple_conv_bias_data_store.h        (conv/dwconv/fc, zero-filled when
                                              the model has no bias)
        simple_conv_quant_mul_data_store.h   (when the op has a multiplier)
        simple_conv_quant_shift_data_store.h (when the op has a shift)
        simple_conv_output_data_store.h      basic_output_ref[]

Supported operators
-------------------
    conv        riscv_convolve_wrapper_s8.c
    dwconv      riscv_depthwise_conv_wrapper_s8.c
    avgpool     riscv_avgpool_s8.c
    maxpool     riscv_max_pool_s8.c
    add         riscv_elementwise_add_s8.c
    mul         riscv_elementwise_mul_s8.c
    sub         riscv_elementwise_sub_s8.c
    fc          riscv_fully_connected_s8.c
    softmax     riscv_softmax_s8.c
    requantize  riscv_requantize_s8.c
    logistic    riscv_logistic_s8.c
    leaky       riscv_leaky_relu_s8.c

Usage
-----
    # Through the CLI (debug group)
    python3 tflite_cli.py debug to_soc_test_cases nacc_run.log

    python3 tflite_cli.py debug to_soc_test_cases c_run.log \
        --out soc_test_cases/ns_core0/NACC/nacc0/Nacc_avg_pool

    python3 tflite_cli.py debug to_soc_test_cases run.log \
        --op logistic --shape 8x8x64 --values-per-line 8

    python3 tflite_cli.py debug to_soc_test_cases run.log --dry-run

    # As a module
    from tflite_function import log_to_soc_test_cases
    result = log_to_soc_test_cases('nacc_run.log')

Notes
-----
* A "c ... layer" log fills basic_output_ref[]; a "nacc ... layer" log leaves
  it empty (capture the golden values first, then convert the NACC run).
* requantize / logistic logs only carry an element count, so their HxWxC shape
  defaults to 1x1x<count>; use --shape to match the real tensor.
"""

import argparse
import gzip
import os
import re
import sys

# ---------------------------------------------------------------------------
# Log parsing
# ---------------------------------------------------------------------------
BLOCK_RE = re.compile(r'^((?:nacc|c)[A-Za-z_ ]*?)\s+layer\s*=\s*(-?\d+)(.*)$',
                      re.IGNORECASE)
SPLIT_RE = re.compile(r'split to\s*\((\d+)\s*[xX]\s*(\d+)\s*[xX]\s*(\d+)\)')
SECTION_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)\s*\(([^)]*)\)\s*:?\s*$')
VALUE_RE = re.compile(r'^0[xX]([0-9A-Fa-f]+)\s*,?\s*$')
DIM_FIELDS = ('input_dim', 'filter_dims', 'output_dims')


class Block:
    """One '[nacc|c] <op> layer = N' block of the log."""

    def __init__(self, title, kind, layer):
        self.title = title                  # raw 'nacc element add' text
        self.kind = kind                    # 'nacc' or 'c'
        self.layer = layer
        self.fields = {}                    # 'input_offset' -> '-4'
        self.dims = {}                      # 'input_dim' -> [130, 130, 16]
        self.sections = {}                  # 'basic_input' -> [0x81, ...]
        self.section_dims = {}              # 'basic_input' -> [130, 130, 16]

    def field(self, *names, default=None):
        for name in names:
            if name in self.fields:
                return self.fields[name]
        return default

    def int_field(self, *names, default=0):
        value = self.field(*names)
        if value is None:
            return default
        try:
            return int(value, 0)
        except ValueError:
            return default

    def section(self, *names):
        """Values of the first section that exists."""
        for name in names:
            if self.sections.get(name):
                return self.sections[name]
        return []

    def section_dim(self, *names):
        for name in names:
            if self.section_dims.get(name):
                return self.section_dims[name]
        return []


def _split_dims(text):
    if not text:
        return []
    parts = re.split(r'[xX*]', text.strip())
    try:
        return [int(part) for part in parts]
    except ValueError:
        return []


def _parse_fields(line):
    """'a = 1, b = 2' -> {'a': '1', 'b': '2'}"""
    pairs = {}
    for part in line.split(','):
        if '=' not in part:
            continue
        key, value = part.split('=', 1)
        pairs[key.strip().lower()] = value.strip()
    return pairs


def parse_log(path):
    """Parse a one-layer log and return {kind: Block}."""
    opener = gzip.open if path.endswith('.gz') else open
    blocks = []
    block = None
    section = None

    with opener(path, 'rt', encoding='utf-8', errors='replace') as handle:
        for raw in handle:
            line = raw.replace('\r', '').strip()

            match = BLOCK_RE.match(line)
            if match:
                title = match.group(1).lower()
                kind = 'nacc' if title.startswith('nacc') else 'c'
                block = Block(title, kind, int(match.group(2)))
                # The title line may carry extra fields, e.g.
                # "nacc element add layer = 1 broadcast_flag = 0"
                block.fields.update(_parse_fields(match.group(3)))
                blocks.append(block)
                section = None
                continue

            if block is None:
                continue

            if line.lower().startswith('nacc regs'):
                # Register dump and everything after it is of no interest.
                section = None
                block = None
                continue

            if not line:
                section = None
                continue

            match = SECTION_RE.match(line)
            if match:
                section = match.group(1)
                block.sections.setdefault(section, [])
                block.section_dims[section] = _split_dims(match.group(2))
                continue

            match = VALUE_RE.match(line)
            if match and section is not None:
                block.sections[section].append(int(match.group(1), 16))
                continue

            split = SPLIT_RE.search(line)
            if split:
                # "output_size = 45, split to (3x3x5)"
                block.dims['split'] = [int(item) for item in split.groups()]

            fields = _parse_fields(line)
            if fields:
                section = None
                for key, value in fields.items():
                    block.fields[key] = value
                    if key in DIM_FIELDS:
                        block.dims[key] = _split_dims(value)

    if not blocks:
        raise ValueError('no "nacc <op> layer = N" / "c <op> layer = N" block '
                         'found in {}'.format(path))

    layers = sorted({item.layer for item in blocks})
    if len(layers) != 1:
        raise ValueError('{} contains layers {} - exactly one layer per log '
                         'is expected'.format(path, layers))

    by_kind = {}
    for item in blocks:
        if item.kind in by_kind:
            print('warning: duplicate "{}" block, keeping the last one'
                  .format(item.title), file=sys.stderr)
        by_kind[item.kind] = item
    return by_kind


def detect_op(title):
    """Map the block title to an operator name."""
    text = title.lower()
    for keyword, name in (
            ('dwconv', 'dwconv'),
            ('avg pool', 'avgpool'),
            ('max pool', 'maxpool'),
            ('element add', 'add'),
            ('element mul', 'mul'),
            ('element sub', 'sub'),
            ('fullyconnect', 'fc'),
            ('softmax', 'softmax'),
            ('requantize', 'requantize'),
            ('logistic', 'logistic'),
            ('leaky', 'leaky')):
        if keyword in text:
            return name
    return 'conv'


# ---------------------------------------------------------------------------
# Header helpers
# ---------------------------------------------------------------------------
def format_values(values, per_line):
    rows = []
    for index in range(0, len(values), per_line):
        rows.append(''.join('0x{:x},'.format(value & 0xFFFFFFFF)
                            for value in values[index:index + per_line]))
    return '\n'.join(rows)


def data_store(var, ctype, size_expr, values, per_line):
    lines = [
        '#include "config_data.h"',
        '',
        'extern {0} {1}[{2}];'.format(ctype, var, size_expr),
        '',
        '{0} {1}[{2}] = {{'.format(ctype, var, size_expr),
    ]
    body = format_values(values, per_line)
    if body:
        lines.append(body)
    lines.append('};')
    lines.append('')
    return '\n'.join(lines)


def output_store(ref_values, per_line, with_buffer=False, size='BASIC_OUTPUT_SIZE'):
    lines = ['#include "config_data.h"', '']
    if with_buffer:
        lines += ['extern int8_t output[{0}];'.format(size),
                  'int8_t output[{0}];'.format(size),
                  '']
    lines += ['extern uint8_t basic_output_ref[{0}];'.format(size),
              '',
              'uint8_t basic_output_ref[{0}] = {{'.format(size)]
    body = format_values(ref_values, per_line)
    if body:
        lines.append(body)
    lines.append('};')
    lines.append('')
    return '\n'.join(lines)


def join_lines(lines):
    return '\n'.join(lines) + '\n'


BROADCAST_COMMENT = '/* nacc_num = 0, 1, 3, 7, 15, 31, nacc_mode = 0, 1, 2 */'


def broadcast_block(ctx):
    return [BROADCAST_COMMENT,
            '#define BASIC_BROADCAST_NUM  {}'.format(ctx.broadcast_num),
            '#define BASIC_BROADCAST_MODE {}'.format(ctx.broadcast_mode),
            '']


# ---------------------------------------------------------------------------
# Per-operator builders
#
# Every builder returns (config_text, [(filename, text), ...]).
# ---------------------------------------------------------------------------
def build_conv(block, ctx, depthwise=False):
    input_dim = block.section_dim('basic_input', 'input') or [0, 0, 0]
    in_h, in_w, in_ch = (input_dim + [0, 0, 0])[:3]
    filter_dim = block.section_dim('basic_weights') or [0, 0, 0, 0]
    if depthwise and len(filter_dim) == 3:
        # dwconv prints basic_weights(kernel_y x kernel_x x out_ch)
        kernel_y, kernel_x, out_ch = filter_dim
    else:
        out_ch, kernel_y, kernel_x = (filter_dim + [0, 0, 0, 0])[:3]
    out_dim = block.section_dim('basic_output', 'output') or [0, 0, 0]
    out_h, out_w = (out_dim + [0, 0, 0])[:2]

    stride_x = block.int_field('stride_x', default=1)
    stride_y = block.int_field('stride_y', default=1)
    pad_x = block.int_field('pad_x', default=0)
    pad_y = block.int_field('pad_y', default=0)
    dil_x = block.int_field('dilation_x', default=1)
    dil_y = block.int_field('dilation_y', default=1)
    in_off = block.int_field('input_offset')
    out_off = block.int_field('output_offset', 'out_offset')
    act_min = block.int_field('output_activation_min', 'out_activation_min',
                              default=-128)
    act_max = block.int_field('output_activation_max', 'out_activation_max',
                              default=127)

    want_h = (in_h + 2 * pad_y - dil_y * (kernel_y - 1) - 1) // stride_y + 1
    want_w = (in_w + 2 * pad_x - dil_x * (kernel_x - 1) - 1) // stride_x + 1
    if (want_h, want_w) == (out_h, out_w):
        out_defines = [
            '#define BASIC_OUTPUT_W ((BASIC_INPUT_W - BASIC_FILTER_X + 2 * '
            'BASIC_PAD_X) / BASIC_STRIDE_X + 1)',
            '#define BASIC_OUTPUT_H ((BASIC_INPUT_H - BASIC_FILTER_Y + 2 * '
            'BASIC_PAD_Y) / BASIC_STRIDE_Y + 1)',
        ]
    else:
        out_defines = [
            '/* The log reports a {}x{} output while the formula (with the'
            .format(out_w, out_h),
            ' * adjusted padding) gives {}x{}: NACC pads the input, so the'
            .format(want_w, want_h),
            ' * literal sizes are used instead. */',
            '#define BASIC_OUTPUT_W {}'.format(out_w),
            '#define BASIC_OUTPUT_H {}'.format(out_h),
        ]

    filter_size = ('BASIC_FILTER_X * BASIC_FILTER_Y * BASIC_OUT_CH'
                   if depthwise else
                   'BASIC_OUT_CH * BASIC_FILTER_X * BASIC_FILTER_Y * BASIC_IN_CH')

    config = join_lines([
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(in_w),
        '#define BASIC_INPUT_H {}'.format(in_h),
        '#define BASIC_IN_CH {}'.format(in_ch),
        '',
        '#define BASIC_OUT_CH {}'.format(out_ch),
        '#define BASIC_FILTER_X {}'.format(kernel_x),
        '#define BASIC_FILTER_Y {}'.format(kernel_y),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN {}'.format(act_min),
        '#define BASIC_OUT_ACTIVATION_MAX {}'.format(act_max),
        '',
        '#define BASIC_STRIDE_X {}'.format(stride_x),
        '#define BASIC_STRIDE_Y {}'.format(stride_y),
        '#define BASIC_PAD_X {}'.format(pad_x),
        '#define BASIC_PAD_Y {}'.format(pad_y),
    ] + out_defines + [
        '#define BASIC_INPUT_OFFSET {}'.format(in_off),
        '#define BASIC_OUTPUT_OFFSET {}'.format(out_off),
        '#define BASIC_DILATION_X {}'.format(dil_x),
        '#define BASIC_DILATION_Y {}'.format(dil_y),
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE ({})'.format(filter_size),
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ])

    # TFLite bias is optional: a bias-less conv/dwconv prints no basic_bias
    # block, and the NACC bias path with an all-zero array is equivalent.
    bias_values = block.section('basic_bias')
    has_bias = bool(bias_values)
    if not has_bias:
        bias_values = [0] * out_ch

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('basic_input', 'input'), ctx.per_line)),
        ('simple_conv_kernel_data_store.h',
         data_store('basic_weights', 'uint8_t', 'BASIC_FILTER_SIZE',
                    block.section('basic_weights'), ctx.per_line)),
        ('simple_conv_bias_data_store.h',
         data_store('basic_bias', 'uint32_t', 'BASIC_OUT_CH',
                    bias_values, ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', 'BASIC_OUT_CH',
                    block.section('basic_output_mult'), ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', 'BASIC_OUT_CH',
                    block.section('basic_output_shift'), ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line,
                      with_buffer=(not depthwise))),
    ]
    expected = {
        'basic_input': in_h * in_w * in_ch,
        'basic_weights': (kernel_y * kernel_x * out_ch if depthwise else
                          out_ch * kernel_y * kernel_x * in_ch),
        'basic_bias': out_ch if has_bias else None,
        'basic_output_mult': out_ch,
        'basic_output_shift': out_ch,
        'output': out_h * out_w * out_ch,
    }
    return config, headers, expected


def build_pool(block, ctx, max_pool):
    input_dim = block.section_dim('basic_input', 'input') or [0, 0, 0]
    in_h, in_w, ch = (input_dim + [0, 0, 0])[:3]
    kernel = block.section_dim('kernel') or [0, 0]
    kernel_y, kernel_x = (kernel + [0, 0])[:2]
    out_dim = block.section_dim('output') or block.dims.get('output_dims') or [0, 0, 0]
    out_h, out_w, out_ch = (out_dim + [0, 0, 0])[:3]

    config = join_lines([
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(in_w),
        '#define BASIC_INPUT_H {}'.format(in_h),
        '#define BASIC_IN_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_CH {}'.format(out_ch or ch),
        '#define BASIC_FILTER_X {}'.format(kernel_x),
        '#define BASIC_FILTER_Y {}'.format(kernel_y),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN {}'.format(
            block.int_field('act_min', default=-128)),
        '#define BASIC_OUT_ACTIVATION_MAX {}'.format(
            block.int_field('act_max', default=127)),
        '',
        '#define BASIC_STRIDE_X {}'.format(block.int_field('stride_x', default=1)),
        '#define BASIC_STRIDE_Y {}'.format(block.int_field('stride_y', default=1)),
        '#define BASIC_PAD_X {}'.format(block.int_field('pad_x', default=0)),
        '#define BASIC_PAD_Y {}'.format(block.int_field('pad_y', default=0)),
        '#define BASIC_OUTPUT_W ((BASIC_INPUT_W - BASIC_FILTER_X + 2 * '
        'BASIC_PAD_X) / BASIC_STRIDE_X + 1)',
        '#define BASIC_OUTPUT_H ((BASIC_INPUT_H - BASIC_FILTER_Y + 2 * '
        'BASIC_PAD_Y) / BASIC_STRIDE_Y + 1)',
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ])

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('basic_input', 'input'), ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {
        'input': in_h * in_w * ch,
        'output': out_h * out_w * (out_ch or ch),
    }
    return config, headers, expected


def build_elementwise(block, ctx, kind):
    # elementwise logs the shape as fields: input1_h / input1_w / input1_c
    h = block.int_field('input1_h')
    w = block.int_field('input1_w')
    ch = block.int_field('input1_c')
    if not (h and w and ch):
        dim1 = block.section_dim('basic_input') or [0, 0, 0]
        h, w, ch = (dim1 + [0, 0, 0])[:3]
    count1 = len(block.section('input_1_vect', 'basic_input'))
    count2 = len(block.section('input_2_vect', 'basic_weights'))
    count_out = len(block.section('output'))

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(w),
        '#define BASIC_INPUT_H {}'.format(h),
        '#define BASIC_IN_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN {}'.format(
            block.int_field('out_activation_min', default=-128)),
        '#define BASIC_OUT_ACTIVATION_MAX {}'.format(
            block.int_field('out_activation_max', default=127)),
        '',
        '#define BASIC_OUTPUT_W BASIC_INPUT_W',
        '#define BASIC_OUTPUT_H BASIC_INPUT_H',
        '',
        '#define BASIC_INPUT1_OFFSET {}'.format(
            block.int_field('input_1_offset')),
    ]
    if kind != 'mul':
        lines += [
            '#define BASIC_INPUT1_MULT {}'.format(
                block.int_field('input_1_mult')),
            '#define BASIC_INPUT1_SHIFT {}'.format(
                block.int_field('input_1_shift')),
            '',
        ]
    lines += ['#define BASIC_INPUT2_OFFSET {}'.format(
        block.int_field('input_2_offset'))]
    if kind != 'mul':
        lines += [
            '#define BASIC_INPUT2_MULT {}'.format(
                block.int_field('input_2_mult')),
            '#define BASIC_INPUT2_SHIFT {}'.format(
                block.int_field('input_2_shift')),
            '',
            '#define LEFT_SHIFT {}'.format(block.int_field('left_shift')),
        ]
    lines += [
        '#define BASIC_OUTPUT_OFFSET {}'.format(
            block.int_field('out_offset', 'output_offset')),
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ]

    quant = [(block.int_field('out_mult'), block.int_field('out_shift'))]
    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input_1_vect', 'basic_input'),
                    ctx.per_line)),
        ('simple_conv_kernel_data_store.h',
         data_store('basic_weights', 'uint8_t', 'BASIC_FILTER_SIZE',
                    block.section('input_2_vect', 'basic_weights'),
                    ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', '1',
                    [quant[0][0]], ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', '1',
                    [quant[0][1]], ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {
        'input_1_vect': count1,
        'input_2_vect': count2,
        'output': count_out,
    }
    return join_lines(lines), headers, expected


def build_fc(block, ctx):
    cols = block.int_field('rhs_cols')
    rows = block.int_field('rhs_rows')
    act_min = block.int_field('activation_min', default=-128)
    act_max = block.int_field('activation_max', default=127)

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W 1',
        '#define BASIC_INPUT_H 1',
        '#define BASIC_IN_CH {}'.format(cols),
        '',
        '#define BASIC_OUT_CH {}'.format(rows),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN {}'.format(act_min),
        '#define BASIC_OUT_ACTIVATION_MAX {}'.format(act_max),
        '',
        '#define BASIC_PAD_X 0',
        '#define BASIC_PAD_Y 0',
        '#define BASIC_OUTPUT_W 1',
        '#define BASIC_OUTPUT_H 1',
        '#define BASIC_INPUT_OFFSET {}'.format(block.int_field('lhs_offset')),
        '#define BASIC_OUTPUT_OFFSET {}'.format(block.int_field('dst_offset')),
        '#define BASIC_DILATION_X 1',
        '#define BASIC_DILATION_Y 1',
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE (BASIC_OUT_CH * BASIC_INPUT_W * '
        'BASIC_INPUT_H * BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ]

    # TFLite bias is optional: a bias-less FC prints no bias block, and
    # enabling the NACC bias path with an all-zero array is equivalent.
    bias_values = block.section('bias')
    has_bias = bool(bias_values)
    if not has_bias:
        bias_values = [0] * rows

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input'), ctx.per_line)),
        ('simple_conv_kernel_data_store.h',
         data_store('basic_weights', 'uint8_t', 'BASIC_FILTER_SIZE',
                    block.section('kernel'), ctx.per_line)),
        ('simple_conv_bias_data_store.h',
         data_store('basic_bias', 'uint32_t', 'BASIC_OUT_CH',
                    bias_values, ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', '1',
                    [block.int_field('dst_multiplier')], ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', '1',
                    [block.int_field('dst_shift')], ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {
        'input': cols,
        'kernel': cols * rows,
        'bias': rows if has_bias else None,
        'output': rows,
    }
    return join_lines(lines), headers, expected


def build_softmax(block, ctx):
    rows = block.int_field('num_rows')
    row_size = block.int_field('row_size')

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '',
        '#define NUM_ROWS {}'.format(rows),
        '#define ROW_SIZE {}'.format(row_size),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN -128',
        '#define BASIC_OUT_ACTIVATION_MAX 127',
        '',
        '#define SOFTMAX_DIFF_MIN 0x{:08x}'.format(
            block.int_field('diff_min') & 0xFFFFFFFF),
        '',
        '#define BASIC_OUTPUT_OFFSET 0',
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (NUM_ROWS * ROW_SIZE)',
        '#define BASIC_OUTPUT_SIZE (NUM_ROWS * ROW_SIZE)',
        '',
    ]

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input'), ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', '1',
                    [block.int_field('mult')], ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', '1',
                    [block.int_field('shift')], ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {'input': rows * row_size, 'output': rows * row_size}
    return join_lines(lines), headers, expected


def _shape_1x1x(block, ctx, size):
    if ctx.shape:
        return ctx.shape
    return (1, 1, size)


def build_requantize(block, ctx):
    size = block.int_field('input_size')
    h, w, ch = _shape_1x1x(block, ctx, size)

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(w),
        '#define BASIC_INPUT_H {}'.format(h),
        '#define BASIC_IN_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN -128',
        '#define BASIC_OUT_ACTIVATION_MAX 127',
        '',
        '#define BASIC_OUTPUT_W BASIC_INPUT_W',
        '#define BASIC_OUTPUT_H BASIC_INPUT_H',
        '',
        '#define INPUT_ZERO_POINT {}'.format(
            block.int_field('input_zero_point')),
        '#define OUTPUT_ZERO_POINT {}'.format(
            block.int_field('output_zero_point')),
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ]

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input'), ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', '1',
                    [block.int_field('effective_scale_multiplier')],
                    ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', '1',
                    [block.int_field('effective_scale_shift')],
                    ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {'input': size, 'output': size}
    return join_lines(lines), headers, expected


def build_logistic(block, ctx):
    size = block.int_field('input_size')
    h, w, ch = _shape_1x1x(block, ctx, size)

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(w),
        '#define BASIC_INPUT_H {}'.format(h),
        '#define BASIC_IN_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN -128',
        '#define BASIC_OUT_ACTIVATION_MAX 127',
        '',
        '#define BASIC_OUTPUT_W BASIC_INPUT_W',
        '#define BASIC_OUTPUT_H BASIC_INPUT_H',
        '',
        '#define INPUT_ZERO_POINT {}'.format(
            block.int_field('input_zero_point')),
        '#define INPUT_RANGE_RADIUS {}'.format(
            block.int_field('input_range_radius')),
        '',
        '#define BASIC_OUTPUT_OFFSET 0',
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ]

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input'), ctx.per_line)),
        ('simple_conv_quant_mul_data_store.h',
         data_store('basic_output_mult', 'uint32_t', '1',
                    [block.int_field('input_multiplier')], ctx.per_line)),
        ('simple_conv_quant_shift_data_store.h',
         data_store('basic_output_shift', 'uint32_t', '1',
                    [block.int_field('input_left_shift')], ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {'input': size, 'output': size}
    return join_lines(lines), headers, expected


def build_leaky(block, ctx):
    size = block.int_field('output_size')
    dims = block.dims.get('split') or block.section_dim('output') or []
    if ctx.shape:
        h, w, ch = ctx.shape
    elif len(dims) == 3:
        h, w, ch = dims
    else:
        h, w, ch = 1, 1, size

    lines = [
        '#define BASIC_INPUT_BATCHES {}'.format(ctx.input_batches),
        '#define BASIC_INPUT_W {}'.format(w),
        '#define BASIC_INPUT_H {}'.format(h),
        '#define BASIC_IN_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_CH {}'.format(ch),
        '',
        '#define BASIC_OUT_ACTIVATION_MIN -128',
        '#define BASIC_OUT_ACTIVATION_MAX 127',
        '',
        '#define BASIC_OUTPUT_W BASIC_INPUT_W',
        '#define BASIC_OUTPUT_H BASIC_INPUT_H',
        '',
        '#define BASIC_INPUT_OFFSET {}'.format(
            block.int_field('input_offset')),
        '#define BASIC_OUTPUT_OFFSET {}'.format(
            block.int_field('output_offset')),
        '',
        '#define OUTPUT_MULTIPLIER_ALPHA 0X{:X}'.format(
            block.int_field('output_multiplier_alpha') & 0xFFFFFFFF),
        '#define OUTPUT_SHIFT_ALPHA 0X{:X}'.format(
            block.int_field('output_shift_alpha') & 0xFFFFFFFF),
        '#define OUTPUT_MULTIPLIER_IDENTITY 0X{:X}'.format(
            block.int_field('output_multiplier_identity') & 0xFFFFFFFF),
        '#define OUTPUT_SHIFT_IDENTITY 0X{:X}'.format(
            block.int_field('output_shift_identity') & 0xFFFFFFFF),
        '',
    ] + broadcast_block(ctx) + [
        '#define BASIC_INPUT_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_FILTER_SIZE (BASIC_INPUT_H * BASIC_INPUT_W * '
        'BASIC_IN_CH)',
        '#define BASIC_OUTPUT_SIZE (BASIC_OUTPUT_H * BASIC_OUTPUT_W * '
        'BASIC_OUT_CH)',
        '',
    ]

    headers = [
        ('simple_conv_input_data_store.h',
         data_store('basic_input', 'uint8_t', 'BASIC_INPUT_SIZE',
                    block.section('input'), ctx.per_line)),
        ('simple_conv_output_data_store.h',
         output_store(block.section('output'), ctx.per_line)),
    ]
    expected = {'input': size, 'output': size}
    return join_lines(lines), headers, expected


# ---------------------------------------------------------------------------
# Operator registry
# ---------------------------------------------------------------------------
OP_DIRS = {
    'conv': 'Nacc_convolution',
    'dwconv': 'Nacc_dwconv',
    'avgpool': 'Nacc_avg_pool',
    'maxpool': 'Nacc_max_pool',
    'add': 'Nacc_element_add',
    'mul': 'Nacc_element_mul',
    'sub': 'Nacc_element_sub',
    'fc': 'Nacc_fullyconnect',
    'softmax': 'Nacc_softmax',
    'requantize': 'Nacc_requantize',
    'logistic': 'Nacc_logistic',
    'leaky': 'Nacc_leaky_relu',
}


def build_operator(op, block, ctx):
    if op == 'conv':
        return build_conv(block, ctx, depthwise=False)
    if op == 'dwconv':
        return build_conv(block, ctx, depthwise=True)
    if op == 'avgpool':
        return build_pool(block, ctx, max_pool=False)
    if op == 'maxpool':
        return build_pool(block, ctx, max_pool=True)
    if op in ('add', 'mul', 'sub'):
        return build_elementwise(block, ctx, op)
    if op == 'fc':
        return build_fc(block, ctx)
    if op == 'softmax':
        return build_softmax(block, ctx)
    if op == 'requantize':
        return build_requantize(block, ctx)
    if op == 'logistic':
        return build_logistic(block, ctx)
    if op == 'leaky':
        return build_leaky(block, ctx)
    raise ValueError('unsupported operator: {}'.format(op))


# ---------------------------------------------------------------------------
# Driver
# ---------------------------------------------------------------------------
class Context:
    def __init__(self, per_line=1, input_batches=1, broadcast_num=0,
                 broadcast_mode=0, shape=None):
        self.per_line = per_line
        self.input_batches = input_batches
        self.broadcast_num = broadcast_num
        self.broadcast_mode = broadcast_mode
        self.shape = shape


def repo_root():
    here = os.path.dirname(os.path.abspath(__file__))
    return os.path.normpath(os.path.join(here, '..', '..', '..', '..'))


def default_out_root(op):
    return os.path.join(repo_root(), 'soc_test_cases', 'ns_core0', 'NACC',
                        'nacc0', OP_DIRS.get(op, 'Nacc_convolution'))


def resolve_out(out, op):
    """Relative --out paths are resolved against the SDK root, not the
    current working directory, so the tool can be run from tools/."""
    if not out:
        return default_out_root(op)
    if os.path.isabs(out):
        return os.path.normpath(out)
    return os.path.normpath(os.path.join(repo_root(), out))


def check_sections(block, expected):
    problems = []
    for name, count in expected.items():
        values = block.section(name)
        if count is not None and len(values) != count:
            problems.append('{}: got {} values, expected {}'.format(
                name, len(values), count))
    if problems:
        raise ValueError('layer {}: log is incomplete or mismatched:\n  {}'
                         .format(block.layer, '\n  '.join(problems)))


def write_file(path, text):
    with open(path, 'w', encoding='utf-8', newline='\n') as handle:
        handle.write(text)


def log_to_soc_test_cases(log_path, out=None, op='auto', values_per_line=1,
                           input_batches=1, broadcast_num=0,
                           broadcast_mode=0, shape=None, dry_run=False):
    """Convert one NACC debug log into a complete layerN test-case directory.

    Args:
        log_path: serial log of exactly one layer (``.gz`` accepted).
        out: parent directory that receives ``layerN``.  Relative paths are
            resolved against the SDK root; ``None`` selects the soc_test_cases
            directory that matches the detected operator.
        op: operator name, or ``'auto'`` to detect it from the block title.
        values_per_line: array entries per generated source line.
        input_batches: ``BASIC_INPUT_BATCHES`` value.
        broadcast_num: ``BASIC_BROADCAST_NUM`` value.
        broadcast_mode: ``BASIC_BROADCAST_MODE`` value.
        shape: ``(h, w, c)`` for operators whose log only carries an element
            count (requantize / logistic).
        dry_run: parse and validate only, do not write anything.

    Returns:
        dict with ``layer``, ``dir``, ``files`` and ``mismatch`` keys.

    Raises:
        ValueError: the log is missing, holds more than one layer, or does not
            contain all the sections the operator needs.
    """
    if not os.path.isfile(log_path):
        raise ValueError('log not found: {}'.format(log_path))
    if values_per_line < 1:
        raise ValueError('values_per_line must be >= 1')
    if shape is not None:
        shape = list(shape)
        if len(shape) != 3:
            raise ValueError('shape must be HxWxC')
    if op != 'auto' and op not in OP_DIRS:
        raise ValueError('unsupported operator: {}'.format(op))

    blocks = parse_log(log_path)
    kind = 'nacc' if 'nacc' in blocks else 'c'
    block = blocks[kind]
    op = detect_op(block.title) if op == 'auto' else op
    print('parsed {} (layer {}) -> operator "{}"'.format(
        block.title, block.layer, op))

    ctx = Context(values_per_line, input_batches, broadcast_num,
                  broadcast_mode, shape)
    config, headers, expected = build_operator(op, block, ctx)
    check_sections(block, expected)

    # The reference output comes from the scalar path when both blocks exist,
    # or from the c block itself.
    scalar = blocks.get('c')
    ref = None
    if scalar is not None:
        ref = scalar.section('output')
    for index, (filename, text) in enumerate(headers):
        if filename == 'simple_conv_output_data_store.h' and ref is not None:
            headers[index] = (filename,
                              output_store(ref, ctx.per_line,
                                           with_buffer=(op in ('conv',))))
    if not dry_run and ref is None:
        print('note: no c block in the log, basic_output_ref[] stays empty')

    out_root = resolve_out(out, op)
    layer_dir = os.path.join(out_root, 'layer{}'.format(block.layer))

    mismatch = None
    if scalar is not None and op in ('conv',):
        nacc_values = block.section('output')
        if nacc_values and ref:
            mismatch = sum(1 for a, b in zip(nacc_values, ref) if a != b)

    files = ['config_data.h'] + [item[0] for item in headers]
    if dry_run:
        print('would write {} ({} files)'.format(layer_dir, len(files)))
    else:
        os.makedirs(layer_dir, exist_ok=True)
        write_file(os.path.join(layer_dir, 'config_data.h'), config)
        for filename, text in headers:
            write_file(os.path.join(layer_dir, filename), text)
        print('layer {} written to {}'.format(block.layer, layer_dir))
        for filename in files:
            print('  {}'.format(os.path.join(layer_dir, filename)))
    if mismatch:
        print('warning: {} NACC output bytes differ from the c reference'
              .format(mismatch), file=sys.stderr)

    return {'layer': block.layer, 'dir': layer_dir, 'files': files,
            'mismatch': mismatch}


def main(argv=None):
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('log', nargs='?', default=None,
                        help='serial log of exactly one layer (.gz accepted)')
    parser.add_argument('--log-file', dest='log_opt', default=None,
                        help='same as the positional argument')
    parser.add_argument('--op', default='auto',
                        choices=['auto'] + sorted(OP_DIRS),
                        help='operator, auto-detected from the block title '
                             'by default')
    parser.add_argument('--out', default=None,
                        help='parent directory that receives layerN '
                             '(default: the matching soc_test_cases dir)')
    parser.add_argument('--values-per-line', type=int, default=1,
                        help='array entries per source line (default: 1)')
    parser.add_argument('--input-batches', type=int, default=1,
                        help='BASIC_INPUT_BATCHES (default: 1)')
    parser.add_argument('--broadcast-num', type=int, default=0,
                        help='BASIC_BROADCAST_NUM (default: 0)')
    parser.add_argument('--broadcast-mode', type=int, default=0,
                        help='BASIC_BROADCAST_MODE (default: 0)')
    parser.add_argument('--shape', default=None,
                        help='HxWxC for operators whose log only carries an '
                             'element count (requantize / logistic)')
    parser.add_argument('--dry-run', action='store_true',
                        help='parse and validate only, write nothing')
    args = parser.parse_args(argv)

    log_path = args.log or args.log_opt
    if not log_path:
        parser.error('a log file is required')

    shape = None
    if args.shape:
        try:
            shape = [int(item) for item in re.split(r'[xX]', args.shape)]
        except ValueError:
            parser.error('--shape must be HxWxC')

    try:
        log_to_soc_test_cases(log_path, out=args.out, op=args.op,
                              values_per_line=args.values_per_line,
                              input_batches=args.input_batches,
                              broadcast_num=args.broadcast_num,
                              broadcast_mode=args.broadcast_mode,
                              shape=shape, dry_run=args.dry_run)
    except ValueError as exc:
        print('ERROR: {}'.format(exc), file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
