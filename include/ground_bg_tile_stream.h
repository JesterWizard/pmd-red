#ifndef GUARD_GROUND_BG_TILE_STREAM_H
#define GUARD_GROUND_BG_TILE_STREAM_H

#include "structs/str_ground_bg.h"

/* Source tile ids in tileMappings use bits 0-11 (up to 4095); bits 12-15 = palette.
 * Hardware BG entries only have a 10-bit tile field, so maps with numTiles > unk6
 * keep graphics in ROM/EWRAM and remap the visible window into VRAM on camera moves.
 *
 * 4bpp: VRAM+0x8000, 32 B/tile, up to 1024 slots (CHARBASE2).
 * 8bpp café: CHARBASE1 indices 128..767 (VRAM+0x6000..0xFFFF, 640 tiles) so
 * font/chrome at 0x4F00–0x5FFF stays intact. Art maps at SB 0/1 (0x0000–0x0FFF).
 * Window tile gfx must start at tile 128+ (see ShowWindowsInternal) so dialogue
 * cannot stomp those maps; UI maps at SB 6/7. Never SB 8 for art maps (aliases
 * CHARBASE1 tile 0). */

#define GROUND_STREAM_4BPP 0
#define GROUND_STREAM_8BPP 1

/* The source-tile -> VRAM-slot table (sSourceToSlot). Red's build keeps a
 * static 2048-entry table in EWRAM. The sky build allocates one entry per
 * source tile from the heap while a map streams (EoS maps go past 2048 tiles:
 * d02p31a has 2313 with flips baked) and frees it with the stream, which also
 * leaves those 4 KB of EWRAM free. Macros so ground_bg_tile_stream.c keeps
 * its line numbers (FATAL_ERROR records __LINE__) in the vanilla build. */
#ifdef SKY_STORY
#define GROUND_STREAM_MAX_SOURCE_TILES 4096
#define GROUND_STREAM_SOURCE_TABLE(name) u16 *name
#define GROUND_STREAM_SOURCE_TABLE_BYTES(name) ((name) != NULL ? (u32)sNumTiles * sizeof(u16) : 0)
#define GROUND_STREAM_SOURCE_TABLE_FREE(name) \
    do { if ((name) != NULL) MemoryFree(name); (name) = NULL; } while (0)
#define GROUND_STREAM_SOURCE_TABLE_ALLOC(name, n) \
    do { \
        (name) = MemoryAlloc((n) * sizeof(u16), MEMALLOC_GROUP_6); \
        if ((name) == NULL) \
            FATAL_ERROR("ground tile stream: table alloc failed"); \
        CpuFill16(0, (name), (n) * sizeof(u16)); \
    } while (0)
#else
#define GROUND_STREAM_MAX_SOURCE_TILES 2048
#define GROUND_STREAM_SOURCE_TABLE(name) u16 name[GROUND_STREAM_MAX_SOURCE_TILES]
#define GROUND_STREAM_SOURCE_TABLE_BYTES(name) sizeof(name)
#define GROUND_STREAM_SOURCE_TABLE_FREE(name) CpuFill16(0, (name), sizeof(name))
#define GROUND_STREAM_SOURCE_TABLE_ALLOC(name, n) do { } while (0)
#endif

/* Sky build: tile animation (EoS BPAs) on streamed maps, see
 * ground_bg_tile_stream.c. A macro so Reset keeps its line count in Red's
 * build. */
#ifdef SKY_STORY
void GroundBgTileStream_ClearAnim(void);
/* streamBpa: the map's stream BPA (tools/convert_eos_ground_map.py), after Install */
void GroundBgTileStream_SetAnim(const void *streamBpa);
/* once a ground frame (sub_80A4764): advance the animations */
void GroundBgTileStream_TickAnim(void);
#define GROUND_STREAM_RESET_ANIM() do { GroundBgTileStream_ClearAnim(); GroundBgTileStream_ClearPacked(); } while (0)
#else
#define GROUND_STREAM_RESET_ANIM() do { } while (0)
#endif

#define GROUND_STREAM_8BPP_FIRST_SLOT 128
#define GROUND_STREAM_8BPP_VRAM_SLOTS 768 /* absolute end; free pool = 128..767 */
/* Wide-UI: art maps park at SB 30/31 (CHARBASE1 slots 704–767). */
#define GROUND_STREAM_8BPP_MENU_MAP_SLOTS 704
#define GROUND_STREAM_8BPP_VRAM_BASE (VRAM + 0x4000)
#define GROUND_STREAM_8BPP_TILE_VRAM_BASE \
    (GROUND_STREAM_8BPP_VRAM_BASE + GROUND_STREAM_8BPP_FIRST_SLOT * 64) /* 0x6000 */

void GroundBgTileStream_Reset(void);
bool8 GroundBgTileStream_IsActive(void);
bool8 GroundBgTileStream_Is8bpp(void);

/* Copy all BPC tile gfx into a heap buffer and clear the VRAM tile pool.
 * Returns TRUE when streaming is required (numTiles > vramSlots).
 * bppMode: GROUND_STREAM_4BPP or GROUND_STREAM_8BPP. */
bool8 GroundBgTileStream_Install(const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode);

bool8 GroundBgTileStream_InstallOwned(void *ownedBase, const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode);

bool8 GroundBgTileStream_InstallRom(const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode);

#ifdef SKY_STORY
/* A packed map's tile ref (tools/pack_stream_tiles.py): the unique tile's
 * index and the flips that make the map's tile from it. */
#define STREAM_REF_INDEX 0x3FFF
#define STREAM_REF_HFLIP 0x4000
#define STREAM_REF_VFLIP 0x8000

/* A streamed 4bpp map kept as unique tiles and refs, both in ROM. FALSE when
 * its tiles fit VRAM (not packed by the tool). */
bool8 GroundBgTileStream_InstallPacked(const u16 *refs, const u8 *uniqueTiles, s32 numTiles, s32 vramSlots);
void GroundBgTileStream_ClearPacked(void);
#endif

bool8 GroundBgTileStream_NeedsRebuild(GroundBg *groundBg);

/* Force the next ground update to clear/render/remap. Also resets the slot
 * cache so a discarded provisional Remap cannot poison the first real one. */
void GroundBgTileStream_Invalidate(void);

/* Café wide-UI: shrink/restore the 8bpp slot pool around SB 30/31 map parking. */
void GroundBgTileStream_SetCafeWideUiSlots(bool8 menuMode);

void GroundBgTileStream_RemapVisibleTilemaps(GroundBg *groundBg);

void GroundBgTileStream_FlushUploads(void);
#ifdef SKY_STORY
u32 GroundBgTileStream_PendingUploads(void);
#endif

#endif /* GUARD_GROUND_BG_TILE_STREAM_H */
