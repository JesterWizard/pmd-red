#!/usr/bin/env python3
"""Explorers of Sky demake: the sentry-duty mini-game's data (EoS QUIZ01,
overlay 14), from an EoS ROM. Writes graphics/custom/sky_sentry/ (the
backdrop and the OBJ sheets, binary) and src/data/sky_sentry_duty_data.h
(the visitor table and the lines), read by src/sky_sentry_duty.c.

    tools/make_sky_sentry_duty.py EOS.nds [--check DIR]

What it reads (documentation/Features/SkyChapter4.md, "Sentry duty"):

  * arm9 SENTRY_DUTY_MONSTER_IDS (NA 0x020A1BB0, pmdsky-debug): the 102
    visitors (101 and a 0 end); the footprint of visitor i is
    GROUND/a{i+1:03d}.wan (64x64, one frame), its hints are text_e.str
    1782 + 4i.. (EoS shows the first two, ~300 and ~700 frames into a round,
    measured in melonDS). Grovyle (EoS excludes him from the choices) is kept
    in the table but never drawn.
  * GROUND/s08p01a1.wan (the cursor brackets, the check, the cross, the red
    arrow) and GROUND/v04p03a1.wan (the clock, the timer's segments, the
    lives icons, the digits): EoS's "type 2" WANs, read as
    tools/make_sky_eos_effects.py reads its effects.
  * MAP_BG/v04p03a (the grate seen from the sentry post, EoS's top screen) and
    MAP_BG/s08p01a (the four answer panels, its bottom screen): composed into
    one 240x160 8bpp backdrop (the GBA has one screen): the grate band on top
    (rows 0-63, centred on the footprint as EoS's camera2 mark (19.5, 16.5)),
    the panels (rows 64-127: four 60x64 in a row, EoS's panel art rebuilt) and a message
    box (rows 128-159).
  * FONT/kaomado.kao (each visitor's Normal face, 40x40 as in EoS). EoS's
    small standing sprite beside the face is left out (no room on one screen).
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from pathlib import Path

import ndspy.rom
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
import convert_title_backgrounds as title  # noqa: E402
import make_sky_eos_effects as fx  # noqa: E402
import convert_eos_wan_to_ax  # noqa: E402,F401  (its Pillow fix: skytemple's putpalette(itertools.chain))

OUT = ROOT / "graphics" / "custom" / "sky_sentry"
HDR = ROOT / "src" / "data" / "sky_sentry_duty_data.h"
MONSTER_IDS = 0x020A1BB0 - 0x02000000   # arm9, NA
NUM_VISITORS = 101
GROVYLE_EOS = 281
HINTS_FIRST = 1782
BAND_H, PANEL_Y, BOX_Y = 64, 64, 128
PANEL_W, PANEL_H = 60, 64     # four panels in a row (EoS: 2x2 on the bottom screen)
FACE = 40                     # EoS's faces at their size
FACE_X, FACE_Y = 10, 4        # the face in its panel


def rgb555(c):
    r, g, b = c[:3]
    return (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10)


def tiles_4bpp(img: Image.Image, pal: list) -> bytes:
    """A P-mode-like image (indices) w x h -> 4bpp GBA tiles in OBJ 1D order."""
    w, h = img.size
    px = img.load()
    out = bytearray()
    for ty in range(h // 8):
        for tx in range(w // 8):
            for y in range(8):
                for x in range(0, 8, 2):
                    a = px[tx * 8 + x, ty * 8 + y]
                    b = px[tx * 8 + x + 1, ty * 8 + y]
                    out.append((a & 15) | ((b & 15) << 4))
    return bytes(out)


def quantize15(img: Image.Image, size):
    """RGBA -> (index image size x size, 16 GBA colours: 0 transparent), centred."""
    canvas = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    canvas.alpha_composite(img, ((size - img.width) // 2, (size - img.height) // 2))
    rgb = Image.new("RGB", canvas.size, (0, 0, 0))
    rgb.paste(canvas, mask=canvas.getchannel("A"))
    q = rgb.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    qp = (q.getpalette() + [0] * 45)[:45]
    pal = [(0, 0, 0)] + [tuple(qp[i * 3:i * 3 + 3]) for i in range(15)]
    idx = Image.new("L", canvas.size, 0)
    a, qd, d = canvas.getchannel("A").load(), q.load(), idx.load()
    for y in range(size):
        for x in range(size):
            if a[x, y] >= 128:
                d[x, y] = qd[x, y] + 1
    return idx, pal


# ---------------------------------------------------------------- EoS pieces

def wan_frame(w: fx.Wan, mf: int) -> Image.Image:
    ps = w.pieces(mf)
    x0 = min(q["x"] for q in ps); y0 = min(q["y"] for q in ps)
    x1 = max(q["x"] + q["w"] for q in ps); y1 = max(q["y"] + q["h"] for q in ps)
    img = Image.new("RGBA", (x1 - x0, y1 - y0), (0, 0, 0, 0))
    # the DS draws a frame's first piece in front (the lowest OAM index): paint
    # them last to first (the check's and the cross's black shadow is a later piece)
    for q in reversed(ps):
        pix = w.piece_pixels(q)
        tw = q["w"] // 8
        for i, v in enumerate(pix):
            if not v:
                continue
            t = i // 64
            xx = (t % tw) * 8 + (i % 64) % 8
            yy = (t // tw) * 8 + (i % 64) // 8
            if q["hflip"]:
                xx = q["w"] - 1 - xx
            if q["vflip"]:
                yy = q["h"] - 1 - yy
            ci = q["pal"] * 16 + v
            c = w.colors[ci] if ci < len(w.colors) else (0, 0, 0)
            img.putpixel((q["x"] - x0 + xx, q["y"] - y0 + yy), tuple(c) + (255,))
    return img


def frames_of(w: fx.Wan) -> list:
    out, mf = [], 0
    while mf < 200:
        try:
            p = w.u32(w.meta + mf * 4)
            if p < 0x10 or p >= len(w.d):
                break
            out.append(wan_frame(w, mf))
        except Exception:
            break
        mf += 1
    return out


def render_level(rom, name):
    from skytemple_files.common.types.file_types import FileType
    bma = FileType.BMA.deserialize(rom.getFileByName(f"MAP_BG/{name}.bma"))
    bpc = FileType.BPC.deserialize(rom.getFileByName(f"MAP_BG/{name}.bpc"))
    bpl = FileType.BPL.deserialize(rom.getFileByName(f"MAP_BG/{name}.bpl"))
    img = bma.to_pil(bpc, bpl, [None] * 8, False, False)
    if isinstance(img, list):
        img = img[0]
    return img.convert("RGB")


# ---------------------------------------------------------------- the backdrop

def nine_slice(src: Image.Image, w: int, h: int, b: int) -> Image.Image:
    out = Image.new("RGBA", (w, h))
    sw, sh = src.size
    # corners
    out.paste(src.crop((0, 0, b, b)), (0, 0))
    out.paste(src.crop((sw - b, 0, sw, b)), (w - b, 0))
    out.paste(src.crop((0, sh - b, b, sh)), (0, h - b))
    out.paste(src.crop((sw - b, sh - b, sw, sh)), (w - b, h - b))
    # edges and middle, stretched (nearest)
    out.paste(src.crop((b, 0, sw - b, b)).resize((w - 2 * b, b), Image.NEAREST), (b, 0))
    out.paste(src.crop((b, sh - b, sw - b, sh)).resize((w - 2 * b, b), Image.NEAREST), (b, h - b))
    out.paste(src.crop((0, b, b, sh - b)).resize((b, h - 2 * b), Image.NEAREST), (0, b))
    out.paste(src.crop((sw - b, b, sw, sh - b)).resize((b, h - 2 * b), Image.NEAREST), (w - b, b))
    out.paste(src.crop((b, b, sw - b, sh - b)).resize((w - 2 * b, h - 2 * b), Image.NEAREST), (b, b))
    return out


def backdrop(rom) -> Image.Image:
    top = render_level(rom, "v04p03a")
    bot = render_level(rom, "s08p01a")
    card = Image.new("RGB", (240, 160), (0, 0, 0))
    # EoS's camera2 mark (19.5, 16.5): the top screen centred on (156, 132);
    # the footprint's 64x64 box is centred there: the band keeps that centre
    cx, cy = 157, 132
    card.paste(top.crop((cx - 120, cy - 32, cx + 120, cy + 32)), (0, 0))
    # the panels' backdrop: the level's brown under its panels
    card.paste(bot.crop((12, 128, 252, 192)), (0, PANEL_Y))
    # one EoS panel (s08p01a: the top left one), its boxes
    panel = bot.crop((10, 2, 126, 69)).convert("RGBA")
    face_box = bot.crop((29, 13, 67, 51))
    lit_box = bot.crop((73, 16, 119, 63))
    # a plain panel: EoS's edges and corners, its green between them
    plain = panel.copy()
    fill = panel.getpixel((14, 30))
    for y in range(8, panel.height - 8):
        for x in range(8, panel.width - 8):
            plain.putpixel((x, y), fill)
    for x in range(8, panel.width - 8):      # the top and bottom edges: a clean column's
        for y in list(range(8)) + list(range(panel.height - 8, panel.height)):
            plain.putpixel((x, y), panel.getpixel((12, y)))
    # the right edge: EoS's lit box (the small sprite's) reaches into it; the left edge,
    # mirrored, has no such line
    left = plain.crop((0, 0, 8, plain.height)).transpose(Image.FLIP_LEFT_RIGHT)
    plain.paste(left, (plain.width - 8, 0))
    # EoS's panel at 58x62: its face box framing the 40x40 face (the name goes under it;
    # no lit box: the small sprites are left out)
    del lit_box
    p = nine_slice(plain, PANEL_W - 2, PANEL_H - 2, 8)
    p.paste(face_box.resize((FACE + 2, FACE + 2), Image.NEAREST), (FACE_X - 2, FACE_Y - 2))
    for i in range(4):
        card.paste(p, (1 + i * PANEL_W, PANEL_Y + 1), p)
    # the message box: EoS's dialogue box colours (the sky textbox's), 2 lines
    box = Image.new("RGB", (240, 32), (24, 24, 32))
    from PIL import ImageDraw
    d = ImageDraw.Draw(box)
    d.rectangle([0, 0, 239, 31], outline=(56, 88, 224))
    d.rectangle([1, 1, 238, 30], outline=(136, 176, 248))
    d.rectangle([2, 2, 237, 29], outline=(40, 64, 168))
    card.paste(box, (0, BOX_Y))
    return card


# ---------------------------------------------------------------- the visitors

def species_consts():
    names = {}
    for hdr in ("include/constants/monster.h", "include/constants/sky_gen4.h"):
        for m in re.finditer(r"#define (MONSTER_[A-Z0-9_]+)\s+(\d+)", (ROOT / hdr).read_text()):
            names[m.group(1)] = int(m.group(2))
    return names


def const_for(name: str, consts: dict) -> str:
    key = "MONSTER_" + re.sub(r"[^A-Z0-9]+", "_", name.upper().replace("♀", "_F").replace("♂", "_M")).strip("_")
    if key not in consts:
        raise SystemExit(f"no Red species constant for {name!r} ({key})")
    return key


def c_text(s: str, speaker: str | None = None) -> str:
    """EoS text -> a C string for the GBA font (\\n kept; tags mapped)."""
    s = re.sub(r"\[CS:V\](.*?)\[CR\]", r"{COLOR CYAN}\1{RESET}", s)   # EoS's [CS:V]: cyan
    s = re.sub(r"\[CS:[A-Z]\](.*?)\[CR\]", r"{COLOR YELLOW_N}\1{RESET}", s)
    s = re.sub(r"\[(?:W|se_play|K|C|P):?[^\]]*\]", "", s)
    s = s.replace("[partner]", "{NAME_1}").replace("[hero]", "{NAME_0}").replace("[kind:]", "%s")
    s = s.replace("[kind:0]", "%s")
    s = s.replace("%s", "{COLOR GREEN}%s{RESET}")   # EoS shows the visitor's species in green
    s = s.strip(" \n")
    # the GBA's one screen: EoS's "on the top screen"
    s = s.replace(" on the top\nscreen, OK?", ", OK?").replace(" on the top screen", "")
    if speaker:
        s = "{COLOR CYAN}" + speaker + "{RESET}: " + s   # EoS: an NPC speaker's name in cyan
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("rom")
    ap.add_argument("--check", help="write PNG previews here")
    a = ap.parse_args()
    from skytemple_files.common.types.file_types import FileType
    rom = ndspy.rom.NintendoDSRom.fromFile(a.rom)
    st = FileType.STR.deserialize(rom.getFileByName("MESSAGE/text_e.str")).strings
    kao = FileType.KAO.deserialize(rom.getFileByName("FONT/kaomado.kao"))
    ids = struct.unpack_from(f"<{NUM_VISITORS}H", rom.arm9, MONSTER_IDS)
    first_name = st.index("Bulbasaur") - 1
    consts = species_consts()
    OUT.mkdir(parents=True, exist_ok=True)
    chk = Path(a.check) if a.check else None
    if chk:
        chk.mkdir(parents=True, exist_ok=True)

    # the backdrop
    card = backdrop(rom)
    flat = title.flatten_rgb(card.convert("RGBA"))
    raw, pal, ntiles, ncolors, _ = title.convert_image(flat, quantized=title.quantize_gba(flat), max_tiles=600)
    (OUT / "backdrop.at4px").write_bytes(title.wrap_at4px(raw))
    (OUT / "backdrop.pal").write_bytes(pal)
    if chk:
        card.save(chk / "backdrop.png")
    print(f"backdrop: {ntiles} tiles, {ncolors} colours")

    # footprints: one colour (EoS draws them black)
    feet = bytearray()
    faces, face_pals = bytearray(), bytearray()
    rows = []
    sheet = Image.new("RGBA", (NUM_VISITORS * 66, 108), (40, 40, 40, 255)) if chk else None
    for i, md in enumerate(ids):
        name = st[first_name + md]
        w = fx.Wan(rom.getFileByName(f"GROUND/a{i + 1:03d}.wan"))
        foot = wan_frame(w, 0)
        fi = Image.new("L", (64, 64), 0)
        fa = foot.getchannel("A")
        fi.paste(1, ((64 - foot.width) // 2, (64 - foot.height) // 2), fa.point(lambda v: 255 if v else 0))
        feet += tiles_4bpp(fi, None)
        # the face (EoS Normal) at its 40x40: 5x5 tiles (the game puts them in a 64x64 OBJ)
        k = kao.get(md - 1, 0)   # kaomado's index is the monster id less one (SkyTemple's portraits)
        face = k.get().convert("RGBA") if k is not None else Image.new("RGBA", (FACE, FACE), (0, 0, 0, 0))
        fidx, fpal = quantize15(face, FACE)
        faces += tiles_4bpp(fidx, None)
        face_pals += b"".join(struct.pack("<H", rgb555(c)) for c in fpal)
        rows.append((const_for(name, consts), md, name, c_text(st[HINTS_FIRST + 4 * i]),
                     c_text(st[HINTS_FIRST + 4 * i + 1])))
        if sheet:
            sheet.paste(foot, (i * 66, 0), foot)
            sheet.paste(face, (i * 66, 66), face)
    (OUT / "footprints.4bpp").write_bytes(bytes(feet))
    (OUT / "faces.4bpp").write_bytes(bytes(faces))
    (OUT / "faces.gbapal").write_bytes(bytes(face_pals))
    for old in ("sprites.4bpp", "sprites.gbapal"):   # the small sprites: no longer used
        (OUT / old).unlink(missing_ok=True)
    if sheet:
        sheet.save(chk / "visitors.png")

    # the UI sheet: one 16-colour OBJ palette for every piece
    s08 = frames_of(fx.Wan(rom.getFileByName("GROUND/s08p01a1.wan")))
    v04 = frames_of(fx.Wan(rom.getFileByName("GROUND/v04p03a1.wan")))
    ui = build_ui(s08, v04, chk)
    (OUT / "ui.4bpp").write_bytes(ui[0])
    (OUT / "ui.gbapal").write_bytes(ui[1])

    write_header(rows, st, ui[2])
    print(f"{len(rows)} visitors; wrote {OUT} and {HDR}")
    return 0


# UI pieces: (name, source, frame index, crop box in the frame or None, OBJ size)
def outlined(im: Image.Image) -> Image.Image:
    """EoS's digit with a 1-pixel black outline all round (EoS's has a shadow on its
    bottom right only, which the GBA's white grate band swallows)."""
    im = im.convert("RGBA")
    out = im.copy()
    w, h = im.size
    a = im.getchannel("A").load()
    for y in range(h):
        for x in range(w):
            if a[x, y] >= 128:
                continue
            if any(0 <= x + dx < w and 0 <= y + dy < h and a[x + dx, y + dy] >= 128
                   for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                out.putpixel((x, y), (0, 0, 0, 255))
    return out


def build_ui(s08, v04, chk):
    pieces = {}

    def find(frames, pred):
        for i, f in enumerate(frames):
            if pred(f):
                return i
        raise SystemExit("ui piece not found")

    # s08p01a1 (frame numbers as listed by this tool): 0 the yellow brackets, 3 the blue
    # ones (the chosen panel), 19 the check, 23 the cross, 24 the red arrow
    def corners(f, tag):
        w, h = f.size
        for k, box in (("tl", (0, 0, w // 2, h // 2)), ("br", (w // 2, h // 2, w, h))):
            q = f.crop(box)
            bb = q.getbbox()
            q = q.crop(bb)
            pieces[f"{tag}_{k}"] = q.crop((0, 0, 16, 16)) if k == "tl" else q.crop((q.width - 16, q.height - 16, q.width, q.height))
    corners(s08[0], "yellow")
    corners(s08[3], "blue")
    pieces["check"] = s08[19].resize((32, 28), Image.NEAREST)
    pieces["cross"] = s08[23].resize((32, 32), Image.NEAREST)
    pieces["arrow"] = s08[24].crop(s08[24].getbbox()).crop((0, 0, 16, 16)) if s08[24].getbbox()[2] - s08[24].getbbox()[0] <= 16 else s08[24].resize((16, 16), Image.NEAREST)
    # v04p03a1: 0 the clock, 1 / 2 the timer's yellow / red segment, 12 a life, 22-31 the
    # digits, 32 '/', 33 'P'
    pieces["clock"] = v04[0]
    pieces["seg_yellow"] = v04[1].crop(v04[1].getbbox())
    pieces["seg_red"] = v04[2].crop(v04[2].getbbox())
    pieces["life"] = v04[12]
    for k in range(12):
        pieces[f"digit{k}"] = outlined(v04[22 + k])

    # one palette for all
    pal = [(0, 0, 0)]
    for im in pieces.values():
        for c in im.convert("RGBA").getdata():
            if c[3] < 128:
                continue
            g = tuple(v & 0xF8 for v in c[:3])
            if g not in pal:
                pal.append(g)
    if len(pal) > 16:
        # merge to 15 colours by quantizing every piece together
        strip = Image.new("RGBA", (sum(i.width for i in pieces.values()), 64), (0, 0, 0, 0))
        x = 0
        for im in pieces.values():
            strip.alpha_composite(im.convert("RGBA"), (x, 0)); x += im.width
        rgb = Image.new("RGB", strip.size, (0, 0, 0)); rgb.paste(strip, mask=strip.getchannel("A"))
        q = rgb.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        qp = (q.getpalette() + [0] * 45)[:45]
        pal = [(0, 0, 0)] + [tuple(v & 0xF8 for v in qp[i * 3:i * 3 + 3]) for i in range(15)]

    def nearest(c):
        return min(range(1, len(pal)), key=lambda j: sum((a - b) ** 2 for a, b in zip(c, pal[j])))

    out, offs = bytearray(), {}
    for name, im in pieces.items():
        im = im.convert("RGBA")
        w = 8 if im.width <= 8 else 16 if im.width <= 16 else 32
        h = 8 if im.height <= 8 else 16 if im.height <= 16 else 32
        idx = Image.new("L", (w, h), 0)
        d = idx.load()
        for y in range(min(h, im.height)):
            for x in range(min(w, im.width)):
                c = im.getpixel((x, y))
                if c[3] >= 128:
                    d[x, y] = nearest(c[:3])
        offs[name] = (len(out) // 32, w, h)
        out += tiles_4bpp(idx, None)
    palb = b"".join(struct.pack("<H", rgb555(c)) for c in pal) + bytes(2 * (16 - len(pal)))
    if chk:
        x = 0
        sheet = Image.new("RGBA", (sum(i.width + 2 for i in pieces.values()), 64), (60, 60, 60, 255))
        for im in pieces.values():
            sheet.alpha_composite(im.convert("RGBA"), (x, 0)); x += im.width + 2
        sheet.save(chk / "ui.png")
    return bytes(out), palb, offs


FIXED = {
    # (C name, string id, speaker)
    "sInstructions": (1751, "Loudred"),
    "sHereComes": (1753, "Loudred"),
    "sWhose": (1754, "partner"),
    "sOutOfTime": (1755, "Loudred"),
    "sTryAgain": (1770, "Loudred"),
    "sFootprintIs": (1771, "hero"),
    "sComeIn": (1772, "Loudred"),
    "sRight": (1775, "Loudred"),
    "sLooksWrong": (1776, "Loudred"),
    "sCorrectIs": (1777, "Loudred"),
    "sKeepWaiting": (1778, "Diglett"),
    "sThatllDo": (1779, "Loudred"),
}


# EoS's own line breaks are kept: src/sky_sentry_duty.c wraps a line that
# is too wide for the GBA's box (BoxText).


def write_header(rows, st, ui_offs):
    L = ["/* Generated by tools/make_sky_sentry_duty.py from an EoS ROM: do not edit. */",
         "/* Explorers of Sky's sentry duty (overlay 14, SENTRY_DUTY_MONSTER_IDS). */", ""]
    for k, (n, w, h) in ui_offs.items():
        L.append(f"#define SENTRY_UI_{k.upper()} {n}   /* {w}x{h} */")
    L.append(f"#define SENTRY_VISITORS {len(rows)}")
    L.append("")
    for cname, (sid, who) in FIXED.items():
        pages = st[sid].split("[C]")
        if who in ("partner", "hero"):
            # EoS: the speaker's name, then the line
            # {NAME_n} has its own colour (a {COLOR} around it would leave the line in it)
            texts = ['"{NAME_%d}: ' % (1 if who == "partner" else 0) + c_text(pg)[1:]
                     for pg in pages]
        else:
            texts = [c_text(pg, who) for pg in pages]
        L.append(f"static const u8 *const {cname}[] = {{ " + ", ".join(f"_({t})" for t in texts) + ", NULL };")
    L.append("")
    L.append("static const struct SentryVisitor sSentryVisitors[SENTRY_VISITORS] = {")
    for const, md, name, h0, h1 in rows:
        L.append(f"    {{ {const}, _({h0}), _({h1}) }},   /* EoS {md} {name} */")
    L.append("};")
    HDR.write_text("\n".join(L) + "\n")


if __name__ == "__main__":
    sys.exit(main())
