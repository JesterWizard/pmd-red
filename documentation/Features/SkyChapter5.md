# Sky demake: chapter 5 (in progress)

Explorers of Sky's chapter 5: the guild's expedition to the Waterfall Cave.
Chatot shows the waterfall on the map, the hero's vision there (the
dimensional scream: a Pokémon pushing through the falls), the cave behind
the waterfall, its depths, the Hot Spring it leads to, "That shape...", and
Wigglytuff's fury that night. Chapter 5 is scenario (6, x); EoS's chapter 6
starts at (7, 0), where the demo will end.

Same pipeline as chapters 3 and 4 (SkyChapter3.md, SkyChapter4.md). Read
from the ROM: `tools/event_editor/chapter_status.py baserom.nds --chapter 5`
lists 36 acting scripts (m05a*, m05d*: ~380 lines) and 27 station talk
scripts (um05*); unionall's coroutines are EVENT_M05_01_02, _03, _04, _05
and _06_09.

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M05_01_02 | leaving the crew room at (6, 0) | m05a0101 (G01P04A), m05a0102 (V05P01A), m05a0103 (V05P02A), m05a0104 (G01P04A); then m05a0202 (S01P01A: the world map) and m05a0203 (G01P04A) until the team understands (sub-scenario 1 repeats) |
| EVENT_M05_03 | entering the dungeon at (6, 4) (ENTER_SCENARIO_DUNGEON) | m05a0301 (D04P11A), c00a0701 / m05d0314 / c00a1701 (the scream), m05a0302 (D04P12A), m05a0303, m05a0304 |
| EVENT_M05_05 | entering again at (6, 5) | m05a0501 (D04P11A), m05a0502 (D04P12A) |
| EVENT_M05_04 | fainted in the dungeon (EVENT_DIVIDE with flag 3) | m05a0401 (G01P07A), then the day's end |
| EVENT_M05_06_09 | the dungeon cleared (GETOUT_SCENARIO_DUNGEON, dungeon 6) | m05a0601 (D04P31A), the scream (c00a0701, m05d0615, c00a1701, m05d0616), m05a0602 (V05P03A), m05a0603 / m05a0606 (P02P01A: the Hot Spring), m05a0604 (S01P01A), then m05a0701, m05d0314, m05d0614, m05a0704 (S02P01A), m05a0705, dinner, m05a0802-m05a0811 (the night, with chapter 3's m03d0312 / m03d0412), m05a0911 (G01P05C: Wigglytuff); EVENT_DIVIDE: chapter 6 (7, 0) |

## Plan

1. **Maps** (done): seven EoS levels converted (`tools/convert_eos_ground_map.py`),
   each pixel-identical to EoS's render (`--compare`) and registered with its
   render hash (`checks/maps.py`):

   | Map | EoS level | What |
   |---|---|---|
   | `MAP_SKY_WATERFALL` | D04P11A | the waterfall, outside |
   | `MAP_SKY_WATERFALL_CAVE` | D04P12A | the cave behind the waterfall |
   | `MAP_SKY_WATERFALL_CAVE_DEPTHS` | D04P31A | the cave's depths |
   | `MAP_SKY_HOT_SPRING` | P02P01A | the Hot Spring |
   | `MAP_SKY_WATERFALL_VISION` | V05P01A | the vision at the waterfall (grey) |
   | `MAP_SKY_WATERFALL_VISION_2` | V05P02A | the vision's leaves (grey) |
   | `MAP_SKY_HOT_SPRING_SKY` | V05P03A | the sky over the Hot Spring |

   Not maps: S04P01A (a black screen) and S02P01A (the scream's red
   backdrop) are drawn as in chapter 3 (src/sky_scream.c); V02P06A (the night
   sky) is EoS's top screen, left out as in chapters 1-4; S01P01A is EoS's
   world map (`worldmap_*` commands: camera, mark, arrow), which needs a small
   viewer of its own (with the scenes).
   The maps' station is gs184, Red's Sinister Woods entrance slot
   (`events/sky/scenes/sky_d04p01_scenes.scene`; group 0 is a placeholder).
2. **Actors, faces, music** (done):

   | Kind | No. | EoS actor | EoS md | Sprite | Palette |
   |---|---|---|---|---|---|
   | `SKY_LIVES_BELLSPROUT` | 193 | NPC_MADATSUBOMI | 69 | `gAxBellsproutsky` | 3 |
   | `SKY_LIVES_MANKEY` | 194 | NPC_MANKII | 56 | `gAxMankeysky` | 4 |
   | `SKY_LIVES_PRIMEAPE` | 195 | NPC_OKORIZARU | 57 | `gAxPrimeapesky` | 6 |
   | `SKY_LIVES_PONYTA` | 196 | NPC_PONIITA | 677 (female) | `gAxPonytasky` | 0 |
   | `SKY_LIVES_SANDSLASH` | 197 | NPC_SANDOPAN | 28 | `gAxSandslashsky` | 4 |
   | `SKY_LIVES_SCYTHER` | 198 | NPC_SUTORAIKU | 123 | `gAxScythersky` | 8 |
   | `SKY_LIVES_SLOWPOKE` | 199 | NPC_YADON | 79 | `gAxSlowpokesky` | 5 |
   | `SKY_LIVES_SLAKOTH` | 200 | NPC_NAMAKERO | 315 | `gAxSlakothsky` | 4 |
   | `SKY_LIVES_TORKOAL` | 201 | NPC_KOOTASU | 352 | `gAxTorkoalsky` | 6 |
   | `SKY_LIVES_ZANGOOSE` | 202 | NPC_ZANGUUSU | 363 | `gAxZangoosesky` | 5 |
   | `SKY_LIVES_CAMERUPT` | 203 | NPC_BAKUUDA | 951 (female) | `gAxCameruptsky` | 5 |
   | `SKY_LIVES_ELECTIVIRE` | 204 | NPC_EREKIBURU | 508 | `gAxElectivire` (Gen 4, regenerated) | 2 |
   | `SKY_LIVES_GALLADE` | 205 | NPC_ERUREIDO | 517 | `gAxGallade` (Gen 4, regenerated) | 10 |
   | `SKY_LIVES_WIGGLYTUFF_ANGRY` | 206 | NPC_DARK_PUKURIN | 555 | `gAxWigglytuffangrysky` | 0 |

   ```bash
   tools/convert_eos_wan_to_ax.py convert EOS.nds <md> <name>sky --ground-groups all   # Red species
   tools/convert_eos_wan_to_ax.py convert EOS.nds 508 electivire --ground-groups all    # Gen 4, in place
   ```

   Every palette is the converter's pick (error 0 for the Red species: their
   Red overworld palette). NPC_EREKIBURU is Electivire. The angry Wigglytuff
   (EoS's dark silhouette, md 555) is Wigglytuff on a sprite file of its own,
   `axw40`, sorted after `ax528` in `gMonsterFiles` (`SKY_EXTRA_AX_COUNT`;
   `sub_80A7428` opens it for its kind); it speaks with Wigglytuff's faces.
   Faces: EoS's, in `graphics/portraits_sky` (`tools/make_sky_gen4_portraits.py`);
   the female Camerupt and Ponyta have none of their own and use the species'.
   Music: EoS bgm0192 "That Shape", bgm0125 "Rain2" and bgm0128 "Stormy
   Ocean1" are story songs 79-81 (`tools/eos_music/convert_eos_bgm.py`);
   "Waterfall Cave" and "I Saw Something Again..." play the Sky Jukebox's
   conversions (955, 954); `MUS_SKY_*` in `include/sky_story.h`.
3. **The dungeon** (done): EoS's Waterfall Cave (dungeon 6) on Red's
   Sinister Woods slot (`DUNGEON_SINISTER_WOODS`, `SCRIPT_DUNGEON_SINISTER_WOODS`,
   named "Waterfall Cave" in the sky build):

   ```bash
   tools/make_sky_dungeon_floors.py EOS.nds 6 sWaterfallCave > src/data/sky_waterfall_cave_floors.h
   tools/convert_eos_dungeon_tileset.py EOS.nds 4 sWaterfallCave > src/data/sky_waterfall_cave_tileset.h
   ```

   - Eight floors, B1F-B8F (descending: `IsStairDirectionUp`), no fixed
     floor; EoS's spawns (Wooper, Tangela, Surskit, Psyduck, Poliwag, Lotad,
     Grimer, Barboach, Whiscash), items and floor properties
     (`sWaterfallCave` in `src/sky_story.c`).
   - EoS tileset 4 (`src/sky_dungeon_tileset.c`) on Red's tileset id 0x09
     (`SKY_WATERFALL_CAVE_TILESET`): Rock camouflage, Nature Power Rock
     Slide, water terrain, as EoS's. Red marks a water dungeon's water as
     terrain 3, which nobody crosses.
   - Music: "Waterfall Cave" (`MUS_SKY_WATERFALL_CAVE`) on every floor.
   - After the run GETOUT_M01E03A (sky version, `ground_event_data.h`) runs,
     at scenario (6, x): cleared -> `SKY_WATERFALL_CAVE_CLEARED_EVENT`,
     fainted or left early -> `SKY_WATERFALL_CAVE_FAINTED_EVENT`; other
     scenarios end the day. The events are in
     `src/data/ground/sky/sky_ch5_events.h` (Red's `EVENT_M01E05A_*` slots).
   - `make DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_DEBUG_EVENT` enters B1F at
     (6, 4). The regression ROM `waterfall` walks B1F-B8F
     (`checks/waterfall.py`: tiles, floor properties, spawns, music, the
     cleared result).
4. **The scenes and the flow**: `eos_import.py --chapter5-station`,
   `src/data/ground/sky/sky_ch5_events.h`, the world map viewer; the demo end
   moves to (7, 0).
5. **Free roam** for chapter 5's days (um05), tests, the comparison with EoS.
