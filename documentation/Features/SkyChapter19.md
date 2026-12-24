# Sky demake: chapter 19

EoS's chapter 19 (its card is in `m24a0102`; internally chapter 23) is its
M24 scripts: the guild's farewell, the sea crossing past the hidden island,
the Hidden Land (EoS dungeon 38, 15 floors), the Hidden Highland (dungeon
39, 8 floors) and the climb to the summit, where EoS 40's floor waits
(Dusknoir's ambush; clearing it is chapter 20's start). It plays end to
end from chapter 18's last scene ([SkyChapter18.md](SkyChapter18.md));
the demo's end now sits after EoS 40.

Remaining: chapter 20 (not started), and the differences listed under
"Compared with EoS".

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
| EVENT_M24_11 | m24a1201 (D27P11A) / m24p1101 (D01P11A), EoS's rescue path | free roam |

A defeat in the Hidden Land plays EVENT_M24_05 (m24a0501).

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
| 39 | Hidden Highland | 8 | 25, from 15 |
| 40 | Old Ruins (the summit floor: Dusknoir and six Sableye) | 1 (fixed) | 25, from 23 |

The GBA names them "Hidden Land", "Hidden Highland" and "Old Ruins"
(`src/strings.c`). Two rules the floors depend on (checked by `ch19_floors`):

* A generated floor needs a tileset id below 64: from 64 up the game draws a
  pre-drawn boss room, so the floor comes out black. The Hidden Land and the
  Highland use 0x38 and 0x39.
* In a fixed room, code 22 is the leader's team slot. A boss on it moves the
  slot, and the leader starts outside the room
  (`sky_temporal_summit_floors.h` is hand-adjusted; rerunning
  `make_sky_dungeon_floors.py` would bring the clash back).

## Compared with EoS

Every M24 scene was played on both games and compared.

* Grovyle is with the team in the three dungeons, as a guest
  (`SkyStory_AddGuestMember`, src/sky_story.c): the partner's level and stats,
  Leaf Blade, Quick Attack, Fury Cutter and Detect. Grovyle is never added to
  the recruited list.
* The dungeons borrow Red's entries, but not their rules: the team keeps its
  level and money (`src/dungeon_info.c`; Joyous Tower resets to Lv. 1).
* The summit fight's bosses use fixed-room codes 16 and 18. Code 17 is Red's
  Diglett slot, which cannot be hit, so a boss on it leaves the fight
  unwinnable (`ch19_floors`).
* m24a0204: the gap in time's glow is `src/sky_portal_glow.c`
  (`SKY_PORTAL_GLOW`), a checkerboard drawn from code; EoS blends it and it
  runs to the bottom of the screen.
* m24a0205: the shadow under Lapras holds its place on the screen on the DS,
  so there is a copy at each camera mark. It goes behind Lapras (the map's
  front layer) and the splashes take `SET_OBJ_FLAGS 0x80000`. Its navy is
  colour 1 of `v24p03a1.pal`.
* EoS's two-screen pictures play as GBA cutaways.

## Files and tests

* Station gs204: `eos_import.py --chapter19-station`,
  `tools/event_editor/ch19/station.py` (groups 30/31 are the D27/D28 free
  roams). Event scripts: `src/data/ground/sky/sky_ch19_events.h`. Chapter
  18's end jumps to `SKY_CH19_START`; EoS 40 cleared goes to the demo end
  for now.
* Dungeons 38/39/40: floors `sky_hidden_land_floors.h`,
  `sky_temporal_tower_floors.h`, `sky_temporal_summit_floors.h`; EoS
  tilesets 42/43 and fixed-floor background `dungeon_bg8`
  (`sky_temporal_summit_tileset.h`), on Red's Far-Off Sea, Joyous Tower
  and Western Cave.
* Tests: `ch19_shore` (the crossing ashore), `ch19_ascent` (Highland
  cleared: the ascent into EoS 40), `ch19_beaten` (0701 back to the tower
  entrance's free roam).
* `ch19_floors` (static): the two floor rules above, and no summit boss on
  code 17.
* `ch19_levels`: the team enters the Highland at its own level.
* The scene file has hand fixes from the EoS comparison (each commented or
  noted in its commit): rerunning `tools/event_editor/ch19/station.py`
  would drop them.

## A scene's map must be on its own station

`SELECT_ENTITIES` loads actors from the station of the map the scene selected
(`src/map_script_table.c`), and `EXECUTE_SUBSTATION` runs the group on that
map's station. A map borrowed from another chapter's station needs an alias
(same files, this station), as `MAP_SKY_SHORE_NIGHT_CH19` and
`MAP_SKY_BRINE_PATTERN_CH19` do; without it the crossing reset the game.
