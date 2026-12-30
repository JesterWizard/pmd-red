# The ice arc (EoS's S02): Scizor and Froslass

After Sky Peak is cleansed (`SCENARIO_MAIN` 29,31), walking south from the Sky
Peak crossroads (to Treasure Town) plays Mr. Mime's tale of the lost explorer
Scizor. Events: `src/data/ground/sky/sky_ice_events.h`. Scenes: groups 78-84 of
`events/sky/scenes/sky_d13p02_scenes.scene`, written by
`tools/event_editor/icearc/scenes.py` (run after `skypeak/epilogue.py`).

| Step | What plays | Scenario after |
|---|---|---|
| Mr. Mime (78) | "Set out for Blizzard Island?" (No goes back to town) | 29,33 |
| Blizzard Island | 20 floors, climbing (Red's `DUNGEON_ROCK_PATH` slot) | |
| Its far side (79, 80) | the chasm, Crevice Cave | 29,35 |
| Crevice Cave | descending (`DUNGEON_SNOW_PATH`) | |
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

- The rest stop before Lower Crevice Cave (D79P21A) and EoS's repeat-visit
  scenes (s02p0401, s02p1001).
- The silent adventurers in the background, the ice pillars in the Pit, the ice
  sound effects and the particle effects.
- Dungeon music that EoS picks at random is fixed per dungeon.
- Not compared side by side with the DS game.

## Tests

`scripts/cloud/sky_regression.sh -k icearc`: the whole arc from
`DEBUG_BOOT_EVENT=SKY_ICE_START DEBUG_BOOT_SCENARIO=29,31`, with the team kept
full and wild Pokémon on 1 HP (so difficulty is not tested), and the sprite
audit.
