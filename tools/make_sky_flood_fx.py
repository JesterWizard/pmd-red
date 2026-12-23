#!/usr/bin/env python3
"""Explorers of Sky demake: the flood in Waterfall Cave's depths (src/sky_flood.c).

    tools/make_sky_flood_fx.py FULL.png BASE.png [--out graphics/custom/sky_flood/flood.png]

EoS's m05d0616 calls supervision_SpecialActing(7): a band of water with foam
along its top and bottom rushes in from the right over the passage, its
leading edge a wall of foam, white streaks every 64 px down its face
(melonDS, chapter 5's cleared run: SkyChapter5.md). FULL.png and BASE.png are
256x192 frames of EoS's main screen (scripts/cloud/compare/rpc.py): FULL with
the band across the screen, its leading edge at x 18-49 and no text box over
it; BASE the same view just before the flood. The band is mirrored about its
middle, so only its upper half is cut (the GBA draws it again, flipped):

  tiles  0-63  the water, 64x64 (FULL x 142-205, y 54-117: one streak period;
               the cave above the foam transparent)
  tiles 64-95  the leading edge, 32x64 (FULL x 18-49, y 54-117)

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
    ap.add_argument("base")
    ap.add_argument("--out", default=str(ROOT / "graphics/custom/sky_flood/flood.png"))
    a = ap.parse_args()
    full = np.asarray(Image.open(a.full).convert("RGB")).astype(int)
    base = np.asarray(Image.open(a.base).convert("RGB")).astype(int)
    # foam: changed from the empty passage, and white or light blue
    foam = (np.abs(full - base).max(axis=2) > 40) & (full[..., 2] > 170) & (full[..., 1] > 150)

    water = full[54:118, 142:206]
    water_a = np.maximum.accumulate(foam[54:118, 142:206], axis=0)  # opaque below the first foam
    front = full[54:118, 18:50]
    front_a = np.maximum.accumulate(foam[54:118, 18:50], axis=1)    # opaque right of the first foam

    parts = [(water, water_a), (front, front_a)]
    # one 15-colour palette for both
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
