#!/usr/bin/env python3
# usage: python3 -I eos_ch4_patch.py baserom.nds /tmp/.../eos_ch4.nds   (US EoS; output must stay out of git)
# Patch EoS (US) unionall.ssb so that New Game jumps to chapter 4 (scenario [5,0]).
import ndspy.rom, struct, sys
from skytemple_files.common.util import get_ppmdu_config_for_rom
from skytemple_files.script.ssb.handler import SsbHandler
src, dst = sys.argv[1], sys.argv[2]
rom = ndspy.rom.NintendoDSRom.fromFile(src)
cfg = get_ppmdu_config_for_rom(rom)
path = 'SCRIPT/COMMON/unionall.ssb'
raw = bytearray(rom.getFileByName(path))
ssb = SsbHandler.deserialize(bytes(raw), cfg)
coros = cfg.script_data.common_routine_info__by_name
levels = cfg.script_data.level_list__by_name
ops = ssb.routine_ops[coros['EVENT_DIVIDE_FIRST'].id]
# find the [2,0] sub-case: flag_SetScenario(3,2,1); CallCommon(INIT); main_SetGround(D01P11A); JumpCommon(M01_01_02)
for k, op in enumerate(ops):
    if op.op_code.name == 'flag_SetScenario' and list(op.params[1:]) == [2, 1]:
        break
else:
    sys.exit('pattern not found')
seq = ops[k:k+4]
assert [o.op_code.name for o in seq] == ['flag_SetScenario', 'CallCommon', 'main_SetGround', 'JumpCommon'], seq
HDR = 0x0c
def put(op, pidx, val):
    o = HDR + op.offset * 2 + 2 + pidx * 2
    old = struct.unpack_from('<H', raw, o)[0]
    struct.pack_into('<H', raw, o, val)
    print(f'{op.op_code.name} param{pidx} @0x{o:x}: {old} -> {val}')
assert struct.unpack_from('<H', raw, HDR + seq[0].offset*2)[0] == seq[0].op_code.id
put(seq[0], 1, 5); put(seq[0], 2, 0)
put(seq[2], 0, levels['G01P01A'].id)          # harmless: same ground DIVIDE_INIT_FUNC sets
put(seq[3], 0, coros['EVENT_HA_KI'].id)
rom.setFileByName(path, bytes(raw))
rom.saveToFile(dst)
# verify
ssb2 = SsbHandler.deserialize(rom.getFileByName(path), cfg)
for op in ssb2.routine_ops[coros['EVENT_DIVIDE_FIRST'].id][k:k+4]:
    print(' ', op.op_code.name, op.params)
