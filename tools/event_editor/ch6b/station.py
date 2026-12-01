#!/usr/bin/env python3
"""Chapter 6b's station file (documentation/Features/SkyChapter6b.md):

    python3 tools/event_editor/ch6b/station.py EOS.nds

translates chapter 6's scenes (eos_import.py --chapter6b-station) into
events/sky/scenes/sky_d05p01_scenes.scene with the hand-made touches below:
group 0's map, and the calls the event scripts or nothing on the GBA stand for
as comments. Then the names are checked.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d05p01_scenes.scene"


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    py = [sys.executable, str(ROOT / "tools/event_editor/eos_import.py")]
    subprocess.run(py + [sys.argv[1], "--chapter6b-station", str(OUT)], check=True)
    s = OUT.read_text()
    # EoS's ends the event scripts take care of (sky_ch6b_events.h), and calls that do
    # nothing visible on the GBA, as comments
    # main_EnterGround then EoS's hold: here the scene returns to its event script
    s = re.sub(r"    # TODO eos: (main_EnterGround\([^\n]*)\n    HALT\n", r"    # eos: \1 (sky_ch6b_events.h: the free roam goes on there)\n", s)
    s = s.replace("    # TODO eos: SetPositionInitial<actor ACTOR_NPC_DOGAASU>();",
                  "    # eos: SetPositionInitial<actor ACTOR_NPC_DOGAASU>(); (Koffing is not on this scene's map)")
    s = s.replace("    # TODO eos: screen_FadeChange(1, 60, 255, 192);",
                  "    # eos: screen_FadeChange(1, 60, 255, 192); (the night darkens a little: left out)")
    s = s.replace("    # TODO eos: the station also sends this one commands (below), which its own coroutine never reaches",
                  "    # eos: the station also sends this one commands (below), which its own coroutine never reaches")
    s = s.replace("# is a placeholder. Hand-tune it; `TODO eos` marks what was not translated.",
                  "# is a placeholder (the event scripts, src/data/ground/sky/sky_ch6b_events.h, select\n"
                  "# every map). Made by tools/event_editor/ch6b/station.py.")
    s = s.replace("    SELECT_MAP SKY_GUILD_B2F\n    JUMP_SCRIPT COMMON_ENTER", "    SELECT_MAP SKY_GUILD_B2F_CH6B\n    JUMP_SCRIPT COMMON_ENTER", 1)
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
