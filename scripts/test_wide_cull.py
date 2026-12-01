#!/usr/bin/env python3
"""Tests for the hor+ side cull factor (src/wide_cull.c, openspec change
horplus-cull) and the view test's widened angles (openspec change
wide-view-cull): wide_cull_scale() and wide_view_args() are compiled from
the source as it stands, so the values checked are the ones the wrappers
use.

  python3 scripts/test_wide_cull.py
  python3 -m pytest scripts/test_wide_cull.py

Exit 0 when every test passes. Skipped (exit 0) with no C compiler.
"""

import math
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src", "wide_cull.c")

# (aspect w, aspect h, factor): (4/3)/A for the projection's x column, 0
# where hor+ is off (stock 0:0, 4:3 or narrower).
CASES = (
    (0, 0, 0.0),
    (4, 3, 0.0),
    (5, 4, 0.0),
    (16, 10, 0.833333),
    (16, 9, 0.75),
    (21, 9, 0.571429),
)


# The game's view test arguments (sub_00021F90 -> sub_00024880).
GAME_FOV = 65.0
GAME_ASPECT = 4.0 / 3.0
STOCK_HALF = 0x2E38 * math.pi / 65536.0  # the slot's stock FOV, halved
SLOT_DEFAULT = struct.unpack("<f", bytes.fromhex("d83ba63f"))[0]  # 0x3FA63BD8, 1.2987


def fov_mod_half(deg, aspect):
    """Half the game angle fov_mod.c sets to show deg across aspect."""
    return math.atan(math.tan(math.radians(deg) / 2.0) * (4.0 / 3.0) / aspect)


# (label, slot half-angle, slot aspect, hor+ width A/(4/3)).
VIEW_CASES = (
    ("4:3 stock", STOCK_HALF, GAME_ASPECT, 1.0),
    ("16:10 stock", STOCK_HALF, GAME_ASPECT, 1.2),
    ("16:9 stock", STOCK_HALF, GAME_ASPECT, (16 / 9) / (4 / 3)),
    ("16:10 fov 90", fov_mod_half(90.0, 1.6), GAME_ASPECT, 1.2),
    ("4:3 fov 90", fov_mod_half(90.0, 4.0 / 3.0), GAME_ASPECT, 1.0),
    ("16:10 stock, default slot", STOCK_HALF, SLOT_DEFAULT, 1.2),
    ("16:10 fov 90, default slot", fov_mod_half(90.0, 1.6), SLOT_DEFAULT, 1.2),
    ("4:3 narrow slot", STOCK_HALF * 0.8, GAME_ASPECT, 1.0),
)


def f32(v):
    return struct.unpack("<f", struct.pack("<f", v))[0]


def drawn_halves(half, slot_aspect, wide):
    """The half-angles on screen, in degrees: hor+ widens the side only."""
    side = math.degrees(math.atan(math.tan(half) * wide))
    top = math.degrees(math.atan(math.tan(half) / slot_aspect))
    return side, top


def plane_halves(f, a):
    """The half-angles sub_00024880 builds its planes from: fov/2 at the
    side, fov/2/aspect at the top (linear in degrees, as the game does)."""
    return f / 2.0, f / 2.0 / a


def compiler():
    return shutil.which(os.environ.get("CC", "cc")) or shutil.which("gcc") or shutil.which("clang")


def harness():
    with open(SRC, encoding="utf-8") as f:
        text = f.read()
    body = re.search(r"^static float wide_cull_scale\(.*?^\}\n", text, re.M | re.S)
    assert body, "wide_cull_scale() not found in src/wide_cull.c"
    return "\n".join(
        [
            "#include <stdio.h>",
            "#include <stdlib.h>",
            body.group(0),
            "int main(int argc, char **argv) {",
            "    for (int i = 1; i + 1 < argc; i += 2)",
            '        printf("%.6f\\n", wide_cull_scale((unsigned)atoi(argv[i]), (unsigned)atoi(argv[i + 1])));',
            "    return 0;",
            "}",
            "",
        ]
    )


def view_harness():
    with open(SRC, encoding="utf-8") as f:
        text = f.read()
    body = re.search(r"^static void wide_view_args\(.*?^\}\n", text, re.M | re.S)
    assert body, "wide_view_args() not found in src/wide_cull.c"
    return "\n".join(
        [
            "#include <math.h>",
            "#include <stdio.h>",
            "#include <stdlib.h>",
            body.group(0),
            "int main(int argc, char **argv) {",
            "    for (int i = 1; i + 2 < argc; i += 3) {",
            "        float f, a;",
            "        wide_view_args(65.0, (float)(4.0 / 3.0), atof(argv[i]), atof(argv[i + 1]),",
            "                       atof(argv[i + 2]), &f, &a);",
            '        printf("%a %a\\n", f, a);',
            "    }",
            "    return 0;",
            "}",
            "",
        ]
    )


def run_view_cases():
    cc = compiler()
    if not cc:
        return None
    with tempfile.TemporaryDirectory() as tmp:
        c = os.path.join(tmp, "v.c")
        exe = os.path.join(tmp, "v")
        with open(c, "w", encoding="utf-8") as f:
            f.write(view_harness())
        subprocess.run([cc, "-std=c11", "-Wall", "-Werror", "-o", exe, c, "-lm"], check=True)
        args = [repr(v) for _, h, a, w in VIEW_CASES for v in (h, a, w)]
        out = subprocess.run([exe, *args], check=True, capture_output=True, text=True).stdout
    vals = [float.fromhex(x) for x in out.split()]
    return list(zip(vals[0::2], vals[1::2], strict=True))


def run_cases():
    cc = compiler()
    if not cc:
        return None
    with tempfile.TemporaryDirectory() as tmp:
        c = os.path.join(tmp, "t.c")
        exe = os.path.join(tmp, "t")
        with open(c, "w", encoding="utf-8") as f:
            f.write(harness())
        subprocess.run([cc, "-std=c11", "-Wall", "-Werror", "-o", exe, c], check=True)
        args = [str(v) for w, h, _ in CASES for v in (w, h)]
        out = subprocess.run([exe, *args], check=True, capture_output=True, text=True).stdout
    return [float(x) for x in out.split()]


def test_factors():
    got = run_cases()
    if got is None:
        import pytest

        pytest.skip("no C compiler")
    for (w, h, want), g in zip(CASES, got, strict=True):
        assert abs(g - want) < 1e-5, f"{w}:{h}: {g} != {want}"


def view_results():
    got = run_view_cases()
    if got is None:
        import pytest

        pytest.skip("no C compiler")
    return got


def test_view_args_cover_what_is_drawn():
    # The planes the test builds bound the drawn view at the side and the
    # top, and never fall inside the game's own.
    game_side, game_top = plane_halves(GAME_FOV, f32(GAME_ASPECT))
    for (label, half, aspect, wide), (f, a) in zip(VIEW_CASES, view_results(), strict=True):
        side, top = plane_halves(f, a)
        drawn_side, drawn_top = drawn_halves(half, aspect, wide)
        assert abs(side - max(game_side, drawn_side)) < 1e-4, f"{label}: side {side}"
        assert abs(top - max(game_top, drawn_top)) < 1e-4, f"{label}: top {top}"


def test_view_args_pass_through_when_not_wider():
    # Nothing wider is drawn: the game's own arguments, to the bit.
    f, a = view_results()[-1]
    assert f == GAME_FOV and a == f32(GAME_ASPECT)


def test_view_args_fov90_wide():
    # The user's Deck: 16:10, fov mod 90: 90 degrees across, and the top
    # follows the drawn vertical (about 32.7 degrees at the default slot).
    got = view_results()
    f, _ = got[3]
    assert abs(f - 90.0) < 0.01
    f, a = got[6]
    assert abs(f - 90.0) < 0.01
    assert (
        abs(plane_halves(f, a)[1] - drawn_halves(fov_mod_half(90.0, 1.6), SLOT_DEFAULT, 1.2)[1])
        < 1e-4
    )


def test_view_args_default_slot_top():
    # At the game's default slot aspect (1.2987) the drawn top (about 26.1
    # degrees) is past the game's linear 24.375: it widens with hor+ on.
    f, a = view_results()[5]
    assert plane_halves(f, a)[1] > 26.0


if __name__ == "__main__":
    got = run_cases()
    if got is None:
        print("skipped: no C compiler")
        sys.exit(0)
    bad = [
        (w, h, want, g) for (w, h, want), g in zip(CASES, got, strict=True) if abs(g - want) >= 1e-5
    ]
    for b in bad:
        print("FAIL %d:%d: want %f got %f" % (b[0], b[1], b[2], b[3]))
    print("ok" if not bad else "%d failed" % len(bad))
    sys.exit(1 if bad else 0)
