#!/usr/bin/env python3
"""Compile / clean all SoC SDK test cases.

Sub commands:

  all                build every test case of every SoC
  ip <NAME>          build every test case of one peripheral on every SoC
                     NAME is the peripheral folder under soc_test_cases/<soc>/
                     (case insensitive, comma separated list also accepted)
  clean              remove all build artifacts of every SoC

DOWNLOAD modes:

  default           ilm only, the fastest mode for a quick regression
  --download MODE   one or more modes, comma separated, e.g. ilm,flashxip0
  --download all    every mode discovered for the selected SoCs (slow)

Examples:

  python build_sdk.py all
  python build_sdk.py all --soc t0_core0
  python build_sdk.py all --download all
  python build_sdk.py all --download ilm,flashxip0
  python build_sdk.py ip PCRC
  python build_sdk.py ip PCRC,TRNG --make-jobs 8
  python build_sdk.py clean
  python build_sdk.py clean --ip PCRC --dry-run

Every run writes logs under <script dir>/log/:

  log/build_<time>.log              console output of the whole run
  log/build_<time>/<soc>/<case>/<download>.log
                                    full output of one compile job

SoCs and DOWNLOAD modes are detected from the tree:
  SoC list          = sub directories of soc_test_cases/
  DOWNLOAD mode     = SoC/<soc>/Board/**/gcc_<soc>_<mode>.ld
"""

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent


def _find_sdk_root(start: Path) -> Path:
    cur = start
    while cur != cur.parent:
        if (cur / "soc_test_cases").is_dir():
            return cur
        cur = cur.parent
    return start


SDK_ROOT = _find_sdk_root(SCRIPT_DIR)
SOC_TEST_DIR = SDK_ROOT / "soc_test_cases"
SOC_DIR = SDK_ROOT / "SoC"
LOG_ROOT = SCRIPT_DIR / "log"

FALLBACK_DOWNLOADS = ["ilm", "flashxip0", "flashxip1", "flashxip2"]

# 有链接脚本但 SDK 不支持的编译模式，始终忽略
UNSUPPORTED_DOWNLOADS = {"ddr"}

ARTIFACT_PATTERNS = [
    "*.o", "*.d", "*.elf", "*.bin", "*.hex", "*.map", "*.out",
    "*.dump", "*.dasm", "*.srec", "*.verilog", "*.gcno", "*.gcda",
    "*.su", "gmon.out", "openocd.log",
]

JOB_TIMEOUT = 900


class Log:
    """Console output mirrored into a log file."""

    def __init__(self, path: Path):
        self.path = path
        self._lock = threading.Lock()
        path.parent.mkdir(parents=True, exist_ok=True)
        self.fh = open(path, "w", encoding="utf-8")

    def __call__(self, msg: str = ""):
        with self._lock:
            print(msg, flush=True)
            self.fh.write(msg + "\n")
            self.fh.flush()

    def close(self):
        self.fh.close()


def discover_socs() -> list[str]:
    if not SOC_TEST_DIR.is_dir():
        return []
    socs = [d.name for d in sorted(SOC_TEST_DIR.iterdir())
            if d.is_dir() and not d.name.startswith(".")]
    return socs


def discover_downloads(soc: str) -> list[str]:
    board_dir = SOC_DIR / soc / "Board"
    modes = set()
    if board_dir.is_dir():
        prefix = f"gcc_{soc}_"
        for ld in board_dir.rglob("*.ld"):
            name = ld.stem
            if name.startswith(prefix):
                mode = name[len(prefix):]
                if mode and mode.lower() not in UNSUPPORTED_DOWNLOADS:
                    modes.add(mode)
    if not modes:
        return list(FALLBACK_DOWNLOADS)
    ordered = sorted(modes)
    if "ilm" in ordered:
        ordered.remove("ilm")
        ordered.insert(0, "ilm")
    return ordered


def discover_ips(soc: str) -> list[str]:
    soc_dir = SOC_TEST_DIR / soc
    if not soc_dir.is_dir():
        return []
    return sorted(d.name for d in soc_dir.iterdir()
                  if d.is_dir() and not d.name.startswith("."))


def resolve_ips(requested: list[str], socs: list[str]) -> tuple[list[str], list[str]]:
    """Match the requested peripheral names against the real directory names."""
    known = {}
    for soc in socs:
        for name in discover_ips(soc):
            known.setdefault(name.lower(), name)
    picked, unknown = [], []
    for item in requested:
        real = known.get(item.lower())
        if real:
            if real not in picked:
                picked.append(real)
        else:
            unknown.append(item)
    return picked, unknown


def find_test_dirs(soc: str, ips: list[str] | None) -> list[Path]:
    """Directories that contain a Makefile defining TARGET."""
    soc_path = SOC_TEST_DIR / soc
    if not soc_path.is_dir():
        return []

    if ips:
        roots = []
        for ip in ips:
            ip_path = soc_path / ip
            if ip_path.is_dir():
                roots.append(ip_path)
            else:
                print(f"  [SKIP] {soc}: no {ip} directory")
    else:
        roots = [soc_path]

    result = []
    for root_dir in roots:
        for root, dirs, files in os.walk(root_dir):
            dirs[:] = [d for d in dirs if not d.startswith(".")]
            if "Makefile" not in files:
                continue
            mf = Path(root) / "Makefile"
            try:
                content = mf.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            if re.search(r"^\s*TARGET\s*[:?]?=", content, re.MULTILINE):
                result.append(Path(root).resolve())
    return sorted(result)


def read_target(makefile_path: Path) -> str:
    try:
        content = makefile_path.read_text(encoding="utf-8", errors="replace")
        m = re.search(r"^\s*TARGET\s*[:?]?=\s*(\S+)", content, re.MULTILINE)
        if m:
            return m.group(1)
    except OSError:
        pass
    return makefile_path.parent.name


def run_make(argv: list[str], cwd: Path, timeout: int = JOB_TIMEOUT):
    """Run make in cwd without a shell so UNC paths keep working."""
    try:
        return subprocess.run(argv, cwd=str(cwd), shell=False,
                              capture_output=True, text=True,
                              encoding="utf-8", errors="replace",
                              timeout=timeout)
    except (OSError, ValueError):
        if os.name == "nt":
            cmd = f'pushd "{cwd}" >nul && {" ".join(argv)} 2>&1 & popd >nul'
        else:
            cmd = "cd {} && {}".format(
                shlex.quote(str(cwd)),
                " ".join(shlex.quote(a) for a in argv))
        return subprocess.run(cmd, shell=True, capture_output=True, text=True,
                              encoding="utf-8", errors="replace",
                              timeout=timeout)


def build_one(task: dict, make_jobs: int, verbose: bool, log) -> dict:
    test_dir = task["test_dir"]
    soc = task["soc"]
    download = task["download"]
    log_path = task["log_path"]
    rel = task["rel"]

    clean_argv = ["make", "clean", f"SOC={soc}", f"DOWNLOAD={download}"]
    build_argv = ["make", f"-j{make_jobs}", f"SOC={soc}", f"DOWNLOAD={download}"]

    start = time.time()
    result = dict(task)
    result.update(status="UNKNOWN", duration=0.0, exit_code=None)

    log_path.parent.mkdir(parents=True, exist_ok=True)
    with open(log_path, "w", encoding="utf-8") as lf:
        lf.write(f"# {datetime.now().isoformat(timespec='seconds')}\n")
        lf.write(f"# make -C \"{rel}\" SOC={soc} DOWNLOAD={download}\n")
        lf.write("=" * 78 + "\n\n")

    log(f"  [BUILD] make -C \"{rel}\" SOC={soc} DOWNLOAD={download} "
        f"-j{make_jobs}")

    try:
        p_clean = run_make(clean_argv, test_dir)
        p_build = run_make(build_argv, test_dir)
        out = (p_clean.stdout or "") + (p_build.stdout or "")
        err = "\n".join(p for p in (p_clean.stderr, p_build.stderr) if p)
        result["exit_code"] = p_build.returncode
        result["duration"] = time.time() - start

        with open(log_path, "a", encoding="utf-8") as lf:
            lf.write(out)
            if err:
                lf.write("\n--- STDERR ---\n" + err)
            lf.write("\n" + "=" * 78 + "\n")
            if p_build.returncode == 0:
                lf.write(f"# PASSED ({result['duration']:.1f}s)\n")
            else:
                lf.write(f"# FAILED (exit={p_build.returncode}, "
                         f"{result['duration']:.1f}s)\n")
        result["status"] = "PASS" if p_build.returncode == 0 else "FAIL"
        if p_build.returncode != 0 and err.strip():
            result["tail"] = err.strip().splitlines()[-3:]

    except subprocess.TimeoutExpired:
        result["status"] = "TIMEOUT"
        result["duration"] = time.time() - start
        with open(log_path, "a", encoding="utf-8") as lf:
            lf.write(f"\n# TIMEOUT after {result['duration']:.1f}s\n")

    except Exception as exc:  # noqa: BLE001
        result["status"] = "ERROR"
        result["duration"] = time.time() - start
        result["tail"] = [str(exc)]
        with open(log_path, "a", encoding="utf-8") as lf:
            lf.write(f"\n# ERROR: {exc}\n")

    return result


def human_time(seconds: float) -> str:
    if seconds < 60:
        return f"{seconds:.0f}s"
    if seconds < 3600:
        return f"{int(seconds // 60)}m{int(seconds % 60):02d}s"
    return f"{int(seconds // 3600)}h{int((seconds % 3600) // 60):02d}m"


def collect_tasks(socs: list[str], ips: list[str] | None,
                  downloads: list[str], sample: int, seed: int | None,
                  run_dir: Path) -> list[dict]:
    import random

    rng = random.Random(seed)
    cases = []
    for soc in socs:
        test_dirs = find_test_dirs(soc, ips)
        if sample > 0 and test_dirs:
            groups: dict[str, list[Path]] = {}
            soc_path = SOC_TEST_DIR / soc
            for d in test_dirs:
                rel = d.relative_to(soc_path)
                groups.setdefault(rel.parts[0] if rel.parts else "__root__", []).append(d)
            picked = []
            for _ip, dirs in sorted(groups.items()):
                if not dirs:
                    continue
                count = min(sample, len(dirs))
                count = rng.randint(1, count) if count > 1 else 1
                picked.extend(rng.sample(dirs, count))
            test_dirs = sorted(picked)
        print(f"  {soc}: {len(test_dirs)} test directories")
        for test_dir in test_dirs:
            rel = test_dir.relative_to(SOC_TEST_DIR / soc)
            cases.append({
                "soc": soc,
                "test_dir": test_dir,
                "rel": str(rel).replace("\\", "/"),
                "target": read_target(test_dir / "Makefile"),
            })

    # 同一用例排在一起，多个 worker 就会并行编译同一 ctest 的不同 SoC
    cases.sort(key=lambda c: (c["rel"].lower(), c["soc"]))

    tasks = []
    for case in cases:
        for download in downloads:
            task = dict(case)
            task["download"] = download
            task["log_path"] = (run_dir / case["soc"]
                                / Path(case["rel"]) / f"{download}.log")
            tasks.append(task)
    return tasks


def cmd_build(args, mode: str) -> int:
    global LOG_ROOT
    if args.log_dir:
        LOG_ROOT = Path(args.log_dir).resolve()

    socs = discover_socs()
    if not socs:
        print(f"ERROR: no SoC found under {SOC_TEST_DIR}")
        return 2

    if args.soc:
        requested = [s.strip() for s in args.soc.split(",") if s.strip()]
        unknown = [s for s in requested if s not in socs]
        if unknown:
            print(f"ERROR: unknown SoC {', '.join(unknown)}; valid: {', '.join(socs)}")
            return 2
        socs = requested

    ips = None
    if mode == "ip":
        ips, unknown_ips = resolve_ips(args.names, socs)
        if unknown_ips:
            print(f"ERROR: unknown peripheral {', '.join(unknown_ips)}")
            print(f"       example: {', '.join(discover_ips(socs[0])[:12])}")
            return 2
        if not ips:
            print("ERROR: no peripheral given")
            return 2

    downloads = []
    for soc in socs:
        for mode_name in discover_downloads(soc):
            if mode_name not in downloads:
                downloads.append(mode_name)
    if args.download is None:
        # 默认只编译 ilm，全模式编译太慢；--download all 可恢复全模式
        if "ilm" in downloads:
            downloads = ["ilm"]
    else:
        wanted = [d.strip() for d in args.download.split(",") if d.strip()]
        if not any(w.lower() == "all" for w in wanted):
            lookup = {d.lower(): d for d in downloads}
            picked, unknown = [], []
            for item in wanted:
                real = lookup.get(item.lower())
                if not real:
                    unknown.append(item)
                elif real not in picked:
                    picked.append(real)
            if unknown:
                print(f"ERROR: unknown DOWNLOAD {', '.join(unknown)}; "
                      f"valid: {', '.join(downloads + ['all'])}")
                return 2
            downloads = picked

    tag = datetime.now().strftime("%Y%m%d_%H%M%S")
    run_dir = LOG_ROOT / f"build_{tag}"
    log = Log(LOG_ROOT / f"build_{tag}.log")

    log("=" * 78)
    if mode == "ip":
        log(f"BUILD peripheral: {', '.join(ips)}")
    else:
        log("BUILD all test cases")
    log(f"SDK root : {SDK_ROOT}")
    log(f"SoC      : {', '.join(socs)}")
    log(f"DOWNLOAD : {', '.join(downloads)}")
    log("=" * 78)
    log("")

    tasks = collect_tasks(socs, ips, downloads, args.sample, args.seed, run_dir)
    if not tasks:
        log("No task found.")
        log.close()
        return 2

    log(f"Total task: {len(tasks)}")
    log("")

    if args.dry_run:
        for t in tasks:
            log(f"  [{t['soc']}] {t['rel']} ({t['download']}) -> {t['target']}.elf")
        log("")
        log("dry-run, nothing executed")
        log.close()
        return 0

    log_lock = threading.Lock()
    # 同一 SoC 的用例共享 SoC/<soc>/Common/Source/Drivers/*.o，必须串行，
    # 否则两个用例同时 make clean/编译会互相删除对方的 .o 导致链接失败。
    soc_locks = {soc: threading.Lock() for soc in socs}
    results: list[dict] = []
    done = 0
    started = time.time()

    def run_task(task: dict):
        nonlocal done
        with soc_locks[task["soc"]]:
            res = build_one(task, args.make_jobs, args.verbose, log)
        with log_lock:
            results.append(res)
            done += 1
            elapsed = time.time() - started
            rate = done / elapsed if elapsed > 0 else 0
            eta = (len(tasks) - done) / rate if rate > 0 else 0
            pct = done * 100.0 / len(tasks)
            log(f"[{pct:5.1f}%] {done}/{len(tasks)} "
                f"ETA {human_time(eta):>6} | {res['soc']} {res['rel']} "
                f"({res['download']}) -> {res['status']} "
                f"{res['duration']:.1f}s")
            if res["status"] != "PASS":
                log(f"        build log: {res['log_path']}")

    workers = args.jobs if args.jobs > 0 else max(1, len(socs))
    workers = max(1, min(workers, len(tasks)))
    log(f"Start, make -j{args.make_jobs}, {workers} worker(s) on "
        f"{len(tasks)} task(s); same SoC serialized (shared .o)")
    log("")
    if workers == 1:
        for task in tasks:
            run_task(task)
    else:
        with ThreadPoolExecutor(max_workers=workers) as pool:
            list(pool.map(run_task, tasks))

    elapsed = time.time() - started
    stat = {"PASS": 0, "FAIL": 0, "TIMEOUT": 0, "ERROR": 0}
    per_soc: dict[str, dict[str, int]] = {}
    for res in results:
        stat[res["status"]] = stat.get(res["status"], 0) + 1
        slot = per_soc.setdefault(res["soc"], {"PASS": 0, "FAIL": 0,
                                              "TIMEOUT": 0, "ERROR": 0})
        slot[res["status"]] = slot.get(res["status"], 0) + 1

    log("")
    log("=" * 78)
    log("BUILD SUMMARY")
    log("=" * 78)
    for soc in socs:
        slot = per_soc.get(soc)
        if not slot:
            continue
        log(f"  {soc}: PASS={slot['PASS']} FAIL={slot['FAIL']} "
            f"TIMEOUT={slot['TIMEOUT']} ERROR={slot['ERROR']}")
    log(f"  TOTAL: PASS={stat['PASS']} FAIL={stat['FAIL']} "
        f"TIMEOUT={stat['TIMEOUT']} ERROR={stat['ERROR']}")
    log(f"  elapsed: {human_time(elapsed)}")
    if stat["FAIL"] or stat["TIMEOUT"] or stat["ERROR"]:
        log("  failed cases:")
        for res in results:
            if res["status"] != "PASS":
                log(f"    {res['soc']} {res['rel']} ({res['download']}) "
                    f"-> {res['status']}")
    log(f"  log: {LOG_ROOT / f'build_{tag}.log'}")
    log(f"  task log: {run_dir}")

    log.close()
    return 0 if not (stat["FAIL"] or stat["TIMEOUT"] or stat["ERROR"]) else 1


def cmd_clean(args) -> int:
    global LOG_ROOT
    if args.log_dir:
        LOG_ROOT = Path(args.log_dir).resolve()

    socs = discover_socs()
    if args.soc:
        requested = [s.strip() for s in args.soc.split(",") if s.strip()]
        unknown = [s for s in requested if s not in socs]
        if unknown:
            print(f"ERROR: unknown SoC {', '.join(unknown)}")
            return 2
        socs = requested

    ips = None
    if args.ip:
        ips, unknown_ips = resolve_ips(
            [s.strip() for s in args.ip.split(",") if s.strip()], socs)
        if not ips:
            print(f"ERROR: unknown peripheral {', '.join(unknown_ips or [])}")
            return 2

    tag = datetime.now().strftime("%Y%m%d_%H%M%S")
    log = Log(LOG_ROOT / f"clean_{tag}.log")
    log("=" * 78)
    log("CLEAN build artifacts")
    log(f"SoC: {', '.join(socs)}" + (f"  IP: {', '.join(ips)}" if ips else ""))
    log("=" * 78)
    log("")

    roots = []
    for soc in socs:
        soc_path = SOC_TEST_DIR / soc
        if not soc_path.is_dir():
            continue
        if ips:
            for ip in ips:
                ip_path = soc_path / ip
                if ip_path.is_dir():
                    roots.append(ip_path)
                else:
                    log(f"  [SKIP] {soc}/{ip} not found")
        else:
            roots.append(soc_path)
        if ips:
            continue
        soc_build = SOC_DIR / soc
        if soc_build.is_dir():
            roots.append(soc_build)

    total = 0
    touched = 0
    for root in roots:
        count = 0
        for pattern in ARTIFACT_PATTERNS:
            for f in root.rglob(pattern):
                if not f.is_file():
                    continue
                count += 1
                if not args.dry_run:
                    try:
                        f.unlink()
                    except OSError:
                        count -= 1
        if count:
            touched += 1
            log(f"  {root.relative_to(SDK_ROOT)}: {count} file(s)")
        total += count

    for legacy_name in ("build_ctest_logs", "build_ctest_status", "build_ctest_locks"):
        legacy = SCRIPT_DIR / legacy_name
        if legacy.is_dir():
            if not args.dry_run:
                shutil.rmtree(str(legacy), ignore_errors=True)
            log(f"  removed legacy directory {legacy_name}")

    if args.purge_logs and LOG_ROOT.is_dir():
        n_log = sum(1 for _ in LOG_ROOT.rglob("*") if _.is_file())
        if not args.dry_run:
            shutil.rmtree(str(LOG_ROOT), ignore_errors=True)
        log(f"  removed log directory ({n_log} file(s))")
        total += n_log

    log("")
    log(f"Total: {total} file(s) in {touched} director{'y' if touched == 1 else 'ies'}"
        + (" (dry-run)" if args.dry_run else ""))
    log.close()
    print(f"log: {LOG_ROOT / f'clean_{tag}.log'}")
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="build_sdk.py",
        description="Compile or clean all SoC SDK test cases")
    sub = parser.add_subparsers(dest="cmd")

    def add_common(p, with_build_opts=True):
        p.add_argument("--soc", help="SoC list, comma separated, default all")
        p.add_argument("--log-dir", default=None,
                       help="log directory, default ./log next to this script")
        p.add_argument("--dry-run", action="store_true",
                       help="only print what would be done")
        if with_build_opts:
            p.add_argument("--download", default=None,
                           help="DOWNLOAD list, comma separated, default ilm "
                                "(fastest), use 'all' for every mode")
            p.add_argument("--jobs", "-j", type=int, default=0,
                           help="parallel compile jobs, 0 = one per SoC, "
                                "1 = serial (default 0)")
            p.add_argument("--make-jobs", "-J", type=int, default=1,
                           help="value of make -j for one test case (default 1)")
            p.add_argument("--sample", "-n", type=int, default=0,
                           help="build at most N random cases per peripheral (0 = all)")
            p.add_argument("--seed", type=int, default=None,
                           help="random seed used by --sample")
            p.add_argument("--verbose", "-v", action="store_true",
                           help="print each task before it starts")

    p_all = sub.add_parser("all", help="build every test case of every SoC")
    add_common(p_all)

    p_ip = sub.add_parser("ip", help="build one peripheral on every SoC")
    p_ip.add_argument("names", nargs="+", help="peripheral name, e.g. PCRC")
    add_common(p_ip)

    p_clean = sub.add_parser("clean", help="remove build artifacts")
    add_common(p_clean, with_build_opts=False)
    p_clean.add_argument("--ip", help="only clean this peripheral")
    p_clean.add_argument("--purge-logs", action="store_true",
                         help="also remove the log directory")

    return parser


def main(argv: list[str] | None = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    if not args.cmd:
        parser.print_help()
        return 2
    if args.cmd == "clean":
        return cmd_clean(args)
    return cmd_build(args, args.cmd)


if __name__ == "__main__":
    sys.exit(main())
