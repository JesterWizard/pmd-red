# Cloud sessions: build, boot-test and screenshot the ROM

This page covers the headless workflow for Claude Code cloud sessions (and for
any fresh Ubuntu 24.04 or WSL machine): preparing the toolchain, building
`pmd_red.gba`, checking that it boots, and taking screenshots.

## Quick start

```bash
scripts/cloud/preflight.sh       # <1 s warm: tools + pmd_red.gba, no sudo
make -j$(nproc)                  # build pmd_red.gba (first build takes several minutes)
scripts/cloud/smoke_test.sh      # headless boot check: prints SMOKE TEST PASSED
scripts/cloud/screenshot.sh      # PNGs of frames 300..1800 in /screenshots/
```

In a cloud session the toolchain and `baserom.gba` are set up for you at session
start (see [Cloud bootstrap](#cloud-bootstrap)). Locally, run
`scripts/cloud/setup.sh` once first.

## Fast loop

A one-file fix should take a couple of minutes, not a suite run. The pieces:

```bash
scripts/cloud/preflight.sh                 # <1 s warm: tools + ROM, no sudo
scripts/cloud/fast_loop.sh                 # preflight + --changed
scripts/cloud/sky_regression.sh --changed  # only checks the diff can affect
scripts/cloud/sky_repro.py ...             # boot/RAM-write/press/PNG, like mgba_shot
```

- `preflight.sh` builds only what is missing. If `libmgba-dev` is absent it
  builds the vendored mGBA from `third_party/` (no apt, no sudo); `setup.sh`
  now fails fast instead of hanging on a passworded `sudo`.
- The suite's test ROMs are **one runtime debug boot** (`DEBUG_BOOT_RUNTIME=1`,
  `include/debug_boot.h`): the harness writes the event, floor, seed, level and
  scenario into `gDebugBootConfig` before New Game. Only the ROMs that change
  code (`DEBUG_EOS_ITEMS`, `DEBUG_SKY_TREASURE`) still get their own build, so
  a run builds ~5 ROMs (about 2 minutes) instead of seventy (about 24).
- Focused runs can keep a savestate. The `objectives` run loads
  `build/sky_tests/states/<rom>-<hash>/beach_b1f.state` when it exists, so
  rerunning `--no-build --rom objectives -k mission_objectives` starts in the
  dungeon instead of replaying chapter 1 (249 frames, ~2 s, instead of 18,555
  frames, ~27 s).
- Runs play in parallel; the default is `min(8, nproc)` workers (`-j N` to
  change it). The full suite is about 10-15 minutes on 8 cores.
- `sky_repro.py` is the scriptable `mgba_shot`: `--boot-event`,
  `--load-state`/`--save-state`, `--write SYM+OFF=HEX@FRAME` (the emulator's
  debug write to the running GBA build), `--press
  FRAME:KEYS[:DUR]`, `--shot FRAME`. The Others > Mission objectives recipe
  (job slot, `gDungeon` missionKind, B/Down/A presses) is
  `mission_objectives_job` in `checks/jobs.py`.
- The full 70-run suite is the pre-push gate: run
  `scripts/cloud/sky_regression.sh` before pushing/merging (there is no CI job
  for it). `dungeon_message_log` and `ch7_depart` are marked `xfail` with the
  HEAD reproduction; they are known branch failures, not regressions.
- Triage first: search for the screen's own string (e.g. `grep -rn 'Just go!'
  src`) and reproduce the reported state with an emulated-RAM write/savestate
  before reading
  the upstream game. Upstream comparisons are expensive; timebox them to a few
  minutes and only after the local repro is clear.

## Cloud bootstrap

`.claude/settings.json` registers `.claude/hooks/session-start.sh` as a
`SessionStart` hook. The hook checks `CLAUDE_CODE_REMOTE`:

- **Cloud session (`CLAUDE_CODE_REMOTE=true`)**: runs `scripts/cloud/setup.sh`
  synchronously at session start and on resume. It has been seen firing on a
  real cloud session resume.
- **Local session**: does nothing.

`scripts/cloud/setup.sh` is idempotent. When everything is already in place it
takes about 1 to 10 seconds. Each step checks whether its work is done and skips
it if so:

| Step | What it does |
| --- | --- |
| apt | Installs missing packages: `gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi xdelta3 libpng-dev libmgba-dev python3-pip` |
| pip | Installs missing modules: `skytemple-files tilequant pillow numpy` |
| baserom | Verifies that a valid US 1.0 reference image (`baserom.gba`, SHA-1 `9f4cfc5b5f4859d17169a485462e977c7aac2b89`, supplied from the user's legally owned copy or pre-provisioned workspace cache) is present. Needed for `tools/check_palette_owners.py`. |
| tools | `make tools` (host tools under `tools/`) |
| shots | `make -C scripts/cloud`, which builds `build/tools/mgba_shot` and `build/tools/mgba_rpc` (the emulator the sky regression suite drives) |

Optional flags:

- `--build` (or `PMD_SETUP_BUILD=1`) also runs `make -j$(nproc)` at the end.
- `--agbcc` (or `PMD_SETUP_AGBCC=1`) clones `pret/agbcc` into `.cache/agbcc`
  and installs it into `tools/agbcc`. Only a `MODERN=0` build needs this.
- `--emu` (or `PMD_SETUP_EMU=1`) runs `scripts/cloud/build_emulators.sh`: builds
  mGBA and melonDS from `third_party/` and `build/tools/melonds_rpc`. See
  "Vendored emulators" below.

Logs for the long steps go to `build/setup-logs/` (`tools.log`, `agbcc.log`,
`make.log`).

The hook does **not** build the ROM. A clean build takes several minutes because
34,888 sprite PNGs are converted. An incremental build takes about 10 seconds.
Run `make -j$(nproc)` yourself.

To run setup by hand on a non-cloud Ubuntu 24.04 or WSL machine:

```bash
scripts/cloud/setup.sh            # add --agbcc for MODERN=0, --build for the ROM
```

It uses `sudo` for apt when not running as root.

## Build

- `make -j$(nproc)` builds `pmd_red.gba`, the modern demake build. This is the
  default (`MODERN=1`).

There is no retail sha1 gate: the demake's sources are compiled into every build,
so no configuration reproduces the retail ROM.

## Smoke test

```bash
scripts/cloud/smoke_test.sh [--build] [--rom PATH] [--out DIR]
```

- `--build` runs `make -j$(nproc)` first (log: `$PMD_RED_ARTIFACTS/smoke/make.log`).
- `--rom PATH` tests a different ROM (default `pmd_red.gba`).
- `--out DIR` sets the capture directory (default `$PMD_RED_ARTIFACTS/smoke`).
  `PMD_RED_ARTIFACTS` defaults to `/tmp/pmd-red`; nothing is written under the
  repository's `build/`.

The test boots the ROM headless for 1800 frames with this button script:
`--press 600:START --press 900:A --press 1200:A --press 1500:A`. It takes a
capture every 300 frames, written to `$PMD_RED_ARTIFACTS/smoke/boot_fNNNNN.png`.
Then it checks:

1. There are exactly 6 captures.
2. The final capture has at least 64 colors (the title menu is drawn).
3. There are at least 4 distinct frame hashes (the screen is not frozen).
4. Some capture before the last has at least 16 colors (intro graphics appear).

There are no golden hashes, so ROM-hack changes do not break the test. It prints
`SMOKE TEST PASSED` or `SMOKE TEST FAILED (n checks)`, and then the path of the
final PNG.

## Screenshots

```bash
scripts/cloud/screenshot.sh [OUT_DIR] [-- mgba_shot args]
```

`OUT_DIR` defaults to `$PMD_RED_ARTIFACTS/screenshots` (`/tmp/pmd-red/screenshots`);
pass a path to write elsewhere. With no extra arguments, the default run takes
captures at these frames:

| Frame | Screen |
| --- | --- |
| 300 | Health and safety warning |
| 600 | Health and safety warning (still) |
| 900 | Chunsoft logo |
| 1200, 1500 | Intro |
| 1800 | Title menu: "New Game / Adventure Log" |

To change the presses or frames, pass `mgba_shot` arguments after `--`:

```bash
scripts/cloud/screenshot.sh build/shots -- --frames 2400 --shot 2400 \
  --press 600:START --press 900:A --press 1200:A --press 1500:A --press 2000:A
```

→ frame 2400 is the New Game "Welcome!" screen (start of the personality quiz).

Each capture prints a line like this one:
`shot frame=<F> file=<path> colors=<N> hash=<16 hex digits>`.

## Vendored emulators (mGBA and melonDS)

Both emulators are pinned git submodules, built headless (no Qt, SDL or
OpenGL) by `scripts/cloud/build_emulators.sh` (about 45 s from scratch, 1 s when
up to date; log in `build/setup-logs/emu.log`). The script fetches the
submodules itself (shallow) if they are not checked out.

| Submodule | Version | Built to |
| --- | --- | --- |
| `third_party/mgba` | 0.10.2, the same as Ubuntu's `libmgba-dev` | `build/emu/mgba-install/` (static `libmgba.a` + headers) |
| `third_party/melonDS` | master `ff972523` (2026-11), JIT built in | `build/emu/melonDS/src/libcore.a` |

Tools it builds into `build/tools/`:

- `melonds_rpc [--jit] ROM.nds [SAV]`: the DS twin of `mgba_rpc`, for running
  Explorers of Sky next to the GBA port. Same line protocol (`run N KEYS`,
  `read ADDR LEN`, `fb`, `save`/`load PATH`, `frame`, `setframe`, `quit`), plus
  `touch X Y` / `release` and `png PATH` (both screens, 256x384). Keys add
  `X=1024 Y=2048` to the GBA mask. Boots by direct boot using melonDS's
  built-in open-source BIOS replacement and generated firmware (no separate
  firmware files are needed); the clock is fixed and no save is written, so
  runs are deterministic. It interprets the
  ARM code unless `--jit` (about 4x faster; savestates load in either mode).
  Full protocol: the comment at the top of `scripts/cloud/melonds_rpc.cpp`.
- `melonds_shot`: scripted EoS captures (`scripts/cloud/melonds/README.md`).
- `mgba_rpc_vendored`, `mgba_shot_vendored`: `mgba_rpc` / `mgba_shot` linked
  against `third_party/mgba` instead of the system library. Same version, and
  checked to give bit-identical frames and RAM to the system build.

The EoS (US) ROM is not in the repository (`*.nds` is gitignored). Put a dump
from your own copy at `baserom.nds` in the repository root (the build's
`EOS_ROM` default); it is a local reference input only and is never committed.

```bash
printf 'run 600 0\npng /tmp/pmd-red/screenshots/eos.png\nquit\n' | build/tools/melonds_rpc baserom.nds
```

## Comparing with Explorers of Sky

Tools for porting a chapter without spending most of the effort on looking.
The agent recipe is `.claude/skills/port-chapter/SKILL.md`.

- `tools/event_editor/chapter_status.py baserom.nds --chapter N`: a static
  checklist (no emulator, a few seconds; decompiles cached in
  `build/eos_cache/`). Per EoS script of the chapter (the `mNNa*` acting
  scripts and the `umNN*` station talk; for the talk, only the branches EoS
  takes in the chapter's scenarios unless `--all-branches`): ported (which
  .scene group or free-roam talk script), only mentioned, or MISSING; how many of its messages are on the GBA;
  `TODO eos` left; then unionall's `EVENT_MNN_*` coroutines. `--missing NAME`
  lists one script's lines the GBA lacks; `--dump DIR` writes every script as
  .exps to grep.
- `scripts/cloud/melonds/eos_boot_patch.py IN.nds OUT.nds --chapter N`: a
  local reference copy of the user's EoS dump whose New Game starts at
  chapter N's card (or `--scenario M S --event EVENT_X`; `--scenario M S
  --event EVENT_DIVIDE` replays what EoS does on reaching that scenario).
  Keep OUT outside the repository and do not distribute it. This is an
  ephemeral local test-harness entrypoint override for automated regression
  comparisons.
- To skip the quiz and opening: `python3 scripts/cloud/melonds/eos_skip.py
  --chapter N` (or `--scenario M S --event EVENT_X`) writes `eos.nds` and
  `eos.state` under `build/eos_skip/` for `side_by_side.py --eos-rom
  --eos-state`. The first run plays the quiz (about 1 minute), later targets
  take seconds. By hand, the steps it replaces:
- New Game still runs the personality quiz. Pass it once:
  `side_by_side.py --only eos --eos-tap 128,80 --eos-goto ...` (the bow wants
  the stylus held about 420 frames; use the interpreter, touch does not
  register under `--eos-jit`), then the partner's nickname by hand (START, A,
  UP, A). Keep a savestate from just after it: by then `unionall.ssb` is
  loaded, so `scripts/cloud/melonds/eos_state_repatch.py OLD.nds NEW.nds
  STATE OUT` transfers that saved state to any other local reference copy
  (seconds instead of minutes). `melonds_rpc`'s emulator debug interface
  includes a RAM-write command used for that transfer.
- `scripts/cloud/compare/side_by_side.py -o DIR`: plays a scene in both games
  (from boot, a `--*-goto` pre-roll or `--*-state` savestates) and stops at each
  still moment (on the GBA: each dialogue box waiting for a key, from the
  game's own state). Writes `report.txt` (per keyframe: EoS frame, ground
  script, `$SCENARIO_MAIN` | GBA frame, map, scenario, speaker and text; plus
  each side's script, map and music changes), contact sheets `sheet_NN.png`
  (EoS top, EoS bottom at half size, GBA; 6 pairs each), full-size frames in
  `kf/` and `report.json`. `--save-states DIR` keeps the pre-roll point.
  `--only gba` runs the GBA alone. `--input A:4,-:120,LEFT:90` holds keys on
  both sides after the pre-roll (to walk out of a room). EoS addresses (US): the ground script name
  at `0x02115938`; the script variables from pmdsky-debug's `SCRIPT_VARS`
  (`0x0209D870`) and `SCRIPT_VARS_VALUES` (`0x022AB0AC`).

## mgba_shot

Source: `scripts/cloud/mgba_shot.c`. Built to `build/tools/mgba_shot` by
`make -C scripts/cloud`.

```bash
build/tools/mgba_shot ROM OUT_PREFIX [--frames N] [--shot F]... [--every K] [--press F:KEYS[:DUR]]... [--watch ADDR]... [--trace FROM:TO]
```

- `--frames N`: total frames to emulate (default 600).
- `--shot F`: capture after frame F (1-based). Repeatable.
- `--every K`: also capture after every K-th frame.
- `--press F:KEYS[:DUR]`: hold KEYS for DUR frames (default 6) starting at frame F.
  Repeatable. Overlapping holds are ORed together.
- KEYS is `+`-joined from `A,B,L,R,START,SELECT,UP,DOWN,LEFT,RIGHT`, case-insensitive,
  for example `900:A+B:10`.
- `--watch ADDR`: read the 32-bit value at GBA address `ADDR` (hex, `0x` optional,
  multiple of 4). Repeatable, up to 4 addresses. Each shot line gets
  ` w0=0x........` (then `w1`, `w2`, …) appended.
- `--trace FROM:TO`: print `trace frame=<n> w0=0x........` after each frame from
  FROM to TO (1-based, TO ≤ `--frames`). Needs `--watch`. Give it at most once.
  Trace lines print before that frame's shot line.
- With neither `--shot` nor `--every`, it takes one capture after the last frame.
- Each capture writes `OUT_PREFIX_fNNNNN.png` (240x160, 8-bit RGB).
- Exit status: 0 success, 1 runtime failure, 2 bad arguments.

Every run starts from a clean state: no save file is loaded and the HLE BIOS
is used. Runs are deterministic, so the same arguments give the same hashes.

To reach a later screen, add more presses and a later frame:

```bash
mkdir -p build/shots
build/tools/mgba_shot pmd_red.gba build/shots/menu --frames 2400 --shot 2400 \
  --press 600:START --press 900:A --press 1200:A --press 1500:A --press 2000:A
```

→ frame 2400 is the New Game "Welcome!" screen (start of the personality quiz).

The tool lives in `scripts/cloud/`, not `tools/`, on purpose. The root Makefile
builds every `tools/*/` directory that has a Makefile, and not every contributor
has libmgba installed. Build it with `make -C scripts/cloud`, which needs
`libmgba-dev` and `libpng-dev`.

### Measuring lag

The game increments `gUnknown_203B0B8` once per game-loop frame
(`WaitForNextFrameAndAdvanceRNG`). Watch that counter with `--watch` and
`--trace`. Over a window, lag frames = emulated frames − counter increase.
The address moves between builds, so read it from the ELF of the build you test:

```bash
make DEBUG_BOOT_MAP=MAP_SPINDA_CAFE          # test build that boots into the café
ADDR=0x$(arm-none-eabi-nm pmd_red.elf | awk '$3 == "gUnknown_203B0B8" {print $1}')
mkdir -p build/shots
build/tools/mgba_shot pmd_red.gba build/shots/lag --frames 3000 \
  --press 600:START --press 900:A --press 1200:A --press 1500:A --press 1800:A --press 2100:A \
  --press 2500:UP:40 --press 2560:LEFT:40 --press 2660:UP:120 \
  --watch $ADDR --trace 2501:2800 > build/shots/lag.txt
make                                          # plain build again afterwards
a=$(sed -n 's/^trace frame=2501 w0=//p' build/shots/lag.txt)
b=$(sed -n 's/^trace frame=2800 w0=//p' build/shots/lag.txt)
echo "lag frames: $(( (2800 - 2501) - (b - a) ))"
```

The presses in the example walk to Spinda's counter. Change them to walk
through the window you want to measure. The window runs from trace frame
FROM to trace frame TO, which is TO − FROM emulated frames. The `w0` value
on the FROM line is the baseline. Lag frames = (TO − FROM) − (w0 at TO − w0 at FROM).

For CPU load and a profile (which functions the cycles go to), use
`build/tools/mgba_rpc`'s `prof` and `profdump` commands; see "Profiling" in
[`documentation/Features/SkyTesting.md`](Features/SkyTesting.md#testing). `make
DEBUG_BOOT_SEED=<n>` fixes the dungeon floor, so two builds can be compared on
the same layout.

## Reaching a map directly (DEBUG_BOOT_MAP)

`make DEBUG_BOOT_MAP=MAP_xxx` builds a test ROM for one map. It is a hook in
`src/main_loops.c`. New Game skips the story and creates the default leader and
partner (Charmander and Squirtle). It sets post-game story progress
(`SCENARIO_MAIN` 18,3) and enters that map directly. Default builds are
byte-identical. A stamp file makes `main_loops.o` rebuild when the value
changes.

```bash
make DEBUG_BOOT_MAP=MAP_SPINDA_CAFE
mkdir -p build/shots
build/tools/mgba_shot pmd_red.gba build/shots/cafe --frames 2700 --shot 2700 \
  --press 600:START --press 900:A --press 1200:A --press 1500:A --press 1800:A --press 2100:A
make                                          # plain build: the normal ROM again
```

The route above ends with the player at the top of the café stairs. To walk
to Spinda's counter and talk, use `--frames 3000` and add
`--press 2500:UP:40 --press 2560:LEFT:40 --press 2660:UP:120 --press 2820:A`.

Always run a plain `make` afterwards. The test ROM is not the normal game.

## Viewing screenshots

- **In an agent session**: open a PNG with the Read tool, which renders images.
- **For a person**: send the file to the user, or copy it somewhere they can open it.

## Troubleshooting

**Setup fails.** The script prints the reason and exits non-zero. When a `make`
or agbcc step fails, the last 40 lines of its log are printed too. The full log
is in `build/setup-logs/` (`tools.log`, `agbcc.log` or `make.log`). Setup is
idempotent, so fix the cause and run `scripts/cloud/setup.sh` again. If the
baserom verification step reports a SHA-1 mismatch, confirm that your local
US 1.0 reference image (`baserom.gba`) is an unmodified dump matching
`red.sha1`. Never edit `baserom.gba` by hand.

**`pmd_red.gba not found`.** Run `make -j$(nproc)`, or pass `--build` to
`smoke_test.sh`. `screenshot.sh` does not build the ROM for you.

**`build/tools/mgba_shot` is missing or fails to build.** Run `make -C scripts/cloud`.
If it still fails, check that `libmgba-dev` and `libpng-dev` are installed. Running
`scripts/cloud/setup.sh` installs them.

**Smoke test fails.** Read the `PASS:` and `FAIL:` lines to see which check failed.
Then open the final PNG named on the `final PNG:` line with the Read tool. A black
or blank frame at the end usually means the button script did not reach the title
menu. Check the `--press` frames against the screens above.

**Local (non-cloud) use.** The SessionStart hook does nothing outside cloud
sessions. Run `scripts/cloud/setup.sh` by hand, then the Quick start commands.
