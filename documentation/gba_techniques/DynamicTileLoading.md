# Dynamic Tile Loading (Ground BG Streamer)

---

## Index

- [Problem](#problem)
- [Idea](#idea)
- [Data flow](#data-flow)
- [Frame loop](#frame-loop)
- [Pitfalls (do not skip)](#pitfalls-do-not-skip)
- [When to reuse](#when-to-reuse)
- [Code map](#code-map)
- [Reference use](#reference-use)

---

## Problem

GBA background tilemaps use a **10-bit tile index** (slots `0..1023` in a charblock). Rescue Team ground maps expand chunk tilemaps into those slots via `CopyBpcTilesToVram`.

If a map has **more unique 8×8 tiles than available VRAM slots** (`unk6`, typically `0x400` for dual-layer town maps), you cannot preload the whole set. Downscaling art works but destroys pixel fidelity. Dumping a huge decompressed BPC onto the **main heap** (~147KB) next to GroundBg scratch/tilemaps often **OOM → `FATAL_ERROR` → black screen**.

---

## Idea

Keep the **full source tile set** addressable (prefer **ROM**, not heap). Treat VRAM as a **cache**:

1. Intermediate maps (`tileMappings` / CPU `bgTilemaps`) store **source tile IDs** in bits `0..11` (palette in `12..15`) — wider than hardware.
2. Each camera move that changes the visible tile window: expand chunks → **remap** source IDs → VRAM slot IDs.
3. Upload only the **missed** tile gfx into free/evicted slots.
4. Hardware BG entries always see **10-bit slots**; scrolling within a tile only updates BG offsets.

```
ROM/EWRAM source tiles (N can be > VRAM slots)
        │
        ▼
  chunk expand ──► CPU tilemap (source IDs)
        │
        ▼
  Remap / EnsureTile ──► slot cache (≤ unk6)
        │
        ▼  (after VBlank, with tilemap DMA)
  VRAM charblock (4bpp @ 0x8000 / 8bpp café @ 0x4000)
```

---

## Data flow

| Stage | What lives where |
|-------|------------------|
| BPC tiles | Prefer **uncompressed ROM** (`INCBIN` raw `.bpc`) so `OpenGroundFileData` returns a stable pointer — no huge heap copy. **4bpp** = 32 B/tile; **8bpp café** = 64 B/tile. |
| Chunk defs | Loaded once into `tileMappings` (source IDs + pal). |
| Visible window | `CallMapTilemapRenderFunc` writes **source** IDs into `gBgTilemaps[]` (cleared first on stream rebuild). |
| Slot cache | `sSourceToSlot[]` / `sSlotToSource[]` + free-bit set + clock stamps. |
| Hardware | After remap: tilemap entries are `slot \| (pal << 12)`; gfx in VRAM slots. 8bpp ignores palette nibble. |

Install paths (extra `bppMode` arg: `GROUND_STREAM_4BPP` / `GROUND_STREAM_8BPP`):

- `GroundBgTileStream_InstallRom` — ROM pointer (café).
- `GroundBgTileStream_InstallOwned` — take ownership of heap LZ buffer (avoid a second copy).
- `GroundBgTileStream_Install` — alloc + copy (last resort).

Activation: `layerSpecs->numTiles > groundBg->unk52C.unk6`.

**8bpp café layout:** BPL flag `0x8B` → `gGroundMap8bpp`; BG2+BG3 `BGCNT_256COLOR` + `CHARBASE(1)`; art tiles at indices **128–767** (`0x6000–0xFFFF`, **640** slots) so font/chrome at `0x4F00–0x5FFF` is preserved. Art maps at SB **0/1** (`0x0000–0x0FFF`) — not SB 8 (aliases tile 0). Vanilla `ShowWindows` starts window tile gfx at tile **2**, which would overwrite SB 0/1; café explore starts at tile **128** instead (UI maps at SB **6/7**, 256 window tiles). When a stack needs more, **`gGroundMap8bppWideUi`** parks art maps at SB **30/31** (pool end **704**), blanks art under menu rects, and loads window gfx from tile **2** in low VRAM — café art stays visible around the UI. `unk6 = 768` (absolute end). Exit reloads the font sheet. Left-edge fade tiles are forced transparent via `sub_8009388` / `InitText`. Entering café clears SB 0/1 (+ legacy 30/31) and keeps BG1 fill clear. The 3×3 dual-layer renderer fills a **32×24** tile window; Remap that whole window in **two passes**, both layers. Pass A stamps each cached tile and rewrites it in place, recording misses in a per-tilemap bitmap (`sMissBits`, 384 bytes; a cell list did not fit in EWRAM). Pass B allocates only the misses, in the same order. Invariant: every visible cached tile is stamped before any allocation. **Never Remap at map-load’s default camera** (`sUnknownPosition`) — that window can exceed the pool and poison the slot cache; first `sub_80A4764` at the player camera is the only Remap.

---

## Frame loop

Hooked from `sub_80A4764` (ground BG update) and `DoScheduledMemCopies`:

1. **Update camera** (`tilePos` / `chunkPos` / BG scroll regs).
2. **`NeedsRebuild`?** Same `tilePos` as last remap → **skip** clear/render/remap and **skip** tilemap DMA (`unk52A`). Only refresh BG offsets (cheap sub-tile scroll).
3. On rebuild: clear CPU tilemaps → render source IDs → `RemapVisibleTilemaps` in two passes. Pass A stamps and rewrites cached cells and records misses. Pass B allocates only the misses. Uploads are **queued**, with no VRAM writes yet.
4. After `WaitForNextFrame` / in **`DoScheduledMemCopies`**: `FlushUploads` **then** BG tilemap DMA so gfx and map commit together in VBlank.

Eviction: free bits first; else clock-hand on slots **not** stamped for the current rebuild and **not** `sOnScreenClock` (still referenced by the displayed map).

**Remap cost (measured in Spinda's Café).** The earlier three-pass remap (stamp, alloc, rewrite) over the 32×24 window overran the frame on every tile crossing. Two passes fixed most of it. Over 821 frames of movement, dropped frames went from 82 to 3 for walking and from 197 to 7 for running. The same walk on Pokémon Square drops 0. Dropped frames are counted with the lag recipe in [cloud_sessions.md](../cloud_sessions.md#measuring-lag). The remaining stalls are isolated single frames when first entering the top of the room, where many new tiles arrive at once.

---

## Pitfalls (do not skip)

1. **Heap OOM** — Do not keep a decompressed ~60KB+ BPC on the heap while GroundBg already holds scratch + mappings. Prefer ROM tiles or adopt the existing buffer.
2. **Mid-frame VRAM uploads** — Writing charblocks while the old tilemap is still displayed causes sparkle / wrong tiles. Queue uploads; flush with tilemap DMA after VBlank.
3. **Evicting on-screen slots** — Never overwrite gfx for slots still in the displayed tilemap until the new map is committed (`sOnScreenClock`).
4. **Remap without clear** — Remap mutates CPU tilemaps in place (source → slot). Next rebuild must clear (or rewrite every cell) before render, or stale slot IDs are treated as source IDs.
5. **Check rebuild after camera update** — `NeedsRebuild` must see **this** frame’s `tilePos`, not last frame’s.
6. **LZ + scratch** — Oversized GMLZ BPC won’t fit `unkE×256` scratch; free scratch before decompress or use ROM/raw.

---

## When to reuse

Good fit when:

- Unique tiles **> ~1024** but **visible unique tiles ≪ 1024** (camera windows a large map).
- Art must stay **native resolution** / high tile variety (indoors, large overworlds, detailed custom maps).
- You can keep source gfx in **ROM** (or a single stolen buffer).

Poor fit when:

- A single screen needs **more unique tiles than VRAM slots** (no amount of streaming helps).
- You need random access into **LZ-only** tile data without a decompressed backing store.

---

## Code map

| Piece | Path |
|-------|------|
| Streamer | [`src/ground_bg_tile_stream.c`](../../src/ground_bg_tile_stream.c), [`include/ground_bg_tile_stream.h`](../../include/ground_bg_tile_stream.h) |
| Load / adopt / ROM | [`src/ground_bg.c`](../../src/ground_bg.c) (`sub_80A2FBC`), [`src/ground_assets.c`](../../src/ground_assets.c) |
| VBlank flush + tilemap DMA | [`src/graphics_memory.c`](../../src/graphics_memory.c) (`DoScheduledMemCopies`) |
| Map→BPC tool | [`tools/convert_ground_map_png.py`](../../tools/convert_ground_map_png.py) |
| Skip LZ for streamed BPC | [`tools/compress_ground_assets.py`](../../tools/compress_ground_assets.py) (`T01P08c.bpc` excluded), raw `INCBIN` in map file tables |

---

## Reference use

**Spinda’s Café** indoor map (`T01P08*`, ~1840 **8bpp** tiles, 520×400 source, 147 palette colors): see [`documentation/Features/SpindaCafe.md`](../Features/SpindaCafe.md). Dual-layer (`unk0 = 6`); BPC shipped uncompressed in ROM; convert with `--bpp 8` for exact PNG pixels. 4bpp cannot hit 1:1 on this art (illegal >15-color tiles + palette packing).
