# Sky demake: chapter 9, "The Mystery of Fogbound Lake"

`chapter_status.py --chapter 9` means EoS's M10 scripts: EoS's in-game
chapter 9, "The Mystery of Fogbound Lake" (its card is in m10a0101). The
expedition climbs Steam Cave and Upper Steam Cave, fights Groudon at the peak,
meets Uxie, sees Fogbound Lake and its Time Gear, and goes home. After
m10a1213 EoS's chapter 10 begins (scenario (12, 0)): our chapter 10
([SkyChapter10.md](SkyChapter10.md)).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 9` (every M10 scene ported; m10d0952 is a flashback EoS plays in
its chapter 20, after the demo's end: the debug menu's Scenes plays it, in
EoS's warm flashback tint, `SKY_VISION_TINT_WARM`: its `screen_FlushOut(..,
8, 0, 0, 0)` was drawn black).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M10_01 | (11, 0): after m09a0701 | m10a0101 (D09P11A: the card, Steam Cave's way in, (11, 1)); the free roam |
| EVENT_M10_02 / _03 | the way on (enter01) | m10a0201 ("Are you ready?"); at (11, 1) m10a0301 (P03P02A: the guild at the lake, Team Skull's gas, (11, 2)); into Steam Cave |
| EVENT_M10_04 | fainted in Steam Cave | m10a0401; the way in |
| EVENT_M10_05 | Steam Cave cleared the first time | m10a0501 (D10P21A: the rest stop, (11, 3)); the free roam |
| EVENT_M10_06 / _07 | the rest stop's way on | m10a0601; at (11, 3) m10a0701 (the hero's vision, (11, 4)); into Upper Steam Cave |
| EVENT_M10_08 | fainted in Upper Steam Cave or at the peak | m10a0801; the rest stop |
| EVENT_M10_09 | Upper Steam Cave cleared at (11, 4) | m10a0901 (D10P41A: the peak), m10a0902 (the guild at the lake), m10a0903, m10a0904 (D09P11A, the rain), m10a0905 (Groudon, (11, 5)); into Steam Cave Peak |
| EVENT_M10_10 | Upper Steam Cave cleared at (11, 5) | m10a1001; into Steam Cave Peak |
| EVENT_M10_11_12 | Groudon beaten | m10a1101 (Uxie; EoS's compulsory save); m10a1201 .. m10a1213 (P04P01C / V10P01C / V10P03C / V03P09A: Fogbound Lake, the Volbeat and Illumise, the Time Gear, the way home; (12, 0) and the save) |

## How it is built

- **Dungeons**: EoS's Steam Cave (14) on Red's Frosty Forest (`DUNGEON_ENTER`
  13), Upper Steam Cave (15) on Frosty Grotto (14), Steam Cave Peak (16) on
  Magma Cavern Pit (18): EoS floors (1F-8F, 1F-7F, both going up), spawns,
  items, floor properties, EoS tileset 12 on Red id 0x2E (Magma Cavern's: lava,
  Rock camouflage) and music ("Steam Cave" 965, "Upper Steam Cave" 966).

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 14 sSteamCave > src/data/sky_steam_cave_floors.h
  tools/make_sky_dungeon_floors.py EOS.nds 15 sUpperSteamCave > src/data/sky_upper_steam_cave_floors.h
  tools/make_sky_dungeon_floors.py EOS.nds 16 sSteamCavePeak --boss-codes 16 > src/data/sky_steam_cave_peak_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 12 sSteamCave > src/data/sky_steam_cave_tileset.h
  tools/convert_eos_dungeon_tileset.py EOS.nds bg2 sSteamCavePeak > src/data/sky_steam_cave_peak_tileset.h
  ```

  (`make_sky_dungeon_floors.py` now names Farfetch'd, and leaves out the Pure
  Seed and the All-Mach Orb; EoS's Foe-Hold Orb is Red's Petrify Orb.) After
  any of them `SKY_CH9_GETOUT_EVENT` runs (their scriptID3 in
  src/code_80A26CC.c).
- **The Groudon fight**: the peak is EoS's fixed floor 3 in Red's Skarmory room
  (`FIXED_ROOM_MT_STEEL_SKARMORY`, Groudon in its slot, EoS's boss stats) on
  EoS's fixed-floor background 2 (Red pre-drawn id 0x43, 926 tiles: the grid
  tiles move after them), as Mt. Bristle Peak's Drowzee:
  [`src/dungeon_cutscene_steam_cave.c`](../../src/dungeon_cutscene_steam_cave.c)
  (`CUTSCENE_STEAM_CAVE_PEAK`) sets the team and Groudon up, plays the boss
  transition and Boss Battle!, and wins the dungeon once Groudon is down. The
  scene on the ground (m10a0905 / m10a1001) keeps EoS's white flashes.
- **Maps**: `MAP_SKY_STEAM_CAVE` (D09P11A), `MAP_SKY_UPPER_STEAM_CAVE`
  (D10P21A), `MAP_SKY_STEAM_CAVE_PEAK` (D10P41A), `MAP_SKY_FOGBOUND_LAKE`
  (P04P01C), `MAP_SKY_FOGBOUND_LAKE_GEYSERS` (V10P01C, its tile animation
  kept), `MAP_SKY_FOGBOUND_LAKE_TIME_GEAR` (V10P03C, both animated BPAs
  streamed as `EV1003C1.bpa`; EoS shows its water column over both screens,
  so m10a1209 and m10a1211 start at its top and pan down to the base);
  chapter 8's P03P02A and
  chapter 3's V03P09A as `MAP_SKY_FOGGY_FOREST_END_CH9` / `MAP_SKY_TIME_FLOW_CH9`
  (gs189); the free roam's `MAP_SKY_STEAM_CAVE_CH3`, `MAP_SKY_UPPER_STEAM_CAVE_CH3`
  (gs181). `tools/add_sky_ground_map.py` now registers a map whose id is a
  prefix of another's (`..._LAKE` / `..._LAKE_VIEW`) and a converted BPA.
  Station: gs189 (Red's Mt. Thunder middle slot),
  [`events/sky/scenes/sky_d06p02_scenes.scene`](../../events/sky/scenes/sky_d06p02_scenes.scene):

  ```bash
  python3 tools/event_editor/ch9/station.py EOS.nds   # eos_import.py --chapter9-station + its touches
  ```

  Its touches: m10a0201 / m10a0601 hand over to the event scripts
  (`SKY_CH9_LAKESHORE_EVENT`, `SKY_CH9_VISION_EVENT`) where EoS calls
  EVENT_M10_03 / _07; m10a1213's Special Episode unlock (Igglybuff the
  Prodigy) is left out (the demo has no Special Episodes); its Treasure Bag
  reward stays (the bag holds 40 items from then on); EoS's effects with no GBA
  counterpart are comments.
- **Actors**: Groudon, Uxie, and Fogbound Lake's four Volbeat and four
  Illumise (a kind each, as `SKY_LIVES_MAGNEMITE2`: Red keeps one ground actor
  a kind): `SKY_LIVES_GROUDON` .. `SKY_LIVES_ILLUMISE4` (213-222).
  Groudon is `gAxGroudonsky` (Red's sprite with EoS's ground groups 13-18,
  `convert ... dex383 groudonsky --colours-from groudon --keep-red
  --ground-groups all --max-tiles 0 --ground-max-tiles 64`): the illusion's
  flicker (group 15, BEATEN, m10a1206 / m10a1208), its roar (14), its blast
  (16) and m11a0705's looping flicker (18). Red's 13 groups made those fall
  back to its attack (DEC-164, DEC-174).
- **Objects**: `tools/add_sky_ornament.py` (new: every table an EoS object
  needs, in one step): the lake's lights (v10p01c1-3, one palette: Red has two
  extra object palettes on screen, and three made the geysers' scene stop on a
  fatal error), the water over the Time Gear (v10p03c1: its right half is
  its left half mirrored, pieces with no image of their own that
  `convert_eos_wan_to_ax.py` now reads from the WAN's tile numbers; before,
  they all drew one piece and the Volbeat and Illumise scene showed a bare
  block of the map, DEC-165), Team Skull's gas
  (g01p03a2) and Steam Cave's small steam vents (d09p11a2, d09p11a3). EoS's
  big vent and steam burst (d09p11a1, d57p41a1) are left out: beside the way
  in's 2700 streamed tiles either one broke the free roam's map.
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 9 card over
  V09P04A (156, 140).
- **Sound**: EoS se 0x1B02-0x1B17 (Groudon's steps and roars, the explosion,
  Uxie, the lake's light, the guild charging in) as slots 577-590 (the charge
  loops); music: the Sky Jukebox's "Steam Cave", "Upper Steam Cave", "Time
  Gear", "Time Restored", "Memories Returned", and EoS bgm0106 "Rain1" as
  story song 84 (with chapter 10b's "Ocean3" and "Static Noise", 85 and 86).
- **Flow**: [`src/data/ground/sky/sky_ch9_events.h`](../../src/data/ground/sky/sky_ch9_events.h)
  in Red's `EVENT_M01E09A_*` slots. m09a0701 now goes on with
  `SKY_CH9_ARRIVAL_EVENT`; EVENT_DIVIDE / Continue at (11, 0) plays the
  arrival, after m10a1101's save (`SKY_CH9_FLAG_SAVED`, EoS's bit 8)
  `SKY_CH9_AFTER_SAVE_EVENT`, any other (11, x) is the free roam. A save from
  the old demo end at (11, 0) goes on with the arrival.

## Free roam

Steam Cave's way in (gs181 group 71) and the rest stop in Upper Steam Cave
(group 72), `tools/event_editor/ch9/camps.py`:

```bash
python3 tools/event_editor/ch9/camps.py EOS.nds
```

- Nobody else is there (EoS's um1000 shows no one at (11, x)).
- The way on (EoS enter01): `SKY_STEAM_CAVE_WAY_ON_EVENT` / `SKY_REST_STOP_WAY_ON_EVENT`.
- The Kangaskhan Rock (D09P11A enter06: "Check Storage" / "Save") and the
  rest stop's (D10P21A enter02: "Save"); Continue comes back beside it. Both
  are drawn (`SKY_OBJ_KANGASKHAN_ROCK`, [SkyChapter8.md](SkyChapter8.md));
  before, the talk spot was there but no rock (DEC-161, DEC-163).

## Differences from EoS

- m10a1213's world map (the clouds lift from Fogbound Lake: EoS's level 1 to
  2, gs189 group 29) dissolves them in a dither ([SkyChapter11.md](SkyChapter11.md),
  "The clouds part").
- The Special Episode's unlock is left out.
- Two of Steam Cave's steam objects are left out (above).

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH9_START`: (11, 0), the arrival at Steam Cave.
- `make DEBUG_BOOT_EVENT=SKY_REST_STOP_DEBUG_EVENT`: the rest stop at (11, 4).
- `make DEBUG_BOOT_EVENT=SKY_STEAM_CAVE_PEAK_DEBUG_EVENT`: EVENT_M10_09 and the Groudon fight.

## Tests

`ch9cave` walks Steam Cave floor by floor (level 45, seed 7) to the rest stop
(DEC-162: no freeze after the first floor; not reproduced in the debug boot,
at level 20 with seeds 1-3, or with a faint on 1F).

`scripts/cloud/sky_regression.sh --rom ch9 --rom ch9peak`
([`checks/chapter9.py`](../../scripts/cloud/sky_regression/checks/chapter9.py)):
`ch9` plays the arrival, the free roam and the way on (m10a0301) into Steam
Cave; `ch9peak` plays EVENT_M10_09 in EoS's order, wins the Groudon fight,
saves at m10a1101, Continues through Fogbound Lake to (12, 0) and chapter
11's crew room. `ch8forest` now
ends with chapter 9's arrival.
