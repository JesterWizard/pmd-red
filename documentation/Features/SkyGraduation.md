# Sky demake: the graduation exam

EoS's postgame opener, its S01 scripts (`EVENT_S01_01` .. `_12`): the guild
offers the graduation exam, the team goes through Mystifying Forest, meets
"the Grand Master of All Things Bad" at Luminous Spring (the guild in
disguise), sees the spring of evolution and graduates.

It starts on a Continue after the ending (scenario (29, 0), `src/ground_main.c`)
and ends at the demo end (scenario (29, 5)).

## Pieces

| Piece | Where |
|---|---|
| Scenes (22 groups, station gs207, in play order) | `events/sky/scenes/sky_d13p01_scenes.scene` (`tools/event_editor/graduation/station.py`) |
| Event flow | `src/data/ground/sky/sky_graduation_events.h` (`SKY_GRAD_START`, `SKY_GRAD_GETOUT_EVENT`) |
| Mystifying Forest (EoS 44, 13 floors, tileset 48) | Red's Desert Region; `src/data/sky_mystifying_forest_*.h` |
| Luminous Spring (EoS 45, fixed floor) | Red's Fantasy Strait; `src/data/sky_luminous_spring_*.h` |
| Maps | `SKY_MYSTIFYING_FOREST`, `_CLEARING`, `_DEPTHS`, `SKY_LUMINOUS_SPRING`, `_SPRING_2`; the rest are `_GRAD` aliases |

The fixed room has nine bosses, so a fixed room's species are now picked by
the room's entity code (`SkyStory_RemapFixedRoomSpecies`), not by Red's species.

Ursaring takes the lives kind of the unused Krabby actor (kinds are one byte
and all used).

## Not ported

* EoS's free roams between the scenes (the guild, Treasure Town, the forest's
  way in): each scene leads into the next.
* The Special Episodes and the postgame's free roam: after graduating, the game
  shows the demo end.
* The scenes have not been compared side by side with the DS game (the four
  new maps' art is pixel-identical to EoS's).
* A real Luminous Spring fight has not been played to the win: the test uses
  the debug clear.

## Tests

`graduation` plays the exam from its start (both dungeons cleared with the
debug R+B, one loss at the spring), `gradfaint` comes back beaten out of the
forest, and `grad_continue` (on `ch21`) starts it with a Continue after the
ending. See [SkyTesting.md](SkyTesting.md).
