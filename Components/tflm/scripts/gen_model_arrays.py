#!/usr/bin/env python3
"""Generate C/C++ model array files from .tflite models for TFLM examples.

The generated .cc files are intentionally not stored in git (see
Components/tflm/.gitignore), so they must be generated before building the
corresponding examples:

  - examples/resnet50v2/src/resnet50_v2_224_int8.cc
      from examples/resnet50v2/pretrained_models/resnet50_v2_224_int8.tflite
  - examples/tiny_yolo_v2/src/tiny_yolo_v2_224_int8.cc
      from examples/tiny_yolo_v2/pretrained_models/coco_2017_person/tiny_yolo_v2_224_int8.tflite

The conversion uses the Linux `xxd -i` tool, which produces the same array
symbol names the example headers expect (the symbol name is derived from the
relative path passed to xxd):

  xxd -i ../pretrained_models/resnet50_v2_224_int8.tflite \
      > resnet50_v2_224_int8.cc

The script checks that xxd exists first and reports the exact command it runs
for each model.
"""

import argparse
import os
import shutil
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
TFLM_DIR = os.path.dirname(SCRIPT_DIR)

# (source .tflite path, output .cc path), both relative to Components/tflm
MODEL_ARRAYS = [
    (
        "examples/resnet50v2/pretrained_models/resnet50_v2_224_int8.tflite",
        "examples/resnet50v2/src/resnet50_v2_224_int8.cc",
    ),
    (
        "examples/tiny_yolo_v2/pretrained_models/coco_2017_person/tiny_yolo_v2_224_int8.tflite",
        "examples/tiny_yolo_v2/src/tiny_yolo_v2_224_int8.cc",
    ),
]


def check_xxd():
    xxd = shutil.which("xxd")
    if xxd is None:
        print("ERROR: xxd not found in PATH")
        print("Please install vim-common (Debian/Ubuntu) or vim (RHEL/Fedora),")
        print("which provides the xxd tool used to convert .tflite to C arrays.")
        return None
    return xxd


def main():
    parser = argparse.ArgumentParser(
        description="Generate C model array .cc files from .tflite models"
    )
    parser.add_argument(
        "--force",
        action="store_true",
        help="Regenerate output files even if they already exist",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Only print the commands that would be run",
    )
    args = parser.parse_args()

    xxd = check_xxd()
    if xxd is None:
        return 1

    rc = 0
    for model_rel, out_rel in MODEL_ARRAYS:
        model = os.path.join(TFLM_DIR, model_rel)
        out = os.path.join(TFLM_DIR, out_rel)
        out_dir = os.path.dirname(out)
        # The generated symbol name depends on the relative path passed to xxd,
        # so always run xxd from the output src directory with the relative
        # path matching the header's expected symbol name.
        rel_model = os.path.relpath(model, out_dir)
        cmd = [xxd, "-i", rel_model]
        cmd_str = "xxd -i %s > %s" % (rel_model, os.path.basename(out))

        if not os.path.isfile(model):
            print("ERROR: model file not found: %s" % model)
            rc = 1
            continue

        if os.path.isfile(out) and not args.force:
            print("Skip %s (already exists, use --force to regenerate)" % out_rel)
            continue

        print("Generate %s from %s" % (out_rel, model_rel))
        print("  cd %s && %s" % (out_dir, cmd_str))
        if args.dry_run:
            continue

        with open(out, "wb") as f:
            proc = subprocess.run(cmd, cwd=out_dir, stdout=f, stderr=subprocess.PIPE)
        if proc.returncode != 0:
            print("ERROR: %s failed: %s" % (" ".join(cmd), proc.stderr.decode(errors="ignore")))
            rc = 1
            continue
        size = os.path.getsize(out)
        print("  -> %s (%d bytes)" % (out_rel, size))

    return rc


if __name__ == "__main__":
    sys.exit(main())
