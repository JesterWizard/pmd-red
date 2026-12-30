/*
 * Explorers of Sky demake: Sky Peak's summit effects (src/data/ground/sky/
 * sky_peak_events.h's scenes).
 *
 * EoS's fouled summit (s31a3401/3601/3701) sets back_SetWeather(11) and
 * supervision_SpecialActing(34, 0, 0): cloud banks drifting over the summit.
 * SKY_FOG draws EoS's own weather layer for it (MAP_BG/w03a, converted by
 * tools/make_sky_haze.py) through the ground mode's weather, which this file
 * only switches (src/ground_weather.c, SKY_WEATHER_HAZE).
 *
 * The cleansing (s31a3701) sets back_SetEffect(17, 180) as the sludge
 * mounds dissolve: here a burst of twinkling sparkles over the summit for
 * that many frames (the mounds themselves are the objects the demake
 * leaves out, documentation/Features/SkyPeak.md).
 *
 * The sky after (s31a3702) sets supervision_SpecialActing(16, 20, 120):
 * a starburst shining over the restored sky for 120 frames, drawn from
 * code (a four-point star), fading in and out; SpecialActing(3) stops it.
 *
 * Scripts: SKY_FOG(on) (SPECIAL_PROCESS 0x8B), SKY_STAR(frames) (0x8C;
 * 0 stops), SKY_SLUDGE_SPARKLE(frames) (0x8D; 0 stops). A map change stops
 * them all, as the ground mode's end does.
 * VRAM: OBJ tiles 0x380- (the flood's, portal glow's and world mark's range,
 * never on the same map), palette OBJ bank 14 (saved and put back).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "ground_weather.h"
#include "bg_control.h"
#include "cpu.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_ground_script.h"
#include "window_buffer.h"

#define FOG_TILE_NUM 0x380
#define FOG_OBJ_PAL 14
#define FOG_PAL_BASE ((16 + FOG_OBJ_PAL) * 16)
#define STAR_TILE_NUM 0x380   /* the fog is off when the star shines */
#define SPARKLE_TILE_NUM 0x3C0

#define SPARKLES 10
/* The star's and sparkles' blend over the map. */
#define FOG_EVA 10
#define MIST_EVA 6
#define MIST_EVB 10
#define FOG_EVB 14
#define FOG_BLEND BLDALPHA_BLEND(FOG_EVA, FOG_EVB)
#define BLDCNT_EFFECT_MASK (3 << 6)
#define FOG_BLEND_TARGETS (BLDCNT_TGT2_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_BD)

static IWRAM_INIT u16 sHazeSavedAlpha = 0;
static IWRAM_INIT bool8 sFogOn = FALSE;
/* Foggy Forest's mist (SKY_FOG(2)): frames drifted + 1, 0 while off */
static IWRAM_INIT u32 sMist = 0;
static IWRAM_INIT bool8 sPalSaved = FALSE;
static IWRAM_INIT s16 sMap = -1;
static IWRAM_INIT s32 sStarLeft = 0;
static IWRAM_INIT s32 sStarTotal = 0;
static IWRAM_INIT s32 sSparkleLeft = 0;
static IWRAM_INIT u32 sRng = 1;
static IWRAM_INIT u16 sSavedBldCnt = 0;
static IWRAM_INIT u16 sSavedBldAlpha = 0;
static IWRAM_INIT s16 sSavedWinAlpha = 0;
static IWRAM_INIT bool8 sBlendSaved = FALSE;
static IWRAM_INIT RGB_Array sSavedPal[7] = {0};

static u32 NextRand(void)
{
    sRng = sRng * 1103515245 + 12345;
    return (sRng >> 16) & 0xFFFF;
}

static void LoadFogPalette(s32 starFade)
{
    /* 3: the star (fade 0..31), 4: the sparkles */
    static const RGB_Array sSpark = { .c = {0xFF, 0xE8, 0xF8, 0} };
    RGB_Array star;

    star.c[0] = (u8)(255 * starFade / 31);
    star.c[1] = (u8)(250 * starFade / 31);
    star.c[2] = (u8)(190 * starFade / 31);
    star.c[3] = 0;
    sub_8003810(FOG_PAL_BASE + 3, star);
    sub_8003810(FOG_PAL_BASE + 4, sSpark);
    if (sMist) {
        static const RGB_Array sWhite = { .c = {0xF8, 0xF8, 0xF8, 0} };
        static const RGB_Array sGrey = { .c = {0xD0, 0xD8, 0xE0, 0} };

        sub_8003810(FOG_PAL_BASE + 5, sWhite);
        sub_8003810(FOG_PAL_BASE + 6, sGrey);
    }
}

static void SavePalette(void)
{
    s32 i;

    if (sPalSaved)
        return;
    for (i = 3; i < 7; i++)
        sSavedPal[i] = SkyPaletteFade_GetColor(FOG_PAL_BASE + i);
    sPalSaved = TRUE;
}

static void RestorePalette(void)
{
    s32 i;

    if (!sPalSaved)
        return;
    for (i = 3; i < 7; i++)
        sub_8003810(FOG_PAL_BASE + i, sSavedPal[i]);
    sPalSaved = FALSE;
}

static void BlendSetup(void)
{
    if (!sBlendSaved) {
        sSavedBldCnt = gBldCnt;
        sSavedBldAlpha = gBldAlpha;
        sSavedWinAlpha = gUnknown_2026E4E;
        sBlendSaved = TRUE;
    }
    gBldCnt = (gBldCnt & ~(BLDCNT_TGT1_ALL | BLDCNT_EFFECT_MASK)) | BLDCNT_EFFECT_BLEND | FOG_BLEND_TARGETS;
    gBldAlpha = FOG_BLEND;
    gUnknown_2026E4E = (FOG_EVA << 8) | FOG_EVB;
}

static void BlendRestore(void)
{
    if (!sBlendSaved)
        return;
    gBldCnt = sSavedBldCnt;
    gBldAlpha = sSavedBldAlpha;
    gUnknown_2026E4E = sSavedWinAlpha;
    sBlendSaved = FALSE;
}

/* The star and sparkle (drawn from code by tools/make_sky_fog_fx.py). */
#include "data/sky_fog_tiles.h"

static void UploadStarTile(void)
{
    CpuCopy((void *)(OBJ_VRAM0 + STAR_TILE_NUM * 32), sSkyStarTiles, sizeof(sSkyStarTiles));
}

static void UploadSparkleTile(void)
{
    CpuCopy((void *)(OBJ_VRAM0 + SPARKLE_TILE_NUM * 32), sSkySparkleTiles, sizeof(sSkySparkleTiles));
}

extern GroundMapAction *gGroundMapAction;

static bool8 MapChanged(void)
{
    if (gGroundMapAction == NULL)
        return TRUE;
    if (sMap < 0)
        sMap = gGroundMapAction->groundMapId;
    return gGroundMapAction->groundMapId != sMap;
}

static void NoteMap(void)
{
    if (gGroundMapAction != NULL)
        sMap = gGroundMapAction->groundMapId;
}

static void SpriteInit(SpriteOAM *sprite, s32 shape, s32 size)
{
    sprite->attrib1 = 0;
    sprite->attrib2 = 0;
    sprite->attrib3 = 0;
    sprite->unk6 = 0;
    SpriteSetShape(sprite, shape);
    SpriteSetSize(sprite, size);
    SpriteSetPalNum(sprite, FOG_OBJ_PAL);
    SpriteSetPriority(sprite, 2);
}

/*
 * The mist: Foggy Forest (P03P01A) is a dual-layer map, with no BG left for
 * the ground mode's weather layer, so its fog is drifting banks of
 * semi-transparent sprites over the ground, behind the team. One 64x32 bank
 * (sSkyMistTiles), repeated in rows and uploaded every frame as the star is
 * (map loads clear OBJ VRAM).
 */
#define MIST_ROWS 5
#define MIST_PER_ROW 5
#define MIST_STEP 64   /* px between banks in a row: the rows wrap at 320 */

static void DrawMist(void)
{
    s32 r, c;
    s32 drift = (sMist++ / 6) % (MIST_STEP * MIST_PER_ROW);

    gBldAlpha = BLDALPHA_BLEND(MIST_EVA, MIST_EVB);
    gUnknown_2026E4E = (MIST_EVA << 8) | MIST_EVB;
    CpuCopy((void *)(OBJ_VRAM0 + FOG_TILE_NUM * 32), sSkyMistTiles, sizeof(sSkyMistTiles));
    for (r = 0; r < MIST_ROWS; r++) {
        for (c = 0; c < MIST_PER_ROW; c++) {
            SpriteOAM sprite;
            s32 x = (c * MIST_STEP + r * 33 + drift) % (MIST_STEP * MIST_PER_ROW) - 64;

            if (x >= 240)
                continue;
            SpriteInit(&sprite, 1, 3);   /* 64x32 */
            SpriteSetObjMode(&sprite, 1);   /* semi-transparent */
            SpriteSetPriority(&sprite, 3);
            SpriteSetX(&sprite, x & 0x1FF);
            SpriteSetY(&sprite, (r * 34 - 6) & 0xFF);
            SpriteSetTileNum(&sprite, FOG_TILE_NUM);
            AddSprite(&sprite, 0, NULL, NULL);   /* behind everyone */
        }
    }
}

/* The haze off: the weather layer goes and the blend it set with it. */
static void HazeOff(void)
{
    if (!sFogOn)
        return;
    GroundWeather_Select(-1);
    gUnknown_2026E4E = sHazeSavedAlpha;
}

void SkyFog_Stop(void)
{
    HazeOff();
    sFogOn = FALSE;
    sMist = 0;
    sStarLeft = 0;
    sSparkleLeft = 0;
    BlendRestore();
    RestorePalette();
}

void SkyFog_Start(s32 on)
{
    if (on <= 0) {
        HazeOff();
        sFogOn = FALSE;
        if (sMist) {
            sMist = 0;
            BlendRestore();
            RestorePalette();
        }
        return;
    }
    if (on == 2) {
        NoteMap();
        SavePalette();
        sMist = 1;
        BlendSetup();
        return;
    }
    if (sStarLeft > 0)
        sStarLeft = 0;   /* one sky at a time */
    NoteMap();
    if (!sFogOn)
        sHazeSavedAlpha = gUnknown_2026E4E;
    sFogOn = TRUE;
    GroundWeather_Select(SKY_WEATHER_HAZE);
}

void SkyStar_Start(s32 frames)
{
    if (frames <= 0) {
        sStarLeft = 0;
        if (!sFogOn && sSparkleLeft <= 0) {
            BlendRestore();
            RestorePalette();
        }
        return;
    }
    sFogOn = FALSE;   /* the star is in the clean sky, after the fog */
    SavePalette();
    NoteMap();
    sStarLeft = frames;
    sStarTotal = frames;
    sRng = 0x51F7;
}

void SkySludgeSparkle_Start(s32 frames)
{
    if (frames <= 0) {
        sSparkleLeft = 0;
        if (!sFogOn && sStarLeft <= 0) {
            BlendRestore();
            RestorePalette();
        }
        return;
    }
    SavePalette();
    NoteMap();
    sSparkleLeft = frames;
    sRng = 0x9E37;
}

bool8 SkyFog_Active(void)
{
    return sFogOn || sMist > 0 || sStarLeft > 0 || sSparkleLeft > 0;
}

void SkyFog_Draw(void)
{
    s32 i;

    if (!SkyFog_Active())
        return;
    if (MapChanged()) {
        SkyFog_Stop();
        return;
    }
    if (sSparkleLeft > 0 || sMist)
        BlendSetup();
    /* the palette goes through the fade system every frame (map rebuilds
     * and cutaways overwrite OBJ bank 14): the star fades with its frames */
    if (sStarLeft > 0) {
        s32 elapsed = sStarTotal - sStarLeft;
        s32 fade = 31;

        if (elapsed < 20)
            fade = elapsed * 31 / 20;
        else if (sStarLeft < 30)
            fade = sStarLeft * 31 / 30;
        LoadFogPalette(fade);
        UploadStarTile();
    }
    else {
        LoadFogPalette(31);
    }
    if (sMist)
        DrawMist();
    if (sStarLeft > 0) {
        SpriteOAM sprite;

        SpriteInit(&sprite, 0, 3);   /* 64x64 */
        SpriteSetX(&sprite, (120 - 32) & 0x1FF);
        SpriteSetY(&sprite, (36 - 32) & 0xFF);
        SpriteSetTileNum(&sprite, STAR_TILE_NUM);
        AddSpriteOnTop(&sprite);
        if (--sStarLeft <= 0 && !sFogOn && sSparkleLeft <= 0) {
            BlendRestore();
            RestorePalette();
        }
    }
    if (sSparkleLeft > 0) {
        UploadSparkleTile();
        for (i = 0; i < SPARKLES; i++) {
            SpriteOAM sprite;
            s32 x, y;

            if (((sSparkleLeft + i * 7) & 15) >= 6)
                continue;
            x = (s32)(NextRand() % 224);
            y = (s32)(NextRand() % 144);
            SpriteInit(&sprite, 0, 1);   /* 16x16 */
            SpriteSetX(&sprite, x & 0x1FF);
            SpriteSetY(&sprite, y & 0xFF);
            SpriteSetTileNum(&sprite, SPARKLE_TILE_NUM);
            AddSpriteOnTop(&sprite);
        }
        if (--sSparkleLeft <= 0 && !sFogOn && sStarLeft <= 0) {
            BlendRestore();
            RestorePalette();
        }
    }
}

#endif /* SKY_STORY */
