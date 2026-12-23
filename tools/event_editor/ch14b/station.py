#!/usr/bin/env python3
"""Chapter 14's second station file (documentation/Features/SkyChapter14.md):

    python3 tools/event_editor/ch14b/station.py EOS.nds

translates EoS's M18 scenes (eos_import.py --chapter14b-station) into
events/sky/scenes/sky_d10p01_scenes.scene (station gs198) with the hand-made
touches below, then checks the names:

  * group 0 is the station's way in: the three maps with a free roam play
    group 2, 6 or 8; any other map of the station is only played as a scene;
  * groups 2 and 6, the ways up to Dark Hill and into the Sealed Ruin (EoS
    D19P11A / D20P11A enter.sse): the Kangaskhan Rock and the way on, which
    asks as m18a0201 / m18b0601 do and enters the dungeon;
  * group 8, the Sealed Ruin's hall (EoS D21P21A): the rock, and the way on,
    which asks as m18b0801 does and runs SKY_SEALED_HALL_WAY_ON_EVENT (the
    first time Spiritomb's scenes, then the pit).
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path[:0] = [str(ROOT / "tools/event_editor"), str(ROOT / "tools/event_editor/ch3"),
                str(ROOT / "tools/event_editor/ch5"), str(ROOT / "tools/event_editor/ch9")]
import camps  # noqa: E402
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402

_spec = importlib.util.spec_from_file_location("ch14_station", ROOT / "tools/event_editor/ch14/station.py")
C14 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C14)

OUT = ROOT / "events/sky/scenes/sky_d10p01_scenes.scene"
F.SCN[:] = [(19, n) for n in range(5)]
# per free roam: the group it replaces (the scene that asks), the first and last
# rows of its question and of its "No"
ROAMS = [
    dict(g=2, level="D19P11A", rock_script="enter06", name="the way up to Dark Hill", map="SKY_DARK_HILL_WAY_IN",
         song="SKY_DARK_HILL", ask="PORTRAIT", no="LABEL 2", area=(1, 20, 84, 15, 0), rock=(67, 20),
         places=(((40, 25.5, "SOUTH"), (40, 22.5, "SOUTH")), ((67, 21.5, "SOUTH"), (67, 24.5, "NORTH")))),
    dict(g=6, level="D20P11A", rock_script="enter06", name="the Sealed Ruin's way in", map="SKY_SEALED_RUIN_WAY_IN",
         song="SKY_SEALED_RUIN", ask="PORTRAIT", no="LABEL 2", area=(10, 4, 41, 16, 0), rock=(53, 21.5),
         places=(((48, 25.5, "SOUTH"), (44, 25.5, "SOUTH")), ((53, 23.5, "SOUTH"), (53, 26.5, "NORTH")))),
    dict(g=8, level="D21P21A", rock_script="enter02", name="the Sealed Ruin's hall", map="SKY_SEALED_RUIN_HALL",
         song="SKY_SEALED_RUIN_PIT", ask="ASK2", no="LABEL 5", area=(9, 4, 24, 11, 0), rock=(28.5, 30),
         event="SKY_SEALED_HALL_WAY_ON_EVENT",
         places=(((30.5, 33.5, "NORTH"), (26.5, 33.5, "NORTH")), ((28.5, 32.5, "SOUTH"), (28.5, 35.5, "NORTH")))),
]
HUB = """script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch14b/station.py)
    DEBUGINFO
    CJUMP_VAR GROUND_ENTER
    COND_EQUAL MAP_SKY_DARK_HILL_WAY_IN 0
    COND_EQUAL MAP_SKY_SEALED_RUIN_WAY_IN 1
    COND_EQUAL MAP_SKY_SEALED_RUIN_HALL 2
    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)
    JUMP_SCRIPT COMMON_ENTER
  LABEL 0
    JUMP_STATION 2 0
  LABEL 1
    JUMP_STATION 6 0
  LABEL 2
    JUMP_STATION 8 0
end"""


def gs198(text):
    return text.replace("gs196", "gs198").replace("ch14_", "ch14b_")


def free_roam(talk, s, c):
    g = c["g"]
    ask = [ln for ln in C14.scene_lines(s, g, c["ask"], "HALT")
           if "AWAIT_CUE" not in ln and "MENU_DUNGEON" not in ln and "# TODO eos" not in ln
           and "# eos: main_EnterDungeon" not in ln]
    if "event" in c:   # the hall: the event script decides what "Yes" plays
        k = next(i for i, ln in enumerate(ask) if ln.strip().startswith("NEXT_DUNGEON"))
        ask = ask[:k] + [f"    EXECUTE_FUNCTION {c['event']}"]
    no = C14.scene_lines(s, g, c["no"], "RET")
    out = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {c['level']} enter01: the way on",
           "    DEBUGINFO", "    WAIT 1"] + C14.NAMES + ask + ["    HALT"] + no + ["    JUMP_SCRIPT END_TALK", "end", ""]
    body = "\n".join(out + [camps.rock_script(talk, g, c["level"], c["rock_script"]), ""]) + "\n"
    if g == 2:
        body = gs198(C14.TEAM) + "\n" + body
    body += gs198(C14.event(g, "way_on", f"EoS {c['level']} enter.sse layer 0: the way on", c["area"])) + "\n"
    body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={c['rock'][0]} y={c['rock'][1]} "
             f"script2=g{g}_rock   # EoS {c['level']} (the Kangaskhan Rock)\nend\n\n")
    for k, note in enumerate(("after the scenes", "by the rock (Continue)")):
        body += gs198(C14.lives(f"g{g}_s{10 + k}_lives", note, *c["places"][k])) + "\n"
    body += C14.roam_station(g, f"{c['name']} (EoS {c['level']})", c["song"], c["map"], [1, 2], objects=True)
    return body, C14.sectors(g, {0: f"    sector events=g{g}_s0_evts station={g}", 1: f"    sector objects=g{g}_s1_objs",
                                 10: f"    sector actors=g{g}_s10_lives", 11: f"    sector actors=g{g}_s11_lives"})


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter14b-station", str(OUT)], check=True)
    s = OUT.read_text()
    # m18a0401's menus that are asked again from a label: the question is the line before the label
    s, n = re.subn(r'    MSG_NPC who=(\w+) text="([^"]*)"\n  (LABEL \d+)\n    # TODO eos: a menu without a question before it\n'
                   r'    ASK2 (flag=FALSE default=-1) who=-1 text=""\n', r'  \3\n    ASK2 \4 who=\1 text="\2"\n', s)
    assert n == 2, n
    talk = F.Talk(E.Rom(sys.argv[1]))
    roams = [free_roam(talk, s, c) for c in ROAMS]
    a = s.index("script g0_s0_station ")
    s = s[:a] + HUB + s[s.index("\nend\n", a) + len("\nend"):]
    for c, (body, rows) in zip(ROAMS, roams):
        s = C14.replace_group(s, c["g"], body, rows)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is the station's way in (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch14b_events.h, select the scenes' maps); groups 2, 6 and 8 are free roams.\n"
                  "# Made by tools/event_editor/ch14b/station.py.")
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        mm = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if mm:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (mm.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: {OUT.read_text().count('TODO eos:')} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
