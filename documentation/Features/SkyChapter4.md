# Sky demake: chapter 4

Explorers of Sky's chapter 4, "The Gatekeepers", on the GBA: the days of jobs
after chapter 3's dream, chapter 4's card, Loudred and Diglett, the sentry
post, the sentry-duty mini-game, Chatot's results, the night, and the days
after it; chapter 5 follows ([SkyChapter5.md](SkyChapter5.md)). Same pipeline as
chapters 2 and 3: maps (`tools/convert_eos_ground_map.py`), the scenes
(`tools/event_editor/eos_import.py --chapter4-station`, then
`tools/event_editor/ch4/station.py`), the free roam (chapter 3's generator,
`tools/event_editor/ch3/free_roam.py`, with chapter 4's sets), the flow
([`src/data/ground/sky/sky_ch4_events.h`](../../src/data/ground/sky/sky_ch4_events.h)),
and a new piece: the mini-game
([`src/sky_sentry_duty.c`](../../src/sky_sentry_duty.c), data by
[`tools/make_sky_sentry_duty.py`](../../tools/make_sky_sentry_duty.py)).

The EoS side was read from the ROM (`unionall.ssb`'s coroutines, the m04
scripts, the um04 stations, overlay 14 with pmdsky-debug's symbols) and
compared against EoS running in melonDS (`scripts/cloud/melonds/`: a headless
melonDS driver, and `eos_ch4_patch.py`, which patches a copy of EoS so New
Game starts at scenario (5, 0)).

## What plays

| # | EoS | Scripts | Where (GBA) | What the player sees |
|---|---|---|---|---|
| 1 | EVENT_M03_10_13's end, EVENT_HA_KI | c00a0201 | gs181 group 20 | After chapter 3's dream: the next morning at (4, 7), its save, free roam (`SKY_NEXT_MORNING_EVENT`) |
| 2 | the days (EVENT_HA_YU_KI) | c00a0501, c00a0601, c00a0301, c00a0201 | gs180 17, 18, 24; gs181 20 | Every return from a dungeon ends the day: dinner, good night, the next morning (`SKY_DAY_END_EVENT`) |
| 2a | each morning's exit (EVENT_HA_CHO) | c00a0101 (sector 2), c00a1501 | gs181 21, gs182 13 | Leaving the crew room: the morning address, then Chatot's assignment for the day (below, "Free roam") |
| 3 | M03_CLEAR00 → M04_START | | | The third cleared job (EoS `$REQUEST_CLEAR_COUNT` >= 3) makes the next morning (5, 0) |
| 4 | EVENT_HA_KI at (5, 0) | c00a0201 | gs182 group 1 | **Chapter 4 — The Gatekeepers** (EoS's banner over V04P02A, the grate seen from below); "The next morning..."; the save; free roam in the crew room |
| 5 | EVENT_M04_01 (leaving the crew room at (5, 0)) | c00a0101 (sector 2), m04a0101, m02d0112, m04a0103, m04a0104, m04a0105, m04a0106 | gs182 2-8 | The address; "HEY, you two!": Loudred, Diglett, sentry duty; the gate's footprint check remembered; the hole; the guild cut away (V04P01A): Diglett's tunnel; "Understood?" (No: Loudred explains again, as EoS's loop); the dark tunnel to the sentry post |
| 6 | EVENT_M04_02_03 | QUIZ01, m04a0201 | `SKY_SENTRY_DUTY`, gs182 9 | The mini-game (below); Chatot's review: dreadful / adequate / well done / perfect, the rewards |
| 7 | | m04a0301, m04a0302 (failed) or c00a0501, c00a0601, c00a0301 | gs182 10-11, gs180 | No dinner (failed), or dinner; the night |
| 8 | (5, 5) | the um04 stations | gs181 free roam | The days after: the second cleared job ends chapter 4 (EoS's (5, 6)-(5, 8) pass in the same day's end: `case >= 0`); the town's new folk (Team AWD: Arbok, Weavile, Drapion; Wynaut and Wobbuffet at the crossroads) |
| end | M05_START, (6, 0) | `SKY_CH5_MORNING_EVENT` | | Chapter 5's morning and card ([SkyChapter5.md](SkyChapter5.md)) |

Debug boots: `make DEBUG_BOOT_EVENT=SKY_CH4_START` (scenario (5, 0), the
card), `SKY_CH4_DAYS_START` (the morning at (4, 7)), `SKY_SENTRY_DUTY_EVENT`
(the mini-game alone). The debug menu's Scenes list chapter 4's scenes.

Saves and Continue (`src/ground_main.c`): the morning at (5, 0) is saved with
`SKY_CH3_FLAG_MORNING` and comes back to the crew room's free roam (its exit
then plays EVENT_M04_01); any other (4, x) / (5, x) comes back to free roam
on `GROUND_ENTER`'s map; a finished demo (`SKY_DEMO_FLAG_DONE`, bit 12) shows
the demo end. A save made at chapter 3's old demo end (bit 10 at (4, 7))
goes on with the next morning.

### The days and the job count

EoS counts a job when it is cleared (`$REQUEST_CLEAR_COUNT`). Red marks a job
done in the dungeon (`sub_80843BC`, mail type 8); the sky build counts it
there into Red's `CLEAR_COUNT` (src/dungeon_jobs.c), which a scenario change
resets, as EoS resets its count. Beach Cave's and Drenched Bluff's exits
(`GETOUT_M01E01A` / `02A`, through `GETOUT_DUNGEON_NEXT`, one line so the
retail build's line numbers stay) and Mt. Bristle's after (4, 7) end the day
(`SKY_DAY_END_EVENT`); before (4, 7) they go to EVENT_DIVIDE as before.

## Station gs182

Chapter 4's scenes are on gs182, the slot of Red's Mt. Steel entrance (unused
by the sky build): `src/ground_data_d03p01_station.c` includes
[`src/data/ground/sky/ground_data_d03p01_station.h`](../../src/data/ground/sky/ground_data_d03p01_station.h),
which includes the compiled scene file. SELECT_MAP also picks the station
file, so the guild's maps have chapter-4 ids of their own on gs182:
`MAP_SKY_GUILD_B2F_CH4`, `_DUSK_CH4` (g01p01b2), `_MESS_HALL_CH4`,
`_CREW_ROOM_CH4`, `_CREW_ROOM_NIGHT_CH4`, and `MAP_SKY_GUILD_CROSS_SECTION`
(V04P01A, new). The free roam stays on chapter 3's gs181.

Translator notes (`eos_import.py`, chapter 4 mode):
- c00a0201's `back_SetBanner2(LEVEL_V04P02A, ...)` is `SKY_CHAPTER_CARD 4`.
- B2F's scenes call `supervision_StationCommon(99)` (G01P04A enter.sse layer
  99: Croagunk); m04a0101 also has Chatot at his post (EoS shows him; checked
  in melonDS).
- `EFFECT_CONFETTI` (the perfect result in m04a0201 and c00a1701, at five
  performers over the crew) is `SKY_CONFETTI x y`: a burst of paper bits
  thrown up and fluttering down (src/sky_confetti.c), in front of the actors
  (`AddSpriteOnTop`, as EoS's effects).
- `MENU_GIVE_ITEM2` gives the item like `MENU_GIVE_ITEM`. EoS's Nectar (the
  good result's reward) is Red's Wonder Gummi (both raise IQ): the text says
  Wonder Gummi.
- A deleted actor (`Destroy` after a move) the station waits for reports done
  before it goes (m04a0105 hung on Loudred otherwise).
- The gate's flashback (m02d0112, m04a0103: `screen_FlushOut(1, 0, 8, 0, 0,
  0)`) is EoS's warm flashback tint, `SKY_VISION_TINT_WARM` (melonDS: G x3/4,
  B x1/2 against G01P01B's own colours), not a flash to black.

## Sentry duty

EoS QUIZ01 at S08P01A, overlay 14. EoS uses both screens: the grate seen
from below with the visitor's footprint, the round ("n/6"), the score, two
"lives" icons and a timer bar on top; four answer panels (name, face, small
sprite) and the message box below. The GBA draws one 240x160 screen:

![The sentry-duty mini-game](images/sky_sentry_duty.png)

- rows 0-63: the grate band (V04P03A centred on EoS's camera2 mark), the
  footprint (64x64 OBJ) whole in its middle (columns 88-151), the round, the
  score (EoS's digit sprites, given a black outline all round: EoS's only
  have a shadow, lost on the white band), the lives, and the clock and 18 timer segments
  along the band's foot, nine either side of the footprint (EoS's bar is
  under it, on the top screen; here it would cover the bottom of the tall
  footprints);
- rows 64-127: the four panels in a row, 60x64 each (EoS: 2x2, 120x64): EoS's
  panel art with its face box, the face at EoS's 40x40 (in a 64x64 OBJ), the
  name under it (EoS's small standing sprite in a lit box beside the face is
  left out: no room); the yellow / blue bracket cursor at the panel's
  corners (left / right move it), the check, the cross, the red arrow over
  the face (EoS's sprites);
- rows 128-159: a two-line message box. EoS's lines are broken for its
  256 px screen: `BoxText` (src/sky_sentry_duty.c) breaks a line that is
  wider than the GBA's box at its last space that fits, and a line wrapped
  to more than two shows two at a time. The text is EoS's: white with a
  black shadow (the text palette's shadow colour, Red's grey, is black
  while the game runs), NPC speakers (Loudred, Diglett) in cyan, the team's
  names in their own colour, the visitor's species in green, EoS's
  `[CS:V]` ("two wrong") in cyan (measured in melonDS). Every line was
  measured in the game with `#define SKY_SENTRY_TEXT_TEST` at the top of
  src/sky_sentry_duty.c (`DEBUG_BOOT_EVENT=SKY_SENTRY_DUTY_EVENT`): the game
  then shows every line in turn, counting them in `gSkySentryTextTest`.
- Sounds: EoS's lines carry `[se_play:0]`; overlay 14 refers to
  SE_NUM_EVENT_MINIGAME_OK (0x2310) and _NG (0x2311): OK with the check,
  NG with the cross, "Out of time!" and the right answer shown
  (`SE_SKY_MINIGAME_OK` / `_NG`, 564 / 565); Diglett's pop before "Sorry to
  keep you waiting". On a third wrong answer Loudred says EoS's
  "......Huh?! Looks wrong to me!" before the right answer.
- The UI sprites come from `GROUND/s08p01a1.wan`; the DS draws a frame's
  first piece in front, so the tool paints the pieces last to first: the
  check is green and the cross red over their black shadow, as in EoS (an
  earlier build painted them in list order and showed them black).
- The game's sprites use the ground's OBJ tiles 512-1023 and OBJ palettes
  1-3; they are saved before it and put back after it (the emotes of the
  scene after it, m04a0201, showed as black squares).

The faces are kaomado's entry `monster id - 1` (SkyTemple's portrait index);
an earlier build read `monster id` and showed the next Pokémon's face.
Compared against EoS's QUIZ01 in melonDS (`scripts/cloud/compare/`).

The rules, measured in melonDS and read from overlay 14:
- 6 visitors a session, picked at random from EoS's 101
  (`SENTRY_DUTY_MONSTER_IDS`, arm9 NA 0x020A1BB0; Grovyle excluded, as EoS's
  `SENTRY_GROVYLE_MONSTER_ID`), three other names on the panels.
- Each round: "Here comes a Pokémon!", the footprint, the partner's "Whose
  footprint is this?", then about 17 s (1020 frames, the bar going red from
  the right). The faces show after 120 frames, the first hint after 300, the
  second hint after 700 (each visitor's first two hint lines in text_e.str;
  EoS also shows the small sprites after 540).
- D-pad and A choose. Right: the hero shouts it, "Heard ya! Come in,
  visitor!", the check, "Yep! Looks like you're right!", 1500 points less one
  a frame. Wrong: the cross, "Try again!", a life lost; a third wrong answer
  or the time running out: the red arrow and "The correct answer is X!".
- After six rounds, all right adds 2000 (SentryStateFinalizePoints). The
  result (SentryStateFinalizeRound): 3 perfect when every answer was right,
  else 2 over 7000 points, 1 over 4000, else 0; it is `EVENT_LOCAL` for
  m04a0201 / c00a1701, plus 4 for a new high score (c00a1701's "You've beaten
  the previous high score!" lines; not on the very first session).
- Before the instructions the five best sessions are listed (EoS's "Here are
  the rankings for the top sentry sessions", `SKY_SENTRY_SCORES`).

The data (`tools/make_sky_sentry_duty.py EOS.nds`): `graphics/custom/sky_sentry/`
(the backdrop, the footprints `GROUND/a001-a101.wan`, the faces from
`kaomado.kao` at 40x40, the UI sprites from `GROUND/s08p01a1.wan` and
`v04p03a1.wan`) and `src/data/sky_sentry_duty_data.h` (the visitors, their
hints, the lines). "Look at the footprint on the top screen" is "Look at the
footprint" (one screen).

Differences from EoS: the dust puffs when a visitor steps on the grate are not drawn; the
confetti over the crew at a perfect result (m04a0201, `EFFECT_CONFETTI` on
performers) is not drawn.

## Free roam

Chapter 3's free roam generator adds EoS's sets for chapter 4's days:
um03's sector 8 at (4, 7) (the morning after the dream) and um04's sector 3
from (5, 5) (`STATION_SETS`, read from each map's station file with the
actors' talk scripts). On B2F at (5, 5)-(5, 8) Loudred says what EoS's um0401
says there ("Diglett is on sentry duty today. GOOD THING!"): EoS offers sentry
duty again ("Will you go on sentry duty?", HA_MIHARIBAN) only in later
chapters' scenarios; the translator maps that offer to `SKY_SENTRY_DUTY_EVENT`
for when they come (`make DEBUG_BOOT_EVENT=SKY_SENTRY_DUTY_EVENT` plays it).
The station file keeps chapter 3's hand edits (Sharpedo Bluff, the crew
quarters, the boards): chapter 4's sets were spliced in from the free roam
draft rather than regenerating the whole file. Chapter 4's town shows Weavile,
Arbok, Drapion (Team AWD), Wynaut and Wobbuffet (new ground actors).

Sharpedo Bluff (gs181 group 13, made by hand) has EoS's Dugtrio gazing at the
sea from (4, 7) and from (5, 5): um03's sector 8 and um04's sector 3 on
H01P99A both put him at (22, 16) facing left, and his talk (um0301 / um0401,
the same lines: "...The sea... is so vast...") is its sectors 11 and 12.

Every morning of the days of jobs, leaving the crew room plays the morning
address and then Chatot's assignment for the day (c00a1501, gs182 group 13:
"Let me give you your assignment for today..."), as EoS's EVENT_HA_CHO does
with $SCENARIO_MAIN_BIT_FLAG[10]. EoS sets that bit at chapter 3's end
(EVENT_M03_10_13) and when a day of jobs ends without the story moving on
(EVENT_HA_YU_KI); the GBA keeps it in bit 13 (`SKY_CH4_FLAG_ASSIGNMENT`; its
bit 10 is `SKY_CH3_FLAG_DONE`), set by `SKY_NEXT_MORNING_EVENT` and by
`SKY_DAY_END_EVENT` for another day, cleared when the assignment plays
(`SKY_CH3_ADDRESS_EVENT`). Compared against EoS in melonDS from chapter 3's
last event (EVENT_M03_10_13) to the free roam: the same scenes in the same
order, the ending about 15 800 frames in EoS and 15 100 on the GBA.

## Maps, music and sounds

- V04P01A (the guild cut away, m04a0105) is a map; V04P02A (the card's
  picture), V04P03A and S08P01A (the mini-game) are drawn from the ROM by the
  card and mini-game tools. Sharpedo Bluff, the crew quarters and V04P01A's
  converted files are in git, so a build without `baserom.nds` no longer
  shows Treasure Town's west half on Sharpedo Bluff.
- Music: the four sentry-duty results (EoS bgm 65-68: `MUS_SKY_PERFECT_` /
  `GOOD_` / `DECENT_` / `FAILED_SENTRY_DUTY`, seq_075-078); the mini-game
  plays the Sky Jukebox's "The Gatekeepers" (952).
- Sounds: `SE_SKY_DIGLETT_POP` (EoS 0x1916), `SE_SKY_APPLAUSE` (0x1F08).

## Tests

`scripts/cloud/sky_regression.sh --rom ch4 --rom sentry --rom perfect`: the `ch4` ROM plays
the card, the morning, Continue, EVENT_M04_01 to the sentry post, the
mini-game, the review and the next morning (5, 5); the `sentry` ROM the
mini-game alone; the `perfect` ROM answers every round right (the driver reads
`gSkySentry`'s answer) and checks the perfect result and its confetti.
`SKY_EMOTE_SNAPS=ch4 ... -k emote` (checks/chapter5.py, debugging) saves a
close-up of every emote on screen. Checks:
[`scripts/cloud/sky_regression/checks/chapter4.py`](../../scripts/cloud/sky_regression/checks/chapter4.py).
