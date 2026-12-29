import json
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



class StressRetestTest(unittest.TestCase):

    def test_needs_retest_statuses(self):
        self.assertTrue(stress.needs_retest({'status': 'FAIL'}))
        self.assertTrue(stress.needs_retest({'status': 'ERROR'}))
        self.assertFalse(stress.needs_retest({'status': 'PASS'}))
        self.assertFalse(stress.needs_retest({'status': 'DRY-RUN'}))

    def test_report_subdir_name_retry_suffix(self):
        root = Path('/tmp/models')
        model = root / 'a.tflite'
        self.assertEqual(stress.report_subdir_name(model, root, 3), '003_a')
        self.assertEqual(stress.report_subdir_name(model, root, 3, attempt=2),
                         '003_a_retry1')
        self.assertEqual(stress.report_subdir_name(model, root, 3, attempt=3),
                         '003_a_retry2')

    def test_run_models_retries_until_pass(self):
        calls = []

        def fake_process_model(cfg, model, index, total, attempt=1):
            calls.append((model.name, attempt))
            if model.name == 'a.tflite':
                status = 'PASS' if attempt >= 2 else 'FAIL'
            else:
                status = 'ERROR' if attempt < 3 else 'PASS'
            return {
                'index': index, 'model': str(model), 'status': status,
                'stage': 'compare', 'attempt': attempt,
                'attempts': attempt, 'report_dir': str(cfg.report_dir),
            }

        original = stress.process_model
        stress.process_model = fake_process_model
        try:
            with tempfile.TemporaryDirectory() as tmp:
                cfg = SimpleNamespace(report_dir=Path(tmp),
                                      input_root=Path('/tmp/models'))
                results = stress.run_models(
                    cfg, [Path('/tmp/models/a.tflite'),
                          Path('/tmp/models/b.tflite')], retry=3)
                self.assertTrue((Path(tmp) / 'summary.json').is_file())
        finally:
            stress.process_model = original

        self.assertEqual(calls, [('a.tflite', 1), ('b.tflite', 1),
                                 ('a.tflite', 2), ('b.tflite', 2),
                                 ('b.tflite', 3)])
        self.assertEqual([item['status'] for item in results],
                         ['PASS', 'PASS'])

    def test_load_summary_requires_summary_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(ValueError):
                stress.load_summary(Path(tmp))

    def test_retest_runs_only_failed_entries(self):
        example = (Path(__file__).resolve().parents[2] / 'examples' / 'mnist' /
                   'pretrained_models' / 'st_mnist_v1_28_tfs_int8.tflite')
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            models = root / 'models'
            models.mkdir()
            for name in ('a', 'b', 'c'):
                (models / (name + '.tflite')).write_bytes(example.read_bytes())

            report = root / 'auto_test_reports' / '20260101_000000'
            report.mkdir(parents=True)
            items = [
                {'index': 1, 'model': str(models / 'a.tflite'),
                 'project': str(models / 'a'), 'status': 'PASS'},
                {'index': 2, 'model': str(models / 'b.tflite'),
                 'project': str(models / 'b'), 'status': 'FAIL'},
                {'index': 3, 'model': str(models / 'c.tflite'),
                 'project': str(models / 'c'), 'status': 'ERROR'},
            ]
            (report / 'summary.json').write_text(json.dumps(items),
                                                 encoding='utf-8')

            args = SimpleNamespace(report=str(report), retry=0,
                                   skip_codegen=False, dry_run=True,
                                   fpga_log='/tmp/uart.log', report_dir=None,
                                   atol=0.0)
            rc = stress.command_retest(args)
            self.assertEqual(rc, 0)

            retests = [path for path in report.parent.iterdir()
                       if path.name.endswith('_retest')]
            self.assertEqual(len(retests), 1)
            summary = json.loads((retests[0] / 'summary.json').read_text())
            self.assertEqual([item['model'] for item in summary],
                             [str(models / 'b.tflite'),
                              str(models / 'c.tflite')])
            self.assertTrue(all(item['status'] == 'DRY-RUN'
                                for item in summary))

    def test_resolve_report_dir_variants(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / 'auto_test_reports'
            old_report = root / '20260101_000000'
            new_report = root / '20260102_000000'
            old_report.mkdir(parents=True)
            new_report.mkdir(parents=True)
            (old_report / 'summary.json').write_text('[]', encoding='utf-8')
            (new_report / 'summary.json').write_text('[]', encoding='utf-8')

            # a report directory resolves to itself
            self.assertEqual(stress.resolve_report_dir(new_report),
                             new_report.resolve())
            # ... and so does its summary.json file
            self.assertEqual(stress.resolve_report_dir(new_report / 'summary.json'),
                             new_report.resolve())
            # the report root picks the newest subdirectory
            self.assertEqual(stress.resolve_report_dir(root),
                             new_report.resolve())

            # a 'latest' link wins over the timestamps
            latest = root / 'latest'
            latest.symlink_to(old_report.name)
            self.assertEqual(stress.resolve_report_dir(root),
                             old_report.resolve())

            # nothing to resolve -> clear error
            empty = Path(tmp) / 'empty'
            empty.mkdir()
            with self.assertRaises(ValueError):
                stress.resolve_report_dir(empty)

    def test_retest_accepts_report_root(self):
        example = (Path(__file__).resolve().parents[2] / 'examples' / 'mnist' /
                   'pretrained_models' / 'st_mnist_v1_28_tfs_int8.tflite')
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            models = root / 'models'
            models.mkdir()
            model = models / 'b.tflite'
            model.write_bytes(example.read_bytes())
            report = root / 'auto_test_reports' / '20260101_000000'
            report.mkdir(parents=True)
            items = [{'index': 1, 'model': str(model),
                      'project': str(models / 'b'), 'status': 'FAIL'}]
            (report / 'summary.json').write_text(json.dumps(items),
                                                 encoding='utf-8')

            args = SimpleNamespace(report=str(report.parent), retry=0,
                                   skip_codegen=False, dry_run=True,
                                   fpga_log='/tmp/uart.log', report_dir=None,
                                   atol=0.0)
            self.assertEqual(stress.command_retest(args), 0)

            retests = [p for p in report.parent.iterdir()
                       if p.name.endswith('_retest')]
            self.assertEqual(len(retests), 1)

    def test_resolve_report_dir_finds_reports_in_workdir(self):
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp) / 'stress'
            report = work / 'auto_test_reports' / '20260101_000000'
            report.mkdir(parents=True)
            (report / 'summary.json').write_text('[]', encoding='utf-8')
            (work / 'round001').mkdir()

            self.assertEqual(stress.resolve_report_dir(work), report.resolve())

    def test_resolve_prefers_report_with_failures(self):
        import os
        import time
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / 'auto_test_reports'
            failing = root / '20260101_000000'
            passing = root / '20260102_000000_retest'
            failing.mkdir(parents=True)
            passing.mkdir(parents=True)
            (failing / 'summary.json').write_text(
                json.dumps([{'status': 'FAIL'}]), encoding='utf-8')
            (passing / 'summary.json').write_text(
                json.dumps([{'status': 'DRY-RUN'}]), encoding='utf-8')

            now = time.time()
            os.utime(failing / 'summary.json', (now - 600, now - 600))
            os.utime(passing / 'summary.json', (now, now))
            (root / 'latest').symlink_to(passing.name)

            # even though `latest` points at the dry-run retest report, the
            # older report that still has FAIL/ERROR is selected
            self.assertEqual(stress.resolve_report_dir(root),
                             failing.resolve())

    def test_write_summary_dry_run_does_not_update_latest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / 'auto_test_reports'
            dry = root / '20260101_000000'
            dry.mkdir(parents=True)
            stress.write_summary([{'status': 'DRY-RUN'}], dry)
            self.assertFalse((root / 'latest').exists())

            real = root / '20260102_000000'
            real.mkdir(parents=True)
            stress.write_summary([{'status': 'PASS'}], real)
            self.assertTrue((root / 'latest').is_symlink())
            self.assertEqual((root / 'latest').resolve(), real.resolve())


if __name__ == '__main__':
    unittest.main()
