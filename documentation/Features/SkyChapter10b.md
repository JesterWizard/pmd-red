# Sky demake: chapter 10, "Dusknoir" (second half)

`chapter_status.py --chapter 10b` means EoS's M12 scripts: the second half of
EoS's in-game chapter 10, "Dusknoir". The next morning Chatot sends the team
to Amp Plains to find out about its Time Gear; they cross Amp Plains and Far
Amp Plains, meet Manectric and his Electrike in Amp Clearing, beat them, and
find the Time Gear already gone. Dusknoir comes back with them through
Treasure Town and, on the beach, explains the hero's Dimensional Scream; the
scenario is (14, 0), where EoS's chapter 11 begins: our chapter 11
([SkyChapter11.md](SkyChapter11.md)).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 10b` (every M12 scene ported; m12d1112, m12d1212, m12d1214 and
m12d1215 are flashbacks EoS plays in later chapters: the debug menu's Scenes
plays them, in EoS's warm flashback tint `SKY_VISION_TINT_WARM`, once drawn
black).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| (chapter 10's day end) | (13, 0) | c00a0201: the morning (gs181), the crew room |
| EVENT_M12_01 | leaving the crew room at (13, 0) | c00a0101 (the address), m12a0101 (Amp Plains, (13, 1)), m12a0102 (G01P01A: the gate); the free roam |
| EVENT_M12_02 / _04 | the crossroads' "Amp Plains" | at (13, 1) m12a0201 (D11P11A: (13, 2)), later m12a0401; into Amp Plains |
| EVENT_M12_03A | fainted in Amp Plains | m12a0301 (G01P03A), dinner (c00a0501, c00a0601), the morning; at (13, 2)-(13, 4) the address plays m12a0302 (EVENT_M12_03B) |
| (Amp Plains cleared) | | Far Amp Plains' rest stop (D12P21A): the free roam |
| EVENT_M12_05 / _06 | the rest stop's way on | m12a0501 ("Would you like to go on?"); at (13, 2) m12a0601 (at the rest stop, (13, 3), and in Treasure Town); into Far Amp Plains |
| EVENT_M12_07 | fainted in Far Amp Plains or Amp Clearing | m12a0701; the rest stop |
| EVENT_M12_08 / _09 | Far Amp Plains cleared | at (13, 3) m12a0801 (D12P41A: Manectric, (13, 4)), at (13, 4) m12a0901; into Amp Clearing |
| EVENT_M12_10_12 | Amp Clearing won | m12a1001 (the Time Gear is gone; EoS's compulsory save), m12a1101 (T01P02A: Dusknoir), m12a1201 (D01P11A: the beach, the Dimensional Scream, (14, 0) and the save) |

## How it is built

- **Dungeons**: EoS's Amp Plains (17) on Red's Mt. Freeze (`DUNGEON_ENTER`
  15), Far Amp Plains (18) on Mt. Freeze Peak (16), Amp Clearing (19) on Sky
  Tower (19): EoS floors (1F-10F, 1F-9F, both going up), spawns, items, floor
  properties, EoS tilesets 14 and 15 on Red ids 0x19 / 0x1A (Grass
  camouflage, no water) and music ("Amp Plains" 967, "Far Amp Plains" 968).

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 17 sAmpPlains > src/data/sky_amp_plains_floors.h
  tools/make_sky_dungeon_floors.py EOS.nds 18 sFarAmpPlains > src/data/sky_far_amp_plains_floors.h
  tools/make_sky_dungeon_floors.py EOS.nds 19 sAmpClearing --boss-codes 16,18,18,18,18,18,18,18,18 --room-rows 12 > src/data/sky_amp_clearing_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 14 sAmpPlains > src/data/sky_amp_plains_tileset.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 15 sFarAmpPlains > src/data/sky_far_amp_plains_tileset.h
  tools/convert_eos_dungeon_tileset.py EOS.nds bg3 sAmpClearing > src/data/sky_amp_clearing_tileset.h
  ```

  New in the tools: `--room-rows N` keeps a fixed floor's first N rows (Red
  places a fixed room at (5, 5) in its 32-row map; EoS's fixed floor 4 is 32
  rows, the clearing its top 11, the path below it walls in Red's encoding);
  a fixed-floor background with more than 1005 tiles keeps only the tiles its
  24x24 map uses (Red's grid tiles go after them, and a tilemap entry reaches
  tile 1023: Amp Clearing's 1020 become 933). After any of them
  `SKY_CH10B_GETOUT_EVENT` runs (their scriptID3 in src/code_80A26CC.c).
- **The Manectric fight**: Amp Clearing is EoS's fixed floor 4 in Red's
  Skarmory room (`FIXED_ROOM_MT_STEEL_SKARMORY`): Manectric in Skarmory's
  slot, the eight Electrike in Gengar's (`BEHAVIOR_GENGAR`), EoS's boss stats;
  EoS's fixed-floor background 3 on the pre-drawn id 0x44. As Steam Cave
  Peak's,
  [`src/dungeon_cutscene_amp_clearing.c`](../../src/dungeon_cutscene_amp_clearing.c)
  (`CUTSCENE_AMP_CLEARING`) sets the team up, plays the boss transition and
  Boss Battle!, and wins the dungeon once all nine are down (Red's Sky Tower
  Summit cutscene flags).
- **Maps**: `MAP_SKY_AMP_PLAINS` (D11P11A), `MAP_SKY_FAR_AMP_PLAINS` (D12P21A:
  the same layout as Upper Steam Cave's, drawn with its own dungeon's tileset,
  files ED1221A), `MAP_SKY_AMP_CLEARING` (D12P41A); the guild's B2F, B1F and gate,
  Treasure Town's west side and the beach under gs191 ids
  (`MAP_SKY_*_CH12`); the free roam's `MAP_SKY_FAR_AMP_PLAINS_CH3` (gs181).
  Station: gs191 (Red's Great Canyon slot, `src/ground_data_d07p01_station.c`),
  [`events/sky/scenes/sky_d07p01_scenes.scene`](../../events/sky/scenes/sky_d07p01_scenes.scene):

  ```bash
  python3 tools/event_editor/ch10b/station.py EOS.nds   # eos_import.py --chapter10b-station + its touches
  ```

  Its touches: m12a0501 hands over to `SKY_CH10B_TOWN_EVENT` where EoS calls
  EVENT_M12_06 (the moves of the rest stop's team, who are not in these
  scenes, are comments); m12a1201's top-screen picture is the cutaway
  `SKY_FLASH` (v12p01a) with its eight Pelipper (v12p01a1-8) flying off; Dusknoir's
  emotes without their `WAIT_EFFECT` (as chapter 10's); an actor's
  WaitAnimation after an EoS animation Red has none of (73) is a comment too
  (it waited for the idle loop to end: m12a1201 stalled there); EoS's calls
  with no GBA counterpart as comments.
- **Actors**: Manectric and Amp Clearing's eight Electrike (a kind each):
  `SKY_LIVES_MANECTRIC`, `SKY_LIVES_ELECTRIKE1` .. `8` (225-233).
- **Objects**: `tools/add_sky_ornament.py`: Amp Clearing's sparks (d12p41a1),
  its Time Gear's place (d12p41a2), the guild's letter (g01p01a2).
- **Sound**: EoS se 0x1B0D-0x1B0F (Manectric's flash and shocks) and
  MAIN15_BLOCK (0x1C0C) as slots 592-595; music: the Sky Jukebox's "Amp
  Plains", "Far Amp Plains" and the story songs "Ocean3" and "Static Noise"
  (85, 86: chapter 9's).
- **Cutaway**: `SKY_FLASH` (24), EoS's V12P01A (`tools/make_sky_cutaways.py`),
  shown with `SKY_FLASH1` .. `7` (27-33) in turn, the scene's 189 frames
  shared out: `add_pelippers` draws m12a1201's eight Pelipper objects at
  their m12a1201.ssa places, each moved along its Move2PositionOffset
  (speed 0.5 / 0.33 / 0.2 a frame) for 1/8 .. 7/8 of EoS's 129 frames
  (DEC-175). Each picture keeps to 240 tiles (over the streamed beach).
- **Flow**: [`src/data/ground/sky/sky_ch10b_events.h`](../../src/data/ground/sky/sky_ch10b_events.h)
  in Red's `EVENT_M01E10A_L003` .. `_L008`. Chapter 10's day end at (12, 4)
  now goes on with the morning (13, 0); leaving the crew room runs
  `SKY_CH10_ADDRESS_EVENT`, which plays EVENT_M12_01 at (13, 0) and m12a0302
  at (13, 2)-(13, 4). The crossroads' list has "Amp Plains" (its cursor) from (13, 1)
  (`SKY_AMP_PLAINS_ENTER_EVENT`). EVENT_DIVIDE_SECOND at (13, x): after
  m12a1001's save (`SKY_CH10B_FLAG_SAVED`, EoS's bit 8) Continue plays
  `SKY_CH10B_AFTER_SAVE_EVENT` (Treasure Town, the beach), any other (13, x)
  is the free roam. A save from the old demo end at (13, 0) goes on with the
  morning. After the beach chapter 11 begins (`SKY_CH11_ARRIVAL_EVENT`).

## Free roam

The guild and Treasure Town: EoS's um12 sectors 2 ((13, 1)) and 4 (from
(13, 2), after a faint in Amp Plains), `ch3/free_roam.py`'s new sets ch10b_a /
ch10b_b, with Spinda's Café, the Hot Spring and Sharpedo Bluff as sectors of
their own (`tools/event_editor/ch10b/free_roam_splice.py`):

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch10b/free_roam_splice.py EOS.nds
```

Far Amp Plains' rest stop (gs181 group 73), `tools/event_editor/ch10b/camp.py`
(after `ch9/camps.py`; EoS's D12P21A enter.sse is D10P21A's layer for
layer):

```bash
python3 tools/event_editor/ch10b/camp.py EOS.nds
```

- Nobody else is there.
- The way on (EoS enter01): `SKY_FAR_AMP_WAY_ON_EVENT`.
- The rest stop's rock (enter02: "Save"); Continue comes back beside it.

## Differences from EoS

- m12a1201's top-screen objects (the sky's dark spots) are left out; its
  picture is a cutaway.
- Amp Clearing keeps the clearing (EoS's fixed floor's top 12 rows), not the
  path below it.

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH10B_START`: (13, 0), the crew room.
- `make DEBUG_BOOT_EVENT=SKY_CH10B_START DEBUG_BOOT_SCENARIO=13,2`: Far Amp
  Plains' rest stop.
- `make DEBUG_BOOT_EVENT=SKY_CH10B_START DEBUG_BOOT_SCENARIO=13,3` (or 13,4):
  Far Amp Plains just cleared: EVENT_M12_08 (_09) and the Manectric fight.

## Tests

`scripts/cloud/sky_regression.sh --rom ch10b --rom ch10b_rest --rom ch10b_clearing`
([`checks/chapter10b.py`](../../scripts/cloud/sky_regression/checks/chapter10b.py)):
`ch10b` plays the address and the gate to the crossroads' Amp Plains and into
the dungeon at (13, 2); `ch10b_rest` the rest stop, its way on and Treasure Town
into Far Amp Plains at (13, 3); `ch10b_clearing` EVENT_M12_08 into Amp
Clearing, wins the Manectric fight, saves at m12a1001, Continues through
Treasure Town and the beach into chapter 11 (its free roam at (14, 1)). `ch10dusk` now ends
in chapter 10b's crew room.
