#!/usr/bin/env python3
"""Add chapter 6's free-roam sets to chapter 3's station file.

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch6/free_roam_splice.py

As chapter 5's splice (tools/event_editor/ch5/free_roam_splice.py), for EoS's
um06 sectors 2 (ch6a: after m06a0101, (7, 0)-(7, 1)), 3 (ch6b: from m06a0201,
(7, 2)-(7, 5)) and 5 (ch6c: Team Skull in the guild, from m06a0501, (7, 6)).
Running it again does nothing.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "ch5"))
import free_roam_splice as S  # noqa: E402

SETS = [("ch6a", [(7, 0), (7, 1)]), ("ch6b", [(7, n) for n in range(2, 6)]), ("ch6c", [(7, 6)])]

if __name__ == "__main__":
    for tag, scns in SETS:
        S.splice(tag, scns, "chapter 6")
