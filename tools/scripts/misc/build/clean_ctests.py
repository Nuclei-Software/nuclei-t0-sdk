#!/usr/bin/env python3
"""Remove build artifacts and logs, e.g. before pushing to git.

Kept for compatibility, it is the same as `build_sdk.py clean --purge-logs`.
"""

import sys

from build_sdk import main


if __name__ == "__main__":
    sys.exit(main(["clean", "--purge-logs"] + sys.argv[1:]))
