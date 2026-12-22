# Sky demake: chapter 2 — What plays

Split out of [SkyChapter2.md](SkyChapter2.md) (the chapter index).

## What plays

Chapter 2 plays end to end in the sky build: from chapter 1's last save
prompt to Drenched Bluff, back to the guild, and "The demo ends here." after
chapter 2's good night. Every EoS script of the table above but two
(m02d0112, m02a0901: see the differences) is a group of **gs180**, the one
station file of every chapter-2 map
([`events/sky/scenes/sky_d02p01_scenes.scene`](../../events/sky/scenes/sky_d02p01_scenes.scene)),
and EoS's coroutines are event scripts that run them with
`EXECUTE_SUBSTATION(map, group, 0)`
([`src/data/ground/sky/sky_ch2_events.h`](../../src/data/ground/sky/sky_ch2_events.h),
included from `ground_event_data.h`'s sky-only block, so the vanilla build's
line numbers do not move). The events live in Red's chapter-2 slots
(`EVENT_M01E02A_*`), which the sky build never reached; their names are in
[`include/sky_story.h`](../../include/sky_story.h).

### Flow

| EoS | GBA event (slot) | gs180 groups | What happens |
|---|---|---|---|
| chapter 1's end, `CORO_HANYOU_SAVE_FUNC`, EVENT_DIVIDE | `EVENT_M01E01A_L003` (chapter 1's last event) | — | m01a0701 / m01a0702 as before; scn[3, 0]; the save prompt; `JUMP_SCRIPT(EVENT_DIVIDE)` |
| EVENT_DIVIDE, scn[3, 0] → scn[3, 1] | `EVENT_DIVIDE_FIRST` (Red's own) | — | (3, 0) becomes (3, 1), which queues the chapter card; (3, 1) → `SKY_CH2_EVENT`, (3, 3) → `SKY_CH2_FAINTED_PATH_EVENT` |
| EVENT_M02_01_02 | `SKY_CH2_EVENT` (`L001`) | 1-11 | the card, the sentry, the guild, the team, the kit, the crew room; good night (save); the morning address |
| station G01P04A (UM02) | B2F's `GROUND_ENTER` | 0 | free roam on B2F: Loudred and Diglett talk, Chatot waits by Wigglytuff's door, the two signs read; walking off the address's spot runs the next event |
| EVENT_M02_03_04 | `SKY_CH2_JOB_EVENT` (`L001B`) | 12-14 | "Don't wander"; the board, Spoink's pearl; Drenched Bluff's entrance; `NEXT_DUNGEON` (scn[3, 3]) |
| dungeon 3 | Thunderwave Cave's slot (`SCRIPT_DUNGEON_THUNDERWAVE_CAVE`) | — | Drenched Bluff B1F-B6F ([below](SkyCh2DrenchedBluff.md#drenched-bluff)) |
| GETOUT_SCENARIO_DUNGEON, conquest | `GETOUT_M01E02A` → `SKY_DRENCHED_BLUFF_CLEARED_EVENT` (`L006`) | 15-19 | the pearl, the reward, dinner, good night (scn[4, 0]) |
| EVENT_DIVIDE → chapter 3 | `SKY_DEMO_END_EVENT` (`L005`) | — | the save prompt, "The demo ends here. Look forward to updates!", the title |
| EVENT_M02_05_07A | `GETOUT_M01E02A` → `SKY_DRENCHED_BLUFF_FAINTED_EVENT` (`L004`) | 20, 17, 18, then 21-23 (the first night after a faint, scn[3, 4]) or 24; 25 | scolded, dinner, the night, the morning (save) |
| EVENT_M02_07B | the same event, from its label 3 | 26, 27 | the morning address; back to the bluff (`NEXT_DUNGEON`) |

**The hand-back after the morning address** (m02a0202 to B2F's free roam;
chapter 3's c00a0101 / m03a0702 the same way) follows EoS's
`CORO_EVENT_END_MAPIN`: the camera glides back to the hero at 1.5 px a frame
(`CAMERA_MOVE_TO_PLAYER(384)`, Red's `CMD_BYTE_9D`, in the event lists), and
the free-roam station's `SELECT_MAP` of the map on screen keeps it
(`SkyGroundMap_KeepNext` / `SkyGroundMap_SelectKept`,
[`src/ground_map.c`](../../src/ground_map.c)): reloading it in view drew
about 10 frames of half-loaded tiles. Free roam places the team where the
address leaves it (B2F (61, 32) / (61, 34); chapter 3 (60.5, 31.5) /
(60.5, 34)), so the camera does not jump. Check: `ch2_handback_smooth`.

**Standing actors.** EoS's scenes hold standing actors still (measured in
melonDS: Chatot and Wigglytuff at the morning address, Loudred and Diglett in
m04a0101), so EoS actors on animation 2 hold their first frame again
(`src/ground_lives.c`); a free-roam station's actors play their idle loop as
in EoS (Chatot in UM04 bobs on a 50-frame cycle): the stand scripts select 4.

`GETOUT_M01E02A` sends a clear (`STARTMODE_DUNGEON_WON`) to the cleared event
and every other result to the fainted one: EoS treats leaving early (an
Escape Orb, Red's `STARTMODE_10`) as a failure too.

**Continue** ([`src/ground_main.c`](../../src/ground_main.c)): a save from
chapter 1's end goes on with chapter 2 (EVENT_DIVIDE at (3, 0)); one from
chapter 2's first good night (`m02a0113` sets EoS's
`$SCENARIO_MAIN_BIT_FLAG[8]`) starts at the next morning (m02a0201); one from
the morning after a faint (`c00a0201` sets bit 7) goes on with EVENT_M02_07B;
a finished save (scn[4, 0] or later) shows the demo end again.
`$SCENARIO_MAIN_BIT_FLAG` is `SKY_SCENARIO_MAIN_BIT_FLAG`, Red's
`EVENT_T01P01` (Pokémon Square's flags, unused in the sky build): no change
to the save layout.

### The scenes

Group = gs180 group. Map = the GBA map the event script selects (each group
selects its own maps after that).

| Group | EoS script | GBA map | Differences from EoS, and why |
|---|---|---|---|
| 0 | G01P04A enter00, station UM02 | `MAP_SKY_GUILD_B2F` | made by hand: UM02's triggers, Loudred's and Diglett's lines (um0201, um0202), the signs (enter24, enter25). Chatot only stands (his EoS line is m02a0301's) |
| 1 | m02a0101 | `MAP_SKY_GUILD_DUSK2` | the chapter card shows where EoS's `back_SetBanner2` is, on the map load, as chapter 1's; the gate (V01P08B) is a still CG (`SKY_CUTAWAY GUILD_GATE`), not a level: EoS only shows it. `MAP_SKY_GUILD_DUSK2` is `MAP_SKY_GUILD_DUSK`'s files with gs180 as its script file (`SELECT_MAP` also picks the station file, and the dusk map's is chapter 1's) |
| 2 | m02a0104 | `MAP_SKY_SENTRY_POST` | V02P03A is a converted map (EoS plays it as a map, with Diglett and a camera move); the grate (V02P02A) is a still CG |
| 3 | m02a0105 | `MAP_SKY_GUILD_ENTRANCE` | the gate is a ground object (`SKY_OBJ_G01P01A3`) |
| 4 | m02a0106 | `MAP_SKY_GUILD_1F` | |
| 5 | m02a0108 | `MAP_SKY_GUILD_B1F` | |
| 6 | m02a0109 | `MAP_SKY_GUILD_B2F` (B2F_DOOR) | |
| 7 | m02a0110 | `MAP_SKY_GUILD_WIGGLYTUFF`, `MAP_SKY_KIT_OPEN` | the team's name: Red's keyboard (`RENAME_TEAM`), `{TEAM_NAME}` after it; the kit (V02P08A) is a converted map, the treasure box an object. The bow depends on the quiz's colour (`$CONFIG_COLOR_KIND`), which Red's quiz does not ask: case 0's, Red's **Friend Bow**. The Defense Scarf and the Explorer Badge's lines are EoS's |
| 8 | m02a0111 | `MAP_SKY_GUILD_CREW_ROOM` | |
| 9 | m02a0113 | `MAP_SKY_GUILD_CREW_ROOM_NIGHT` | the save prompt as chapter 1's; EoS's Quick Tip about saving on the bed is left out (no bed to save on) |
| 10 | m02a0201 | `MAP_SKY_GUILD_CREW_ROOM` | |
| 11 | m02a0202 | `MAP_SKY_GUILD_B2F` | |
| 12 | m02a0301 | `MAP_SKY_GUILD_B2F` | |
| 13 | m02a0302 | `MAP_SKY_GUILD_B1F` | the view on the board sits 24 px lower than EoS's (the GBA's 160 lines: the team stands above the text box) |
| 14 | m02a0401 | `MAP_SKY_DRENCHED_BLUFF_ENTRANCE` | |
| 15 | m02a0801 | `MAP_SKY_DRENCHED_BLUFF_END` | the pearl is a ground object (`SKY_OBJ_D02P31A1`) |
| 16 | m02a1001 | `MAP_SKY_GUILD_B1F` | Protein, Calcium, Iron (`SKY_GIVE_ITEM`) |
| 17 | c00a0501 | `MAP_SKY_GUILD_B2F` | |
| 18 | c00a0601 | `MAP_SKY_GUILD_MESS_HALL` | the eating effects (EoS `EFFECT_EATING`, the apple) have no GBA picture: none shown |
| 19 | m02a1003 | `MAP_SKY_GUILD_CREW_ROOM_NIGHT` | sets scn[4, 0]; then the demo end instead of EVENT_DIVIDE into chapter 3 |
| 20 | m02a0501 | `MAP_SKY_GUILD_B1F` | |
| 21-23 | m02a0601-0603 | `MAP_SKY_GUILD_CREW_ROOM_NIGHT`, `_B2F_NIGHT`, `_WIGGLYTUFF_NIGHT` | Wigglytuff's gift: Reviver Seed, Oran Berry, Max Elixir |
| 24 | c00a0301 | `MAP_SKY_GUILD_CREW_ROOM_NIGHT` | |
| 25 | c00a0201 | `MAP_SKY_GUILD_CREW_ROOM` | the save prompt; EoS's per-chapter cards (3-6) stay `TODO eos` (no chapter 3 yet) |
| 26 | c00a0101 | `MAP_SKY_GUILD_B2F` | EoS runs it with `sector()` 1; the translator takes the switch's first case, which shares case 1's body |
| 27 | m02a0701 | `MAP_SKY_DRENCHED_BLUFF_ENTRANCE` | |

Not played: **m02d0112** (the sentry's re-check when the team comes back to
the gate: the demake never goes back up to the gate) and **m02a0901** ("It's
impossible to go any farther", a later visit to the bluff's end: the demo
ends before one).

All over the chapter:

- **Dialogue**: the partner's lines are the default `PARTNER_TALK_KIND`
  variant of EoS's `message_SwitchTalk`, as chapter 1's. Speakers' name
  colours come from the name slots each group binds (`UPDATE_NAME` at the
  station's start; at most 10 a group).
- **Portraits**: EoS's `message_FacePositionOffset` is left out: EoS's
  offsets are in tiles of a 256x192 screen and pushed Red's faces off the
  GBA's. `FACE_DIZZY` and `FACE_SIGH` show EoS's faces
  ([Portraits](SkyCh2Sprites.md#portraits)); `FACE_STUNNED` (not used by chapter 2) would
  show Normal.
- **Poses**: EoS's `SetAnimation` ids are Red's ids that hold the same value
  ([Animation ids](SkyCh2Sprites.md#animation-ids)); the hero and partner have EoS's
  ground poses ([Hero and partner](SkyCh2Sprites.md#hero-and-partner)).
- **Emotes** without a GBA picture: the two arrows (`EFFECT_TWO_ARROWS_*`)
  show the "!" (`NOTICE`), eating and the apple none (marked
  `# TODO emotion` in the scene file).
- **Music**: EoS's songs as `MUS_SKY_*` (Wigglytuff's Guild, Guildmaster
  Wigglytuff, Goodnight, the Guild remix, Drenched Bluff, Job Clear!, the
  eating jingle), the scene SEs as `SE_SKY_*` (wing flaps, the dinner bell,
  the gate, the kit, the cheer, the door, the reward...).
- **Text**: EoS's lines word for word; `SkyWrapDialogueText` re-wraps them
  for the GBA's box.
- **Camera**: `SkyCamera_MoveBy` adds a move given while one is under way to
  it (EoS's diagonal camera moves are a vertical and a horizontal one in a
  row); before, the second cancelled the first.
- `back_ChangeGround` (a new picture under the same actors) is
  `SKY_CHANGE_GROUND` (SPECIAL_PROCESS 0x75): `SELECT_MAP` deletes the
  actors.

### Regenerating

The station file is generated from the EoS ROM (never commit it):

```bash
python3 tools/event_editor/eos_import.py EOS.nds --chapter2 events/sky/draft/ch2
python3 tools/event_editor/eos_import.py EOS.nds --chapter2-station events/sky/draft/ch2/sky_d02p01_scenes.scene
python3 tools/event_editor/ch2/station.py   # group 0, the hand edits -> events/sky/scenes/sky_d02p01_scenes.scene
```

Tuning made in the emulator goes into the translator or `station.py`'s
`HAND` list, not the generated file ([../EventEditor.md](../EventEditor.md#import-from-eos)).

### Debug boot

```bash
make DEBUG_BOOT_EVENT=SKY_CH2_START            # chapter 2 from its card (New Game)
make DEBUG_BOOT_EVENT=SKY_DRENCHED_BLUFF_DEBUG_EVENT DEBUG_BOOT_LEVEL=8   # straight into the bluff
```

`SKY_CH2_START` sets scn[3, 0] and jumps to EVENT_DIVIDE, as chapter 1's
end does: the card, then chapter 2 with the debug team (Red's starters at
level 1). New Game runs it; Continue is the normal one. More: [Debug
boot](SkyCh2DrenchedBluff.md#debug-boot) under Drenched Bluff.
