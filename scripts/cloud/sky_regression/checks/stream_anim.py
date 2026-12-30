"""Tile animation on streamed maps (src/ground_bg_tile_stream.c, the stream
BPA that tools/convert_eos_ground_map.py writes as data/map_bg_anim/<STEM>1.bpa):
the waterfalls of chapter 5's D04P11A and chapter 8's P03P01A / P03P02A, which
are too big for VRAM and stood still on EoS's BPA frame 0 before.

On each frame of the map, once the streamer's uploads are done (no upload
queued, no group waiting for its flush), every animated tile the current view
holds in VRAM must be that tile in the group's current frame (from the files
on disk: the BPC's frame 0, the stream BPA's others), and every frame of the
animation must come round. The main loop must keep up (dropped frames)."""

import struct

from game import ROOT
from harness import check, expect, fail

STREAM_VRAM = 0x06008000
GROUP_SIZE = 20          # struct StreamAnimGroup
GROUP_FILE_SIZE = 12 + 4 * 10
WATCH_FRAMES = 600       # frames of the map to watch (several animation cycles)
DROPPED_MAX = 0.05       # dropped frames / frames on the map, after its first LOAD_FRAMES
LOAD_FRAMES = 60         # the map loading and the scene starting (they drop frames anyway)


def map_files(name):
    from checks.maps import sky_maps
    _unk0, _bpl, bpc, _bma, bpas = sky_maps(ROOT)[name]
    return bpc, bpas


def expected_tiles(bpc, bpa):
    """{first id: (n tiles, [frame -> list of 32-byte tiles])} of each group."""
    pool = (ROOT / "data/map_bg" / f"{bpc}.bpc").read_bytes()
    a = (ROOT / "data/map_bg_anim" / f"{bpa}.bpa").read_bytes()
    marker, n_groups = struct.unpack_from("<HH", a, 0)
    expect(marker == 0, f"{bpa}.bpa is not a stream BPA")
    groups = {}
    for g in range(n_groups):
        first, nt, nf, _, off = struct.unpack_from("<HHHHI", a, 4 + g * GROUP_FILE_SIZE)
        frames = [[pool[16 + (first + k - 1) * 32:16 + (first + k) * 32] for k in range(nt)]]
        for fr in range(1, nf):
            o = off + (fr - 1) * nt * 32
            frames.append([a[o + k * 32:o + (k + 1) * 32] for k in range(nt)])
        groups[first] = (nt, frames)
    return groups


def watch_map(t, names, what, watch=WATCH_FRAMES):
    syms = t.syms
    want = None
    seen_frames, checked, changed, frames_on, dropped = {}, 0, 0, 0, 0
    static_checked, pool = 0, b""
    last_vram, last_loops = {}, None
    while frames_on < watch:
        f = yield from t.next(what)
        name = t.game.map_name(f) if t.game.map_id(f) is not None else None
        if name not in names:
            last_loops = None
            continue
        if want is None:
            bpc, bpas = map_files(name)
            expect(bpas, f"{name}: no stream BPA in gMapFilesTable")
            want = expected_tiles(bpc, bpas[0])
            pool = (ROOT / "data/map_bg" / f"{bpc}.bpc").read_bytes()
        loops = t.game.loops(f)
        if last_loops is not None and frames_on >= LOAD_FRAMES:
            dropped += max(0, 1 - (loops - last_loops))
        last_loops = loops
        frames_on += 1
        n_groups = f.u8(syms["sNumAnimGroups"])
        if n_groups == 0 and frames_on <= LOAD_FRAMES:   # the map still loading
            continue
        expect(n_groups == len(want), f"{name}: {n_groups} animation groups running, the stream BPA has {len(want)}")
        if f.n % 2 or f.u16(syms["sUploadCount"]):
            continue
        groups = []
        for g in range(n_groups):
            raw = f.read(syms["sAnimGroups"] + g * GROUP_SIZE, GROUP_SIZE)
            first, nt, _nf, frame, dirty = struct.unpack_from("<HHBBB", raw, 8)
            groups.append((first, nt, frame, dirty))
        if any(d for *_, d in groups):
            continue
        table = f.u32(syms["sSourceToSlot"])
        clock = f.u16(syms["sClock"])
        stamps = f.read(syms["sSlotStamp"], 2048)
        vram_all = f.read(STREAM_VRAM, 1024 * 32)
        for first, nt, frame, _ in groups:
            seen_frames.setdefault(first, set()).add(frame)
            n_tiles, frames = want[first]
            slots = struct.unpack(f"<{nt}H", f.read(table + first * 2, nt * 2))
            for k, slot in enumerate(slots):
                if not slot or struct.unpack_from("<H", stamps, slot * 2)[0] != clock:
                    continue
                vram = vram_all[slot * 32:(slot + 1) * 32]
                checked += 1
                if vram != frames[frame][k]:
                    t.snap(f, "tile")
                    fail(f"{name}: animated tile {first + k} (frame {frame}) in VRAM slot {slot} "
                         f"is not that tile's frame {frame}")
                if (first + k) in last_vram and last_vram[first + k] != vram:
                    changed += 1
                last_vram[first + k] = vram
        # every other tile the view holds, as the map has it: a packed map
        # (tools/pack_stream_tiles.py) flips it on the way to VRAM
        sources = struct.unpack("<1024H", f.read(syms["sSlotToSource"], 2048))
        animated = {first + k for first, (nt, _) in want.items() for k in range(nt)}
        for slot, source in enumerate(sources):
            if not source or source in animated or struct.unpack_from("<H", stamps, slot * 2)[0] != clock:
                continue
            static_checked += 1
            if vram_all[slot * 32:(slot + 1) * 32] != pool[16 + (source - 1) * 32:16 + source * 32]:
                t.snap(f, "tile")
                fail(f"{name}: tile {source} in VRAM slot {slot} is not the map's")
    for first, (nt, frames) in want.items():
        got = seen_frames.get(first, set())
        expect(got == set(range(len(frames))), f"group {first}: frames {sorted(got)} seen, "
               f"expected 0..{len(frames) - 1}")
    expect(checked, "no animated tile on screen")
    expect(changed, "the animated tiles in VRAM never changed")
    rate = dropped / max(1, frames_on - LOAD_FRAMES)
    expect(rate <= DROPPED_MAX, f"{dropped} dropped frames in {frames_on - LOAD_FRAMES} ({100 * rate:.1f}%)")
    return (f"{frames_on} frames: {checked} on-screen animated tiles checked against their frame, "
            f"{static_checked} other tiles against the map, "
            f"{changed} changes seen, frames {sorted(set().union(*seen_frames.values()))}; "
            f"{dropped} dropped frames after the first {LOAD_FRAMES}")


@check("ch5cave", "The waterfall at D04P11A (m05a0301) animates as EoS's BPA: the streamed map's visible "
                  "animated tiles hold the current frame, every frame comes round, no dropped frames")
def ch5_waterfall_animates(t):
    return (yield from watch_map(t, {"MAP_SKY_WATERFALL"}, "the waterfall (MAP_SKY_WATERFALL)"))


@check("ch8forest", "The waterfalls at Foggy Forest's end (P03P01A, m09a0601) animate as EoS's BPA: the "
                    "streamed map's visible animated tiles hold the current frame, every frame comes round")
def ch8_waterfalls_animate(t):
    return (yield from watch_map(t, {"MAP_SKY_FOGGY_FOREST_END"}, "Foggy Forest's end"))


@check("ch9", "Foggy Forest's end in chapter 9 (m10a0301, MAP_SKY_FOGGY_FOREST_END_CH9): its waterfalls animate")
def ch9_waterfalls_animate(t):
    return (yield from watch_map(t, {"MAP_SKY_FOGGY_FOREST_END_CH9"}, "Foggy Forest's end (chapter 9)", 300))


@check("ch11quick", "The waterfall in chapter 11's vision (m05d0334, MAP_SKY_WATERFALL_CH11) animates")
def ch11_waterfall_animates(t):
    return (yield from watch_map(t, {"MAP_SKY_WATERFALL_CH11"}, "the waterfall (chapter 11)", 120))


@check("shops", "Treasure Town's square: the river and the waterfall move as EoS's BPA (they stood still on "
                "its frame 0)")
def town_river_animates(t):
    return (yield from watch_map(t, {"MAP_SKY_TREASURE_TOWN_SQUARE"}, "Treasure Town's square", 200))


@check("bluffbush", "Sharpedo Bluff: the sea's two tile animations run as EoS's")
def bluff_sea_animates(t):
    return (yield from watch_map(t, {"MAP_SKY_SHARPEDO_BLUFF"}, "Sharpedo Bluff", 200))


BG_TILES, BG_TILES_SIZE = 0x06008000, 0x8000


def bpa_frames(name):
    """An ordinary (not streamed) map's BPA: its frames, each the tiles as one block."""
    a = (ROOT / "data/map_bg_anim" / f"{name}.bpa").read_bytes()
    n_tiles, n_frames = struct.unpack_from("<HH", a, 0)
    start, size = 4 + 4 * n_frames, n_tiles * 32
    return [a[start + k * size:start + (k + 1) * size] for k in range(n_frames)]


def watch_bpa(t, names, what, watch):
    """The packed BPA (tools/pack_stream_tiles.py) of the map's first slot: its
    VRAM block always holds one whole frame of the raw file, and every frame."""
    frames, at, seen, on = None, None, set(), 0
    while on < watch:
        f = yield from t.next(what)
        name = t.game.map_name(f) if t.game.map_id(f) is not None else None
        if name not in names:
            continue
        if frames is None:
            frames = bpa_frames(map_files(name)[1][0])
        vram = f.read(BG_TILES, BG_TILES_SIZE)
        if at is None:
            # the block is where the first frame turns up, once loaded
            at = next((vram.find(fr) for fr in frames[1:] if vram.find(fr) >= 0), None)
            if at is None:
                continue
        on += 1
        block = vram[at:at + len(frames[0])]
        if block not in frames:
            t.snap(f, "tile")
            fail(f"{name}: the animated block in VRAM is no frame of its BPA")
        seen.add(frames.index(block))
    missing = {frames.index(fr) for fr in frames} - seen
    expect(not missing, f"{what}: frames {sorted(missing)} never shown")
    return f"{on} frames: all {len(set(frames))} distinct BPA frames shown, none wrong"


@check("divide", "The storm sea's packed BPA (EV0101A1) shows each of its frames as the raw file has it")
def storm_sea_bpa_animates(t):
    return (yield from watch_bpa(t, {"MAP_SKY_STORM_SEA"}, "the storm sea", 200))


@check("ch13cave", "The crossroads' packed BPA (EP0101A1) shows each of its frames as the raw file has it")
def crossroads_bpa_animates(t):
    return (yield from watch_bpa(t, {"MAP_SKY_CROSSROADS", "MAP_SKY_CROSSROADS_OPEN"}, "the crossroads", 200))
