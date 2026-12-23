---
name: port-chapter
description: Use when porting (or checking) an Explorers of Sky chapter or scene on the GBA sky demake, or comparing the DS game against the GBA build. Gives the cheap order of tools - static checklist first, then text reports, images last - so a long port stays within budget.
---

# Port an EoS chapter: compare DS and GBA cheaply

Reference: `documentation/cloud_sessions.md` ("Comparing with Explorers of
Sky"). Pipeline background: `documentation/Features/SkyChapter18.md` (the
latest completed chapter done the same way), `SkyChapter14.md`–`SkyChapter17.md`
for the intervening chapters, and `documentation/EventEditor.md`. For any
later script set, determine the chapter/script-set mapping from
`unionall.ssb` and extend `chapter_status.py` accordingly.

The EoS ROM used for comparison is the user's own dump. It is never
committed, and any locally adjusted copy made for reference captures stays
outside the repository and is not distributed; converting assets or scripts
from it is a local build step for this interoperability demake.

Name the track in the brief accurately. EoS-demake tasks should describe the
engineering operation (map registration, converter or event-flow changes,
tileset handling, scene-command translation, regression checks). Original-
story tasks should use only new scenes/dialogue and reuse the GBA engine,
scene DSL, and mechanics; do not present EoS scenes as custom or original.

The rule: **text before pictures, files before context.** Each image costs
about as much as a page of text; a decompiled script read into the
conversation costs thousands of tokens. Write big things to files and grep
them. Keep reference-ROM dumps, screenshots, and generated script text in
local files, and refer in the conversation to script/coroutine IDs, maps,
actors, triggers, command sequences, and timing/test names rather than
pasting large dialogue or script dumps.

## 0. Setup (once a session)

```bash
scripts/cloud/build_emulators.sh   # build/tools/melonds_rpc, melonds_shot (~1 min from scratch)
make -j$(nproc)                    # pmd_red.gba + pmd_red.elf
```

The EoS (US) ROM is the user's: `baserom.nds` at the repo root (gitignored).
If it is missing, ask for it; do not search the disk for it repeatedly.

## 1. What is missing: static, no emulator (seconds)

```bash
python3 tools/event_editor/chapter_status.py baserom.nds --chapter N
python3 tools/event_editor/chapter_status.py baserom.nds --chapter N --missing m0Na0105
python3 tools/event_editor/chapter_status.py baserom.nds --chapter N --dump build/eos_exps
```

- The checklist says per EoS script: ported (which .scene group), only
  mentioned (e.g. done in C), or MISSING; messages found on the GBA; `TODO eos`
  left. Start from MISSING rows and the scripts with the most missing lines.
- `--missing NAME` lists just the lines the GBA lacks. Prefer it to reading
  the script.
- `--dump` writes every script as .exps: `grep -n` them for the command you
  need (`grep -n "bgm_\|se_Play" build/eos_exps/SCRIPT/G01P04A/m04a0105.exps`)
  instead of reading whole files.

## 2. Draft and build

New EoS maps: `tools/convert_eos_ground_map.py` then `tools/add_sky_ground_map.py`
(registers the map in every table in one step; SkyChapter5.md shows both).

`tools/event_editor/eos_import.py` translates scripts to .scene drafts
(see the chapter docs for the station pattern). Run its `compare` report
rather than diffing drafts by eye. `scenes.py check` before building.

## 3. Get both games to the scene once, then reuse savestates

- EoS: `python3 -I scripts/cloud/melonds/eos_boot_patch.py baserom.nds
  $SCRATCH/eos_chN.nds --chapter N` (a local reference copy whose New Game
  starts at the chapter's card — an ephemeral local test-harness entrypoint
  override for automated regression comparisons; `--scenario M S --event
  EVENT_X` for another point; keep the copy out of the repo and do not
  distribute it).
- GBA: `make DEBUG_BOOT_EVENT=...` (debug boots listed in each chapter doc).
- Then one pre-roll, saved:

```bash
scripts/cloud/compare/side_by_side.py --eos-rom $SCRATCH/eos_chN.nds \
  --eos-jit --eos-goto M04A0101 --gba-goto SKY_GUILD_B2F --save-states build/compare/states/m04a0101 \
  --keyframes 0 -o build/compare/preroll
```

Later runs start from `--eos-state` / `--gba-state` in a second or two.

Skip the opening: `scripts/cloud/melonds/eos_skip.py --chapter N` (or
`--scenario M S --event EVENT_X`) gives `--eos-rom` / `--eos-state` in seconds.
By hand, the personality quiz: `--eos-tap 128,80` without `--eos-jit` gets past the
bow; the nickname needs START, A, UP, A. Save a state right after the quiz
and reuse it for every start point with
`scripts/cloud/melonds/eos_state_repatch.py OLD.nds NEW.nds STATE OUT`
(which transfers that saved emulator state to the other local reference
copy) instead of replaying the quiz.

## 4. Compare a scene: read report.txt, look at few sheets

```bash
scripts/cloud/compare/side_by_side.py --eos-rom $SCRATCH/eos_chN.nds \
  --eos-state build/compare/states/m04a0101/eos.state \
  --gba-state build/compare/states/m04a0101/gba.state \
  --keyframes 30 -o build/compare/m04a0101
```

- Read `report.txt` first: per keyframe pair the EoS script and scenario, the
  GBA map, music and **dialogue text**; flags (`FADE?`, `BRIGHTNESS?`,
  `UNPAIRED`); then each side's script / map / music changes with frames.
  Mismatched counts or a missing music change usually say what is wrong
  without any image.
- Open a `sheet_NN.png` (6 pairs each) only for the rows you need; use
  `--sheet-scale 0.5` for a layout-only look. `kf/` has full-size frames:
  open one only to check detail.
- One side has an extra page: rerun with `--eos-skip` / `--gba-skip`, or
  shorten with `--keyframes`.
- Use `--only gba` while iterating on the GBA side (no EoS run at all).

## 5. Before finishing

New dungeons and actors bring their sprites back on their own (the sky build
links only the sprites its story names: `tools/sky_sprite_keep.py`). If a
`*_sprites_linked` check fails, it names the `axNNN` file opened: add that
species to the source that shows it, or to `tools/sky_sprite_keep_extra.txt`.


`scripts/cloud/sky_regression.sh` (the sky regression suite) and the
chapter doc's Tests section. Re-run `chapter_status.py` to show the
checklist moved.
