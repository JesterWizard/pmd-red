# Sky demake: chapter 8, "Groudon's Heart"

`chapter_status.py --chapter 8` means EoS's M09 scripts: EoS's in-game
chapter 8, "Groudon's Heart" (its card is in m09a0101). The expedition reaches
its base camp past Mt. Horn; the team searches Foggy Forest (or takes Forest
Path), finds the rune stone behind the Groudon statue, the hero's dizzy spells
show what the Dimensional Scream saw, the fog clears over Fogbound Lake, and
Team Skull comes along. After m09a0701 EoS's chapter 9 begins (scenario
(11, 0)): our chapter 9 ([SkyChapter9.md](SkyChapter9.md)).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 8` (every M09 scene ported, the flashbacks m09d0112 and m09d0652
too: EoS plays them in its chapters 15 and 19, after the demo's end; the debug
menu's Scenes plays them).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M09_01 | (10, 0): Mt. Horn cleared | m09a0101 (D08P11A: the card, the base camp, Wigglytuff's plan, (10, 1)); the camp |
| EVENT_M09_02 | the camp's way on at (10, 1) (um0903) | m09a0201 (Foggy Forest or Forest Path; (10, 2)) |
| EVENT_M09_05 | the camp's way on later (um0905) | m09a0501 |
| EVENT_M09_03 | Forest Path cleared the first time | m09a0301 ((10, 3)); the camp |
| EVENT_M09_04 | fainted in Foggy Forest or Forest Path | m09a0401; the camp |
| EVENT_M09_06_07 | Foggy Forest cleared | m09a0601 (P03P01A: where are we, the rune inscription), m09d0612-m09d0615 between c00a0701 / c00a1701 (the dizzy spells), m09d0212 (the camp), m09a0605 (the rune stone), m09a0606 (P03P02A: Fogbound Lake), m09a0608 (V09P04A, EoS's compulsory save); then m09a0701 (Team Skull), (11, 0) |

A second clear of Forest Path goes back to the camp, as EoS.

## How it is built

- **Dungeons**: EoS's Foggy Forest (12) on Red's Mt. Blaze (`DUNGEON_ENTER`
  11) and Forest Path (13) on Mt. Blaze Peak (12): EoS floors (1F-11F,
  1F-5F, both going up), spawns, items, floor properties (Foggy Forest's fog),
  EoS tilesets 10 and 11 on Red ids 0x0A and 0x0E (Grass camouflage),
  "Foggy Forest" (964) / "Cave and Side Path" (962).

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 12 sFoggyForest > src/data/sky_foggy_forest_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 10 sFoggyForest > src/data/sky_foggy_forest_tileset.h
  # likewise 13 sForestPath / 11
  ```

  After either `SKY_CH8_GETOUT_EVENT` runs (their scriptID3 in src/code_80A26CC.c).
- **Maps**: `MAP_SKY_BASE_CAMP` (D08P11A), `MAP_SKY_FOGGY_FOREST_END`
  (P03P01A; P03P02A has the same background), `MAP_SKY_FOGBOUND_LAKE_VIEW`
  (V09P04A), pixel-identical to EoS (P03P01A in each of its BPA's three
  frames, `--compare --frame N`); the camp in the free roam is
  `MAP_SKY_BASE_CAMP_CH3` (gs181). Station: gs188 (Red's Mt. Thunder
  entrance slot), [`events/sky/scenes/sky_d06p01_scenes.scene`](../../events/sky/scenes/sky_d06p01_scenes.scene):

  ```bash
  python3 tools/event_editor/ch8/station.py EOS.nds   # eos_import.py --chapter8-station + its touches
  ```

  Its touches: EoS's `supervision_Acting(0)` called twice (m09a0301, m09a0201)
  is kept once (a second SELECT_ENTITIES would start the actors' scripts again,
  one cue behind the station); the rune stone's own coroutine only holds, so
  it waits for the station's SetAnimation calls; a WaitAnimation after an
  animation the GBA has no counterpart for (the partner's 73, the apple's 17)
  is left out (it would wait on the idle loop for ever); m09a0701's actors and
  objects leave when it ends (CANCEL_ENTITIES), as EoS's acting does; groups
  16 and 17 are the flashbacks m09d0112 (the base camp: "I know this place!")
  and m09d0652 (the rune stone opens), EoS's warm flashback tint as
  `SKY_VISION_TINT_WARM` (as m09d0212).
- **Objects**: `SKY_OBJ_CAMP_SPARKLE` (90, d08p11a1), `SKY_OBJ_RUNE_STONE`
  (91, p03p01a1: 0 at rest, EoS 18 its flash, 19 open; converted with
  `--own-palette --palette-rows`: EoS draws the statue's glowing red eye with
  its WAN palette's row 4 and the statue's flash with rows 1-3, which the
  ornament's one palette keeps by folding every row's colours into 15) and
  `SKY_OBJ_RUNE_STONE_STILL` (92, p03p02a2, on the stone's palette): ornaments
  (`convert_eos_wan_to_ax.py ornament`), extend palettes 0x132 / 0x133.
  Their `gGroundObjectKinds` sizes (VRAM in 16-tile units) are 8 and 7: the
  stone's biggest pose takes 120 tiles and the still one 104, and the old
  sizes (3 and 1) let the next sprite's tiles (m09a0605's Corphish) overwrite
  the statue's face.
- **Waterfalls**: P03P01A's BPA (590 tiles, 3 frames of 10 ground frames)
  animates as in EoS although the map streams (3289 tiles): its 958
  animated tiles (one per flip used) have frames 1-2 in
  `data/map_bg_anim/EP0301A1.bpa`, re-uploaded where the view shows them
  ([SkyDemake.md](SkyEosMaps.md#eos-maps), tile animation on streamed maps;
  checks `ch8_waterfalls_animate`, `ch9_waterfalls_animate`). Before, the
  falls stood still on frame 0.
- **Layers**: P03P01A / P03P02A's waterfalls are its front layer, and EoS's
  m09a0701 ends with the team walking behind the right one ((66, 64),
  (68, 64)); EoS lifts its objects over that layer with `SetOutputAttribute`
  (lives / object flag `0x80000`). So on `MAP_SKY_FOGGY_FOREST_END` (and
  `_CH9`) the actors take priority 3, under the front layer, as on Red's
  dual-layer maps (`GroundSprite_ActorsBehindFrontLayer` in
  `src/ground_sprite.c`); the other EoS maps keep them over both layers.
- **CG**: the rune inscription (EoS V09P01A, `RUNE_INSCRIPTION`, id 23;
  `tools/make_sky_cutaways.py`), stored as 600 raw tiles ("RAW8") that go
  straight to VRAM: over the streamed P03P01A there is no heap to unpack a
  full picture (160 merged tiles fitted, and looked broken).
- **Weather**: P03P01A's mist (EoS's level weather) is `SKY_FOG on=2`,
  drifting semi-transparent sprites (`src/sky_fog.c`): the map's two layers
  leave no BG for the weather layer.
- **Water**: V09P04A's falls and lake animate (its BPA is streamed,
  `data/map_bg_anim/EV0904A1.bpa`).
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 8 card over
  V09P01A (160, 120).
- **Sound**: EoS se 0x1A0F-0x1A12 (the statue's stone, its two flashes, Team
  Skull's apples) as slots 573-576. The apples' sound repeats until the scene
  ends, as EoS's (`SCENE_SE_REPEAT` in `tools/eos_music/sky_red_se_map.py`: its
  sequence has no loop point, so it loops whole; m09a0701 stops it with
  `FANFARE_STOP2` at its end). It plays on SE player 7, which no other sound
  uses: on player 5 the scene's next SE took its place (EoS gives each SE a
  channel of its own).
- **Flow**: [`src/data/ground/sky/sky_ch8_events.h`](../../src/data/ground/sky/sky_ch8_events.h)
  in Red's `EVENT_M01E08B_*` slots: `SKY_CH8_ARRIVAL_EVENT`,
  `SKY_BASE_CAMP_WAY_ON_EVENT`, `SKY_CH8_GETOUT_EVENT`,
  `SKY_FOGGY_FOREST_CLEARED_EVENT`, `SKY_CH8_AFTER_SAVE_EVENT` (Continue goes
  on there: `SKY_CH8_FLAG_SAVED`, EoS's bit 8 at (10, x)). Mt. Horn cleared
  now leads to (10, 0); EVENT_DIVIDE / Continue at (10, 0) plays the arrival,
  any other (10, x) is the camp's free roam; m09a0701 goes on with chapter 9's
  arrival (`SKY_CH9_ARRIVAL_EVENT`; its chapter card lets the forest's map go
  first, `GroundMap_Select`: the card's art did not fit beside it). A save
  from the old demo end at (10, 0) goes on with the arrival. A save on the
  forest's map works as EoS's: the scripted save
  (`SkyStory_SaveGame`, `src/sky_story.c`) lets the map's collision buffer go
  for the write and rebuilds it after, as Red's save menu does (the save's
  24 KB did not fit beside the forest's 35 KB of collision).
- **Debug menu**: Scenes lists chapter 8 (the arrival, Foggy Forest, its
  clear, after the save) and the flashbacks (`s_script_SKY_CH8_FLASHBACKS`,
  `tools/make_sky_debug_scenes.py`).

## Free roam

The base camp (gs181 group 69, `tools/event_editor/ch8/camp.py`):

```bash
python3 tools/event_editor/ch8/camp.py EOS.nds
```

- EoS's um0900: at (10, 1) Chatot (um0901, drawn over the tent's front
  layer) and Wigglytuff (um0902); from (10, 2) Chatot by the path (um0904).
- The way on (um09's trigger): `SKY_BASE_CAMP_WAY_ON_EVENT`. EoS asks "Are
  you ready?" (m09a0201 / m09a0501) on the map as it is: the trigger keeps the
  hero's and the partner's places (`SKY_TEAM_POS mode=1`), and gs188 groups 2
  and 3 put them there (their sector 1, `SKY_TEAM_POS mode=3`) before the
  question; either answer's scene then takes over with its own actors
  (`CANCEL_ENTITIES`, `supervision_Acting(0)`).
- The Kangaskhan Rock (enter05): "Check Storage" / "Save" (Continue comes back
  to the camp). It is drawn: `SKY_OBJ_KANGASKHAN_ROCK` (116), EoS's
  monster.md 554 sprite (the camps' actor OBJECT001 / OBJECT002) as an
  object on Red's overworld palette 5, solid and talked to as Red's kind 15
  (`tools/add_sky_ornament.py EOS.nds md:554 kangaskhanrock
  SKY_OBJ_KANGASKHAN_ROCK --red-palette`). Every camp's rock uses it (chapters
  7-12); it stands on EoS's talk spot (the NULL object), about a tile above
  EoS's actor.

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH8_START`: (10, 0), the arrival at the base camp.
- `make DEBUG_BOOT_EVENT=SKY_BASE_CAMP_DEBUG_EVENT`: the camp at (10, 2).
- `make DEBUG_BOOT_EVENT=SKY_FOGGY_FOREST_DEBUG_EVENT`: Foggy Forest 1F at (10, 2).

## Tests

`scripts/cloud/sky_regression.sh --rom ch8 --rom ch8forest --rom ch8path`
([`checks/chapter8.py`](../../scripts/cloud/sky_regression/checks/chapter8.py)):
`ch8` plays the arrival, Chatot's talk and the way on into Foggy Forest
(the question on the lit camp, not on black);
`ch8forest` walks Foggy Forest and plays EVENT_M09_06_07 in EoS's order to its
save (m09d0612's lines on black after the dizzy spell's white, m09d0212's
flashback on the tinted camp, the statue's red eye in m09a0605, the
waterfalls animating: `ch8_waterfalls_animate` in
[`checks/stream_anim.py`](../../scripts/cloud/sky_regression/checks/stream_anim.py)), then its
Continue, m09a0701 and chapter 9's arrival at (11, 0); `ch8path` takes Forest
Path from the camp, its first clear (10, 3), and saves at the camp's rock.
The dungeon walker (drivers.py `_walk_run`) now also gets past a recruit's
nickname keyboard.
