#!/usr/bin/env python3
"""Convert an Explorers of Sky ground map (MAP_BG/<name>.bpc/.bma/.bpl/.bpa)
into Rescue Team ground-map files (data/map_bg/<STEM>.bpl, <STEM>c.bpc,
<STEM>m.bma).

The conversion is lossless: EoS and RT both use 4bpp 8x8 tiles, 3x3-tile
chunks and 16-colour palettes, so tiles, palettes and chunk layouts are copied
rather than re-quantized.

  * Both EoS BPC layers (and frame 0 of their BPA tile animations) are merged
    into the single RT tile pool; both chunk sets into one RT chunk list.
  * EoS BMA layer1 (upper) -> RT BMA layer0, EoS layer0 (lower) -> RT layer1,
    matching the RT dual-layer convention used by Spinda's Cafe (layer0 = BG2,
    drawn in front of sprites; layer1 = BG3, behind them).
  * Maps with more than 1024 tiles are streamed by src/ground_bg_tile_stream.c,
    which treats tilemap bits 0-11 as a source tile id (up to 4096 tiles in the
    sky build) and has no flip bits; for those, flipped tiles are baked into
    the pool.
  * Palette animations are kept (RT's BPL has EoS's layout) unless
    --no-palette-animation. On maps that fit
    VRAM, up to two animated BPAs keep their animation (RT BPA slots 0/1,
    written as data/map_bg_anim/<STEM>1.bpa / <STEM>2.bpa); further BPAs use
    frame 0. On streamed maps the animated BPAs' tiles (one per flip used)
    get pool ids of their own, frame 0 in the BPC and the other frames in
    data/map_bg_anim/<STEM>1.bpa in the streamer's layout (stream BPA), which
    re-uploads the visible ones on each frame (--no-stream-anim: frame 0
    only).
  * Collision comes from the EoS BMA's first collision layer.
  * --crop-chunks X Y W H keeps only that rectangle of the EoS map (and only
    the tiles its chunks use): for a level larger than what its scripts show
    (p15p01a) or one whose every screen needs too many tiles (v03p09a).
  * --upper-only keeps only EoS's upper layer, as a one-layer map: for a
    picture whose upper layer is opaque everywhere (the lower one never
    shows) and whose two layers do not fit one view's VRAM (v14p03a); it
    refuses a map whose upper layer has a transparent pixel.

The EoS ROM is never copied into the repository; only the converted map files
are written. Usage:

    tools/convert_eos_ground_map.py EOS.nds d01p11b SKYBEACH [--render out.png]
"""

from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path
from types import SimpleNamespace

import ndspy.rom
from PIL import Image
from skytemple_files.common.types.file_types import FileType

ROOT = Path(__file__).resolve().parents[1]
CHUNK = 3
MAX_PALETTES = 14          # SubStruct_52C.unk2 for dual-layer ground maps
SINGLE_LAYER_PALETTES = 13  # SubStruct_52C.unk2 for one-layer maps (unk0 1); the rest load white
VRAM_TILE_SLOTS = 1024     # SubStruct_52C.unk6
STREAM_MAX_TILES = 4096    # GROUND_STREAM_MAX_SOURCE_TILES (sky build; 12-bit ids)
STREAM_ANIM_MAX_GROUPS = 2  # src/ground_bg_tile_stream.c
STREAM_ANIM_MAX_FRAMES = 10


def flip_tile(tile: bytes, fx: bool, fy: bool) -> bytes:
    px = []
    for b in tile:
        px.append(b & 0xF)
        px.append(b >> 4)
    rows = [px[r * 8:(r + 1) * 8] for r in range(8)]
    if fx:
        rows = [row[::-1] for row in rows]
    if fy:
        rows = rows[::-1]
    flat = [p for row in rows for p in row]
    return bytes(flat[i * 2] | (flat[i * 2 + 1] << 4) for i in range(32))


def load_eos(rom: ndspy.rom.NintendoDSRom, name: str):
    files = set()

    def walk(folder, prefix=""):
        for f in folder.files:
            files.add(prefix + f)
        for n, sub in folder.folders:
            walk(sub, prefix + n + "/")

    walk(rom.filenames)

    def pick(ext: str) -> str:
        for cand in (f"MAP_BG/{name}.{ext}", f"MAP_BG/{name[:-1]}.{ext}"):
            if cand in files:
                return cand
        raise SystemExit(f"no {ext} for {name}")

    bpc = FileType.BPC.deserialize(rom.getFileByName(pick("bpc")))
    bma = FileType.BMA.deserialize(rom.getFileByName(f"MAP_BG/{name}.bma"))
    bpl = FileType.BPL.deserialize(rom.getFileByName(pick("bpl")))
    bpas = []
    for slot in range(8):
        n = f"MAP_BG/{name}{slot + 1}.bpa"
        if n not in files:
            n = f"MAP_BG/{name[:-1]}{slot + 1}.bpa"
        bpas.append(FileType.BPA.deserialize(rom.getFileByName(n)) if n in files else None)
    return bpc, bma, bpl, bpas


def layer_tiles(bpc, layer: int, bpas) -> list[bytes]:
    """Tiles of one BPC layer (index 0 = null) followed by BPA frame-0 tiles."""
    tiles = list(bpc.layers[layer].tiles)
    for bpa in bpc.get_bpas_for_layer(layer, bpas):
        tiles += list(bpa.tiles_for_frame(0))
    return tiles


def _patch_putpalette() -> None:
    """skytemple hands Pillow an iterator as the palette; newer Pillow wants a
    sequence (as tools/make_sky_cutaways.py)."""
    orig = Image.Image.putpalette
    if not getattr(orig, "_sky_patched", False):
        def putpalette(self, data, rawmode="RGB"):
            if not isinstance(data, (bytes, bytearray, list)):
                data = list(data)
            return orig(self, data, rawmode)
        putpalette._sky_patched = True
        Image.Image.putpalette = putpalette


def load_dungeon_level(rom: ndspy.rom.NintendoDSRom, name: str, level: str):
    """A level EoS draws with a dungeon tileset (level_list mapty 10: the rest
    stops in the middle of a dungeon). Its MAP_BG `name`.bma only says where
    floor, wall and water are (its own BPC is placeholder art); the look is the
    tileset overlay11 maps `level` to. Returns that as (bpc, bma, bpl, bpas),
    the shape load_eos returns, with one layer."""
    from skytemple_files.common.ppmdu_config.data import Pmd2Data
    from skytemple_files.common.util import get_ppmdu_config_for_rom
    from skytemple_files.graphics.dma.dma_drawer import DmaDrawer
    from skytemple_files.hardcoded.dungeons import HardcodedDungeons
    from skytemple_files.hardcoded.ground_dungeon_tilesets import (
        HardcodedGroundDungeonTilesets, resolve_mapping_for_level)

    _patch_putpalette()
    cfg: Pmd2Data = get_ppmdu_config_for_rom(rom)
    levels = {l.name: l for l in cfg.script_data.level_list}
    ov11 = rom.loadArm9Overlays([11])[11].data
    dma, dpc, dpci, dpl, dpla, fixed_room = resolve_mapping_for_level(
        levels[level], HardcodedGroundDungeonTilesets.get_ground_dungeon_tilesets(ov11, cfg),
        FileType.MAPPA_BIN.deserialize(rom.getFileByName("BALANCE/mappa_s.bin")),
        FileType.FIXED_BIN.deserialize(rom.getFileByName("BALANCE/fixed.bin"), static_data=cfg),
        FileType.DUNGEON_BIN.deserialize(rom.getFileByName("DUNGEON/dungeon.bin"), cfg),
        HardcodedDungeons.get_dungeon_list(rom.arm9, cfg))
    bma = FileType.BMA.deserialize(rom.getFileByName(f"MAP_BG/{name}.bma"))
    drawer = DmaDrawer(dma)
    if fixed_room:
        # mapty 11: the fixed floor itself, with the game's 5-tile rim (the BMA
        # is placeholder art of another size)
        rules = drawer.rules_from_fixed_room(fixed_room)
        bma.map_width_chunks, bma.map_height_chunks = len(rules[0]), len(rules)
        bma.map_width_camera, bma.map_height_camera = len(rules[0]) * 3, len(rules) * 3
        bma.number_of_collision_layers, bma.collision, bma.collision2 = 0, None, None
        bma.unknown_data_block = None
    else:
        rules = drawer.rules_from_bma(bma.layer0, bma.map_width_chunks)
    rows = drawer.get_mappings_for_rules(rules, treat_outside_as_wall=True, variation_index=0)
    bma.layer0 = [c for row in rows for c in row]
    bma.layer1 = None
    bma.number_of_layers = 1
    layer = SimpleNamespace(tiles=[bytes(t) for t in dpci.tiles],
                            tilemap=[e for chunk in dpc.chunks for e in chunk])
    bpc = SimpleNamespace(number_of_layers=1, layers=[layer], get_bpas_for_layer=lambda i, b: [])

    # DPL palettes, with the DPLA's animated colour sets on palettes 10 and 11
    # turned into BPL palette animations.
    palettes = [list(p) for p in dpl.palettes]
    specs = [SimpleNamespace(duration_per_frame=0, number_of_frames=0) for _ in palettes]
    frames: list[list[int]] = []
    for k in range(2):
        pal = 10 + k
        colors = dpla.colors[k * 16 + 1:(k + 1) * 16]
        n = max((len(c) // 3 for c in colors), default=0)
        if not n:
            continue
        def colour(c, i, f):
            return c[f % (len(c) // 3) * 3:][:3] if c else palettes[pal][i * 3:i * 3 + 3]
        anim = [[v for i, c in enumerate(colors, 1) for v in colour(c, i, f)] for f in range(n)]
        palettes[pal][3:] = anim[0]
        if n > 1:
            specs[pal] = SimpleNamespace(
                duration_per_frame=dpla.durations_per_frame_for_colors[k * 16 + 1], number_of_frames=n)
            frames += anim
    bpl = SimpleNamespace(palettes=palettes, has_palette_animation=bool(frames),
                          animation_specs=specs, animation_palette=frames)
    return bpc, bma, bpl, []


def crop_bma(bma, crop: tuple[int, int, int, int] | None) -> None:
    """Keep only the chunks `crop` = (x, y, width, height) of the BMA (both
    layers, collision): for an EoS level that is larger than what its scripts
    show (p15p01a: 60x40 chunks, 19x12 drawn) or whose full view does not fit
    the GBA's tiles (v03p09a: cut to what its camera shows)."""
    if not crop:
        return
    x0, y0, w, h = crop

    def cut(cells, width, x0, y0, w, h):
        if cells is None:
            return None
        return [cells[(y0 + y) * width + x0 + x] for y in range(h) for x in range(w)]

    W, Wc = bma.map_width_chunks, bma.map_width_camera
    bma.layer0 = cut(bma.layer0, W, x0, y0, w, h)
    bma.layer1 = cut(bma.layer1, W, x0, y0, w, h)
    for attr in ("collision", "collision2", "unknown_data_block"):
        setattr(bma, attr, cut(getattr(bma, attr), Wc, x0 * CHUNK, y0 * CHUNK, w * CHUNK, h * CHUNK))
    bma.map_width_chunks, bma.map_height_chunks = w, h
    bma.map_width_camera, bma.map_height_camera = w * CHUNK, h * CHUNK


def convert(rom_path: Path, name: str, stem: str, render: Path | None,
            palette_animation: bool = True, crop: tuple[int, int, int, int] | None = None,
            upper_only: bool = False, stream_anim: bool = True,
            dungeon_level: str | None = None) -> None:
    rom = ndspy.rom.NintendoDSRom.fromFile(str(rom_path))
    bpc, bma, bpl, bpas = (load_dungeon_level(rom, name, dungeon_level) if dungeon_level
                           else load_eos(rom, name))
    crop_bma(bma, crop)

    # BMA layer -> BPC layer (skytemple: BMA layer0 is the LOWER layer, which
    # is BPC layer 1 when there are two BPC layers).
    if bpc.number_of_layers == 1:
        sources = [("lower", 0, bma.layer0)]
    elif upper_only:
        tiles, tilemap = layer_tiles(bpc, 0, bpas), bpc.layers[0].tilemap
        for c in set(bma.layer1):
            for e in tilemap[c * 9:(c + 1) * 9]:
                t = bytes(tiles[e.idx]) if e.idx < len(tiles) else bytes(32)
                if any((b & 15) == 0 or (b >> 4) == 0 for b in t):
                    raise SystemExit(f"{name}: --upper-only, but its upper layer has transparent pixels")
        sources = [("lower", 0, bma.layer1)]
    else:
        sources = [("upper", 0, bma.layer1), ("lower", 1, bma.layer0)]

    # Pass 1: collect (tile bytes, flip) usages to decide on flip baking.
    # A cropped map keeps only the chunks its BMA still uses, and counts the
    # distinct tiles of those.
    used_chunks = None
    if crop:
        used_chunks = {layer: set(bma_layer) for _, layer, bma_layer in sources}
    raw_entries = 0
    distinct = set()
    for _, layer, _ in sources:
        if used_chunks is None:
            raw_entries += len(layer_tiles(bpc, layer, bpas)) - 1
            continue
        tiles = layer_tiles(bpc, layer, bpas)
        tilemap = bpc.layers[layer].tilemap
        for c in used_chunks[layer]:
            for e in tilemap[c * 9:(c + 1) * 9]:
                distinct.add(bytes(tiles[e.idx]) if e.idx < len(tiles) else bytes(32))
    if used_chunks is not None:
        distinct.discard(bytes(32))
        raw_entries = len(distinct)
    # Dual-layer maps (conversion-table unk0 6) get 1024 VRAM tile slots;
    # single-layer maps use the default config with 0x380 slots.
    vram_slots = VRAM_TILE_SLOTS if len(sources) == 2 else 0x380
    bake_flips = raw_entries + 1 > vram_slots

    used_pals = set()
    pool: list[bytes] = [bytes(32)]
    pool_index: dict[bytes, int] = {bytes(32): 0}

    def pool_add(t: bytes) -> int:
        idx = pool_index.get(t)
        if idx is None:
            idx = len(pool)
            pool.append(t)
            pool_index[t] = idx
        return idx

    chunks: list[list[int]] = [[0] * 9]
    chunk_index: dict[tuple[int, ...], int] = {tuple([0] * 9): 0}
    rt_layers: dict[str, list[int]] = {}

    # Animated BPAs (non-streamed maps only): RT has two animated slots whose
    # tiles sit right after the static pool in VRAM (ground_bg.c), so their
    # tiles are not pooled; chunk entries point at slot positions, resolved
    # once the static pool size is known.
    anim_slots: list = []          # (bpa, n_tiles)
    layer_bpa_ranges: dict = {}    # layer -> [(first idx, bpa, slot or None, stream group or None)]
    # Streamed maps: each animated BPA is a stream animation group. Its tiles
    # (one per flip a chunk uses, frames 1.. flipped the same way) get pool
    # ids of their own after the static pool, frame 0 in the BPC, the other
    # frames in <STEM>1.bpa (stream layout, see below); the streamer
    # re-uploads the visible ones when the frame changes.
    stream_groups: list = []       # [bpa, {frames key: variant index}, [frames]]
    for _, layer, _ in sources:
        first = len(bpc.layers[layer].tiles)
        ranges = []
        for bpa in bpc.get_bpas_for_layer(layer, bpas):
            slot = group = None
            if not bake_flips and bpa.number_of_frames > 1 and len(anim_slots) < 2:
                slot = len(anim_slots)
                anim_slots.append((bpa, bpa.number_of_tiles))
            elif bake_flips and bpa.number_of_frames > 1 and stream_anim:
                group = len(stream_groups)
                stream_groups.append([bpa, {}, []])
            ranges.append((first, bpa, slot, group))
            first += bpa.number_of_tiles
        layer_bpa_ranges[layer] = ranges

    def anim_ref(layer: int, idx: int):
        for first, bpa, slot, _ in layer_bpa_ranges[layer]:
            if slot is not None and first <= idx < first + bpa.number_of_tiles:
                return slot, idx - first
        return None

    def stream_ref(layer: int, idx: int, fx: bool, fy: bool):
        for first, bpa, _, group in layer_bpa_ranges[layer]:
            if group is not None and first <= idx < first + bpa.number_of_tiles:
                g = stream_groups[group]
                frames = tuple(flip_tile(bytes(bpa.tiles_for_frame(f)[idx - first]), fx, fy)
                               for f in range(bpa.number_of_frames))
                v = g[1].get(frames)
                if v is None:
                    v = g[1][frames] = len(g[2])
                    g[2].append(frames)
                return group, v
        return None

    for label, layer, bma_layer in sources:
        tiles = layer_tiles(bpc, layer, bpas)
        tilemap = bpc.layers[layer].tilemap
        n_chunks = len(tilemap) // 9
        remap = [0] * n_chunks
        for c in range(1, n_chunks):
            if used_chunks is not None and c not in used_chunks[layer]:
                continue
            out = []
            for e in tilemap[c * 9:(c + 1) * 9]:
                used_pals.add(e.pal_idx)
                t = bytes(tiles[e.idx]) if e.idx < len(tiles) else bytes(32)
                ref = anim_ref(layer, e.idx)
                if ref is not None:
                    out.append(("anim", ref[0], ref[1], (e.pal_idx << 12) | (e.flip_y << 11) | (e.flip_x << 10)))
                    continue
                sref = stream_ref(layer, e.idx, e.flip_x, e.flip_y) if stream_groups else None
                if sref is not None:
                    out.append(("stream", sref[0], sref[1], e.pal_idx << 12))
                    continue
                if bake_flips:
                    t = flip_tile(t, e.flip_x, e.flip_y)
                    tid = pool_add(t)
                    entry = (e.pal_idx << 12) | tid
                else:
                    tid = pool_add(t)
                    entry = (e.pal_idx << 12) | (e.flip_y << 11) | (e.flip_x << 10) | tid
                out.append(entry)
            key = tuple(out)
            if key not in chunk_index:
                chunk_index[key] = len(chunks)
                chunks.append(out)
            remap[c] = chunk_index[key]
        rt_layers[label] = [remap[i] if i < n_chunks else 0 for i in bma_layer]

    # stream animation groups: their frame-0 tiles follow the static pool
    group_first = []
    for g in stream_groups:
        group_first.append(len(pool))
        pool += [frames[0] for frames in g[2]]
    n_tiles = len(pool)
    slot_base = [n_tiles, n_tiles + (anim_slots[0][1] if anim_slots else 0)]

    def resolve(entry):
        if isinstance(entry, tuple):
            kind, slot, k, flags = entry
            if kind == "stream":
                return flags | (group_first[slot] + k)
            return flags | (slot_base[slot] + k)
        return entry
    chunks = [[resolve(e) for e in ch] for ch in chunks]
    anim_tiles = sum(n for _, n in anim_slots)
    limit = STREAM_MAX_TILES if bake_flips else vram_slots - anim_tiles
    if n_tiles > limit:
        raise SystemExit(f"{name}: {n_tiles} tiles > {limit}")
    if (not bake_flips) and n_tiles > 1023:
        raise SystemExit(f"{name}: tile ids exceed 10 bits")
    n_pals = max(used_pals) + 1
    if n_pals > MAX_PALETTES:
        raise SystemExit(f"{name}: uses {n_pals} palettes > {MAX_PALETTES}")

    out_dir = ROOT / "data" / "map_bg"
    # BPL: u16 count, u16 anim flag, colours 1..15 of each palette, then (if
    # animated) one {s16 duration, s16 frames} per palette and the animation
    # frames (15 colours each) in palette order: the same layout as EoS.
    anims = []
    if bpl.has_palette_animation and palette_animation:
        frames = list(bpl.animation_palette)
        pos = 0
        for p, spec in enumerate(bpl.animation_specs):
            n = spec.number_of_frames
            if p < n_pals:
                anims.append((spec.duration_per_frame, n, frames[pos:pos + n]))
            pos += n
        if not any(n for _, n, _ in anims):
            anims = []
    bpl_data = bytearray(struct.pack("<HH", n_pals, 1 if anims else 0))
    for p in range(n_pals):
        pal = bpl.palettes[p]
        for ci in range(1, 16):
            r, g, b = pal[ci * 3:ci * 3 + 3]
            bpl_data += bytes((r, g, b, 0))
    if anims:
        for dur, n, _ in anims:
            bpl_data += struct.pack("<hh", dur if n else 0, n)
        for _, n, fr in anims:
            for f in fr:
                for ci in range(15):
                    r, g, b = f[ci * 3:ci * 3 + 3]
                    bpl_data += bytes((r, g, b, 0))
        print(f"{name}: palette animations " + ", ".join(f"pal {p}: {n}x{d}f" for p, (d, n, _) in enumerate(anims) if n))
    (out_dir / f"{stem}.bpl").write_bytes(bpl_data)

    # BPC: header, tiles 1..N-1, chunks 1..M-1.
    slot_tiles = [n for _, n in anim_slots] + [0] * (4 - len(anim_slots))
    bpc_data = bytearray(struct.pack("<8h", CHUNK, CHUNK, n_tiles, *slot_tiles, len(chunks)))
    for t in pool[1:]:
        bpc_data += t
    for ch in chunks[1:]:
        for entry in ch:
            bpc_data += struct.pack("<H", entry)
    if len(bpc_data) % 4:
        bpc_data += bytes(4 - len(bpc_data) % 4)
    (out_dir / f"{stem}c.bpc").write_bytes(bpc_data)

    # BPA (RT layout, as EoS): u16 tiles, u16 frames, u32 duration per frame,
    # then every frame's tiles, frame-major. Written as <STEM>1.bpa, <STEM>2.bpa.
    for i in range(2):
        f = ROOT / "data" / "map_bg_anim" / f"{stem}{i + 1}.bpa"  # raw, not LZ
        if i < len(anim_slots):
            bpa, n = anim_slots[i]
            data = bytearray(struct.pack("<HH", n, bpa.number_of_frames))
            for fi in bpa.frame_info:
                data += struct.pack("<I", max(1, fi.duration_per_frame))
            for fr in range(bpa.number_of_frames):
                for t in bpa.tiles_for_frame(fr):
                    data += bytes(t)
            f.write_bytes(data)
            print(f"{name}: animated BPA slot {i}: {n} tiles x {bpa.number_of_frames} frames -> {f.name}")
        elif f.exists():
            f.unlink()

    # Stream BPA (streamed maps; src/ground_bg_tile_stream.c, StreamTileAnim*):
    # u16 0 (an RT BPA's tile count is never 0), u16 number of groups, then
    # per group u16 first pool id, u16 tiles, u16 frames, u16 0, u32 offset of
    # frames 1.. (frame-major, 32 bytes a tile, flips baked), u32 duration of
    # each of up to STREAM_ANIM_MAX_FRAMES frames. Written as <STEM>1.bpa.
    if stream_groups:
        if len(stream_groups) > STREAM_ANIM_MAX_GROUPS:
            raise SystemExit(f"{name}: {len(stream_groups)} animated BPAs > {STREAM_ANIM_MAX_GROUPS}")
        f = ROOT / "data" / "map_bg_anim" / f"{stem}1.bpa"
        head = bytearray(struct.pack("<HH", 0, len(stream_groups)))
        body = bytearray()
        base = 4 + len(stream_groups) * (12 + 4 * STREAM_ANIM_MAX_FRAMES)
        for gi, (bpa, _, variants) in enumerate(stream_groups):
            nf = bpa.number_of_frames
            if nf > STREAM_ANIM_MAX_FRAMES:
                raise SystemExit(f"{name}: BPA with {nf} frames > {STREAM_ANIM_MAX_FRAMES}")
            durs = [max(1, fi.duration_per_frame) for fi in bpa.frame_info][:nf]
            durs += [0] * (STREAM_ANIM_MAX_FRAMES - len(durs))
            head += struct.pack("<HHHHI", group_first[gi], len(variants), nf, 0, base + len(body))
            head += struct.pack(f"<{STREAM_ANIM_MAX_FRAMES}I", *durs)
            for fr in range(1, nf):
                for frames in variants:
                    body += frames[fr]
            print(f"{name}: streamed BPA {gi}: {bpa.number_of_tiles} tiles -> {len(variants)} "
                  f"(flips baked) x {nf} frames, ids {group_first[gi]}.. -> {f.name}")
        f.write_bytes(bytes(head + body))

    # BMA: reuse the EoS model; RT layer0 = front (EoS upper), layer1 = back.
    rt = bma
    rt.unknown_data_block = None
    rt.unk6 = 0
    if "upper" in rt_layers:
        rt.number_of_layers = 2
        rt.layer0 = rt_layers["upper"]
        rt.layer1 = rt_layers["lower"]
    elif n_pals > SINGLE_LAYER_PALETTES:
        # only the dual-layer ground map (unk0 6) loads this many palettes, and
        # it draws black unless the map has two layers: an empty front one
        rt.number_of_layers = 2
        rt.layer0 = [0] * len(rt_layers["lower"])
        rt.layer1 = rt_layers["lower"]
    else:
        rt.number_of_layers = 1
        rt.layer0 = rt_layers["lower"]
        rt.layer1 = None
    if rt.number_of_collision_layers == 0 or rt.collision is None:
        rt.collision = [False] * (rt.map_width_camera * rt.map_height_camera)
    rt.number_of_collision_layers = 1
    rt.collision2 = None
    (out_dir / f"{stem}m.bma").write_bytes(FileType.BMA.serialize(rt))

    print(f"{name} -> {stem}: {n_tiles} tiles ({'streamed, flips baked' if bake_flips else 'VRAM'}), "
          f"{len(chunks)} chunks, {n_pals} palettes, "
          f"{rt.map_width_camera}x{rt.map_height_camera} tiles, {rt.number_of_layers} layer(s)")

    if render:
        render_rt(stem, render, vram_slots)


def render_rt(stem: str, out: Path, vram_slots: int = VRAM_TILE_SLOTS) -> None:
    """Render the written RT files back to a PNG (for checking against EoS)."""
    render_rt_image(stem).save(out)


def render_rt_image(bpl: str, bpc: str | None = None, bma: str | None = None,
                    bpas: tuple = (), frame: int = 0) -> Image.Image:
    """Render RT ground-map files the way the game draws them: the BPL
    `bpl`.bpl, the BPC `bpc`c.bpc, the BMA `bma`m.bma (each defaults to
    `bpl`) and the animated BPA files `bpas` (names under data/map_bg_anim,
    without .bpa; default <bpl>1, <bpl>2 where the BPC has those slots) at
    animation `frame`. Back layer first, then the front layer; colour 0 is
    transparent, the backdrop black."""
    import numpy as np
    d = ROOT / "data" / "map_bg"
    raw = d.joinpath(f"{bpl}.bpl").read_bytes()
    n_pals = struct.unpack_from("<H", raw, 0)[0]
    pals = np.zeros((16, 16, 3), np.uint8)
    for p in range(n_pals):
        for ci in range(15):
            o = 4 + (p * 15 + ci) * 4
            pals[p, ci + 1] = tuple(raw[o:o + 3])
    data = d.joinpath(f"{bpc or bpl}c.bpc").read_bytes()
    hdr = struct.unpack_from("<8h", data, 0)
    n_tiles, slot_tiles, n_chunks = hdr[2], hdr[3:7], hdr[7]
    tiles = [bytes(32)] + [data[16 + i * 32:16 + (i + 1) * 32] for i in range(n_tiles - 1)]
    off = 16 + (n_tiles - 1) * 32
    chunks = [[0] * 9] + [list(struct.unpack_from("<9H", data, off + i * 18)) for i in range(n_chunks - 1)]
    anim_dir = ROOT / "data" / "map_bg_anim"
    names = list(bpas) or [f"{bpl}{k + 1}" for k in range(4) if slot_tiles[k]]
    for k, n in enumerate(names):
        if not slot_tiles[k]:
            break
        a = anim_dir.joinpath(f"{n}.bpa").read_bytes()
        nt, nf = struct.unpack_from("<HH", a, 0)
        o = 4 + 4 * nf + (frame % nf) * nt * 32
        tiles += [a[o + t * 32:o + (t + 1) * 32] for t in range(nt)]
    # a streamed map's stream BPA (see convert): frame `frame` of each group
    stream_bpa = anim_dir.joinpath(f"{(list(bpas) or [bpl + '1'])[0]}.bpa")
    if not slot_tiles[0] and stream_bpa.exists() and frame:
        a = stream_bpa.read_bytes()
        marker, n_groups = struct.unpack_from("<HH", a, 0)
        for g in range(n_groups if marker == 0 else 0):
            first, nt, nf, _, off = struct.unpack_from("<HHHHI", a, 4 + g * (12 + 4 * STREAM_ANIM_MAX_FRAMES))
            fr = frame % nf
            if fr:
                o = off + (fr - 1) * nt * 32
                for t in range(nt):
                    tiles[first + t] = a[o + t * 32:o + (t + 1) * 32]
    m = FileType.BMA.deserialize(d.joinpath(f"{bma or bpl}m.bma").read_bytes())
    # dual-layer maps get 1024 VRAM tile slots, single-layer 0x380; past
    # that the map is streamed: 12-bit tile ids, no flip bits
    streamed = n_tiles > (VRAM_TILE_SLOTS if m.number_of_layers == 2 else 0x380)
    tile_px = np.zeros((len(tiles), 8, 8), np.uint8)
    for t, b in enumerate(tiles):
        v = np.frombuffer(b, np.uint8)
        tile_px[t] = np.stack([v & 0xF, v >> 4], axis=1).reshape(8, 8)
    W, H = m.map_width_chunks * 24, m.map_height_chunks * 24
    img = np.zeros((H, W, 3), np.uint8)
    layers = [m.layer1, m.layer0] if m.number_of_layers == 2 else [m.layer0]
    for layer in layers:
        for ci, c in enumerate(layer):
            cx, cy = ci % m.map_width_chunks, ci // m.map_width_chunks
            for k, e in enumerate(chunks[c]):
                tid = e & (0xFFF if streamed else 0x3FF)
                if tid == 0 or tid >= len(tiles):
                    continue
                t = tile_px[tid]
                if not streamed:
                    if e & 0x400:
                        t = t[:, ::-1]
                    if e & 0x800:
                        t = t[::-1, :]
                X, Y = (cx * 3 + k % 3) * 8, (cy * 3 + k // 3) * 8
                region = img[Y:Y + 8, X:X + 8]
                mask = t != 0
                region[mask] = pals[e >> 12][t[mask]]
    return Image.fromarray(img[:m.map_height_camera * 8, :m.map_width_camera * 8])


def render_eos_image(rom_path: Path, name: str, crop: tuple[int, int, int, int] | None = None,
                     frame: int = 0, dungeon_level: str | None = None) -> Image.Image:
    """skytemple's render of the EoS level `name` (BPA animation `frame`;
    with `crop`, the chunks (x, y, width, height) of it)."""
    _patch_putpalette()
    rom = ndspy.rom.NintendoDSRom.fromFile(str(rom_path))
    if dungeon_level:
        bpc, bma, bpl, bpas = load_dungeon_level(rom, name, dungeon_level)
        import numpy as np
        rgb = np.zeros((16, 16, 3), np.uint8)
        for p, pal in enumerate(bpl.palettes):
            rgb[p] = np.array(pal, np.uint8).reshape(16, 3)
        out = np.zeros((bma.map_height_camera * 8, bma.map_width_camera * 8, 3), np.uint8)
        for i, c in enumerate(bma.layer0):
            for k, e in enumerate(bpc.layers[0].tilemap[c * 9:(c + 1) * 9]):
                raw = np.frombuffer(bpc.layers[0].tiles[e.idx], np.uint8)
                t = np.stack((raw & 15, raw >> 4), axis=1).reshape(8, 8)
                t = t[:, ::-1] if e.flip_x else t
                t = t[::-1] if e.flip_y else t
                x = i % bma.map_width_chunks * 24 + k % 3 * 8
                y = i // bma.map_width_chunks * 24 + k // 3 * 8
                out[y:y + 8, x:x + 8][t != 0] = rgb[e.pal_idx][t[t != 0]]
        return Image.fromarray(out)
    bpc, bma, bpl, bpas = load_eos(rom, name)
    img = bma.to_pil(bpc, bpl, bpas, False, False, pal_ani=frame == 0, single_frame=frame == 0)
    if isinstance(img, list):
        img = img[frame % len(img)]
    if crop:
        x0, y0, w, h = (v * CHUNK * 8 for v in crop)
        img = img.crop((x0, y0, x0 + w, y0 + h))
    return img.convert("RGB")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("rom", type=Path, help="Explorers of Sky (US) .nds")
    ap.add_argument("name", help="EoS MAP_BG name, e.g. d01p11b")
    ap.add_argument("stem", help="RT output stem under data/map_bg, e.g. SKYD0111B")
    ap.add_argument("--render", type=Path, help="also render the result to this PNG")
    ap.add_argument("--no-palette-animation", action="store_true",
                    help="leave the BPL's palette animation out (the base palettes only)")
    ap.add_argument("--crop-chunks", type=int, nargs=4, metavar=("X", "Y", "W", "H"),
                    help="keep only the W x H chunks from chunk (X, Y) of the EoS map and the "
                         "tiles they use (also with --compare)")
    ap.add_argument("--dungeon", metavar="LEVEL",
                    help="a rest stop EoS draws with a dungeon tileset (level list name, e.g. "
                         "D10P21A): NAME's BMA gives the layout only")
    ap.add_argument("--upper-only", action="store_true",
                    help="keep only EoS's upper layer (opaque everywhere), as a one-layer map")
    ap.add_argument("--no-stream-anim", action="store_true",
                    help="streamed map: bake BPA frame 0 only (no stream BPA)")
    ap.add_argument("--frame", type=int, default=0,
                    help="with --compare: the BPA animation frame to compare")
    ap.add_argument("--compare", action="store_true",
                    help="only compare the files already written for STEM (--bpl/--bpc/--bma for "
                         "files shared with another map) with skytemple's render of NAME")
    ap.add_argument("--bpl", help="with --compare: the BPL stem (default STEM)")
    ap.add_argument("--bpc", help="with --compare: the BPC stem (default STEM)")
    ap.add_argument("--bma", help="with --compare: the BMA stem (default STEM)")
    args = ap.parse_args()
    if args.compare:
        import numpy as np
        ours = render_rt_image(args.bpl or args.stem, args.bpc or args.stem, args.bma or args.stem,
                               frame=args.frame)
        eos = render_eos_image(args.rom, args.name, args.crop_chunks, args.frame, args.dungeon)
        a, b = np.asarray(ours), np.asarray(eos)
        if a.shape != b.shape:
            print(f"{args.name}: size {a.shape[1]}x{a.shape[0]} != EoS {b.shape[1]}x{b.shape[0]}")
            return 1
        diff = int((a != b).any(axis=2).sum())
        print(f"{args.name} vs {args.stem}: " + ("identical" if not diff else f"{diff} pixels differ"))
        if args.render:
            ours.save(args.render)
        return 1 if diff else 0
    convert(args.rom, args.name, args.stem, args.render, not args.no_palette_animation,
            tuple(args.crop_chunks) if args.crop_chunks else None, args.upper_only,
            not args.no_stream_anim, args.dungeon)
    return 0


if __name__ == "__main__":
    sys.exit(main())
