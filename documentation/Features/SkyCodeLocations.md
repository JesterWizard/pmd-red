# Sky demake: Code locations and limitations

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Code Locations

| Piece | Path |
|-------|------|
| Story pack select, test hooks | [`Makefile`](../../Makefile) (`STORY`, `DEBUG_BOOT_EVENT`, `DEBUG_BOOT_FLOOR`, `DEBUG_BOOT_SEED`, `DEBUG_BOOT_LEVEL`) |
| Dungeon speed (minimap redraw, DMA copies, log scroll) | [`src/dungeon_map.c`](../../src/dungeon_map.c), [`src/dungeon_map_access.c`](../../src/dungeon_map_access.c), [`src/dungeon_vram.c`](../../src/dungeon_vram.c), [`src/cpu.c`](../../src/cpu.c), [`src/dungeon_message.c`](../../src/dungeon_message.c), [`src/dungeon_range.c`](../../src/dungeon_range.c); measured by [`scripts/cloud/sky_regression/checks/perf.py`](../../scripts/cloud/sky_regression/checks/perf.py) |
| Red-only systems left out (Wonder Mail, friend rescue, Friend Areas, team-base flags) | [`Makefile`](../../Makefile) (`NON_SKY_C_SOURCES`), the `SKY_STORY` guards in [`src/textbox.c`](../../src/textbox.c), [`src/main_menu1.c`](../../src/main_menu1.c), [`src/code_801D014.c`](../../src/code_801D014.c), [`src/code_80958E8.c`](../../src/code_80958E8.c), [`src/main_loops.c`](../../src/main_loops.c), [`src/ground_script.c`](../../src/ground_script.c), [`src/ornament_files_table.c`](../../src/ornament_files_table.c) |
| Opening scenes (gs178 groups 1–8) | [`events/sky/scenes/sky_d01p01_scenes.scene`](../../events/sky/scenes/sky_d01p01_scenes.scene) (compiled into the build's `sky_d01p01_scenes.h`, [EventEditor.md](../EventEditor.md)) |
| Beach Cave Pit aftermath (gs179 group 1) | [`events/sky/scenes/sky_d01p02_scenes.scene`](../../events/sky/scenes/sky_d01p02_scenes.scene), the links in [`src/data/ground/sky/ground_data_d01p02_station.h`](../../src/data/ground/sky/ground_data_d01p02_station.h) |
| Split screens: every chapter-1 moment where EoS uses both screens, as top/bottom PNG pairs with a transparent strip to paint the gap (export only; the build does not read them) | [`graphics/custom/split_screens/`](../../graphics/custom/split_screens) ([README](../../graphics/custom/split_screens/README.md)), made by [`tools/export_split_screens.py`](../../tools/export_split_screens.py) `EOS.nds` |
| Event editor (scene compiler, CG and opening settings, the web page) | [`tools/event_editor/`](../../tools/event_editor), [`events/sky/`](../../events/sky), [EventEditor.md](../EventEditor.md) |
| Scene order, boot/title demos | [`src/data/ground/ground_event_data.h`](../../src/data/ground/ground_event_data.h) |
| Ground actors and objects (chapter 2's: [SkyChapter2.md](SkyCh2Sprites.md#sprites); chapter 3's: [SkyChapter3.md](SkyCh3Sprites.md#sprites)) | [`src/ground_lives.c`](../../src/ground_lives.c), [`src/ground_sprite_monster.c`](../../src/ground_sprite_monster.c), [`src/ground_object.c`](../../src/ground_object.c), [`src/monster_files_table.c`](../../src/monster_files_table.c), [`src/monster_gfx_sky.c`](../../src/monster_gfx_sky.c), [`src/ground_sprite_data.c`](../../src/ground_sprite_data.c), [`src/ornament_files_table.c`](../../src/ornament_files_table.c), [`include/sky_story.h`](../../include/sky_story.h) |
| Cutaways, boot and title screens | [`src/sky_cutaways.c`](../../src/sky_cutaways.c), [`src/sky_cutaways_data.c`](../../src/sky_cutaways_data.c), [`events/sky/cutaways.cfg`](../../events/sky/cutaways.cfg), [`src/sky_title_data.c`](../../src/sky_title_data.c), [`src/custom_title_backgrounds.c`](../../src/custom_title_backgrounds.c) |
| EoS's opening (Shaymin, then the 13 recorded scenes) | [`src/sky_opening.c`](../../src/sky_opening.c), [`src/data/sky_opening.h`](../../src/data/sky_opening.h), [`events/sky/opening.cfg`](../../events/sky/opening.cfg), `graphics/custom/sky_opening/scenes/baked.json`, [`tools/make_sky_opening.py`](../../tools/make_sky_opening.py), [`tools/sky_opening_record.py`](../../tools/sky_opening_record.py), [`tools/sky_opening_scenes.py`](../../tools/sky_opening_scenes.py), [`tools/sky_opening_map.py`](../../tools/sky_opening_map.py) |
| Continue / Delete Save Data window (EoS's Adventure Record) | [`src/load_screen.c`](../../src/load_screen.c) |
| Rain, bubbles, lightning, ambience | [`src/sky_bubbles.c`](../../src/sky_bubbles.c), [`src/sky_storm.c`](../../src/sky_storm.c), [`src/data/sky_storm_bolts.h`](../../src/data/sky_storm_bolts.h), the storm cliff in [`src/sky_cutaways.c`](../../src/sky_cutaways.c) with [`src/data/sky_storm_cliff.h`](../../src/data/sky_storm_cliff.h), `SkyAmbience_*` in [`src/music.c`](../../src/music.c), `tools/make_sky_storm_fx.py` (from the committed EoS captures) |
| Story song and scene SE ids (`MUS_SKY_*`, `SE_SKY_*`), Red id → EoS SE map | [`include/sky_story.h`](../../include/sky_story.h), [`tools/eos_music/sky_red_se_map.py`](../../tools/eos_music/sky_red_se_map.py); quiz reveal SE in [`src/personality_test1.c`](../../src/personality_test1.c) |
| Chapter cards | [`src/chapter_titles.c`](../../src/chapter_titles.c), [`src/chapter_cards_data.c`](../../src/chapter_cards_data.c) |
| Beach Cave overrides | [`src/sky_story.c`](../../src/sky_story.c), [`src/dungeon_floor_spawns.c`](../../src/dungeon_floor_spawns.c), [`src/dungeon_generation.c`](../../src/dungeon_generation.c), [`src/dungeon_generation_fixed.c`](../../src/dungeon_generation_fixed.c), [`src/dungeon_info.c`](../../src/dungeon_info.c) |
| Mt. Bristle and its peak (chapter 3: floors, the boss room, Drowzee, the peak's cutscene, end and faint events) | [`src/sky_story.c`](../../src/sky_story.c), [`src/data/sky_mt_bristle_floors.h`](../../src/data/sky_mt_bristle_floors.h), [`src/data/sky_mt_bristle_peak_floors.h`](../../src/data/sky_mt_bristle_peak_floors.h) ([`tools/make_sky_dungeon_floors.py`](../../tools/make_sky_dungeon_floors.py)), [`src/dungeon_cutscene_mt_bristle.c`](../../src/dungeon_cutscene_mt_bristle.c), [`src/code_80A26CC.c`](../../src/code_80A26CC.c) (`SCRIPT_DUNGEON_3` runs a dungeon), the `SKY_MT_BRISTLE_*` scripts and the sky `GETOUT_M01E02B` in [`src/data/ground/ground_event_data.h`](../../src/data/ground/ground_event_data.h); [SkyChapter3.md](SkyCh3MtBristle.md#mt-bristle) |
| Drenched Bluff (chapter 2: floors, spawns, traps, items, music, end and faint events) | [`src/sky_story.c`](../../src/sky_story.c), [`src/data/sky_drenched_bluff_floors.h`](../../src/data/sky_drenched_bluff_floors.h) ([`tools/make_sky_dungeon_floors.py`](../../tools/make_sky_dungeon_floors.py)), [`src/dungeon_items.c`](../../src/dungeon_items.c) (guaranteed items), the `SKY_DRENCHED_BLUFF_*` scripts in [`src/data/ground/ground_event_data.h`](../../src/data/ground/ground_event_data.h); [SkyChapter2.md](SkyCh2DrenchedBluff.md#drenched-bluff) |
| Drenched Bluff (chapter 2: floors, spawns, traps, items, music, end and faint events) | [`src/sky_story.c`](../../src/sky_story.c), [`src/data/sky_drenched_bluff_floors.h`](../../src/data/sky_drenched_bluff_floors.h) ([`tools/make_sky_dungeon_floors.py`](../../tools/make_sky_dungeon_floors.py)), [`src/dungeon_items.c`](../../src/dungeon_items.c) (guaranteed items), the `SKY_DRENCHED_BLUFF_*` scripts in [`src/data/ground/sky/sky_ch2_events.h`](../../src/data/ground/sky/sky_ch2_events.h); [SkyChapter2.md](SkyCh2DrenchedBluff.md#drenched-bluff) |
| Chapter 2 (flow, scenes, Continue) | [`src/data/ground/sky/sky_ch2_events.h`](../../src/data/ground/sky/sky_ch2_events.h) (the events), [`events/sky/scenes/sky_d02p01_scenes.scene`](../../events/sky/scenes/sky_d02p01_scenes.scene) (the scenes, generated by [`tools/event_editor/ch2/station.py`](../../tools/event_editor/ch2/station.py)), [`src/ground_main.c`](../../src/ground_main.c) (Continue); [SkyChapter2.md](SkyCh2WhatPlays.md#what-plays) |
| Dungeon tilesets | [`src/sky_dungeon_tileset.c`](../../src/sky_dungeon_tileset.c), [`src/dungeon_map_access.c`](../../src/dungeon_map_access.c), [`src/unk_dungeon_load_maybe.c`](../../src/unk_dungeon_load_maybe.c) |
| Sky dungeon archive (no Red tilesets / talk files) | [`tools/make_sky_dungeon_archive.py`](../../tools/make_sky_dungeon_archive.py) (run by the [`Makefile`](../../Makefile) for `STORY=sky`) |
| Dungeon talk (EoS lines and rules) | [`src/sky_dungeon_talk.c`](../../src/sky_dungeon_talk.c), [`src/data/sky_dungeon_talk.h`](../../src/data/sky_dungeon_talk.h), [`src/dungeon_action_handler.c`](../../src/dungeon_action_handler.c), [`src/dungeon_leveling.c`](../../src/dungeon_leveling.c) |
| Boss cutscene | [`src/dungeon_cutscene_beach_cave.c`](../../src/dungeon_cutscene_beach_cave.c), [`src/dungeon_cutscene.c`](../../src/dungeon_cutscene.c) |
| Boss battle transition | [`src/sky_boss_wipe.c`](../../src/sky_boss_wipe.c), [`src/data/sky_boss_wipe.h`](../../src/data/sky_boss_wipe.h), hooks in [`src/cpu.c`](../../src/cpu.c) and [`src/reg_control.c`](../../src/reg_control.c) |
| Gen 4 data / moves / sprites | [`src/data/sky_gen4_data.c`](../../src/data/sky_gen4_data.c), [`src/sky_gen4_moves.c`](../../src/sky_gen4_moves.c), [`src/monster_gfx_sky.c`](../../src/monster_gfx_sky.c), [`src/sprite.c`](../../src/sprite.c) (animation fallback) |
| Portraits: EoS faces, the emotions past Red's 13 (`PORTRAIT_EMOTION`, `PortraitGfxSky`, `CustomPortraitMask`) | [`tools/make_sky_gen4_portraits.py`](../../tools/make_sky_gen4_portraits.py), [`tools/convert_custom_portraits.py`](../../tools/convert_custom_portraits.py), [`include/structs/str_mon_portrait.h`](../../include/structs/str_mon_portrait.h), [`include/custom_portraits.h`](../../include/custom_portraits.h), [`src/textbox.c`](../../src/textbox.c), [`src/pokemon.c`](../../src/pokemon.c) |
| Dialogue box layout, word wrap (`SkyWrapDialogueText`) | [`src/string_format.c`](../../src/string_format.c), [`src/text_2.c`](../../src/text_2.c) |
| Dungeon menus (main menu, Items, Team, Moves, Others, Rest), frame and cursor | [`src/dungeon_main.c`](../../src/dungeon_main.c), [`src/dungeon_vram.c`](../../src/dungeon_vram.c), [`src/dungeon_menu_items.c`](../../src/dungeon_menu_items.c), [`src/dungeon_menu_team.c`](../../src/dungeon_menu_team.c), [`src/dungeon_menu_moves.c`](../../src/dungeon_menu_moves.c), [`src/dungeon_menu_others.c`](../../src/dungeon_menu_others.c), [`src/dungeon_submenu.c`](../../src/dungeon_submenu.c), [`src/ui_style.c`](../../src/ui_style.c), [`src/menu_input.c`](../../src/menu_input.c) |
| Converters (need an EoS ROM) | `tools/convert_eos_ground_map.py`, `tools/make_sky_storm_waves_map.py`, `tools/make_sky_cutaways.py`, `tools/make_sky_storm_cliff.py`, `tools/make_sky_cutaway_scrolls.py`, `tools/make_sky_chapter_cards.py`, `tools/make_sky_title_screens.py`, `tools/eos_music/convert_eos_bgm.py`, `tools/eos_music/convert_eos_se.py`, `tools/convert_eos_dungeon_tileset.py`, `tools/make_sky_dungeon_floors.py`, `tools/make_sky_dungeon_talk.py`, `tools/make_sky_gen4_data.py`, `tools/make_sky_gen4_portraits.py`, `tools/convert_eos_wan_to_ax.py`, `tools/make_sky_boss_wipe.py` (DeSmuME) |

---

## Limitations

- The EoS logo is scaled to 7/8 to fit the GBA screen. EoS options with no
  Red feature (Sky Jukebox, Trade Team, Rename Team, Send Demo Dungeon,
  Nintendo WFC) are left out of the top menu. The jukebox has no Loop or
  Lock; every track loops as converted.
- Music uses EoS's samples at 8 bits and at most 18157 Hz. LFO vibrato, key
  groups and layered splits are not ported, and envelopes are approximated.
  8 mixer channels cost more CPU than Red's 5.
- Sprites and the Relic Fragment use Red's 13 shared overworld palettes, so
  some colours shift (the fragment's red mark becomes grey; Turtwig loses its
  yellow). Gen 4 sprites other than the hero / partner choices and the story's
  actors lack the cutscene groups 13+ (they fall back to Sleep / Idle). The
  hero / partner choices' group 18 (a shake with "!" lines) loses its lines on
  the one frame that is over the 16 ground OBJ tiles.
- Portraits: EoS emotions past Red's 13 other than Dizzy and Sigh (Stunned,
  the specials) are not exported; a species without a Dizzy or Sigh face
  (Psyduck, Machop, Cubone, most townsfolk) shows Normal.
- Gen 4 moves borrow Red effect handlers; effects Red has no mechanism for
  (Gravity, Trick Room, Heal Block, Embargo, Shadow Force's vanish turn, ...)
  behave like the nearest Red move.
- Gen 4 evolutions needing Gen 4 items or move/gender conditions evolve at
  level 40. Gen 4 Pokémon only appear in the wild in Beach Cave (Shellos) and
  Drenched Bluff (Shellos, Chingling); the
  rest of Red's dungeons keep Red's spawn lists.
- Beach Cave Pit's background is folded into Red's 249-chunk limit by
  merging the most alike chunks (pixel distance weighted by use), so the
  picture keeps its shape; a few near-identical rock and sand chunks repeat.
- Dungeon menus: the GBA's 160 px height puts EoS's 7 main-menu options
  10 px apart (EoS 14 px) and submenu options 12 px apart (EoS 13-14 px);
  EoS's touch row (◀ ▶, close and sort icons) is not drawn; the dungeon
  name is coral, as the font palette has no free slot for EoS's orange
  (F8C060); the cursor is Red's arrow (EoS's has a white highlight); the
  item submenu keeps Red's options (Throw / Give / Place / Set / Info; EoS:
  Hurl / ... / Exit); EoS's Others > Window and Map have no screens of their
  own.
- Storm cliff: the rain over it is the sea screen's rain (the OBJ sheets of
  `EFFECT_VERY_HEAVY_RAIN`). EoS draws the top screen's rain as its own BG
  layer (effect 699: a three-picture loop, 4 frames each, half-blended), and
  that rain passes over the bolt; on the GBA the bolt is over the rain. The
  cliff and the sea are shown one after the other, not together.
- Old saves need a new game in the sky build.
- Boss transition: the GBA shows the middle 240×160 of EoS's screen; the
  strips' x can differ by a pixel from EoS's (the DS rasteriser rounds their
  fractional x differently); while they open, EoS thickens and spreads the
  pills a little differently from the GBA's plain vertical scale (65–80%
  pixel overlap as the last strips open, 95–97% once open); where streaks of
  the two layers overlap during the fade-in, the top one is opaque. Red's
  dialogue box closes about 18 frames before the first flash (EoS: 3), from
  the dialogue's own tail.
- Test hooks: `DEBUG_BOOT_STARTER=<id> DEBUG_BOOT_PARTNER=<id>` pick the team
  `DEBUG_BOOT_EVENT` creates.
- To save ROM space, the sky build leaves out Red-only art EoS has no use
  for: every starter shares one team base (Pikachu's; `BASE_KIND` is ignored
  in `GetAdjustedGroundMap`, and the other 15 bases' map files are not linked,
  about 640 KB), and there are no Friend Area pictures (Red's chapter-card
  backgrounds, also shown on entering a Friend Area; about 1.5 MB), no Red
  dungeon tilesets and no Red dungeon talk files (about 1.1 MB, see
  [The sky dungeon archive](SkyDungeonTilesets.md#the-sky-dungeon-archive)). The vanilla build
  keeps all of them.
- Dungeon talk: each group's last `tbl_talk.tlk` entry is an unfinished
  `[M:D1]TALK_MESSAGE_...` placeholder, which EoS can pick at random; the sky
  build leaves those out. Future dungeons and secret floors (EoS's "first two
  lines" rule) don't exist in the sky build. `[player]` is blank in
  `DEBUG_BOOT_EVENT` test runs, where the hero's name is empty (Red's own
  messages show it empty there too).
