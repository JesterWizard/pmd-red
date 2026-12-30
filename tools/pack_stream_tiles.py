#!/usr/bin/env python3
"""Store each tile of the streamed sky ground maps once, flips included, and
each tile of their animations once.

A streamed map (too many tiles for VRAM; src/ground_bg_tile_stream.c copies
the visible ones from ROM) has no flip bits in its tilemaps, so the map
converter (tools/convert_eos_ground_map.py) bakes every flipped use into its
tiles. Maps that share tiles (a place by day and by night, before and after)
share one pool of unique tiles; a map keeps, per tile, a u16 ref: its index in
the pool, plus the flips the streamer applies while copying.

    data/map_bg_lz/skypool<N>.tiles   32 bytes a tile
    src/data/sky_tile_pools.h         gSkyTilePools[], for the files below
    data/map_bg_lz/<NAME>.bpc.tpk
        "GTPK", u32 pool, u32 offset of the refs, the BPC without its tiles
        (16-byte header, chunk tables), padding, u16 ref x (numTiles - 1)
    data/map_bg_lz/<STEM>1.bpa.tpk    a streamed map's stream BPA, frames 1..
        as u16 pool indexes (no flips): u16 0, u16 groups, per group u16 first
        tile id, u16 tiles, u16 frames, u16 0, u32 offset of the indexes,
        u32 durations x 10; then the indexes, frame-major

The tiles of an animation (frame 0 in the BPC, the others in the stream BPA)
are in the pool unflipped, so the streamer re-uploads them without flipping.

An animated BPA of a map that is not streamed (src/ground_bg.c copies a whole
frame to VRAM) keeps each of its tiles once, where that is smaller:

    data/map_bg_lz/<NAME>.bpa.tpk
        u8 tiles, u8 0x80, u16 frames, u32 duration x frames, u16 ref x
        (frames x tiles), padding, unique tiles

Without arguments: rebuild and verify every file src/ground_map_files_sky.c
links. --link: also switch each streamed 4bpp map (and its stream BPA), and
each BPA that gets smaller, linked raw there to the packed one.
"""

from pathlib import Path
import argparse
import re
import struct

ROOT = Path(__file__).resolve().parent.parent  # the repository root (this file lives in tools/)
RAW_DIR = ROOT / "data" / "map_bg"
ANIM_DIR = ROOT / "data" / "map_bg_anim"
PACKED_DIR = ROOT / "data" / "map_bg_lz"
SKY_FILES = ROOT / "src" / "ground_map_files_sky.c"
MAP_TABLE = ROOT / "src" / "map_files_table.c"
POOL_HEADER = ROOT / "src" / "data" / "sky_tile_pools.h"
MAGIC = b"GTPK"
INDEX, HFLIP, VFLIP = 0x3FFF, 0x4000, 0x8000
BPA_PACKED = 0x80
ANIM_MAX_FRAMES = 10
GROUP_SIZE = 12 + 4 * ANIM_MAX_FRAMES


def hflip(tile: bytes) -> bytes:
    return bytes(((b << 4) | (b >> 4)) & 0xFF for y in range(8) for b in tile[y * 4:y * 4 + 4][::-1])


def vflip(tile: bytes) -> bytes:
    return b"".join(tile[y * 4:y * 4 + 4] for y in range(7, -1, -1))


def flipped(tile: bytes, ref: int) -> bytes:
    if ref & VFLIP:
        tile = vflip(tile)
    if ref & HFLIP:
        tile = hflip(tile)
    return tile


def canonical(tile: bytes) -> bytes:
    return min(flipped(tile, f) for f in (0, HFLIP, VFLIP, HFLIP | VFLIP))


def tiles_of(data: bytes) -> list:
    return [data[i:i + 32] for i in range(0, len(data), 32)]


def pad4(data: bytes) -> bytes:
    return data + bytes(-len(data) % 4)


def stream_bpas() -> dict:
    """{BPC name: its stream BPA's name} from the map table."""
    out = {}
    table = MAP_TABLE.read_text()
    for bpc, bpas in re.findall(r'\.bpcFileName = "(\w+)",[^}]*?\.bpaFileNames = \{([^}]*)', table):
        for bpa in re.findall(r'"(\w+)"', bpas)[:1]:
            path = ANIM_DIR / f"{bpa}.bpa"
            if path.exists() and path.read_bytes()[:2] == b"\0\0":
                if out.setdefault(bpc, bpa) != bpa:
                    raise SystemExit(f"{bpc} has two stream BPAs")
    return out


class Map:
    def __init__(self, name: str, bpa: str | None):
        self.name = name
        self.raw = (RAW_DIR / f"{name}.bpc").read_bytes()
        self.count = struct.unpack_from("<H", self.raw, 4)[0] - 1
        self.end = 16 + self.count * 32
        self.tiles = tiles_of(self.raw[16:self.end])
        self.bpa = bpa
        self.groups = []  # (first id, n tiles, n frames, durations, frames 1.. as tiles)
        if bpa:
            data = (ANIM_DIR / f"{bpa}.bpa").read_bytes()
            for g in range(struct.unpack_from("<H", data, 2)[0]):
                first, n, nf, _, off = struct.unpack_from("<HHHHI", data, 4 + g * GROUP_SIZE)
                durations = data[4 + g * GROUP_SIZE + 12:4 + (g + 1) * GROUP_SIZE]
                self.groups.append((first, n, nf, durations, tiles_of(data[off:off + (nf - 1) * n * 32])))
        self.animated = {i for first, n, *_ in self.groups for i in range(first, first + n)}

    def exact_tiles(self) -> list:
        """The tiles the pool must hold unflipped."""
        out = [self.tiles[i - 1] for i in sorted(self.animated)]
        for *_, frames in self.groups:
            out += frames
        return out

    def keys(self) -> set:
        """What the map puts in a pool; a union's size bounds the pool's."""
        static = {canonical(t) for i, t in enumerate(self.tiles) if i + 1 not in self.animated}
        return static | {(t,) for t in self.exact_tiles()}


def streamed_maps(names: list) -> list:
    bpas = stream_bpas()
    return [Map(n, bpas.get(n)) for n in names]


def cluster(maps: list) -> list:
    """Groups of maps to share a pool: merged by the most tiles in common,
    while the pool stays indexable. Maps with one stream BPA share a pool."""
    groups = []
    by_bpa = {}
    for m in maps:
        if m.bpa and m.bpa in by_bpa:
            g = by_bpa[m.bpa]
            g[0].append(m)
            g[1] |= m.keys()
            continue
        g = [[m], m.keys()]
        groups.append(g)
        if m.bpa:
            by_bpa[m.bpa] = g
    limit = INDEX + 1
    shared = {}
    live = dict(enumerate(groups))
    for i in live:
        for j in live:
            if i < j:
                n = len(live[i][1] & live[j][1])
                if n:
                    shared[i, j] = n
    while shared:
        i, j = max(shared, key=lambda k: (shared[k], -k[0], -k[1]))
        if len(live[i][1] | live[j][1]) > limit:
            del shared[i, j]
            continue
        live[i] = [live[i][0] + live[j][0], live[i][1] | live[j][1]]
        del live[j]
        shared = {k: v for k, v in shared.items() if i not in k and j not in k}
        for k in live:
            if k != i:
                n = len(live[i][1] & live[k][1])
                if n:
                    shared[min(i, k), max(i, k)] = n
    return [sorted(g[0], key=lambda m: m.name) for _, g in sorted(live.items())]


def build_pool(maps: list) -> tuple:
    """(unique tiles, exact tile -> index, any flip of a tile -> ref)."""
    pool, exact, seen = [], {}, {}

    def add(tile):
        for flags in (0, HFLIP, VFLIP, HFLIP | VFLIP):
            seen.setdefault(flipped(tile, flags), len(pool) | flags)
        exact[tile] = len(pool)
        pool.append(tile)

    for m in maps:
        for tile in m.exact_tiles():
            if tile not in exact:
                add(tile)
    for m in maps:
        for i, tile in enumerate(m.tiles):
            if i + 1 not in m.animated and tile not in seen:
                add(tile)
    if len(pool) > INDEX + 1:
        raise SystemExit(f"{len(pool)} unique tiles in one pool")
    return pool, exact, seen


def pack_map(m: Map, number: int, pool: list, exact: dict, seen: dict) -> bytes:
    refs = [exact[t] if i + 1 in m.animated else seen[t] for i, t in enumerate(m.tiles)]
    rest = pad4(m.raw[:16] + m.raw[m.end:])
    out = MAGIC + struct.pack("<II", number, 12 + len(rest)) + rest + pad4(struct.pack(f"<{m.count}H", *refs))

    # the file and its pool must give back the map's tiles and tables
    got = struct.unpack_from(f"<{m.count}H", out, 12 + len(rest))
    rebuilt = b"".join(flipped(pool[r & INDEX], r) for r in got)
    if out[12:28] + rebuilt + out[28:28 + len(m.raw) - m.end] != m.raw:
        raise SystemExit(f"{m.name}: packed tiles do not rebuild the BPC")
    if any(got[i - 1] & ~INDEX for i in m.animated):
        raise SystemExit(f"{m.name}: a flipped animated tile")
    return out


def pack_stream_bpa(m: Map, pool: list, exact: dict) -> bytes:
    head = struct.pack("<HH", 0, len(m.groups))
    body = b""
    base = 4 + len(m.groups) * GROUP_SIZE
    for first, n, nf, durations, frames in m.groups:
        head += struct.pack("<HHHHI", first, n, nf, 0, base + len(body)) + durations
        refs = [exact[t] for t in frames]
        if [pool[r] for r in refs] != frames:
            raise SystemExit(f"{m.bpa}: packed frames do not rebuild the BPA")
        body += struct.pack(f"<{len(refs)}H", *refs)
    return pad4(head + body)


def pack_bpa(raw: bytes) -> bytes:
    count, frames = struct.unpack_from("<HH", raw, 0)
    start = 4 + 4 * frames
    tiles = tiles_of(raw[start:start + frames * count * 32])
    index, unique = {}, []
    for t in tiles:
        if t not in index:
            index[t] = len(unique)
            unique.append(t)
    head = bytes((count, BPA_PACKED)) + raw[2:start]
    refs = pad4(struct.pack(f"<{len(tiles)}H", *(index[t] for t in tiles)))
    out = head + refs + b"".join(unique)
    got = struct.unpack_from(f"<{len(tiles)}H", out, start)
    if count > 0xFF or b"".join(unique[r] for r in got) != raw[start:]:
        raise SystemExit("packed frames do not rebuild the BPA")
    return out


def write(path: Path, data: bytes) -> None:
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def is_streamed(name: str) -> bool:
    raw = (RAW_DIR / f"{name}.bpc").read_bytes()
    bpl = (RAW_DIR / f"{name[:-1]}.bpl").read_bytes()
    bma = (RAW_DIR / f"{name[:-1]}m.bma").read_bytes()
    slots = 1024 if int.from_bytes(bma[6:8], "little") == 2 else 0x380  # by BG layers
    return bpl[2] != 0x8B and struct.unpack_from("<H", raw, 4)[0] > slots


def link(source: str) -> str:
    for name in re.findall(r'INCBIN_U8\("data/map_bg/(\w+)\.bpc"\)', source):
        if is_streamed(name):
            source = source.replace(f'"data/map_bg/{name}.bpc"', f'"data/map_bg_lz/{name}.bpc.tpk"')
    stream = set(stream_bpas().values())
    for name in re.findall(r'INCBIN_U8\("data/map_bg_anim/(\w+)\.bpa"\)', source):
        raw = (ANIM_DIR / f"{name}.bpa").read_bytes()
        count = struct.unpack_from("<H", raw, 0)[0]
        if name in stream or (count and count <= 0xFF and len(pack_bpa(raw)) < len(raw)):
            source = source.replace(f'"data/map_bg_anim/{name}.bpa"', f'"data/map_bg_lz/{name}.bpa.tpk"')
    return source


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--link", action="store_true", help="pack the files linked raw, and link them packed")
    args = parser.parse_args()
    source = SKY_FILES.read_text()
    if args.link:
        source = link(source)
        SKY_FILES.write_text(source)

    PACKED_DIR.mkdir(parents=True, exist_ok=True)
    names = sorted(set(re.findall(r'"data/map_bg_lz/(\w+)\.bpc\.tpk"', source)))
    linked_bpas = set(re.findall(r'"data/map_bg_lz/(\w+)\.bpa\.tpk"', source))
    stream = stream_bpas()
    for name in names:
        if name in stream and stream[name] not in linked_bpas:
            raise SystemExit(f"{name}: its stream BPA {stream[name]} is linked raw; run with --link")

    before = after = 0
    clusters = cluster(streamed_maps(names))
    packed_bpas = set()
    for number, maps in enumerate(clusters):
        pool, exact, seen = build_pool(maps)
        write(PACKED_DIR / f"skypool{number:02}.tiles", b"".join(pool))
        after += len(pool) * 32
        for m in maps:
            data = pack_map(m, number, pool, exact, seen)
            write(PACKED_DIR / f"{m.name}.bpc.tpk", data)
            before += len(m.raw)
            after += len(data)
            if m.bpa and m.bpa not in packed_bpas:
                data = pack_stream_bpa(m, pool, exact)
                write(PACKED_DIR / f"{m.bpa}.bpa.tpk", data)
                packed_bpas.add(m.bpa)
                before += (ANIM_DIR / f"{m.bpa}.bpa").stat().st_size
                after += len(data)
    for name in sorted(linked_bpas - packed_bpas):
        raw = (ANIM_DIR / f"{name}.bpa").read_bytes()
        data = pack_bpa(raw)
        write(PACKED_DIR / f"{name}.bpa.tpk", data)
        before += len(raw)
        after += len(data)

    for old in PACKED_DIR.glob("skypool*.tiles"):
        if int(old.stem[len("skypool"):]) >= len(clusters):
            old.unlink()
    lines = ["// Generated by tools/pack_stream_tiles.py: the streamed sky maps' tile pools.", ""]
    lines += [f'static const u8 sSkyTilePool{n:02}[] ALIGNED(4) = INCBIN_U8("data/map_bg_lz/skypool{n:02}.tiles");'
              for n in range(len(clusters))]
    lines += ["", "const u8 *const gSkyTilePools[] = {"]
    lines += [f"    sSkyTilePool{n:02}," for n in range(len(clusters))]
    lines += ["};", ""]
    write(POOL_HEADER, "\n".join(lines).encode())
    print(f"verified {len(names)} streamed maps in {len(clusters)} tile pools and {len(linked_bpas)} "
          f"animations, {before} -> {after} bytes (saved {before - after})")


if __name__ == "__main__":
    main()
