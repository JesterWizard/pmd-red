/*
 * Explorers of Sky demake: the lightning over the stormy sea (EoS m01d0112,
 * level v01p07b).
 *
 * EoS's cloud object (GROUND/v01p07b1.wan) plays its animation 1 once,
 * 60 frames after the scene has faded in (SetAnimation(18)): the clouds light
 * up yellow from below (frame 4), go dark, flicker again (frames 1-3, a spark
 * under the cloud above the view), and 90 frames in a bolt strikes the sea
 * from a lit cloud for 24 frames (frames 5 and 6 alternate), 118 frames in
 * all. EoS plays no sound with it (the storm BGM carries the thunder).
 *
 * On the GBA the dark clouds are baked into the map (MAP_SKY_STORM_WAVES, map
 * palette 1, two colours). A lit frame swaps those two colours for EoS's lit
 * body colours and draws the rest of the frame (the yellow light, the lit
 * puff, the bolt) as OBJs placed in map pixels, from EoS's own frames
 * (src/data/sky_storm_bolts.h, graphics/custom/sky_storm/bolts.png, built by
 * tools/make_sky_storm_fx.py from captures of EoS's OBJ layer).
 *
 * Scripts: SKY_STORM_BOLT (SPECIAL_PROCESS 0x72) starts the animation.
 * SKY_STORM_BOLT_CLOUDS plays it over the storm clouds (chapter 3, m03a1301 /
 * 1309 at v03p05c). That map bakes none of the object and has no waves, so the
 * frames are the whole object, in screen pixels
 * (tools/make_sky_storm_clouds_fx.py).
 * VRAM: OBJ tiles 0x100.. (the clouds: 0x000..) in two slots of a frame: a
 * new frame is uploaded into the slot the displayed OAM does not use. The
 * stormy sea has no actors or effects (they use 0x000-0x15F and 0x248..).
 * Palette: OBJ bank 15 (the thought bubbles', unused in cutscenes).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "memory.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_position.h"

struct SkyBoltObj
{
    s16 x, y;   /* map pixels */
    u8 size;    /* 0: 8x8, 1: 16x16, 2: 32x32 */
    u16 tile;   /* within the frame's tiles */
};

struct SkyBoltFrame
{
    u16 firstObj, numObjs, firstTile, numTiles;
};

#include "data/sky_storm_bolts.h"
#include "data/sky_storm_cloud_bolts.h"

#define BOLT_TILE_NUM 0x100
#define CLOUD_BOLT_TILE_NUM 0x000 /* the clouds' two slots: below the rain's sheets (0x300) */
#define BOLT_SLOT_TILES 300 /* the larger of the two sets' biggest frame */
#define BOLT_OBJ_PAL 15
#define BOLT_PAL_BASE ((16 + BOLT_OBJ_PAL) * 16)
/* MAP_SKY_STORM_WAVES's cloud palette (map palette 1) in the BG palettes */
#define CLOUD_PAL_BASE (1 * 16)
/* OBJs from this map row down are behind the map's front layer (the waves;
 * no cloud reaches below row 147) */
#define BOLT_WAVES_Y 160

static const u8 sBoltTiles[] = INCBIN_U8("graphics/custom/sky_storm/bolts.4bpp");
static const u16 sBoltPal[] = INCBIN_U16("graphics/custom/sky_storm/bolts.gbapal");
static const u8 sCloudBoltTiles[] = INCBIN_U8("graphics/custom/sky_storm/cloud_bolts.4bpp");
static const u16 sCloudBoltPal[] = INCBIN_U16("graphics/custom/sky_storm/cloud_bolts.gbapal");

_Static_assert(SKY_CLOUD_BOLT_FRAME_TILES_MAX <= BOLT_SLOT_TILES, "cloud bolt frame too big");
_Static_assert(2 * SKY_CLOUD_BOLT_EXTRA_TILES_MAX <= BOLT_SLOT_TILES, "cloud bolt too big");

/* EoS v01p07b1.wan animation 1: (frames, WAN frame) */
static const u8 sBoltAnim[][2] = {
    { 2, 4 }, { 2, 0 }, { 4, 4 }, { 24, 0 }, { 2, 4 }, { 2, 1 }, { 4, 0 }, { 2, 1 },
    { 2, 2 }, { 2, 3 }, { 2, 1 }, { 42, 0 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 5 },
    { 2, 6 }, { 2, 5 }, { 2, 6 }, { 2, 5 }, { 2, 6 }, { 2, 5 }, { 2, 6 }, { 2, 5 },
    { 2, 4 }, { 2, 0 },
};

/* The baked cloud colours (graphics/custom/sky_storm/clouds.png 1, 2) and
 * EoS's lit body colours for them. */
static const u8 sCloudDark[2][3] = { { 16, 24, 24 }, { 40, 40, 48 } };
static const u8 sCloudLit[2][3] = { { 0, 8, 8 }, { 0, 48, 24 } };

static EWRAM_INIT bool8 sBoltActive = FALSE;
static EWRAM_INIT bool8 sBoltClouds = FALSE;  /* over MAP_SKY_STORM_CLOUDS */
static EWRAM_INIT bool8 sBoltArmed = FALSE;   /* palette loaded, animation next frame */
static EWRAM_INIT u8 sBoltStep = 0;
static EWRAM_INIT u8 sBoltStepTimer = 0;
static EWRAM_INIT u8 sBoltFrame = 0;    /* WAN frame shown */
static EWRAM_INIT u8 sBoltSlot = 0;     /* VRAM slot of sBoltFrame's tiles */
static EWRAM_INIT u8 sCloudFrameIn = 0;  /* the full frame in sBoltSlot */
static EWRAM_INIT bool8 sCloudBoltIn = FALSE;

static void SetCloudsLit(bool8 lit)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        const u8 *c = lit ? sCloudLit[i] : sCloudDark[i];
        RGB_Array rgb = { .c = { c[0], c[1], c[2], 0 } };

        sub_8003810(CLOUD_PAL_BASE + 1 + i, rgb);
    }
}

/* OBJ bank 15 is the thought bubbles' / text arrow's palette in other
 * scenes: keep what was there and put it back when the bolt is done. */
static EWRAM_DATA RGB_Array sSavedObjPal[16] = {0};
static EWRAM_DATA bool8 sObjPalSaved = FALSE;

static void LoadBoltPalette(void)
{
    s32 i;

    if (!sObjPalSaved) {
        for (i = 0; i < 16; i++)
            sSavedObjPal[i] = SkyPaletteFade_GetColor(BOLT_PAL_BASE + i);
        sObjPalSaved = TRUE;
    }

    for (i = 0; i < 16; i++) {
        u16 c = sBoltClouds ? sCloudBoltPal[i] : sBoltPal[i];
        RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

        sub_8003810(BOLT_PAL_BASE + i, rgb);
    }
}

/* The bolt's OBJ tiles hold the ground emotes (anger mark etc.) in other
 * scenes: keep them in a heap buffer during the bolt and put them back. */
#define BOLT_VRAM ((void *)(OBJ_VRAM0 + (sBoltClouds ? CLOUD_BOLT_TILE_NUM : BOLT_TILE_NUM) * 32))
#define BOLT_VRAM_SIZE (2 * (sBoltClouds ? BOLT_SLOT_TILES : SKY_BOLT_FRAME_TILES_MAX) * 32)
static EWRAM_DATA u32 *sSavedObjTiles = NULL;

void SkyStorm_StartBolt(bool8 clouds)
{
    SkyStorm_Stop();
    sBoltClouds = clouds;
    if (sSavedObjTiles == NULL) {
        sSavedObjTiles = MemoryAlloc(BOLT_VRAM_SIZE, MEMALLOC_GROUP_0);
        if (sSavedObjTiles == NULL)
            return; /* no room to keep the emotes: no bolt */
        CpuFastCopy(BOLT_VRAM, sSavedObjTiles, BOLT_VRAM_SIZE);
    }
    sCloudFrameIn = 0;
    sBoltActive = TRUE;
    sBoltArmed = TRUE;
    sBoltStep = 0;
    sBoltStepTimer = 0;
    sBoltFrame = 0;
}

void SkyStorm_Stop(void)
{
    s32 i;

    if (sBoltActive && sBoltFrame != 0 && !sBoltClouds)
        SetCloudsLit(FALSE);
    if (sSavedObjTiles != NULL) {
        CpuFastCopy(sSavedObjTiles, BOLT_VRAM, BOLT_VRAM_SIZE);
        MemoryFree(sSavedObjTiles);
        sSavedObjTiles = NULL;
    }
    if (sObjPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(BOLT_PAL_BASE + i, sSavedObjPal[i]);
        sObjPalSaved = FALSE;
    }
    sBoltActive = FALSE;
    sBoltFrame = 0;
}

/* Over the clouds, frames 5 and 6 are frame 1's clouds with the bolt over
 * them: frame 1 stays in its slot, and both bolts are loaded into the other. */

static void LoadCloudTiles(s32 frame, s32 slot, s32 offset)
{
    const struct SkyBoltFrame *f = &sSkyCloudBoltFrames[frame];

    CpuFastCopy(sCloudBoltTiles + f->firstTile * 32,
                (void *)(OBJ_VRAM0 + (CLOUD_BOLT_TILE_NUM + slot * BOLT_SLOT_TILES + offset) * 32),
                f->numTiles * 32);
}

static void ShowCloudFrame(u8 frame)
{
    s32 full = frame >= SKY_CLOUD_BOLT_FIRST_FRAME ? SKY_CLOUD_BOLT_CLOUDS_FRAME : frame;

    sBoltFrame = frame;
    if (frame == 0)
        return;
    if (full != sCloudFrameIn) {
        sBoltSlot ^= 1;
        LoadCloudTiles(full, sBoltSlot, 0);
        sCloudFrameIn = full;
        sCloudBoltIn = FALSE;
    }
    if (frame >= SKY_CLOUD_BOLT_FIRST_FRAME && !sCloudBoltIn) {
        LoadCloudTiles(SKY_CLOUD_BOLT_FIRST_FRAME, sBoltSlot ^ 1, 0);
        LoadCloudTiles(SKY_CLOUD_BOLT_FIRST_FRAME + 1, sBoltSlot ^ 1, SKY_CLOUD_BOLT_EXTRA_TILES_MAX);
        sCloudBoltIn = TRUE;
    }
}

static void AddBoltObj(const struct SkyBoltObj *o, s32 sx, s32 sy, s32 tile, s32 priority)
{
    s32 size = 8 << o->size;
    SpriteOAM sprite;

    if (sx >= DISPLAY_WIDTH || sx <= -size || sy >= DISPLAY_HEIGHT || sy <= -size)
        return;
    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, 0); /* square */
    SpriteSetSize(&sprite, o->size);
    SpriteSetPalNum(&sprite, BOLT_OBJ_PAL);
    SpriteSetPriority(&sprite, priority);
    SpriteSetX(&sprite, sx & 0x1FF);
    SpriteSetY(&sprite, sy & 0xFF);
    SpriteSetTileNum(&sprite, tile + o->tile);
    /* Added before the rain (SkyStorm_Draw runs first): over it. */
    AddSprite(&sprite, 0, NULL, NULL);
}

static void DrawCloudFrame(void)
{
    const struct SkyBoltFrame *f;
    s32 i;

    /* the bolt first: in a bucket a later sprite is further back */
    if (sBoltFrame >= SKY_CLOUD_BOLT_FIRST_FRAME) {
        s32 tile = CLOUD_BOLT_TILE_NUM + (sBoltSlot ^ 1) * BOLT_SLOT_TILES;

        if (sBoltFrame != SKY_CLOUD_BOLT_FIRST_FRAME)
            tile += SKY_CLOUD_BOLT_EXTRA_TILES_MAX;
        f = &sSkyCloudBoltFrames[sBoltFrame];
        for (i = 0; i < f->numObjs; i++) {
            const struct SkyBoltObj *o = &sSkyCloudBoltObjs[f->firstObj + i];

            AddBoltObj(o, o->x, o->y, tile, 1);
        }
    }
    f = &sSkyCloudBoltFrames[sCloudFrameIn];
    for (i = 0; i < f->numObjs; i++) {
        const struct SkyBoltObj *o = &sSkyCloudBoltObjs[f->firstObj + i];

        AddBoltObj(o, o->x, o->y, CLOUD_BOLT_TILE_NUM + sBoltSlot * BOLT_SLOT_TILES, 1);
    }
}

static void ShowFrame(u8 frame)
{
    if (frame == sBoltFrame)
        return;
    if (frame != 0) {
        const struct SkyBoltFrame *f = &sSkyBoltFrames[frame];

        sBoltSlot ^= 1;
        CpuFastCopy(sBoltTiles + f->firstTile * 32,
                    (void *)(OBJ_VRAM0 + (BOLT_TILE_NUM + sBoltSlot * SKY_BOLT_FRAME_TILES_MAX) * 32),
                    f->numTiles * 32);
    }
    if ((frame != 0) != (sBoltFrame != 0))
        SetCloudsLit(frame != 0);
    sBoltFrame = frame;
}

/* Every ground frame (src/ground_main.c). */
void SkyStorm_Draw(void)
{
    const struct SkyBoltFrame *f;
    PixelPos cam;
    s32 i;

    if (!sBoltActive)
        return;
    if (sBoltStep >= ARRAY_COUNT(sBoltAnim)) {
        SkyStorm_Stop();
        return;
    }
    /* every frame while active; the fade system writes it to the hardware a
     * frame later, so the animation starts the frame after SKY_STORM_BOLT */
    LoadBoltPalette();
    if (sBoltArmed) {
        sBoltArmed = FALSE;
        return;
    }
    if (sBoltClouds)
        ShowCloudFrame(sBoltAnim[sBoltStep][1]);
    else
        ShowFrame(sBoltAnim[sBoltStep][1]);
    if (++sBoltStepTimer >= sBoltAnim[sBoltStep][0]) {
        sBoltStepTimer = 0;
        sBoltStep++;
    }
    if (sBoltFrame == 0)
        return;

    if (sBoltClouds) {
        DrawCloudFrame();
        return;
    }
    if (!sub_809D248(&cam))
        return;
    f = &sSkyBoltFrames[sBoltFrame];
    for (i = 0; i < f->numObjs; i++) {
        const struct SkyBoltObj *o = &sSkyBoltObjs[f->firstObj + i];

        /* The bolt's foot goes behind the waves (BG2), as in EoS. */
        AddBoltObj(o, o->x - cam.x, o->y - cam.y, BOLT_TILE_NUM + sBoltSlot * SKY_BOLT_FRAME_TILES_MAX, o->y >= BOLT_WAVES_Y ? 3 : 1);
    }
}

#endif /* SKY_STORY */
