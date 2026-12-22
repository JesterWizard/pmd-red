# Sky demake: What plays in chapter 1

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## What plays

Boot: the original DS boot splash screens (Nintendo logo and ESRB notice,
converted locally at build time from the user's own Explorers of Sky
reference image), Red's logo screens, EoS's 2009
copyright notice, EoS's whole
opening (Shaymin flying over the land, then thirteen more scenes to the end of
"Pokémon Exploration Team Theme", see [The opening](SkyOpening.md#the-opening)), then the
EoS title (the cave of EoS's bottom screen with its logo above, blinking
"PRESS START", fading in from white
as the song ends). The top
menu has EoS's options and background and plays the EoS top-menu theme; the quiz uses EoS's intro wording and "Welcome to the World
of Pokémon". The hero and partner choices are Explorers of Sky's own (overlay 13's
lists, read from the EoS ROM): heroes Bulbasaur, Charmander, Squirtle,
Pikachu, Chikorita, Cyndaquil, Totodile, Treecko, Torchic, Mudkip, Turtwig,
Chimchar, Piplup, Eevee, Shinx, Riolu, Phanpy, Vulpix and Skitty; partners
the same plus Meowth and Munchlax (still none of the hero's types). Red's
Psyduck, Machop and Cubone are not offered (EoS has no full portrait set for
them: Psyduck's "Determined" face is a smile), and the quiz's natures give
EoS's species (`gStarters` in `src/data/personality_test1.h`; Red's quiz has
no Quiet, Rash or Bold, but every EoS hero is still reachable). Then:

| # | EoS script | Map (converted EoS level) | Scene |
|---|---|---|---|
| 1 | — | — | Chapter card: EoS banner font over Sharpedo Bluff (`v01p02a` darkened, as EoS's `back_SetBanner2`), **Chapter 1 — A Storm at Sea** |
| 2 | m01a0101/0102 | `v01p07b` stormy sea, `v01p01a` storm at sea | Lightning on black, voices, the stormy sea in the rain, the storm cliff lit by lightning twice, frame for frame as in EoS, then a fade to the waves (EoS's "Storm") |
| 3 | m01a0103 | `d01p11a` beach (day) | The EoS sky panorama, the hero washed up on the sand |
| 4 | m01a0104 | `g01p01b` Wigglytuff's Guild (dusk) | Guild sky; the partner loses their nerve on the sentry grate; the Relic Fragment close-up; Zubat & Koffing watch and follow |
| 5 | m01a0202/0203 | `v01p04b`, `v01p05b` | Dusk sky; Krabby blowing bubbles at sunset ("On the Beach at Dusk") |
| 6 | m01a0204–0208 | `d01p11b` beach (sunset) | The glittering sunset sea; the partner finds the hero; naming; Zubat & Koffing steal the Relic Fragment; "can you please help me?" |
| 7 | — | Beach Cave B1F–B4F | EoS Beach Cave tileset and wild Pokémon (Shellder, Kabuto, Corsola, Shellos), "Beach Cave" music |
| 8 | m01a0401 | Beach Cave Pit (B5F) | The EoS Pit room and background, "In the Depths of the Pit", pre-fight dialogue, then the Zubat & Koffing fight ("Boss Battle") |
| 9 | m01a0701 | `d01p41a` Beach Cave Pit | The thieves give the fragment back and flee |
| 10 | m01a0702 | `d01p11b` beach (sunset) | The Relic Fragment; "Form a team / Say no"; "And so..." |
| 11 | — | — | The save prompt; chapter 2 (card, the guild, Drenched Bluff, the faint path): [SkyChapter2.md](SkyCh2WhatPlays.md#what-plays) |
| 12 | — | — | After chapter 2's good night: chapter 3 (card, Treasure Town, Mt. Bristle, the dream): [SkyChapter3.md](SkyCh3WhatPlays.md#what-plays) |
| 13 | m03a1314, then the demo end | `v03p12a` | The save prompt, "The demo ends here. Look forward to updates!", the title |

The Relic Fragment is a ground object (EoS `GROUND/g01p01a1.wan`, ornament
`relicfragmentp`, object kind `SKY_OBJ_RELIC_FRAGMENT`): at the guild grate
the partner sets it down at (30, 23) with the treasure sound and picks it up
again after the close-up (m01a0104: `supervision_Acting(2)` /
`supervision_RemoveActing(2)`; gs178 group 6, sector 2, removed on cue 9); it
falls on the sand when Zubat rams the partner and is gone when Zubat grabs it
(m01a0208), and it lands in front of the heroes when Zubat throws it back in
the Pit (m01a0701).

The `SKY_CUTAWAY_*` picture ids are fixed numbers (`include/sky_story.h`):
when the storm cliff's two CGs were removed, ids 2 and 3 were left empty
instead of moving the later pictures down, so scene data built against the
old list (a partly rebuilt ROM) still names the same picture. Id 5 had
become the sunset sea, which a stale object showed in place of the Relic
Fragment close-up.

The two totem poles beside the guild entrance are ground objects too, not part
of the map: EoS places them from the level's `SCRIPT/G01P01B/enter.sse`
(`t01p01a1_174` at tile (18, 22.5), `t01p01a3_176` at (42, 22.5), hitbox 2x1),
and they stay up through the cutscene. They are converted from
`GROUND/t01p01a1.wan` and `GROUND/t01p01a3.wan` (32x64, two 32x32 pieces each)
with `convert_eos_wan_to_ax.py ornament ... totempole1|totempole2
--own-palette`: ornaments `totempole1p`/`totempole2p` on their own EoS
palettes `totempole1c`/`totempole2c`, which load into the two ground
extend-palette slots (OBJ palettes 13 and 14; object palette field
`0x125`/`0x126`). Object kinds `SKY_OBJ_TOTEM_POLE_1`/`_2` (70, 71) are past
the end of the vanilla `gGroundObjectTypes` table, so
[`src/ground_object.c`](../../src/ground_object.c) gives them type 1 (a plain
prop, no flags) from `sSkyGroundObjectTypes`. m01a0104 (group 6, sector 0 of
`events/sky/scenes/sky_d01p01_scenes.scene`) places them at EoS's positions; they are drawn over the
map like other sprites, and Koffing passes in front of the left one as in EoS.

`tools/add_sky_ornament.py` does every step of a new object at once. It also
takes `md:N` for monster.md entry N's sprite (an EoS actor drawn as an
object, such as the camps' Kangaskhan Rock, `md:554`) and `--red-palette [N]`
to map it onto one of Red's overworld palettes instead of an extra object
palette. The object converter reads each piece's tile number from the WAN
itself: a piece with no image of its own (a mirrored half) draws the tiles it
points at, which skytemple's reader does not give (Fogbound Lake's water,
v10p03c1). Objects converted before that and with such pieces were
reconverted: crystalway (d16p31a9: the lightning's mirrored arms were
missing), dinner (g01p06b1: the side plates showed pink berries instead of
EoS's green and yellow) and geyser (v05p03a1).

Losing in Beach Cave plays m01a0301 on the beach ("Ouch! We didn't do too
well...") and goes straight back in; the re-fight uses m01a0501's text.

Dialogue uses EoS's box, measured on the DS (Sky UI style): 52 px tall with
5 px bevelled frames and EoS's rounded corners (a 7-tile window from row 12,
2 px left transparent above and below, so the bottom margin is 10 px as on
the DS; corner tiles in `graphics/custom/ui_style/sky_story_chrome.png`,
frame blues measured from EoS), text 4 px below and 6 px right of the frame's
inner edge, 13 px between lines; portraits have EoS's 4 px frame, 14 px above
the box,
bottom portraits kept just above the box, and a full box clears for the next
page instead of scrolling (`sSkyTextbox` in
[`src/string_format.c`](../../src/string_format.c)). The box is narrower than Red's and
speaker names vary, so a line that would run past it wraps at its last space
and the rest joins the next line (`SkyWrapDialogueText`). The dungeon message box has
the same box; it keeps Red's 7-row window (an 8th would reach the minimap's
tiles), so when it is full it scrolls a line up before writing the next,
and the minimap's tilemap stops at row 11 while it is up. As in EoS,
windows in a dungeon are translucent (fill blended 10/16 over 6/16 of the
dungeon, measured on DeSmuME as 60% / 40%; `ToggleWindowBgBuffer` in
[`src/window_buffer.c`](../../src/window_buffer.c)); ground windows stay opaque (`LOG_*` in [`src/dungeon_message.c`](../../src/dungeon_message.c),
`sub_803EAF0` kind 3 in [`src/dungeon_vram.c`](../../src/dungeon_vram.c),
`UpdateBgTilemapForDungeonMap`).

Red puts a "gutter" tile in column 0 of the two text layers (BG0 tile 0x279,
whose first pixel column is palette 15 colour 3, black), so a 1-px black line
ran down the left edge of every screen with the text layer on. EoS has no
such line: the sky build leaves the column empty (`TEXT_LEFT_GUTTER_OFF` in
[`include/bg_control.h`](../../include/bg_control.h), used by `src/text_1.c`
and `src/text_3.c`). Check `no_left_edge_line`.

### Dungeon menus

The dungeon menus follow EoS's, measured on DeSmuME (Beach Cave savestate)
and from EoS's own window table (overlay 31 `DUNGEON_WINDOW_PARAMS_*`,
read from RAM with the pmdsky-debug symbols). EoS lays them out on its
32×24-tile bottom screen; the GBA has 30×20 tiles, so each window keeps
EoS's column and is 2 tiles narrower where it reaches the right edge, and
heights are trimmed to fit 160 px.

![Dungeon menus](images/sky_dungeon_menus.png)

- **Frames.** EoS menu windows have the dialogue box's frame: 7 px sides,
  5 px top and bottom frames 2 px in from the tile edge, with 1 px of fill
  inside. Every Sky-style window of the sky build uses it (the title menu
  too, as in EoS): the corners are the dialogue
  box's tiles and the top / bottom edge is chrome slot 0x2F8 (a spare
  all-white tile vanilla never draws; `menu_top` in
  `sky_story_chrome.png`), swapped in by `RemapSkyFrameEntry`
  ([`src/ui_style.c`](../../src/ui_style.c)). Fill and translucency are
  unchanged (60% fill in a dungeon). A speaker's dialogue box in a dungeon (cutscenes,
  talking to the partner) stays opaque, as in EoS (`gSkyDungeonTalkOpaque`).
- **Cursor.** EoS's arrow blinks 16 frames on, 16 off (Red: 8 / 8;
  `AddMenuCursorSprite_` in [`src/menu_input.c`](../../src/menu_input.c)).
- **Main menu** (B): EoS's options **Moves, Items, Team, Others, Ground,
  Rest, Exit**. Rest opens **Quicksave / Give Up** (Red's "Quicksave or Give
  Up", which EoS moved out of Others); Exit closes the menu. EoS: menu at
  (2,2), 6×12 tiles, 14 px per option; dungeon name at (11,4) 19×2 in orange;
  team info at (2,16) 28×6. GBA: menu (2,2) 6×9 with 10 px per option (the
  9 rows left above the info panel), name (11,4) 17×2 right-aligned with the
  info panel as in EoS (Red's was one column left and not aligned), info
  (2,13) 26×6. Option text 13 px in, cursor 1 px in; info values at EoS's
  columns (HP at 68, Belly / Money / Weather / Play at 160). The name uses
  the font's coral (slot 2), the closest colour to EoS's orange in the font
  palette (`SkyPrintOnMainMenu` in [`src/dungeon_main.c`](../../src/dungeon_main.c),
  `sSkyMainMenu` in [`src/dungeon_vram.c`](../../src/dungeon_vram.c)). The
  sky build uses this menu in either window style.
- **Titled submenus** (Items, Team, Moves, Others, Rest): one box with the
  title 8 px in, EoS's separator 12 px under it (2 px in from each side,
  black shadow), options from 18 px down, 13 px in, 12 px apart (EoS 14 px
  on its taller screen; `SKY_MENU_*` in [`include/ui_style.h`](../../include/ui_style.h),
  the separator in `PrepareTextbox_8008C6C`, [`src/text_2.c`](../../src/text_2.c)).
- **Others**: Options, Message log, Mission objectives, Recruitment search
  (when recruiting is on), Dungeon hints; 13 tiles wide as in EoS.
  EoS's Window and Map entries are left out: Red has no separate screens for
  them (Options holds the window colour and map settings).
- **Items** (the Treasure Bag), measured on melonDS in Beach Cave (a copy of
  the ROM whose New Game jumps to `main_EnterDungeon`, items written into
  `BAG_ITEMS`) and from overlay 31's window table (list (2,2) 18 wide):

  ![EoS's Treasure Bag (left) and the demake's](images/sky_treasure_bag.png)

  - "Treasure Bag", 18 tiles wide, 8 items a page, 12 px apart from y 16;
    names 21 px in. Pages as "(1/2)" at the title's right, its last pixel
    2 px from the window's edge as in EoS, instead of arrows (Red's held-item
    and Ground pages count).
  - Entries are EoS's `[CS:I]%s[CR][CS:V](%d)[CR]`: the name in EoS's item
    colour, light pink F8C8C8, and a stack's count in cyan right after it,
    "Stick(9)" (Red: white "Stick 9"). The pink is the font's slot 11, which
    the sky build sets to EoS's colour (`SKY_ITEM_PINK_*` in
    [`include/palette_owners.h`](../../include/palette_owners.h); Red's PMD2
    colours had FF77C7); EoS's log uses the same colour for item names. Like
    EoS, only TMs and orbs have an icon before the name (a font glyph);
    other items have none.
  - Under the entries, EoS's separator (12 px under the last entry's top) and
    its row of touch buttons 3 px under it: the list button 4 px in, the page
    arrows when there are pages, close 3 px from the right. They are font
    glyphs made from EoS's `FONT/markfont.dat` tiles 18, 11, 14 and 15
    (charmap `SKY_ICON_*`, `GetSkyIconChar` in
    [`src/custom_graphics.c`](../../src/custom_graphics.c)). The box is 16
    tiles tall to hold them.
  - EoS's one-line item description box under the list is left out: the
    GBA's screen has no room for it next to an 8-item list.
  - "Pokémon": the PMD2 font has no accented letters, so é is Red's glyph,
    whose letter sat 1 px under the PMD2 lowercase and lost its bottom row in
    a one-line box; the sky build draws Red's à..ÿ 1 px higher
    ([`src/text_2.c`](../../src/text_2.c)).
  - The sheet's punctuation band sits one row below the letters' baseline;
    [`tools/gen_pmd2_font.py`](../../tools/gen_pmd2_font.py) lifts the low
    marks (comma, period, exclamation, question and the inverted pair) onto
    it, while the high quote marks stay on the top row.
- **Team**: the team name as the title ("????" before the team is named,
  as EoS shows in chapter 1; Red drops the title then), 15 tiles wide, no
  leader star, hearts at 81 px, and EoS's role window under the list: "Team
  Leader" or the member's tactic.
- **Moves**: "X's moves" with the member as "(1/2)" at the title's right
  instead of arrows.

EoS's touch-screen row at the bottom of each submenu (separator, ◀ ▶ and
the close / sort icons) is not drawn: it has no GBA use and no art in Red.

The Krabby bubbles (EoS's `supervision_SpecialActing` 4/5 effect; spawn
points, sizes and velocities measured frame by frame in EoS: down-right from
the Krabby mouths on the sand, up-left at sunset, a slow leftward drift on
the beach) drift
over the two Krabby scenes, the sunset beach and the sunset-sea cutaway:
`SKY_BUBBLES(mode)` in scripts, OBJ sprites captured from EoS's OBJ layer
([`src/sky_bubbles.c`](../../src/sky_bubbles.c),
`graphics/custom/sky_bubbles/`). Bubbles hide behind open windows, since EoS
shows text on the other screen. The same effect draws the rain over the
storm (`SKY_BUBBLES_RAIN`: the stormy sea, m01d0112, and the cliff,
m01a0102). Both EoS scenes use the same `EFFECT_VERY_HEAVY_RAIN`, a 3D-layer
effect, measured in DeSmuME with only BG0 shown: about 146 streaks on the
256x192 screen, 18–72 px long (median 36), 26.5° from vertical (dx/dy 0.5),
falling 7 px down and 3.5 px right a frame, added as rain + half the picture
(every rain colour: background weight 0.5). The demake tiles the screen with
three 64x64 sheets cut from EoS's own streaks (screen cell (c, r) shows
sheet (c + r) % 3, which wraps seamlessly; `graphics/custom/sky_rain/`,
built by [`tools/make_sky_storm_fx.py`](../../tools/make_sky_storm_fx.py)
from a capture of that layer, `eos_rain_layer.png`) and scrolls them at
EoS's speed: 20 semi-transparent 64x64 OBJs, blended 16/16 over 8/16 of the
picture, which is EoS's formula. No BG is a first blend target while it
rains (the waves would blend into the sky), and the weights also go to
`gUnknown_2026E4E`, which `ToggleWindowBgBuffer` reloads into BLDALPHA every
frame (before, it reset them to 16/0 and the streaks were drawn opaque);
the previous settings come back when the rain stops. Converted maps keep EoS's palette animations
(the sea shimmer, the sunset glitter, the Pit water) and, on maps that fit
VRAM, EoS's BPA tile animations: the storm-sea waves (`EV0101A1.bpa`) and
the guild torches (`EG0101B1.bpa`), in RT's BPA slots.

Connected CGs pan instead of cutting: where EoS shows a top-screen CG right
above the scene (the sky over the beach, the dusk clouds over the guild), the
demake shows the CG and eases down into the scene. The storm cliff instead
fades out and the stormy sea fades in, as the two screens fade on the DS. The 240x320 pictures come from
[`tools/make_sky_cutaway_scrolls.py`](../../tools/make_sky_cutaway_scrolls.py)
(`graphics/custom/sky_scrolls/`: the CG over a capture of the scene's first
view, with the player's Pokémon replaced by the rendered map; between them
the map from its top edge, so the tent is whole under the guild's sky, as on
the DS); the pan ends on exactly the map's first view and the scene is shown
at once, without a fade; the tiles
stream through a 21-row ring in the cutaway's VRAM (`ScrollConnected` in
[`src/sky_cutaways.c`](../../src/sky_cutaways.c)).

The pan hands over to the map without black or garbage frames: the map's
rebuild reuses the cutaway's VRAM, so the pan ends on an exact cover of the
map's first view (`<pair>_cover.{tiles,tilemap}`: the map's two layers as
BG0 = front and BG1 = back, using the map's own tiles, flips and palettes)
and keeps it up for a few frames while `GroundMap_Select` rebuilds BG2/BG3
(`ShowCover` / `SkyCutaway_UpdateCover`; `gSkyCoverActive` lets BG1 show
outside the text windows, see `REG_WINOUT` in
[`src/cpu.c`](../../src/cpu.c)). While the cover is up its layers take BG2 /
BG3's priorities (`src/reg_control.c`), OBJ stays on and the actors are drawn
at the cover's view, so nobody blinks out; the priorities come back one frame
after `ShowWindows` has replaced the cover. The cover's view (`CAM_X/CAM_Y` in
`src/data/sky_scrolls.h`) must equal the map's real first view, found by
matching `<pair>_bottom.png` (a capture of that view) against the map; the
beach's is (166, 88). Mid-scene CGs (the Relic Fragment, the
sunset sea) fade out of and back into the scene. The scene's actors are on
screen during the pan (the hero lying on the sand, the partner at the
grate): the pan draws them each frame with the ground camera at the map
position the picture shows (`SKY_SCROLL_<PAIR>_CAM_X/Y`,
`SkyGroundSprite_DrawActors` in [`src/ground_sprite.c`](../../src/ground_sprite.c)),
after unfading the ground palettes the scene's `FADE_OUT` darkened.

The storm voices follow m01a0101: EoS's thunder (`SE_NUM_EVENT_MAIN01_THUNDER_01/02`,
Red ids 461/467) with each white flash, and after "Waaaaaah!" (`..._WARP`,
id 488) a 90-frame white-out with the text box up, a hold on white, then
black before the cliff, whose lightning plays the same thunder.

Between the white-out and the cliff, EoS plays `V01P07B/m01d0112` (the
unionall runs it between m01a0101 and m01a0102): the stormy sea on the
bottom screen. Its script, with the timing measured in DeSmuME (frames from
the start of the fade in, F):

| EoS | Frame | Demake |
|---|---|---|
| `sound_Stop()`, `back_SetGround(LEVEL_V01P07B)` | about F−47 | `BGM_STOP`, `SELECT_MAP(MAP_SKY_STORM_WAVES)` (60 frames of black) |
| `bgm_PlayFadeIn(BGM_STORM, 160, 256)` | F−7 | `BGM_FADEIN(160, MUS_SKY_STORM)` |
| `screen_FadeIn(1, 60)` | F | `FADE_IN(TRUE, 60)` |
| `SetAnimation<object V01P07B1_192>(18)` | F+119 | `SKY_STORM_BOLT` |
| `screen_FadeOut(1, 30)` | F+359 | `FADE_OUT(TRUE, 30)` |

There is no `se_Play` in the scene (hooked `PlaySeByIdVolume` and the other
SE / BGM entry points in DeSmuME: the only calls are the BGM stop, the
storm BGM at F−7, and the cliff's own `bgm_PlayFadeIn(BGM_STORM, 0)` and
thunder `se_Play(6401)` after it). The sound of the sea is the storm BGM
(wind and rumble, EoS bgm0101) fading in. The demake used to fade the BGM
out at the white-out and keep the sea silent until the cliff; it now
restarts it at F−7 as EoS does, and the cliff's `BGM_FADEIN(30,
MUS_SKY_STORM)` leaves the playing song alone (EoS's level runs on with no
break there either). Recorded with `sndshot`: silence from the white-out to
F−7, then the BGM from −46 dB rising to about −21 dB RMS, unbroken into the
cliff.

The waves (front layer, with their 6-frame BPA animation) roll under a
cloudy sky (back layer, palette animation flickering grey to brown), dark
clouds hang over it, the rain falls, and the view pans left at 0.4 px a
frame (EoS: 48 px in 120 frames, from x 342 to 187).

The lightning is the cloud object's WAN (`GROUND/v01p07b1.wan`) animation 1,
played once (118 frames; WAN frame 0 is the dark clouds, 1–3 the hidden
cloud above the view lit from below with a spark, 4 a lit puff and lit
rims, 5 and 6 a bolt from the puff into the sea):

| From F+ | Frames | WAN frame |
|---|---|---|
| 119 | 2 | 4 |
| 123 | 4 | 4 |
| 151 | 2, 2, 2, 2, 2 | 4, 1, (dark 4), 1, 2, 3, 1 |
| 209 | 2 | 4 |
| 211 | 22 | 5 and 6 alternating every 2 frames (the bolt, map x 365–400, from the puff at the top of the view to the waves) |
| 233 | 2 | 4 |

The sky's palette animation flashes brown at F+90, 122, 150, 210, 242, 270,
330 and 362 (a 120-frame cycle), so the lit frames land on its flashes.
There is no screen flash and no thunder SE. The demake
([`src/sky_storm.c`](../../src/sky_storm.c)) plays the same animation: a
lit frame turns the two baked cloud colours to EoS's lit body colours
((16,24,24) → (0,8,8), (40,40,48) → (0,48,24), BG palette 1) and draws the
rest of the frame (yellow light, puff, bolt) as up to 33 OBJs placed in map
pixels, cut from EoS's own frames (captured from DeSmuME's OBJ layer in map
coordinates, `graphics/custom/sky_storm/lit_1..6.png`; OBJs, tiles and the
14-colour palette built by `tools/make_sky_storm_fx.py`:
`graphics/custom/sky_storm/bolts.png`, `src/data/sky_storm_bolts.h`). Each
frame's tiles (up to 201) are uploaded into whichever of two VRAM slots
(OBJ tiles 0x100–0x292) the displayed OAM does not use; OBJ palette 15. OBJ
palette 15 is the text arrow's, the emotes' and the dungeon map dot's in
other scenes, so `sky_storm.c` saves it before the bolt and puts it back when
the bolt ends. The same goes for OBJ tiles 0x100–0x292, which hold the
ground emotes (the anger mark etc.): they are kept in a heap buffer during
the bolt (no bolt if the heap has no room) and restored after it. The
bolt's foot is behind the waves (OBJ priority 3 below map row 160), as in
EoS. `SKY_MAP_PAL_RESTART` restarts the map's palette animation at F−7 so
the GBA's sky flashes on the same frames as EoS's; measured on the GBA, the
flashes and the lit frames fall on exactly EoS's frames. The OAM budget in
the scene: 20 rain OBJs + at most 33 lightning OBJs. The demake plays it on `MAP_SKY_STORM_WAVES`: the view
starts at map (350, 64), 8 px right of EoS's so the 240 px screen keeps
EoS's centre, 64 px down so the 160 px screen shows the sky's lower half and
the waves, and `SKY_CAMERA_MOVE_X(-154, 102)` pans it. `SKY_CAMERA_SET(x, y)`
places the view's top-left at once (`SkyCamera_SetView`); the map loads
hidden for 5 frames, since a freshly loaded map's palettes are unfaded.

Zubat and Koffing walk in from off screen at the guild as in m01a0104: the
camera follows the partner 104 px down, the two spawn above the view, and
`SKY_CAMERA_MOVE(dy, speed)` (`SkyCamera_MoveBy` in
[`src/code_809D148.c`](../../src/code_809D148.c)) raises the camera 88 px
while they walk to their marks. Both carry lives flag `0x80000` (EoS
`SetOutputAttribute(8)`), the higher OBJ priority, so they are drawn over the
guild's bushes.

EoS's `SetAnimation` ids match Red's ground animation ids for the common
ones (2 still, 5 walking in place, 11 surprised/hurt, 12 attack), so the
scenes copy EoS's: the hero's `CORO_EXPLANATION_FUNC` (walking in place for
45 frames) when telling the partner they are human, backing off with feet
moving, the partner knocked back, Zubat's tackle.

The DS second screen has no GBA equivalent, so its art (sky panoramas, the
storm cliff, the Relic Fragment close-up, the animated sunset sea) is shown as
full-screen cutaways in the middle of scenes (`SKY_CUTAWAY(id, frames)`,
[`src/sky_cutaways.c`](../../src/sky_cutaways.c)).

### The storm cliff

EoS's m01a0102 shows Sharpedo Bluff (`v01p02a`) on the top screen over the
sea (`v01p01a`) on the bottom one. `v01p02a` is two 288x216 pictures side by
side, the cliff in the dark and the cliff lit by lightning, and the script
flashes by jumping the top screen's camera between them
(`camera2_SetPositionMark`: the DS screen shows the picture from (0, 0) in
the dark and from (287, 0) when lit). Nothing flashes white and no palette
changes. Over the lit picture, object `V01P02A1_181` plays its bolt
(`SetAnimation(17)`): four frames, yellow on five colours. The sea screen
does nothing in time with the flashes (waves and rain only).

Recorded in DeSmuME frame by frame (frame 0: the first frame the cliff is
visible; the top screen fades with the DS master brightness, read from the
register, in sixteenths):

| Frames | EoS |
|---|---|
| 0–27 | `screen2_FadeIn(0, 30)`: darkening 15, 14, 14, 13, 13, 12, 12, 11, 11, 10, 10, 9, 9, 8, 8, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1 |
| 28–151 | the dark cliff |
| 149 | `se_Play(6401)`, thunder |
| 152–153 | lit (2 frames) |
| 154–158 | dark (5 frames: `Wait(2)` and the frames EoS takes to load the sound and the bolt object) |
| 159–192 | lit, with the bolt: none 4, frame 1 for 2, none 1, frame 2 for 6, none 1, then three times (frame 3 for 2, frame 4 for 2, none 1), none 5 more (34 frames) |
| 193–242 | dark (`Wait(50)`) |
| 242 | `se_Play(6401)` |
| 243–244 | lit (2 frames) |
| 245–246 | dark (2 frames) |
| 247–280 | lit, with the same bolt animation |
| 281–373 | dark (`Wait(90)`) |
| 374–429 | `screen2_FadeOut(0, 60)`: darkening `(frame - 370) * 16 / 60` |
| 430 | black |

The demake plays the same 431 frames (`ShowStormCliff` in
[`src/sky_cutaways.c`](../../src/sky_cutaways.c); `SKY_CUTAWAY_STORM`'s frame
count is not used). Both pictures are in VRAM at once as EoS's own 4bpp
tiles and 14 palettes (837 tiles at 0x6000: the dark picture on BG3, the lit
one on BG2 over it, the layer mode EoS's opening uses), so a flash is one
tilemap copy in a vblank, with no decompression in between. The GBA shows
the middle 240x160 of the DS screen ((8, 16); the lit layer is scrolled 7 px
because EoS's lit view starts at 287, not 288). The fades use the DS
formula on the 5-bit palette, `c - c * d / 16`, and the rain's palette
follows. The bolt is 16x16 OBJs (at most 27) from captures of EoS's OBJ
layer, OBJ palette 15 and OBJ tiles 0x100–0x21F, both saved before and put
back after (the ground emotes and the UI palette live there). Thunder is
SE 461 on frames 149 and 242. Before, the demake showed two flashes of
2 white frames, 4 lit, 2 white and 6 lit (the lit picture was decompressed
between them), 80 and 40 frames apart, with no bolt, and a 32-frame fade.

[`tools/make_sky_storm_cliff.py`](../../tools/make_sky_storm_cliff.py)
(`tools/make_sky_storm_cliff.py EOS.nds`) writes
`graphics/custom/sky_storm_cliff/` (`cliff.tiles`, `dark.tilemap`,
`lit.tilemap`, `cliff.pal`, `bolt.tiles`, previews `dark.png` / `lit.png`)
and `src/data/sky_storm_cliff.h` from the ROM and from `bolt_1..4.png`, the
bolt's four frames as captured (DS screen coordinates).

---
