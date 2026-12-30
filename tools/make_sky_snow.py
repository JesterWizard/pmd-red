#!/usr/bin/env python3
"""Explorers of Sky demake: the Crevice Caves' blizzard (EoS effects 647 / 648).

    tools/make_sky_snow.py

Writes graphics/custom/sky_snow/snow_sheet.png, the 64x64 sheet src/sky_bubbles.c
tiles over the screen (SKY_BUBBLES_BLIZZARD).  EoS's streaks repeat every 24
pixels and move 4 left and 2 down a frame (melonDS, the Bottomless Pit): the
sheet holds 2x2 of that pattern in its top-left 48x48, drawn here.
"""
from pathlib import Path

from PIL import Image

PERIOD = 24
# one streak: (x, y, colour) from its lower left end; 1 bright, 2 faint
STREAK = [(0, 5, 2), (1, 5, 2), (1, 4, 1), (2, 4, 1), (2, 3, 1), (3, 3, 1), (3, 2, 1), (4, 2, 1), (4, 1, 1), (5, 1, 2)]
STREAK += [(x, y - 1, c) for x, y, c in STREAK if c == 1] + [(6, 0, 2), (5, 0, 2)]
AT = [(2, 2), (14, 13)]
PALETTE = [(255, 0, 255), (232, 232, 240), (176, 200, 216)]


def main() -> None:
    img = Image.new("P", (64, 64), 0)
    img.putpalette([v for c in PALETTE + [(0, 0, 0)] * 13 for v in c])
    for ty in (0, PERIOD):
        for tx in (0, PERIOD):
            for sx, sy in AT:
                for x, y, c in STREAK:
                    img.putpixel((tx + (sx + x) % PERIOD, ty + (sy + y) % PERIOD), c)
    out = Path(__file__).resolve().parents[1] / "graphics/custom/sky_snow/snow_sheet.png"
    out.parent.mkdir(parents=True, exist_ok=True)
    img.save(out, bits=4)


if __name__ == "__main__":
    main()
