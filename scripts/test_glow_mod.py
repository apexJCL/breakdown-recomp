#!/usr/bin/env python3
"""Tests for the glow mod's wiring (src/glow_mod.c, openspec change
glow-filter-mod): the functions it hooks have hook slots that a skip leaves
balanced (the right ret_pop, no float return), and its env keys have rows in the game's
env table and in docs/env.md.

  python3 scripts/test_glow_mod.py
  python3 -m pytest scripts/test_glow_mod.py
"""

import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def read(*path):
    with open(os.path.join(ROOT, *path), encoding="utf-8") as f:
        return f.read()


def mod_vas():
    text = read("src", "glow_mod.c")
    return sorted(
        int(v, 16) for v in re.findall(r"^#define \w+_VA\s+(0x[0-9A-Fa-f]+)u", text, re.M)
    )


def mod_env_keys():
    return sorted(set(re.findall(r'"(RECOMP_GLOW_[A-Z_]+)"', read("src", "glow_mod.c"))))


def test_mod_hooks_the_filter_and_light_composite():
    assert mod_vas() == [0x00180680, 0x001826A0]


def test_hooked_functions_have_slots():
    toml = re.search(r"^hook_functions\s*=\s*\[(.*?)\]", read("game.toml"), re.M | re.S)
    assert toml, "no [mods] hook_functions in game.toml"
    listed = {int(v, 16) for v in re.findall(r'"(0x[0-9A-Fa-f]+)"', toml.group(1))}
    resolved = {
        int(v, 16)
        for v in json.loads(read("config", "hook_functions.json"))["mods"]["hook_functions"]
    }
    for va in mod_vas():
        assert va in listed, f"0x{va:08X} not in game.toml [mods] hook_functions"
        assert va in resolved, f"0x{va:08X} not in config/hook_functions.json (rerun analyze)"


# The filter pass is cdecl; the composite is a thiscall that pops its two
# pushed arguments (ret 8), which the skip must pop too.
RET_POP = {0x00180680: 0, 0x001826A0: 8}


def test_hooked_functions_skip_balanced():
    # A skip pops only the return address plus the slot's ret_pop, and
    # pushes no x87 result: a wrong ret_pop unbalances the caller's stack,
    # and a float return the skip never makes leaves the FPU stack short.
    toml = re.search(r"^no_st0\s*=\s*\[(.*?)\]", read("game.toml"), re.M | re.S)
    assert toml, "no [mods] no_st0 in game.toml"
    listed = {int(v, 16) for v in re.findall(r'"(0x[0-9A-Fa-f]+)"', toml.group(1))}
    hooks = json.loads(read("config", "hook_functions.json"))
    resolved = {int(v, 16) for v in hooks["mods"]["no_st0"]}
    funcs = {int(f["va"], 16): f for f in hooks["functions"]}
    for va in mod_vas():
        assert va in listed, f"0x{va:08X} not in game.toml [mods] no_st0"
        assert va in resolved, f"0x{va:08X} not in config/hook_functions.json mods.no_st0"
        assert va in funcs, f"0x{va:08X} has no functions[] entry (rerun analyze)"
        assert funcs[va]["ret_pop"] == RET_POP[va], (
            f"0x{va:08X}: ret_pop {funcs[va]['ret_pop']}, expected {RET_POP[va]}"
        )
        assert funcs[va]["x87"] is False, f"0x{va:08X} slot returns a float"


def test_env_keys_documented():
    keys = mod_env_keys()
    assert keys == ["RECOMP_GLOW_MOD", "RECOMP_GLOW_MOD_LIGHT"]
    table = read("src", "env", "recomp_env_game.h")
    doc = read("docs", "env.md")
    for key in keys:
        assert f'"{key}"' in table, f"{key} has no row in src/env/recomp_env_game.h"
        assert f"| `{key}` |" in doc, f"{key} has no row in docs/env.md"


if __name__ == "__main__":
    failed = 0
    for name, fn in sorted(globals().items()):
        if name.startswith("test_") and callable(fn):
            try:
                fn()
                print(f"ok   {name}")
            except AssertionError as e:
                failed += 1
                print(f"FAIL {name}: {e}")
    sys.exit(1 if failed else 0)
