# Sky demake: chapter 3

Explorers of Sky's chapter 3, "The Scream", on the GBA: it plays end to end,
from chapter 2's good night to the night of the dream, then the demo ends.
Same pipeline as chapter 2: maps (`tools/convert_eos_ground_map.py`),
sprites (`tools/convert_eos_wan_to_ax.py --ground-groups all`), the dungeon
(`tools/make_sky_dungeon_floors.py`), the scenes
(`tools/event_editor/eos_import.py --chapter3-station`, then
`tools/event_editor/ch3/free_roam.py` and `tools/event_editor/ch3/station.py`),
then the flow. The sections after "What plays" are the plan the work
followed, kept for its notes.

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
| 9 | the dungeon, EVENT_M03_08 | Mt. Bristle 1F-9F; m03a0801 or m03a0901; the peak | 44 or 45 | [Mt. Bristle](#mt-bristle); after 9F the peak's scene stops before Drowzee's closing speech, which the peak's cutscene plays before the fight |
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
  with EoS's menu (Swap, View List, Info, Exit) and lines. EoS swaps
  Exclusive Items, which Red has not got, so the demake's sets are its own,
  from the Treasure Bag, 200 Poké each (`SKY_SWAP_FEE`):

  | You get | You give |
  |---|---|
  | Joy Seed | Oran, Pecha and Cheri Berry |
  | Reviver Seed | Sleep Seed and Stun Seed |
  | Max Elixir | Chesto and Rawst Berry |
  | Big Apple | two Apples |
  | Joy Ribbon | Joy Seed, Reviver Seed and Max Elixir |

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
  The field menu's rank badge now loads BG palette 14 instead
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
  (`SKY_SCENARIO_BALANCE_FLAG`, [SkyDemake.md](SkyDemake.md#the-treasure-bags-size)):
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
see [SkyDemake.md, "Testing"](SkyDemake.md#testing).

## What EoS plays

From `unionall.ssb` (coroutines `EVENT_M03_*`); 45 `m03*` scripts plus
`c00a0701`, `c00a1701`, `m00p1101`, about 8,900 lines decompiled.

| Step | Coroutine | Scripts (level) | What happens |
|---|---|---|---|
| 1 | EVENT_M03_01B | m03a0101 (g01p04a), m03a0102 (g01p03a), m03a0105 (g01p04a), m03a0106 (g01p01a), m00p1101 (p01p01a), m03a0107 (t01p01a), m03a0108 (t01p02a), m03a0109 (t01p01a) | Morning; the Outlaw Notice Board; out of the guild by day; the crossroads; the partner shows Treasure Town (the square, the Kecleon shop, the other shops) |
| 2 | station T01P01A | free roam in Treasure Town | |
| 3 | EVENT_M03_02 | m03a0201 (t01p01a) | |
| 4 | EVENT_M03_03 | m03a0301, m03d0312-0314 (t01p02a), c00a0701, c00a1701 (s04p01a) | Marill and Azurill at the Kecleon shop; the partner's dizzy spell |
| 5 | EVENT_M03_04 | m03a0401, m03a0403, m03d0412 (t01p01a), m03d0812 (d03p41a) | The hero's first vision (Azurill and Drowzee at Mt. Bristle) |
| 6 | EVENT_M03_05_06 | m03a0501-0506 (g01p03a, v03p01a-04a), m03a0511 (p01p01a), m03a0601 (d03p11a) | Chatot and the outlaw board, Drowzee's poster; after Drowzee to Mt. Bristle |
| 7 | dungeon | Mt. Bristle (EoS dungeon 4), then its peak (5, boss) | |
| 8 | EVENT_M03_08 | m03a0801, m03d0812, m03d0813 (d03p41a) | Drowzee and Azurill at the peak: the boss fight |
| 9 | EVENT_M03_10_13 | m03a1001 (d03p41a), m03a1002 (d03p11a, Magnezone), m03a1201/1203 (g01p03a), c00a0501, c00a0601, m03a1301-1314 (g01p07c, v03p05c-12a) | Azurill saved; Officer Magnezone; the reward; dinner; the night: the dream visions (Time Gear, Grovyle, the storm) |
| fail | EVENT_M03_07A / 07B | m03a0701 (g01p03a), m03a0702 (g01p04a) | Fainted on Mt. Bristle |
| stop | d03p41a | m03a0901, m03a1101 | "It's impossible to go any farther." |

Sentry-duty music (`BGM_*_SENTRY_DUTY`) appears in these scripts: only
in the results scene of later chapters ([Sentry duty](#sentry-duty)).

## New pieces

- **Maps**: t01p01a, t01p02a (Treasure Town), p01p01a (the crossroads),
  g01p01a (the guild entrance by day), d03p11a (Mt. Bristle's entrance),
  d03p41a (the peak), p15p01a, s04p01a; the v03p01a-12a pictures (Chatot's
  board, the posters, the visions: some are played as maps with actors, as
  chapter 2's v02p03a; decide per script).
- **Actors**: Marill, Azurill, Drowzee, the Kecleon brothers, Bibarel,
  Bidoof's siblings, Magnezone, two Magnemite, Grovyle (visions); the
  Treasure Town shopkeepers the free roam needs.
- **Objects**: g01p03a1, p03p02a1, v03p03a1/a2, v03p06a1/a2, v03p11a1,
  v01p07b1 (chapter 1's); the Treasure Town totem poles t01p01a2-a4 (see
  [Maps and CGs](#what-each-levels-entersse-places-for-the-sprites-piece);
  t01p01a2/a4/a6, t01p04a1 and v01p05b1 were skytemple's SSA reader's
  names for objects 191-200).
- **Dungeons**: Mt. Bristle (`main_EnterDungeon(4, 0)`), the peak / Drowzee
  boss (`main_EnterDungeon(5, 30)`): done, see [Mt. Bristle](#mt-bristle).
- **Music**: Treasure Town, Heartwarming, Growing Anxiety, Oh No!,
  Earthquake, Mt. Bristle, Time Gear (remix), Storm (inside), the four
  sentry-duty results; all in the Sky Jukebox range.
- **Free roam**: Treasure Town with the shops (Red's Kecleon shop, storage
  and bank as EoS's Kecleon brothers, Kangaskhan, Duskull), the crossroads,
  the guild floors.

## Sprites

Done: every actor, object and face the chapter-3 scripts (the 49 above) and
its free roam (the `um03.sss` stations of T01P01A, T01P02A, G01P03A-06A,
P01P01A and H01P99A, and the town levels' `enter.sse`) show. Same pipeline as
[chapter 2's](SkyChapter2.md#sprites).

### Ground actors

Kinds continue chapter 2's (`include/sky_story.h`, `sSkyLivesTypeData` in
[`src/ground_lives.c`](../../src/ground_lives.c)). Each is EoS's sprite with
every EoS ground group (`convert_eos_wan_to_ax.py convert EOS.nds <md> <name>
--palette <Red's> --ground-groups all`), on the species' Red overworld
palette. The Red species get `<name>sky` headers that replace Red's sprite in
the sky build only; Bibarel and Magnezone (Gen 4) are regenerated in place.

| Kind | No. | EoS actor | EoS md | Sprite | Groups (ground-only) | Palette | Where |
|---|---|---|---|---|---|---|---|
| `SKY_LIVES_MARILL` | 166 | NPC_MARIRU | 183 | `gAxMarillsky` | 13 | 5 | the story; T01P01A um03 |
| `SKY_LIVES_AZURILL` | 167 | NPC_RURIRI | 326 | `gAxAzurillsky` | 17 (13-16) | 5 | the story |
| `SKY_LIVES_DROWZEE` | 168 | NPC_SURIIPU | 96 | `gAxDrowzeesky` | 15 (13-14) | 4 | the story |
| `SKY_LIVES_KECLEON` | 169 | NPC_KAKUREON1 (and m03d0312's NPC_TEST001) | 383 | `gAxKecleonsky` | 14 (13) | 3 | T01P02A: the shop |
| `SKY_LIVES_KECLEON_PURPLE` | 170 | NPC_KAKUREON2 | 384 | `gAxKecleonsky` | 14 (13) | 10 | T01P02A: the shop |
| `SKY_LIVES_BIBAREL` | 171 | NPC_BIIDARU | 1035 | `gAxBibarel` | 14 (13) | 6 | m03a1002 |
| `SKY_LIVES_MAGNEZONE` | 172 | NPC_JIBAKOIRU | 504 | `gAxMagnezone` | 17 (13-16) | 5 | m03a1002 |
| `SKY_LIVES_MAGNEMITE` | 173 | NPC_KOIRU, NPC_KOIRU2 | 81 | `gAxMagnemitesky` | 14 (13) | 5 | m03a1002 |
| `SKY_LIVES_GROVYLE` | 174 | NPC_JUPUTORU | 281 | `gAxGrovylesky` | 38 (13-37) | **8** | the visions (V03P06A, V03P11A) |
| `SKY_LIVES_DUSKULL` | 175 | NPC_YOMAWARU | 387 | `gAxDuskullsky` | 13 | 5 | T01P01A: the bank |
| `SKY_LIVES_KANGASKHAN` | 176 | NPC_GARUURA | 115 | `gAxKangaskhansky` | 13 | 6 | T01P02A: storage |
| `SKY_LIVES_MAROWAK` | 177 | NPC_GARAGARA | 105 | `gAxMarowaksky` | 13 | 6 | T01P03A: the dojo |
| `SKY_LIVES_URSARING` | 178 | NPC_RINGUMA | 244 | `gAxUrsaringsky` | 13 | 4 | T01P01A um03 |
| `SKY_LIVES_TEDDIURSA` | 179 | NPC_HIMEGUMA | 843 | `gAxTeddiursasky` | 13 | 4 | T01P01A um03 |
| `SKY_LIVES_VIGOROTH` | 180 | NPC_YARUKIMONO | 316 | `gAxVigorothsky` | 13 | 6 | T01P02A um03 |
| `SKY_LIVES_SHUPPET` | 181 | NPC_KAGEBOUZU | 985 | `gAxShuppetsky` | 13 | 9 | T01P02A um03 |
| `SKY_LIVES_MURKROW` | 182 | NPC_YAMIKARASU | 798 | `gAxMurkrowsky` | 13 | 2 | T01P02A um03 |
| `SKY_LIVES_TOGEPI` | 183 | NPC_TOGEPII | 175 | `gAxTogepisky` | 13 | 5 | T01P02A, G01P03A um03 |
| `SKY_LIVES_POLITOED` | 184 | NPC_NYOROTONO | 186 | `gAxPolitoedsky` | 13 | 3 | T01P02A, G01P03A um03 |
| `SKY_LIVES_POOCHYENA` | 185 | NPC_POCHIENA_A, _B, _C | 289 | `gAxPoochyenasky` | 13 | 6 | G01P03A um03 |
| `SKY_LIVES_SPINDA` | 186 | NPC_PATCHIIRU | 355 | `gAxSpindasky` | 19 (13-18) | 6 | P01P01A um03 |

(Female md entries 843, 985 and 798 share their male's sprite; the male md
243, 385 and 198 were converted.)

```bash
tools/convert_eos_wan_to_ax.py convert EOS.nds 326 azurillsky --palette 5 --ground-groups all
tools/convert_eos_wan_to_ax.py convert EOS.nds 383 kecleonsky --palette 3 --ground-groups all --max-tiles 0
# ... one line per row above (md, name, palette); --max-tiles 0 for Kecleon, Grovyle,
# Duskull, Kangaskhan, Marowak, Ursaring, Teddiursa, Vigoroth and Shuppet
```

- **The Kecleon brothers.** EoS has two sprites (md 383 green, 384 purple),
  but they are the same pixels on two palettes: EoS's green palette is Red's
  palette 3 exactly, and the purple sprite mapped onto Red's palette 10 gives
  the green one's indices. So both kinds use the one sprite, and
  `SKY_LIVES_KECLEON_PURPLE` gets Red's purple-Kecleon palette 10 the way
  Red's own kind 71 does (`sub_80A7428`,
  [`src/ground_sprite_monster.c`](../../src/ground_sprite_monster.c), sky build
  only). EoS's purple palette keeps the red of the mouth that Red's palette 10
  makes pink.
- **Bidoof's brother and sister** (NPC_BIPPA_BRO md 434, NPC_BIPPA_SIS md
  1034, m03a1002) are `SKY_LIVES_BIDOOF`: the female sprite's Red groups are
  Bidoof's (a few pixels differ) and the scene gives them no special
  animation. Bibarel is EoS's female entry (md 1035, the one m03a1002 places;
  the male has no ground group); it is also the dungeon sprite.
- **Grovyle** on Red's palette 12 (grey-green) came out yellow. The sky build
  gives Grovyle palette 8 (the converter's pick: EoS's greens) in
  `gSkyMonsterData`: [`tools/make_sky_gen4_data.py`](../../tools/make_sky_gen4_data.py)
  now gives every Red species with a `<name>sky` sprite that sprite's palette,
  and Grovyle is the only one that changes. Its group 13 (`SetAnimation(22)` /
  `42`) is EoS's black silhouette of the visions.
- Red's own sprites of the species marked `--max-tiles 0` have frames of 20 to
  32 tiles, so the EoS frames are not cropped (as chapter 2's Dugtrio).
  Magnezone keeps the Gen 4 batch's cropping (20 frames).
- **Not in chapter 3** (added later, see SkyDemake.md "Spinda's Café and
  Treasure Town's services"): the town's Electivire, Chansey and Xatu (T01P01A and
  T01P02A `enter.sse`, layer 99) destroy themselves before scenario 8 / 12
  (chapter 3 is scenario 4; checked again in `enter00.ssb`: `def 4 for actor
  ACTOR_NPC_EREKIBURU` runs `Destroy()` below [8, 0], and m03a0107 says
  "It looks as if Electivire isn't around today").
- **The town tour** (m03a0107-m03a0109) shows the town's NPCs as EoS does:
  its `supervision_StationCommon(99)` (Duskull; Kangaskhan and the Kecleon
  brothers on the west side) and `supervision_Station(10)` (UM03's
  townsfolk) are the free roam's sectors 1 and 2 of the square's / west
  side's group (`SELECT_ENTITIES group=8 sector=1`, `SELECT_LIVES group=8
  sector=2`, groups 9 for m03a0108), from `HAND` in
  `tools/event_editor/ch3/station.py`. The translator leaves a scene's
  station NPCs out, so they were missing. Chapter 2's kinds cover the rest of the free roam
  (Chatot, Loudred, Diglett, Dugtrio, Wigglytuff, Chimecho, Sunflora, Bidoof,
  Corphish, Spoink, Pidgey, Seedot, Swellow, Wurmple, Ledyba). `UNIT_NPC*`,
  `ADVENTURE_NPC*` and `PLAYER_APPOINT` are the team.

### Chapter 4's townsfolk

Chapter 4's free roam (the `um04.sss` stations, scenario 5) shows five more
folk, added the same way (kind 187 is chapter 3's `SKY_LIVES_MAGNEMITE2`):

| Kind | No. | EoS actor | EoS md | Sprite | Groups (ground-only) | Palette | Where | Faces (um04 uses) |
|---|---|---|---|---|---|---|---|---|
| `SKY_LIVES_WEAVILE` | 188 | NPC_MANYUURA | 503 | `gAxWeavile` | 15 (13-14) | 2 | T01P02A um0403 | Normal (Gen 4 set) |
| `SKY_LIVES_ARBOK` | 189 | NPC_AABOKKU | 24 | `gAxArboksky` | 15 (13-14) | 2 | T01P02A um0404 | Normal (EoS: Normal, Pained, Angry, Surprised) |
| `SKY_LIVES_DRAPION` | 190 | NPC_DORAPION | 494 | `gAxDrapion` | 15 (13-14) | 7 | T01P02A um0405 | Normal (Gen 4 set) |
| `SKY_LIVES_WYNAUT` | 191 | NPC_SOONANO | 392 | `gAxWynautsky` | 14 (13) | 5 | P01P01A um0403, um0404 | Normal (EoS has only Normal) |
| `SKY_LIVES_WOBBUFFET` | 192 | NPC_SOONANSU | 829 | `gAxWobbuffetsky` | 16 (13-15) | 5 | P01P01A um0403, um0404 | Normal, Happy (EoS: both) |

```bash
tools/convert_eos_wan_to_ax.py convert EOS.nds 503 weavile --palette 2 --ground-groups all
tools/convert_eos_wan_to_ax.py convert EOS.nds 24 arboksky --palette 2 --ground-groups all --max-tiles 0
tools/convert_eos_wan_to_ax.py convert EOS.nds 494 drapion --palette 7 --ground-groups all --max-tiles 32
tools/convert_eos_wan_to_ax.py convert EOS.nds 392 wynautsky --palette 5 --ground-groups all
tools/convert_eos_wan_to_ax.py convert EOS.nds 829 wobbuffetsky --palette 5 --ground-groups all
```

- **NPC_MANYUURA is Weavile** (マニューラ; md 1103, the female, which
  shares the male's sprite 389 and has no faces of its own), Team AWD with
  Arbok and Drapion. Weavile and Drapion are Gen 4, so their batch headers
  are regenerated in place with the ground groups. Weavile keeps the batch's
  cropping (only attack groups 1, 2 and 8 are cropped).
- **Ground slots.** A ground actor gets 16 OBJ tiles per body-size unit
  (`sub_80A62F0`). EoS's Arbok walks in frames of up to 24 tiles and idles in
  20 (Red's own Arbok has 22-tile attack frames, so `--max-tiles 0`);
  Drapion walks and idles in 24 (the batch's 16-tile cropping left only the
  tail of its walk east / west; `--max-tiles 32` crops only 15 attack frames,
  Kangaskhan's largest). So `sub_80A7428`
  ([`src/ground_sprite_monster.c`](../../src/ground_sprite_monster.c), sky
  build only) gives the kinds `SKY_LIVES_ARBOK` and `SKY_LIVES_DRAPION` two
  slots; the species' body size stays 1.
- **Wobbuffet** is EoS's female (md 829, the one P01P01A places: her own
  sprite 247 and her own faces), as Bibarel is: the sky build's Wobbuffet
  sprite and faces are hers (`SKY_RED_MD` in
  [`tools/make_sky_gen4_portraits.py`](../../tools/make_sky_gen4_portraits.py)).
  um0403 / um0404 give her `SetAnimation(22)` (group 13 once, the nod) and
  `4` (group 7 loop); the others only `2`.
- Every palette is the species' Red overworld palette (the Gen 4 batch's for
  Weavile and Drapion) and the converter's own pick.

### Animation ids

Every `SetAnimation` the chapter-3 scripts and the um03 talk scripts give an
actor, in [chapter 2's EoS → Red table](SkyChapter2.md#animation-ids). Each
group was checked against the converted sprite (the group exists; in all 8
directions its sequences have EoS's frame counts and durations):

| Actor | EoS id → Red id (group) |
|---|---|
| Azurill | 2, 5 (0 loop), 9 (11 loop), 22 (13 once), 23 (14 once) |
| Drowzee | **14 → 53** (6, Hurt, loop: beaten at the peak, m03a1001), 23 (14 once) |
| Grovyle | 22 (13 once), 42 → 30 (13 loop) |
| Magnezone | 2, 22 (13 once) |
| Kecleons, Bidoof's family | 2 |
| Dugtrio | 2, 4 (7 loop), 9 (11 loop), 12 (2 once), 25 (16 once) |
| Chatot | 2, 11 (6 once), 18 (3 once) |
| Loudred | 2, 5 (0 loop), 9 (11 loop), 18 (3 once), 19 (4 once) |
| Bidoof | 2, 4 (7 loop), 5 (0 loop), 23 (14 once) |
| Diglett | 2, 24 (15 once) |
| Swellow, Wurmple | 2, 4 (7 loop) |
| the town and guild folk | 2 |

- **New**: EoS's id 14 (0x806) had no Red id. Red's table
  (`gUnknown_8117F64`) gets it as index 53, sky build only: a scene writes
  `SELECT_ANIMATION 53` for EoS's `SetAnimation(14)`.
- 256, 768 and 1024 (Azurill, Grovyle) are 0x100 / 0x300 / 0x400: the mode
  byte alone, which keeps the group and changes how it plays (Red's
  `sub_80A9750` reads them the same way). They need no table entry.
- The hero and partner use 5, 9, 66 → 26, 68 → 28, 71 → 47 and 76 → 52, which
  their ground groups (ch2-heroanims) cover.
- The scene translator ([`tools/event_editor/eos_import.py`](../../tools/event_editor/eos_import.py))
  now knows chapter 3's actor and object names (`ACTORS`, `OBJECTS`). It
  still writes EoS's id as the Red id: the ones that differ (42 → 30,
  14 → 53, ...) are for the scenes piece.

### Objects

`convert_eos_wan_to_ax.py ornament`, kinds after chapter 2's pearl
(`sSkyGroundObjectTypes`, `gGroundObjectKinds`, the sorted sky
`gOrnamentFiles`). An object's states are the sequences of its WAN group,
picked as directions (Red's object `SELECT_ANIMATION`: 1 = 0x800 loops
sequence 0, 4 / 5 / 6 = 0x1001 / 0x1002 / 0x1003 play sequence 1 / 2 / 3 once
and hold, 7-14 loop sequence 0-7).

| Kind | No. | EoS | Ornament | Size (tiles) | Palette | Placed (EoS) |
|---|---|---|---|---|---|---|
| `SKY_OBJ_OUTLAW_BOARD_PANEL` | 76 | `g01p03a1` | `outlawpanelp` | 2 (20) | 6 (shared) | g01p03a (55, 22): m03a0502, m03a0506 |
| `SKY_OBJ_APPLE` | 77 | `p03p02a1` | `applep` | 1 (8) | 8 (shared) | t01p02a (51, 24): m03a0301, m03d0312 |
| `SKY_OBJ_TOTEM_POLE_3` | 78 | `t01p01a2` | `totempole3p` | 2 (32) | 0x129 `totempole3c` | t01p01a (81, 35), t01p02a (11, 35): enter.sse |
| `SKY_OBJ_TOTEM_POLE_4` | 79 | `t01p01a4` | `totempole4p` | 3 (40) | 0x129 (pole 3's) | t01p01a (77, 35), t01p02a (7, 35): enter.sse |
| `SKY_OBJ_DOJO_WARP` | 80 | `t01p04a1` | `dojowarpp` | 5 (72) | 0x12A `dojowarpc` | t01p04a (25, 20): enter.sse |
| `SKY_OBJ_BOARD_PANEL_BACK` | 81 | `v03p03a1` | `boardbackp` (`--rest-first`) | 3 (36) | 4 (shared) | v03p03a (18, 15): m03a0505 |
| `SKY_OBJ_DUGTRIO_HOLE` | 82 | `v03p03a2` | `dugtrioholep` | 2 (32) | 1 (shared) | v03p03a (19, 20): m03a0505 |
| `SKY_OBJ_TIME_GEAR` | 83 | `v03p06a1` | `timegearp` | 1 (16) | 0x12B `timegearc` | v03p06a (25, 14), v03p07a / v03p08a (19, 13-14): m03a1305-1307, m03a1313 |
| `SKY_OBJ_TIME_GEAR_GLOW` | 84 | `v03p06a2` | `timegearglowp` | 8 (120) | 0x12D `timegearglowc` | with the Time Gear |
| `SKY_OBJ_CRUMBLING_ROCK` | 85 | `v03p11a1` | `crumblingrockp` | 2 (32) | 0x12C `crumblingrockc` | v03p11a (18, 29): m03a1312 |

States and the scripts' calls:

| Object | States (Red `SELECT_ANIMATION`) | EoS |
|---|---|---|
| Outlaw board panel | 0 the job side (1), 1 flips to the outlaw side (4), 2 the outlaw side held (5), 3 flips back (6) | m03a0502: `SetAnimation(18)` + `WaitAnimation` flips it, `11` holds the outlaw side; m03a0506: `11`, then `20` + `WaitAnimation` flips it back, `9` rests |
| Apple | 0-3: EoS's four bounces (1 loops 0; 6 plays 3 once) | m03a0301 / m03d0312: slides to (42, 24.5), `SetAnimation(18)` + `WaitAnimation`, then `Destroy` |
| Board panel from behind | 0 at rest (EoS's first frame), 1 and 2 its two spins (4, 5) | m03a0505: `9` rests, `17` and `18` + `WaitAnimation` spin it (EoS sequences 0 and 1) |
| Time Gear, its glow | 0 (default; the palette cycles, below) | `SetAnimation(3)`: in EoS the pictures loop sequence 2 (palette rows 3, 2, 1, 0, 1, 2) |
| Totem poles, dojo warp, hole, crumbling rock | 0 (default, looping) | no `SetAnimation` |

The EoS column is read from the scenes (what the panel shows when the partner
says it flipped), not from a rule: by EoS's table values (18 and 20 are
0x1003 and 0x803, 11 is 0x1006) the panel's four sequences are not picked by
`low byte % 4`, so the scenes piece maps these calls by hand.

- **Palettes.** Treasure Town shows totem pole 2 (`t01p01a3`, chapter 1's
  `SKY_OBJ_TOTEM_POLE_2`, extend slot 0x126) beside poles 3 and 4, and a map
  has only two extend slots. So poles 3 and 4 share one extend palette made
  for both: `ornament EOS.nds GROUND/t01p01a2.wan totempole3 --merge-palette
  GROUND/t01p01a4.wan` (new option: 15 colours chosen from both WANs'
  colours, weighted by pixels; mean error 2.9 and 7.5, against 18 to 21 on
  either pole's own palette), then `GROUND/t01p01a4.wan totempole4
  --share-palette totempole3`. The dojo warp, the Time Gear and the crumbling
  rock keep their EoS colours (Red's shared palettes turned the warp's
  purple and the gear's blue wrong); no map shows more than two of the
  own-palette objects. **More than two at once fails**: in the test below,
  a batch that loaded a third and fourth extend palette while two were in
  use reset the game.
- `v03p06a1` / `v03p06a2` (the Time Gear and its glow) animate their
  palette: their four frames are one picture on WAN palette rows 0-3, and in
  EoS's scenes both loop sequence 2 in step, rows 3, 2, 1, 0, 1, 2, 12 frames
  each (a 72-frame pulse; measured in melonDS at m03a1305, an EoS patched to
  start EVENT_M03_10_13). The ornaments hold one frame, each on its own
  extend palette (gear 0x12B, glow 0x12D: `--own-palette`; the two are the
  only extend palettes on those maps), and `src/sky_actor_effect.c`
  (`TimeGear_Update`) writes the row of the moment into them every frame
  through the palette buffer, so fades still apply. The rows and the loop are
  in `src/data/sky_eos_effects.h` (`tools/make_sky_eos_effects.py`).
- **Not converted.** `v01p07b1` (the storm clouds, `SetAnimation(18)` in
  m03a1301 / 1303 / 1309 at V03P05C) is chapter 1's lightning, already
  played by `SKY_STORM_BOLT` ([`src/sky_storm.c`](../../src/sky_storm.c)).
  `t01p01a6` is placed only by D41P41A's s22p1401 (a special episode) and
  `v01p05b1` by no script (skytemple cannot read its WAN either): neither is
  in chapter 3. `p01p01a1` (the crossroads, P01P01A layer 7) shows from
  scenario [6, 3] and is placed from then (`SKY_OBJ_ASSEMBLY_SIGN`, the
  scene's sector 20); `g01p09a1` is on G01P09A, which chapter 3 does not visit.
  The `NULL` objects are trigger boxes (the town's signs: T01P01A (14, 22)
  "← Kangaskhan Storage / Kecleon Market" (enter19), (74, 22) "Crossroads →"
  (enter20); T01P02A (13, 22) and (51, 22)).

### Portraits

EoS's faces for the new Red species (`SKY_RED_SPECIES` in
[`tools/make_sky_gen4_portraits.py`](../../tools/make_sky_gen4_portraits.py),
`graphics/portraits_sky/<species>/`): Red's 13 emotions and the extra ones
(Dizzy 13, Sigh 16 and now **Stunned** 17, a word in `EXTRA_EMOTIONS` and in
`SKY_EXTRA_EMOTIONS` of `tools/convert_custom_portraits.py`, for Chatot).

| Species | EoS faces exported | Chapter 3 uses |
|---|---|---|
| Marill | Normal, Teary-Eyed, Joyous, Sigh | Normal, Joyous, Teary-Eyed, Sigh: all there |
| Azurill | Normal, Pained, Teary-Eyed, Joyous, Sigh | Normal, Joyous, Teary-Eyed, Sigh: all there |
| Drowzee | Normal, Happy, Sigh | Normal, Sigh: all there |
| Kecleon | Normal, Angry, Sad | Normal (both brothers): see below |
| Spinda | Normal, Worried, Shouting, Joyous, Surprised, Sigh | Normal, Joyous, Shouting, Sigh: all there |
| Kangaskhan | Normal, Happy | Normal, Happy: all there |
| Magnemite | Normal, Joyous, Surprised | — |
| Grovyle | Normal, Pained, Surprised, Sigh, Stunned | — |
| Magnezone, Bibarel (Gen 4, `graphics/portraits/`) | Normal, Surprised; Normal | Magnezone: Normal |
| Duskull, Marowak, Ursaring, Teddiursa, Vigoroth, Shuppet, Murkrow, Togepi, Politoed, Poochyena | Normal | Normal |
| Chatot | (chapter 2's) and Stunned | Normal, Happy, Pain, Angry, Joyous, Surprised, Sigh, Dizzy, Stunned: all there |
| Bidoof, Loudred, Wigglytuff and the rest of chapter 2's | (chapter 2's) | Bidoof Normal, Sad, Teary-Eyed, Sigh; Loudred Normal, Happy, Angry, Sigh; Wigglytuff Normal, Happy, **Special2** |

Faces only one species needs (`SKY_RED_EXTRA_FACES` in
`tools/make_sky_gen4_portraits.py`):

- **The purple Kecleon's face.** EoS's purple brother (md 384, kaomado 383)
  has one face, Normal. It is exported into the sky Kecleon pack's slot 6
  (`Crying.png`; EoS's green Kecleon has no Crying face), Red's own layout
  for its purple Kecleon. `GetSpecialPortraitFaceId` (`src/textbox.c`)
  shows slot 6 for `SKY_LIVES_KECLEON_PURPLE` whatever the emotion, and the
  TM shop opens it (`src/kecleon_bros1.c`). EoS has no "Oh?" face for either
  brother: the shop shows his Normal face where Red's shows one.
- **Wigglytuff's Special2** (EoS `FACE_SPECIAL2`, emotion 18) is
  `EMOTION_SPECIAL2`: `Special2.png`, `SKY_EXTRA_EMOTIONS` in
  `tools/convert_custom_portraits.py` and the importer's `FACES`. Chapter 3's free
  roam keeps only um0301's scenario-4 branch, which does not use it.

These two faces and the shop lines are not in the repository: generate them
from your own EoS ROM (they are gitignored), then build:

```bash
python3 tools/make_sky_gen4_portraits.py EOS.nds   # adds kecleon/Crying.png, wigglytuff/Special2.png
python3 tools/make_sky_shop_text.py EOS.nds        # writes src/data/locale/sky_shops_usa.h
make -j$(nproc)
```

Without them the build falls back as described above. (With `baserom.nds`
in the repository root the Makefile does all of this itself, at build time.)

### EoS's effect sprites at dinner (and the dimensional scream)

- **Dinner (c00a0601)**: the eaters' crumbs (EoS `EFFECT_EATING` 642,
  `EFFECT_EATING_SLOW` 643) and Wigglytuff's apple (`EFFECT_APPLE_ON_HEAD` 624)
  are EoS's own sprites: `tools/make_sky_eos_effects.py` reads them from
  `EFFECT/effect.bin` (overlay 10's effect table gives each
  effect's file and animation; the files are "type 2" WANs: each frame piece
  names its tiles, one image per 128-byte OBJ slot, checked against melonDS's
  OAM and VRAM) into `src/data/sky_eos_effects.h`. The header is committed
  (like the other converted EoS art), so a build without `baserom.nds` has
  the apple and crumbs too; with the ROM the build writes it again. Their
  palette (OBJ 15, the text layer's, which a map fade leaves alone) follows
  the map sprites' fade, so nothing shows on the black screen before the
  dinner fades in.
  `src/sky_actor_effect.c` loops them over their actors:
  `SKY_ACTOR_EFFECT effect=EATING dy=8` in an actor's script (EoS
  `SetEffect<actor>(EFFECT_EATING, 3)`). Every EoS call of the dinner is
  sector 0, so Wigglytuff stays and turns with the apple on its head.
  Without `baserom.nds` there are no effects. Check: `bluff_dinner_effects`.
- **The dimensional scream (c00a0701 / c00a1701)**: `src/sky_scream.c`
  (`SKY_SCREAM 1` / `2`), its sprites drawn by `tools/make_sky_scream_fx.py`
  to match melonDS captures of EoS's effects 621 / 635 frame by frame; the
  vision's violet is `SKY_VISION_TINT` (EoS `screen_FlushOut(.., 6, 0, 0,
  0)`); the vision told again (m03d0812 sector 0, group 49: `.., 8, ..`) is
  EoS's warm flashback tint, `SKY_VISION_TINT_WARM` (melonDS: G x0.72, B x0.47
  against D03P41A's own colours; it was a fade to black). Checks:
  `ch3_kecleon`, `ch3_vision`, `ch3_scream_pictures`.

### How it was checked

- Against EoS: for every actor, EoS's model (all ground groups) and the
  converted header, re-read, were compared group by group: the same number
  of groups, and in each group and direction the same frame count and
  durations (0 mismatches over 27 sprites, chapter 2's included). Sheets of
  groups 0, 7 and the ones the scripts use were compared side by side;
  objects with `ornament --check`.
- In mGBA: a throwaway build (`DEBUG_BOOT_EVENT=EVENT_DIVIDE`) showed the new
  actors on chapter 1's guild map instead of the storm, five at a time
  (Marill to the purple Kecleon, Bibarel to Duskull, Kangaskhan to Vigoroth,
  Shuppet to Poochyena, then Spinda with chapter 2's Bidoof, Dugtrio, Chatot
  and Loudred), then the objects in two batches. Each actor walked a square
  (east, south, west, north), stood and played the ids above (Drowzee's
  `SELECT_ANIMATION 53` slumps in the Hurt pose, Grovyle's 22 is the
  silhouette, the purple Kecleon is purple). The panel rested, flipped, held
  the outlaw side and flipped back; the apple bounced; the panel from behind
  rested and spun both ways; the poles showed EoS's colours on their shared
  palette; the warp, the gear (blue), its glow and the rock played.

## Maps and CGs (piece 1: done)

Same pipeline as chapter 2's ([SkyChapter2.md](SkyChapter2.md#maps-and-cgs-piece-1-done)):
`tools/convert_eos_ground_map.py`, registered under `#ifdef SKY_STORY` as in
[SkyDemake.md, EoS maps](SkyDemake.md#eos-maps). Every map renders
pixel-identical to skytemple's render of the EoS level (`--compare`, BPA
frame 0; the two cropped ones against the same crop) and was looked at in
the emulator over a 3x3 grid of camera views: every view equal to the
render, except where BPA tiles or palette animations had moved on (the
animated maps below). The regression check `sky_map_files` covers them.

### Ground maps

| Map id | Files | EoS level | What | Tiles | Animation | Collision |
|---|---|---|---|---|---|---|
| `MAP_SKY_TREASURE_TOWN_SQUARE` | `ET0101A` | t01p01a | Treasure Town's main square, the east half (EoS: "TOWN_RIGHT"): Duskull Bank, Electivire Link Shop, Chansey Day Care, Marowak Dojo; the crossroads to the east | 1749 (streamed, view 517) | river BPA (155 tiles x 4): frame 0 baked | EoS's |
| `MAP_SKY_TREASURE_TOWN_WEST` | `ET0102A` | t01p02a | the west half, over the river: Kecleon Market, Kangaskhan Storage, Xatu's building | 902 + 75 (VRAM) | river BPA kept | EoS's |
| `MAP_SKY_CROSSROADS` | `EP0101A` | p01p01a | the crossroads (Spinda's Café under construction, Chimecho's Assembly post) | 785 + 64 (VRAM) | BPA kept | EoS's |
| `MAP_SKY_BEACH_PATH` | `EP0102A` | p01p02a | the path from the crossroads down to the beach (`MAP_SKY_BEACH_DAY`) | 232 + 6 (VRAM) | BPA kept | EoS's |
| `MAP_SKY_GUILD_ENTRANCE_DAY` | `EG0101A` | g01p01a | Wigglytuff's Guild by day | 877 + 23 (VRAM) | torches (BPA) kept | EoS's |
| `MAP_SKY_MT_BRISTLE_ENTRANCE` | `ED0311A` | d03p11a | Mt. Bristle's foot | 1007 (VRAM) | none in EoS | none (EoS has none) |
| `MAP_SKY_MT_BRISTLE_PEAK` | `ED0341A` | d03p41a | the peak (one layer) | 533 (VRAM) | none in EoS | none |
| `MAP_SKY_BIDOOF_HOME` | `EP1501A` | p15p01a, chunks (0, 0) 19x12 | Bibarel's lodge, Bidoof's family (m03a1002's "Special Episode unlocked" picture) | 833 + 117 (VRAM) | water BPA kept | none |
| `MAP_SKY_DUGTRIO_TUNNEL` | `EV0303A` | v03p03a | behind the boards: Dugtrio's tunnel (m03a0505) | 459 (VRAM) | none | none |
| `MAP_SKY_STORM_CLOUDS` | `EV0305C` | v03p05c | storm clouds (m03a1301, 1303, 1309; one layer) | 978 (streamed, view 744) | none | none |
| `MAP_SKY_TIME_GEAR_FOREST` | `EV0306A` | v03p06a | a Time Gear in a forest (m03a1305, 1313) | 2070 (streamed, view 987) | none | none |
| `MAP_SKY_TIME_GEAR_LAKE` | `EV0307A` | v03p07a | a Time Gear at an underground lake (m03a1306) | 834 (VRAM) | palette 9 (32 frames of 8) kept | none |
| `MAP_SKY_TIME_GEAR_VOLCANO` | `EV0308A` | v03p08a | a Time Gear in a volcano (m03a1307) | 1021 (VRAM) | palettes 12, 13 kept | none |
| `MAP_SKY_TIME_FLOW` | `EV0309A` | v03p09a, chunks (1, 2) 11x8 | time flowing around a Time Gear (m03a1308) | 889 (VRAM) | palettes 0-8 (19 frames of 4) kept | none |
| `MAP_SKY_GROVYLE_RUN` | `EV0311A` | v03p11a | the dream: Grovyle running through the rain (m03a1310, 1312) | 1039 (streamed, view 803) | none | none |
| `MAP_SKY_GROVYLE_CLOSEUP` | `EV0312A` | v03p12a | the dream: Grovyle close up and as a silhouette, side by side (m03a1314) | 1195 (streamed, view 582) | none | none |

- **Which levels.** The chapter's scripts (`back_SetGround`, the
  coroutines' `supervision_ExecuteActingSub` levels) and the free roam's
  exits. The chapter-2 maps (g01p03a, g01p04a, g01p06b, g01p07c, ...) are
  reused. In chapter 3 EoS's free roam reaches t01p01a, t01p02a, p01p01a,
  p01p02a (and from there the beach, chapter 1's `MAP_SKY_BEACH_DAY`),
  g01p01a and the guild: the crossroads' east exit says "We can't take any
  detours" before scenario (4, 5) (`P01P01A/enter04`); the Dojo's door
  (t01p01a (59, 41)) only reads its notice before (6, 0)
  (`T01P01A/enter03`), so t01p03a / t01p04a (the Dojo inside, separate
  levels) are not converted; the shops have no inside levels (their keepers
  stand at the counters on the town map). t01p02a's west exit ("← Sharpedo
  Bluff") goes to `LEVEL_H01P99A` (`MAP_SKY_SHARPEDO_BLUFF`, gs181 group 13;
  the greenery covers its cave's mouth, table below). An object's
  position in EoS's enter.sse is its hitbox's top-left corner, the sky
  scene's its centre (the watering hole: (37, 15) 3x3 is x=38.5 y=17). g01p01a2 (g01p01a's second BMA) is not
  used by chapter 3.
- **s04p01a is not a map.** It is EoS's black level (26-byte BPC, three
  tiles) for voices in the dark (c00a0701, c00a1701, m03d0313, m03a0701);
  the translator already plays it as chapter 1's `MAP_SKY_STORM_SEA`, hidden
  (`tools/event_editor/eos_import.py`).
- **p15p01a** is the picture m03a1002 ends on: Bidoof, Bibarel and Bidoof's
  brother and sister in front of their lodge while "The Special Episode
  'Bidoof's Wish' has been unlocked!" shows (actors on the scene's layer 10,
  camera on performer 0 at (37, 22), `back_SetBackEffect(4)`). EoS's BMA is
  60x40 chunks with only the top-left 19x12 drawn; `--crop-chunks 0 0 19
  12` keeps that (456x288 px), which also keeps the collision scratch small.
  Whether the demake shows it (it has no special episodes) is the scenes
  piece's call.
- **v03p09a is cropped** to chunks x 1-11, y 2-9 (`--crop-chunks 1 2 11 8`,
  264x192 px): EoS's whole picture needs 1040 distinct tiles (VRAM has
  1023) and, streamed with flips baked, 1184 in one screen. The crop is the
  part m03a1308's camera shows (m0 (19.5, 17.5) becomes (16.5, 11.5) in the
  crop) and fits VRAM with 889 tiles, so its palette animation and flips
  stay. Its animated palettes (0-8) are the lower layer's, which the static
  upper layer (palette 9) covers: on the GBA the palette RAM animates but
  the picture does not move (seen in the emulator). EoS shows the level with
  `back_SetEffect(5, 0)` and `back_SetBackEffect(2)`, presumably blending
  the two layers; the scenes piece should check that in EoS and blend BG2
  over BG3 (BLDCNT) to match.
- **Animated water on streamed maps**: t01p01a's river and waterfall BPA
  (155 tiles x 4 frames) and h01p99a's sea (54 x 4 and 90 x 10) stream as
  stream BPAs (`ET0101A1`, `EH0199A1`), as EoS animates them. Checks:
  `town_river_animates`, `bluff_sea_animates`.
- **BG bank 13**: a map with 14 palettes (the square) has water there, which
  is also the bank of the Poké coin beside a portrait. On such a map that
  coin is drawn in the font's colours instead (`gSkyMapUsesCoinBank`).
- **Converter**: `--crop-chunks X Y W H` (new) keeps that rectangle of the
  EoS BMA (layers, collision) and pools only the tiles its chunks use.

### Station: gs181

`gMapScriptTable` points every chapter-3 map at **gs181** (Red's
Thunderwave Cave end, `src/data/ground/sky/ground_data_d02p02_station.h`,
which the sky build did not use; chapter 2 has gs180, the cave's entrance).
Its scenes are
[`events/sky/scenes/sky_d02p02_scenes.scene`](../../events/sky/scenes/sky_d02p02_scenes.scene):
for now one placeholder group (group 0, an `ENTER_CONTROL` station that
selects `MAP_SKY_TREASURE_TOWN_SQUARE`). The scenes piece replaces it.
`MAP_THUNDERWAVE_CAVE_END` itself keeps no script in the sky build.

### What each level's enter.sse places (for the sprites piece)

From `SCRIPT/<LEVEL>/enter.sse`; positions in tiles as the scene files write
them. Object names follow the ROM's object table (`OBJECT_<SPRITE>_<id>` in
the decompiled scripts); skytemple's SSA reader names some objects after
another table (`t01p01a4_193` for `v03p03a1_193`, `t01p04a1_196` for
`v03p06a1_196`, ...). `NULL_6` objects are invisible hitboxes (signs) with
the `enterNN.ssb` they run. Layer 99 holds the NPCs the station shows;
layers 1-5 are the player's entry points, 21+ and 41+ the special episodes'
(Bidoof's, Sunflora's).

| Level | Kind | Name | Position | Hitbox / dir | What |
|---|---|---|---|---|---|
| t01p01a | object | `t01p01a3_176` | (73, 36) | 2x1 | totem pole (chapter 1's `SKY_OBJ_TOTEM_POLE_2` sprite) |
| t01p01a | object | `t01p01a4_177` | (77, 36) | 2x1 | totem pole |
| t01p01a | object | `t01p01a2_175` | (81, 36) | 2x1 | totem pole |
| t01p01a | sign | `NULL_6` | (15, 23) | 3x1 | "All Your Item Needs Fulfilled! ← Kangaskhan Storage, Kecleon Market" (enter19) |
| t01p01a | sign | `NULL_6` | (75, 23) | 3x1 | "Crossroads →" (enter20) |
| t01p01a | NPC | `NPC_YOMAWARU` (Duskull) | (65, 21) | down, script 5 | Duskull Bank |
| t01p01a | NPC | `NPC_EREKIBURU` (Electivire) | (23, 21) | down, script 6 | Electivire Link Shop ("isn't around today" in m03a0107) |
| t01p01a | NPC | `NPC_RAKKII` (Chansey) | (34, 45) | down, script 7 | Chansey Day Care |
| t01p02a | object | `t01p01a3_176`, `t01p01a4_177`, `t01p01a2_175` | (3, 36), (7, 36), (11, 36) | 2x1 | the same three totem poles, at the bridge |
| t01p02a | sign | `NULL_6` | (14, 23) | 3x1 | "← Sharpedo Bluff" (enter16) |
| t01p02a | sign | `NULL_6` | (52, 23) | 3x1 | "Move Linking and Banking Services This Way → Electivire Link Shop, Duskull Bank" (enter17) |
| t01p02a | NPC | `NPC_KAKUREON1`, `NPC_KAKUREON2` (the Kecleon brothers) | (41, 21), (44, 21) | down, scripts 12, 11 | Kecleon Market |
| t01p02a | NPC | `NPC_GARUURA` (Kangaskhan) | (23, 21) | down, script 10 | Kangaskhan Storage |
| t01p02a | NPC | `NPC_NEITYIO` (Xatu) | (30, 44) | down, script 9 | Xatu's building |
| p01p01a | save | `NULL_6` | (37, 15) | 3x3 | the watering hole across from Spinda's Café: "Would you like to save your adventure?" (enter42, layer 11, always on); Continue comes back beside it (layer 25, `GROUND_ENTER_LINK` 6) |
| h01p99a | object | `h01p99d1_111` | (35, 19) | 2x1 | greenery over the cave's mouth (layer 10), with two blocking boxes beside it; there until the team moves in, in EoS's chapter 21: `SKY_OBJ_SHARPEDO_BOULDER` (93, own palette 0x134) |
| p01p01a | sign | `NULL_6` | (18, 19) | 5x1 | "↑ Wigglytuff's Guild, ← Treasure Town, Exploration →, ↓ Beach" (enter24) |
| p01p01a | object | `p01p01a1_122` | (39, 20) | 2x1 | the Assembly Post's sign in front of the watering hole (layers 7, 8, 13: later chapters); a `NULL_6` there runs enter27, "Assembly Post, ring bell". The demake places the sign from scenario (6, 3) as `SKY_OBJ_ASSEMBLY_SIGN` (scene sector 20; the ornament was generated as `cafestairs`), solid; A at it shows enter27's notice and question, plays se_Play(5123) with the WAN's 59-frame ring, and opens the Assembly (`SPECIAL_TEXT_TEAM_ASSEMBLY`, EoS m00p1001). The scene fades out to move the hero and partner to the post, Chimecho names both in her line, and after the menu fades out and back in with Chimecho gone, the camera back on the player, and free roam resumed at the post |
| p01p01a | sign | `NULL_6` | (22, 29) | 3x1 | Spinda's Café "Opening Soon!" (layer 10, enter41) |
| p01p01a | NPC | `UNIT_NPC1`-`4` | (48, 21), (44, 22), (45, 28), (34, 20) | scripts 20-23 | passers-by (layer 6, later chapters) |
| g01p01a | object | `t01p01a1_174`, `t01p01a3_176` | (18, 23), (42, 23) | 2x1 | the guild's totem poles (`SKY_OBJ_TOTEM_POLE_1` / `_2`) |

Exits (event triggers, layer 0): t01p01a (82, 21) 2x13 → p01p01a, (0, 21)
2x10 → t01p02a, (59, 41) 6x2 the Dojo's door; t01p02a (67, 21) 2x10 →
t01p01a, (0, 21) 2x13 → H01P99A (Sharpedo Bluff); p01p01a (22, 2) 10x2 →
g01p01a, (5, 54) 45x3 → p01p02a, (0, 18) 3x10 → t01p01a, (51, 17) 3x14
exploration (closed); p01p02a (0, 21) 3x20 → d01p11a (the beach), (17, 0)
20x4 → p01p01a; g01p01a (27, 17) 6x2 into the guild, (26, 49) 8x2 →
p01p01a. p01p02a, d03p11a and d03p41a place no objects or NPCs (d03p11a's
and d03p41a's enter.sse has only the `ENTER_CONTROL` trigger).

Objects the chapter's scenes place (their `.ssa`): `v03p03a1_193` (the
board's revolving panel, animations 9, 17, 18) and `v03p03a2_195`
(Dugtrio's hole) on v03p03a (m03a0505); `v01p07b1_191` (chapter 1's storm
cloud and lightning, animation 18) on v03p05c; `v03p06a1_196` (the Time
Gear) and `v03p06a2_200` (its glow), animation 3, on v03p06a (26, 15),
v03p07a (20, 13) and v03p08a (20, 15); `v03p11a1_204` on v03p11a
(m03a1312); `g01p03a1_100` on g01p03a (m03a0502, m03a0506: animation 11);
`p03p02a1_128` on t01p02a (m03a0301, m03d0312). Actors there: Dugtrio,
Swellow, Wurmple (v03p03a); Grovyle (`NPC_JUPUTORU`, v03p06a, v03p11a);
Bidoof, Bibarel and Bidoof's brother and sister (p15p01a, m03a1002 layer 10).

### Story CGs and the v03 levels

| EoS level | How EoS shows it | Demake | Why |
|---|---|---|---|
| v03p01a | top screen (`back2_SetGround`), m03a0102 / m03a0502 / m03a0506 | CG `OUTLAW_BOARD` (20) | a still picture |
| v03p02a | top screen, m03a0502 / m03a0506 | CG `OUTLAW_BOARD_FLIPPED` (21) | a still picture |
| v03p04a | top screen, m03a0506 | CG `DROWZEE_POSTER` (22) | a still picture |
| v03p03a | main screen, m03a0505 | map `MAP_SKY_DUGTRIO_TUNNEL` | Dugtrio walks in and out, Swellow and Wurmple react, the panel object turns |
| v03p05c | main screen, m03a1301 / 1303 / 1309 | map `MAP_SKY_STORM_CLOUDS` | the lightning object and EoS's heavy rain over it |
| v03p06a | main screen, m03a1305 / 1313 | map `MAP_SKY_TIME_GEAR_FOREST` | the Time Gear objects; Grovyle walks up and takes it (1313) |
| v03p07a | main screen, m03a1306 | map `MAP_SKY_TIME_GEAR_LAKE` | the Time Gear objects; palette animation |
| v03p08a | main screen, m03a1307 | map `MAP_SKY_TIME_GEAR_VOLCANO` | the Time Gear objects; palette animation |
| v03p09a | main screen, m03a1308 | map `MAP_SKY_TIME_FLOW` (cropped) | palette animation (with EoS's layer effect, above) |
| v03p11a | main screen, m03a1310 / 1312 | map `MAP_SKY_GROVYLE_RUN` | Grovyle runs; `back_SetBackScrollSpeed(-12, 0)` scrolls the background; rain, in front of Grovyle as EoS's (`AddSpriteOnTop`) |
| v03p12a | main screen, m03a1314 | map `MAP_SKY_GROVYLE_CLOSEUP` | the camera cuts between the two halves (marks m0-m6 at x 21 and 60) with white flashes |

v03p06b and v03p13a are not used by chapter 3. The CGs are cropped at
EoS's camera2 marks (all (19.5, 16.5): 240x160 around (156, 132)) by
[`tools/make_sky_cutaways.py`](../../tools/make_sky_cutaways.py) and were
looked at in the emulator (`SKY_CUTAWAY`): each pixel-identical to its PNG.

**Heap.** A CG is decompressed into one heap buffer (0x1000 + 64 bytes a
tile) while the ground map stays loaded. EoS shows these three over g01p03a
(`MAP_SKY_GUILD_B1F`: 107.5 KB of the 144 KB heap in use, no actors
counted); Treasure Town's square uses 108.6 KB. A 600-tile picture (42 KB)
does not fit there and the game resets (seen in the emulator over the
square; `EXPLORATION_KIT`, 528 tiles, just fits). So these three keep to
480 tiles (34 KB): `make_sky_cutaways.py` reduces them (`reduce_tiles`:
the closest tiles in RGB, flips allowed, merge first) and writes the
reduced picture as the PNG, so the PNG is what the GBA shows. Over the
square they come up and the map comes back. Heap in use per map, measured
on the test ROM: guild B1F 107.5 KB, B2F 106.4 KB, the square 108.6 KB, Mt.
Bristle's peak 113 KB (its 87x81-tile collision scratch), the other
chapter-3 maps 93-105 KB. A CG over a busy streamed map needs that room
(actors' memory comes on top).

## Mt. Bristle

EoS dungeons 4 (Mt. Bristle, nine floors) and 5 (Mt. Bristle Peak, one
fixed floor with Drowzee), both played by Red's **Mt. Steel** slot
(`DUNGEON_MT_STEEL` = 2, Red's own chapter-3 dungeon, `RESCUE_DUNGEON_MT_STEEL`):

| EoS | Red script dungeon | `DUNGEON_ENTER` | Run |
|---|---|---|---|
| Mt. Bristle (4), `main_EnterDungeon(4, 0)` | `SCRIPT_DUNGEON_MT_STEEL` | 2 | floors 1F-9F, stairs up |
| Mt. Bristle Peak (5), `main_EnterDungeon(5, 30)` | `SCRIPT_DUNGEON_3` | 3 | floor 1: the boss room |

Red's chapter 3 uses the same pair: Mt. Steel's run, then `SCRIPT_DUNGEON_3`
(Red's second Mt. Steel entry, also handled by `GETOUT_M01E02B`). In Red that
entry has `unk11` FALSE: it runs no dungeon and only "wins", to chain the
after-boss script; the sky build sets it TRUE so it is a real run
([`src/code_80A26CC.c`](../../src/code_80A26CC.c)). Red's `SCENARIO_MAIN` for
Mt. Steel is 4, as EoS's chapter 3 (`scn[4, x]`). The dungeon tells the two
runs apart by `DUNGEON_ENTER` (ground_main sets it to the script dungeon
before the dungeon starts): `SkyStory_IsMtBristlePeakRun` in
[`src/sky_story.c`](../../src/sky_story.c).

### What EoS has

Read from the EoS ROM (`BALANCE/mappa_s.bin` through the arm9 dungeon list:
dungeon 4 is mappa list 3, floors 0-8, dungeon 5 its floor 9;
`BALANCE/fixed.bin` floor 2; overlay 29's fixed-room entity tables, overlay
10's monster spawn stats and fixed-floor properties; `BALANCE/item_p.bin`,
`BALANCE/waza_p.bin`; overlay 10's tileset properties and music list; arm9's
dungeon restrictions):

| Floor | Layout (Red's `LAYOUT_*`) | Rooms | Enemies | Items | Wild Pokémon (level, weight) |
|---|---|---|---|---|---|
| 1F | 1 SMALL | 7 | 5 | 3 | Machop L6, Geodude L6, Doduo L7, Spinarak L7 (18% each), Starly L8 27% |
| 2F | 11 MEDIUM | 6 | 5 | 3 | as 1F |
| 3F | 11 MEDIUM | 7 | 5 | 4 | as 1F |
| 4F | 11 MEDIUM | 7 | 5 | 4 | Nidorina L5, Nidorino L5, Machop L6, Geodude L6, Doduo L7, Spinarak L7 (13% each), Starly L8 20% |
| 5F | 11 MEDIUM, dead ends | 8 | 6 | 4 | as 4F; guaranteed **Big Apple** |
| 6F | 0 LARGE, dead ends | 9 | 6 | 4 | each a level up: Nidorina L6, Nidorino L6, Machop L7, Geodude L7, Doduo L8, Spinarak L8, Starly L9 |
| 7F | 11 MEDIUM, dead ends | 10 | 6 | 4 | as 6F |
| 8F | 1 SMALL, dead ends | 11 | 6 | 4 | as 6F |
| 9F | 11 MEDIUM, dead ends | 12 | 6 | 4 | as 6F |

Every floor: connectivity 20 (25 on 5F and 8F), extra hallways 6-15, no
water, trap density 3 (only Wonder Tiles), no darkness, clear weather, no
Kecleon shop or Monster House (Kecleon L48/L49 listed with weight 0), coins
up to 75, EoS tileset 3 (Rock camouflage, Nature Power: Rock Slide), music 3
(`BGM_MT_BRISTLE`). Restrictions: stairs **up**, recruiting allowed, 4 party
members, 48 items, 1000-turn limit. Floor items (per category): Stick 7%;
Geo Pebble 14%; Heal Seed, Oran Berry, Reviver Seed, X-Eye Seed, Pecha and
Cheri Berries (Rawst Berry from 5F), Sleep, Warp, Blast and Stun Seeds, Max
Elixir, Gen 4 seeds and EoS's look-alike items 34%; Apple and four Gummis
14%; Poké 21%; Orbs 10% (Switcher, Blowback, Warp, Transfer, Luminous,
Decoy, Slumber, Totter, Escape, Drought, Rollcall, Hurl, Spurn, All-Hit,
Foe-Seal; fewer kinds from 5F). The wild Pokémon's moves at those levels
(EoS learnsets) are all Red moves.

**The peak** (dungeon 5): EoS fixed floor 2, 24×22, Drowzee alone (fixed-room
entity 73, facing down, two tiles above the gap between the hero and the
partner). **No Azurill in the dungeon**: Azurill is only on the ground map
D03P41A (m03a0801, m03a1001). Drowzee's spawn stats (overlay 10's table,
entry 3): **L12, 100 HP, Attack / Sp. Atk 30 / 30, Defense / Sp. Def 20 / 20,
0 EXP**; moves from its EoS learnset at L12: **Hypnosis, Pound, Disable (L7),
Confusion (L9)**. The floor's own spawn list has Drowzee L50 (EoS spawns the
room's bosses with their spawn stats instead). Floor background: EoS tileset
171 (`dungeon_bg1`, palette 10 static). Music: the fixed floor's track 127
(`BGM_BOSS_BATTLE`); m03a0801 plays In the Depths of the Pit before the fight.
Fixed-floor properties: moves on, orbs off, the floor ends when its enemies
are defeated. Restrictions: stairs up, no recruiting.

### On the GBA

- [`tools/make_sky_dungeon_floors.py`](../../tools/make_sky_dungeon_floors.py)
  `EOS.nds 4 sMtBristle` writes
  [`src/data/sky_mt_bristle_floors.h`](../../src/data/sky_mt_bristle_floors.h),
  `EOS.nds 5 sMtBristlePeak --boss-codes 16` writes
  [`src/data/sky_mt_bristle_peak_floors.h`](../../src/data/sky_mt_bristle_peak_floors.h).
  The tool now also strips EoS's text markup from item names (the orbs'
  `[M:I1]`), labels floors 1F or B1F by EoS's stairs direction, and writes a
  **fixed floor**: the room in Red's `fixedmap` encoding (EoS floor → 60, wall
  → 2, leader spawn → 22, partner spawn → 23, the EoS entities → the Red room
  codes `--boss-codes` gives; Red's other team slots 24-27 and the player
  spawn 4 go below the leader as in Red's rooms), the bosses' spawn stats
  (`SkyBoss`) and a spawn list at the bosses' levels. `EOS.nds 2
  sBeachCavePit --boss-codes 18,19` gives chapter 1's hand-written Pit room
  byte for byte, and `EOS.nds 3 sDrenchedBluff` still gives the bluff's header
  unchanged. EoS item category 9 is Red's `CATEGORY_ORBS` (same id).
- `SkyStory_ApplyFloorOverrides` / `SkyStory_ApplyFloorItemOverrides` are now
  generic over the EoS dungeons (`struct SkyDungeon` in `sky_story.c`:
  Drenched Bluff, Mt. Bristle, the peak): floor properties (tileset, Red's
  music byte kept, money cap byte × 5 / 40), traps, spawns, floor items,
  guaranteed items (5F's Big Apple). `GetDungeonFloorCount(DUNGEON_MT_STEEL)`
  is 10 on Mt. Bristle's run (9F's stairs clear it) and 2 on the peak's. Red
  data floor under them: Mt. Bristle 1F-8F read Mt. Steel's, 9F reads 8F's;
  the peak reads Mt. Steel 9F's (Skarmory's floor).
- Name "Mt. Bristle" (`gDungeonNames` in `strings.c`, `ground_place.c`). The
  peak run has the same name in menus and "1F" on the HUD, and no floor
  banner (`ShouldShowDungeonBanner`: EoS shows the peak's banner at the start
  of m03a0801 on the ground; the fight comes in from the white).
- Music: `MUS_SKY_MT_BRISTLE` (950, the Sky Jukebox's converted
  `BGM_MT_BRISTLE`) on every floor; the peak starts In the Depths of the Pit
  (64); the cutscene switches to Boss Battle! (63) behind the white.
- Tilesets: EoS `dungeon.bin` #3 by `tools/convert_eos_dungeon_tileset.py
  EOS.nds 3 sMtBristle`
  ([`src/data/sky_mt_bristle_tileset.h`](../../src/data/sky_mt_bristle_tileset.h),
  381 tiles) on Red tileset id **0x27** (`SKY_MT_BRISTLE_TILESET`: Red's own
  Mt. Steel id; no water or lava, Rock camouflage, Nature Power: Rock Slide,
  as EoS's 3); the peak's `dungeon_bg1` by `... EOS.nds bg1 sMtBristlePeak`
  ([`src/data/sky_mt_bristle_peak_tileset.h`](../../src/data/sky_mt_bristle_peak_tileset.h),
  533 tiles, so Red's grid tiles move after them as for the Pit) on the
  pre-drawn background id **0x42** (`SKY_MT_BRISTLE_PEAK_TILESET`: Rock, Rock
  Slide, as EoS's 171); both loaded by `SkyStory_LoadDungeonTileset`
  ([`src/sky_dungeon_tileset.c`](../../src/sky_dungeon_tileset.c)). The
  converter now gives an unanimated slot of palettes 10-11 its static `dpl`
  colour when the chunks use that palette (Red reads palettes 10-11 only from
  the animation data, and the peak's floor is drawn in a static palette 10);
  the other tilesets convert unchanged. Red's pre-drawn backgrounds are 24×24
  tiles and the peak's room (24×22 at (5, 5)) reaches x 28 and y 26:
  `SkyStory_BackgroundChunk` repeats EoS's edge there (every 3 columns, every
  2 rows), as EoS's 32×32 background does.
- The boss room: the peak plays in Red's Skarmory room
  (`FIXED_ROOM_MT_STEEL_SKARMORY`), patched with EoS's floor by
  `SkyStory_PatchFixedMap` as the Pit patches the Team Meanies room. Drowzee
  spawns from Skarmory's slot (room code 16, `BEHAVIOR_SKARMORY`;
  `SkyStory_RemapFixedRoomSpecies`) at L12, and
  `SkyStory_ApplyFixedRoomBossStats` gives it the spawn stats above (Attack /
  Sp. Atk and Defense / Sp. Def apart) and `bossFlag` (no EXP while
  `gSkyBossExp` is off; not recruitable). Enemy density, shop and Monster
  House are 0, so Drowzee is alone, as in EoS. Its moves are EoS's (the sky
  build's EoS learnsets): Hypnosis, Pound, Disable, Confusion, all Red moves
  with Red's effects.
- The cutscene `CUTSCENE_MT_BRISTLE_PEAK`
  ([`src/dungeon_cutscene_mt_bristle.c`](../../src/dungeon_cutscene_mt_bristle.c),
  chosen before Red's Skarmory cutscene): the team on its room slots facing
  Drowzee, Drowzee facing them, the camera between; In the Depths of the Pit;
  **Drowzee's closing speech** (m03a0801's last two boxes, "This should be a
  laugh. Let's see if you can take me down." / "Show me what you've got!";
  on the re-fight m03a0901's last three, "You foolish pests..." / "You seem
  to hunger for punishment..." / "C'mon! Whenever you want!"); then EoS's
  **boss battle transition** (chapter 1's
  [`src/sky_boss_wipe.c`](../../src/sky_boss_wipe.c): bgm stop, two flashes,
  the streaks, the white-out, Boss Battle! and the fade-in, as Beach Cave
  Pit's `PitBossWipe`). The re-fight is told by Red's Mt. Steel cutscene
  flags: `CUTSCENE_FLAG_MT_STEEL_REACHED` is set on the first arrival,
  `CUTSCENE_FLAG_MT_STEEL_COMPLETE` when Drowzee falls.
- Drowzee down (`SkyStory_HandleMtBristlePeakBossFaint`) ends the dungeon as
  won (EoS: the floor ends when its enemies are defeated). As in Red's story
  dungeons, the partner fainting loses it.

**Approximated:** X-Eye Seed spawns as a Totter Seed (no hallucination in
Red); EoS items Red does not have are left out and their category's other
items scaled back to 100%: Dropeye Seed (no map-blind status), Reviser, Slip
and Via Seeds, Mix Elixir, Oren Berry, Dough Seed, Spurn, All-Hit and
Foe-Seal Orbs; shop, Monster House and buried item lists stay Red's (EoS's
chances and density are 0); a guaranteed item replaces a random one; the
coin cap is 80, not 75; party size stays Red's 3 (EoS 4); Red has no enemy
IQ per floor. At the peak: orbs stay usable (EoS's fixed floor disables
them); "1F" on the HUD and "Mt. Bristle" in menus (not "Mt. Bristle Peak");
Red's first-floor hint box ("Head for the destination while attacking
foes...") shows before the cutscene; Red's enemy AI picks Drowzee's moves by
their weights (Pound 25, Hypnosis 15, Disable 15, Confusion 10, plus the
regular attack), not EoS's AI, so the seeded test fight shows Pound and
regular attacks. The scene split (the ground scene stops before Drowzee's
closing speech, which plays in the dungeon) adds a load between the two.
EoS's data was read from the ROM; the fight was not compared in DeSmuME.

### The end of Mt. Bristle: hook for the scenes

EoS: after 9F, `GETOUT_SCENARIO_DUNGEON` → EVENT_M03_08: **m03a0801** at
D03P41A when `$SCENARIO_MAIN` is scn[4, 5] (Azurill and Drowzee; it sets
scn[4, 6] and shows `back_SetDungeonBanner(5, 0)`), or **m03a0901** (the
re-fight) at scn[4, 6]; each ends with Drowzee's closing speech, `bgm_Stop`,
two white flashes, `CallCommon(CORO_BOSS_WIPE_FUNC)` and
`main_EnterDungeon(5, 30)`.

GBA: clearing Mt. Bristle returns `STARTMODE_DUNGEON_WON`; ground_main marks
`DUNGEON_CLEAR_LIST[2]`, loads `mapID2` of
`sScriptDungeonData[SCRIPT_DUNGEON_MT_STEEL]` (Red's `MAP_TEAM_BASE_INSIDE`)
and runs `GETOUT_M01E02B`, which the sky build replaces
([`ground_event_data.h`](../../src/data/ground/ground_event_data.h); Red's
also set `SCENARIO_MAIN` (4,7) / (4,8) by itself): `DUNGEON_ENTER` 2,
`SCENARIO_MAIN` 4, won → **`EVENT_M01E02B_L005` = `SKY_MT_BRISTLE_CLEARED_EVENT`**
(`s_script_SKY_MT_BRISTLE_CLEARED`). It plays m03a0801 / m03a0901 on the D03P41A map (by `SCENARIO_MAIN`: (4, 5)
the first fight, (4, 6) the re-fight), **stopping before Drowzee's closing
speech** (the peak's cutscene plays it, then the transition), setting
scn[4, 6], then `NEXT_DUNGEON(..., SCRIPT_DUNGEON_3)`. The return maps
(`mapID2` cleared, `mapID3` fainted) can be set under `SKY_STORY`.

### The peak won: hook for the scenes

EoS: Drowzee defeated → EVENT_M03_10_13: **m03a1001** (D03P41A: Azurill
saved; scn[4, 7]), m03a1002 (D03P11A, Officer Magnezone), m03a1201/1203,
c00a0501/0601, m03a1301-1314.

GBA: the peak run ends won; `GETOUT_M01E02B` with `DUNGEON_ENTER` 3,
`SCENARIO_MAIN` 4, won → **`EVENT_M01E02B_L008` = `SKY_MT_BRISTLE_PEAK_CLEARED_EVENT`**
(`s_script_SKY_MT_BRISTLE_PEAK_CLEARED`: `SET_RESCUE_CONQUERED(RESCUE_DUNGEON_MT_STEEL)`,
EVENT_M03_10_13's scenes, then the demo end; [What plays](#what-plays)).

### Fainting: hook for the flow

EoS: fainting (or leaving) in Mt. Bristle or at the peak → EVENT_M03_07A
(m03a0701 at g01p03a, "That didn't end well...", m03a0702 at g01p04a), then
EVENT_M03_07B (back to Mt. Bristle; the peak is then the re-fight).

GBA: a lost run returns `STARTMODE_DUNGEON_LOST` (Red removes the money, each
bag item with a 50% chance and the held items) and loads `mapID3`;
`GETOUT_M01E02B` sends **any result but won**, in either run (fainted, or
`STARTMODE_10`, left early, which EoS also counts as a failure), to
**`EVENT_M01E02B_L006` = `SKY_MT_BRISTLE_FAINTED_EVENT`**
(`s_script_SKY_MT_BRISTLE_FAINTED`: m03a0701, c00a0201, free roam in the crew
room; [What plays](#what-plays)); another
`SCENARIO_MAIN` goes to `EVENT_DIVIDE`. Seen working: a level-1 team falls
to Drowzee and the fainted event runs (the `peak` test ROM).

### Debug boot

```bash
make DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_DEBUG_EVENT DEBUG_BOOT_LEVEL=15 [DEBUG_BOOT_SEED=7]
make DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_PEAK_DEBUG_EVENT [DEBUG_BOOT_LEVEL=15]
```

`SKY_MT_BRISTLE_DEBUG_EVENT` (`EVENT_M01E02B_L001`'s slot) sets scn[4, 5]
(m03a0601) and enters Mt. Bristle; its cleared event then enters the
peak. `SKY_MT_BRISTLE_PEAK_DEBUG_EVENT` (`EVENT_M01E02B_L002`) sets scn[4, 6]
and enters the peak fight. A level-12 team walks the nine floors but loses to
Drowzee when the partner falls; the `bristle` test ROM uses level 15.
`DEBUG_BOOT_FLOOR=n` applies to every run, the peak's too, so it only suits
a boot that stops in Mt. Bristle.

### Tests

`scripts/cloud/sky_regression.sh --rom bristle --rom peak` (checks in
[`scripts/cloud/sky_regression/checks/bristle.py`](../../scripts/cloud/sky_regression/checks/bristle.py),
expectations read from the generated headers): the `bristle` ROM (seed 7,
level 15) walks 1F-9F, the placeholder enters the peak and the team beats
Drowzee (about 21,400 frames, 30 s); the `peak` ROM (level 1) loses the fight
(3,700 frames, 4 s). See [SkyDemake.md, "Testing"](SkyDemake.md#testing).
