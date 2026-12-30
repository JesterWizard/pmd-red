#!/usr/bin/env python3
"""The ice arc (EoS's S02: documentation/Features/SkyIceArc.md) as gs208
groups 78.., appended to Sky Peak's scene file (replacing them if already
there).

    python3 tools/event_editor/icearc/scenes.py EOS.nds   (from the repository root)
"""
import importlib.util
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SCENES = ROOT / "events/sky/scenes/sky_d13p02_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)
E = C16.E

FIRST_GROUP = 78
SCRIPTS = ("P01P01A/s02p0101",    # 78: Mr. Mime's tale, in Treasure Town
           "D79P11A/s02p0201",    # 79: the foot of Crevice Cave
           "D79P11A/s02p0301",    # 80: on into the cave
           "D79P41A/s02p0501",    # 81: Froslass, before the fight
           "D79P41A/s02p0601",    # 82: Froslass, a return to her
           "D79P41A/s02p0701",    # 83: Scizor, after the fight
           "P01P01A/s02p0702")    # 84: back in town

def translate(rom_path):
    rom = E.Rom(rom_path)
    E.LEVELS.update({"D79P11A": "SKY_BLIZZARD_ENTRY", "D79P41A": "SKY_CREVICE_PIT"})
    sf = E.SceneFile("D13P02", rom, prefix="s_gs208_",
                     debug_file="src/data/ground/sky/ground_data_d13p02_station.h",
                     first_group=FIRST_GROUP, chapter=E.SKY_PEAK_CHAPTER)
    E.load_items(rom, sf)
    for name in SCRIPTS:
        sf.add(*rom.load(f"SCRIPT/{name}"), sector=0)
    return sf.text([])


def walkers(s, g):
    """The hero is EoS's PLAYER_APPOINT (the leader); the partner walks beside.
    EoS's three silent adventurers are left out."""
    hero = re.search(rf"\nscript {g}_s0_player_appoint\b.*?\nend\n", s, re.S)
    if not hero:
        return s
    hero = hero.group(0)
    partner = hero.replace(f"{g}_s0_player_appoint", f"{g}_s0_partner").replace("PLAYER_APPOINT, layer 0", "the partner")
    partner = re.sub(r"\n    AWAIT_CUE_COND 7\d 0[^\n]*done[^\n]*", "", partner)
    s = s.replace(hero, hero + partner)
    return re.sub(rf"actor kind=SKY_LIVES_PLAYER_APPOINT (facing=\w+) x=([\d.]+) y=([\d.]+) script={g}_s0_player_appoint[^\n]*",
                  lambda m: f"actor kind=0 {m[1]} x={m[2]} y={m[3]} script={g}_s0_player_appoint\n"
                            f"    actor kind=34 {m[1]} x={float(m[2]) - 3:g} y={m[3]} script={g}_s0_partner", s)


def clean(s):
    s = re.sub(r"\nscript g\d+_s0_adventure_npc\d\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\n    actor kind=SKY_LIVES_ADVENTURE_NPC\d [^\n]*", "", s)
    s = re.sub(r"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) ADVENTURE_NPC\d[^\n]*", "", s)
    s = re.sub(r"\n    # eos: SetPositionInitial<actor ACTOR_ADVENTURE[^\n]*", "", s)
    for n in range(len(SCRIPTS)):
        s = walkers(s, f"g{FIRST_GROUP + n}")
    s = s.replace("    FANFARE_PLAY2 SE_SKY_EVENT_SUB02_ICE_02", "    # eos: not converted: se_Play SE_SKY_EVENT_SUB02_ICE_02")
    s = s.replace("\n    WAIT_FANFARE2 SE_SKY_EVENT_SUB02_ICE_02", "")
    # EoS's ice props on the pit's picture (objects d79p41a1: not converted, as
    # Sky Peak's cleansing objects)
    s = re.sub(r"\nscript g\d+_s\d+_obj\d+_d79p41a1\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\nobjects g\d+_s\d+_objs\n.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\n    sector objects=g\d+_s\d+_objs(?=\n)", "", s)
    s = re.sub(r" objects=g\d+_s\d+_objs", "", s)
    # Scizor stands three tiles above Froslass: the GBA's shorter screen looks
    # 24 px higher than EoS's camera so they are in view (the white covers the cut)
    s = re.sub(r"(\nscript g83_s0_station .*?SKY_CAMERA_SET x=184 y=)160", r"\g<1>136", s, count=1, flags=re.S)
    # the Pit's ice pillars were group 83's sector 2: Scizor's sector moves up
    s = s.replace("SELECT_LIVES group=-1 sector=3   # EoS supervision_Acting(3)\n    FANFARE_PLAY2 466",
                  "SELECT_LIVES group=-1 sector=2   # EoS supervision_Acting(3)\n    FANFARE_PLAY2 466")
    s = re.sub(r"\n    SELECT_OBJECTS[^\n]*", "", s)
    s = re.sub(r"\n    (?:AWAIT_CUE\w*|ALERT_CUE)[^\n]*D79P41A1\w*[^\n]*", "", s)
    s = re.sub(r"    # TODO eos: (SetEffect<|worldmap_|dungeon_mode\(|supervision_ExecuteCommon)([^\n]*)",
               r"    # eos: \1\2 (nothing on the GBA)", s)
    s = re.sub(r"    # TODO eos: (main_Enter\w+\([^\n]*)", r"    # eos: \1 (the event script)", s)
    s = s.replace("(the event script)\n    HALT\n", "(the event script)\n")
    s = s.replace("(the dungeon entered above)\n    HALT\n", "(the dungeon entered above)\n")
    return s


def strip(main):
    """The file without the arc's groups."""
    for n in range(len(SCRIPTS)):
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
        main = re.sub(r"(\ngroups\n(?:    \w+\n)+)", lambda m: m[1] + f"    g{g}\n", main, count=1)
    return main


def main():
    chunk = C16.one_selection(clean(translate(sys.argv[1])))
    main_text = strip(SCENES.read_text())
    # name slots the file does not yet have
    for line in re.findall(r"^#define NPC_\w+ \d+$", chunk, re.M):
        name = line.split()[1]
        if not re.search(rf"^#define {name} ", main_text, re.M):
            main_text = main_text.replace("#define NPC_PLAYER 0\n", f"#define NPC_PLAYER 0\n{line}\n", 1)
    SCENES.write_text(merge(main_text, chunk))


if __name__ == "__main__":
    main()
