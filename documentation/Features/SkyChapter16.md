# Sky demake: chapter 16, "A New Dawn"

EoS's chapter 16 is its M20 scripts. The team is back in the present with
Grovyle, hides at Sharpedo Bluff, plans the way to the Time Gears, goes
through Treeshroud Forest, and resolves to go home to Wigglytuff's Guild. After
m20a0901's save ((22, 0)) chapter 17 follows.

## What plays

| When | Scripts |
|---|---|
| after chapter 15's m19b1014 ((21, 0)) | m20a0101 (the card, (21, 1)) and its save |
| on | m20a0201, 0202, 0203, 0205, m18d0112 (remembered), m20a0207 and its save |
| on | m20a0301, 0302, m19d1072, m20a0305, m05d0332, m20a0307, m10d0952, m20a0309 .. 0312 (the world map), m20a0401; free roam at Treeshroud Forest's way in |
| the way on | m20a0501's question ((21, 2)); Treeshroud Forest |
| fainting there | m20a0601, back to the way in |
| Treeshroud Forest cleared | m20a0701 .. 0704, m16d0712 (remembered), m20a0706, 0707, 0801, 0901 ((22, 0)) and its save; chapter 17 |

The station is gs199 (Red's Frosty Forest middle), its scenes in
`events/sky/scenes/sky_d10p02_scenes.scene`, made by
`python3 tools/event_editor/ch16/station.py EOS.nds`. The event scripts are in
`src/data/ground/sky/sky_ch16_events.h`.

## Dungeon

| EoS | Red's slot | Floors |
|---|---|---|
| 34 Treeshroud Forest | Meteor Cave | 20, going down |

Tilesets: EoS 37 on B1F-B8F, 38 from B9F (`sky_brine_cave_tileset.h`,
`sky_brine_cave_deep_tileset.h`). Floors: `tools/make_sky_dungeon_floors.py`
(TM items are left out; the Petrify Orb stands in for the Foe-Hold Orb).
There is no boss.

## Not as on the DS

- After "Yes" at the way in, EoS walks the team out of the top of the map; here
  the scene fades out.
- m20a0901 walks its menu back to the same question after "Treasure Town", as
  EoS does; only the guild goes on.
- Volume changes and two screen effects (back_SetEffect 11 / 12) are left out;
  each is a comment in the scene file.

## Tests

`ch16` and `ch16faint` (`scripts/cloud/sky_regression/checks/chapter16.py`).

The code's identifiers for this dungeon and its maps say `BRINE_CAVE`; it is
EoS's Treeshroud Forest (dungeon 34, level D24). Brine Cave is dungeons 35-37,
in chapter 18.
