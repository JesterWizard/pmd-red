# Sky demake: chapter 18, "Lapras"

EoS's chapter 18 is m22a0901 to m22a1004 and its M23 scripts (card 19 is in
m24a0102). The guild sends the team off, Lapras carries them over the sea, and
the guild's expedition goes through Brine Cave. The current save handover is
at (23, 4) after m23a1008.

## What plays

| When | Scripts |
|---|---|
| down the path to the beach at (23, 3) | m22a0901 (the card), m01d0284, 0903, the night at the guild, the morning, 1002 to 1004: the crossing ((24, 0)) |
| the expedition | m23a0101 ((24, 1)), 0201; Brine Cave |
| Brine Cave cleared | m23a0501 ((24, 2)); free roam at the stop |
| on from the stop | m23a0402; Lower Brine Cave |
| Lower Brine Cave cleared | m23a0701 ((24, 3)), 0703, 0704, 0706; the fight with Kabutops and two Omastar |
| the fight won | m23a0901, 1001, 1002, 1003, 1007, 1008; the demo's end |

Beaten back out of Brine Cave (m23a0301) or Lower Brine Cave (m23a0601), the
team is in free roam before it, with a Kangaskhan Rock (storage and save).
Beaten by Kabutops, m23a0801 goes straight back in.

## Dungeons

| EoS | Name | Red's dungeon it plays on | Floors |
|---|---|---|---|
| 35 | Brine Cave | Grand Sea | 9 |
| 36 | Lower Brine Cave | Remains Island | 5 |
| 37 | Brine Cave Pit (the boss room) | Murky Cave | 1 |

The floors are `src/data/sky_brine_cave2_floors.h`, `sky_lower_brine_floors.h`
and `sky_brine_pit_floors.h` (`tools/make_sky_dungeon_floors.py`); the fight is
`src/dungeon_cutscene_brine_pit.c`.

Chapter 16's dungeon is Treeshroud Forest; its code identifiers still say
BRINE_CAVE.

## Files

* Part one: `events/sky/scenes/sky_d11p02_scenes.scene` (gs202), made by
  `python3 tools/event_editor/ch18/station.py EOS.nds`.
* The expedition: `events/sky/scenes/sky_d11p03_scenes.scene` (gs203), made by
  `python3 tools/event_editor/ch18/station_b.py EOS.nds`; its groups 21 and 22
  are the two free roams.
* Event scripts: `src/data/ground/sky/sky_ch18_events.h`.
* Tests: `ch17beach`, `ch18cave`, `ch18faint`, `ch18lowerfaint`, `ch18pitloss`
  (SkyTesting.md).

The guild members' talks at Brine Cave's way in are ported. The carving's
humming (EoS bgm0117 Glowing Noise) plays on the ambience player
(`MUS_SKY_GLOWING_NOISE`, converted by `tools/eos_music/convert_eos_bgm.py`).
- m22a0903's third look at the crossing (`CROSSING_SEA_FAR`) and m23a1003's
  lit carving (`BRINE_CARVING_GLOW`) are cutaways of their own. The carving's
  two pictures keep to 384 tiles over the streamed Brine Cave map (480 reset
  the game).

- The debug menu's Scenes lists the chapter through its end: the ways on
  from the two free roams and every scene out of the three parts of Brine Cave.

## Rooms, the pit's picture and the beam

- The mid-dungeon rest stops (D10P21A, D12P21A, D15P21A, D21P21A, D26P21A)
  are drawn by EoS with their dungeon's tileset; the level's own BPC is
  placeholder art. `convert_eos_ground_map.py EOS.nds d26p21a ED2621A --dungeon D26P21A`.
- Fixed-floor backgrounds with more than 12 palettes (dungeon_bg2, bg7) are
  folded to Red's 12 by `convert_eos_dungeon_tileset.py`.
- The beam of light is additive in EoS:
  `convert_eos_wan_to_ax.py ornament EOS.nds GROUND/v23p04a1.wan pita --own-palette --additive 248,144,136`.
