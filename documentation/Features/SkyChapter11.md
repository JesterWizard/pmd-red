# Sky demake: chapter 11, "Grovyle the Thief"

`chapter_status.py --chapter 11` means EoS's M13 and M14 scripts: EoS's
in-game chapter 11, "Grovyle the Thief" (its card is in m13a0101; chapter
12's is in m14a0901). The morning after
the beach, Bidoof rushes in: a Time Gear has been stolen, and the thief is
Grovyle. Dusknoir offers to help; the guild plans its search, and the team
crosses Northern Desert to its end, where quicksand hides the way on. That
night's report and the next morning's plan end in the hero's vision of the
place (14, 6). The team falls through the quicksand into Quicksand Cave,
crosses Quicksand Pit from its rest stop, and at the Underground Lake beats
Mesprit, who guards the Time Gear; the clouds lift over Quicksand Cave on the
world map. EoS's compulsory save 12 closes the chapter at (15, 3); chapter
12 (SkyChapter12.md) starts in m14a0901.

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 11` (every M13 and M14 scene up to m14a0804 ported; m13a0201 is
empty in EoS; the townsfolk's um13 / um14 talks are in the free roam).
`--scripts 13` / `--scripts 14` check one half.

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
| EVENT_M13_09 | leaving the crew room at (14, 5) | m13a0901, m13d0712 (D14P11A: the vision), m13a0903 ((14, 6)); the free roam on B2F |
| EVENT_M14_01 | the crossroads' "Quicksand Cave" at (14, 6) | m14a0101 (D14P11A: (15, 1)), m05d0334 (the waterfall's vision again), m14a0112, m14a0103 (D14P12A: the fall); into Quicksand Cave |
| EVENT_M14_03 | the crossroads' "Quicksand Cave" at (15, 1) - (15, 3) | m14a0301; into Quicksand Cave |
| EVENT_M14_02A | fainted in Quicksand Cave | m14a0201 (B1F), dinner, the morning |
| (the rest stop) | Quicksand Cave cleared | D15P21A's free roam |
| EVENT_M14_05 | the rest stop's way on | m14a0501 ("Yes": (15, 2) the first time; into Quicksand Pit) |
| EVENT_M14_04 | fainted in Quicksand Pit or at the lake | m14a0401; the rest stop |
| EVENT_M14_06 / _07 | Quicksand Pit cleared at (15, 2) / later | m14a0601 (D15P41A: Mesprit, (15, 3)) / m14a0701; into Underground Lake |
| EVENT_M14_08_09 | Mesprit beaten | m14a0801, m14a0802 / m14a0803 (V14P03A / V14P04A: time stops), m14a0804, the world map (level 3 to 4), EoS's save 12; chapter 12 |
| (the address) | leaving the crew room at (15, x) | m14a0202 |

## How it is built

- **Dungeon**: EoS's Northern Desert (20) on Red's Magma Cavern
  (`DUNGEON_ENTER` 17): EoS floors (1F-15F, going up), spawns, items, floor
  properties, music ("Northern Desert" 971) and two tilesets: EoS 17 on 1F-7F
  (Red id 0x0B), 18 on 8F-15F (0x15), both Ground camouflage, no water.
  `struct SkyDungeon` (src/sky_story.c) has a second tileset from a given
  floor for it.

  The M14 dungeons, on Red's slots of the same chapter's
  `SkyStory_IsChapter11Dungeon`:

  | EoS | Red slot (`DUNGEON_ENTER`) | Floors | Tileset |
  |---|---|---|---|
  | Quicksand Cave (21) | Sky Tower's summit (20) | B1F-B10F | EoS 19 (Red 0x2C) |
  | Quicksand Pit (22) | Uproar Forest (42) | B1F-B10F | EoS 20 (0x34) |
  | Underground Lake (23) | Howling Forest (53) | a fixed floor (20x20), Mesprit L42 (boss 16) | EoS bg 4 (0x45) |

  They go down (`SkyStory_IsChapter11DungeonGoesUp` is Northern Desert's
  alone); EoS's chasm tiles (0x0A) are walls (`make_sky_dungeon_floors.py`).
  Mesprit's floor cutscene is `src/dungeon_cutscene_underground_lake.c`
  (Steam Cave peak's, `CUTSCENE_UNDERGROUND_LAKE`). Music: the Sky Jukebox's
  "Quicksand Cave" (972) and "Quicksand Pit" (973).

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 20 sNorthernDesert > src/data/sky_northern_desert_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 17 sNorthernDesert > src/data/sky_northern_desert_tileset.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 18 sNorthernDesertDeep > src/data/sky_northern_desert_deep_tileset.h
  ```

  After it `SKY_CH11_GETOUT_EVENT` runs (its scriptID3 in src/code_80A26CC.c).
- **Maps**: `MAP_SKY_NORTHERN_DESERT` (D13P11A), `MAP_SKY_QUICKSAND_CAVE_WAY_IN`
  (D14P11A, its palette animation kept), `MAP_SKY_QUICKSAND_CAVE` (D14P12A,
  `--crop-chunks 5 1 13 12`: whole, its 2229 tiles were streamed and the
  falling sand's BPA stood still; cropped to what m14a0103 shows, 772 tiles,
  the BPA flows as EoS's, `ED1412A1.bpa`. m14a0103's camera and actors move by
  (-120, -24) px, in `tools/event_editor/ch11/station.py`. Its upper layer is
  the sand strands, which EoS draws over the team: this map alone keeps
  actors behind the front layer, `GroundSprite_ActorsBehindFrontLayer` in
  src/ground_sprite.c),
  `MAP_SKY_UNDERGROUND_LAKE` (D15P41A), `MAP_SKY_UNDERGROUND_LAKE_VIEW` /
  `_VIEW_2` (V14P03A / V14P04A: their upper layers alone, `--upper-only`:
  opaque everywhere, and both layers do not fit one view), `MAP_SKY_WORLD_MAP_4`;
  `MAP_SKY_QUICKSAND_REST_STOP` (D15P21A, D10P21A's layout with its own
  dungeon's tileset, "Quicksand Pit"; `_CH3` for its free roam on gs181); the
  guild's B1F and B2F, Treasure Town's square, the crossroads, the waterfall
  and the world map under gs192 ids (`MAP_SKY_*_CH11`, made with
  `tools/add_sky_map_alias.py`).
  Station: gs192 (Red's Hill of the Ancients slot,
  `src/ground_data_d07p02_station.c`),
  [`events/sky/scenes/sky_d07p02_scenes.scene`](../../events/sky/scenes/sky_d07p02_scenes.scene):

  ```bash
  python3 tools/event_editor/ch11/station.py EOS.nds   # eos_import.py --chapter11-station + its touches
  ```

  Its touches: m13a0104's moves of Treasure Town's folk (the free roam's) and
  m13a0101's turn of Zubat (not in the scene) as comments; `dungeon_mode()`
  as comments (the crossroads' list opens Northern Desert by the scenario);
  Dusknoir's emotes without their `WAIT_EFFECT`; m14a0103's drops land
  straight below and its getting up (a looping pose) is a `WAIT`; m14a0501's
  "Yes" sets (15, 2) the first time (EoS's else branch); m14a0804's save left
  kept (EoS's save 12, with the world map as group 33); EoS's calls with no GBA counterpart as comments. The world map's Northern Desert mark is EoS's
  MAP_MARKER_PLACEMENTS 21 (`WORLD_MAP_MARKS` in eos_import.py).
- **World map**: levels 2, 3 and 4 (below, "The world map's levels").
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 11 card over
  V03P12A (168, 128); `CHAPTER_TITLE_COUNT` is 11 in the sky build.
- **Cutaway**: `GROVYLE_PICTURE` (25), Grovyle's picture at the meeting (EoS
  V13P01A, over the guild's B1F: 480 tiles, as the board pictures);
  `UNDERGROUND_LAKE` (26), EoS V14P01A (the lake at m14a0601).
- **Actor**: Mesprit (`SKY_LIVES_MESPRIT` 234), its EoS sprite uncropped
  (`convert_eos_wan_to_ax.py ... --max-tiles 0`) in two body-size units
  (`SkyStory_SpriteUnits`, as Dusknoir's three).
- **Sound**: EoS se 0x1A0D (the guild's crowd, loops) as slot 596; for M14
  0x1405 (597), 0x1C01-0x1C02 (598-599), 0x1C03-0x1C06 (314-317) and 0x1F03
  (318) in Red's empty slots (`tools/eos_music/sky_red_se_map.py`); music: the
  Sky Jukebox's "Rising Fear" (970) and "Northern Desert" (971).
- **Flow**: [`src/data/ground/sky/sky_ch11_events.h`](../../src/data/ground/sky/sky_ch11_events.h)
  in Red's `EVENT_M01E04B_L000` .. `_L005` (Red's own chapter of them is
  never reached in the sky build). Chapter 10b's beach (m12a1201) goes on with
  `SKY_CH11_ARRIVAL_EVENT`; EVENT_DIVIDE_SECOND at (14, 0) plays it, any other
  (14, x) is the free roam. The gate's way into the guild runs
  `SKY_CH11_GUILD_EVENT` at (14, 1); the crossroads' list has Northern Desert
  (its cursor) from (14, 2) (Amp Plains is a plain run after chapter 10b); leaving
  the crew room runs `SKY_CH10_ADDRESS_EVENT`, which sets (14, 3) at (14, 2),
  plays m13a0502 at (14, 4) and `SKY_CH11_VISION_EVENT` (no address) at
  (14, 5). A save from the old demo end at (14, 0) goes on with chapter 11;
  one from the end at (14, 6) goes on with the next morning.
- **M14 flow**: `SKY_QUICKSAND_CAVE_ENTER_EVENT` (`EVENT_M01E04B_L006`, the
  crossroads' list has Quicksand Cave (its cursor) from (14, 6); by EoS's ranges:
  EVENT_M14_01 at (14, 6) - (15, 0), EVENT_M14_03 at (15, 1) - (15, 3), a
  plain run from (15, 4)),
  `SKY_QUICKSAND_WAY_ON_EVENT` (`_L007`, the rest stop's way on), and
  `SKY_CH11_GETOUT_EVENT` after each of the three dungeons (table above).
  The address at (15, 0)-(15, 3) is m14a0202 (no c00a0101). After Mesprit,
  EoS's save 12 at (15, 3), then chapter 12 (`SKY_CH12_MORNING_EVENT`).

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
- From (15, 0) EoS's um14 sector 2 (Treasure Town, the guild, Spinda's Café,
  the Hot Spring); the camp at the rest stop is
  `tools/event_editor/ch11/camp.py` (group 74).

## The world map's levels

EoS's world map has eight levels, each with fewer clouds: S01P01A's eight
21x14-chunk panels, row by row. `MAP_SKY_WORLD_MAP` is level 1 (chapter 5);
`MAP_SKY_WORLD_MAP_2` (`--crop-chunks 21 0 21 14`: Fogbound Lake uncovered)
`MAP_SKY_WORLD_MAP_3` (`--crop-chunks 0 14 21 14`: Northern Desert) and
`MAP_SKY_WORLD_MAP_4` (`--crop-chunks 21 14 21 14`: Quicksand Cave) are
levels 2 to 4 (`WORLD_MAP_LEVELS` in eos_import.py: `worldmap_SetLevel`
picks the panel, `worldmap_ChangeLevel` fades to the next one: the clouds
part). Chatot's map at the meeting (m13a0302) is level 2, as EoS's.

EoS shows a scene's top-screen world map over the scene: m13a0701's "The
clouds parted over the Northern Desert!" (level 2 to 3), m14a0804's "The
clouds lifted over Quicksand Cave...!" (3 to 4) and chapter 9's
m10a1213 "The clouds lifted from Fogbound Lake...!" (level 1 to 2) are groups
of their own on the world map (`tools/event_editor/world_map_tail.py`: gs192
groups 32 and 33, gs189 group 29), played after the scene.

## The clouds part

`worldmap_ChangeLevel(n)` is `SKY_CLOUDS_PART level=n`, `WAIT 40`,
`SKY_CHANGE_GROUND` to the level's panel, the camera, `WAIT 40`. The panels
share their land layer and palettes, so only the cloud layer (BG2) changes:
OBJ-window blocks over the cells that differ
(`src/data/sky_cloud_dissolve.h`, `tools/make_sky_cloud_dissolve.py`) hide
BG2 there in a growing 8x8 Bayer dither, the panel is swapped without
GroundMap_Select's blank frames (`GroundMap_SkySwapPanel`), and the dither runs
back as the new edges form (`src/sky_world_map.c`). The old picture stays up
while the new panel loads: the tile streamer keeps each shown slot whose pixels
the new tile has and puts the others in slots not on screen (`AdoptPicture`,
`src/ground_bg_tile_stream.c`), so no tile is overwritten while it is shown.

## Differences from EoS

- EoS's clouds dissolve smoothly; the GBA's dissolve is an ordered dither
  (below).
- m14a0802 / m14a0803's time stop (`supervision_SpecialActing(17)` /
  `(18)`, until `(3)`): EoS sweeps a jagged cyan-white lightning bolt, with
  sparks, dotted rings and a glowing ball, across the picture at about 3 px a
  frame (leftwards in m14a0802, rightwards in m14a0803), and the picture behind
  the bolt is grey stone. The GBA draws the bolt (`SKY_TIME_STOP dir=1 / 2`,
  then `dir=0`: src/sky_scream.c's modes 3 / 4, its pixels generated at run
  time), but greys the *whole* picture as the bolt crosses
  (palette_fade_util.c's `SKY_TINT_STONE` levels): V14P03A / V14P04A use 13 of
  the 16 BG palettes, so there is no room for a grey copy on one side of the
  bolt. The bolt is 16 px wide (EoS's swings wider). `ch11/station.py` puts the
  commands in.
- m14a0103's slide heights are not drawn.
- V14P04A's first frame (m14a0803's `screen_FadeIn` of 0 frames) shows
  garbled tiles in its top 64 lines for one frame (streamed tiles not yet
  loaded); it did before the time stop too.

The flashbacks' `screen_FlushOut(.., 8, 0, 0, 0)` (m13d0712, m14d0122 at the
desert's end) warm the scene in EoS (melonDS: G x3/4, B x1/2):
`SKY_VISION_TINT_WARM`; m05d0334 (chapter 5's vision again, kind 8) too. They were drawn black.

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
  `14,5`: Northern Desert just cleared (EVENT_M13_07); `14,6`: the crossroads
  (Quicksand Cave); `15,2`: Quicksand Pit's rest stop; `15,3`: Quicksand Pit
  just cleared (EVENT_M14_06: Mesprit).

## Tests

`scripts/cloud/sky_regression.sh --rom ch11gate --rom ch11desert --rom ch11end --rom ch11quick --rom ch11rest --rom ch11lake`
([`checks/chapter11.py`](../../scripts/cloud/sky_regression/checks/chapter11.py)):
`ch11gate` walks into the guild at (14, 1) (EVENT_M13_03 to B1F at (14, 2));
`ch11desert` takes the crossroads' Northern Desert (EVENT_M13_04 into the
dungeon at (14, 4)) and clears it with the debug menu's R+B (`ch11_desert_rb`:
EVENT_M13_07 to the morning at (14, 5), as a real clear); `ch11end` plays EVENT_M13_07 to the morning at (14, 5)
and EVENT_M13_09 to B2F's free roam at (14, 6); `ch11quick` takes the
crossroads' Quicksand Cave (EVENT_M14_01's four scenes into the dungeon at
(15, 1)), then clears it with the debug menu's R+B (`ch11_quicksand_rb`: out
to the rest stop's free roam at (15, 1), as a real clear); `ch11rest` takes the rest stop's way on (m14a0501 to Quicksand Pit
at (15, 2)) and clears it with R+B (`ch11_quicksand_pit_rb`: EVENT_M14_06 into
Underground Lake at (15, 3)); `ch11lake` plays EVENT_M14_06 into Underground Lake, beats
Mesprit (`ch11_mesprit`) and plays EVENT_M14_08_09 to its save at (15, 3)
(`ch11_time_stop`: m14a0802's bolt leftwards, m14a0803's rightwards, each to
full stone, off by the world map);
Continued, chapter 12 (`ch12_morning`). `ch10b_clearing` now goes on through EVENT_M13_01 to the square's
free roam at (14, 1).
