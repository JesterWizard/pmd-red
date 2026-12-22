# Sky demake: chapter 2 — Sprites

Split out of [SkyChapter2.md](SkyChapter2.md) (the chapter index).

## Sprites

### Ground actors

Kinds continue chapter 1's (`SKY_LIVES_KIND_FIRST` 147, table
`sSkyLivesTypeData` in [`src/ground_lives.c`](../../src/ground_lives.c)). Every
species is EoS's sprite, converted by
[`tools/convert_eos_wan_to_ax.py`](../../tools/convert_eos_wan_to_ax.py) with
`--ground-groups all`: Red's 13 groups first (EoS's dungeon set; where EoS's
ground set has the same group, its frames are the same) and then every EoS
ground-only group at its EoS index, so EoS's `SetAnimation` ids pick EoS's
poses. Red species get new `<name>sky` headers that replace Red's sprite in
the sky build only ([`src/monster_files_table.c`](../../src/monster_files_table.c);
Red's copy is left out of the sky link, as Zubat's and Koffing's are). The
three Gen 4 species' headers are regenerated in place. Each sprite is on the
species' Red overworld palette (`--palette`; the converter's own pick
agrees for all of them).

| Kind | No. | EoS actor | Sprite | Groups (ground-only) | Palette |
|---|---|---|---|---|---|
| `SKY_LIVES_WIGGLYTUFF` | 149 | NPC_PUKURIN | `gAxWigglytuffsky` (was Red's) | 18 (13-17) | 1 |
| `SKY_LIVES_DIGLETT` | 151 | NPC_DIGUDA | `gAxDiglettsky` (was Red's) | 17 (13-16) | 4 |
| `SKY_LIVES_CHATOT` | 152 | NPC_PERAPPU | `gAxChatot` | 26 (13-25) | 5 |
| `SKY_LIVES_LOUDRED` | 153 | NPC_DOGOOMU | `gAxLoudredsky` | 16 (13-15) | 3 |
| `SKY_LIVES_DUGTRIO` | 154 | NPC_DAGUTORIO | `gAxDugtriosky` | 17 (13-16) | 4 |
| `SKY_LIVES_SUNFLORA` | 155 | NPC_KIMAWARI | `gAxSunflorasky` | 22 (13-21) | 3 |
| `SKY_LIVES_BIDOOF` | 156 | NPC_BIPPA | `gAxBidoof` | 23 (13-22) | 6 |
| `SKY_LIVES_CHIMECHO` | 157 | NPC_CHIRIIN | `gAxChimechosky` | 16 (13-15) | 5 |
| `SKY_LIVES_CORPHISH` | 158 | NPC_HEIGANI | `gAxCorphishsky` | 17 (13-16) | 0 |
| `SKY_LIVES_CROAGUNK` | 159 | NPC_GUREGGURU | `gAxCroagunk` | 15 (13-14) | 5 |
| `SKY_LIVES_SPOINK` | 160 | NPC_BANEBUU | `gAxSpoinksky` | 13 | 10 |
| `SKY_LIVES_WURMPLE` | 161 | NPC_KEMUSSO | `gAxWurmplesky` | 13 | 5 |
| `SKY_LIVES_SWELLOW` | 162 | NPC_OOSUBAME | `gAxSwellowsky` | 13 | 2 |
| `SKY_LIVES_PIDGEY` | 163 | NPC_POPPO | `gAxPidgeysky` | 13 | 4 |
| `SKY_LIVES_LEDYBA` | 164 | NPC_REDIBA | `gAxLedybasky` | 13 | 2 |
| `SKY_LIVES_SEEDOT` | 165 | NPC_TANEBOO | `gAxSeedotsky` | 13 | 6 |

```bash
tools/convert_eos_wan_to_ax.py convert EOS.nds dex441 chatot --palette 5 --ground-groups all
tools/convert_eos_wan_to_ax.py convert EOS.nds dex51 dugtriosky --palette 4 --ground-groups all --max-tiles 0
# ... one line per species: dex, name, palette as in the table
```

Dugtrio, Diglett, Sunflora and Ledyba are converted with `--max-tiles 0`
(no cropping): Red's own sprites of them have frames of 23 to 32 tiles, as
Koffing's do. Croagunk keeps the Gen 4 batch's cropping (10 attack frames).
No piece of these sprites or of the objects below is hit by the AX y-bit bug:
every piece's 10-bit OAM y decodes to -37..18 (Dugtrio's and Diglett's dirt
is drawn below the origin, with bit 9 set).

EoS walks Diglett and Dugtrio underground (a dirt mound), as Red does; their
standing pose (`SetAnimation(2)`) is the head out of the ground.
`SetAnimation(2)` (and the pose an actor returns to after a walk) is chosen by
species, as Red's engine does (`sub_80A9750` in
[`src/ground_lives.c`](../../src/ground_lives.c)): most species hold their
first walk frame (0x300: Chatot, Wigglytuff, Loudred stand still), fliers and
floaters loop their idle (0x807: Zubat flaps, Koffing, Magnemite, Chimecho,
Ledyba, Murkrow, Shuppet, Duskull float), and Diglett, Dugtrio, Azurill,
Poochyena, Treecko, Zangoose, Volbeat and Illumise hold their idle's first
frame (0x307). Gen 4 species, which Red's switch lacks, loop their idle when
they float (Magnezone, Dusknoir, Uxie, Mesprit, Azelf, as their Red relatives
Magneton, Duskull, Mew and Celebi do); the rest hold still. (The sky build
used to hold every EoS actor on its first walk frame, which buried Diglett
and Dugtrio in their mound and froze Zubat and Koffing.) Checks
`thieves_idle_loop` and `diglett_head_out`. Chatot's
yellow wings come out pale: Red's palette 5 (the converter's choice, as
before) has no yellow.

### Animation ids

EoS's `SetAnimation(n)` reads `SETANIMATION_TABLE` (overlay 11, 84 entries).
Red's `SELECT_ANIMATION(n)` reads `gUnknown_8117F64` in ground_lives.c (53
entries). The values mean the same in both (low byte the group, 0x800 loop,
0x1000 once, 0x300 held on the first frame), but they are not always at the
same index. To translate an EoS id, use the Red id that holds the same value:

- Same id: 0-13 and 17-29 (every id chapter 1 used).
- Different id: 15→2, 16→2, 30→46, 31→47, 32→48, 34→50, **42→30, 43→31,
  44→32**, 45→33, 46→34, 47→35, 48→36, 49→37, 53→49, 55→51, 56→52, 62→30,
  63→23, 64→32, 65→33, 66→26, 67→27, 68→28, 69→37, 70→46, 71→47, 72→48,
  74→50, 75→51, 76→52.
- No Red id: 14 (0x806), 33 and 73 (0x1018), 35-41 (0x101A-0x1020), 50-52
  (0x815-0x817), 54 (0x819), 57-61 (0x81C-0x820), 77 (0x101C),
  79 (0x101F), 80 (0x820), 81-82 (0x1021-0x1022), 83 (0x1000). Chapter 2
  uses none of them. Using one would need a new entry in the table, as
  chapter 14 added 78→54 (0x81D).

The ids chapter 2's actors use (EoS id → Red id, group). Each was checked
against the converted sprite: the group exists, and in all 8 directions its
sequences have EoS's frame counts and timings:

| Actor | EoS id → Red id (group) |
|---|---|
| Chatot | 2 (0, still), 5 (0 loop: walking in place), 9 (11 loop), 18 (3 once), 25 (16 once), 26 (17 once), 42→30 (13 loop), 43→31 (14 loop), 44→32 (15 loop) |
| Loudred | 2, 9 (11 loop), 18 (3 once), 19 (4 once), 23 (14 once), 42→30 (13 loop) |
| Dugtrio | 2, 23 (14 once), 25 (16 once), 42→30 (13 loop) |
| Diglett | 2, 4 (7 loop), 24 (15 once), 25 (16 once), 42→30 (13 loop) |
| Bidoof | 2, 4 (7 loop), 24 (15 once), 42→30 (13 loop) |
| Chimecho, Corphish, Sunflora | 2, 23 (14 once), 42→30 (13 loop) |
| Croagunk | 2, 17 (10 once), 23 (14 once), 42→30 (13 loop) |
| Wigglytuff | 2, 5 (0 loop), 17 (10 once) |
| Pidgey | 4 (7 loop) |
| Swellow, Seedot | 2 |
| Spoink, Wurmple, Ledyba | none (they stand) |

The hero and partner (ACTOR_PLAYER and ATTENDANT1) use 62→30, 63→23, 64→32,
66→26, 68→28, 71→47 and 76→52 (groups 13, 14, 15, 17, 19, 22 and 27). Every
hero / partner choice has them (next section).

### Hero and partner

Every species the sky build lets the player be or pick as partner (Red's 16
starters, `gPmd2CastingStarters`: Vulpix, Meowth, Phanpy, Turtwig, Chimchar,
Piplup, Munchlax, Riolu) carries EoS's ground groups at their EoS index, so
EoS's `SetAnimation` ids show EoS's cutscene poses (table above):

| Species | Sprite | Groups | Groups 0-12 |
|---|---|---|---|
| Bulbasaur, Charmander, Squirtle, Pikachu, Meowth, Eevee, Chikorita, Cyndaquil, Totodile, Treecko, Torchic, Mudkip, Skitty | `gAx<Name>sky` (new) | 35: EoS's 13-34 replace Red's own 13-27 | Red's own, unchanged |
| Vulpix, Phanpy | `gAxVulpixsky`, `gAxPhanpysky` (new) | 35 (was 13) | Red's own, unchanged |
| Turtwig, Chimchar, Piplup, Riolu | `gAxTurtwig` ... (regenerated in place) | 35 (was 13) | as before (EoS's, cropped as the Gen 4 batch) |
| Munchlax | `gAxMunchlaxsky` (regenerated in place) | 35 (was 13) | as before |
| Psyduck, Machop, Cubone | Red's, unchanged | 28 | — |

EoS's ground set has 22 groups past the dungeon 13 (13-34) for its starters.
Psyduck, Machop and Cubone are not EoS starters: their EoS ground set is Red's
28 groups, frame for frame (checked: every group's masks and timing are
Red's), so Red's sprites already have them. Their groups past 12 are not
the starters' poses, though: their group 15 is Red's beaten pose, seen from
behind, where the starters eat. Red id 32 (EoS 64, eating at dinner) plays
their idle loop (4) instead (`src/ground_lives.c`; DEC-144: a Psyduck
partner had its back to the table). Vulpix's eating frames show its tails
raised as it bends to the bowl: that is EoS's own group 15.

Red species are converted with

```bash
tools/convert_eos_wan_to_ax.py convert EOS.nds dex4 charmandersky --colours-from charmander \
    --keep-red --ground-groups all --max-tiles 0 --ground-max-tiles 16
# Gen 4 / Munchlax: in place, colours and cropping as before
tools/convert_eos_wan_to_ax.py convert EOS.nds dex387 turtwig --palette 8 --ground-groups all
```

- `--keep-red` keeps the Red sprite's own 13 dungeon groups (poses, tiles,
  timing, body points) and appends EoS's groups from 13 on. EoS's dungeon
  frames of the Red starters are mostly Red's, but Pikachu's are redrawn and
  several others have other shading (Chikorita, Meowth, Totodile, Treecko,
  Skitty, Phanpy), so taking EoS's dungeon groups would have changed the
  dungeon. Checked: every frame of groups 0-12 of all 15 new headers renders
  pixel for pixel as Red's, with the same timing and body points.
- `--colours-from` maps each EoS colour to the Red index EoS's copied frames
  show it as (a vote over the frames whose shape is Red's), so the cutscene
  poses use Red's colours: nearest-colour matching made Cyndaquil's back white
  instead of Red's yellow.
- `--ground-max-tiles 16`: a ground actor has 16 OBJ tiles per body-size unit
  (`sub_80A62F0`, 22 slots). One frame of group 18 (a shake with "!" lines)
  is 24-32 tiles in EoS for all but Turtwig, Torchic, Chikorita and
  Cyndaquil; its effect lines are cropped. No group chapter 2 uses is cropped.
  Red's 13 groups are not cropped (`--max-tiles 0`): Red's own attack frames
  are up to 40 tiles.

Chapter 1 shows two of these groups: `INIT_SLEEP_FUNC` and `WAKEUP_FUNC`
(Red ids 38 and 39, groups 13 and 14) on the beach. Red's 16 starters showed
Red's own versions of these poses, which EoS redrew with the same frames and
timing; Vulpix, Phanpy and the Gen 4 choices fell back to Sleep / Idle and now
lie down and get up as in EoS.

ROM: about 250 KB more (35 groups for 20 species; the 15 Red species' own
sprites are left out of the sky build, as Zubat's are). EWRAM is unchanged.

### Objects

Converted with `convert_eos_wan_to_ax.py ornament`. Their kinds come after the
totem poles (`sSkyGroundObjectTypes` in
[`src/ground_object.c`](../../src/ground_object.c), `gGroundObjectKinds` in
[`src/ground_sprite_data.c`](../../src/ground_sprite_data.c)). The sky build
has its own sorted `gOrnamentFiles` list
([`src/ornament_files_table.c`](../../src/ornament_files_table.c)).

| Kind | No. | EoS | Ornament | Size | Palette | Placed (EoS) |
|---|---|---|---|---|---|---|
| `SKY_OBJ_GUILD_GATE` | 72 | `g01p01a3` | `guildgatep` (`--rest-first`) | 2 (24 tiles) | 0x126, totem pole 2's | g01p01b (30, 18): m02a0105 (and m21a0101) |
| `SKY_OBJ_EXPLORATION_KIT` | 73 | `g01p05a1` | `teamkitp` | 1 | 4 (shared) | g01p05a (25.5, 27.5): m02a0110 |
| `SKY_OBJ_DINNER` | 74 | `g01p06b1` | `dinnerp`, palette `dinnerc` | 1 | 0x127, its own | g01p06b (32, 26.5): c00a0601 (and later dinners) |
| `SKY_OBJ_PEARL` | 75 | `d02p31a1` | `pearlp`, palette `pearlc` | 1 | 0x128, its own | d02p31a (30, 23): m02a0801 |

The other objects in the scripts of the chapter-2 levels belong to later
chapters (`g01p03a1`, `p03p02a1`, `p22p01a1`, `g01p07a1`, and `g01p01a1`, the
Relic Fragment, in G01P04A and G01P07C), or have no picture: `NULL_6` is the
trigger box in the `enter.sse` of G01P02A, G01P03A, G01P04A and G01P07A.
G01P01B's `enter.sse` places the totem poles, which already exist.

An object's WAN keeps its states as the sequences of a single group. Red
picks an object's animation by group × 8 + direction (the low byte of
`gUnknown_81183A0` in ground_object.c), so each state is a direction:

| Object | Directions | Red `SELECT_ANIMATION` | EoS |
|---|---|---|---|
| Gate | 0 closed (EoS's first frame, held), 1 opening, then held open | 1 (0x800, the default an object spawns with); 4 (0x1001, once) | `SetAnimation(9)` closed; `SetAnimation(17)` + `WaitAnimation` opens it |
| Exploration Team Kit | 0 closed, 1 opening, then held open | 1; 4 | `SetAnimation(18)` (0x1003: direction 3, so sequence 3 % 2 = 1) + `WaitAnimation` |
| Dinner | 0-4: EoS's five table settings | 7-11 (0x800-0x804) | placed facing down (setting 0) in c00a0601 |
| Pearl | 0: sparkles (16 + 6 × 3 frames, looping) | default | — |

The gate appears next to both totem poles, and they use both ground
extend-palette slots. So the gate uses totem pole 2's palette
(`--share-palette totempole2`, palette field 0x126), and the two share that
slot. Objects are drawn at OBJ priority 3. In the guild's map the gate
needs `SET_OBJ_FLAGS 0x80000` (priority 2, as for Zubat and Koffing) to
show over the map's top layer.

### Portraits

EoS's faces (FONT/kaomado.kao), exported by
[`tools/make_sky_gen4_portraits.py`](../../tools/make_sky_gen4_portraits.py):
Red's 13 emotions and the two past them that the chapter 1 and 2 scripts use,
**Dizzy** (EoS emotion 13) and **Sigh** (16). The Red species' faces go into
`graphics/portraits_sky/<species>/` and replace Red's faces in the sky build.
Chatot's, Bidoof's and Croagunk's faces were already in `graphics/portraits/`,
exported with the Gen 4 species.

| Species | EoS faces exported | Chapter 2 uses (`message_SetFace`) |
|---|---|---|
| Chatot | Normal, Happy, Pained, Angry, Worried, Joyous, Surprised, Dizzy, Sigh | Normal, Happy, Angry, Joyous, Pain, Surprised, Worried: all there |
| Wigglytuff | Normal, Happy, Worried, Sad, Crying, Shouting, Teary-Eyed, Surprised, Sigh | Normal, Sigh: all there |
| Loudred | Normal, Happy, Pained, Angry, Joyous, Surprised, Sigh | Normal, Angry: all there |
| Diglett | Normal, Pained, Teary-Eyed | Normal, Pain: all there |
| Chimecho | Normal, Happy, Surprised | Normal |
| Spoink | Normal | Normal |
| Sunflora | Normal, Happy, Pained, Angry, Worried, Teary-Eyed, Determined, Joyous, Surprised, Sigh | — |
| Bidoof | Normal, Happy, Pained, Sad, Teary-Eyed, Determined, Surprised, Dizzy, Sigh | — |
| Corphish | Normal, Worried, Sad | — |
| Dugtrio, Croagunk, Wurmple, Swellow, Pidgey, Ledyba, Seedot | Normal | — |
| Every hero / partner choice but Psyduck, Machop and Cubone | all 13, Dizzy, Sigh | the hero's and partner's Dizzy (5 times) |

**Emotions past Red's 13.** Red's portrait archive holds 13 emotions
(`PortraitGfx.sprites[13]`) and masks a portrait's emotion to 4 bits. In the
sky build (`SKY_STORY`):

- `PORTRAIT_EMOTION()` (`include/structs/str_mon_portrait.h`) keeps 5 bits, so
  `EMOTION_DIZZY` (13) and `EMOTION_SIGH` (16) reach the portrait code with
  EoS's numbers ([`src/textbox.c`](../../src/textbox.c),
  [`src/pokemon.c`](../../src/pokemon.c)).
- A custom portrait with such a face is a `PortraitGfxSky` (20 slots, the same
  layout; `tools/convert_custom_portraits.py` writes it only for species that have
  one), and its bit in `gCustomPortraitMasks`, now a `u32`
  (`CustomPortraitMask`), says so.
- A species without the face (Psyduck, Machop, Cubone, most townsfolk) shows
  Normal (`ScriptSetPortraitInfo`): Red's kao files stop at 13.

The vanilla build is unchanged (4 bits, `u16` masks, 13 slots). Scenes name
the faces `emotion=DIZZY` and `emotion=SIGH` ([EventEditor.md](../EventEditor.md#emotions)).
Chapter 1's partner says "Whew..." at the guild with its Sigh face (m01a0104;
check `guild_whew_sigh`). EoS's Stunned (17) faces, which no chapter 1 or 2
script uses, are exported too since chapter 3 (Chatot; a word in
`EXTRA_EMOTIONS` (make_sky_gen4_portraits.py) and `SKY_EXTRA_EMOTIONS`
(convert_custom_portraits.py), see [SkyChapter3.md](SkyCh3Sprites.md#portraits)).

### How it was checked

- In mGBA: the new actors and objects were added to chapter 1's guild scene
  (g6 sector 0) in a throwaway build (`DEBUG_BOOT_EVENT=EVENT_DIVIDE`, five
  actors at a time). Each actor walked a square (east, south, west, north),
  stood, and played each of its special animations above. The gate and the
  kit rested closed, opened once and stayed open. The dinner cycled through
  its five settings, and the pearl sparkled.
- Against EoS: EoS's WAN frames (`render-wan ... --ground-groups all`) and
  the converted sprites (`render-ax`) were compared group by group, with the
  same poses, frame counts and timings.
- The hero / partner sprites: in a throwaway build of chapter 1's sunset
  beach (`DEBUG_BOOT_EVENT=EVENT_DIVIDE`, after "Where...where am I...?"),
  the hero played Red ids 30, 23, 32, 26, 28, 47 and 52 for 100 frames each,
  as Charmander, Vulpix, Riolu, Pikachu and Chimchar
  (`DEBUG_BOOT_STARTER`). Every second frame's sprite was matched against
  every pose of the converted header: 933 of 953 sampled frames show a pose
  of the requested group pixel for pixel, all 7 groups in all 5 runs (the
  20 others are the first frames of the next animation). The converted
  groups 13-34 have EoS's frame counts, timings and shapes in all 8
  directions (group 18 but for its cropped frame), and groups 0-12 of the 15
  new Red-species headers render exactly as Red's own sprites.
- The faces: the same build showed the hero's and partner's Dizzy, the
  partner's Sigh and Wigglytuff's Sigh (`UPDATE_NAME kind=SPECIES_TYPE`) for
  Charmander / Squirtle, Vulpix / Turtwig, Riolu / Munchlax, Pikachu / Piplup
  and Chimchar / Chikorita; each face on screen is EoS's PNG pixel for pixel.
