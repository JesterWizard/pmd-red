# Sky demake: chapter 17, "The Guild's Crew"

EoS's chapter 17 is its M21 scripts and m22a0101 to m22a0801 (chapter cards
mark the boundaries: card 18, "Lapras", is in m22a0901). The team is back at
Wigglytuff's Guild, tells what happened in the future, and the guild and the
town set out to help. Chapter 18 starts on the path to the beach, at (23, 4).

## What plays

| When | Scripts |
|---|---|
| after chapter 16's m20a0901 ((22, 0)) | m21a0101 (the card, (22, 1)), 0201, m16d0714 (remembered), 0203, m05a0606 (the Hot Spring), 0205, dinner, 0302, the morning, 0410 ((22, 2)); free roam |
| the day's end at (22, 2) | dinner, the night, the morning, m21a0520 ((22, 3)); free roam |
| Torkoal at the Hot Spring, at (22, 2) or (22, 3) | m21a0601, 0701, dinner, 0802 ((23, 0)), then the next morning |
| the second morning | c00a0201, m22a0101 ((23, 1)), 0201, m01d0722, m01a0703, m22a0204; free roam on B2F |
| up the ladder out of B2F | m22a0302 ((23, 2)); free roam at the crossroads |
| east at the crossroads | m22a0401; the square |
| east in the square | m22a0501 |
| the way to Sharpedo Bluff | m22a0601 ((23, 3)), 0602, 0701 (Grovyle's letter); free roam |
| the path to the beach | (23, 4): chapter 18 |

The station is gs200 (Red's Frosty Forest end), its scenes in
`events/sky/scenes/sky_d10p03_scenes.scene`, made by
`python3 tools/event_editor/ch17/station.py EOS.nds`. The event scripts are in
`src/data/ground/sky/sky_ch17_events.h`. The free roam is EoS's um21 layers,
added to chapter 3's station by
`python3 tools/event_editor/ch17/free_roam_splice.py EOS.nds` (after
`tools/event_editor/ch3/free_roam.py`).

The second half (from m22a0101) is on gs201 (Red's Murky Cave end):
`events/sky/scenes/sky_d11p01_scenes.scene`, made by
`python3 tools/event_editor/ch17b/station.py EOS.nds`; event scripts in
`src/data/ground/sky/sky_ch17b_events.h`; free roam exits spliced by
`python3 tools/event_editor/ch17b/free_roam_splice.py`.

Chapter 16's and 17's title cards were missing before this (the card count
stopped at chapter 15); both show now.

The Hot Spring is on the crossroads' list. Its entry there stood inside the
way out, so the first step up left again, and Torkoal stood out of reach: the
team now arrives a little higher and Torkoal sits lower (both since chapter 6b).

## Not as on the DS

- m05a0606 is the scene's "Hot Spring" sector: its team set-up menu and save are
  not reached.
- The optional m22a1101 (a walk on the town's west side) is not reached: EoS
  gates it on a talk flag.
- Talk commands with no GBA counterpart are `TODO eos` comments in the free
  roam's talk scripts, as in earlier chapters.

## Tests

`ch17`, `ch17night`, `ch17spring`, `ch17b` and `ch17beach`
(`scripts/cloud/sky_regression/checks/chapter17.py`). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH17_START DEBUG_BOOT_SCENARIO=22,0` (also
`SKY_CH17_NIGHT_EVENT` and `SKY_CH17_SPRING_EVENT` at 22,2), `SKY_CH17B_START` at 23,0.
