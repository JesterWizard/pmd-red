#!/usr/bin/env python3
"""Build and verify LZ77 copies of the ground-map assets."""

from pathlib import Path
import argparse
import re
import subprocess


ROOT = Path(__file__).resolve().parent.parent  # the repository root (this file lives in tools/)
RAW_DIR = ROOT / "data" / "map_bg"
COMPRESSED_DIR = ROOT / "data" / "map_bg_lz"
GBAGFX = ROOT / "tools" / "gbagfx" / "gbagfx"
GROUND_LZ_MAGIC = b"GMLZ"
GROUND_TILES_MAGIC = b"GTLZ"
SKY_FILES = ROOT / "src" / "ground_map_files_sky.c"


def lz77_decompress(data: bytes) -> bytes:
    if len(data) < 4 or data[0] != 0x10:
        raise ValueError("compressed data does not have an LZ77 header")

    output_size = data[1] | (data[2] << 8) | (data[3] << 16)
    output = bytearray()
    source_pos = 4

    while len(output) < output_size:
        if source_pos >= len(data):
            raise ValueError("truncated LZ77 flag byte")
        flags = data[source_pos]
        source_pos += 1

        for bit in range(7, -1, -1):
            if len(output) >= output_size:
                break
            if flags & (1 << bit):
                if source_pos + 1 >= len(data):
                    raise ValueError("truncated LZ77 back-reference")
                first = data[source_pos]
                second = data[source_pos + 1]
                source_pos += 2
                length = (first >> 4) + 3
                distance = ((first & 0xF) << 8) | second
                start = len(output) - distance - 1
                if start < 0:
                    raise ValueError("invalid LZ77 back-reference")
                for i in range(length):
                    output.append(output[start + i])
            else:
                if source_pos >= len(data):
                    raise ValueError("truncated LZ77 literal")
                output.append(data[source_pos])
                source_pos += 1

    return bytes(output)


def link_tiles() -> None:
    """--link: switch the sky maps linked raw whose tiles fit VRAM to .bpc.tlz.
    (The streamed ones are tools/pack_stream_tiles.py's: run that first.)"""
    source = SKY_FILES.read_text()
    count = 0
    for name in re.findall(r'INCBIN_U8\("data/map_bg/(\w+)\.bpc"\)', source):
        raw = (RAW_DIR / f"{name}.bpc").read_bytes()
        bpl = (RAW_DIR / f"{name[:-1]}.bpl").read_bytes()
        bma = (RAW_DIR / f"{name[:-1]}m.bma").read_bytes()
        slots = 1024 if int.from_bytes(bma[6:8], "little") == 2 else 0x380   # by BG layers
        anim = sum(int.from_bytes(raw[6 + 2 * k:8 + 2 * k], "little") for k in range(4))
        if bpl[2] == 0x8B or int.from_bytes(raw[4:6], "little") + anim > slots:
            continue
        source = source.replace(f'"data/map_bg/{name}.bpc"', f'"data/map_bg_lz/{name}.bpc.tlz"')
        count += 1
    SKY_FILES.write_text(source)
    print(f"linked {count} more maps' tiles compressed")


def compress_tiles(force: bool) -> None:
    """The sky maps whose tiles all fit VRAM (those src/ground_map_files_sky.c
    links as .bpc.tlz): their tiles are stored LZ77 and unpacked straight to
    VRAM (src/ground_bg.c). The file is "GTLZ", the offset of the LZ77 stream,
    the BPC without its tiles (header, chunk tables), then the stream."""
    linked = SKY_FILES.read_text()
    names = re.findall(r'"data/map_bg_lz/(\w+\.bpc)\.tlz"', linked)
    for name in names:
        raw_path = RAW_DIR / name
        out_path = COMPRESSED_DIR / f"{name}.tlz"
        raw = raw_path.read_bytes()
        end = 16 + (int.from_bytes(raw[4:6], "little") - 1) * 32
        if force or not out_path.exists() or out_path.stat().st_mtime < raw_path.stat().st_mtime:
            tiles = out_path.with_suffix(".tmp")
            tiles.write_bytes(raw[16:end])
            lz = out_path.with_suffix(".tmp.lz")
            subprocess.run([str(GBAGFX), str(tiles), str(lz)], check=True)
            rest = raw[:16] + raw[end:]
            rest += bytes(-len(rest) % 4)
            out_path.write_bytes(GROUND_TILES_MAGIC + (8 + len(rest)).to_bytes(4, "little") + rest + lz.read_bytes())
            tiles.unlink()
            lz.unlink()
        data = out_path.read_bytes()
        start = int.from_bytes(data[4:8], "little")
        body = data[8:start]
        tiles = lz77_decompress(data[start:])
        if data[:4] != GROUND_TILES_MAGIC or body[:16] + tiles + body[16:16 + len(raw) - end] != raw:
            raise SystemExit(f"{out_path} does not rebuild {raw_path}; re-run with --force")
    print(f"verified {len(names)} sky maps' compressed tiles")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--force",
        action="store_true",
        help="recompress assets even when the output is newer than the source",
    )
    parser.add_argument(
        "--only",
        choices=("all", "bpc-bma"),
        default="bpc-bma",
        help="which raw assets to (re)compress; default ships only BPC/BMA",
    )
    parser.add_argument("--link", action="store_true",
                        help="also link the sky maps that fit VRAM compressed (run pack_stream_tiles.py --link first)")
    args = parser.parse_args()

    if not GBAGFX.exists():
        raise SystemExit(
            f"{GBAGFX} is missing; run `make -C tools/gbagfx` first"
        )

    raw_files = sorted(path for path in RAW_DIR.iterdir() if path.is_file())
    if args.only == "bpc-bma":
        raw_files = [
            path for path in raw_files
            if path.suffix in (".bpc", ".bma")
        ]
    # Spinda Café BPC stays uncompressed in ROM for tile streaming (no heap copy).
    raw_files = [path for path in raw_files if path.name != "T01P08c.bpc"]
    # Explorers of Sky demake maps (E*.bpc) stream from ROM the same way.
    raw_files = [
        path for path in raw_files
        if not (path.name.startswith("E") and path.suffix == ".bpc")
    ]
    COMPRESSED_DIR.mkdir(parents=True, exist_ok=True)
    raw_bytes = 0
    compressed_bytes = 0

    for raw_path in raw_files:
        compressed_path = COMPRESSED_DIR / f"{raw_path.name}.lz"
        if args.force or not compressed_path.exists() or (
            compressed_path.stat().st_mtime < raw_path.stat().st_mtime
        ):
            subprocess.run(
                [str(GBAGFX), str(raw_path), str(compressed_path)],
                check=True,
            )
            lz_data = compressed_path.read_bytes()
            if not lz_data.startswith(b"\x10"):
                raise SystemExit(f"gbagfx did not emit LZ77 for {raw_path}")
            # gbagfx may rewrite an existing GMLZ file; always wrap once.
            if lz_data.startswith(GROUND_LZ_MAGIC):
                compressed_path.write_bytes(lz_data)
            else:
                compressed_path.write_bytes(GROUND_LZ_MAGIC + lz_data)

        raw_data = raw_path.read_bytes()
        compressed_data = compressed_path.read_bytes()
        if not compressed_data.startswith(GROUND_LZ_MAGIC):
            raise SystemExit(
                f"{compressed_path} is missing the GMLZ container; "
                f"re-run with --force"
            )
        if lz77_decompress(compressed_data[len(GROUND_LZ_MAGIC) :]) != raw_data:
            raise SystemExit(f"LZ77 round-trip failed for {raw_path}")

        raw_bytes += len(raw_data)
        compressed_bytes += len(compressed_data)

    if args.link:
        link_tiles()
    compress_tiles(args.force)

    saved = raw_bytes - compressed_bytes
    ratio = compressed_bytes / raw_bytes if raw_bytes else 0
    print(
        f"verified {len(raw_files)} ground assets ({args.only}): "
        f"{raw_bytes} -> {compressed_bytes} bytes "
        f"({ratio:.1%}, saved {saved} bytes)"
    )


if __name__ == "__main__":
    main()
