"""Tests for the codegen arrays and debug-data helpers."""

import os
import struct
import tempfile
import unittest
import wave

import numpy as np
from PIL import Image

from tflite_function.dump_layer_by_layer_data import (
    DEFAULT_IMAGE_PATH,
    DEFAULT_MODEL_PATH,
    load_image,
)
from tflite_function.generator_code.generate_cc_arrays import (
    generate_array,
    generate_file,
    get_array_name,
)
from tflite_function.parse_debug_data_to_header import generate_header


class GetArrayNameTest(unittest.TestCase):

  def test_ignores_directory_part(self):
    for path in ('model.tflite', 'a/b/model.tflite',
                 '/abs/path/model.tflite',
                 r'C:\Users\me\models\model.tflite'):
      self.assertEqual(get_array_name(path)[0], 'g_model_model_data', path)

  def test_sanitises_non_identifier_characters(self):
    cases = {
        'mobilenet_v1_0.5_224_int8.tflite':
            'g_mobilenet_v1_0_5_224_int8_model_data',
        r'C:\models\best-int8.tflite': 'g_best_int8_model_data',
        'st_yolo_x_nano_416_0.33_0.25_int8.tflite':
            'g_st_yolo_x_nano_416_0_33_0_25_int8_model_data',
    }
    for path, expected in cases.items():
      self.assertEqual(get_array_name(path)[0], expected, path)

  def test_keeps_type_suffixes(self):
    self.assertEqual(get_array_name('test_int8.csv'),
                     ['g_test_int8_test_data', 'int8_t'])
    self.assertEqual(get_array_name('test_float.csv'),
                     ['g_test_float_test_data', 'float'])
    self.assertEqual(get_array_name('test.npy'),
                     ['g_test_test_data', 'float'])


class GenerateFileTest(unittest.TestCase):

  def test_generate_file_uses_valid_identifier(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      model = os.path.join(tmp_dir, 'mobilenet_v1_0.5_224_int8.tflite')
      with open(model, 'wb') as file:
        file.write(b'\x00\x01\x02\x03')

      name, array_type = get_array_name(model)
      out_cc = os.path.join(tmp_dir, 'model_data.cc')
      generate_file(out_cc, name, array_type, '0x0,0x1,0x2,0x3', 4)

      with open(out_cc) as file:
        content = file.read()
      self.assertIn('const unsigned int {}_size = 4;'.format(name), content)
      self.assertIn('alignas(16) const {} {}[] = {{'.format(
          array_type, name), content)

  def test_generate_file_accepts_bare_filename(self):
    cwd = os.getcwd()
    with tempfile.TemporaryDirectory() as tmp_dir:
      os.chdir(tmp_dir)
      try:
        generate_file('model_data.cc', 'g_model_model_data',
                      'unsigned char', '0x0', 1)
      finally:
        os.chdir(cwd)

      with open(os.path.join(tmp_dir, 'model_data.cc')) as file:
        self.assertIn('g_model_model_data', file.read())


class GenerateArrayTest(unittest.TestCase):

  def test_wav_size_counts_samples_not_frames(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      path = os.path.join(tmp_dir, 'stereo.wav')
      wav_file = wave.open(path, 'wb')
      wav_file.setnchannels(2)
      wav_file.setsampwidth(2)
      wav_file.setframerate(16000)
      wav_file.writeframes(struct.pack('<8h', *range(8)))
      wav_file.close()

      size, contents = generate_array(path)
      self.assertEqual(size, 8)
      self.assertEqual(len(contents.split(',')), 8)


class DebugHeaderTest(unittest.TestCase):

  def test_generated_header_is_ascii(self):
    info = {
        'tensor_index': 0,
        'layer_number': 1,
        'input_index': 0xFFFFFFFF,
        'shape': [2],
        'dtype': 0,
        'data': np.array([1.5, -0.5], dtype=np.float32).tobytes(),
        'num_bytes': 8,
    }
    with tempfile.TemporaryDirectory() as tmp_dir:
      out = os.path.join(tmp_dir, 'ref_data.h')
      generate_header([info], out)
      with open(out, 'rb') as file:
        file.read().decode('ascii')


class LoadImageTest(unittest.TestCase):

  def test_accepts_non_ascii_path(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      path = os.path.join(tmp_dir, '测试图片.bmp')
      Image.new('RGB', (28, 28), (10, 20, 30)).save(path)

      image = load_image(path)
      self.assertEqual(image.shape, (1, 28, 28, 1))

  def test_resizes_to_model_input_shape(self):
    with tempfile.TemporaryDirectory() as tmp_dir:
      path = os.path.join(tmp_dir, 'rgb.png')
      Image.new('RGB', (64, 48), (10, 20, 30)).save(path)

      image = load_image(path, [1, 32, 16, 3])
      self.assertEqual(image.shape, (1, 32, 16, 3))
      self.assertEqual(image.dtype, np.uint8)


class DumpDefaultsTest(unittest.TestCase):

  def test_standalone_defaults_exist(self):
    self.assertTrue(os.path.isfile(DEFAULT_MODEL_PATH), DEFAULT_MODEL_PATH)
    self.assertTrue(os.path.isfile(DEFAULT_IMAGE_PATH), DEFAULT_IMAGE_PATH)


if __name__ == '__main__':
  unittest.main()
