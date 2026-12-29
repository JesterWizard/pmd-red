#!/usr/bin/env python3
"""Store each tile of a streamed sky ground map once, flips included.

A streamed map (too many tiles for VRAM; src/ground_bg_tile_stream.c copies
the visible ones from ROM) has no flip bits in its tilemaps, so the map
converter (tools/convert_eos_ground_map.py) bakes every flipped use into its
tiles. data/map_bg_lz/<NAME>.bpc.tpk keeps one copy of each and, per tile, a
u16 ref: its index, plus the flips the streamer applies while copying.

    "GTPK", u32 offset of the unique tiles, u32 offset of the refs,
    the BPC without its tiles (16-byte header, chunk tables), padding,
    refs (u16 x (numTiles - 1)), padding, unique tiles (32 bytes each)

The tiles of an animated BPA's frame 0 (data/map_bg_anim/<NAME>.bpa) stay one
run of unflipped unique tiles, which the streamer copies as it does the other
frames.

Without arguments: rebuild and verify every .tpk src/ground_map_files_sky.c
links. --link: also switch each 4bpp map linked raw there to a .tpk.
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
MAGIC = b"GTPK"
INDEX, HFLIP, VFLIP = 0x3FFF, 0x4000, 0x8000
# the most VRAM slots a map has: a map with more tiles is always streamed
MAX_VRAM_SLOTS = 1024
ANIM_MAX_FRAMES = 10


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


def anim_runs() -> dict:
    """BPC contents -> the (first tile id, tiles) runs a map animates."""
    runs = {}
    table = MAP_TABLE.read_text()
    for bpc, bpas in re.findall(r'\.bpcFileName = "(\w+)",[^}]*?\.bpaFileNames = \{([^}]*)', table):
        for bpa in re.findall(r'"(\w+)"', bpas)[:1]:
            path = ANIM_DIR / f"{bpa}.bpa"
            raw = RAW_DIR / f"{bpc}.bpc"
            if not path.exists() or not raw.exists():
                continue
            data = path.read_bytes()
            marker, groups = struct.unpack_from("<HH", data, 0)
            if marker != 0:
                continue
            for g in range(groups):
                run = struct.unpack_from("<HH", data, 4 + g * (12 + 4 * ANIM_MAX_FRAMES))
                runs.setdefault(raw.read_bytes(), set()).add(run)
    return runs


def pack(raw: bytes, runs: set) -> bytes:
    count = struct.unpack_from("<H", raw, 4)[0] - 1
    end = 16 + count * 32
    tiles = [raw[16 + i * 32:48 + i * 32] for i in range(count)]
    unique, seen, refs = [], {}, [None] * count

    def add(tile):
        for flags in (0, HFLIP, VFLIP, HFLIP | VFLIP):
            seen.setdefault(flipped(tile, flags), len(unique) | flags)
        unique.append(tile)

    for first, n in sorted(runs):
        for tile_id in range(first, first + n):
            refs[tile_id - 1] = len(unique)
            add(tiles[tile_id - 1])
    for i, tile in enumerate(tiles):
        if refs[i] is None:
            if tile not in seen:
                add(tile)
            refs[i] = seen[tile]
    if len(unique) > INDEX:
        raise SystemExit(f"{len(unique)} unique tiles")

    rest = raw[:16] + raw[end:]
    rest += bytes(-(12 + len(rest)) % 4)
    ref_bytes = struct.pack(f"<{count}H", *refs)
    ref_bytes += bytes(-len(ref_bytes) % 4)
    refs_at = 12 + len(rest)
    tiles_at = refs_at + len(ref_bytes)
    out = MAGIC + struct.pack("<II", tiles_at, refs_at) + rest + ref_bytes + b"".join(unique)

    # the file must give back the map's tiles and tables
    rebuilt = b"".join(flipped(out[tiles_at + (r & INDEX) * 32:][:32], r)
                       for r in struct.unpack_from(f"<{count}H", out, refs_at))
    if out[12:28] + rebuilt + out[28:28 + len(raw) - end] != raw:
        raise SystemExit("packed tiles do not rebuild the BPC")
    for first, n in runs:
        got = struct.unpack_from(f"<{n}H", out, refs_at + (first - 1) * 2)
        if list(got) != list(range(got[0], got[0] + n)):
            raise SystemExit("an animated run is not one run of unique tiles")
    return out


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--link", action="store_true", help="pack the maps linked raw, and link them packed")
    args = parser.parse_args()
    runs = anim_runs()
    source = SKY_FILES.read_text()
    saved = 0

    if args.link:
        for name in re.findall(r'INCBIN_U8\("data/map_bg/(\w+)\.bpc"\)', source):
            raw = (RAW_DIR / f"{name}.bpc").read_bytes()
            bpl = (RAW_DIR / f"{name[:-1]}.bpl").read_bytes()
            count = struct.unpack_from("<H", raw, 4)[0]
            if bpl[2] == 0x8B or count <= MAX_VRAM_SLOTS:   # 8bpp, or may fit VRAM
                continue
            if len(pack(raw, runs.get(raw, set()))) < len(raw):
                source = source.replace(f'"data/map_bg/{name}.bpc"', f'"data/map_bg_lz/{name}.bpc.tpk"')
        SKY_FILES.write_text(source)

    PACKED_DIR.mkdir(parents=True, exist_ok=True)
    names = re.findall(r'"data/map_bg_lz/(\w+)\.bpc\.tpk"', source)
    for name in names:
        raw = (RAW_DIR / f"{name}.bpc").read_bytes()
        data = pack(raw, runs.get(raw, set()))
        out = PACKED_DIR / f"{name}.bpc.tpk"
        if not out.exists() or out.read_bytes() != data:
            out.write_bytes(data)
        saved += len(raw) - len(data)
    print(f"verified {len(names)} streamed maps' packed tiles, saved {saved} bytes")


if __name__ == "__main__":
    main()
