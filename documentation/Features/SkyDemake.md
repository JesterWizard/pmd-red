# Explorers of Sky Demake — index

The chapter scenes, story CGs and opening timings are text files under
`events/sky/`, with a local editor: see [EventEditor.md](../EventEditor.md).
This file is the index; the detail lives in the topic docs it links to
(split out of the former single-file design doc).

## Introduction

A demake of the opening chapter of *Pokémon Mystery Dungeon: Explorers of Sky*
("A Storm at Sea"), from the storm to the end of the Zubat & Koffing fight in
Beach Cave Pit. Its ground maps, second-screen art, dungeon tileset, the
Beach Cave Pit room, music, title screens, portraits and Gen 4 Pokémon and
moves are converted locally, as a build step, from the user's own EoS dump:
the ROM is never committed or distributed, and neither are the reference
captures made from it. The choreography and text follow the EoS scene scripts
(`SCRIPT/<level>/m01a0xxx.ssb`).

![Chapter 1 in the GBA engine](images/sky_demake.png)

It is the default story of the modern build on this branch (`STORY=sky`).
The game is a demo of EoS's chapters 1 to 18, numbered as EoS's own (its
chapter cards); where one EoS chapter spans two of its script sets, the
second half is "b": 6b (EoS's M07 scripts, the end of chapter 6) and 10b
(M12, the end of chapter 10). `chapter_status.py --chapter N` takes EoS's
chapter, `--scripts NN` its script set. At scenario (23, 4), after
chapter 18, the game saves and leaves the team in free roam at the
crossroads (the current save handover, [SkyChapter18.md](SkyChapter18.md);
the free roam there is chapter 17's).

**Implementation status:** chapters 1–18 are implemented. Later EoS script
sets are registered as their integrations are verified; the current save
handover follows EoS's `m23a1008`.

Red's story after chapter 1 is not in the sky build: only the ground maps the
demo visits keep their scripts and map files. The other station scripts
compile to nothing under `SKY_STORY`, saving about 3.7 MB. The vanilla build
keeps everything.

## Chapters

| Chapter | Title | Doc |
|---|---|---|
| 1 | A Storm at Sea | [SkyWhatPlays.md](SkyWhatPlays.md) |
| 2 | The New Guild Recruits | [SkyChapter2.md](SkyChapter2.md) |
| 3 | The Scream | [SkyChapter3.md](SkyChapter3.md) |
| 4 | The Gatekeepers | [SkyChapter4.md](SkyChapter4.md) |
| 5 | The First Official Exploration | [SkyChapter5.md](SkyChapter5.md) |
| 6 | Team Skull (+ 6b: the Perfect Apples) | [SkyChapter6.md](SkyChapter6.md), [SkyChapter6b.md](SkyChapter6b.md) |
| 7 | The Guild's Big Expedition | [SkyChapter7.md](SkyChapter7.md) |
| 8 | Groudon's Heart | [SkyChapter8.md](SkyChapter8.md) |
| 9 | The Mystery of Fogbound Lake | [SkyChapter9.md](SkyChapter9.md) |
| 10 | Dusknoir (+ 10b: Amp Plains) | [SkyChapter10.md](SkyChapter10.md), [SkyChapter10b.md](SkyChapter10b.md) |
| 11 | Grovyle the Thief | [SkyChapter11.md](SkyChapter11.md) |
| 12 | The Only Option | [SkyChapter12.md](SkyChapter12.md) |
| 13 | Dusknoir's Secret | [SkyChapter13.md](SkyChapter13.md) |
| 14 | Into the Future (up to Spiritomb) | [SkyChapter14.md](SkyChapter14.md) |
| 15 | The Secret of the Planet's Paralysis | [SkyChapter15.md](SkyChapter15.md) |
| 16 | A New Dawn | [SkyChapter16.md](SkyChapter16.md) |
| 17 | The Guild's Crew | [SkyChapter17.md](SkyChapter17.md) |
| 18 | Lapras | [SkyChapter18.md](SkyChapter18.md) |

After the main story: Sky Peak ([SkyPeak.md](SkyPeak.md)) and the Aegis
Cave arc ([SkyAegisCave.md](SkyAegisCave.md)).

## Topic docs (split from this file)

- [SkyWhatPlays.md](SkyWhatPlays.md) — chapter 1's scene-by-scene table,
  dungeon menus, the storm cliff.
- [SkyJobRewards.md](SkyJobRewards.md) — job rewards and the request scene.
- [SkyBuilding.md](SkyBuilding.md) — building the sky build, Red-only
  systems left out.
- [SkyEosMaps.md](SkyEosMaps.md) — converting EoS ground maps.
- [SkyBeachCaveBoss.md](SkyBeachCaveBoss.md) — Beach Cave, the boss fight,
  dungeon speed.
- [SkyMusic.md](SkyMusic.md) — music, jingles, sound effects, chapter 1
  audio audit.
- [SkyIceArc.md](SkyIceArc.md), [SkyManaphyArc.md](SkyManaphyArc.md) — the
  post-game ice and Miracle Sea arcs.
- [SkyDungeonTilesets.md](SkyDungeonTilesets.md) —
  [SkyDungeonTalk.md](SkyDungeonTalk.md) — dungeon tilesets and talk.
- [SkyOpening.md](SkyOpening.md) — title screens, the opening, Continue,
  Sky Jukebox, CG Gallery.
- [SkyGen4.md](SkyGen4.md) — Gen 4 Pokémon and moves, the Treasure Bag's
  size, the sky save format.
- [SkyServices.md](SkyServices.md) — Spinda's Café and Treasure Town's
  services.
- [SkyCodeLocations.md](SkyCodeLocations.md) — code locations and
  limitations.
- [SkyTesting.md](SkyTesting.md) — the regression suite, debug menu and
  debug boot hooks.

Related: [EosItems.md](EosItems.md) (Exclusive Items),
[SkyTreasure.md](SkyTreasure.md) (treasure boxes and Eggs),
[EventEditor.md](../EventEditor.md) (scene/CG/opening text files),
[../ROM_LAYOUT.md](../ROM_LAYOUT.md) (ROM size, sprite linking,
shiftability).

## Skipping scenes (START)

Press START during a scene and it plays itself out: the ground loop runs six
steps a frame and A is pressed for the text boxes, so scripts, flags and
positions end up as if you had watched it. It stops at a question or menu, a
mini-game, a dungeon, or when the hero is back under control
(`src/sky_scene_skip.c`). Check: `scene_skip`.
