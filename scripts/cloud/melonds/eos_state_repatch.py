#!/usr/bin/env python3
"""Move an EoS savestate from one boot patch to another, in RAM.

    python3 -I scripts/cloud/melonds/eos_state_repatch.py OLD.nds NEW.nds STATE_IN STATE_OUT

New Game's personality quiz needs the stylus held on the bow and a name typed
(scripts/cloud/compare/side_by_side.py --eos-tap passes the first; the
nickname needs START, A, UP, A), so it is slow to replay. By the end of the
quiz the game has already loaded SCRIPT/COMMON/unionall.ssb into RAM, so a
savestate taken there keeps the patch of the ROM it was made with
(eos_boot_patch.py). This tool diffs OLD's and NEW's unionall.ssb (two copies
patched by eos_boot_patch.py with different --scenario / --event), finds the
changed stretch in the state's main RAM and writes NEW's bytes there: one quiz
pass then serves every boot point. Run STATE_OUT with NEW.nds.

Needs build/tools/melonds_rpc (scripts/cloud/build_emulators.sh).
"""
import subprocess
import sys
from pathlib import Path

import ndspy.rom

ROOT = Path(__file__).resolve().parents[3]
TOOL = ROOT / "build" / "tools" / "melonds_rpc"
PATH = "SCRIPT/COMMON/unionall.ssb"
RAM, RAM_SIZE = 0x02000000, 0x400000
CONTEXT = 48  # bytes either side of the change that must match in RAM


def rpc(rom, lines):
    p = subprocess.run([str(TOOL), str(rom)], input="".join(l + "\n" for l in lines).encode(),
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, check=True)
    return p.stdout


def main(argv):
    if len(argv) != 4:
        sys.exit(__doc__)
    old_rom, new_rom, st_in, st_out = (Path(a).resolve() for a in argv)
    a = ndspy.rom.NintendoDSRom.fromFile(str(old_rom)).getFileByName(PATH)
    b = ndspy.rom.NintendoDSRom.fromFile(str(new_rom)).getFileByName(PATH)
    if len(a) != len(b):
        sys.exit("the two unionall.ssb differ in size: not two eos_boot_patch.py copies")
    diff = [i for i in range(len(a)) if a[i] != b[i]]
    if not diff:
        sys.exit("OLD and NEW have the same unionall.ssb: nothing to do")
    lo, hi = max(0, diff[0] - CONTEXT), min(len(a), diff[-1] + 1 + CONTEXT)
    needle = a[lo:hi]

    out = rpc(old_rom, [f"load {st_in}", f"read {RAM:#x} {RAM_SIZE}", "quit"])
    head = b"ok 0\n"
    if not out.startswith(head):
        sys.exit(f"melonds_rpc could not load {st_in}: {out[:80]!r}")
    body = out[len(head):]
    nl = body.index(b"\n")
    ram = body[nl + 1:nl + 1 + RAM_SIZE]
    hits = []
    k = ram.find(needle)
    while k >= 0:
        hits.append(k)
        k = ram.find(needle, k + 1)
    if not hits:
        sys.exit("OLD's unionall is not in this state's RAM (taken before the scripts loaded, or another OLD.nds?)")
    lines = [f"load {st_in}"]
    for h in hits:
        addr = RAM + h + (diff[0] - lo)
        lines.append(f"write {addr:#x} {b[diff[0]:diff[-1] + 1].hex()}")
    lines += [f"save {st_out}", "quit"]
    res = rpc(old_rom, lines).decode(errors="replace")
    if res.count("ok") < len(lines) - 1:
        sys.exit(f"melonds_rpc: {res!r}")
    print(f"{st_out}: {len(diff)} bytes of unionall.ssb rewritten at {len(hits)} place(s) "
          f"({', '.join(hex(RAM + h + diff[0] - lo) for h in hits)}); run it with {new_rom.name}")


if __name__ == "__main__":
    main(sys.argv[1:])
