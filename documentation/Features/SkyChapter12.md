# Sky demake: chapter 12, "The Only Option"

`chapter_status.py --chapter 12` means EoS's M14 and M15 scripts: EoS's
in-game chapter 12, "The Only Option" (its card is in m14a0901; chapter 13's
is in m16a0101). After Mesprit, the team learns of Crystal Lake in a vision;
the guild splits up; the team crosses Crystal Cave, solves the riddle of its
three crystals, crosses Crystal Crossing and reaches Crystal Lake, where
Grovyle has beaten Azelf. Grovyle fights the team, takes the Time Gear, and
the guild carries the team home. The demo ends at (17, 0), after m15b1201
(EoS's chapter 13 card next): the save prompt, "The demo ends here.", the
note "You may continue to play the game normally, but no new events will
occur until an update is released.", then free roam at the crossroads
(`SKY_DEMO_FLAG_ROAM`; Continue afterwards goes straight to the free roam).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 12` (every M15 script ported or in the free roam, 333/333 lines;
m14a0901 .. m14a0905 ported; P02P01A's um1407 - um1411 are EoS's (15, 99)
sector, which its story never reaches).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M14_08_09 (after its save) | chapter 11's save at (15, 3) | m14a0901 (the card), c00a0701, m15b0904 (its sector 1: the vision), c00a1701, m14a0903, m14d0812, m14a0905 ((15, 4), Crystal Cave open); the free roam on B2F |
| (the address) | leaving the crew room at (15, 4) / (16, x) | (16, 0) at (15, 4); EoS's HANYOU_CHOUREI (c00a0101) |
| EVENT_M15_01 / _03 | the crossroads' "Crystal Cave" at (15, 4) / (16, 1) | m15a0101 ((16, 1)) / m15a0301; into Crystal Cave |
| EVENT_M15_02 | fainted in Crystal Cave | m15a0201; the free roam on B1F |
| EVENT_M15_04 | Crystal Cave cleared | m15a0401 ((16, 2)), m09d0652, m15a0403, m14d0122, m15a0405, c00a0701, m15d0452, c00a1701, m15d0453 (the crystals' colours); the crystal room |
| EVENT_M15_05 | the partner's talk in the crystal room | m15a0501 (the hint) |
| EVENT_M15_06 | the three crystals blue | m15a0601, m15a0602 (V15P01A), m15b0603; into Crystal Crossing |
| EVENT_M15_07 / _08 | fainted in Crystal Crossing / the crossroads from (16, 2) | m15b0701 / m15b0801 |
| EVENT_M15_09 | Crystal Crossing cleared | m15b0901 .. m15b0909 (Azelf, Grovyle); into Crystal Lake |
| EVENT_M15_10_12 | Crystal Lake, won or lost | m15b1001, the world map (level 4 to 5), the save (13); m15b1101, m15b1201 ((17, 0)); the demo's end |

## How it is built

- **Dungeons** (src/sky_story.c), on Red's slots after chapter 11's:

  | EoS | Red slot (`DUNGEON_ENTER`) | Floors | Tileset |
  |---|---|---|---|
  | Crystal Cave (24) | Stormy Sea | B1F-B11F | EoS 22 (Red 0x2F), from B6F 23 (0x32) |
  | Crystal Crossing (25) | Silver Trench | B1F-B13F, water | EoS 24 (0x31: water in the sky build's gDungeonWaterType) |
  | Crystal Lake (26) | Pitfall Valley | a fixed floor (24x16), Grovyle L44 (boss 16) | EoS bg 5 (0x47) |

  `tools/make_sky_dungeon_floors.py EOS.nds 24 sCrystalCave`, `25
  sCrystalCrossing`, `26 sCrystalLake --boss-codes 16`; the tilesets with
  `tools/convert_eos_dungeon_tileset.py` (22, 23, 24, bg5). Grovyle's floor
  cutscene: `src/dungeon_cutscene_crystal_lake.c` (`CUTSCENE_CRYSTAL_LAKE`, as
  Underground Lake's). Music: the Sky Jukebox's "Crystal Cave" (974) and
  "Crystal Crossing" (975). After each dungeon `SKY_CH12_GETOUT_EVENT` runs.
- **Maps** (all pixel-identical to EoS): `MAP_SKY_CRYSTAL_CAVE` (D16P11A),
  `MAP_SKY_CRYSTAL_CAVE_DEPTHS` (D16P31A, the crystal room),
  `MAP_SKY_CRYSTAL_CROSSING` (D17P11A), `MAP_SKY_CRYSTAL_LAKE_PATH` .. `_4`
  (D17P31A .. P34A), `MAP_SKY_CRYSTAL_LAKE` (D17P45A), the views
  `MAP_SKY_CRYSTAL_CAVE_VIEW` (V15P01A) and `MAP_SKY_CRYSTAL_LAKE_VIEW` /
  `_2` (V15P02A; V15P03A is the same picture), `MAP_SKY_WORLD_MAP_5`
  (S01P01A's level-5 panel, `--crop-chunks 0 28 21 14`); the guild's B2F,
  B1F, crew room and Underground Lake under gs193 ids (`MAP_SKY_*_CH12`).
- **Station**: gs193 (Red's Lapis Cave entrance slot,
  `src/ground_data_d08p01_station.c`),
  [`events/sky/scenes/sky_d08p01_scenes.scene`](../../events/sky/scenes/sky_d08p01_scenes.scene):

  ```bash
  python3 tools/event_editor/ch12/station.py EOS.nds   # eos_import.py --chapter12-station + its touches
  ```

  Its touches: group 0 is the station's way in (the crystal room plays group
  33); m15a0601 puts the hero and partner at EoS's marks (EoS plays it on the
  free roam's map) with their look-around, turn and retreat; an object's
  commands reach every object of its EoS name (EoS gives them by name);
  m15a0602's first sparkles leave after one loop (EoS's RemoveActing);
  m15b1001's world map and save as group 32; m15a0501 shows the crystals in
  their colours; EoS's calls with no GBA counterpart as comments. m09d0652 is
  chapter 8's group 17, m14d0122 chapter 11's group 31, c00a0701 / c00a1701
  chapter 3's groups 32 / 34.
- **The crystal room** (group 33, EoS D16P31A enter00 - enter03, enter08):
  the Kangaskhan rock (Storage, Save); the three crystals in the colours
  EoS's `$CRYSTAL_COLOR_01` .. `03` hold (`SKY_CRYSTAL_COLOR_1` .. `3`: Red's
  `EVENT_ORNAMENT_01` .. `03`, no save-layout change), a sector per colour as
  EoS's layers 13 - 30. Touching a crystal (an invisible object over it, as
  EoS's NULL objects: Red's plain props are no talk targets) plays the glow,
  the old colour fades and the next appears (red, green, purple, orange,
  yellow, blue); all three blue plays `SKY_CRYSTALS_SOLVED_EVENT`. The
  partner's talk plays the hint (`SKY_CRYSTAL_HINT_EVENT`; the following
  partner gets flag 0x80 to be talked to).
- **Objects** (`tools/add_sky_ornament.py`): the six crystals, their glow,
  the middle crystal's lightning (d16p31a2 .. a9) and m15a0602's sparkles
  (v15p01a1 .. a4), on Red's overworld palettes (no extend slot: Red has two,
  the room shows three crystals at once). Their animations: direction 0
  (white to the colour) is `SELECT_ANIMATION 3`, direction 1 (back to white)
  4 (`OBJECT_ANIMS_KIND` in eos_import.py).
- **Actor**: Azelf (`SKY_LIVES_AZELF` 235), uncropped, with EoS's ground
  groups (`--ground-groups all`; Mesprit reconverted the same way: EoS's
  animation 42, lying hurt, picked a wrong pose without them).
- **Faces without names**: EoS's `message_SetFaceOnly` (Azelf before the team
  knows him) is `MSG_NPC who=NPC_X+SKY_SPEAKER_FACE_ONLY`: X's face, the
  speech bubble for a name (src/textbox.c).
- **Card**: chapter 12 "The Only Option" over V03P09A (156, 140), its layer
  0 alone (the Time Gear in its green glow, as EoS's card in melonDS; layer 1
  is a grey swirl m14a0901's `back_SetEffect` blends in later:
  `tools/make_sky_chapter_cards.py`); `CHAPTER_TITLE_COUNT` 12. The card's
  own fades are the map load's (m14a0901's `screen_FadeInAll` / `FadeOutAll`
  around it are comments, as the other chapters'): fading in there showed
  B2F from its top-left corner before the scene's camera was set.
- **Visions**: EoS's `screen_FlushOut(.., 0, 0, 0)` is `SKY_VISION_TINT`
  (measured in melonDS against the levels' own colours): m15b0904's vision of
  Crystal Lake (`.., 6, ..`) `SKY_VISION_TINT_BLUE` (R x1/2, G x9/16),
  m14d0812's memory of Mesprit (`.., 8, ..`) `SKY_VISION_TINT_WARM` (G x3/4,
  B x1/2), the text windows as they are; the vision after the scream fades in
  from the scream's white on every palette (it left the text box white).
- **Sound**: EoS se 0x1418, 0x1C07 - 0x1C0E, 0x1C1D, 0x1E0A as Red's empty
  slots 319 - 328 (`tools/eos_music/sky_red_se_map.py`; 322 and 326 loop).
- **Flow**: [`src/data/ground/sky/sky_ch12_events.h`](../../src/data/ground/sky/sky_ch12_events.h)
  in Red's post-ending slots `EVENT_M02E01A_L001` .. `_L003`,
  `EVENT_M02E02A` .. `D_L001` (Red's (18, x) on: never reached). Chapter 11's
  end now saves (EoS's save 12) and goes on with `SKY_CH12_MORNING_EVENT`;
  Continue after it (bit 8 at (15, 3)) or after m15b1001's (bit 8 at (16, x))
  goes on from EVENT_DIVIDE_SECOND. The crossroads' list has Crystal Cave
  (its cursor) from (15, 4), Crystal Crossing from (16, 2); its story dungeon goes by
  EoS's ranges (>= (16, 2) EVENT_M15_08, (16, 1) EVENT_M15_03, else
  EVENT_M15_01), so (16, 0), the day after (15, 4)'s address, plays Crystal
  Cave too (it went into Crystal Crossing). The demo ends at (17, 0)
  (`SKY_DEMO_END_EVENT`); a save from the old demo end at (15, 3) goes on with
  chapter 12's card.
  At (15, 4) the crew room's bed saves (link 2, bit 7) and Continue comes back
  to the crew room's free roam; leaving it goes to the corridor (bit 1, the
  morning address, is only set by a morning). Marowak Dojo's first visit
  used to set bit 12 (`SKY_DEMO_FLAG_DONE`), which made that Continue replay
  the card, the vision and m14a0905's cheer (DEC-186): the Dojo has its own
  bit now (SkyChapter5.md, "Marowak Dojo").

## Free roam

`tools/event_editor/ch12/free_roam_splice.py` (after `ch3/free_roam.py` and
chapter 11's splice): EoS's um14 sector 5 from (15, 4) (set ch12a) and um15's
sectors 1 / 2 (the guild) and 5 (Treasure Town, the Hot Spring) at (16, 0)-(16,
1) / from (16, 2) (ch12b, ch12c: `STATION_SETS` takes a sector per map);
Spinda's Café and the Hot Spring as sectors of their own.

## Differences from EoS

- The crystals at rest show their appearing animation once when the room
  loads (Red's objects have no "hold the last frame" state to spawn in).
- m15a0602's lower layer does not scroll (EoS's back_SetBackScrollOffset);
  m14a0802-style screen effects (supervision_SpecialActing) are not drawn.
- The crystals' and sparkles' colours are Red's overworld palettes (close).

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH12_START`: chapter 12's card ((15, 3)).
- `... DEBUG_BOOT_SCENARIO=15,4` (or `16,0`): the crossroads; `16,1`: Crystal Cave just
  cleared; `16,2`: the crystal room (EoS's colours); `16,3`: Crystal Crossing
  just cleared; `16,4`: Crystal Lake fought.

## Tests

`scripts/cloud/sky_regression.sh --rom ch11lake --rom ch12cave --rom ch12cave16 --rom ch12crystals --rom ch12lake`
([`checks/chapter12.py`](../../scripts/cloud/sky_regression/checks/chapter12.py)):
`ch11lake` saves at chapter 11's end, Continues into chapter 12's card to B2F
at (15, 4); `ch12cave` takes the crossroads' Crystal Cave, `ch12cave16` the
same at (16, 0) (the day after the address); `ch12crystals` plays
the hint and solves the crystals (4, 2 and 5 touches) into Crystal Crossing;
`ch12lake` plays EVENT_M15_09, the Grovyle fight, the save and, Continued, the
guild to the demo's end at (17, 0), its note and the free roam after it
(`ch12_after_demo`); `town17` plays the town in that free roam.

Checked against EoS with `scripts/cloud/compare/side_by_side.py`
(EVENT_M15_09, m15b0901 .. m15b1001): the same scripts in the same order, the
same lines, the same maps.
