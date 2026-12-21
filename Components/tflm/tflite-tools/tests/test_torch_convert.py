"""Tests for the PyTorch -> TFLite conversion (LiteRT Torch based).

litert-torch / ai-edge-torch needs torch >= 2.1, which is newer than the
torch used by the analysis tools, so the conversion flow is exercised with
fake torch / litert-torch modules injected into sys.modules.
"""

import contextlib
import os
import sys
import tempfile
import types
import unittest
from unittest import mock

import numpy as np

from tflite_function import torch_convert


class _FakeTensor:

  def __init__(self, array):
    self._array = np.asarray(array, dtype=np.float32)

  def detach(self):
    return self

  def cpu(self):
    return self

  def numpy(self):
    return self._array


class _FakeModel:

  def __init__(self):
    self.eval_called = False

  def eval(self):
    self.eval_called = True
    return self

  def forward(self, x):
    return x


class _FakePrepared:

  def __init__(self, graph, quantizer):
    self.graph = graph
    self.quantizer = quantizer
    self.calls = 0

  def __call__(self, *args, **kwargs):
    self.calls += 1
    return args[0]


class _FakeEdgeModel:

  def __init__(self, model, sample_inputs, quant_config):
    self.model = model
    self.sample_inputs = sample_inputs
    self.quant_config = quant_config

  def export(self, path):
    with open(path, 'wb') as f:
      f.write(b'TFL3')


def _build_fake_modules(torch_version='2.3.0', payload=None, edge='ai_edge_torch'):
  """Create a fake torch + litert_torch module tree for sys.modules."""
  state = {'prepared': None, 'quant_configs': []}

  class _Generator:

    def manual_seed(self, seed):
      return self

  def _randn(*shape, **kwargs):
    return _FakeTensor(np.zeros(shape, dtype=np.float32))

  def _zeros(*shape, **kwargs):
    return _FakeTensor(np.zeros(shape, dtype=np.float32))

  def _from_numpy(array):
    return _FakeTensor(array)

  def _load(path, map_location=None, weights_only=None):
    return payload if payload is not None else _FakeModel()

  def _jit_load(path, map_location=None):
    raise RuntimeError('not a TorchScript file')

  class _Exported:

    def __init__(self, model):
      self._model = model

    def module(self):
      return self._model

  class _ScriptModule(_FakeModel):
    pass

  def _export_load(path):
    raise RuntimeError('not a torch.export archive')

  export_mod = types.ModuleType('torch.export')
  export_mod.export = lambda model, inputs: _Exported(model)
  export_mod.load = _export_load

  torch = types.ModuleType('torch')
  torch.__version__ = torch_version
  torch.jit = types.SimpleNamespace(load=_jit_load,
                                    ScriptModule=_ScriptModule)
  torch.load = _load
  torch.randn = _randn
  torch.zeros = _zeros
  torch.from_numpy = _from_numpy
  torch.Generator = _Generator
  torch.float32 = 'float32'
  torch.float16 = 'float16'
  torch.int32 = 'int32'
  torch.int64 = 'int64'
  torch.no_grad = contextlib.nullcontext
  torch.export = export_mod

  quantize_mod = types.ModuleType('torch.ao.quantization.quantize_pt2e')

  def _prepare(graph, quantizer):
    state['prepared'] = _FakePrepared(graph, quantizer)
    return state['prepared']

  def _convert(prepared, fold_quantize=False):
    return prepared.graph

  quantize_mod.prepare_pt2e = _prepare
  quantize_mod.convert_pt2e = _convert

  class _PT2EQuantizer:

    def __init__(self):
      self.config = None

    def set_global(self, config):
      self.config = config
      return self

  def _get_config(is_per_channel=False, is_dynamic=False):
    return {'is_per_channel': is_per_channel, 'is_dynamic': is_dynamic}

  class _QuantConfig:

    def __init__(self, pt2e_quantizer):
      self.pt2e_quantizer = pt2e_quantizer

  pt2e_quantizer = types.ModuleType(edge + '.quantize.pt2e_quantizer')
  pt2e_quantizer.PT2EQuantizer = _PT2EQuantizer
  pt2e_quantizer.get_symmetric_quantization_config = _get_config

  quant_config = types.ModuleType(edge + '.quantize.quant_config')
  quant_config.QuantConfig = _QuantConfig

  edge_mod = types.ModuleType(edge)
  edge_mod.__version__ = '0.3.0'
  edge_mod.quantize = types.ModuleType(edge + '.quantize')

  def _edge_convert(model, sample_inputs, quant_config=None):
    state['quant_configs'].append(quant_config)
    return _FakeEdgeModel(model, sample_inputs, quant_config)

  edge_mod.convert = _edge_convert

  modules = {
      'torch': torch,
      'torch.export': export_mod,
      'torch.ao': types.ModuleType('torch.ao'),
      'torch.ao.quantization': types.ModuleType('torch.ao.quantization'),
      'torch.ao.quantization.quantize_pt2e': quantize_mod,
      edge: edge_mod,
      edge + '.quantize': edge_mod.quantize,
      edge + '.quantize.pt2e_quantizer': pt2e_quantizer,
      edge + '.quantize.quant_config': quant_config,
  }
  return modules, state


class InputShapeTest(unittest.TestCase):

  def test_parses_list_of_ints(self):
    self.assertEqual(torch_convert.parse_input_shape(['1', '3', 224, 224]),
                     (1, 3, 224, 224))

  def test_rejects_missing_shape(self):
    with self.assertRaises(ValueError):
      torch_convert.parse_input_shape(None)

  def test_rejects_non_positive_dim(self):
    with self.assertRaises(ValueError):
      torch_convert.parse_input_shape([1, 0, 4])


class OutputPathTest(unittest.TestCase):

  def test_default_name_depends_on_quantize(self):
    self.assertTrue(torch_convert.default_output_name('/a/m.pt', 'int8')
                    .endswith('m_int8.tflite'))
    self.assertTrue(torch_convert.default_output_name('/a/m.pt', 'none')
                    .endswith('m.tflite'))

  def test_file_and_directory_outputs(self):
    self.assertEqual(torch_convert.resolve_output_path('/a/m.pt', '/tmp/x.tflite',
                                                       'int8'), '/tmp/x.tflite')
    self.assertEqual(torch_convert.resolve_output_path('/a/m.pt', '/tmp/out',
                                                       'dynamic'),
                     os.path.join('/tmp/out', 'm_dynamic.tflite'))


class ConvertValidationTest(unittest.TestCase):

  def test_missing_model_file(self):
    with self.assertRaises(FileNotFoundError):
      torch_convert.convert_pytorch_to_tflite('/tmp/does_not_exist.pt',
                                              check=False)

  def test_unknown_quantize_mode(self):
    with tempfile.NamedTemporaryFile(suffix='.pt') as handle:
      with self.assertRaises(ValueError):
        torch_convert.convert_pytorch_to_tflite(handle.name, quantize='int4',
                                                check=False)

  def test_int8_needs_calibration(self):
    with tempfile.NamedTemporaryFile(suffix='.pt') as handle:
      with self.assertRaises(ValueError):
        torch_convert.convert_pytorch_to_tflite(handle.name, quantize='int8',
                                                check=False)


class ConvertFlowTest(unittest.TestCase):

  def _run(self, quantize, **kwargs):
    modules, state = _build_fake_modules()
    with tempfile.TemporaryDirectory() as tmp:
      model_path = os.path.join(tmp, 'model.pt')
      with open(model_path, 'wb') as f:
        f.write(b'not a real checkpoint')
      out = os.path.join(tmp, 'out.tflite')
      with mock.patch.dict(sys.modules, modules):
        result = torch_convert.convert_pytorch_to_tflite(
            model_path, tflite_out=out, input_shape=(1, 3, 8, 8),
            quantize=quantize, check=False, **kwargs)
      self.assertEqual(result, out)
      self.assertTrue(os.path.isfile(out))
    return state

  def test_float_conversion_skips_quantization(self):
    state = self._run('none')
    self.assertEqual(state['quant_configs'], [None])

  def test_dynamic_conversion_passes_quant_config(self):
    state = self._run('dynamic', per_channel=True)
    self.assertEqual(len(state['quant_configs']), 1)
    config = state['quant_configs'][0]
    self.assertIsNotNone(config)
    self.assertEqual(config.pt2e_quantizer.config,
                     {'is_per_channel': True, 'is_dynamic': True})
    self.assertEqual(state['prepared'].calls, 0)

  def test_int8_conversion_calibrates(self):
    with tempfile.TemporaryDirectory() as tmp:
      calib = os.path.join(tmp, 'calib.npy')
      np.save(calib, np.zeros((4, 3, 8, 8), dtype=np.float32))
      state = self._run('int8', calib_file=calib)
    self.assertEqual(state['prepared'].calls, 4)
    self.assertEqual(state['quant_configs'][0].pt2e_quantizer.config,
                     {'is_per_channel': True, 'is_dynamic': False})

  def test_export_archive_is_loaded(self):
    modules, _ = _build_fake_modules()
    graph = _FakeModel()

    def _no_pickle(path, map_location=None, weights_only=None):
      raise RuntimeError('not a pickled module')

    modules['torch'].load = _no_pickle
    modules['torch'].export.load = lambda path: types.SimpleNamespace(
        module=lambda: graph)
    with tempfile.NamedTemporaryFile(suffix='.pt2') as handle:
      with mock.patch.dict(sys.modules, modules):
        model = torch_convert.load_pytorch_model(handle.name, modules['torch'])
    self.assertIs(model, graph)

  def test_torchscript_is_rejected(self):
    modules, _ = _build_fake_modules()
    script = modules['torch'].jit.ScriptModule()
    modules['torch'].load = lambda *args, **kwargs: script
    with tempfile.NamedTemporaryFile(suffix='.pt') as handle:
      with mock.patch.dict(sys.modules, modules):
        with self.assertRaises(ValueError) as context:
          torch_convert.load_pytorch_model(handle.name, modules['torch'])
    self.assertIn('TorchScript is not supported', str(context.exception))

  def test_state_dict_is_rejected(self):
    modules, _ = _build_fake_modules(payload={'weight': _FakeTensor([1.0])})
    with tempfile.NamedTemporaryFile(suffix='.pt') as handle:
      with mock.patch.dict(sys.modules, modules):
        with self.assertRaises(ValueError):
          torch_convert.load_pytorch_model(handle.name, modules['torch'])

  def test_old_torch_is_rejected(self):
    modules, _ = _build_fake_modules(torch_version='1.8.1')
    with mock.patch.dict(sys.modules, modules):
      with self.assertRaises(RuntimeError):
        torch_convert.convert_pytorch_to_tflite(
            __file__, input_shape=(1, 3, 8, 8), quantize='none', check=False)

  def test_litert_torch_package_is_used(self):
    modules, state = _build_fake_modules(edge='litert_torch')
    with tempfile.NamedTemporaryFile(suffix='.pt') as handle:
      with mock.patch.dict(sys.modules, modules):
        out = torch_convert.convert_pytorch_to_tflite(
            handle.name, tflite_out=os.path.join(tempfile.gettempdir(),
                                                 'lt_out.tflite'),
            input_shape=(1, 3, 8, 8), quantize='none', check=False)
    self.assertTrue(out.endswith('lt_out.tflite'))


if __name__ == '__main__':
  unittest.main()
