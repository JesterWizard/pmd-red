#!/usr/bin/env python3
"""Add chapter 5's free-roam townsfolk to chapter 3's station file.

    python3 tools/event_editor/ch3/free_roam.py EOS.nds    # events/sky/draft/ch3/free_roam.scene
    python3 tools/event_editor/ch5/free_roam_splice.py

The free roam (gs181's map groups, events/sky/scenes/sky_d02p02_scenes.scene)
has work the generator does not make again (Sharpedo Bluff, the crew
quarters' rooms), so chapter 5's set (EoS's um05 sector 7, from (6, 0):
free_roam.py's CH5) is copied from the generator's draft into it rather than
the file being generated anew. For each map group with a CH5 set in the draft:

  * its station script gets JUMPIF_SCENE_EQ lines for (6, 0)-(6, 6) and a
    label selecting the new sector's actors;
  * the group's `sectors` block gets that sector, `actors gN_sK_lives` its
    townsfolk (the draft's rows), and the talk scripts they use
    (gN_talk_um05NN) are added.

Then every DEBUGINFO gets its own line number and the names are checked
(scenes.py check --names). Running it again does nothing (a group that already
has its ch5 jumps is left alone).
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
DRAFT = ROOT / "events/sky/draft/ch3/free_roam.scene"
OUT = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
SCENES = [sys.executable, str(ROOT / "tools/event_editor/scenes.py")]
CH5 = [(6, n) for n in range(7)]


def block(text, header):
    """(start, end) of the block that starts with the line `header` and ends with `end`."""
    a = text.index(header + "\n")
    b = text.index("\nend\n", a) + len("\nend\n")
    return a, b


def renumber(script):
    """The draft's labels (900 and up, the station builder's step) as 0, 1, ... (a label is a byte)."""
    found = sorted({int(n) for n in re.findall(r"^  LABEL (\d+)\b", script, re.M)})
    remap = {n: i for i, n in enumerate(found)}

    def sub_line(line):
        m = re.match(r"^(  LABEL |    JUMP_LABEL )(\d+)(.*)$", line)
        if m and int(m.group(2)) in remap:
            return f"{m.group(1)}{remap[int(m.group(2))]}{m.group(3)}"
        m = re.match(r"^(    (?:JUMPIF\w*|COND\w*|CHOICE)\b.*?)(\b\d+\b)(\s*(?:#.*)?)$", line)
        if m and "label=" not in line and int(m.group(2)) in remap:
            return f"{m.group(1)}{remap[int(m.group(2))]}{m.group(3)}"
        m = re.match(r"^(.*\blabel=)(\d+)(.*)$", line)
        if m and int(m.group(2)) in remap:
            return f"{m.group(1)}{remap[int(m.group(2))]}{m.group(3)}"
        return line
    return "\n".join(sub_line(l) for l in script.split("\n"))


def main():
    splice("ch5", CH5, "chapter 5")


def splice(tag, scns, what):
    """Copy the draft's set `tag` (scenarios scns) into the station file (see above)."""
    draft = DRAFT.read_text()
    out = OUT.read_text()
    added = []
    for m in re.finditer(r"^script g(\d+)_s0_station ", draft, re.M):
        g = int(m.group(1))
        a, b = block(draft, draft[m.start():draft.index("\n", m.start())])
        station = draft[a:b]
        sel = re.search(rf"SELECT_LIVES group=-1 sector=(\d+)   # {tag}: who is there", station)
        if not sel:
            continue
        lives_hdr = f"actors g{g}_s{sel.group(1)}_lives"
        la, lb = block(draft, lives_hdr)
        rows = draft[la:lb].split("\n")[1:-2]

        hdr_m = re.search(rf"^script g{g}_s0_station .*$", out, re.M)
        if not hdr_m:
            print(f"g{g}: no station script in {OUT.name}: skipped", file=sys.stderr)
            continue
        oa, ob = block(out, hdr_m.group(0))
        ostation = out[oa:ob]
        if f"# {tag}" in ostation:
            continue
        jumps = list(re.finditer(r"^    JUMPIF_SCENE_EQ SCENARIO_MAIN \d+ \d+ \d+   # .*$", ostation, re.M))
        if not jumps:
            print(f"g{g}: no scenario jumps: skipped", file=sys.stderr)
            continue
        after = re.match(r"\n    JUMP_LABEL (\d+)\n", ostation[jumps[-1].end():])
        done_label = int(after.group(1))
        new_label = max(int(x) for x in re.findall(r"LABEL (\d+)", ostation)) + 1
        sa, sb = block(out, f"sectors g{g}")
        sector = out[sa:sb].count("\n    sector")
        jl = "".join(f"\n    JUMPIF_SCENE_EQ SCENARIO_MAIN {x} {y} {new_label}   # {tag} ({what})" for x, y in scns)
        ostation = (ostation[:jumps[-1].end()] + jl + ostation[jumps[-1].end():])
        tail = f"  LABEL {done_label}\n"
        i = ostation.index(tail)
        ostation = (ostation[:i] + f"  LABEL {new_label}\n    SELECT_LIVES group=-1 sector={sector}   # {tag}: who is there\n"
                    f"    JUMP_LABEL {done_label}\n" + ostation[i:])
        out = out[:oa] + ostation + out[ob:]
        # the sector and its actors
        sa, sb = block(out, f"sectors g{g}")
        out = out[:sb - len("end\n")] + f"    sector actors=g{g}_s{sector}_lives\n" + out[sb - len("end\n"):]
        talks = sorted(set(re.findall(r"script2=(g\d+_talk_\w+)", "\n".join(rows))))
        new = [f"actors g{g}_s{sector}_lives"] + rows + ["end", ""]
        for t in talks:
            if f"\nscript {t} " in out:
                continue
            ta, tb = block(draft, re.search(rf"^script {t} .*$", draft, re.M).group(0))
            new = [renumber(draft[ta:tb])] + new
        anchor = out.index("\nstations\n")
        out = out[:anchor] + "\n" + "\n".join(new) + out[anchor:]
        added.append(f"{tag} g{g}: sector {sector}, {len(rows)} townsfolk, {len(talks)} talk scripts")
    lines = out.split("\n")
    for i, ln in enumerate(lines):
        mm = re.fullmatch(r"    DEBUGINFO(?: line=\d+)?(\s*#.*)?", ln)
        if mm:
            lines[i] = f"    DEBUGINFO line={i + 1}" + (mm.group(1) or "")
    OUT.write_text("\n".join(lines))
    print("\n".join(added) or "nothing to add")
    subprocess.run(SCENES + ["check", "--names", str(OUT)], check=True)


if __name__ == "__main__":
    main()
