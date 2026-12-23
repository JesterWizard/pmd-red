#!/usr/bin/env python3
"""Explorers of Sky demake: the rings that pulse out of the Passage of Time.

    tools/make_sky_passage_glow.py

EoS's m19b1001 / 1007 / 1009 put a 3D texture effect (SetEffect 640, a WAT file
no tool here reads) over the Passage. graphics/custom/sky_passage_glow/rings.png
holds what it shows: four 128x96 frames, 16 frames apart over one pulse, cut
from melonDS captures of m19b1001 (the pixels that differ from the same view
without the effect). This writes them as the ornament src/data/ornament/
passageglow.h (SKY_OBJ_PASSAGE_GLOW), placed where the Passage's object stands.
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import convert_eos_wan_to_ax as C  # noqa: E402

# the frame's top left corner from the object's anchor (the arch's foot)
ORIGIN = (-63, -44)   # (it stands 4 px lower than the arch, to be drawn over it)
W, H, CELL = 128, 96, 16
HOLD = 16


def main():
    sheet = Image.open(ROOT / "graphics/custom/sky_passage_glow/rings.png").convert("RGBA")
    a = np.asarray(sheet)
    opaque = a[..., 3] > 0
    strip = Image.fromarray(a[opaque][None, :, :3])
    q = strip.quantize(15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    colours = [tuple((v >> 3) << 3 for v in q.getpalette()[i:i + 3]) for i in range(0, 45, 3)]
    index = np.zeros(a.shape[:2], np.uint8)
    diff = a[opaque][:, None, :3].astype(int) - np.array(colours)[None]
    index[opaque] = (diff ** 2).sum(-1).argmin(-1) + 1

    model = C.Model()
    model.palette = [(0, 0, 248)] + colours
    seq = []
    for k in range(a.shape[1] // W):
        pose, tile = [], 0
        for y in range(0, H, CELL):
            for x in range(0, W, CELL):
                cell = index[y:y + CELL, k * W + x:k * W + x + CELL]
                if not cell.any():
                    continue
                data = bytearray()
                for ty in range(0, CELL, 8):
                    for tx in range(0, CELL, 8):
                        t = cell[ty:ty + 8, tx:tx + 8]
                        data += bytes((t[:, 0::2] | (t[:, 1::2] << 4)).reshape(-1))
                pose.append(C.Piece(len(model.sprites), ORIGIN[0] + x, ORIGIN[1] + y, 2, 2, False, False, tile))
                model.sprites.append(bytes(data))
                tile += 4
        model.poses.append(pose)
        model.positions.append(((0, 0),) * 4)
        seq.append(C.Frame(HOLD, 0, k, 0, 0, 0, 0))
    model.anims = [[seq] * 8]

    pal = ROOT / "graphics/ornament/pal/passageglow.pal"
    pal.write_text("JASC-PAL\r\n0100\r\n16\r\n" + "".join(f"{r} {g} {b}\r\n" for r, g, b in model.palette))
    hdr = ROOT / "src/data/ornament/passageglow.h"
    C.write_ax_header(model, "Passageglow", ROOT / "graphics/ornament/Passageglow", hdr, 0, "gAxPassageglow",
                      "tools/make_sky_passage_glow.py, own palette graphics/ornament/pal/passageglow.pal", ornament=True)
    with hdr.open("a") as f:
        f.write('\nconst RGB_Struct gPassageglowPal[] = { INCBIN_RGB("graphics/ornament/pal/passageglow.pmdpal") };\n')
    print("tiles per pose:", [C.pose_tiles(p) for p in model.poses])


if __name__ == "__main__":
    main()
