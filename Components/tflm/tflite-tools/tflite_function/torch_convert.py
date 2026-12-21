#!/usr/bin/env python3
"""PyTorch -> TFLite conversion for tflite-tools (LiteRT Torch based).

Uses LiteRT Torch - the ``litert_torch`` package, formerly ``ai_edge_torch`` -
to lower a PyTorch model to a ``.tflite`` flatbuffer and, optionally, to
quantize it with PyTorch's PT2E flow:

  * ``int8``    : static, full-integer quantization (needs calibration data)
  * ``dynamic`` : dynamic-range quantization (weights int8, no calibration)
  * ``none``    : plain float32 model

Both packages are imported lazily because they need Python >= 3.9/3.10 and
torch >= 2.1, which is newer than the stack pinned by requirements.txt for the
analysis tools. Install requirements-torch.txt in a dedicated environment.
"""

import os
import random

import numpy as np

from .onnx_convert import DEFAULT_IMAGE_EXTENSIONS, collect_images

MIN_TORCH_VERSION = (2, 1)
QUANT_MODES = ('none', 'int8', 'dynamic')

_INPUT_DTYPES = ('float32', 'float16', 'int32', 'int64')

TORCHSCRIPT_NOT_SUPPORTED = (
    'TorchScript is not supported: litert-torch converts through '
    'torch.export, which rejects ScriptModules. Re-export with '
    'torch.export.save(torch.export.export(model, sample_inputs), '
    '"model.pt2"), or save the eager module with '
    'torch.save(model, "model.pt")')


def _version_tuple(text):
    """Return the (major, minor) part of a version string."""
    parts = []
    for token in str(text).split('+')[0].split('.')[:2]:
        digits = ''.join(char for char in token if char.isdigit())
        parts.append(int(digits) if digits else 0)
    while len(parts) < 2:
        parts.append(0)
    return tuple(parts)


def _import_torch():
    try:
        import torch
    except ImportError as exc:
        raise RuntimeError(
            'the convert command needs torch >= {}; install the conversion '
            'environment from requirements-torch.txt: {}'.format(
                '.'.join(str(p) for p in MIN_TORCH_VERSION), exc)) from exc

    if _version_tuple(getattr(torch, '__version__', '0')) < MIN_TORCH_VERSION:
        raise RuntimeError(
            'torch {} is too old for PyTorch -> TFLite conversion; '
            'torch >= {} is required (requirements-torch.txt)'.format(
                getattr(torch, '__version__', '?'),
                '.'.join(str(p) for p in MIN_TORCH_VERSION)))
    return torch


def _import_litert_torch():
    """Return litert_torch, falling back to the older ai_edge_torch."""
    try:
        import litert_torch
        return litert_torch
    except ImportError:
        pass
    try:
        import ai_edge_torch
        return ai_edge_torch
    except ImportError as exc:
        raise RuntimeError(
            'the convert command needs litert-torch (or ai-edge-torch); '
            'install the conversion environment from '
            'requirements-torch.txt: {}'.format(exc)
        ) from exc


def parse_input_shape(values):
    """Normalise --input-shape (list of int/str) into a tuple of ints."""
    if values is None:
        raise ValueError(
            'PyTorch conversion needs --input-shape, e.g. '
            '--input-shape 1 3 224 224')
    try:
        shape = tuple(int(v) for v in values)
    except (TypeError, ValueError):
        raise ValueError('invalid --input-shape: {}'.format(values))
    if not shape or any(dim <= 0 for dim in shape):
        raise ValueError(
            'every --input-shape dimension must be > 0, got {}'.format(
                list(shape)))
    return shape


def default_output_name(pytorch_path, quantize):
    stem = os.path.splitext(os.path.basename(os.fspath(pytorch_path).replace(
        '\\', '/')))[0]
    suffix = {'int8': '_int8', 'dynamic': '_dynamic'}.get(quantize, '')
    return '{}{}.tflite'.format(stem, suffix)


def resolve_output_path(pytorch_path, output, quantize):
    """Map the CLI -o value (file or directory) to the final .tflite path."""
    name = default_output_name(pytorch_path, quantize)
    if not output:
        return os.path.join(os.path.dirname(os.path.abspath(pytorch_path)),
                            name)
    output = os.fspath(output)
    if output.lower().endswith('.tflite'):
        return output
    return os.path.join(output, name)


def load_pytorch_model(pytorch_path, torch_module, log=print):
    """Load a pickled torch.nn.Module or a torch.export archive (.pt2).

    LiteRT Torch converts through ``torch.export``, so TorchScript files are
    rejected: export the model with
    ``torch.export.save(torch.export.export(model, args), "model.pt2")`` or
    save the eager module with ``torch.save(model, "model.pt")``. A bare
    state_dict cannot be converted either (the module structure is missing).
    """
    obj = None
    try:
        obj = torch_module.load(pytorch_path, map_location='cpu',
                                weights_only=False)
    except TypeError:  # torch < 2.0 has no weights_only argument
        try:
            obj = torch_module.load(pytorch_path, map_location='cpu')
        except Exception:
            obj = None
    except Exception:
        obj = None  # not a pickled module, try the torch.export archive

    if obj is not None:
        if hasattr(obj, 'eval') and hasattr(obj, 'forward'):
            script_module = getattr(getattr(torch_module, 'jit', None),
                                    'ScriptModule', None)
            if script_module is not None and isinstance(obj, script_module):
                raise ValueError(TORCHSCRIPT_NOT_SUPPORTED)
            log('Loaded pickled torch.nn.Module (the file is trusted code and '
                'is executed while loading)')
            return obj.eval()
        if isinstance(obj, dict):
            raise ValueError(
                '{} looks like a state_dict, not a module; save the whole '
                'module with torch.save(model, ...) or export it with '
                'torch.export.save(...) and pass the resulting .pt2 '
                'file'.format(pytorch_path))
        raise ValueError(
            '{} does not contain a torch module (got {})'.format(
                pytorch_path, type(obj).__name__))

    load_export = getattr(getattr(torch_module, 'export', None), 'load', None)
    if load_export is not None:
        exported = None
        try:
            exported = load_export(pytorch_path)
        except Exception:
            exported = None
        if exported is not None:
            graph = (exported.module()
                     if hasattr(exported, 'module') else exported)
            log('Loaded torch.export archive (ExportedProgram): {}'.format(
                pytorch_path))
            try:
                graph = graph.eval()
            except Exception:
                pass  # exported graphs are already in inference mode
            return graph

    try:
        torch_module.jit.load(pytorch_path, map_location='cpu')
    except Exception:
        pass
    else:
        raise ValueError(TORCHSCRIPT_NOT_SUPPORTED)

    raise ValueError(
        '{} is not a supported PyTorch checkpoint: expected a pickled '
        'torch.nn.Module (torch.save(model, ...)) or a torch.export '
        'archive (.pt2)'.format(pytorch_path))


def make_sample_inputs(torch_module, input_shape, input_dtype='float32',
                       seed=0):
    """Build the tuple of sample tensors ai_edge_torch.convert() traces with."""
    if input_dtype not in _INPUT_DTYPES:
        raise ValueError(
            'unsupported --input-dtype {}; choose one of {}'.format(
                input_dtype, ', '.join(_INPUT_DTYPES)))
    generator = torch_module.Generator().manual_seed(seed)
    if input_dtype in ('float32', 'float16'):
        dtype = getattr(torch_module, input_dtype)
        tensor = torch_module.randn(*input_shape, generator=generator,
                                    dtype=dtype)
    else:
        dtype = getattr(torch_module, input_dtype)
        tensor = torch_module.zeros(*input_shape, dtype=dtype)
    return (tensor,)


def _per_channel_value(values, channels, default):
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


def _normalise_image(path, channels, height, width, mode, scale, mean, std):
    from PIL import Image

    with Image.open(path) as img:
        img = img.convert(mode).resize((width, height), Image.BILINEAR)
        arr = np.asarray(img, dtype=np.float32) / scale
    if channels == 1:
        arr = arr[..., np.newaxis]
    arr = (arr - np.asarray(mean, dtype=np.float32)) / np.asarray(
        std, dtype=np.float32)
    return np.transpose(arr, (2, 0, 1))  # HWC -> CHW


def make_calibration_samples(torch_module, input_shape, calib_dir=None,
                             calib_file=None, count=100, extensions=None,
                             scale=255.0, mean=None, std=None, seed=None,
                             log=print):
    """Return a list of single-sample tensors used to calibrate PT2E.

    ``calib_file`` is a .npy holding [N, ...] samples in the model's own
    layout (NCHW for images). ``calib_dir`` builds the batch from images,
    resized to the model height/width, divided by ``scale`` and normalised
    per channel with ``mean``/``std``.
    """
    samples = []
    if calib_file:
        if not os.path.isfile(calib_file):
            raise FileNotFoundError(
                'calibration file not found: {}'.format(calib_file))
        data = np.load(calib_file)
        if tuple(data.shape[1:]) == tuple(input_shape[1:]):
            # [N, C, H, W] -> N samples without the batch dimension
            if input_shape[0] != 1:
                raise ValueError(
                    'calibration array {} holds {} sample(s) of shape {}, but '
                    'the model input is {}; save samples that already have '
                    'the full input shape'.format(
                        calib_file, data.shape[0], list(data.shape[1:]),
                        list(input_shape)))
            samples = [np.reshape(data[i], input_shape)
                       for i in range(data.shape[0])]
        elif tuple(data.shape) == tuple(input_shape):
            samples = [data]
        else:
            raise ValueError(
                'calibration array {} has shape {}, expected [{}, {}] or '
                '{} for model input shape {}'.format(
                    calib_file, list(data.shape), data.shape[0],
                    ', '.join(str(d) for d in input_shape[1:]),
                    list(input_shape), list(input_shape)))
        log('Using {} calibration sample(s) from {}, sample shape={}'.format(
            len(samples), calib_file, list(np.shape(samples[0]))))
        return [_to_tensor(torch_module, s) for s in samples]

    if not calib_dir:
        return None
    if len(input_shape) != 4:
        raise ValueError(
            'image calibration needs a 4-D PyTorch input (N, C, H, W), got '
            '{}; pass a ready-made .npy with --calib-file instead'.format(
                list(input_shape)))
    if not os.path.isdir(calib_dir):
        raise FileNotFoundError(
            'calibration image directory not found: {}'.format(calib_dir))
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
    paths = collect_images(calib_dir, extensions)
    if not paths:
        raise FileNotFoundError(
            'no calibration images ({}) found in {}'.format(
                ', '.join(extensions), calib_dir))
    random.Random(seed).shuffle(paths)
    paths = paths[:count]

    if input_shape[0] != 1:
        raise ValueError(
            'calibration from images needs a batch size of 1, got model '
            'input {}; pass a ready-made .npy with --calib-file '
            'instead'.format(list(input_shape)))

    mode = 'L' if channels == 1 else 'RGB'
    mean = _per_channel_value(mean, channels, 0.0)
    std = _per_channel_value(std, channels, 1.0)
    for path in paths:
        samples.append(np.reshape(
            _normalise_image(path, channels, height, width, mode, scale,
                             mean, std), input_shape))
    log('Using {} image(s) for calibration, sample shape={}'.format(
        len(samples), list(samples[0].shape)))
    return [_to_tensor(torch_module, s) for s in samples]


def _to_tensor(torch_module, array):
    return torch_module.from_numpy(np.ascontiguousarray(array,
                                                        dtype=np.float32))


def _capture_graph(torch_module, model, sample_inputs):
    """Export a graph PT2E can annotate (API name varies across versions)."""
    errors = []
    export = getattr(torch_module, 'export', None)
    if export is not None:
        try:
            return export.export(model, sample_inputs).module()
        except Exception as exc:  # noqa: BLE001 - fall through to legacy API
            errors.append('torch.export: {}'.format(exc))
    legacy = getattr(getattr(torch_module, '_export', None),
                     'capture_pre_autograd_graph', None)
    if legacy is not None:
        try:
            return legacy(model, sample_inputs)
        except Exception as exc:  # noqa: BLE001
            errors.append('capture_pre_autograd_graph: {}'.format(exc))
    raise RuntimeError(
        'could not capture a graph for quantization; the model must be '
        'exportable by torch.export ({}). Try converting to TorchScript '
        'first.'.format('; '.join(errors) or 'no export API available'))


def _import_pt2e():
    try:
        from torch.ao.quantization.quantize_pt2e import (convert_pt2e,
                                                         prepare_pt2e)
    except ImportError:
        from torchao.quantization.pt2e.quantize_pt2e import (convert_pt2e,
                                                             prepare_pt2e)
    return prepare_pt2e, convert_pt2e


def _quantize_model(torch_module, edge_module, model, sample_inputs,
                    per_channel, dynamic, calibration, log=print):
    """Run the PT2E flow and return (quantized_model, quant_config)."""
    import importlib

    package = edge_module.__name__
    quantizer_mod = importlib.import_module(
        package + '.quantize.pt2e_quantizer')
    config_mod = importlib.import_module(package + '.quantize.quant_config')

    config = quantizer_mod.get_symmetric_quantization_config(
        is_per_channel=per_channel, is_dynamic=dynamic)
    quantizer = quantizer_mod.PT2EQuantizer().set_global(config)

    prepare_pt2e, convert_pt2e = _import_pt2e()
    graph = _capture_graph(torch_module, model, sample_inputs)
    prepared = prepare_pt2e(graph, quantizer)

    if calibration:
        log('Calibrating with {} sample(s) ...'.format(len(calibration)))
        sample = None
        try:
            with torch_module.no_grad():
                for sample in calibration:
                    prepared(sample)
        except Exception as exc:
            raise RuntimeError(
                'calibration failed: sample shape {} does not fit the model '
                'input {} ({}). Check --input-shape and the calibration '
                'data.'.format(
                    list(np.shape(sample)),
                    list(np.shape(sample_inputs[0])), exc)) from exc

    log('Converting the calibrated graph to a quantized model ...')
    quantized = convert_pt2e(prepared, fold_quantize=False)
    move_to_eval = getattr(getattr(torch_module, 'ao', None), 'quantization',
                           None)
    if move_to_eval is not None and hasattr(
            move_to_eval, 'move_exported_model_to_eval'):
        move_to_eval.move_exported_model_to_eval(quantized)
    return quantized, config_mod.QuantConfig(pt2e_quantizer=quantizer)


def _tflite_smoke_check(tflite_path, sample_array, log=print):
    """Load the exported model with the TFLite interpreter and run once."""
    try:
        import tensorflow as tf
    except ImportError:
        log('WARNING: tensorflow is not available, skipping the smoke check')
        return None
    try:
        interpreter = tf.lite.Interpreter(model_path=os.fspath(tflite_path))
        interpreter.allocate_tensors()
        details = interpreter.get_input_details()[0]
        data = np.asarray(sample_array, dtype=np.float32)
        dtype = details['dtype']
        if dtype in (np.int8, np.uint8):
            scale, zero = details['quantization']
            if scale > 0:
                qmin, qmax = (-128, 127) if dtype == np.int8 else (0, 255)
                data = np.clip(np.round(data / scale + zero), qmin, qmax)
            data = data.astype(dtype)
        else:
            data = data.astype(dtype)
        interpreter.set_tensor(details['index'], data)
        interpreter.invoke()
        outputs = [interpreter.get_tensor(o['index'])
                   for o in interpreter.get_output_details()]
        log('Smoke check OK: input dtype={}, {} output(s), shapes {}'.format(
            np.dtype(dtype).name, len(outputs),
            [list(o.shape) for o in outputs]))
        return outputs
    except Exception as exc:  # noqa: BLE001 - report, do not fail conversion
        log('WARNING: TFLite smoke check failed: {}'.format(exc))
        return None


def convert_pytorch_to_tflite(pytorch_path, tflite_out=None,
                              input_shape=(1, 3, 224, 224),
                              input_dtype='float32', quantize='int8',
                              per_channel=True, calib_dir=None,
                              calib_file=None, calib_count=100,
                              extensions=None, scale=255.0, mean=None,
                              std=None, check=True, seed=0, log=print):
    """Convert a PyTorch model to TFLite and return the .tflite path.

    ``quantize`` is one of ``none`` / ``int8`` / ``dynamic``; ``int8`` needs
    calibration data from ``calib_dir`` (images) or ``calib_file`` (.npy in
    the model's layout, NCHW for images). ``per_channel`` selects per-channel
    weight quantization, ``dynamic=True`` is the dynamic-range variant.
    """
    pytorch_path = os.fspath(pytorch_path)
    if not os.path.isfile(pytorch_path):
        raise FileNotFoundError(
            'PyTorch model not found: {}'.format(pytorch_path))
    if quantize not in QUANT_MODES:
        raise ValueError(
            'unsupported quantize mode {}; choose one of {}'.format(
                quantize, ', '.join(QUANT_MODES)))
    if quantize == 'int8' and not calib_dir and not calib_file:
        raise ValueError(
            'static INT8 quantization requires --calib-dir DIR or '
            '--calib-file FILE (use --quantize dynamic for a calibration-free '
            'model)')

    input_shape = tuple(int(dim) for dim in input_shape)
    torch_module = _import_torch()
    edge_module = _import_litert_torch()

    if tflite_out is None:
        tflite_out = resolve_output_path(pytorch_path, None, quantize)
    tflite_out = os.fspath(tflite_out)
    os.makedirs(os.path.dirname(os.path.abspath(tflite_out)), exist_ok=True)

    log('Converting PyTorch model: {}'.format(pytorch_path))
    log('Framework: {} {}, torch {}'.format(
        edge_module.__name__, getattr(edge_module, '__version__', '?'),
        torch_module.__version__))
    log('Input: shape={} dtype={}, quantize={}'.format(
        list(input_shape), input_dtype, quantize))

    model = load_pytorch_model(pytorch_path, torch_module, log=log)
    sample_inputs = make_sample_inputs(torch_module, input_shape, input_dtype,
                                       seed=seed)

    quant_config = None
    if quantize != 'none':
        calibration = None
        if quantize == 'int8':
            calibration = make_calibration_samples(
                torch_module, input_shape, calib_dir=calib_dir,
                calib_file=calib_file, count=calib_count,
                extensions=extensions, scale=scale, mean=mean, std=std,
                seed=seed, log=log)
        model, quant_config = _quantize_model(
            torch_module, edge_module, model, sample_inputs,
            per_channel=per_channel, dynamic=(quantize == 'dynamic'),
            calibration=calibration, log=log)

    log('Running LiteRT Torch conversion, this can take several minutes ...')
    convert_kwargs = {}
    if quant_config is not None:
        convert_kwargs['quant_config'] = quant_config
    edge_model = edge_module.convert(model, sample_inputs, **convert_kwargs)
    edge_model.export(tflite_out)
    log('Exported: {} ({} bytes)'.format(tflite_out,
                                         os.path.getsize(tflite_out)))

    if check:
        sample_array = sample_inputs[0].detach().cpu().numpy()
        _tflite_smoke_check(tflite_out, sample_array, log=log)
    return tflite_out
