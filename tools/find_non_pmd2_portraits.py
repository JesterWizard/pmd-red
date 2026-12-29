#!/usr/bin/env python3
"""List the SpriteCollab portraits (graphics/portraits) that are not PMD2's art.

Each is compared, pixel for pixel in GBA colours, with the same species and
emotion in the EoS ROM's FONT/kaomado.kao. The ones with no identical EoS face
go to tools/portraits_not_pmd2.txt, which tools/convert_custom_portraits.py
leaves out of the sky build.

    python3 tools/find_non_pmd2_portraits.py baserom.nds
"""
import collections
import sys
from pathlib import Path

import ndspy.rom
from PIL import Image
from skytemple_files.common.types.file_types import FileType

import convert_custom_portraits as C

OUT = C.ROOT / "tools" / "portraits_not_pmd2.txt"


def gba_pixels(im):
    palette, pixels = C.quantize_portrait(im)
    return tuple(tuple(c >> 3 for c in palette[v]) if v else None for row in pixels for v in row)


def main():
    rom = ndspy.rom.NintendoDSRom.fromFile(sys.argv[1])
    md = FileType.MD.deserialize(rom.getFileByName("BALANCE/monster.md"))
    kao = FileType.KAO.deserialize(rom.getFileByName("FONT/kaomado.kao"))
    by_dex = collections.defaultdict(list)
    for i, e in enumerate(md.entries):
        by_dex[e.national_pokedex_number].append(i)
    names = [name for name, _ in C.EMOTIONS]
    out, total = [], 0
    for _sid, folder, dex, _full in C.SPECIES_TABLE:
        if not dex:
            continue  # exported from EoS already
        for emotion, name in enumerate(names):
            png = C.OUT_DIR / folder / f"{name}.png"
            if not png.exists():
                continue
            total += 1
            mine = gba_pixels(Image.open(png))
            faces = (kao.get(i - 1, slot) for i in by_dex[dex] if i for slot in (2 * emotion, 2 * emotion + 1))
            if not any(f is not None and gba_pixels(f.get().convert("RGBA")) == mine for f in faces):
                out.append(f"{folder} {name}")
    OUT.write_text("# Not PMD2 art: left out of the sky build (tools/find_non_pmd2_portraits.py)\n"
                   + "\n".join(out) + "\n")
    print(f"{len(out)} of {total} portraits are not PMD2's")


if __name__ == "__main__":
    main()
