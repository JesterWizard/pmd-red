"""The runtime debug-boot config (make DEBUG_BOOT_RUNTIME=1, include/debug_boot.h).

The regression suite used to rebuild a test ROM for every DEBUG_BOOT_* define.
A DEBUG_BOOT_RUNTIME ROM reads gDebugBootConfig instead; the harness writes it
into EWRAM before New Game. This module turns a run's make-style variables
into that config, resolving event names through include/constants/script_id.h.
"""

import re
import struct
from pathlib import Path

from game import ROOT, load_enum_block

MAGIC = 0x534B5944  # "SKYD" (include/debug_boot.h)
WORDS = 8            # sizeof(DebugBootConfig) / 4


def _headers():
    for base in ("include", "include/constants", "include/data"):
        yield from sorted((ROOT / base).glob("*.h"))


def script_ids():
    """EVENT_* (and any alias) -> ScriptID value."""
    ids = load_enum_block("include/constants/script_id.h", "ScriptID")
    aliases = {}
    for header in _headers():
        text = header.read_text(errors="replace")
        for m in re.finditer(r"^#define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*$", text, re.M):
            aliases.setdefault(m.group(1), m.group(2))
    return ids, aliases


def resolve_event(name):
    ids, aliases = script_ids()
    seen = set()
    while name not in ids:
        if name in seen or name not in aliases:
            raise KeyError(f"unknown DEBUG_BOOT_EVENT {name!r} (not in ScriptID or an alias)")
        seen.add(name)
        name = aliases[name]
    return ids[name]


def variables(vars):
    """['DEBUG_BOOT_EVENT=X', ...] -> {'DEBUG_BOOT_EVENT': 'X', ...}."""
    out = {}
    for var in vars:
        key, _, value = var.partition("=")
        out[key] = value
    return out


def parse(vars):
    """A run's make variables -> a DebugBootConfig dict (None when no event)."""
    v = variables(vars)
    if "DEBUG_BOOT_EVENT" not in v:
        return None
    cfg = {
        "magic": MAGIC,
        "event": resolve_event(v["DEBUG_BOOT_EVENT"]),
        "floor": int(v.get("DEBUG_BOOT_FLOOR", "0") or 0),
        "seed": int(v.get("DEBUG_BOOT_SEED", "0") or 0),
        "level": int(v.get("DEBUG_BOOT_LEVEL", "0") or 0),
        "scenario_major": -1,
        "scenario_num": -1,
    }
    scenario = v.get("DEBUG_BOOT_SCENARIO", "").strip()
    if scenario:
        major, _, num = scenario.partition(",")
        cfg["scenario_major"], cfg["scenario_num"] = int(major), int(num or 0)
    elif v.get("DEBUG_BOOT_EVENT") == "SKY_FREE_ROAM_DEBUG_EVENT":
        # The free-roam debug event's own default (documented in
        # src/data/ground/sky/sky_ch6b_events.h): the crossroads at (8, 7).
        cfg["scenario_major"], cfg["scenario_num"] = 8, 7
    return cfg


def pack(cfg):
    """The 8 words the harness writes to gDebugBootConfig."""
    return struct.pack(
        "<8I",
        cfg["magic"] & 0xFFFFFFFF,
        cfg["event"] & 0xFFFFFFFF,
        cfg["floor"] & 0xFFFFFFFF,
        cfg["seed"] & 0xFFFFFFFF,
        cfg["level"] & 0xFFFFFFFF,
        cfg["scenario_major"] & 0xFFFFFFFF,
        cfg["scenario_num"] & 0xFFFFFFFF,
        0,
    )


def write(emu, syms, cfg):
    """Write cfg into gDebugBootConfig after the game's EWRAM init (frame 500).

    The debug boot reads it at New Game (frame ~900+)."""
    if cfg is None:
        return
    if "gDebugBootConfig" not in syms:
        raise KeyError("this ROM has no gDebugBootConfig (build it with DEBUG_BOOT_RUNTIME=1)")
    emu.write(syms["gDebugBootConfig"], pack(cfg))
