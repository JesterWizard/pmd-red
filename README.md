# Pokémon Mystery Dungeon: Red Rescue Team

Decompilation of *Pokémon Mystery Dungeon: Red Rescue Team* (GBA), plus the
**Explorers of Sky demake** hack. The default modern build plays EoS chapters
1–12; `make STORY=vanilla` plays Red's story; `MODERN=0` is the
retail-matching build.

`pmd_red.gba` is the modern hack build. The retail ROM is
`sha1 9f4cfc5b5f4859d17169a485462e977c7aac2b89` (never edit that).

## Start here (fresh task)

```bash
scripts/cloud/preflight.sh          # tools + ROM; <1 s when warm, no sudo
scripts/cloud/fast_loop.sh          # preflight + only the checks your diff can affect
scripts/cloud/smoke_test.sh          # headless boot check: SMOKE TEST PASSED
```

Then:

- **Find the code**: grep the player-visible string first
  (`grep -rn 'Just go!' src include`). Screens have their own data/strings;
  most bugs are one `#ifdef SKY_STORY` or one table away.
- **Reproduce** with `scripts/cloud/sky_repro.py` (headless mGBA: boot, poke,
  press, PNG) or a focused regression check. Do not read upstream sources
  until the local repro is clear; timebox upstream research to minutes.
- **Fast check**: `scripts/cloud/sky_regression.sh --changed`.
- **Before pushing**: `scripts/cloud/sky_regression.sh` (full). CI runs the
  same suite on pull requests (`.github/workflows/sky-regression.yml`).

See [documentation/cloud_sessions.md](documentation/cloud_sessions.md),
section **Fast loop**, for the recipe and artifact paths.

## Build

```bash
make -j$(nproc)          # modern sky build -> pmd_red.gba
make STORY=vanilla       # Red's story (the pre-demake build)
make MODERN=0 compare    # retail-matching gate; needs scripts/cloud/setup.sh --agbcc
make tools               # host tools under tools/
```

`baserom.gba` (the retail ROM) is required and is regenerated from the tracked
`baserom.xdelta` by `scripts/cloud/setup.sh`. Never edit `baserom.*` or the
expected sha1 in `red.sha1`.

## Repository map

| Path | What |
|---|---|
| `src/`, `include/` | game engine, systems, headers |
| `data/`, `graphics/`, `sound/`, `asm/` | assets and assembly |
| `src/data/ground/sky/` | sky story events, sky maps, chapter flows |
| `events/sky/scenes/*.scene` | authored sky scenes/CGs/opening (text; compiled by the build) |
| `include/sky_story.h` | sky story hooks, events and object/lives ids |
| `src/dungeon_*.c` | dungeon main menu, Others menu, missions, jobs |
| `src/post_office_guide2.c` | dungeon **Others → Mission objectives** |
| `src/code_80958E8.c` | job generation, accepted jobs, saves |
| `tools/` | host Python tools and converters (everything at the top level of `tools/`) |
| `scripts/cloud/` | headless mGBA tools, preflight, screenshots, regression suite |
| `scripts/cloud/sky_regression/` | suite: `run.py`, `drivers.py`, `checks/*`, `boot.py`, `harness.py` |
| `documentation/` | design/feature docs; `Features/SkyDemake.md` is the sky index |
| `documentation/cloud_sessions.md` | build/boot/screenshot/fast-loop instructions |
| `RescueEditor/` | separate C# editor with its own tests |

## Common tasks (where to start)

| Task | Start at |
|---|---|
| Dungeon Others menu / Mission objectives | `src/dungeon_menu_others.c`, `src/post_office_guide2.c`; check `objectives` |
| Jobs, accepted jobs, rewards, job slots | `src/code_80958E8.c`, `src/pelipper_board.c`; checks `jobreward`, `jobtreasure`, `boards` |
| Dungeon flow, floors, boss rooms | `src/run_dungeon.c`, `src/sky_story.c`, `tools/make_sky_dungeon_floors.py` |
| Sky story scene or cutscene | `events/sky/scenes/*.scene` (text; the build compiles it), `tools/event_editor/serve.py` |
| Sky story flow / chapter events | `src/data/ground/sky/`, `include/sky_story.h` |
| A sky map or background | `tools/convert_eos_ground_map.py`, `tools/convert_eos_wan_to_ax.py` |
| UI text, windows, fonts | `src/text_2.c`, `src/text_3.c`, `include/ui_style.h` |
| Save layout | `save` structs in `include/`, `.cursor/skills/save-sram-layout/SKILL.md` |
| Audio / music | `sound/`, `tools/eos_music/`, `src/music.c` |
| Regression check | `scripts/cloud/sky_regression/checks/`, `run.py` `ROMS`, the Regression suite rules below |

When in doubt, `grep -rn '<the on-screen words>' src include` is the fastest
way in; most systems have their strings and tables in one place.

## How it fits together (30 seconds)

- **Ground mode** (town, guild, story maps): `src/ground_*.c` runs maps,
  lives, objects and script commands from `src/data/ground/`. Sky story
  scripts live under `src/data/ground/sky/`; the EoS scenes are authored as
  text in `events/sky/scenes/` and compiled into those tables.
- **Dungeon mode**: `src/run_dungeon.c` sets up the run; `src/dungeon_*.c`
  holds the engine, menus, jobs and messages. The Others menu and mission
  objectives are `src/dungeon_menu_others.c` / `src/post_office_guide2.c`.
- **Story switches**: `SKY_STORY` selects the demake's story pack; chapter
  events and debug boot events are declared in `include/sky_story.h`, with the
  flow in the `sky_ch*_events.h` tables. `STORY=vanilla` builds Red's story.
- **Tests** are headless mGBA runs of the real ROM: a driver presses buttons
  and checks read RAM/VRAM/pixels. Use `sky_repro.py` to look, then encode the
  observation as a check.

## Regression suite

The suite plays test ROMs headless with mGBA and checks game state, pixels and
audio. It is the contract that fixes stay fixed.

```bash
scripts/cloud/sky_regression.sh              # full matrix (~10-15 min, CI)
scripts/cloud/sky_regression.sh --changed    # only affected runs (inner loop)
scripts/cloud/sky_regression.sh --no-build -k mission_objectives
scripts/cloud/sky_regression.sh --list
```

- Test ROMs share one **runtime debug boot** (`DEBUG_BOOT_RUNTIME=1`,
  `include/debug_boot.h`): the harness writes the event/floor/seed/level/
  scenario into `gDebugBootConfig` before New Game. Only code-changing runs
  (`treasure`, `jobtreasure`, `items`) get their own build, so the suite builds
  ~5 ROMs, not one per run.
- **Savestates** under `build/sky_tests/states/<rom>-<hash>/` make focused
  reruns fast (the `objectives` run loads Beach Cave B1F: 249 frames instead of
  18,555).
- Screenshots go to `$PMD_RED_ARTIFACTS` (default `/tmp/pmd-red`), never into
  `build/`. A failing check prints its PNG's path.
- **Adding a check**: add a `@check("run", "description")` in
  `scripts/cloud/sky_regression/checks/`, add/extend the run in `run.py`'s
  `ROMS` (most runs only need the boot variables), and document it in
  `documentation/Features/SkyDemake.md` → Testing.
- Known branch failures are marked `xfail` (currently `dungeon_message_log`
  and `ch7_depart`); an `XPASS` means the bug is fixed, so drop the mark.

## Visual debugging

```bash
scripts/cloud/screenshot.sh                    # boot/title frames
scripts/cloud/sky_repro.py --help              # boot/poke/press/PNG
scripts/cloud/sky_repro.py --load-state build/sky_tests/states/*/beach_b1f.state \
    --frames 200 --shot 200
```

`build/tools/mgba_rpc` is the headless emulator; `build/tools/mgba_shot` is the
scripted screenshot tool. `scripts/cloud/build_emulators.sh` builds melonDS for
EoS comparisons.

## Rules

- Retail-matching changes must not change bytes (`make MODERN=0 compare`).
- The sky build links only the monster sprites its story can show
  (`tools/sky_sprite_keep.py`); a `*_sprites_linked` failure names the sprite
  to keep.
- Sky scene/story edits are text under `events/sky/`; see
  `documentation/EventEditor.md`.
- Save-layout changes follow
  `.cursor/skills/save-sram-layout/SKILL.md`.
- Keep the repository root clean: new Python belongs in `tools/`, generated
  screenshots/artifacts belong outside the repo (or in `build/` only for
  build objects/ROMs).

## Setup / contributing

Full toolchain setup (WSL, macOS, Linux): [INSTALL.md](INSTALL.md).
Cloud/session setup and the vendored emulators:
[documentation/cloud_sessions.md](documentation/cloud_sessions.md).
Original pret project: [pret.github.io](https://pret.github.io/).
