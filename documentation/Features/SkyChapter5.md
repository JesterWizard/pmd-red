# Sky demake: chapter 5, "The First Official Exploration"

Explorers of Sky's chapter 5: the guild's expedition to the Waterfall Cave.
Chatot shows the waterfall on the map, the hero's vision there (the
dimensional scream: a Pokémon pushing through the falls), the cave behind
the waterfall, its depths, the Hot Spring it leads to, "That shape...", and
Wigglytuff's fury that night. Chapter 5 is scenario (6, x); EoS's chapter 6
starts at (7, 0) (SkyChapter6.md).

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

   The waterfall (D04P11A, streamed: 2471 tiles) animates as EoS's: its
   BPA (749 tiles, 3 frames of 6 ground frames; 847 tiles with the flips
   baked) has frames 1-2 in `data/map_bg_anim/ED0411A1.bpa`, which the
   streamer re-uploads where the view shows them ([SkyDemake.md](SkyEosMaps.md#eos-maps),
   tile animation on streamed maps); each frame is pixel-identical to
   EoS's (`--compare --frame N`). Check `ch5_waterfall_animates` (and
   `ch11_waterfall_animates` for chapter 11's `MAP_SKY_WATERFALL_CH11`).
   The chapter card (`tools/make_sky_chapter_cards.py`) is still one
   picture of frame 0: EoS's `back_SetBanner2(LEVEL_D04P11A, ...)` shows
   the level itself, presumably with its BPA running (not checked in
   melonDS).

   Not maps: S04P01A (a black screen) and S02P01A (the scream's red
   backdrop) are drawn as in chapter 3 (src/sky_scream.c); V02P06A (the night
   sky) is EoS's top screen: the night scene after dinner (m05a0802) shows it
   as the story CG `NIGHT_SKY`; S01P01A is EoS's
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
     (6, 5). The regression ROM `waterfall` walks B1F-B8F
     (`checks/waterfall.py`: tiles, floor properties, spawns, music, the
     cleared result).
4. **The scenes and the flow** (done):

   ```bash
   python3 tools/event_editor/eos_import.py EOS.nds --chapter5-station events/sky/draft/ch5/sky_d04p01_scenes.scene
   python3 tools/event_editor/ch5/station.py     # -> events/sky/scenes/sky_d04p01_scenes.scene
   ```

   38 groups on gs184 (`CHAPTER5_STATION`, the list is in
   `src/data/ground/sky/sky_ch5_events.h`), no `TODO eos` left. The event scripts, in Red's `EVENT_M01E05A_*` slots:

   | Event | EoS | What |
   |---|---|---|
   | `SKY_CH5_MORNING_EVENT` | EVENT_HA_KI at (6, 0) | chapter 4's last good night leads here (`SKY_DAY_END`); c00a0201 with chapter 5's card (over the waterfall, `tools/make_sky_chapter_cards.py`), the save, free roam in the crew room |
   | `SKY_CH5_BRIEFING_EVENT` | EVENT_M05_01_02 | leaving the crew room at (6, 0) (`SKY_CH3_ADDRESS`): m05a0101-0104, the world map (m05a0202) and m05a0203 until (6, 2); free roam on B2F |
   | `SKY_WATERFALL_CAVE_ENTER_EVENT` | ENTER_SCENARIO_DUNGEON: EVENT_M05_03 / _05 | the crossroads' "Waterfall Cave" from (6, 2): the first time (6, 4), m05a0301, the scream (chapter 3's gs181 groups 32 / 34), the vision, m05a0302-0304, into the dungeon at (6, 5); after that m05a0501 / 0502 |
   | `SKY_WATERFALL_CAVE_CLEARED_EVENT` | EVENT_M05_06_09 (first half) | the depths (6, 6), the vision, the geyser, the Hot Spring, the world map, m05a0606's save |
   | `SKY_CH5_NIGHT_EVENT` | EVENT_M05_06_09 (after the save) | the report, "That shape...", dinner, the night (with chapter 3's m03d0312 / m03d0412), Wigglytuff (7, 0); chapter 6's morning (SkyChapter6.md) |
   | `SKY_WATERFALL_CAVE_FAINTED_EVENT` | EVENT_M05_04 | m05a0401, then the day's end |

   Continue: a save at the Hot Spring (`SKY_CH5_FLAG_NIGHT`, EoS's bit 8)
   goes on with the night; an older save made at the old demo end (6, 0) goes
   on with chapter 5's morning. EVENT_DIVIDE: (6, 0) is the morning unless it
   was saved, any other (6, x) the free roam's map, (7, x) the demo's end.

   Measured against EoS in melonDS (`side_by_side.py --only eos` from the
   post-quiz state, boot patches at (6, 0), (6, 4) and (6, 5); `rpc.py`
   stepped frame by frame for the flood) and done the same way:

   - **The world map** (`src/sky_world_map.c`, `SKY_WORLD_MARK`): EoS's
     `worldmap_SetLevel(1)` is S01P01A's *first* panel (`--crop-chunks 0 0 21
     14`: the clouds still cover the south), `worldmap_SetMark` a yellow dot
     on the place, `SetArrow` a yellow arrow pointing down-left, its 16x16 box
     4 px right of the mark and 18 px up; the camera centres 11 px above the
     mark. The marks (`WORLD_MAP_MARKS` in `eos_import.py`): Treasure Town
     (211, 179), the waterfall (251, 155), the Hot Spring (291, 179). The dot
     and the arrow are EoS's pixels (`tools/make_sky_world_map_marks.py`,
     `graphics/custom/sky_world_map/marks.png`).
   - **The visions** (m05d0314, m05a0302, m05d0614, m05d0615, m05a0704): EoS's
     black `screen_FlushOut(.., 6, ..)` tints the scene blue-violet, as chapter 3's
     visions: `SKY_VISION_TINT` (on at the flush, off at `screen_FlushIn`); the
     replays and memories (`.., 8, ..`: m05d0314 / m05d0614 sector 0, m05a0606,
     m05d0312, m05d0335, m05d0612, the night's m03d0312 / m03d0412) are EoS's
     warm flashback tint, `SKY_VISION_TINT_WARM` (melonDS, m03d0312);
     after the scream the vision clears its white first.
   - **The flood** (m05d0615's vision and m05d0616, `supervision_SpecialActing(7)`,
     3 ends it; `src/sky_flood.c`, `SKY_FLOOD`): a band of water with foam
     along its top and bottom, its top 54 px down EoS's screen (38 on the
     GBA), rushes in from the right at 2.3 px a frame with a wall of foam in
     front and streaks every 64 px; the pictures are its upper half (the
     lower is the same flipped), cut from EoS's frames
     (`tools/make_sky_flood_fx.py`, `graphics/custom/sky_flood/flood.png`).
     It goes in front of the actors
     (`AddSpriteOnTop`): EoS's foam covers the fleeing team (melonDS).
   - **The Hot Spring's positions**: P02P01A's SSA uses full half-tile
     offsets (`x + xo/2`, `y + yo/2`), not Red's rounded half-tile; m05a0603 /
     m05a0606's actors (the team at (35, 26) / (30, 26), Torkoal at (40, 17) /
     (33, 19)) and the free roam's um06/um07/um14 actors use them. The free
     roam's hero entry is EoS enter.sse's (35, 32) and (31, 32). The old
     rounding put every Hot Spring Pokémon half a tile up (the team in the
     water, the bathers above their rings).
   - **The Hot Spring's bathers** (m05a0603, m05a0606): EoS's own water
     effects 625-629 (`EFFECT_STUCK_IN_YELLOW_WATER*`, the rings;
     `tools/make_sky_eos_effects.py`, `SKY_EFFECT_STUCK_IN_YELLOW_WATER*`) at
     the feet, a patch of the spring's colour over each body below its
     waterline (by depth; `src/sky_actor_effect.c`), and no shadow: EoS's
     `ResetOutputAttribute(256)` is Red's actor flag 0x1000000
     (`CLEAR_OBJ_FLAGS`). The rings are centred just
     above the waterline, around the body. The patch and the rings are sorted by depth with the
     actors: `SkyActorEffect_DrawWater` adds them to `AddSprite`'s buckets
     before `sub_8005180` flattens them. What a ring has above the
     waterline goes behind every actor; the patch and the rest of the rings go
     just in front of their bather, so a nearer actor covers them. OBJ priority 2,
     so the text box covers them.
   - Kecleon in m03d0312: the SSA places `NPC_TEST001` for the
     `NPC_KAKUREON1` the script names (`ENT_STAND_INS`).

   Left out: the team's extra members (`UNIT_NPC1/2`): the GBA team is the
   hero and the partner.

   New maps for the scenes: `MAP_SKY_WORLD_MAP` (S01P01A, cropped to its
   level-1 panel: `--crop-chunks 0 0 21 14`), `MAP_SKY_THAT_SHAPE`
   (S02P01A), and the guild's and Treasure Town's maps under gs184 map ids
   (`MAP_SKY_*_CH5`). Objects: `SKY_OBJ_SPLASH` (86, d04p11a1), `SKY_OBJ_LEAF`
   (87, v05p02a1), `SKY_OBJ_GEYSER` (88, v05p03a1, 160 tiles; its pieces with
   image -1 draw an earlier piece's VRAM block, which `convert_eos_wan_to_ax.py`
   reads from the raw meta-frames, `wan_raw_frames`: skytemple's reader hands
   them the previous piece's image, which cut gaps into the spout). Scene SEs
   555-563 (`SE_SKY_FLASH_LIGHT` .. `SE_SKY_WATERFALL_DASH`,
   `tools/eos_music/sky_red_se_map.py`).

   `tools/add_sky_ground_map.py` registers a converted map in every table
   (enum, file tables, LZ copies, conversion and script tables) in one step:

   ```bash
   tools/convert_eos_ground_map.py EOS.nds s02p01a ES0201A
   tools/add_sky_ground_map.py MAP_SKY_THAT_SHAPE ES0201A S02P01A --station gs184 \
       --after MAP_SKY_WORLD_MAP --what "the red backdrop" --text "Wigglytuff's Guild"
   ```

5. **Free roam** (done): from (6, 0) every map shows EoS's um05 sector 7
   (`free_roam.py`'s CH5 set): Chatot and Loudred on B2F, the B1F crowd,
   Treasure Town's townsfolk, Wigglytuff, each with their um05 lines; Dugtrio
   at Sharpedo Bluff with his um0501 lines (`tools/event_editor/ch6b/bluff_talk.py`).
   The chapter 3 station file has work the generator no longer makes,
   so the set is spliced in:

   ```bash
   python3 tools/event_editor/ch3/free_roam.py EOS.nds
   python3 tools/event_editor/ch5/free_roam_splice.py
   ```

## Spinda's dream (EoS s30a0101)

At (6, 2) and (6, 3) a crossroads exit plays s30a0101 (Spinda at the
crossroads) and sets (6, 4); from then on the crossroads shows the café's
stairs. See SkyDemake.md, "Spinda's Café and Treasure Town's services".

## Marowak Dojo

EoS opens Marowak Dojo at (6, 0): the square's door (T01P01A enter03) reads
its notice before that, plays EVENT_M00_05 (m00p0501, Marowak's first
visitors) the first time ($SCENARIO_MAIN_BIT_FLAG[12]) and then enters the
hall, T01P03A. The demake:

- `MAP_SKY_MAROWAK_DOJO`: T01P03A converted (`ET0103A`, pixel-identical,
  streamed), on station gs6, Red's Makuhita Dojo slot
  ([`events/sky/scenes/sky_t01p05_scenes.scene`](../../events/sky/scenes/sky_t01p05_scenes.scene)):
  group 0 the hall's free roam, group 1 m00p0501 (translated by
  `eos_import.py`). Entries: 1 from the square, 3 the first visit, 4 after
  it; the square's entry 8 is outside the Dojo's door.
- The first visit is marked in GBA bit 15 (`SKY_DOJO_FLAG_SEEN`;
  `eos_import.py` maps EoS's bit 12 there, `BIT_FLAGS`): the GBA's bit 12 is
  `SKY_DEMO_FLAG_DONE`, so sharing it sent every Continue after the first
  visit back to a chapter's start (at (15, 4), a bed save Continued replayed
  chapter 12's card, the dimensional scream and the teams' cheer: DEC-186).
  Check: `dojo_seen_flag`.
- Marowak (enter07): "Welcome to Marowak Dojo" with Info / Cancel and
  EoS's Info lines. EoS leaves him silent at exactly (6, 0); the demake has
  him talk from (6, 0).
- The up-right doorway (enter02, EoS `main_EnterTraining`): Red's maze list
  (`SPECIAL_TEXT_DOJO_LIST`, which in the sky build also stores the maze in
  `DUNGEON_ENTER`), then EoS's caution and Yes / No; Yes enters the maze
  (`DUNGEON_ENTER_VAR`, Red's command 0x07 with -1). The sky build lists
  EoS's ten type mazes (5 floors each, `gSkyDojoMazes`: Normal/Fly, Dark/Fire,
  Rock/Water, Grass, Elec/Steel, Ice/Ground, Fight/Psych, Poison/Bug, Dragon,
  Ghost), all open from the first visit; Red's team courses are replaced, and
  the Explorer Maze and Final Maze are not listed.
- The mazes' floors are EoS's (DEC-150): EoS's ten mazes (dungeons 180-189,
  `BALANCE/mappa_s.bin` floor list 0x35, 5 floors each) are
  `src/data/sky_dojo_maze_floors.h` (`tools/make_sky_dungeon_floors.py ...
  --floors 0x35:5k:5`, one call a maze), played under Red's maze of the same
  type (`sDojoMazeOfRedMaze` in `src/sky_story.c`). So: EoS's species
  (Normal/Fly: Doduo and Staravia) at levels 1, 10, 20, 25, 35, EoS's
  layouts and traps, and the floor items Oran Berries, Poké and Escape Orbs.
  The mazes draw EoS's own `dungeon.bin` tilesets
  (`tools/convert_eos_dungeon_tileset.py`, `src/data/sky_dojo_*_tileset.h`)
  and play EoS's Marowak Dojo song (`MUS_MAKUHITA_DOJO`, mapped to the Sky
  Jukebox's "Marowak Dojo").
- EoS's **Explorer Maze** and **Final Maze** are built (`sExplorerMaze`,
  `sFinalMaze`, `src/data/sky_dojo_extra_floors.h`) but not offered: EoS opens
  them after the main story.
- Out of a maze `GETOUT_T00E01A` and EVENT_DIVIDE bring the team back, and
  group 2 plays m00p0901: with Marowak in front of the team, "Oh! You've
  completed it! ..." when cleared (`STARTMODE_DUNGEON_WON`, EoS's
  GROUND_START_MODE 8), "Ack! You couldn't get through... But one must try
  and try again..." when fainted or escaped with an Escape Orb (EoS's 9-11);
  then the hall's free roam where they stand (entry 4). The first time all
  ten type mazes are cleared, Marowak instead plays EoS's "You've cleared
  all the training mazes!" lines and gives the **Joy Seed**
  (`TRAINING_CONQUEST_LIST` bit 31 remembers it once).
- T01P04A (the Final Maze's room, the hall's left doorway in EoS's
  post-game) is not converted.

## Chimecho Assembly

EoS opens the Assembly in chapter 5: Chimecho announces it on guild B1F at
(5, 5)-(6, 0) (um0502's earlier branch), and from (6, 1) every station's
Chimecho talk ends in `message_Menu(MENU_TEAM_ASSEMBLY)`. The first time the
team comes into B1F from (6, 2), EoS's EVENT_M00_01 (m00p0101: Chimecho rings
the Friendship Bell) plays and sets (6, 3): `SKY_ASSEMBLY_EVENT`, gs181 group
75; flag `SKY_CHIMECHO_FLAG_SEEN`, so a later save also sees it once. The demake's is
`SPECIAL_TEXT_TEAM_ASSEMBLY` ([`src/sky_assembly.c`](../../src/sky_assembly.c)):
Chimecho's EoS lines (text_e.str 1053, 1054, 1062-1064) around Red's friend
list of every recruit (A: Red's party menu: Join Team, Standby, Make Leader,
...). She stands behind her counter, so an invisible object on it takes the
talk (`ch3/refresh_talk.py`). Check: `town_assembly` (`town7`, (7, 2)).

## The guild's boards

The sky build fills the Job Bulletin Board and the Outlaw Notice Board when
they are opened (`refresh_bulletin_on_exit`, so the story's random sequence
stays put). They used to be rolled again at every opening, so a taken job
vanished and the list changed. Now they are rolled on the first opening
after a day has passed (`SkyBoards_NewDay`, from the dungeon's return and the
night: [`src/pelipper_board.c`](../../src/pelipper_board.c)), or when empty.
A taken job stays listed, as EoS's "Job Taken", with the open envelope
instead of Red's blank icon.

## The crossroads' Destination marks

EoS's dungeon list (P01P01A enter04, `main_EnterAdventure(-1)`, captured in
melonDS) puts a grey "!" tile (`FONT/markfont.dat` 57) before the story's
next dungeon, the one not open to jobs yet (`DUNGEON_REQUEST_LIST`); the
names line up. The demake's "Where would you like to go?" lists use
`{ICON_STORY_DUNGEON}`: Mt. Bristle at (4, 5)-(4, 6), Waterfall Cave from
(6, 2). The other dungeons get `{JOB_MARK_<dungeon>}`, Red's envelope when
the Job List has a job there and a blank otherwise, and the places without
jobs (Waterfall Cave once cleared, the Hot Spring, Cancel) `{ICON_BLANK_MARK}`,
a blank of the same width, so every name starts in the same column
([`src/custom_graphics.c`](../../src/custom_graphics.c), `GetSkyIconChar`).

The list is in the order the places opened (Beach Cave first, the newest
last, then Cancel); the story's next dungeon is marked `*` in its `CHOICE`
(Red's menus' default item), so the cursor starts on it. The question is
`{SKY_ONE_ROW_BOX}` (a box one text row high at the bottom of the screen,
[`src/string_format.c`](../../src/string_format.c)), which leaves the menu
above it 12 tile rows (8 places) instead of 9. A longer list is in pages
of 8 (`SkyMenuSetScroll`, [`src/menu_input.c`](../../src/menu_input.c)):
Left / Right turn the page (wrapping; the cursor keeps its row, or takes the
page's last), Up / Down wrap on the page, and Red's page arrows on the
frame's top right show the other pages (left unless on the first, right
unless on the last). It opens on its cursor's page (the story dungeon's,
near the end); the window is cleared before a page is drawn.

## Where the team stands after a scene

`SKY_TEAM_POS(mode)` (special process 0x81): 1 saves the hero's and the
partner's positions and directions, 2 puts them back, 3 puts them back and
centres the view on the hero. Chapter 2's Chatot scene (m02a0301) and
chapter 3's town events (Kecleon, the vision) use it, so the team is where
it was in EoS instead of jumping to a map entry.

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH5_START`: (6, 0), the morning with the card.
- `make DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_ENTER_EVENT`: the crossroads'
  "Waterfall Cave" the first time (EVENT_M05_03 into the dungeon).
- `make DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_DEBUG_EVENT`: straight into B1F.
- `make DEBUG_BOOT_EVENT=SKY_DOJO_DEBUG_EVENT`: Marowak Dojo's first visit at (6, 2);
  the mazes are through the doorway up and right.
- `make DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT`: the guild's two boards, then
  the crossroads' list with its marks, over and over.

## Tests

`scripts/cloud/sky_regression.sh --rom waterfall --rom ch5 --rom ch5cave --rom dojo --rom boards`
([`checks/waterfall.py`](../../scripts/cloud/sky_regression/checks/waterfall.py),
[`checks/chapter5.py`](../../scripts/cloud/sky_regression/checks/chapter5.py)):
`waterfall` walks the dungeon (tiles, floor properties, spawns, music, the
cleared result); `ch5` plays the card, the morning, Continue and the briefing
to (6, 2); `ch5cave` plays EVENT_M05_03, the dungeon, EVENT_M05_06_09 with the
save, the night and chapter 6's morning at (7, 0) (SkyChapter6.md), checking each scene's map in
EoS's order, the world map's marks, the flood and the bathers (their OBJs in
OAM; `ch5_bathers_depth`: rings and patches sorted by depth with the actors,
at priority 2); `dojo` plays the Dojo's first visit to the hall's free roam, enters the
Normal Maze (B1F: EoS's species and items), faints there (the leader's HP
poked to 1) and checks Marowak's m00p0901 lines; `boards`
takes a job from each board (look at it with the snaps below).

Debugging: `SKY_REG_EVENTS=1` prints the drivers' steps as they happen;
`SKY_CH5_SNAPS=1 ... --rom ch5cave -k snaps` writes a frame of each new map
to `$PMD_RED_ARTIFACTS/sky_tests/shots/` (`SKY_CH5_SNAP_MAPS=MAP_A,MAP_B`: one a second on
those maps; `SKY_OAM_DUMP=FRAME` writes that frame's OAM, the patch tiles and
OBJ palette 14 to `$PMD_RED_ARTIFACTS/oam_FRAME.bin`).

## The team on the geyser (m05a0602)

EoS draws the team riding the water column on its top screen
(`supervision2_SpecialActing(8, 60, 0)`). On the GBA the scene's own sector
spawns the two as actors, and `src/sky_geyser.c` draws the cap of foam under
the hero's feet and the column below it (`SKY_GEYSER mode=1`; `mode=2` lets the
cap sink as they are flung off). Art: `tools/make_sky_geyser_fx.py`, from DS
captures. Only a rider's own script may send `mode=1`: the command reads the
feet of whoever runs it.
