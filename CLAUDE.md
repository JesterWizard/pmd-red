# CLAUDE.md

## What this is

- Decompilation of Pokémon Mystery Dungeon: Red Rescue Team (GBA), plus a ROM hack.
- Default build (`MODERN=1`) is the **modern hack build** → `pmd_red.gba`.
- This branch: the modern build plays the **Explorers of Sky demake, chapters 1–12**
  (`STORY=sky`, default; `make STORY=vanilla` for Red's story). See
  `documentation/Features/SkyDemake.md` (chapters 5-11, numbered as EoS's own chapters, 6b / 10b their second halves:
  `SkyChapter5.md` .. `SkyChapter12.md`).
- `MODERN=0` is the **retail-matching** build (agbcc, pinned layout). Its gate is
  `make MODERN=0 compare`.
- `RescueEditor/` is a separate C# tool with its own tests.

## Commands

```bash
scripts/cloud/preflight.sh      # tools + ROM, <1 s warm, no sudo (do this first)
make -j$(nproc)                 # build pmd_red.gba (modern hack build)
make MODERN=0 compare           # retail-matching gate (needs agbcc, see below)
scripts/cloud/setup.sh          # toolchain, baserom.gba, mgba_shot (--agbcc, --build)
scripts/cloud/smoke_test.sh     # headless boot check (prints SMOKE TEST PASSED)
scripts/cloud/screenshot.sh     # PNGs -> $PMD_RED_ARTIFACTS/screenshots (default /tmp/pmd-red)
scripts/cloud/sky_regression.sh # full sky regression suite (about 10-20 min; CI gate)
scripts/cloud/build_emulators.sh # mGBA + melonDS from third_party/ -> build/tools/melonds_rpc, melonds_shot
scripts/cloud/compare/side_by_side.py -o DIR   # EoS vs GBA: report.txt + contact sheets
tools/event_editor/chapter_status.py EOS.nds --chapter N   # static: what of EoS chapter N is ported (--scripts NN: its mNN set)
```

- Fast loop after a sky change: `scripts/cloud/fast_loop.sh` (preflight +
  `--changed`) or `scripts/cloud/preflight.sh` then
  `scripts/cloud/sky_regression.sh --changed`; use `scripts/cloud/sky_repro.py`
  for a boot/poke/PNG repro. Test ROMs share one runtime debug boot
  (`DEBUG_BOOT_RUNTIME=1`) and focused runs keep savestates, so this is a
  seconds-to-minutes loop. Run the **full** suite before pushing
  (`scripts/cloud/fast_loop.sh --full` or `sky_regression.sh`); CI
  (`.github/workflows/sky-regression.yml`) runs it on pull requests too.
  `--no-vanilla` skips the toolchain-specific vanilla sha1; `--no-build -k
  NAME` reruns checks on the built ROMs; `--list` lists them. Adding a check:
  SkyDemake.md, "Testing".

- In cloud sessions `setup.sh` runs automatically from a SessionStart hook.
  The hook does not build the ROM.
- `make MODERN=0 compare` needs `scripts/cloud/setup.sh --agbcc` first.
- Screenshot details, key presses and troubleshooting:
  `documentation/cloud_sessions.md`.

## Rules

- Never edit `baserom.*` (`baserom.gba` is generated from `baserom.xdelta`).
- Never edit the expected sha1 in `red.sha1` to make a build pass.
- Retail-matching changes must not change bytes. Keep `NONMATCHING` if C does not match.

## Agent workflow

- `.claude/skills/orchestrate`: Opus orchestrates, Haiku workers do scoped tasks.
- `.claude/agents/haiku-worker.md`: the worker brief and CHECK-IN format.
- `.claude/skills/rom-screenshot`: boot the ROM and look at it in-game.
- Save-layout changes follow `.cursor/skills/save-sram-layout/SKILL.md`.
- `scripts/cloud/melonds/`: headless melonDS (`build/tools/melonds_shot`) for EoS reference captures.
- `.claude/skills/port-chapter`: porting / comparing an EoS chapter cheaply (text reports before images).
- The sky build links only the monster sprites its story can show (`tools/sky_sprite_keep.py`;
  `documentation/sky_sprite_reachability.md`): a `*_sprites_linked` regression failure names a
  sprite to keep.
- Sky scenes, story CGs and opening timings are text under `events/sky/` (compiled by the build;
  editor: `python3 tools/event_editor/serve.py`): `documentation/EventEditor.md`.
