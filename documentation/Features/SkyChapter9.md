# Sky demake: chapter 9, "Groudon's Heart"

`chapter_status.py --chapter 9` means EoS's M09 scripts: EoS's in-game
chapter 8, "Groudon's Heart" (its card is in m09a0101). The expedition reaches
its base camp past Mt. Horn; the team searches Foggy Forest (or takes Forest
Path), finds the rune stone behind the Groudon statue, the hero's dizzy spells
show what the Dimensional Scream saw, the fog clears over Fogbound Lake, and
Team Skull comes along. After m09a0701 EoS's chapter 10 begins (scenario
(11, 0)), where the demo now ends.

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 9` (every M09 scene ported; m09d0112 and m09d0652 are flashbacks
EoS plays in its chapters 15 and 19).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M09_01 | (10, 0): Mt. Horn cleared | m09a0101 (D08P11A: the card, the base camp, Wigglytuff's plan, (10, 1)); the camp |
| EVENT_M09_02 | the camp's way on at (10, 1) (um0903) | m09a0201 (Foggy Forest or Forest Path; (10, 2)) |
| EVENT_M09_05 | the camp's way on later (um0905) | m09a0501 |
| EVENT_M09_03 | Forest Path cleared the first time | m09a0301 ((10, 3)); the camp |
| EVENT_M09_04 | fainted in Foggy Forest or Forest Path | m09a0401; the camp |
| EVENT_M09_06_07 | Foggy Forest cleared | m09a0601 (P03P01A: where are we, the rune inscription), m09d0612-m09d0615 between c00a0701 / c00a1701 (the dizzy spells), m09d0212 (the camp), m09a0605 (the rune stone), m09a0606 (P03P02A: Fogbound Lake), m09a0608 (V09P04A, EoS's compulsory save); then m09a0701 (Team Skull), (11, 0) |

A second clear of Forest Path goes back to the camp, as EoS.

## How it is built

- **Dungeons**: EoS's Foggy Forest (12) on Red's Mt. Blaze (`DUNGEON_ENTER`
  11) and Forest Path (13) on Mt. Blaze Peak (12): EoS floors (1F-11F,
  1F-5F, both going up), spawns, items, floor properties (Foggy Forest's fog),
  EoS tilesets 10 and 11 on Red ids 0x0A and 0x0E (Grass camouflage),
  "Foggy Forest" (964) / "Cave and Side Path" (962).

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 12 sFoggyForest > src/data/sky_foggy_forest_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 10 sFoggyForest > src/data/sky_foggy_forest_tileset.h
  # likewise 13 sForestPath / 11
  ```

  After either `SKY_CH9_GETOUT_EVENT` runs (their scriptID3 in src/code_80A26CC.c).
- **Maps**: `MAP_SKY_BASE_CAMP` (D08P11A), `MAP_SKY_FOGGY_FOREST_END`
  (P03P01A; P03P02A has the same background), `MAP_SKY_FOGBOUND_LAKE_VIEW`
  (V09P04A), pixel-identical to EoS; the camp in the free roam is
  `MAP_SKY_BASE_CAMP_CH3` (gs181). Station: gs188 (Red's Mt. Thunder
  entrance slot), [`events/sky/scenes/sky_d06p01_scenes.scene`](../../events/sky/scenes/sky_d06p01_scenes.scene):

  ```bash
  python3 tools/event_editor/ch9/station.py EOS.nds   # eos_import.py --chapter9-station + its touches
  ```

  Its touches: EoS's `supervision_Acting(0)` called twice (m09a0301, m09a0201)
  is kept once (a second SELECT_ENTITIES would start the actors' scripts again,
  one cue behind the station); the rune stone's own coroutine only holds, so
  it waits for the station's SetAnimation calls; a WaitAnimation after an
  animation the GBA has no counterpart for (the partner's 73, the apple's 17)
  is left out (it would wait on the idle loop for ever); group 16, a small map
  hidden under the demo's end (below).
- **Objects**: `SKY_OBJ_CAMP_SPARKLE` (90, d08p11a1), `SKY_OBJ_RUNE_STONE`
  (91, p03p01a1: 0 at rest, EoS 18 its flash, 19 open) and
  `SKY_OBJ_RUNE_STONE_STILL` (92, p03p02a2, on the stone's palette): ornaments
  (`convert_eos_wan_to_ax.py ornament`), extend palettes 0x132 / 0x133.
- **CG**: the rune inscription (EoS V09P01A, `RUNE_INSCRIPTION`, id 23;
  `tools/make_sky_cutaways.py`) at 160 tiles: it shows over the streamed
  P03P01A (3179 tiles), where 240 tiles did not fit the heap.
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 8 card over
  V09P01A (160, 120).
- **Sound**: EoS se 0x1A0F-0x1A12 (the statue's stone, its two flashes, Team
  Skull's apples) as slots 573-576; the apples' loop plays once.
- **Flow**: [`src/data/ground/sky/sky_ch9_events.h`](../../src/data/ground/sky/sky_ch9_events.h)
  in Red's `EVENT_M01E08B_*` slots: `SKY_CH9_ARRIVAL_EVENT`,
  `SKY_BASE_CAMP_WAY_ON_EVENT`, `SKY_CH9_GETOUT_EVENT`,
  `SKY_FOGGY_FOREST_CLEARED_EVENT`, `SKY_CH9_AFTER_SAVE_EVENT` (Continue goes
  on there: `SKY_CH9_FLAG_SAVED`, EoS's bit 8 at (10, x)). Mt. Horn cleared
  now leads to (10, 0); EVENT_DIVIDE / Continue at (10, 0) plays the arrival,
  any other (10, x) is the camp's free roam; (11, x) is the demo's end. A save
  from the old demo end at (10, 0) goes on with the arrival. Before the demo's
  end the forest's map is swapped for a small one (gs188 group 16): the
  save asks for heap that map holds.

## Free roam

The base camp (gs181 group 69, `tools/event_editor/ch9/camp.py`):

```bash
python3 tools/event_editor/ch9/camp.py EOS.nds
```

- EoS's um0900: at (10, 1) Chatot (um0901, drawn over the tent's front
  layer) and Wigglytuff (um0902); from (10, 2) Chatot by the path (um0904).
- The way on (um09's trigger): `SKY_BASE_CAMP_WAY_ON_EVENT`.
- The Kangaskhan Rock (enter05): "Check Storage" / "Save" (Continue comes back
  to the camp).

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH9_START`: (10, 0), the arrival at the base camp.
- `make DEBUG_BOOT_EVENT=SKY_BASE_CAMP_DEBUG_EVENT`: the camp at (10, 2).
- `make DEBUG_BOOT_EVENT=SKY_FOGGY_FOREST_DEBUG_EVENT`: Foggy Forest 1F at (10, 2).

## Tests

`scripts/cloud/sky_regression.sh --rom ch9 --rom ch9forest --rom ch9path`
([`checks/chapter9.py`](../../scripts/cloud/sky_regression/checks/chapter9.py)):
`ch9` plays the arrival, Chatot's talk and the way on into Foggy Forest;
`ch9forest` walks Foggy Forest and plays EVENT_M09_06_07 in EoS's order to its
save, Continue, m09a0701 and the demo's end at (11, 0); `ch9path` takes Forest
Path from the camp, its first clear (10, 3), and saves at the camp's rock.
The dungeon walker (drivers.py `_walk_run`) now also gets past a recruit's
nickname keyboard.
