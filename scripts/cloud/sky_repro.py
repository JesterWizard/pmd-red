#!/usr/bin/env python3
"""Headless repro driver: boot a ROM, poke memory, press keys, save PNGs.

A faster, scriptable cousin of build/tools/mgba_shot for the test loop: it can
load a savestate, poke symbols (a job slot, gDungeon fields, a Pokemon's HP),
and use the runtime debug boot (make DEBUG_BOOT_RUNTIME=1). See
documentation/cloud_sessions.md, "Fast loop".

  # Beach Cave B1F from the runtime debug ROM (write gDebugBootConfig at
  # frame 500), five screenshots along the way:
  sky_repro.py --boot-event EVENT_DIVIDE --press 600:START \\
      --press 900:A --press 1200:A --press 1500:A --press 1800:A \\
      --frames 19000 --shot 19000 --out build/shots

  # From a savestate: --frames and --shot count frames after the load.
  sky_repro.py --load-state build/sky_tests/states/<rom>-<hash>/beach_b1f.state \\
      --frames 200 --shot 200

  # Poke a symbol (a job slot, gDungeon fields, a Pokemon's HP) at a frame:
  sky_repro.py --write gDungeon+0x678=02@18000 ...

Options:
  --rom PATH / --elf PATH       (default pmd_red.gba / pmd_red.elf)
  --tool PATH                   (default build/tools/mgba_rpc)
  --boot-event NAME             write the runtime debug boot config at frame 500
  --boot-floor N / --boot-seed N / --boot-level N / --boot-scenario M,S
  --press FRAME:KEYS[:DUR]      hold KEYS (A+B+..., default 6 frames) from FRAME
  --write ADDR_OR_SYM[+OFF]=HEX[@FRAME]   poke bytes (default frame 1)
  --load-state PATH             resume from a savestate
  --save-state PATH             save one at --save-frame (default --frames)
  --save-frame N
  --frames N                    last frame to emulate
  --shot FRAME                  capture a PNG (repeatable)
  --out DIR                     (default $PMD_RED_ARTIFACTS/repro, i.e. /tmp/pmd-red/repro)
"""

import argparse
import os
import sys
import tempfile

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "scripts", "cloud", "sky_regression"))
ARTIFACTS = os.environ.get("PMD_RED_ARTIFACTS", os.path.join(tempfile.gettempdir(), "pmd-red"))

import boot  # noqa: E402
from emu import KEYS, Emu, keymask  # noqa: E402
from game import load_symbols  # noqa: E402


def parse_press(text):
    frame, keys, *rest = text.split(":")
    return int(frame), keys, int(rest[0]) if rest else 6


def parse_write(text, syms):
    target, _, value = text.partition("=")
    frame = 1
    if "@" in value:
        value, _, f = value.partition("@")
        frame = int(f)
    if "+" in target:
        sym, _, off = target.partition("+")
        addr = syms[sym] + int(off, 0)
    elif target.lower().startswith("0x"):
        addr = int(target, 0)
    else:
        addr = syms[target]
    return frame, addr, bytes.fromhex(value)


def main():
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--rom", default=os.path.join(ROOT, "pmd_red.gba"))
    ap.add_argument("--elf", default=os.path.join(ROOT, "pmd_red.elf"))
    ap.add_argument("--tool", default=os.path.join(ROOT, "build", "tools", "mgba_rpc"))
    ap.add_argument("--boot-event")
    ap.add_argument("--boot-floor", type=int, default=0)
    ap.add_argument("--boot-seed", type=int, default=0)
    ap.add_argument("--boot-level", type=int, default=0)
    ap.add_argument("--boot-scenario")
    ap.add_argument("--press", action="append", default=[])
    ap.add_argument("--write", action="append", default=[])
    ap.add_argument("--load-state")
    ap.add_argument("--save-state")
    ap.add_argument("--save-frame", type=int)
    ap.add_argument("--frames", type=int)
    ap.add_argument("--shot", type=int, action="append", default=[])
    ap.add_argument("--out", default=os.path.join(ARTIFACTS, "repro"))
    ap.add_argument("-h", "--help", action="store_true")
    args = ap.parse_args()
    if args.help:
        print(__doc__)
        return 0

    syms = load_symbols(args.elf)
    presses = [parse_press(p) for p in args.press]
    writes = [parse_write(w, syms) for w in args.write]
    frames = args.frames or max([s for s in args.shot] + [p[0] + p[2] for p in presses] + [1])
    out = args.out if os.path.isabs(args.out) else os.path.join(ROOT, args.out)
    os.makedirs(out, exist_ok=True)

    emu = Emu(args.tool, args.rom)
    start = 1
    if args.load_state:
        start = emu.load_savestate(args.load_state) + 1
        print(f"state {args.load_state}: frame {start - 1}")
    cfg = None
    if args.boot_event:
        cfg = boot.parse([f"DEBUG_BOOT_EVENT={args.boot_event}"])
        cfg["floor"], cfg["seed"], cfg["level"] = args.boot_floor, args.boot_seed, args.boot_level
        if args.boot_scenario:
            major, _, num = args.boot_scenario.partition(",")
            cfg["scenario_major"], cfg["scenario_num"] = int(major), int(num or 0)

    shot_set = set(args.shot)
    for f in range(start, frames + 1):
        keys = 0
        for pframe, skeys, dur in presses:
            if pframe <= f < pframe + dur:
                keys |= keymask(skeys)
        emu.run(1, keys)
        if cfg is not None and f == 500:
            boot.write(emu, syms, cfg)
            print("debug boot config", cfg)
        for wframe, addr, data in writes:
            if f == wframe:
                emu.write(addr, data)
                print(f"write {addr:#010x} {data.hex()} at {f}")
        if f in shot_set:
            path = os.path.join(out, f"repro_f{f}.png")
            Image.fromarray(emu.fb()).save(path)
            print(f"shot frame={f} file={path}")

    if args.save_state:
        emu.save_state(args.save_state)
        print(f"state {args.save_state} at {args.save_frame or frames}")
    emu.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
