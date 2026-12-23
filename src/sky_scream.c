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
 *
 * Modes 3 and 4 are the Time Gear's theft (EoS supervision_SpecialActing(17)
 * in m14a0802, (18) in m14a0803; SKY_TIME_STOP(1) / (2)). Measured in melonDS:
 * a jagged cyan-white bolt, the screen's height, with sparks, rings and a
 * glowing ball along it, crosses the picture at about 3 px a frame (leftwards
 * in m14a0802, rightwards in m14a0803), and the picture behind it is grey
 * stone. The GBA cannot grey only one side of a 13-palette picture, so the
 * whole picture greys as the bolt crosses (palette_fade_util.c's
 * SKY_TINT_STONE levels). The bolt's pixels are drawn here (a fresh zigzag
 * every few frames, from a generator of its own: the game's RNG is left
 * alone), the sparks and rings too.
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
#define OPEN_WHITE 57          /* the flash to white (2 frames): EoS's burst
                                * covers the screen, then white */
#define OPEN_END 60
static const u16 sOpenSparkle[] = { 154, 205, 205, 256, 256, 205, 154, 154 };
static const u16 sOpenBurst[] = {
    64, 64, 64, 64, 64, 64, 80, 80, 96, 96, 96, 96, 156, 156, 260, 260, 384, 384, 511, 511,
};

/* Out of the vision: the burst back (step by step), then the sparkle */
#define CLOSE_SPARKLE_START 14
#define CLOSE_END 24
static const u16 sCloseBurst[] = { 511, 511, 384, 384, 256, 256, 156, 156, 96, 96, 80, 80, 64, 64 };
static const u16 sCloseSparkle[] = { 64, 64, 154, 154, 205, 205, 205, 154, 154, 64 };

static EWRAM_INIT u8 sScreamMode = 0;   /* 0 off, 1 into a vision, 2 out of one, 3 / 4 the time stop */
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

static void TimeStop_Free(void);
static void TimeStop_Start(s32 mode);
static void AddPlain(u16 tile, s32 shape, s32 size, s32 x, s32 y);

void SkyScream_Stop(void)
{
    s32 i;

    TimeStop_Free();
    if (sSavedTiles != NULL) {
        CpuFastCopy(sSavedTiles, SCREAM_VRAM, SCREAM_TILES * 32);
        MemoryFree(sSavedTiles);
        sSavedTiles = NULL;
        for (i = 0; i < 16; i++)
            sub_8003810(SCREAM_PAL_BASE + i, sSavedPal[i]);
    }
    if (sScreamMode >= 3)
        SkyPaletteFade_SetVisionTint(0);
    sScreamMode = 0;
}

/* ---- the time stop (modes 3 and 4) ---- */

#define TS_BOLT_TILE 0      /* 2 x 20 tiles: 16 x 160, five 16x32 OBJs */
#define TS_STAR_TILE 40     /* 8 x 8 */
#define TS_RING_TILE 41     /* 16 x 16 */
#define TS_BALL_TILE 45     /* 16 x 16 */
#define TS_TILES 49
/* the bolt's zigzags, drawn once at the start: drawing one takes so long that
 * the scrolling picture behind tore */
#define TS_BOLTS 4
#define TS_BOLT_TILES 40
#define TS_VARIANT_TILE(n) (TS_TILES + (n) * TS_BOLT_TILES)
#define TS_DELAY 10         /* frames before the bolt comes in */
#define TS_SPEED 3          /* px a frame */
#define TS_CROSS ((DISPLAY_WIDTH + 16) / TS_SPEED)

static EWRAM_INIT u32 sTimeStopSeed = 0;
static EWRAM_DATA u32 *sTimeStopGfx = NULL;

static s32 TimeStop_Rand(s32 n)
{
    sTimeStopSeed = sTimeStopSeed * 1103515245 + 12345;
    return (s32)((sTimeStopSeed >> 16) % (u32)n);
}

/* a pixel of a picture wTiles tiles wide (1D OBJ tiles: row-major) */
static void TimeStop_Plot(s32 tile0, s32 wTiles, s32 x, s32 y, s32 c, bool8 under)
{
    u32 *w;
    s32 sh;

    if (x < 0 || y < 0 || x >= wTiles * 8)
        return;
    w = &sTimeStopGfx[(tile0 + (y >> 3) * wTiles + (x >> 3)) * 8 + (y & 7)];
    sh = (x & 7) * 4;
    if (under && ((*w >> sh) & 0xF) != 0)
        return;
    *w = (*w & ~(0xFu << sh)) | ((u32)c << sh);
}

static void TimeStop_DrawBolt(s32 variant)
{
    s32 x = 8, y = 0, yy, i;
    s32 tile = TS_VARIANT_TILE(variant);

    for (i = 0; i < 40 * 8; i++)
        sTimeStopGfx[tile * 8 + i] = 0;
    while (y < 160) {
        s32 ny = y + 4 + TimeStop_Rand(10);
        s32 nx = 3 + TimeStop_Rand(10);
        s32 px = x;

        if (ny > 160)
            ny = 160;
        for (yy = y; yy < ny; yy++) {
            s32 cx = x + (nx - x) * (yy - y + 1) / (ny - y);
            s32 a = px < cx ? px : cx, b = px < cx ? cx : px, xx;

            for (xx = a; xx <= b; xx++) {
                TimeStop_Plot(tile, 2, xx, yy, 1, FALSE);
                TimeStop_Plot(tile, 2, xx - 1, yy, 3, TRUE);
                TimeStop_Plot(tile, 2, xx + 1, yy, 3, TRUE);
            }
            px = cx;
        }
        x = nx;
        y = ny;
    }
}

static void TimeStop_ShowBolt(s32 variant)
{
    CpuCopy32(&sTimeStopGfx[TS_VARIANT_TILE(variant) * 8], (u8 *)SCREAM_VRAM + TS_BOLT_TILE * 32,
              TS_BOLT_TILES * 32);
}

static void TimeStop_DrawFixed(void)
{
    s32 x, y;

    for (x = 0; x < 9 * 8; x++)
        sTimeStopGfx[TS_STAR_TILE * 8 + x] = 0;
    /* a star: a white centre, cyan arms */
    for (x = 0; x < 8; x++) {
        TimeStop_Plot(TS_STAR_TILE, 1, x, 3, (x == 3 || x == 4) ? 1 : 2, FALSE);
        TimeStop_Plot(TS_STAR_TILE, 1, 3, x, (x == 3 || x == 4) ? 1 : 2, FALSE);
    }
    for (y = 0; y < 16; y++) {
        for (x = 0; x < 16; x++) {
            s32 dx = 2 * x - 15, dy = 2 * y - 15, d = dx * dx + dy * dy;

            /* a dotted ring, radius 6 */
            if (d >= 11 * 11 && d <= 13 * 13 && ((x + y) & 1))
                TimeStop_Plot(TS_RING_TILE, 2, x, y, 3, FALSE);
            /* the ball: a white core in a cyan glow */
            if (d <= 6 * 6)
                TimeStop_Plot(TS_BALL_TILE, 2, x, y, 1, FALSE);
            else if (d <= 11 * 11)
                TimeStop_Plot(TS_BALL_TILE, 2, x, y, 2, FALSE);
            else if (d <= 14 * 14 && (dx == 0 || dy == 0 || dx == dy || dx == -dy || (x + y) % 3 == 0))
                TimeStop_Plot(TS_BALL_TILE, 2, x, y, 3, FALSE);
        }
    }
    CpuCopy32(&sTimeStopGfx[TS_STAR_TILE * 8], (u8 *)SCREAM_VRAM + TS_STAR_TILE * 32, 9 * 32);
}

static void TimeStop_Start(s32 mode)
{
    static const RGB_Array sBoltPal[4] = {
        { .c = { 0, 0, 0, 0 } },
        { .c = { 248, 248, 248, 0 } },
        { .c = { 200, 255, 240, 0 } },
        { .c = { 88, 224, 200, 0 } },
    };
    s32 i;

    if (sSavedTiles == NULL) {
        sSavedTiles = MemoryAlloc(SCREAM_TILES * 32, MEMALLOC_GROUP_0);
        if (sSavedTiles == NULL)
            return;
        CpuFastCopy(SCREAM_VRAM, sSavedTiles, SCREAM_TILES * 32);
        for (i = 0; i < 16; i++)
            sSavedPal[i] = SkyPaletteFade_GetColor(SCREAM_PAL_BASE + i);
    }
    sTimeStopGfx = MemoryAlloc(TS_VARIANT_TILE(TS_BOLTS) * 32, MEMALLOC_GROUP_0);
    if (sTimeStopGfx == NULL) {
        SkyScream_Stop();
        return;
    }
    for (i = 0; i < 4; i++)
        sub_8003810(SCREAM_PAL_BASE + i, sBoltPal[i]);
    sTimeStopSeed = 0x5EED0000 + mode;
    TimeStop_DrawFixed();
    for (i = 0; i < TS_BOLTS; i++)
        TimeStop_DrawBolt(i);
    TimeStop_ShowBolt(0);
    sScreamMode = mode;
    sScreamTimer = 0;
    REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void TimeStop_Draw(s32 t)
{
    s32 s, x, i;
    bool8 left = (sScreamMode == 3);

    if (t < TS_DELAY)
        return;
    s = t - TS_DELAY;
    /* the stone follows the bolt across */
    i = s * 16 / TS_CROSS;
    SkyPaletteFade_SetVisionTint(SKY_TINT_STONE + (i < 16 ? i : 16));
    if (s > TS_CROSS)
        return;
    x = left ? DISPLAY_WIDTH - TS_SPEED * s : -16 + TS_SPEED * s;
    if ((s % 3) == 0)
        TimeStop_ShowBolt((s / 3) % TS_BOLTS);
    for (i = 0; i < 5; i++)
        AddPlain(TS_BOLT_TILE, 2, 2, x, i * 32);
    /* sparks along it, rings and the ball a little behind (the stone side) */
    for (i = 0; i < 3; i++)
        AddPlain(TS_STAR_TILE, 0, 0, x + TimeStop_Rand(28) - 6, TimeStop_Rand(152));
    AddPlain(TS_RING_TILE, 0, 1, x + (left ? 6 : -6) + TimeStop_Rand(12) - 6, TimeStop_Rand(144));
    if ((s & 1) == 0)
        AddPlain(TS_RING_TILE, 0, 1, x + (left ? 14 : -14), TimeStop_Rand(144));
    AddPlain(TS_BALL_TILE, 0, 1, x, 40 + ((s * 7) % 80));
}

static void TimeStop_Free(void)
{
    if (sTimeStopGfx != NULL) {
        MemoryFree(sTimeStopGfx);
        sTimeStopGfx = NULL;
    }
}

void SkyScream_Start(s32 mode)
{
    SkyScream_Stop();
    if (mode == 3 || mode == 4) {
        TimeStop_Start(mode);
        return;
    }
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
        sub_8099AFC(PALUTIL_KIND_01, 2, sWhite); /* to white, as FLASH_TO */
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
    if (sScreamMode >= 3) {
        TimeStop_Draw(t);
        if (t < 255)
            sScreamTimer++;
        return;
    }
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
