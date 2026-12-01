#!/usr/bin/env python3
"""Chapter 11's station file (documentation/Features/SkyChapter11.md):

    python3 tools/event_editor/ch11/station.py EOS.nds

translates EoS's M11 scenes (eos_import.py --chapter11-station) into
events/sky/scenes/sky_d06p03_scenes.scene (station gs190) with the hand-made
touches below, then checks the names: group 0's map (a placeholder: the event
scripts select every map), and EoS's calls with no GBA counterpart (the
camera's default, the music's volume, background effects and weather) as
comments.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d06p03_scenes.scene"

COMMENTS = {
    "camera_SetDefault();": "(the camera follows the hero again: the scene ends here)",
    "bgm_ChangeVolume(90, 0);": "(the music fades under the scene: it plays on)",
    "bgm_ChangeVolume(90, 255);": "(the music back up)",
    "back_SetEffect(7, 0);": "(a background effect the GBA has no counterpart for)",
    "back_SetWeather(9);": "(the background's weather: no GBA counterpart)",
    "back_SetBackEffect(4);": "(a background effect the GBA has no counterpart for)",
    "back_SetBackEffect(5);": "(a background effect the GBA has no counterpart for)",
}


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter11-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in COMMENTS.items():
        s = s.replace(f"    # TODO eos: {call}", f"    # eos: {call} {why}")
    # Dusknoir's sprite never ends an emote's WAIT_EFFECT (the scene stalled at his
    # first "!"): his emotes play without the wait
    def no_wait(m):
        body = m.group(0)
        for func, emo in (("NOTICE", "NOTICE"), ("QUESTION", "QUESTION"), ("SWEAT", "SWEAT"), ("SHOCK", "SHOCK")):
            body = body.replace(f"    CALL_SCRIPT {func}_FUNC\n",
                                f"    EMOTION_EFFECT {emo}   # ({func}_FUNC without its WAIT_EFFECT: Dusknoir's sprite never ends it)\n")
        return body
    s = re.sub(r"^script g\d+_s\d+_dusknoir .*?\nend\n", no_wait, s, flags=re.S | re.M)
    s = s.replace("# group 0 is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# group 0 is a placeholder (the event scripts, src/data/ground/sky/sky_ch11_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch11/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH11\n    JUMP_SCRIPT COMMON_ENTER", 1)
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
