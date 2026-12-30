#!/usr/bin/env python3
"""The Miracle Sea arc (EoS's S03: documentation/Features/SkyManaphyArc.md) as
gs208 groups 88.., appended to Sky Peak's scene file after the ice arc
(replacing them if already there).

    python3 tools/event_editor/manaphy/scenes.py EOS.nds   (from the repository root)
"""
import importlib.util
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SCENES = ROOT / "events/sky/scenes/sky_d13p02_scenes.scene"


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, ROOT / path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


IA = _load("icearc_scenes", "tools/event_editor/icearc/scenes.py")
C16, E, WMT = IA.C16, IA.E, IA.WMT

FIRST_GROUP = 88
SCRIPTS = ("G01P04A/s03p0101",    # 88: Sunflora on the Surrounded Sea
           "D34P41A/s03p0201",    # 89: the Surrounded Sea's end: an Egg
           "H02P99A/s03p0301",    # 90: the Egg hatches
           "G01P04A/s03p0302",    # 91: a Manaphy
           "H02P99A/s03p0401",    # 92: Manaphy is hungry
           "G01P04A/s03p0501",    # 93: a Blue Gummi
           "H02P99A/s03p0502",    # 94
           "H02P99A/s03p0601",    # 95
           "H02P99A/s03p0701",    # 96
           "P01P01A/s03p0801",    # 97
           "D01P11A/s03p0901",    # 98: the beach
           "H02P99C/s03p0902",    # 99
           "H02P99A/s03p0903",    # 100
           "P01P01A/s03p1001",    # 101
           "P01P01A/s03p1101",    # 102
           "P01P01A/s03p1201",    # 103
           "D01P11A/s03p1301",    # 104: Manaphy falls ill
           "H02P99A/s03p1302",    # 105: the Miracle Sea
           "H02P99A/s03p1401",    # 106
           "D35P41A/s03p1501",    # 107: Gyarados, before the fight
           "D35P41A/s03p1601",    # 108: a return to him
           "D35P41A/s03p1701",    # 109: after the fight
           "H02P99A/s03p2001",    # 110
           "H01P99A/s03p2002",    # 111
           "D01P11B/s03p2003",    # 112: farewell
           "H02P99A/s03p2004")    # 113
LEVELS = {"D34P41A": "SKY_SURROUNDED_END", "H02P99A": "SKY_BLUFF_INSIDE_PEAK", "H02P99C": "SKY_BLUFF_NIGHT_PEAK",
          "D35P41A": "SKY_MIRACLE_DEPTHS", "H01P99A": "SKY_SHARPEDO_BLUFF_PEAK",
          "G01P04A": "SKY_GUILD_B2F_PEAK", "D01P11A": "SKY_BEACH_DAY_PEAK", "D01P11B": "SKY_BEACH_DUSK_PEAK"}

# the Miracle Sea's rest stop (D35P21A, GROUND_ENTER 90), as the ice arc's
REST = dict(group=FIRST_GROUP + len(SCRIPTS), name="the Miracle Sea rest stop", map="SKY_MIRACLE_REST",
            level="D35P21A", bgm="SKY_IN_THE_DEPTHS_OF_THE_PIT", event="SKY_SEA_REST_ON_EVENT",
            south="SKY_SEA_REST_BACK_EVENT", rock=(29.5, 29), rock_src="enter02", trigger=(24, 11, 9, 4),
            objects=[], links=IA.REST["links"])


def translate(rom_path):
    rom = E.Rom(rom_path)
    E.LEVELS.update(LEVELS)
    E.LEVELS_PEAK.update(LEVELS)   # (before chapter 3's names, which are on gs181)
    sf = E.SceneFile("D13P02", rom, prefix="s_gs208_",
                     debug_file="src/data/ground/sky/ground_data_d13p02_station.h",
                     first_group=FIRST_GROUP, chapter=E.SKY_PEAK_CHAPTER)
    E.load_items(rom, sf)
    for name in SCRIPTS:
        sf.add(*rom.load(f"SCRIPT/{name}"), sector=0)
    return sf.text([])


def clean(s):
    for n in range(len(SCRIPTS)):
        s = re.sub(rf"\nscript g{FIRST_GROUP + n}_s0_adventure_npc\d\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\n    actor kind=SKY_LIVES_ADVENTURE_NPC\d [^\n]*", "", s)
    s = re.sub(r"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) ADVENTURE_NPC\d[^\n]*", "", s)
    s = re.sub(r"\n    # eos: SetPositionInitial<actor ACTOR_ADVENTURE[^\n]*", "", s)
    for n in range(len(SCRIPTS)):
        s = IA.walkers(s, f"g{FIRST_GROUP + n}")
    s = re.sub(r"    # TODO eos: (SetEffect<|worldmap_|dungeon_mode\(|supervision_ExecuteCommon|switch \()([^\n]*)",
               r"    # eos: \1\2 (nothing on the GBA)", s)
    s = re.sub(r"    # TODO eos: (main_Enter\w+\([^\n]*)", r"    # eos: \1 (the event script)", s)
    s = re.sub(r"\n    UPDATE_VARINT CALC_SET ATTENDANT2_KIND [^\n]*", "", s)
    s = s.replace("(the event script)\n    HALT\n", "(the event script)\n")
    return s


def world_maps(s):
    """The world map with the dot on a new place (EoS's top screen, level 8)."""
    for group, new, x, y in ((88, 115, 203, 291), (105, 116, 83, 131)):
        s = WMT.split(s, group=group, new_group=new, select_map="SKY_WORLD_MAP_8")
        s = re.sub(rf"(\n    SKY_WORLD_MARK what=2 x={x} [^\n]*)", r"\1\n    WAIT 60", s)
        s = re.sub(rf"(\n    SKY_WORLD_MARK what=2 x={x} y={y} [^\n]*)",
                   rf"\n    SKY_WORLD_MARK what=4 x={x} y={y}   # EoS worldmap_BlinkMark\1", s)
        a = s.index(f"script g{new}_s0_station ")
        s = s[:a] + re.sub(r"(\n    FADE_IN wait=TRUE frames=30\n)", r"\1    FADE2_IN wait=TRUE frames=0\n", s[a:], count=1)
        a = s.index(f"script g{group}_s0_station ")
        b = s.index("\nend\n", a)
        st = re.sub(r"\n    SKY_CHANGE_GROUND map=SKY_WORLD_MAP_\d[^\n]*", "", s[a:b])
        head, mode, tail = st.partition("    # eos: dungeon_mode(")
        s = s[:a] + head + mode + tail + s[b:]
    return s


def strip(main):
    """The file without the arc's groups."""
    for n in range(len(SCRIPTS) + 30):
        g = FIRST_GROUP + n
        main = re.sub(rf"\n# -+\n# group {g}: .*?(?=\n# -+\n# group |\nstations\n)", "", main, flags=re.S)
        main = re.sub(rf"\nsectors g{g}\n.*?\nend\n", "", main, flags=re.S)
        main = re.sub(rf"\n    g{g}(?:_s0_station)?(?=\n)", "", main)
    return main


def merge(main, chunk):
    start = chunk.index(f"\n# group {FIRST_GROUP}:") - len("\n# " + "-" * 72)
    body = chunk[start:chunk.index("\nstations\n")]
    nums = "|".join(str(FIRST_GROUP + n) for n in range(len(SCRIPTS)))
    sectors = "".join(f"\n{m}\n" for m in re.findall(rf"^sectors g(?:{nums})\n.*?^end$", chunk, re.M | re.S))
    main = main.replace("\nstations\n", body + "\nstations\n", 1)
    main = main.replace("\ngroups\n", sectors + "\ngroups\n", 1)
    for n in range(len(SCRIPTS)):
        g = FIRST_GROUP + n
        main = re.sub(r"(\nstations\n(?:    \w+\n)+)", lambda m: m[1] + f"    g{g}_s0_station\n", main, count=1)
    a = main.index("\nend", main.index("\ngroups\n") + 1)
    main = main[:a] + "".join(f"\n    g{FIRST_GROUP + n}" for n in range(len(SCRIPTS))) + main[a:]
    rows = re.findall(rf"^    group g(?:{nums})\b.*$", chunk, re.M)
    if rows:
        raise SystemExit(f"unexpected rows {rows[:2]}")
    return main


def main():
    chunk = C16.one_selection(clean(translate(sys.argv[1])))
    main_text = strip(SCENES.read_text())
    for line in re.findall(r"^#define NPC_\w+ \d+$", chunk, re.M):
        name = line.split()[1]
        if not re.search(rf"^#define {name} ", main_text, re.M):
            main_text = main_text.replace("#define NPC_PLAYER 0\n", f"#define NPC_PLAYER 0\n{line}\n", 1)
    SCENES.write_text(IA.rest_stop(world_maps(merge(main_text, chunk)), sys.argv[1], REST))


if __name__ == "__main__":
    main()
