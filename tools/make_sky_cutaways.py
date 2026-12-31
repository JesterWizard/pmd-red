#!/usr/bin/env python3
"""Render Explorers of Sky second-screen backgrounds as GBA full-screen art.

EoS shows these on the DS top screen (back2_SetGround) or as close-ups. The
GBA has one screen, so the demake shows them as full-screen cutaways
(SPECIAL_PROCESS 0x60, see src/sky_cutaways.c). Each picture is the 240x160
window around the camera mark the EoS script uses.

    tools/make_sky_cutaways.py EOS.nds

Writes graphics/custom/sky_cutaways/<name>.{png,at4px,pal}. Which CG uses
which picture is events/sky/cutaways.cfg (the build makes the C table from it,
tools/event_editor/cutaways.py); a new CG needs no EoS ROM: point its
picture at any PNG.
"""
from __future__ import annotations

import sys
from pathlib import Path

import ndspy.rom
from PIL import Image, ImageChops
from PIL import Image as _I
from skytemple_files.common.types.file_types import FileType

_orig = _I.Image.putpalette
def _pp(self, data, rawmode="RGB"):
    if not isinstance(data, (bytes, bytearray, list)):
        data = list(data)
    return _orig(self, data, rawmode)
_I.Image.putpalette = _pp

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import convert_title_backgrounds as title  # noqa: E402

OUT = ROOT / "graphics" / "custom" / "sky_cutaways"
# 8bpp tile slots in the sky build (TITLE_BG_8BPP_MAX_TILES, include/bg_control.h)
MAX_TILES = 608
# A CG is decompressed into one heap buffer (0x1000 + 64 bytes a tile,
# src/sky_cutaways.c SwapArt) while the ground map stays loaded. Over the
# guild's B1F (streamed, about 107 KB of the 144 KB heap in use) and Treasure
# Town's square a 600-tile picture does not fit, so the chapter-3 bulletin
# board pictures, which EoS shows over g01p03a, keep to this many tiles
# (34 KB). documentation/Features/SkyChapter3.md, "Story CGs".
BOARD_TILES = 480
TILE_BUDGET = {"outlaw_board": BOARD_TILES, "outlaw_board_flipped": BOARD_TILES,
               "drowzee_poster": BOARD_TILES,
               # over the streamed beach (D01P11A, 1651 tiles)
               "sky_flash": 400,
               **{f"sky_flash{i}": 400 for i in range(1, 8)},
               # over the streamed beach at dusk (chapter 18, m22a0903)
               "crossing_sea": BOARD_TILES, "crossing_islet": BOARD_TILES,
               "crossing_sea_far": BOARD_TILES,
               # over chapter 18's streamed Brine Cave maps (480 tiles did not fit: the
               # game reset at the CG; 400 did)
               "brine_carving": 384, "brine_carving_glow": 384,
               # over the guild's B1F, as the board pictures
               "grovyle_picture": BOARD_TILES}

# m12a1201's flash: EoS shows V12P01A's top screen 129 frames (the camera's
# three 3-frame hops, then 120 frames) while its eight Pelipper objects
# (GROUND/v12p01a1..8.wan, m12a1201.ssa's layer 1) fly off with
# Move2PositionOffset; the GBA shows the flight as this many pictures in turn
# (src/sky_cutaways.c, SKY_CG_FLASH_SEQ).
SKY_FLASH_PICTURES = 8
SKY_FLASH_EOS_FRAMES = 129
# (object, tile x, tile y, speed, direction): m12a1201.ssa's layer 1 and the
# script's Move2PositionOffset(speed, dx, dy) lines
PELIPPERS = [(1, 10, 21, 0.5, (-1, -1)), (2, 28.5, 21.5, 0.5, (-1, 1)),
             (3, 7.5, 8, 0.3281, (1, -1)), (4, 9, 16.5, 0.3281, (0, -1)),
             (5, 25, 12.5, 0.3281, (-1, 1)), (6, 16.5, 17.5, 0.1992, (-1, -1)),
             (7, 12, 13.5, 0.1992, (1, -1)), (8, 16.5, 8.5, 0.1992, (1, 1))]


def add_pelippers(rom, im, x0, y0, picture):
    """Draw m12a1201's eight Pelipper over the flash's crop (x0, y0) as they
    are `picture` / SKY_FLASH_PICTURES of the way through EoS's 129 frames
    (speed: pixels a frame along the direction)."""
    import math
    sys.path.insert(0, str(ROOT / "tools"))
    import convert_eos_wan_to_ax as wan
    t = SKY_FLASH_EOS_FRAMES * picture / SKY_FLASH_PICTURES
    layer = Image.new("RGBA", im.size, (0, 0, 0, 0))
    for n, tx, ty, speed, (dx, dy) in PELIPPERS:
        model, groups, _ = wan.object_wan_model(rom.getFileByName(f"GROUND/v12p01a{n}.wan"))
        frame = groups[0][1][0][0]
        d = speed * t / math.hypot(dx, dy)
        x = tx * 8 + dx * d - x0
        y = ty * 8 + dy * d - y0
        wan.render_pose(model, frame.pose, layer, round(x), round(y))
    out = im.convert("RGBA")
    out.alpha_composite(layer)
    return out.convert("RGB")


# (name, EoS level, centre x, centre y in pixels) — centres follow the EoS
# camera marks (camera2_SetPositionMark) or the picture's middle.
CUTAWAYS = [
    ("v28p01a",       "v28p01a", 18 * 8 + 4, 15 * 8 + 4),   # Aegis Cave: the awakening below
    ("sky_day",       "v01p03a", 33 * 8, 9.5 * 8 + 4),
    ("sky_dusk",      "v01p03b", 33 * 8, 9.5 * 8 + 4),
    ("guild_sky",     "v02p01a", 132, 96),
    ("relic_fragment","v01p06b", 21 * 8, 15 * 8),
    ("sunset_sky",    "v26p06a", 19 * 8, 15.5 * 8),
    # chapter 2. back2_SetGround pictures at their camera2 mark; the
    # back_SetGround close-ups from their camera (performer 0 of the scene's
    # layer, where it ends up). v01p08b and v02p03a are tall pictures EoS
    # shows on both screens (back2_SetMode(5): the top screen shows the 192
    # pixels above the camera's), so their crop is moved up from the bottom
    # screen's centre: the gate to the seam between the screens (Wigglytuff's
    # face over the bars), the sentry post by 48 px (the wall over the floor
    # Diglett stands on, y 548).
    ("guild_gate",    "v01p08b", 16 * 8, 41.5 * 8 - 32 - 96),  # m02a0101: performer up 32 px
    ("sentry_grate",  "v02p02a", 19.5 * 8, 17.5 * 8),           # m02a0101 camera2 m2
    ("sentry_post",   "v02p03a", 16 * 8, 69.5 * 8 - 48),        # m02a0104: the pan's end, m0
    ("night_sky",     "v02p06a", 19.5 * 8, 15.5 * 8),       # m02a0113 / m02a1003 camera2 m0
    ("exploration_kit", "v02p08a", 16 * 8, 13.5 * 8),       # m02a0110 layer 2 performer
    # chapter 3: the top-screen pictures at the guild's bulletin boards, at
    # their camera2 marks (all at (19.5, 16.5))
    ("outlaw_board",  "v03p01a", 19.5 * 8, 16.5 * 8),   # m03a0102, m03a0502, m03a0506
    ("outlaw_board_flipped", "v03p02a", 19.5 * 8, 16.5 * 8),  # m03a0502, m03a0506
    ("drowzee_poster", "v03p04a", 19.5 * 8, 16.5 * 8),  # m03a0506
    # chapter 8: the footprint runes at Foggy Forest's end (m09a0601 camera2 m14)
    ("rune_inscription", "v09p01a", 20 * 8, 15.5 * 8),
    # chapter 10b: the sky the hero remembers on the beach (m12a1201: its first frame's middle),
    # with its eight Pelipper flying off (add_pelippers): sky_flash, sky_flash1..7 in turn
    ("sky_flash", "v12p01a", 156, 120),
] + [
    (f"sky_flash{i}", "v12p01a", 156, 120) for i in range(1, SKY_FLASH_PICTURES)
] + [
    # chapter 11: Grovyle's picture at the guild's meeting (m13a0101 camera2 m16)
    ("grovyle_picture", "v13p01a", 19.5 * 8, 17.5 * 8),
    # chapter 18: the night the Lapras crosses (m22a0903 camera2 marks)
    ("crossing_sea",  "v22p01a", 19 * 8, 9.5 * 8),
    ("crossing_islet", "v22p02a", 25 * 8, 9.5 * 8),
    ("crossing_sea_far", "v22p01a", 19 * 8, 9.5 * 8),
    # chapter 18's Brine Cave: the carving in the pattern room (m23a0901 camera2 m3)
    ("brine_carving", "v23p05a", 19.5 * 8, 16.5 * 8),
    ("brine_carving_glow", "v23p05a", 19.5 * 8, 16.5 * 8),
    # chapter 16: the sunrise from the bluff (m20a0205 camera2 m2)
    ("bluff_sunrise", "v21p02a", 20 * 8, 18.5 * 8),
    # chapter 11's M14 part: the underground lake at Quicksand Pit's depths (m14a0601 camera2 m4)
    ("underground_lake", "v14p01a", 34.5 * 8, 17.5 * 8),
    # chapter 19: the hidden island revealed (m24a0301 camera2 m0)
    ("hidden_land_reveal", "v24p07a", 19 * 8, 15.5 * 8),
    # chapter 20: the climb's top-screen pictures (camera2 marks)
    ("v25p01a", "v25p01a", 22.5 * 8, 18.5 * 8),   # m25a0402 m0
    ("v25p02a", "v25p02a", 20 * 8, 12.5 * 8),     # m25a0405 m0
    ("v25p03a", "v25p03a", 19.5 * 8, 16.5 * 8),   # m25a1101 m2
    ("v25p04a", "v25p04a", 19.5 * 8, 16.5 * 8),   # m25a1101 m9
    # chapter 21: the ending's top-screen picture (m26a0102 camera2 m7)
    ("v26p01a", "v26p01a", 19.5 * 8, 16.5 * 8),
] + [
    (f"sunset_sea{i}", "v26p05a", (19.5 + 39 * (i % 3)) * 8, (13.5 + 30 * (i // 3)) * 8)
    for i in range(8)
]


# Pictures stored as raw tiles (600 of them, 37.5 KB of ROM), which the game
# copies straight to VRAM with no heap buffer (src/fullscreen_art.c): for a
# full-detail picture over a map that leaves no room to unpack one, as the
# runes' over the streamed P03P01A (3179 tiles; 160 tiles merged was all that
# fitted unpacked, and looked broken).
RAW_PICTURES = {"rune_inscription"}


def reduce_tiles(q: Image.Image, budget: int) -> Image.Image:
    """Cut the palette image `q` down to `budget` tiles (blank tile 0 counted):
    repeatedly replace the tile whose nearest other tile (in RGB, flips
    allowed) is closest by that tile, so the pictures lose detail evenly
    rather than where convert_image's index-order merge would. Returns the
    picture as the GBA shows it."""
    import numpy as np
    idx = np.asarray(q, dtype=np.int32)
    pal = np.array(q.getpalette()[:768], dtype=np.int32).reshape(-1, 3)
    H, W = idx.shape
    cells = [(ty, tx) for ty in range(H // 8) for tx in range(W // 8)]
    key_of = {}
    uniq = []                      # index tiles (8x8)
    for ty, tx in cells:
        t = idx[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
        if t.tobytes() not in key_of:
            known = None
            for f in (t[:, ::-1], t[::-1, :], t[::-1, ::-1]):
                if f.tobytes() in key_of:
                    known = key_of[f.tobytes()]
                    break
            key_of[t.tobytes()] = known if known is not None else len(uniq)
            if known is None:
                uniq.append(t.copy())
    n = len(uniq)
    if n + 1 <= budget:
        return q
    rgb = np.stack([pal[u].reshape(-1) for u in uniq]).astype(np.float64)
    flips = [np.stack([pal[f(u)].reshape(-1) for u in uniq]).astype(np.float64)
             for f in (lambda u: u, lambda u: u[:, ::-1], lambda u: u[::-1, :], lambda u: u[::-1, ::-1])]
    sq = (rgb ** 2).sum(1)
    dist = np.full((n, n), np.inf)
    for fl in flips:
        d = sq[:, None] + (fl ** 2).sum(1)[None, :] - 2 * rgb @ fl.T
        dist = np.minimum(dist, d)
    np.fill_diagonal(dist, np.inf)
    rep = list(range(n))
    alive = np.ones(n, bool)
    for _ in range(n + 1 - budget):
        i, j = np.unravel_index(np.argmin(dist), dist.shape)
        # j replaces i: i's cells show j (flipped as fits best)
        rep[i] = j
        for k in range(n):
            if rep[k] == i:
                rep[k] = j
        alive[i] = False
        dist[i, :] = np.inf
        dist[:, i] = np.inf
    out = idx.copy()
    for ty, tx in cells:
        t = idx[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8]
        k = key_of[t.tobytes()]
        if rep[k] == k:
            continue
        r = uniq[rep[k]]
        cand = [r, r[:, ::-1], r[::-1, :], r[::-1, ::-1]]
        best = min(cand, key=lambda c: ((pal[c] - pal[t]) ** 2).sum())
        out[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8] = best
    res = Image.fromarray(out.astype(np.uint8), "P")
    res.putpalette(q.getpalette())
    return res


def refine_tiles(q: Image.Image, src: Image.Image, budget: int) -> Image.Image:
    """A closer fit to `src` than reduce_tiles gives when a picture is far over
    budget (dark areas of fine detail all end as one repeated tile): k-means
    over the 8x8 tiles, started from reduce_tiles' picture, each centre
    mapped back to q's palette."""
    import numpy as np
    pal = np.array(q.getpalette()[:768], dtype=np.float32).reshape(-1, 3)
    ncol = int(np.asarray(q).max()) + 1
    pal = pal[:ncol]

    def tiles(a):
        h, w = a.shape[:2]
        return a.reshape(h // 8, 8, w // 8, 8, -1).swapaxes(1, 2).reshape(-1, 8, 8, a.shape[2])

    want = tiles(np.asarray(src.convert("RGB"), dtype=np.float32))
    start = np.asarray(reduce_tiles(q, budget))[:, :, None]
    cent = []
    seen = set()
    for t in tiles(start)[:, :, :, 0]:
        keys = [f.tobytes() for f in (t, t[:, ::-1], t[::-1, :], t[::-1, ::-1])]
        if not seen.intersection(keys):
            seen.add(keys[0])
            cent.append(t)
    cent = np.stack(cent)
    x = want.reshape(len(want), -1)
    xf = [f.reshape(len(want), -1) for f in
          (want, want[:, :, ::-1], want[:, ::-1, :], want[:, ::-1, ::-1])]
    for it in range(12):
        c = pal[cent].reshape(len(cent), -1)
        d = np.stack([(f ** 2).sum(1)[:, None] + (c ** 2).sum(1)[None, :] - 2 * f @ c.T for f in xf])
        flip = d.min(2).argmin(0)
        lab = d.min(0).argmin(1)
        if it == 11:
            break
        for k in range(len(cent)):
            members = np.flatnonzero(lab == k)
            if not len(members):
                continue
            mean = np.mean([xf[flip[i]][i] for i in members], axis=0).reshape(64, 3)
            cent[k] = ((mean[:, None, :] - pal[None]) ** 2).sum(2).argmin(1).reshape(8, 8)
    out = np.zeros((len(want), 8, 8), np.uint8)
    for i in range(len(want)):
        t = cent[lab[i]]
        out[i] = (t, t[:, ::-1], t[::-1, :], t[::-1, ::-1])[flip[i]]
    h, w = np.asarray(q).shape
    res = Image.fromarray(out.reshape(h // 8, w // 8, 8, 8).swapaxes(1, 2).reshape(h, w), "P")
    res.putpalette(q.getpalette())
    return res


# Levels whose upper layer EoS adds to the lower one (light: black adds
# nothing), not pasted over it: v12p01a's flares over the sky.
ADDITIVE_UPPER = {"v12p01a"}

# Pictures of a level as it lights up (the pattern glowing on the cave wall,
# m23a1003's effect 668): the upper layer's opaque pixels are boosted by this
# factor, the rest stays the normal composite.
GLOW_UPPER = {"brine_carving_glow": 1.25}

# Cutaways taken from a later palette/BPA frame than frame 0: the lake's
# glow at its brightest (frame 5 of v14p01a's palette animation), so the
# light on the water reads as thick as EoS's peak frame.
CUTAWAY_FRAMES = {"underground_lake": 5}

# The crossing's Lapras on the top screen (m22a0903's sectors 1-3): objects
# EoS shows over v22p01a/v22p02a, at their MovePositionMark targets:
# (WAN file, pose frame, world x, world y in pixels).
CROSSING_OBJECTS = {
    "crossing_sea": [("v22p01a1", 0, 12 * 8, 16.5 * 8)],
    "crossing_islet": [("v22p02a2", 0, 34 * 8, 18.5 * 8), ("v22p02a1", 0, 34 * 8, 18.5 * 8)],
    # the third look (m22a0903's m7 -> m8): further on to the right
    "crossing_sea_far": [("v22p01a1", 0, 29.5 * 8, 16.5 * 8)],
}


def add_crossing_objects(rom, im, x0, y0, slug):
    """Draw the crossing's top-screen objects (Lapras and its wake) over the
    crop, as m22a0903 shows them (cf. add_pelippers)."""
    sys.path.insert(0, str(ROOT / "tools"))
    import convert_eos_wan_to_ax as wan
    layer = Image.new("RGBA", im.size, (0, 0, 0, 0))
    for name, frame_no, wx, wy in CROSSING_OBJECTS[slug]:
        model, groups, _ = wan.object_wan_model(rom.getFileByName(f"GROUND/{name}.wan"))
        frame = groups[0][1][0][frame_no]
        wan.render_pose(model, frame.pose, layer, round(wx - x0), round(wy - y0))
    out = im.convert("RGBA")
    out.alpha_composite(layer)
    return out.convert("RGB")


def add_upper_layer(bma, bpc, bpl, bpas):
    """The map with its upper layer (BPC layer 0, BMA layer1) added to the lower."""
    cw, ch = 8 * bma.tiling_width, 8 * bma.tiling_height
    size = (bma.map_width_chunks * cw, bma.map_height_chunks * ch)
    layers = []
    for bpc_layer, ids in ((1, bma.layer0), (0, bma.layer1)):
        chunks = bpc.chunks_animated_to_pil(bpc_layer, bpl.palettes, bpas, 1)[0]
        im = Image.new("P", size)
        im.putpalette(chunks.getpalette())
        for i, mt in enumerate(ids):
            at = (i % bma.map_width_chunks * cw, i // bma.map_width_chunks * ch)
            im.paste(chunks.crop((0, mt * ch, cw, mt * ch + ch)), at)
        layers.append(im)
    lower, upper = layers
    # colour 0 of each 16-colour palette is see-through
    mask = Image.frombytes("L", size, bytes(255 if c % 16 else 0 for c in upper.tobytes()))
    light = Image.new("RGB", size)
    light.paste(upper.convert("RGB"), (0, 0), mask)
    return ImageChops.add(lower.convert("RGB"), light)


def glow_upper_layer(bma, bpc, bpl, bpas, factor):
    """The normal composite, with the upper layer's opaque pixels boosted by
    `factor` (the cave-wall pattern glowing, m23a1003's effect 668)."""
    import numpy as np
    cw, ch = 8 * bma.tiling_width, 8 * bma.tiling_height
    size = (bma.map_width_chunks * cw, bma.map_height_chunks * ch)
    layers = []
    for bpc_layer, ids in ((1, bma.layer0), (0, bma.layer1)):
        chunks = bpc.chunks_animated_to_pil(bpc_layer, bpl.palettes, bpas, 1)[0]
        im = Image.new("P", size)
        im.putpalette(chunks.getpalette())
        for i, mt in enumerate(ids):
            at = (i % bma.map_width_chunks * cw, i // bma.map_width_chunks * ch)
            im.paste(chunks.crop((0, mt * ch, cw, mt * ch + ch)), at)
        layers.append(im)
    lower_p, upper_p = layers
    lower = np.asarray(lower_p.convert("RGB")).astype(np.float32)
    upper = np.asarray(upper_p.convert("RGB")).astype(np.float32)
    mask = (np.asarray(upper_p) % 16) != 0
    out = lower.copy()
    out[mask] = np.clip(upper[mask] * factor, 0, 255)
    return Image.fromarray(out.astype(np.uint8))


def render(rom, files, name, frame=0, glow=None):
    def pick(ext):
        for cand in (f"MAP_BG/{name}.{ext}", f"MAP_BG/{name[:-1]}.{ext}"):
            if cand in files:
                return cand
        raise SystemExit(name)
    bma = FileType.BMA.deserialize(rom.getFileByName(f"MAP_BG/{name}.bma"))
    bpc = FileType.BPC.deserialize(rom.getFileByName(pick("bpc")))
    bpl = FileType.BPL.deserialize(rom.getFileByName(pick("bpl")))
    bpas = []
    for slot in range(8):
        n = f"MAP_BG/{name}{slot + 1}.bpa"
        bpas.append(FileType.BPA.deserialize(rom.getFileByName(n)) if n in files else None)
    if name in ADDITIVE_UPPER:
        return add_upper_layer(bma, bpc, bpl, bpas)
    if glow:
        return glow_upper_layer(bma, bpc, bpl, bpas, glow)
    img = bma.to_pil(bpc, bpl, bpas, False, False)
    if isinstance(img, list):
        img = img[min(frame, len(img) - 1)]
    return img.convert("RGB")


def main() -> int:
    rom = ndspy.rom.NintendoDSRom.fromFile(sys.argv[1])
    files = set()

    def walk(folder, prefix=""):
        for f in folder.files:
            files.add(prefix + f)
        for n, sub in folder.folders:
            walk(sub, prefix + n + "/")

    walk(rom.filenames)
    OUT.mkdir(parents=True, exist_ok=True)
    cache = {}
    only = set(sys.argv[2:])   # optional: just these pictures
    for slug, level, cx, cy in CUTAWAYS:
        if only and slug not in only:
            continue
        if slug in GLOW_UPPER:
            src = render(rom, files, level, glow=GLOW_UPPER[slug])
        else:
            if level not in cache:
                cache[level] = render(rom, files, level, CUTAWAY_FRAMES.get(slug, 0))
            src = cache[level]
        x0 = int(min(max(cx - 120, 0), src.width - 240))
        y0 = int(min(max(cy - 80, 0), src.height - 160))
        im = src.crop((x0, y0, x0 + 240, y0 + 160))
        if slug in CROSSING_OBJECTS:
            im = add_crossing_objects(rom, im, x0, y0, slug)
        if slug.startswith("sky_flash"):
            im = add_pelippers(rom, im, x0, y0, int(slug[9:] or 0))
        if slug.startswith("sunset_sea"):
            # EoS stacks the sunset sky (top screen) over the sea (bottom
            # screen): keep the horizon from the sky and the waves below it.
            if "v26p06a" not in cache:
                cache["v26p06a"] = render(rom, files, "v26p06a")
            sky = cache["v26p06a"]
            sx = (sky.width - 240) // 2
            stack = Image.new("RGB", (240, 160))
            stack.paste(sky.crop((sx, 92, sx + 240, 172)), (0, 0))
            stack.paste(im.crop((0, 0, 240, 80)), (0, 80))
            im = stack
        png = OUT / f"{slug}.png"
        q = title.quantize_gba(im)
        if slug in TILE_BUDGET:
            # the PNG is then the reduced picture, as the GBA shows it
            fit = refine_tiles if slug.startswith("brine_carving") else None
            q = fit(q, im, TILE_BUDGET[slug]) if fit else reduce_tiles(q, TILE_BUDGET[slug])
            im = q.convert("RGB")
        im.save(png)
        if slug in RAW_PICTURES:
            _, pal, _, ncolors, _ = title.convert_image(im, quantized=q, max_tiles=MAX_TILES)
            pal_index = q.tobytes()
            tiles = b"".join(pal_index[(ty * 8 + y) * 240 + tx * 8:(ty * 8 + y) * 240 + tx * 8 + 8]
                             for ty in range(20) for tx in range(30) for y in range(8))
            png.with_suffix(".at4px").write_bytes(b"RAW8" + tiles)
            png.with_suffix(".pal").write_bytes(pal)
            print(f"{slug}: {level} raw colors={ncolors}")
            continue
        raw, pal, ntiles, ncolors, merged = title.convert_image(
            im, quantized=q, max_tiles=TILE_BUDGET.get(slug, MAX_TILES))
        png.with_suffix(".at4px").write_bytes(title.wrap_at4px(raw))
        png.with_suffix(".pal").write_bytes(pal)
        print(f"{slug}: {level} tiles={ntiles} colors={ncolors}{' merged' if merged else ''}")

    return 0


if __name__ == "__main__":
    sys.exit(main())
