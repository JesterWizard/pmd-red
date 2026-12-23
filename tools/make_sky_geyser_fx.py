#!/usr/bin/env python3
"""Explorers of Sky demake: the geyser's foam cap and column (src/sky_geyser.c).

    tools/make_sky_geyser_fx.py CAP.png COLUMN.png [--out graphics/custom/sky_geyser/geyser.png]

EoS's m05a0602 throws the team up on a geyser: a cap of foam on top of a
column of water, drawn on the top screen (supervision2_SpecialActing(8)).
CAP.png and COLUMN.png are 256x384 melonDS captures (both screens,
scripts/cloud/compare/rpc.py): CAP after the team has been flung off (the
cap's top at y 101), COLUMN with the column below the cap (its pieces at
y 50-113). The cap is symmetrical, so only its right half is cut:

  tiles  0-31  the cap's right half, 64x32 (CAP x 128-191, y 101-132)
  tiles 32-63  the column, 32x64 (COLUMN x 112-143, y 50-113)

One 8-px-wide column of 8x8 tiles in OBJ 1D order, 15 colours + transparent
(index 0): the sky around the water. The png is committed; the build converts
it (make/graphics.mk).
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


def water_mask(img: np.ndarray, x0: int, y0: int, w: int, h: int) -> np.ndarray:
    """Pixels of the window that differ from the plain sky of their row."""
    sky = img[y0:y0 + h, 72:80].mean(axis=1)[:, None, :]
    return np.abs(img[y0:y0 + h, x0:x0 + w] - sky).max(axis=2) > 24


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cap")
    ap.add_argument("column")
    ap.add_argument("--out", default=str(ROOT / "graphics/custom/sky_geyser/geyser.png"))
    a = ap.parse_args()
    cap_img = np.asarray(Image.open(a.cap).convert("RGB")).astype(int)
    col_img = np.asarray(Image.open(a.column).convert("RGB")).astype(int)

    cap = cap_img[101:133, 128:192]
    cap_a = water_mask(cap_img, 128, 101, 64, 32)
    cap_a[:, 42:] = False   # past the cap's rim
    cap_a[30:, :] = False   # the sky's next band
    column = col_img[50:114, 112:144]
    column_a = water_mask(col_img, 112, 50, 32, 64)
    # the column is solid between its edges
    for y in range(column_a.shape[0]):
        on = np.where(column_a[y, 2:30])[0]
        if len(on):
            column_a[y, on[0] + 2:on[-1] + 3] = True

    parts = [(cap, cap_a), (column, column_a)]
    pix = np.concatenate([p[m] for p, m in parts]).astype(np.uint8)
    q = Image.fromarray(pix.reshape(1, -1, 3)).quantize(15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = (q.getpalette()[:45] + [0] * 45)[:45]
    colours = np.array(pal, int).reshape(15, 3)

    def index(img, mask):
        d = ((img[:, :, None, :] - colours[None, None]) ** 2).sum(-1)
        out = d.argmin(-1) + 1
        out[~mask] = 0
        return out.astype(np.uint8)

    tiles = []
    for img, mask in parts:
        tiles += tiles_1d(index(img, mask))
    out = Image.fromarray(np.concatenate(tiles, 0), "P")
    out.putpalette([0, 0, 0] + pal + [0] * (768 - 48))
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    out.save(a.out)
    print(f"{a.out}: {len(tiles)} tiles")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
