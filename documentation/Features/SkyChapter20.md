# Sky demake: chapter 20 (in progress)

EoS's chapter 20 (its card, "The Last Adventure", is in `m25a0401`;
internally chapter 24) is its M25 scripts: the confrontation with Primal
Dialga at the summit, the Rainbow Stoneship flight, and the climb of the
Temporal Tower, its Spire and Pinnacle. It continues chapter 19
([SkyChapter19.md](SkyChapter19.md)): EoS 40 cleared hands over at
scenario (26, 0).

## What plays (EoS `unionall.ssb`, EVENT_M25_*)

| Coroutine | Scripts, in order | Ends on |
|---|---|---|
| EVENT_M25_01_05 | m25a0101, m25a0201, m19d0612 (P08P01A), m25a0203 (D28P44A); then m25a0301 (D28P33A), m25a0302 (D28P44A, Dialga), m25d0212, m25a0304, m25d0322, m25a0306, m25a0401 (D28P33A; the card), m25a0402 (P12P01A), m25a0404 (P12P02A), m25a0405 (P13P01A), m25a0501 (D29P11A) | free roam on D29P11A |
| EVENT_M25_06 | m25a0601 (D29P11A) | enters dungeon 41 from inside the scene |
| EVENT_M25_07 | m25a0701 (D29P11A, beaten in 41) | free roam on D29P11A |
| EVENT_M25_08 | m25a0801 (D30P21A; 41 cleared) | free roam on D30P21A |
| EVENT_M25_09 | m25a0901 (D30P21A) | enters dungeon 42 from inside the scene |
| EVENT_M25_10 | m25a1001 (D30P21A; beaten in 42/43) | free roam on D30P21A |
| EVENT_M25_11 | m25a1101 (D30P41A; 42 cleared) | enters dungeon 43 from inside the scene |
| EVENT_M25_12 | m25a1201 (D30P41A; 42 cleared again) | enters dungeon 43 from inside the scene |

Dungeon 43 cleared: scenario (27, 0) and EVENT_DIVIDE — chapter 21
(M26, the epilogue), not yet ported.

The bit-8 branch of EVENT_M25_01_05 (after a beating in EoS 40) skips
m25a0101/0201/0203; the event script branches on the scenario like
chapter 19's tower way-on.

Dialga (m25a0302, m25a1101) holds to the one-screen approximation
documented in [SkyChapter15.md](SkyChapter15.md): EoS shows the
top-screen picture and the ground actor on separate screens; the GBA
sequentializes them (cutaways V25P03A/V25P04A, actor
`SKY_LIVES_DARK_DIARUGA`).

## Maps

On station gs205 (Red's Magma Cavern Mid slot), converted with
`tools/convert_eos_ground_map.py` and registered with
`tools/add_sky_ground_map.py`:

| EoS | GBA map | Notes |
|---|---|---|
| D29P11A | SKY_RAINBOW_STONESHIP | the Stoneship's ground (0501, way-on 0601, beaten 0701) |
| D30P21A | SKY_TEMPORAL_APPROACH | mid-climb ground (0801, way-on 0901, beaten 1001) |
| D30P41A | SKY_PINNACLE_APPROACH | the pinnacle approach (1101, 1201) |
| P12P01A | SKY_CLOUD_SEA_CH20_1 | climb picture ground (0402) |
| P12P02A | SKY_CLOUD_SEA_CH20_2 | climb picture ground (0404) |
| P13P01A | SKY_TOWER_CLOUDS_CH20 | climb picture ground (0405) |

D28P44A (SKY_TEMPORAL_SUMMIT), D28P33A/C (SKY_TEMPORAL_TOWER_PEAK) and
P08P01A (SKY_DUSK_FOREST_CLEARING) already have GBA maps. Top-screen
pictures are cutaways V25P01A–V25P04A (`events/sky/cutaways.cfg`).

## Dungeons

From EoS's arm9 dungeon list (`mappa_s.bin` list 26):

| EoS | Name | Floors | Mappa list | Red slot | Tileset |
|---|---|---|---|---|---|
| 41 | Temporal Tower | 13 | 26, from 0 | Buried Relic | EoS 45 on 0x3A |
| 42 | Temporal Spire | 10 | 26, from 13 | Northern Range | EoS 46 on 0x3C |
| 43 | Temporal Pinnacle | 1 (fixed: Dialga) | 26, from 23 | Marvelous Sea | dungeon_bg9 on 0x4B |

Floors: `sky_temporal_main_floors.h`, `sky_temporal_spire_floors.h`,
`sky_temporal_pinnacle_floors.h` (`tools/make_sky_dungeon_floors.py`).
Music: MUS_SKY_TEMPORAL_TOWER / _SPIRE / _PINNACLE (995/996/997).

## Map aliases

A scene's cast and objects come from the station of the **map** it selects
(`gMapScriptTable`), so every map gs205's scenes select has to be on gs205. A map
another chapter owns gets a `_CH20` alias (same map files) in
`ground_map.h`, `ground_map_conversion_table.c` and `map_script_table.c`.

## Files and tests

* Station gs205: `eos_import.py --chapter20-station`,
  `tools/event_editor/ch20/station.py` (22 scene groups; the D29/D30
  free roams are groups 23/24: way-on and rock, no talks — EoS has none
  on either level in this chapter).
* Event scripts: `src/data/ground/sky/sky_ch20_events.h`. Chapter 19's
  EoS 40-cleared return jumps to `SKY_CH20_START` at (26, 0); EoS 43
  cleared sets (27, 0) and goes to the demo end (chapter 21).
* Tests: `ch20_stoneship` (the start to the Stoneship's free roam),
  `ch20_arrival` (Tower cleared: m25a0801), `ch20_beaten` (beaten in 41:
  m25a0701), plus the ROMs' `sprites_linked` checks.
