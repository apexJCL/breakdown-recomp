#!/usr/bin/env python3
"""Tests for the fov mod's degree to game-angle conversion (src/fov_mod.c,
openspec change fov-mod): fov_units() is compiled from the source as it
stands, so the values checked are the ones the game gets.

  python3 scripts/test_fov_mod.py
  python3 -m pytest scripts/test_fov_mod.py

Exit 0 when every test passes. Skipped (exit 0) with no C compiler.
"""

import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src", "fov_mod.c")

STOCK = 0x2E38

# (degrees on screen, display aspect, game angle): the 16-bit binary angle
# (0x10000 = 360 degrees) the camera gets. Hor+ shows the game's
# horizontal FOV across the 4:3 middle of the picture.
CASES = (
    (90.0, 16 / 10, 0x389D),
    (110.0, 16 / 10, 0x470E),
    (90.0, 4 / 3, 0x4000),
    # The game's own 65 at 4:3 is 11832.9 units: stock, not 0x2E39.
    (65.0, 4 / 3, STOCK),
    # Narrower than stock on screen keeps stock.
    (70.0, 16 / 10, STOCK),
)


def compiler():
    return shutil.which(os.environ.get("CC", "cc")) or shutil.which("gcc") or shutil.which("clang")


def harness():
    with open(SRC, encoding="utf-8") as f:
        text = f.read()
    defines = [
        m.group(0) for m in re.finditer(r"^#define (CAM_FOV_STOCK|ANGLE_UNITS|PI)\b.*$", text, re.M)
    ]
    body = re.search(r"^static uint32_t fov_units\(.*?^\}\n", text, re.M | re.S)
    assert len(defines) == 3 and body, "fov_units() or its constants not found in src/fov_mod.c"
    return "\n".join(
        [
            "#include <math.h>",
            "#include <stdint.h>",
            "#include <stdio.h>",
            "#include <stdlib.h>",
            *defines,
            body.group(0),
            "int main(int argc, char **argv) {",
            "    for (int i = 1; i + 1 < argc; i += 2)",
            '        printf("%u\\n", (unsigned)fov_units(atof(argv[i]), atof(argv[i + 1])));',
            "    return 0;",
            "}",
        ]
    )


def run_cases():
    cc = compiler()
    if not cc:
        return None
    with tempfile.TemporaryDirectory() as tmp:
        c = os.path.join(tmp, "fov.c")
        exe = os.path.join(tmp, "fov")
        with open(c, "w", encoding="utf-8") as f:
            f.write(harness())
        subprocess.run([cc, "-std=c11", "-O1", "-o", exe, c, "-lm"], check=True)
        args = [v for deg, aspect, _ in CASES for v in (repr(deg), repr(aspect))]
        out = subprocess.run([exe, *args], check=True, capture_output=True, text=True).stdout
    return [int(v) for v in out.split()]


def test_reference_angles():
    got = run_cases()
    if got is None:
        try:
            import pytest

            pytest.skip("no C compiler")
        except ImportError:
            print("skip: no C compiler")
            return
    for (deg, aspect, want), have in zip(CASES, got):
        assert have == want, "%g deg at %.4f: 0x%04X, want 0x%04X" % (deg, aspect, have, want)


if __name__ == "__main__":
    fails = 0
    for name, fn in sorted(globals().items()):
        if name.startswith("test_") and callable(fn):
            try:
                fn()
                print("ok  ", name)
            except AssertionError as e:
                fails += 1
                print("FAIL", name, e)
    sys.exit(1 if fails else 0)
