#!/usr/bin/env python3
"""Explorers of Sky demake: capture what tools/make_sky_title_screens.py needs
from a running EoS, because EoS composes it from sprites at run time.

    tools/sky_title_capture.py EOS.nds      (build/tools/melonds_rpc:
                                             make -C scripts/cloud melonds)

Writes graphics/custom/sky_title/:
  * copyright_top.png / copyright_bottom.png: the two screens of EoS's
    copyright notice at power-on.
  * title_bottom.png: the title's bottom screen without its sprites (the two
    map layers of level V03P07A).
  * title_bottom_obj.png: its sprites alone (the emblem behind, "EXPLORERS OF
    SKY" and "PRESS START"), with their transparency (each rendered over a
    black and a white backdrop).

Deterministic: a cold boot, direct boot, fixed clock (melonds_rpc).
"""
from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
RPC = ROOT / "build" / "tools" / "melonds_rpc"
OUT = ROOT / "graphics" / "custom" / "sky_title"

COPYRIGHT_FRAME = 550   # the notice, fully faded in
TITLE_FRAME = 5600      # the title after the whole opening, "PRESS START" shown
ENGINE_A = 0x04000000   # the bottom screen at the title
BG2_BG3, OBJ = 0x0C, 0x10


class Melon:
    def __init__(self, rom: str):
        self.p = subprocess.Popen([str(RPC), "--jit", rom], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                  stderr=subprocess.DEVNULL)

    def cmd(self, line: str) -> str:
        self.p.stdin.write((line + "\n").encode())
        self.p.stdin.flush()
        while True:
            raw = self.p.stdout.readline()
            if not raw:
                raise RuntimeError(f"{line}: melonds_rpc ended")
            reply = raw.decode().strip()
            if reply.startswith("err"):
                raise RuntimeError(f"{line}: {reply}")
            if reply.startswith("ok"):
                return reply

    def screens(self) -> tuple[Image.Image, Image.Image]:
        n = int(self.cmd("fb").split()[1])
        im = Image.frombytes("RGB", (256, 384), self.p.stdout.read(n))
        return im.crop((0, 0, 256, 192)), im.crop((0, 192, 256, 384))


def layers(m: Melon, state: str, mask: int) -> Image.Image:
    """The title's bottom screen with only the layers in mask (DISPCNT bits 8-12)."""
    m.cmd(f"load {state}")
    m.cmd("run 1 0")
    n = int(m.cmd(f"read {ENGINE_A + 1:#x} 1").split()[1])
    value = m.p.stdout.read(n)[0]
    m.cmd(f"write {ENGINE_A + 1:#x} {(value & 0xE0) | mask:02x}")
    m.cmd("run 1 0")
    return m.screens()[1]


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    m = Melon(sys.argv[1])
    OUT.mkdir(parents=True, exist_ok=True)
    m.cmd(f"run {COPYRIGHT_FRAME} 0")
    top, bottom = m.screens()
    top.save(OUT / "copyright_top.png")
    bottom.save(OUT / "copyright_bottom.png")
    m.cmd(f"run {TITLE_FRAME - COPYRIGHT_FRAME} 0")
    with tempfile.TemporaryDirectory() as tmp:
        state = f"{tmp}/title.state"
        m.cmd(f"save {state}")
        layers(m, state, BG2_BG3).save(OUT / "title_bottom.png")
        sprites = np.asarray(layers(m, state, OBJ))
        full = np.asarray(layers(m, state, BG2_BG3 | OBJ))
        ground = np.asarray(layers(m, state, BG2_BG3))
    # a sprite pixel: not the black backdrop, or (the black outlines) covering the map
    opaque = sprites.any(axis=2) | (full != ground).any(axis=2)
    print("sprite pixels:", int(opaque.sum()), "blended with the map:",
          int((opaque & (full != sprites).any(axis=2)).sum()))
    rgba = np.dstack([full, opaque * 255]).astype(np.uint8)
    Image.fromarray(rgba, "RGBA").save(OUT / "title_bottom_obj.png")
    m.p.communicate(b"quit\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
