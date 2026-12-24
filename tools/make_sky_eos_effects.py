#!/usr/bin/env python3
"""Explorers of Sky demake: EoS's small actor effects, from your own EoS ROM.

    tools/make_sky_eos_effects.py EOS.nds [--out src/data/sky_eos_effects.h]

Reads EFFECT/effect.bin (the effect sprites EoS's scripts start with
SetEffect<actor>(EFFECT_..., 3)) and writes the animations src/sky_actor_effect.c
draws over ground actors (the header is committed, so builds without
baserom.nds have the effects too; with it the build writes it again):

  APPLE_ON_HEAD  (624)  Wigglytuff's apple at dinner (c00a0601)
  EATING         (642)  the crumbs over each eater (c00a0601)
  EATING_SLOW    (643)  the same, for Diglett, Dugtrio, Sunflora and Loudred
  STUCK_IN_YELLOW_WATER* (625-629)  the Hot Spring's bathers (m05a0603, m05a0606)

overlay 10's effect table (EFFECT_ANIMATION_INFO, 28-byte entries) gives each
effect's file in effect.bin and its animation. Those files are WAN sprites of
EoS's "type 2" (shared effect sprites): every frame piece names its tiles
directly; EoS loads each image into its own 128-byte OBJ slot (1D mapping,
128-byte boundary: checked against melonDS's OAM and VRAM at dinner), so a
piece's tile number is its first image. Palettes map directly (OAM palette n
is the file's palette n). The pieces' palettes are merged into one 16-colour
bank here.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

# (C name, EoS effect id)
EFFECTS = [("APPLE_ON_HEAD", 624), ("EATING", 642), ("EATING_SLOW", 643),
           # chapter 5's Hot Spring (m05a0603, m05a0606): bathers in the water, by depth
           ("STUCK_IN_YELLOW_WATER", 625), ("STUCK_IN_YELLOW_WATER_DEEP", 626),
           ("STUCK_IN_YELLOW_WATER_MEDIUM", 627), ("STUCK_IN_YELLOW_WATER_MEDIUM2", 628),
           ("STUCK_IN_YELLOW_WATER_DEEP2", 629),
           # chapter 18: Lapras's ripples as it swims in (m22a1004, blue) and
           # at the shore (m23a1008, gold at sunset)
           ("LAPRAS_RIPPLE", 646), ("LAPRAS_RIPPLE_GOLD", 664)]
EFFECT_TABLE = 0xFAAC       # overlay 10, NA (pmdsky-debug EFFECT_ANIMATION_INFO)
EFFECT_ENTRY = 28
SHAPE_SIZE = {(0, 0): (8, 8), (0, 1): (16, 16), (0, 2): (32, 32), (0, 3): (64, 64),
              (1, 0): (16, 8), (1, 1): (32, 8), (1, 2): (32, 16), (1, 3): (64, 32),
              (2, 0): (8, 16), (2, 1): (8, 32), (2, 2): (16, 32), (2, 3): (32, 64)}


class Wan:
    """A type-2 (effect) WAN, its SIR0 wrapper included."""

    def __init__(self, d: bytes):
        self.d = d
        c = self.u32(4)
        anim, img = self.u32(c), self.u32(c + 4)
        self.meta = self.u32(anim)
        groups = self.u32(anim + 8)
        first_group = self.u32(groups)
        nanim = self.u16(groups + 4)
        self.anims = [self.u32(first_group + i * 4) for i in range(nanim)]
        table, nimg = self.u32(img), self.u16(img + 14)
        slots = b""
        for i in range(nimg):
            p, data = self.u32(table + i * 4), b""
            while True:
                ptr, amount = self.u32(p), self.u16(p + 4)
                if ptr == 0 and amount == 0:
                    break
                data += d[ptr:ptr + amount] if ptr else bytes(amount)
                p += 12
            slots += data + bytes((-len(data)) % 128)
        self.slots = slots + bytes(4096)
        pal_info = self.u32(img + 4)
        cols, n = self.u32(pal_info), self.u16(pal_info + 6)
        self.colors = [tuple(d[cols + i * 4:cols + i * 4 + 3]) for i in range(n)]

    def u32(self, o: int) -> int:
        return struct.unpack_from("<I", self.d, o)[0]

    def u16(self, o: int) -> int:
        return struct.unpack_from("<H", self.d, o)[0]

    def anim(self, i: int) -> list[tuple[int, int, int, int]]:
        """(duration, meta frame, x offset, y offset) per frame"""
        p, out = self.anims[i], []
        while self.d[p]:
            out.append((self.d[p], self.u16(p + 2), *struct.unpack_from("<hh", self.d, p + 4)))
            p += 12
        return out

    def pieces(self, mf: int) -> list[dict]:
        p, out = self.u32(self.meta + mf * 4), []
        while True:
            a0, a1, a2 = self.u16(p + 4), self.u16(p + 6), self.u16(p + 8)
            shape, size = a0 >> 14, a1 >> 14
            w, h = SHAPE_SIZE[(shape, size)]
            y = a0 & 0xFF
            out.append(dict(x=(a1 & 0x1FF) - 256, y=y - 256 if y > 127 else y, shape=shape,
                            size=size, w=w, h=h, unit=a2 & 0x3FF, pal=(a2 >> 12) & 15,
                            hflip=bool(a1 & 0x1000), vflip=bool(a1 & 0x2000)))
            p += 10
            if a1 & 0x800:
                return out

    def piece_pixels(self, q: dict) -> list[int]:
        """the piece's 4bpp tiles (OBJ 1D order) as colour indices, 64 per tile"""
        base, ntiles, out = q["unit"] * 128, q["w"] * q["h"] // 64, []
        for t in range(ntiles):
            for b in self.slots[base + t * 32:base + t * 32 + 32]:
                out += [b & 15, b >> 4]
        return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("rom")
    ap.add_argument("--out", default="src/data/sky_eos_effects.h")
    args = ap.parse_args()

    import ndspy.rom
    from skytemple_files.common.types.file_types import FileType

    rom = ndspy.rom.NintendoDSRom.fromFile(args.rom)
    ov10 = rom.loadArm9Overlays([10])[10].data
    pack = FileType.BIN_PACK.deserialize(rom.getFileByName("EFFECT/effect.bin"))

    palette: list[tuple[int, int, int]] = [(0, 0, 0)]   # 0: transparent
    tiles: list[int] = []                                # colour indices, 64 per tile
    piece_rows, frame_rows, anim_rows = [], [], []
    tile_cache: dict[tuple, int] = {}

    def colour(c: tuple[int, int, int]) -> int:
        c = tuple(v & 0xF8 for v in c)
        if c not in palette:
            if len(palette) >= 16:
                # full: fold to the nearest colour already in (the ripples'
                # blues/golds land on the water/bather blues and yellows)
                return 1 + min(range(len(palette) - 1),
                               key=lambda i: sum((a - b) ** 2 for a, b in zip(c, palette[i + 1])))
            palette.append(c)
        return palette.index(c)

    for name, eid in EFFECTS:
        _typ, file_idx, _unk, anim_idx = struct.unpack_from("<iiii", ov10, EFFECT_TABLE + eid * EFFECT_ENTRY)
        wan = Wan(bytes(pack[file_idx]))
        first_frame = len(frame_rows)
        for dur, mf, ox, oy in wan.anim(anim_idx):
            first_piece = len(piece_rows)
            for q in wan.pieces(mf):
                key = (file_idx, q["unit"], q["pal"], q["w"], q["h"])
                if key not in tile_cache:
                    px = wan.piece_pixels(q)
                    tile_cache[key] = len(tiles) // 64
                    tiles += [0 if v == 0 else colour(wan.colors[(q["pal"] * 16 + v) % len(wan.colors)])
                              for v in px]
                piece_rows.append((q["x"] + ox, q["y"] + oy, q["shape"], q["size"],
                                   int(q["hflip"]) | int(q["vflip"]) << 1, tile_cache[key]))
            frame_rows.append((dur, first_piece, len(piece_rows) - first_piece))
        anim_rows.append((name, first_frame, len(frame_rows) - first_frame))

    out = [
        "/* Generated by tools/make_sky_eos_effects.py from EoS's EFFECT/effect.bin",
        " * (your own baserom.nds): the actor effects src/sky_actor_effect.c draws.",
        " * Committed, like the other converted EoS art, so a build without the ROM",
        " * has them; the build writes it again when baserom.nds is there. Do not edit. */",
        "#define SKY_EOS_EFFECTS_PRESENT 1",
        "",
        f"static const u16 sSkyEffPal[16] = {{ {', '.join(str((c[0] >> 3) | (c[1] >> 3) << 5 | (c[2] >> 3) << 10) for c in palette + [(0, 0, 0)] * (16 - len(palette)))} }};",
        f"#define SKY_EFF_TILES {len(tiles) // 64}",
        "static const u32 sSkyEffTiles[] = {",
    ]
    words = []
    for t in range(len(tiles) // 64):
        for row in range(8):
            v = 0
            for x in range(8):
                v |= tiles[t * 64 + row * 8 + x] << (4 * x)
            words.append(f"0x{v:08X}")
    for i in range(0, len(words), 8):
        out.append("    " + ", ".join(words[i:i + 8]) + ",")
    out.append("};")
    out.append("/* x, y (from the actor's attach point), shape, size, flips (1 h, 2 v), first tile */")
    out.append("static const struct SkyEffPiece sSkyEffPieces[] = {")
    out += [f"    {{ {x}, {y}, {s}, {z}, {f}, {t} }}," for x, y, s, z, f, t in piece_rows]
    out.append("};")
    out.append("/* frames (EoS's own durations, 60 fps), first piece, pieces */")
    out.append("static const struct SkyEffFrame sSkyEffFrames[] = {")
    out += [f"    {{ {d}, {p}, {n} }}," for d, p, n in frame_rows]
    out.append("};")
    out.append("static const struct SkyEffAnim sSkyEffAnims[] = {")
    out.append("    { 0, 0 },   /* SKY_EFFECT_NONE */")
    out += [f"    {{ {f}, {n} }},   /* SKY_EFFECT_{name} */" for name, f, n in anim_rows]
    out.append("};")
    # The Time Gear and its glow (GROUND/v03p06a1.wan, v03p06a2.wan): their frames are one
    # picture on the WAN's four palette rows, and EoS's scenes loop sequence 2 (rows 3, 2,
    # 1, 0, 1, 2, 12 frames each; measured in melonDS at m03a1305). src/sky_actor_effect.c
    # cycles the ornaments' own palettes through the rows.
    from skytemple_files.graphics.wan_wat.model import Wan as ObjWan
    out.append("/* The Time Gear's and its glow's four palette rows (GBA colours), and EoS's")
    out.append(" * loop over them (sequence 2: row, frames) */")
    out.append("static const u16 sSkyTimeGearPals[2][4][16] = {")
    loop = None
    for name in ("v03p06a1", "v03p06a2"):
        wan = ObjWan(bytes(rom.getFileByName(f"GROUND/{name}.wan")))
        pal = [tuple(c[:3]) for c in wan.model.palette.palette]
        rows = []
        for r in range(4):
            cols = [(c[0] >> 3) | (c[1] >> 3) << 5 | (c[2] >> 3) << 10 for c in pal[r * 16:r * 16 + 16]]
            rows.append("{ " + ", ".join(str(v) for v in cols) + " }")
        out.append(f"    {{   /* {name} */")
        out += [f"        {r}," for r in rows]
        out.append("    },")
        seq = [(f.duration, f.frame_id) for f in wan.anim_groups[0][2].frames]
        # each frame shows its picture on palette row = its frame id
        rowseq = [(wan.frames[fid].fragments[0].pal_idx, d) for d, fid in seq]
        if loop is not None and loop != rowseq:
            raise SystemExit("the Time Gear and its glow loop differently")
        loop = rowseq
    out.append("};")
    out.append("static const u8 sSkyTimeGearLoop[][2] = {")
    out += [f"    {{ {r}, {d} }}," for r, d in loop]
    out.append("};")
    Path(args.out).write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"wrote {args.out}: {len(anim_rows)} effects, {len(tiles) // 64} tiles, {len(palette) - 1} colours")
    return 0


if __name__ == "__main__":
    sys.exit(main())
