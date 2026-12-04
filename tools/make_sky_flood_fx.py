#!/usr/bin/env python3
"""Explorers of Sky demake: the flood in Waterfall Cave's depths (src/sky_flood.c).

    tools/make_sky_flood_fx.py FULL.png EDGE.png [--out graphics/custom/sky_flood/flood.png]

EoS's m05d0616 calls supervision_SpecialActing(7): a band of water with a
foam crest rushes in from the right over the passage, its leading edge a wall
of foam, white streaks every 64 px down its face (melonDS, chapter 5's
cleared run: SkyChapter5.md). FULL.png and EDGE.png are two 256x192 frames
of EoS's main screen (scripts/cloud/compare/rpc.py): FULL with the band
across the whole screen, EDGE with its leading edge on screen. Cut from them:

  tiles   0- 63  the water, 64x64 (FULL x 128-191, y 80-143: one streak period)
  tiles  64- 95  the leading edge, 32x64 (EDGE x 72-103, y 64-127; what is
                 left of the foam on each row is transparent)
  tiles  96-111  the crest, 64x16 (FULL x 128-191, y 52-67; the cave above it
                 transparent)

One 8-px-wide column of 8x8 tiles in OBJ 1D order, 15 colours + transparent
(index 0). The png is committed; the build converts it (make/graphics.mk).
"""
from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]


def tiles_1d(img: np.ndarray) -> list[np.ndarray]:
    h, w = img.shape[:2]
    return [img[ty:ty + 8, tx:tx + 8] for ty in range(0, h, 8) for tx in range(0, w, 8)]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("full")
    ap.add_argument("edge")
    ap.add_argument("--out", default=str(ROOT / "graphics/custom/sky_flood/flood.png"))
    a = ap.parse_args()
    full = np.asarray(Image.open(a.full).convert("RGB")).astype(int)
    edge = np.asarray(Image.open(a.edge).convert("RGB")).astype(int)

    water = full[80:144, 128:192]
    crest = full[52:68, 128:192]
    front = edge[64:128, 72:104]
    # transparency: the cave around the foam (dark, or purple crystals: water and foam
    # are bright, green-and-blue); for the edge only what is left of the foam
    def wet(p):
        return (p[..., 2] > 170) & (p[..., 1] > 120)
    front_a = wet(front)
    for y in range(front.shape[0]):
        on = np.where(front_a[y])[0]
        if len(on):
            front_a[y, on[0]:] = True
    crest_a = wet(crest)
    for x in range(crest.shape[1]):
        on = np.where(crest_a[:, x])[0]
        if len(on):
            crest_a[on[0]:, x] = True

    parts = [(water, np.ones(water.shape[:2], bool)), (front, front_a), (crest, crest_a)]
    # one 15-colour palette for the three
    pix = np.concatenate([p[m] for p, m in parts]).astype(np.uint8)
    q = Image.fromarray(pix.reshape(1, -1, 3)).quantize(15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = q.getpalette()[:45]
    colours = np.array(pal, int).reshape(15, 3)

    def index(img, mask):
        d = ((img[:, :, None, :] - colours[None, None]) ** 2).sum(-1)
        out = d.argmin(-1) + 1
        out[~mask] = 0
        return out.astype(np.uint8)

    tiles = []
    for img, mask in parts:
        tiles += tiles_1d(index(img, mask))
    column = np.concatenate(tiles, 0)
    out = Image.fromarray(column, "P")
    out.putpalette([0, 0, 0] + pal + [0] * (768 - 48))
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    out.save(a.out)
    print(f"{a.out}: {len(tiles)} tiles")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
