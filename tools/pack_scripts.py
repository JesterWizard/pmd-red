#!/usr/bin/env python3
"""Sky build: store every ground script as u16 indexes into one table of the
distinct commands (include/structs/str_ground_script.h, SCMD()).

    tools/pack_scripts.py --table OUT_table.s UNIT.sraw...

Each UNIT.sraw is cc1's assembly of a unit that defines ScriptCommand arrays
(its preprocessed source, UNIT.i, names them). For each, UNIT.s is written
beside it: every script array becomes `.short` indexes, one per 16-byte
command, so a pointer into a script (`script + 16n`) becomes `script + 2n`.
The distinct commands go to OUT_table.s as gScriptCommandTable; the strings
and tables they point at keep their place, reached through global aliases.

The units must be compiled with -fno-section-anchors.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

LABEL = re.compile(r"^([A-Za-z_.$][\w.$]*):\s*$")
SIZE = re.compile(r"^\s*\.size\s+([A-Za-z_.$][\w.$]*),\s*(\d+)\s*$")
GLOBAL = re.compile(r"^\s*\.(?:global|globl|weak)\s+([A-Za-z_.$][\w.$]*)")
DATA = re.compile(r"^\s*\.(byte|short|2byte|hword|word|4byte|space|zero|skip)\s+(.+?)\s*$")
SECTION = re.compile(r"^\s*\.(section\s+([^,\s]+)|text\b|data\b|bss\b)")
ASCII = re.compile(r'^\s*\.(ascii|asciz)\s+(".*")\s*$')
EXPR = re.compile(r"^([A-Za-z_.$][\w.$]*)(?:\s*\+\s*(\d+))?$")
ARRAY = re.compile(r"ScriptCommand\s+(\w+)\s*\[\s*\w*\s*\]\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?=")
WIDTH = {"byte": 1, "short": 2, "2byte": 2, "hword": 2, "word": 4, "4byte": 4}
COMMAND = 16


class Unit:
    def __init__(self, path: Path):
        self.path = path
        self.name = path.stem
        self.lines = path.read_text().split("\n")
        if any(".LANCHOR" in line for line in self.lines):
            sys.exit(f"{path}: section anchors (compile with -fno-section-anchors)")
        src = path.with_suffix(".i").read_text(errors="replace")
        declared = set(ARRAY.findall(src))
        self.globals = {m[1] for line in self.lines if (m := GLOBAL.match(line))}
        self.sizes, self.labels, self.strings = {}, {}, {}
        section, string_label = "", None
        for i, line in enumerate(self.lines):
            if m := SECTION.match(line):
                section = m[2] or m[1]
            if m := SIZE.match(line):
                self.sizes[m[1]] = int(m[2])
            if m := LABEL.match(line):
                self.labels[m[1]] = i
                string_label = m[1] if ".str" in section else None
                continue
            if string_label:
                if m := ASCII.match(line):
                    self.strings[string_label] = self.strings.get(string_label, "") + m[1] + m[2]
                else:
                    string_label = None
        # a function's static array is emitted as name.N
        self.scripts = {l for l in self.labels if l in declared or re.sub(r"\.\d+$", "", l) in declared}
        self.aliases = {}  # local label -> global alias


def number(text: str):
    try:
        return int(text, 0)
    except ValueError:
        return None


def commands(unit: Unit, name: str):
    """(first data line, line after the last, [[word0, word1, word2, word3]]):
    a word is an int or a symbol expression."""
    size = unit.sizes.get(name)
    if size is None or size % COMMAND:
        sys.exit(f"{unit.path}: {name}: size {size}")
    start = i = unit.labels[name] + 1
    cells = []  # per byte: an int, or (expr,) for a symbol word's first byte
    while len(cells) < size:
        m = DATA.match(unit.lines[i])
        if not m:
            sys.exit(f"{unit.path}:{i + 1}: {name}: unexpected {unit.lines[i]!r}")
        kind, arg = m[1], m[2]
        if kind in ("space", "zero", "skip"):
            count, _, fill = arg.partition(",")
            cells += [int(fill or "0", 0) & 0xFF] * int(count, 0)
        else:
            width = WIDTH[kind]
            for item in arg.split(","):
                value = number(item.strip())
                if value is not None:
                    cells += list((value & (1 << 8 * width) - 1).to_bytes(width, "little"))
                elif width == 4 and len(cells) % 4 == 0:
                    cells += [(item.strip(),), None, None, None]
                else:
                    sys.exit(f"{unit.path}:{i + 1}: {name}: {arg!r}")
        i += 1
    if len(cells) != size:
        sys.exit(f"{unit.path}: {name}: data runs past its size")
    records = []
    for at in range(0, size, COMMAND):
        words = []
        for w in range(at, at + COMMAND, 4):
            quad = cells[w:w + 4]
            if isinstance(quad[0], tuple):
                words.append(quad[0][0])
            elif all(isinstance(b, int) for b in quad):
                words.append(int.from_bytes(bytes(quad), "little"))
            else:
                sys.exit(f"{unit.path}: {name}: a symbol across words")
        records.append(words)
    return start, i, records


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--table", type=Path, required=True)
    ap.add_argument("units", type=Path, nargs="+")
    args = ap.parse_args()

    units = [Unit(p) for p in sorted(args.units)]
    exported = {s for u in units for s in u.scripts if s in u.globals}
    table: dict[tuple, int] = {}
    strings: dict[str, str] = {}  # a string's text -> the alias of its first copy
    total = 0

    for unit in units:
        def rescale(expr: str) -> str:
            """A pointer into a script, in bytes of the packed script."""
            m = EXPR.match(expr)
            if not m or not m[2] or not (m[1] in unit.scripts or m[1] in exported):
                return expr
            offset = int(m[2])
            if offset % COMMAND:
                sys.exit(f"{unit.path}: {expr}: not on a command")
            return f"{m[1]}+{offset // COMMAND * 2}"

        def shared(expr: str) -> str:
            """The same pointer, written so the table can name it."""
            expr = rescale(expr)
            m = EXPR.match(expr)
            if not m:
                sys.exit(f"{unit.path}: {expr}: not a symbol")
            label, offset = m[1], m[2]
            if label not in unit.labels or label in unit.globals:
                return expr
            # identical strings share one alias (and so one table entry)
            key = unit.strings.get(label)
            alias = unit.aliases.get(label)
            if alias is None:
                if key is not None and key in strings:
                    alias = strings[key]
                else:
                    alias = f"__scp{units.index(unit)}_{label.lstrip('.').replace('.', '_').replace('$', '_')}"
                    unit.aliases[label] = alias
                    if key is not None:
                        strings[key] = alias
            return alias + (f"+{offset}" if offset else "")

        replaced = {}  # first data line -> (end line, new lines)
        for name in unit.scripts:
            start, end, records = commands(unit, name)
            indexes = []
            for words in records:
                key = tuple(shared(w) if isinstance(w, str) else w for w in words)
                indexes.append(table.setdefault(key, len(table)))
            total += len(records)
            new = [f"\t.short\t{', '.join(map(str, indexes[i:i + 16]))}" for i in range(0, len(indexes), 16)]
            # what follows was aligned by the 16-byte commands
            new.append("\t.align\t2, 0")
            replaced[start] = (end, new)

        out, i = [], 0
        while i < len(unit.lines):
            if i in replaced:
                i, new = replaced[i]
                out += new
                continue
            line = unit.lines[i]
            if (m := SIZE.match(line)) and m[1] in unit.scripts:
                line = f"\t.size\t{m[1]}, {int(m[2]) // COMMAND * 2}"
            elif (m := LABEL.match(line)) and m[1] in unit.scripts:
                out.append("\t.align\t1, 0")
            elif m := DATA.match(line):
                items = [a.strip() for a in m[2].split(",")]
                moved = [a if number(a) is not None else rescale(a) for a in items]
                if moved != items:
                    line = f"\t.{m[1]}\t{', '.join(moved)}"
            out.append(line)
            i += 1
        for label, alias in unit.aliases.items():
            out += [f"\t.global\t{alias}", f"\t.set\t{alias}, {label}"]
        unit.path.with_suffix(".s").write_text("\n".join(out) + "\n")

    if len(table) > 0x10000:
        sys.exit(f"{len(table)} distinct script commands: more than a u16 index reaches")
    lines = ["\t.section\t.rodata", "\t.align\t2, 0", "\t.global\tgScriptCommandTable",
             "\t.type\tgScriptCommandTable, %object", f"\t.size\tgScriptCommandTable, {len(table) * COMMAND}",
             "gScriptCommandTable:"]
    lines += ["\t.word\t" + ", ".join(str(w) for w in key) for key in table]
    args.table.write_text("\n".join(lines) + "\n")
    print(f"pack_scripts: {total} commands, {len(table)} distinct: "
          f"{total * COMMAND} -> {total * 2 + len(table) * COMMAND} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
