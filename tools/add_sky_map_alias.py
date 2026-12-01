#!/usr/bin/env python3
"""Register a map id of its own for an existing sky map (its files), so that
SELECT_MAP on it selects another station: a chapter's scenes on an existing
map (MAP_SKY_GUILD_B1F_CH13: MAP_SKY_GUILD_B1F's files, gs192).

    tools/add_sky_map_alias.py MAP_SKY_GUILD_B1F_CH13 MAP_SKY_GUILD_B1F gs192 --after MAP_SKY_QUICKSAND_CAVE_WAY_IN \
        --why "chapter 13's station (gs192)"

It adds the id to include/constants/ground_map.h (after --after), an entry in
src/ground_map_conversion_table.c (the base map's unk0, files and place name)
and one in src/map_script_table.c. Idempotent.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("alias")
    ap.add_argument("base")
    ap.add_argument("station", help="e.g. gs192")
    ap.add_argument("--after", required=True, help="the MAP_SKY_* the alias follows in the enum")
    ap.add_argument("--why", required=True, help="what SELECT_MAP selects, e.g. \"chapter 13's station (gs192)\"")
    a = ap.parse_args()

    p = ROOT / "include/constants/ground_map.h"
    s = p.read_text()
    if not re.search(rf"^\s*{a.alias},", s, re.M):
        m = re.search(rf"^(\s*){a.after},[^\n]*\n", s, re.M)
        if not m:
            sys.exit(f"{a.after} not in ground_map.h")
        s = s[:m.end()] + f"{m.group(1)}{a.alias},\n" + s[m.end():]
        p.write_text(s)

    p = ROOT / "src/ground_map_conversion_table.c"
    s = p.read_text()
    if f"[{a.alias}] =" not in s:
        m = re.search(rf"    \[{a.base}\] = \{{\n(.*?)\n    \}},\n", s, re.S)
        if not m:
            sys.exit(f"{a.base} not in ground_map_conversion_table.c")
        body = m.group(1)
        unk0 = re.search(r"\.unk0 = (\d+)", body).group(1)
        files = re.search(r"\.mapFileTableId = (\w+)", body).group(1)
        text = re.search(r"\.text = (_\(\"[^\"]*\"\))", body).group(1)
        entry = (f"    [{a.alias}] = {{\n"
                 f"        /* {a.base}'s files; a map id of its own so that SELECT_MAP\n"
                 f"         * selects {a.why} */\n"
                 f"        .unk0 = {unk0},\n        .groundPlaceId = GROUND_PLACE_SCENE,\n"
                 f"        .mapFileTableId = {files},\n        .unk6 = -1,\n        .text = {text},\n    }},\n")
        i = s.rindex("#endif", 0, s.rindex("};"))
        s = s[:i] + entry + s[i:]
        p.write_text(s)

    p = ROOT / "src/map_script_table.c"
    s = p.read_text()
    if f"[{a.alias}] =" not in s:
        last = list(re.finditer(r"^    \[MAP_SKY_\w+\] = &gGroundScript_gs\d+,\n", s, re.M))[-1]
        s = s[:last.end()] + f"    [{a.alias}] = &gGroundScript_{a.station},\n" + s[last.end():]
        p.write_text(s)
    print(f"{a.alias}: {a.base}'s files on {a.station}")


if __name__ == "__main__":
    main()
