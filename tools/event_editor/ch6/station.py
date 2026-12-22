#!/usr/bin/env python3
"""Chapter 6's station file (documentation/Features/SkyChapter6.md):

    python3 tools/event_editor/ch6/station.py EOS.nds

translates chapter 6's scenes (eos_import.py --chapter6-station) into
events/sky/scenes/sky_d04p02_scenes.scene with the hand-made touches below:
group 0's map, and EoS's calls that do nothing in EoS either (moves of Team
Skull, who are not on m06a0101's map; the music's volume under the gas) as
comments. Then the names are checked.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d04p02_scenes.scene"


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter6-station", str(OUT)], check=True)
    s = OUT.read_text()
    s = re.sub(r"    # TODO eos: (MovePositionMark<actor ACTOR_NPC_(SUKATANKU|ZUBATTO|DOGAASU)>[^\n]*)",
               r"    # eos: \1 (not on the map in this scene: EoS moves nothing)", s)
    s = s.replace("    # TODO eos: bgm_ChangeVolume(30, 0);",
                  "    # eos: bgm_ChangeVolume(30, 0); (the music quieter under the gas: no GBA command)")
    s = s.replace("# is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# is a placeholder (the event scripts, src/data/ground/sky/sky_ch6_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch6/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH6\n    JUMP_SCRIPT COMMON_ENTER", 1)
    lines = s.split("\n")
    for i, ln in enumerate(lines):     # every DEBUGINFO its own line number (the committed files' form)
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (m.group(1) or "")
    s = "\n".join(lines)
    OUT.write_text(s)
    left = s.count("TODO eos:")
    print(f"{OUT}: {left} TODO left")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
