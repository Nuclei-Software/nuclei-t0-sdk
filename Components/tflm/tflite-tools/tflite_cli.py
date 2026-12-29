import argparse
import os
import sys

import flatbuffers

from tflite_function import (
    TFLiteModel,
    compare_files,
    convert_bin_to_header,
    convert_onnx_to_tflite,
    convert_pytorch_to_tflite,
    generate_inference_code,
    log_to_soc_test_cases,
    stress_main,
    parse_input_shape,
    resolve_output_path,
)
from tflite_function.tflite_fuse import FUSE_PATTERNS, fuse_model, read_tflite_model


def serialize_tflite_model(model_t):
    builder = flatbuffers.Builder(1024 * 1024)
    model_offset = model_t.Pack(builder)
    builder.Finish(model_offset, file_identifier=b'TFL3')
    return builder.Output()


def require_input_model(path):
    if not os.path.isfile(path):
        print(f"ERROR: input model not found: {path}")
        sys.exit(1)


# ── analyze subcommand ──────────────────────────────────────────────────────

def cmd_analyze(args):
    require_input_model(args.input_path)
    model = TFLiteModel.load_from_file(args.input_path)

    if args.optimize:
        print("Optimizing peak working set...")
        model.optimize_memory()

    model.print_model_analysis(calc_macs=args.calc_macs, calc_size=args.calc_size)

    if args.csv:
        print(f"Writing model analysis to {args.csv} in CSV format")
        os.makedirs(args.csv, exist_ok=True)
        model.output_model_analysis_to_csv(args.csv, calc_macs=args.calc_macs,
                                           calc_size=args.calc_size)

    if args.plot:
        print(f"Plotting operator memory usage to {args.plot}")
        model.plot_memory_usage(args.plot)

    if args.output:
        print(f"Saving the model to {args.output}...")
        model.write_to_file(args.output)


# ── fuse subcommand ─────────────────────────────────────────────────────────

def cmd_fuse(args):
    require_input_model(args.input_path)
    print(f"Loading model: {args.input_path}")
    model_t = read_tflite_model(args.input_path)
    print(f"Original operator count: {len(model_t.subgraphs[0].operators)}")

    if args.pattern:
        if len(args.pattern) == 1 and args.pattern[0].lower() == "all":
            selected_patterns = None
        else:
            selected_patterns = {k: v for k, v in FUSE_PATTERNS.items()
                                 if k in args.pattern}
            if not selected_patterns:
                print(f"ERROR: No fusion patterns matched: {args.pattern}")
                print(f"Available patterns: {', '.join(FUSE_PATTERNS)}")
                sys.exit(1)
    else:
        selected_patterns = None

    fused_model = fuse_model(model_t, patterns=selected_patterns)

    if args.output:
        serialized = serialize_tflite_model(fused_model)
        with open(args.output, 'wb') as f:
            f.write(serialized)
        print(f"Model saved to: {args.output}")
    else:
        print("No output path specified (use -o). Model not saved.")


# ── codegen subcommand ──────────────────────────────────────────────────────

def cmd_codegen(args):
    require_input_model(args.input_path)
    print(f"Generating inference code from {args.input_path}...")
    output_dir = generate_inference_code(args.input_path, args.output)
    print(f"Generated project in {output_dir}")


# ── convert subcommand ──────────────────────────────────────────────────────

def cmd_convert(args):
    require_input_model(args.input_path)
    try:
        if args.framework == 'pytorch':
            tflite_out = args.tflite_out or resolve_output_path(
                args.input_path, args.output, args.quantize)
            model_path = convert_pytorch_to_tflite(
                args.input_path,
                tflite_out=tflite_out,
                input_shape=parse_input_shape(args.input_shape),
                input_dtype=args.input_dtype,
                quantize=args.quantize,
                per_channel=(args.quant_type or 'per-channel') == 'per-channel',
                calib_dir=args.calib_dir,
                calib_file=args.calib_file,
                calib_count=args.calib_count,
                extensions=args.ext,
                scale=args.scale,
                mean=args.mean,
                std=args.std,
                check=not args.no_check,
            )
        else:
            model_path = convert_onnx_to_tflite(
                args.input_path,
                output_dir=args.output,
                int8=args.int8,
                calib_dir=args.calib_dir,
                calib_file=args.calib_file,
                calib_count=args.calib_count,
                extensions=args.ext,
                scale=args.scale,
                mean=args.mean,
                std=args.std,
                quant_type=args.quant_type or 'per-tensor',
                check=not args.no_check,
                tflite_out=args.tflite_out,
            )
    except (FileNotFoundError, ValueError, RuntimeError) as exc:
        print(f"ERROR: {exc}")
        sys.exit(1)
    print(f"TFLite model ready: {model_path}")


# ── debug subcommands ───────────────────────────────────────────────────────

def cmd_debug_layer(args):
    print(f"\nComparing layer-by-layer data:")
    print(f"  Reference: {args.ref}")
    print(f"  MCU data:  {args.test}")
    print(f"  Tolerance: rtol={args.rtol}, atol={args.atol}")
    try:
        rc = compare_files(args.test, args.ref, model_path=args.model,
                           rtol=args.rtol, atol=args.atol)
    except FileNotFoundError as exc:
        print(f"ERROR: {exc}")
        sys.exit(1)
    sys.exit(rc)


def cmd_debug_toheader(args):
    src = args.ref or args.test
    out = args.output
    print(f"Converting debug data to C header:")
    print(f"  Source: {src}")
    try:
        convert_bin_to_header(src, out, args.layer)
    except (FileNotFoundError, ValueError) as exc:
        print(f"ERROR: {exc}")
        sys.exit(1)


def cmd_debug_to_soc_test_cases(args):
    shape = None
    if args.shape:
        try:
            shape = [int(item) for item in args.shape.lower().split('x')]
        except ValueError:
            print(f"ERROR: --shape must be HxWxC, got {args.shape!r}")
            sys.exit(1)
        if len(shape) != 3:
            print(f"ERROR: --shape must be HxWxC, got {args.shape!r}")
            sys.exit(1)

    try:
        log_to_soc_test_cases(args.log, out=args.out, op=args.op,
                              values_per_line=args.values_per_line,
                              input_batches=args.input_batches,
                              broadcast_num=args.broadcast_num,
                              broadcast_mode=args.broadcast_mode,
                              shape=shape, dry_run=args.dry_run)
    except ValueError as exc:
        print(f"ERROR: {exc}")
        sys.exit(1)


def cmd_stress(args):
    prog = '%s stress' % os.path.basename(sys.argv[0])
    sys.exit(stress_main([], prog=prog))


# ── main ────────────────────────────────────────────────────────────────────

def main():
    argv = sys.argv[1:]
    stress_prog = '%s stress' % os.path.basename(sys.argv[0])
    if argv and argv[0] == 'stress':
        sys.exit(stress_main(argv[1:], prog=stress_prog))
    # Convenience: "tflite_cli.py run|compare|extract ..." is treated as
    # "tflite_cli.py stress run|compare|extract ...".
    if argv and argv[0] in ('run', 'retest', 'compare', 'extract'):
        sys.exit(stress_main(argv, prog=stress_prog))

    parser = argparse.ArgumentParser(
        description='TFLite model analyser, ONNX/PyTorch converter, fusion, '
                    'code generator, layer debugger & stress test')
    sub = parser.add_subparsers(dest='command', required=True)

    # analyze
    ap = sub.add_parser('analyze', help='Analyze a TFLite model')
    ap.add_argument('-i', required=True, dest='input_path',
                    help='input model file (.tflite)')
    ap.add_argument('-o', dest='output', default=None,
                    help='output model file (.tflite)')
    ap.add_argument('--optimize', action='store_true', default=False,
                    help='optimize peak working set size')
    ap.add_argument('--calc-macs', action='store_true', default=True,
                    help='calculate approximate MAC usage (default: on)')
    ap.add_argument('--calc-size', action='store_true', default=True,
                    help='calculate parameter size (default: on)')
    ap.add_argument('--csv', default=None,
                    help='output model analysis in CSV format into folder')
    ap.add_argument('--plot', default=None,
                    help='plot memory usage per operator to file')
    ap.set_defaults(func=cmd_analyze)

    # fuse
    fp = sub.add_parser('fuse', help='Fuse TFLite operator patterns')
    fp.add_argument('-i', required=True, dest='input_path',
                    help='input model file (.tflite)')
    fp.add_argument('-o', dest='output', default=None,
                    help='output model file (.tflite)')
    fp.add_argument('-p', '--pattern', nargs='+', default=None,
                    help='fusion patterns to apply (e.g. fuse_pad_conv fuse_conv_silu, or "all")')
    fp.set_defaults(func=cmd_fuse)

    # codegen
    cp = sub.add_parser('codegen', help='Generate initial TFLM inference code from a TFLite model')
    cp.add_argument('-i', required=True, dest='input_path',
                    help='input model file (.tflite)')
    cp.add_argument('-o', dest='output', default=None,
                    help='output project directory (default: model name)')
    cp.set_defaults(func=cmd_codegen)

    # convert
    cv = sub.add_parser('convert',
                        help='Convert an ONNX or PyTorch model to TFLite')
    cv.add_argument('-i', required=True, dest='input_path',
                    help='input model file (.onnx, or .pt/.pth/TorchScript '
                         'for --framework pytorch)')
    cv.add_argument('--framework', choices=('onnx', 'pytorch'),
                    default='onnx',
                    help='input framework (default: onnx)')
    cv.add_argument('-o', dest='output', default=None,
                    help='ONNX: output directory (default: <onnx name>); '
                         'PyTorch: output .tflite path or directory')
    cv.add_argument('--input-shape', nargs='+', type=int, default=None,
                    help='PyTorch only: model input shape, e.g. '
                         '--input-shape 1 3 224 224')
    cv.add_argument('--input-dtype',
                    choices=('float32', 'float16', 'int32', 'int64'),
                    default='float32',
                    help='PyTorch only: model input dtype (default: float32)')
    cv.add_argument('--quantize', choices=('none', 'int8', 'dynamic'),
                    default='int8',
                    help='PyTorch only: none = float, int8 = static full '
                         'integer (needs calibration), dynamic = '
                         'dynamic-range (default: int8)')
    cv.add_argument('--int8', action='store_true', default=False,
                    help='ONNX only: also produce a fully integer quantized '
                         '(INT8) model')
    cv.add_argument('--calib-dir', default=None,
                    help='directory of images used for INT8 calibration '
                         '(jpg/jpeg/png/bmp)')
    cv.add_argument('--calib-file', default=None,
                    help='ready-made calibration .npy: NHWC [N, H, W, C] '
                         'for ONNX, NCHW [N, C, H, W] for PyTorch')
    cv.add_argument('--calib-count', type=int, default=100,
                    help='number of calibration images to use (default: 100)')
    cv.add_argument('--ext', nargs='+', default=None,
                    help='calibration image extensions '
                         '(default: jpg jpeg png bmp)')
    cv.add_argument('--scale', type=float, default=255.0,
                    help='divide pixel values by this before calibration '
                         '(default: 255, i.e. [0, 1]; use 1 to keep 0-255)')
    cv.add_argument('--mean', nargs='+', type=float, default=None,
                    help='per-channel mean subtracted before calibration '
                         '(default: 0)')
    cv.add_argument('--std', nargs='+', type=float, default=None,
                    help='per-channel std divided before calibration '
                         '(default: 1)')
    cv.add_argument('--quant-type', choices=('per-tensor', 'per-channel'),
                    default=None,
                    help='INT8 weight quantization granularity '
                         '(default: per-tensor for ONNX, per-channel for '
                         'PyTorch)')
    cv.add_argument('--tflite-out', default=None,
                    help='copy the recommended .tflite to this path')
    cv.add_argument('--no-check', action='store_true', default=False,
                    help='skip the ONNX/TF output comparison (avoids '
                         'downloading test data)')
    cv.set_defaults(func=cmd_convert)

    # debug (subcommand group)
    dp = sub.add_parser('debug', help='Debugging tools')
    dsub = dp.add_subparsers(dest='debug_cmd', required=True)

    dl = dsub.add_parser('layer-by-layer', help='Compare layer-by-layer output data')
    dl.add_argument('--ref', required=True,
                    help='reference layer-by-layer data file (.bin)')
    dl.add_argument('--test', required=True,
                    help='MCU-generated layer-by-layer data file (.bin)')
    dl.add_argument('--model', default=None,
                    help='optional .tflite model file to show operator names')
    dl.add_argument('--rtol', type=float, default=1e-5,
                    help='relative tolerance (default: 1e-5)')
    dl.add_argument('--atol', type=float, default=1e-8,
                    help='absolute tolerance (default: 1e-8)')
    dl.set_defaults(func=cmd_debug_layer)

    th = dsub.add_parser('toheader', help='Convert debug .bin data to C header')
    th_group = th.add_mutually_exclusive_group(required=True)
    th_group.add_argument('--ref', default=None,
                          help='reference debug data file (.bin)')
    th_group.add_argument('--test', default=None,
                          help='MCU debug data file (.bin)')
    th.add_argument('-o', '--output', default=None,
                    help='output .h file (default: <input>.h)')
    th.add_argument('--layer', type=int, default=None,
                    help='only dump tensors of this layer (default: all layers)')
    th.set_defaults(func=cmd_debug_toheader)

    st = dsub.add_parser(
        'to_soc_test_cases',
        help='Convert a NACC debug log into layerN soc test case headers')
    st.add_argument('log', help='serial log of exactly one layer (.gz accepted)')
    st.add_argument('--out', default=None,
                    help='parent directory that receives layerN '
                         '(default: the matching soc_test_cases dir)')
    st.add_argument('--op', default='auto',
                    choices=['auto', 'conv', 'dwconv', 'avgpool', 'maxpool',
                             'add', 'mul', 'sub', 'fc', 'softmax',
                             'requantize', 'logistic', 'leaky'],
                    help='operator, auto-detected from the log title '
                         '(default: auto)')
    st.add_argument('--values-per-line', type=int, default=1,
                    help='array entries per generated source line (default: 1)')
    st.add_argument('--input-batches', type=int, default=1,
                    help='BASIC_INPUT_BATCHES (default: 1)')
    st.add_argument('--broadcast-num', type=int, default=0,
                    help='BASIC_BROADCAST_NUM (default: 0)')
    st.add_argument('--broadcast-mode', type=int, default=0,
                    help='BASIC_BROADCAST_MODE (default: 0)')
    st.add_argument('--shape', default=None,
                    help='HxWxC for operators whose log only carries an '
                         'element count (requantize / logistic)')
    st.add_argument('--dry-run', action='store_true',
                    help='parse and validate only, write nothing')
    st.set_defaults(func=cmd_debug_to_soc_test_cases)

    # future debug subcommands:
    # dx = dsub.add_parser('xxx', help='...')
    # dx.set_defaults(func=cmd_debug_xxx)

    # stress (automatic FPGA/QEMU regression test)
    # All arguments after "stress" are forwarded verbatim to the stress module
    # (see the interception in main()), so that "stress --help" shows the
    # module's own help instead of this parser's.
    sp = sub.add_parser(
        'stress', add_help=False,
        help='Run the NACC automatic stress test (codegen + board + QEMU cmp): '
             'stress run <model|dir>, stress retest <report>, '
             'stress compare <golden> <test>, stress extract <log>')
    sp.set_defaults(func=cmd_stress)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
