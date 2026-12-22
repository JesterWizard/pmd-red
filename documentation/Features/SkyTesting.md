# Sky demake: Testing

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Testing

### Regression suite

```bash
scripts/cloud/preflight.sh                   # <1 s warm: tools + ROM, no sudo
scripts/cloud/sky_regression.sh               # everything: about 10-15 minutes
scripts/cloud/sky_regression.sh --changed     # only what the diff can affect
scripts/cloud/sky_regression.sh --no-vanilla  # skip the vanilla sha1 rebuild (about 10-15 minutes)
scripts/cloud/sky_regression.sh --no-build -k portrait -k music   # rerun checks on built ROMs
scripts/cloud/sky_regression.sh --list        # the checks, their ROM and what they test
```

It checks that what has been fixed stays fixed. Each check prints
`PASS` / `FAIL` with the measured values. A failing frame check saves the
frame it failed on as a PNG under `$PMD_RED_ARTIFACTS/sky_tests/shots/`, and the PNG's
path is printed. The script exits 1 when a check fails. It builds the tools
(`make -C scripts/cloud`), then:

1. `vanilla_sha1`: `make STORY=vanilla` must give the same ROM as a build of
   the commit where the branch left `origin/master` (or `VANILLA_BASE`), so a
   sky change that leaks into Red's story fails. Then the sky build is
   restored. The base is built in a temporary worktree (about 3 minutes and
   1.5 GB, cached per commit in `build/vanilla_base/`). A change meant to alter
   the vanilla ROM fails this once, until it is in master; `--no-vanilla`
   skips it. No sha1 is stored: it depends on the toolchain.
2. It builds the test ROMs. All `DEBUG_BOOT_*` rows play the single
   `debugboot` ROM (`DEBUG_BOOT_RUNTIME=1`, `include/debug_boot.h`): the
   harness writes the Build column's event / floor / seed / level / scenario
   into `gDebugBootConfig` before New Game. Only the runs whose code changes
   (`treasure`, `jobtreasure`, `items`) get a ROM of their own; the plain
   build goes last, so `pmd_red.gba` is the normal ROM again afterwards. Build
   logs are in `build/sky_tests/logs/`.
3. It plays each run once, headless and in parallel. Every check on that run
   watches the same run. Focused reruns can start from a savestate in
   `build/sky_tests/states/<rom>-<hash>/` (the `objectives` run saves Beach
   Cave B1F): `--no-build --rom objectives -k mission_objectives` then takes
   seconds instead of replaying chapter 1.

For the inner loop use `scripts/cloud/preflight.sh`,
`scripts/cloud/sky_regression.sh --changed` and `scripts/cloud/sky_repro.py`
(see `documentation/cloud_sessions.md`, "Fast loop"). `--changed` maps the
diff to the runs it can affect; the full matrix is the pre-push gate.

| ROM | Build | Driver (`drivers.py`) | Frames |
|---|---|---|---|
| `divide` | `debugboot`, `EVENT_DIVIDE` | the story presses (A every 60 frames) from the storm to Beach Cave B1F; once the leader waits for input, open and close the main menu, then mash A | 21000 |
| `objectives` | `debugboot`, `EVENT_DIVIDE` | from Beach Cave B1F (a savestate is saved and reused), open the main menu, Others and Mission objectives (the check takes a job first), back out, mash A | 21000 |
| `pit` | `debugboot`, `EVENT_DIVIDE`, floor 5 | the story to the Pit; when Boss Battle! starts, tap R (rotate mode), B, mash A | 21000 |
| `after` | `DEBUG_BOOT_EVENT=EVENT_M01E01A_L003` | the story presses through m01a0701 and m01a0702; A at the save prompt (Save); reset, Continue; the story presses into chapter 2 | 15000 |
| `perf` | `DEBUG_BOOT_EVENT=EVENT_DIVIDE DEBUG_BOOT_SEED=7` | the story to Beach Cave B1F (always the same floor); stand 120 frames, walk 60 tiles towards the farthest tile, dash 60 tiles (B held), with CPU load measured | ~22500 |
| `bluff` | `DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT DEBUG_BOOT_SEED=7 DEBUG_BOOT_LEVEL=8` | boot into Drenched Bluff B1F; on each floor walk to the stairs (a Pokémon in the way is attacked, a hint box gets A) and take them; after B6F the story presses through chapter 2's end into chapter 3's card and morning (Save) to free roam in the crew room; reset, Continue | ~26700 |
| `jobreward` | `DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT` | the story presses (A every 60 frames): as if back from a job run in Drenched Bluff with two jobs done (an outlaw, a rescue), the rewards at the guild's B1F, then the day's end to dinner | ~3300 |
| `bristle` | `DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_DEBUG_EVENT DEBUG_BOOT_SEED=7 DEBUG_BOOT_LEVEL=15` | as `bluff` through Mt. Bristle 1F-9F; the cleared placeholder enters the peak: the story presses through the cutscene, then walk to Drowzee and attack (a floor without stairs: the nearest wild Pokémon) until the dungeon ends; then chapter 3's story presses (`ch3_story`) through EVENT_M03_10_13 to the demo end (Save); reset, Continue | ~50300 |
| `peak` | `DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_PEAK_DEBUG_EVENT DEBUG_BOOT_SEED=7` | the peak fight from its debug boot with a level-1 team, as `bristle`'s peak (the team faints); `ch3_story` through the faint path to free roam (the morning's save), reset, Continue, out of the crew room: the address and m03a0702 to free roam on B2F | ~8100 |
| `ch3` | `DEBUG_BOOT_EVENT=SKY_CH3_START` | chapter 3 from its card (`ch3_story`: A 20 frames into each box and menu, the save prompts: Save; A every 60 frames out of free roam; free roam = no map script, no box, the hero's flags 0x1D); after the morning's save reset, Continue; walks by the hero's tile (`gGroundLives`): out of the crew room, up off B2F's address spot, the square's east edge, west to the Kecleon brothers (A, then B out of the shop), back into the square, the crossroads, the guild's entrance, 1F, B1F; A on Bidoof (Yes) into Mt. Bristle | ~39200 |
| `ch2` | `DEBUG_BOOT_EVENT=SKY_CH2_START DEBUG_BOOT_SEED=7` | chapter 2 from its card: A 20 frames into each box, A every 60 frames when none is up (the save prompts: Save); the team's name (START, A, Up, A); free roam: Up off the address's spot; after the good night's save, reset and Continue; in Drenched Bluff (the level-1 team) A every 40 frames until it faints; the faint path to the morning's save, reset and Continue, back into the bluff | ~44400 |
| `sky` | plain | the smoke test; Other > Sky Jukebox, then A on every track for 50 frames (Down per row, Right per page) | ~14700 |
| `gallery` | plain (plays `sky`'s build) | Other > CG Gallery: A (the first CG), Right (the second), B, B back to the top menu | ~3000 |
| `treasure` | `DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=12,5 DEBUG_SKY_TREASURE=1` | `drivers.treasure`: Chansey (the Egg hatches, Yes), then Xatu (a Gorgeous Box appraised) | ≤ 30000 |
| `jobtreasure` | `DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT DEBUG_SKY_TREASURE=2` | as `jobreward` (the story presses), the two jobs paying a Sinister Box and an Egg | ≤ 5000 |
| `town17` | `DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=17,0` | `drivers.town` past the demo's end: the square, Kecleon Market, the shop | ≤ 20000 |
| `opening` | plain (plays `sky`'s build) | START at 600 (the health warning), then nothing: the whole opening to the title; START there | ~7700 |
| `skip` | plain (plays `sky`'s build) | START at 600, then START 60 frames into Bidoof's scene, then START at the title | ~4500 |
| `items` | `bluff`'s + `DEBUG_EOS_ITEMS=1` | as `bluff` to B2F; the EoS items' self-test runs at each floor's start ([EosItems.md](EosItems.md)) | ~5300 |
| `town7` | `DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=7,2` | `drivers.town`: the crossroads, the square, Kecleon Market (A at the green brother until the shop's welcome, B out), the guild's B1F: A at Chimecho's counter, A (Members) | ~6800 |
| `town13` | the same at `13,1` | as `town7` (the square's Electivire and Chansey, Kecleon Market's Xatu) | ~3600 |
| `cafe12` | the same at `12,3` | `drivers.cafe` at (12, 3): Spinda's Juice Bar (B out) | ~4000 |
| `juice` | the same as `cafe` | `drivers.juice`: put four food items in the Toolbox, order a drink at Spinda's counter, and watch the EoS mixing dialogue and dance | ~3500 |
| `storage` | the same as `cafe` | `drivers.storage`: Kangaskhan Storage, L+R select-all deposit, the page indicator and SELECT sort | ~4600 |
| `beachcave` | the same at `7,2` | the crossroads south to the beach path, west to the beach, along the shore and up into the cave's mouth; A (Yes) into Beach Cave | ~3700 |
| `bluffbush` | the same at `7,2` | through town to Sharpedo Bluff, up into the greenery, A at it and at its blocking box | ~4100 |

Runs are deterministic (`build/tools/mgba_rpc`, a clean boot with no save;
its `reset` keeps the save data the game wrote, for the Continue checks).
The checks find their frames from game state, not from fixed frame numbers:

- **Dialogue boxes**: the print state (`sPrintStringState`) waiting for a
  press, with the text from `sDialogueTextBuffer`.
- **Maps**: `gGroundMapAction->groundMapId`.
- **Camera**: `sUnknown_20399E8`.
- **Ground objects and actors**: `gGroundObjects`, `gGroundLives`.
- **Music and sound**: the song header on each m4a player, compared with
  `gSongTable`.
- **Dungeon input**: `sArrowsFrames` counts up while the leader waits for input.
- **Dungeon floor**: the leader's tile and the map (walls, rooms, corridors,
  stairs, items, Pokémon) from `gDungeon` (`game.py`: `leader_pos`,
  `dungeon_map`); the `perf` driver plans its walk on it.
- **Speed**: `gUnknown_203B0B8` counts main-loop iterations (frames minus its
  increase = dropped frames); `Frame.busy` is the CPU cycles a frame was not
  halted, when the driver sets `run.profile` (mgba_rpc's `prof`).
- **Video**: registers, palettes and OAM.

They prefer state and register probes. Pixel probes are colours at fixed
spots or colour counts in a region. No check compares whole-screen hashes.

| Check | ROM | What it guards |
|---|---|---|
| `vanilla_sha1` | — | STORY=vanilla byte-identical |
| `smoke_boot` | sky | `smoke_test.sh` on the sky ROM |
| `event_editor_tests` | tools | `tools/event_editor/test_event_editor.py`: the scene files read back unchanged (also through the editor's JSON), keep their debug lines, compile; the CG and opening settings as shipped give the shipped tables; CG ids stay put; re-aiming an opening scene by nothing rebuilds its blob's frames exactly |
| `sky_map_files` | tools | every `MAP_SKY_*` map (`scripts/cloud/sky_regression/checks/maps.py`): a `gMapScriptTable` entry; its files in `ground_map_files_sky.c` and `gGroundFiles`; VRAM maps within their slots (animated tiles included), streamed maps ≤ 4096 tiles with every screen's tiles ≤ the VRAM slots; the render (`render_rt_image`) has the sha1 recorded when it was found identical to EoS's |
| `items_table`, `items_effects`, `items_dough` | tools, items | EoS's items 245-259 ([EosItems.md](EosItems.md)): their names and ids; Violent, Slip, Dropeye, X-Eye, Pure, Via, Oren, the All-Mach Orb on the leader; an id-259 slot and an id-256 held item through the save bits; the Dough Seed's 4 Poké piles on B2F |
| `pan_beach_handoff`, `pan_guild_handoff` | divide | from 20 frames before the cover (`gSkyCoverActive`) to 20 frames after it: OBJ layer on and the actors' sprite pixels ≥ 50% of their count before the cover (no blink); the best-matching shift between consecutive frames ≤ 2 px (no jump) |
| `dialogue_box_frame` | divide | every ground box: the Sky frame's colours (top, bottom, sides) and the (33,33,33) fill |
| `dialogue_wrap_opening`, `dialogue_wrap_aftermath` | divide, after | every box: no glyph pixels in the fill's last columns (x 223–224) |
| `speaker_name_colours`, `_pit` | divide, pit | the name's pixels: Squirtle yellow (255,255,0); Zubat and Koffing light blue (0,255,255) |
| `portrait_sides_opening`, `_pit`, `_aftermath` | divide, pit, after | the portrait window (`sDialogueBoxWinTemplates` id 1) per scene and speaker, as EoS's FACE_POS: guild, m01a0208, the "Yowch!" face-out, the Pit cutscene, m01a0701, m01a0702 |
| `guild_no_determined` | divide | "No. I refuse...": BG palette 14 colour 1 is Squirtle's Determined pink (from `graphics/portraits_sky`), not Happy |
| `guild_whew_sigh` | divide | "Whew...": the partner's face is Squirtle's EoS Sigh (emotion 16): BG palette 14 is `Sigh.pal` and the 40x40 face on screen is `Sigh.png` pixel for pixel (it showed Normal while the portrait code kept 4 bits) |
| `beach_meeting_camera` | divide | the camera view is (188, 100) at "(My name?" |
| `guild_gate_and_totems` | divide | at the guild's first view (118, 112): ≥ 100 portcullis bar pixels in the gate; ground objects 70/71 and four totem OBJ pieces |
| `stormy_sea` | divide | `MAP_SKY_STORM_WAVES`: ≥ 10 semi-transparent rain OBJs and BLDALPHA 16/8 on ≥ 90% of frames; lightning OBJs on ≥ 20 frames; the Storm BGM |
| `obj_palette15_restored` | divide | OBJ palette 15 is vanilla's UI palette at the guild and in Beach Cave (the bolt borrows it) |
| `storm_cliff_lightning` | divide | the storm cliff's 431 frames: each frame's darkening (from the BG palettes), dark / lit picture (BG2's map) and bolt frame (the OBJs' positions) equal EoS's recorded sequence; thunder (SE 461) starts on frames 149 and 242; rain on ≥ 95% of frames |
| `emote_tiles_restored` | divide | OBJ tiles 0x100–0x292 (the ground emotes) are identical before the storm bolt and at the guild |
| `text_arrow_white` | divide | the text arrow (tile 0x3F0) uses the UI palette; its brightest colour is white |
| `hero_named_ground` | divide | "So you're named ...?" has a name (debug boot: the species name) |
| `guild_relic_fragment` | divide | at the guild grate the Relic Fragment object (69) comes out, the close-up shown is nearest to `relic_fragment.png` of all the cutaway pictures, and the object is gone within 600 frames after it |
| `no_left_edge_line` | divide | at a guild dialogue, screen column 0 has no black line (≤ 20 black pixels, mean difference to column 1 ≤ 40) |
| `ocean_waves_swell` | sky | `sound/songs/seq_070.s` (Ocean1): at least 3 tracks have 50+ volume steps over a range of 40+ (EoS's `0xE2` sweeps) |
| `music_per_scene` | divide | storm (69) at the storm and the stormy sea; Ocean1 (70) on the beach by day; Fire Crackling (71) at the guild; ambience 70 + On the Beach at Dusk (61) for the Krabby and sunset beach; 70 on the main player after "chicken"; Beach Cave (62). Each must play for 120 frames in a row in its scene |
| `zubat_tackle_se` | divide | SE 519 plays on the sunset beach after the waves stop, before "Yowch!" |
| `music_pit`, `music_aftermath` | pit, after | In the Depths of the Pit (64) in the cutscene and m01a0701, Boss Battle! (63) in the fight; waves + 61 in m01a0702 |
| `dungeon_menu_translucent` | divide | main menu open: BLDCNT has BG1 as the alpha target, BLDALPHA 10/6, ≥ 6 colours behind the info window |
| `dungeon_message_log` | divide | the floor hint: blended, text from x 20–22, 13 px between lines; the turn divider is one white row with a clear row under it (`xfail`: the divider is not reached before the run ends on this branch; HEAD reproduces) |
| `minimap_dot_palette` | divide | the hero's dot (tile 0x215) uses the UI palette |
| `hero_named_in_log` | divide | team names in the dungeon log (`#c\x0e...#r` in gDungeon) are not empty and include Charmander |
| `dungeon_talk_opaque` | pit | a speaker's box in the Pit cutscene: BLDALPHA 16/0, one fill colour |
| `pit_no_black_tiles` | pit | no all-black 8×8 square during the fight |
| `pit_rotate_grid` | pit | after an R tap, every BG2 map entry that changes uses the relocated grid tiles (≥ 925), none inside the Pit art |
| `boss_transition` | pit | before "Boss Battle!": two flashes and the white-out (BLDY brighten), and the streaks (BG1/BG2 alpha blend) between them |
| `boss_stats` | pit | Zubat L3 15 HP 15/11 and Koffing L6 27 HP 20/8 (EntityInfo in gDungeon); `gSkyBossExp` off |
| `dungeon_walk_pace` | perf | tiles walked with no other Pokémon on screen: median 25 frames, mean ≤ 25.6 (25.14; 25.97 before the speed fixes), dropped frames ≤ 6.2% (4.5%; 7.6%) |
| `dungeon_dash_pace` | perf | corridor tiles dashed with nobody on screen: mean ≤ 3.0 frames, EoS's pace (2.63-2.87 depending on the route the run takes; 2.96 before the fixes) |
| `dungeon_no_freeze` | perf | no more than 5 dropped frames in a row in the walk and the dash (3; 13: the minimap redraw when the log closed) |
| `dungeon_cpu_load` | perf | CPU load ≤ 62% of a frame standing still (60.7%; 63.4%) and ≤ 65% over the walk (62.4%; 67.5%) |
| `thieves_beaten_pose` | after | Zubat's and Koffing's actors are in animation 0x100F at "Owowow..." |
| `relic_fragment_on_beach` | after | ground object 69 on every frame of m01a0702 from "Here's what they stole." |
| `bluff_boots` | bluff | the debug boot reaches Drenched Bluff (dungeon 1) B1F with the team under control |
| `bluff_tileset` | bluff | on B1F-B6F the BG tiles at VRAM 0x06008000 are `sDrenchedBluffTiles`, and gDungeon holds EoS's floor properties (from `sky_drenched_bluff_floors.h`, tileset 0x2A, money cap rescaled) |
| `bluff_enemies` | bluff | on every floor each wild Pokémon is one of EoS's species for that floor, at EoS's level, knowing only moves of its EoS learnset up to that level, with PP |
| `bluff_music` | bluff | `MUS_SKY_DRENCHED_BLUFF` (944) on the BGM player on every floor |
| `job_rewards` | jobreward | the job rewards ([Job rewards](SkyJobRewards.md#job-rewards)): Magnezone's arrest and bounty lines, Bidoof's thanks and reward, the team's share (200 and 100 Poké: a tenth of 2,000 and 1,000), the Oran Berry, the team's money +300, both job slots empty after, then the mess hall |
| `mission_objectives_job` | objectives | an accepted job for Beach Cave is listed in the dungeon's Mission objectives ("3F Rescue Shellos", the name in yellow), not "Just go!" |
| `bluff_guaranteed_items` | bluff | EoS's guaranteed items lie on their floor: a Big Apple on B3F, a Max Elixir on B4F |
| `bluff_end` | bluff | B6F's stairs end the dungeon (no B7F): `START_MODE` is `STARTMODE_DUNGEON_WON`, `DUNGEON_ENTER` 1, `SCENARIO_MAIN` 3, then the cleared event shows a message on the ground |
| `bristle_boots` | bristle | the debug boot reaches Mt. Bristle (dungeon 2, `DUNGEON_ENTER` 2) 1F with the team under control |
| `bristle_tileset` | bristle | on 1F-9F the BG tiles at VRAM 0x06008000 are `sMtBristleTiles`, and gDungeon holds EoS's floor properties (from `sky_mt_bristle_floors.h`, tileset 0x27, money cap rescaled) |
| `bristle_enemies` | bristle | on every floor each wild Pokémon is one of EoS's species for that floor, at EoS's level, knowing only moves of its EoS learnset up to that level, with PP |
| `bristle_music` | bristle | `MUS_SKY_MT_BRISTLE` (950) on the BGM player on every floor |
| `bristle_guaranteed_items` | bristle | EoS's guaranteed item lies on its floor: a Big Apple on 5F |
| `bristle_end` | bristle | 9F's stairs end Mt. Bristle (no 10F): `STARTMODE_DUNGEON_WON`, `DUNGEON_ENTER` 2, `SCENARIO_MAIN` 4; then the peak run starts with `DUNGEON_ENTER` 3 (`SCRIPT_DUNGEON_3`) |
| `peak_room` | bristle | the peak's BG tiles are `sMtBristlePeakTiles`; EoS's floor properties with Red's Skarmory room (1), tileset 0x42, no random enemies; the room's walls are EoS's fixed floor 2 (24×22 at (5, 5)); the only wild Pokémon is Drowzee |
| `peak_boss` | bristle | Drowzee L12, 100 HP, 30/30 Atk/Sp. Atk, 20/20 Def/Sp. Def (EntityInfo in gDungeon), moves Hypnosis, Pound, Disable, Confusion with PP; `gSkyBossExp` off |
| `peak_moves_used` | bristle | Drowzee's moves are Red moves (ids below 0x1AE) and it uses one in the fight (PP drop); a team member asleep is reported |
| `peak_transition` | bristle | In the Depths of the Pit on the peak, Drowzee's last line, then before Boss Battle! two flashes and the white-out (BLDY brighten) and the streaks (BG1/BG2 alpha blend) |
| `peak_won` | bristle | Drowzee down ends the peak: `STARTMODE_DUNGEON_WON`, `DUNGEON_ENTER` 3, `SCENARIO_MAIN` 4 at the end of the run (GETOUT_M01E02B's peak branch), then the cleared event shows a message on the ground |
| `peak_fainted` | peak | the fight starts at the peak (`DUNGEON_ENTER` 3); the level-1 team faints: `STARTMODE_DUNGEON_LOST`, `SCENARIO_MAIN` 4, then the fainted event shows a message on the ground |
| `bluff_cleared_scenes` | bluff | after the clear: EVENT_M02_09_10's maps in order (the bluff's end, B1F, B2F, the mess hall, the crew room at night) up to chapter 3's crew room |
| `bluff_cleared_music` | bluff | In the Depths of the Pit (64) for the pearl, Job Clear! (945) on B1F, the eating jingle (72) in the mess hall, Goodnight (942) in the crew room: each 120 frames in a row |
| `bluff_to_ch3` | bluff | the partner's good night (m02a1003), then a frame like `graphics/custom/chapter_cards/chapter3.png` (mean difference < 14) before the morning's save prompt at scenario (4, 0), then free roam in `MAP_SKY_GUILD_CREW_ROOM_CH3` |
| `bluff_continue_ch3_morning` | bluff | reset, Continue from chapter 3's morning save: free roam in the crew room, scenario (4, 0) |
| `ch3_chapter_card` | ch3 | a frame like `chapter3.png` (mean difference < 14) before the morning's save prompt |
| `ch3_morning_continue` | ch3 | the morning's save prompt at scenario (4, 0), free roam in the crew room; reset, Continue: free roam in the crew room |
| `ch3_town_scenes` | ch3 | out of the crew room: the address and EVENT_M03_01B's maps in order (B2F, B1F, B2F, the entrance by day, the crossroads, the square, the west side, the square), free roam in the square at (4, 1) |
| `ch3_detour` | ch3 | the square's east edge: m03a0201's "isn't over this way", free roam again at (4, 1) |
| `ch3_kecleon` | ch3 | the green Kecleon's shop text, then EVENT_M03_03: at least 3 white pulses on the black dizzy-spell map, "HELP!", scenario (4, 2) |
| `ch3_vision` | ch3 | the square at (4, 2): Drowzee named, the vision's map (`MAP_SKY_MT_BRISTLE_PEAK`), scenario (4, 3) |
| `ch3_outlaw` | ch3 | walked to `MAP_SKY_GUILD_B1F_CH3`; after Bidoof EVENT_M03_05_06's maps in order (Dugtrio's tunnel, B1F, the crossroads, Mt. Bristle's foot), then Mt. Bristle 1F at (4, 5) |
| `ch3_after_scenes` | bristle | after the peak: EVENT_M03_10_13's 20 maps in order up to "The demo ends here." |
| `ch3_lightning` | bristle | the crew room at night (m03a1302): at least 4 BG palette states (the lightning) before the first box, and the map's own palettes again at that box |
| `ch3_time_gear_pulse` | bristle | the forest's Time Gear (m03a1305): OBJ palettes 13 / 14 show all four of EoS's palette rows of the gear and of its glow |
| `ch3_time_flow_blend` | bristle | v03p09a: BLDCNT BG2 over BG3 with BLDALPHA 8/8 on 120 frames or more |
| `ch3_grovyle_run` | bristle | v03p11a: at least 30 values of the map's lower-layer scroll (`gGroundMapAction.unkF8`); Grovyle moves 20 tiles or more and is on screen on 10 frames or more |
| `ch3_demo_end` | bristle | after m03a1314: the save prompt, "The demo ends here." at scenario (4, x); reset, Continue: the demo end again |
| `ch3_faint_path` | peak | after fainting: m03a0701's "didn't end well", the save prompt, free roam in the crew room; reset, Continue there; out of it: m03a0702's "rescue Azurill", free roam on `MAP_SKY_GUILD_B2F_CH3` |
| `after_into_chapter2` | after | chapter 1's save prompt at `SCENARIO_MAIN` 3; reset, Continue: chapter 2's card queued (`sPendingChapter` 2) and m02a0101's map (`MAP_SKY_GUILD_DUSK2`) |
| `ch2_chapter_card` | ch2 | chapter 2's card is queued and a frame like `graphics/custom/chapter_cards/chapter2.png` (mean difference < 14) is on screen before the first box; nothing queued at the first box |
| `ch2_scenes_in_order` | ch2 | EVENT_M02_01_02 and 03_04: the 16 maps of m02a0101 .. m02a0401 in play order, to Drenched Bluff |
| `ch2_speakers` | ch2 | seven lines' speakers: the hero / partner's name yellow, Diglett's, Chatot's, Wigglytuff's, Loudred's light blue |
| `ch2_music` | ch2 | Fire Crackling (71) at the gate, Wigglytuff's Guild (940) on B1F and at the morning address, Guildmaster Wigglytuff (941), Goodnight (942), Drenched Bluff (944): each 120 frames in a row on its map |
| `ch2_team_name` | ch2 | the name typed into `RENAME_TEAM` is the team's (`gRescueTeamInfoRef`), and the partner's and Wigglytuff's lines print it (`{TEAM_NAME}`) |
| `ch2_free_roam` | ch2 | free roam is on B2F; walking off the address's spot runs m02a0301 ("wandering around") at `SCENARIO_MAIN` 3 |
| `ch2_handback_smooth` | ch2 | after the morning address's 'HOORAY!': every frame to free roam is the last one moved (the camera's glide; no reloaded map in view), and no EoS actor idles during the address |
| `ch2_continue_morning` | ch2 | reset after the good night's save (m02a0113), Continue: the crew room, Loudred's wake-up first, `SCENARIO_MAIN` 3 |
| `ch2_bluff_entered` | ch2 | m02a0401 enters Drenched Bluff (dungeon 1, Thunderwave Cave's slot) with its music and `DUNGEON_ENTER` 1 |
| `ch2_faint_path` | ch2 | after the team faints: m02a0501, c00a0501, c00a0601, c00a0301, c00a0201, c00a0101, m02a0701's maps in order, then the bluff again |
| `ch2_continue_faint` | ch2 | reset after the morning's save (c00a0201), Continue: B2F, the morning address (c00a0101) first, then the bluff |
| `jukebox_no_stop_bgm` | sky | no track in `src/data/sky_jukebox_data.h` is song 999 (STOP_BGM) |
| `jukebox_tracks_play` | sky | each of the 141 tracks: the BGM player plays the track's song and the audio peak is ≥ 256 (track 68 "Dialga's Fight to the Finish!" included) |
| `jukebox_window_top` | sky | the list window's top frame highlight is at y ≥ 3, with the fill under it |
| `cg_gallery` | gallery | the CG Gallery opens from Other; A shows CG 0 (a picture: > 40 colours), Right CG 1, B the list over it, B closes it and the top menu's background is back (the right edge as before) |
| `treasure` | treasure | Chansey hatches the Egg (EoS's text_e.str 913-920) and the Pichu joins; Xatu opens the Gorgeous Box (982-994), the item takes its bag slot, money 1000 - 150 |
| `job_treasure` | jobtreasure | the rewards pay a Sinister Box (271 in the bag) and an Egg (`SKY_EGG_SPECIES` Pichu, 3 days) |
| `town_after_demo` | town17 | free roam at (17, 0), past the demo's end: the square's and Kecleon Market's shopkeepers are there and the Kecleon shop opens |
| `opening_scenes_in_order` | opening | `gSkyOpeningScene` goes 1 (Shaymin), 2–15 (the GBA scenes; the logo scene is two), then the title, each scene on screen ≥ 60 frames |
| `opening_song_unbroken` | opening | every 30 frames of the opening: the BGM player plays the theme (67), its clock moves, rms ≥ 200; it still plays when the title comes |
| `opening_title_start` | opening | START at the title leaves it; the top menu's CG is up (≥ 64 colours) |
| `opening_start_skips` | skip | START in Bidoof's scene: the title within 90 frames, the theme stopped within 90 |
| `opening_window_frames`, `opening_skip_window_frames` | opening, skip | at the top menu after the whole opening / after START in Bidoof's scene: the font and window-frame tiles (VRAM 0x4F00–0x5FFF), the cursor's OBJ tiles and OBJ palette 15 are what they were before the opening, and the description window's frame is EoS's green (top rows, left columns, fill) |
| `opening_logo_over_field` | opening | in the field part of the logo scene: the logo's 44 OBJs at the top (y 2–82), "EXPLORERS OF SKY" under them (its OBJs' tops at y ≥ 70), every frame |
| `opening_white_before_title` | opening | from the end of the hills scene: once every pixel is (255, 255, 255) it stays so on every frame until the title, for ≥ 60 frames; the title's first frame out of white has no value under 200 (nothing comes up from black) and the next 20 frames get steadily darker |
| `opening_whiteouts_complete` | opening | after the Time Gear, island and forest scenes: every pixel white on every frame until the next scene's first frame (≥ 20 frames each) |
| `opening_lapras_whole` | opening | every frame of Lapras's scene: its three 32×32 OBJs in place (head, two body pieces), the wake's four 32×16 OBJs under them, the head's opaque pixels (from its OBJ tiles and palette) on screen exactly, the same count on every frame, and Lapras moves at most 1 px a frame |

The `xfail="reason"` mark tags a check for a known bug that is not fixed yet.
Its failure is reported as `XFAIL` and does not fail the suite. When the bug
is fixed, the check shows `XPASS` (green) and its message says to remove the
mark. On 8cb12dd36 (before 78dc157d8 and 8cafa263f) the suite fails exactly
the ten checks those commits fixed: OBJ palette 15, the arrow, the minimap
dot, the hero's name (ground and log), the log divider, the Relic Fragment,
and the three Jukebox checks.

**Adding a check.** Add a function to the module in
`scripts/cloud/sky_regression/checks/` for its area, with
`@check(rom, "one-line description")`. A generator function gets every frame
of that ROM's run. `harness.py` documents the API:

- `yield from t.wait(cond, "what")`: the first frame where `cond(f)` holds.
- `t.wait_event(name)`: a step the driver posts.
- `t.next()`: the next frame.
- `return "message"`: the check passes with that message.
- `expect(cond, "reason")` or `fail(...)`: the check fails.

`f` (`emu.Frame`) reads memory, IO registers, palettes, OAM and `f.fb` (the
picture). `t.game` (`game.py`) decodes game state, and `probes.py` holds the
box geometry and picture helpers. A check that needs new input goes in that
ROM's driver (`drivers.py`), which posts an event for it. A new test ROM is
one entry in `ROMS` in `run.py`. `build/tools/mgba_rpc` (`scripts/cloud/mgba_rpc.c`)
is the emulator the suite drives over a pipe. It can step frames, read
memory, return the frame buffer, report audio levels and save and load
states, so it can also be scripted by hand.

**Profiling.** `prof N KEYS` runs frames like `run` and returns the cycles
the CPU was busy (a frame is 280896); `profdump PATH` writes where they went,
one `ADDR CYCLES` line per program counter value (`bios ADDR CYCLES` for
time in a BIOS call, by its caller). Add the lines up per function with the
ELF's symbols (`arm-none-eabi-nm -n`). That is how the numbers in
[Dungeon speed](SkyBeachCaveBoss.md#dungeon-speed) were measured:

```python
import sys; sys.path.insert(0, "scripts/cloud/sky_regression")
from emu import Emu, FRAME_CYCLES
e = Emu("build/tools/mgba_rpc", "build/sky_tests/roms/perf.gba")
e.run(19100)                      # to Beach Cave B1F (story presses: drivers.py)
busy = e.prof(120)                # 120 frames standing still
print(100 * busy / 120 / FRAME_CYCLES, "% of a frame")
e.profdump("build/idle.prof")
```

### Debug menu: skip to a scene

In free roam, **Start** opens the debug menu (runtime option `debug_menu`, on
by default in `configs/runtime.c`). Its first entry, **Scenes**, lists every
Explorers of Sky scene the demo plays, in story order, by EoS script name
and what happens (`3 m03a1308 the flow of time`), chapters 1-12 (6b and
10b under 6 and 10), with entries for the dungeons and camps (Drenched Bluff,
Mt. Bristle, the peak's Drowzee fight, Waterfall Cave, Apple Woods, Craggy
Coast's and Mt. Horn's camps, Foggy Forest, Upper Steam Cave's rest stop).

- **A** plays the scene; the story then goes on from there as it would (the
  next scenes, free roam, the next dungeon). **R** shows its details: the
  full name, the story event it is part of and the scenario it starts at.
  **B** goes back to the main list.
- `tools/make_sky_debug_scenes.py` generates the list at build time
  (`build/.../gen/sky/sky_debug_scenes.h`) from the story's event lists
  (`src/data/ground/sky/sky_ch*_events.h`, the sky events in
  `src/data/ground/ground_event_data.h`) and the scene files: for each
  `EXECUTE_SUBSTATION` a script that sets the scenario the scene starts at
  and runs the rest of its event list from that scene. The scenario is the
  list's entry scenario carried through the scenario changes of the scenes
  before it; a chapter's first scene goes through `EVENT_DIVIDE` (the
  chapter card). The set-up rows right before a scene (where the free roam
  after it starts, `SET_RESCUE_CONQUERED`, the dungeons it opens) go with it.
  A list that branches on the scenario (chapter 6's and 6b's mornings,
  chapter 7's dungeons: `JUMP_IN` in the script) has a script for each of its
  scenes that jumps into the whole list at that scene (label 250), with the
  branch's scenario from `SCENARIO_AT`; elsewhere a scene after a jump back is
  left out. New scenes added to an event list appear by themselves; a new
  event list (a chapter) is a `LISTS` row, its station's scene file a
  `SCENES` / `STATION_FILE` entry.
- `src/sky_debug_scene.c` queues the choice; the ground loop starts it once
  the menu has closed, as the spare event `SKY_DEBUG_SCENE_EVENT`
  (`EVENT_M01E03A_L008`), whose script `GetFunctionScript` takes from the
  list. The team, items and story flags stay as they are (only the scenario
  is set), so a scene that checks other flags plays the branch they select.
- Check: `debug_scene_jumps` (test ROM `scenes`): from chapter 3's crew room
  to m02a0111, m06a0501, m08a1101 (chapters 6 and 7), then m03a1308, the
  story going on from each.

### Debug boot hooks

Test-only Makefile hooks (normal builds are unaffected):

```bash
make DEBUG_BOOT_EVENT=EVENT_DIVIDE DEBUG_BOOT_FLOOR=5
```

- `DEBUG_BOOT_EVENT=<script>`: New Game skips the quiz, creates the default
  team (Charmander / Squirtle) at story scenario (2,0) and runs that event
  script; `EVENT_DIVIDE` starts chapter 1 the normal way. Naming screens are
  skipped (a nameless Pokémon takes its species name).
- `DEBUG_BOOT_FLOOR=<n>`: every dungeon run starts on floor n (5 = Beach Cave
  Pit).
- `DEBUG_BOOT_SEED=<n>`: every floor is generated from seed n, so the layout
  and the Pokémon on it are the same in every run. Without it the floor
  depends on how many frames the story before it took, which changes with
  almost any code change. Works in the vanilla build too.
- `DEBUG_BOOT_LEVEL=<n>` (with `DEBUG_BOOT_EVENT`): the team starts at level
  n, with the stat gains and moves of each level on the way.
- `DEBUG_BOOT_EVENT=SKY_CH2_START`: chapter 2 from its start (scenario
  (3,0), EVENT_DIVIDE: the card, then the guild), as after chapter 1's save
  ([SkyChapter2.md](SkyCh2WhatPlays.md#debug-boot)).
- `DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT`: straight into chapter 2's
  Drenched Bluff at scenario (3,3) (see
  [SkyChapter2.md](SkyCh2DrenchedBluff.md#debug-boot)); with `DEBUG_BOOT_LEVEL=8` the
  team survives it, with `DEBUG_BOOT_FLOOR=6` it starts on the last floor.
- `DEBUG_BOOT_EVENT=SKY_CH3_START`: chapter 3 from its start (scenario (4,0),
  EVENT_DIVIDE: the card, then the morning), as after chapter 2's good night
  ([SkyChapter3.md](SkyCh3WhatPlays.md#what-plays)).
- `DEBUG_BOOT_EVENT=SKY_MT_BRISTLE_DEBUG_EVENT` / `SKY_MT_BRISTLE_PEAK_DEBUG_EVENT`:
  straight into chapter 3's Mt. Bristle at scenario (4,5), or into the peak's
  Drowzee fight at (4,6) (see
  [SkyChapter3.md](SkyCh3MtBristle.md#debug-boot)); with `DEBUG_BOOT_LEVEL=15`
  the team clears Mt. Bristle and beats Drowzee.

Then drive it with `mgba_shot` (A every 60 frames reaches the dungeon at about
frame 15000):

```bash
P="--press 600:START --press 900:A --press 1200:A --press 1500:A --press 1800:A"
for f in $(seq 2100 60 30000); do P="$P --press $f:A"; done
build/tools/mgba_shot pmd_red.gba build/shots/sky --frames 30000 --every 250 $P
make -j$(nproc)   # plain build again afterwards
```

Winning the boss fight by mashing A needs a strong team; for that test set
`max_level_stats = TRUE` in `configs/runtime.c` temporarily.

---
