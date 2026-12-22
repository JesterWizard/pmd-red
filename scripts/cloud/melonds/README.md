# melonds_shot

A headless melonDS driver for the Explorers of Sky reference captures, run
locally against the user's own EoS dump (never committed or distributed). It
runs a script of commands with no window or audio, using melonDS's built-in
open-source BIOS replacement and generated firmware, direct boot, the
software renderer and the JIT. It runs at about 400 to 15000 fps.

## Build

`scripts/cloud/build_emulators.sh` builds it, with the melonDS core from
`third_party/melonDS` (a pinned submodule, JIT on), into
`build/tools/melonds_shot`. By hand, once the core is built:

```bash
make -C scripts/cloud/melonds        # -> build/tools/melonds_shot
make -C scripts/cloud/melonds MELONDS=/path/to/melonDS MELONDS_BUILD=/path/to/build   # another core
```

Another core must be configured with
`-DBUILD_QT_SDL=OFF -DENABLE_OGLRENDERER=OFF -DENABLE_GDBSTUB=OFF` (Release,
JIT on). It needs `libpng-dev`.

`build/tools/melonds_rpc` (scripts/cloud/melonds_rpc.cpp) is the same core
behind mgba_rpc's line protocol, for scripts that decide as they go
(`scripts/cloud/compare/side_by_side.py`); melonds_shot is for fixed scripts.

## Run

```bash
build/tools/melonds_shot [--sav FILE] [--nojit] [--loadstate F] [-v] ROM.nds [SCRIPT|-]
```

The script comes from a file or from stdin. Each command prints a status line
to stdout with the frame number, and the run ends with a fps summary on stderr.
Without `--sav`, the game starts with a blank save and no save is written.
Savestates still hold the cartridge SRAM.

## Script commands

Write one command per line. `#` starts a comment. Numbers can be decimal or `0x` hex.
`KEYS` are A B X Y L R START SELECT UP DOWN LEFT RIGHT, joined with `+` (for example `B+UP`).

| command | effect |
|---|---|
| `wait N` | Run N frames. |
| `press KEYS N` | Hold the keys for N frames, then run 1 frame released. |
| `tap KEYS [N]` | Do N times (default 1): 4 frames pressed, then 4 released. |
| `mash KEYS N` | Run N frames with the keys repeating 4 frames on, 4 off. |
| `hold KEYS` / `release` | Sticky keys, added to all later frames. |
| `touch X Y N` | Touch bottom-screen pixel (X,Y) for N frames, then release for 1 frame. |
| `touchdown X Y` / `touchup` | Sticky touch. |
| `shot FILE.png` | Both screens stacked, 256x384 RGBA. |
| `shot top FILE` / `shot bottom FILE` | One screen, 256x192. |
| `every K PREFIX` | During later frames, save `PREFIX_%06d.png` (both screens) whenever frame % K == 0. `every 0` stops it. |
| `savestate F` / `loadstate F` | melonDS savestate, plus a 16-byte trailer with the driver's frame counter, which loadstate restores. |
| `peek ADDR LEN` | Hex dump of ARM9 bus reads. |
| `peekstr ADDR LEN` | Print the bytes as a string. |
| `poke8/poke16/poke32 ADDR VAL` | Emulator debug write to emulated ARM9 RAM (main RAM at 0x02000000), for reaching a state without replaying it. |
| `dump ADDR LEN FILE` | Raw bytes from the ARM9 bus. |
| `dumpvram FILE` | Raw VRAM; layout below. |
| `until ADDR STR MAX [KEYS]` | Run (mashing KEYS like `mash`) until the bytes at ADDR equal STR, or until MAX frames. `untilnot` waits for them to differ. Prints the frame, or TIMEOUT. |
| `frame`, `echo TEXT`, `quit` | |

Input notes:
- Many EoS screens ignore input while text is printing, and some ignore a
  4-frame tap. Use `press KEY 8` for menu and cursor moves.
- `mash A` also confirms menu defaults. On the nickname yes/no the default
  is **No**, so mashing loops there forever.

`dumpvram` layout (offsets in the file):

| offset | contents |
|---|---|
| 0x00000 | VRAM A (128K) |
| 0x20000 | VRAM B (128K) |
| 0x40000 | VRAM C (128K) |
| 0x60000 | VRAM D (128K) |
| 0x80000 | VRAM E (64K) |
| 0x90000 | VRAM F (16K) |
| 0x94000 | VRAM G (16K) |
| 0x98000 | VRAM H (32K) |
| 0xA0000 | VRAM I (16K) |
| 0xA4000 | palettes (2K: A BG, A OBJ, B BG, B OBJ, 512 bytes each) |
| 0xA4800 | OAM (2K: A, then B) |
| 0xA5000 | VRAMCNT A..I (9 bytes, then 7 bytes of padding) |
| 0xA5010 | IO 0x04000000..0x0400006F (engine A) |
| 0xA5080 | IO 0x04001000..0x0400106F (engine B) |

The total size is 0xA50F0 bytes.

## EoS (US) helpers

- `eos_boot_patch.py IN.nds OUT.nds --chapter N` (or `--scenario MAIN SUB
  --event EVENT_X [--ground LEVEL]`; `--list EVENT_M05` lists coroutines):
  the general form of `eos_ch4_patch.py` below, so a local reference copy's
  New Game starts at any chapter or event (an ephemeral local test-harness
  entrypoint override for automated regression comparisons). Keep the output
  outside the repo and do not distribute it.

- `eos_ch4_patch.py IN.nds OUT.nds` adjusts four u16 parameters in
  `SCRIPT/COMMON/unionall.ssb` (EVENT_DIVIDE_FIRST, case [2,0]). In the
  resulting local copy, New Game sets $SCENARIO_MAIN=[5,0], calls
  DIVIDE_INIT_FUNC and jumps to EVENT_HA_KI. That plays the chapter 4 card
  "The Gatekeepers", then the morning in the crew room. Keep the output
  outside the repo and do not distribute it.
- The name of the current ground scene is at `0x02115938` (8 ASCII bytes,
  for example `M04A0101`, `QUIZ01`). Example: `until 0x02115938 QUIZ01 8000 A`.
