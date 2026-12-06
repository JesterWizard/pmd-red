# Sky demake: chapter 10, "Dusknoir"

`chapter_status.py --chapter 10` means EoS's M11 scripts: the first half of
EoS's in-game chapter 10, "Dusknoir" (its card is in m11a0101). Back at the
guild after the expedition, the crew hears that the famous explorer Dusknoir
is coming, meets him in Treasure Town, and has dinner with him; that night the
hero dreams of Grovyle. After m11a0707 the scenario is (13, 0): our chapter 10b
([SkyChapter10b.md](SkyChapter10b.md)).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 10` (every M11 scene ported; m11d0512 is a flashback EoS plays in a
later chapter: the debug menu's Scenes plays it, in EoS's warm flashback tint
`SKY_VISION_TINT_WARM`, once drawn black; the townsfolk's um11 talks
are in the free roam).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M11_01 | (12, 0): after m10a1213 | m11a0101 (G01P07A: the card); the crew room |
| EVENT_M11_02 | leaving the crew room at (12, 0) | c00a0101 (the address), m11a0201 (Dusknoir is coming: (12, 1)); B2F |
| EVENT_M11_03 | the day's end at (12, 1) | c00a0501, c00a0601 (dinner), m11a0301 ((12, 2)), m11a0303 (G01P01C: the gate at night), c00a0201 (the morning) |
| EVENT_M11_04 | leaving the crew room at (12, 2) | c00a0101, m11a0401 ((12, 3)); B2F |
| EVENT_M11_05 | on the way to the west side at (12, 3) (T01P01A enter02, H01P99A enter01) | m11a0501 (T01P02A: Dusknoir, (12, 4)), m11a0502 (B2F) |
| EVENT_M11_06_07 | the day's end at (12, 4) | m11a0601 (dinner with Dusknoir), m11a0702 .. m11a0707 (the night, the dream: (13, 0)); c00a0201 (the morning: chapter 10b) |

A day ends as EoS's do: after a dungeon (`SKY_DAY_END`, which goes on with
`SKY_CH10_DAY_END_EVENT` at (12, 1) and (12, 4)).

## How it is built

- **Maps**: `MAP_SKY_GUILD_ENTRANCE_NIGHT` (G01P01C, pixel-identical); the
  guild's maps, Treasure Town's west side, the time flow, Steam Cave's peak,
  Fogbound Lake and Grovyle's close-up under gs190 ids (`MAP_SKY_*_CH11`).
  Station: gs190 (Red's Mt. Thunder end slot),
  [`events/sky/scenes/sky_d06p03_scenes.scene`](../../events/sky/scenes/sky_d06p03_scenes.scene):

  ```bash
  python3 tools/event_editor/ch10/station.py EOS.nds   # eos_import.py --chapter10-station + its touches
  ```

  Its touches: EoS's calls with no GBA counterpart (the camera's default, the
  music's volume, background effects and weather) as comments; Dusknoir's
  emotes play without their `WAIT_EFFECT` (his sprite never ends one: the
  scene stalled at his first "!").
- **Actors**: Dusknoir (`SKY_LIVES_DUSKNOIR`, 223) and Spinda's Café's
  Sneasel (`SKY_LIVES_SNEASEL`, 224).
  Dusknoir's sprite is uncropped (`convert ... 519 dusknoir --max-tiles 0`:
  his poses take up to 36 tiles, his tail below his body; at EoS's body size
  1, 16 tiles, the tail was cut off), and a ground actor of his takes three
  VRAM units (src/ground_sprite_monster.c, as Arbok's and Drapion's two).
- **Card**: `tools/make_sky_chapter_cards.py`, EoS's chapter 10 card over
  V02P02A (156, 140).
- **Sound**: EoS se 0x1411 (the guild's applause, loops) as slot 591.
- **Flow**: [`src/data/ground/sky/sky_ch10_events.h`](../../src/data/ground/sky/sky_ch10_events.h)
  in Red's `EVENT_M01E09A_L013` .. `EVENT_M01E10A_L002`. m10a1213 goes on
  with `SKY_CH10_ARRIVAL_EVENT`; EVENT_DIVIDE_SECOND at (12, 0) plays it, any
  other (12, x) is the free roam; leaving the crew room from (12, 0) runs
  `SKY_CH10_ADDRESS_EVENT` (`SKY_CH3_ADDRESS`; also chapter 10b's mornings).
  A save from the old demo end at (12, 0) goes on with chapter 10.

## Free roam

`tools/event_editor/ch10/free_roam_splice.py` (after `ch3/free_roam.py`, which
now has chapter 10's sets):

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch10/free_roam_splice.py EOS.nds
```

- Red's fugitive arc marks `QUEST_SQUARE_ASLEEP` from scenario (11, 0) to
  (13, 0), which is EoS's chapter 10: it put Kangaskhan, the Kecleon brothers
  and the other shops into their sleepy dialogue. The sky build returns FALSE
  for that quest (`src/event_flag.c`), as EoS's shops stay awake.
- EoS's um11 sectors 2 ((12, 1)-(12, 2)), 4 ((12, 3)) and 5 (from (12, 4))
  in the guild and Treasure Town; Spinda's Café (sector 2), the Hot Spring
  (2 / 4 / 5) and Sharpedo Bluff (2 / 5) as sectors of their own.
- The square's west exit and Sharpedo Bluff's way back run
  `SKY_CH10_TOWN_EVENT` at (12, 3) (EoS T01P01A enter02, H01P99A enter01).
- The free roam on B2F after m11a0201 and after m11a0502 starts where the
  scene left the hero and partner (EoS goes on from the scene's places):
  links 5 ((42, 28.5) / (38, 28.5), facing south) and 6 ((59.5, 30.5) /
  (55.5, 30.5), facing north) of B2F's station (gs181 group 1,
  sectors 35 and 36). Before, both went back to B2F's entry (DEC-167).
- An emote set while another plays replaces it (EoS SetEffect;
  `sub_80A7040`, src/ground_sprite.c, sky build only): Red started the new
  one only after the old had ended, so a looping one (the laugh) never
  stopped when "NONE" and "!" came on one frame: Dusknoir's in m11a0501
  (DEC-173), Diglett's in m13a0101 (DEC-176).

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH10_START`: (12, 0).
- New: `make DEBUG_BOOT_EVENT=... DEBUG_BOOT_SCENARIO=M,S` sets SCENARIO_MAIN
  before the event (`SKY_FREE_ROAM_DEBUG_EVENT` then keeps it): e.g.
  `DEBUG_BOOT_EVENT=SKY_CH10_DAY_END_EVENT DEBUG_BOOT_SCENARIO=12,4`.

## Tests

`scripts/cloud/sky_regression.sh --rom ch10 --rom ch10night --rom ch10town --rom ch10dusk`
([`checks/chapter10.py`](../../scripts/cloud/sky_regression/checks/chapter10.py)):
the card and EVENT_M11_02; (12, 1)'s end to the morning and EVENT_M11_04; the
square's west exit at (12, 3) (EVENT_M11_05); (12, 4)'s end to (13, 0) and
chapter 10b's crew room.
`ch9peak` now ends at chapter 10's crew room.
