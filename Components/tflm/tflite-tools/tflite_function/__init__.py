from .tflite_model import TFLiteModel, PeakMemorySearchTooLarge
from .layer_by_layer_debugger import compare_files
from .tflite_fuse import FUSE_PATTERNS, fuse_model, read_tflite_model
from .parse_debug_data_to_header import convert_bin_to_header
from .generator_code import generate_inference_code
from .onnx_convert import convert_onnx_to_tflite
from .torch_convert import (convert_pytorch_to_tflite, parse_input_shape,
                            resolve_output_path)
from .to_soc_test_cases import log_to_soc_test_cases
from .stress import main as stress_main


def __getattr__(name):
    """Import TensorFlow-dependent helpers lazily.

    ``dump_layer_by_layer_data`` imports TensorFlow at module load. Loading
    TensorFlow before litert-torch makes the process crash with a segfault in
    some environments (TensorFlow and the JAX stack pulled in by LiteRT Torch
    clash over shared native libraries), so import it only when it is used.
    """
    if name == 'dump_layer_by_layer_data':
        from .dump_layer_by_layer_data import dump_layer_by_layer_data
        globals()[name] = dump_layer_by_layer_data
        return dump_layer_by_layer_data
    raise AttributeError(
        'module {!r} has no attribute {!r}'.format(__name__, name))

