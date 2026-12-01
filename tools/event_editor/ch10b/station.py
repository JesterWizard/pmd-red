#!/usr/bin/env python3
"""Chapter 10b's station file (documentation/Features/SkyChapter10b.md):

    python3 tools/event_editor/ch10b/station.py EOS.nds

translates EoS's M12 scenes (eos_import.py --chapter10b-station) into
events/sky/scenes/sky_d07p01_scenes.scene (station gs191) with the hand-made
touches below, then checks the names:

  * group 0's map (a placeholder: the event scripts select every map);
  * m12a0501's supervision_ExecuteCommon(CORO_EVENT_M12_06): the event script
    that plays it (EXECUTE_FUNCTION SKY_CH10B_TOWN_EVENT); its moves of the
    hero and the partner, who are the rest stop's (not this scene's), as
    comments (and m12a0601's at the rest stop);
  * m12a1201's top-screen picture: the CG SKY_FLASH (v12p01a); its eight
    objects (EoS's top screen: the sky's dark spots) are left out;
  * Dusknoir's emotes without their WAIT_EFFECT (as chapter 10's);
  * an actor's WaitAnimation after an EoS animation Red has none of (the
    SetAnimation is a comment) as a comment too: it waited for the idle
    loop to end (m12a1201 stalled at the partner's animation 73);
  * EoS's calls with no GBA counterpart (the screen's flicker, background
    effects, weather, the music's volume, effects of the camera's
    performer) as comments.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d07p01_scenes.scene"
NO_COUNTERPART = ("screen_FadeChange", "back_SetBackEffect", "back_SetWeather", "back2_SetEffect",
                  "bgm_ChangeVolume", "SetEffect<performer", "WaitEffect<performer", "MovePositionOffset<performer",
                  "WaitBgm2", "SetAnimation<actor ACTOR_PLAYER>", "SetAnimation<actor ACTOR_ATTENDANT1>")


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter10b-station", str(OUT)], check=True)
    s = OUT.read_text()
    s = s.replace("    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M12_06);\n",
                  "    EXECUTE_FUNCTION SKY_CH10B_TOWN_EVENT   # EoS supervision_ExecuteCommon(CORO_EVENT_M12_06)\n")
    # m12a0501 and m12a0601 (groups 7, 8) play on the rest stop as it is: its team is
    # the free roam's
    for g in (7, 8):
        a = s.index(f"script g{g}_s0_station ")
        b = s.index("\nend\n", a)
        t = re.sub(r"    # TODO eos: ((?:MovePositionMark|Turn2DirectionLives|WaitExecuteLives|SetAnimation)[^\n]*)",
                   r"    # eos: \1 (the rest stop's team is not in this scene)", s[a:b])
        s = s[:a] + t + s[b:]
    # m12a1201: the top screen's objects (the sky's dark spots) with its picture
    names = sorted(set(re.findall(r"(V12P01A\d_\d+)", s)))
    s = re.sub(r"\n    object kind=SKY_OBJ_V12P01A\d [^\n]*", "", s)
    s = re.sub(r"\n    (?:AWAIT_CUE_COND|ALERT_CUE|AWAIT_CUE) \d+(?: 0)?   # (?:->|<-) V12P01A\d_\d+[^\n]*", "", s)
    s = re.sub(r"\nscript g\d+_s\d+_obj\d+_v12p01a\d .*?\nend\n", "\n", s, flags=re.S)
    for call in NO_COUNTERPART:
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", r"    # eos: \1 (no GBA counterpart)", s)

    def no_wait(m):
        body = m.group(0)
        for func in ("NOTICE", "QUESTION", "SWEAT", "SHOCK"):
            body = body.replace(f"    CALL_SCRIPT {func}_FUNC\n",
                                f"    EMOTION_EFFECT {func}   # ({func}_FUNC without its WAIT_EFFECT: Dusknoir's sprite never ends it)\n")
        return body
    s = re.sub(r"^script g\d+_s\d+_dusknoir .*?\nend\n", no_wait, s, flags=re.S | re.M)

    s = re.sub(r"(    # eos: SetAnimation<actor \w+>\(\d+\); \(no such Red animation id\)[^\n]*\n)"
               r"    STOP_ANIMATION_ON_CURRENT_FRAME   # EoS WaitAnimation\n",
               r"\1    # eos: WaitAnimation (the animation above is not on the GBA)\n", s)
    s = s.replace("# group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch10b_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch10b/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH10B\n    JUMP_SCRIPT COMMON_ENTER", 1)
    lines = s.split("\n")
    for i, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (m.group(1) or "")
    s = "\n".join(lines)
    OUT.write_text(s)
    print(f"{OUT}: {s.count('TODO eos:')} TODO left; left out {', '.join(names)}")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
