# Sky demake: chapter 14, "Into the Future"

`chapter_status.py --chapter 14` covers EoS's M17 scripts and its M18 scripts
up to m18b1301 (chapter 15's card is in m18b1401). The team wakes in a jail of
the paralyzed future, breaks out with Grovyle, crosses Chasm Cave, Dark Hill
and the Sealed Ruin, and Spiritomb is beaten. Chapter 15
([SkyChapter15.md](SkyChapter15.md)) follows m18b1301's save at (19, 4).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M17_01 | after chapter 13's m16a0702 ((18, 0)) | m17a0101 (the card), m17a0102, m17a0103, m17a0104 ((18, 1)); free roam in the jail |
| EVENT_M17_02 | the jail's doors | m17a0201 ((18, 2)) |
| EVENT_M17_03_05 | follows | m17a0301, m17a0302 and its save; m17a0401, m17a0402, m17a0403, m17a0501, m16d0122, m16a0103, m17a0504 ((18, 3)); free roam at Chasm Cave's way in |
| EVENT_M17_06 | the cave's way on | m17a0601; Chasm Cave |
| EVENT_M17_07 | fainting in the cave ((18, 4)) | m17a0701 |
| EVENT_M18_01 .. 03 | Chasm Cave cleared ((19, 1)); Dark Hill | m18a0101; m18a0201 (the way up); m18a0301 (a faint) |
| EVENT_M18_04 .. 07 | Dark Hill cleared ((19, 2)); the Sealed Ruin | m18a0401, m18b0501; m18b0601 (the way in); m18b0701 (a faint) |
| EVENT_M18_08, 09 | the Sealed Ruin's hall ((19, 3)) | m18b0801 (the way on), m18b0901, m18b0902; the pit |
| EVENT_M18_10 .. 12 | the pit and Spiritomb ((19, 4)) | m18b1002 (a faint), m18b1101, m18b1201 (again) |
| EVENT_M18_13_14 | Spiritomb beaten | m18b1301 and its save; chapter 15 |

## Dungeons

| EoS | Red's slot | Floors | Notes |
|---|---|---|---|
| 27 Chasm Cave | Fiery Field | 8 | |
| 28 Dark Hill | Northwind Field | 15 | goes up |
| 29 Sealed Ruin | Solar Cave | 8 | |
| 30 Sealed Ruin Pit | Lightning Field | 6 | |
| 31 Spiritomb's floor | Darknight Relic | 1 | EoS fixed floor 7 in Red's Skarmory room; `CUTSCENE_SPIRITOMB` |

Floors are `src/data/sky_*_floors.h` (`tools/make_sky_dungeon_floors.py`),
tilesets EoS's 26-31.

## How it is built

- **Event scripts**: `src/data/ground/sky/sky_ch14_events.h`
  (`SKY_CH14_START`, `SKY_CH14_JAILERS_EVENT`, `SKY_CH14_AFTER_SAVE_EVENT`).
  Chapter 13's capture goes on with `SKY_CH14_START`, and so does Continue on
  a finished save from the old (18, 0) demo end (src/ground_main.c). Continue
  on the stockade's save goes on with the way out: bit 8 of
  `SKY_SCENARIO_MAIN_BIT_FLAG`, read by EVENT_DIVIDE_AFTER.
- **After Chasm Cave's way in**: `src/data/ground/sky/sky_ch14b_events.h`
  (`SKY_CH14_GETOUT_EVENT`, `SKY_SEALED_HALL_WAY_ON_EVENT`), station gs198
  (`events/sky/scenes/sky_d10p01_scenes.scene`, made by
  `tools/event_editor/ch14b/station.py EOS.nds`). Its maps are ED1911A,
  ED2011A, ED2121A, ED2141A and EP0601A. A finished save from the old demo
  end at (18, 3) goes back to Chasm Cave's way in.
- **Station**: gs196 (Red's Mt. Blaze midpoint slot),
  `events/sky/scenes/sky_d09p02_scenes.scene`, made by
  `tools/event_editor/ch14/station.py EOS.nds`. Change the script, not the
  file: it holds the free roams and the hand-made touches.
- **Maps**: `MAP_SKY_FUTURE_CLIFFS` (V17P02A), `_FUTURE_THRONE` (P05P01A),
  `_FUTURE_JAIL` (P05P02A), `_FUTURE_JAIL_OPEN` (P05P02A2: its own BMA on
  the jail's tiles), `_STOCKADE` (P05P03A), `_STOCKADE_EXIT` (P05P04A) and
  `_CHASM_CAVE_WAY_IN` (D18P11A).
- **Primal Dialga** (m17a0103) is an object whose WAN fades through eight
  palette rows: convert it with `--own-palette --palette-rows`, or it is all
  black. It stands behind the hall's floating rocks, so the map is in
  `GroundSprite_ActorsBehindFrontLayer` (src/ground_sprite.c).
- **Sableye** is Red's sprite with EoS's ground groups added (`sableyesky`).
  Fury Swipes needs 32 OBJ tiles, so it takes two sprite units
  (`SkyStory_SpriteUnits`); with one it draws into Dusknoir's tiles. The
  stockade then uses 31 of the 34 sprite slots.
- **Tied up**: EoS's SetAnimation 78 is ground animation 54 (group 29), which
  the hero and partner choices have, except Psyduck, Machop and Cubone.
- **Faces**: an actor that a later sector brings back names itself again and
  loses its face's place, so from this chapter `eos_import.py` writes the
  place in full after each supervision_Acting.

## Approximations

- The rocks that fly as the three dig out are a short shake, and the puffs
  of smoke are left out.
- The hero and partner do not turn to each other in m17a0201 and m17a0601.
- Psyduck, Machop and Cubone stand held instead of tied up.
- Spiritomb's floor uses the Sealed Ruin Pit's tileset (EoS shows a painted
  background).
- Vile Seed and Gravelyrock are left out of the floor items.
- m18d0112 belongs to chapter 20: EoS replays it there as a flashback.
- m17a0103's camera is 12 pixels higher than EoS's, so that Dialga's head
  shows on the GBA's shorter screen.

## Testing

`scripts/cloud/sky_regression.sh -k ch14` (checks
`scripts/cloud/sky_regression/checks/chapter14.py`: `ch14_start`,
`ch14_stockade`, `ch14_way_out`, `ch14_into_cave`, `ch14_chasm`,
`ch14_dark_hill`, `ch14_pit`, `ch14_spiritomb`; the last four clear the
dungeons with the debug menu). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH14_START DEBUG_BOOT_SCENARIO=18,0` (also
`SKY_CH14_AFTER_SAVE_EVENT` at 18,2). On the DS: `eos_boot_patch.py
--scenario 18 0 --event EVENT_M17_01`.
After the cave: `DEBUG_BOOT_EVENT=SKY_CH14_GETOUT_EVENT` with
`DEBUG_BOOT_SCENARIO=18,3` (or 18,4 / 19,1 .. 19,4) acts as if that dungeon
was just left.
