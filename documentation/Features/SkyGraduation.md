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

Losing in either dungeon goes straight to EoS's scenes (no rescue mail), and a
Continue from the save after the Grand Master goes on from there.

## Compared with the DS

Scenes side by side (`side_by_side.py`, each EoS coroutine from
`eos_skip.py --scenario 29 0 --event EVENT_S01_NN`). The comparison added the
Kangaskhan Rock at the forest's way in, the straw beds on Sharpedo Bluff, the
"Mystifying Forest Clearing" card and the nameless "Grand Master:" / "Minion:"
boxes (`SKY_SPEAKER_NO_NAME`).

Still different:

* The Treasure Town meeting (s01p0201) was not captured on the DS: there it
  happens in the free roam.
* EoS's place card has its own large lettering; the GBA's is the text font.
* EoS colours a speaker's name inside the text ("Grand Master"); the GBA does
  not.
* Lines with no speaker carry the GBA's speech bubble icon, as in every chapter.
* A real Luminous Spring fight has not been played to the win: the test uses
  the debug clear.

## Tests

`graduation` plays the exam from its start (both dungeons cleared with the
debug R+B, one loss at the spring), `gradfaint` comes back beaten out of the
forest, and `grad_continue` (on `ch21`) starts it with a Continue after the
ending. See [SkyTesting.md](SkyTesting.md).
