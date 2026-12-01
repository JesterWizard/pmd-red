# Sky demake: chapter 11, "Grovyle the Thief"

`chapter_status.py --chapter 11` means EoS's M13 scripts: EoS's in-game
chapter 11, "Grovyle the Thief" (its card is in m13a0101). The morning after
the beach, Bidoof rushes in: a Time Gear has been stolen, and the thief is
Grovyle. Dusknoir offers to help; the guild plans its search, and the team
crosses Northern Desert to its end, where quicksand hides the way on. That
night's report and the next morning's plan end in the hero's vision of the
place: the scenario is (14, 6), where the demo now ends (EoS's next step is
Quicksand Cave, its chapter 12).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 11` (every M13 scene ported; m13a0201 is empty in EoS; the
townsfolk's um13 talks are in the free roam).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M13_01 | (14, 0): EVENT_DIVIDE after m12a1201 | m13a0101 (G01P03A: the card, the news, (14, 1)), m13a0104 (T01P01A); the free roam in the square |
| EVENT_M13_02 | the crossroads at (14, 1) | m13a0201 (empty: no story dungeon yet) |
| EVENT_M13_03 | the guild's door at (14, 1) (G01P01A um1301) | m13a0301 (the meeting, (14, 2)), m13a0302 (S01P01A: Chatot's map), m13a0303 (the teams); B1F |
| (the address) | leaving the crew room at (14, 2) | c00a0101 alone; (14, 3) |
| EVENT_M13_04 / _06 | the crossroads' "Northern Desert" | at (14, 2) / (14, 3) m13a0401 (D13P11A: (14, 4)), later m13a0601; into Northern Desert |
| EVENT_M13_05A / _05B | fainted in Northern Desert; the next address at (14, 4) | m13a0501, dinner, the morning; c00a0101, m13a0502 |
| EVENT_M13_07 | Northern Desert cleared | m13a0701 (D14P11A: the desert's end, (14, 5)), m13a0801 (the report), dinner, c00a0301 (the night), c00a0201 (the morning) |
| EVENT_M13_09 | leaving the crew room at (14, 5) | m13a0901, m13d0712 (D14P11A: the vision), m13a0903 ((14, 6)); the demo's end |

## How it is built

- **Dungeon**: EoS's Northern Desert (20) on Red's Magma Cavern
  (`DUNGEON_ENTER` 17): EoS floors (1F-15F, going up), spawns, items, floor
  properties, music ("Northern Desert" 971) and two tilesets: EoS 17 on 1F-7F
  (Red id 0x0B), 18 on 8F-15F (0x15), both Ground camouflage, no water.
  `struct SkyDungeon` (src/sky_story.c) has a second tileset from a given
  floor for it.

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 20 sNorthernDesert > src/data/sky_northern_desert_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 17 sNorthernDesert > src/data/sky_northern_desert_tileset.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 18 sNorthernDesertDeep > src/data/sky_northern_desert_deep_tileset.h
  ```

  After it `SKY_CH11_GETOUT_EVENT` runs (its scriptID3 in src/code_80A26CC.c).
- **Maps**: `MAP_SKY_NORTHERN_DESERT` (D13P11A), `MAP_SKY_QUICKSAND_CAVE_WAY_IN`
  (D14P11A, its palette animation kept); the guild's B1F and B2F, Treasure
  Town's square, the crossroads and the world map under gs192 ids
  (`MAP_SKY_*_CH13`, made with the new `tools/add_sky_map_alias.py`).
  Station: gs192 (Red's Hill of the Ancients slot,
  `src/ground_data_d07p02_station.c`),
  [`events/sky/scenes/sky_d07p02_scenes.scene`](../../events/sky/scenes/sky_d07p02_scenes.scene):

  ```bash
  python3 tools/event_editor/ch11/station.py EOS.nds   # eos_import.py --chapter11-station + its touches
  ```

  Its touches: m13a0104's moves of Treasure Town's folk (the free roam's) and
  m13a0101's turn of Zubat (not in the scene) as comments; `dungeon_mode()`
  as comments (the crossroads' list opens Northern Desert by the scenario);
  Dusknoir's emotes without their `WAIT_EFFECT`; EoS's calls with no GBA
  counterpart as comments. The world map's Northern Desert mark is EoS's
  MAP_MARKER_PLACEMENTS 21 (`WORLD_MAP_MARKS` in eos_import.py).
- **World map**: levels 2 and 3 (below, "The world map's levels").
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 11 card over
  V03P12A (168, 128); `CHAPTER_TITLE_COUNT` is 11 in the sky build.
- **Cutaway**: `GROVYLE_PICTURE` (25), Grovyle's picture at the meeting (EoS
  V13P01A, over the guild's B1F: 480 tiles, as the board pictures).
- **Sound**: EoS se 0x1A0D (the guild's crowd, loops) as slot 596; music: the
  Sky Jukebox's "Rising Fear" (970) and "Northern Desert" (971).
- **Flow**: [`src/data/ground/sky/sky_ch11_events.h`](../../src/data/ground/sky/sky_ch11_events.h)
  in Red's `EVENT_M01E04B_L000` .. `_L005` (Red's own chapter of them is
  never reached in the sky build). Chapter 10b's beach (m12a1201) goes on with
  `SKY_CH11_ARRIVAL_EVENT`; EVENT_DIVIDE_SECOND at (14, 0) plays it, any other
  (14, x) is the free roam. The gate's way into the guild runs
  `SKY_CH11_GUILD_EVENT` at (14, 1); the crossroads' list has Northern Desert
  first from (14, 2) (Amp Plains is a plain run after chapter 10b); leaving
  the crew room runs `SKY_CH10_ADDRESS_EVENT`, which sets (14, 3) at (14, 2),
  plays m13a0502 at (14, 4) and `SKY_CH11_VISION_EVENT` (no address) at
  (14, 5). A save from the old demo end at (14, 0) goes on with chapter 11.

## Free roam

`tools/event_editor/ch11/free_roam_splice.py` (after `ch3/free_roam.py`,
which now has chapter 11's sets):

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch11/free_roam_splice.py EOS.nds
```

- EoS's um13 sectors 1 ((14, 1)), 2 ((14, 2)) and 4 (from (14, 3)) in the
  guild and Treasure Town; Spinda's Café (sector 1), the Hot Spring (2 / 4)
  and Sharpedo Bluff (2) as sectors of their own.
- The gate's way into the guild (EoS G01P01A um1301) runs
  `SKY_CH11_GUILD_EVENT` at (14, 1).

## The world map's levels

EoS's world map has eight levels, each with fewer clouds: S01P01A's eight
21x14-chunk panels, row by row. `MAP_SKY_WORLD_MAP` is level 1 (chapter 5);
`MAP_SKY_WORLD_MAP_2` (`--crop-chunks 21 0 21 14`: Fogbound Lake uncovered)
and `MAP_SKY_WORLD_MAP_3` (`--crop-chunks 0 14 21 14`: Northern Desert) are
levels 2 and 3 (`WORLD_MAP_LEVELS` in eos_import.py: `worldmap_SetLevel`
picks the panel, `worldmap_ChangeLevel` fades to the next one: the clouds
part). Chatot's map at the meeting (m13a0302) is level 2, as EoS's.

EoS shows a scene's top-screen world map over the scene: m13a0701's "The
clouds parted over the Northern Desert!" (level 2 to 3) and chapter 9's
m10a1213 "The clouds lifted from Fogbound Lake...!" (level 1 to 2) are groups
of their own on the world map (`tools/event_editor/world_map_tail.py`: gs192
group 16, gs189 group 29), played after the scene.

## Differences from EoS

- EoS's clouds dissolve; the GBA fades between the two panels.

Checked and the same as EoS (not differences): no save is forced on the
night after Northern Desert (EVENT_M13_07's `$COMPULSORY_SAVE_POINT` 11
branch is never reached: no EoS script sets 11); the address at (14, 4) is
c00a0101's sector 2, whose only difference is its end (no fade, no free
roam: m13a0502 follows), as the GBA's.

## Crystal Cave and Crystal Crossing

EoS's chapters 12 and 13 only mention them: at the meeting Chatot sends
Bidoof, Dugtrio and Sunflora to Crystal Cave (m13a0301), Bidoof reports on
it (m13a0801), and Sunflora's talk in Treasure Town and at the crossroads
(um1301, (14, 2)-(14, 5)) says Dugtrio went off alone. Those lines are in.
The dungeons open later (EoS EVENT_M15_10_12, `dungeon_mode(24)`,
`dungeon_mode(25)`: EoS's chapter 13, after the demo), as do the townsfolk's
other Crystal lines (scenarios (15, 4) on).

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH11_START`: (14, 0), EVENT_M13_01.
- `... DEBUG_BOOT_SCENARIO=14,1`: the gate; `14,2`: the crossroads;
  `14,5`: Northern Desert just cleared (EVENT_M13_07).

## Tests

`scripts/cloud/sky_regression.sh --rom ch11gate --rom ch11desert --rom ch11end`
([`checks/chapter11.py`](../../scripts/cloud/sky_regression/checks/chapter11.py)):
`ch11gate` walks into the guild at (14, 1) (EVENT_M13_03 to B1F at (14, 2));
`ch11desert` takes the crossroads' Northern Desert (EVENT_M13_04 into the
dungeon at (14, 4)); `ch11end` plays EVENT_M13_07 to the morning at (14, 5)
and EVENT_M13_09 to the demo's end at (14, 6). `ch10b_clearing` now goes on
through EVENT_M13_01 to the square's free roam at (14, 1).
