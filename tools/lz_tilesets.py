#!/usr/bin/env python3
"""LZ-compress the EoS dungeon tilesets for the ROM.

    tools/lz_tilesets.py OUTDIR HEADER...

Each src/data/sky_*_tileset.h (tools/convert_eos_dungeon_tileset.py) is copied
to OUTDIR with its ...Tiles / ...Chunks / ...Cex / ...Emap arrays packed as one
BIOS LZ77 stream each, for LZ77UnCompVram:

    static const u8 <name>Lz[] = { ... };
    #define <name>Size <bytes unpacked>

Palettes and animations are copied as they are.
"""
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GBAGFX = os.environ.get("GBAGFX", str(ROOT / "tools" / "gbagfx" / "gbagfx"))

ARRAY = re.compile(r"static const (u32|u16|u8) (s\w+(?:Tiles|Chunks|Cex|Emap))((?:\[[^\]]*\])+) = \{(.*?)\};",
                   re.S)
FORMAT = {"u8": "B", "u16": "H", "u32": "I"}


def pack(m, tmp: Path, seen: dict) -> str:
    kind, name, dims, body = m.groups()
    values = [int(v, 0) for v in re.findall(r"0x[0-9A-Fa-f]+|\d+", re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S))]
    count = 1
    for d in re.findall(r"\[([^\]]*)\]", dims):
        a = 1
        for f in d.split("*"):
            a *= int(f, 0)
        count *= a
    if len(values) > count:
        sys.exit(f"{name}: {len(values)} values for {count} places")
    values += [0] * (count - len(values))
    data = struct.pack(f"<{count}{FORMAT[kind]}", *values)
    if len(data) & 1:
        sys.exit(f"{name}: an odd size; LZ77UnCompVram writes halfwords")
    src, dst = tmp / "a.bin", tmp / "a.lz"
    src.write_bytes(data)
    subprocess.run([GBAGFX, str(src), str(dst)], check=True, stdout=subprocess.DEVNULL)
    lz = dst.read_bytes()
    keep = seen.setdefault(lz, name)
    if keep != name:   # the same art in another tileset: one copy in the ROM
        return f"#define {name}Size {len(data)}\n#define {name}Lz {keep}Lz"
    rows = "".join("    " + ",".join(map(str, lz[i:i + 24])) + ",\n" for i in range(0, len(lz), 24))
    return f"#define {name}Size {len(data)}\nstatic const u8 {name}Lz[] ALIGNED(4) = {{\n{rows}}};"


def main(argv):
    if len(argv) < 2:
        sys.exit(__doc__)
    out = Path(argv[0])
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as t:
        seen: dict = {}
        for path in map(Path, argv[1:]):
            text = ARRAY.sub(lambda m: pack(m, Path(t), seen), path.read_text())
            (out / path.name).write_text(text)


if __name__ == "__main__":
    main(sys.argv[1:])
