"""Tests for the ONNX -> TFLite conversion helper and the convert subcommand."""

import contextlib
import importlib.util
import io
import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

import numpy as np
from PIL import Image

import tflite_cli
from tflite_function import onnx_convert


def _onnx2tf_supported():
  """True when the installed onnx2tf provides the API the converter uses."""
  if importlib.util.find_spec('onnx2tf') is None:
    return False
  try:
    import onnx2tf
  except Exception:  # noqa: BLE001 - a broken install counts as unsupported
    return False
  return (onnx_convert.onnx2tf_version_tuple(
      getattr(onnx2tf, '__version__', '0')) >=
          onnx_convert.MIN_ONNX2TF_VERSION)


_ONNX2TF_SUPPORTED = _onnx2tf_supported()


class FindConvertedModelTest(unittest.TestCase):

  def test_prefers_full_integer_quant_for_int8(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      for name in ('m_float32.tflite', 'm_float16.tflite',
                   'm_dynamic_range_quant.tflite',
                   'm_integer_quant.tflite', 'm_full_integer_quant.tflite'):
        (Path(tmp_dir) / name).write_bytes(b'')

      int8 = onnx_convert.find_converted_model(tmp_dir, quantized=True)
      floating = onnx_convert.find_converted_model(tmp_dir, quantized=False)

    self.assertEqual(Path(int8).name, 'm_full_integer_quant.tflite')
    self.assertEqual(Path(floating).name, 'm_float32.tflite')

  def test_stem_wins_over_other_models_in_the_same_folder(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      (Path(tmp_dir) / 'other_float32.tflite').write_bytes(b'')
      (Path(tmp_dir) / 'm_float16.tflite').write_bytes(b'')

      found = onnx_convert.find_converted_model(
          tmp_dir, quantized=False, stem='m')

    self.assertEqual(Path(found).name, 'm_float16.tflite')

  def test_returns_none_without_matching_model(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      (Path(tmp_dir) / 'model.tflite').write_bytes(b'')
      self.assertIsNone(
          onnx_convert.find_converted_model(tmp_dir, quantized=True))


class CalibrationDataTest(unittest.TestCase):

  def _write_images(self, image_dir, count=3):
    Path(image_dir).mkdir(parents=True, exist_ok=True)
    extensions = ('jpg', 'png', 'bmp')
    for i in range(count):
      image = Image.new('RGB', (64, 48), (i * 20, 30, 40))
      image.save(str(Path(image_dir) / 'img{}.{}'.format(
          i, extensions[i % len(extensions)])))

  def test_builds_nhwc_batch_resized_to_model_input(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      image_dir = Path(tmp_dir) / 'images'
      self._write_images(image_dir)
      output = Path(tmp_dir) / 'calib.npy'

      data = onnx_convert.make_calibration_data(
          str(image_dir), [1, 3, 8, 6], 2, str(output), log=lambda _: None)

      self.assertEqual(data.shape, (2, 8, 6, 3))
      self.assertEqual(data.dtype, np.float32)
      self.assertGreaterEqual(data.min(), 0.0)
      self.assertLessEqual(data.max(), 1.0)
      np.testing.assert_array_equal(np.load(str(output)), data)

  def test_single_channel_model_gets_a_trailing_channel_axis(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      image_dir = Path(tmp_dir) / 'images'
      self._write_images(image_dir)
      output = Path(tmp_dir) / 'calib.npy'

      data = onnx_convert.make_calibration_data(
          str(image_dir), [1, 1, 8, 6], 1, str(output), log=lambda _: None)

    self.assertEqual(data.shape, (1, 8, 6, 1))

  def test_scale_one_keeps_0_255_range(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      image_dir = Path(tmp_dir) / 'images'
      self._write_images(image_dir, count=1)
      output = Path(tmp_dir) / 'calib.npy'

      data = onnx_convert.make_calibration_data(
          str(image_dir), [1, 3, 8, 6], 1, str(output), scale=1.0,
          log=lambda _: None)

    self.assertGreater(data.max(), 1.0)

  def test_rejects_non_image_input_shape(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      with self.assertRaises(ValueError):
        onnx_convert.make_calibration_data(
            tmp_dir, [1, 128], 1, os.path.join(tmp_dir, 'c.npy'),
            log=lambda _: None)

  def test_reports_missing_images(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      image_dir = Path(tmp_dir) / 'empty'
      image_dir.mkdir()
      with self.assertRaises(FileNotFoundError) as context:
        onnx_convert.make_calibration_data(
            str(image_dir), [1, 3, 8, 6], 1,
            os.path.join(tmp_dir, 'c.npy'), log=lambda _: None)

    self.assertIn('no calibration images', str(context.exception))


class DummyInputTest(unittest.TestCase):

  def test_four_dimensional_input_is_transposed_to_nhwc(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      output = os.path.join(tmp_dir, 'dummy.npy')
      data = onnx_convert.make_dummy_input([2, 3, 4, 5], output, seed=0)
      saved = np.load(output)

    self.assertEqual(saved.shape, (2, 4, 5, 3))
    np.testing.assert_array_equal(saved, data)

  def test_other_shapes_are_kept_as_is(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      output = os.path.join(tmp_dir, 'dummy.npy')
      data = onnx_convert.make_dummy_input([1, 16], output, seed=0)
    self.assertEqual(data.shape, (1, 16))


class ConvertOnnxToTfliteTest(unittest.TestCase):

  def _fake_onnx2tf(self, output_names, seen=None):
    """Return an onnx2tf stand-in that writes `output_names` into the folder."""
    fake = mock.Mock()

    def fake_convert(**kwargs):
      if seen is not None:
        seen['kwargs'] = kwargs
        test_data = kwargs.get('test_data_nhwc_path')
        seen['test_data_shape'] = (
            np.load(test_data).shape if test_data else None)
      output_dir = kwargs['output_folder_path']
      for name in output_names:
        Path(output_dir, name).write_bytes(b'')

    fake.convert.side_effect = fake_convert
    return fake

  def test_int8_uses_calibration_data_and_picks_full_integer_model(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      calib_path = Path(tmp_dir) / 'calib.npy'
      np.save(str(calib_path), np.zeros((4, 8, 6, 3), dtype=np.float32))
      output_dir = Path(tmp_dir) / 'out'
      fake = self._fake_onnx2tf(
          ('model_float32.tflite', 'model_full_integer_quant.tflite'))

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        result = onnx_convert.convert_onnx_to_tflite(
            str(onnx_path), str(output_dir), int8=True,
            calib_file=str(calib_path), check=False, log=lambda _: None)

      kwargs = fake.convert.call_args[1]
      self.assertEqual(Path(result).name, 'model_full_integer_quant.tflite')
      self.assertTrue(kwargs['output_integer_quantized_tflite'])
      self.assertEqual(kwargs['quant_type'], 'per-tensor')
      self.assertEqual(kwargs['tflite_backend'], 'tf_converter')
      self.assertFalse(kwargs['check_onnx_tf_outputs_elementwise_close'])
      entry = kwargs['custom_input_op_name_np_data_path'][0]
      self.assertEqual(entry[0], 'input')
      self.assertEqual(entry[1], str(calib_path))
      self.assertEqual(entry[2], [0.0, 0.0, 0.0])
      self.assertEqual(entry[3], [1.0, 1.0, 1.0])

  def test_float_conversion_uses_dummy_nhwc_test_data(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      output_dir = Path(tmp_dir) / 'out'
      seen = {}
      fake = self._fake_onnx2tf(('model_float32.tflite',
                                 'model_float16.tflite'), seen=seen)

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        result = onnx_convert.convert_onnx_to_tflite(
            str(onnx_path), str(output_dir), log=lambda _: None)

      kwargs = seen['kwargs']
      self.assertEqual(seen['test_data_shape'], (1, 8, 6, 3))
      self.assertEqual(Path(result).name, 'model_float32.tflite')
      self.assertNotIn('output_integer_quantized_tflite', kwargs)
      self.assertNotIn('custom_input_op_name_np_data_path', kwargs)

  def test_tflite_out_receives_a_copy_of_the_recommended_model(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      copy_path = Path(tmp_dir) / 'final' / 'model_int8.tflite'
      fake = self._fake_onnx2tf(
          ('model_float32.tflite', 'model_full_integer_quant.tflite'))

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        result = onnx_convert.convert_onnx_to_tflite(
            str(onnx_path), str(Path(tmp_dir) / 'out'), int8=True,
            calib_file=self._write_calib(tmp_dir),
            tflite_out=str(copy_path), log=lambda _: None)

      self.assertEqual(Path(result), copy_path)
      self.assertTrue(copy_path.is_file())

  def test_int8_without_calibration_is_rejected(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      with self.assertRaises(ValueError) as context:
        onnx_convert.convert_onnx_to_tflite(
            str(onnx_path), str(Path(tmp_dir) / 'out'), int8=True,
            log=lambda _: None)

    self.assertIn('--calib-dir', str(context.exception))

  def test_wrong_calibration_shape_is_reported(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      calib_path = Path(tmp_dir) / 'calib.npy'
      # NCHW layout instead of the expected NHWC one.
      np.save(str(calib_path), np.zeros((2, 3, 8, 6), dtype=np.float32))
      fake = self._fake_onnx2tf(())

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        with self.assertRaises(ValueError) as context:
          onnx_convert.convert_onnx_to_tflite(
              str(onnx_path), str(Path(tmp_dir) / 'out'), int8=True,
              calib_file=str(calib_path), log=lambda _: None)

      self.assertIn('NHWC', str(context.exception))

  def test_missing_output_models_is_reported(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      fake = self._fake_onnx2tf(())

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        with self.assertRaises(RuntimeError) as context:
          onnx_convert.convert_onnx_to_tflite(
              str(onnx_path), str(Path(tmp_dir) / 'out'), log=lambda _: None)

      self.assertIn('no .tflite file', str(context.exception))

  def test_int8_without_quantized_output_is_reported(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      fake = self._fake_onnx2tf(('model_float32.tflite',))

      with mock.patch.object(
          onnx_convert, '_import_onnx2tf', return_value=fake), \
          mock.patch.object(
              onnx_convert, 'get_onnx_input_info',
              return_value=('input', [1, 3, 8, 6])):
        with self.assertRaises(RuntimeError) as context:
          onnx_convert.convert_onnx_to_tflite(
              str(onnx_path), str(Path(tmp_dir) / 'out'), int8=True,
              calib_file=self._write_calib(tmp_dir), log=lambda _: None)

    self.assertIn('no quantized model', str(context.exception))

  def _write_calib(self, tmp_dir):
    calib_path = Path(tmp_dir) / 'calib.npy'
    np.save(str(calib_path), np.zeros((2, 8, 6, 3), dtype=np.float32))
    return str(calib_path)

  @unittest.skipIf(_ONNX2TF_SUPPORTED,
                   'a compatible onnx2tf is installed')
  def test_unsupported_onnx2tf_points_at_requirements_onnx_txt(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      with mock.patch.object(
          onnx_convert, 'get_onnx_input_info',
          return_value=('input', [1, 3, 8, 6])):
        with self.assertRaises(RuntimeError) as context:
          onnx_convert.convert_onnx_to_tflite(
              str(onnx_path), str(Path(tmp_dir) / 'out'), log=lambda _: None)

    self.assertIn('requirements-onnx.txt', str(context.exception))


class Onnx2tfVersionTest(unittest.TestCase):

  def test_release_tuple_parsing(self):
    self.assertEqual(onnx_convert.onnx2tf_version_tuple('2.6.9'), (2, 6))
    self.assertEqual(onnx_convert.onnx2tf_version_tuple('1.20.0'), (1, 20))
    self.assertEqual(onnx_convert.onnx2tf_version_tuple('2'), (2, 0))
    self.assertEqual(onnx_convert.onnx2tf_version_tuple('unknown'), (0, 0))


class ConvertCommandTest(unittest.TestCase):

  def _run(self, argv, converter):
    stdout = io.StringIO()
    with mock.patch.object(sys, 'argv', argv), \
        mock.patch.object(tflite_cli, 'convert_onnx_to_tflite',
                          side_effect=converter), \
        contextlib.redirect_stdout(stdout):
      try:
        tflite_cli.main()
      except SystemExit as exc:
        return exc.code, stdout.getvalue()
    return None, stdout.getvalue()

  def test_cli_dispatches_convert_with_parsed_options(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')
      calls = []

      def converter(*args, **kwargs):
        calls.append((args, kwargs))
        return 'out/model_full_integer_quant.tflite'

      code, output = self._run(
          ['tflite_cli.py', 'convert', '-i', str(onnx_path),
           '--int8', '--calib-dir', tmp_dir, '--calib-count', '7',
           '--scale', '1', '--no-check', '--quant-type', 'per-channel'],
          converter)

    self.assertIsNone(code)
    self.assertIn('TFLite model ready', output)
    kwargs = calls[0][1]
    self.assertTrue(kwargs['int8'])
    self.assertEqual(kwargs['calib_dir'], tmp_dir)
    self.assertEqual(kwargs['calib_count'], 7)
    self.assertEqual(kwargs['scale'], 1.0)
    self.assertEqual(kwargs['quant_type'], 'per-channel')
    self.assertFalse(kwargs['check'])

  def test_cli_reports_conversion_errors(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      onnx_path = Path(tmp_dir) / 'model.onnx'
      onnx_path.write_bytes(b'')

      def converter(*args, **kwargs):
        raise ValueError('boom')

      code, output = self._run(
          ['tflite_cli.py', 'convert', '-i', str(onnx_path)], converter)

    self.assertEqual(code, 1)
    self.assertIn('ERROR: boom', output)


if __name__ == '__main__':
  unittest.main()
