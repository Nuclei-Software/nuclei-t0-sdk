import os
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from tflite_function import stress


def _log(values, run_id='run-1', declared=None):
    declared = len(values) if declared is None else declared
    lines = ['NACC_RUN_ID: %s' % run_id,
             'Output tensor has %d values:' % declared]
    for index, value in enumerate(values):
        lines.append('[%d] = %.6f' % (index, value))
    return '\n'.join(lines) + '\n'


class StressParsingTest(unittest.TestCase):

    def test_parse_output_block(self):
        block = stress.parse_output_text(_log([1.0, 2.0, -3.5, 0.0]))
        self.assertIsNotNone(block)
        self.assertEqual(block.declared_count, 4)
        self.assertTrue(block.complete)
        self.assertEqual(block.values,
                         [(0, 1.0), (1, 2.0), (2, -3.5), (3, 0.0)])

    def test_incomplete_block_detected(self):
        block = stress.parse_output_text(_log([1.0, 2.0, 3.0], declared=4))
        self.assertIsNotNone(block)
        self.assertFalse(block.complete)

    def test_compare_equal_blocks(self):
        golden = stress.parse_output_text(_log([1.0, 2.0, 3.0]))
        test = stress.parse_output_text(_log([1.0, 2.0, 3.0]))
        result = stress.compare_blocks(golden, test, atol=0.0, rtol=0.0,
                                       max_mismatches=10)
        self.assertTrue(result.ok)
        self.assertEqual(result.compared, 3)
        self.assertEqual(result.mismatch_count, 0)

    def test_compare_mismatch_detected(self):
        golden = stress.parse_output_text(_log([1.0, 2.0, 3.0]))
        test = stress.parse_output_text(_log([1.0, 2.0, 3.5]))
        result = stress.compare_blocks(golden, test, atol=1e-6, rtol=0.0,
                                       max_mismatches=10)
        self.assertFalse(result.ok)
        self.assertEqual(result.mismatch_count, 1)
        self.assertAlmostEqual(result.max_abs_diff, 0.5, places=6)

    def test_extract_run_text(self):
        text = ('old data\n'
                'NACC_RUN_ID: first\n[0] = 1.000000\n'
                'NACC_RUN_ID: second\n[0] = 2.000000\n').encode()
        extracted = stress.extract_run_text(text, 'second')
        self.assertIn('2.000000', extracted)
        self.assertNotIn('1.000000', extracted)

    def test_extract_run_text_unknown_id(self):
        text = b'NACC_RUN_ID: other\n[0] = 1.000000\n'
        self.assertEqual(stress.extract_run_text(text, 'missing'), '')


class StressCommandTest(unittest.TestCase):

    def test_scripts_are_embedded(self):
        # the board/QEMU command lines live in the module, no .sh file is
        # generated
        self.assertIn('time make', stress.FPGA_TEST_SCRIPT)
        self.assertIn('clean && time make', stress.FPGA_TEST_SCRIPT)
        self.assertIn('upload', stress.FPGA_TEST_SCRIPT)
        self.assertIn('GDBREMOTE=', stress.FPGA_TEST_SCRIPT)
        self.assertIn('run_qemu', stress.QEMU_TEST_SCRIPT)
        self.assertIn('USE_NACC_ALT=0', stress.QEMU_TEST_SCRIPT)
        self.assertEqual(stress.FPGA_GDBREMOTE, 'whss8:21400')
        self.assertFalse(hasattr(stress, 'install_helper_scripts'))


class StressConfigTest(unittest.TestCase):

    def _args(self, **overrides):
        values = dict(skip_codegen=False, atol=0.0, dry_run=True,
                      fpga_log=None, report_dir=None)
        values.update(overrides)
        return SimpleNamespace(**values)

    def test_resolve_fpga_log_priority(self):
        old = stress.FPGA_LOG
        try:
            stress.FPGA_LOG = None
            self.assertIsNone(stress.resolve_fpga_log())

            stress.FPGA_LOG = Path('/tmp/module_fpga.log')
            self.assertEqual(stress.resolve_fpga_log(),
                             Path('/tmp/module_fpga.log'))

            # --fpga-log wins over the FPGA_LOG variable
            self.assertEqual(stress.resolve_fpga_log('/tmp/cli_fpga.log'),
                             Path('/tmp/cli_fpga.log'))

            # only --fpga-log and the FPGA_LOG variable are supported: the
            # NACC_FPGA_LOG environment variable must be ignored
            os.environ['NACC_FPGA_LOG'] = '/tmp/env_fpga.log'
            try:
                self.assertEqual(stress.resolve_fpga_log(),
                                 Path('/tmp/module_fpga.log'))
            finally:
                os.environ.pop('NACC_FPGA_LOG', None)
        finally:
            stress.FPGA_LOG = old

    def test_report_dir_defaults_next_to_input(self):
        with tempfile.TemporaryDirectory() as tmp:
            input_root = Path(tmp) / 'models'
            cfg = stress.build_config(self._args(), input_root)
            self.assertEqual(cfg.report_dir.parent,
                             input_root / stress.REPORT_DIR_NAME)
            self.assertEqual(cfg.run_fpga_script, stress.FPGA_TEST_SCRIPT)
            self.assertEqual(cfg.run_qemu_script, stress.QEMU_TEST_SCRIPT)

    def test_report_dir_override(self):
        with tempfile.TemporaryDirectory() as tmp:
            input_root = Path(tmp) / 'models'
            custom = Path(tmp) / 'custom_reports'
            cfg = stress.build_config(self._args(report_dir=str(custom)),
                                      input_root)
            self.assertEqual(cfg.report_dir.parent, custom)

    def test_fpga_log_comes_from_argument(self):
        with tempfile.TemporaryDirectory() as tmp:
            cfg = stress.build_config(
                self._args(fpga_log=str(Path(tmp) / 'uart.log')),
                Path(tmp) / 'models')
            self.assertEqual(cfg.fpga_log, Path(tmp) / 'uart.log')


if __name__ == '__main__':
    unittest.main()
