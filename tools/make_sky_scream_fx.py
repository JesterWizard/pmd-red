#!/usr/bin/env python3
"""Explorers of Sky demake: the dimensional scream's sprites (src/sky_scream.c).

    tools/make_sky_scream_fx.py [--out graphics/custom/sky_scream/scream.png]

EoS's effect (effect 621 in c00a0701, 635 in c00a1701, measured in melonDS):
a streak with a feathered head draws a 2 px white line across the middle of
a black screen, a four-point sparkle flashes at its centre, then a starburst
(a white core and thin rays) grows from the centre until the screen is white;
leaving the vision, the burst shrinks back to a sparkle. These pictures are
drawn here from that description (no EoS data):

  tiles   0- 63  the burst's lower-right quarter, 64x64, its centre at the
                 top-left corner (the GBA mirrors and scales it: affine OBJs)
  tiles  64- 79  the sparkle's lower-right quarter, 32x32, the same way
  tiles  80-111  the streak's head, 64x32, its tip at the right on rows 15-16
  tiles 112-115  the line, 32x8, on rows 3-4

One 8-px-wide column of 8x8 tiles in OBJ 1D order (as graphics/custom/
sky_storm/bolts.png), 16 greys (index 0 transparent).
"""
from __future__ import annotations

import argparse
import math
import random
import sys
from pathlib import Path

from PIL import Image

LEVELS = 15


def burst_quarter(size: int = 64) -> list[list[float]]:
    """The burst as EoS's looks (melonDS captures): a core wider than it is
    tall, ray wedges that widen outward over a grey haze; 0..1, texel (x, y)
    at (x + .5, y + .5) from the centre."""
    rnd = random.Random(621)
    rays = [(0.0, size * 1.1, 1.0), (math.pi / 2, size * 1.0, 0.95)]   # the axes
    for _ in range(28):
        a = rnd.uniform(0.05, math.pi / 2 - 0.05)
        rays.append((a, rnd.uniform(0.7, 1.05) * size, rnd.uniform(0.85, 1.0)))
    img = [[0.0] * size for _ in range(size)]
    for y in range(size):
        for x in range(size):
            px, py = x + 0.5, y + 0.5
            r = math.hypot(px, py)
            # the core: a rounded diamond, 15 px across, 11 up, in a soft glow
            e = (px / 15) ** 1.3 + (py / 11) ** 1.3
            core = 1.0 if e <= 1 else max(0.0, 1.0 - (e - 1) / 2.2) ** 1.8
            haze = 0.3 * max(0.0, 1.0 - r / (size * 1.05)) ** 2
            halo = max(0.0, 1.0 - r / 42) ** 0.9             # the soft white round the core
            v = max(core, halo)
            for a, length, k in rays:
                along = px * math.cos(a) + py * math.sin(a)
                if along <= 0 or along > length:
                    continue
                off = abs(-px * math.sin(a) + py * math.cos(a))
                width = 0.15 + along * 0.006        # a wedge: wider outward
                if off >= width + 0.8:
                    continue
                aa = min(1.0, (width + 0.8 - off) / 0.8)
                v = max(v, k * aa * (1 - along / length) ** 0.6)
            # EoS's glow is near white where this is mid grey (not the haze)
            img[y][x] = max(min(1.0, v) ** 0.6, haze)
    return img


def sparkle_quarter(size: int = 32) -> list[list[float]]:
    """A four-point star: long vertical arms (the full size), short ones across."""
    w, h = 14.0, float(size)
    img = [[0.0] * size for _ in range(size)]
    for y in range(size):
        for x in range(size):
            u, v = x / w, y / h    # column / row 0 on the axes (mirrored)
            d = math.sqrt(u) + math.sqrt(v)     # an astroid: 1 on its edge
            val = 1.0 if d <= 1.0 else max(0.0, 1.0 - (d - 1.0) / 0.2)
            img[y][x] = val
    return img


def streak_head(wid: int = 64, hgt: int = 32) -> list[list[float]]:
    """Feathered rays closing on the tip (the right end of rows 15-16)."""
    rnd = random.Random(127)
    tip = (wid - 0.5, hgt / 2)
    rays = []
    for sign in (-1, 1):
        for k in range(4):
            a = math.radians(8 + k * 7 + rnd.uniform(-2, 2)) * sign
            rays.append((a, rnd.uniform(0.45, 0.95) * wid))
    img = [[0.0] * wid for _ in range(hgt)]
    for y in range(hgt):
        for x in range(wid):
            px, py = x + 0.5, y + 0.5
            v = 1.0 if y in (hgt // 2 - 1, hgt // 2) else 0.0   # the line itself
            for a, length in rays:
                dx, dy = tip[0] - px, py - tip[1]
                along = dx * math.cos(a) + dy * math.sin(a)
                if along <= 0 or along > length:
                    continue
                off = abs(-dx * math.sin(a) + dy * math.cos(a))
                width = 0.6 + along * 0.012
                if off >= width + 0.6:
                    continue
                aa = min(1.0, (width + 0.6 - off) / 0.6)
                v = max(v, aa * (1 - along / length) ** 0.45)
            img[y][x] = v
    return img


def line_strip(wid: int = 32) -> list[list[float]]:
    return [[1.0 if y in (3, 4) else 0.0 for _ in range(wid)] for y in range(8)]


def tiles_1d(img: list[list[float]]) -> list[list[list[int]]]:
    """8x8 tiles of an image, in OBJ 1D order (row by row), as grey levels."""
    out = []
    for ty in range(len(img) // 8):
        for tx in range(len(img[0]) // 8):
            t = []
            for y in range(8):
                row = []
                for x in range(8):
                    v = img[ty * 8 + y][tx * 8 + x]
                    row.append(max(0, min(LEVELS, round(v * LEVELS))))
                t.append(row)
            out.append(t)
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", default="graphics/custom/sky_scream/scream.png")
    args = ap.parse_args()

    tiles = (tiles_1d(burst_quarter()) + tiles_1d(sparkle_quarter())
             + tiles_1d(streak_head()) + tiles_1d(line_strip()))
    assert len(tiles) == 116, len(tiles)
    im = Image.new("P", (8, 8 * len(tiles)))
    pal = []
    for i in range(16):
        g = round(i * 255 / LEVELS)
        pal += [g, g, g]
    im.putpalette(pal + [0] * (768 - len(pal)))
    px = im.load()
    for n, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[x, n * 8 + y] = t[y][x]
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    im.save(args.out)
    print(f"wrote {args.out} ({len(tiles)} tiles)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
