#!/usr/bin/env python3
"""Regenerate the free roam's always-present talk scripts in gs181 (the signs, the
shopkeepers and their counters, the beds) for every scenario free_roam.py's SCN lists.

    python3 tools/event_editor/ch3/refresh_talk.py EOS.nds

Chapter 3's free roam made these scripts when SCN stopped at (5, 8); the later
chapters' splices (ch5 .. ch12 free_roam_splice.py) add their sets' NPCs but keep
sector 1, so from (6, 0) on the Kecleon brothers, the boards, Croagunk and the
others fell through to END_TALK (DEC-149: no shop in chapter 6). This rewrites
each of those scripts in events/sky/scenes/sky_d02p02_scenes.scene in place
(the line `script NAME ...` up to its `end`), and adds the scripts of
free_roam.LATE_NPCS if they are missing. Running it again changes nothing.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
import free_roam as F  # noqa: E402
import eos_import as E  # noqa: E402
sys.path.insert(0, str(HERE.parent / "ch5"))
from free_roam_splice import renumber  # noqa: E402  (labels are bytes: 900.. as 0..)

SCENE = F.ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"


def wanted():
    """(script name, level, EoS script, npc, counter) of every sector-1 talk script."""
    out = []
    for m in F.MAPS:
        g = m["group"]
        for (_x, _y, _w, _h, lv, sc) in m.get("signs", []):
            out.append((f"g{g}_sign_{sc}", lv, sc, None, False))
        for (eos, _x, _y, _f, src) in m.get("always", []):
            if src:
                out.append((f"g{g}_talk_{src[1]}", src[0], src[1], eos, False))
                if eos in F.COUNTERS:
                    out.append((f"g{g}_counter_{src[1]}", src[0], src[1], eos, True))
        for link, evs in m.get("link_events", {}).items():
            for (_x, _y, _w, _h, lv, sc) in evs:
                out.append((f"g{g}_ev_{sc}", lv, sc, None, False))
    for (g, _sec, _scn, eos, _x, _y, _f, (lv, sc)) in F.LATE_NPCS:
        out.append((f"g{g}_talk_{sc}", lv, sc, eos, False))
        if eos in F.COUNTERS:
            out.append((f"g{g}_counter_{sc}", lv, sc, eos, True))
    return out


def block(lines, head):
    """(start, end) of the block whose first line starts with head, or None."""
    start = next((i for i, ln in enumerate(lines) if ln.startswith(head)), None)
    if start is None:
        return None
    return start, next(i for i in range(start, len(lines)) if lines[i] == "end")


def late_npcs(lines):
    """LATE_NPCS: each one's sector (actors, its counter) and the map's enter script's
    scenario check. Returns how many places changed."""
    n = 0
    for (g, sec, (a, b), eos, x, y, f, (lv, sc)) in F.LATE_NPCS:
        npc, kind = E.ACTORS[eos]
        stand = "ch3_stand_front" if eos in F.FRONT else "ch3_stand"
        acts = [f"actors g{g}_s{sec}_lives",
                f"    actor kind={kind} facing={f} x={x} y={y} script={stand} script2=g{g}_talk_{sc}   # EoS {eos} (from ({a}, {b}))",
                "end"]
        objs = []
        if eos in F.COUNTERS:
            dy, w = F.COUNTERS[eos]
            objs = [f"objects g{g}_s{sec}_objs",
                    f"    object kind=15 w={w} h=1 x={x} y={y + dy} script2=g{g}_counter_{sc}   # {eos}'s counter",
                    "end"]
        for blk in (acts, objs):
            if not blk:
                continue
            hit = block(lines, blk[0])
            if hit is None:
                at = block(lines, f"sectors g{g}")[0]
                lines[at:at] = blk + [""]
                n += 1
            elif lines[hit[0]:hit[1] + 1] != blk:
                lines[hit[0]:hit[1] + 1] = blk
                n += 1
        # the sector
        s, e = block(lines, f"sectors g{g}")
        rows = lines[s + 1:e]
        want = f"    sector actors=g{g}_s{sec}_lives" + (f" objects=g{g}_s{sec}_objs" if objs else "")
        while len(rows) <= sec:
            rows.append("    sector")
        if rows[sec] != want:
            rows[sec] = want
            lines[s + 1:e] = rows
            n += 1
        # the enter script: from (a, b) on
        s, e = block(lines, f"script g{g}_s0_station ")
        tag = f"# EoS {eos}: from ({a}, {b})"
        if not any(tag in ln for ln in lines[s:e]):
            at = next(i for i in range(s, e) if lines[i].startswith("    SELECT_ENTITIES group=-1 sector=1 "))
            lab = 80 + sec
            lines[at + 1:at + 1] = [f"    JUMPIF_SCENE_LT SCENARIO_MAIN {a} {b} {lab}   {tag}",
                                    f"    SELECT_ENTITIES group=-1 sector={sec}   # {npc.title()} (enter00's layer 99)",
                                    f"  LABEL {lab}"]
            n += 1
    return n


def assembly_counters(lines):
    """Chimecho stands behind the Assembly's counter on guild B1F (EoS talks across it,
    the GBA's talk reaches the next tile only): each B1F sector that has her there gets
    an invisible object on the counter with her talk script (DEC-166). Returns how
    many sectors changed."""
    g, (cx, cy), (dy, w, h) = 2, ("65", "29.5"), (1.5, 3, 2)
    n = 0
    s, e = block(lines, f"sectors g{g}")
    todo = []
    for sec in range(s + 1, e):
        m = re.match(rf"    sector actors=(g{g}_s(\d+)_lives)( objects=\S+)?$", lines[sec])
        if not m:
            continue
        a = block(lines, f"actors {m.group(1)}")
        for ln in lines[a[0]:a[1]]:
            t = re.search(rf"kind=SKY_LIVES_CHIMECHO .*x={cx} y={cy} .*script2=(\S+)", ln)
            if t:
                todo.append((m.group(2), t.group(1)))
    for num, talk in todo:
        name = f"g{g}_s{num}_objs"
        objs = [f"objects {name}",
                f"    object kind=15 w={w} h={h} x={cx} y={float(cy) + dy:g} script2={talk}   # Chimecho's counter: the Assembly",
                "end"]
        hit = block(lines, objs[0])
        if hit is None:
            s, e = block(lines, f"sectors g{g}")
            at = next(i for i in range(s, e) if lines[i] == f"    sector actors=g{g}_s{num}_lives")
            lines[at] += f" objects={name}"
            lines[s:s] = objs + [""]
            n += 1
        elif lines[hit[0]:hit[1] + 1] != objs:
            lines[hit[0]:hit[1] + 1] = objs
            n += 1
    # the station selects these sectors' lives only: their objects too
    s, e = block(lines, f"script g{g}_s0_station ")
    for num, _talk in todo:
        for i in range(s, e):
            if lines[i].startswith(f"    SELECT_LIVES group=-1 sector={num} "):
                lines[i] = lines[i].replace("SELECT_LIVES", "SELECT_ENTITIES", 1)
                n += 1
    return n


def cafe_counters(lines):
    """Spinda, Wynaut and Wobbuffet stand behind the café's counters (EoS talks across
    them): invisible objects on the counters take the talk, and the station selects
    sector 1's objects too. Returns how many places changed."""
    g, n = 17, 0
    objs = ["objects g17_s1_objs",
            "    object kind=15 w=5 h=2 x=32 y=21 script2=g17_talk_enter06   # Spinda's counter: the Juice Bar",
            "    object kind=15 w=3 h=2 x=54 y=21 script2=g17_talk_enter04   # Wynaut's counter: the Recycle Shop",
            "    object kind=15 w=3 h=2 x=57 y=21 script2=g17_talk_enter05   # Wobbuffet's counter",
            "end"]
    hit = block(lines, objs[0])
    if hit is None:
        at = block(lines, f"sectors g{g}")[0]
        lines[at:at] = objs + [""]
        n += 1
    elif lines[hit[0]:hit[1] + 1] != objs:
        lines[hit[0]:hit[1] + 1] = objs
        n += 1
    s, e = block(lines, f"sectors g{g}")
    for i in range(s, e):
        if lines[i] == f"    sector actors=g{g}_s1_lives":
            lines[i] += f" objects=g{g}_s1_objs"
            n += 1
    s, e = block(lines, f"script g{g}_s0_station ")
    for i in range(s, e):
        if lines[i].startswith("    SELECT_LIVES group=-1 sector=1 "):
            lines[i] = lines[i].replace("SELECT_LIVES", "SELECT_ENTITIES", 1)
            n += 1
    return n


def cafe_spring_talk(lines, talk):
    """Spinda's Café's and the Hot Spring's talk scripts (g17, g18: ch6b/cafe_spring.py
    made them when SCN stopped at (9, 1), so from (12, 0) on Spinda and his staff
    said nothing: DEC-171), with Red's Juice Bar and Recycle Shop for EoS's."""
    sys.path.insert(0, str(HERE.parent / "ch6b"))
    import cafe_spring as C  # noqa: E402
    n = 0
    heads = [(i, m) for i, ln in enumerate(lines)
             for m in [re.match(r"script (g1[78]_talk_(\w+))   # EoS (P0\dP0\dA) (\w+)(?: \((\w+)\))?$", ln)] if m]
    for _i, m in heads:
        sname, level, src, npc = m.group(1), m.group(3), m.group(4), m.group(5)
        new = C.talk_script(talk, sname, level, src, npc).split("\n")
        start = next(i for i, ln in enumerate(lines) if ln.startswith(f"script {sname} "))
        end = next(i for i in range(start, len(lines)) if lines[i] == "end")
        new[0] = lines[start]
        if lines[start:end + 1] != new:
            lines[start:end + 1] = new
            n += 1
    return n


def main() -> int:
    rom = E.Rom(sys.argv[1])
    talk = F.Talk(rom)
    lines = SCENE.read_text().split("\n")
    changed = added = 0
    for sname, lv, sc, npc, counter in wanted():
        new = renumber("\n".join(talk.script(sname, lv, sc, npc, counter))).split("\n")
        start = next((i for i, ln in enumerate(lines) if re.match(rf"script {sname}\b", ln)), None)
        if start is None:
            # a new script: before the hub (g0_s0_station)
            at = next(i for i, ln in enumerate(lines) if ln.startswith("script g0_s0_station"))
            lines[at:at] = new + [""]
            added += 1
            continue
        end = next(i for i in range(start, len(lines)) if lines[i] == "end")
        head = lines[start]
        # keep the existing header (a GETOUT control= on the beds' event)
        new[0] = head
        if lines[start:end + 1] != new:
            lines[start:end + 1] = new
            changed += 1
    changed += late_npcs(lines)
    changed += assembly_counters(lines)
    changed += cafe_spring_talk(lines, talk)
    changed += cafe_counters(lines)
    SCENE.write_text("\n".join(lines))
    if talk.todo:
        print("TODO in talk scripts:\n  " + "\n  ".join(talk.todo), file=sys.stderr)
    print(f"{SCENE.relative_to(F.ROOT)}: {changed} scripts rewritten, {added} added")
    return 0


if __name__ == "__main__":
    sys.exit(main())
