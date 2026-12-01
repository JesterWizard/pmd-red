#!/usr/bin/env python3
"""Add chapter 7's free-roam set to chapter 3's station file.

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch7/station.py EOS.nds       # Chatot's question (gs187 group 6)
    python3 tools/event_editor/ch7/free_roam_splice.py EOS.nds

As chapter 5's splice (tools/event_editor/ch5/free_roam_splice.py), for EoS's
um08 sector 2 ((9, 0)-(9, 1): the day before the expedition leaves), and:

  * Chatot on B2F at (9, 1) (EoS um0801 -> EVENT_M08_04): EoS's m08a0401, "Are
    you all ready for the expedition?", in the talk script itself (the hero
    and the partner stay where they are); "Yes" starts SKY_CH7_DEPART_EVENT
    (EoS EVENT_M08_05_06);
  * Spinda's Café (g17, made by ch6b/cafe_spring.py): um08 sector 2 (when
    cafe_spring.py's CAFE does not have it yet);
  * Sharpedo Bluff (g13, ch6b/bluff_talk.py's sectors): Dugtrio's um0801
    (um08 sector 2) as sector 19.

Running it again does nothing.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.remove(str(HERE)) if str(HERE) in sys.path else None   # this file's name is ch5's module's
sys.path[:0] = [str(HERE.parent), str(HERE.parent / "ch3"), str(HERE.parent / "ch5"), str(HERE.parent / "ch6b")]
import eos_import as E  # noqa: E402
import free_roam as F  # noqa: E402
import free_roam_splice as S  # noqa: E402  (ch5's)
import cafe_spring as C  # noqa: E402

OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
CH8_SCENES = ROOT / "events/sky/scenes/sky_d05p02_scenes.scene"
SCNS = [(9, 0), (9, 1)]
TODO = "    # TODO eos: supervision_ExecuteCommon(CORO_EVENT_M08_04);\n    JUMP_SCRIPT END_TALK\n"
LABEL_BASE = 50


def chatot_question():
    """gs187 group 6 (m08a0401) as talk-script lines: the speaker is TALK_A, "Yes"
    starts the departure, the other ends end the talk."""
    s = CH8_SCENES.read_text()
    a = s.index("script g6_s0_station ")
    b = s.index("\nend\n", a)
    body = s[a:b].split("\n")
    i = next(k for k, ln in enumerate(body) if ln.startswith("    PORTRAIT "))
    out = []
    for ln in body[i:]:
        ln = ln.replace("who=CHATOT", "who=TALK_A")
        m = re.match(r"^(  LABEL |    JUMP_LABEL )(\d+)(.*)$", ln)
        if m:
            ln = f"{m.group(1)}{LABEL_BASE + int(m.group(2))}{m.group(3)}"
        ln = re.sub(r"label=(\d+)", lambda mm: f"label={LABEL_BASE + int(mm.group(1))}", ln)
        if ln.startswith("    SET_ARRAYVAL SKY_SCENARIO_MAIN_BIT_FLAG 4 1"):
            out += ["    EXECUTE_FUNCTION SKY_CH7_DEPART_EVENT   # EoS supervision_ExecuteCommon(CORO_EVENT_M08_05_06)",
                    "    HALT"]
            continue
        if ln == "    RET":
            if out and out[-1] == "    HALT":
                continue
            ln = "    JUMP_SCRIPT END_TALK"
        out.append(ln)
    return "    # EoS EVENT_M08_04: m08a0401 (gs187 group 6), here in the talk itself\n" + "\n".join(out) + "\n"


def cafe(s, rom, talk):
    if "# um08 sector 2" in s:   # (ch6b/cafe_spring.py's CAFE now has it)
        return s
    rows, scripts = [], []
    for npc, x, y, f, sid in C.ssa_actors(rom, "P01P04A", "um08.sss", [2]):
        kind = E.ACTORS.get(npc, (None, f"SKY_LIVES_{npc}"))[1]
        tn = f"g17_talk_um08{sid:02d}"
        scripts += [C.talk_script(talk, tn, "P01P04A", f"um08{sid:02d}", npc), ""]
        rows.append(f"    actor kind={kind} facing={f} x={C.num(x)} y={C.num(y)} script=ch3_stand script2={tn}   # EoS {npc}")
    a = s.index("script g17_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    last = list(re.finditer(r"^    JUMPIF_SCENE_EQ SCENARIO_MAIN .*$", st, re.M))[-1]
    st = (st[:last.end()] + "".join(f"\n    JUMPIF_SCENE_EQ SCENARIO_MAIN {x} {y} 5   # um08 sector 2" for x, y in SCNS)
          + st[last.end():])
    st = st.replace("  LABEL 1\n", "  LABEL 5\n    SELECT_LIVES group=-1 sector=5\n    JUMP_LABEL 1\n  LABEL 1\n", 1)
    s = s[:a] + st + s[b:]
    sa = s.index("sectors g17\n")
    lines = s[sa:s.index("\nend\n", sa)].split("\n")
    lines[1 + 5] = "    sector actors=g17_s5_lives"
    s = s[:sa] + "\n".join(lines) + s[s.index("\nend\n", sa):]
    anchor = s.index("\nstations\n")
    return s[:anchor] + "\n" + "\n".join(scripts + ["actors g17_s5_lives"] + rows + ["end", ""]) + s[anchor:]


def bluff(s, talk):
    if "g13_s19_lives" in s:
        return s
    script = S.renumber("\n".join(talk.script("g13_talk_um0801", "H01P99A", "um0801", "NPC_DAGUTORIO")))
    a = s.index("script g13_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b]
    first = st.index("    JUMPIF_SCENE_EQ SCENARIO_MAIN")
    st = (st[:first] + "".join(f"    JUMPIF_SCENE_EQ SCENARIO_MAIN {x} {y} 39   # Dugtrio's lines (EoS um0801)\n" for x, y in SCNS)
          + st[first:])
    i = st.index("  LABEL 2\n")
    st = st[:i] + "  LABEL 39\n    SELECT_LIVES group=-1 sector=19\n    JUMP_LABEL 2\n" + st[i:]
    s = s[:a] + st + s[b:]
    sa = s.index("sectors g13\n")
    sb = s.index("\nend\n", sa)
    assert s[sa:sb].count("\n    sector") == 19, "g13 has sectors 0-18"
    s = s[:sb] + "\n    sector actors=g13_s19_lives" + s[sb:]
    anchor = s.index("\nstations\n")
    row = "    actor kind=SKY_LIVES_DUGTRIO facing=WEST x=22 y=16.5 script=ch3_stand script2=g13_talk_um0801   # EoS NPC_DAGUTORIO (um0801)"
    return s[:anchor] + "\n" + "\n".join([script, "", "actors g13_s19_lives", row, "end", ""]) + s[anchor:]


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    S.splice("ch7", SCNS, "chapter 7")
    s = OUT.read_text()
    if TODO in s:
        s = s.replace(TODO, chatot_question())
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    s = cafe(s, rom, talk)
    s = bluff(s, talk)
    lines = s.split("\n")
    for k, ln in enumerate(lines):
        m = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if m:
            lines[k] = f"    DEBUGINFO line={k + 1}" + (m.group(1) or "")
    OUT.write_text("\n".join(lines))
    print(f"{OUT}: TODO left {s.count('TODO eos')}")
    subprocess.run([sys.executable, str(ROOT / "tools/event_editor/scenes.py"), "check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
