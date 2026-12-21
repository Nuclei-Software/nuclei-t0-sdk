#!/usr/bin/env python3
"""Build every test case of every SoC.

Kept for compatibility, it is the same as `build_sdk.py all`.
Use `build_sdk.py` for new work.
"""

import sys

from build_sdk import main


if __name__ == "__main__":
    sys.exit(main(["all"] + sys.argv[1:]))
