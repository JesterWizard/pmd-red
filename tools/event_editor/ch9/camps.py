#!/usr/bin/env python3
"""Chapter 9's free roam (gs181): Steam Cave's way in (EoS D09P11A) and
Upper Steam Cave's rest stop (EoS D10P21A).

    python3 tools/event_editor/ch9/camps.py EOS.nds

Adds groups 71 (MAP_SKY_STEAM_CAVE_CH3) and 72 (MAP_SKY_UPPER_STEAM_CAVE_CH3)
to events/sky/scenes/sky_d02p02_scenes.scene and the hub's dispatch to them,
as chapter 8's base camp (ch8/camp.py). Nobody else is there in EoS (um1000
shows no one at (11, x)):

  * the way on (EoS enter.sse layer 0's event, enter01 -> EVENT_M10_02 /
    EVENT_M10_06): SKY_STEAM_CAVE_WAY_ON_EVENT / SKY_REST_STOP_WAY_ON_EVENT;
  * the Kangaskhan Rock (D09P11A OBJECT001, enter06: "Check Storage" /
    "Save") and the rest stop's (OBJECT002, enter02: "Save");
  * Steam Cave's small steam vents (enter.sse layer 0's d09p11a2, d09p11a3);
  * entries 1 (after a scene: EoS layer 1 / 3) and 2 (Continue, by the rock).

Running it again makes the groups again.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
# the talk scripts specialise EoS's branches for these
F.SCN[:] = [sc for sc in F.SCN if sc[0] < 11] + [(11, n) for n in range(10)]
CAMPS = [
    dict(group=71, name="steam cave", map="SKY_STEAM_CAVE_CH3", level="D09P11A", bgm="SKY_STEAM_CAVE",
         event="SKY_STEAM_CAVE_WAY_ON_EVENT", trigger=(29, 23, 6, 4), rock=(25, 28.5), rock_src="enter06",
         links={1: ((34, 35.5, "SOUTH"), (30, 35.5, "SOUTH")), 2: ((24, 31.5, "SOUTH"), (24, 34.5, "NORTH"))},
         # EoS's d09p11a1 (26, 24) and d57p41a1 (40, 23.5) are left out: beside the
         # map's 2700 streamed tiles either one breaks the free roam (the map is drawn
         # wrong, then the game resets); the two small vents stay
         objects=[("SKY_OBJ_STEAM_2", 37.5, 27.5), ("SKY_OBJ_STEAM_3", 44.5, 41), ("SKY_OBJ_STEAM_3", 19, 47.5)]),
    dict(group=72, name="rest stop", map="SKY_UPPER_STEAM_CAVE_CH3", level="D10P21A", bgm="SKY_UPPER_STEAM_CAVE",
         event="SKY_REST_STOP_WAY_ON_EVENT", trigger=(24, 11, 9, 4), rock=(29.5, 29), rock_src="enter02",
         links={1: ((30.5, 33.5, "SOUTH"), (26.5, 33.5, "SOUTH")), 2: ((30.5, 35.5, "SOUTH"), (26.5, 35.5, "SOUTH"))},
         objects=[]),
]


def rock_script(talk, g, level, src):
    t = "\n".join(talk.script(f"g{g}_rock", level, src, None))
    # EoS's bit 7 is the GBA's SKY_CH3_FLAG_MORNING: not here
    t = re.sub(r"    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG 7 1 .*\n", "", t)
    t = t.replace("    SKY_SAVE_GAME", "    UPDATE_VARINT CALC_SET GROUND_ENTER_LINK 2   # Continue: by the rock\n    SKY_SAVE_GAME", 1)
    return S.renumber(t)


def build(talk, c):
    g, lv, out, sectors = c["group"], c["level"], [], {}
    out += [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_02   # EoS {lv} enter01: the way on",
            "    DEBUGINFO", f"    EXECUTE_FUNCTION {c['event']}   # as the story's triggers: the event changes the map under this script",
            "    HALT", "end", ""]
    out += [rock_script(talk, g, lv, c["rock_src"]), ""]
    tx, ty, tw, th = c["trigger"]
    out += ["```c", f"/* EoS {lv} enter.sse layer 0: the way on */",
            f"static const struct GroundEventData s_gs181_g{g}_s0_evts[] = {{",
            f"    {{ {tw}, {th}, 0, 0, {{ {tx}, {ty}, 0, 0 }}, &s_gs181_g{g}_way_on_sref }},", "};", "```", ""]
    rx, ry = c["rock"]
    out += [f"objects g{g}_s1_objs",
            f"    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={rx} y={ry} script2=g{g}_rock   # EoS {lv} {c['rock_src']} (the rock)"]
    for kind, x, y in c["objects"]:
        out.append(f"    object kind={kind} w=2 h=1 x={x} y={y}   # EoS {lv} enter.sse layer 0")
    out += ["end", ""]
    sectors[0] = f"    sector events=g{g}_s0_evts station={g}"
    sectors[1] = f"    sector objects=g{g}_s1_objs"
    for link, ((hx, hy, hf), (px, py, pf)) in c["links"].items():
        sec = 9 + link
        out += [f"actors g{g}_s{sec}_lives", f"    actor kind=0 facing={hf} x={hx} y={hy} script=ch3_hero   # entry {link}",
                f"    actor kind=4 facing={pf} x={px} y={py} script=ch3_partner", "end", ""]
        sectors[sec] = f"    sector actors=g{g}_s{sec}_lives"
    st = [f"script g{g}_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # {c['name']} (EoS {lv})",
          "    DEBUGINFO", f"    SELECT_MAP {c['map']}",
          "    UPDATE_VARINT CALC_SET PARTNER1_KIND 2   # the partner (lives kind 4) follows the hero",
          "    SELECT_ENTITIES group=-1 sector=1   # the rock, the steam",
          "    CJUMP_VAR GROUND_ENTER_LINK   # where the hero comes in", "    COND_EQUAL 2 102", "    JUMP_LABEL 101"]
    for link in c["links"]:
        st += [f"  LABEL {100 + link}", f"    SELECT_LIVES group=-1 sector={9 + link}", "    JUMP_LABEL 2"]
    st += ["  LABEL 2", "    SELECT_EVENTS -1 0   # the way on", f"    BGM_SWITCH {c['bgm']}",
           "    FADE_IN wait=FALSE frames=-1", "    RET", "end", ""]
    out += st
    rows = [f"sectors g{g}"] + [sectors.get(i, "    sector") for i in range(max(sectors) + 1)] + ["end", ""]
    return "\n".join(out), "\n".join(rows)


def remove(s, c):
    g = c["group"]
    s = re.sub(rf"\nscript g{g}_[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
    s = re.sub(rf"\n(actors|objects|sectors) g{g}_?[^\n]*\n.*?\nend\n", "\n", s, flags=re.S)
    s = re.sub(rf"\n```c\n/\* EoS {c['level']} enter.sse layer 0: the way on \*/\n.*?```\n", "\n", s, flags=re.S)
    s = s.replace(f"\n    g{g}_s0_station", "").replace(f"\n    g{g}\n", "\n")
    return s


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    s = OUT.read_text()
    talk = F.Talk(E.Rom(sys.argv[1]))
    hub_conds, hub_labels = "", ""
    for k, c in enumerate(CAMPS):
        s = remove(s, c)
        s = s.replace(f"    COND_EQUAL MAP_{c['map']} {21 + k}\n", "")
        s = s.replace(f"  LABEL {21 + k}\n    JUMP_STATION {c['group']} 0   # {c['name']}\n", "")
        body, sectors = build(talk, c)
        anchor = s.index("\nstations\n")
        s = s[:anchor] + "\n" + body + s[anchor:]
        a = s.index("\nstations\n")
        b = s.index("\nend\n", a)
        s = s[:b] + f"\n    g{c['group']}_s0_station" + s[b:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + sectors + s[a:]
        a = s.index("\ngroups\n")
        b = s.index("\nend", a + 1)
        s = s[:b] + f"\n    g{c['group']}" + s[b:]
        hub_conds += f"    COND_EQUAL MAP_{c['map']} {21 + k}\n"
        hub_labels += f"  LABEL {21 + k}\n    JUMP_STATION {c['group']} 0   # {c['name']}\n"
    s = s.replace("    COND_EQUAL MAP_SKY_BASE_CAMP_CH3 20\n", "    COND_EQUAL MAP_SKY_BASE_CAMP_CH3 20\n" + hub_conds, 1)
    s = s.replace("  LABEL 20\n    JUMP_STATION 69 0   # base camp\n", "  LABEL 20\n    JUMP_STATION 69 0   # base camp\n" + hub_labels, 1)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: chapter 9's camps (g71, g72)")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
