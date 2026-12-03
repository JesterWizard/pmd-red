#!/usr/bin/env python3
"""Add an Explorers of Sky ground object (GROUND/<file>.wan) to the sky build.

    tools/add_sky_ornament.py EOS.nds GROUND/v10p01c1.wan lakelight SKY_OBJ_LAKE_LIGHT_1 \
        --what "Fogbound Lake: a light over the water" [--share-palette ORNAMENT]
    tools/add_sky_ornament.py EOS.nds md:554 kangaskhanrock SKY_OBJ_KANGASKHAN_ROCK \
        --what "..." --red-palette   # monster.md entry 554's sprite (the Kangaskhan Rock) on a Red palette

(`md:N` takes monster.md entry N's sprite from MONSTER/monster.bin, as an
object; `--red-palette [N]` puts it on one of Red's overworld palettes, so it
takes no extra object palette.)

Does every step chapter 8's objects (and Sharpedo Bluff's greenery) took by
hand:

  * tools/convert_eos_wan_to_ax.py ornament (src/data/ornament/<name>.h,
    graphics/ornament/<Name>/, graphics/ornament/pal/<name>.pal with
    --own-palette, the default);
  * include/sky_story.h: the SKY_OBJ_* kind (the next number);
  * src/ground_object.c: its type (a plain prop);
  * src/ground_sprite_data.c: its palette slot (gUnknown_81178F4, 0x12x..) and
    its kind (VRAM: 16 tiles a unit, from the converter's largest pose);
  * src/ornament_files_table.c / include/ornament_files_table.h (sorted, the
    count), include/ornament_gfx.h, src/ornament_gfx5.c;
  * tools/event_editor/eos_import.py OBJECTS: the EoS object name -> the kind.

Idempotent: an ornament already registered is left as it is.
"""
import argparse
import math
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def rw(path, fn):
    p = ROOT / path
    s = p.read_text()
    t = fn(s)
    if t != s:
        p.write_text(t)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("rom")
    ap.add_argument("wan", help="GROUND/<file>.wan")
    ap.add_argument("name", help="lowercase ornament name, e.g. lakelight")
    ap.add_argument("kind", help="SKY_OBJ_* constant")
    ap.add_argument("--what", required=True, help="a few words: what it is (comments)")
    ap.add_argument("--share-palette", metavar="ORNAMENT", help="use that ornament's own palette")
    ap.add_argument("--merge-palette", metavar="WAN", action="append",
                    help="an own palette that also fits this EoS object (repeatable); "
                         "the others then use --share-palette NAME")
    ap.add_argument("--red-palette", metavar="N", type=int, nargs="?", const=-1,
                    help="one of Red's overworld palettes (N, or the closest): no extra object palette")
    a = ap.parse_args()
    name, kind = a.name.lower(), a.kind
    cap = name.capitalize()
    eos = Path(a.wan).stem.lower()
    conv = [sys.executable, str(ROOT / "tools/convert_eos_wan_to_ax.py"), "ornament", a.rom, a.wan, name]
    if a.red_palette is not None:
        conv += ["--palette", str(a.red_palette)] if a.red_palette >= 0 else []
    else:
        conv += ["--share-palette", a.share_palette] if a.share_palette else ["--own-palette"]
        for w in a.merge_palette or []:
            conv += ["--merge-palette", w]
    own = a.red_palette is None and not a.share_palette
    out = subprocess.run(conv, check=True, capture_output=True, text=True, cwd=ROOT).stdout
    m = re.search(r"max (\d+) tiles", out)
    tiles = int(m.group(1)) if m else 16
    units = max(1, math.ceil(tiles / 16))
    m = re.search(r"palette (\d+),", out) if a.red_palette is not None else None
    print(out.strip().splitlines()[0] if out.strip() else name)

    h = (ROOT / "include/sky_story.h").read_text()
    if not re.search(rf"#define {kind}\b", h):
        nums = [int(x) for x in re.findall(r"#define SKY_OBJ_\w+\s+(\d+)", h)]
        num = max(nums) + 1
        last = list(re.finditer(r"^#define SKY_OBJ_\w+\s+\d+[^\n]*\n", h, re.M))[-1]
        h = h[:last.end()] + f"#define {kind:<24} {num} /* EoS {a.wan}: {a.what} */\n" + h[last.end():]
        (ROOT / "include/sky_story.h").write_text(h)

    rw("src/ground_object.c", lambda s: _obj_type(s, kind))

    def sprite_data(s):
        if f'"{name}p"' in s:
            return s
        if m:
            pal = f"0x{int(m.group(1)):03X}"
        elif a.share_palette:
            pal = re.search(rf'\{{ \d+, (0x[0-9A-F]+), "{a.share_palette}p" \}}', s).group(1)
        else:
            i = s.index("const char *const gUnknown_81178F4[] = {")
            j = s.index("#endif\n    NULL", i)
            idx = [int(x) for x in re.findall(r"/\* (\d+): 0x[0-9A-F]+ \*/", s[i:j])]
            n = max(idx) + 1
            last = re.findall(r"/\* \d+: (0x[0-9A-F]+) \*/", s[i:j])[-1]
            pal = f"0x{int(last, 16) + 1:03X}"
            s = s[:j] + f'    "{name}c", /* {n}: {pal} */\n' + s[j:]
        k = s.index("#endif\n    { -1, 0x000, NULL }")
        return s[:k] + f'    /* {a.what} (EoS {a.wan}) */\n    {{ {units}, {pal}, "{name}p" }},\n' + s[k:]
    rw("src/ground_sprite_data.c", sprite_data)

    def files(s):
        if f'"{name}p"' in s:
            return s
        rows = [f'    {{ "{name}p", &gAx{cap}, }},\n']
        if own:
            rows.append(f'    {{ "{name}c", &g{cap}Pal, }},\n')
        for r in rows:
            nm = re.search(r'"(\w+)"', r).group(1)
            ent = list(re.finditer(r'^    \{ "(\w+)", &\w+, \},\n', s, re.M))
            sky = s.index("#else", s.index("gOrnamentFiles"))   # the sky build's block
            end = s.index("#endif", sky)
            ent = [e for e in ent if sky < e.start() < end]
            pos = next((e.start() for e in ent if e.group(1) > nm), ent[-1].end())
            s = s[:pos] + r + s[pos:]
        return s
    rw("src/ornament_files_table.c", files)
    t = (ROOT / "src/ornament_files_table.c").read_text()
    sky = t[t.index("#else", t.index("gOrnamentFiles")):]
    count = len(re.findall(r'^    \{ "\w+", &\w+, \},', sky[:sky.index("#endif")], re.M))
    rw("include/ornament_files_table.h", lambda s: re.sub(r"(#ifdef SKY_STORY\n#define ORNAMENT_FILES_COUNT )\d+",
                                                          rf"\g<1>{count}", s, count=1))

    def gfx_h(s):
        if f"gAx{cap};" in s:
            return s
        add = f"extern const SiroArchive gAx{cap};\n" + (f"extern const RGB_Struct g{cap}Pal[];\n" if own else "")
        i = s.index("#endif\nextern const SiroArchive gAxFlag00;")
        return s[:i] + add + s[i:]
    rw("include/ornament_gfx.h", gfx_h)
    rw("src/ornament_gfx5.c", lambda s: s if f"ornament/{name}.h" in s else
       s[:s.rindex("#endif")] + f'#include "data/ornament/{name}.h"\n' + s[s.rindex("#endif"):])

    def objs(s):
        if a.wan.lower().startswith("md:") or f'"{eos}": "{kind}"' in s:   # md:N is an EoS actor, not an object
            return s
        i = s.index("OBJECTS = {")
        j = s.index("\n}\n", i)
        return s[:j] + f'\n    "{eos}": "{kind}",' + s[j:]
    rw("tools/event_editor/eos_import.py", objs)
    print(f"{kind}: {name} ({units} VRAM units)")


def _obj_type(s, kind):
    if f"[{kind} -" in s:
        return s
    i = s.index("static const struct GroundObjectTypeData sSkyGroundObjectTypes[] = {")
    j = s.index("\n};", i)
    return s[:j] + f"\n    [{kind} - SKY_OBJ_TOTEM_POLE_1] = {{ 1, 0, 0 }}," + s[j:]


if __name__ == "__main__":
    main()
