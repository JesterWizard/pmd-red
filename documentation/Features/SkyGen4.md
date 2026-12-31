# Sky demake: Gen 4 Pokémon and moves

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Gen 4 Pokémon and moves

All Gen 4 species in EoS (105 new ids, 424–528: dex 387–492 without Munchlax,
which keeps Red's id 420 but gets EoS's data; EoS has no Arceus) and the Gen 4
moves, from [`tools/make_sky_gen4_data.py`](../../tools/make_sky_gen4_data.py)
(`include/constants/sky_gen4.h`, `src/data/sky_gen4_data.c`):

- **Species data** from `BALANCE/monster.md` (types, abilities mapped by name
  onto Red's + Custom Abilities, stats, movement type, body size, recruit
  rate, evolutions) and level-up tables from `m_level.bin`. Evolutions that
  need Gen 4 items or move/gender conditions evolve at level 40 instead.
  EoS has no friend areas: each Gen 4 evolution line joins its Red family's
  area or the area where Red puts most Pokémon of its type, at most 16 species
  per area (the Wigglytuff list size). Alphabetical order is recomputed over
  all species.
- **Moves**: EoS move ids 0x000–0x1AD are Red's, so Gen 4 moves keep their EoS
  ids 0x1AE–0x21E with EoS's power, type, category, range, accuracy and PP;
  names and descriptions from EoS's text. Red has no handlers or animations for
  them, so each borrows a Red move's effect handler and animation
  ([`src/sky_gen4_moves.c`](../../src/sky_gen4_moves.c)), e.g. Dark Pulse →
  Headbutt's flinch, Close Combat → Superpower's stat drop, Flare Blitz →
  Double-Edge's recoil, Draco Meteor → Overheat's Sp. Atk drop.
- **Learnsets**: every species (Red's too) uses its EoS level-up and TM/HM
  learnset, so old species can learn Gen 4 moves; Deoxys's Attack, Defense and
  Speed forms have their own, as in EoS.
- **Power and category**: a Gen 4 move's info screen shows EoS's category and
  its power stars (`gen4_move_stars`). Stars follow EoS's base power, so
  Payback, Metal Burst and Fling (0) show none.
- **Portraits**: EoS's `FONT/kaomado.kao` faces, each of Red's 13 emotions EoS
  has, plus EoS's Dizzy (13) and Sigh (16), which the story scripts use and the
  sky build's portrait code can show ([SkyChapter2.md](SkyCh2Sprites.md#portraits))
  ([`tools/make_sky_gen4_portraits.py`](../../tools/make_sky_gen4_portraits.py)
  → `graphics/portraits/<species>/`, built by `tools/convert_custom_portraits.py`
  into the custom portrait archive under `SKY_STORY`).
  The same tool exports EoS's faces for every Red hero / partner choice and
  for Zubat, Koffing and chapter 2's Red species (see
  [SkyChapter2.md](SkyCh2Sprites.md#portraits)) into
  `graphics/portraits_sky/<species>/`; in the sky
  build they replace those species' Red faces (Red's Charmander "Determined"
  grins, EoS's frowns), the vanilla build keeps Red's.
- **Sprites**: EoS's WAN sprites converted to Red's AX format by
  [`tools/convert_eos_wan_to_ax.py`](../../tools/convert_eos_wan_to_ax.py)
  (`batch EOS.nds 387-445 447-492 --names <dex name file>`). AX is WAN's GBA
  ancestor, so frames, OAM pieces, offsets, shadows and the 8 directions map
  one to one; Red's 13 animation groups are EoS's first 13 (walk, attack,
  kick, shoot, strike, sleep, hurt, idle, swing, double, hop, charge, rotate),
  taken from `monster.bin` / `m_attack.bin`. Each sprite uses the closest of
  Red's 13 shared overworld palettes (written into the header comment and read
  back as the species' `overworldPalette`). Frames over Red's VRAM budget (16
  tiles per body-size unit) drop their outermost effect pieces. Output:
  `graphics/ax/mon/<species>/`, `src/data/ax/<species>.h`,
  [`src/monster_gfx_sky.c`](../../src/monster_gfx_sky.c), registered as
  `ax424`–`ax528` in `src/monster_files_table.c` (≈2.5 MB).
  The batch converts the dungeon groups only; a sprite without a cutscene
  group 13+ (lying, getting up, ...) falls back in `AxResInit` to Sleep for
  lying (13) and Idle for the rest. The hero / partner choices and the story's
  actors carry EoS's ground groups (below).
- **Zubat and Koffing** use EoS's sprites too (`gAxZubatsky`,
  `gAxKoffingsky` in `monster_gfx_sky.c`; Red's `gAxZubat` / `gAxKoffing`
  are left out of the sky build). EoS drew their dungeon groups from Red's
  art, so they look the same as Red's except Zubat's redrawn Hurt pose; what
  is new are two cutscene poses from EoS's ground set (`m_ground.bin`), added
  with `convert ... dex41 zubatsky --ground-groups 13,15 --max-tiles 0`
  (and `dex109 koffingsky`) at their EoS group index, so the scripts use
  EoS's animation ids: 22 (`GROUND_ANIM_TWITCH`, 0x100D → group 13) is the
  nod after "We do." at the guild, 24 (`GROUND_ANIM_BEATEN`, 0x100F → group
  15) the beaten pose after the Beach Cave Pit fight. Group 14 repeats Idle
  (what `AxResInit` would pick anyway). `--max-tiles 0` keeps Koffing's
  24-tile attack frames whole (gold gas puffs), as Red's own Koffing has them.
  Both match Red's overworld palettes (7 and 2) exactly.
- **The hero and partner**: every species the player can be or pick (Red's
  16 starters, Vulpix, Meowth, Phanpy, Turtwig, Chimchar, Piplup, Munchlax,
  Riolu) has EoS's ground groups 13-34 at their EoS index (the Red species:
  new `gAx<Name>sky` headers that keep Red's own 13 dungeon groups,
  `convert ... --colours-from <red> --keep-red --ground-groups all`; the Gen 4
  ones and Munchlax regenerated in place). Psyduck, Machop and Cubone keep
  Red's sprites, whose 28 groups are EoS's. Chapter 1's lying / getting-up
  poses (`INIT_SLEEP_FUNC`, `WAKEUP_FUNC`: groups 13 and 14) are EoS's for
  everyone now. Details: [SkyChapter2.md](SkyCh2Sprites.md#hero-and-partner).
- **Chapter 2's ground actors** (Chatot, Loudred, Dugtrio, Sunflora, Bidoof,
  Chimecho, Corphish, Croagunk, Spoink, Wurmple, Swellow, Pidgey, Ledyba,
  Seedot, and chapter 1's Wigglytuff and Diglett kinds) are EoS's sprites in
  the same way, with every EoS ground group (`--ground-groups all`): kinds
  `SKY_LIVES_CHATOT` (152) to `SKY_LIVES_SEEDOT` (165). Some EoS
  `SetAnimation` ids sit at a different index in Red's table (42-44 are Red's
  30-32). The full id translation, the guild gate / Exploration Team Kit /
  dinner / pearl objects (`SKY_OBJ_*` 72-75) and their portraits are in
  [SkyChapter2.md](SkyCh2Sprites.md#sprites).
- **Chapter 3's ground actors** (Marill, Azurill, Drowzee, the Kecleon
  brothers, Bibarel, Magnezone, Magnemite, Grovyle, and the Treasure Town,
  guild and crossroads folk of its free roam) the same way: kinds
  `SKY_LIVES_MARILL` (166) to `SKY_LIVES_SPINDA` (186). The purple Kecleon is
  Kecleon's sprite on Red's purple-Kecleon palette 10 (as Red's kind 71);
  Grovyle is on palette 8 in the sky build. EoS's `SetAnimation(14)` is Red
  id 53 (sky only). Objects `SKY_OBJ_*` 76-85 (the outlaw board's panel, the
  apple, the town's totem poles 3 and 4 on one merged extend palette, the
  dojo warp, the visions' objects) and the portraits (now with Stunned): see
  [SkyChapter3.md](SkyCh3Sprites.md#sprites).

![Turtwig and Piplup on the beach, the Relic Fragment in Beach Cave Pit, Shellos using Mud Bomb, the fragment after the theft](images/sky_demake_gen4.png)

The sky build reads species, moves, learnsets and level data from these tables
(`LoadMonsterParameters`, `LoadWazaParameters`, `GetLvlUpEntry`); Red's
entries in them match the retail data except the alphabetical order.

### The Treasure Bag's size

EoS's bag grows with the story, not the rank: arm9's `BAG_CAPACITY_TABLE`
(16, 24, 32, 40, 40, 40, 48, 48 items) indexed by `$SCENARIO_BALANCE_FLAG`,
which m03a1314 sets to 1 (after Drowzee), m08a0301 to 2 and m10a1213 to 3,
each after the Federation's "enlarged / bigger Treasure Bag" message. The sky
build keeps the flag in `SKY_SCENARIO_BALANCE_FLAG` (Red's unused saved
`EVENT_ORNAMENT_04`, [`include/sky_story.h`](../../include/sky_story.h)), and
`GetBagCapacity` / `GetBagPageCount` ([`src/items.c`](../../src/items.c)) read
EoS's table when `pmd2_rank_rewards` is on (the default; off, Red's 20). The
rank no longer changes the bag (no rank-up bag message). EWRAM and the save
already hold `INVENTORY_SIZE` (48) slots, so nothing in the layout changes; a
debug boot past chapter 3 starts with level 0 (16 items) unless its scene
sets the flag. The `ch3_next_morning` check reads the level after m03a1314
and after Continue.

Kangaskhan storage keeps every thrown item (Geo Pebble, Gravelerock, Iron
Thorn, ...) as one row with its count, as EoS's storage does
(`IsStorageStackItem`; Red's compact storage's toolbox rule of one row per
unit for everything but Stick and Gravelerock is vanilla only).

### Save format (sky build)

Old saves need a new game. Following the save-layout checklist
(`tools/check_save_layout.py` checks the sky widths):

- Species and move ids take 10 bits (`SPECIES_SAVE_BITS`, `MOVE_ID_SAVE_BITS`);
  `RECRUITED_POKEMON_SAVE_SIZE` 0x4B40.
- Per-species and per-move flag arrays grow to 17 words
  (`MONSTER_FLAGS_U32STORAGE`, `MOVE_FLAGS_U32STORAGE`), so the adventure chunk
  is 0x140 (`ADVENTURE_SAVE_SIZE`) and `unk448` 0x5A80 (`SAVE_CHUNKS_SIZE`).
- Dungeon spawn entries carry species bits 9+ (`SpawnPokemonData.speciesHi`);
  `mapparam` is read through the 9-bit `FileSpawnPokemonData`.
- Item ids are 9 bits (EoS's items 245-259) without a layout change: bit 8
  rides in a spare flags bit or a held item's quantity
  ([EosItems.md](EosItems.md)); older saves load as they are.
- Wonder Mail keeps 9-bit species, because its bits are also the rescue
  password format. The mailbox, Pelipper board and job slots stay in the
  save with the same layout, but the sky build never fills them (no job
  generation; see [Red-only systems left out](SkyBuilding.md#red-only-systems-left-out)).

---
