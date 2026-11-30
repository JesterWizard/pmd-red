#!/usr/bin/env python3
"""Patch a copy of Explorers of Sky (US) so New Game starts at any point of the story.

    python3 -I scripts/cloud/melonds/eos_boot_patch.py IN.nds OUT.nds --scenario 5 0 --event EVENT_HA_KI
    python3 -I scripts/cloud/melonds/eos_boot_patch.py IN.nds OUT.nds --chapter 4      # = the line above
    python3 -I scripts/cloud/melonds/eos_boot_patch.py IN.nds OUT.nds --list EVENT_M05  # coroutine names

The general form of eos_ch4_patch.py. In SCRIPT/COMMON/unionall.ssb,
EVENT_DIVIDE_FIRST's case [2,0] (what New Game runs after the personality
quiz) is

    flag_SetScenario($SCENARIO_MAIN, 2, 1); CallCommon(DIVIDE_INIT_FUNC);
    main_SetGround(LEVEL_D01P11A); JumpCommon(EVENT_M01_01_02);

The patch rewrites four u16 parameters: the scenario becomes --scenario MAIN
SUB, the ground --ground (default G01P01A, the one DIVIDE_INIT_FUNC sets
anyway) and the jump --event (a coroutine of unionall, e.g. EVENT_HA_KI: the
morning in the crew room, which plays the chapter card of the scenario it
finds). Nothing else changes: the team, items and other flags are New Game's,
so a later chapter can find something it expects missing; check with the
debug menu's state or `side_by_side.py` (it reads $SCENARIO_MAIN).

Keep OUT outside the repository (it is a copy of the ROM). --chapter N picks
scenario (N+1, 0) and EVENT_HA_KI: the chapter's card, as eos_ch4_patch.py
does for chapter 4.
"""
import argparse
import struct
import sys

import ndspy.rom
from skytemple_files.common.util import get_ppmdu_config_for_rom
from skytemple_files.script.ssb.handler import SsbHandler

PATH = "SCRIPT/COMMON/unionall.ssb"
HDR = 0x0C


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("src")
    ap.add_argument("dst", nargs="?")
    ap.add_argument("--scenario", type=int, nargs=2, metavar=("MAIN", "SUB"))
    ap.add_argument("--event", help="unionall coroutine to jump to (default EVENT_HA_KI)")
    ap.add_argument("--ground", default="G01P01A", help="level for main_SetGround (default G01P01A)")
    ap.add_argument("--chapter", type=int, help="shorthand: --scenario N+1 0 --event EVENT_HA_KI")
    ap.add_argument("--list", metavar="PREFIX", help="print unionall's coroutine names starting with PREFIX and exit")
    a = ap.parse_args(argv)

    rom = ndspy.rom.NintendoDSRom.fromFile(a.src)
    cfg = get_ppmdu_config_for_rom(rom)
    coros = cfg.script_data.common_routine_info__by_name
    levels = cfg.script_data.level_list__by_name

    if a.list is not None:
        for name in sorted(coros):
            if name.startswith(a.list):
                print(name)
        return 0
    if a.chapter is not None:
        a.scenario = a.scenario or [a.chapter + 1, 0]
        a.event = a.event or "EVENT_HA_KI"
    if not a.dst or not a.scenario:
        ap.error("give OUT.nds and --scenario MAIN SUB (or --chapter N)")
    a.event = a.event or "EVENT_HA_KI"
    if a.event not in coros:
        sys.exit(f"{a.event}: no such coroutine in unionall (try --list EVENT_)")
    if a.ground not in levels:
        sys.exit(f"{a.ground}: no such level")

    raw = bytearray(rom.getFileByName(PATH))
    ssb = SsbHandler.deserialize(bytes(raw), cfg)
    ops = ssb.routine_ops[coros["EVENT_DIVIDE_FIRST"].id]
    for k, op in enumerate(ops):
        if op.op_code.name == "flag_SetScenario" and list(op.params[1:]) == [2, 1]:
            break
    else:
        sys.exit("pattern not found (is IN.nds already patched, or not EoS US?)")
    seq = ops[k:k + 4]
    if [o.op_code.name for o in seq] != ["flag_SetScenario", "CallCommon", "main_SetGround", "JumpCommon"]:
        sys.exit(f"unexpected code after the scenario: {[o.op_code.name for o in seq]}")
    assert struct.unpack_from("<H", raw, HDR + seq[0].offset * 2)[0] == seq[0].op_code.id

    def put(op, pidx, val):
        o = HDR + op.offset * 2 + 2 + pidx * 2
        old = struct.unpack_from("<H", raw, o)[0]
        struct.pack_into("<H", raw, o, val)
        print(f"{op.op_code.name} param{pidx} @0x{o:x}: {old} -> {val}")

    put(seq[0], 1, a.scenario[0])
    put(seq[0], 2, a.scenario[1])
    put(seq[2], 0, levels[a.ground].id)
    put(seq[3], 0, coros[a.event].id)
    rom.setFileByName(PATH, bytes(raw))
    rom.saveToFile(a.dst)

    ssb2 = SsbHandler.deserialize(rom.getFileByName(PATH), cfg)
    for op in ssb2.routine_ops[coros["EVENT_DIVIDE_FIRST"].id][k:k + 4]:
        print(" ", op.op_code.name, op.params)
    return 0


if __name__ == "__main__":
    sys.exit(main())
