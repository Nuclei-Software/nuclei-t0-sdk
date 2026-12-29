#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""NACC automated stress test (``tflite_cli.py stress``).

Runs every model of a directory through:
codegen -> FPGA board run -> log capture -> QEMU golden run -> compare.


Flow:
  1. tflite -> codegen (tflite_cli.py codegen -i MODEL -o PROJECT)
  2. Run run_fpga.sh to upload and run the model on the board
  3. minicom started by the test operator writes UART output to FPGA_LOG
  4. This script extracts the Output tensor block after this run's NACC_RUN_ID
  5. Run run_qemu.sh to get the QEMU golden output and compare value by value
  6. After a successful FPGA capture, optionally clear FPGA_LOG

Decoupled from the board host:
  * No SSH, no runboard, no /dev/ttyUSBxx, no minicom process checks.
  * Only relies on the minicom log file. The board/QEMU make command lines
    are embedded as FPGA_TEST_SCRIPT / QEMU_TEST_SCRIPT, no shell script is written.
  * A unique NACC_RUN_ID is inserted into the generated test.cc before each run.
    Only output after that ID is accepted, so old data in the same log is ignored.
  * The log is kept after a successful FPGA capture by default
    (CLEAR_FPGA_LOG_AFTER_TEST = False). Set it to True to truncate the log
    after each capture; when kept, only the last LOG_TAIL_BYTES bytes
    (8 MB by default) are read.

Common commands (through the tflite-tools CLI):
  python3 tflite_cli.py stress run model.tflite
  python3 tflite_cli.py stress run ./models/
  python3 tflite_cli.py stress run ./models/ --dry-run
  python3 tflite_cli.py stress run ./generated_project --skip-codegen
  python3 tflite_cli.py stress run ./models/ --retry 2
  python3 tflite_cli.py stress retest ./models/auto_test_reports/<timestamp>
  python3 tflite_cli.py stress compare qemu.log fpga.log
  python3 tflite_cli.py stress extract qemu.log -o qemu.golden.log

  The module can also be started directly: python3 -m tflite_function.stress ...

Advanced settings (timeouts, relative tolerance, log clearing, paths, etc.)
are at the top of this script. The summary uses prettytable when available
and falls back to plain text. Install with: pip install prettytable

Exit code: 0 if all models PASS or DRY-RUN, 1 if any FAIL/ERROR.
"""

from __future__ import annotations

import argparse
import csv
import json
import math
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import threading
import time
import uuid
from dataclasses import dataclass
from datetime import datetime
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple

try:
    from prettytable import PrettyTable
    HAS_PRETTYTABLE = True
except ImportError:  # Fall back to plain-text summary without prettytable
    PrettyTable = None  # type: ignore[assignment]
    HAS_PRETTYTABLE = False

try:
    from prettytable import SINGLE_BORDER as PT_SINGLE_BORDER
except ImportError:  # Older prettytable lacks SINGLE_BORDER; use default style
    PT_SINGLE_BORDER = None


# ===========================================================================
# Modifiable configuration
# ===========================================================================

# FPGA/minicom log path. Two ways to set it:
#   1. pass --fpga-log on the command line (takes precedence), or
#   2. assign the full path to FPGA_LOG below, e.g.
#        FPGA_LOG = Path("/home/user/logs/board_uart.log")
# Leave it as None to require --fpga-log on the command line.
FPGA_LOG: Optional[Path] = None

# Whether to clear FPGA_LOG after each successful FPGA capture.
# minicom opens the capture file with O_APPEND, so writes restart at offset 0
# after truncation. Set to False to keep the log.
CLEAR_FPGA_LOG_AFTER_TEST = False

# When the log is kept, read only this many trailing bytes instead of scanning
# the whole file. One test usually produces tens of KB; 8 MB is plenty.
LOG_TAIL_BYTES = 8 * 1024 * 1024

# Comparison parameters (shared by run and compare).
DEFAULT_ATOL = 0.0
DEFAULT_RTOL = 0.0
MAX_MISMATCHES = 10

# Whether to scan .tflite files recursively for directory inputs.
RECURSIVE = True

# Per-stage timeouts in seconds.
CODEGEN_TIMEOUT = 300
UPLOAD_TIMEOUT = 1800
LOG_TIMEOUT = 600
QEMU_TIMEOUT = 1800

# ===========================================================================

SCRIPT_DIR = Path(__file__).resolve().parent
# Board / QEMU test command lines (previously run_fpga.sh / run_qemu.sh).
# Edit the make variables below directly; nothing is written to disk.
FPGA_TEST_SCRIPT = (
    'time make SOC=ns_core0 CORE=n300f ARCH_EXT= GDBREMOTE="whss8:21400" '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 clean && '
    'time make SOC=ns_core0 CORE=n300f ARCH_EXT= GDBREMOTE="whss8:21400" '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 upload'
)

QEMU_TEST_SCRIPT = (
    'time make SOC=evalsoc CORE=n300f ARCH_EXT= '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=0 clean && '
    'time make SOC=evalsoc CORE=n300f ARCH_EXT= '
    'STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=0 run_qemu'
)

# Only used for the summary line; keep in sync with FPGA_TEST_SCRIPT.
_GDBREMOTE_MATCH = re.search(r'GDBREMOTE="?([^\s"]+)', FPGA_TEST_SCRIPT)
FPGA_GDBREMOTE = _GDBREMOTE_MATCH.group(1) if _GDBREMOTE_MATCH else '?'


# Default tflite_cli.py: the one shipped with this tflite-tools package.
# Can be overridden with the NACC_TFLITE_CLI environment variable or by
# exporting TFLITE_CLI in a gen_code.sh helper script.
DEFAULT_TFLITE_CLI = Path(__file__).resolve().parents[1] / "tflite_cli.py"
_ENV_TFLITE_CLI = os.environ.get("NACC_TFLITE_CLI")
if _ENV_TFLITE_CLI:
    DEFAULT_TFLITE_CLI = Path(_ENV_TFLITE_CLI)
OUTPUT_MARKER = "Output tensor has"
RUN_ID_PREFIX = "NACC_RUN_ID: "
REPORT_DIR_NAME = "auto_test_reports"
ANSI_RE = re.compile(
    r"\x1b(?:\[[0-?]*[ -/]*[@-~]|\][^\x07]*(?:\x07|\x1b\\)|[@-_])"
)
VALUE_RE = re.compile(
    r"^[ \t]*\[(\d+)\][ \t]*=[ \t]*"
    r"([-+]?(?:(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?|"
    r"inf(?:inity)?|nan))"
    r"([^\n]*)$",
    re.MULTILINE | re.IGNORECASE,
)
# Generated test.cc uses printf("%f"), so normal values have 6 decimals.
PRECISE_VALUE_RE = re.compile(
    r"[-+]?(?:\d+\.\d{6}|inf(?:inity)?|nan)\Z",
    re.IGNORECASE,
)


# ---------------------------------------------------------------------------
# Log parsing and comparison
# ---------------------------------------------------------------------------

@dataclass
class OutputBlock:
    declared_count: int
    shown_count: int
    values: List[Tuple[int, float]]
    text: str
    complete: bool

    @property
    def target_count(self) -> int:
        if self.shown_count >= 0:
            return min(self.declared_count, self.shown_count)
        return self.declared_count


@dataclass
class CompareResult:
    ok: bool
    compared: int
    max_abs_diff: float
    mismatches: List[Dict[str, Any]]
    messages: List[str]
    mismatch_count: int = 0


def normalize_bytes(data: bytes) -> str:
    """Normalize raw UART/QEMU bytes into parseable text."""
    text = data.decode("utf-8", "replace")
    text = text.replace("\r\n", "\n").replace("\r", "\n").replace("\x00", "")
    return ANSI_RE.sub("", text)


def parse_output_text(
    text: str,
    model_name: Optional[str] = None,
    take_last: bool = False,
) -> Optional[OutputBlock]:
    """Parse an Output tensor block from normalized text.

    When model_name is set, locate the last "CSV, <model_name>," line and
    search for the Output tensor after it, so data from other models in the
    same log does not interfere. take_last=True selects the last marker
    (the most recent run).
    """
    search_start = 0
    search_end = len(text)
    matched_model = False
    if model_name:
        csv_re = re.compile(r"CSV,\s*%s\s*," % re.escape(model_name))
        matches = list(csv_re.finditer(text))
        if matches:
            matched_model = True
            search_start = matches[-1].end()
            next_csv = re.search(r"CSV,\s*", text[search_start:])
            if next_csv:
                search_end = search_start + next_csv.start()

    if matched_model:
        # If the CSV line appeared but the Output tensor has not, return None
        # and keep waiting; do not fall back to an earlier block in the log.
        marker_pos = text.find(OUTPUT_MARKER, search_start, search_end)
    elif take_last:
        marker_pos = text.rfind(OUTPUT_MARKER)
    else:
        marker_pos = text.find(OUTPUT_MARKER)
    if marker_pos < 0:
        return None
    tail = text[marker_pos:search_end]

    header = re.search(r"Output tensor has\s+(\d+)\s+values", tail)
    if not header:
        return None
    declared = int(header.group(1))

    shown_match = re.search(r"showing first\s+(\d+)\s+values", tail)
    shown = int(shown_match.group(1)) if shown_match else -1
    target = min(declared, shown) if shown >= 0 else declared

    values: List[Tuple[int, float]] = []
    last_line_end = 0
    last_token_precise = False
    for match in VALUE_RE.finditer(tail):
        token = match.group(2)
        try:
            value = float(token)
        except ValueError:
            continue
        last_token_precise = bool(PRECISE_VALUE_RE.match(token))
        values.append((int(match.group(1)), value))
        line_end = tail.find("\n", match.end())
        last_line_end = len(tail) if line_end < 0 else line_end + 1
        if target > 0 and len(values) >= target:
            break

    if last_line_end == 0:
        line_end = tail.find("\n", header.end())
        last_line_end = len(tail) if line_end < 0 else line_end + 1

    complete = len(values) >= target
    if complete and target > 0:
        by_index: Dict[int, float] = {}
        for index, value in values:
            by_index.setdefault(index, value)
        if all(index in by_index for index in range(target)):
            values = [(index, by_index[index]) for index in range(target)]
        else:
            complete = False
        # The last line must be a complete 6-decimal value; tolerate minicom
        # not flushing the final newline.
        complete = complete and last_token_precise

    trimmed = tail[:last_line_end]
    if trimmed and not trimmed.endswith("\n"):
        trimmed += "\n"
    return OutputBlock(
        declared_count=declared,
        shown_count=shown,
        values=values,
        text=trimmed,
        complete=complete,
    )


def parse_output_bytes(
    data: bytes,
    model_name: Optional[str] = None,
    take_last: bool = False,
) -> Optional[OutputBlock]:
    return parse_output_text(normalize_bytes(data), model_name, take_last)


def parse_output_file(path: Path) -> Optional[OutputBlock]:
    return parse_output_bytes(path.read_bytes())


def values_equal(golden: float, test: float, atol: float, rtol: float) -> bool:
    if math.isnan(golden) or math.isnan(test):
        return math.isnan(golden) and math.isnan(test)
    if math.isinf(golden) or math.isinf(test):
        return golden == test
    return math.isclose(test, golden, rel_tol=rtol, abs_tol=atol)


def compare_blocks(
    golden: OutputBlock,
    test: OutputBlock,
    atol: float,
    rtol: float,
    max_mismatches: int,
) -> CompareResult:
    messages: List[str] = []
    mismatches: List[Dict[str, Any]] = []
    mismatch_count = 0
    max_abs_diff = 0.0

    if golden.declared_count != test.declared_count:
        messages.append(
            "declared output count mismatch: golden=%d, test=%d"
            % (golden.declared_count, test.declared_count)
        )
    if not golden.complete:
        messages.append("golden output incomplete (%d/%d)" % (
            len(golden.values), golden.target_count))
    if not test.complete:
        messages.append("test output incomplete (%d/%d)" % (
            len(test.values), test.target_count))

    golden_count = len(golden.values)
    test_count = len(test.values)
    compared = min(golden_count, test_count)
    if golden_count != test_count:
        messages.append("value line count mismatch: golden=%d, test=%d" % (
            golden_count, test_count))

    for pos in range(compared):
        gi, gv = golden.values[pos]
        ti, tv = test.values[pos]
        diff = abs(tv - gv) if not (math.isnan(gv) or math.isnan(tv)) else float("nan")
        if not math.isnan(diff):
            max_abs_diff = max(max_abs_diff, diff)
        if gi != ti or not values_equal(gv, tv, atol, rtol):
            mismatch_count += 1
            if len(mismatches) < max_mismatches:
                mismatches.append({
                    "position": pos,
                    "golden_index": gi,
                    "test_index": ti,
                    "golden": gv,
                    "test": tv,
                    "abs_diff": None if math.isnan(diff) else diff,
                })

    ok = (
        golden_count == test_count
        and golden.declared_count == test.declared_count
        and golden.complete
        and test.complete
        and mismatch_count == 0
    )
    if mismatch_count and golden_count == test_count \
            and golden.declared_count == test.declared_count:
        messages.append("mismatched values: %d/%d" % (mismatch_count, compared))
    return CompareResult(
        ok=ok,
        compared=compared,
        max_abs_diff=max_abs_diff,
        mismatches=mismatches,
        messages=messages,
        mismatch_count=mismatch_count,
    )


# ---------------------------------------------------------------------------
# Local minicom log
# ---------------------------------------------------------------------------

def resolve_fpga_log(cli_value: Optional[str] = None) -> Optional[Path]:
    """Resolve the log path: --fpga-log wins, otherwise the FPGA_LOG variable."""
    if cli_value:
        return Path(cli_value).expanduser().resolve()
    if FPGA_LOG is None:
        return None
    return FPGA_LOG.expanduser().resolve()


def read_log_bytes(path: Path, max_bytes: int = LOG_TAIL_BYTES) -> bytes:
    """Read the tail of the log.

    Reopen the file every time so NFS attributes are refreshed. When the log
    is kept for a long time, read only the last max_bytes instead of scanning
    the whole file; the current run_id is always near the end.
    """
    try:
        with open(path, "rb") as handle:
            handle.seek(0, os.SEEK_END)
            size = handle.tell()
            start = max(0, size - max_bytes)
            handle.seek(start)
            return handle.read()
    except OSError as exc:
        raise RuntimeError("failed to read FPGA log: %s (%s)" % (path, exc))


def read_stable_log(
    path: Path,
    timeout: float = 5.0,
    stable_seconds: float = 0.6,
) -> bytes:
    """Read the pre-test baseline and wait for NFS to return stable content."""
    started = time.monotonic()
    deadline = started + timeout
    last: Optional[bytes] = None
    stable_since: Optional[float] = None
    longest = b""
    while time.monotonic() < deadline:
        data = read_log_bytes(path)
        if len(data) > len(longest):
            longest = data
        now = time.monotonic()
        if last is not None and data == last:
            if stable_since is None:
                stable_since = now
            if now - stable_since >= stable_seconds:
                return data
        else:
            last = data
            stable_since = None
        time.sleep(0.2)
    return longest


def extract_new_log_block(
    before: bytes,
    after: bytes,
    model_name: str,
    run_id: Optional[str] = None,
) -> Optional[OutputBlock]:
    """Extract this model's output for the current run from the log.

    When run_id is set, only output after that unique ID is accepted;
    otherwise fall back to CSV line-count growth detection.
    """
    before_text = normalize_bytes(before)
    after_text = normalize_bytes(after)

    if run_id:
        marker = RUN_ID_PREFIX + run_id
        pos = after_text.rfind(marker)
        if pos < 0:
            return None
        return parse_output_text(
            after_text[pos:], model_name=model_name, take_last=True
        )

    if model_name:
        csv_re = re.compile(r"CSV,\s*%s\s*," % re.escape(model_name))
        before_count = len(csv_re.findall(before_text))
        after_count = len(csv_re.findall(after_text))
        if (before_count or after_count) and after_count <= before_count:
            return None

    if before_text and after_text.startswith(before_text):
        candidate = after_text[len(before_text):]
    else:
        candidate = after_text
    block = parse_output_text(
        candidate, model_name=model_name, take_last=True
    )
    if block is None and candidate is not after_text:
        block = parse_output_text(
            after_text, model_name=model_name, take_last=True
        )
    return block


FPGA_RUNTIME_ERROR_PATTERNS = (
    "invoke failed",
    "failed to invoke",
    "allocatetensors() failed",
)


class FpgaRuntimeError(RuntimeError):
    """Raised when the current run reports a runtime failure."""

    def __init__(self, error: str, snapshot: bytes):
        super().__init__(error)
        self.error = error
        self.snapshot = snapshot


def extract_run_text(data: bytes, run_id: str) -> str:
    """Return the log slice starting at the last occurrence of run_id."""
    text = normalize_bytes(data)
    marker = RUN_ID_PREFIX + run_id
    pos = text.rfind(marker)
    return text[pos:] if pos >= 0 else ""


def detect_runtime_error(data: bytes, run_id: str) -> Optional[str]:
    """Return a matched runtime error after run_id, or None."""
    run_text = extract_run_text(data, run_id).lower()
    if not run_text:
        return None
    for pattern in FPGA_RUNTIME_ERROR_PATTERNS:
        if pattern in run_text:
            return pattern
    return None


def wait_for_log_block(
    log_path: Path,
    before: bytes,
    model_name: str,
    timeout: float,
    upload_returncode: Optional[int],
    run_id: Optional[str] = None,
) -> Tuple[Optional[OutputBlock], bytes]:
    """Poll the log until the current model's complete Output tensor appears."""
    started = time.monotonic()
    deadline = started + timeout
    last_snapshot = before
    last_block: Optional[OutputBlock] = None
    last_error: Optional[Exception] = None

    while time.monotonic() < deadline:
        try:
            after = read_log_bytes(log_path)
        except RuntimeError as exc:
            last_error = exc
            time.sleep(0.25)
            continue
        last_snapshot = after
        if run_id:
            runtime_error = detect_runtime_error(after, run_id)
            if runtime_error:
                raise FpgaRuntimeError(runtime_error, after)
        block = extract_new_log_block(
            before, after, model_name, run_id=run_id
        )
        if block is not None:
            last_block = block
            if block.complete:
                time.sleep(0.4)
                try:
                    after2 = read_log_bytes(log_path)
                except RuntimeError:
                    after2 = after
                if run_id:
                    runtime_error = detect_runtime_error(after2, run_id)
                    if runtime_error:
                        raise FpgaRuntimeError(runtime_error, after2)
                block2 = extract_new_log_block(
                    before, after2, model_name, run_id=run_id
                )
                if block2 is not None and block2.complete:
                    return block2, after2
                # A second read may be older due to NFS caching; keep the
                # first complete snapshot.
                return block, after
        if upload_returncode not in (0, None) and last_block is None \
                and time.monotonic() - started > 15:
            break
        time.sleep(0.25)

    if last_snapshot == before and last_error is not None:
        raise last_error
    return last_block, last_snapshot


def clear_fpga_log(path: Path) -> bool:
    """Truncate the minicom capture file.

    minicom opens the log with O_APPEND, so writes restart at offset 0 after
    truncation.
    """
    try:
        os.truncate(path, 0)
        return True
    except OSError as exc:
        print("  warning: failed to clear FPGA log: %s (%s)" % (path, exc),
              file=sys.stderr)
        return False


# ---------------------------------------------------------------------------
# Subprocess execution
# ---------------------------------------------------------------------------

@dataclass
class ProcessResult:
    returncode: Optional[int]
    timed_out: bool
    stopped_early: bool
    data: bytes
    duration: float
    log_path: Path


def _kill_process_group(proc: subprocess.Popen, sig: int) -> None:
    try:
        os.killpg(os.getpgid(proc.pid), sig)
    except (ProcessLookupError, PermissionError, OSError):
        try:
            proc.send_signal(sig)
        except OSError:
            pass


def run_process(
    cmd: Sequence[str],
    cwd: Path,
    env: Dict[str, str],
    log_path: Path,
    timeout: float,
    stop_check=None,
    stop_grace: float = 0.5,
    poll_interval: float = 0.2,
) -> ProcessResult:
    """Run a command, merge stdout/stderr into a log, and optionally stop early."""
    log_path.parent.mkdir(parents=True, exist_ok=True)
    started = time.monotonic()
    buffer = bytearray()
    lock = threading.Lock()
    timed_out = False
    stopped_early = False

    with open(log_path, "wb") as log_file:
        proc = subprocess.Popen(
            list(cmd),
            cwd=str(cwd),
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        )

        def reader() -> None:
            assert proc.stdout is not None
            fd = proc.stdout.fileno()
            while True:
                # os.read does not wait for n bytes, so the final QEMU output
                # becomes visible promptly.
                chunk = os.read(fd, 8192)
                if not chunk:
                    break
                with lock:
                    buffer.extend(chunk)
                log_file.write(chunk)
                log_file.flush()

        reader_thread = threading.Thread(target=reader, daemon=True)
        reader_thread.start()

        deadline = started + timeout
        while True:
            if proc.poll() is not None:
                break
            if stop_check is not None:
                with lock:
                    snapshot = bytes(buffer)
                if stop_check(snapshot):
                    stopped_early = True
                    if stop_grace > 0:
                        time.sleep(stop_grace)
                    _kill_process_group(proc, signal.SIGINT)
                    break
            if time.monotonic() >= deadline:
                timed_out = True
                _kill_process_group(proc, signal.SIGINT)
                break
            time.sleep(poll_interval)

        try:
            proc.wait(timeout=10)
        except subprocess.TimeoutExpired:
            _kill_process_group(proc, signal.SIGKILL)
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                pass
        reader_thread.join(timeout=5)
        with lock:
            data = bytes(buffer)

    return ProcessResult(
        returncode=proc.returncode,
        timed_out=timed_out,
        stopped_early=stopped_early,
        data=data,
        duration=time.monotonic() - started,
        log_path=log_path,
    )


# ---------------------------------------------------------------------------
# Project and run configuration
# ---------------------------------------------------------------------------

@dataclass
class Config:
    workspace: Path
    tflite_cli: Path
    sdk_root: Optional[Path]
    run_qemu_script: str
    run_fpga_script: str
    env: Dict[str, str]
    fpga_log: Optional[Path]
    clear_fpga_log: bool
    log_timeout: float
    upload_timeout: float
    qemu_timeout: float
    codegen_timeout: float
    skip_codegen: bool
    atol: float
    rtol: float
    max_mismatches: int
    dry_run: bool
    report_dir: Path
    input_root: Path


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def detect_tflite_cli() -> Path:
    env_gen = os.environ.get("NACC_STRESS_GEN_SCRIPT")
    gen_script = Path(env_gen) if env_gen else SCRIPT_DIR / "gen_code.sh"
    if gen_script.exists():
        match = re.search(
            r'^\s*TFLITE_CLI=["\']?([^"\'\n]+)["\']?',
            read_text(gen_script),
            re.MULTILINE,
        )
        if match:
            candidate = Path(match.group(1).strip())
            if candidate.exists():
                return candidate
    return DEFAULT_TFLITE_CLI


def detect_sdk_root(tflite_cli: Path) -> Optional[Path]:
    for parent in [tflite_cli] + list(tflite_cli.parents):
        if (parent / "Components" / "tflm" / "Makefile.common").exists():
            return parent
    return None


def natural_key(path: Path) -> List[Any]:
    return [
        int(part) if part.isdigit() else part.lower()
        for part in re.split(r"(\d+)", str(path))
    ]


def project_test_stem(project: Path) -> Optional[str]:
    """Return the model stem from src/*_test.cc of a generated project."""
    src = project / "src"
    tests = sorted(src.glob("*_test.cc"))
    if not tests:
        return None
    preferred = project.name
    for test in tests:
        stem = test.name[:-len("_test.cc")]
        if stem == preferred:
            return stem
    if len(tests) == 1:
        return tests[0].name[:-len("_test.cc")]
    raise RuntimeError(
        "multiple *_test.cc files found in %s; cannot determine model" % src
    )


def discover_project_dirs(input_path: Path, recursive: bool) -> List[Path]:
    """Find generated project directories that contain src/Makefile."""
    projects = set()
    if (input_path / "src" / "Makefile").exists():
        projects.add(input_path.resolve())
    if (input_path / "Makefile").exists():
        # The input may be the generated src directory itself.
        projects.add(input_path.resolve().parent)

    pattern = "**/src/Makefile" if recursive else "*/src/Makefile"
    for makefile in input_path.glob(pattern):
        project = makefile.parent.parent.resolve()
        try:
            rel_parts = project.relative_to(input_path.resolve()).parts
        except ValueError:
            rel_parts = ()
        if any(part == REPORT_DIR_NAME or part.startswith(".")
               for part in rel_parts):
            continue
        projects.add(project)
    return sorted(projects, key=natural_key)


def discover_models(
    input_path: Path,
    recursive: bool,
    skip_codegen: bool = False,
) -> List[Path]:
    """Discover .tflite files, or generated projects when skipping codegen."""
    if not input_path.exists():
        raise RuntimeError("input path does not exist: %s" % input_path)
    if input_path.is_file():
        if input_path.suffix.lower() != ".tflite":
            raise RuntimeError("input file is not a .tflite: %s" % input_path)
        return [input_path.resolve()]

    pattern = "**/*.tflite" if recursive else "*.tflite"
    models: List[Path] = []
    for path in input_path.glob(pattern):
        if not path.is_file():
            continue
        if any(part == REPORT_DIR_NAME or part.startswith(".")
               for part in path.relative_to(input_path).parts):
            continue
        models.append(path.resolve())
    models = sorted(set(models), key=natural_key)
    if models:
        return models

    if skip_codegen:
        generated: List[Path] = []
        for project in discover_project_dirs(input_path, recursive):
            src = project / "src"
            if not (src / "Makefile").exists():
                continue
            try:
                stem = project_test_stem(project)
            except RuntimeError as exc:
                print("warning: %s" % exc, file=sys.stderr)
                continue
            if stem is None:
                print("warning: no *_test.cc found in %s" % src,
                      file=sys.stderr)
                continue
            # Synthetic .tflite path used only as a model-name carrier.
            generated.append(project / (stem + ".tflite"))
        generated = sorted(set(generated), key=natural_key)
        if generated:
            return generated
        raise RuntimeError(
            "no .tflite files or generated projects found in %s "
            "(a generated project needs src/Makefile and src/*_test.cc)"
            % input_path
        )

    raise RuntimeError(
        "no .tflite files found in directory: %s%s"
        % (input_path,
           "" if recursive else " (set RECURSIVE=True to scan subdirectories)")
    )


def resolve_project(model: Path) -> Path:
    """Choose the generated project directory, preferring an existing src."""
    parent = model.parent
    stem = model.stem
    src = parent / "src"
    if (src / ("%s_model_data.cc" % stem)).exists():
        return parent
    if (src / ("%s_test.cc" % stem)).exists():
        return parent
    if parent.name == stem:
        return parent
    if (src / "Makefile").exists() and len(list(parent.glob("*.tflite"))) == 1:
        return parent
    return parent / stem


def safe_name(text: str, limit: int = 120) -> str:
    name = re.sub(r"[^A-Za-z0-9_.-]+", "_", text).strip("_")
    return (name or "model")[:limit]


def report_subdir_name(model: Path, input_root: Path, index: int,
                       attempt: int = 1) -> str:
    try:
        rel = model.relative_to(input_root)
    except ValueError:
        rel = Path(model.name)
    stem = safe_name(str(rel.with_suffix("")).replace(os.sep, "__"))
    name = "%03d_%s" % (index, stem)
    if attempt > 1:
        name += "_retry%d" % (attempt - 1)
    return name


# Statuses that are re-run by `--retry` / `stress retest`.
RETESTABLE_STATUSES = ("FAIL", "ERROR")


def needs_retest(item: Dict[str, Any]) -> bool:
    """True when a result entry should be re-run (FAIL or ERROR)."""
    return str(item.get("status") or "ERROR") in RETESTABLE_STATUSES


def _report_has_failures(report_dir: Path) -> bool:
    try:
        return any(needs_retest(item) for item in load_summary(report_dir))
    except ValueError:
        return False


def _newest_report_in_root(root: Path) -> Optional[Path]:
    """Return the report dir to use under `root`.

    Reports that still contain FAIL/ERROR entries win over reports with
    nothing to retest (a --dry-run plan or a fully passing retest report).
    The `latest` link wins whenever it is in the winning group.
    """
    candidates: List[Path] = []
    latest = root / "latest"
    latest_dir: Optional[Path] = None
    if (latest / "summary.json").is_file():
        latest_dir = latest.resolve()
    for sub in root.glob("*"):
        if sub.is_dir() and (sub / "summary.json").is_file():
            resolved = sub.resolve()
            if resolved not in candidates:
                candidates.append(resolved)
    if not candidates:
        return None

    failing = [c for c in candidates if _report_has_failures(c)]
    if failing:
        if latest_dir is not None and latest_dir in failing:
            return latest_dir
        failing.sort(key=lambda p: ((p / "summary.json").stat().st_mtime,
                                    p.name))
        return failing[-1]

    if latest_dir is not None:
        return latest_dir
    candidates.sort(key=lambda p: ((p / "summary.json").stat().st_mtime,
                                   p.name))
    return candidates[-1]

def resolve_report_dir(report: Path) -> Path:
    """Resolve the report directory that holds summary.json.

    Accepts:
      * a report directory (``.../auto_test_reports/<timestamp>``),
      * its ``summary.json`` file,
      * the report root (``.../auto_test_reports``) - then ``latest`` is used
        when present, otherwise the newest subdirectory with a summary.json,
      * a working directory that contains ``auto_test_reports/``
        (e.g. ``./stress`` when the reports live in ``./stress/auto_test_reports``).
    """
    path = Path(report).expanduser()
    if path.is_file() and path.name == "summary.json":
        return path.parent.resolve()
    if (path / "summary.json").is_file():
        return path.resolve()

    found = _newest_report_in_root(path)
    if found is not None:
        return found

    nested = path / REPORT_DIR_NAME
    if nested.is_dir():
        found = _newest_report_in_root(nested)
        if found is not None:
            return found

    raise ValueError(
        "summary.json not found in %s (pass a report directory such as "
        ".../auto_test_reports/<timestamp>, the auto_test_reports root, or "
        "the working directory that contains auto_test_reports/)" % path)


def load_summary(report_dir: Path) -> List[Dict[str, Any]]:
    """Load summary.json written by a previous run."""
    path = Path(report_dir) / "summary.json"
    if not path.is_file():
        raise ValueError("summary.json not found in: %s" % report_dir)
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except ValueError as exc:
        raise ValueError("invalid summary.json in %s: %s" % (report_dir, exc))
    if not isinstance(data, list):
        raise ValueError("unexpected summary.json format in: %s" % report_dir)
    return data


def block_meta(block: Optional[OutputBlock], path: Optional[Path]) -> Dict[str, Any]:
    if block is None:
        return {"complete": False, "path": str(path) if path else None}
    return {
        "complete": block.complete,
        "path": str(path) if path else None,
        "declared_count": block.declared_count,
        "shown_count": block.shown_count,
        "value_count": len(block.values),
        "target_count": block.target_count,
    }


# ---------------------------------------------------------------------------
# Main flow
# ---------------------------------------------------------------------------

def build_config(args: argparse.Namespace, input_root: Path) -> Config:
    workspace = SCRIPT_DIR
    tflite_cli = detect_tflite_cli()
    sdk_root = detect_sdk_root(tflite_cli)

    env = os.environ.copy()
    if sdk_root and not env.get("NUCLEI_SDK_ROOT"):
        env["NUCLEI_SDK_ROOT"] = str(sdk_root)

    fpga_log = resolve_fpga_log(getattr(args, "fpga_log", None))
    report_root = (Path(args.report_dir) if getattr(args, "report_dir", None)
                   else input_root / REPORT_DIR_NAME)

    return Config(
        workspace=workspace,
        tflite_cli=tflite_cli,
        sdk_root=sdk_root,
        run_qemu_script=QEMU_TEST_SCRIPT,
        run_fpga_script=FPGA_TEST_SCRIPT,
        env=env,
        fpga_log=fpga_log,
        clear_fpga_log=CLEAR_FPGA_LOG_AFTER_TEST,
        log_timeout=LOG_TIMEOUT,
        upload_timeout=UPLOAD_TIMEOUT,
        qemu_timeout=QEMU_TIMEOUT,
        codegen_timeout=CODEGEN_TIMEOUT,
        skip_codegen=args.skip_codegen,
        atol=args.atol,
        rtol=DEFAULT_RTOL,
        max_mismatches=MAX_MISMATCHES,
        dry_run=args.dry_run,
        report_dir=report_root / datetime.now().strftime("%Y%m%d_%H%M%S"),
        input_root=input_root,
    )


def preflight(cfg: Config) -> None:
    if not cfg.skip_codegen and not cfg.tflite_cli.exists():
        raise RuntimeError("tflite_cli.py not found: %s" % cfg.tflite_cli)
    if cfg.dry_run:
        print("[preflight] dry-run: skipping log file checks")
        return

    if cfg.fpga_log is None:
        raise RuntimeError(
            "missing FPGA log path: pass --fpga-log FILE or set FPGA_LOG "
            "in stress.py"
        )

    # minicom may have just started; allow up to 10 seconds for the log file.
    deadline = time.monotonic() + 10
    while not cfg.fpga_log.exists() and time.monotonic() < deadline:
        time.sleep(0.2)
    if not cfg.fpga_log.exists():
        raise RuntimeError(
            "FPGA log does not exist: %s (make sure minicom is writing it)"
            % cfg.fpga_log
        )

    print("[preflight] FPGA log: %s" % cfg.fpga_log)
    print("[preflight] clear log after test: %s" % (
        "yes" if cfg.clear_fpga_log else "no"))
    if cfg.clear_fpga_log and not os.access(cfg.fpga_log, os.W_OK):
        print("  warning: no write permission on FPGA log; cannot clear it",
              file=sys.stderr)


def run_codegen(
    cfg: Config,
    model: Path,
    project: Path,
    out_dir: Path,
) -> Dict[str, Any]:
    src = project / "src"
    model_data = src / ("%s_model_data.cc" % model.stem)
    makefile = src / "Makefile"
    info: Dict[str, Any] = {"command": None, "skipped": False, "log": None}

    if cfg.skip_codegen:
        test_cc = src / ("%s_test.cc" % model.stem)
        if not makefile.exists():
            raise RuntimeError(
                "--skip-codegen requires an existing src/Makefile: %s" % makefile
            )
        if not test_cc.exists():
            raise RuntimeError(
                "--skip-codegen requires an existing test file: %s" % test_cc
            )
        info["skipped"] = True
        info["reason"] = "user requested --skip-codegen"
        return info

    need = not makefile.exists() or not model_data.exists()
    if not need and model.stat().st_mtime > model_data.stat().st_mtime + 1:
        need = True

    if not need:
        info["skipped"] = True
        info["reason"] = "generated code is up to date"
        return info

    log_path = out_dir / "codegen.log"
    cmd = [
        sys.executable, str(cfg.tflite_cli), "codegen",
        "-i", str(model), "-o", str(project),
    ]
    info["command"] = " ".join(shlex.quote(str(part)) for part in cmd)
    info["log"] = str(log_path)
    if cfg.dry_run:
        print("  [dry-run] codegen: %s" % info["command"])
        return info

    result = run_process(
        cmd,
        cwd=cfg.workspace,
        env=cfg.env,
        log_path=log_path,
        timeout=cfg.codegen_timeout,
    )
    if result.returncode != 0:
        raise RuntimeError(
            "codegen failed (rc=%s), see %s" % (result.returncode, log_path)
        )
    if not makefile.exists():
        raise RuntimeError("codegen did not generate %s" % makefile)
    return info


def prepare_test_code(project: Path, model: Path, run_id: str) -> Path:
    """Insert the unique run ID into the generated test.cc.

    The remote log may contain many test runs; run_id is the most reliable
    way to isolate output from the current run.
    """

    test_cc = project / "src" / ("%s_test.cc" % model.stem)
    if not test_cc.exists():
        raise RuntimeError("generated test file not found: %s" % test_cc)
    text = test_cc.read_text(encoding="utf-8", errors="replace")
    lines = [line for line in text.splitlines() if "NACC_RUN_ID:" not in line]
    text = "\n".join(lines) + "\n"

    marker_line = '  printf("%s%s\\n");' % (RUN_ID_PREFIX, run_id)
    main_match = re.search(r"^int main\([^)]*\)\s*\{", text, re.MULTILINE)
    if main_match:
        pos = main_match.end()
        text = text[:pos] + "\n" + marker_line + text[pos:]
    else:
        init_match = re.search(r"^[ \t]*BENCH_INIT\(\);", text, re.MULTILINE)
        if not init_match:
            raise RuntimeError(
                "cannot locate main() or BENCH_INIT() in %s" % test_cc
            )
        text = text[:init_match.start()] + marker_line + "\n" + text[init_match.start():]
    test_cc.write_text(text, encoding="utf-8")
    return test_cc


UPLOAD_ERROR_PATTERNS = (
    b"remote communication error",
    b"target disconnected",
    b"connection reset",
    b"connection refused",
    b"could not connect",
    b"connection timed out",
    b"connection closed",
    b"connection aborted",
    b"no route to host",
)


def detect_upload_error(data: bytes) -> Optional[str]:
    """Return a matched upload connection error, or None."""
    if not data:
        return None
    tail = data[-256 * 1024:].lower()
    for pattern in UPLOAD_ERROR_PATTERNS:
        if pattern in tail:
            return pattern.decode("ascii", "replace")
    return None


def run_fpga_local_log(
    cfg: Config,
    model: Path,
    project: Path,
    out_dir: Path,
    run_id: str,
) -> Tuple[OutputBlock, Dict[str, Any]]:
    """Run run_fpga.sh and capture this run_id's output from FPGA_LOG."""
    log_path = cfg.fpga_log
    if log_path is None:
        raise RuntimeError("missing FPGA log path")

    # Always provide an empty current-run log. If this run is not captured,
    # this file must not contain output from an earlier run.
    new_path = out_dir / "fpga.log.new"
    new_path.write_text("", encoding="utf-8")
    snapshot_path = out_dir / "fpga.log.snapshot"
    try:
        if snapshot_path.exists():
            snapshot_path.unlink()
    except OSError:
        pass

    def save_capture(snapshot_bytes: bytes,
                     parsed_block: Optional[OutputBlock]) -> str:
        """Save the full snapshot and the current-run log slice."""
        snapshot_path.write_bytes(snapshot_bytes)
        run_text = extract_run_text(snapshot_bytes, run_id)
        if run_text:
            new_path.write_text(run_text, encoding="utf-8")
        if parsed_block is None and run_text:
            parsed_block = parse_output_text(
                run_text, model_name=model.stem, take_last=True
            )
        if parsed_block is not None:
            (out_dir / "fpga.test.log").write_text(
                parsed_block.text, encoding="utf-8"
            )
        return run_text

    before = read_stable_log(log_path)
    upload_log = out_dir / "fpga.upload.log"
    upload = run_process(
        ["sh", "-c", cfg.run_fpga_script],
        cwd=project / "src",
        env=cfg.env,
        log_path=upload_log,
        timeout=cfg.upload_timeout,
    )

    upload_error = detect_upload_error(upload.data)
    if upload.timed_out:
        upload_error = "upload timed out after %.0fs" % upload.duration
    if upload_error:
        raise RuntimeError(
            "FPGA upload failed (%s); see %s" % (upload_error, upload_log)
        )

    try:
        block, snapshot = wait_for_log_block(
            log_path,
            before,
            model.stem,
            cfg.log_timeout,
            upload.returncode,
            run_id=run_id,
        )
    except FpgaRuntimeError as exc:
        run_text = save_capture(exc.snapshot, None)
        raise RuntimeError(
            "FPGA runtime failed (%s); see %s"
            % (exc.error, new_path if run_text else upload_log)
        )

    if block is None:
        runtime_error = detect_runtime_error(snapshot, run_id)
        if runtime_error:
            save_capture(snapshot, None)
            raise RuntimeError(
                "FPGA runtime failed (%s); see %s" % (runtime_error, new_path)
            )
        raise RuntimeError(
            "run_id=%s was not captured in FPGA log %s; see upload log %s "
            "(no current-run log saved)"
            % (run_id, log_path, upload_log)
        )

    # Save the full snapshot and the current-run slice, then check for runtime
    # failures while keeping the failing log for diagnosis.
    save_capture(snapshot, block)
    runtime_error = detect_runtime_error(snapshot, run_id)
    if runtime_error:
        raise RuntimeError(
            "FPGA runtime failed (%s); see %s" % (runtime_error, new_path)
        )

    meta = {
        "mode": "local-log",
        "run_id": run_id,
        "log_path": str(log_path),
        "snapshot": str(snapshot_path),
        "new_log": str(new_path),
        "baseline_bytes": len(before),
        "snapshot_bytes": len(snapshot),
        "upload_log": str(upload_log),
        "upload_returncode": upload.returncode,
        "upload_timed_out": upload.timed_out,
        "upload_duration_s": round(upload.duration, 3),
        "cleared": False,
    }
    if not block.complete:
        raise RuntimeError(
            "incomplete log output for model %s (%d/%d). New log: %s"
            % (model.stem, len(block.values), block.target_count, new_path)
        )
    if upload.returncode not in (0, None):
        meta["warning"] = "make upload returned %s, but complete output was captured" \
            % upload.returncode

    # Data is saved in the report; clear the log if configured so the next
    # test starts from an empty file.
    if cfg.clear_fpga_log:
        meta["cleared"] = clear_fpga_log(log_path)
        if meta["cleared"]:
            print("  [fpga] cleared log: %s" % log_path)

    return block, meta


def run_qemu_capture(
    cfg: Config,
    project: Path,
    out_dir: Path,
    model_name: Optional[str] = None,
) -> Tuple[OutputBlock, Dict[str, Any]]:
    log_path = out_dir / "qemu.full.log"
    cmd = ["sh", "-c", cfg.run_qemu_script]

    def complete(data: bytes) -> bool:
        block = parse_output_bytes(
            data, model_name=model_name, take_last=True
        )
        return block is not None and block.complete

    if cfg.dry_run:
        print("  [dry-run] qemu: (cwd=%s) %s" % (project / "src", " ".join(cmd)))
        result = ProcessResult(0, False, False, b"", 0.0, log_path)
    else:
        result = run_process(
            cmd,
            cwd=project / "src",
            env=cfg.env,
            log_path=log_path,
            timeout=cfg.qemu_timeout,
            stop_check=complete,
        )

    block = parse_output_bytes(
        result.data, model_name=model_name, take_last=True
    )
    meta = {
        "log": str(log_path),
        "returncode": result.returncode,
        "timed_out": result.timed_out,
        "stopped_after_output": result.stopped_early,
        "duration_s": round(result.duration, 3),
    }
    if block is None:
        raise RuntimeError(
            "QEMU log has no \"%s\", see %s" % (OUTPUT_MARKER, log_path)
        )
    if not block.complete:
        raise RuntimeError(
            "QEMU output incomplete (%d/%d), see %s"
            % (len(block.values), block.target_count, log_path)
        )
    return block, meta


def process_model(
    cfg: Config,
    model: Path,
    index: int,
    total: int,
    attempt: int = 1,
) -> Dict[str, Any]:
    started = time.monotonic()
    project = resolve_project(model)
    out_dir = cfg.report_dir / report_subdir_name(
        model, cfg.input_root, index, attempt)
    out_dir.mkdir(parents=True, exist_ok=True)
    if attempt > 1:
        print("  [retry %d] attempt %d for %s" % (attempt - 1, attempt, model))

    try:
        display_name = str(model.relative_to(cfg.input_root))
    except ValueError:
        display_name = model.name

    result: Dict[str, Any] = {
        "index": index,
        "model": str(model),
        "display_name": display_name,
        "project": str(project),
        "status": "ERROR",
        "attempt": attempt,
        "attempts": attempt,
        "stage": "init",
        "error": None,
        "codegen": None,
        "test": None,
        "golden": None,
        "compare": None,
        "serial": None,
        "timings": {},
    }

    print("\n[%d/%d] %s" % (index, total, model))
    print("  Project: %s" % project)

    def finish(status: str, stage: str, error: Optional[str] = None) -> Dict[str, Any]:
        result["status"] = status
        result["stage"] = stage
        result["error"] = error
        result["duration_s"] = round(time.monotonic() - started, 3)
        result["report_dir"] = str(out_dir)
        (out_dir / "result.json").write_text(
            json.dumps(result, ensure_ascii=False, indent=2), encoding="utf-8"
        )
        if status == "PASS":
            print("  [PASS] %s" % out_dir)
        elif status == "DRY-RUN":
            print("  [DRY-RUN] plan printed; nothing executed")
        else:
            print("  [%s] %s" % (status, error or stage))
        return result

    # 1. codegen
    stage_start = time.monotonic()
    try:
        result["stage"] = "codegen"
        result["codegen"] = run_codegen(cfg, model, project, out_dir)
        if result["codegen"].get("skipped"):
            print("  [codegen] skipped (%s)" % result["codegen"].get("reason"))
        elif not cfg.dry_run:
            print("  [codegen] done")
    except Exception as exc:
        return finish("ERROR", "codegen", str(exc))
    result["timings"]["codegen_s"] = round(time.monotonic() - stage_start, 3)

    # 2. Unique run ID for this execution.
    run_id: Optional[str] = None
    if not cfg.dry_run:
        try:
            run_id = uuid.uuid4().hex
            prepare_test_code(project, model, run_id)
            result["run_id"] = run_id
            print("  [run_id] %s" % run_id)
        except Exception as exc:
            return finish("ERROR", "prepare", str(exc))

    if cfg.dry_run:
        desc = "local-log=%s" % cfg.fpga_log
        print("  [dry-run] fpga: (cwd=%s) sh -c '%s'  [%s]" % (
            project / "src", cfg.run_fpga_script, desc))
        print("  [dry-run] qemu: (cwd=%s) sh -c '%s'" % (
            project / "src", cfg.run_qemu_script))
        return finish("DRY-RUN", "dry-run")

    # 3. FPGA test
    stage_start = time.monotonic()
    try:
        result["stage"] = "fpga"
        if run_id is None:
            raise RuntimeError("internal error: missing run_id")
        block, meta = run_fpga_local_log(
            cfg, model, project, out_dir, run_id
        )
        print("  [fpga] done (%d values, local-log: %s)" % (
            len(block.values), meta.get("log_path")))
        result["test"] = block_meta(block, out_dir / "fpga.test.log")
        result["serial"] = meta
    except Exception as exc:
        return finish("ERROR", "fpga", str(exc))
    result["timings"]["fpga_s"] = round(time.monotonic() - stage_start, 3)

    # 4. QEMU golden
    stage_start = time.monotonic()
    try:
        result["stage"] = "qemu"
        golden, golden_meta = run_qemu_capture(
            cfg, project, out_dir, model.stem
        )
        (out_dir / "qemu.golden.log").write_text(golden.text, encoding="utf-8")
        print("  [qemu] done (%d values, %.1fs)" % (
            len(golden.values), golden_meta.get("duration_s", 0.0)))
        result["golden"] = block_meta(golden, out_dir / "qemu.golden.log")
        result["qemu"] = golden_meta
    except Exception as exc:
        return finish("ERROR", "qemu", str(exc))
    result["timings"]["qemu_s"] = round(time.monotonic() - stage_start, 3)

    # 5. compare
    result["stage"] = "compare"
    comparison = compare_blocks(
        golden, block, cfg.atol, cfg.rtol, cfg.max_mismatches
    )
    result["compare"] = {
        "ok": comparison.ok,
        "compared": comparison.compared,
        "mismatch_count": comparison.mismatch_count,
        "max_abs_diff": comparison.max_abs_diff,
        "mismatches": comparison.mismatches,
        "messages": comparison.messages,
        "atol": cfg.atol,
        "rtol": cfg.rtol,
    }
    if comparison.ok:
        print("  [compare] PASS (%d/%d, max_abs_diff=%g)" % (
            comparison.compared, golden.target_count, comparison.max_abs_diff))
        return finish("PASS", "compare")
    print("  [compare] FAIL (%d/%d)" % (
        comparison.compared, golden.target_count))
    for mismatch in comparison.mismatches:
        print("    [%d] golden=%r test=%r diff=%r" % (
            mismatch["golden_index"], mismatch["golden"], mismatch["test"],
            mismatch["abs_diff"]))
    for message in comparison.messages:
        print("    %s" % message)
    return finish("FAIL", "compare")


def write_summary(results: Sequence[Dict[str, Any]], report_dir: Path) -> None:
    report_dir.mkdir(parents=True, exist_ok=True)
    (report_dir / "summary.json").write_text(
        json.dumps(list(results), ensure_ascii=False, indent=2),
        encoding="utf-8",
    )
    fields = [
        "index", "model", "project", "status", "attempts", "stage", "error",
        "golden_values", "test_values", "compared", "mismatch_count",
        "max_abs_diff", "duration_s", "report_dir",
    ]
    with open(report_dir / "summary.csv", "w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        for item in results:
            golden = item.get("golden") or {}
            test = item.get("test") or {}
            compare = item.get("compare") or {}
            writer.writerow({
                "index": item.get("index"),
                "model": item.get("model"),
                "project": item.get("project"),
                "status": item.get("status"),
                "attempts": item.get("attempts", 1),
                "stage": item.get("stage"),
                "error": item.get("error") or "",
                "golden_values": golden.get("value_count", ""),
                "test_values": test.get("value_count", ""),
                "compared": compare.get("compared", ""),
                "mismatch_count": compare.get("mismatch_count", ""),
                "max_abs_diff": compare.get("max_abs_diff", ""),
                "duration_s": item.get("duration_s", ""),
                "report_dir": item.get("report_dir", ""),
            })

    # Only maintain the latest link for the default auto_test_reports/ directory.
    if report_dir.parent.name != REPORT_DIR_NAME:
        return
    # Do not point `latest` at a dry-run plan: nothing was executed.
    if results and all(str(item.get("status")) == "DRY-RUN" for item in results):
        return
    latest = report_dir.parent / "latest"
    try:
        if latest.is_symlink() or latest.exists():
            if latest.is_symlink():
                latest.unlink()
            if not latest.exists():
                latest.symlink_to(report_dir.name)
        else:
            latest.symlink_to(report_dir.name)
    except OSError:
        pass


# ---------------------------------------------------------------------------
# Summary rendering (prettytable)
# ---------------------------------------------------------------------------

STATUS_ORDER = ("PASS", "FAIL", "ERROR", "DRY-RUN")
STATUS_COLORS = {
    "PASS": "\033[1;32m",
    "FAIL": "\033[1;31m",
    "ERROR": "\033[1;33m",
    "DRY-RUN": "\033[1;36m",
}
ANSI_RESET = "\033[0m"
ANSI_DIM = "\033[2m"
ANSI_BOLD = "\033[1m"


def colors_enabled() -> bool:
    """Enable colors only for terminal output; NO_COLOR / FORCE_COLOR override."""
    if "NO_COLOR" in os.environ:
        return False
    if os.environ.get("FORCE_COLOR"):
        return True
    try:
        return bool(sys.stdout.isatty())
    except (AttributeError, ValueError):
        return False


def paint(text: str, color: str, enabled: bool) -> str:
    if not enabled or not color:
        return text
    return color + text + ANSI_RESET


def colorize_status(status: str, enabled: bool) -> str:
    return paint(status, STATUS_COLORS.get(status, ""), enabled)


def shorten_middle(text: str, limit: int) -> str:
    """Abbreviate in the middle, keeping the start and end of the model name."""
    if limit <= 3 or len(text) <= limit:
        return text
    head = (limit - 3) // 2
    tail = limit - 3 - head
    return text[:head] + "..." + text[-tail:]


def format_duration(seconds: Any) -> str:
    try:
        value = float(seconds)
    except (TypeError, ValueError):
        return "-"
    if not math.isfinite(value) or value < 0:
        return "-"
    if value < 60:
        return "%.1fs" % value
    if value < 3600:
        return "%dm%.1fs" % (int(value // 60), value % 60)
    return "%dh%dm" % (int(value // 3600), int((value % 3600) // 60))


def format_diff(value: Any) -> str:
    if value is None:
        return "-"
    try:
        number = float(value)
    except (TypeError, ValueError):
        return str(value)
    if math.isnan(number):
        return "nan"
    if math.isinf(number):
        return "inf" if number > 0 else "-inf"
    if number == 0:
        return "0"
    if abs(number) < 1e-4:
        return "%.3e" % number
    return "%.6g" % number


def relative_diff(golden: Any, test: Any, abs_diff: Any) -> str:
    if abs_diff is None:
        return "-"
    try:
        gv = float(golden)
        tv = float(test)
        diff = float(abs_diff)
    except (TypeError, ValueError):
        return "-"
    if not all(math.isfinite(v) for v in (gv, tv, diff)) or gv == 0:
        return "-"
    return format_diff(diff / abs(gv))


def model_label(item: Dict[str, Any], limit: int) -> str:
    text = item.get("display_name")
    if not text:
        model = item.get("model")
        text = Path(str(model)).name if model else "?"
    return shorten_middle(str(text), limit)


def new_table(
    field_names: Sequence[str],
    right: Sequence[str] = (),
    center: Sequence[str] = (),
) -> "PrettyTable":
    table = PrettyTable()
    if PT_SINGLE_BORDER is not None:
        table.set_style(PT_SINGLE_BORDER)
    table.field_names = list(field_names)
    table.align = "l"
    for name in right:
        table.align[name] = "r"
    for name in center:
        table.align[name] = "c"
    try:
        table.valign = "t"
    except (AttributeError, ValueError):
        pass
    try:
        table.color = colors_enabled()
    except AttributeError:
        pass
    return table


def failure_detail(item: Dict[str, Any]) -> str:
    compare = item.get("compare") or {}
    lines = [str(message) for message in compare.get("messages") or []]
    mismatches = compare.get("mismatches") or []
    for mismatch in mismatches[:3]:
        golden_index = mismatch.get("golden_index")
        test_index = mismatch.get("test_index")
        index_text = str(golden_index)
        if test_index != golden_index:
            index_text = "%s->%s" % (golden_index, test_index)
        lines.append(
            "[%s] golden=%r test=%r diff=%r"
            % (index_text, mismatch.get("golden"), mismatch.get("test"),
               mismatch.get("abs_diff"))
        )
    total = compare.get("mismatch_count")
    if total is None:
        total = len(mismatches)
    if total > min(len(mismatches), 3):
        lines.append("... %d mismatches total; see result.json for the full list" % total)
    if not lines:
        lines.append(str(item.get("error") or item.get("stage") or "unknown error"))
    return "\n".join(lines)


def render_summary(
    results: Sequence[Dict[str, Any]],
    report_dir: Path,
) -> str:
    use_color = colors_enabled()
    terminal_width = shutil.get_terminal_size((140, 24)).columns
    model_limit = max(28, min(52, terminal_width - 78))
    parts: List[str] = ["", "Test summary (%d models)" % len(results), ""]

    # Main result table for each model
    detail = new_table(
        ["#", "Model", "Status", "Stage", "Values", "Mismatches",
         "Max diff", "Time"],
        right=["#", "Values", "Mismatches", "Max diff", "Time"],
        center=["Status", "Stage"],
    )
    detail.max_width = max(40, model_limit)
    for item in results:
        compare = item.get("compare") or {}
        golden = item.get("golden") or {}
        status = str(item.get("status") or "ERROR")
        stage = str(item.get("stage") or "-")
        if status in {"PASS", "DRY-RUN"}:
            stage = "-"

        if compare:
            compared = compare.get("compared", "-")
            target = golden.get("target_count")
            values = str(compared)
            if target not in (None, ""):
                values = "%s/%s" % (compared, target)
            mismatch = compare.get("mismatch_count")
            if mismatch is None:
                mismatch = len(compare.get("mismatches") or [])
            max_diff = format_diff(compare.get("max_abs_diff"))
        else:
            values, mismatch, max_diff = "-", "-", "-"

        detail.add_row([
            item.get("index", "-"),
            model_label(item, model_limit),
            colorize_status(status, use_color),
            stage,
            values,
            mismatch,
            max_diff,
            format_duration(item.get("duration_s")),
        ])
    parts.append(str(detail))
    parts.append(paint(
        "Note: Values = compared/expected; Mismatches = mismatching values; "
        "Max diff = max|test-golden|",
        ANSI_DIM, use_color,
    ))

    # Failed/error model details
    bad = [
        item for item in results
        if item.get("status") in {"FAIL", "ERROR"}
    ]
    if bad:
        parts.extend(["", "Failure details", ""])
        fail_table = new_table(
            ["#", "Model", "Stage", "Problem"],
            right=["#"],
            center=["Stage"],
        )
        fail_table.max_width = max(48, min(100, terminal_width - 52))
        for item in bad:
            fail_table.add_row([
                item.get("index", "-"),
                model_label(item, model_limit),
                item.get("stage") or "-",
                failure_detail(item),
            ])
        parts.append(str(fail_table))

    # Status counts
    counts = {status: 0 for status in STATUS_ORDER}
    for item in results:
        status = str(item.get("status") or "ERROR")
        counts[status] = counts.get(status, 0) + 1
    total = len(results)

    parts.extend(["", "Result statistics", ""])
    stats = new_table(
        ["Result", "Count", "Ratio"],
        right=["Count", "Ratio"],
        center=["Result"],
    )
    for status in STATUS_ORDER:
        count = counts.get(status, 0)
        if status == "DRY-RUN" and count == 0:
            continue
        ratio = (count * 100.0 / total) if total else 0.0
        stats.add_row([
            colorize_status(status, use_color),
            count,
            "%.1f%%" % ratio,
        ])
    stats.add_row([
        paint("Total", ANSI_BOLD, use_color),
        total,
        "100.0%" if total else "0.0%",
    ])
    parts.append(str(stats))

    # Footer summary
    executed = (
        counts.get("PASS", 0)
        + counts.get("FAIL", 0)
        + counts.get("ERROR", 0)
    )
    if executed:
        pass_rate = counts.get("PASS", 0) * 100.0 / executed
        rate_text = "%.1f%% (%d/%d)" % (
            pass_rate, counts.get("PASS", 0), executed)
        rate_color = STATUS_COLORS["PASS"] if counts.get("PASS", 0) == executed \
            else STATUS_COLORS["FAIL"]
        rate_text = paint(rate_text, rate_color, use_color)
    else:
        rate_text = "- (nothing executed)"

    durations: List[float] = []
    overall_max: Optional[float] = None
    for item in results:
        try:
            durations.append(float(item.get("duration_s")))
        except (TypeError, ValueError):
            pass
        compare = item.get("compare") or {}
        try:
            diff = float(compare.get("max_abs_diff"))
        except (TypeError, ValueError):
            continue
        if math.isfinite(diff):
            overall_max = diff if overall_max is None else max(overall_max, diff)

    total_duration = sum(durations)
    average_duration = total_duration / len(durations) if durations else None
    parts.extend([
        "",
        "Pass rate: %s    Total model time: %s    Average: %s    Max diff: %s" % (
            rate_text,
            format_duration(total_duration),
            format_duration(average_duration),
            format_diff(overall_max),
        ),
        "Report directory: %s" % report_dir,
    ])
    return "\n".join(parts)


def print_plain_summary(
    results: Sequence[Dict[str, Any]],
    report_dir: Path,
) -> None:
    """Fallback output when prettytable is unavailable."""
    print("\nTest summary (%d models)" % len(results))
    for item in results:
        compare = item.get("compare") or {}
        golden = item.get("golden") or {}
        detail = ""
        if compare:
            detail = " (%s/%s, max_diff=%s, mismatch=%s)" % (
                compare.get("compared", "?"),
                golden.get("target_count", "?"),
                format_diff(compare.get("max_abs_diff")),
                compare.get("mismatch_count", "?"),
            )
        print("%s %s%s" % (
            item.get("status", "ERROR"),
            model_label(item, 64),
            detail,
        ))
        if item.get("status") in {"FAIL", "ERROR"}:
            print("    %s" % failure_detail(item).replace("\n", "\n    "))
    pass_count = sum(1 for item in results if item.get("status") == "PASS")
    print("Total: %d/%d PASS" % (pass_count, len(results)))
    print("Report directory: %s" % report_dir)
    print(
        "Hint: install prettytable for table-based summaries "
        "(pip install prettytable)",
        file=sys.stderr,
    )


def print_summary(
    results: Sequence[Dict[str, Any]],
    report_dir: Path,
) -> None:
    if not HAS_PRETTYTABLE:
        print_plain_summary(results, report_dir)
        return
    print(render_summary(results, report_dir))


def run_models(cfg: Config, models: Sequence[Path],
               retry: int = 0) -> List[Dict[str, Any]]:
    """Run all models, then retry FAIL/ERROR ones up to `retry` extra rounds."""
    results: List[Dict[str, Any]] = []
    total = len(models)
    for index, model in enumerate(models, 1):
        result = process_model(cfg, model, index, total)
        results.append(result)
        write_summary(results, cfg.report_dir)

    retry_left = max(0, int(retry))
    attempt = 2
    while retry_left > 0:
        pending = [i for i, item in enumerate(results) if needs_retest(item)]
        if not pending:
            break
        print("\n===== retry %d: %d FAIL/ERROR model(s) =====" % (
            attempt - 1, len(pending)))
        for slot in pending:
            prev = results[slot]
            result = process_model(cfg, Path(prev["model"]), prev["index"],
                                   total, attempt=attempt)
            result["source_index"] = prev["index"]
            results[slot] = result
            write_summary(results, cfg.report_dir)
        retry_left -= 1
        attempt += 1

    return results


def command_run(args: argparse.Namespace) -> int:
    input_path = Path(args.input)
    models = discover_models(
        input_path, recursive=RECURSIVE, skip_codegen=args.skip_codegen
    )
    input_root = input_path.resolve() if input_path.is_dir() else input_path.resolve().parent
    try:
        cfg = build_config(args, input_root)
    except Exception as exc:
        print("configuration error: %s" % exc, file=sys.stderr)
        return 1

    print("Working directory: %s" % cfg.workspace)
    print("Model count: %d" % len(models))
    print("Skip codegen: %s" % ("yes" if cfg.skip_codegen else "no"))
    print("Report directory: %s" % cfg.report_dir)
    print("SDK_ROOT: %s" % (cfg.sdk_root or "<not set>"))
    print("GDBREMOTE: %s" % FPGA_GDBREMOTE)
    if cfg.fpga_log is not None:
        print("FPGA log: %s" % cfg.fpga_log)

    try:
        preflight(cfg)
    except Exception as exc:
        print("preflight failed: %s" % exc, file=sys.stderr)
        return 1

    results = run_models(cfg, models, retry=getattr(args, "retry", 0))
    write_summary(results, cfg.report_dir)
    print_summary(results, cfg.report_dir)
    return 0 if all(
        item["status"] in {"PASS", "DRY-RUN"} for item in results
    ) else 1


def command_retest(args: argparse.Namespace) -> int:
    """Re-run only the FAIL/ERROR entries of an existing report."""
    requested = Path(args.report).expanduser()
    try:
        source_dir = resolve_report_dir(requested)
    except ValueError as exc:
        print("retest error: %s" % exc, file=sys.stderr)
        return 1
    if source_dir != requested.resolve():
        print("Using report: %s" % source_dir)

    try:
        items = load_summary(source_dir)
    except ValueError as exc:
        print("retest error: %s" % exc, file=sys.stderr)
        return 1

    failed = [item for item in items if needs_retest(item)]
    if not failed:
        counts: Dict[str, int] = {}
        for item in items:
            key = str(item.get("status") or "ERROR")
            counts[key] = counts.get(key, 0) + 1
        detail = ", ".join("%s=%d" % (key, counts[key]) for key in sorted(counts))
        print("Nothing to retest: no FAIL/ERROR entries in %s%s" % (
            source_dir, " (%s)" % detail if detail else ""))
        return 0

    models: List[Path] = []
    synthetic = False
    for item in failed:
        model = Path(str(item.get("model") or ""))
        project = Path(str(item.get("project") or model.parent))
        if not model.exists():
            # A --skip-codegen report stores a synthetic .tflite path; rebuild
            # it from the generated project when possible.
            try:
                stem = project_test_stem(project)
            except RuntimeError:
                stem = None
            if stem:
                model = project / (stem + ".tflite")
                synthetic = True
            else:
                print("  warning: model not found, skipped: %s" % model,
                      file=sys.stderr)
                continue
        models.append(model)

    if not models:
        print("retest error: none of the recorded models exist", file=sys.stderr)
        return 1

    input_root = Path(os.path.commonpath([str(p.parent) for p in models]))
    retest_args = argparse.Namespace(
        skip_codegen=bool(args.skip_codegen or synthetic),
        atol=args.atol,
        dry_run=args.dry_run,
        fpga_log=args.fpga_log,
        report_dir=None,
    )
    try:
        cfg = build_config(retest_args, input_root)
    except Exception as exc:
        print("configuration error: %s" % exc, file=sys.stderr)
        return 1

    report_root = (Path(args.report_dir) if args.report_dir
                   else source_dir.parent)
    cfg.report_dir = report_root / (
        datetime.now().strftime("%Y%m%d_%H%M%S") + "_retest")

    print("Retest source report: %s" % source_dir)
    print("Retest model count: %d (of %d total)" % (len(models), len(items)))
    print("Retest report directory: %s" % cfg.report_dir)
    print("GDBREMOTE: %s" % FPGA_GDBREMOTE)
    if cfg.fpga_log is not None:
        print("FPGA log: %s" % cfg.fpga_log)

    try:
        preflight(cfg)
    except Exception as exc:
        print("preflight failed: %s" % exc, file=sys.stderr)
        return 1

    results = run_models(cfg, models, retry=getattr(args, "retry", 0))
    write_summary(results, cfg.report_dir)
    print_summary(results, cfg.report_dir)
    return 0 if all(
        item["status"] in {"PASS", "DRY-RUN"} for item in results
    ) else 1


def load_and_validate(path: Path, label: str) -> OutputBlock:
    if not path.exists():
        raise RuntimeError("%s log does not exist: %s" % (label, path))
    block = parse_output_file(path)
    if block is None:
        raise RuntimeError(
            "%s log has no \"%s\": %s" % (label, OUTPUT_MARKER, path)
        )
    if not block.complete:
        raise RuntimeError(
            "%s log output incomplete (%d/%d): %s"
            % (label, len(block.values), block.target_count, path)
        )
    return block


def print_compare_report(
    golden_path: Path,
    test_path: Path,
    golden: OutputBlock,
    test: OutputBlock,
    comparison: CompareResult,
    report_dir: Path,
    atol: float,
    rtol: float,
) -> None:
    use_color = colors_enabled()
    verdict = "PASS" if comparison.ok else "FAIL"

    if not HAS_PRETTYTABLE:
        print("golden: %s (%d values)" % (golden_path, len(golden.values)))
        print("test:   %s (%d values)" % (test_path, len(test.values)))
        print("Compare: %d values, mismatches=%d, max_abs_diff=%s" % (
            comparison.compared, comparison.mismatch_count,
            format_diff(comparison.max_abs_diff)))
        for mismatch in comparison.mismatches:
            print("  [%d] golden=%r test=%r diff=%r" % (
                mismatch["golden_index"], mismatch["golden"], mismatch["test"],
                mismatch["abs_diff"]))
        for message in comparison.messages:
            print("  %s" % message)
        print("Result: %s" % verdict)
        print("Report directory: %s" % report_dir)
        return

    print()
    overview = new_table(["Item", "File", "Values"], right=["Values"])
    overview.add_row([
        "Golden", shorten_middle(str(golden_path), 72), len(golden.values),
    ])
    overview.add_row([
        "Test", shorten_middle(str(test_path), 72), len(test.values),
    ])
    print(overview)

    print()
    print("Result: %s    Compared: %d    Mismatches: %d    Max diff: %s" % (
        colorize_status(verdict, use_color),
        comparison.compared,
        comparison.mismatch_count,
        format_diff(comparison.max_abs_diff),
    ))
    print("Tolerance: atol=%g, rtol=%g" % (atol, rtol))
    for message in comparison.messages:
        print("  %s" % message)

    if comparison.mismatches:
        print()
        print("Mismatch details:")
        table = new_table(
            ["Position", "Golden #", "Test #", "Golden", "Test",
             "Abs diff", "Rel diff"],
            right=["Position", "Golden #", "Test #", "Golden", "Test",
                   "Abs diff", "Rel diff"],
        )
        table.max_width = 42
        for mismatch in comparison.mismatches:
            table.add_row([
                mismatch["position"],
                mismatch["golden_index"],
                mismatch["test_index"],
                repr(mismatch["golden"]),
                repr(mismatch["test"]),
                format_diff(mismatch["abs_diff"]),
                relative_diff(
                    mismatch["golden"], mismatch["test"], mismatch["abs_diff"]
                ),
            ])
        print(table)
        if comparison.mismatch_count > len(comparison.mismatches):
            print("Only showing the first %d of %d mismatches" % (
                len(comparison.mismatches), comparison.mismatch_count))

    print("Report directory: %s" % report_dir)


def command_compare(args: argparse.Namespace) -> int:
    golden_path = Path(args.golden).resolve()
    test_path = Path(args.test).resolve()
    try:
        golden = load_and_validate(golden_path, "golden")
        test = load_and_validate(test_path, "test")
    except Exception as exc:
        print("Error: %s" % exc, file=sys.stderr)
        return 1

    report_dir = (
        SCRIPT_DIR / REPORT_DIR_NAME
        / ("compare_" + datetime.now().strftime("%Y%m%d_%H%M%S"))
    )
    report_dir.mkdir(parents=True, exist_ok=True)
    (report_dir / "golden.log").write_text(golden.text, encoding="utf-8")
    (report_dir / "test.log").write_text(test.text, encoding="utf-8")

    comparison = compare_blocks(
        golden, test, args.atol, DEFAULT_RTOL, MAX_MISMATCHES
    )
    report = {
        "golden": str(golden_path),
        "test": str(test_path),
        "ok": comparison.ok,
        "golden_values": len(golden.values),
        "test_values": len(test.values),
        "compared": comparison.compared,
        "mismatch_count": comparison.mismatch_count,
        "max_abs_diff": comparison.max_abs_diff,
        "atol": args.atol,
        "rtol": DEFAULT_RTOL,
        "mismatches": comparison.mismatches,
        "messages": comparison.messages,
        "report_dir": str(report_dir),
    }
    (report_dir / "compare.json").write_text(
        json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8"
    )

    print_compare_report(
        golden_path, test_path, golden, test, comparison,
        report_dir, args.atol, DEFAULT_RTOL,
    )
    return 0 if comparison.ok else 1


def command_extract(args: argparse.Namespace) -> int:
    path = Path(args.log).resolve()
    block = parse_output_file(path)
    if block is None:
        print("Error: no \"%s\" in log: %s" % (OUTPUT_MARKER, path),
              file=sys.stderr)
        return 1
    meta = {
        "source": str(path),
        "declared_count": block.declared_count,
        "shown_count": block.shown_count,
        "value_count": len(block.values),
        "complete": block.complete,
    }
    if args.output == "-":
        sys.stdout.write(block.text)
        print(json.dumps(meta, ensure_ascii=False), file=sys.stderr)
    else:
        output = Path(args.output).resolve() if args.output else \
            path.with_name(path.stem + ".output.log")
        output.write_text(block.text, encoding="utf-8")
        meta["output"] = str(output)
        print(json.dumps(meta, ensure_ascii=False, indent=2))
    return 0 if block.complete else 1


# ---------------------------------------------------------------------------
# Command line
# ---------------------------------------------------------------------------

def build_parser(prog: Optional[str] = None) -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog=prog,
        description="NACC TFLite automated test framework (QEMU golden vs FPGA test)",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=(
            "Common examples:\n"
            "  %(prog)s run model.tflite\n"
            "  %(prog)s run ./models/\n"
            "  %(prog)s run ./models/ --dry-run\n"
            "  %(prog)s run ./models/ --fpga-log /path/to/uart.log\n"
            "  %(prog)s run ./generated_project --skip-codegen\n"
            "  %(prog)s run ./models/ --retry 2\n"
            "  %(prog)s retest ./models/auto_test_reports/<timestamp>\n"
            "  %(prog)s compare qemu.log fpga.log\n"
            "  %(prog)s extract qemu.log -o qemu.golden.log\n"
            "\n"
            "Advanced settings (timeouts, relative tolerance, log clearing, "
            "paths, etc.) are at the top of stress.py.\n"
            "The FPGA log path can also be assigned to the FPGA_LOG "
            "variable at the top of stress.py.\n"
        ),
    )
    sub = parser.add_subparsers(dest="command")

    run_p = sub.add_parser(
        "run",
        help="generate code and run board/QEMU tests",
        description=(
            "Recursively tests .tflite files, or generated project directories "
            "when --skip-codegen is used."
        ),
    )
    run_p.add_argument(
        "input",
        help=(
            "a .tflite file, a model directory, or a generated project/src "
            "directory with --skip-codegen"
        ),
    )
    run_p.add_argument(
        "--skip-codegen", action="store_true",
        help=(
            "skip codegen and use the existing project src; input may be a "
            "generated project directory or its src directory"
        ),
    )
    run_p.add_argument("--dry-run", action="store_true",
                       help="print the plan only; do not execute commands")
    run_p.add_argument("--fpga-log", default=None,
                       help="minicom/UART log file of the board run "
                            "(default: FPGA_LOG in stress.py)")
    run_p.add_argument("--report-dir", default=None,
                       help="report root directory (default: "
                            "<input dir>/auto_test_reports)")
    run_p.add_argument("--atol", type=float, default=DEFAULT_ATOL,
                       help="absolute tolerance (default %(default)s; exact match)")
    run_p.add_argument("--retry", type=int, default=0,
                       help="retry FAIL/ERROR models up to N extra rounds "
                            "(default: 0)")
    run_p.set_defaults(func=command_run)

    retest_p = sub.add_parser(
        "retest",
        help="re-run only the FAIL/ERROR models of an existing report",
        description=(
            "Read summary.json from a previous report directory and run only "
            "the FAIL/ERROR entries again, writing a new *_retest report."
        ),
    )
    retest_p.add_argument(
        "report",
        help="previous report directory (contains summary.json), the "
             "auto_test_reports root, or a work dir containing "
             "auto_test_reports/ (the newest report is used)")
    retest_p.add_argument("--retry", type=int, default=0,
                          help="retry still failing models up to N extra "
                               "rounds (default: 0)")
    retest_p.add_argument("--skip-codegen", action="store_true",
                          help="reuse the existing generated projects")
    retest_p.add_argument("--dry-run", action="store_true",
                          help="print the plan only; do not execute commands")
    retest_p.add_argument("--fpga-log", default=None,
                          help="minicom/UART log file of the board run "
                               "(default: FPGA_LOG in stress.py)")
    retest_p.add_argument("--report-dir", default=None,
                          help="report root directory (default: next to the "
                               "source report)")
    retest_p.add_argument("--atol", type=float, default=DEFAULT_ATOL,
                          help="absolute tolerance (default %(default)s; exact match)")
    retest_p.set_defaults(func=command_retest)

    compare_p = sub.add_parser("compare", help="compare two logs offline")
    compare_p.add_argument("golden", help="QEMU golden log")
    compare_p.add_argument("test", help="FPGA test log")
    compare_p.add_argument("--atol", type=float, default=DEFAULT_ATOL,
                           help="absolute tolerance (default %(default)s; exact match)")
    compare_p.set_defaults(func=command_compare)

    extract_p = sub.add_parser("extract",
                               help="extract the log after the Output tensor marker")
    extract_p.add_argument("log", help="log containing the Output tensor marker")
    extract_p.add_argument("-o", "--output", default=None,
                           help="output file; - writes to stdout")
    extract_p.set_defaults(func=command_extract)

    return parser


def main(argv: Optional[Sequence[str]] = None,
         prog: Optional[str] = None) -> int:
    if argv is None:
        argv = sys.argv[1:]
    parser = build_parser(prog)
    if not argv:
        parser.print_help()
        return 1
    commands = {"run", "retest", "compare", "extract"}
    if argv[0] not in commands and argv[0] not in {"-h", "--help"}:
        argv = ["run", *argv]
    args = parser.parse_args(argv)
    if not hasattr(args, "func"):
        parser.print_help()
        return 1
    try:
        return args.func(args)
    except KeyboardInterrupt:
        print("\nInterrupted", file=sys.stderr)
        return 130
    except Exception as exc:
        print("Error: %s" % exc, file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
