# Sky demake: chapter 14, "Into the Future" (in progress)

`chapter_status.py --chapter 14` means EoS's M17 scripts: EoS's in-game
chapter 14, "Into the Future" (its card is in m17a0101). The team wakes in a
jail of the paralyzed future; the Sableye tie them up next to Grovyle for
Dusknoir; the three break out, and Grovyle leaves them at the way in to Chasm
Cave. All of it plays up to that cave's free roam, 282 of the chapter's 286
messages. The demo ends at (18, 3), where EoS enters Chasm Cave.

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M17_01 | after chapter 13's m16a0702 ((18, 0)) | m17a0101 (the card), m17a0102, m17a0103, m17a0104 ((18, 1)); free roam in the jail |
| EVENT_M17_02 | the jail's doors | m17a0201 ((18, 2)) |
| EVENT_M17_03_05 | follows | m17a0301, m17a0302 and its save; m17a0401, m17a0402, m17a0403, m17a0501, m16d0122, m16a0103, m17a0504 ((18, 3)); free roam at Chasm Cave's way in |
| EVENT_M17_06 | the cave's way on | m17a0601: "All set!" is the demo's end |

## Still to do

- **Chasm Cave** (EoS dungeon 27, entered by m17a0601): floors, tileset,
  music, on the next free Red dungeon slot. `SKY_CHASM_CAVE_WAY_ON_EVENT`
  (include/sky_story.h) is the demo's end until then.
- **m17a0701** (EVENT_M17_07): the scene after fainting in the cave, four
  messages. `CHAPTER14_STATION` in `eos_import.py` leaves it out.

## How it is built

- **Event scripts**: `src/data/ground/sky/sky_ch14_events.h`
  (`SKY_CH14_START`, `SKY_CH14_JAILERS_EVENT`, `SKY_CH14_AFTER_SAVE_EVENT`).
  Chapter 13's capture goes on with `SKY_CH14_START`, and so does Continue on
  a finished save from the old (18, 0) demo end (src/ground_main.c). Continue
  on the stockade's save goes on with the way out: bit 8 of
  `SKY_SCENARIO_MAIN_BIT_FLAG`, read by EVENT_DIVIDE_AFTER.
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
- m17a0103's camera is 12 pixels higher than EoS's, so that Dialga's head
  shows on the GBA's shorter screen.

## Testing

`scripts/cloud/sky_regression.sh -k ch14` (checks
`scripts/cloud/sky_regression/checks/chapter14.py`: `ch14_start`,
`ch14_stockade`, `ch14_way_out`, `ch14_after_demo`). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH14_START DEBUG_BOOT_SCENARIO=18,0` (also
`SKY_CH14_AFTER_SAVE_EVENT` at 18,2). On the DS: `eos_boot_patch.py
--scenario 18 0 --event EVENT_M17_01`.
