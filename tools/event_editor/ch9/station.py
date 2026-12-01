#!/usr/bin/env python3
"""Chapter 9's station file (documentation/Features/SkyChapter9.md):

    python3 tools/event_editor/ch8/station.py EOS.nds

translates EoS's M09 scenes (eos_import.py --chapter9-station) into
events/sky/scenes/sky_d06p01_scenes.scene (station gs188) with the hand-made
touches below: group 0's map, Chatot's "ready?" handing over to the event
script (SKY_CH8_FLAG_DEPART), and the calls the event scripts or nothing on
the GBA stand for as comments. Then the names are checked.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d06p01_scenes.scene"
DEPART_BIT = 4   # include/sky_story.h SKY_CH8_FLAG_DEPART

COMMENTS = {
    "WaitBgm2(BGM_WIGGLYTUFFS_GUILD_REMIX);": "(the second BGM player's wait: the song goes on)",
    "screen_FadeChange(1, 60, 255, 192);": "(the night darkens a little: left out)",
    "camera_SetDefault();": "(the camera follows the hero again: the scene ends here)",
    "SetAnimation<actor ACTOR_PLAYER>(2);": "(already standing: the free roam's pose)",
    "SetAnimation<actor ACTOR_ATTENDANT1>(2);": "(already standing: the free roam's pose)",
}


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter9-station", str(OUT)], check=True)
    s = OUT.read_text()
    # the rune stone: EoS's own coroutine only holds; the station's SetAnimation calls
    # (sent below it) are what moves it, so it waits for them
    s = re.sub(r"(    SET_OBJ_FLAGS [^\n]*\n)    HALT\n    # TODO eos: the station also sends this one commands \(below\), "
               r"which its own coroutine never reaches\n", r"\1    # (EoS: its coroutine holds; the station's calls below drive it)\n", s)
    s = re.sub(r"    # TODO eos: (main_EnterGround\([^\n]*)\n    HALT\n", r"    # eos: \1 (sky_ch8_events.h: the free roam goes on there)\n", s)
    for call, why in COMMENTS.items():
        s = s.replace(f"    # TODO eos: {call}", f"    # eos: {call} {why}")
    # m08a0401: "Yes" -> EoS EVENT_M08_05_06; here the event script (SKY_CH8_CHATOT_EVENT)
    # reads the flag after the scene and goes on with the departure
    s = s.replace("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M08_05_06);\n",
                  f"    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG {DEPART_BIT} 1   # EoS supervision_ExecuteCommon(CORO_EVENT_M08_05_06): sky_ch8_events.h goes on\n"
                  "    RET\n")
    s = re.sub(r"    # TODO eos: switch \( ProcessSpecial\(PROCESS_SPECIAL_SET_TEAM_SETUP_HERO_AND_PARTNER_ONLY[^\n]*",
               "    # eos: ProcessSpecial(PROCESS_SPECIAL_SET_TEAM_SETUP_HERO_AND_PARTNER_ONLY) (the team is the hero and the partner: nothing to do)", s)
    # m08b1301: EoS sets (9, 5) on the way into Mt. Horn / Rock Path the first time
    s = re.sub(r"    # TODO eos: if \( scn\(\$SCENARIO_MAIN\) >= \[9, 5\] \): taken as true\n    JUMP_LABEL (\d+)\n  LABEL \1\n  LABEL (\d+)\n",
               r"    JUMPIF_SCENE_GT SCENARIO_MAIN 9 4 \2   # EoS if ( scn($SCENARIO_MAIN) >= [9, 5] )\n"
               r"    SCENARIO_CALC SCENARIO_MAIN 9 5   # EoS scenario numbers\n  LABEL \1\n  LABEL \2\n", s)
    # EoS's supervision_Acting(0) twice (m09a0301: Chatot's SetPositionInitial in
    # between): the second SELECT_ENTITIES would start the actors' scripts again
    # after Chatot took his first cue, one cue behind the station: kept once
    def once(m):
        body, seen = m.group(0), set()

        def keep(mm):
            if mm.group(1) in seen:
                return "    # (EoS supervision_Acting again: already acting)\n"
            seen.add(mm.group(1))
            return mm.group(0)
        return re.sub(r"    SELECT_ENTITIES group=-1 sector=(\d+)   # EoS supervision_Acting\(\d+\)\n", keep, body)
    s = re.sub(r"^script g\d+_s0_station .*?\nend\n", once, s, flags=re.S | re.M)
    # m09a0501 (group 3), on the camp as it is: the team's turn and walk-off have no
    # actors in the scene (the free roam's are gone)
    g3 = s.index("script g3_s0_station ")
    g3e = s.index("\nend\n", g3)
    t = s[g3:g3e]
    t = re.sub(r"    # TODO eos: (Turn2DirectionLives|WaitExecuteLives|MovePositionMark)([^\n]*)",
               r"    # eos: \1\2 (the camp's team is not in this scene)", t)
    s = s[:g3] + t + s[g3e:]
    # an object's SetAnimation kept as its first frame (the apple, m09a0701): its
    # WaitAnimation would wait on that state for ever
    s = re.sub(r"(    # eos: SetAnimation\(\d+\) \(held on its first frame[^\n]*)\n    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation\n",
               r"\1; WaitAnimation left out with it\n", s)
    # (its WaitAnimation would wait on the idle loop for ever: left out with it)
    s = s.replace("    # TODO eos: SetAnimation<actor ACTOR_ATTENDANT1>(73); (no such Red animation id)\n"
                  "    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation\n",
                  "    # eos: SetAnimation<actor ACTOR_ATTENDANT1>(73); WaitAnimation (no such Red animation id: "
                  "the partner keeps its pose)\n")
    s = s.replace("# is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# is a placeholder (the event scripts, src/data/ground/sky/sky_ch8_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch8/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_BASE_CAMP\n    JUMP_SCRIPT COMMON_ENTER", 1)
    # group 16: the demo's end's stage. EoS's (11, 0) goes on to chapter 10; here the
    # demo's end asks to save, and the save needs heap the forest's streamed map
    # (3179 tiles) holds: a small map, hidden, under it (sky_ch9_events.h)
    if "script g16_s0_station " not in s:
        a = s.index("\nstations\n")
        s = (s[:a] + "\n# ------------------------------------------------------------------------\n"
             "# group 16: the demo's end's stage (not EoS's)\n"
             "# ------------------------------------------------------------------------\n\n"
             "script g16_s0_station control=EVENT_CONTROL type=SCRIPT_TYPE_07\n"
             "    DEBUGINFO\n    SET_PLACE_MODE 1\n    FADE_OUT wait=TRUE frames=30\n"
             "    SELECT_MAP SKY_FOGBOUND_LAKE_VIEW   # a small map (the save needs the heap)\n"
             "    SKY_SHOW_MAP FALSE\n    RET\nend\n" + s[a:])
        b = s.index("\nend\n", s.index("\nstations\n"))
        s = s[:b] + "\n    g16_s0_station" + s[b:]
        a = s.index("\ngroups\n")
        s = s[:a] + "\nsectors g16\n    sector station=16\nend\n" + s[a:]
        b = s.index("\nend", s.index("\ngroups\n") + 1)
        s = s[:b] + "\n    g16" + s[b:]
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (m.group(1) or "")
    s = "\n".join(lines)
    OUT.write_text(s)
    print(f"{OUT}: {s.count('TODO eos:')} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
