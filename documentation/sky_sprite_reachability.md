# Sky build: which monster sprites can appear (study, 2026-11-30)

The sky build (chapters 1-4) links 476 monster sprites (`gMonsterFiles`,
`axNNN`) besides the EoS replacements named `gAx*sky`: Red's sprites and the
Gen 4 sprites converted for the whole Pokédex. Together **10,720,260 bytes**,
about 38% of the ROM (28,180,845 bytes after the LZ step in
[`rom_size_report.md`](rom_size_report.md)). This study asks which of them
the sky story can put on screen.

## Method

A sprite is drawn only for a species that is on a ground map or in a dungeon.
Sprites are fetched by file name from `gMonsterFiles`
(`OpenFileAndGetFileDataPtr("axNNN", &gMonsterFileArchive)`). The table was
read from the built ROM, so each species maps to the sprite the sky build
really links. Each sprite was sized as the sum of its ELF symbols
(`s<Species>*`, `gAx<Species>`). The species the story can show come from:

| Source | Where |
| --- | --- |
| Wild Pokémon of the three story dungeons | `src/data/sky_*_floors.h`, `src/sky_story.c` (Beach Cave and its pit; Drenched Bluff = Red's Thunderwave Cave slot, Mt. Bristle = Mt. Steel's; both use only EoS's lists) |
| Ground actors of the story | `sSkyLivesTypeData` (`src/ground_lives.c`); the scenes' other actors are kinds 0 / 4 / 34 (the hero and partner, any starter) |
| Hero and partner choices | `sStarterMons`, `gPmd2CastingStarters` |
| Dungeon engine pieces any floor can make | Decoy (items), Statue, Kecleon's shop (Kecleon is an EoS sprite) |
| Story events and scenes | `src/data/ground/sky/sky_ch*_events.h`, `events/sky/scenes/*.scene` |

Left out on purpose:

- The 101 sentry-duty visitors (`src/data/sky_sentry_duty_data.h`): the
  mini-game shows their faces and footprints, not their sprites.
- The species the dungeon engine names for Red's own dungeons: legendary boss
  fights and cutscenes (`dungeon_cutscene_*.c`, `dungeon_boss_dialogue.c`,
  `dungeon_generation_fixed.c`, `dungeon_mon_recruit.c`), Red/Blue exclusives
  (`dungeon_data.c`), and Castform's / Deoxys's forms and Shedinja
  (`dungeon_misc.c`, `dungeon_leveling.c`), which matter only if those
  species spawn. None of Red's other dungeons can be entered: their entrance
  stations are still linked but use Red ground maps the sky build leaves out.

## Result

**34 sprites can appear, 812,754 bytes. 442 cannot, 9,907,506 bytes.**

Kept: Ekans, Nidorina, Nidorino, Psyduck, Machop, Geodude, Doduo, Shellder,
Gengar, Krabby, Cubone, Kabuto, Spinarak, Corsola, Skarmory, Medicham,
Lileep, Anorith, Decoy, Statue, Turtwig, Chimchar, Piplup, Starly, Bidoof,
Bibarel, Shellos, Chingling, Chatot, Riolu, Drapion, Croagunk, Weavile,
Magnezone. (The other story species, such as Wigglytuff, Loudred, Sunflora
and the starters, already use the EoS sprites `gAx*sky`, which this study
does not count.)

The droppable 9.9 MB is an upper bound for chapters 1-4. Each later chapter
adds its dungeons' spawns and its actors back.

## Done (2026-11-30): the sky build links only these

- `tools/sky_sprite_keep.py` builds the keep list from the sources above at
  build time (`$(SKY_GEN_DIR)/sky_sprite_keep.h`, Makefile). A new chapter's
  spawn lists, actors and scenes bring their sprites back with no hand edit;
  anything else goes in `tools/sky_sprite_keep_extra.txt` (one `MONSTER_`
  name a line). EoS sprites made for the story (`gAx*sky`) are always kept.
- `src/monster_gfx*.c`: each sprite's `#include "data/ax/<file>.h"` is inside
  `#ifndef SKY_DROP_ax_<file>`; the header defines that for the left-out ones.
- `src/monster_files_table.c`: a left-out entry keeps its name (`axNNN`) and
  opens `gAxDecoy` (the header's `#define gAx<Name> gAxDecoy`, with
  `SKY_SPRITE_KEEP_REMAP`), so a species this study missed shows the Decoy
  doll instead of crashing.
- `src/file_system.c` (sky build only) counts every left-out sprite opened
  (`gSkySpriteMissCount`, `gSkySpriteMissLast`), and the sky regression suite
  fails any run that opens one (`scripts/cloud/sky_regression/checks/sprites.py`,
  one check per story ROM: 15). If a new chapter trips it, the failure names
  the file (`axNNN`); add the species to the source that shows it or to the
  extra list.
- The vanilla build includes none of this: `make STORY=vanilla` stays
  byte-identical (the suite's `vanilla_sha1`).

ROM: 28,180,845 → **17,298,473 bytes (−10,882,372)**, 51.6% of 32 MiB,
16,255,959 bytes free. 86 sprites linked, 442 left out. All 139 regression
checks pass.

The script that produced these numbers reads `pmd_red.gba` / `pmd_red.elf`
and the sources listed above (`tools/rom_size/sky_sprite_reachability.py`, the first, conservative
pass); the build tool is `tools/sky_sprite_keep.py`.
