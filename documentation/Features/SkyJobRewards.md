# Sky demake: Job rewards

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Job rewards

Back from a dungeon with jobs done, EoS plays `SCRIPT/G01P03A/request.ssb` at
the guild's B1F before the day goes on: each client thanks the team and pays
the reward (`message_Menu(MENU_JOB_REWARD_TEXT)`, with the job-clear music),
and Officer Magnezone, flanked by two Magnemite with the outlaw behind him,
pays an outlaw's bounty at the Outlaw Notice Board.

- **Where it runs**: `SKY_DAY_END_EVENT` starts with `SKY_JOB_REWARD_ROWS`
  (`src/data/ground/sky/sky_ch4_events.h`): SCENARIO_SELECT (56, 0), then gs181's
  group `SKY_JOB_REWARD_GROUP` (70, `events/sky/scenes/sky_d02p02_scenes.scene`)
  once per job until `SPECIAL_TEXT_UNK_22` finds none (Red's Pelipper Post
  Office loop, EVENT_R00E01A_L001). Every job dungeon's exit (Beach Cave,
  Drenched Bluff, Mt. Bristle, Waterfall Cave, Apple Woods) ends in
  `SKY_DAY_END_EVENT`; a day ended by the sentry duty has no job done and
  shows nothing.
- **The scene** (EoS's SSA layers): sector 1 the client (lives kind 30) at the
  Job Bulletin Board, sector 3 the client and the target (kind 31), sector 4
  Magnezone, the Magnemite and the outlaw (kind 31); the team in front. Kinds
  30 / 31 read the job's species from SCENARIO_SELECT's slot
  (`src/ground_lives.c`).
- **The text** (`src/textbox.c` sky `SPECIAL_TEXT_UNK_22` / `_23`,
  `src/thank_you_messages.c`, `src/mission_reward.c`): Red's thank-you and
  reward screens with EoS's lines (`MESSAGE/text_e.str` 609-619, 622, 647,
  649, 660, 662, 672, 673). An outlaw's reward comes from Magnezone (his name and
  face). EoS's jobs pay ten times Red's Poké (`sub_803C21C`, so the boards show
  the same amount); the guild keeps nine tenths until the team graduates, so
  the team gets "the team's share" (`SKY_TEAM_SHARE`), Red's amount. No Friend Area rewards.
  The job was counted (`CLEAR_COUNT`) when it was done in the dungeon, so the
  reward does not count it again. The jobs leave the Job List afterwards.
- **Who can be a client, a target or an outlaw**: only species whose sprite
  the sky build links (`SkyJobSpeciesHasSprite`, `src/code_80958E8.c`), so no
  job shows the Decoy doll in the dungeon or at the rewards.
- **Job runs' exits**: from the crossroads, once a dungeon is open and the
  story is past (3, 3), a run is a job run (`DUNGEON_ENTER` 81,
  `sub_80A2750`). Beach Cave's and Drenched Bluff's exits
  (`GETOUT_M01E01A` / `02A`) take `GETOUT_JOB_RUN_LABEL`, the sky path, instead
  of Red's `GETOUT_R00E01A`, whose Pelipper Post Office scene the sky build
  does not have (the screen stayed black).
- **Test**: `make DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT` (two jobs done in
  Drenched Bluff by `SKY_DEBUG_JOBS_DONE`, special process 0x85); the
  `jobreward` ROM's `job_rewards` check.

## Which jobs the boards post

As in EoS, a dungeon takes jobs once the story has cleared it
(`SkyStory_JobDungeons`, `src/sky_story.c`), and each floor has EoS's job rank
(`src/data/sky_mission_ranks.h`, from `tools/make_sky_mission_ranks.py`), so
rank, reward and outlaw level follow the story rather than Red's slot.

| Story past | Added to the boards |
|---|---|
| start | Beach Cave, Drenched Bluff |
| (4, 6) | Mt. Bristle |
| (6, 6) | Waterfall Cave |
| (8, 2) | Apple Woods |
| (13, 0) | Craggy Coast, Mt. Horn, Foggy Forest, Steam Cave, Upper Steam Cave |
| (13, 9) | Amp Plains, Far Amp Plains |
| (14, 5) | Northern Desert |
| (15, 3) | Quicksand Cave, Quicksand Pit |
| (16, 1) | Crystal Cave |
| (16, 3) | Crystal Crossing |

The crossroads reaches every one; those after (13, 0) that are not on its first
list are under "Farther places...".

Not posted: EoS's side paths (Side, Rock and Forest Path), whose floors all
have rank 1 in its table; the fixed boss floors; and the dungeons after
chapter 12, which the crossroads cannot return to in this demake.
