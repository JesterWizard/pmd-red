#!/usr/bin/env python3
"""Chapter 13's station file (documentation/Features/SkyChapter13.md):

    python3 tools/event_editor/ch13/station.py EOS.nds

translates EoS's M13 scenes (eos_import.py --chapter13-station) into
events/sky/scenes/sky_d07p02_scenes.scene (station gs192) with the hand-made
touches below, then checks the names:

  * group 0's map (a placeholder: the event scripts select every map);
  * m13a0104's moves of Treasure Town's folk (Bidoof, Corphish, Dusknoir,
    Spoink), who are its station's, not this scene's: comments (the free
    roam's um13 sets place them);
  * m13a0101's turn of Zubat, who is not in the scene: a comment;
  * dungeon_mode(): comments (the crossroads' list opens Northern Desert by
    the scenario: sky_d02p02_scenes.scene);
  * Dusknoir's emotes without their WAIT_EFFECT (as chapter 11's);
  * an actor's WaitAnimation after an EoS animation Red has none of as a
    comment too (as chapter 12's);
  * EoS's calls with no GBA counterpart as comments.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d07p02_scenes.scene"
NO_COUNTERPART = ("screen_FadeChange", "back_SetBackEffect", "back_SetWeather", "back2_SetEffect",
                  "bgm_ChangeVolume", "SetEffect<performer", "WaitEffect<performer", "MovePositionOffset<performer",
                  "WaitBgm2", "SetAnimation<actor ACTOR_PLAYER>", "SetAnimation<actor ACTOR_ATTENDANT1>")
TOWNSFOLK = ("ACTOR_NPC_BIPPA", "ACTOR_NPC_HEIGANI", "ACTOR_NPC_YONOWAARU", "ACTOR_NPC_BANEBUU")


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter13-station", str(OUT)], check=True)
    s = OUT.read_text()
    for who in TOWNSFOLK:
        s = re.sub(rf"    # TODO eos: ((?:SetPositionInitial|SetAnimation)<actor {who}>[^\n]*)",
                   r"    # eos: \1 (Treasure Town's folk are the free roam's: um13)", s)
    s = re.sub(r"    # TODO eos: (Turn2Direction<actor ACTOR_NPC_ZUBATTO>[^\n]*)",
               r"    # eos: \1 (Zubat is not in this scene)", s)
    s = re.sub(r"    # TODO eos: (dungeon_mode\(\d+\) = \w+;)[^\n]*",
               r"    # eos: \1 (the crossroads' list opens the story's dungeon by the scenario)", s)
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
                  "# group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch13_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch13/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH13\n    JUMP_SCRIPT COMMON_ENTER", 1)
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
