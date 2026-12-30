#include "global.h"
#include "globaldata.h"
#include "ground_bg_tile_stream.h"
#include "cpu.h"
#include "memory.h"
#include "debug.h"
#include "gba/macro.h"
#ifdef SKY_STORY
#include "sky_story.h"
#include "text_1.h"
#endif

#define STREAM_MAX_SOURCE_TILES GROUND_STREAM_MAX_SOURCE_TILES
/* Café screens can need ~640 unique 8bpp tiles in one remap; keep them queued so
 * FlushUploads commits with the tilemap DMA instead of mid-frame copies. */
#define STREAM_MAX_UPLOADS 640
#define STREAM_VRAM_BASE_4BPP (VRAM + 0x8000)
/* 3×3 dual-layer renderer fills rows 0..23 only (see RenderChunksToBgTilemaps_3x3).
 * Must Remap this whole buffer — a smaller “viewport only” window leaves black
 * holes in the scroll margin when the camera moves. */
#define STREAM_VISIBLE_TILEMAP_ENTRIES (32 * 24)

static EWRAM_DATA bool8 sActive = FALSE;
static EWRAM_DATA bool8 sPrimed = FALSE;
static EWRAM_DATA u8 sBppMode = GROUND_STREAM_4BPP;
static EWRAM_DATA u16 sTileBytes = 32;
static EWRAM_DATA u32 sVramBase = STREAM_VRAM_BASE_4BPP;
static EWRAM_DATA u16 sFirstSlot = 1;
static EWRAM_DATA s16 sNumTiles = 0;      /* includes null tile 0 */
static EWRAM_DATA s16 sVramSlots = 0;
static EWRAM_DATA u8 *sTileGfx = NULL;    /* pointer to tile 1..N-1 gfx */
static EWRAM_DATA void *sOwnedBase = NULL;
static EWRAM_DATA GROUND_STREAM_SOURCE_TABLE(sSourceToSlot);
static EWRAM_DATA u16 sSlotToSource[1024];
static EWRAM_DATA u16 sSlotStamp[1024];
static EWRAM_DATA u32 sFreeBits[32];
static EWRAM_DATA u16 sFreeCount = 0;
static EWRAM_DATA u16 sClock = 1;
static EWRAM_DATA u16 sOnScreenClock = 0;
static EWRAM_DATA u16 sClockHand = 1;
static EWRAM_DATA s16 sCachedTileX = -1;
static EWRAM_DATA s16 sCachedTileY = -1;
static EWRAM_DATA u16 sUploadSlot[STREAM_MAX_UPLOADS];
static EWRAM_DATA u16 sUploadSource[STREAM_MAX_UPLOADS];
static EWRAM_DATA u16 sUploadCount = 0;
static EWRAM_DATA s16 sSavedVramSlots = 0;
/* Misses recorded by pass A of one remap: one bit per visible cell, per visible
 * tilemap (NUM_LAYERS x 2 bgs at most). Pass B walks the set bits in cell order.
 * A bitmap, not a cell list, because EWRAM has no room for a 4-tilemap list. */
#define STREAM_MAX_REMAP_TILEMAPS 4
#define STREAM_MISS_WORDS (STREAM_VISIBLE_TILEMAP_ENTRIES / 32)
static EWRAM_DATA u32 sMissBits[STREAM_MAX_REMAP_TILEMAPS][STREAM_MISS_WORDS];

void GroundBgTileStream_Reset(void)
{
    if (sOwnedBase != NULL) {
        MemoryFree(sOwnedBase);
        sOwnedBase = NULL;
    }
    sTileGfx = NULL;
    sActive = FALSE;
    sPrimed = FALSE;
    sBppMode = GROUND_STREAM_4BPP;
    sTileBytes = 32;
    sVramBase = STREAM_VRAM_BASE_4BPP;
    sFirstSlot = 1;
    sNumTiles = 0;
    sVramSlots = 0;
    sSavedVramSlots = 0;
    sFreeCount = 0;
    sClock = 1;
    sOnScreenClock = 0;
    sClockHand = 1;
    sCachedTileX = -1;
    sCachedTileY = -1;
    sUploadCount = 0; GROUND_STREAM_RESET_ANIM();
    GROUND_STREAM_SOURCE_TABLE_FREE(sSourceToSlot);
    CpuFill16(0, sSlotToSource, sizeof(sSlotToSource));
    CpuFill16(0, sSlotStamp, sizeof(sSlotStamp));
    CpuFill16(0, sFreeBits, sizeof(sFreeBits));
}

bool8 GroundBgTileStream_IsActive(void)
{
    return sActive;
}

bool8 GroundBgTileStream_Is8bpp(void)
{
    return sActive && sBppMode == GROUND_STREAM_8BPP;
}

static void MarkFree(u16 slot)
{
    sFreeBits[slot >> 5] |= (1u << (slot & 31));
    sFreeCount++;
}

static void MarkUsed(u16 slot)
{
    u32 mask = (1u << (slot & 31));
    u32 *word = &sFreeBits[slot >> 5];

    if (*word & mask) {
        *word &= ~mask;
        if (sFreeCount > 0)
            sFreeCount--;
    }
}

static void BuildFreeList(s32 vramSlots)
{
    s32 i;
    u16 first = sFirstSlot;

    CpuFill16(0, sFreeBits, sizeof(sFreeBits));
    sFreeCount = 0;
    for (i = first; i < vramSlots; i++)
        MarkFree((u16)i);
    sClockHand = first;
}

#ifdef SKY_STORY
static EWRAM_INIT bool8 sAdoptPicture = FALSE; static EWRAM_DATA const u16 *sTileRefs = NULL; /* packed maps */
#endif

static void ClearVramPool(s32 vramSlots)
{
    u32 tileBytes = sTileBytes;
    u16 first = sFirstSlot;
    u32 clearSlots;

    /* Never wipe slots 1..(first-1) — 8bpp café leaves those for font/chrome.
     * Do clear tile 0: empty/failed remap entries index it, and it must be
     * fully transparent (not leftover map/title bytes). */
    if (first >= vramSlots)
        return;
#ifdef SKY_STORY
    if (gSkyKeepTilemaps) { /* GroundMap_SkySwapPanel: the picture stays up */
        sAdoptPicture = TRUE; /* the next remap: AdoptPicture */
        BuildFreeList(vramSlots);
        return;
    }
#endif
    CpuFill16(0, (void *)sVramBase, tileBytes);
    clearSlots = (u32)(vramSlots - first);
    CpuFill16(0, (void *)(sVramBase + first * tileBytes), tileBytes);
    if (clearSlots > 1)
        CpuFill16(0xFFFF, (void *)(sVramBase + (first + 1) * tileBytes), (clearSlots - 1) * tileBytes);
    BuildFreeList(vramSlots);
}

static bool8 ActivateStream(const u16 *tileData, s32 numTiles, s32 vramSlots, void *ownedBase, u8 bppMode)
{
    GroundBgTileStream_Reset();

    if (numTiles <= vramSlots || numTiles <= 1)
        return FALSE;
    if (numTiles > STREAM_MAX_SOURCE_TILES)
        FATAL_ERROR("ground tile stream: too many source tiles");
    if (tileData == NULL)
        FATAL_ERROR("ground tile stream: null tiles");
    if (vramSlots > 1024)
        vramSlots = 1024;

    sBppMode = bppMode;
    if (bppMode == GROUND_STREAM_8BPP) {
        sTileBytes = 64;
        sVramBase = GROUND_STREAM_8BPP_VRAM_BASE;
        sFirstSlot = GROUND_STREAM_8BPP_FIRST_SLOT;
        if (vramSlots > GROUND_STREAM_8BPP_VRAM_SLOTS)
            vramSlots = GROUND_STREAM_8BPP_VRAM_SLOTS;
    }
    else {
        sTileBytes = 32;
        sVramBase = STREAM_VRAM_BASE_4BPP;
        sFirstSlot = 1;
    }

    sOwnedBase = ownedBase;
    sTileGfx = (u8 *)tileData;
    sNumTiles = numTiles;
    sVramSlots = vramSlots; GROUND_STREAM_SOURCE_TABLE_ALLOC(sSourceToSlot, numTiles);
    ClearVramPool(vramSlots);
    sActive = TRUE;
    return TRUE;
}

bool8 GroundBgTileStream_InstallOwned(void *ownedBase, const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode)
{
    if (ownedBase == NULL)
        FATAL_ERROR("ground tile stream: null owned buffer");
    return ActivateStream(tileData, numTiles, vramSlots, ownedBase, bppMode);
}

bool8 GroundBgTileStream_InstallRom(const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode)
{
    return ActivateStream(tileData, numTiles, vramSlots, NULL, bppMode);
}

bool8 GroundBgTileStream_Install(const u16 *tileData, s32 numTiles, s32 vramSlots, u8 bppMode)
{
    s32 dataTiles;
    s32 bytes;
    void *owned;
    u16 tileBytes = (bppMode == GROUND_STREAM_8BPP) ? 64 : 32;

    if (numTiles <= vramSlots || numTiles <= 1) {
        GroundBgTileStream_Reset();
        return FALSE;
    }
    if (numTiles > STREAM_MAX_SOURCE_TILES)
        FATAL_ERROR("ground tile stream: too many source tiles");
    if (vramSlots > 1024)
        vramSlots = 1024;

    dataTiles = numTiles - 1;
    bytes = dataTiles * tileBytes;
    owned = MemoryAlloc(bytes, MEMALLOC_GROUP_6);
    if (owned == NULL)
        FATAL_ERROR("ground tile stream: alloc failed");

    CpuCopy(owned, tileData, bytes);
    return GroundBgTileStream_InstallOwned(owned, owned, numTiles, vramSlots, bppMode);
}

bool8 GroundBgTileStream_NeedsRebuild(GroundBg *groundBg)
{
    MapRender *mapRender;
    s16 tx, ty;

    if (!sActive || groundBg == NULL)
        return FALSE;

    mapRender = &groundBg->mapRender[0];
    tx = mapRender->tilePos.x;
    ty = mapRender->tilePos.y;
    if (sPrimed && tx == sCachedTileX && ty == sCachedTileY)
        return FALSE;
    return TRUE;
}

#ifdef SKY_STORY
/* Explorers of Sky demake: tile animation on streamed maps (EoS BPAs).
 * tools/convert_eos_ground_map.py gives each animated BPA tile of a streamed
 * map (one per flip a chunk uses) a pool id of its own: frame 0 is in the
 * BPC like any tile, frames 1.. are in the map's stream BPA (<STEM>1.bpa,
 * packed by tools/pack_stream_tiles.py: each tile as its index in the map's
 * tile pool):
 *   u16 0 (an RT BPA's tile count is never 0), u16 number of groups,
 *   per group: u16 first pool id, u16 tiles, u16 frames, u16 0,
 *              u32 offset of frames 1.. (frame-major, a u16 pool index a tile),
 *              u32 duration (in ground frames) of each of up to 10 frames.
 * Uploads of those ids take the group's current frame; when a group's frame
 * changes, the next flush re-uploads its tiles the current view shows and
 * drops the cached ones it does not (they upload the right frame when they
 * come back). EoS shows each frame for its duration, as here. */
#define STREAM_ANIM_MAX_GROUPS 2
#define STREAM_ANIM_MAX_FRAMES 10

struct StreamAnimGroupFile
{
    u16 firstSource;
    u16 numTiles;
    u16 numFrames;
    u16 unused;
    u32 framesOffset;
    u32 duration[STREAM_ANIM_MAX_FRAMES];
};

struct StreamAnimGroup
{
    const u16 *frames;  /* frames 1.., numTiles pool indexes each */
    const u32 *duration;
    u16 firstSource;
    u16 numTiles;
    u8 numFrames;
    u8 frame;
    bool8 dirty;
    s16 timer;
};

static EWRAM_DATA struct StreamAnimGroup sAnimGroups[STREAM_ANIM_MAX_GROUPS] = {0};
static EWRAM_DATA u8 sNumAnimGroups = 0;

/* An animated tile's gfx in its group's current frame; NULL for frame 0 (the
 * map's own tile) and for any other tile. */
static const u8 *StreamAnimGfx(u16 sourceId)
{
    s32 g;

    for (g = 0; g < sNumAnimGroups; g++) {
        struct StreamAnimGroup *grp = &sAnimGroups[g];
        u32 k = (u32)(sourceId - grp->firstSource);

        if (k < grp->numTiles && grp->frame != 0)
            return sTileGfx + grp->frames[(grp->frame - 1) * grp->numTiles + k] * 32;
    }
    return NULL;
}

/* A packed map's tile (tools/pack_stream_tiles.py): sTileGfx is its tile pool,
 * each tile once up to flips, sTileRefs[id - 1] its index there and the flips. ARM
 * code in IWRAM, as it runs for every upload in VBlank. */
__attribute__((section("iwram_init"), target("arm"), noinline))
static void CopyPackedTile(const u32 *src, u32 *dst, u32 flags)
{
    s32 i;
    s32 step = 1;

    if (flags & STREAM_REF_VFLIP) {
        src += 7;
        step = -1;
    }
    for (i = 0; i < 8; i++, src += step) {
        u32 row = *src;

        if (flags & STREAM_REF_HFLIP) {
            row = (row >> 24) | ((row >> 8) & 0xFF00) | ((row << 8) & 0xFF0000) | (row << 24);
            row = ((row & 0x0F0F0F0F) << 4) | ((row >> 4) & 0x0F0F0F0F);
        }
        dst[i] = row;
    }
}

static void StreamCopyTile(u16 sourceId, void *dst)
{
    const u8 *gfx = StreamAnimGfx(sourceId);

    if (gfx != NULL) {
    }
    else if (sTileRefs == NULL) {
        gfx = sTileGfx + (sourceId - 1) * sTileBytes;
    }
    else {
        u32 ref = sTileRefs[sourceId - 1];

        gfx = sTileGfx + (ref & STREAM_REF_INDEX) * 32;
        if (ref & ~STREAM_REF_INDEX) {
            CopyPackedTile((const u32 *)gfx, dst, ref);
            return;
        }
    }
    CpuFastCopy(gfx, dst, sTileBytes);
}

void GroundBgTileStream_ClearAnim(void)
{
    sNumAnimGroups = 0;
}

void GroundBgTileStream_SetAnim(const void *streamBpa)
{
    const u16 *hdr = streamBpa;
    const struct StreamAnimGroupFile *files;
    s32 g, n;

    sNumAnimGroups = 0;
    if (!sActive || sTileRefs == NULL || hdr == NULL || hdr[0] != 0)
        return;
    n = hdr[1];
    if (n > STREAM_ANIM_MAX_GROUPS)
        n = STREAM_ANIM_MAX_GROUPS;
    files = (const struct StreamAnimGroupFile *)(hdr + 2);
    for (g = 0; g < n; g++) {
        struct StreamAnimGroup *grp = &sAnimGroups[sNumAnimGroups];
        const struct StreamAnimGroupFile *f = &files[g];

        if (f->numFrames < 2 || f->numFrames > STREAM_ANIM_MAX_FRAMES
            || f->firstSource == 0 || f->firstSource + f->numTiles > sNumTiles)
            continue;
        grp->frames = (const u16 *)((const u8 *)streamBpa + f->framesOffset);
        grp->duration = f->duration;
        grp->firstSource = f->firstSource;
        grp->numTiles = f->numTiles;
        grp->numFrames = f->numFrames;
        grp->frame = 0;
        grp->dirty = FALSE;
        grp->timer = f->duration[0];
        sNumAnimGroups++;
    }
}

void GroundBgTileStream_TickAnim(void)
{
    s32 g;

    if (!sActive)
        return;
    for (g = 0; g < sNumAnimGroups; g++) {
        struct StreamAnimGroup *grp = &sAnimGroups[g];

        if (--grp->timer <= 0) {
            if (++grp->frame >= grp->numFrames)
                grp->frame = 0;
            grp->timer = grp->duration[grp->frame];
            grp->dirty = TRUE;
        }
    }
}

/* One group's re-upload: ARM code in IWRAM (ROM-fetched Thumb took about
 * twice the VBlank for d04p11a's ~450 visible waterfall tiles). For each
 * source id of the group that has a slot: shown by the latest remap
 * (stamp == clock) -> copy its tile of this frame (refs: the group's indexes
 * into the tile pool, in id order, no flips), else drop it from the cache (its slot goes
 * to the free bitmap). Returns the number of slots freed. */
__attribute__((section("iwram_init"), target("arm"), noinline))
static u32 StreamAnim_Reupload(u16 *sourceToSlot, u16 *slotToSource, const u16 *stamps,
                               u32 *freeBits, u32 clock, const u16 *refs, const u8 *pool,
                               u32 n, u8 *vram)
{
    u32 k, freed = 0;

    for (k = 0; k < n; k++) {
        u32 slot = sourceToSlot[k];

        if (slot == 0)
            continue;
        if (stamps[slot] == clock) {
            const u8 *s = pool + refs[k] * 32;
            u8 *d = vram + slot * 32;

            asm volatile("ldmia %0!, {r4-r7}\n\tstmia %1!, {r4-r7}\n\t"
                         "ldmia %0!, {r4-r7}\n\tstmia %1!, {r4-r7}"
                         : "+r"(s), "+r"(d) : : "r4", "r5", "r6", "r7", "memory");
        }
        else {
            sourceToSlot[k] = 0;
            slotToSource[slot] = 0;
            freeBits[slot >> 5] |= 1u << (slot & 31);
            freed++;
        }
    }
    return freed;
}

/* After the queued uploads, before the tilemaps are copied: the tiles of a
 * group whose frame changed, where the latest remap (sClock) shows them.
 * The slots it frees were taken (not free) before, so sFreeCount grows by
 * as many. */
static void StreamAnim_Flush(void)
{
    s32 g;

    for (g = 0; g < sNumAnimGroups; g++) {
        struct StreamAnimGroup *grp = &sAnimGroups[g];
        const u16 *refs;

        if (!grp->dirty)
            continue;
        grp->dirty = FALSE;
        refs = (grp->frame == 0) ? sTileRefs + grp->firstSource - 1
                                 : grp->frames + (grp->frame - 1) * grp->numTiles;
        sFreeCount += StreamAnim_Reupload(sSourceToSlot + grp->firstSource, sSlotToSource, sSlotStamp,
                                          sFreeBits, sClock, refs, sTileGfx, grp->numTiles,
                                          (u8 *)sVramBase);
    }
}

#define STREAM_COPY_TILE(sourceId, dst) StreamCopyTile(sourceId, dst)
#else
#define STREAM_COPY_TILE(sourceId, dst) CpuFastCopy(sTileGfx + ((sourceId) - 1) * sTileBytes, dst, sTileBytes)
#endif

static void QueueUpload(u16 sourceId, u16 slot)
{
    if (sUploadCount < STREAM_MAX_UPLOADS) {
        sUploadSlot[sUploadCount] = slot;
        sUploadSource[sUploadCount] = sourceId;
        sUploadCount++;
        return;
    }
    STREAM_COPY_TILE(sourceId, (void *)(sVramBase + slot * sTileBytes));
}

#ifdef SKY_STORY
u32 GroundBgTileStream_PendingUploads(void)
{
    return sActive ? sUploadCount : 0;
}
#endif

void GroundBgTileStream_FlushUploads(void)
{
    u16 i;

    if (!sActive || sUploadCount == 0) {
#ifdef SKY_STORY
        if (sActive)
            StreamAnim_Flush();
#endif
        return;
    }

    for (i = 0; i < sUploadCount; i++) {
        u16 sourceId = sUploadSource[i];
        u16 slot = sUploadSlot[i];

        STREAM_COPY_TILE(sourceId, (void *)(sVramBase + slot * sTileBytes));
    }
    sUploadCount = 0;
    sOnScreenClock = sClock;
#ifdef SKY_STORY
    StreamAnim_Flush();
#endif
}

/* Index of the lowest set bit; `bits` must be non-zero.
 * agbcc (matching builds) has no __builtin_ctz. */
static u32 LowestSetBitIndex(u32 bits)
{
#ifdef MODERN
    return __builtin_ctz(bits);
#else
    u32 index = 0;

    bits &= (u32)-bits;
    if (bits & 0xFFFF0000)
        index += 16;
    if (bits & 0xFF00FF00)
        index += 8;
    if (bits & 0xF0F0F0F0)
        index += 4;
    if (bits & 0xCCCCCCCC)
        index += 2;
    if (bits & 0xAAAAAAAA)
        index += 1;
    return index;
#endif
}

static u16 PopFreeSlot(void)
{
    u16 word;
    u16 slot;
    u16 first = sFirstSlot;

    if (sFreeCount == 0)
        return 0;

    for (word = 0; word < 32; word++) {
        u32 bits = sFreeBits[word];
        if (bits == 0)
            continue;
        /* Skip bits below sFirstSlot in the first partial word. */
        if (word == (first >> 5))
            bits &= ~((1u << (first & 31)) - 1);
        if (bits == 0)
            continue;
        slot = (word << 5) | (u16)LowestSetBitIndex(bits);
        MarkUsed(slot);
        return slot;
    }
    sFreeCount = 0;
    return 0;
}

#ifdef SKY_STORY
/* The remap (sClock) whose AllocSlot already swept the whole pool without
 * finding an aged slot: its later allocations take the next unstamped slot
 * instead of scanning the pool again for each tile. After a camera jump on a
 * map whose view fills the pool (d02p31a: up to 971 of 1023 slots), every
 * free slot holds the previous view, and a full scan per tile cost about a
 * second of frames. */
static EWRAM_DATA u16 sNoAgedSlotClock = 0;
#endif

/* Prefer free/empty/aged slots; else steal from the previous frame's map.
 * Never evict a slot stamped for the current Remap (avoids upload thrash).
 * One clock sweep — a failed “aged-only” pass then a second full scan was the
 * main CPU spike when the café top filled the pool. */
static u16 AllocSlot(void)
{
    u16 slot;
    u16 scanned;
    u16 limit;
    u16 first;
    u16 freeSlot;
    u16 onScreenSteal = 0;

    freeSlot = PopFreeSlot();
    if (freeSlot != 0)
        return freeSlot;

    first = sFirstSlot;
    limit = (u16)sVramSlots;
    if (sClockHand < first)
        sClockHand = first;

    for (scanned = first; scanned < limit; scanned++) {
        slot = sClockHand;
        if (++sClockHand >= limit)
            sClockHand = first;

        if (sSlotToSource[slot] == 0)
            return slot;

        if (sSlotStamp[slot] == sClock)
            continue;

#ifdef SKY_STORY
        if (sSlotStamp[slot] != sOnScreenClock || sNoAgedSlotClock == sClock) {
#else
        if (sSlotStamp[slot] != sOnScreenClock) {
#endif
            sSourceToSlot[sSlotToSource[slot]] = 0;
            sSlotToSource[slot] = 0;
            return slot;
        }

        if (onScreenSteal == 0)
            onScreenSteal = slot;
    }

    if (onScreenSteal != 0) {
#ifdef SKY_STORY
        sNoAgedSlotClock = sClock;
#endif
        if (sSlotToSource[onScreenSteal] != 0)
            sSourceToSlot[sSlotToSource[onScreenSteal]] = 0;
        sSlotToSource[onScreenSteal] = 0;
        return onScreenSteal;
    }

    return 0;
}

static u16 EnsureTile(u16 sourceId)
{
    u16 slot;

    if (sourceId == 0 || sourceId >= (u16)sNumTiles)
        return 0;

    slot = sSourceToSlot[sourceId];
    if (slot != 0) {
        sSlotStamp[slot] = sClock;
        return slot;
    }

    slot = AllocSlot();
    if (slot == 0)
        return 0;
    QueueUpload(sourceId, slot);
    sSourceToSlot[sourceId] = slot;
    sSlotToSource[slot] = sourceId;
    sSlotStamp[slot] = sClock;
    return slot;
}

/* Pass A over one visible tilemap. Cached tiles are stamped and rewritten to
 * their slot in place. Entries whose source is not cached yet are only recorded
 * (cell + tilemap index) so pass B can allocate them after every hit is stamped. */
static void StampAndCollectMisses(u16 *tilemap, s32 tilemapIndex)
{
    s32 i;

    for (i = 0; i < STREAM_VISIBLE_TILEMAP_ENTRIES; i++) {
        u16 entry = tilemap[i];
        u16 sourceId = entry & 0x0FFF;
        u16 slot;

        if (sourceId == 0)
            continue;
        if (sourceId >= (u16)sNumTiles) {
            tilemap[i] = entry & 0xF000;
            continue;
        }
        slot = sSourceToSlot[sourceId];
        if (slot != 0) {
            sSlotStamp[slot] = sClock;
            tilemap[i] = slot | (entry & 0xF000);
        }
        else {
            sMissBits[tilemapIndex][i >> 5] |= (1u << (i & 31));
        }
    }
}

/* Pass B: allocate slots for the recorded misses, in the same order as the
 * collection (tilemap order, then cell order). A source missed twice reuses the
 * slot allocated for its first miss. Clears the bitmap as it goes. */
static void AllocMissesAndRewrite(u16 **tilemaps, s32 numTilemaps)
{
    s32 t;
    s32 w;

    for (t = 0; t < numTilemaps; t++) {
        for (w = 0; w < STREAM_MISS_WORDS; w++) {
            u32 bits = sMissBits[t][w];

            sMissBits[t][w] = 0;
            while (bits != 0) {
                u16 cell = (u16)((w << 5) | LowestSetBitIndex(bits));
                u16 *tilemap = tilemaps[t];
                u16 entry = tilemap[cell];
                u16 sourceId = entry & 0x0FFF;
                u16 slot = sSourceToSlot[sourceId];

                bits &= bits - 1;
                if (slot == 0)
                    slot = EnsureTile(sourceId);
                tilemap[cell] = (slot != 0) ? (slot | (entry & 0xF000)) : (entry & 0xF000);
            }
        }
    }
}

void GroundBgTileStream_Invalidate(void)
{
    sPrimed = FALSE;
    sCachedTileX = -1;
    sCachedTileY = -1;
    sOnScreenClock = 0;
    sUploadCount = 0;
    /* Drop any provisional slot cache so the next Remap starts clean. */
    if (sActive && sVramSlots > 0) {
        CpuFill16(0, sSourceToSlot, GROUND_STREAM_SOURCE_TABLE_BYTES(sSourceToSlot));
        CpuFill16(0, sSlotToSource, sizeof(sSlotToSource));
        CpuFill16(0, sSlotStamp, sizeof(sSlotStamp));
        BuildFreeList(sVramSlots);
        sClock = 1;
        sClockHand = sFirstSlot;
    }
}

void GroundBgTileStream_SetCafeWideUiSlots(bool8 menuMode)
{
    if (!sActive || sBppMode != GROUND_STREAM_8BPP)
        return;

    if (menuMode) {
        if (sSavedVramSlots == 0)
            sSavedVramSlots = sVramSlots;
        if (sVramSlots > GROUND_STREAM_8BPP_MENU_MAP_SLOTS)
            sVramSlots = GROUND_STREAM_8BPP_MENU_MAP_SLOTS;
    }
    else if (sSavedVramSlots != 0) {
        sVramSlots = sSavedVramSlots;
        sSavedVramSlots = 0;
    }
    GroundBgTileStream_Invalidate();
}

#ifdef SKY_STORY
/* The first remap after GroundMap_SkySwapPanel: the old map's picture is still
 * on the screen, from its tilemaps in VRAM. A cell whose new tile has the same
 * pixels as the one shown keeps that slot, and no slot shown is given to
 * another tile, so the new tilemaps replace the old picture in one copy with
 * nothing on screen overwritten before it. */
static void AdoptPicture(u16 **tilemaps, s32 numTilemaps)
{
    s32 t, i, w;

    for (t = 0; t < numTilemaps; t++) {
        /* ScheduleBgTilemapCopy(2 / 3) puts a 4bpp map's at 14 / 15 */
        const u16 *shown = (const u16 *)BG_SCREEN_ADDR(14 + (tilemaps[t] - &gBgTilemaps[2][0][0]) / 0x400);

        for (i = 0; i < STREAM_VISIBLE_TILEMAP_ENTRIES; i++) {
            u16 sourceId = tilemaps[t][i] & 0x0FFF;
            u16 slot = shown[i] & 0x03FF;
            const u32 *old;
            u32 new[64 / 4]; /* an 8bpp tile's size */

            if (slot < sFirstSlot || slot >= sVramSlots)
                continue;
            MarkUsed(slot);
            if (sourceId == 0 || sourceId >= (u16)sNumTiles
             || sSourceToSlot[sourceId] != 0 || sSlotToSource[slot] != 0)
                continue;
            old = (const u32 *)(sVramBase + slot * sTileBytes);
            StreamCopyTile(sourceId, new);
            for (w = 0; w < sTileBytes / 4; w++) {
                if (old[w] != new[w])
                    break;
            }
            if (w == sTileBytes / 4) {
                sSourceToSlot[sourceId] = slot;
                sSlotToSource[slot] = sourceId;
                sSlotStamp[slot] = sClock;
            }
        }
    }
}
#endif

/* Remaps every visible tilemap in two passes. Pass A (StampAndCollectMisses)
 * stamps all cached visible tiles and rewrites them, recording the misses. Only
 * after that does pass B (AllocMissesAndRewrite) allocate slots, so AllocSlot
 * never evicts a tile this rebuild still shows. Both layers are stamped before
 * any alloc so BG2 cannot starve BG3. Layer 0 is collected before layer 1, and
 * bgTilemaps[0] before bgTilemaps[1], so allocation order is unchanged. */
void GroundBgTileStream_RemapVisibleTilemaps(GroundBg *groundBg)
{
    s32 layer;
    s32 t;
    s32 numTilemaps = 0;
    u16 *tilemaps[STREAM_MAX_REMAP_TILEMAPS];
    MapRender *mapRender;

    if (!sActive || groundBg == NULL)
        return;

    sClock++;
    if (sClock == 0) {
        sClock = 1;
        CpuFill16(0, sSlotStamp, sizeof(sSlotStamp));
        sOnScreenClock = 0;
    }

    for (layer = 0; layer < groundBg->unk474; layer++) {
        mapRender = &groundBg->mapRender[layer];
        if (mapRender->bgTilemaps[0] != NULL)
            tilemaps[numTilemaps++] = mapRender->bgTilemaps[0];
        if (mapRender->numBgs > 1 && mapRender->bgTilemaps[1] != NULL)
            tilemaps[numTilemaps++] = mapRender->bgTilemaps[1];
    }

#ifdef SKY_STORY
    if (sAdoptPicture) {
        sAdoptPicture = FALSE;
        if (sBppMode == GROUND_STREAM_4BPP)
            AdoptPicture(tilemaps, numTilemaps);
    }
#endif
    for (t = 0; t < numTilemaps; t++)
        StampAndCollectMisses(tilemaps[t], t);
    AllocMissesAndRewrite(tilemaps, numTilemaps);

    sCachedTileX = groundBg->mapRender[0].tilePos.x;
    sCachedTileY = groundBg->mapRender[0].tilePos.y;
    sPrimed = TRUE;
}

#ifdef SKY_STORY
bool8 GroundBgTileStream_InstallPacked(const u16 *refs, const u8 *uniqueTiles, s32 numTiles, s32 vramSlots)
{
    if (!ActivateStream((const u16 *)uniqueTiles, numTiles, vramSlots, NULL, GROUND_STREAM_4BPP))
        return FALSE;
    sTileRefs = refs;
    return TRUE;
}

void GroundBgTileStream_ClearPacked(void)
{
    sTileRefs = NULL;
}
#endif
