# Sky demake: Sky Peak (in progress)

EoS's Sky Peak story, its S31 scripts (`EVENT_S31_01` ..): Spinda's Café hears
of the mountain, Mr. Mime's road, Shaymin Village, the station clearings with
Shaymin and the other teams, the fouled summit and its flower field.

A Continue after the graduation exam starts it (scenario (29, 5),
`src/ground_main.c`); its end sets (29, 6). Also
`make DEBUG_BOOT_EVENT=SKY_PEAK_START DEBUG_BOOT_SCENARIO=29,5`.

## Pieces

| Piece | Where |
|---|---|
| Scenes (51, station gs208, in play order) | `events/sky/scenes/sky_d13p02_scenes.scene` (`tools/event_editor/skypeak/station.py`) |
| Event flow (scenes back to back) | `src/data/ground/sky/sky_peak_events.h` (`SKY_PEAK_START`) |
| Maps (15) | `MAP_SKY_SHAYMIN_*`, `MAP_SKY_PEAK_STATION_1` .. `_8`, `MAP_SKY_PEAK_SUMMIT_*`; the station clearings are drawn from EoS's dungeon tilesets (`convert_eos_ground_map.py --dungeon`) |
| Actors | lives kinds 257 on (`include/sky_story.h`): Shaymin, Breloom, Machoke, Mawile, Ampharos, the Carnivine, Grimer and Muk |
| Music | the Sky Jukebox's songs (1012..1018, 1035) |
| Sound effects | ten, in Red story ids 490..505 (`tools/eos_music/sky_red_se_map.py`) |

## Not ported

* The dungeons (EoS 111..122, the ten climbs): each scene leads into the next.
* The station clearings' free roam and their "return?" prompts (either answer goes on).
* EoS's extra party members and two adventurers on the first station (no
  lines; the demake's team is two).
* The talk with the Pokémon at the stations.
* Chimecho's team assembly menu (the team stays the hero and partner).
* The summit's cleansing: EoS's objects for it (`GROUND/d73p41a1`-`6`,
  `v37p03a1`) reset the game when selected on the GBA, so they are left out.
* EoS's special poses of the new actors (animation 13 on): their sprites do
  not have them (selecting one reads past the table), so they stand idle.


## Tests

`skypeak` plays every scene from the debug boot to the demo end.

## Demake's own

* The violet haze on the sludge-covered summit (`summit_haze`).
* The Shaymin Village's mark on the world map is a still picture shown before
  the message (`world_map`); station cameras keep the team above the text box
  (`clear_of_text`).

## Compared with the DS

Each of EoS's 40 events (`EVENT_S31_01`-`40`) was captured on both
(`scripts/cloud/melonds/eos_skip.py --scenario 29 5 --event EVENT_S31_NN`, a
GBA ROM playing only that event's groups, `side_by_side.py --only`).

Fixed from it (`skypeak/station.py`, `eos_import.py`):

* First visits now take EoS's first-visit branch ("have we climbed past
  here?" is a real scenario test), with Shaymin's "You're all ready?".
* The hero and partner stand with Shaymin at the stations (the DS gets them
  from the free roam).
* "Return to ...?" and "Climb Sky Peak?" are asked over black.
* The stations' free-roam Pokémon, Kangaskhan Rock, stalls and the 8th
  station's campfire stand where EoS has them (`station_details`: `enter.sse`
  layers 0 and 10, and on arrival the `us31.sss` layers the script loads).

Still different:

* The stations' free-roam Pokémon only stand: they cannot be talked to, and
  the shops and gondola do nothing.
* Shaymin stays in Land Forme: the Sky Forme sprite and portraits are not
  ported.
* The DS's dungeon floors and boss fights (and their messages) are not ported.
