#!/usr/bin/env python3
"""Check the sky ROM's packed ground scripts (tools/pack_scripts.py) against
cc1's own output: every command of every ScriptCommand array, read back from
the ROM through gScriptCommandTable, must be the command the compiler made,
its pointer leading to the same string, table or script.

    tools/check_script_pack.py [--rom pmd_red.gba] [--build build/pmd_red]

It reads the units' .sraw (assembled again here), their packed .o, the link
map and the ELF; nothing of the packer's own parsing.
"""
from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CROSS = "arm-none-eabi-"
ARRAY = re.compile(r"ScriptCommand\s+(\w+)\s*\[\s*\w*\s*\]\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?=")


def run(*args: str) -> str:
    return subprocess.run(args, check=True, capture_output=True, text=True).stdout


class Obj:
    """An ARM object's symbols, relocations and section bytes."""

    def __init__(self, path: Path, tmp: Path):
        self.symbols = {}  # name -> (section, value, size, is_local)
        for line in run(CROSS + "objdump", "-t", str(path)).split("\n"):
            m = re.match(r"([0-9a-f]{8}) (.{7}) (\S+)\t([0-9a-f]{8}) (?:\.hidden )?(\S+)$", line)
            if m:
                self.symbols[m[5]] = (m[3], int(m[1], 16), int(m[4], 16), "g" not in m[2])
        self.relocs, section = {}, None
        for line in run(CROSS + "objdump", "-r", str(path)).split("\n"):
            if m := re.match(r"RELOCATION RECORDS FOR \[(\S+)\]", line):
                section = m[1]
            elif m := re.match(r"([0-9a-f]{8}) R_ARM_ABS32\s+(\S+)$", line):
                self.relocs[section, int(m[1], 16)] = m[2]
        self.path, self.tmp, self.data = path, tmp, {}

    def section(self, name: str) -> bytes:
        if name not in self.data:
            out = self.tmp / "section.bin"
            out.write_bytes(b"")
            run(CROSS + "objcopy", "--dump-section", f"{name}={out}", str(self.path), str(self.tmp / "copy.o"))
            self.data[name] = out.read_bytes()
        return self.data[name]


def cstring(data: bytes, at: int) -> bytes:
    return data[at:data.index(0, at)]


def check(rom_path: Path, build: Path) -> tuple[int, int]:
    """(commands compared, script arrays). Exits on the first difference."""
    rom = rom_path.read_bytes()
    elf = rom_path.with_suffix(".elf")
    globals_ = {p[2]: int(p[0], 16) for line in run(CROSS + "nm", str(elf)).split("\n")
                if len(p := line.split()) == 3 and p[1].isupper()}
    table = globals_["gScriptCommandTable"] - 0x08000000
    link_map = rom_path.with_suffix(".map").read_text()
    bases = {m[2]: int(m[1], 16) for m in
             re.finditer(r"^ \.rodata\s+0x0*([0-9a-f]+)\s+0x[0-9a-f]+ (\S+\.o)$", link_map, re.M)}
    total = arrays = 0

    with tempfile.TemporaryDirectory() as tmpdir:
        tmp = Path(tmpdir)
        units = sorted((build / "src").glob("*.sraw"))
        if not units:
            sys.exit(f"{build}: no packed units")
        raws, packed = {}, {}
        for unit in units:
            obj = tmp / f"{unit.stem}.raw.o"
            run(CROSS + "as", "-mcpu=arm7tdmi", "-mthumb-interwork", "-o", str(obj), str(unit))
            raws[unit.stem] = Obj(obj, tmp)
            packed[unit.stem] = Obj(unit.with_suffix(".o"), tmp)
        # a script any unit exports, to tell a pointer into one
        script_names = {}
        for stem, raw in raws.items():
            declared = set(ARRAY.findall((build / "src" / f"{stem}.i").read_text(errors="replace")))
            script_names[stem] = {s for s in raw.symbols if re.sub(r"\.\d+$", "", s) in declared}
        exported = {s for stem, names in script_names.items() for s in names if not raws[stem].symbols[s][3]}

        for stem, raw in raws.items():
            if not script_names[stem]:
                continue
            base = bases[f"src/{stem}.o"]
            new = packed[stem]
            for name in sorted(script_names[stem]):
                _, value, size, _ = raw.symbols[name]
                _, new_value, new_size, _ = new.symbols[name]
                if new_size * 8 != size:
                    sys.exit(f"{stem}: {name}: {size} bytes packed into {new_size}")
                data = raw.section(".rodata")
                arrays += 1
                for k in range(size // 16):
                    total += 1
                    index = struct.unpack_from("<H", rom, base + new_value + 2 * k - 0x08000000)[0]
                    got = struct.unpack_from("<4I", rom, table + 16 * index)
                    want = struct.unpack_from("<4I", data, value + 16 * k)
                    for w in range(4):
                        target = raw.relocs.get((".rodata", value + 16 * k + 4 * w))
                        if target is None:
                            ok = got[w] == want[w]
                        else:
                            if target in raw.symbols and not target.startswith(".rodata"):
                                section, offset, _, local = raw.symbols[target]
                                offset += want[w]
                            else:
                                section, offset, local = target, want[w], True
                            if section.startswith(".rodata.str"):
                                text = cstring(raw.section(section), offset)
                                ok = cstring(rom, got[w] - 0x08000000) == text
                            else:
                                # the symbol at or before the offset, then the same place in it
                                inside = [(v, s) for s, (sec, v, n, _) in raw.symbols.items()
                                          if sec == section and v <= offset < v + max(n, 1)
                                          and not s.startswith((".", "$"))]
                                if section == "*UND*" or not local and target not in raw.symbols:
                                    ok = False
                                elif not inside:
                                    ok = got[w] == globals_.get(target, -1) + want[w]
                                else:
                                    v, symbol = max(inside)
                                    delta = offset - v
                                    if symbol in script_names[stem] or symbol in exported:
                                        delta //= 8
                                    _, at, _, is_local = new.symbols[symbol]
                                    ok = got[w] == (base + at if is_local else globals_[symbol]) + delta
                            if raw.symbols.get(target, ("",))[0] == "*UND*":
                                delta = want[w] // 8 if target in exported else want[w]
                                ok = got[w] == globals_[target] + delta
                        if not ok:
                            sys.exit(f"{stem}: {name}: command {k}, word {w}: ROM {got[w]:#x}, "
                                     f"compiler {want[w]:#x} {target or ''}")
    return total, arrays


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--rom", type=Path, default=ROOT / "pmd_red.gba")
    ap.add_argument("--build", type=Path, default=ROOT / "build" / "pmd_red")
    args = ap.parse_args()
    total, arrays = check(args.rom, args.build)
    print(f"script pack OK: {total} commands of {arrays} scripts match the compiler's")
    return 0


if __name__ == "__main__":
    sys.exit(main())
