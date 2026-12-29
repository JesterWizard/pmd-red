#!/usr/bin/env python3
"""Explorers of Sky demake: the fouled Sky Peak summit's haze, from your own
EoS ROM.

    tools/make_sky_haze.py EOS.nds [--render out.png]

Shrinks EoS's cloud-bank weather layer (MAP_BG/w03a, 240x192) to a 120x64
pattern that repeats without a seam, in the sludge's violet, and writes it as
the ground map files EHAZE1A (data/map_bg/EHAZE1A.bpl, EHAZE1Ac.bpc,
EHAZE1Am.bma): the weather layer src/ground_weather.c draws over the summit
(SKY_WEATHER_HAZE). That layer has one palette and 128 tiles, so the pattern
is 15x8 tiles, laid out as a looping 45x24-tile map.

First registration (already done): tools/add_sky_ground_map.py
MAP_SKY_PEAK_HAZE EHAZE1A w03a.
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import convert_eos_ground_map as cm  # noqa: E402

from PIL import Image  # noqa: E402

PW, PH = 15, 8              # pattern, in tiles
MW, MH = 45, 24             # map, in tiles
DARK, LIGHT = (104, 92, 128), (182, 168, 200)

load_eos = cm.load_eos


def seamless(img, w, h, mx=32, my=16):
    """w x h from img scaled a margin larger, the margins cross-faded back into
    the other side so the pattern repeats."""
    src = img.resize((w + mx, h + my), Image.LANCZOS).load()
    out = Image.new("L", (w, h))

    def col(x, y):
        fx = min(1.0, x / mx)
        return src[x, y] * fx + src[x + w, y] * (1 - fx) if x < mx else src[x, y]

    for y in range(h):
        fy = min(1.0, y / my)
        for x in range(w):
            out.putpixel((x, y), round(col(x, y) * fy + col(x, y + h) * (1 - fy) if y < my else col(x, y)))
    return out


def load_haze(rom, name):
    bpc, bma, bpl, bpas = load_eos(rom, name)
    cm._patch_putpalette()
    grey = bma.to_pil(bpc, bpl, [None] * 8, include_collision=False,
                      include_unknown_data_block=False)[0].convert("L")
    pic = seamless(grey, PW * 8, PH * 8)
    lo, hi = pic.getextrema()
    idx = pic.point(lambda v: 1 + round((v - lo) * 14 / max(1, hi - lo)))

    ramp = [0, 0, 0]
    for i in range(15):
        ramp += [round(d + (l - d) * i / 14) for d, l in zip(DARK, LIGHT)]
    bpl.palettes = [ramp]
    bpl.number_palettes = 1
    bpl.has_palette_animation = False

    layer = bpc.layers[0]
    entry = type(layer.tilemap[0])
    tiles = [bytes(32)]
    for ty in range(PH):
        for tx in range(PW):
            px = [idx.getpixel((tx * 8 + x, ty * 8 + y)) for y in range(8) for x in range(8)]
            tiles.append(bytes(px[i] | px[i + 1] << 4 for i in range(0, 64, 2)))
    layer.tiles = [bytearray(t) for t in tiles]
    layer.number_tiles = len(tiles) - 1

    # 3x3 chunks: 15x8 distinct positions of the pattern (8 and 3 are coprime)
    chunks = {(0,) * 9: 0}
    tilemap = [entry(0, False, False, 0) for _ in range(9)]
    grid = []
    for cy in range(MH // 3):
        for cx in range(MW // 3):
            key = tuple(1 + (cy * 3 + y) % PH * PW + (cx * 3 + x) % PW for y in range(3) for x in range(3))
            if key not in chunks:
                chunks[key] = len(chunks)
                tilemap += [entry(t, False, False, 0) for t in key]
            grid.append(chunks[key])
    layer.tilemap = tilemap
    layer.chunk_tilemap_len = len(chunks)
    bma.layer0 = grid
    bma.map_width_chunks, bma.map_height_chunks = MW // 3, MH // 3
    bma.map_width_camera, bma.map_height_camera = MW, MH
    bma.unknown_data_block = None
    bma.collision = None
    bma.collision2 = None
    bma.number_of_collision_layers = 0
    return bpc, bma, bpl, bpas


if __name__ == "__main__":
    cm.load_eos = load_haze
    render = Path(sys.argv[sys.argv.index("--render") + 1]) if "--render" in sys.argv else None
    cm.convert(Path(sys.argv[1]), "w03a", "EHAZE1A", render)
