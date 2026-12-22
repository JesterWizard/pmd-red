/*
 * Explorers of Sky demake: EoS's small effects on ground actors
 * (SetEffect<actor>(EFFECT_..., 3) in EoS's scripts): Wigglytuff's apple and
 * the eaters' crumbs at dinner (c00a0601).
 *
 * The pictures and animations are EoS's own, converted from an EoS ROM by
 * tools/make_sky_eos_effects.py into src/data/sky_eos_effects.h, which is
 * committed (like the other converted EoS art), so every build draws them;
 * with baserom.nds the build writes the header again.
 *
 * Scripts: SKY_ACTOR_EFFECT(effect, dy) in an actor's own script loops the
 * effect over that actor, its attach point dy pixels above the actor's centre
 * (EoS's attach point 3, the head); SKY_EFFECT_NONE stops it. Effects follow
 * their actor, stop when it is deleted, and all stop when the ground mode ends
 * (src/ground_main.c).
 * VRAM: OBJ tiles 0x300.. and palette bank 15, the thought bubbles' (not in
 * cutscenes; they load theirs again each frame they are shown).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "ground_lives.h"
#include "ground_sprite.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_position.h"

struct SkyEffPiece
{
    s8 x, y;
    u8 shape, size, flips;
    u8 tile;
};

struct SkyEffFrame
{
    u8 duration;
    u8 firstPiece, numPieces;
};

struct SkyEffAnim
{
    u8 firstFrame, numFrames;
};

#include "data/sky_eos_effects.h"

#define EFF_TILE_NUM 0x300
#define EFF_OBJ_PAL 15
#define EFF_PAL_BASE ((16 + EFF_OBJ_PAL) * 16)
#define EFF_SLOTS 16

struct SkyActorEffect
{
    s16 liveId;     /* -1: free */
    u8 effect;
    s8 dy;
    u8 frame;
    u8 timer;
};

static EWRAM_DATA struct SkyActorEffect sEffects[EFF_SLOTS] = {0};
static EWRAM_INIT bool8 sEffectsInit = FALSE;
static EWRAM_INIT bool8 sEffectsLoaded = FALSE;
static EWRAM_INIT s16 sEffectsBrightness = -1; /* the palette's fade as loaded */
/* OBJ palette 15 before the effects took it (the text box's arrow, the
 * thought bubbles): put back when the last effect ends */
static EWRAM_INIT bool8 sTextPalSaved = FALSE;
static EWRAM_DATA RGB_Array sTextPal[16] = {0};

static void RestoreTextPalette(void)
{
    s32 i;

    if (!sTextPalSaved)
        return;
    for (i = 0; i < 16; i++)
        sub_8003810(EFF_PAL_BASE + i, sTextPal[i]);
    sTextPalSaved = FALSE;
}

static void Init(void)
{
    s32 i;

    for (i = 0; i < EFF_SLOTS; i++)
        sEffects[i].liveId = -1;
    sEffectsInit = TRUE;
}

static void WaterPalette(bool8 on);

void SkyActorEffect_StopAll(void)
{
    Init();
    sEffectsLoaded = FALSE;
    sEffectsBrightness = -1;
    RestoreTextPalette();
    WaterPalette(FALSE);
}

#ifdef SKY_EOS_EFFECTS_PRESENT
/* The effects' palette, faded with the map's sprites: OBJ palette 15 is the
 * text layer's and keeps its colours in a map fade (src/palette_util.c fades
 * OBJ 0-14), so the apple showed on a black screen before the dinner faded in.
 * The colours follow OBJ palette 14's brightness (EoS fades the effects with
 * the scene). */
static void LoadPalette(s32 brightness)
{
    s32 i;

    if (!sTextPalSaved) {
        for (i = 0; i < 16; i++)
            sTextPal[i] = SkyPaletteFade_GetColor(EFF_PAL_BASE + i);
        sTextPalSaved = TRUE;
    }
    for (i = 0; i < 16; i++) {
        u16 c = sSkyEffPal[i];
        RGB_Array rgb = { .c = { (((c & 0x1F) << 3) * brightness) >> 8,
                                 ((((c >> 5) & 0x1F) << 3) * brightness) >> 8,
                                 ((((c >> 10) & 0x1F) << 3) * brightness) >> 8, 0 } };

        sub_8003810(EFF_PAL_BASE + i, rgb);
    }
    sEffectsBrightness = brightness;
}

static void Load(void)
{
    CpuCopy((void *)(OBJ_VRAM0 + EFF_TILE_NUM * 32), sSkyEffTiles, sizeof(sSkyEffTiles));
    LoadPalette(SkyPaletteFade_GetBrightness(16 + EFF_OBJ_PAL - 1));
    sEffectsLoaded = TRUE;
}
#endif

/* SKY_ACTOR_EFFECT from the script of the ground live liveId */
void SkyActorEffect_Set(s32 liveId, s32 effect, s32 dy)
{
    s32 i, free = -1;

    if (!sEffectsInit)
        Init();
    for (i = 0; i < EFF_SLOTS; i++) {
        if (sEffects[i].liveId == liveId) {
            free = i;
            break;
        }
        if (sEffects[i].liveId < 0 && free < 0)
            free = i;
    }
    if (free < 0)
        return;
#ifdef SKY_EOS_EFFECTS_PRESENT
    if (effect <= SKY_EFFECT_NONE || effect >= (s32)ARRAY_COUNT(sSkyEffAnims)) {
        sEffects[free].liveId = -1;
        return;
    }
    sEffects[free].liveId = liveId;
    sEffects[free].effect = effect;
    sEffects[free].dy = dy;
    sEffects[free].frame = 0;
    sEffects[free].timer = 0;
#else
    (void)effect;
    (void)dy;
#endif
}

#ifdef SKY_EOS_EFFECTS_PRESENT
/* The Time Gear and its glow (m03a1305-1307, m03a1313): EoS's frames are one
 * picture on the WAN's four palette rows, and the scenes loop sequence 2
 * (rows 3, 2, 1, 0, 1, 2, 12 frames each, both objects in step: measured in
 * melonDS). Their ornaments hold one frame on their own extend palettes
 * (0x12B, 0x12D), so the rows are written into those palettes here, through
 * the palette buffer (fades still apply). */
static const u16 sTimeGearPalIds[2] = { 0x12B, 0x12D };
static EWRAM_INIT s16 sTimeGearTimer = -1;
static EWRAM_INIT s8 sTimeGearRow[2] = { -1, -1 };

static void TimeGear_Update(void)
{
    s32 k, step, t, row, slot, total;
    bool8 any = FALSE;

    total = 0;
    for (step = 0; step < (s32)ARRAY_COUNT(sSkyTimeGearLoop); step++)
        total += sSkyTimeGearLoop[step][1];
    for (k = 0; k < 2; k++) {
        slot = SkyGroundSprite_ExtendPaletteSlot(sTimeGearPalIds[k]);
        if (slot < 0) {
            sTimeGearRow[k] = -1;
            continue;
        }
        any = TRUE;
        if (sTimeGearTimer < 0)
            sTimeGearTimer = 0;
        /* the loop's row now */
        t = sTimeGearTimer;
        for (step = 0; step < (s32)ARRAY_COUNT(sSkyTimeGearLoop) - 1; step++) {
            if (t < sSkyTimeGearLoop[step][1])
                break;
            t -= sSkyTimeGearLoop[step][1];
        }
        row = sSkyTimeGearLoop[step][0];
        if (row != sTimeGearRow[k]) {
            s32 i;

            for (i = 1; i < 16; i++) {
                u16 c = sSkyTimeGearPals[k][row][i];
                RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

                sub_8003810(464 + slot * 16 + i, rgb);
            }
            sTimeGearRow[k] = row;
        }
    }
    if (!any) {
        sTimeGearTimer = -1;
        return;
    }
    if (++sTimeGearTimer >= total)
        sTimeGearTimer = 0;
}
#endif

/* The Hot Spring's bathers (SKY_EFFECT_STUCK_IN_YELLOW_WATER*): EoS draws each
 * one's lower half under the water. Here a patch of the spring's water colour
 * (24x16, flat on top, rounded below) covers the actor's body below its
 * waterline (px from the actor's position, its feet), and the effect's rings
 * lie on the water around it, centred just above where the body meets it. Both are sorted by depth with the actors
 * (SkyActorEffect_DrawWater, in AddSprite's buckets):
 *  - what a ring has above the waterline goes behind every actor, so no ring
 *    crosses a body;
 *  - the patch and, over it, the rest of the rings go just in front of their
 *    bather, so an actor standing lower on screen still covers them.
 * OBJ priority 2 like the actors, so under the text box. The patch's tiles
 * (0x3E8-0x3ED) and colour (OBJ bank 14, colour 1: the spring's water, kept
 * and put back). */
#define WATER_TILE_NUM 0x3E8   /* in the flood's range (never both); not 0x3F0: the text box's arrow */
#define WATER_OBJ_PAL 14
#define WATER_PAL_INDEX ((16 + WATER_OBJ_PAL) * 16 + 1)
#define PATCH_HALF_WIDTH 12
static const u32 sWaterPatchTiles[] = {
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111110, 0x11111110, 0x11111100, 0x11110000,
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x01111111, 0x01111111, 0x00111111, 0x00001111,
};
static EWRAM_INIT bool8 sWaterPalSaved = FALSE;
static EWRAM_DATA RGB_Array sWaterSavedColour = {0};

static s32 WaterLine(s32 effect)
{
    switch (effect) {
    case SKY_EFFECT_STUCK_IN_YELLOW_WATER_DEEP:
    case SKY_EFFECT_STUCK_IN_YELLOW_WATER_DEEP2:
        return -12;
    case SKY_EFFECT_STUCK_IN_YELLOW_WATER_MEDIUM:
    case SKY_EFFECT_STUCK_IN_YELLOW_WATER_MEDIUM2:
        return -9;
    case SKY_EFFECT_STUCK_IN_YELLOW_WATER:
        return -6;
    default:
        return -100;
    }
}

static void AddPatchPiece(u16 tile, s32 x, s32 y, s32 shape, s32 size, s32 depth)
{
    SpriteOAM sprite;

    if (x >= DISPLAY_WIDTH || x <= -16 || y >= DISPLAY_HEIGHT || y <= -16)
        return;
    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, size);
    SpriteSetPalNum(&sprite, WATER_OBJ_PAL);
    SpriteSetPriority(&sprite, 2);  /* the actors': under the text box */
    SpriteSetTileNum(&sprite, WATER_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, depth, NULL, NULL);
}

/* the patch, centred on x, its top at y */
static void AddWaterPatch(s32 x, s32 y, s32 depth)
{
    AddPatchPiece(0, x - 12, y, 0, 1, depth);  /* 16x16 */
    AddPatchPiece(4, x + 4, y, 2, 0, depth);   /* 8x16 */
    AddPatchPiece(0, x - 8, y + 12, 1, 0, depth); /* 16x8: the feet and tails below the rest */
}

static void WaterPalette(bool8 on)
{
    static const RGB_Array sSpring = { .c = { 198, 173, 66, 0 } };   /* p02p01a's water */

    if (on && !sWaterPalSaved) {
        sWaterSavedColour = SkyPaletteFade_GetColor(WATER_PAL_INDEX);
        sub_8003810(WATER_PAL_INDEX, sSpring);
        sWaterPalSaved = TRUE;
    }
    else if (!on && sWaterPalSaved) {
        sub_8003810(WATER_PAL_INDEX, sWaterSavedColour);
        sWaterPalSaved = FALSE;
    }
}

static EWRAM_INIT bool8 sWaterThisFrame = FALSE;

#ifdef SKY_EOS_EFFECTS_PRESENT
/* FALSE: off screen. In front of the actors or behind them by OAM order;
 * priority 2, the actors': over the map's layers (BG2 ties go to OBJs), under
 * the text box (priority 1 drew the rings over it). */
static bool8 SetPieceSprite(SpriteOAM *sprite, const struct SkyEffPiece *p, s32 x, s32 y)
{
    if (x >= DISPLAY_WIDTH || x <= -64 || y >= DISPLAY_HEIGHT || y <= -64)
        return FALSE;
    sprite->attrib1 = 0;
    sprite->attrib2 = 0;
    sprite->attrib3 = 0;
    sprite->unk6 = 0;
    SpriteSetShape(sprite, p->shape);
    SpriteSetSize(sprite, p->size);
    SpriteSetMatrixNum(sprite, (p->flips & 1) << 3 | (p->flips & 2) << 3);
    SpriteSetPalNum(sprite, EFF_OBJ_PAL);
    SpriteSetPriority(sprite, 2);
    SpriteSetTileNum(sprite, EFF_TILE_NUM + p->tile);
    SpriteSetX(sprite, x & 0x1FF);
    SpriteSetY(sprite, y & 0xFF);
    return TRUE;
}
#endif

#ifdef SKY_EOS_EFFECTS_PRESENT
/* The middle of a frame's pieces, px below its attach point. The rings are
 * drawn RING_TOP_PAD px above it (the pieces' lower rows are mostly empty). */
static s32 FrameCentreY(const struct SkyEffFrame *frame)
{
    s32 k, top = 127, bottom = -128;

    for (k = 0; k < frame->numPieces; k++) {
        const struct SkyEffPiece *p = &sSkyEffPieces[frame->firstPiece + k];

        if (p->y < top)
            top = p->y;
        if (p->y + 16 > bottom)  /* the rings' pieces are 16 px high */
            bottom = p->y + 16;
    }
    return (top + bottom) / 2;
}
#endif

#define RING_TOP_PAD 7
#define RING_RISE 5  /* the rings' middle, px above the waterline */

/* The bathers' water, added while the actors' depth buckets are still there
 * (before sub_8005180 flattens them: src/ground_sprite.c). An actor's bucket
 * is its screen y + ACTOR_DEPTH; within a bucket a later sprite is further
 * back, so the rings go in before the patch. */
#define ACTOR_DEPTH 0x40
void SkyActorEffect_DrawWater(void)
{
#ifdef SKY_EOS_EFFECTS_PRESENT
    PixelPos cam;
    s32 i, k;

    if (!sEffectsInit || !sEffectsLoaded || sEffectsBrightness == 0 || !sub_809D248(&cam))
        return;

    for (i = 0; i < EFF_SLOTS; i++) {
        struct SkyActorEffect *e = &sEffects[i];
        const struct SkyEffFrame *frame;
        PixelPos pos;
        s32 ax, ay, feet, waterY, depth;

        if (e->liveId < 0 || WaterLine(e->effect) <= -100 || sub_80A882C(e->liveId) == NULL)
            continue;
        sub_80A8FD8(e->liveId, &pos);
        frame = &sSkyEffFrames[sSkyEffAnims[e->effect].firstFrame + e->frame];
        ax = pos.x / 256 - cam.x;
        feet = pos.y / 256 - cam.y;
        waterY = feet + WaterLine(e->effect);
        /* placed from the waterline, so the bather sits in the middle of the
         * rings (the script's dy is for the other effects) */
        ay = waterY - RING_RISE + RING_TOP_PAD - FrameCentreY(frame);
        depth = feet + ACTOR_DEPTH + 1;
        if (!sWaterThisFrame) {
            CpuCopy32(sWaterPatchTiles, (void *)(OBJ_VRAM0 + WATER_TILE_NUM * 32), sizeof(sWaterPatchTiles));
            sWaterThisFrame = TRUE;
        }
        for (k = 0; k < frame->numPieces; k++) {
            const struct SkyEffPiece *p = &sSkyEffPieces[frame->firstPiece + k];
            SpriteOAM sprite;

            s32 y = ay + p->y;

            if (!SetPieceSprite(&sprite, p, ax + p->x, y))
                continue;
            if (y >= waterY) {
                AddSprite(&sprite, depth, NULL, NULL);
            }
            /* A 16x16 piece across the waterline and over the patch: its
             * lower half lies on the patch, its upper half behind the body
             * (1D mapping: the lower two tiles are 2 on). */
            else if (p->shape == 0 && p->size == 1 && y + 8 >= waterY - 4
                     && p->x < PATCH_HALF_WIDTH && p->x + 16 > -PATCH_HALF_WIDTH) {
                SpriteSetShape(&sprite, 1);  /* 16x8 */
                SpriteSetSize(&sprite, 0);
                AddSprite(&sprite, 0, NULL, NULL);
                SpriteSetTileNum(&sprite, EFF_TILE_NUM + p->tile + 2);
                SpriteSetY(&sprite, (y + 8) & 0xFF);
                AddSprite(&sprite, depth, NULL, NULL);
            }
            else {
                AddSprite(&sprite, 0, NULL, NULL);
            }
        }
        AddWaterPatch(ax, waterY, depth);
    }
#endif
}

static void DrawEffects(void)
{
#ifdef SKY_EOS_EFFECTS_PRESENT
    PixelPos cam;
    s32 i, k;
    bool8 any = FALSE;

    TimeGear_Update();
    if (!sEffectsInit)
        return;
    for (i = 0; i < EFF_SLOTS; i++) {
        if (sEffects[i].liveId >= 0)
            any = TRUE;
    }
    if (!any) {
        if (sEffectsLoaded) {   /* the last effect ended: the text's palette back */
            sEffectsLoaded = FALSE;
            sEffectsBrightness = -1;
            RestoreTextPalette();
        }
        return;
    }
    if (!sEffectsLoaded)
        Load();
    else if (SkyPaletteFade_GetBrightness(16 + EFF_OBJ_PAL - 1) != sEffectsBrightness)
        LoadPalette(SkyPaletteFade_GetBrightness(16 + EFF_OBJ_PAL - 1));
    if (sEffectsBrightness == 0)
        return;
    if (!sub_809D248(&cam))
        return;

    for (i = 0; i < EFF_SLOTS; i++) {
        struct SkyActorEffect *e = &sEffects[i];
        const struct SkyEffAnim *anim;
        const struct SkyEffFrame *frame;
        PixelPos pos;
        s32 ax, ay;

        if (e->liveId < 0)
            continue;
        if (sub_80A882C(e->liveId) == NULL) {
            e->liveId = -1; /* the actor is gone */
            continue;
        }
        sub_80A8FD8(e->liveId, &pos);
        anim = &sSkyEffAnims[e->effect];
        frame = &sSkyEffFrames[anim->firstFrame + e->frame];
        ax = pos.x / 256 - cam.x;
        ay = pos.y / 256 - cam.y - e->dy;
        /* the bathers' rings are drawn by SkyActorEffect_DrawWater */
        for (k = 0; k < frame->numPieces && WaterLine(e->effect) <= -100; k++) {
            const struct SkyEffPiece *p = &sSkyEffPieces[frame->firstPiece + k];
            SpriteOAM sprite;

            if (SetPieceSprite(&sprite, p, ax + p->x, ay + p->y))
                AddSpriteOnTop(&sprite);
        }

        if (++e->timer >= frame->duration) {
            e->timer = 0;
            if (++e->frame >= anim->numFrames)
                e->frame = 0; /* EoS loops them (SetEffect(..., 3)) */
        }
    }
#endif
}

/* Every ground frame (src/ground_main.c). */
void SkyActorEffect_Draw(void)
{
    DrawEffects();
    WaterPalette(sWaterThisFrame);
    sWaterThisFrame = FALSE;
}

#endif /* SKY_STORY */
