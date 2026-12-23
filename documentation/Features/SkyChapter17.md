# Sky demake: chapter 17, "The Guild's Crew"

EoS's chapter 17 is its M21 scripts. The team is back at Wigglytuff's Guild,
tells what happened in the future, and the guild and the town set out to help.
The demo ends at (23, 0), after m21a0802.

## What plays

| When | Scripts |
|---|---|
| after chapter 16's m20a0901 ((22, 0)) | m21a0101 (the card, (22, 1)), 0201, m16d0714 (remembered), 0203, m05a0606 (the Hot Spring), 0205, dinner, 0302, the morning, 0410 ((22, 2)); free roam |
| the day's end at (22, 2) | dinner, the night, the morning, m21a0520 ((22, 3)); free roam |
| Torkoal at the Hot Spring, at (22, 2) or (22, 3) | m21a0601, 0701, dinner, 0802 ((23, 0)); the demo's end |

The station is gs200 (Red's Frosty Forest end), its scenes in
`events/sky/scenes/sky_d10p03_scenes.scene`, made by
`python3 tools/event_editor/ch17/station.py EOS.nds`. The event scripts are in
`src/data/ground/sky/sky_ch17_events.h`. The free roam is EoS's um21 layers,
added to chapter 3's station by
`python3 tools/event_editor/ch17/free_roam_splice.py EOS.nds` (after
`tools/event_editor/ch3/free_roam.py`).

The Hot Spring is on the crossroads' list. Its entry there stood inside the
way out, so the first step up left again, and Torkoal stood out of reach: the
team now arrives a little higher and Torkoal sits lower (both since chapter 6b).

## Not as on the DS

- m05a0606 is the scene's "Hot Spring" sector: its team set-up menu and save are
  not reached.
- Talk commands with no GBA counterpart are `TODO eos` comments in the free
  roam's talk scripts, as in earlier chapters.

## Tests

`ch17`, `ch17night` and `ch17spring`
(`scripts/cloud/sky_regression/checks/chapter17.py`). Debug boots:
`make DEBUG_BOOT_EVENT=SKY_CH17_START DEBUG_BOOT_SCENARIO=22,0` (also
`SKY_CH17_NIGHT_EVENT` and `SKY_CH17_SPRING_EVENT` at 22,2).
