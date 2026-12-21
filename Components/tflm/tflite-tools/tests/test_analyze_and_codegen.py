"""Tests for model analysis (analyze) and inference-code generation (codegen)."""

import contextlib
import io
import re
import tempfile
import unittest
from argparse import Namespace
from pathlib import Path

import numpy as np

import tflite_cli
from tflite_function import TFLiteModel
from tflite_function.generator_code.main import generate_inference_code
from tflite_function.tflite import Model
from tflite_function.tflite.BuiltinOperator import BuiltinOperator
from tflite_function.tflite.TensorType import TensorType

_EXAMPLES = Path(__file__).resolve().parents[2] / 'examples'
_MNIST = (_EXAMPLES / 'mnist' / 'pretrained_models' /
          'st_mnist_v1_28_tfs_int8.tflite')
_FUSED_YOLO = (_EXAMPLES / 'yolov8n_fused' / 'pretrained_models' /
               'yolov8n_256_quant_pc_uf_od_coco-person_pad_conv2d_silu.tflite')

_WEIGHT_OPCODES = (BuiltinOperator.CONV_2D, BuiltinOperator.DEPTHWISE_CONV_2D,
                   BuiltinOperator.FULLY_CONNECTED)


def _analyze_args(path, **overrides):
  args = dict(input_path=str(path), output=None, optimize=False,
              calc_macs=False, calc_size=False, csv=None, plot=None,
              clusters=0)
  args.update(overrides)
  return Namespace(**args)


def _weight_arrays(model_bytes):
  """Return [(buffer_index, ndarray)] for the conv/fc weight buffers."""
  model = Model.Model.GetRootAsModel(model_bytes, 0)
  subgraph = model.Subgraphs(0)
  dtypes = {
      TensorType.INT8: np.int8,
      TensorType.INT16: np.int16,
      TensorType.INT32: np.int32,
      TensorType.FLOAT32: np.float32,
  }

  weights = []
  for i in range(subgraph.OperatorsLength()):
    op = subgraph.Operators(i)
    opcode = model.OperatorCodes(op.OpcodeIndex()).BuiltinCode()
    if opcode not in _WEIGHT_OPCODES:
      continue
    tensor = subgraph.Tensors(op.InputsAsNumpy()[1])
    buffer = model.Buffers(tensor.Buffer())
    arr = np.frombuffer(buffer.DataAsNumpy(), dtype=dtypes[tensor.Type()])
    weights.append((tensor.Buffer(), arr))
  return weights


class AnalyzeCommandTest(unittest.TestCase):

  def _run_analyze(self, **overrides):
    stdout = io.StringIO()
    with contextlib.redirect_stdout(stdout):
      tflite_cli.cmd_analyze(_analyze_args(_MNIST, **overrides))
    return stdout.getvalue()

  def test_prints_analysis_without_any_flag(self):
    output = self._run_analyze()
    self.assertIn('Tensor information (weights excluded)', output)
    self.assertIn('Operator execution schedule', output)
    self.assertIn('Current peak memory usage', output)
    self.assertNotIn('Total MACs', output)
    self.assertNotIn('Total weight size', output)

  def test_calc_flags_add_macs_and_size_columns(self):
    output = self._run_analyze(calc_macs=True, calc_size=True)
    self.assertIn('Total MACs', output)
    self.assertIn('Size', output)


class CodegenOpResolverTest(unittest.TestCase):

  def test_fused_model_registers_sdk_custom_op(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      output_dir = generate_inference_code(str(_FUSED_YOLO), tmp_dir)
      test_cc = (Path(output_dir) / 'src' /
                 (_FUSED_YOLO.stem + '_test.cc')).read_text()

    self.assertIn('#include "tensorflow/lite/micro/kernels/nmsis_nn/'
                  'fused_pad_conv2d_silu.h"', test_cc)
    self.assertIn('op_resolver.AddCustom("CONV_2D_SILU", '
                  'tflite::Register_CONV_2D_SILU())', test_cc)
    self.assertNotIn('${', test_cc)

    # Every registration must fit in the resolver's static capacity.
    capacity = int(re.search(r'MicroMutableOpResolver<(\d+)>', test_cc).group(1))
    self.assertEqual(capacity, test_cc.count('TF_LITE_ASSERT(op_resolver.'))

  def test_unknown_custom_op_is_rejected(self):
    patched = _FUSED_YOLO.read_bytes().replace(b'CONV_2D_SILU',
                                              b'CONV_2D_SILX')
    self.assertIn(b'CONV_2D_SILX', patched)

    with tempfile.TemporaryDirectory() as tmp_dir:
      model_path = Path(tmp_dir) / 'patched.tflite'
      model_path.write_bytes(patched)
      with self.assertRaises(RuntimeError) as context:
        generate_inference_code(str(model_path), str(Path(tmp_dir) / 'proj'))

    self.assertIn('CONV_2D_SILX', str(context.exception))


class CodegenAddOpNameTest(unittest.TestCase):
  """Builtin operator name -> MicroMutableOpResolver::Add* method name."""

  def test_resolver_method_names(self):
    from tflite_function.generator_code.main import _add_op_name
    cases = {
        'BATCH_MATMUL': 'AddBatchMatMul',
        'CUMSUM': 'AddCumSum',
        'PADV2': 'AddPadV2',
        'CONV_2D': 'AddConv2D',
        'DEPTHWISE_CONV_2D': 'AddDepthwiseConv2D',
        'FULLY_CONNECTED': 'AddFullyConnected',
        'SOFTMAX': 'AddSoftmax',
        'LOGISTIC': 'AddLogistic',
    }
    for op_name, expected in cases.items():
      self.assertEqual(_add_op_name(op_name), expected)

  def test_supported_op_names_match_resolver_header(self):
    header = (Path(__file__).resolve().parents[2] / 'tensorflow' / 'lite' /
              'micro' / 'micro_mutable_op_resolver.h')
    if not header.is_file():
      self.skipTest('TFLM resolver header not available')
    have = {m[:-1].strip()
            for m in re.findall(r'Add[A-Za-z0-9_]+\s*\(', header.read_text())}
    lower = {h.lower(): h for h in have}

    from tflite_function.generator_code.main import _OPCODE_NAMES, _add_op_name
    wrong = []
    for op_name in _OPCODE_NAMES.values():
      add = _add_op_name(op_name)
      if add not in have and add.lower() in lower:
        wrong.append((op_name, add, lower[add.lower()]))
    self.assertEqual(wrong, [])


class CodegenGeneratedProjectTest(unittest.TestCase):

  def test_generated_project_layout_and_model_data(self):
    raw = _MNIST.read_bytes()
    stem = _MNIST.stem
    with tempfile.TemporaryDirectory() as tmp_dir:
      output_dir = Path(generate_inference_code(str(_MNIST), tmp_dir))
      src_dir = output_dir / 'src'
      files = {path.name for path in src_dir.iterdir()}
      expected = {'Makefile', stem + '_test.cc', stem + '_model_data.cc',
                  stem + '_model_data.h'}
      self.assertTrue(expected.issubset(files), sorted(files))

      test_cc = (src_dir / (stem + '_test.cc')).read_text()
      data_cc = (src_dir / (stem + '_model_data.cc')).read_text()

    self.assertIn('g_%s_model_data' % stem, test_cc)
    self.assertIn('const unsigned int g_%s_model_data_size = %d;'
                  % (stem, len(raw)), data_cc)

    # The embedded byte array must be identical to the .tflite file.
    body = re.search(r'g_%s_model_data\[\] = \{(.*?)\};' % stem,
                     data_cc, re.S).group(1)
    values = [int(v, 16) for v in re.findall(r'0x([0-9a-fA-F]+)', body)]
    self.assertEqual(len(values), len(raw))
    self.assertEqual(bytes(values), raw)

  def test_model_contains_quantized_weight_buffers(self):
    weights = _weight_arrays(_MNIST.read_bytes())
    self.assertTrue(weights)
    for buffer_index, arr in weights:
      self.assertGreater(buffer_index, 0)
      self.assertGreater(arr.size, 0)


if __name__ == '__main__':
  unittest.main()
