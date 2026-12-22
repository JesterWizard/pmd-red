#!/usr/bin/env python3
"""Explorers of Sky demake: boot screens, title screen and main-menu art.

    tools/make_sky_title_screens.py EOS.nds

From an Explorers of Sky ROM:

  * nintendo / esrb: EoS's boot screens (BACK/n_logo.bgp, BACK/w_esrb.bgp),
    the 240x160 middle of the 256x192 DS pictures.
  * copyright: EoS's copyright notice, from tools/sky_title_capture.py.
  * title: the title card: the bottom screen of EoS's title (level V03P07A's
    cave with the "EXPLORERS OF SKY" sprites, captured from the running game
    by tools/sky_title_capture.py), with the top screen's "Pokemon Mystery
    Dungeon" logo (level S13P01B) shrunk onto it.
  * press_start: the title's "PRESS START" sprite as OBJ tiles (4bpp, its own
    16 colours) over the card, so its blink never touches the picture's
    palette or tiles.
  * menu0..9: main-menu backgrounds, the CGs EoS shows on the DS top screen
    during its top menu (BACK/s09p01a..s09p10a.bgp), scaled to 240x180 and
    cropped to the middle 160 lines.

All are full-colour 8bpp (up to 239 colours, picked in the GBA's 15-bit
colours by convert_title_backgrounds.quantize_gba) with up to MAX_TILES tiles.

Writes graphics/custom/sky_title/<name>.{png,at4px,pal} and src/sky_title_data.c.
The panoramas come from graphics/custom/sky_cutaways (tools/make_sky_cutaways.py).
"""
from __future__ import annotations

import sys
from pathlib import Path

import ndspy.rom
from PIL import Image
from skytemple_files.common.types.file_types import FileType

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
import convert_title_backgrounds as title  # noqa: E402
import make_sky_cutaways  # noqa: E402,F401  (PIL putpalette patch)

OUT = ROOT / "graphics" / "custom" / "sky_title"
CUT = ROOT / "graphics" / "custom" / "sky_cutaways"
GEN_C = ROOT / "src" / "sky_title_data.c"

LOGO_WIDTH = 150
# title card: how far down the DS sprites move to make room for the logo,
# the DS box of "PRESS START" (cropped) and where it goes
EMBLEM_DOWN = 17
PRESS_BOX = (78, 132, 162, 148)
PRESS_Y = 147
# 8bpp tile slots in the sky build (TITLE_BG_8BPP_MAX_TILES, include/bg_control.h):
# the blank tile and up to 600 picture tiles, so nothing is merged.
MAX_TILES = 608


def bgp(rom, name: str) -> Image.Image:
    img = FileType.BGP.deserialize(rom.getFileByName(name)).to_pil()
    img = img.convert("RGB")
    return img.crop((8, 16, 248, 176))


def eos_logo(rom) -> Image.Image:
    """The "Pokemon Mystery Dungeon" logo (RGBA) of level S13P01B, LOGO_WIDTH wide."""
    get = lambda n: rom.getFileByName("MAP_BG/" + n)
    bma = FileType.BMA.deserialize(get("s13p01a.bma"))
    bpc = FileType.BPC.deserialize(get("s13p01a.bpc"))
    pals = FileType.BPL.deserialize(get("s13p01b.bpl")).palettes
    idx = bma.to_pil_single_layer(bpc, pals, [None] * 8, 1).crop((0, 0, 256, 192))
    rgba = idx.convert("RGBA")
    mask = idx.point(lambda v: 0 if v % 16 == 0 else 255).convert("L")
    rgba.putalpha(mask)
    rgba = rgba.crop(rgba.getbbox())
    size = (LOGO_WIDTH, round(rgba.height * LOGO_WIDTH / rgba.width))
    return rgba.resize(size, Image.LANCZOS)


def title_parts() -> tuple[Image.Image, Image.Image, Image.Image]:
    """From EoS's title bottom screen (tools/sky_title_capture.py): the map
    (240x160), the emblem's sprites and "PRESS START" (both 240x160 RGBA)."""
    crop = (8, 0, 248, 160)
    ground = Image.open(OUT / "title_bottom.png").convert("RGBA").crop(crop)
    emblem = Image.open(OUT / "title_bottom_obj.png").convert("RGBA").crop(crop)
    press = Image.new("RGBA", emblem.size, (0, 0, 0, 0))
    ep, pp = emblem.load(), press.load()
    for y in range(PRESS_BOX[1], PRESS_BOX[3]):
        for x in range(PRESS_BOX[0], PRESS_BOX[2]):
            r, g, b, a = ep[x, y]
            if a and g - r < 40:        # the letters; the green behind them stays
                pp[x, y] = (r, g, b, a)
                ep[x, y] = (0, 0, 0, 0)
    return ground, emblem, press.crop(press.getbbox())


def copyright_screen() -> Image.Image:
    """EoS's copyright notice (its two screens' text, one under the other)."""
    out = Image.new("RGB", (240, 160), (0, 0, 0))
    lines = [Image.open(OUT / f"copyright_{n}.png").convert("RGB") for n in ("top", "bottom")]
    lines = [im.crop(im.getbbox()) for im in lines]
    gap = 8
    y = (160 - sum(im.height for im in lines) - gap) // 2
    for im in lines:
        out.paste(im, ((240 - im.width) // 2, y))
        y += im.height + gap
    return out


def split_quantize(im: Image.Image, mask: Image.Image, fg_colors: int = 96,
                   total: int = title.MAX_COLORS) -> Image.Image:
    """Quantize the overlay (mask > 0: logo, emblem, "Press START") and the
    background with separate shares of the 8bpp palette. One palette fitted
    to the whole picture spends nearly every colour on the glow's gradients
    and leaves the emblem's whites and greens speckled. Both shares are
    picked in the GBA's 15-bit colours (title.quantize_gba)."""
    rgb = im.convert("RGB")
    fg_only = {(r >> 3, g >> 3, b >> 3) for (r, g, b), m in
               zip(rgb.get_flattened_data(), mask.get_flattened_data()) if m}
    fg_n = min(fg_colors, len(fg_only))
    bg_mask = mask.point(lambda v: 0 if v else 255)
    out = title.quantize_gba(rgb, total - fg_n, train_mask=bg_mask).convert("RGB")
    fg_mapped = title.quantize_gba(rgb, fg_n, train_mask=mask).convert("RGB")
    out.paste(fg_mapped, (0, 0), mask)
    return out


def overlay_mask(size, parts) -> Image.Image:
    """Opaque pixels of the RGBA overlays at their positions."""
    m = Image.new("L", size, 0)
    for img, pos in parts:
        m.paste(img.getchannel("A").point(lambda a: 255 if a >= 128 else 0), pos,
                img.getchannel("A").point(lambda a: 255 if a >= 128 else 0))
    return m


def write(name: str, im: Image.Image) -> None:
    png = OUT / f"{name}.png"
    im = im.convert("RGB")
    im.save(png)
    raw, pal, ntiles, ncolors, merged = title.convert_image(
        im, quantized=title.quantize_gba(im), max_tiles=MAX_TILES)
    png.with_suffix(".at4px").write_bytes(title.wrap_at4px(raw))
    png.with_suffix(".pal").write_bytes(pal)
    print(f"{name}: tiles={ntiles} colors={ncolors}{' merged' if merged else ''}")


def write_press_start(ps: Image.Image) -> int:
    """The "Press START" text as OBJ tiles: 64x32 pieces side by side (1D
    mapping, 32 tiles each), index 0 transparent, 15 colours picked in GBA
    colours. Returns the padded width."""
    w = (ps.width + 63) // 64 * 64
    canvas = Image.new("RGBA", (w, 32), (0, 0, 0, 0))
    canvas.alpha_composite(ps, ((w - ps.width) // 2, (32 - ps.height) // 2))
    mask = canvas.getchannel("A").point(lambda a: 255 if a >= 128 else 0)
    q = title.quantize_gba(canvas.convert("RGB"), 15, train_mask=mask)
    pal = q.getpalette()
    idx = [v + 1 if m else 0 for v, m in zip(q.get_flattened_data(), mask.get_flattened_data())]
    ncol = max(idx)
    data = bytearray()
    for piece in range(w // 64):
        for ty in range(4):
            for tx in range(8):
                for yy in range(8):
                    row = (ty * 8 + yy) * w + piece * 64 + tx * 8
                    for xx in range(0, 8, 2):
                        data.append(idx[row + xx] | (idx[row + xx + 1] << 4))
    cols = [(0, 0, 0)] + [tuple(pal[i * 3:i * 3 + 3]) for i in range(ncol)]
    cols += [(0, 0, 0)] * (16 - len(cols))
    # tiles stacked in an 8-px-wide PNG; the build makes .4bpp / .gbapal
    sys.path.insert(0, str(ROOT / "tools"))
    from make_sky_opening import save_tiles_png
    save_tiles_png(OUT / "press_start.png", bytes(data), cols)
    print(f"press_start: {w}x32, {ncol} colours")
    return w


def main() -> int:
    rom = ndspy.rom.NintendoDSRom.fromFile(sys.argv[1])
    OUT.mkdir(parents=True, exist_ok=True)

    write("nintendo", bgp(rom, "BACK/n_logo.bgp"))
    write("esrb", bgp(rom, "BACK/w_esrb.bgp"))

    write("copyright", copyright_screen())
    lg = eos_logo(rom)
    card, emblem, ps = title_parts()
    lg_pos = ((240 - lg.width) // 2, 2)
    em_pos = (0, EMBLEM_DOWN)
    card.alpha_composite(lg, lg_pos)
    card.alpha_composite(emblem, em_pos)
    write("title", split_quantize(card, overlay_mask((240, 160), [(lg, lg_pos), (emblem, em_pos)])))
    ps_pos = ((240 - ps.width) // 2, PRESS_Y)
    press_w = write_press_start(ps)
    # the sprites' top left: the text is centred in the 64x32 pieces
    ps_pos = (ps_pos[0] - (press_w - ps.width) // 2, ps_pos[1] - (32 - ps.height) // 2)

    for i in range(10):
        cg = FileType.BGP.deserialize(rom.getFileByName(f"BACK/s09p{i + 1:02d}a.bgp")).to_pil().convert("RGB")
        write(f"menu{i}", cg.resize((240, 180), Image.LANCZOS).crop((0, 10, 240, 170)))

    names = ["nintendo", "esrb", "title", "copyright"]
    lines = [
        '#include "global.h"',
        '#include "sky_story.h"',
        "",
        "/* Generated by tools/make_sky_title_screens.py — do not edit. */",
        "#ifdef SKY_STORY",
    ]
    for n in names:
        ident = "".join(p.capitalize() for p in n.split("_"))
        lines.append(f'static const u8 s{ident}Gfx[] = INCBIN_U8("graphics/custom/sky_title/{n}.at4px");')
        lines.append(f'static const u8 s{ident}Pal[] = INCBIN_U8("graphics/custom/sky_title/{n}.pal");')
    lines.append("")
    lines.append("const SkyCutawayArt gSkyTitleArt[SKY_TITLE_ART_COUNT] = {")
    for n in names:
        ident = "".join(p.capitalize() for p in n.split("_"))
        lines.append(f"    {{ s{ident}Gfx, s{ident}Pal }},")
    lines.append("};")
    lines.append('const u8 gSkyPressStartGfx[] = INCBIN_U8("graphics/custom/sky_title/press_start.4bpp");')
    lines.append('const u16 gSkyPressStartPal[] = INCBIN_U16("graphics/custom/sky_title/press_start.gbapal");')
    lines.append(f"const u8 gSkyPressStartPos[3] = {{ {ps_pos[0]}, {ps_pos[1]}, {press_w // 64} }}; /* x, y, 64x32 pieces */")
    lines.append("#endif")
    GEN_C.write_text("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
