"""The two emulators as the comparison tools see them.

GbaSide drives build/tools/mgba_rpc on pmd_red.gba; with the ROM's ELF it also
decodes the dialogue box, speaker, map and music (the sky regression suite's
GameInfo). EosSide drives build/tools/melonds_rpc on Explorers of Sky (US) and
decodes what pmdsky-debug's symbols give: the ground script running and the
global script variables ($SCENARIO_MAIN, ...).

Both speak the same line protocol (see the top of mgba_rpc.c / melonds_rpc.cpp).
"""

from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[3]
TOOLS = ROOT / "build" / "tools"
sys.path.insert(0, str(ROOT / "scripts" / "cloud" / "sky_regression"))

GBA_KEYS = {"A": 1, "B": 2, "SELECT": 4, "START": 8, "RIGHT": 16, "LEFT": 32,
            "UP": 64, "DOWN": 128, "R": 256, "L": 512}
DS_KEYS = dict(GBA_KEYS, X=1024, Y=2048)


def keymask(keys, table):
    """'A+B', ['A', 'B'], an int or None -> key mask."""
    if keys is None or keys == "" or keys == 0:
        return 0
    if isinstance(keys, int):
        return keys
    if isinstance(keys, str):
        keys = keys.split("+")
    m = 0
    for k in keys:
        m |= table[k.upper()]
    return m


class Rpc:
    """One emulator process (mgba_rpc or melonds_rpc)."""

    name = "?"
    keys = GBA_KEYS
    shape = (0, 0)  # fb rows, cols

    def __init__(self, tool, args):
        tool = Path(tool)
        if not tool.exists():
            raise SystemExit(f"{tool} is missing: run scripts/cloud/build_emulators.sh "
                             "(melonds_rpc) or make -C scripts/cloud (mgba_rpc)")
        self.p = subprocess.Popen([str(tool), *map(str, args)], stdin=subprocess.PIPE,
                                  stdout=subprocess.PIPE, bufsize=0)
        self.frame = 0

    def _cmd(self, line):
        self.p.stdin.write((line + "\n").encode())
        head = self.p.stdout.readline().decode().strip()
        if not head.startswith("ok"):
            raise RuntimeError(f"{self.name}: {line!r} -> {head!r}")
        return head[3:]

    def _data(self, line):
        n = int(self._cmd(line))
        out = bytearray()
        while len(out) < n:
            chunk = self.p.stdout.read(n - len(out))
            if not chunk:
                raise RuntimeError(f"{self.name}: short read")
            out += chunk
        return bytes(out)

    def run(self, n=1, keys=None):
        if n <= 0:
            return self.frame
        self.frame = int(self._cmd(f"run {n} {keymask(keys, self.keys)}"))
        return self.frame

    def press(self, keys, hold=4, after=4):
        self.run(hold, keys)
        self.run(after)

    def read(self, addr, n):
        return self._data(f"read {addr:#x} {n}")

    def u8(self, addr):
        return self.read(addr, 1)[0]

    def u16(self, addr):
        return struct.unpack("<H", self.read(addr, 2))[0]

    def u32(self, addr):
        return struct.unpack("<I", self.read(addr, 4))[0]

    def cstr(self, addr, limit=64):
        return self.read(addr, limit).split(b"\0", 1)[0].decode("latin-1")

    def fb(self):
        return np.frombuffer(self._data("fb"), np.uint8).reshape(*self.shape, 3)

    def save_state(self, path):
        self._cmd(f"save {path}")

    def load_state(self, path):
        self._cmd(f"load {path}")

    def close(self):
        try:
            self.p.stdin.write(b"quit\n")
            self.p.stdin.close()
        except (BrokenPipeError, OSError):
            pass
        try:
            self.p.wait(timeout=10)
        except subprocess.TimeoutExpired:
            self.p.kill()

    # What a keyframe records about the game (overridden per side).
    def info(self):
        return {}

    def waiting(self):
        """True/False when the game itself says whether it waits for a key press
        in a dialogue box; None when this side can't tell (pixels decide)."""
        return None


class GbaSide(Rpc):
    name = "gba"
    keys = GBA_KEYS
    shape = (160, 240)

    def __init__(self, rom, elf=None, tool=None):
        super().__init__(tool or TOOLS / "mgba_rpc", [rom])
        self.game = None
        if elf and Path(elf).exists():
            from game import GameInfo, load_symbols, PRINT_WAITING  # sky_regression
            self._waiting_states = PRINT_WAITING
            self.syms = load_symbols(elf)
            self.game = GameInfo(self, self.syms)

    def _frame(self):
        from emu import Frame  # sky_regression
        return Frame(self, self.syms, self.game, self.frame)

    def info(self):
        if not self.game:
            return {}
        f = self._frame()
        out = {"map": self.game.map_name(f) if self.game.map_id(f) is not None else None,
               "text": self.game.textbox_text(f), "speaker": self.game.speaker_name(f),
               "music": self.game.songs_desc(f)}
        try:
            out["scenario"] = "%d,%d" % self.game.scenario(f)
        except Exception:
            pass
        return out

    def waiting(self):
        if not self.game:
            return None
        return self.game.print_state(self._frame()) in self._waiting_states


# Explorers of Sky (US, "NA" in pmdsky-debug) addresses.
EOS_SCENE_NAME = 0x02115938      # the running ground script's name, e.g. b"M04A0101" (scripts/cloud/melonds/README.md)
EOS_SCRIPT_VARS = 0x0209D870     # pmdsky-debug arm9.yml SCRIPT_VARS: 115 struct script_var (16 bytes)
EOS_SCRIPT_VARS_COUNT = 115
EOS_SCRIPT_VARS_VALUES = 0x022AB0AC  # pmdsky-debug ram.yml SCRIPT_VARS_VALUES
EOS_VARTYPE_SIZE = {2: 1, 3: 1, 4: 1, 5: 2, 6: 2, 7: 4, 8: 4}   # enum script_var_type
EOS_VARTYPE_FMT = {2: "<B", 3: "<B", 4: "<b", 5: "<H", 6: "<h", 7: "<I", 8: "<i"}


class EosSide(Rpc):
    name = "eos"
    keys = DS_KEYS
    shape = (384, 256)  # top screen above bottom

    def __init__(self, rom, sav=None, tool=None, watch=(), jit=False):
        super().__init__(tool or TOOLS / "melonds_rpc", (["--jit"] if jit else []) + [rom] + ([sav] if sav else []))
        self._vars = None
        self.watch = list(watch)  # [(label, addr, len)]

    def tap(self, x, y, hold=6, after=6):
        """Touch the bottom screen at (x, y) for `hold` frames."""
        self._cmd(f"touch {int(x)} {int(y)}")
        self.run(hold)
        self._cmd("release")
        self.run(after)

    def scene(self):
        raw = self.read(EOS_SCENE_NAME, 8).split(b"\0", 1)[0]
        return raw.decode("latin-1") if all(0x20 <= b < 0x7F for b in raw) else raw.hex()

    def _var_table(self):
        """{name: (type, mem_offset, bitshift, n_values)} from SCRIPT_VARS in RAM."""
        if self._vars is None:
            raw = self.read(EOS_SCRIPT_VARS, 16 * EOS_SCRIPT_VARS_COUNT)
            self._vars = {}
            for i in range(EOS_SCRIPT_VARS_COUNT):
                typ, _, off, bit, n, _, name_ptr = struct.unpack_from("<HHHHHhI", raw, 16 * i)
                if 0x02000000 <= name_ptr < 0x02400000:
                    self._vars[self.cstr(name_ptr, 32)] = (typ, off, bit, n)
        return self._vars

    def var(self, name):
        """A global script variable (name without '$', e.g. 'SCENARIO_MAIN'):
        an int, or a list for arrays; None if unknown or special."""
        t = self._var_table().get(name.lstrip("$"))
        if not t:
            return None
        typ, off, bit, n = t
        base = EOS_SCRIPT_VARS_VALUES + off
        vals = []
        for i in range(max(n, 1)):
            if typ == 1:
                b = bit + i
                vals.append((self.u8(base + b // 8) >> (b % 8)) & 1)
            elif typ in EOS_VARTYPE_FMT:
                size = EOS_VARTYPE_SIZE[typ]
                vals.append(struct.unpack(EOS_VARTYPE_FMT[typ], self.read(base + i * size, size))[0])
            else:
                return None
        return vals[0] if n <= 1 else vals

    def info(self):
        out = {"scene": self.scene()}
        sc = self.var("SCENARIO_MAIN")
        if isinstance(sc, list):
            out["scenario"] = ",".join(map(str, sc[:2]))
        for label, addr, n in self.watch:
            out[label] = self.read(addr, n).hex()
        return out
