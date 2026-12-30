# Sky demake: chapter 3 — What plays

Split out of [SkyChapter3.md](SkyChapter3.md) (the chapter index).

## What plays

Chapter 2's good night (m02a1003) runs `EVENT_DIVIDE` at scenario (4, 0),
which plays EoS's coroutines as event scripts
([`src/data/ground/sky/sky_ch3_events.h`](../../src/data/ground/sky/sky_ch3_events.h);
the Mt. Bristle ones next to `GETOUT_M01E02B` in
[`ground_event_data.h`](../../src/data/ground/ground_event_data.h)). Each runs
the scenes, groups of chapter 3's station gs181
([`events/sky/scenes/sky_d02p02_scenes.scene`](../../events/sky/scenes/sky_d02p02_scenes.scene)),
with `EXECUTE_SUBSTATION`; the chapter's guild maps have map ids of their own
(`MAP_SKY_GUILD_*_CH3`, same files) so that `SELECT_MAP` picks gs181.

| # | EoS | Scripts | gs181 groups | What the player sees |
|---|---|---|---|---|
| 1 | EVENT_HA_KI at (4, 0) | c00a0201 | 20 | Chapter 3's card ("The Scream", `SKY_CHAPTER_CARD 3`); "The next morning..."; Loudred; the save prompt; free roam in the crew room |
| 2 | G01P07A's exit: EVENT_HA_CHO | c00a0101 (its sector 2) | 21 | The morning address; free roam on B2F |
| 3 | EVENT_M03_01B (B2F's trigger) | m03a0101, 0102, 0105, 0106, m00p1101, m03a0107, 0108, 0109 | 22-29 | Chatot sends the team to the Outlaw Notice Board; Bidoof; out of the guild by day; the crossroads; Treasure Town (the square, Kecleon Market, the other shops); scenario (4, 1) |
| 4 | free roam | the um03 stations of t01p01a, t01p02a, p01p01a, p01p02a, p02p01a, g01p01a, g01p02a-p08a | 0-12 | Treasure Town (both maps), the crossroads, the beach path and the beach, the guild by day and its floors: EoS's NPCs and their chapter-3 lines, signs, exits, shops (below) |
| 5 | EVENT_M03_02 (the square's east edge at (4, 1)) | m03a0201 | 30 | "The Kecleon Market isn't over this way."; back to free roam |
| 6 | EVENT_M03_03 (after the Kecleon brothers' shop) | m03a0301, c00a0701, m03d0313, c00a1701, m03d0314 | 31, 32, 33, 34, 35 | Marill and Azurill, the apple; the partner's dizzy spell; "H-h-h...HELP!"; scenario (4, 2) |
| 7 | EVENT_M03_04 (the square at (4, 2)) | m03a0401, c00a0701, m03d0812 (sector 1), c00a1701, m03a0403 | 36, 32, 37, 34, 38 | Drowzee bumps the hero; the hero's vision of Azurill on Mt. Bristle; scenario (4, 3) |
| 8 | B1F: m03a0501 (Bidoof, "Yes"), then EVENT_M03_05_06 | m03a0502, 0505, 0506, 0511, 0601 | free roam, 39-43 | Chatot and the outlaw board, Dugtrio, Drowzee's poster, Marill at the crossroads, Mt. Bristle's foot; scenario (4, 5); into Mt. Bristle |
| 9 | the dungeon, EVENT_M03_08 | Mt. Bristle 1F-9F; m03a0801 or m03a0901; the peak | 44 or 45 | [Mt. Bristle](SkyCh3MtBristle.md#mt-bristle); after 9F the peak's scene stops before Drowzee's closing speech, which the peak's cutscene plays before the fight |
| 10 | EVENT_M03_10_13 (Drowzee down) | m03a1001, 1002, 1201, m03d0812 (sector 0), m03a1203, c00a0501 / c00a0601 (chapter 2's gs180 groups 17, 18), m03a1301-1314 | 46-50, 51-64 | Azurill saved (4, 7); Officer Magnezone; the reward; the vision again; dinner; the storm; the Time Gears (forest, lake, volcano, the flow of time); the dream: Grovyle in the rain; m03a1314; then the demo end |
| fail | EVENT_M03_07A / 07B (fainted or left early, either run) | m03a0701, c00a0201, then out of the crew room c00a0101 and m03a0702 | 65, 20, 21, 66 | "That didn't end well..."; the next morning (the save); the address; "Hurry! We have to rescue Azurill!"; free roam on B2F; the crossroads' exploration exit goes back to Mt. Bristle (the peak is then m03a0901's re-fight) |
| end | ($SCENARIO_MAIN_BIT_FLAG[10]) | `SKY_DEMO_END_EVENT` | | The save prompt, "The demo ends here. Look forward to updates!", the title |

Saves and Continue
([`src/ground_main.c`](../../src/ground_main.c), `EVENT_DIVIDE_FIRST`): the
morning's save (c00a0201, scenario (4, 0) with
`SKY_CH3_FLAG_MORNING`) and the crew room bed's (free roam: the hero's bed,
EoS's layer-5 step-on event) come back to free roam in the crew room; any
later (4, x) to free roam on `GROUND_ENTER`'s map (the fainted morning's is
the crew room); the demo end's save (`SKY_CH3_FLAG_DONE`) to the demo end.
Debug boot: `make DEBUG_BOOT_EVENT=SKY_CH3_START` (scenario (4, 0), the card).

The bed (EoS G01P07A enter04, `g12_ev_enter04`) is there from both of the
crew room's entries: walking in from the corridor (entry 1) and waking on it
(entry 2: the mornings, Continue from a bed save). Its event is
`SCRIPT_TYPE_07` (GroundEvent flag 0x20: fires when the hero steps into it,
as EoS's); `SCRIPT_TYPE_02` (Red's exits: 0x60) also fires on every step
taken inside it, so a hero woken on the bed was asked at his first step.
Woken on it, the prompt comes once he steps off and back on (an event added
under a lives counts as entered: `GroundEvent_Add` ->
`GroundLives_CancelBlank_2`). Check: `ch4_bed_save`.

Not played: m03a1101 and m03d0813 (the peak's "It's impossible to go any
farther.": the GBA's peak is a dungeon floor that ends at Drowzee),
m03d0312 and m03d0412 (no coroutine on this path runs them).

### Free roam and the shops

Generated by [`tools/event_editor/ch3/free_roam.py`](../../tools/event_editor/ch3/free_roam.py)
from EoS's um03 stations: gs181's group 0 is a hub that runs the map's group
(by `GROUND_ENTER`), each map's sectors are its exits, always-on objects
(signs, the shopkeepers, invisible counter objects so the shopkeepers
answer across their counters) and one actor set per scenario. The story
triggers are EoS's: B2F's at (4, 0), the square's east edge at (4, 1), the
Kecleon brothers, the square at (4, 2), Bidoof at (4, 3), the crossroads'
exploration exit at (4, 5) / (4, 6) (before that the partner's "We can't
take any detours..." lines).

Link 0 is where the last scene left the hero and partner. A scene runs on its
own chapter map id while free roam uses the chapter-3 id, and the map id change
deletes the ground actors; `SKY_CH3_FREE_ROAM_KEEP` saves their places first
(`SKY_TEAM_POS(1)`) and the map's link-0 station puts them back
(`SKY_TEAM_POS(2)`). Without it they were re-added at the entry sector, so after
m06a0203 and the other link-0 scenes they snapped back to the stairs. The free
roam map is another id of the same map file, so SELECT_MAP keeps the picture on
screen (as `CAMERA_MOVE_TO_PLAYER` asks) instead of reloading it: the hand-over
no longer draws half-loaded background tiles for a few frames.

- **Kecleon Market**: the green brother opens Red's Kecleon shop (buy, sell),
  the purple one Red's TM shop; Red's menus. Their lines are EoS's
  (text_e.str 830-853 and 854-877) when you generate them (below);
  otherwise Red's. Each brother shows his own face in the shop and in the
  scenes (the purple one's needs the export below; without it, the green
  brother's face in scenes and Red's purple Kecleon in the shop).
- **Kangaskhan Storage**: Red's storage, Kangaskhan's name and face; EoS's
  lines (text_e.str 791-810) when generated, otherwise Red's.
- **Duskull Bank**: Red's bank as Duskull's: name, face and EoS's lines
  (text_e.str 884-898, in
  [`src/data/locale/felicity_bank_usa.h`](../../src/data/locale/felicity_bank_usa.h));
  Red's rules (EoS's speech still says half the money is lost).
- **Croagunk's Swap Shop** (guild B2F, `src/sky_swap.c`,
  `SPECIAL_TEXT_SKY_SWAP`): EoS enter05's lines for every scenario up to the
  demo's end (its thresholds as `JUMPIF_SCENE_LT`), and from (8, 3) the shop
  with EoS's menu (Swap, View List, Info, Exit) and lines. As in EoS he
  swaps Exclusive Items ([EosItems.md](EosItems.md#exclusive-items)) from
  the Treasure Bag for a rarer one, with EoS's recipes, offering the ones for
  the leader's and the partner's families. The 200 Poké fee (`SKY_SWAP_FEE`)
  is the demake's own. The item names are in EoS's Exclusive Item colour
  (`[CS:Z]`, measured in melonDS: (130, 130, 251)).

  He stands on his cauldron's ledge, which the hero cannot step onto, two
  tiles from the nearest spot: an invisible object on the ledge's front takes
  the talk (as the shop counters). Check: `croagunk_swap`.
- **Bidoof's and Sunflora's diaries** (G01P10A / G01P09A enter04, the
  rooms' invisible `NULL_7` box over the book): "Something is written
  here...", "This is X's diary. Should we sneak a peek?" (Read / Ignore it),
  then the diary's menu (`MENU_DIARY_BIDOOF` / `_SUNFLORA`: the entries the
  scenario has written, EoS's thresholds up to the demo's end, 11 at most)
  and the chosen entry's lines. The GBA's choice menu holds 8 answers, so
  past 7 entries it pages: 1-6 and "Next page", then the rest and "Previous
  page". The book lies in its room (`SKY_OBJ_BIDOOF_DIARY` /
  `SKY_OBJ_SUNFLORA_DIARY`, EoS `g01p10a1` / `g01p09a1`), closed: the GBA
  does not play its opening. Generated by `tools/event_editor/ch3/diaries.py EOS.nds`
  between its markers in `sky_d02p02_scenes.scene` (DEC-185).
- **Later townsfolk** (EoS enter.sse layer 99, which enter00 destroys before
  their scenario; `free_roam.LATE_NPCS`): Electivire in the square from (8, 0)
  runs the Link Shop (Red's, reskinned: `LINK_SHOP_SPECIES`, his EoS lines,
  text_e.str 1016-1039); Chansey in the square and Xatu in Kecleon Market
  from (12, 0) talk, and their Day Care and Appraisal say they are not in
  this demo. Checks: `town_ch6`, `town_ch10b`.
- **Chimecho Assembly** (guild B1F, from (6, 1), EoS chapter 5: Chimecho
  announces it at (5, 5)-(6, 0)): `SPECIAL_TEXT_TEAM_ASSEMBLY`
  (`src/sky_assembly.c`), Chimecho's EoS lines around Red's friend list and
  party menu. She is talked to across her counter (an invisible object on
  it). Check: `town_assembly`.
- **Every scenario's talk**: chapter 3 generated the always-present talk
  scripts (signs, shopkeepers, counters) for scenarios up to (5, 8) only, so
  from (6, 0) the shops said nothing (DEC-149).
  `python3 tools/event_editor/ch3/refresh_talk.py EOS.nds` regenerates them,
  the café's and the Hot Spring's, the late townsfolk and the Assembly's
  counters for every scenario in `free_roam.SCN`; a scenario a script has no
  branch for takes the latest one's. Run it after extending `SCN`.
- **The beach's cave mouth** (EoS D01P11A enter02): before (4, 5) the
  partner's "We can't take any detours...", at (9, 1) and (14, 1) EoS's
  refusals, otherwise "Would you like to go to the Beach Cave?" (Yes: Red's
  Tiny Woods, as the crossroads' list). Check: `beach_cave`.
- **Sharpedo Bluff's greenery** over the cave's mouth is solid and has
  nothing to say (EoS's, until its chapter 21). Check: `bluff_bush`.
- The dojo (Marowak's) opens from (6, 0); the mess hall's free roam
  (G01P06A) uses g01p06b's map.
- **The guild's boards** (B1F, EoS enter11 / enter12, from scenario (4, 4)):
  Red's job board, each opened straight at its own list
  (`SPECIAL_TEXT_JOB_BOARD`: the usual jobs on the Job Bulletin Board;
  `SPECIAL_TEXT_OUTLAW_BOARD`: the outlaws on the Outlaw Notice Board). B
  closes the board, as in EoS (Red's Pelipper menu joining the two is not
  shown). Jobs are rolled when a board opens, for the dungeons the story has opened
  by then (EoS's `dungeon_mode` requests) that the crossroads can send the
  team back to (`SkyStory_JobDungeons`, `src/sky_story.c`):

  | Dungeon | Jobs from SCENARIO_MAIN past |
  |---|---|
  | Beach Cave, Drenched Bluff | (0, 0) |
  | Mt. Bristle | (4, 6) |
  | Waterfall Cave | (6, 6) |
  | Apple Woods | (8, 2) |
  | Amp Plains | (13, 9) |
  | Northern Desert | (14, 5) |
  | Quicksand Cave | (15, 3) |
  | Crystal Cave | (16, 1) |

  The crossroads marks a dungeon with a taken job (`JOB_MARK_*`). Not
  offered, though EoS takes jobs there: Craggy Coast, Mt. Horn, Foggy
  Forest, Steam Cave and Crystal Crossing, which the demake cannot re-enter.
  Check: `ch3_job_boards`.
  The boards open at every scenario from (4, 4) on (EoS's enter11 / enter12),
  not only up to chapter 4's (5, 8).
  The boards' paper is drawn with BG palette 13 (Treasure Town's water too).
  The field menu's rank badge now loads BG palette 14 instead (while it is
  open the {POKE} coin takes bank 13, as under a portrait)
  (`LoadTeamRankBadge`, `src/code_801D014.c`), so it leaves every map bank
  alone: the field menu shows no portrait, and its money line no longer draws
  the Poké coin glyph (which would have wanted bank 14 as well). The menu's
  bank 14 is saved and put back when the menu closes.
  A job on a floor past Red's tables for that slot (Drenched Bluff B4F-B6F)
  now draws from the difficulty's item set (`GetRandomItemForValidDungeonLoc`,
  `src/dungeon_info.c`); it no longer pays a Plain Seed. Invalid dungeon ids
  get an Oran Berry. "Draw the extra rewards until they differ"
  (`src/code_803C1B4.c`) still gives up after 32 draws
  (`SKY_REWARD_RETRY_CAP`; the extra item may repeat).

### Sentry duty

Not in chapter 3's main path: the footprint mini-game starts in a later chapter.
`c00a1701` here is only the dizzy spell's return (S04P01A); its namesake
`c00a1701__G01P04A` is the sentry results scene of later chapters, and the
sentry-duty songs in these scripts belong to it.

### Differences from EoS, and why

- **The dizzy spell** (c00a0701 / c00a1701, EoS effects 621 and 635 over a
  black screen): `SKY_SCREAM 1` / `2` (below), redrawn for the GBA's screen.
- **The storm in the crew room** (m03a1302-1311, `back_SetBackEffect(3)` /
  `(1)`): `SKY_BACK_EFFECT` plays g01p07c's own palette animation from EoS
  (`data/map_bg/EG0107CS.bpl`, `MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM`) in a
  loop and puts the base palettes back; the storm clouds (v03p05c) use
  chapter 1's lightning (`SKY_STORM_BOLT`).
- **The flow of time** (v03p09a, `back_SetEffect(5, 0)` with
  `back_SetBackEffect(2)`): only the glow (the leaves and the gear, BG3) is
  shown; its grey swirl (BG2) is hidden. Measured in melonDS: EoS turns BG2
  off and draws a 3D effect layer over the glow, and no swirl is seen on
  screen. The camera centres the gear as EoS does, as low as the cropped map
  allows.
- **The dream** (v03p11a, `back_SetBackScrollSpeed(-12.0, 0)`): the lower
  layer scrolls 12 px a frame and wraps; `bgm2_ChangeVolume` sets the rain's
  volume at once (no gradual change on the GBA).
- m03a1002 ends after the bag message: its "one more message" (the Special
  Episode "Bidoof's Wish" unlocked, on Bidoof's home with
  `back_SetBackEffect(4)` / `(5)`) is cut, the GBA has no special episodes
  (`tools/event_editor/ch3/station.py`'s cuts, as m03a0801's and m03a0901's
  ends). The bag message is EoS's; m03a1314 sets EoS's `$SCENARIO_BALANCE_FLAG` to 1
  (`SKY_SCENARIO_BALANCE_FLAG`, [SkyDemake.md](SkyGen4.md#the-treasure-bags-size)):
  the bag holds 24 items from then on. EoS's top
  screen shows nothing on the GBA.
- `EFFECT_TWO_ARROWS_AT_SIDE_RIGHT` has no GBA picture: the Notice emote.
- Drowzee's closing speech after 9F plays in the peak's dungeon cutscene
  (the boss transition is a dungeon effect on the GBA).
- c00a0501 ("Dinner's on!") plays nothing at (4, 7), as in EoS.
- Two Magnemite on screen need two ground kinds (`SKY_LIVES_MAGNEMITE2`):
  Red keeps one ground actor a kind.

### Tests

The `ch3` test ROM (`DEBUG_BOOT_EVENT=SKY_CH3_START`) plays the card, the
morning, Continue, the town scenes, the free roam's triggers and Bidoof into
Mt. Bristle; the `bristle` ROM goes on after the peak to the demo end and
Continue; the `peak` ROM faints and plays the faint path and Continue; the
`bluff` ROM goes from chapter 2's good night into chapter 3's morning and
Continue. Checks:
[`scripts/cloud/sky_regression/checks/chapter3.py`](../../scripts/cloud/sky_regression/checks/chapter3.py);
see [SkyDemake.md, "Testing"](SkyTesting.md#testing).
