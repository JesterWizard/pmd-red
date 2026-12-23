# Sky demake: chapter 15, "The Secret of the Planet's Paralysis"

EoS's chapter 15 is its m18b1401 (the card) and its M19 scripts. The team hides
from the Sableye, goes back to Dusk Forest with Grovyle, meets Celebi, crosses
Deep Dusk Forest to the Passage of Time, and travels back past Primal Dialga.
Chapter 16 ([SkyChapter16.md](SkyChapter16.md)) follows m19b1014's save at (21, 0).

## What plays

| When | Scripts |
|---|---|
| after chapter 14's m18b1301 ((20, 0)) | m18b1401, m19a0101, m19a0102, m19a0201 ((20, 1)); free roam at Dusk Forest's way in |
| the way on | m19a0301; the first time m19a0401, m09d0112 and m19a0403 ((20, 2)); Dusk Forest |
| fainting in Dusk Forest | m19a0501 |
| Dusk Forest cleared | m19a0601 (Celebi), m19b0701 ((20, 3)); free roam at Deep Dusk Forest's way in |
| the way on | m19b0801; Deep Dusk Forest |
| fainting there | m19b0901 ((20, 4)) |
| Deep Dusk Forest cleared | m19b1001, the remembered scenes, m19b1007, m19b1008, m19b1009, m19b1014 ((21, 0)) and its save; chapter 16 |

## Dungeons

| EoS | Red's slot | Floors |
|---|---|---|
| 32 Dusk Forest | Southern Cavern | 8 |
| 33 Deep Dusk Forest | Wyvern Hill | 12 |

Red counts these two slots (and Solar Cave and Darknight Relic) as optional
dungeons, which reports their result as `SCRIPT_DUNGEON_81`; the sky build
excepts them in `sub_80A2750` (src/code_80A26CC.c).

## How it is built

- **Event scripts**: `src/data/ground/sky/sky_ch15_events.h`
  (`SKY_CH15_START` and the way-on, after-dungeon and Passage of Time events).
  A finished save from an earlier demo end at (19, 4) goes on with it.
- **Station**: gs197, `events/sky/scenes/sky_d09p03_scenes.scene`, made by
  `tools/event_editor/ch15/station.py EOS.nds`. Change the script, not the file.

## The Passage's glow

EoS's `SetEffect<performer 3>(640)` is a 3D texture effect. The rings it shows
are cut from melonDS captures into the object `SKY_OBJ_PASSAGE_GLOW`
(`tools/make_sky_passage_glow.py`), which stands with the Passage in m19b1001,
m19b1007 and m19b1009 and goes as it breaks.

## Approximations

- Primal Dialga's parts, on EoS's top screen, are scenes of their own. On
  the DS the Passage's ring (bottom screen, from `SetEffect<performer 3>(640)`
  at m19b1001's start) and Dialga's top-screen views (from line 516) play at
  the same time; the GBA shows them in sequence (the Passage groups, then
  the Dialga groups), so Dialga is not on screen during the ring.
- The sparkle as Celebi appears (m19a0601) and the light as the Passage breaks
  (m19b1009) are left out.
- EoS's team set-up menu before Deep Dusk Forest is left to Red's own.

m19d0612 and m19d1072 belong to later chapters: EoS replays them as flashbacks
from chapters 25 and 20.

## Testing

`scripts/cloud/sky_regression.sh -k ch15`
(`scripts/cloud/sky_regression/checks/chapter15.py`). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH15_START DEBUG_BOOT_SCENARIO=20,0` (20,1 to 20,4
act as if a forest was just left).
