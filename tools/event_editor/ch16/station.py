#!/usr/bin/env python3
"""Chapter 16's station file (documentation/Features/SkyChapter16.md):

    python3 tools/event_editor/ch16/station.py EOS.nds

translates EoS's M20 scenes (eos_import.py --chapter16-station) into
events/sky/scenes/sky_d10p02_scenes.scene (station gs199) with the hand-made
touches below, then checks the names:

  * group 0 is the station's way in: MAP_SKY_BRINE_CAVE_WAY_IN plays group 31,
    its free roam (made here);
  * group 31 (EoS D24P11A enter.sse, enter03, enter06 and UM20): the Kangaskhan
    Rock (Storage, Save), Grovyle, and the way on, which asks (the start of
    m20a0501) and runs SKY_BRINE_CAVE_WAY_ON_EVENT;
  * group 20 is what follows "Yes" there, with the hero and partner where they
    stood (EoS walks them out of the top of the map; here they fade out);
  * the choice after m20a0901's walk, which EoS asks with no question, under
    the partner's line before it;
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


C14 = station_of("ch14")
OUT = ROOT / "events/sky/scenes/sky_d10p02_scenes.scene"
F.SCN[:] = [(21, n) for n in (1, 2)]   # the talk scripts specialise EoS's branches for these
YES, ROAM = 20, 31
NO_COUNTERPART = {
    "bgm_ChangeVolume(": "(a volume change: not ported)",
    "back2_SetBackEffect(": "(the top screen's: no GBA counterpart)",
    "back_SetEffect(": "(a screen effect: not ported)",
    "WaitBackEffect(": "(no effect to wait for)",
    "screen_FadeChange(": "(not ported)",
    "WaitBgm2(": "(the second BGM player: not waited for)",
    "dungeon_mode(": "(EoS's dungeon list)",
    "MovePositionMark<": "(EoS walks them out of the top of the map: group 20 fades out)",
}
STAND = """script ch16_stand
    DEBUGINFO
    SELECT_ANIMATION 2
    CALL_SCRIPT WAIT_START_FUNC
    HALT
end
"""
HUB = f"""script g0_s0_station control=ENTER_CONTROL type=SCRIPT_TYPE_01   # the station's way in (ch16/station.py)
    DEBUGINFO
    CJUMP_VAR GROUND_ENTER
    COND_EQUAL MAP_SKY_BRINE_CAVE_WAY_IN 0
    SELECT_MAP SKY_GUILD_B2F   # (no other map of the station is entered: its scenes select theirs)
    JUMP_SCRIPT COMMON_ENTER
  LABEL 0
    JUMP_STATION {ROAM} 0   # Brine Cave's way in
end"""
# EoS um20.sss: Grovyle at the way in, before and after the first try
GROVYLE = "facing=SOUTH x=32.5 y=23.5"
PLACES = (((34.5, 27.5, "SOUTH"), (30.5, 27.5, "SOUTH")),   # EoS layer 1: after the scenes
          ((43, 30.5, "SOUTH"), (43, 33.5, "NORTH")))       # EoS layer 2: by the rock (Continue)


def free_roam(talk, s):
    """The free roam's scripts, actors and sectors (0 the way on, 1 the rock, 2 / 3 Grovyle, 10 / 11 the team)."""
    g, level = ROAM, "D24P11A"
    ask = C14.scene_lines(s, YES, "PORTRAIT", "JUMP_LABEL 0")
    no = C14.scene_lines(s, YES, "LABEL 2", "RET")
    out = [f"script g{g}_way_on control=GETOUT_NORMAL type=SCRIPT_TYPE_07   # EoS {level} enter03: the way on (its question)",
           "    DEBUGINFO", "    WAIT 1"] + C14.NAMES + ask + ["  LABEL 0", "    TEXTBOX_CLEAR",
           "    SKY_TEAM_POS mode=1   # (the scene goes on from where they stand)",
           "    EXECUTE_FUNCTION SKY_BRINE_CAVE_WAY_ON_EVENT", "    HALT"] + no + ["    JUMP_SCRIPT END_TALK", "end", ""]
    out += [camps.rock_script(talk, g, level, "enter06"), ""]
    rows = {0: f"    sector events=g{g}_s0_evts station={g}", 1: f"    sector objects=g{g}_s1_objs"}
    lives = []
    for k, src in enumerate(("um2001", "um2002")):
        name = f"g{g}_talk_{src}"
        out += [renumber("\n".join(talk.script(name, level, src, "NPC_JUPUTORU"))), ""]
        lives += [f"actors g{g}_s{2 + k}_lives   # EoS {level} um20.sss",
                  f"    actor kind={E.ACTORS['NPC_JUPUTORU'][1]} {GROVYLE} script=ch16_stand script2={name}   # EoS NPC_JUPUTORU",
                  "end", ""]
        rows[2 + k] = f"    sector actors=g{g}_s{2 + k}_lives"
    body = "\n".join(out + lives) + "\n"
    body += C14.event(g, "way_on", f"EoS {level} enter.sse layer 0: the way on", (12, 4, 26, 12, 0)).replace("gs196", "gs199") + "\n"
    body += (f"objects g{g}_s1_objs\n    object kind=SKY_OBJ_KANGASKHAN_ROCK w=2 h=1 x=43 y=28.5 "
             f"script2=g{g}_rock   # EoS {level} OBJECT001 (enter06: the rock)\nend\n\n")
    for k, note in enumerate(("EoS layer 1: after the scenes", "EoS layer 2: by the rock (Continue)")):
        body += C14.lives(f"g{g}_s{10 + k}_lives", note, *PLACES[k]).replace("ch14_", "ch16_") + "\n"
        rows[10 + k] = f"    sector actors=g{g}_s{10 + k}_lives"
    st = C14.roam_station(g, f"Brine Cave's way in (EoS {level})", "SKY_TREESHROUD_FOREST",
                          "SKY_BRINE_CAVE_WAY_IN", [1, 2], objects=True)
    npcs = ["    JUMPIF_SCENE_GT SCENARIO_MAIN 21 1 90   # EoS um2000: after the first try",
            "    SELECT_LIVES group=-1 sector=2", "    JUMP_LABEL 91", "  LABEL 90",
            "    SELECT_LIVES group=-1 sector=3", "  LABEL 91"]
    at = "    CJUMP_VAR GROUND_ENTER_LINK"
    return body + st.replace(at, "\n".join(npcs) + "\n" + at, 1), C14.sectors(g, rows)


def after_yes(s):
    """Group 20 without its question: the hero, partner and Grovyle as they stood."""
    a = s.index(f"script g{YES}_s0_station ")
    b = s.index("\nend\n", a)
    body = s[a:b].split("\n")
    at = {k: next(i for i, ln in enumerate(body) if ln.strip().startswith(k))
          for k in ("SELECT_MAP", 'MSG_NPC who=PARTNER text=" OK. We\'re all', "HALT")}
    tail = body[at['MSG_NPC who=PARTNER text=" OK. We\'re all']:at["HALT"] + 1]
    out = body[:at["SELECT_MAP"] + 1] + [
        "    SELECT_LIVES group=-1 sector=0",
        "    SKY_TEAM_POS mode=3   # the hero and partner where they stood, the camera at the hero",
        "    FADE_IN wait=TRUE frames=0   # (the map as it was)", "    SET_PLACE_MODE 4",
        "    PORTRAIT place=LEFT_BOTTOM_2 who=PARTNER emotion=NORMAL"] + tail
    out = "\n".join(out)
    assert "dungeon=METEOR_CAVE" in out, "no way into Brine Cave"
    s = s[:a] + out + s[b:]
    s = s.replace(f"sectors g{YES}\n    sector station={YES}\n",
                  f"sectors g{YES}\n    sector actors=g{YES}_s0_lives station={YES}\n")
    return s.replace(f"\nsectors g{YES}\n", f"\nactors g{YES}_s0_lives\n    actor kind={E.ACTORS['NPC_JUPUTORU'][1]} "
                     f"{GROVYLE} script=ch16_stand script2=ch16_stand\nend\n\nsectors g{YES}\n", 1)


def saved_flags(s):
    """EoS's compulsory saves on the way (m20a0101, m20a0207): Continue goes on from them by
    bit flags (src/data/ground/sky/sky_ch16_events.h clears them)."""
    for g, flags in ((1, (8,)), (7, (8, 4))):
        a = s.index(f"script g{g}_s0_station ")
        k = s.index("    SKY_SAVE_GAME", a)
        k = s.rindex("    ASK2 ", a, k)
        s = s[:k] + "".join(f"    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG {f} 1\n" for f in flags) + s[k:]
    return s


def one_selection(s):
    """EoS supervision_Acting for the layer already up does nothing; SELECT_ENTITIES would
    start its actors' scripts again (m20a0302's Grovyle would lose his cues)."""
    out, last, falls = [], None, True
    for ln in s.split("\n"):
        if ln.startswith("script "):
            last = None
        code = ln.split("#")[0].strip()
        if code.startswith("LABEL ") and not falls:   # another path: its own selection
            last = None
        if code and not code.startswith("LABEL "):
            falls = code.split()[0] not in ("JUMP_LABEL", "JUMP_SCRIPT", "RET", "HALT", "END")
        if ln.strip().startswith("SELECT_ENTITIES "):
            sel = ln.split("#")[0].strip()
            if sel == last:
                out.append("    # eos: supervision_Acting (the layer already up)")
                continue
            last = sel
        out.append(ln)
    return "\n".join(out)


def black_screens(s):
    """A black screen (EoS S04P01A) in the middle of a scene: SKY_SHOW_MAP FALSE hides the map
    and the actors, and SELECT_MAP there and back would delete them (m20a0207's cues)."""
    return re.sub(r"(    SELECT_MAP (\w+)\n(?:(?!\nend\n).)*?)    SELECT_MAP \w+   # EoS LEVEL_S04P01A: a black screen\n"
                  r"(    SKY_SHOW_MAP FALSE\n(?:(?!\nend\n).)*?    SKY_SHOW_MAP TRUE\n)    SELECT_MAP \2\n",
                  r"\1\3", s, flags=re.S)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter16-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    s = s.replace('    # TODO eos: a menu without a question before it\n    ASK2 flag=FALSE default=-1 who=-1 text=""',
                  '    ASK2 flag=FALSE default=-1 who=PARTNER text=" Hm? What is it, {NAME_0}?"')
    talk = F.Talk(E.Rom(sys.argv[1]))
    body, rows = free_roam(talk, s)
    s = after_yes(s)
    s = saved_flags(s)
    s = one_selection(s)
    s = black_screens(s)
    a = s.index("script g0_s0_station ")
    s = s[:a] + C14.TEAM.replace("ch14_", "ch16_") + "\n" + STAND + "\n" + HUB + s[s.index("\nend\n", a) + len("\nend"):]
    a = s.index("\nstations\n")
    s = (s[:a] + "\n# " + "-" * 72 + f"\n# group {ROAM}: Brine Cave's way in, the free roam (EoS D24P11A)\n# " + "-" * 72
         + "\n\n" + body + s[a:])
    a = s.index("\nend\n", s.index("\nstations\n"))
    s = s[:a] + f"\n    g{ROAM}_s0_station" + s[a:]
    a = s.index("\ngroups\n")
    s = s[:a] + "\n" + rows + "\n" + s[a:]
    a = s.index("\nend", s.index("\ngroups\n") + 1)
    s = s[:a] + f"\n    g{ROAM}" + s[a:]
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is the station's way in (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch16_events.h, select the scenes' maps); group 31 is the free roam.\n"
                  "# Made by tools/event_editor/ch16/station.py.")
    s = s.replace("#define NPC_", "#define NPC_TALK_A 9\n#define NPC_", 1)   # the free roam's speaker
    # EoS's rising sun (v21p02a1) is in the top screen's view; on the GBA's one
    # screen it would sit in the sea (BLUFF_SUNRISE shows it), so park it off the map.
    s = re.sub(r"(kind=SKY_OBJ_V21P02A1 w=2 h=1 x=20 y=)[\d.]+(.*)",
               r"\g<1>60\2; off the map: EoS draws the rising sun on the top screen", s)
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
