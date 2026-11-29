/*
 * Explorers of Sky demake: the dimensional scream (EoS c00a0701 / c00a1701,
 * effects 621 and 635 on the camera's performer).
 *
 * Measured in melonDS (EoS animates it at 30 fps: each step holds 2 frames):
 * on a black screen a streak with a feathered head draws a 2 px white line
 * across the middle, left to right, in 10 frames; the line holds; 29 frames
 * in, a four-point sparkle flashes at its centre for 8 frames; 39 frames in,
 * a starburst (a white core, thin rays) grows from the centre until it fills
 * the screen and the screen is white (59 frames in). Leaving the vision the
 * white breaks back into the burst, which shrinks to a sparkle and is gone
 * (24 frames).
 *
 * The pictures are tools/make_sky_scream_fx.py's (graphics/custom/
 * sky_scream/scream.png). The burst and the sparkle are one quarter each,
 * drawn four times as double-size affine OBJs, mirrored and scaled around the
 * screen's centre. The engine never writes OAM's affine parameters
 * (CopySpritesToOam skips them), so this writes them itself: matrices 0-3 on
 * even frames, 4-7 on odd ones, so the set the shown OAM uses is never
 * changed under it. The line and the streak are plain OBJs.
 *
 * Scripts: SKY_SCREAM(1) (the scream into a vision; the screen ends white:
 * PALUTIL_KIND_01's white, as FLASH_TO), SKY_SCREAM(2) (out of a vision: from
 * white, which it fades from, as FLASH_FROM). Neither waits.
 * VRAM: OBJ tiles SCREAM_TILE_NUM.. (kept and put back), bank 15's palette
 * (the thought bubbles'; kept and put back), as src/sky_storm.c. The scenes
 * have no actors.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "cpu.h"
#include "memory.h"
#include "palette_fade_util.h"
#include "palette_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "constants/palette_util.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"

#define SCREAM_TILE_NUM 0x160
#define SCREAM_TILES 116
#define BURST_TILE 0
#define SPARKLE_TILE 64
#define STREAK_TILE 80
#define LINE_TILE 112
#define SCREAM_OBJ_PAL 15
#define SCREAM_PAL_BASE ((16 + SCREAM_OBJ_PAL) * 16)

/* EoS's line is on rows 95-96 of 192; here the middle of 160 */
#define LINE_Y 79
#define CENTRE_X (DISPLAY_WIDTH / 2)
#define CENTRE_Y (LINE_Y + 1)

static const u8 sScreamTiles[] = INCBIN_U8("graphics/custom/sky_scream/scream.4bpp");
static const u16 sScreamPal[] = INCBIN_U16("graphics/custom/sky_scream/scream.gbapal");

/* Scales (256 = the quarter's own size, at most 511: at 512 a mirrored
 * quarter's first texel falls just outside its double-size box; the burst's rays end 64 px out, the
 * sparkle's arms 32 px up and 12 px across) per EoS 30 fps step, from the
 * sizes measured: the burst 20, 28, 34, 78, 130, 192 px across, then the
 * screen; the sparkle 40, 54, 66 px tall. */
#define OPEN_SPARKLE_START 29
#define OPEN_BURST_START 39
#define OPEN_WHITE 55          /* the flash to white starts (4 frames: EoS's
                                * burst floods the screen as it grows) */
#define OPEN_END 60
static const u16 sOpenSparkle[] = { 154, 205, 205, 256, 256, 205, 154, 154 };
static const u16 sOpenBurst[] = {
    40, 40, 40, 40, 40, 40, 56, 56, 70, 70, 70, 70, 156, 156, 260, 260, 384, 384, 511, 511,
};

/* Out of the vision: the burst back (step by step), then the sparkle */
#define CLOSE_SPARKLE_START 14
#define CLOSE_END 24
static const u16 sCloseBurst[] = { 511, 511, 384, 384, 256, 256, 156, 156, 70, 70, 56, 56, 40, 40 };
static const u16 sCloseSparkle[] = { 64, 64, 154, 154, 205, 205, 205, 154, 154, 64 };

static EWRAM_INIT u8 sScreamMode = 0;   /* 0 off, 1 into a vision, 2 out of one */
static EWRAM_INIT u8 sScreamTimer = 0;
static EWRAM_INIT u8 sScreamFrame = 0;  /* the affine matrix set: frame parity */
static EWRAM_DATA u32 *sSavedTiles = NULL;
static EWRAM_DATA RGB_Array sSavedPal[16] = {0};

static const RGB_Array sWhite = { .c = { 0xFF, 0xFF, 0xFF, 0 } };

#define SCREAM_VRAM ((void *)(OBJ_VRAM0 + SCREAM_TILE_NUM * 32))

static void Load(void)
{
    s32 i;

    if (sSavedTiles == NULL) {
        sSavedTiles = MemoryAlloc(SCREAM_TILES * 32, MEMALLOC_GROUP_0);
        if (sSavedTiles == NULL)
            return;
        CpuFastCopy(SCREAM_VRAM, sSavedTiles, SCREAM_TILES * 32);
        for (i = 0; i < 16; i++)
            sSavedPal[i] = SkyPaletteFade_GetColor(SCREAM_PAL_BASE + i);
    }
    CpuFastCopy(sScreamTiles, SCREAM_VRAM, SCREAM_TILES * 32);
    for (i = 0; i < 16; i++) {
        u16 c = sScreamPal[i];
        RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

        sub_8003810(SCREAM_PAL_BASE + i, rgb);
    }
}

void SkyScream_Stop(void)
{
    s32 i;

    if (sSavedTiles != NULL) {
        CpuFastCopy(sSavedTiles, SCREAM_VRAM, SCREAM_TILES * 32);
        MemoryFree(sSavedTiles);
        sSavedTiles = NULL;
        for (i = 0; i < 16; i++)
            sub_8003810(SCREAM_PAL_BASE + i, sSavedPal[i]);
    }
    sScreamMode = 0;
}

void SkyScream_Start(s32 mode)
{
    SkyScream_Stop();
    if (mode != 1 && mode != 2)
        return;
    Load();
    if (sSavedTiles == NULL)
        return; /* no room to keep what was there: no effect */
    sScreamMode = mode;
    sScreamTimer = 0;
    /* SKY_SHOW_MAP FALSE hides the sprites with the map: the scenes have no
     * actors, so the scream's are shown again */
    REG_DISPCNT |= DISPCNT_OBJ_ON;
    if (mode == 2)
        sub_8099A5C(PALUTIL_KIND_01, 3, sWhite); /* EoS: the white breaks */
}

static void SetMatrix(s32 n, s32 xs, s32 ys)
{
    vu16 *p = (vu16 *)(OAM + n * 32 + 6);

    p[0] = xs;  /* pa */
    p[4] = 0;   /* pb */
    p[8] = 0;   /* pc */
    p[12] = ys; /* pd */
}

/* One quarter of a centred picture, size (1: 16x16 / 2: 32x32 / 3: 64x64),
 * qw x qh texels, mirrored into the quadrant (sx, sy) = (+-1, +-1), scaled
 * by scale/256 about the centre (CENTRE_X, CENTRE_Y). */
static void AddQuarters(u16 tile, s32 size, s32 qw, s32 scale)
{
    s32 q, inv, set = (sScreamFrame & 1) * 4;

    if (scale <= 0)
        return;
    inv = 0x10000 / scale;
    for (q = 0; q < 4; q++) {
        s32 sx = (q & 1) ? -1 : 1;
        s32 sy = (q & 2) ? -1 : 1;
        /* the quarter's corner (the picture's centre) on the screen's centre:
         * its middle is qw/2 * scale out; double size: the box is 2*qw */
        s32 mx = CENTRE_X + sx * (qw * scale / 512) - (sx < 0 ? 1 : 0);
        s32 my = CENTRE_Y + sy * (qw * scale / 512) - (sy < 0 ? 1 : 0);
        SpriteOAM sprite;

        SetMatrix(set + q, sx * inv, sy * inv);
        sprite.attrib1 = 0;
        sprite.attrib2 = 0;
        sprite.attrib3 = 0;
        sprite.unk6 = 0;
        SpriteSetAffine1(&sprite, 1);
        SpriteSetAffine2(&sprite, 1); /* double size */
        SpriteSetShape(&sprite, 0);
        SpriteSetSize(&sprite, size);
        SpriteSetMatrixNum(&sprite, set + q);
        SpriteSetPalNum(&sprite, SCREAM_OBJ_PAL);
        SpriteSetPriority(&sprite, 0);
        SpriteSetTileNum(&sprite, SCREAM_TILE_NUM + tile);
        SpriteSetX(&sprite, (mx - qw) & 0x1FF);
        SpriteSetY(&sprite, (my - qw) & 0xFF);
        AddSprite(&sprite, 0, NULL, NULL);
    }
}

static void AddPlain(u16 tile, s32 shape, s32 size, s32 x, s32 y)
{
    SpriteOAM sprite;

    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, size);
    SpriteSetPalNum(&sprite, SCREAM_OBJ_PAL);
    SpriteSetPriority(&sprite, 0);
    SpriteSetTileNum(&sprite, SCREAM_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, 0, NULL, NULL);
}

/* The line from the left edge to x: 32x8 pieces (its first 4 tiles) that
 * all end there */
static void AddLine(s32 right)
{
    s32 x;

    for (x = right - 32; x > -32; x -= 32)
        AddPlain(LINE_TILE, 1, 1, x, LINE_Y - 3);
}

static void DrawOpen(s32 t)
{
    /* EoS: the head 20 px in on the first frame, 24-26 px a frame on */
    s32 head = 26 * (t + 1) - 6;

    if (t < OPEN_END)
        AddLine(head < DISPLAY_WIDTH ? head : DISPLAY_WIDTH);
    if (head - 64 < DISPLAY_WIDTH)
        AddPlain(STREAK_TILE, 1, 3, head - 63, LINE_Y - 15); /* 64x32 */
    if (t >= OPEN_SPARKLE_START && t < OPEN_SPARKLE_START + (s32)ARRAY_COUNT(sOpenSparkle))
        AddQuarters(SPARKLE_TILE, 2, 32, sOpenSparkle[t - OPEN_SPARKLE_START]);
    if (t >= OPEN_BURST_START && t < OPEN_BURST_START + (s32)ARRAY_COUNT(sOpenBurst))
        AddQuarters(BURST_TILE, 3, 64, sOpenBurst[t - OPEN_BURST_START]);
    if (t == OPEN_WHITE)
        sub_8099AFC(PALUTIL_KIND_01, 4, sWhite); /* to white, as FLASH_TO */
}

static void DrawClose(s32 t)
{
    if (t < (s32)ARRAY_COUNT(sCloseBurst))
        AddQuarters(BURST_TILE, 3, 64, sCloseBurst[t]);
    if (t >= CLOSE_SPARKLE_START && t < CLOSE_SPARKLE_START + (s32)ARRAY_COUNT(sCloseSparkle))
        AddQuarters(SPARKLE_TILE, 2, 32, sCloseSparkle[t - CLOSE_SPARKLE_START]);
}

/* Every ground frame (src/ground_main.c). */
void SkyScream_Draw(void)
{
    s32 t;

    if (sScreamMode == 0)
        return;
    t = sScreamTimer;
    sScreamFrame++;
    if (sScreamMode == 1) {
        if (t >= OPEN_END) {
            SkyScream_Stop();
            return;
        }
        DrawOpen(t);
    }
    else {
        if (t >= CLOSE_END) {
            SkyScream_Stop();
            return;
        }
        DrawClose(t);
    }
    sScreamTimer++;
}

#endif /* SKY_STORY */
