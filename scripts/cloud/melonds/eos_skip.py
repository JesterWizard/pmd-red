#!/usr/bin/env python3
"""Skip Explorers of Sky's opening: a ROM copy and savestate that go straight to any point.

    python3 scripts/cloud/melonds/eos_skip.py --chapter 9
    python3 scripts/cloud/melonds/eos_skip.py --scenario 20 0 --event EVENT_M18_05_08 -o DIR

New Game's personality quiz needs the stylus held on the bow and a nickname,
so this plays it once (a fixed input sequence, about 1 minute), keeps the
savestate from just after it in build/eos_skip/, and for every later target
only patches a ROM copy (eos_boot_patch.py) and moves that state over to it
(eos_state_repatch.py): a few seconds. It writes DIR/eos.nds and
DIR/eos.state (default build/eos_skip/<target>/; build/ is not committed,
and the copies are of your own ROM: do not distribute them). Then:

    scripts/cloud/compare/side_by_side.py --eos-rom DIR/eos.nds --eos-state DIR/eos.state ...

The target takes the same arguments as eos_boot_patch.py. The state stops
before the story starts: give side_by_side.py --eos-goto SCRIPT to mash on to
the scene. Delete build/eos_skip/ after rebuilding melonds_rpc or changing
the ROM.

Needs build/tools/melonds_rpc (scripts/cloud/build_emulators.sh).
"""
import argparse
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
CACHE = ROOT / "build" / "eos_skip"
sys.path.insert(0, str(HERE.parent / "compare"))
# The cached quiz state's patch: a point no target uses.
BASE = ["--scenario", "1", "0", "--event", "EVENT_HA_KI"]


def run(script, *args):
    subprocess.run([sys.executable, str(HERE / script), *map(str, args)], check=True,
                   stdout=subprocess.DEVNULL)


def play_quiz(rom, state):
    """New Game to just after the nickname. The emulator is deterministic, so
    fixed frame counts are enough."""
    from rpc import EosSide
    s = EosSide(rom)
    try:
        # Title and questions: A, and every 4th time a long touch, up to the bow.
        for n in range(1, 81):
            if n % 4 == 0:
                s.tap(128, 80, 420)
            else:
                s.run(4, "A")
                s.run(8)
        # The bow: the stylus held through the aura reading.
        s.run(60)
        s._cmd("touch 128 80")
        s.run(750)
        s._cmd("release")
        s.run(200)
        for _ in range(6):
            s.run(4, "A")
            s.run(120)
        # The result and the partner, up to "is the name OK?": Up, A = Yes.
        for _ in range(32):
            s.run(4, "A")
            s.run(40)
        s.press("UP", 6, 30)
        s.press("A", 6, 60)
        s.run(300)
        s.press("A", 6, 30)
        if s.var("SCENARIO_MAIN")[0] != 1:
            raise SystemExit("the quiz sequence ran past its point (a different ROM?)")
        s.save_state(state)
    finally:
        s.close()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--rom", type=Path, default=ROOT / "baserom.nds", help="your EoS (US) ROM")
    ap.add_argument("-o", "--out", type=Path)
    ap.add_argument("--chapter", type=int)
    ap.add_argument("--scenario", type=int, nargs=2, metavar=("MAIN", "SUB"))
    ap.add_argument("--event")
    a = ap.parse_args(argv)
    if a.chapter is None and not a.scenario:
        ap.error("give --chapter N or --scenario MAIN SUB")
    if not a.rom.exists():
        ap.error(f"{a.rom}: no EoS ROM")

    target = []
    if a.chapter is not None:
        target += ["--chapter", a.chapter]
    if a.scenario:
        target += ["--scenario", *a.scenario]
    if a.event:
        target += ["--event", a.event]
    name = "_".join(str(t).lstrip("-") for t in target)
    out = (a.out or CACHE / name).resolve()
    out.mkdir(parents=True, exist_ok=True)
    CACHE.mkdir(parents=True, exist_ok=True)

    base_rom, base_state = CACHE / "quiz.nds", CACHE / "quiz.state"
    if not base_state.exists():
        print("playing the quiz once (about 1 minute)...", flush=True)
        run("eos_boot_patch.py", a.rom.resolve(), base_rom, *BASE)
        play_quiz(base_rom, base_state)

    rom, state = out / "eos.nds", out / "eos.state"
    run("eos_boot_patch.py", a.rom.resolve(), rom, *target)
    try:
        run("eos_state_repatch.py", base_rom, rom, base_state, state)
    except subprocess.CalledProcessError:
        shutil.copy(base_state, state)  # only right if the two patches are the same
        if base_rom.read_bytes() != rom.read_bytes():
            state.unlink()
            raise
    print(f"--eos-rom {rom} --eos-state {state}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
