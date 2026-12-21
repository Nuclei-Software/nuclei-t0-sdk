"""Regression tests for the layer-by-layer debugger and .bin -> header output."""

import contextlib
import io
import os
import tempfile
import unittest

import numpy as np

from tflite_function.dump_layer_by_layer_data import serialize_to_flatbuffer
from tflite_function.layer_by_layer_debugger import (
    TENSOR_TYPE_TO_NUMPY,
    compare_files,
)
from tflite_function.parse_debug_data_to_header import convert_bin_to_header


def _write_bin(path, layer_numbers):
  """Write a debug .bin containing one float32 output tensor per layer."""
  entries = []
  for layer in layer_numbers:
    entries.append({
        'tensor_index': layer,
        'input_index': 0xFFFFFFFF,
        'shape': [2],
        'dtype': TENSOR_TYPE_TO_NUMPY[0],
        'data': np.array([1.0, 2.0], dtype=np.float32).tobytes(),
        'num_bytes': 8,
        'layer_number': layer,
    })
  serialize_to_flatbuffer([{'subgraph_index': 0, 'outputs': entries}], path)


class CompareFilesTest(unittest.TestCase):

  def _compare(self, test_layers, ref_layers):
    with tempfile.TemporaryDirectory() as tmp_dir:
      ref_path = os.path.join(tmp_dir, 'ref.bin')
      test_path = os.path.join(tmp_dir, 'test.bin')
      _write_bin(ref_path, ref_layers)
      _write_bin(test_path, test_layers)

      stdout = io.StringIO()
      with contextlib.redirect_stdout(stdout):
        return compare_files(test_path, ref_path), stdout.getvalue()

  def test_identical_layers_match(self):
    rc, output = self._compare([0, 1, 2], [0, 1, 2])
    self.assertEqual(rc, 0)
    self.assertIn('All layers match!', output)

  def test_missing_layers_are_not_reported_as_match(self):
    rc, output = self._compare([0, 1], [0, 1, 2, 3])
    self.assertEqual(rc, 1)
    self.assertNotIn('All layers match!', output)
    self.assertIn('ONLY IN REF', output)
    self.assertIn('only in ref', output)

  def test_extra_layers_in_test_are_not_reported_as_match(self):
    rc, output = self._compare([0, 1, 2, 3], [0, 1])
    self.assertEqual(rc, 1)
    self.assertNotIn('All layers match!', output)
    self.assertIn('ONLY IN TEST', output)


class DebugHeaderLayerFilterTest(unittest.TestCase):

  def test_unknown_layer_raises(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      ref_path = os.path.join(tmp_dir, 'ref.bin')
      _write_bin(ref_path, [0, 1, 2])

      with self.assertRaises(ValueError) as context:
        convert_bin_to_header(ref_path, os.path.join(tmp_dir, 'out.h'),
                              layer=9)
      self.assertIn('available layers: 0-2', str(context.exception))

  def test_layer_filter_writes_only_that_layer(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      ref_path = os.path.join(tmp_dir, 'ref.bin')
      out_path = os.path.join(tmp_dir, 'out.h')
      _write_bin(ref_path, [0, 1, 2])

      with contextlib.redirect_stdout(io.StringIO()):
        convert_bin_to_header(ref_path, out_path, layer=1)

      with open(out_path) as file:
        header = file.read()
      self.assertIn('tensor_index=1', header)
      self.assertIn('tensor_refs_count = 1;', header)


if __name__ == '__main__':
  unittest.main()
