#!/usr/bin/env python3
"""Chapter 17's station file (documentation/Features/SkyChapter17.md):

    python3 tools/event_editor/ch17/station.py EOS.nds

translates EoS's M21 scenes (eos_import.py --chapter17-station) into
events/sky/scenes/sky_d10p03_scenes.scene (station gs200) with chapter 16's
hand-made touches (EoS calls with no GBA counterpart as comments, repeated
SELECT_ENTITIES, black screens), then checks the names.
"""
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
OUT = ROOT / "events/sky/scenes/sky_d10p03_scenes.scene"
_spec = importlib.util.spec_from_file_location("ch16_station", ROOT / "tools/event_editor/ch16/station.py")
C16 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C16)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/eos_import.py"), sys.argv[1],
                    "--chapter17-station", str(OUT)], check=True)
    s = OUT.read_text()
    for call, why in C16.NO_COUNTERPART.items():
        s = re.sub(rf"    # TODO eos: ({re.escape(call)}[^\n]*)", rf"    # eos: \1 {why}", s)
    s = C16.one_selection(s)
    s = C16.black_screens(s)
    s = s.replace("group 0 is a placeholder.",
                  "group 0 is a placeholder (the event scripts,\n"
                  "# src/data/ground/sky/sky_ch17_events.h, select the scenes' maps).\n"
                  "# Made by tools/event_editor/ch17/station.py.")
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
