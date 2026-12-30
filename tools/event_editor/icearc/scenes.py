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
_wmt = importlib.util.spec_from_file_location("world_map_tail", ROOT / "tools/event_editor/world_map_tail.py")
WMT = importlib.util.module_from_spec(_wmt)
_wmt.loader.exec_module(WMT)
sys.path.insert(0, str(ROOT / "tools/event_editor/ch9"))
_c9 = importlib.util.spec_from_file_location("ch9_camps", ROOT / "tools/event_editor/ch9/camps.py")
C9 = importlib.util.module_from_spec(_c9)
_c9.loader.exec_module(C9)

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
    # the ice block and Scizor stand at the top of the pit: the GBA's shorter
    # screen looks 32 px higher than EoS's camera so they are in view
    for g in (81, 82, 83):
        s = re.sub(rf"(\nscript g{g}_s0_station .*?SKY_CAMERA_SET x=184 y=)160", r"\g<1>128", s, count=1, flags=re.S)
    # back in town: 12 px higher, so Scizor shows under their portrait
    s = re.sub(r"(\nscript g84_s0_station .*?SKY_CAMERA_SET x=96 y=)128", r"\g<1>116", s, count=1, flags=re.S)
    # group 80 goes on where group 79's pan ended (the world map between them
    # reloads the map)
    s = re.sub(r"(\nscript g80_s0_station .*?SELECT_ENTITIES [^\n]*\n)", r"\1    SKY_CAMERA_SET x=188 y=220\n", s, count=1, flags=re.S)
    # ... and the team stands where group 79's walk ended (the map reloads)
    s = re.sub(r"(\nactors g80_s0_lives\n(?:    actor [^\n]*\n)+)",
               lambda m: m[1].replace("y=52.5", "y=34.5"), s)
    # D79P11A's save statue (EoS's supervision_StationCommon(0), OBJECT001)
    for g in (79, 80):
        s = re.sub(rf"(\nsectors g{g}\n    sector[^\n]*?)( station=\d+)", rf"\1 objects=g{g}_s0_statue\2", s)
        s = re.sub(rf"(\n# group {g}: [^\n]*\n# -+\n)",
                   rf"\1\nobjects g{g}_s0_statue\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x=27 y=45\nend\n", s)
    s = re.sub(r"    # TODO eos: (SetEffect<|worldmap_|dungeon_mode\(|supervision_ExecuteCommon)([^\n]*)",
               r"    # eos: \1\2 (nothing on the GBA)", s)
    s = re.sub(r"    # TODO eos: (main_Enter\w+\([^\n]*)", r"    # eos: \1 (the event script)", s)
    s = s.replace("(the event script)\n    HALT\n", "(the event script)\n")
    s = s.replace("(the dungeon entered above)\n    HALT\n", "(the dungeon entered above)\n")
    return s


def world_maps(s):
    """The clouds parting over the Icy Area (Mr. Mime's tale) and the Crevice
    Cave mark (the chasm): EoS's top screen, as groups of their own."""
    s = WMT.split(s, group=78, new_group=85, select_map="SKY_WORLD_MAP_6")
    s = WMT.split(s, group=79, new_group=86, select_map="SKY_WORLD_MAP_8")
    # EoS resets the panel after the top screen goes: nothing on the GBA
    # the text box covers the bottom of the map: the arrow is seen first
    s = re.sub(r"(\n    SKY_WORLD_MARK what=2 x=(?:75|83) [^\n]*)", r"\1\n    WAIT 60", s)
    # worldmap_BlinkMark: the dot on the place (Blizzard Island, Crevice Cave)
    for x, y in ((75, 275), (83, 291)):
        s = re.sub(rf"(\n    SKY_WORLD_MARK what=2 x={x} y={y} [^\n]*)",
                   rf"\n    SKY_WORLD_MARK what=4 x={x} y={y}   # EoS worldmap_BlinkMark\1", s)
    # group 78's end faded the text layer: its messages need it back
    s = re.sub(r"(\nscript g85_s0_station .*?\n    FADE_IN wait=TRUE frames=30\n)",
               r"\1    FADE2_IN wait=TRUE frames=0\n", s, count=1, flags=re.S)
    for g in (78, 79):   # (the world map follows: the scene does not fade back in)
        a = s.index(f"script g{g}_s0_station ")
        b = s.index("\nend\n", a)
        st = re.sub(r"\n    SKY_CHANGE_GROUND map=SKY_WORLD_MAP_\d[^\n]*", "", s[a:b])
        head, mode, tail = st.partition("    # eos: dungeon_mode(")
        s = s[:a] + head + mode + re.sub(r"\n    FADE2?_IN [^\n]*", "", tail) + s[b:]
    return s


def strip(main):
    """The file without the arc's groups, nor any after them (manaphy/scenes.py
    adds those again): station numbers follow the order of the groups."""
    for n in range(60):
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


# EoS's two join rooms of the postgame: a save statue, the way on, the way back
# to the start.  D35P21A (the Miracle Sea's) is added by manaphy/scenes.py.
REST = dict(group=87, name="the Crevice Cave rest stop", map="SKY_CREVICE_REST", level="D79P21A",
            bgm="SKY_IN_THE_DEPTHS_OF_THE_PIT", event="SKY_ICE_REST_ON_EVENT", south="SKY_ICE_REST_BACK_EVENT",
            rock=(29.5, 29), rock_src="enter02", trigger=(24, 11, 9, 4), objects=[],
            links={1: ((30.5, 33.5, "SOUTH"), (26.5, 33.5, "SOUTH")), 2: ((30.5, 35.5, "SOUTH"), (26.5, 35.5, "SOUTH"))})


def rest_stop(s, rom_path, c):
    """A join room as the story's rest stops (ch9/camps.py), in gs208, with the
    way back (EoS's enter12 question) as a second ground event."""
    talk = C9.F.Talk(C9.E.Rom(rom_path))
    st, rows = C9.build(talk, c)
    g, lv = c["group"], c["level"]
    st = st.replace("s_gs181_", "s_gs208_").replace("ch3_hero", "peak_hero").replace("ch3_partner", "peak_partner")
    st = st.replace("&s_gs208_g%d_way_on_sref }," % g,
                    "&s_gs208_g%d_way_on_sref },\n    { 9, 4, 0, 0, { 24, 45, 0, 0 }, &s_gs208_g%d_way_back_sref }," % (g, g))
    st = (f"script g{g}_way_back control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # EoS {lv} enter12: the way back\n"
          f"    DEBUGINFO\n    EXECUTE_FUNCTION {c['south']}\n    HALT\nend\n\n") + st
    s = re.sub(rf"\n# -+\n# group {g}: .*?(?=\n# -+\n# group |\nstations\n)", "", s, flags=re.S)
    s = re.sub(rf"\n(?:sectors g{g}\n.*?\nend\n)", "", s, flags=re.S)
    s = re.sub(rf"\n    g{g}(?:_s0_station)?(?=\n)", "", s)
    head = "# " + "-" * 72
    a = s.index("\nstations\n")
    s = s[:a] + f"\n{head}\n# group {g}: {c['name']}, the free roam (EoS {lv})\n{head}\n\n" + st + s[a:]
    a = s.index("\nend\n", s.index("\nstations\n"))
    s = s[:a] + f"\n    g{g}_s0_station" + s[a:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + rows + s[a:]
    a = s.index("\nend", s.index("\ngroups\n") + 1)
    s = s[:a] + f"\n    g{g}" + s[a:]
    # its sector's station number is its place in the list
    a = s.index("\nstations\n")
    names = s[a + len("\nstations\n"):s.index("\nend\n", a)].split()
    s = re.sub(rf"(\nsectors g{g}\n(?:    sector[^\n]*\n)*?    sector events=g{g}_s0_evts station=)\d+",
               rf"\g<1>{names.index(f'g{g}_s0_station')}", s)
    # (JUMP_STATION takes that place too, not the group's number)
    s = re.sub(rf"JUMP_STATION {g} 0(\s+# {re.escape(c['name'])})",
               rf"JUMP_STATION {names.index(f'g{g}_s0_station')} 0\1", s)
    # the station's way in (skypeak/station.py's hub): this map is one of its free roams
    if f"MAP_{c['map']} " not in s:
        n = max(int(k) for k in re.findall(r"    COND_EQUAL MAP_\w+ (\d+)\n", s[:s.index("# group 1:")])) + 1
        s = s.replace("    SELECT_MAP SKY_GUILD_B2F   # (no other map", f"    COND_EQUAL MAP_{c['map']} {n}\n    SELECT_MAP SKY_GUILD_B2F   # (no other map", 1)
        s = s.replace("    JUMP_SCRIPT COMMON_ENTER\n", f"    JUMP_SCRIPT COMMON_ENTER\n  LABEL {n}\n    JUMP_STATION {names.index(f'g{g}_s0_station')} 0   # {c['name']}\n", 1)
    return s


def main():
    chunk = C16.one_selection(clean(translate(sys.argv[1])))
    main_text = strip(SCENES.read_text())
    # name slots the file does not yet have
    for line in re.findall(r"^#define NPC_\w+ \d+$", chunk, re.M):
        name = line.split()[1]
        if not re.search(rf"^#define {name} ", main_text, re.M):
            main_text = main_text.replace("#define NPC_PLAYER 0\n", f"#define NPC_PLAYER 0\n{line}\n", 1)
    SCENES.write_text(rest_stop(world_maps(merge(main_text, chunk)), sys.argv[1], REST))


if __name__ == "__main__":
    main()
