# Sky demake: chapter 21 (the ending)

EoS's chapter 21 (internally chapter 25) is its M26 scripts:
`EVENT_M26_01_08`, the ending. Dialga is down; the light at the pinnacle
restores time, the team flies the Rainbow Stoneship home, Treasure Town
and the guild celebrate, the credits montage rolls past every place the
journey touched, and the last looks home close the main story at
scenario (29, 0). It continues chapter 20
([SkyChapter20.md](SkyChapter20.md)): EoS 43 cleared sets (27, 0) and
jumps to `SKY_CH21_START`.

The postgame proper (free roam with the Special Episodes) is not yet
hooked: the ending finishes at the demo end's save, note and crossroads
free roam, as before. EoS's bit-8 replay branch of the coroutine (from
m26a0401) is in the station draft but the event script plays the full
first chain.

## Maps

On station gs206 (Red's Magma Cavern End slot):

| EoS | GBA map | Notes |
|---|---|---|
| D30P32A | SKY_PINNACLE_FIELD | the pinnacle field (also plays D30P34A's one scene: space) |
| D30P33A | SKY_PINNACLE_RIDGE | the pinnacle ridge |
| V26P02A | SKY_RETURN_SEA | the flight home over the sea |
| V26P03A | SKY_RETURN_CLOUDS | through the clouds |
| V26P05A | SKY_RETURN_SHORE | the beach panorama |
| V26P07A | SKY_RETURN_FALLS | the waterfall view |
| V26P09A | SKY_RETURN_TOWER | the tower from afar |
| V26P10A | SKY_RETURN_ISLE | the isle below |
| V26P11A | SKY_RETURN_SKY | the sky at the end |

Everything else reuses earlier chapters' maps (guild, Treasure Town,
beach at dusk, the credit-montage places). Top-screen picture V26P01A is
cutaway `V26P01A`. Dialga restored takes Primal Dialga's lives kind
(actor kinds are one byte).

Space: the ROM overflowed by ~34 KB with all maps in; Red's ground maps
are already pruned (`#ifndef SKY_STORY` guards), so the one-scene
D30P34A plays on the field map (−73 KB) instead. The ROM sits at
~38 KB free — effect-graphics LZ (ROM_LAYOUT.md's ~0.4 MiB candidate)
is the next lever if more room is needed.

## Map aliases

A scene's cast and objects come from the station of the **map** it selects
(`gMapScriptTable`), so every map gs206's scenes select has to be on gs206. A map
another chapter owns gets a `_CH21` alias (same map files) in
`ground_map.h`, `ground_map_conversion_table.c` and `map_script_table.c`.

Two limits found by playing the chapter through: ground objects have only two
extended palette slots (objects that share colours share a palette id in
`ground_sprite_data.c`), and Red's `FADE_IN` does not take a white flash off
(the translator adds the `FLASH_FROM`).

## Files and tests

* Station gs206: `eos_import.py --chapter21-station`,
  `tools/event_editor/ch21/station.py` (47 groups, in play order).
* Event script: `src/data/ground/sky/sky_ch21_events.h` (one chain,
  47 substations, then the demo end).
* Tests: `ch21_end` (the ending to the demo end's note and the
  crossroads free roam at (29, 0)), plus `ch21_sprites_linked`.
