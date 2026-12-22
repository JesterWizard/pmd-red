# Sky demake: chapter 13, "Dusknoir's Secret"

`chapter_status.py --chapter 13` means EoS's M16 scripts: EoS's in-game
chapter 13, "Dusknoir's Secret" (its card is in m16a0101). Dusknoir tells the
town that Grovyle and he come from a paralyzed future; the guild plans
Grovyle's capture; after two nights Grovyle is caught and Dusknoir takes the
team into the Dimensional Hole. There are no new dungeons. The demo ends at
(18, 0), after m16a0702 (EoS's chapter 14 next).

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M16_01 | after chapter 12's m15b1201 ((17, 0)) | m16a0101 (the card), m16a0102, m16a0103, m16a0104, m16a0105 ((17, 1)); free roam on B2F |
| EVENT_M16_02 | the crossroads' "Crystal Cave" / "Crystal Crossing" at (17, x) | m16a0201; back to the crossroads |
| EVENT_M16_03 / _04 | (17, 1)'s day end | dinner, m16a0302 ((17, 2)), the morning, m16a0401 ((17, 3)) |
| EVENT_M16_05 .. _07 | (17, 3)'s day end | dinner, m16a0502 ((17, 4)), the morning, m16a0601, m16a0701, m16a0702 ((18, 0)) |

## How it is built

- **Event scripts**: `src/data/ground/sky/sky_ch13_events.h`, in Red's slots
  `EVENT_M02E02F_L001` .. `H_L001` (`SKY_CH13_START`, `SKY_CH13_NIGHT_EVENT`,
  `SKY_CH13_CAPTURE_EVENT`, include/sky_story.h). Chapter 12's after-save goes
  on with `SKY_CH13_START`; the day end (`sky_ch4_events.h`) sends (17, 1) and
  (17, 3) to the two nights; a finished save from the old (17, 0) demo end
  goes on with chapter 13 (src/ground_main.c).
- **Station**: gs195 (Red's Mt. Blaze entrance slot),
  `events/sky/scenes/sky_d09p01_scenes.scene`, made by
  `tools/event_editor/ch13/station.py EOS.nds`.
- **Maps**: the new views `MAP_SKY_CAPTURE_VIEW` (V16P02A) and
  `MAP_SKY_FUTURE_VIEW` (V17P03A), their files `EX1602A` / `EX1703A` (a ground
  file stem must start with `E`: the sky rows of `ground_files_table.c` are
  one sorted block). The others are gs195 ids of maps already there
  (`MAP_SKY_*_CH13`).
- **Crowds**: the town square holds more than Red does. In the sky build
  there are 25 ground actor slots (src/ground_lives.c) and 34 sprite slots,
  the last five on the OBJ tiles from 0x200 (src/ground_sprite.c). More
  sprites animate than the 24-line anim cache holds, so a sprite that loses
  its line decompresses it again (src/sprite.c).
- **The Dimensional Hole** uses Red's overworld palette 9: the totem poles
  hold both extend palettes, and a third is a fatal error. It keeps its
  sprite slots while off screen (src/ground_object.c).
- **Dusknoir's grab** (SetAnimation 27, 28, 50) is his EoS ground groups 18,
  19 and 25: `tools/convert_eos_wan_to_ax.py convert EOS.nds 519 dusknoir
  --palette 6 --max-tiles 0 --ground-groups 18,19,25`, then
  `tools/compress_ax_anims.py`.
- **Staging**: `station.py`'s `SCRIPT_FIXES` keeps the capture's walk-out
  actors apart.
- **The pull** (m16a0702): EoS's MoveSpecial paths as `station.py`'s `PULLS`,
  measured on the DS. Dusknoir, the partner and the hero drift in from outside
  the view to its centre 16 frames apart, turning a quarter every 2 frames,
  and vanish there.
- **Free roam**: EoS's um16 sectors 1 ((17, 1)) and 3 ((17, 3)) in chapter
  3's station file: `tools/event_editor/ch3/free_roam.py EOS.nds`, then
  `tools/event_editor/ch13/free_roam_splice.py EOS.nds`.

## Approximations

- Grovyle's bound pose is not drawn.
- Talk commands with no GBA counterpart are left as `TODO eos` comments in
  the free roam's talk scripts, as in earlier chapters.
- EoS also opens Crystal Cave and Crystal Crossing for jobs in this chapter;
  the demake's boards already list Crystal Cave from (16, 1), and Crystal
  Crossing takes no jobs.

## Testing

`scripts/cloud/sky_regression.sh -k ch13` (checks
`scripts/cloud/sky_regression/checks/chapter13.py`: `ch13_start`,
`ch13_cave`, `ch13_night`, `ch13_capture`, `ch13_after_demo`). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH13_START DEBUG_BOOT_SCENARIO=17,0` (also
`SKY_CH13_NIGHT_EVENT` at 17,1 and `SKY_CH13_CAPTURE_EVENT` at 17,3).
