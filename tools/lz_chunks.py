#!/usr/bin/env python3
"""Pack a file as one BIOS-LZ77 blob per fixed-size chunk, for data the game
loads a piece at a time (a scroll picture's tile rows, a footprint per round).

    tools/lz_chunks.py IN OUT CHUNK

OUT (4-byte aligned, INCBIN it as u32):
    u32 count
    u32 offset[count]      byte offset of chunk i's blob from the start of OUT
    blobs                  each a GBA LZ77 stream (type 0x10, as gbagfx writes
                           it: LZ77UnCompWram / LZ77UnCompVram read it), each
                           padded to 4 bytes

The last chunk may be shorter than CHUNK. Compressed with tools/gbagfx (the
same compressor as the build's other .lz files).
"""
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GBAGFX = os.environ.get("GBAGFX", str(ROOT / "tools" / "gbagfx" / "gbagfx"))


def lz(data: bytes, tmp: Path) -> bytes:
    src, dst = tmp / "chunk.bin", tmp / "chunk.lz"
    src.write_bytes(data)
    subprocess.run([GBAGFX, str(src), str(dst)], check=True, stdout=subprocess.DEVNULL)
    return dst.read_bytes()


def main(argv):
    if len(argv) != 3:
        sys.exit(__doc__)
    src, out, chunk = Path(argv[0]), Path(argv[1]), int(argv[2], 0)
    data = src.read_bytes()
    if not data or chunk <= 0:
        sys.exit(f"{src}: empty, or a bad chunk size")
    pieces = [data[i:i + chunk] for i in range(0, len(data), chunk)]
    with tempfile.TemporaryDirectory() as t:
        blobs = [lz(p, Path(t)) for p in pieces]
    head = 4 + 4 * len(blobs)
    offs, body = [], bytearray()
    for b in blobs:
        offs.append(head + len(body))
        body += b + bytes(-len(b) % 4)
    out.write_bytes(struct.pack(f"<I{len(offs)}I", len(offs), *offs) + body)
    print(f"{out}: {len(data):,} -> {head + len(body):,} bytes ({len(pieces)} chunks of {chunk})")


if __name__ == "__main__":
    main(sys.argv[1:])
