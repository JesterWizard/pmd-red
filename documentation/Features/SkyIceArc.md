# The ice arc (EoS's S02): Scizor and Froslass

After Sky Peak is cleansed (`SCENARIO_MAIN` 29,31), a day's end
(`SKY_DAY_END`) moves the story to 29,32, as in EoS, and Mr. Mime's tale of the
lost explorer Scizor plays the next morning (or on walking south from the Sky
Peak crossroads). The Miracle Sea arc (SkyManaphyArc.md) follows. Events: `src/data/ground/sky/sky_ice_events.h`. Scenes: groups 78-86 of
`events/sky/scenes/sky_d13p02_scenes.scene`, written by
`tools/event_editor/icearc/scenes.py` (run after `skypeak/epilogue.py`).

| Step | What plays | Scenario after |
|---|---|---|
| Mr. Mime (78), the world map (85) | the clouds part over the Icy Area; "Set out for Blizzard Island?" (No goes back to town) | 29,33 |
| Blizzard Island | 20 floors, climbing (Red's `DUNGEON_ROCK_PATH` slot) | |
| Its far side (79, the world map 86, 80) | the chasm, the save statue, Crevice Cave marked | 29,35 |
| Crevice Cave | descending (`DUNGEON_SNOW_PATH`) | |
| The rest stop (87, `MAP_SKY_CREVICE_REST`, D79P21A) | a free roam with a save statue; north asks to go on, south to go back to Treasure Town | |
| Lower Crevice Cave | descending (`DUNGEON_MT_FARAWAY`) | |
| Crevice Cave Pit (81, or 82 on a retry) | Froslass, then the fight (`DUNGEON_MT_FREEZE_PEAK_2`) | 29,37 |
| Scizor (83, 84) | freed, back at the crossroads | 29,39 |

Losing any of them returns to the crossroads; going south again retries (the
tale is not retold). Maps: `MAP_SKY_BLIZZARD_ENTRY` (D79P11A) and
`MAP_SKY_CREVICE_PIT` (D79P41A, rendered from the fixed floor by
`tools/convert_eos_ground_map.py --dungeon`). Floors:
`src/data/sky_blizzard_island_floors.h`, `sky_crevice_cave_floors.h`,
`sky_lower_crevice_floors.h`, `sky_crevice_pit_floors.h`.

## Left out

- EoS's repeat-visit scenes (s02p0401, s02p1001).
- Dungeon music that EoS picks at random is fixed per dungeon.

## Compared with the DS game

Scene by scene with `scripts/cloud/compare/side_by_side.py` (EoS started at
`EVENT_S02_01`, `_02`, `_03`, `_05`, `_07` by `melonds/eos_skip.py`). The pit's
camera looks 32 px higher than EoS's so the ice block stays on the GBA's
shorter screen, and EoS's top-screen world maps (`MAP_SKY_WORLD_MAP_6` ..
`_8`, S01P01A's levels 6 to 8) play after their scenes, with the dot
(`worldmap_BlinkMark`) blinking on the new place. The blizzard (EoS effects
647 and 648, with 647's wind sound) is `SKY_BUBBLES_BLIZZARD`
(`src/sky_bubbles.c`, `tools/make_sky_snow.py`: EoS's 24 px pattern and speed),
and the ice around Scizor shatters with EoS's own sound. The other EoS
adventurers in the scene files are only there for a bigger team and do not
show with a team of two. The dungeon fights were not compared.

## Tests

`scripts/cloud/sky_regression.sh -k icearc`: the whole arc from
`DEBUG_BOOT_EVENT=SKY_ICE_START DEBUG_BOOT_SCENARIO=29,31`, with the team kept
full and wild Pokémon on 1 HP (so difficulty is not tested), and the sprite
audit.
