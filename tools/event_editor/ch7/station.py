#!/usr/bin/env python3
"""Chapter 7's station file (documentation/Features/SkyChapter7.md):

    python3 tools/event_editor/ch7/station.py EOS.nds

translates EoS's M08 scenes (eos_import.py --chapter7-station) into
events/sky/scenes/sky_d05p02_scenes.scene (station gs187) with the hand-made
touches below: group 0's map, Chatot's "ready?" handing over to the event
script (SKY_CH7_FLAG_DEPART), and the calls the event scripts or nothing on
the GBA stand for as comments. Then the names are checked.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d05p02_scenes.scene"
DEPART_BIT = 4   # include/sky_story.h SKY_CH7_FLAG_DEPART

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
    subprocess.run(py + [sys.argv[1], "--chapter7-station", str(OUT)], check=True)
    s = OUT.read_text()
    s = re.sub(r"    # TODO eos: (main_EnterGround\([^\n]*)\n    HALT\n", r"    # eos: \1 (sky_ch7_events.h: the free roam goes on there)\n", s)
    for call, why in COMMENTS.items():
        s = s.replace(f"    # TODO eos: {call}", f"    # eos: {call} {why}")
    # m08a0401: "Yes" -> EoS EVENT_M08_05_06; here the event script (SKY_CH7_CHATOT_EVENT)
    # reads the flag after the scene and goes on with the departure
    s = s.replace("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M08_05_06);\n",
                  f"    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG {DEPART_BIT} 1   # EoS supervision_ExecuteCommon(CORO_EVENT_M08_05_06): sky_ch7_events.h goes on\n"
                  "    RET\n")
    s = re.sub(r"    # TODO eos: switch \( ProcessSpecial\(PROCESS_SPECIAL_SET_TEAM_SETUP_HERO_AND_PARTNER_ONLY[^\n]*",
               "    # eos: ProcessSpecial(PROCESS_SPECIAL_SET_TEAM_SETUP_HERO_AND_PARTNER_ONLY) (the team is the hero and the partner: nothing to do)", s)
    # m08b1301: EoS sets (9, 5) on the way into Mt. Horn / Rock Path the first time
    s = re.sub(r"    # TODO eos: if \( scn\(\$SCENARIO_MAIN\) >= \[9, 5\] \): taken as true\n    JUMP_LABEL (\d+)\n  LABEL \1\n  LABEL (\d+)\n",
               r"    JUMPIF_SCENE_GT SCENARIO_MAIN 9 4 \2   # EoS if ( scn($SCENARIO_MAIN) >= [9, 5] )\n"
               r"    SCENARIO_CALC SCENARIO_MAIN 9 5   # EoS scenario numbers\n  LABEL \1\n  LABEL \2\n", s)
    s = s.replace("# is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# is a placeholder (the event scripts, src/data/ground/sky/sky_ch7_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch7/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH7\n    JUMP_SCRIPT COMMON_ENTER", 1)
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
