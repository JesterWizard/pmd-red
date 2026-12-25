#!/usr/bin/env python3
"""Render Explorers of Sky style chapter cards (EoS banner font over black, or\nover the level EoS shows behind the title: Sharpedo Bluff for chapter 1).

Reads the banner font (FONT/banner.bin + FONT/b_pal.bin) from an Explorers of
Sky ROM, draws "Chapter N" and the chapter title centred on black, and writes
graphics/custom/chapter_cards/chapterN.png plus the 8bpp AT4PX + palette used
by src/fullscreen_art.c, and src/chapter_cards_data.c.

    tools/make_sky_chapter_cards.py EOS.nds
"""
from __future__ import annotations

import sys
from pathlib import Path

import ndspy.rom
from PIL import Image
from skytemple_files.common.types.file_types import FileType
from skytemple_files.graphics.pal.handler import PalHandler

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import convert_title_backgrounds as title  # noqa: E402

# 8bpp tile slots in the sky build (TITLE_BG_8BPP_MAX_TILES, include/bg_control.h)
MAX_TILES = 608

OUT = ROOT / "graphics" / "custom" / "chapter_cards"
GEN_C = ROOT / "src" / "chapter_cards_data.c"

# Must match sChapterTitles in src/chapter_titles.c (sky story).
CHAPTERS = [
    "A Storm at Sea",
    "The New\nGuild Recruits",  # EoS m02a0101 (two lines)
    "The Scream",  # EoS c00a0201 (scenario (4, 0))
    "The Gatekeepers",  # EoS c00a0201 (scenario (5, 0))
    "The First\nOfficial\nExploration",  # EoS c00a0201 (scenario (6, 0), three lines)
    "Team Skull",  # EoS c00a0201 (scenario (7, 0))
    "The Guild's\nBig Expedition",  # EoS m08a0601 (two lines, as EoS's)
    "Groudon's\nHeart",  # EoS m09a0101 (two lines, as EoS's)
    "The Mystery of\nFogbound Lake",  # EoS m10a0101 (two lines, as EoS's)
    "Dusknoir",  # EoS m11a0101
    "Grovyle\nthe Thief",  # EoS m13a0101 (two lines, as EoS's)
    "The Only\nOption",  # EoS m14a0901 (two lines, as EoS's)
    "Dusknoir's\nSecret",  # EoS m16a0101
    "Into the\nFuture",  # EoS m17a0101 (two lines; back_SetBanner2(LEVEL_S04P01A, 0, 156, 124, 14): a black level)
    "The Secret of the\nPlanet's Paralysis",  # EoS m18b1401 (two lines; back_SetBanner2(LEVEL_V17P03A, 0, 256, 152, 15))
    "A New Dawn",  # EoS m20a0101
    "The Guild's\nCrew",  # EoS m21a0101 (two lines)
    "Lapras",  # EoS m22a0901
    "Mystifying Forest\nClearing",  # EoS s01p0601, back_SetDungeonBanner(45, 0): no chapter number
]
PLACE_CARDS = {19}  # a place's name alone, in the middle


class Banner:
    def __init__(self, rom):
        font = FileType.BANNER_FONT.deserialize(rom.getFileByName("FONT/banner.bin"))
        font.set_palette(PalHandler.deserialize(rom.getFileByName("FONT/b_pal.bin")))
        self.pal = font.get_palette_raw()
        self.glyphs = {e.char: e for e in font.entries if e.table == 0}

    def advance(self, c: str) -> int:
        e = self.glyphs.get(ord(c))
        return 8 if c == " " or e is None else e.width

    def render(self, text: str) -> Image.Image:
        w = sum(self.advance(c) for c in text) + 24
        img = Image.new("RGBA", (w, 24), (0, 0, 0, 0))
        x = 0
        for c in text:
            e = self.glyphs.get(ord(c))
            if c != " " and e is not None:
                g = Image.new("RGBA", (24, 24), (0, 0, 0, 0))
                px = g.load()
                for i, v in enumerate(e.data):
                    if v:
                        px[i % 24, i // 24] = (*self.pal[v * 3:v * 3 + 3], 255)
                img.alpha_composite(g, (x, 0))
            x += self.advance(c)
        return img.crop((0, 0, max(1, x), 24))


# Chapter -> (EoS level shown behind the title, brightness, view centre):
# EoS back_SetBanner2(LEVEL, 0, x, y, lines, text) shows the level around
# (x, y): m01a0101 Sharpedo Bluff (V01P02A, 120, 96), m02a0101 the crew
# room at night (G01P07C, 148, 168), c00a0201 (chapter 3) S21P01A (128, 96),
# (chapter 4) the grate seen from the sentry post (V04P02A, 156, 136),
# (chapter 5) the waterfall (D04P11A, 252, 180), (chapter 6) D05P31A (276, 128), (chapter 7) V02P08A (132, 104).
BACKGROUNDS = {1: ("v01p02a", 0.44, (120, 96)), 2: ("g01p07c", 0.44, (148, 168)),
               3: ("s21p01a", 0.44, (128, 96)),  # c00a0201: back_SetBanner2(LEVEL_S21P01A, 0, 128, 96, 3)
               4: ("v04p02a", 0.44, (156, 136)),  # c00a0201: back_SetBanner2(LEVEL_V04P02A, 0, 156, 136, 4)
               5: ("d04p11a", 0.44, (252, 180)),  # c00a0201: back_SetBanner2(LEVEL_D04P11A, 0, 252, 180, 5)
               6: ("d05p31a", 0.44, (276, 128)),  # c00a0201: back_SetBanner2(LEVEL_D05P31A, 0, 276, 128, 6)
               7: ("v02p08a", 0.44, (132, 104)),  # m08a0601: back_SetBanner2(LEVEL_V02P08A, 0, 132, 104, 7)
               8: ("v09p01a", 0.44, (160, 120)),  # m09a0101: back_SetBanner2(LEVEL_V09P01A, 0, 160, 120, 8)
               9: ("v09p04a", 0.44, (156, 140)),  # m10a0101: back_SetBanner2(LEVEL_V09P04A, 0, 156, 140, 9)
               10: ("v02p02a", 0.44, (156, 140)),  # m11a0101: back_SetBanner2(LEVEL_V02P02A, 0, 156, 140, 10)
               11: ("v03p12a", 0.44, (168, 128)),  # m13a0101: back_SetBanner2(LEVEL_V03P12A, 0, 168, 128, 11)
               12: ("v03p09a", 0.44, (156, 140), 0),  # m14a0901: back_SetBanner2(LEVEL_V03P09A, 0, 156, 140, 12)
               13: ("v05p02a", 0.44, (156, 144)),  # m16a0101: back_SetBanner2(LEVEL_V05P02A, 0, 156, 144, 13)
               15: ("v17p03a", 0.44, (256, 152))}  # m18b1401: back_SetBanner2(LEVEL_V17P03A, 0, 256, 152, 15)
# An entry's 4th value: draw only that BMA layer of the level. V03P09A's
# layer 0 is the Time Gear in its green glow, layer 1 a grey swirl over it
# (blended in later by m14a0901's back_SetEffect); EoS's chapter 12 card
# shows layer 0 alone (melonDS). The other cards show both layers, as EoS's
# (melonDS captures of cards 4-11 against these renders: the chest, the tree,
# the tablet and Grovyle are their levels' layer 1); cards 1-3's levels have
# one layer. back_SetBanner2's second argument is 0 on every card, so it does
# not pick the layer.
LINE_GAP = 22  # a two-line title's second line, under the first


def top(img: Image.Image) -> int:
    """First row with a visible pixel."""
    a = img.getchannel("A")
    for y in range(img.height):
        if any(a.getpixel((x, y)) for x in range(img.width)):
            return y
    return 0


def render_level(rom, name: str, layer: int | None = None) -> Image.Image:
    from PIL import Image as _I
    orig = _I.Image.putpalette
    def pp(self, data, rawmode="RGB"):
        if not isinstance(data, (bytes, bytearray, list)):
            data = list(data)
        return orig(self, data, rawmode)
    _I.Image.putpalette = pp
    bma = FileType.BMA.deserialize(rom.getFileByName(f"MAP_BG/{name}.bma"))
    bpc = FileType.BPC.deserialize(rom.getFileByName(f"MAP_BG/{name}.bpc"))
    bpl = FileType.BPL.deserialize(rom.getFileByName(f"MAP_BG/{name}.bpl"))
    if layer is not None:
        return bma.to_pil_single_layer(bpc, bpl.palettes, [None] * 8, layer).convert("RGB")
    try:
        img = bma.to_pil(bpc, bpl, [None] * 8, False, False)
    except AssertionError:
        # a level with tile animations (BPAs, e.g. d04p11a's waterfall): our renderer
        sys.path.insert(0, str(ROOT / "tools"))
        import convert_eos_ground_map as gm
        return gm.render_eos_image(Path(sys.argv[1]), name).convert("RGB")
    if isinstance(img, list):
        img = img[0]
    return img.convert("RGB")


def main() -> int:
    rom = ndspy.rom.NintendoDSRom.fromFile(sys.argv[1])
    banner = Banner(rom)
    OUT.mkdir(parents=True, exist_ok=True)
    for n, name in enumerate(CHAPTERS, 1):
        card = Image.new("RGBA", (240, 160), (0, 0, 0, 255))
        a = banner.render(f"Chapter {n}")
        lines = [banner.render(t) for t in name.split("\n")]
        if n in BACKGROUNDS:
            # EoS back_SetBanner2(level, 0, x, y, ...): the level's picture
            # around (x, y), darkened (measured: x0.44 on chapter 1's
            # Sharpedo Bluff); the GBA's 240x160 view has the same centre.
            level, k, (cx, cy), *layer = BACKGROUNDS[n]
            bg = render_level(rom, level, *layer).crop((cx - 120, cy - 80, cx + 120, cy + 80))
            bg = bg.point(lambda v: int(v * k + 0.5))
            card.alpha_composite(bg.convert("RGBA"), (0, 0))
            # text tops as in EoS (DS lines 38 / 89), moved up with the crop
            card.alpha_composite(a, ((240 - a.width) // 2, 38 - 16 - top(a)))
            y = 89 - 16 - top(lines[0])
        elif n in PLACE_CARDS:
            y = (160 - 24 - LINE_GAP * (len(lines) - 1)) // 2
        else:
            card.alpha_composite(a, ((240 - a.width) // 2, 50))
            y = 82
        for b in lines:
            card.alpha_composite(b, ((240 - b.width) // 2, y))
            y += LINE_GAP
        png = OUT / f"chapter{n}.png"
        card.convert("RGB").save(png)
        flat = title.flatten_rgb(card)
        raw, pal, ntiles, ncolors, _ = title.convert_image(
            flat, quantized=title.quantize_gba(flat), max_tiles=MAX_TILES)
        png.with_suffix(".at4px").write_bytes(title.wrap_at4px(raw))
        png.with_suffix(".pal").write_bytes(pal)
        print(f"chapter{n}: {name!r} tiles={ntiles} colors={ncolors}")

    lines = [
        '#include "global.h"',
        '#include "chapter_titles.h"',
        "",
        "/* Generated by tools/make_sky_chapter_cards.py — do not edit. */",
        "#ifdef SKY_STORY",
    ]
    for n in range(1, len(CHAPTERS) + 1):
        base = f"graphics/custom/chapter_cards/chapter{n}"
        lines.append(f'static const u8 sCard{n}Gfx[] = INCBIN_U8("{base}.at4px");')
        lines.append(f'static const u8 sCard{n}Pal[] = INCBIN_U8("{base}.pal");')
    lines.append("")
    lines.append("const ChapterCardAssets gChapterCards[CHAPTER_TITLE_COUNT] = {")
    for n in range(1, len(CHAPTERS) + 1):
        lines.append(f"    {{ sCard{n}Gfx, sCard{n}Pal }},")
    lines.append("};")
    lines.append("#endif")
    GEN_C.write_text("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
