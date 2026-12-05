# Sky demake: chapter 6b, the Perfect Apples (Apple Woods)

`chapter_status.py --chapter 6b` means EoS's M07 scripts: the second half of
EoS's in-game chapter 6, "Team Skull" (EoS shows no card here; the next one,
"The Guild's Big Expedition", is in m08a0601). Team Skull eats with the guild,
sneaks into the storeroom at night, and the Perfect Apples are gone; the team
is sent to Apple Woods, finds the Perfect Apple tree, and Team Skull takes the
apples with its noxious gas combo. Wigglytuff's outburst, the crew's kindness
with their own apples, then days of jobs until EoS's chapter 8 (scenario
(9, 0), "The Guild's Big Expedition": SkyChapter7.md).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 6b` (every M07 scene ported; what is left is listed under "Left
out").

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M07_01_02 | (8, 0): chapter 6's last day ((7, 6): EoS's EVENT_DIVIDE before dinner) | m07a0101 (G01P06B: dinner with Team Skull), c00a0301 (good night), m07a0201 (G01P07A: Team Skull goes looking), c00a0201 (the morning) |
| EVENT_M07_03 | leaving the crew room at (8, 0) | c00a0801 (sector 2: the morning address), m07a0301 (G01P04A: the Perfect Apples are gone, (8, 1)); out at the guild's gate |
| EVENT_M07_04 / _06 | the crossroads' Apple Woods at (8, 1) / (8, 2) | m07a0401 (D05P11A: (8, 2), into the dungeon) / m07a0601 |
| EVENT_M07_05 | fainted in Apple Woods | m07a0501 (G01P03A), c00a0501, c00a0901 (sector 1: no dinner), c00a0301, the morning |
| EVENT_M07_14 | the morning after a faint, at (8, 1) / (8, 2) | c00a0801, m07a1401 ("bring back some Perfect Apples today") |
| EVENT_M07_07_12 | Apple Woods cleared | m07a0701 (D05P31A: the tree, Team Skull's gas, (8, 3); EoS's compulsory save), m07a0801 (B1F), m07a0901 (dinner), m07a1001 (G01P05C: Wigglytuff's outburst), m07a1101, m07a1201 (the night); the morning |
| EVENT_M07_13 | leaving the crew room at (8, 3) | m07a1301 (G01P04A: "give up on the expedition"), m07a1302 (G01P07A: the crew's apples, (8, 4)) |
| EVENT_HA_YU_KI(_DO) | each day's end at scenario 8 | c00a0501, c00a0901 (sector 0: dinner with Team Skull; sector 1 while the apples are missing), c00a0301; (8, 6) +1 job -> (8, 7), (8, 7) two days -> (8, 8), (8, 8) +1 job -> (8, 9), (8, 9) -> (9, 0) |

EoS steps (8, 4) and (8, 5) outside unionall.ssb; the demake's day's end
takes them to (8, 6).

## How it is built

- **Dungeon**: EoS's Apple Woods (dungeon 7) on Red's Silent Chasm slot
  (`DUNGEON_SILENT_CHASM`, `SCRIPT_DUNGEON_SILENT_CHASM`, named "Apple Woods"
  in the sky build): twelve floors going up (1F-12F), EoS's spawns (Gen 4's
  Burmy, Combee, Budew among them), items and floor properties, EoS tileset 5
  on Red's tileset id 0x1D (Grass camouflage, Nature Power Razor Leaf, no
  water: `SKY_APPLE_WOODS_TILESET`), "Apple Woods" (the Sky Jukebox's, 960)
  on every floor.

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 7 sAppleWoods > src/data/sky_apple_woods_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 5 sAppleWoods > src/data/sky_apple_woods_tileset.h
  ```

  The floors tool now maps EoS's TMs to Red's `ITEM_TM_*` and leaves out the
  ones Red has no TM of, and Gen 4 orbs (Foe-Fear). After the run
  GETOUT_M01E04A (the sky version) runs at (8, 1)-(8, 2): cleared ->
  `SKY_APPLE_WOODS_CLEARED_EVENT`, otherwise `SKY_APPLE_WOODS_FAINTED_EVENT`;
  any other time the day ends. Drenched Bluff now goes down (B1F-B6F) as in
  EoS (its dungeon restrictions: `SkyStory_GoesUp`, src/dungeon_info.c).
- **Maps**: `MAP_SKY_APPLE_WOODS` (D05P11A) and `MAP_SKY_APPLE_WOODS_DEPTHS`
  (D05P31A), pixel-identical to EoS (`convert_eos_ground_map.py --compare`),
  and the guild's maps under gs186 ids (`MAP_SKY_*_CH7`). Station: gs186
  (Red's Silent Chasm entrance slot),
  [`events/sky/scenes/sky_d05p01_scenes.scene`](../../events/sky/scenes/sky_d05p01_scenes.scene):

  ```bash
  python3 tools/event_editor/ch6b/station.py EOS.nds   # eos_import.py --chapter6b-station + its touches
  ```
- **Object**: `SKY_OBJ_APPLE_TREE` (89), the tree's crown (GROUND/d05p31a1.wan,
  224 tiles, its own palette: `convert_eos_wan_to_ax.py ornament ...
  appletree --own-palette`).
- **Sound**: EoS's five M07 scene SEs as slots 567-571 (the tree, the apples,
  Wigglytuff's wail, the gas combo).
- **Effects**: Team Skull's gas is chapter 6's `SKY_GAS`; Wigglytuff's
  outburst (EoS effect 244 at five places) is a white flash each, over EoS's
  camera shake.
- **Flow**: [`src/data/ground/sky/sky_ch6b_events.h`](../../src/data/ground/sky/sky_ch6b_events.h)
  in Red's `EVENT_M01E07A_*` and `EVENT_M01E07B_L001` slots:
  `SKY_CH6B_EVENING_EVENT`, `SKY_CH6B_ADDRESS_EVENT` (from `SKY_CH3_ADDRESS`
  at scenario 8), `SKY_APPLE_WOODS_ENTER_EVENT` (the crossroads' list),
  `SKY_APPLE_WOODS_CLEARED_EVENT`, `SKY_CH6B_RETURN_EVENT` (after m07a0701's
  save; Continue goes on there: `SKY_CH6B_FLAG_RETURN`, EoS's bit 8, now
  checked by scenario so chapter 5's night does not take it),
  `SKY_APPLE_WOODS_FAINTED_EVENT`. Chapter 6's (7, 6) day's end now goes to
  (8, 0); EVENT_DIVIDE / Continue at (8, 0) plays the evening unless the
  morning was saved; (8, 9)'s day's end leads to (9, 0) and chapter 7.
- **The crossroads**: from (8, 1) Apple Woods heads the list ("!" while it is
  the story's); Waterfall Cave after chapter 5 is a plain run. The list now
  starts these events with EXECUTE_FUNCTION (as the story's triggers): a
  JUMP_SCRIPT from the map's own exit script reset the game once the event
  changed the map (chapter 5's Waterfall Cave had the same flaw).

## Free roam

EoS's um07 sets by each map's own um0700 (`free_roam.py`'s CH6B and CH6B_A),
spliced into chapter 3's station file:

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch6b/free_roam_splice.py
python3 tools/event_editor/ch6b/bluff_talk.py EOS.nds
python3 tools/event_editor/ch6b/cafe_spring.py EOS.nds
python3 tools/event_editor/ch6b/later_days.py EOS.nds
```

- (8, 1)-(8, 3), the Perfect Apples missing: um07 sector 10 (the crew and the
  townsfolk on the apples); (8, 4) on: sector 6 (Team Skull in the mess hall
  by day); nobody at (8, 0) (the crew room only); Treasure Town's west side
  has nobody from (8, 4).
- Sharpedo Bluff (`ch6b/bluff_talk.py`): Dugtrio with EoS's own lines from
  chapter 5 on (um0501, um0601, um0602; um0702 and Diglett, whose father
  calls him out to the sea, at (8, 1)-(8, 3); um0703 from (8, 4)).
- Spinda's Café (EoS P01P04A, `MAP_SKY_SPINDA_CAFE`): down the crossroads'
  stairs from (7, 3) ("The door is still closed" before); Spinda, Wynaut and
  Wobbuffet, the townsfolk of um06 sectors 35 + 36 / 5, um07 sectors 2, 65,
  8 by the day, um08 sector 2 at (9, 0)-(9, 1), and the later chapters'
  sets. Spinda runs Red's Juice Bar (`SPECIAL_TEXT_SPINDA_JUICE_BAR`; an
  order plays EoS's mixing dialogue and Spinda's dance before it is served;
  B leaves) and Wynaut Red's Recycle Shop, each talked to across their counter. Open from (7, 3) on, a debug
  skip to a later chapter included (DEC-171: the keepers' talk stopped at
  (9, 1) until `ch3/refresh_talk.py`). The café's
  story scenes (s30a01-03) are in SkyDemake.md, "Spinda's Café and Treasure
  Town's services". New actors for it: Mr. Mime, Octillery,
  Pachirisu, Heracross, Zigzagoon (`SKY_LIVES` 208-212, EoS's sprites and
  faces).
- The Hot Spring (EoS P02P01A, `MAP_SKY_HOT_SPRING_CH3`): the crossroads'
  list from (7, 0); its bathers half under water (chapter 5's
  `SKY_ACTOR_EFFECT`), um06 sectors 3 / 5, um07 10 / 6 / 8 by the day.

Left out: EoS's empty um0700 stubs.
## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH6B_START`: (8, 0), dinner with Team Skull.
- `make DEBUG_BOOT_EVENT=SKY_APPLE_WOODS_DEBUG_EVENT`: Apple Woods 1F at (8, 2).

## Tests

`scripts/cloud/sky_regression.sh --rom applewoods --rom ch6b --rom ch6b_cleared`
([`checks/applewoods.py`](../../scripts/cloud/sky_regression/checks/applewoods.py),
[`checks/chapter6b.py`](../../scripts/cloud/sky_regression/checks/chapter6b.py)):
`applewoods` walks 1F-12F (tiles, floor properties, spawns, music, the
cleared result); `ch6b` plays the evening, the morning and Continue,
EVENT_M07_03 to the gate, the walk to the crossroads and its list into the
dungeon; `ch6b_cleared` walks the dungeon, plays EVENT_M07_07_12 with Continue
from m07a0701's save, and EVENT_M07_13 to (8, 4). `cafe`
([`checks/chapter6b.py`](../../scripts/cloud/sky_regression/checks/chapter6b.py),
`make DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT`: the crossroads at (8, 4))
goes down to Spinda's Café, talks to Spinda, comes back up and takes the
list's Hot Spring; `cafe12` (`checks/town.py`) does the same at (12, 3) and
expects the Juice Bar's welcome.
