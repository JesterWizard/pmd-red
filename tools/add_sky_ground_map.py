#!/usr/bin/env python3
"""Register a converted Explorers of Sky ground map in the sky build.

    tools/add_sky_ground_map.py MAP_SKY_NAME STEM LEVEL --station gs184 \
        --after MAP_SKY_PREVIOUS --what "the world map" --text "Treasure Town" [--unk0 6]

Run it after tools/convert_eos_ground_map.py EOS.nds <level> STEM (which writes
data/map_bg/STEM.bpl, STEMc.bpc, STEMm.bma and any STEM<n>.bpa). It does the
hand steps of every earlier chapter's maps:

  * data/map_bg_lz/<file>.lz for each new file (GMLZ-wrapped gbagfx LZ77, as
    compress_ground_assets.py writes them);
  * include/constants/ground_map.h: MAP_SKY_NAME after --after;
  * include/map_files_table.h / src/map_files_table.c: MAP_FILE_ID_SKY_NAME
    (bpl / bpc / bma, the BPAs);
  * src/ground_map_files_sky.c: the INCBINs (BPC raw: streamed; BMA LZ);
  * src/ground_files_table.c: the externs and the sorted, renumbered sky block
    (include/ground_files_table.h: SKY_GROUND_FILES);
  * src/ground_map_conversion_table.c (GROUND_PLACE_SCENE) and
    src/map_script_table.c (--station).

The render hash for scripts/cloud/sky_regression/checks/maps.py comes from the
suite's sky_map_files check: it prints the map's hash when none is recorded.
Idempotent: a map already registered is left as it is.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GBAGFX = ROOT / "tools/gbagfx/gbagfx"


def read(p):
    return (ROOT / p).read_text()


def write(p, s):
    (ROOT / p).write_text(s)


def insert_after_line(s, pattern, new, what):
    m = re.search(pattern, s, re.M)
    if not m:
        sys.exit(f"add_sky_ground_map.py: {what}: no line matches {pattern!r}")
    end = s.index("\n", m.end()) + 1
    return s[:end] + new + s[end:]


def lz(files):
    for f in files:
        out = ROOT / "data/map_bg_lz" / (f.name + ".lz")
        if out.exists() and out.stat().st_mtime >= f.stat().st_mtime:
            continue
        subprocess.run([str(GBAGFX), str(f), str(out)], check=True)
        data = out.read_bytes()
        if not data.startswith(b"GMLZ"):
            out.write_bytes(b"GMLZ" + data)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("map")
    ap.add_argument("stem")
    ap.add_argument("level", help="the EoS level, e.g. S01P01A (comments only)")
    ap.add_argument("--station", required=True, help="the station script, e.g. gs184")
    ap.add_argument("--after", required=True, help="the MAP_SKY_* this map follows in the enum")
    ap.add_argument("--what", required=True, help="a few words: what the map shows")
    ap.add_argument("--text", required=True, help="the place name (conversion table .text)")
    ap.add_argument("--unk0", type=int, default=None,
                    help="6: dual BG layers (EoS upper layer in front of sprites), 1: one layer "
                         "(default: by the converted BMA's layer count)")
    a = ap.parse_args()
    name = a.map[len("MAP_"):] if a.map.startswith("MAP_") else a.map
    mp, fid, stem, lv = "MAP_" + name, "MAP_FILE_ID_" + name, a.stem, a.level.upper()
    # ground_files_table.c keeps its sky rows as one sorted block of E* names
    if not stem.startswith("E"):
        sys.exit(f"add_sky_ground_map.py: the stem {stem} must start with E (e.g. EX1602A)")
    # (an animated BPA the converter kept is in data/map_bg_anim)
    files = sorted((p for d in ("data/map_bg", "data/map_bg_anim") for p in (ROOT / d).glob(stem + "*")
                    if re.fullmatch(re.escape(stem) + r"(c\.bpc|m\.bma|\.bpl|\d+\.bpa)", p.name)), key=lambda p: p.name)
    if not any(p.name == stem + ".bpl" for p in files):
        sys.exit(f"add_sky_ground_map.py: no data/map_bg/{stem}.bpl: run convert_eos_ground_map.py first")
    lz(files)
    if a.unk0 is None:
        from skytemple_files.common.types.file_types import FileType
        bma = FileType.BMA.deserialize((ROOT / "data/map_bg" / f"{stem}m.bma").read_bytes())
        a.unk0 = 6 if bma.number_of_layers == 2 else 1   # a one-layer map read as two draws garbage
    syms = {p.name: "gFile" + p.name.split(".")[0] for p in files}
    bpas = [syms[p.name][len("gFile"):] for p in files if p.suffix == ".bpa"]

    s = read("include/constants/ground_map.h")
    if not re.search(rf"^\s+{mp},", s, re.M):
        s = insert_after_line(s, rf"^\s+{a.after},", f"    {mp},  /* EoS {lv}: {a.what} */\n", "ground_map.h")
        write("include/constants/ground_map.h", s)

    s = read("include/map_files_table.h")
    if not re.search(rf"\b{fid}\b", s):   # (not a prefix of another id: ..._LAKE / ..._LAKE_VIEW)
        prev = "MAP_FILE_ID_" + a.after[len("MAP_"):]
        s = insert_after_line(s, rf"^\s+{prev},", f"    {fid},\n", "map_files_table.h")
        write("include/map_files_table.h", s)

    s = read("src/map_files_table.c")
    if f"[{fid}]" not in s:
        bpa = ", ".join([f'"{b}"' for b in bpas] + ["NULL"] * (4 - len(bpas)))
        entry = (f"    [{fid}] = {{\n        /* {lv.lower()}: {a.what} */\n"
                 f'        .bplFileName = "{stem}",\n        .bpcFileName = "{stem}c",\n'
                 f'        .bmaFileName = "{stem}m",\n        .bpaFileNames = {{{bpa}}},\n    }},\n')
        i = s.rindex("#endif\n};")
        s = s[:i] + entry + s[i:]
        write("src/map_files_table.c", s)

    s = read("src/ground_map_files_sky.c")
    if syms[stem + ".bpl"] + "[]" not in s:
        rows = []
        for p in files:
            src = f"data/map_bg_lz/{p.name}.lz" if p.suffix == ".bma" else f"{p.parent.relative_to(ROOT)}/{p.name}"
            rows.append(f'const u8 {syms[p.name]}[] ALIGNED(4) = INCBIN_U8("{src}");\n')
        i = s.rindex("#endif")
        s = s[:i] + "".join(rows) + s[i:]
        write("src/ground_map_files_sky.c", s)

    s = read("src/ground_files_table.c")
    if f'"{stem}"' not in s:
        # externs: next to the other E* ones
        ext = "".join(f"extern const u8 {syms[p.name]}[];\n" for p in files)
        last_ext = list(re.finditer(r"^extern const u8 gFileE\w+\[\];\n", s, re.M))[-1]
        s = s[:last_ext.end()] + ext + s[last_ext.end():]
        # the sky block: [396 + i] entries named E*, sorted
        rows = list(re.finditer(r'^    \[(\d+)\] = \{ "(E\w+)", &(gFile\w+), \},([^\n]*)\n', s, re.M))
        block = [r for r in rows if int(r.group(1)) >= 396]
        start, end = block[0].start(), block[-1].end()
        if s[start:end].count("\n") != len(block):
            sys.exit("add_sky_ground_map.py: ground_files_table.c's sky block is not contiguous")
        entries = [(r.group(2), r.group(3), r.group(4)) for r in block]
        entries += [(syms[p.name][len("gFile"):], syms[p.name], "") for p in files]
        entries.sort(key=lambda e: e[0])
        new = "".join(f'    [{396 + i}] = {{ "{n}", &{g}, }},{c}\n' for i, (n, g, c) in enumerate(entries))
        s = s[:start] + new + s[end:]
        write("src/ground_files_table.c", s)
        h = read("include/ground_files_table.h")
        h = re.sub(r"#define SKY_GROUND_FILES \d+", f"#define SKY_GROUND_FILES {len(entries)}", h, count=1)
        write("include/ground_files_table.h", h)

    s = read("src/ground_map_conversion_table.c")
    if f"[{mp}] =" not in s:
        prev = re.search(rf"^    \[{a.after}\] = \{{\n.*?^    \}},\n", s, re.M | re.S)
        if not prev:
            sys.exit(f"add_sky_ground_map.py: no [{a.after}] in ground_map_conversion_table.c")
        layers = "; unk0 6: dual BG layers" if a.unk0 == 6 else ""
        entry = (f"    [{mp}] = {{\n        /* EoS {lv}: {a.what}{layers} */\n        .unk0 = {a.unk0},\n"
                 f"        .groundPlaceId = GROUND_PLACE_SCENE,\n        .mapFileTableId = {fid},\n"
                 f'        .unk6 = -1,\n        .text = _("{a.text}"),\n    }},\n')
        s = s[:prev.end()] + entry + s[prev.end():]
        write("src/ground_map_conversion_table.c", s)

    s = read("src/map_script_table.c")
    if f"[{mp}]" not in s:
        s = insert_after_line(s, rf"^\s+\[{a.after}\] = ", f"    [{mp}] = &gGroundScript_{a.station},\n",
                              "map_script_table.c")
        write("src/map_script_table.c", s)
    print(f"{mp}: {len(files)} files ({', '.join(p.name for p in files)}), station {a.station}")


if __name__ == "__main__":
    main()
