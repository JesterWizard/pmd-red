#!/usr/bin/env python3
"""Chapter 15's station file (documentation/Features/SkyChapter15.md):

    python3 tools/event_editor/ch15/station.py EOS.nds

translates EoS's m18b1401 and M19 scenes (eos_import.py --chapter15-station)
into events/sky/scenes/sky_d09p03_scenes.scene (station gs197) with the
hand-made touches below, then checks the names:

  * group 0 is the station's way in: MAP_SKY_DUSK_FOREST_WAY_IN plays group
    21, MAP_SKY_DEEP_DUSK_FOREST_WAY_IN group 22 (their free roams, made
    here); any other map of the station is only played as a scene;
  * groups 21 and 22 (EoS D22P11A / D23P11A enter.sse, enter03, enter06 and
    UM19): the Kangaskhan Rock (Storage, Save), Grovyle and Celebi, and the
    way on, which asks (the start of m19a0301 / m19b0801) and runs
    SKY_DUSK_FOREST_WAY_ON_EVENT / SKY_DEEP_DUSK_FOREST_WAY_ON_EVENT;
  * groups 5 and 11 are what follows "Yes" in those two, with the hero and
    partner where they stood;
  * EoS's MoveSpecial paths of m19b1014 as chapter 13's (ch13/station.py);
  * EoS's calls with no GBA counterpart as comments.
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
from free_roam_splice import renumber  # noqa: E402  (labels are bytes: 900.. as 0..)


def station_of(chapter):
    spec = importlib.util.spec_from_file_location(f"{chapter}_station", ROOT / f"tools/event_editor/{chapter}/station.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


C13, C14 = station_of("ch13"), station_of("ch14")
OUT = ROOT / "events/sky/scenes/sky_d09p03_scenes.scene"
# the talk scripts specialise EoS's branches for these
F.SCN[:] = [(20, n) for n in range(1, 5)]
RETRY, DEEP, DUSK_ROAM, DEEP_ROAM = 5, 11, 21, 22
NO_COUNTERPART = {
    "SetEffect<performer 3>(640": "(the Passage's glow: the SKY_OBJ_PASSAGE_GLOW object)",
    "SetEffect<performer 3>(645": "(the sparkle as Celebi appears: not ported)",
    "SetEffect<performer 4>(651": "(the light as it breaks: no GBA counterpart)",
    "WaitEffect<performer 3>(": "(no effect to wait for)",
    "supervision_SpecialActing(": "(the top screen's: no GBA counterpart)",
    "MoveSpecial<": "(ch13/station.py's paths, in the actors' scripts)",
}
# m19b1014: the three fall through the Passage of Time as m16a0702's did (EoS's paths 2, 3, 4)
PULLS = {
    "g20_s1_grovyle": ("SKY_LIVES_GROVYLE", 68, 58, (56, -112), 40, 16),
    "g20_s1_partner": (34, 66, 74, (140, -48), 46, 10),
    "g20_s1_player": (0, 64, 88, (-145, -108), 52, 10),
}
HUB = f"""script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch15/station.py)
    DEBUGINFO
    CJUMP_VAR GROUND_ENTER
    COND_EQUAL MAP_SKY_DUSK_FOREST_WAY_IN 0
    COND_EQUAL MAP_SKY_DEEP_DUSK_FOREST_WAY_IN 1
    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)
    JUMP_SCRIPT COMMON_ENTER
  LABEL 0
    JUMP_STATION {DUSK_ROAM} 0   # Dusk Forest's way in
  LABEL 1
    JUMP_STATION {DEEP_ROAM} 0   # Deep Dusk Forest's
end"""
STAND = """script ch15_stand
    DEBUGINFO
    SELECT_ANIMATION 2
    CALL_SCRIPT WAIT_START_FUNC
    HALT
end
"""
# per free roam: the scene it asks for, the first scenario with the second set of NPCs, the NPCs of each set
ROAMS = [
    dict(g=DUSK_ROAM, scene=RETRY, no=5, level="D22P11A", name="Dusk Forest's way in", map="SKY_DUSK_FOREST_WAY_IN",
         song="SKY_DUSK_FOREST", event="SKY_DUSK_FOREST_WAY_ON_EVENT", area=(20, 4, 24, 10, 0), rock=(28, 29.5),
         places=(((31.5, 33, "SOUTH"), (37, 32.5, "WEST")), ((28, 32.5, "SOUTH"), (28, 34.5, "NORTH"))), after=2,
         npcs=([("NPC_JUPUTORU", 34.5, 28.5, "SOUTH", "um1901")], [("NPC_JUPUTORU", 34.5, 28.5, "SOUTH", "um1902")])),
    dict(g=DEEP_ROAM, scene=DEEP, no=2, level="D23P11A", name="Deep Dusk Forest's way in",
         map="SKY_DEEP_DUSK_FOREST_WAY_IN", song="SKY_DEEP_DUSK_FOREST", event="SKY_DEEP_DUSK_FOREST_WAY_ON_EVENT",
         area=(17, 4, 26, 21, 0), rock=(26, 38.5),
         places=(((36, 48.5, "SOUTH"), (32.5, 48.5, "SOUTH")), ((28, 44.5, "SOUTH"), (24, 44.5, "SOUTH"))), after=4,
         npcs=([("NPC_JUPUTORU", 27.5, 41.5, "NORTHWEST", "um1901"), ("NPC_SEREBII", 34.5, 38.5, "SOUTH", "um1902")],
               [("NPC_JUPUTORU", 32.5, 42.5, "SOUTHEAST", "um1903"), ("NPC_SEREBII", 38.5, 42.5, "SOUTHWEST", "um1904")])),
]


def free_roam(talk, s, c):
    """One free roam's scripts, actors and sectors (0 the way on, 1 the rock, 2 / 3 the NPCs, 10 / 11 the team)."""
    g = c["g"]
    ask = C14.scene_lines(s, c["scene"], "PORTRAIT", "JUMP_LABEL 0")
    no = C14.scene_lines(s, c["scene"], f"LABEL {c['no']}", "RET")
    out = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {c['level']} enter03: the way on (its question)",
           "    DEBUGINFO", "    WAIT 1"] + C14.NAMES + ask + ["  LABEL 0", "    TEXTBOX_CLEAR",
           "    SKY_TEAM_POS mode=1   # (the scene goes on from where they stand)",
           f"    EXECUTE_FUNCTION {c['event']}", "    HALT"] + no + ["    JUMP_SCRIPT END_TALK", "end", ""]
    out += [camps.rock_script(talk, g, c["level"], "enter06"), ""]
    rows = {0: f"    sector events=g{g}_s0_evts station={g}", 1: f"    sector objects=g{g}_s1_objs"}
    lives = []
    for k, npcs in enumerate(c["npcs"]):
        lives.append(f"actors g{g}_s{2 + k}_lives   # EoS {c['level']} um19.sss")
        for eos, x, y, facing, src in npcs:
            kind, name = E.ACTORS[eos][1], f"g{g}_talk_{src}"
            out += [renumber("\n".join(talk.script(name, c["level"], src, eos))), ""]
            lives.append(f"    actor kind={kind} facing={facing} x={x} y={y} script=ch15_stand script2={name}   # EoS {eos}")
        lives += ["end", ""]
        rows[2 + k] = f"    sector actors=g{g}_s{2 + k}_lives"
    body = "\n".join(out + lives) + "\n"
    body += C14.event(g, "way_on", f"EoS {c['level']} enter.sse layer 0: the way on", c["area"]).replace("gs196", "gs197") + "\n"
    body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x={c['rock'][0]} y={c['rock'][1]} "
             f"script2=g{g}_rock   # EoS {c['level']} OBJECT001 (enter06: the rock)\nend\n\n")
    for k, note in enumerate(("EoS layer 1: after the scenes", "EoS layer 2: by the rock (Continue)")):
        body += C14.lives(f"g{g}_s{10 + k}_lives", note, *c["places"][k]).replace("ch14_", "ch15_") + "\n"
        rows[10 + k] = f"    sector actors=g{g}_s{10 + k}_lives"
    st = C14.roam_station(g, f"{c['name']} (EoS {c['level']})", c["song"], c["map"], [1, 2], objects=True)
    npcs = [f"    JUMPIF_SCENE_GT SCENARIO_MAIN 20 {c['after'] - 1} 90   # EoS um1900: after its dungeon was tried",
            "    SELECT_LIVES group=-1 sector=2", "    JUMP_LABEL 91", "  LABEL 90",
            "    SELECT_LIVES group=-1 sector=3", "  LABEL 91"]
    at = "    CJUMP_VAR GROUND_ENTER_LINK"
    return body + st.replace(at, "\n".join(npcs) + "\n" + at, 1), C14.sectors(g, rows)


def after_yes(s, c, start):
    """The scene behind the free roam's question: without the question, the hero and partner as they stood."""
    g = c["scene"]
    a = s.index(f"script g{g}_s0_station ")
    b = s.index("\nend\n", a)
    body = s[a:b].split("\n")
    at = {k: next(i for i, ln in enumerate(body) if ln.strip().startswith(k)) for k in ("SELECT_MAP", start, "HALT")}
    head = [ln for ln in body[:at["SELECT_MAP"] + 1]]
    tail = body[at[start]:at["HALT"] + 1]
    tail = [ln for ln in tail if not ln.strip().startswith(("SELECT_ENTITIES", "SKY_CAMERA_SET", "FADE_IN", "SET_PLACE_MODE"))]
    actors = ["    SELECT_ENTITIES group=-1 sector=0"]
    if g == DEEP:     # after the faint Grovyle and Celebi stand elsewhere (UM19 layer 4)
        actors = [f"    JUMPIF_SCENE_GT SCENARIO_MAIN 20 {c['after'] - 1} 90   # after the faint",
                  "    SELECT_LIVES group=-1 sector=0", "    JUMP_LABEL 91", "  LABEL 90",
                  "    SELECT_LIVES group=-1 sector=1", "  LABEL 91"]
    head += actors + ["    SKY_TEAM_POS mode=3   # the hero and partner where they stood, the camera at the hero",
                      "    FADE_IN wait=TRUE frames=0   # (the map as it was)", "    SET_PLACE_MODE 4"]
    return s[:a] + "\n".join(head + tail) + s[b:]


def deep_after_faint(s):
    """m19b0801's actors with Grovyle and Celebi where they stand after the faint (sector 1)."""
    g = DEEP
    for name, old, new, at in (("grovyle", "dx=44 dy=-68", "dx=4 dy=-76", "facing=SOUTHEAST x=32.5 y=42.5"),
                               ("celebi", "dx=20 dy=-44", "dx=-12 dy=-76", "facing=SOUTHWEST x=38.5 y=42.5")):
        m = re.search(rf"script g{g}_s0_{name} .*?\nend\n", s, re.S)
        t = m.group(0).replace(f"g{g}_s0_{name}", f"g{g}_s1_{name}", 1)
        assert old in t, name
        s = s[:m.end()] + "\n" + t.replace(old, new, 1) + s[m.end():]
        s = re.sub(rf"(script g{g}_s1_{name}) +#? *", r"\1   # after the faint: ", s, count=1)
    m = re.search(rf"actors g{g}_s0_lives\n.*?\nend\n", s, re.S)
    t = m.group(0).replace(f"g{g}_s0_lives", f"g{g}_s1_lives")
    for name, at in (("grovyle", "facing=SOUTHEAST x=32.5 y=42.5"), ("celebi", "facing=SOUTHWEST x=38.5 y=42.5")):
        t = re.sub(rf"facing=\S+ x=\S+ y=\S+ script=g{g}_s0_{name}", f"{at} script=g{g}_s1_{name}", t)
    s = s[:m.end()] + "\n" + t + s[m.end():]
    return s.replace(f"    sector actors=g{g}_s0_lives station={g}\n",
                     f"    sector actors=g{g}_s0_lives station={g}\n    sector actors=g{g}_s1_lives\n", 1)


def passage_glow(s):
    """EoS SetEffect 640: the rings pulsing out of the Passage, wherever its object
    stands; in m19b1009 (group 19) they end as it breaks (SetEffect EFFECT_NONE)."""
    for g in (13, 15, 16, 19):
        end = "    AWAIT_CUE 90\n    END_DELETE   # EoS SetEffect(EFFECT_NONE)\n" if g == 19 else "    HALT\n"
        script = (f"script g{g}_s0_glow   # EoS SetEffect<performer 3>(640)\n    DEBUGINFO\n"
                  f"    CLEAR_OBJ_FLAGS INTERACT_MASK   # scripted: no collision\n{end}end\n\n")
        a = s.index(f"\nobjects g{g}_s0_objs\n") + 1
        b = s.index("\nend\n", a) + 1
        row = f"    object kind=SKY_OBJ_PASSAGE_GLOW w=2 h=1 x=37.5 y=27 script=g{g}_s0_glow\n"
        s = s[:a] + script + s[a:b] + row + s[b:]
    return re.sub(r"(    # eos: SetEffect<performer 3>\(EFFECT_NONE[^\n]*)\n", r"\1\n    ALERT_CUE 90   # -> the glow\n", s)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter15-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    s = passage_glow(s)
    talk = F.Talk(E.Rom(sys.argv[1]))
    roams = [free_roam(talk, s, c) for c in ROAMS]
    s = after_yes(s, ROAMS[0], 'MSG_NPC who=GROVYLE text=" You seem')
    s = s.replace('    MSG_NPC who=GROVYLE text=" You seem', "    PORTRAIT place=RIGHT_BOTTOM_FLIP who=GROVYLE emotion=NORMAL\n"
                  '    MSG_NPC who=GROVYLE text=" You seem', 1)
    s = after_yes(s, ROAMS[1], "SKY_CAMERA_MOVE")
    s = deep_after_faint(s)
    # m19b1007's pictures end on white, EoS's screens go black behind it
    a = s.index("script g17_s0_station ")
    b = s.index("\nend\n", a)
    body = s[a:b]
    k = body.rindex("    RET")
    s = s[:a] + body[:k] + ("    FADE_OUT wait=TRUE frames=15   # EoS screen_FadeOutAll(1, 15)\n"
                            "    FLASH_FROM wait=TRUE kind=PALUTIL_KIND_05 frames=0 color=RGB_U32(0xFF, 0xFF, 0xFF)\n"
                            ) + body[k:] + s[b:]
    C13.PULLS = PULLS
    s = C13.pull_scripts(s)
    a = s.index("script g0_s0_station ")
    s = s[:a] + C14.TEAM.replace("ch14_", "ch15_") + "\n" + STAND + "\n" + HUB + s[s.index("\nend\n", a) + len("\nend"):]
    for c, (body, rows) in zip(ROAMS, roams):
        a = s.index("\nstations\n")
        s = (s[:a] + "\n# " + "-" * 72 + f"\n# group {c['g']}: {c['name']}, the free roam (EoS {c['level']})\n# " + "-" * 72
             + "\n\n" + body + s[a:])
        a = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:a] + f"\n    g{c['g']}_s0_station" + s[a:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\n" + rows + "\n" + s[a:]
        a = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:a] + f"\n    g{c['g']}" + s[a:]
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is the station's way in (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch15_events.h, select the scenes' maps); groups 14 and 17 are EoS's top screen's\n"
                  "# pictures of m19b1001 / m19b1007, 21 and 22 the free roams. Made by tools/event_editor/ch15/station.py.")
    s = s.replace("#define NPC_", "#define NPC_TALK_A 9\n#define NPC_", 1)   # the free roams' speaker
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
