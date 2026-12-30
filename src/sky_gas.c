/*
 * Explorers of Sky demake: Skuntank's gas (EoS effect 639 on a performer,
 * m06a0203 and m06a0501: SetEffect<performer 3>(639, 3), then the performer
 * drifts across the crowd). EoS's effect is a WAN type 3 atlas of nine frames
 * (the small drop, then the cloud growing); this draws those exact atlas
 * frames, in order, at the performer's place.
 *
 * Scripts: SKY_GAS(x, y) starts the cloud at a map pixel (x < 0 stops it,
 * EoS's SetEffect(EFFECT_NONE)); SKY_GAS_MOVE(dx, dy) moves its source by
 * (dx, dy) at EoS's speed 0.5 (half a pixel a frame).
 * VRAM: only the frame shown (96 tiles at most), at OBJ tiles 0x380-0x3DF.
 * The whole atlas (545 tiles) ran over the actors' slots (to 0x250,
 * src/ground_sprite.c) and the emotes' tiles (from 0x248, src/effect_main.c),
 * leaving pieces of gas in them. Palette: OBJ bank 14, kept and put back when the
 * cloud is gone or another map loads. The saved palette is the confetti's
 * (src/sky_confetti.c), never on the same map.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "bg_control.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_ground_script.h"

#define GAS_TILE_NUM 0x380
#define GAS_OBJ_PAL 14
#define GAS_PAL_BASE ((16 + GAS_OBJ_PAL) * 16)
/* EoS draws the cloud below the performer it is set on (measured on the DS,
 * m06a0203: centred over the crowd, under Skuntank) and see-through. */
#define GAS_ANCHOR_Y 72
#define GAS_EVA 9
#define GAS_EVB 7
#define GAS_BLEND_TARGETS (BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BD | BLDCNT_TGT2_OBJ)

struct SkyGasPiece
{
    s16 dx, dy;
    u8 shape, size;
    u16 tile;
};

struct SkyGasFrame
{
    u8 duration;
    u8 firstPiece, numPieces;
};

#include "data/sky_gas_frames.h"

extern GroundMapAction *gGroundMapAction;
extern s16 gUnknown_2026E4E;
extern RGB_Array gSkyParticleSavedPal[16];
extern u8 gSkyParticleOwner;

static EWRAM_INIT bool8 sActive = FALSE;
static EWRAM_INIT bool8 sPalSaved = FALSE;
static EWRAM_INIT s16 sMap = -1;
static EWRAM_INIT s32 sSrcX = 0;
static EWRAM_INIT s32 sSrcY = 0;
static EWRAM_INIT s32 sLeftX = 0;
static EWRAM_INIT s32 sLeftY = 0;
static EWRAM_INIT u8 sFrame = 0;
static EWRAM_INIT u8 sTimer = 0;
static EWRAM_INIT u16 sSavedBldCnt = 0;
static EWRAM_INIT u16 sSavedBldAlpha = 0;
static EWRAM_INIT u16 sSavedWinAlpha = 0;

static void Stop(void)
{
    s32 i;

    if (sPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(GAS_PAL_BASE + i, gSkyParticleSavedPal[i]);
        sPalSaved = FALSE;
        gBldCnt = sSavedBldCnt;
        gBldAlpha = sSavedBldAlpha;
        gUnknown_2026E4E = sSavedWinAlpha; /* else the map's front layer stays see-through */
    }
    sActive = FALSE;
    sFrame = 0;
    sTimer = 0;
    gSkyParticleOwner = 0;
}

/* the confetti takes the pieces over */
void SkyGas_Reset(void)
{
    if (sActive)
        Stop();
}

void SkyGas_Start(s32 x, s32 y)
{
    s32 i;

    if (gGroundMapAction == NULL)
        return;
    if (x < 0) {
        Stop();
        return;
    }
    if (gSkyParticleOwner != 2) {
        SkyConfetti_Reset();
        gSkyParticleOwner = 2;
    }
    if (!sPalSaved) {
        for (i = 0; i < 16; i++)
            gSkyParticleSavedPal[i] = SkyPaletteFade_GetColor(GAS_PAL_BASE + i);
        for (i = 0; i < 16; i++) {
            u16 c = sSkyGasPal[i];
            RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3,
                                     ((c >> 10) & 0x1F) << 3, 0 } };

            sub_8003810(GAS_PAL_BASE + i, rgb);
        }
        sPalSaved = TRUE;
        sSavedBldCnt = gBldCnt;
        sSavedBldAlpha = gBldAlpha;
        sSavedWinAlpha = gUnknown_2026E4E;
    }
    sMap = gGroundMapAction->groundMapId;
    sSrcX = x << 8;
    sSrcY = (y + GAS_ANCHOR_Y) << 8;
    sLeftX = sLeftY = 0;
    sFrame = 0;
    sTimer = 0;
    sActive = TRUE;
}

void SkyGas_Move(s32 dx, s32 dy)
{
    if (!sActive)
        return;
    sLeftX += dx << 8;
    sLeftY += dy << 8;
}

/* half a pixel a frame along the longer axis, the other in proportion */
static void MoveSource(void)
{
    s32 ax = sLeftX < 0 ? -sLeftX : sLeftX;
    s32 ay = sLeftY < 0 ? -sLeftY : sLeftY;
    s32 n = (ax > ay ? ax : ay) / 128;
    s32 stepX, stepY;

    if (n <= 0) {
        sSrcX += sLeftX;
        sSrcY += sLeftY;
        sLeftX = sLeftY = 0;
        return;
    }
    stepX = sLeftX / n;
    stepY = sLeftY / n;
    sSrcX += stepX;
    sSrcY += stepY;
    sLeftX -= stepX;
    sLeftY -= stepY;
}

static s32 PieceTiles(const struct SkyGasPiece *p)
{
    /* the OAM shapes' sizes in 8x8 tiles */
    static const u8 sTiles[3][4] = { { 1, 4, 16, 64 }, { 2, 4, 8, 32 }, { 2, 4, 8, 32 } };

    return sTiles[p->shape][p->size];
}

/* Every ground frame (src/ground_main.c). */
void SkyGas_Draw(void)
{
    PixelPos cam;
    const struct SkyGasFrame *frame;
    s32 base, end;
    s32 i;

    if (!sActive)
        return;
    if (gSkyParticleOwner != 2) {
        sActive = FALSE;
        sPalSaved = FALSE;
        return;
    }
    if (gGroundMapAction == NULL || gGroundMapAction->groundMapId != sMap) {
        Stop();
        return;
    }
    if (sLeftX != 0 || sLeftY != 0)
        MoveSource();
    if (!sub_809D248(&cam))
        return;
    frame = &sSkyGasFrames[sFrame];
    base = sSkyGasPieces[frame->firstPiece].tile;
    end = base;
    for (i = 0; i < frame->numPieces; i++) {
        const struct SkyGasPiece *p = &sSkyGasPieces[frame->firstPiece + i];
        s32 last = p->tile + PieceTiles(p);

        if (p->tile < base)
            base = p->tile;
        if (last > end)
            end = last;
    }
    CpuCopy((void *)(OBJ_VRAM0 + GAS_TILE_NUM * 32), &sSkyGasTiles[base * 8], (end - base) * 32);
    /* every frame: a screen change rewrites the blend */
    gBldCnt = (sSavedBldCnt & ~(BLDCNT_TGT1_ALL | (3 << 6))) | BLDCNT_EFFECT_BLEND | GAS_BLEND_TARGETS;
    gBldAlpha = BLDALPHA_BLEND(GAS_EVA, GAS_EVB);
    gUnknown_2026E4E = (GAS_EVA << 8) | GAS_EVB; /* the windows reload BLDALPHA from it */
    for (i = 0; i < frame->numPieces; i++) {
        const struct SkyGasPiece *p = &sSkyGasPieces[frame->firstPiece + i];
        SpriteOAM sprite;
        s32 sx = (sSrcX >> 8) - cam.x - p->dx;
        s32 sy = (sSrcY >> 8) - cam.y - p->dy;

        if (sx <= -64 || sx >= DISPLAY_WIDTH || sy <= -64 || sy >= DISPLAY_HEIGHT)
            continue;
        sprite.attrib1 = 0;
        sprite.attrib2 = 0;
        sprite.attrib3 = 0;
        sprite.unk6 = 0;
        SpriteSetObjMode(&sprite, 1);    /* semi-transparent */
        SpriteSetShape(&sprite, p->shape);
        SpriteSetSize(&sprite, p->size);
        SpriteSetPalNum(&sprite, GAS_OBJ_PAL);
        SpriteSetPriority(&sprite, 2);   /* over the actors, under the text box */
        SpriteSetTileNum(&sprite, GAS_TILE_NUM + p->tile - base);
        SpriteSetX(&sprite, sx & 0x1FF);
        SpriteSetY(&sprite, sy & 0xFF);
        AddSpriteOnTop(&sprite);
    }
    if (++sTimer >= frame->duration) {
        sTimer = 0;
        if (sFrame + 1 < ARRAY_COUNT(sSkyGasFrames))
            sFrame++;
    }
}

#endif /* SKY_STORY */
