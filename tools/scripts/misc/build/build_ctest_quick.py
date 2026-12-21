#!/usr/bin/env python3
"""Build a small random sample of the test cases, one or two per peripheral.

Kept for compatibility, it is the same as `build_sdk.py all --sample 2`.
Use `build_sdk.py` for new work.
"""

import sys

from build_sdk import main

DEFAULT_SAMPLE = "2"


def _forward_args(argv: list[str]) -> list[str]:
    """Translate the old sampling option to the new one."""
    out = []
    skip = False
    for i, arg in enumerate(argv):
        if skip:
            skip = False
            continue
        if arg in ("-n", "--max-per-peripheral", "--sample"):
            out.extend(["--sample", argv[i + 1] if i + 1 < len(argv) else DEFAULT_SAMPLE])
            skip = True
            continue
        if arg.startswith("--max-per-peripheral=") or arg.startswith("--sample="):
            out.append("--sample=" + arg.split("=", 1)[1])
            continue
        out.append(arg)
    return out


if __name__ == "__main__":
    args = _forward_args(sys.argv[1:])
    if not any(a == "--sample" or a.startswith("--sample=") for a in args):
        args = ["--sample", DEFAULT_SAMPLE] + args
    sys.exit(main(["all"] + args))
