#!/usr/bin/env python3
"""Explorers of Sky demake: the world map's mark and arrow (src/sky_world_map.c).

    tools/make_sky_world_map_marks.py FRAME.png MAP.png OX OY [--out graphics/custom/sky_world_map/marks.png]

FRAME.png is one of EoS's frames of m05a0202 (the top screen, 256x192 at its
top: Chatot's "Treasure Town is here.", worldmap_SetMark(184) +
SetArrow(184)); MAP.png the render of MAP_SKY_WORLD_MAP (S01P01A's level-1
panel, tools/convert_eos_ground_map.py --render); (OX, OY) the map pixel at
the screen's top-left in that frame (matched: 83, 72). The pixels of the
frame that differ from the map are EoS's sprites:

  tiles 0-3  the mark, 16x16: the yellow dot, its centre at (8, 8)
  tiles 4-7  the arrow, 16x16, pointing down-left: its tip at (0, 15)

Measured: the mark is centred on the place; the arrow's box starts 4 px right
of the mark's centre and ends 4 px above it (worldmap_SetArrow). One 8-px-wide
column of 8x8 tiles in OBJ 1D order, colour 0 transparent.
"""
from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
MARK = (120, 99)    # the mark's 16x16 box on the screen (its centre (128, 107))
ARROW = (132, 89)   # the arrow's 16x16 box


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("frame")
    ap.add_argument("map")
    ap.add_argument("ox", type=int)
    ap.add_argument("oy", type=int)
    ap.add_argument("--out", default=str(ROOT / "graphics/custom/sky_world_map/marks.png"))
    a = ap.parse_args()
    frame = np.asarray(Image.open(a.frame).convert("RGB"))[:192].astype(int)
    world = np.asarray(Image.open(a.map).convert("RGB")).astype(int)
    under = world[a.oy:a.oy + 192, a.ox:a.ox + 256]
    sprite = np.abs(frame - under).sum(2) > 60

    boxes = []
    for bx, by in (MARK, ARROW):
        rgb = frame[by:by + 16, bx:bx + 16]
        m = sprite[by:by + 16, bx:bx + 16].copy()
        if (bx, by) == MARK:
            m[:, 12:] = False   # the arrow's tail reaches into the mark's box
        boxes.append((rgb, m))
    pix = np.concatenate([rgb[m] for rgb, m in boxes]).astype(np.uint8)
    q = Image.fromarray(pix.reshape(1, -1, 3)).quantize(15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = (q.getpalette() + [0] * 45)[:45]   # fewer colours: the rest black (unused)
    colours = np.array(pal, int).reshape(15, 3)
    tiles = []
    for rgb, m in boxes:
        idx = ((rgb[:, :, None, :] - colours[None, None]) ** 2).sum(-1).argmin(-1) + 1
        idx[~m] = 0
        tiles += [idx[ty:ty + 8, tx:tx + 8] for ty in (0, 8) for tx in (0, 8)]
    out = Image.fromarray(np.concatenate(tiles, 0).astype(np.uint8), "P")
    out.putpalette([0, 0, 0] + pal + [0] * (768 - 48))
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    out.save(a.out)
    print(f"{a.out}: {len(tiles)} tiles")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
