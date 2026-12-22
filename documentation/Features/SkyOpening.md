# Sky demake: Title screens and the opening

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Title screens

[`tools/make_sky_title_screens.py`](../../tools/make_sky_title_screens.py)
writes `graphics/custom/sky_title/`:

- The original DS boot splash screens (Nintendo logo and ESRB notice,
  `BACK/n_logo.bgp`, `BACK/w_esrb.bgp`), converted locally at build time from
  the user's own Explorers of Sky reference image.
- The copyright notice: EoS's 2009 one (its two screens' text, one under the
  other), shown after the companies' logos (`SKY_CUTAWAY_COPYRIGHT` in
  `DEMO_02`). The sky build's logo screens (`gs226`) stop before Red's 2006
  notice.
- The title card: the bottom screen of EoS's title, the cave of level
  **V03P07A** with its sprites (the green emblem, "EXPLORERS OF SKY"), and the
  "Pokémon Mystery Dungeon" logo of the top screen (level **S13P01B**) shrunk
  to 150 px above them. The sprites sit 17 px lower than on the DS to make
  room. As in EoS, the opening's song ends under it and the title is then
  silent; after START in the opening it is silent from the start. Left alone
  for 2000 frames (33 s, EoS's wait) it fades to the top menu, where the
  menu's own theme starts.
- "PRESS START" (`press_start.png`, the DS's own sprite) is OBJ tiles with its
  own OBJ palette over the card, and blinks by being drawn or not (32 frames
  on, 32 off), so the card's tiles and palette never change.
- What EoS only composes at run time (the two notices, the bottom screen and
  its sprites) is captured from the running game by
  [`tools/sky_title_capture.py`](../../tools/sky_title_capture.py)
  (melonDS): `copyright_*.png`, `title_bottom*.png`.
- The main-menu backgrounds: the ten CGs EoS shows on the DS top screen
  during its top menu (`BACK/s09p01a`–`s09p10a.bgp`), scaled to 240×180 and
  cropped to the middle 160 lines; one is picked at random each time
  (`CUSTOM_TITLE_BG_COUNT` 10 in the sky build).

All of these are full-colour 8bpp pictures on BG3 (not 16-colour 4bpp
art): up to 239 colours each, palette 15 (indices 240–255) stays the font's,
and the menu windows draw over them on BG0/BG1 as before. The palette is picked
in the GBA's 15-bit colours (`quantize_gba` in
[`tools/convert_title_backgrounds.py`](../../tools/convert_title_backgrounds.py): exact
when a picture has 239 GBA colours or fewer, else median cut refined by
k-means). A 24-bit median cut wasted entries on shades the GBA shows as one
colour: the CGs showed 112–217 colours (fewer than EoS's own 121–203) and the
title 146. Now the CGs show 236–239 colours, 3–7 dB closer to the scaled EoS
pictures, and the title 234. The sky build also gives this art all of VRAM
0x6000–0xF7FF (`TITLE_BG_8BPP_MAX_TILES` 608, `include/bg_control.h`; 600 in
the vanilla build), so a picture with 600 different tiles plus the blank one no
longer has a tile merged into a look-alike.

The story cutaways (`tools/make_sky_cutaways.py`), the scroll-down pictures
(`tools/make_sky_cutaway_scrolls.py`) and the chapter cards
(`tools/make_sky_chapter_cards.py`) use the same `quantize_gba` and 608-tile
budget. Their EoS sources have 16–216 GBA colours and at most 586 tiles, so
they were already shown exactly and look the same; the shared quantizer keeps
future, richer pictures exact.

`DEMO_02`/`DEMO_03`/`DEMO_04` (`src/data/ground/ground_event_data.h`) call
`SKY_CUTAWAY_BOOT_SCREENS` / `SKY_CUTAWAY_OPENING` / `SKY_CUTAWAY_TITLE_SCREEN`
instead of Red's intro movie and logo map. (`ground_event_data.h` keeps
Red's line count in its `SKY_STORY` blocks: its `DEBUGINFO` lines take
`__LINE__` up to the next `#line`, and an extra line changes the vanilla ROM.)

The menu windows use EoS's green top-menu frames whatever the window-colour
option (`SetUiStyleFrameColorOverride`, [`src/ui_style.c`](../../src/ui_style.c),
set while the main menu is open) and, like EoS, are sized to their longest entry.

The top menu follows EoS ([`src/main_menu2.c`](../../src/main_menu2.c),
`#ifdef SKY_STORY`): **New Game / Other** without a save, **Continue / Other**
with one. EoS's Revive Team, Awaiting Rescue, Friend Rescue and Wonder Mail S
are not there: Red's friend rescue and Wonder Mail are left out of the sky
build (see [Red-only systems left out](SkyBuilding.md#red-only-systems-left-out)), and with
them no SOS or A-OK mail can exist. **Other** opens a second window: Adventure Log, Achievements (if
on), Trade Items, Delete Save Data, Sky Jukebox, CG Gallery, Exit. The descriptions are EoS's, with the
DS-only parts (wireless, Nintendo WFC) replaced by the GBA's link cable.

![EoS title card and top menu](images/sky_title_menu.png)

### The opening

EoS boots into an opening movie (`unionall.ssb` coroutine `DEMO_02`) before
its title. Its first scene, `SCRIPT/S13P02A/t02a0201.ssb`, is the one with
Shaymin: the sky with the sun and a lens flare on the top screen, a white
flash, then the camera pans down level **S13P02A** (the sky over a
landscape, 256x576 across the two screens) while Shaymin (Sky Forme) flies in
from far away towards the camera and up past it, trailing Gracidea petals,
to "Pokémon Exploration Team Theme" (bgm0001). START skips it (a 30-frame
fade). Thirteen more scenes follow it ([below](#the-rest-of-the-opening)).

[`tools/make_sky_opening.py`](../../tools/make_sky_opening.py) converts it
from the ROM into `graphics/custom/sky_opening/`:

- `sky.tiles` / `sky.pal`: the level's two layers (layer 1 the sky, lines
  0-263; layer 0 the land) as one picture, the middle 240 of its 256 columns
  and its top 528 lines, as raw 8bpp tiles (30 a row) with its 163 colours.
- `flare.png`, `shaymin.png`, `petals.png`: the objects `GROUND/s13p02a1.wan`
  (the lens flare, 15 frames), `s13p02a2.wan` (Shaymin, 110 frames from a dot
  to 200 px) and `s13p02a3.wan` (the petals, 75 frames): their WAN fragments
  as OBJ tiles (8 px wide, stacked in OBJ 1D order; the build makes the
  `.4bpp` / `.gbapal`), and `src/data/sky_opening.h` with every frame's
  pieces (offset, shape, size, tiles: the DS and the GBA have the same OBJ
  shapes, so each WAN piece is one OBJ) and the frame sequences the script
  plays (`SetAnimation` 18 for the flare, 17 for Shaymin and the petals).

[`src/sky_opening.c`](../../src/sky_opening.c) (`SKY_CUTAWAY_OPENING`, a
sky-only source) plays it. The picture streams onto BG3 a tile row at a time
like the connected CG pans (`SkyCutaway_LoadScrollRow`); the objects are OBJs
whose tiles go each frame to the half of OBJ VRAM not on screen (two 512-tile
halves; at most 283 tiles a frame). Timing, in frames from the start of the
fade-in, measured in DeSmuME frame by frame with the BG layers off:

| Frames | EoS | GBA |
|---|---|---|
| 0-16 | `screen_FadeIn(1, 15)`; the flare (frame 0) is up | the same |
| 34-65 | `screen2_WhiteOut(0, 15)` and back: the top screen goes white | the whole screen (the GBA is showing the top screen's sky) |
| 74 | the flare plays frames 1-13 as the camera starts moving | the same |
| 80-376 | `MovePosition(0.5)`: the camera moves down 148 px | from the sky, eased (smoothstep) down to the bottom screen's middle 160 lines by frame 200, then EoS's 0.5 px a frame |
| 215-313 | Shaymin: WAN frames 1-99, one a frame, at level (176, 324) | the same |
| 290-375 | the petals: frame 0 for 12 frames, then 1-74, at (180, 324) | the same |
| 387-447 | `screen_FadeOut(1, 60)` | the same; the music plays on |

The DS shows 256x384 at once; the GBA starts on the top screen's sky (the sun
and the flare at level (180, 88)) and ends on the bottom screen, so Shaymin and
the petals cross the ground exactly as in EoS (the comparison: every
Shaymin frame lands on the same spot of the land). EoS draws the flare every
other frame against an empty frame (its half transparency); the GBA blends it
8/8 as a semi-transparent OBJ (`BLDALPHA`, set every frame as the rain does).
Data: 127 KB of picture tiles, 35 KB of OBJ tiles, 15 KB of piece tables.

#### The rest of the opening

EoS's opening does not stop after Shaymin. `DEMO_02` runs thirteen more
scripts, each on its own level, all to the one song, and only then shows the
title (`DEMO_03`, `T02A0501`). The song is bgm0001 "Pokémon Exploration Team
Theme": 130 bpm, 48 ticks a quarter (104 a second), 8160 ticks, no loop. It
carries seven signals (SMDL event `0xF6` on track 1 at ticks 864, 1536, 2304,
2784, 4704, 6624 and 7968). Seven scripts start with `WaitBgmSignal()`, so
those scenes start exactly on the music. Measured in DeSmuME from a cold boot
with no input (frames from power-on, EoS starts the song at about frame
700):

| # | Script | Level(s) (top / bottom) | What | EoS frames | Starts on |
|---|---|---|---|---|---|
| 1 | `t02a0201` | S13P02A (both screens) | Shaymin over the land (above) | 692–1137 | the song's start |
| 2 | `t02a0202` | S13P03A | Lapras swims under Wingull; the sea scrolls, the camera moves | 1196–1484 | signal 1 |
| 3 | `t02a0203` | S13P04A / S13P04B | the treasure CG: chest, letter, map, Wonder Orb, bag, both screens panning | 1583–1973 | signal 2 |
| 4 | `t02a0204` | S13P05A | the Time Gear sinks into the forest, a green glow, white-out | 2031–2216 | signal 3 |
| 5 | `t02a0205` | S13P01A / S13P06A | the logo (top) over the hero and partner walking (bottom), "EXPLORERS OF SKY" fades in | 2300–2668 | signal 4 |
| 6 | `t02a0301` | P15P01A (bottom) | Bidoof and his family (the logo stays on top from here to 9) | 2716–2884 | |
| 7 | `t02a0302` | P26P01A | Team Charm's pose | 2935–3089 | |
| 8 | `t02a0303` | P08P01A | Grovyle and Dusknoir in a ring of Sableye | 3142–3312 | |
| 9 | `t02a0308` | V24P05A | the hero and partner on Lapras under the floating island; white-out | 3405–3542 | signal 5 |
| 10 | `t02a0309` | V10P03C (both) | Volbeat and Illumise dance at Crystal Lake | 3629–3823 | |
| 11 | `t02a0310` | V26P07A (both) | Dialga; the camera flies up into the night sky | 3882–4021 | |
| 12 | `t02a0311` | S13P07A / S13P08A | the hero and partner find the treasure box in the forest; light, white-out | 4112–4401 | |
| 13 | `t02a0401` | S13P06A (both) | the guild marches across the field | 4510–4867 | signal 6 |
| 14 | `t02a0402` | S13P09A (both) | everyone gathers on the hills; the camera rises to the sky and the flare; white-out (30 frames from 5151, both screens all white from 5181) | 4935–5182 | |
| — | `t02a0501` | S13P01A / V03P07A | the title: logo, "EXPLORERS OF SKY", PRESS START, fading in from white (15 steps, 5282–5296) | 5283– | signal 7 |

The song ends at tick 8160, frame 5394, under the title, about 110 frames
after the title appears; the title then stays silent. After 2000 frames
`t02a0501` fades to the top menu (the fade starts near frame 7400), and the
top menu's song (`B_SYS_MENU`) starts there, at about frame 7600. START
during a scene of the opening fades the song out (about 60 frames) and goes
to the title, which is silent from the start (measured in DeSmuME: the song's
sequence pointers stop; START at frame 1000 or 1500, the title up by 1200 /
1700). Between two scenes START does nothing. EoS never plays bgm0130
"Title Theme" here.

The GBA does the same: the song rings out about 250 frames into the title
(the converted song ends with its last notes' release), then
silence until START or the 2000 frames are up (`SKY_CUTAWAY_TITLE_SCREEN,
2000` in `DEMO_03`; it was 3600, a minute of silence), then the top menu and
its theme.

The GBA plays all of it (but scene 5's logo screen) after the Shaymin scene, in EoS's order, with the song
unbroken: `SkyOpening_Play` no longer fades the music at the end of the
Shaymin scene, `DEMO_03` no longer switches to the title theme, and the title
fades in from white (`gSkyTitleFromWhite`, `TitleFadeFromWhite` in
[`src/sky_cutaways.c`](../../src/sky_cutaways.c)) when the opening ran to its
end. START (or A) skips to the title at any point: a 30-frame fade of the
picture and the song, then the silent title.

**The white-outs.** EoS ends four scenes by whitening its screens with the
master brightness until both are white all over, holds that, and fades the
next scene in from it (measured in DeSmuME, frames from power-on):

| Scene | White-out | All white | Next scene fades in from white |
|---|---|---|---|
| 4, the Time Gear | 2159 (bottom screen, 30 frames; top, 60) | 2216–2300 | 2301 (the logo) |
| 9, the island | 3513 | 3542–3629 | 3630 (Crystal Lake) |
| 12, the forest | 4372 | 4401–4510 | 4511 (the march) |
| 14, the hills | 5151 (30 frames) | 5181–5281: 102 frames | 5282 (the title, 15 steps) |

On the GBA a frame in which EoS shows only white in the GBA's view is marked
in the data (frame flag 8). For such a frame every colour is set to white
(the BG and OBJ palettes and the backdrop) and the blend is switched off:
white blended with white by weights that do not add up to 16 is a shade
darker, so the forest's light (BG2 blended over the scene) never reached
white. The hold between two scenes keeps that. The hills scene was recorded
up to 5179, a frame before EoS reaches full white (brightness 15 of 16), so
the GBA held a pale picture of the sky for 102 frames and only then cut to
white: the recording now runs to 5182, and after the last scene the screen
is set white whatever the data says. The title then fades in from that
white: the card from (31, 31, 31) (it started a shade grey: 255 × 31 / 256),
and "Press START" with it (it came up from black: black letters on the first
white frames). Measured on the GBA: 102 frames with all 38400 pixels white,
then the title's first step, on the song's last signal.

**How it is converted.** Re-implementing EoS's ground engine for these
scripts (actors, effects, camera moves, scrolling layers, palette and tile
animation, OBJ blending) would be most of a game. Instead
[`tools/sky_opening_record.py`](../../tools/sky_opening_record.py) plays the
ROM in DeSmuME (py-desmume, a cold boot, deterministic) and records, frame by
frame, both screens with one layer at a time (BG2, BG3, OBJ; EoS's ground
mode uses no other BG layer here) and everything (for the fades), plus the
state: each visible OAM entry with its tile data, the BG and OBJ palette RAM,
the blend registers and the top engine's master brightness (DeSmuME's picture
after a frame shows the state of the frame before, so they are paired one
frame apart). [`tools/sky_opening_scenes.py`](../../tools/sky_opening_scenes.py)
turns that into GBA data, using only what EoS put on screen:

- **Background**: each GBA layer is one DS map layer of the top screen, the
  bottom one or both (EoS's continuous two-screen maps). Its frames are
  registered against each other (integer offsets: the camera and the layer's
  own back-scroll; colours compared as palette slots, so palette animation
  does not disturb it) and stitched into a "world" on the DS's tile grid (the
  phase where every tile fits one palette). Each world tile goes back to
  EoS's 4bpp indices and palette, so palette animation plays as in EoS from
  the recorded palette RAM. A layer whose content changes, not just moves
  (Crystal Lake's flames, the Time Gear's glow), gets a world per state
  ("version"); a layer that scrolls by itself is cut to one period and
  wraps.
- **Sprites**: every frame's OAM entries of both screens, piece for piece (the
  DS and the GBA have the same OBJ shapes and sizes), with their tiles
  deduplicated. The few 8bpp entries (EoS's extended palettes: shadows,
  sparkles) become 4bpp with the colours seen on screen.
- **Fades**: the top screen's master brightness is read; the bottom one's is
  found by matching the shown colours against the palettes faded by every
  level. On the GBA the palettes of each screen fade with that screen.
- **View**: the GBA shows 240×160 of the DS's 256×384: per scene, keyframes
  in `GBA_SCENES` (`tools/make_sky_opening.py`) for where the action is:
  the bottom screen for the single-screen scenes 6–9 and 12, a pan or a
  fixed window across both screens for the others. Scene 5 shows the logo
  (top screen) for its first 111 frames, then cuts to the hero and partner
  (bottom screen) with the logo over them: the "Pokémon Mystery Dungeon"
  logo, scaled to 152 px, as 44 16×16 OBJs with four 15-colour palettes
  picked per piece ([`tools/sky_opening_logo.py`](../../tools/sky_opening_logo.py)),
  at the top of the screen, and EoS's "EXPLORERS OF SKY" OBJs moved down 42
  lines to sit right under it, the title card's arrangement (`logo` and
  `obj_shift` in `GBA_SCENES`). The logo fades with the scene. Scenes 6–8
  (Bidoof, Team Charm, Sableye), where EoS keeps the logo on its top screen,
  do not have it: on one 240×160 screen it would cover Team Charm and the
  top of the ring of Sableye.
  ![The logo over the field](images/sky_opening_logo.png)
- **What EoS does not show**: a layer that is empty in the GBA's view in
  EoS (the island's white flash once it is over, the forest's light before
  it comes) is hidden for those frames; the stitched world would show it.
  A layer EoS blends (`BLDCNT`: the forest's light rays, BG2 over the scene
  with EVA 4–9) is blended on the GBA with EoS's weights, and its captures,
  darkened by the blend, are read back through the palette. The forest's
  rays grow: that layer has a world per different picture
  (`versions="frames"`).
- **A white-out that is complete**: a frame in which EoS shows nothing but
  white in the view is marked (see above).
- **Shadows** (EoS's 8bpp OBJs): each value's colour is the one most of its
  pixels show over the whole scene. Taken from the first frame, a shadow
  under a sprite got that sprite's colour (green under Grovyle, orange under
  the partner).

**Lapras's sea (scene 2) is EoS's map itself**
([`tools/sky_opening_map.py`](../../tools/sky_opening_map.py)). Stitched
from pictures like the others, it glitched: Lapras was a head alone for 40
frames, then nothing, then a lower half; its wake was missing or sat on its
head; the Wingull blinked out; the near sea was a flat band that reached up
to Lapras. Three things in `t02a0202` are unlike the other scenes:

- `back2_SetMode(6)` leaves **64 lines between the two screens**: the bottom
  screen shows the map 256 lines under the top one, not 192. What is in
  between is not drawn on either screen. Lapras takes 60 frames to cross it:
  the top screen keeps its head (the body's pieces are dropped once they are
  wholly below line 192), the bottom screen gets it all from frame 82; a
  Wingull is gone for 32 frames. The old conversion put the two screens
  together as if they touched.
- The far sea is **animated tiles** (`MAP_BG/s13p03a5.bpa`: 132 tiles, 8
  frames, frames 0 and 1 for two game frames each): rows of waves that slide
  2 to 12 px a frame. That is the "banded scroll": EoS writes its scroll
  registers once a frame, there is no line scroll.
- Both layers **scroll by themselves** (`back_SetBackScrollSpeed(-120, -6)`:
  the near sea 15 px a frame, the sky and far sea 0.75) while the camera
  rises 184 lines, one a frame (frames 24–207).

So the two layers come from `s13p03a.bma` / `.bpc` / `.bpa`: the map's own
tiles, flips and palettes as a tileset per GBA layer (452 and 219 tiles),
plus the 8 frames of the 132 animated ones; the palettes are the recorded
palette RAM (palette 10 cycles). Where everything is at each frame is a
model with the script's speeds whose phases are fitted to the recording and
then checked: drawn that way, both layers equal EoS's recorded pictures
pixel for pixel on all 217 frames without a fade (the tool stops if not).
The bottom screen's animated tiles run a frame ahead of the top screen's;
the GBA plays the bottom screen's.

The sprites are the OAM entries of both screens on one canvas with the gap.
Every piece is followed through the scene (17 pieces: all stand still in the
map). Where EoS leaves one out because it is off its screen (439
piece-frames: Lapras's body for 16 frames, its wake for 38, the foam under
it for the first 67, two Wingull for 31 and 32), it is put back where it
stands, its picture and bob repeating with the period of its animation
(the wake 42 frames, a Wingull 44), taken from the frames where EoS draws
it. (EoS restarts a sprite's animation when it comes onto the other screen;
the GBA carries the old phase through the gap.)

The view is in that canvas: it follows the camera at 0.65 of its speed, in
a straight line like the camera, from the near sea rushing under Lapras
(Lapras at the top of the screen) to the sky with the Wingull (Lapras
below the middle): Lapras sinks 64 lines. Between frames 47 and 229 the
GBA's picture equals EoS's in every pixel EoS draws (before that the top
screen's far sea is one animation frame behind the bottom one's).

![Lapras's scene: EoS's two screens with the gap and the GBA's view, the GBA before (top) and after](images/sky_opening_lapras.png)

`python3 tools/make_sky_opening.py EOS.nds [--check DIR]` re-records (into
`build/sky_opening_rec/`, about a minute on four cores) and rewrites
`graphics/custom/sky_opening/scenes/*.bin` and
`graphics/custom/sky_opening/scenes/baked.json` (what each blob was made
with), taking each scene's frames and view from
[`events/sky/opening.cfg`](../../events/sky/opening.cfg); the build makes the
scene table from those two (`tools/event_editor/opening.py`,
[EventEditor.md](../EventEditor.md#the-opening));
`--check` also writes, per scene, EoS's picture beside the converted data
drawn the way the GBA draws it.

**How it plays** ([`src/sky_opening.c`](../../src/sky_opening.c),
`OpPlayScenes`). BG2 and BG3 are 4bpp layers while the scenes play
(`gSkyOpeningBg4bpp`, [`src/reg_control.c`](../../src/reg_control.c)), each
a 32×22-tile ring (BG3: char base 1, tiles 64–767; BG2: char base 2, tiles
256–959: all of VRAM 0x4800–0xF7FF) that streams the cells coming into view;
a slot already holding a tile is not copied again (the versions of a layer
share their tiles, so an animation reloads only what changes). Nothing on
screen is written while it is drawn: the ring is one cell larger each way
than the 31×21 cells a view can touch, so a cell coming into view takes a
slot that is off screen, and a tile whose slot is on screen (an animated
tile changing in place, a jump of two tiles) is queued and copied in the
vertical blank, before the tilemap that uses it (up to 400 a frame). With
31×21-cell rings written straight away, the row or column leaving the screen
was overwritten while it was still shown (a band of wrong tiles at the
trailing edge of every pan), and an animated layer showed new tiles under the
old tilemap for a frame. The work memory (slot tables, the queue, the OBJ
cache) is 7 KB of heap while the scenes play. A layer can instead be a
**tileset** (Lapras's two): its tiles are copied once into the ring's slots
when the scene starts (the screen is one colour then), only tilemap entries
stream as it moves (15 px a frame costs 42 entries, no tile copies), and
its animated tiles are one block (132 tiles, 4 KB) copied in the vertical
blank when the animation's frame changes. Per frame: the view's place in each world, the palette set
and each screen's fade (written only when they change), the OAM entries
(tiles double-buffered in OBJ VRAM as in the Shaymin scene; a sprite whose
tiles are already in its place is not copied again, and the two halves
alternate by frames shown, not by scene frame: after a dropped frame the
tiles used to go to the half on screen, a frame of garbled sprites), the
blend (semi-transparent OBJs, or BG2) and the layers to hide.

The rings lie over the font and window-frame sheet (VRAM 0x4F00–0x5FFF:
tiles 0x278–0x2FF of char base 0, the corners and edges of every window).
`OpEnd` empties the two layers, sets the screen to one colour and calls
`ReloadFontSheet`. Without that every window after the opening (the top
menu, the quiz, the dialogue boxes) had noise for its frame, whether the
opening ran to its end or START skipped it after the Shaymin scene. START
during the Shaymin scene never reached the rings, which is why the suite's
other runs (A at frame 1800) did not show it.
Each scene waits for the m4a clock to reach the tick EoS starts it at
(`startTick`, from EoS's frames at 104 ticks a second); inside a scene a
frame that took longer than a GBA frame drops the frames it overran, so the
picture stays on the music (mostly during the fades at a scene's start and
end, where every palette changes every frame; the fade is computed a
palette row at a time straight into the palette buffer).
The title waits for the song's last signal (tick 3983), less the 27 ticks
(31 frames) it takes to give the layers back, go on to `DEMO_03` and unpack
the card (`OP_TITLE_LEAD_TICKS`; the screen is white all the while), and
fades in from white on the signal, as in EoS.

Data: 1.36 MB (`graphics/custom/sky_opening/scenes/`: BG tiles and maps,
OBJ tiles, OAM lists, palette sets, frames); EWRAM: about ten bytes (flags,
the scene counters for the tests, the work memory's pointer).

Not matched:

- Lapras's scene: the GBA's view moves at 0.65 of EoS's camera, so the sea
  sinks 64 lines where EoS's sinks 184 over two screens; the Wingull that
  fly in over the top screen late in the scene (above the view) are not seen.
- `V24P05A` (scene 9) flashes the view through eight spots of the level in
  its first 16 frames, during its fade-in; the GBA fades in on the last one.
- The Time Gear's glow is ten states of its 80-frame growth, not every frame.
- The DS clips sprites at the edge of their own screen; the GBA does not
  (a sprite at the bottom of the top screen can reach into the bottom one).
- Of scene 5 only the field with the small logo is shown: the logo screen
  on its own is left out (`play = no` in `opening.cfg`). The field starts
  when that screen did, coming out of white, with 111 frames of the walk
  added before EoS's (`lead_in`). Scenes 6–8 have no logo.

### Continue: the Adventure Record

Choosing Continue (or Delete Save Data) in EoS's top menu shows, over the
top-menu CG, a titled window **Adventure Record** (EoS's separator line under
the title) with `Name:` (the hero, then the team name, `????` until it has
one), `Location:`, a blank line, `Play time:` and `Adventures:`, and under it
EoS's question with a Yes/No box on its right, the cursor on Yes. EoS's
strings (`MESSAGE/text_e.str` 511-529): "OK to resume the saved adventure?",
after a quicksave "Stop resting and continue playing using the quicksave
data?", for deleting "Your saved game data will be deleted. Is that OK?" and
"All of your save data will be erased. Is that OK?" (cursor on No). Red's
Team and Helper lines are not in EoS's window; EoS leaves the adventure count
blank until there is one. The sky build draws this layout in
[`src/load_screen.c`](../../src/load_screen.c) (`DrawSkyAdventureRecord`,
`#ifdef SKY_STORY`) with the top menu's green Sky frames. The EoS capture is
from a quicksave in Beach Cave (DeSmuME: Rest, Quicksave, then Continue).

### Sky Jukebox

[`src/sky_jukebox.c`](../../src/sky_jukebox.c) lists EoS's 141 Sky Jukebox
tracks in EoS's order with EoS's names (A play, SELECT/START stop, Left/Right
page, B back to the top menu theme). The track → song table comes from EoS's
overlay 9 (the jukebox) and the names from the "Music Tracks" strings;
`tools/eos_music/convert_eos_bgm.py` converts every track. The eight the story
uses keep song ids 61–68; the other 133 are `sound/songs/sky_bgm_NNNN.s`,
appended after Red's song table (`sound/sky_jukebox_songs.inc`, song ids
940–1072), and `IsBGSong` accepts that range (≈1.4 MB with their voicegroups; the shared EoS samples are another 1.9 MB).
Song id 999 is Red's `STOP_BGM`, which `StartNewBGM` / `FadeInNewBGM` ignore,
so the converter keeps that slot as a never-played placeholder and the
jukebox songs after it start at 1000 ("Dialga's Fight to the Finish!" used to
land on 999 and stayed silent).

![Sky Jukebox](images/sky_jukebox.png)

### CG Gallery

[`src/sky_cg_gallery.c`](../../src/sky_cg_gallery.c) (top menu > Other > CG
Gallery) lists the story's CGs, every `[cg]` of
[`events/sky/cutaways.cfg`](../../events/sky/cutaways.cfg) in the file's
order, by its `gallery =` name (without one: its title less the `(...)`
part; `tools/event_editor/cutaways.py` writes the list into
`sky_cg_config.h`). A shows the CG full screen where the top menu's
background is (both are 8bpp BG3 art), Left/Right or L/R turn to the
previous / next CG, A or B goes back to the list (the CG stays behind it),
and B leaves: the menu's own background comes back
(`MainLoops_SkyReloadTitleBg`, [`src/main_loops.c`](../../src/main_loops.c)).
All CGs are listed, seen or not. The storm cliff and the connected pans are
sequences, not stills, and are not in the list.

---
