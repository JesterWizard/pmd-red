# The Miracle Sea arc (EoS's S03): Manaphy

Follows the ice arc (SkyIceArc.md). Events:
`src/data/ground/sky/sky_sea_events.h`. Scenes: groups 88-116 of
`events/sky/scenes/sky_d13p02_scenes.scene`, written by
`tools/event_editor/manaphy/scenes.py` (run after `skypeak/epilogue.py` and
`icearc/scenes.py`). The story moves on at a day's end (`SKY_DAY_END`), by EoS's
conditions, and plays the next morning.

| Unlock | What plays | Scenario after |
|---|---|---|
| (29,39) and a day with a cleared job | Sunflora in the guild (88), the world map (115), "Set out for the Surrounded Sea?" | 29,41 |
| Surrounded Sea (19 floors, `DUNGEON_PURITY_FOREST` slot) | the Egg (89); the next morning it hatches (90, 91) | 29,42 |
| The mornings (29,42 to 29,47) | raising Manaphy: the bluff, the crossroads and the beach (92-101) | 29,48 |
| (29,48) | Manaphy falls ill (102-105), the world map (116), "Set out for the Miracle Sea?" | 29,49 |
| Miracle Sea (18 floors, `DUNGEON_WISH_CAVE` slot) | its rest stop (114, `MAP_SKY_MIRACLE_REST`, D35P21A): north goes on, south goes back to town | |
| Deep Miracle Sea (same slot) | the Phione (107), then Gyarados | 29,51 |
| Miracle Seabed (`DUNGEON_PURITY_FOREST`, EoS fixed floor 13) | Gyarados (108, the fight) | |
| Winning | the cure, the farewell (109-113) | 29,52 |
| A day's end, then a day with two cleared jobs | | 29,53, 29,54 |

Losing a dungeon returns to town; the question is asked again the next morning.
The GBA's post-game has no townsfolk to talk to, so the scenes EoS starts that
way play in the morning. EoS's Wonder Egg item is a scenario flag, and the Blue
Gummi question takes the "has it" branch without using one.

Maps: `MAP_SKY_SURROUNDED_END` (D34P41A), `MAP_SKY_MIRACLE_REST`,
`MAP_SKY_MIRACLE_DEPTHS`. Scenes that EoS plays on shared maps use `_PEAK`
aliases (a map id of their own, so that `SELECT_MAP` picks Sky Peak's station).
Each actor in a scene needs a kind of its own (`SKY_LIVES_PHIONE`..`8`). The
two boss rooms (Froslass's and Gyarados's) use the Brine Cave Pit's set-up, not
Red's Skarmory cutscene.

## Left out

- EoS's treasure fixed floors in dungeons 50 and 52.
- The dungeons' music is Brine Cave's (EoS's mappa music 34/35 is not
  converted).

## Tests

`scripts/cloud/sky_regression.sh -k sea_`: the Surrounded Sea, the run from
(29,48) through the rest stop to Gyarados and the farewell, each morning at
29,42-47, and the day's end at 29,31 and 29,52. The team is kept full and wild
Pokémon are on 1 HP, so difficulty is not tested. The scenes have not been
compared side by side with the DS game.
