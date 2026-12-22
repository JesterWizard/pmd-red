# Sky demake: EoS maps

Split out of [SkyDemake.md](SkyDemake.md) (the demake index); see it for the chapter map and how the pieces fit together.

## EoS maps

The EoS ROM is never committed. Only the converted map files are:
`data/map_bg/E*.bpl`, `E*c.bpc`, `E*m.bma` (+ GMLZ copies in `data/map_bg_lz/`).

| Map id | File stem | EoS level | Tiles |
|---|---|---|---|
| `MAP_SKY_STORM_SEA` | `EV0101A` | `v01p01a` | 613 (VRAM) |
| `MAP_SKY_BEACH_DAY` | `ED0111A` | `d01p11a` | 1651 (streamed) |
| `MAP_SKY_GUILD_DUSK` | `EG0101B` + `EG0101B2m` | `g01p01b2` (gate closed) | 878 + 78 animated (VRAM) |
| `MAP_SKY_KRABBY_BUBBLES` | `EV0104B` | `v01p04b` | 1067 (streamed) |
| `MAP_SKY_KRABBY_SUNSET` | `EV0105B` | `v01p05b` | 1080 (streamed) |
| `MAP_SKY_BEACH_DUSK` | `ED0111B` | `d01p11b` | 1767 (streamed) |
| `MAP_SKY_BEACH_CAVE_PIT` | `ED0141A` | `d01p41a` | 1503 (streamed) |
| `MAP_SKY_STORM_WAVES` | `EV0107B` | `v01p07b` | 546 + 240 animated (VRAM) |
| `MAP_SKY_GUILD_ENTRANCE` | `EG0101B` | `g01p01b` (gate open) | 878 + 78 animated (VRAM) |
| `MAP_SKY_GUILD_1F` | `EG0102A` | `g01p02a` | 752 (VRAM) |
| `MAP_SKY_GUILD_B1F` | `EG0103A` | `g01p03a` | 1984 (streamed) |
| `MAP_SKY_GUILD_B2F` | `EG0104A` | `g01p04a` | 1982 (streamed) |
| `MAP_SKY_GUILD_B2F_DOOR` | `EG0104A` + `EG0104A2m` | `g01p04a2` | 1982 (streamed) |
| `MAP_SKY_GUILD_B2F_NIGHT` | `EG0104C` | `g01p04c` | 1982 (streamed) |
| `MAP_SKY_GUILD_WIGGLYTUFF` | `EG0105A` | `g01p05a` | 734 + 24 animated (VRAM) |
| `MAP_SKY_GUILD_WIGGLYTUFF_NIGHT` | `EG0105C` | `g01p05c` | 734 + 24 animated (VRAM) |
| `MAP_SKY_GUILD_MESS_HALL` | `EG0106B` | `g01p06b` | 1336 (streamed) |
| `MAP_SKY_GUILD_CREW_ROOM` | `EG0107A` | `g01p07a` | 763 (VRAM, one layer) |
| `MAP_SKY_GUILD_CREW_ROOM_NIGHT` | `EG0107C` + `EG0107A`'s BPC, BMA | `g01p07c` | 763 (VRAM, one layer) |
| `MAP_SKY_DRENCHED_BLUFF_ENTRANCE` | `ED0211A` | `d02p11a` | 1268 (streamed) |
| `MAP_SKY_DRENCHED_BLUFF_END` | `ED0231A` | `d02p31a` | 2313 (streamed) |
| `MAP_SKY_TREASURE_TOWN_SQUARE` | `ET0101A` | `t01p01a` | 1749 (streamed) |
| `MAP_SKY_TREASURE_TOWN_WEST` | `ET0102A` | `t01p02a` | 902 + 75 animated (VRAM) |
| `MAP_SKY_CROSSROADS` | `EP0101A` | `p01p01a` | 785 + 64 animated (VRAM) |
| `MAP_SKY_BEACH_PATH` | `EP0102A` | `p01p02a` | 232 + 6 animated (VRAM) |
| `MAP_SKY_GUILD_ENTRANCE_DAY` | `EG0101A` | `g01p01a` | 877 + 23 animated (VRAM) |
| `MAP_SKY_MT_BRISTLE_ENTRANCE` | `ED0311A` | `d03p11a` | 1007 (VRAM) |
| `MAP_SKY_MT_BRISTLE_PEAK` | `ED0341A` | `d03p41a` | 533 (VRAM, one layer) |
| `MAP_SKY_BIDOOF_HOME` | `EP1501A` | `p15p01a` (cropped) | 833 + 117 animated (VRAM) |
| `MAP_SKY_DUGTRIO_TUNNEL` | `EV0303A` | `v03p03a` | 459 (VRAM) |
| `MAP_SKY_STORM_CLOUDS` | `EV0305C` | `v03p05c` | 978 (streamed, one layer) |
| `MAP_SKY_TIME_GEAR_FOREST` | `EV0306A` | `v03p06a` | 2070 (streamed) |
| `MAP_SKY_TIME_GEAR_LAKE` | `EV0307A` | `v03p07a` | 834 (VRAM) |
| `MAP_SKY_TIME_GEAR_VOLCANO` | `EV0308A` | `v03p08a` | 1021 (VRAM) |
| `MAP_SKY_TIME_FLOW` | `EV0309A` | `v03p09a` (cropped) | 889 (VRAM) |
| `MAP_SKY_GROVYLE_RUN` | `EV0311A` | `v03p11a` | 1039 (streamed) |
| `MAP_SKY_GROVYLE_CLOSEUP` | `EV0312A` | `v03p12a` | 1195 (streamed) |

The chapter-2 maps (from `MAP_SKY_GUILD_ENTRANCE`) and what was left out of
them: [SkyChapter2.md](SkyCh2MapsAndCGs.md#ground-maps); the chapter-3 maps (from
`MAP_SKY_TREASURE_TOWN_SQUARE`), the two cropped ones and the river left
still on the square: [SkyChapter3.md](SkyCh3MapsAndCGs.md#ground-maps). Where EoS has two levels
over one BPC (g01p01b / g01p01b2, g01p04a / g01p04a2, g01p07a / g01p07c),
the demake shares the files the same way: a `<STEM>2m` BMA, or one map's
BPC and BMA under another's BPL (`gMapFilesTable` names each file).

Converter: [`tools/convert_eos_ground_map.py`](../../tools/convert_eos_ground_map.py)

```bash
tools/convert_eos_ground_map.py EOS.nds d01p11b ED0111B --render check.png
tools/convert_eos_ground_map.py EOS.nds g01p04a2 EG0104A --bma EG0104A2 --compare   # files already written
tools/convert_eos_ground_map.py EOS.nds v03p09a EV0309A --crop-chunks 1 2 11 8      # only chunks x 1-11, y 2-9
```

- Lossless: EoS and RT share 4bpp tiles, 3×3-tile chunks and 16-colour
  palettes, so tiles, palettes and chunk layouts are copied, not re-quantized.
  `--render` draws the written RT files back to a PNG; `--compare` compares
  them (BPA frame 0) with skytemple's render of the EoS level: every map
  except the hand-built `EV0107B` is pixel-identical. The regression check
  `sky_map_files` keeps each render's sha1.
- Both EoS layers become the RT dual-layer map (EoS upper layer → RT layer 0,
  in front of sprites). On maps that fit VRAM, palette animations and up to
  two animated BPAs are kept (`--no-palette-animation` leaves the palette
  animation out); streamed maps animate their BPAs as below.
- Maps over the VRAM tile budget (1024 dual-layer, 896 single-layer) are
  streamed by `src/ground_bg_tile_stream.c`, which has no tile-flip bits, so
  the converter bakes flipped tiles for those. In the sky build a streamed map
  can have up to 4096 tiles (the source-to-slot table comes from the heap
  while it streams), and one screen of it must fit the 1023 VRAM slots.
- **Tile animation on streamed maps** (the waterfalls of D04P11A and
  P03P01A / P03P02A): each animated BPA tile, once per flip a chunk uses,
  gets a pool id of its own after the static tiles (frame 0 in the BPC, so
  the render hashes stay frame 0's); its other frames go to
  `data/map_bg_anim/<STEM>1.bpa` in the streamer's layout (a *stream BPA*:
  u16 0, u16 groups, then per group the first id, tiles, frames, the offset
  of frames 1.. and up to 8 durations), named as the map's first BPA in
  `gMapFilesTable`. `ground_bg.c` hands it to the streamer
  (`GroundBgTileStream_SetAnim`) instead of RT's BPA slots; the streamer
  ticks each group once a ground frame (each frame shows for EoS's
  duration), uploads an animated id in its current frame, and when the
  frame changes, the next flush (`DoScheduledMemCopies`, before the
  tilemaps) re-copies the ids the latest remap shows and drops the other
  cached ones from VRAM (ARM code in IWRAM: about 35k cycles for
  D04P11A's ~450 visible waterfall tiles, inside VBlank). `--compare
  --frame N` checks frame N against skytemple's render (both waterfalls:
  identical for frames 0-2); `--no-stream-anim` writes frame 0 only.
  Drenched Bluff's end (D02P31A), the mess hall (G01P06B) and Treasure
  Town's square (T01P01A, its river) are streamed maps that still bake
  frame 0 (not converted again). Checks: `ch5_waterfall_animates`, `ch8_waterfalls_animate`,
  `ch9_waterfalls_animate`, `ch11_waterfall_animates`
  (`checks/stream_anim.py`: the visible animated tiles in VRAM are their
  current frame's, every frame comes round, no dropped frames).
- Collision comes from the EoS BMA.
- New BPCs stay uncompressed in ROM (streamed like the café's);
  `tools/compress_ground_assets.py` skips `E*.bpc`.

The stormy sea (`EV0107B`) has its own builder,
[`tools/make_sky_storm_waves_map.py`](../../tools/make_sky_storm_waves_map.py)
(`tools/make_sky_storm_waves_map.py EOS.nds`). `v01p07b`'s sky is 680 tiles,
too many next to the waves' 48 tiles and 240 animated ones, so the builder
leaves out the sky's top two chunk rows (above the view) and pools only the
chunks the map uses. EoS draws the dark clouds as sprites fixed in the
world; they were captured from DeSmuME's OBJ layer, placed in map
coordinates (`graphics/custom/sky_storm/clouds.png`, two colours), and baked
into the front layer's empty chunks above the waves on palette 1 (unused by
EoS's chunks), so they move with the sky. Its waves BPA is byte-identical to
`v01p01a`'s, so the map reuses `EV0101A1.bpa`. The lightning (the same
cloud object's lit frames) is drawn over the map at run time, see
[What plays](SkyWhatPlays.md#what-plays).

Map registration: `include/constants/ground_map.h`, `include/map_files_table.h`,
`src/map_files_table.c`, `src/ground_map_conversion_table.c`,
`src/map_script_table.c`, `src/ground_files_table.c` (sorted by name; the
block is inserted under `#ifdef SKY_STORY` and later indices shift by
`SKY_GROUND_FILES`), `src/ground_map_files_sky.c`.

`SELECT_MAP` also selects the script file of the map in `gMapScriptTable`, so
each EoS map points at the station file whose groups use it (gs178 for the
beach, guild and storm scenes, gs179 for Beach Cave Pit, gs180 for every
chapter-2 map: [SkyChapter2.md](SkyCh2MapsAndCGs.md#station-gs180), gs181 for
every chapter-3 map: [SkyChapter3.md](SkyCh3MapsAndCGs.md#station-gs181)).

---
