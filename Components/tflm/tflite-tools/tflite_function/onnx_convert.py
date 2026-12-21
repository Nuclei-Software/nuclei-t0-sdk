#!/usr/bin/env python3
"""ONNX -> TFLite conversion for tflite-tools (onnx2tf based).

Converts an ONNX model into the usual onnx2tf outputs (FP32 / FP16 /
dynamic-range quantization) and, given calibration data, into a fully
integer quantized model whose inputs and outputs are int8 - the variant
TFLite Micro deployments normally want.

onnx2tf needs a newer Python / NumPy / TensorFlow stack than the analysis
tools, so it is imported lazily and installed from requirements-onnx.txt
(shared with the PyTorch converter) in a dedicated environment.
"""

import glob
import os
import random
import shutil
import tempfile

import numpy as np

DEFAULT_IMAGE_EXTENSIONS = ('jpg', 'jpeg', 'png', 'bmp')

# onnx2tf before 2.6 lacks convert() options used below (tflite_backend,
# test_data_nhwc_path, ...).
MIN_ONNX2TF_VERSION = (2, 6)

# onnx2tf writes one .tflite per quantization flavour; the first match wins.
_INT8_PREFERENCE = ('_full_integer_quant.tflite', '_integer_quant.tflite',
                    '_float16.tflite', '_dynamic_range_quant.tflite',
                    '_float32.tflite')
_FLOAT_PREFERENCE = ('_float32.tflite', '_float16.tflite',
                     '_dynamic_range_quant.tflite')


def _import_onnx():
    try:
        import onnx
    except ImportError as exc:
        raise RuntimeError(
            'the convert command needs the onnx package; install the '
            'conversion environment from requirements-onnx.txt: '
            '{}'.format(exc)) from exc
    return onnx


def onnx2tf_version_tuple(version):
    """Return the (major, minor) part of an onnx2tf version string."""
    parts = []
    for token in str(version).split('.')[:2]:
        digits = ''.join(char for char in token if char.isdigit())
        parts.append(int(digits) if digits else 0)
    while len(parts) < 2:
        parts.append(0)
    return tuple(parts)


def _import_onnx2tf():
    try:
        import onnx2tf
    except ImportError as exc:
        raise RuntimeError(
            'the convert command needs onnx2tf, and onnx2tf requires a '
            'separate Python >= 3.12 environment (numpy 2.x, TensorFlow '
            '2.21) that conflicts with the numpy<2 / TensorFlow 2.13 pins '
            'of requirements.txt; create a dedicated virtual environment '
            'and run "python -m pip install -r requirements-onnx.txt"'
            ': {}'.format(exc)
        ) from exc

    version = getattr(onnx2tf, '__version__', '0')
    if onnx2tf_version_tuple(version) < MIN_ONNX2TF_VERSION:
        raise RuntimeError(
            'onnx2tf {} is too old for the convert command; onnx2tf >= {} is '
            'required. Install the conversion environment from '
            'requirements-onnx.txt'.format(version, '.'.join(
                str(part) for part in MIN_ONNX2TF_VERSION)))
    return onnx2tf


def get_onnx_input_info(onnx_path):
    """Return (name, shape) of the first non-initializer graph input.

    Unknown dimensions are reported as 1, matching what onnx2tf assumes.
    """
    onnx = _import_onnx()
    model = onnx.load(os.fspath(onnx_path))
    initializers = {init.name for init in model.graph.initializer}
    for value_info in model.graph.input:
        if value_info.name in initializers:
            continue
        shape = []
        for dim in value_info.type.tensor_type.shape.dim:
            shape.append(dim.dim_value if dim.dim_value > 0 else 1)
        return value_info.name, shape
    raise ValueError('ONNX model has no graph input: {}'.format(onnx_path))


def collect_images(image_dir, extensions=None):
    """Return sorted image paths in `image_dir` matching `extensions`."""
    extensions = extensions or DEFAULT_IMAGE_EXTENSIONS
    paths = []
    for ext in extensions:
        ext = ext.lower().lstrip('.')
        if not ext:
            continue
        paths.extend(glob.glob(os.path.join(image_dir, '*.{}'.format(ext))))
        paths.extend(glob.glob(os.path.join(image_dir,
                                             '*.{}'.format(ext.upper()))))
    return sorted(set(paths))


def make_calibration_data(image_dir, input_shape, count, output_path,
                          extensions=None, scale=255.0, seed=None,
                          log=print):
    """Build an NHWC [N, H, W, C] float32 batch from images in `image_dir`.

    `input_shape` is the ONNX (NCHW) input shape. Images are converted to
    RGB (or grayscale for a single-channel input), resized to the model
    height/width and divided by `scale` (255 -> [0, 1]).
    """
    if len(input_shape) != 4:
        raise ValueError(
            'INT8 calibration from images needs a 4-D NCHW model input, '
            'got shape {}; pass a ready-made NHWC array with --calib-file '
            'instead'.format(list(input_shape)))
    if not os.path.isdir(image_dir):
        raise FileNotFoundError(
            'calibration image directory not found: {}'.format(image_dir))
    _, channels, height, width = input_shape
    if channels not in (1, 3):
        raise ValueError(
            'calibration from images supports 1 or 3 input channels, got {}'
            .format(channels))
    if count < 1:
        raise ValueError('calibration image count must be >= 1')
    if scale <= 0:
        raise ValueError('scale must be > 0')

    extensions = extensions or DEFAULT_IMAGE_EXTENSIONS
    paths = collect_images(image_dir, extensions)
    if not paths:
        raise FileNotFoundError(
            'no calibration images ({}) found in {}'.format(
                ', '.join(extensions), image_dir))

    random.Random(seed).shuffle(paths)
    paths = paths[:count]

    from PIL import Image

    mode = 'L' if channels == 1 else 'RGB'
    batch = []
    for path in paths:
        with Image.open(path) as img:
            img = img.convert(mode).resize((width, height), Image.BILINEAR)
            arr = np.asarray(img, dtype=np.float32) / scale
        if channels == 1:
            arr = arr[..., np.newaxis]
        batch.append(arr)

    data = np.stack(batch, axis=0)
    np.save(output_path, data)
    log('Using {} image(s) for calibration, shape={}'.format(
        len(paths), list(data.shape)))
    return data


def make_dummy_input(input_shape, output_path, seed=None):
    """Create the NHWC (for 4-D inputs) random test batch onnx2tf expects."""
    data = np.random.RandomState(seed).rand(*input_shape).astype(np.float32)
    if len(input_shape) == 4:
        data = np.transpose(data, (0, 2, 3, 1))
    np.save(output_path, data)
    return data


def list_converted_models(output_dir):
    """Return the .tflite files onnx2tf wrote into `output_dir`."""
    return sorted(glob.glob(os.path.join(output_dir, '*.tflite')))


def find_converted_model(output_dir, quantized=False, stem=None):
    """Return the .tflite matching the requested quantization, or None.

    Models named after `<stem>` win over unrelated models that may already
    sit in the same output folder.
    """
    suffixes = _INT8_PREFERENCE if quantized else _FLOAT_PREFERENCE
    models = sorted(glob.glob(os.path.join(output_dir, '*.tflite')))
    if stem:
        own = [path for path in models
               if os.path.basename(path).startswith(stem + '_')]
        if own:
            models = own
    for suffix in suffixes:
        for model in models:
            if model.endswith(suffix):
                return model
    return None


def _load_calibration_file(path, input_shape, log=print):
    """Load and validate a user supplied NHWC calibration array."""
    if not os.path.isfile(path):
        raise FileNotFoundError(
            'calibration file not found: {}'.format(path))
    data = np.load(path, mmap_mode='r')
    if len(input_shape) == 4:
        expected = (input_shape[2], input_shape[3], input_shape[1])
        layout = 'NHWC [N, H, W, C]'
    else:
        expected = tuple(input_shape[1:])
        layout = 'a sample shape of {}'.format(list(expected))
    if tuple(data.shape[1:]) != expected:
        raise ValueError(
            'calibration array {} has sample shape {}, expected {} for model '
            'input shape {}; save it as {}'.format(
                path, list(data.shape[1:]), list(expected),
                list(input_shape), layout))
    log('Using {} calibration sample(s) from {}'.format(data.shape[0], path))
    return data


def _per_channel(values, channels, default):
    """Expand a mean/std option into a per-channel list."""
    if values is None:
        return [default] * channels
    values = list(values)
    if len(values) == 1:
        return values * channels
    if len(values) != channels:
        raise ValueError(
            'expected 1 or {} per-channel value(s), got {}'.format(
                channels, len(values)))
    return values


def convert_onnx_to_tflite(onnx_path, output_dir=None, int8=False,
                           calib_dir=None, calib_file=None, calib_count=100,
                           extensions=None, scale=255.0, mean=None, std=None,
                           quant_type='per-tensor', check=True,
                           tflite_out=None, log=print):
    """Convert `onnx_path` to TFLite and return the recommended .tflite path.

    With `int8=True` a fully integer quantized model is produced too; it
    needs calibration data from `calib_dir` (images) or `calib_file` (a
    ready-made NHWC .npy). `tflite_out`, when given, receives a copy of the
    recommended model.
    """
    onnx_path = os.fspath(onnx_path)
    if not os.path.isfile(onnx_path):
        raise FileNotFoundError('ONNX file not found: {}'.format(onnx_path))
    if int8 and not calib_dir and not calib_file:
        raise ValueError('INT8 quantization requires --calib-dir DIR or '
                         '--calib-file FILE')

    onnx2tf = _import_onnx2tf()
    input_name, input_shape = get_onnx_input_info(onnx_path)
    stem = os.path.splitext(os.path.basename(onnx_path.replace('\\', '/')))[0]
    if output_dir is None:
        output_dir = stem
    output_dir = os.fspath(output_dir)
    os.makedirs(output_dir, exist_ok=True)

    log('Converting ONNX model: {}'.format(onnx_path))
    log('Detected input: name={}, shape={} (NCHW)'.format(
        input_name, list(input_shape)))

    channels = input_shape[1] if len(input_shape) == 4 else 1
    with tempfile.TemporaryDirectory(prefix='onnx2tf_data_') as data_dir:
        if calib_file:
            data_path = os.fspath(calib_file)
            _load_calibration_file(data_path, input_shape, log=log)
        elif calib_dir:
            data_path = os.path.join(data_dir, 'calib_data.npy')
            make_calibration_data(calib_dir, input_shape, calib_count,
                                  data_path, extensions=extensions,
                                  scale=scale, log=log)
        else:
            data_path = os.path.join(data_dir, 'test_data.npy')
            make_dummy_input(input_shape, data_path)

        convert_kwargs = {
            'input_onnx_file_path': onnx_path,
            'output_folder_path': output_dir,
            'check_onnx_tf_outputs_elementwise_close_full': False,
        }
        if int8:
            convert_kwargs.update({
                'custom_input_op_name_np_data_path': [[
                    input_name,
                    data_path,
                    _per_channel(mean, channels, 0.0),
                    _per_channel(std, channels, 1.0),
                ]],
                'output_integer_quantized_tflite': True,
                'quant_type': quant_type,
                'tflite_backend': 'tf_converter',
            })
        else:
            convert_kwargs['test_data_nhwc_path'] = data_path
        if not check:
            convert_kwargs['check_onnx_tf_outputs_elementwise_close'] = False

        log('Running onnx2tf conversion ({}), this can take several minutes '
            '...'.format('INT8' if int8 else 'float'))
        onnx2tf.convert(**convert_kwargs)

    models = list_converted_models(output_dir)
    if not models:
        raise RuntimeError(
            'onnx2tf finished but no .tflite file was created in {}'.format(
                output_dir))
    log('Generated TFLite models:')
    for path in models:
        log('  {}'.format(path))

    best = find_converted_model(output_dir, quantized=int8, stem=stem)
    if int8 and (best is None or
                 '_integer_quant.tflite' not in os.path.basename(best)):
        raise RuntimeError(
            'INT8 quantization produced no quantized model in {}; see the '
            'onnx2tf log above'.format(output_dir))
    if best is None:
        best = models[0]
    log('Recommended model: {}'.format(best))

    if tflite_out:
        tflite_out = os.fspath(tflite_out)
        parent = os.path.dirname(os.path.abspath(tflite_out))
        os.makedirs(parent, exist_ok=True)
        shutil.copyfile(best, tflite_out)
        log('Copied to: {}'.format(tflite_out))
        return tflite_out
    return best
