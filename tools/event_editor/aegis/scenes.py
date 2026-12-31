#!/usr/bin/env python3
"""The Aegis Cave arc (EoS's S04: documentation/Features/SkyAegisCave.md) as
gs208 groups 117.., appended to Sky Peak's scene file after the Miracle Sea arc
(replacing them if already there).

    python3 tools/event_editor/aegis/scenes.py EOS.nds   (from the repository root)
"""
import importlib.util
import re
import subprocess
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

FIRST_GROUP = 117
SCRIPTS = ("G01P04A/s04p0101",    # 117: Team Charm at the guild
           "D32P11A/s04p0201",    # 118: the first entrance
           "D32P11A/s04p0301",    # 119: out of Ice Aegis Cave
           "D32P31A/s04p0501",    # 120: before the Regice chamber
           "D32P31A/s04p0601",    # 121: Regice beaten
           "D32P12A/s04p0701",    # 122
           "D32P12A/s04p0901",    # 123
           "D32P32A/s04p1001",    # 124
           "D32P32A/s04p1101",    # 125: Regirock beaten
           "D32P33A/s04p1301",    # 126
           "D32P33A/s04p1401",    # 127
           "D32P33A/s04p1501",    # 128: Registeel beaten
           "D32P44A/s04p1601",    # 129: the Regigigas hall
           "D32P44A/s04p1701",    # 130
           "D32P44A/s04p1801",    # 131
           "D32P44A/s04p1901",    # 132: Regigigas beaten
           "D32P14A/s04p1902",    # 133: home
           "D32P44A/s04p2001",    # 134: Regigigas asks to join
           "D32P44A/s04p2101",    # 135
           "D32P31A/s04p2201",    # 136: the chambers once their Regi has joined
           "D32P32A/s04p2301",    # 137
           "D32P33A/s04p2401")    # 138
LEVELS = {"D32P11A": "SKY_AEGIS_REST1", "D32P12A": "SKY_AEGIS_REST2", "D32P13A": "SKY_AEGIS_REST3",
          "D32P14A": "SKY_AEGIS_EXIT", "D32P31A": "SKY_AEGIS_DOOR1", "D32P32A": "SKY_AEGIS_DOOR2",
          "D32P33A": "SKY_AEGIS_DOOR3", "D32P44A": "SKY_REGIGIGAS_HALL", "G01P04A": "SKY_GUILD_B2F_PEAK"}


def translate(rom_path):
    rom = E.Rom(rom_path)
    E.LEVELS.update(LEVELS)
    E.LEVELS_PEAK.update(LEVELS)
    sf = E.SceneFile("D13P02", rom, prefix="s_gs208_",
                     debug_file="src/data/ground/sky/ground_data_d13p02_station.h",
                     first_group=FIRST_GROUP, chapter=E.SKY_PEAK_CHAPTER)
    E.load_items(rom, sf)
    for name in SCRIPTS:
        sf.add(*rom.load(f"SCRIPT/{name}"), sector=0)
    return sf.text([])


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
    return main


def strip(main):
    for n in range(40):
        g = FIRST_GROUP + n
        main = re.sub(rf"\n# -+\n# group {g}: .*?(?=\n# -+\n# group |\nstations\n)", "", main, flags=re.S)
        main = re.sub(rf"\nsectors g{g}\n.*?\nend\n", "", main, flags=re.S)
        main = re.sub(rf"\n    g{g}(?:_s0_station)?(?=\n)", "", main)
    return main


NEW_FRIEND = {"s04p0601": "SKY_LIVES_REGICE", "s04p1101": "SKY_LIVES_REGIROCK",
              "s04p1501": "SKY_LIVES_REGISTEEL", "s04p2001": "SKY_LIVES_REGIGIGAS"}


def recruit(s, g, who, story_scripts):
    """EoS's MENU_ACCEPT_TEAM_MEMBER as a question, then SKY_AEGIS_RECRUIT. The
    chambers' Regis offer only after the story (scn 67 on), with even odds."""
    a = s.index(f"\n# group {g[1:]}:")
    b = s.find("\n# group ", a + 10)
    b = len(s) if b < 0 else b
    part = s[a:b]
    if story_scripts:
        part, n = re.subn(r"(    JUMPIF_SCENE_LT SCENARIO_MAIN 29 67 (\d+)[^\n]*\n)",
                          lambda m: m[1] + f"    SKY_AEGIS_HAVE who={who}\n    JUMPIF_EQUAL v=EVENT_LOCAL i=1 l={m[2]}\n"
                                           f"    SKY_AEGIS_COIN\n    JUMPIF_EQUAL v=EVENT_LOCAL i=0 l={m[2]}\n", part)
        assert n == 1, (g, "scenario test", n)
    name = re.search(r"\{(NAME_\d)\} joined the team", part)[1]
    part, n = re.subn(r"    # eos: switch \( ProcessSpecial\(PROCESS_SPECIAL_PREPARE_MENU_ACCEPT_TEAM_MEMBER[^\n]*\n"
                      r"    # eos: switch \( message_Menu\(MENU_ACCEPT_TEAM_MEMBER\)[^\n]*\n",
                      '    ASK2 flag=FALSE default=-1 who=-1 text="{CENTER_ALIGN}Will you let {%s} join your team?"\n'
                      '    CHOICE label=20 text="Yes"\n    CHOICE label=21 text="No"\n'
                      "    JUMP_LABEL 21   # (B / no choice)\n  LABEL 20\n"
                      f"    SKY_AEGIS_RECRUIT who={who}\n", part)
    part = part.replace("{%s}", "{" + name + "}")
    assert n == 1, (g, "menu", n)
    part, n = re.subn(r"(    TEXTBOX_CLEAR\n    ASK2 flag=FALSE default=-1 who=-1 text=\"\{CENTER_ALIGN\}Are you sure\?)",
                      "  LABEL 21\n\\1", part)
    assert n == 1, (g, "are you sure", n)
    return s[:a] + part + s[b:]


RECRUIT = {"s04p0601": (0, True), "s04p1101": (1, True), "s04p1501": (2, True), "s04p2001": (3, False)}


def walkers(s, g):
    """IA.walkers for each half of the map (sectors s0, s1...)."""
    for sec in range(4):
        hero = re.search(rf"\nscript {g}_s{sec}_player_appoint\b.*?\nend\n", s, re.S)
        if not hero:
            continue
        hero = hero.group(0)
        partner = hero.replace(f"{g}_s{sec}_player_appoint", f"{g}_s{sec}_partner").replace("PLAYER_APPOINT, layer %d" % sec, "the partner")
        partner = re.sub(r"\n    AWAIT_CUE_COND 7\d 0[^\n]*done[^\n]*", "", partner)
        s = s.replace(hero, hero + partner)
        s = re.sub(rf"actor kind=SKY_LIVES_PLAYER_APPOINT (facing=\w+) x=([\d.]+) y=([\d.]+) script={g}_s{sec}_player_appoint[^\n]*",
                   lambda m: f"actor kind=0 {m[1]} x={m[2]} y={m[3]} script={g}_s{sec}_player_appoint\n"
                             f"    actor kind=34 {m[1]} x={float(m[2]) - 3:g} y={m[3]} script={g}_s{sec}_partner", s)
    return s


def clean(s):
    for n in range(len(SCRIPTS)):
        s = re.sub(rf"\nscript g{FIRST_GROUP + n}_s0_adventure_npc\d\b.*?\nend\n", "", s, flags=re.S)
    s = re.sub(r"\n    actor kind=SKY_LIVES_ADVENTURE_NPC\d [^\n]*", "", s)
    s = re.sub(r"\n    AWAIT_CUE\w* [^\n]*(?:->|<-) ADVENTURE_NPC\d[^\n]*", "", s)
    s = re.sub(r"\n    # eos: SetPositionInitial<actor ACTOR_ADVENTURE[^\n]*", "", s)
    for n in range(len(SCRIPTS)):
        s = walkers(s, f"g{FIRST_GROUP + n}")
    # [NEW_FRIEND] is the Regi of the group
    for n, name in enumerate(SCRIPTS):
        who = NEW_FRIEND.get(name.rsplit("/", 1)[1])
        if who:
            g = FIRST_GROUP + n
            s = re.sub(rf"(\nscript g{g}_[^\n]*.*?\nend\n)",
                       lambda m: m[1].replace("SKY_LIVES_NEW_FRIEND", who), s, flags=re.S)
    s = re.sub(r"    # TODO eos: (SetEffect<|worldmap_|dungeon_mode\(|supervision_ExecuteCommon|switch \()([^\n]*)",
               r"    # eos: \1\2 (nothing on the GBA)", s)
    s = re.sub(r"    # TODO eos: (main_Enter\w+\([^\n]*)", r"    # eos: \1 (the event script)", s)
    s = re.sub(r"\n    UPDATE_VARINT CALC_SET ATTENDANT2_KIND [^\n]*", "", s)
    s = s.replace("(the event script)\n    HALT\n", "(the event script)\n")
    # the chambers' glows (d32p44a*) loop on the GBA: waiting for their animation
    # to end would wait for ever, so each plays for a moment instead
    s = re.sub(r"(\nscript g\d+_s\d+_obj\d+_d32p44a\d\b.*?\nend\n)",
               lambda m: re.sub(r"SELECT_ANIMATION 19\b", "SELECT_ANIMATION 6   # EoS 19: the burst, once",
                                re.sub(r"SELECT_ANIMATION 2\b", "SELECT_ANIMATION 9   # EoS 2: the orb, looping",
                                       m[1].replace("STOP_ANIMATION_ON_CURRENT_FRAME", "WAIT 60"))),
               s, flags=re.S)
    # likewise EoS's numbered motions (17, 23, 25, 26), which Red's sprites lack
    s = re.sub(r"(    SELECT_ANIMATION (?:17|23|25|26)\b[^\n]*\n)    STOP_ANIMATION_ON_CURRENT_FRAME",
               r"\1    WAIT 45", s)
    for n, name in enumerate(SCRIPTS):
        if name.rsplit("/", 1)[1] in RECRUIT:
            s = recruit(s, f"g{FIRST_GROUP + n}", *RECRUIT[name.rsplit("/", 1)[1]])
    return s


# The three rest stops' free roams (EoS D32P11A, 12A, 13A: its enter00 station
# and its enter triggers / objects). Each map is two rooms side by side: the
# way on and the stone marker (sector 1), and past the door the chamber's way
# (sector 2), 54 tiles to the right.
RESTS = ((140, "SKY_AEGIS_REST1", "D32P11A", 0), (141, "SKY_AEGIS_REST2", "D32P12A", 1),
         (142, "SKY_AEGIS_REST3", "D32P13A", 2))
SHIFT = 54


def own_slots(chunk):
    """The file's NPC_ name slots are shared by every arc, so the same name may
    hold another slot there: this arc's lines say who=AG<slot>, its own."""
    slots = {n: int(k) for n, k in re.findall(r"^#define NPC_(\w+) (\d+)$", chunk, re.M) if int(k) >= 2}
    chunk = re.sub(r"\bwho=(\w+)\b", lambda m: f"who=AG{slots[m[1]]}" if m[1] in slots else m[0], chunk)
    # a shared slot bound again between its face and its line would move the face
    chunk = re.sub(r"(    UPDATE_NAME [^\n]*who=(AG\d) [^\n]*\n    PORTRAIT [^\n]*who=\2 [^\n]*\n(?:    # [^\n]*\n)*)"
                   r"    UPDATE_NAME [^\n]*who=\2 [^\n]*\n", r"\1", chunk)
    return re.sub(r"^#define NPC_\w+ \d+\n", "", chunk, flags=re.M)


# the scenes played where the stone marker stands (the level places it, not the
# scene's own object list): s04p0201, 0301, 0701, 0901
MARKER_SCENES = (118, 119, 122, 123)


def markers(s):
    for group in MARKER_SCENES:
        g = f"g{group}"
        line = f"    object kind=SKY_OBJ_AEGIS_MARK_1 w=3 h=2 x=28.5 y=32   # EoS OBJECT_D32P44A1 (the stone marker)\n"
        if f"\nobjects {g}_s0_objs\n" in s:
            s = s.replace(f"\nobjects {g}_s0_objs\n", f"\nobjects {g}_s0_objs\n{line}", 1)
            continue
        a = s.index(f"\nsectors {g}\n")
        b = s.index(" station=", a)
        s = s[:b] + f" objects={g}_s0_objs" + s[b:]
        a = s.index(f"\nscript {g}_s0_station ")
        s = s[:a] + f"\nobjects {g}_s0_objs\n{line}end\n" + s[a:]
    return s


def hall(s):
    """Regigigas's hall on the shorter screen: the camera a little higher, so
    that Regigigas is in the picture, and EoS's dimming (screen_FadeChange to
    192/256) while the voice speaks."""
    def fix(m):
        chunk = m[0]
        chunk = chunk.replace("SKY_CAMERA_MOVE dy=-156 ", "SKY_CAMERA_MOVE dy=-174 ")
        chunk = chunk.replace("SKY_CAMERA_SET x=184 y=200 ", "SKY_CAMERA_SET x=184 y=182 ")
        chunk = chunk.replace("# TODO eos: screen_FadeChange(1, 30, 256, 192);",
                              "SKY_DIM level=3   # EoS screen_FadeChange(1, 30, 256, 192)")
        return re.sub(r"(SKY_DIM level=3.*?FLASH_TO wait=TRUE kind=PALUTIL_KIND_05 frames=15 [^\n]*\n)",
                      r"\1    SKY_DIM level=0\n", chunk, flags=re.S)
    return re.sub(r"^# group (?:129|13[01245]):.*?(?=^# group |\Z)", fix, s, flags=re.M | re.S)


def rest(s, group, level_map, level, door):
    g = f"g{group}"
    out = []
    for name, event, what in (("way_on", "SKY_AEGIS_ON_EVENT", "enter01: into the cave"),
                              ("way_back", "SKY_AEGIS_BACK_EVENT", "the port's way home"),
                              ("chamber", "SKY_AEGIS_CHAMBER_EVENT", "enter02 / 03: the chamber"),
                              ("marker", "SKY_AEGIS_DOOR_EVENT", "the stone marker")):
        ctrl = "" if name == "marker" else " control=GETOUT_NORMAL type=SCRIPT_TYPE_02"
        out += [f"script {g}_{name}{ctrl}   # EoS {level} {what}", "    DEBUGINFO",
                f"    EXECUTE_FUNCTION {event}", "    HALT", "end", ""]
    way = lambda w, h, x, y, n: f"    {{ {w}, {h}, 0, 0, {{ {x}, {y}, 0, 0 }}, &s_gs208_{g}_{n}_sref }},"
    out += ["```c", f"/* EoS {level} enter.sse layer 0 */",
            f"static const struct GroundEventData s_gs208_{g}_s1_evts[] = {{",
            way(11, 2, 23, 13, "way_on"), way(9, 4, 24, 49, "way_back"), "};",
            f"static const struct GroundEventData s_gs208_{g}_s2_evts[] = {{",
            way(2, 3, 81, 29, "chamber"), way(9, 4, 24 + SHIFT, 49, "way_back"), "};", "```", ""]
    out += [f"objects {g}_s1_objs",
            f"    object kind=SKY_OBJ_AEGIS_MARK_1 w=3 h=2 x=28.5 y=32 script2={g}_marker   # EoS OBJECT_D32P44A1", "end", "",
            f"objects {g}_s2_objs",
            f"    object kind=SKY_OBJ_AEGIS_STAIRS w=2 h=2 x=82 y=30   # EoS OBJECT_D32P11A1", "end", ""]
    spots = {10: (28, 43), 11: (28 + SHIFT, 43)}
    for sec, (x, y) in spots.items():
        out += [f"actors {g}_s{sec}_lives", f"    actor kind=0 facing=NORTH x={x} y={y} script=peak_hero",
                f"    actor kind=4 facing=NORTH x={x - 3} y={y} script=peak_partner", "end", ""]
    out += [f"script {g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # Aegis Cave's rest stop (EoS {level})",
            "    DEBUGINFO", f"    SELECT_MAP {level_map}",
            "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero",
            "    CJUMP_VAR GROUND_ENTER_LINK", "    COND_EQUAL 3 2   # through the door just now",
            f"    JUMPIF_ARRAY SKY_AEGIS_FLAG {door} 3",
            "  LABEL 1", "    SELECT_ENTITIES group=-1 sector=1   # the marker", "    SELECT_LIVES group=-1 sector=10",
            "    SELECT_EVENTS -1 1", "    BGM_SWITCH SKY_AEGIS_CAVE", "    JUMP_LABEL 4",
            "  LABEL 2", "    SELECT_ENTITIES group=-1 sector=2   # the hidden stairway",
            "    SELECT_LIVES group=-1 sector=11", "    SELECT_EVENTS -1 2", "    BGM_SWITCH SKY_IN_THE_DEPTHS_OF_THE_PIT",
            "    FADE_IN wait=TRUE frames=30",
            '    MSG_INSTANT text="{CENTER_ALIGN}The stone marker disappeared, and\\n{CENTER_ALIGN}a hidden stairway was revealed!"',
            "    TEXTBOX_CLEAR", "    RET",
            "  LABEL 3", "    SELECT_ENTITIES group=-1 sector=2", "    SELECT_LIVES group=-1 sector=11",
            "    SELECT_EVENTS -1 2", "    BGM_SWITCH SKY_AEGIS_CAVE",
            "  LABEL 4", "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    sectors = ["    sector", f"    sector events={g}_s1_evts objects={g}_s1_objs",
               f"    sector events={g}_s2_evts objects={g}_s2_objs"] + ["    sector"] * 7
    sectors[0] = f"    sector station={group}"
    sectors += [f"    sector actors={g}_s10_lives", f"    sector actors={g}_s11_lives"]
    rows = "\n".join([f"sectors {g}", *sectors, "end", ""])

    head = "# " + "-" * 72
    a = s.index("\nstations\n")
    s = s[:a] + f"\n{head}\n# group {group}: Aegis Cave's rest stop, the free roam (EoS {level})\n{head}\n\n" \
        + "\n".join(out) + s[a:]
    a = s.index("\nend\n", s.index("\nstations\n"))
    s = s[:a] + f"\n    {g}_s0_station" + s[a:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + rows + s[a:]
    a = s.index("\nend", s.index("\ngroups\n") + 1)
    s = s[:a] + f"\n    {g}" + s[a:]
    # the sector's station number is the station's place in the list
    a = s.index("\nstations\n")
    index = s[a + len("\nstations\n"):s.index("\nend\n", a)].split().index(f"{g}_s0_station")
    s = s.replace(f"    sector station={group}\n", f"    sector station={index}\n", 1)
    # the station hub: this map is one of its free roams
    if f"COND_EQUAL MAP_{level_map} " not in s:
        n = max(int(k) for k in re.findall(r"    COND_EQUAL MAP_\w+ (\d+)\n", s[:s.index("# group 1:")])) + 1
        s = s.replace("    SELECT_MAP SKY_GUILD_B2F   # (no other map",
                      f"    COND_EQUAL MAP_{level_map} {n}\n    SELECT_MAP SKY_GUILD_B2F   # (no other map", 1)
        s = s.replace("    JUMP_SCRIPT COMMON_ENTER\n",
                      f"    JUMP_SCRIPT COMMON_ENTER\n  LABEL {n}\n    JUMP_STATION {index} 0   # {level_map}\n", 1)
    else:
        n = re.search(rf"COND_EQUAL MAP_{level_map} (\d+)", s)[1]
        s = re.sub(rf"(  LABEL {n}\n    JUMP_STATION )\d+", rf"\g<1>{index}", s, count=1)
    return s


def main():
    chunk = own_slots(C16.one_selection(clean(translate(sys.argv[1]))))
    main_text = strip(SCENES.read_text())
    for k in range(9, 1, -1):
        if not re.search(rf"^#define NPC_AG{k} ", main_text, re.M):
            main_text = main_text.replace("#define NPC_PLAYER 0\n", f"#define NPC_PLAYER 0\n#define NPC_AG{k} {k}\n", 1)
    main_text = WMT.split(merge(main_text, chunk), group=FIRST_GROUP, new_group=139, select_map="SKY_WORLD_MAP_8")
    main_text = hall(markers(main_text))
    for spec in RESTS:
        main_text = rest(main_text, *spec)
    SCENES.write_text(main_text)
    subprocess.run([sys.executable, str(SCENES.parents[3] / "tools/event_editor/scenes.py"), "fmt", str(SCENES)],
                   check=True)


if __name__ == "__main__":
    main()
