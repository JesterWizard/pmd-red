# Sky demake: Music

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Music

The sky build plays no Red music: every Red song id (0–128) points at an
EoS track instead ([`tools/eos_music/sky_red_bgm_map.py`](../../tools/eos_music/sky_red_bgm_map.py)
→ `sound/sky_red_bgm_table.inc`). EoS has no versions of Red's songs, so the
mapping is by name where EoS has the same piece (Rising Fear, Kecleon's
Shop, Monster House!, Heartwarming, In the Depths of the Pit, Boss Battle!)
and otherwise by place and mood (Pokémon Square → Treasure Town, team base →
Wigglytuff's Guild, Makuhita Dojo → Marowak Dojo, Tiny Woods → Apple Woods,
Magma Cavern → Steam Cave, ...). Red's music sequences, its music
voicegroups (`bank_000`–`bank_024`, the drum kits) and the 75 samples only
they use are left out of the sky build (about 780 KB). Most sound effects are
EoS's too ([Sound effects](#sound-effects)); the ones that stay Red's keep
Red's instruments (`bank_026`–`bank_028`). Red's jingles (`seq_200`–`seq_219`)
are left out too ([Jingles](#jingles)), and so are the Red SEs the remap
replaces, with the samples only they used
([Red sound data left out](#red-sound-data-left-out)).

EoS's sequences on EoS's own instruments
([`tools/eos_music/convert_eos_bgm.py`](../../tools/eos_music/convert_eos_bgm.py)):
SMDL → MIDI (`sound/songs/midi/sky_*.mid`) → `mid2agb` →
`sound/songs/seq_061.s`–`seq_068.s` (song ids 61–68, `MUS_SKY_*` in
`include/sky_story.h`).

Instruments come from EoS's DSE sound banks
([`swdl.py`](../../tools/eos_music/swdl.py) parses them,
[`sky_soundfont.py`](../../tools/eos_music/sky_soundfont.py) converts them):

- **Samples**: the 204 samples of `SOUND/BGM/bgm.swd` the songs use, decoded
  (IMA-ADPCM / PCM), resampled to at most 18157 Hz (the mixer rate),
  normalised to full 8-bit scale, in
  `sound/direct_sound_samples/sky/eos_NNN.bin`. Loop points are kept: the
  loop length is rounded to whole samples and the playback rate adjusted to
  match.
- **WaveData**: `sound/songs/sky_samples.s`, one per sample and tuning (349,
  1.91 MB). DSE plays a note at `32728 * 2^((note - root + ctune + ftune/256)/12)`
  Hz. That pitch is baked into the WaveData `freq`, because m4a ignores a
  DirectSound voice's base key.
- **Voicegroups**: every song has its own voicegroup (`sky_vg_bgmNNNN`, at the
  top of the song's `.s`) built from its `bgmNNNN.swd`. The MIDI program is
  the EoS program id. A program with one split is a DirectSound voice. One
  with several splits is a KeySplit voice. A drum kit with per-key pan is a
  DrumTable voice. Each DSE envelope (attack, hold, decay, sustain, decay2,
  release) is approximated by m4a ADSR bytes.
- **Volumes**: split, program and sample volume, and the normalisation gain,
  scale note velocities. EoS volume × expression becomes MIDI volume, and pitch
  bends are kept. Each song's master volume comes from an offline model of the
  m4a mixer ([`m4a_render.py`](../../tools/eos_music/m4a_render.py)) so the
  8-bit mix, which wraps instead of clipping, keeps headroom. That brings
  every song to about the same level, so `LEVEL_DB` trims songs EoS keeps
  quieter: Ocean1 (`seq_070`) is 6 dB down (see
  [Chapter 1 audio audit](#chapter-1-audio-audit)).
- **Loops**: DSE loops each track by itself (its 0x99 loop point to its end).
  In music every track loops together, so a song has one loop, as mid2agb
  writes it. EoS's ambient songs (bgm0100–0118, 0179–0193) layer short loops
  of different lengths instead. In bgm0101 "Storm" the wind noise (sample
  903) loops every 85, 145 and 150 ticks, and the low rumble loops every 3420.
  With one loop for the whole song, the wind played once for 1–3 s and was
  then silent until the 36 s loop came round, so the storm voices had no wind.
  When a track's loop is under half the longest track's loop
  (`per_track_loops`), the converter runs mid2agb once per track, giving each
  track its own `GOTO`, and splices the tracks into one song. The MIDI files
  are then `midi/<name>_trackN.mid`. Of the converted songs, `seq_069`,
  `seq_070` and `seq_071` do this. Some music songs have one track whose end is 256 ticks
  later than the others' (a trailing rest). They keep the shared loop.
- **Engine**: in the sky build the mixer uses 8 DirectSound channels instead
  of Red's 5, and the BGM player has 16 tracks instead of 12 (`src/m4a.c`,
  `sound/music_player_table.inc`). The vanilla build is unchanged.

- **Sweeps**: SMDL events `0xE2` (track volume), `0xEA` (pan) and `0xD4`
  (pitch) ramp linearly from the current value to a target over a number of
  ticks (u16 duration, then the target: volume / pan 0-127, pitch in signed
  semitones; ppmdu lists them only as `Unk_0xE2` / `Unk_0xEA` / `Unk_0xD4`, and
  the layout is read off the songs, where the three come together with the same
  durations). `smdl.py` (`sweep_steps`) turns a sweep into a VOL / PAN step
  every 2 ticks, cut short by the next set or sweep; pitch sweeps become bends
  with a 12-semitone bend range (`BENDR`, MIDI CC 20). Only Ocean1 and Storm
  use them in the converted songs. Ocean1 is nothing but looping wave noise
  shaped by these sweeps: without them each wave track played at one flat
  level, which sounded like static. In mGBA its 10-frame loudness on the beach
  by day now goes from ~0 to ~1600 (the swells), where it sat at 1100-1600
  before. Check `ocean_waves_swell`.

Not ported: LFOs (vibrato), key groups, layered splits (the first split wins),
and the `0xD2` tune events (Fire Crackling's random crackle pitches).

| Id | EoS | Used for |
|---|---|---|
| 61 | bgm0069 On the Beach at Dusk | Krabby, beach scenes |
| 62 | bgm0021 Beach Cave | Beach Cave floors |
| 63 | bgm0015 Boss Battle! | Zubat & Koffing |
| 64 | bgm0014 In the Depths of the Pit | Beach Cave Pit |
| 65 | bgm0130 title theme | Title screen |
| 66 | bgm0002 Top Menu Theme | Main menu |
| 67 | bgm0001 Exploration team theme | (available) |
| 68 | bgm0006 Welcome to the World of Pokémon! | Personality quiz |
| 69 | bgm0101 Storm | The storm at sea (m01a0101, m01d0112 stormy sea, m01a0102) |
| 70 | bgm0100 Ocean1 | The waves on the beach (m01a0103, m01a0201–0208, m01a0301, m01a0702) |
| 71 | bgm0116 Fire Crackling (louder) | The guild's torches at dusk (m01a0104) |

`seq_069`–`seq_071` are past Red's music ids, so non-sky builds leave
their objects out of the link (Makefile `SONG_SRCS`): an extra object
reorders the linker's long-call stubs and would change the vanilla ROM. The
same goes for sky-only C files added since (`SKY_ONLY_C_SOURCES`:
`src/sky_storm.c`).

### The beach's waves (EoS's second BGM player)

EoS plays its ambience "Ocean1" (bgm0100: five looping tracks of wave noise)
on a second BGM player, under the music (`bgm2_PlayFadeIn`, `bgm2_Stop`,
`bgm2_FadeOut`), and in some scenes on the main player instead. Its
chapter 1 uses, from the decompiled scripts, and the demake's equivalents:

| EoS script | EoS | Demake (gs178) |
|---|---|---|
| m01a0103 (beach, day) | `sound_Stop(); bgm_PlayFadeIn(BGM_OCEAN1, 120)` … `bgm_FadeOut(120)` | group 5: `BGM_FADEIN(120, MUS_SKY_OCEAN)`; its `BGM_FADEOUT(120)` |
| m01a0201 (beach at dusk, not in the demake) | `sound_Stop(); bgm2_PlayFadeIn(BGM_OCEAN1, 160)` | group 7 (Krabby): `SKY_AMBIENCE(MUS_SKY_OCEAN, 160)` |
| m01a0202–0208 | `bgm2_PlayFadeIn(BGM_OCEAN1, 0)` (keeps playing) | groups 8 and 1: `SKY_AMBIENCE(MUS_SKY_OCEAN, 0)` |
| m01a0208, Zubat strikes | `bgm2_Stop(); se_Play(5121)` | `SKY_AMBIENCE_FADEOUT(0)`, `FANFARE_PLAY2(SE_SKY_TACKLE)` |
| m01a0208, "See you around, chicken." | `bgm_PlayFadeIn(BGM_OCEAN1, 150)` … `bgm_FadeOut(60)` | `BGM_FADEIN(150, MUS_SKY_OCEAN)` (was a `BGM_FADEOUT(60)` of nothing); the station's `BGM_FADEOUT(60)` |
| m01a0301 (defeated) | `bgm_PlayFadeIn(BGM_OCEAN1, 160)` … `bgm_FadeOut(60)` | group 2: `BGM_FADEIN(160, MUS_SKY_OCEAN)`; its `BGM_FADEOUT(60)` |
| m01a0702 (the team) | `sound_Stop(); bgm2_PlayFadeIn(BGM_OCEAN1, 160)`, the music at "It's my precious treasure.", `bgm_FadeOut(180); bgm2_FadeOut(180)` | group 3: `SKY_AMBIENCE(MUS_SKY_OCEAN, 160)`, `BGM_SWITCH(MUS_SKY_ON_THE_BEACH_AT_DUSK)` after that line (it used to start with the scene), `SKY_AMBIENCE_FADEOUT(180)` |

The second player (`SkyAmbience_Play` / `SkyAmbience_FadeOut` in
[`src/music.c`](../../src/music.c)) is an m4a music player that is not in
`gMPlayTable` (so `gNumMusicPlayers` and the vanilla table stay as they are):
opened the first time it is used, 6 tracks in IWRAM. Playing the song that
is already on leaves it running, as in EoS. `StopBGM` (EoS `sound_Stop()`,
the scripts' `BGM_STOP`) and `FadeOutAllMusic` (scene exits, entering a
dungeon) stop or fade it too, so it never outlives its scenes. Script
commands: `SKY_AMBIENCE(song, frames)` and `SKY_AMBIENCE_FADEOUT(frames)`
(SPECIAL_PROCESS 0x70 / 0x71). Checked in mGBA (`sndshot`, player status
watched): the ambience starts with the Krabby scene and plays under "On the
Beach at Dusk", alone after the music fades, stops as Zubat strikes (exact
silence between the scene's other sounds), and the ocean comes back on the
main player after "chicken" until the fade into Beach Cave.

### Jingles

Red's fanfares (song ids 200–219, played on the fanfare player by
`PlayFanfareSE` / `PlaySound` / `FANFARE_PLAY`) play EoS's own jingles in the
sky build. EoS keeps them in `SOUND/ME/me0000.smd`–`me0013.smd` with one bank,
`SOUND/ME/me.swd`, that holds both the programs and the samples.
`convert_eos_bgm.py` converts them with the same pipeline as the BGM
(`--me-only` converts only these): `sound/songs/sky_me_NNNN.s` (voicegroup
`sky_vg_meNNNN`), samples in `sound/songs/sky_me_samples.s` (labels
`sky_me_wav_*`, files `sound/direct_sound_samples/sky/me_NNN.bin`; 10 samples,
34 KB). `me0000` is not converted: it is note for note `me0006` and EoS only
plays it from a debug "ME test" menu (`T00P01/m01a0116.ssb`).

`sound/song_table.inc` points ids 200–219 at them under `SKY_STORY`, with
Red's player fields (`1, 1`); Red's `seq_200`–`seq_219` are not assembled in
the sky build. EoS jingles use up to 10 tracks, so the sky build's fanfare
player has 10 tracks instead of 6, in IWRAM (EWRAM is full).

How each id was matched. Red's use comes from its callers in `src/` and the
ground scripts. EoS's use comes from the EoS scripts (`me_Play(n)` in the
`.ssb` files, decompiled with SkyTemple) and from the callers of EoS's
`PlayMeById` (NA `0x0201820C`, veneer `0x02017C50`) in arm9 and the overlays.
"Melody" is how many note onsets (pitch class on a 16th-note grid, best
transposition) Red's and EoS's jingles share, which shows the remakes: most EoS
jingles are Red's, re-orchestrated.

| Id | Red use | EoS ME | EoS use (evidence) |
|---|---|---|---|
| 200 | dungeon level up (`sub_8083D58`) | me0001 | level up in ground mode (ov11 `PlayMeById(1)` then "became level N!"); also big rewards: `[me_play:1]` in "accepted the rare and precious item", Egg hatched, scripts' "team was rewarded" |
| 201 | rescue rank up (`mission_reward.c`, b01p02a "rescue rank went up!") | me0002 | the rank-up step of the reward screen (arm9, played after "Team … went up in rank"); melody closest to Red's 201 |
| 202 | Pokémon farewell (`party_list_menu.c`) | me0003 | "… was released from the team." (ov11 ×3, Chimecho Assembly, Day Care) |
| 203 | reward / item received (`GET_ITEM_FUNC`, shops, mission rewards) | me0004 | item received (66 script uses: "received …", reward points; Recycle Shop; dungeon). Melody 0.53 (same tempo, length) |
| 204 | joined the team (`JOIN_FUNC`, dungeon recruit, Celebi, "became leader") | me0005 | "… joined the team!" (52 of 57 script uses; Chimecho, Day Care). Melody 0.84 |
| 205 | new dungeon open ("Uproar Forest is now open") | me0006 | "You can now go to …" (42 of 45 script uses) |
| 206 | friend area obtained | me0006 | same as 205; me0006 is Red's 206 remade (melody 0.61) |
| 207 | reached the destination floor, tutorial notice, standby | me0007 | "A message has arrived from the Exploration Team Federation". Melody 0.69 |
| 208 | unused (200 at another volume) | me0001 | as 200 |
| 209 | (empty) | — | — |
| 210 | evolution at Luminous Cave (`luminous_cave.c`) | me0008 | Luminous Spring evolution (ov16 ×2), "Teddiursa evolved into Ursaring!". Melody 0.50 |
| 211 | evolution in a dungeon (`sub_8083D78`) | me0008 | as 210 |
| 212 | important item received (Teleport Gem, Red Wing, 9-Tail Crest) | me0009 | "… obtained …" key items (24 script uses), dungeon "You've completed a mission!". Same tempo (72/73 bpm) |
| 213 | Rescue Team Starter Set from the Mailbox | me0004 | as 203 (Red's 213 is 203 at another volume) |
| 214 | unused | me0010 | no caller in Red: given one of EoS's dungeon-end stings (ov29 `IsFloorOver` plays `{10, 11, 11}[i]` or `{12, 13, 13}[i]`), by length |
| 215 | unused | me0012 | as 214 |
| 216 | unused | me0010 | Red's 216–219 are sparse stings like EoS's me0010–me0013; matched by tempo and length (1.3 s / 2.9 s) |
| 217 | unused | me0011 | 6 notes, 10.8 beats at 160 bpm in both |
| 218 | unused | me0012 | 150 bpm, ~2 s in both |
| 219 | unused | me0013 | 3 notes at 240 bpm in both |

### Sound effects

397 of Red's 489 sound effects (song ids 300–938) play EoS's own sound
effect in the sky build, on EoS's own instruments; the other 92 keep Red's.
Red ids 461, 467 and 488 (unused by the sky scripts and code) carry the storm
intro's thunder and warp SEs. Ids 519–528, empty in Red's song table and
called by nothing, carry ten more chapter 1 scene SEs (`SE_SKY_*` in
`include/sky_story.h`, on SE player 5 from `SCENE_SE_PLAYERS`; see
[Chapter 1 audio audit](#chapter-1-audio-audit)).

EoS keeps its SEs in DSE "sedl" banks: `SOUND/SYSTEM/se_sys.sed` (menus) and
`SOUND/SE/*.sed` (motion, event, state, trap, waza1–15, ...). An SE id is
`bank << 8 | sequence` (`se_Play(0x2308)` = `event_s.sed` sequence 8); each
sequence names itself (`SE_NUM_EVENT_SIGN_SHOCK_01`). Tracks are SMDL tracks
that pick their instrument bank per program change (0xA8 hi lo): hi 0x64 =
`SOUND/SWD/<lo>.swd` (one sample each: footstep, punch, bell, ...), hi 0x7F =
the sedl's own bank, `motion.swd` (`motion.sed` writes 0x7F01: lo is the sedl's
bank number, *not* `SOUND/SWD/001.swd`) or `se_sys.swd`, whose programs are DS
PSG square / noise waves.
[`sedl.py`](../../tools/eos_music/sedl.py) parses them;
[`convert_eos_se.py`](../../tools/eos_music/convert_eos_se.py) writes each SE
used as `sound/songs/sky_se_BBII.s` (m4a assembly straight from the DSE events,
48 ticks per beat, own voicegroup `sky_vg_se_BBII`), the samples to
`sound/songs/sky_se_samples.s` (`sound/direct_sound_samples/sky/se*.bin`,
300 KB) and `sound/sky_red_se_table.inc`, which `sound/song_table.inc`
includes for ids 300–938 under `SKY_STORY` (player fields as in Red).

- PSG programs become the GBA's CGB square / noise voices (the DS duty
  (d+1)/8 → 12.5 / 25 / 50 / 75 %), like Red's own menu sounds.
- Pitch bend and SweepTune (0xD4, a glide from each note's start) become
  BEND with one BENDR per track; volume / pan sweeps become VOL / PAN steps;
  repeats are unrolled; envelope overrides give the track its own voice.
- A looping EoS SE loops only if Red's SE for that id loops.
- The sky build gives every SE player 2 tracks (the EoS SEs used have 1–2),
  in IWRAM (EWRAM −720 bytes, IWRAM +960 bytes).
- Not ported: LFOs (vibrato / tremolo) and fine / coarse tune events.
- Volume: EoS's own levels came out at 0.4–0.8× Red's SE for the same id
  (measured in mGBA, loudest 100 ms RMS, each SE played alone), so the
  converter multiplies them by `SE_GAIN` = 1.6 (`PSG_GAIN` = 1.25 for SEs on
  CGB voices only), into VOL up to 127 and the rest into the velocities, still
  capped at the lone-SE mix level (`TARGET_LEVEL`) where the 8-bit mixer would
  wrap. Most SEs now measure within ±30 % of Red's; a few that already hit
  VOL / velocity 127 stay quieter (608 "middle damage": ~0.5× Red's).
  Only the volumes a note is heard at count towards the VOL limit
  (`audible_vols`): many EoS SE tracks set volume 127 and then their real
  volume or expression on the same tick, or before the first note, and that
  127 used to stop the gain going into VOL (Zubat's tackle, 0x1401, came out
  3.5 dB quieter). 106 SEs changed by up to 2 dB in how VOL and velocity
  share the gain; their target level is the same.
- Channels: every SE song has Red's SE priority (80–127), above the EoS
  songs' 50, so an SE note takes a mixer channel from the BGM even when the
  BGM holds all 8 (m4a steals the lowest-priority channel). Checked in Beach
  Cave: every SE started in a 15000-frame run got a DirectSound or CGB channel.
  On the beach (frames 9700–15700 of the `EVENT_DIVIDE` run below) "On the
  Beach at Dusk" and the 5-track Ocean1 ambience fill all 8 channels in about
  a quarter of the frames and take about 35 voices from each other in 6000
  frames; every scene SE still gets its channel (priority 100–127 over 50),
  e.g. the tackle starts on the frame the ambience stops.

Motion SEs (`motion.sed`: the basic attack, hits, attack motions) used the
wrong bank until the 0x7F01 fix above: programs missing from `001.swd` became
silent voices (the hit SEs played when a move or attack connects, e.g. 608 /
609 `SE_NUM_EFF_MIDDLE_DAMAGE` / `_LARGE_DAMAGE`, and 607, 610, 621 were
silent), and the rest played `001.swd`'s PSG noise program instead (the basic
attack 351, `SE_NUM_MOTION_ANIM_2`, sounded like crunchy low noise). With `motion.swd` the basic attack is a 50 % square wave
with exactly Red's notes for 351.

Each pair and its evidence is listed in
[`sky_red_se_map.py`](../../tools/eos_music/sky_red_se_map.py):

- **Effect animations (336 ids).** Red's effect animation table
  (`gUnknown_80B9CC4`, `src/effect_data.c`) and EoS's (overlay 10
  `EFFECT_ANIMATION_INFO`) are the same table: 426 of 448 rows are identical
  (the rest differ only in the animation type number). Each row names its SE,
  so Red's SE of row *n* becomes EoS's SE of row *n*. This covers the move,
  item and status effects.
- **Move animations (13 ids).** The move and per-species move animation tables
  (`gUnknown_80BDBC4` / `gUnknown_80C183C` vs `MOVE_ANIMATION_INFO` /
  `SPECIAL_MONSTER_MOVE_ANIMATION_INFO`), matched by move and species name.
- **Code and scripts (43 ids).** Menus: EoS's `PlaySeVolumeWrapper` table
  (arm9 `0x0209915C`: 3F02 3F03 3F03 3F01 3F04 3F06 3F07 3F0B) has the layout
  of Red's `sMenuSoundEffects`; EoS's text blip (0x3F05) has Red's 3-frame
  counter. Dungeon actions: the EoS functions that play SEs with a constant
  id (found by scanning arm9 / the overlays for calls to `PlaySeByIdVolume`
  and its wrappers) against Red's functions (stairs, item / money pick-up,
  throws, misses, hunger, traps, orbs, revive, learning a move). Emotes: Red's
  `FANFARE_PLAY2(n)` + `CALL_SCRIPT(<emote>_FUNC)` against EoS's
  `se_Play(n)` + `SetEffect(EFFECT_<emote>)` over all EoS scripts.
- **Same notes (2 ids).** Many of Red's SEs are EoS's (same keys, ticks and
  lengths); two were matched only that way (door, trap mine).

| Red id | Red use | EoS SE |
|---|---|---|
| 301–307 | menu cursor, accept, back, info, text blip, sort, toggle | `SE_NUM_SYS_01`–`07` |
| 312 | learned a move | `SE_NUM_SYS_WAZA` |
| 330 / 332 | item / money picked up | `SE_NUM_MOTION_ITEM` / `_MONEY` |
| 336–338 | thrown item | `SE_NUM_MOTION_THROW`, `_02`, `_03` |
| 339 | belly empty | `SE_NUM_MOTION_HUNGRY` |
| 340 / 341 | stairs up / down | `SE_NUM_MOTION_STAIRS_UP` / `_DOWN` |
| 342 / 343 | move missed (leader / other) | `SE_NUM_MOTION_MISS_PLAYER` / `_ENEMY` |
| 351–370 | attack motions | `SE_NUM_MOTION_ANIM_*` |
| 400–404 | trip, sticky, pitfall, summon traps | `SE_NUM_TRAP_*` |
| 463 / 482 / 473 | shock emote | `SE_NUM_EVENT_SIGN_SHOCK_01` / `_02` / `_03` |
| 465 / 466 / 464 | notice emote | `SE_NUM_EVENT_SIGN_NOTICE_01` / `_04` / `_02` |
| 469 | question emote | `SE_NUM_EVENT_SIGN_HATENA_02` |
| 470 | sweat emote | `SE_NUM_EVENT_SIGN_TENSION_01` |
| 455 / 458 | jump | `SE_NUM_EVENT_MOTION_JUNP_01` / `_02` |
| 457 / 471 / 472 | anger | `SE_NUM_EVENT_SIGN_ANGER_02` / `_01` / `_02` |
| 600–938 | move / item / status effects | by effect animation row |

Red's SE stays for: 308–311, 313, 331, 335, 345, 347, 360, 364, 371, 390–392,
401, 405–409, 411–414, 416, 421, 422, 424–426 (some dungeon and status sounds
with no EoS equivalent found: curse, confusion, sleep, whiffer, charging, ...),
450–517 except the emotes above (Red's own ground-scene sounds: footsteps,
doors, crowd, cries of the legendaries, ...; the chapter 1 scenes use only the
emotes), 727, 804, 916, 917 (effect rows whose EoS SE is none) and 633–635,
637, 894, 923 (no caller found). The chapter 1 scenes' SEs (455, 457, 463,
465, 466, 469, 470, 473, 519–528) are all EoS's.

#### Red sound data left out

The remap replaces the song-table entry itself: under `SKY_STORY`
`sound/song_table.inc` includes `sound/sky_red_se_table.inc` for ids 300–938,
so a remapped id's entry names `sky_se_BBII`, and nothing else in the ROM names
Red's `seq_NNN` for it. Every song the game plays goes through `gSongTable`
(`m4aSongNumStart`, and `SkyAmbience_Play` reads `gSongTable[id].header`), so
a Red sequence the table does not name can never play. The sky build leaves
those out:

- **SE sequences**: the 397 Red `seq_3NN`–`seq_9NN` that
  `sky_red_se_table.inc` does not name are not linked (Makefile `SONG_SRCS`,
  computed from that file, so it follows the map when `convert_eos_se.py`
  regenerates it). The 92 Red SEs that stay Red's ([above](#sound-effects)) and
  `seq_939` (past the remap) stay. A table entry naming a dropped sequence
  would fail the link.
- **Voicegroup `bank_025`**: only Red's jingles and two remapped SEs (746, 869)
  use it (`sound/voice_groups.inc`).
- **Samples**: 36 of the 69 samples in `bank_025`–`bank_028` are used only by
  voices that no kept sequence selects (`VOICE` commands of the 93 kept Red
  SEs). In the sky build `sound/waves.inc` leaves them out and points their
  names at `sky_red_unused_wave`, a silent one-sample stub, so the voicegroups
  keep their size and indexing. This list is fixed: if the map changes so that
  another Red SE plays again, its voices' samples must come back out of the
  `#ifndef SKY_STORY` blocks, or it plays silence where those samples were.

The sky ROM is 254,836 bytes smaller (50,684 bytes of sequences, 204,150 of
`sound_data.o`: `bank_025` and 202,738 bytes of samples). The vanilla build
is unchanged. Checked by dumping `gSongTable` from both ROMs: every one of the
1073 entries names the same song with the same player fields, and every voice
a kept Red SE selects has the same bytes and the same sample data. The four
`sndshot` runs of chapter 1 (`EVENT_DIVIDE`; `EVENT_DIVIDE` with
`DEBUG_BOOT_FLOOR=5` through the Pit fight; `EVENT_M01E01A_L003`; title, top
menu, 12 Sky Jukebox tracks and the quiz) log the same song starts and stops
on every player, and the WAVs and screenshots are bit-identical before and
after.

### Chapter 1 audio audit

Every sound call in EoS's chapter 1 scripts (`m01a*`, `m01d*` decompiled with
SkyTemple; `CallCommon` / `ExecuteCommon` coroutines checked in
`SCRIPT/COMMON/unionall.ssb`: of the ones chapter 1 uses only
`CORO_BOSS_WIPE_FUNC` plays a sound, 5136) against the demake. EoS SE ids are
`bank << 8 | sequence`. "Was" is the demake before this audit.

| EoS script | EoS call | Was | Now |
|---|---|---|---|
| m01a0101 / 0102 / m01d0112 | Storm, thunder 6401/6402/6403 | all present | — |
| m01a0103 | Ocean1 | present | — |
| m01a0104 (gs178 g6) | `bgm_PlayFadeIn(BGM_FIRE_CRACKLING_LOUDER, 120)` | silent scene | new song 71 (bgm0116) |
| | 8968 shock, "Pokémon detected!" | 463 | — |
| | 8963 `SIGN_HATENA_03` + sweat after "Waah!" | 470 (`TENSION_01`) | 521 |
| | 8961 `SIGN_ASE_01` + sweat drop before "Whew..." | none | 520 + sweat |
| | 6410 `MAIN02_HAKO_01` as the partner steps up with the treasure | none | 522 |
| m01a0202–0207 | Ocean1 (bgm2), On the Beach at Dusk | present | — |
| m01a0208 (gs178 g1) | 8964 `NOTICE_01` "what's that?" | 466 (`NOTICE_04`) | 465 |
| | 8974 `JUNP_01` "Someone has collapsed!" | 463 | 455 |
| | 8964 "You're awake!" | 466 | 465 |
| | 8974 "You say you're a human?" | 463 | 455 |
| | (look around: no sound), then 8968 shock on the hero | 469 + 482 (`SHOCK_02`) | 463 only |
| | 8967 `NOTICE_04` + shock on the hero | 463 | 466 |
| | 8972 sweat "Sorry that I doubted you" | 470 | — |
| | 8964 on the hero, 30 frames into the thieves' approach | 466 at their start | 465 + "!" at EoS's time |
| | `bgm2_Stop(); se_Play(5121)` Zubat's tackle | ambience stop only | 519 (new) |
| | partner shocked after the hit: no sound | 463 | effect only |
| | 8971 `ANGER_02` + anger mark "Why'd you do that?!" | angry jump, no sound | 457 + anger mark |
| | 8967 "Hey! That's...!" | 466 | — |
| | 8968 as Zubat grabs the fragment ("Aaaah!") | none | 463 |
| | Ocean1 (main) 150 after "chicken", fade 60 | present | — |
| | 8968 "You won't help me?" | none | 463 |
| | 8972 / 8971 on the third / fifth refusal | — | no such lines in the demake (one refusal text) |
| m01a0301 (g2) | sweat drops, no sound | 470 | effect only |
| | 8967 "We don't have time for this!" | 466 | — |
| m01a0401 (Pit) | In the Depths of the Pit | present | — |
| | 8964 + "!" on both thieves | none | 465 + "!" |
| | partner flinches ("Urk!"): no sound | 464 | effect only |
| | 8971 with the angry jump between "Give me back..." and "That's my personal treasure!" | none | 457 (line split) |
| | 8968 + shock "Whaaaat?!" | 464 | 463 |
| | `bgm_Stop`, 5143 ×2 with white flashes, `CORO_BOSS_WIPE_FUNC` (5136) | music switched straight to Boss Battle | music stops, 526 ×2 with flashes, 527 with EoS's speed streaks and white-out ([Boss battle transition](SkyBeachCaveBoss.md#boss-battle-transition)) |
| m01a0501 (re-fight) | 8962 `HATENA_02` "Oh... What?" | 464 | 469 |
| | 8964 on both thieves | none | 465 + "!" (line split) |
| | 8972 Koffing sweats | none | 470 |
| | 8973 `SHOCK_03` on the partner and the hero | 464 | 473 |
| | flashes and wipe as m01a0401 | none | as m01a0401 |
| m01a0701 (gs179) | 8972 Koffing, then 8972 Zubat after "Owowow..." | both at once | Zubat's after Koffing's line |
| | 6406 `MAIN01_KAKERA_03` as Zubat tosses the fragment | 466 when it lands | 523 |
| | 7430 `MAIN18_MIKARUGE_06` as they flee | none | 524 |
| | 8710 `EVENT_MOTION_ITEM` as the partner picks it up, `WaitSe`, then "Am I ever glad..." | none (picked up after the line) | 525, picked up before the line |
| m01a0702 (g3) | Ocean1 (bgm2) 160, On the Beach at Dusk at "precious treasure", fades 180 | present | — |
| | 6410 as the partner brings out the fragment | none | 522 |
| | 8972 sweat on the hero ("Wah! What should I do?") | none | 470 + sweat |
| | 8968 "Say no" | none | 463 |
| | 8962 / 8968 on the "Are you...?" branch | — | not in the demake (two choices) |
| | 8964 "Oh? Really?!" | 466 | 465 |
| m00a01a (quiz) | 11266 `ETC01_HADO_02` as the quiz shows the hero's Pokémon | none | 528 (`personality_test1.c`) |
| | 8712 `HADOU_CHECK` loop during the aura check | — | not in the demake (Red's quiz has no aura step) |
| m01a0601, m01d0282/0284/0712/0722 | — | — | not in the demake (post-story revisit, later-chapter flashbacks) |

New sound data: song 71 (`seq_071`, 228 bytes, two new bgm.swd samples,
22 KB) and SEs 519–528 (`sky_se_1401` ... `sky_se_2c02`, 3.1 KB, two new
`SOUND/SWD` samples, 10.6 KB): 37 KB of ROM in all. `SE_NUM_ETC01_HADO_02`
has 3 tracks; the SE players have 2, so its third (2 notes of a low hum) is
dropped.

Levels, against DeSmuME recordings of m01a0208 (EoS) and `sndshot` (GBA):
with the headroom model alone Ocean1 sat ~4.5 dB louder against the text
blips than EoS's and ~7 dB louder against the scene SEs, so `seq_070` is
trimmed 6 dB. Now the waves are 8.5 dB under the blips (EoS 7), the notice
9 dB over the waves (EoS 10) and the tackle 15 dB over them (EoS 15.5).

---
