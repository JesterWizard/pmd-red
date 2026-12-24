/*
 * Explorers of Sky demake: the gap in time on the calm sea (EoS m24a0204,
 * back_SetEffect(13, 0)): a wavy glow spreading down the water from the horizon.
 *
 * EoS blends it over the sea; ground mode has no blending, so it is a
 * checkerboard of glow pixels, drawn from code (no picture): a triangle whose
 * edges ripple, with brighter streaks moving down it. It is one mirrored half,
 * a 64x64 and a 64x32 OBJ at priority 2 (behind the text box), in the flood's
 * tiles and palette bank (never both).
 *
 * Scripts: SKY_PORTAL_GLOW(top) starts it, its tip `top` px down the screen;
 * SKY_PORTAL_GLOW(0) stops it. The ground mode's end stops it too.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"

#define GLOW_TILE_NUM 0x380
#define GLOW_OBJ_PAL 14
#define GLOW_PAL_BASE ((16 + GLOW_OBJ_PAL) * 16)
#define GLOW_HEIGHT 96
#define GLOW_HALF_WIDTH 64
#define GLOW_CENTRE_X (DISPLAY_WIDTH / 2)
#define GLOW_STEP_FRAMES 6  /* frames between ripple steps */

static const s8 sRipple[16] = {0, 1, 3, 4, 4, 2, 0, -1, -3, -4, -3, -1, 1, 2, -1, -2};

static IWRAM_INIT s16 sGlowTop = 0;  /* 0: off */
static IWRAM_INIT u16 sGlowFrame = 0;
static IWRAM_INIT bool8 sGlowPalSaved = FALSE;
static IWRAM_INIT RGB_Array sSavedPal[3] = {0};

void SkyPortalGlow_Stop(void)
{
    s32 i;

    if (sGlowPalSaved) {
        for (i = 1; i < 3; i++)
            sub_8003810(GLOW_PAL_BASE + i, sSavedPal[i]);
        sGlowPalSaved = FALSE;
    }
    sGlowTop = 0;
}

void SkyPortalGlow_Start(s32 top)
{
    static const RGB_Array sBody = { .c = {0x68, 0xE8, 0xC0, 0} };
    static const RGB_Array sStreak = { .c = {0xC0, 0xF8, 0xD8, 0} };
    s32 i;

    SkyPortalGlow_Stop();
    if (top <= 0)
        return;
    for (i = 1; i < 3; i++)
        sSavedPal[i] = SkyPaletteFade_GetColor(GLOW_PAL_BASE + i);
    sGlowPalSaved = TRUE;
    sub_8003810(GLOW_PAL_BASE + 1, sBody);
    sub_8003810(GLOW_PAL_BASE + 2, sStreak);
    sGlowTop = top;
    sGlowFrame = 0;
}

/* The left half's pixels: x 63 is beside the centre line. Tiles of the 64x64
 * OBJ, then the 64x32 one below it (8 words a line, one a tile). */
static void Render(s32 phase)
{
    vu32 *vram = (vu32 *)(OBJ_VRAM0 + GLOW_TILE_NUM * 32);
    s32 y;

    for (y = 0; y < GLOW_HEIGHT; y++) {
        s32 half = 6 + y * 5 / 8 + sRipple[((y >> 1) + phase) & 15];
        u32 colour = (((y - phase * 2) & 15) < 2) ? 2 : 1;
        s32 rowY = y < 64 ? y : y - 64;
        vu32 *line = vram + (y < 64 ? 0 : 64 * 8) + (rowY >> 3) * 8 * 8 + (rowY & 7);
        s32 tx;

        if (half > GLOW_HALF_WIDTH)
            half = GLOW_HALF_WIDTH;
        for (tx = 0; tx < 8; tx++) {
            u32 word = 0;
            s32 i;

            for (i = 0; i < 8; i++) {
                s32 x = tx * 8 + i;

                if (x >= GLOW_HALF_WIDTH - half && ((x + y) & 1))
                    word |= colour << (i * 4);
            }
            line[tx * 8] = word;
        }
    }
}

static void Add(s32 tile, s32 shape, s32 x, s32 y, bool32 hflip)
{
    SpriteOAM sprite;

    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    if (hflip)
        SpriteSetMatrixNum(&sprite, 1 << SPRITEOAM_SHIFT_H_FLIP_MATRIXNUM);
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, 3);  /* 64x64 square, 64x32 wide */
    SpriteSetPalNum(&sprite, GLOW_OBJ_PAL);
    SpriteSetPriority(&sprite, 2);
    SpriteSetTileNum(&sprite, GLOW_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, 0, NULL, NULL);   /* behind the text box's arrow */
}

/* Every ground frame (src/ground_main.c). */
void SkyPortalGlow_Draw(void)
{
    s32 side;

    if (sGlowTop == 0)
        return;
    if (sGlowFrame % GLOW_STEP_FRAMES == 0)
        Render(sGlowFrame / GLOW_STEP_FRAMES);
    if (++sGlowFrame >= GLOW_STEP_FRAMES * 16)
        sGlowFrame = 0;
    for (side = 0; side < 2; side++) {
        s32 x = side == 0 ? GLOW_CENTRE_X - GLOW_HALF_WIDTH : GLOW_CENTRE_X;

        Add(0, ST_OAM_SQUARE, x, sGlowTop, side);
        Add(64, ST_OAM_H_RECTANGLE, x, sGlowTop + 64, side);
    }
}

#endif /* SKY_STORY */
