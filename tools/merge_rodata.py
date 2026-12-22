#!/usr/bin/env python3
"""Make identical file-local constant tables in one compiled unit share a copy.

    tools/merge_rodata.py FILE.s      (rewrites cc1's output in place)

A table is merged only when all of this holds, so the ROM's bytes read through
any symbol stay what they were:

  - it is static (no .global) and in .rodata: it can only be read, and only
    this file names it;
  - its data directives, pointers included, are the same text as an earlier
    table's, under the same .align;
  - its size is at least MIN_BYTES.

The later label becomes `.set later, earlier`. The game pays nothing at run
time. Do not use it on a file whose code compares the addresses of two tables,
or reads past the end of one into the next (the effect tilemaps do the latter).

The file must be compiled with -fno-section-anchors: with anchors, code reaches
a table by its offset from another one.
"""
from __future__ import annotations

import re
import sys

MIN_BYTES = 16
DATA = re.compile(r"\s*\.(byte|short|2byte|hword|word|4byte|ascii|asciz|space|zero|skip)\b")
SIZE = re.compile(r"\s*\.size\s+([A-Za-z_][\w.$]*),\s*(\d+)\s*$")
ALIGN = re.compile(r"\s*\.(align|p2align|balign)\b(.*)$")
TYPE = re.compile(r"\s*\.type\s+([A-Za-z_][\w.$]*),\s*%object")
SECTION = re.compile(r"\s*\.(section\s+([^,\s]+)|text\b|data\b|bss\b)")


def merge(lines: list[str]) -> tuple[list[str], int, int]:
    """(new lines, tables merged, bytes saved)."""
    if any(".LANCHOR" in line for line in lines):
        raise SystemExit("section anchors present: compile with -fno-section-anchors")
    exported = {m[1] for line in lines if (m := re.match(r"\s*\.(?:global|globl|weak)\s+(\S+)", line))}
    out: list[str] = []
    seen: dict[tuple, str] = {}
    merged = saved = 0
    rodata, align, sizes = False, None, {}
    i = 0
    while i < len(lines):
        line = lines[i]
        if m := SECTION.match(line):
            rodata, align = bool(m[2]) and m[2].startswith(".rodata"), None
        elif m := ALIGN.match(line):
            align = m[1] + m[2].strip()
        elif m := SIZE.match(line):
            sizes[m[1]] = int(m[2])
        name = line[:-2] if line.endswith(":\n") else None
        if not (rodata and name in sizes):
            if not (TYPE.match(line) or SIZE.match(line) or ALIGN.match(line) or SECTION.match(line)):
                align = None  # an .align covers only the label right after it
            out.append(line)
            i += 1
            continue
        end = i + 1
        while end < len(lines) and DATA.match(lines[end]):
            end += 1
        body = tuple(lines[i + 1:end])
        key = (align, sizes[name], body)
        align = None
        if name not in exported and sizes[name] >= MIN_BYTES and body and key in seen:
            out.append(f"\t.set\t{name}, {seen[key]}\n")
            merged += 1
            saved += sizes[name]
        else:
            seen.setdefault(key, name)
            out += lines[i:end]
        i = end
    return out, merged, saved


def main(argv: list[str]) -> None:
    if len(argv) != 1:
        sys.exit(__doc__)
    with open(argv[0], encoding="utf-8", errors="surrogateescape") as f:
        lines = f.readlines()
    out, merged, saved = merge(lines)
    with open(argv[0], "w", encoding="utf-8", errors="surrogateescape") as f:
        f.writelines(out)
    print(f"{argv[0]}: {merged} duplicate tables shared, {saved:,} bytes")


if __name__ == "__main__":
    main(sys.argv[1:])
