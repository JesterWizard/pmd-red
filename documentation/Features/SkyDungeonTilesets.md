# Sky demake: Dungeon tilesets

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## Dungeon tilesets

[`tools/convert_eos_dungeon_tileset.py`](../../tools/convert_eos_dungeon_tileset.py)
converts an EoS dungeon tileset (`DUNGEON/dungeon.bin`: dpci tiles, dpc chunks,
dma autotile table, dpl palettes, dpla animated colours) into Red's
fon/cel/cex/pal/canm data as C arrays; both engines share the layout. A fixed
floor background (`dungeon_bgN`) becomes Red's pre-drawn "emap" tileset
(24×24 chunks over ≤249 deduplicated chunks). Output:
`src/data/sky_beach_cave_tileset.h`, `src/data/sky_beach_cave_pit_tileset.h`,
`src/data/sky_drenched_bluff_tileset.h` (EoS tileset 2),
`src/data/sky_mt_bristle_tileset.h` (EoS tileset 3),
`src/data/sky_mt_bristle_peak_tileset.h` (`dungeon_bg1`), loaded by
[`src/sky_dungeon_tileset.c`](../../src/sky_dungeon_tileset.c). A slot of
palettes 10-11 EoS does not animate gets its static `dpl` colour when the
chunks use that palette (Red reads palettes 10-11 only from the animation
data).

The sky ROM has none of Red's dungeon tilesets. Tileset id 0x2A
(`SKY_DRENCHED_BLUFF_TILESET`, Drenched Bluff's floors) draws Drenched Bluff,
0x27 (`SKY_MT_BRISTLE_TILESET`) Mt. Bristle, 0x42
(`SKY_MT_BRISTLE_PEAK_TILESET`) the Mt. Bristle Peak background;
every other tileset id draws Beach
Cave (`SkyStory_LoadDungeonTileset` in `LoadDungeonTilesetAssets`): ids
0x40 and up (Red's pre-drawn boss-room backgrounds; the Pit uses 64) get the
Beach Cave Pit background, the rest the Beach Cave floors. Game logic keeps
the tileset id (Beach Cave floors keep Lapis Cave's, `SKY_BEACH_CAVE_TILESET`,
for its water rules). Dungeon-type ground maps (Red's dungeon entrances and
summits, map types 10 and 11; `sub_80ADD9C` in
[`src/unk_dungeon_load_maybe.c`](../../src/unk_dungeon_load_maybe.c)) draw the
Beach Cave floor tiles too (`SkyStory_LoadGroundDungeonTileset`), so nothing
the sky build can reach opens a `b##...` file.

### The sky dungeon archive

`gDungeonFileArchive` (`data/dungeon_sbin.s`, a pksdir0 table of 455 files)
is assembled as it is by the vanilla and retail builds. For `STORY=sky` the
Makefile passes the preprocessed archive through
[`tools/make_sky_dungeon_archive.py`](../../tools/make_sky_dungeon_archive.py)
before assembling it:

- Entries named `b##fon` / `b##cel` / `b##cex` / `b##pal` / `b##canm` /
  `b##emap#` (Red's tilesets) and `talk##` / `talkp##` (Red's talk lines,
  see [Dungeon talk](SkyDungeonTalk.md#dungeon-talk)) leave the table: 442 of 455 entries. The
  13 kept (`banfont`, `banrpal`, `colvec`, `etcfont`, `etcfonta`, `fixedmap`,
  `hp5font`, `itempat`, `jyochu`, `levfont`, `mapparam`, `trappat`,
  `zmappat`) stay sorted, so `OpenFile`'s binary search works, and the entry
  count is rewritten. A name that is no longer there makes `OpenFile` return
  NULL; nothing in the sky build asks for one.
- Each labelled block of data goes when the full table reaches it and the
  reduced table does not (6787 blocks, 1,104,744 bytes). Blocks nothing
  points at (padding, data read by falling through from the label before)
  stay. Each kept block keeps its original address modulo 4 (`.balign 4`
  plus `.skip`), so word reads and `.align` inside the archive behave as in
  Red's layout.

With the EoS talk data added back (about 20 KB), the sky ROM is 1,086,172
bytes smaller (25,537,529 → 24,451,357 bytes).

---
