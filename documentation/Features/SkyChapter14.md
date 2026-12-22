# Sky demake: chapter 14 (in progress)

EoS's M17 scripts (25 scripts, 286 messages; `chapter_status.py --chapter 14`):
the future world, after chapter 13's Dimensional Hole. Nothing of it is in the
game yet; the demo ends at (18, 0) ([SkyChapter13.md](SkyChapter13.md)). This
is the port's plan.

## What plays (EoS `unionall.ssb`, scenario 18)

| Coroutine | Scripts, in order | Ends on |
|---|---|---|
| EVENT_M17_01 ((18, 0)) | m17a0101 (V17P03A), m17a0102 (V17P02A), m17a0103 (P05P01A), m17a0104 (P05P02A) | free roam on P05P02A |
| EVENT_M17_02 | m17a0201 (P05P02A), then EVENT_M17_03_05 | |
| EVENT_M17_03_05 | m17a0301 (P05P02A), m17a0302 (P05P03A), m17a0401 (P05P04A), m17a0402 (V17P03A), m17a0403 (P05P04A), m17a0501 (D18P11A), m16d0122 (T01P01A), m16a0103 (V17P03A), m17a0504 (D18P11A) | free roam on D18P11A |
| EVENT_M17_06 | m17a0601 (D18P11A) | free roam |
| EVENT_M17_07 ((18, x) with $SCENARIO_MAIN_BIT_FLAG[3]) | m17a0701 (D18P11A) | free roam on D18P11A |

A script in D18P11A enters EoS dungeon 27; chapter 14's first dungeon. The
um17 free-roam talk is in the levels `chapter_status.py` lists.

## Maps

All convert with `tools/convert_eos_ground_map.py`:

| EoS | Tiles | Streamed |
|---|---|---|
| V17P02A | 1163 | yes |
| P05P01A | 822 | no |
| P05P02A | 680 | no |
| P05P03A | 882 | no |
| P05P04A | 1511 | yes |
| D18P11A | 1796 | yes |

V17P03A is already `MAP_SKY_FUTURE_VIEW`.

## To do

1. Register the maps (`tools/add_sky_ground_map.py`; file stems start with `E`).
2. A station for the scenes (an unused Red slot after gs195):
   `eos_import.py --chapter14-station` and `tools/event_editor/ch14/station.py`,
   following chapter 13's.
3. Dungeon 27 on the next free Red dungeon slot (floors, tileset, music).
4. Event scripts (`sky_ch14_events.h`), the hooks after chapter 13's capture,
   Continue, the demo's end.
5. Actors, sound effects and music the scenes name; the chapter card; checks.
