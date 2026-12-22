#!/usr/bin/env python3
"""Chapter 14's station file (documentation/Features/SkyChapter14.md):

    python3 tools/event_editor/ch14/station.py EOS.nds

translates EoS's M17 scenes up to Chasm Cave (eos_import.py
--chapter14-station) into events/sky/scenes/sky_d09p02_scenes.scene (station
gs196) with the hand-made touches below, then checks the names:

  * group 0 is the station's way in: MAP_SKY_FUTURE_JAIL plays group 5,
    MAP_SKY_CHASM_CAVE_WAY_IN group 14 (their free roams); any other map of
    the station is only played as a scene;
  * group 5, the jail's free roam (EoS P05P02A enter.sse layer 1 / enter01):
    the doors play m17a0201 with the hero and partner where they stand, as
    EoS does, then SKY_CH14_JAILERS_EVENT (EVENT_M17_03_05);
  * group 14, Chasm Cave's way in (EoS D18P11A enter.sse / enter01, enter06):
    the Kangaskhan Rock (Storage, Save) and the way on, which plays m17a0601;
    "All set!" runs SKY_CHASM_CAVE_WAY_ON_EVENT (the demo's end for now: EoS
    enters dungeon 27 there);
  * EoS's calls with no GBA counterpart as comments; a short shake for the
    rocks that fly as Grovyle, the partner and the hero dig out (m17a0302).
"""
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

OUT = ROOT / "events/sky/scenes/sky_d09p02_scenes.scene"
# the rock's script specialises EoS's branches for these
F.SCN[:] = [(18, n) for n in range(5)]
JAIL, WAY_IN = 5, 14
NO_COUNTERPART = {
    "SetEffect<performer 5>(EFFECT_SMOKE_PUFF_SMALL": "(a puff of smoke: no GBA counterpart)",
    "SetEffect<performer 6>(EFFECT_SMOKE_PUFF_SMALL": "(a puff of smoke: no GBA counterpart)",
}
HUB = f"""script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch14/station.py)
    DEBUGINFO
    CJUMP_VAR GROUND_ENTER
    COND_EQUAL MAP_SKY_FUTURE_JAIL 0
    COND_EQUAL MAP_SKY_CHASM_CAVE_WAY_IN 1
    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)
    JUMP_SCRIPT COMMON_ENTER
  LABEL 0
    JUMP_STATION {JAIL} 0   # the jail
  LABEL 1
    JUMP_STATION {WAY_IN} 0   # Chasm Cave's way in
end"""


def lives(name, note, hero, partner):
    (hx, hy, hf), (px, py, pf) = hero, partner
    return f"""actors {name}   # {note}
    actor kind=0 facing={hf} x={hx} y={hy} script=ch14_hero
    actor kind=4 facing={pf} x={px} y={py} script=ch14_partner
end
"""


def roam_station(g, what, song, map_name, places, objects=False):
    """An ENTER_CONTROL station: link 0 keeps the last scene's places, the others are `places`."""
    rows = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # {what}", "    DEBUGINFO",
            f"    SELECT_MAP {map_name}",
            "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero"]
    if objects:
        rows.append("    SELECT_OBJECTS group=-1 sector=1   # the Kangaskhan Rock")
    rows += ["    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 0 99"]
    rows += [f"    COND_EQUAL {k} {k}" for k in places if k != 1]
    rows += ["    JUMP_LABEL 1"]
    for k in places:
        rows += [f"  LABEL {k}", f"    SELECT_LIVES group=-1 sector={9 + k}", "    JUMP_LABEL 100"]
    rows += ["  LABEL 99", "    SELECT_LIVES group=-1 sector=10",
             "    SKY_TEAM_POS mode=2   # the scene's places (SKY_CH3_FREE_ROAM_KEEP)", "  LABEL 100",
             "    SELECT_EVENTS -1 0   # the way on", f"    BGM_SWITCH {song}",
             "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    return "\n".join(rows)


def event(g, name, note, area):
    """One ground event (EoS enter.sse layer 0): w, h, x, y, y's half flag."""
    w, h, x, y, half = area
    return f"""```c
/* {note} */
static const struct GroundEventData s_gs196_g{g}_s0_evts[] = {{
    {{ {w}, {h}, 0, 0, {{ {x}, {y}, 0, {half} }}, &s_gs196_g{g}_{name}_sref }},
}};
```
"""


def sectors(g, rows):
    return "\n".join([f"sectors g{g}"] + [rows.get(i, "    sector") for i in range(max(rows) + 1)] + ["end"])


def scene_lines(s, g, start, stop):
    """Rows of group g's station script, from the one starting with `start` up to `stop`."""
    a = s.index(f"script g{g}_s0_station ")
    body = s[a:s.index("\nend\n", a)].split("\n")
    i = next(k for k, ln in enumerate(body) if ln.strip().startswith(start))
    j = next(k for k in range(i, len(body)) if body[k].strip().startswith(stop))
    return body[i:j]


TEAM = """script ch14_hero   # as gs181's ch3_hero
    DEBUGINFO
    SELECT_ANIMATION 2
    CALL_SCRIPT WAIT_START_FUNC
    RET
end

script ch14_partner
    DEBUGINFO
    SELECT_ANIMATION 2
    CALL_SCRIPT WAIT_START_FUNC
    RET
end
"""
NAMES = ["    UPDATE_NAME kind=ACTOR_TYPE who=PLAYER id=0x21", "    UPDATE_NAME kind=ACTOR_TYPE who=PARTNER id=0x22"]


def jail(s):
    g = JAIL
    talk = scene_lines(s, g, "MSG_INSTANT", "RET")
    doors = [f"script g{g}_doors control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS P05P02A enter01: the doors (EVENT_M17_02: m17a0201)",
             "    DEBUGINFO", "    WAIT 1"] + NAMES + [
             "    SCENARIO_CALC SCENARIO_MAIN 18 2   # EoS scenario numbers"] + talk + [
             "    EXECUTE_FUNCTION SKY_CH14_JAILERS_EVENT   # EoS JumpCommon(CORO_EVENT_M17_03_05)",
             "    HALT", "end", ""]
    body = "\n".join([TEAM] + doors) + "\n" + event(g, "doors", "EoS P05P02A enter.sse layer 0: the doors", (15, 3, 24, 18, 0)) + "\n"
    body += lives(f"g{g}_s10_lives", "EoS layer 1", (35, 28.5, "NORTH"), (35, 31.5, "NORTH")) + "\n"
    body += roam_station(g, "the jail (EoS P05P02A)", "SKY_IN_THE_FUTURE", "SKY_FUTURE_JAIL", [1])
    return body, sectors(g, {0: f"    sector events=g{g}_s0_evts station={g}", 10: f"    sector actors=g{g}_s10_lives"})


def way_in(s, talk):
    g = WAY_IN
    ask = scene_lines(s, g, "PORTRAIT", "HALT")
    ask = [ln for ln in ask if "AWAIT_CUE" not in ln and "MENU_DUNGEON" not in ln and "main_EnterDungeon" not in ln]
    no = scene_lines(s, g, "LABEL 2", "RET")
    way = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS D18P11A enter01: the way on (EVENT_M17_06: m17a0601)",
           "    DEBUGINFO", "    WAIT 1"] + NAMES + ask + [
           "    # eos: main_EnterDungeon(27, 30); (Chasm Cave: not in the demo yet)",
           "    EXECUTE_FUNCTION SKY_CHASM_CAVE_WAY_ON_EVENT", "    HALT"] + no + ["    JUMP_SCRIPT END_TALK", "end", ""]
    rock = camps.rock_script(talk, g, "D18P11A", "enter06")
    body = "\n".join(way + [rock, ""]) + "\n"
    body += event(g, "way_on", "EoS D18P11A enter.sse layer 0: the way on", (11, 3, 43, 14, 2)) + "\n"
    body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x=54.5 y=19.5 script2=g{g}_rock"
             "   # EoS D18P11A OBJECT001 (enter06: the rock)\nend\n\n")
    body += lives(f"g{g}_s10_lives", "EoS layer 1: after the scenes", (48.5, 24.5, "SOUTH"), (48.5, 21.5, "SOUTH")) + "\n"
    body += lives(f"g{g}_s11_lives", "EoS layer 2: by the rock (Continue)", (54.5, 21.5, "SOUTH"), (54.5, 24.5, "NORTH")) + "\n"
    body += roam_station(g, "Chasm Cave's way in (EoS D18P11A)", "SKY_CHASM_CAVE", "SKY_CHASM_CAVE_WAY_IN", [1, 2], objects=True)
    return body, sectors(g, {0: f"    sector events=g{g}_s0_evts station={g}", 1: f"    sector objects=g{g}_s1_objs",
                             10: f"    sector actors=g{g}_s10_lives", 11: f"    sector actors=g{g}_s11_lives"})


def replace_group(s, g, body, rows):
    a = s.index("\n", s.index("# ---", s.index(f"\n# group {g}: ") + 1)) + 1
    ends = [s.index("\nstations\n", a)]
    if f"\n# group {g + 1}: " in s:
        ends.append(s.rindex("\n# ---", a, s.index(f"\n# group {g + 1}: ")))
    s = s[:a] + "\n" + body + s[min(ends):]
    return re.sub(rf"\nsectors g{g}\n.*?\nend\n", lambda _: "\n" + rows + "\n", s, count=1, flags=re.S)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter14-station", str(OUT)], check=True)
    s = OUT.read_text()
    # the rocks as each of the three digs out
    for p in (4, 5, 6):
        old = f"    # TODO eos: SetEffect<performer {p}>(EFFECT_ROCKS_HITTING, 3);\n"
        assert old in s, old
        s = s.replace(old, f"    # eos: SetEffect<performer {p}>(EFFECT_ROCKS_HITTING, 3); (flying rocks: a short shake)\n"
                           "    CAMERA_SHAKE mode=CUSTOM amp=1 period=1\n    WAIT 16\n    CAMERA_SHAKE mode=OFF amp=0 period=0\n")
        s = s.replace(f"    # TODO eos: WaitEffect<performer {p}>();\n", "")
    for call, why in NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}\n    WAIT 16", s)
    # m17a0301 ends on white: the stockade's fade in comes out of it
    a = s.index("script g7_s0_station ")
    old = "    FADE_IN wait=TRUE frames=120\n"
    i = s.index(old, a)
    s = s[:i] + ("    FADE_IN wait=TRUE frames=0   # (m17a0301 leaves the screen white: out of it)\n"
                 "    FLASH_FROM wait=TRUE kind=PALUTIL_KIND_05 frames=120 color=RGB_U32(0xFF, 0xFF, 0xFF)\n") + s[i + len(old):]
    # m17a0103 on the GBA's shorter screen: up a little, so Primal Dialga's head shows over the hall
    a = s.index("script g3_s0_station ")
    old = "    SKY_CAMERA_SET x=88 y=136 "
    i = s.index(old, a)
    s = s[:i] + "    SKY_CAMERA_SET x=88 y=124 " + s[i + len(old):].replace("\n", " (y 136: Dialga's head over the hall)\n", 1)
    # the partner of its first view is gone before the next view's comes
    a = s.index("script g7_s0_station ")
    i = s.index("    SELECT_ENTITIES group=-1 sector=1 ", a)
    s = s[:i] + "    WAIT 2   # (the first partner is deleted first)\n" + s[i:]
    # m17a0302's slashes are one EoS object placed three times: all three play its script
    for k in (0, 1):
        s, n = re.subn(rf"script g7_s8_obj{k}_p05p03a2 .*?\nend\n\n", "", s, count=1, flags=re.S)
        assert n == 1, k
        s = s.replace(f"script=g7_s8_obj{k}_p05p03a2", "script=g7_s8_obj2_p05p03a2")
    talk = F.Talk(E.Rom(sys.argv[1]))
    a = s.index("script g0_s0_station ")
    s = s[:a] + HUB + s[s.index("\nend\n", a) + len("\nend"):]
    for g, (body, rows) in ((JAIL, jail(s)), (WAY_IN, way_in(s, talk))):
        s = replace_group(s, g, body, rows)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is the station's way in (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch14_events.h, select the scenes' maps); groups 5 and 14 are free roams with\n"
                  "# their scene in the ground event's script. Made by tools/event_editor/ch14/station.py.")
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
