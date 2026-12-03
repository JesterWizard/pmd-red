#!/usr/bin/env python3
"""The guild's diaries (documentation/Features/SkyChapter3.md, "Free roam"):
Bidoof's journal (EoS G01P10A enter04) and Sunflora's diary (G01P09A enter04),
as the talk scripts of an invisible object in their rooms (gs181 groups 16 and
15). Rewrites the block between the "diaries.py" markers of
events/sky/scenes/sky_d02p02_scenes.scene.

    python3 tools/event_editor/ch3/diaries.py EOS.nds

EoS: "Something is written here...", "This is X's diary. Should we sneak a
peek?" (Read / Ignore it); Read opens message_Menu(MENU_DIARY_*), the entries
up to the scenario's ($EVENT_LOCAL: the default, non-special-episode branch),
and an entry is its message_Mail lines. The GBA's CHOICE menu holds up to 8
answers (gChoices), so more than 7 entries page: 1-6 and "Next page", then the
rest and "Previous page". The demo's scenarios reach entry 11.
"""
from __future__ import annotations

import re
import sys
import textwrap
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
import eos_import as E  # noqa: E402

SCENE = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
BEGIN = "# ---- diaries.py: begin (generated: tools/event_editor/ch3/diaries.py) ----"
END = "# ---- diaries.py: end ----"
# the demo ends at (17, 0): EoS's entries whose scenario comes before it
DEMO_END = (17, 0)
PAGE = 6

DIARIES = [
    # (group, script, EoS level, menu, whose (the notice), the menu's title and its first
    # entry's in text_e.str)
    (16, "g16_diary", "G01P10A", "MENU_DIARY_BIDOOF", "Bidoof", 1099, 1103),
    (15, "g15_diary", "G01P09A", "MENU_DIARY_SUNFLORA", "Sunflora", 1100, 1129),
]


def eos_text(m):
    s = m.group(1) if m.group(1) is not None else m.group(2)
    if m.group(1) is not None:
        s = textwrap.dedent(s).strip("\n")
    return s


TEXT = re.compile(r'english="""(.*?)"""|english="((?:[^"\\]|\\.)*)"', re.S)


def parse(src: str, menu: str):
    """(thresholds [(scenario, n)], {entry: [EoS texts]}) of enter04's default branch."""
    i = src.index("default:\n                    if ( scn($SCENARIO_MAIN)")
    branch = src[i:]
    thr = []
    for m in re.finditer(r"scn\(\$SCENARIO_MAIN\) >= \[(\d+), (\d+)\] \) \{\s*(?:@label_\d+;\s*)?"
                         r"(?:\$EVENT_LOCAL = (\d+);|jump @label_(\d+);)", branch):
        if m.start() > branch.index("case menu("):   # past the Read branch
            break
        thr.append(((int(m.group(1)), int(m.group(2))), m.group(3), m.group(4)))
    # the menu's cases: an entry's label
    j = src.index(f"message_Menu({menu})")
    entry_label = {}
    for m in re.finditer(r"case (\d+):\s*(?:@label_(\d+);|jump @label_(\d+);)", src[j:]):
        entry_label.setdefault(int(m.group(1)), int(m.group(2) or m.group(3)))
    # a label's lines: from "@label_N;" to the next jump / @label_1
    entries = {}
    for n, lab in entry_label.items():
        k = src.index(f"@label_{lab};")
        stop = min(x for x in (src.find("jump @label_1;", k), src.find("@label_1;", k + 1)) if x > 0)
        entries[n] = [eos_text(m) for m in TEXT.finditer(src[k:stop])]
    out = []
    for scn, n, lab in thr:
        if n is None:   # Sunflora's (6, 1) jumps to the special episode's $EVENT_LOCAL = 4
            n = re.search(rf"@label_{lab};\s*\$EVENT_LOCAL = (\d+);", src).group(1)
        out.append((scn, int(n)))
    return out, entries


def script(tr, g, name, level, menu, whose, head, src, titles):
    thr, entries = parse(src, menu)
    shown = sorted({n for scn, n in thr if scn < DEMO_END} | {1})
    top = max(shown)
    conv = tr.convert_text
    L = [f"script {name}   # EoS {level} enter04: {whose}'s diary (an invisible object over it)",
         "    DEBUGINFO",
         "    WAIT 1",
         "    # eos: the team turns to the diary; SetAnimation<object ...>(18): the book opens (no GBA picture)",
         f'    MSG_INSTANT text="{conv("[CN]Something is written here...")}"   # EoS message_Notice',
         "  LABEL 0",
         f'    ASK2 flag=FALSE default=-1 who=-1 text="{conv("[CN]This is " + whose + chr(39) + "s diary.")}'
         f'\\n{conv("[CN]Should we sneak a peek?")}"',
         "    CHOICE label=1 text=\"Read\"",
         "    CHOICE label=99 text=\"Ignore it\"",
         "    JUMP_LABEL 99   # (B)",
         "  LABEL 1",
         "    TEXTBOX_CLEAR",
         "    # EoS $EVENT_LOCAL: the entries written by the scenario (enter04's thresholds)"]
    lt = sorted(((scn, n) for scn, n in thr if scn < DEMO_END), key=lambda t: t[1])
    # the newest entry n from its scenario on: n-1 before it
    for scn, n in lt:
        if n == 1:
            continue
        L.append(f"    JUMPIF_SCENE_LT SCENARIO_MAIN {scn[0]} {scn[1]} {100 + n - 1}")
    L.append(f"    JUMP_LABEL {100 + top}")
    for n in shown:
        L.append(f"  LABEL {100 + n}   # entries 1-{n}")
        L += menu_rows(n, titles, conv, page=0, head=head)
    if top > PAGE + 1:
        for n in shown:
            if n > PAGE + 1:
                L.append(f"  LABEL {150 + n}   # entries 1-{n}: the second page")
                L += menu_rows(n, titles, conv, page=1, head=head)
    for n in shown:
        L.append(f"  LABEL {10 + n}   # {conv(titles[n - 1])}")
        for t in entries[n]:
            L.append(f'    MSG_INSTANT text="{conv(t)}"   # EoS message_Mail')
        L.append("    JUMP_LABEL 99")
    L += ["  LABEL 99",
          "    TEXTBOX_CLEAR",
          "    # eos: SetAnimation<object ...>(20): the book closes",
          "    JUMP_SCRIPT END_TALK",
          "end", ""]
    return L


def menu_rows(n, titles, conv, page, head):
    rows = [f'    ASK2 flag=FALSE default=-1 who=-1 text="{conv("[CN]" + head)}"   # EoS message_Menu\'s title']
    if n <= PAGE + 1:
        items, more = list(range(1, n + 1)), None
    elif page == 0:
        items, more = list(range(1, PAGE + 1)), (150 + n, "Next page")
    else:
        items, more = list(range(PAGE + 1, n + 1)), (100 + n, "Previous page")
    for k in items:
        rows.append(f'    CHOICE label={10 + k} text="{conv(titles[k - 1])}"')
    if more:
        rows.append(f'    CHOICE label={more[0]} text="{more[1]}"')
    rows.append("    JUMP_LABEL 0   # (B): back to the question")
    return rows


def build(rom) -> str:
    from skytemple_files.common.types.file_types import FileType
    from skytemple_files.script.ssb.handler import SsbHandler
    strings = FileType.STR.deserialize(rom.rom.getFileByName("MESSAGE/text_e.str")).strings
    tr = E.Translator.__new__(E.Translator)
    tr.items, tr.item_names, tr.todo = {}, {}, 0
    out = [BEGIN, ""]
    for g, name, level, menu, whose, h, t0 in DIARIES:
        ssb = SsbHandler.deserialize(rom.rom.getFileByName(f"SCRIPT/{level}/enter04.ssb"), rom.cfg)
        src = ssb.to_explorerscript()[0]
        titles = [strings[t0 + k] for k in range(26)]
        out += script(tr, g, name, level, menu, whose, strings[h], src, titles)
    out.append(END)
    return "\n".join(out)


def main(argv) -> int:
    if len(argv) != 2:
        print(__doc__)
        return 2
    text = build(E.Rom(argv[1]))
    s = SCENE.read_text()
    a, b = s.index(BEGIN), s.index(END) + len(END)
    SCENE.write_text(s[:a] + text + s[b:])
    print(f"wrote {SCENE.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
