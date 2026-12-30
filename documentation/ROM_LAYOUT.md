# ROM layout, size and shiftability

Consolidates the former `rom_asset_sizes.md`, `rom_size_report.md`,
`shiftability.md`, `sky_sprite_reachability.md` and `SessionHistory.md`
(full history remains in git). Default `make` builds **`pmd_red.gba`**
(modern toolchain + packed linker, unpadded) against the 32 MiB retail
image (`baserom.gba`, 33,554,432 bytes).

## Current size

Latest measured build: **32,055,165 bytes** (1,499,267 bytes, ~1.4 MiB
free). The image grows as chapters/assets land; re-measure with
`ls -l pmd_red.gba` after any asset-adding change.

The 2026-12-30 tile pool pass (−704,368 B, same pixels; the tool rebuilds
every map and animation frame to check), all in `tools/pack_stream_tiles.py`:

* Every streamed map is packed, and maps with tiles in common share one pool
  of unique tiles (`data/map_bg_lz/skypool<N>.tiles`,
  `src/data/sky_tile_pools.h`, generated). Adding a map may regroup the pools
  and so rewrite many `.tpk` files: run `python3 tools/pack_stream_tiles.py
  --link` and commit them all.
* A streamed map's animation frames are u16 indexes into its pool (stored
  unflipped there, so the VBlank re-upload does not flip).
* Other maps' animated BPAs keep each tile once, a frame being a u16 per tile
  (`.bpa.tpk`; `CopyPackedBpaFrame` in src/ground_bg.c).

The pass that followed the arc saved 287,848 bytes without changing what the
game shows or plays:

- The newer sky maps' tiles are compressed or packed like the older ones
  (`tools/compress_ground_assets.py --link`, `tools/pack_stream_tiles.py
  --link`, `tools/dedupe_ground_maps.py`: run all three after adding maps).
- Identical song key tables and samples are linked once
  (`tools/eos_music/dedupe_sound.py`, at build; the sources are untouched).
- Identical dungeon tileset arrays are stored once (`tools/lz_tilesets.py`).
- Sentry duty's faces are LZ77, one blob a face (~12 KB; they compress poorly).

**Packed ground scripts** (−1,839,340 B): 157,595 script commands of 16 bytes
were only 22,553 distinct ones. Each is kept once in `gScriptCommandTable`,
and a script is a list of u16 indexes into it (`tools/pack_scripts.py`, at
build). Nothing is unpacked: the interpreter looks one command up as it reads
it. A file that reads scripts defines `SCRIPT_CONSUMER`
(include/structs/str_ground_script.h) and can only do so through `SCMD()` and
`SCRIPT_AT()`; the compiler refuses anything else. Script arrays belong in
`src/ground_data_*_station.c` or `src/ground_event_data.c` (the packed
units). `tools/check_script_pack.py` (in the regression suite) reads every
command back from the ROM and compares it with the compiler's.

The 2026-12-29 pass:

* Identical sky map files linked once (`tools/dedupe_ground_maps.py`; rerun
  after adding maps): −132,144 B.
* The streamed sky maps store each tile once, flips included
  (`tools/pack_stream_tiles.py`, `.bpc.tpk`): the streamer flips a tile while
  copying it to VRAM (src/ground_bg_tile_stream.c), no extra RAM. Same pixels
  (the tool rebuilds every map's tiles to check). −1,122,904 B. After adding a
  streamed map, `python3 tools/pack_stream_tiles.py --link`.

The 2026-12-25 pass:

* EoS samples stored once (`share_samples`, tools/eos_music/sky_soundfont.py;
  the mixer follows the pointer, src/m4a_1.s): −709,816 B. Same mixer output.
* The sky maps whose tiles all fit VRAM link them LZ77 (`.bpc.tlz`,
  tools/compress_ground_assets.py), unpacked straight to VRAM, no heap:
  −432,128 B. A map load takes a frame or two longer, while the screen is
  black.
* Red's title screens left out (the sky build shows its own): −54,564 B.

The 2026-12-24 pass (33,343,489 → 32,098,889 bytes) packed three things, all
LZ77.



* EoS dungeon tilesets (`tools/lz_tilesets.py`, at build; unpacked as a floor
  loads): −413,840 B.
* EoS ground objects' tiles, as the monsters' (`tools/compress_ax_tiles.py`):
  −274,044 B.
* The opening's recorded scenes (`tools/event_editor/opening.py`): each scene
  unpacks up to `UNPACK_BUDGET` of its arrays to the heap as it starts, and
  then skips to the song's time, so its fade-in starts a few frames late:
  −556,716 B.

The last full category attribution (at
23,657,497 bytes, from `pmd_red.map`, ROM addresses only):

| Category | Bytes | Share |
| --- | ---: | ---: |
| Monster sprites (AX graphics, poses, anims) | 10,864,340 | 45.9% |
| Ground maps | 3,128,472 | 13.2% |
| Dungeon/system/title/ornament archives | 2,121,532 | 9.0% |
| Custom intro/title backgrounds | 1,892,031 | 8.0% |
| Sound | 1,290,906 | 5.5% |
| Effects | 1,245,048 | 5.3% |
| Ground scripts | 1,124,916 | 4.8% |
| Code + other data | 930,584 | 3.9% |
| Custom portraits | 590,572 | 2.5% |
| Unattributed (padding/unparsed sections) | 469,096 | 2.0% |

## Size timeline (condensed)

| Stage | Effect |
| --- | --- |
| Unpadded modern link + ground BPC/BMA → GMLZ | 32.00 → ~29.85 MiB |
| Strip unused opaque blobs (`UNUSED_UNK_ASM` out of modern link) | → ~27.49 MiB |
| AX tile LZ77 (`.4bpp` → `.4bpp.lz`, `LZ77UnCompVram` on blit) | → ~24.76 MiB |
| Custom title BGs/portraits added | +~0.54 MiB |
| AX pose/anim table dedupe (`make ax-dedupe`) | → ~21.92 MiB |
| AX anim GMLZ (`make ax-anim-compress`, heap anim-cache pool) | → ~20.71 MiB |
| 2026-10-28 pass: AT4PX intro/title art (−843,692 B) + ground file aliases (−220,612 B) | 24,721,801 → 23,657,497 B |
| 2026-11-30: link only sprites the sky story can show | −10,882,372 B |
| 2026-11-30: per-chunk LZ for sky streamed art | −390,384 B |
| 2026-12-22: chapter-3 talk LZ + level-up tables | −797,756 B |
| 2026-12-22: one copy of identical static tables | −353,316 B |
| 2026-12-24: LZ dungeon tilesets, object tiles, opening scenes | −1,244,600 B |
| 2026-12-25: shared samples, LZ unstreamed map tiles, Red titles out | −1,196,508 B |

Session-by-session detail (2026-08→2026-11: compression steps, runtime
config, title backgrounds, Poké coin locality, chapter title cards,
Spinda's Café lag, cloud workflow, EoS demake chapter 1) is in git history
(`git log -- documentation/SessionHistory.md` before its removal).

## Shiftability rules

- **No 32 MiB pad** in the modern build; the linker packs sections
  (`ld_script_modern.ld`). Anything assuming fixed retail offsets must go
  through symbols, not absolute addresses.
- **Ground compression:** editable source in `data/map_bg/`; shipped
  compressed as `data/map_bg_lz/*.bpc.lz` / `*.bma.lz` (`GMLZ` + BIOS LZ77).
  **BPL/BPA stay uncompressed** — they are read memory-mapped every frame
  for animations; a heap-decompress attempt hung boot. `make
  ground-compress` refreshes BPC/BMA.
- Large BPC blocks decompress into existing `GroundBg.unk544` scratch (no
  heap spike) and are discarded before BPL/BMA open; small BMA blocks use
  the heap-backed path. The `GMLZ` magic avoids false-positive LZ detection
  on raw BPA headers starting with `0x10`.
- AX pose/anim dedupe and anim compression decompress into a heap
  anim-cache pool (`axdata.animCache`) — see DynamicTileLoading.md for the
  VRAM/heap invariants; blowing the heap still softlocks (the dedupe fix
  history is in git).

## Monster sprites the sky build links

A sprite is drawn only for a species on a ground map or in a dungeon, fetched
by name (`axNNN`) from `gMonsterFiles`. `tools/sky_sprite_keep.py` builds the
keep list at build time (`$(SKY_GEN_DIR)/sky_sprite_keep.h`) from the story
dungeons' spawn lists (`src/data/sky_*_floors.h`), ground actors
(`sSkyLivesTypeData`), starter choices and scene actors; EoS sprites
(`gAx*sky`) are always kept. Anything else goes in
`tools/sky_sprite_keep_extra.txt` (one `MONSTER_` name per line).

Left-out sprites are not linked (`SKY_DROP_ax_<file>` in
`src/monster_gfx*.c`); their table entries keep the name and open the Decoy
doll instead of crashing. The sky build counts missed opens
(`gSkySpriteMissCount`) and the regression suite fails any run that opens
one (`checks/sprites.py`, one check per story ROM) — the failure names the
`axNNN` to add back. The original study (2026-11-30, chapters 1–4): of 476
Red/Gen-4 sprites, 34 could appear (812,754 B) and 442 could not
(9,907,506 B); linking only the reachable set saved 10,882,372 bytes
(28,180,845 → 17,298,473) at the time. The study script is
`tools/rom_size/sky_sprite_reachability.py`.

## Further candidates (investigated, not done)

| Candidate | Estimate | Why not |
| --- | ---: | --- |
| Effect data duplicates | ~105 KiB | Tilemaps are reached as header-adjacent bytes, not pointers; needs a format change |
| Effect graphics LZ | ~0.4 MiB | Needs decompress-on-load in effect code |
| Ground BPL/BPA LZ | ~0.3 MiB | Memory-mapped per frame; heap attempt hung boot |
| AX position/pose packing | ~0.8 MiB | Needs runtime format change |
| Streamed map tiles LZ in blocks | ~1 MiB | Unpacking while scrolling; needs cache RAM |
| Linker `--gc-sections` | ~18 KiB | Not worth the risk |
| Exclude custom portraits/title BGs | 590,572 B / 1,892,031 B | Feature decision, not compression |
| Sound downsampling/culling | — | Quality trade-off (byte-identical copies are already linked once) |

Custom portraits are AT4PX with no duplicates; monster tiles are already
LZ with essentially no duplicates — measured headroom is in the table
formats above, not the tile data.
