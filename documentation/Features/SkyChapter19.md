# Sky demake: chapter 19 (in progress)

EoS's chapter 19 (its card is in `m24a0102`; internally chapter 23) is its
M24 scripts: the guild's farewell, the sea crossing past the hidden island,
the Hidden Land (EoS dungeon 38, 15 floors) and the approach up the
Temporal Tower (dungeon 39, 8 floors; its summit floor is dungeon 40,
played from M25). Nothing of it is in the game yet; the demo ends at
(23, 4) ([SkyChapter18.md](SkyChapter18.md)). This is the port's plan.

## What plays (EoS `unionall.ssb`, EVENT_M24_*)

| Coroutine | Scripts, in order | Ends on |
|---|---|---|
| EVENT_M24_01_03 (guild branch) | m24a0102 (G01P01C, the card), m24a0103 (G01P04C), m24a0104 (V23P01A), m24a0105 (G01P04C), m24a0106 (V24P01A), m24a0107 (G01P04C), m24a0108 (V24P01A), m24a0109 (G01P04C), m24a0110 (P10P01A), m24a0111 (G01P04C), then the bit-8 branch below | |
| EVENT_M24_01_03 (bit-8 branch) | m24a0201 (V24P09A), m24a0202 (V24P02A), m24a0204 (V24P04A), m24a0205 (V24P03A), m24a0206 (V24P05A), m24a0207 (V24P06A), m24a0301 (D27P11A) | free roam on D27P11A |
| EVENT_M24_04 | m24a0401 (D27P11A) | free roam on D27P11A |
| EVENT_M24_05 | m24a0501 (D27P11A) | free roam on D27P11A |
| EVENT_M24_06 | m24a0601 (D28P21A) | free roam on D28P21A |
| EVENT_M24_07 | m24a0701 (D28P21A) | free roam on D28P21A |
| EVENT_M24_08 | m24a0801 (D28P31A), m24a0802 (D28P32A), m24a0803 (D28P33A), m24a0804 (D28P44A) | |
| EVENT_M24_09 | m24a0901 (D28P21A) | free roam on D28P21A |
| EVENT_M24_10 | m24a1001 (D28P44A) | |
| EVENT_M24_11 | m24a1201 (D27P11A, fainted in dungeon 38) / m24p1101 (D01P11A, fainted elsewhere) | free roam |

`chapter_status.py --chapter 19` covers the M24 set (84 scripts incl. the
um24 station talk; `--chapter 19` is registered in `CHAPTER_SCRIPTS`).

## Maps

Converted with `tools/convert_eos_ground_map.py` (stems `EV…`), registered
with `tools/add_sky_ground_map.py` on the chapter's station (gs204, Red's
Magma Cavern entry slot, as gs201–203 took the Mt. Freeze slots):

| EoS | GBA map (planned) | Notes |
|---|---|---|
| V24P01A | SKY_NIGHT_SEA_CH19 | night sea view (m24a0106/0108); animated BPA kept |
| V24P02A | SKY_DAY_SEA_CH19 | day sea view (m24a0202); animated BPA kept |
| V24P03A | SKY_LAPRAS_SIDE_CH19 | Lapras close-up strip the camera tracks along (m24a0205) |
| V24P04A | SKY_CALM_SEA_CH19 | calm day sea (m24a0204); BPA has 12 frames, converted `--no-stream-anim` |
| V24P05A | SKY_HIDDEN_LAND_FAR_CH19 | the hidden island appearing through cloud (m24a0206) |
| V24P06A | SKY_HIDDEN_LAND_CLIFF_CH19 | the island's cliff close up (m24a0207) |
| V24P09A | SKY_SEA_HORIZON_CH19 | day sea horizon (m24a0201); animated BPA kept |
| D27P11A | SKY_HIDDEN_LAND | the Hidden Land's shore/entrance ground |
| D28P21A | SKY_TEMPORAL_TOWER | the Temporal Tower's entrance ground |
| D28P31A | SKY_TEMPORAL_TOWER_MID | tower interior scene level |
| D28P32A | SKY_TEMPORAL_TOWER_UP | tower interior scene level |
| D28P33A | SKY_TEMPORAL_TOWER_PEAK | tower peak approach scene level |
| D28P44A | SKY_TEMPORAL_SUMMIT | the summit scene level (M25 continues here) |

G01P01C/G01P04C (guild at night), V23P01A, P10P01A and D01P11A already
have GBA maps from earlier chapters.

## Dungeons

From EoS's arm9 dungeon list (`mappa_s.bin`):

| EoS | Name | Floors | Mappa list |
|---|---|---:|---|
| 38 | Hidden Land | 15 | 25, from 0 |
| 39 | Temporal Tower | 8 | 25, from 15 |
| 40 | (the tower's summit floor; M25) | 1 | 25, from 23 |

Red slots, floors (`tools/make_sky_dungeon_floors.py`), tilesets
(`tools/convert_eos_dungeon_tileset.py`) and music to be chosen as in
chapter 18; the ROM has ~1.3 MB free, so tileset/floor budgets need
checking first.

## To do

1. Register the V24 views and D27/D28 grounds (above); station gs204:
   `eos_import.py --chapter19-station` and `tools/event_editor/ch19/station.py`,
   following chapter 18's (placeholder group 0, hand touches in the wrapper).
2. Event scripts (`sky_ch19_events.h`) hooking EVENT_M24_* after chapter
   18's save handover, Continue, and the demo's end move.
3. Dungeons 38/39 (floors, tilesets, music; boss/fixed floors if any in
   M24's scenes), actors/sounds the scenes name, regression checks
   (`chapter19.py`), debug scenes list, and this doc's Tests section.
