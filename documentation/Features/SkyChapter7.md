# Sky demake: chapter 7, "The Guild's Big Expedition"

`chapter_status.py --chapter 7` means EoS's M08 scripts: EoS's in-game
chapter 7, "The Guild's Big Expedition" (its card is in m08a0601). Chatot
names the expedition's members at dinner, Grovyle reaches the second Time
Gear, the guild gets ready for a day, and the expedition sets out: the team
goes by Craggy Coast or Side Path to a first camp, then Mt. Horn or Rock Path
to the next. Clearing Mt. Horn reaches EoS's chapter 9 (scenario (10, 0),
"Groudon's Heart": SkyChapter8.md).

Static checklist: `python3 tools/event_editor/chapter_status.py EOS.nds
--chapter 7` (every M08 scene ported; what is left is listed under "Left
out").

## What plays (EoS)

| Coroutine | When (EoS) | Scripts |
|---|---|---|
| EVENT_M08_01_02 | (9, 0): chapter 6b's last day ((8, 9): its day's end) | m08a0101 (G01P06B: the expedition's members), m08a0102 (G01P07C: the night), m08a0202 / m08a0203 (V03P07A, V03P12A: Grovyle at the Time Gear), c00a0201 (the morning, the save) |
| EVENT_M08_03 | leaving the crew room at (9, 0) | m08a0301 (G01P04A: a day to get ready, (9, 1)); free roam on B2F |
| EVENT_M08_04 | Chatot on B2F at (9, 1) (G01P04A um0801) | m08a0401 ("Are you all ready for the expedition?"); "Yes" leads to EVENT_M08_05_06 |
| EVENT_M08_05_06 | Chatot's "Yes" | m08a0501 (the briefing), m08a0502 (S01P01A: the way), m08a0503 (the two teams; EoS's compulsory save, $SCENARIO_MAIN_BIT_FLAG[8]); then m08a0601 (D06P11A: the card), m08a0602 (the world map), m08a0603 (Craggy Coast or Side Path, (9, 2), into the dungeon) |
| EVENT_M08_09 | the coast camp's way on (D06P11A um0801) | m08a0901 ("Which way should we go?") |
| EVENT_M08_07 | Side Path cleared the first time | m08a0701 ((9, 3)); the coast camp |
| EVENT_M08_08 | fainted in Craggy Coast or Side Path | m08a0801; the coast camp |
| EVENT_M08_10 | Craggy Coast cleared | m08a1001 (D07P11A: (9, 4)), m08a1002 (the world map), m08a1003; Mt. Horn's camp |
| EVENT_M08_13 | Mt. Horn's camp's way on (D07P11A um0801) | m08b1301 (Mt. Horn or Rock Path; (9, 5) on the way in) |
| EVENT_M08_11 | Rock Path cleared the first time | m08a1101 ((9, 6)); Mt. Horn's camp |
| EVENT_M08_12 | fainted in Mt. Horn or Rock Path | m08b1201; Mt. Horn's camp |
| (dungeon 10's result) | Mt. Horn cleared | (10, 0): EoS's chapter 9 (SkyChapter8.md) |

A second clear of Side Path or Rock Path goes straight back to its camp, as
in EoS (unionall's LABEL_D009_CLEAR_2ND / LABEL_D011_CLEAR2ND).

## How it is built

- **Dungeons**: EoS's four on Red's slots (src/sky_story.c `EosDungeon()`,
  names in strings.c / ground_place.c, tilesets in src/sky_dungeon_tileset.c):

  | EoS dungeon | Red's slot (script dungeon) | Floors | Tileset (EoS -> Red id) | Music |
  |---|---|---|---|---|
  | Craggy Coast (8) | Mt. Thunder (MT_THUNDER, DUNGEON_ENTER 7) | B1F-B9F | 6 -> 0x23 | "Craggy Coast" (961) |
  | Side Path (9) | Mt. Thunder Peak (8) | B1F-B5F | 7 -> 0x22 | "Cave and Side Path" (962) |
  | Mt. Horn (10) | Great Canyon (9) | 1F-14F | 8 -> 0x26 | "Mt. Horn" (963) |
  | Rock Path (11) | Lapis Cave (10) | B1F-B5F | 9 -> 0x28 | "Cave and Side Path" |

  ```bash
  tools/make_sky_dungeon_floors.py EOS.nds 8 sCraggyCoast > src/data/sky_craggy_coast_floors.h
  tools/convert_eos_dungeon_tileset.py EOS.nds 6 sCraggyCoast > src/data/sky_craggy_coast_tileset.h
  # likewise 9 sSidePath / 7, 10 sMtHorn / 8, 11 sRockPath / 9
  ```

  The stairs go EoS's way (its dungeon restrictions, `SkyStory_GoesUp`):
  down in Craggy Coast, Side Path and Rock Path, up on Mt. Horn. After each
  `SKY_CH7_GETOUT_EVENT` runs (the four script dungeons' scriptID3 in
  src/code_80A26CC.c; the story enters them with NEXT_DUNGEON from the
  scenes).
- **Maps**: `MAP_SKY_CRAGGY_COAST` (D06P11A) and `MAP_SKY_MT_HORN` (D07P11A),
  pixel-identical to EoS (`convert_eos_ground_map.py --compare`); the guild's
  maps, the world map, the Time Gear and Grovyle's close-up under gs187 ids
  (`MAP_SKY_*_CH8`); the camps in the free roam: `MAP_SKY_CRAGGY_COAST_CH3`,
  `MAP_SKY_MT_HORN_CH3` (gs181). Station: gs187 (Red's Silent Chasm end
  slot), [`events/sky/scenes/sky_d05p02_scenes.scene`](../../events/sky/scenes/sky_d05p02_scenes.scene):

  ```bash
  python3 tools/event_editor/ch7/station.py EOS.nds   # eos_import.py --chapter7-station + its touches
  ```

  Its touches: the M08_05_06 call in m08a0401 sets
  `SKY_CH7_FLAG_DEPART` and returns; m08b1301's `scn >= [9, 5]` checks are
  real (`JUMPIF_SCENE_GT`, then EoS's `$SCENARIO_MAIN = scn[9, 5]`).
- **Card**: `tools/make_sky_chapter_cards.py` (chapter 6b's number on EoS's
  card: "The Guild's Big Expedition" over V02P08A); the translator now takes
  the banner's own chapter number.
- **Sound**: EoS se 0x1B0B (the guild's crowd murmurs at dinner, looped) as
  slot 572 (`SE_SKY_CROWD_MURMUR`, `tools/eos_music/sky_red_se_map.py`).
- **Flow**: [`src/data/ground/sky/sky_ch7_events.h`](../../src/data/ground/sky/sky_ch7_events.h)
  in Red's slots `EVENT_M01E07B_L003` .. `EVENT_M01E08A_L005`
  (include/sky_story.h): `SKY_CH7_EVENING_EVENT`, `SKY_CH7_ADDRESS_EVENT`
  (from `SKY_CH3_ADDRESS` at scenario 9), `SKY_CH7_DEPART_EVENT` (Chatot's
  "Yes"), `SKY_CH7_SET_OUT_EVENT` (after m08a0503's save; Continue goes on
  there: `SKY_CH7_FLAG_SET_OUT`, EoS's bit 8 at (9, 1)),
  `SKY_COAST_CHOICE_EVENT` / `SKY_HORN_CHOICE_EVENT` (the camps' way on),
  `SKY_CH7_GETOUT_EVENT`. Chapter 6b's (8, 9) day's end now goes to (9, 0);
  a day of jobs at (9, 0)-(9, 1) ends as chapter 6b's do. EVENT_DIVIDE /
  Continue at (9, 0) plays the evening unless the morning was saved, (9, 1)
  with the departure's save goes on with the setting out, any other (9, x) is
  the free roam (the guild, or a camp: GROUND_ENTER); (10, x) is chapter 8. A save from the old demo end at (9, 0) goes on with chapter 7's
  evening.

The expedition takes the hero and partner only: from the departure, any
other member on the team goes back to the Chimecho Assembly
(`SKY_SEND_EXTRA_HOME`, at the departure and each camp of chapters 7 and 8).

## Free roam

From (9, 0) EoS's um08 sector 2 (`free_roam.py`'s CH7, (9, 0)-(9, 1)),
spliced into chapter 3's station file, with Spinda's Café's um08 set and
Dugtrio's farewell to the sea at Sharpedo Bluff (um0801):

```bash
python3 tools/event_editor/ch3/free_roam.py EOS.nds
python3 tools/event_editor/ch7/station.py EOS.nds        # first: Chatot's question comes from gs187 group 6
python3 tools/event_editor/ch7/free_roam_splice.py EOS.nds
python3 tools/event_editor/ch7/camps.py EOS.nds
```

- Chatot on B2F at (9, 1): m08a0401 in his talk script itself (the hero and
  the partner stay where they are; EoS plays it on the map as it is). "Yes"
  starts `SKY_CH7_DEPART_EVENT`; "No" ends the talk.
- The camps (gs181 groups 67 and 68): EoS's um08 layer-0 trigger (the way
  on), Bidoof (D06P11A um08 sector 3; D07P11A sector 4 at (9, 4), 5 from
  (9, 5)), the rock (enter.sse OBJECT001, enter05: "Check Storage" / "Save";
  Continue comes back to the camp by the rock) and enter.sse's entries 1 and
  2. The camps have no exits: only the way on leaves them.

Left out: EoS's empty um0800 stubs.

## Debug boots

- `make DEBUG_BOOT_EVENT=SKY_CH7_START`: (9, 0), the expedition's members at dinner.
- `make DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT`: the coast camp at (9, 2).
- `make DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT`: Mt. Horn's camp at (9, 4).

## Tests

`scripts/cloud/sky_regression.sh --rom ch7 --rom ch7coast --rom ch7paths --rom ch7horn --rom ch7rock`
([`checks/chapter7.py`](../../scripts/cloud/sky_regression/checks/chapter7.py)):
`ch7` plays the evening, the morning and Continue, EVENT_M08_03 to B2F at
(9, 1), Chatot's question, EVENT_M08_05_06 to its save, Continue, the card
and m08a0603 into Craggy Coast; `ch7coast` plays the coast camp (Bidoof, the
rock's menu, the way on), Craggy Coast B1F-B9F, EVENT_M08_10 to Mt. Horn's
camp and its way on into Mt. Horn at (9, 5); `ch7paths` takes Side Path and
its first clear (9, 3) back to the camp; `ch7rock` takes Rock Path and its
first clear (9, 6); `ch7horn` walks Mt. Horn to chapter 8's arrival at (10, 0).
