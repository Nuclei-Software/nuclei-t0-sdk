import os
import tempfile
import unittest

from tflite_function import log_to_soc_test_cases


def _conv_log(with_bias=True):
    """Minimal convolution DEBUG log (nacc + c blocks, 4x4x2 -> 2x2x2)."""
    def block(kind, out_vals):
        lines = ['{} layer = 1'.format(kind),
                 'input_dim = 4x4x2',
                 'filter_dims = 2x2x2x2',
                 'output_dims = 2x2x2',
                 'out_activation_min = -128, out_activation_max = 127',
                 'stride_x = 2, stride_y = 2',
                 'origin pad_x = 0, pad_y = 0',
                 'pad_x = 0, pad_y = 0',
                 'input_offset = 5, out_offset = -3',
                 'dilation_x = 1, dilation_y = 1']
        lines += ['basic_input(4x4x2):'] + \
                 ['0x%x,' % (0x10 + i) for i in range(32)] + ['']
        lines += ['basic_weights(2x2x2x2):'] + \
                 ['0x%x,' % (0x80 + i) for i in range(16)] + ['']
        lines += ['basic_output_mult(2):', '0x4d6db74e,', '0xfffffff9,', '']
        lines += ['basic_output_shift(2):', '0xfffffff9,', '0xfffffff7,', '']
        if with_bias:
            lines += ['basic_bias(2):', '0x9f9,', '0xfffffe66,', '']
        lines += ['output(2x2x2):'] + \
                 ['0x%x,' % v for v in out_vals] + ['']
        lines += ['Nacc regs:', 'reg_addr = 0, reg = 0']
        return lines

    lines = block('nacc', [0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87])
    lines += block('c', [0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x88])
    return '\n'.join(lines) + '\n'


def _dwconv_log(with_bias=False):
    """Minimal depthwise conv DEBUG log (4x4x2 -> 2x2x2, kernel 2x2)."""
    lines = ['nacc dwconv layer = 1',
             'stride_x = 2, stride_y = 2',
             'dilation_x = 1, dilation_y = 1',
             'output_activation_min = -128, output_activation_max = 127',
             'pad_x = 0, pad_y = 0',
             'input_offset = 5, output_offset = -3',
             'ch_mult = 1']
    if with_bias:
        lines += ['basic_bias(2):', '0xaa,', '0xbb,', '']
    lines += ['basic_input(4x4x2):'] + \
             ['0x%x,' % (0x10 + i) for i in range(32)] + ['']
    lines += ['basic_weights(2x2x2):'] + \
             ['0x%x,' % (0x80 + i) for i in range(8)] + ['']
    lines += ['basic_output(2x2x2):'] + \
             ['0x%x,' % (0x90 + i) for i in range(8)] + ['']
    lines += ['basic_output_mult(2):', '0x4d6db74e,', '0xfffffff9,', '']
    lines += ['basic_output_shift(2):', '0xfffffff9,', '0xfffffff7,', '']
    lines += ['output(2x2x2):'] + \
             ['0x%x,' % (0x90 + i) for i in range(8)] + ['']
    lines += ['Nacc regs:', 'reg_addr = 0, reg = 0']
    return '\n'.join(lines) + '\n'


def _fc_log(with_bias=False):
    """Minimal FC DEBUG log (2 -> 3), optionally with a bias block."""
    lines = ['nacc fullyconnect layer = 1',
             'lhs_offset = -5',
             'dst_offset = 2',
             'dst_multiplier = 0x5a98bb07',
             'dst_shift = 0xfffffff8',
             'rhs_cols = 2',
             'rhs_rows = 3',
             'activation_min = -128, activation_max = 127']
    if with_bias:
        lines += ['bias(3):', '0x1,', '0x2,', '0x3,', '']
    lines += ['input(2):', '0x11,', '0x22,', '']
    lines += ['kernel(6):'] + ['0x%x,' % (0x40 + i) for i in range(6)] + ['']
    lines += ['output(3):', '0x1,', '0x2,', '0x3,', '']
    lines += ['Nacc regs:', 'reg_addr = 0, reg = 0']
    return '\n'.join(lines) + '\n'


class ToSocTestCasesTest(unittest.TestCase):

    def test_conv_log_generates_layer_headers(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'conv.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_conv_log())

            result = log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'))

            layer_dir = os.path.join(tmp, 'out', 'layer1')
            self.assertEqual(result['layer'], 1)
            self.assertEqual(result['dir'], layer_dir)
            self.assertEqual(result['mismatch'], 1)

            expected = ['config_data.h',
                        'simple_conv_input_data_store.h',
                        'simple_conv_kernel_data_store.h',
                        'simple_conv_bias_data_store.h',
                        'simple_conv_quant_mul_data_store.h',
                        'simple_conv_quant_shift_data_store.h',
                        'simple_conv_output_data_store.h']
            for name in expected:
                self.assertTrue(os.path.isfile(os.path.join(layer_dir, name)),
                                name)

            config = open(os.path.join(layer_dir, 'config_data.h'),
                          encoding='utf-8').read()
            self.assertIn('#define BASIC_INPUT_W 4', config)
            self.assertIn('#define BASIC_OUT_CH 2', config)
            self.assertIn('#define BASIC_INPUT_OFFSET 5', config)

            # basic_output_ref comes from the "c layer" block (last value 0x88)
            out_hdr = open(os.path.join(
                layer_dir, 'simple_conv_output_data_store.h'),
                encoding='utf-8').read()
            self.assertIn('0x88,', out_hdr)

    def test_conv_without_bias_generates_zero_bias(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'conv.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_conv_log(with_bias=False))

            log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'))
            bias_hdr = open(os.path.join(
                tmp, 'out', 'layer1', 'simple_conv_bias_data_store.h'),
                encoding='utf-8').read()
            body = bias_hdr.split('{', 1)[1].split('}', 1)[0]
            self.assertEqual(body.count('0x0,'), 2)
            self.assertNotIn('0x9f9,', body)

    def test_dwconv_without_bias_generates_zero_bias(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'dwconv.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_dwconv_log(with_bias=False))

            log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'))
            bias_hdr = open(os.path.join(
                tmp, 'out', 'layer1', 'simple_conv_bias_data_store.h'),
                encoding='utf-8').read()
            body = bias_hdr.split('{', 1)[1].split('}', 1)[0]
            self.assertEqual(body.count('0x0,'), 2)
            self.assertNotIn('0xaa,', body)

    def test_dwconv_with_bias_keeps_values(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'dwconv.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_dwconv_log(with_bias=True))

            log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'))
            bias_hdr = open(os.path.join(
                tmp, 'out', 'layer1', 'simple_conv_bias_data_store.h'),
                encoding='utf-8').read()
            self.assertIn('0xaa,', bias_hdr)
            self.assertIn('0xbb,', bias_hdr)

    def test_fc_without_bias_generates_zero_bias(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'fc.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_fc_log(with_bias=False))

            result = log_to_soc_test_cases(
                log_path, out=os.path.join(tmp, 'out'), op='fc')

            self.assertEqual(result['layer'], 1)
            layer_dir = os.path.join(tmp, 'out', 'layer1')
            config = open(os.path.join(layer_dir, 'config_data.h'),
                          encoding='utf-8').read()
            self.assertIn('#define BASIC_IN_CH 2', config)
            self.assertIn('#define BASIC_OUT_CH 3', config)

            bias_hdr = open(os.path.join(
                layer_dir, 'simple_conv_bias_data_store.h'),
                encoding='utf-8').read()
            # basic_bias[BASIC_OUT_CH] = {0x0, 0x0, 0x0,}
            body = bias_hdr.split('{', 1)[1].split('}', 1)[0]
            self.assertEqual(body.count('0x0,'), 3)
            self.assertNotIn('0x1,', body)

    def test_fc_with_bias_keeps_values(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'fc.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_fc_log(with_bias=True))

            log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'),
                                  op='fc')
            bias_hdr = open(os.path.join(
                tmp, 'out', 'layer1', 'simple_conv_bias_data_store.h'),
                encoding='utf-8').read()
            self.assertIn('0x1,', bias_hdr)
            self.assertIn('0x2,', bias_hdr)
            self.assertIn('0x3,', bias_hdr)

    def test_missing_log_raises(self):
        with self.assertRaises(ValueError):
            log_to_soc_test_cases('/nonexistent/run.log')

    def test_multiple_layers_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            log_path = os.path.join(tmp, 'two.log')
            with open(log_path, 'w', encoding='utf-8') as handle:
                handle.write(_conv_log() + _conv_log().replace('layer = 1',
                                                               'layer = 2'))
            with self.assertRaises(ValueError):
                log_to_soc_test_cases(log_path, out=os.path.join(tmp, 'out'))


if __name__ == '__main__':
    unittest.main()
