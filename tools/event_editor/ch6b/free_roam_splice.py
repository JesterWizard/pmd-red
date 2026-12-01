#!/usr/bin/env python3
"""Add chapter 6b's free-roam set to chapter 3's station file.

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch6b/free_roam_splice.py

As chapter 5's splice (tools/event_editor/ch5/free_roam_splice.py), for EoS's
um07 sector 6 ((8, 0)-(8, 9): Team Skull in the mess hall by day). Running it
again does nothing.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "ch5"))
import free_roam_splice as S  # noqa: E402

if __name__ == "__main__":
    S.splice("ch6b", [(8, n) for n in range(10)], "chapter 6b")
