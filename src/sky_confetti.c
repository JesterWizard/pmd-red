/*
 * Explorers of Sky demake: EoS's EFFECT_CONFETTI (m04a0201's perfect sentry
 * duty: SetEffect<performer N>(EFFECT_CONFETTI) at five performers over the
 * crew). A burst of paper bits at a map pixel, thrown up and fluttering down
 * for about two seconds.
 *
 * Scripts: SKY_CONFETTI(x, y) (map pixels) starts a burst; bursts add up.
 * VRAM: OBJ tiles 0x388-0x38D (in the world map's / the flood's range: never
 * on the same map), palette: OBJ bank 14, kept and put back when the last
 * piece is gone or another map loads. Its own random numbers, so the game's
 * (the dungeons' seeds) do not move.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_ground_script.h"

#define CONFETTI_TILE_NUM 0x388
#define CONFETTI_SHAPES 6
#define CONFETTI_OBJ_PAL 14
#define CONFETTI_PAL_BASE ((16 + CONFETTI_OBJ_PAL) * 16)
#define CONFETTI_MAX SKY_PARTICLE_MAX
#define CONFETTI_PER_BURST 12
#define CONFETTI_LIFE 120

extern GroundMapAction *gGroundMapAction;

/* six 8x8 tiles, one bit of paper each (colour n in tile n-1): a 2x2 square
 * or a 3x1 strip */
static const u32 sConfettiTiles[CONFETTI_SHAPES][8] = {
    { 0, 0, 0, 0x00011000, 0x00011000, 0, 0, 0 },
    { 0, 0, 0, 0x00222000, 0, 0, 0, 0 },
    { 0, 0, 0, 0x00033000, 0x00033000, 0, 0, 0 },
    { 0, 0, 0, 0x00444000, 0, 0, 0, 0 },
    { 0, 0, 0, 0x00055000, 0x00055000, 0, 0, 0 },
    { 0, 0, 0, 0x00066000, 0, 0, 0, 0 },
};

/* red, yellow, green, blue, pink, white */
static const u8 sConfettiRgb[CONFETTI_SHAPES][3] = {
    { 248, 64, 64 }, { 248, 224, 64 }, { 64, 208, 64 },
    { 64, 128, 248 }, { 248, 128, 200 }, { 248, 248, 248 },
};


/* the pieces and the saved palette bank are shared with Skuntank's gas
 * (src/sky_gas.c: never on the same map): whichever starts takes them over */
EWRAM_DATA struct ConfettiPiece gSkyParticles[SKY_PARTICLE_MAX] = {0};
EWRAM_DATA RGB_Array gSkyParticleSavedPal[16] = {0};
EWRAM_INIT u8 gSkyParticleOwner = 0;   /* 0 none, 1 confetti, 2 gas */
#define sPieces gSkyParticles
#define sSavedPal gSkyParticleSavedPal
static EWRAM_INIT bool8 sActive = FALSE;
static EWRAM_INIT u32 sSeed = 0x2545F491;
static EWRAM_INIT bool8 sPalSaved = FALSE;
static EWRAM_INIT s16 sMap = -1;

static s32 Rand(s32 n)
{
    sSeed = sSeed * 1103515245 + 12345;
    return (s32)((sSeed >> 16) % (u32)n);
}

static void Stop(void)
{
    s32 i;

    if (sPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(CONFETTI_PAL_BASE + i, sSavedPal[i]);
        sPalSaved = FALSE;
    }
    for (i = 0; i < CONFETTI_MAX; i++)
        sPieces[i].life = 0;
    sActive = FALSE;
    gSkyParticleOwner = 0;
}

/* the gas takes the pieces over: put the palette back, drop the pieces */
void SkyConfetti_Reset(void)
{
    if (sActive)
        Stop();
}

void SkyConfetti_Burst(s32 x, s32 y)
{
    s32 i, n = 0;

    if (gGroundMapAction == NULL)
        return;
    if (gSkyParticleOwner != 1) {
        SkyGas_Reset();
        gSkyParticleOwner = 1;
    }
    if (!sPalSaved) {
        for (i = 0; i < 16; i++)
            sSavedPal[i] = SkyPaletteFade_GetColor(CONFETTI_PAL_BASE + i);
        for (i = 0; i < 16; i++) {
            RGB_Array rgb = { .c = { 0, 0, 0, 0 } };

            if (i >= 1 && i <= CONFETTI_SHAPES) {
                rgb.c[0] = sConfettiRgb[i - 1][0];
                rgb.c[1] = sConfettiRgb[i - 1][1];
                rgb.c[2] = sConfettiRgb[i - 1][2];
            }
            sub_8003810(CONFETTI_PAL_BASE + i, rgb);
        }
        sPalSaved = TRUE;
    }
    sMap = gGroundMapAction->groundMapId;
    for (i = 0; i < CONFETTI_MAX && n < CONFETTI_PER_BURST; i++) {
        struct ConfettiPiece *p = &sPieces[i];

        if (p->life)
            continue;
        p->x = (x + Rand(9) - 4) << 8;
        p->y = (y + Rand(5) - 2) << 8;
        p->vx = Rand(321) - 160;
        p->vy = -(Rand(256) + 160);
        p->life = CONFETTI_LIFE - Rand(30);
        p->shape = Rand(CONFETTI_SHAPES);
        n++;
    }
    sActive = TRUE;
}

/* Every ground frame (src/ground_main.c). */
void SkyConfetti_Draw(void)
{
    PixelPos cam;
    s32 i;
    bool8 any = FALSE;

    if (!sActive)
        return;
    if (gSkyParticleOwner != 1) {
        sActive = FALSE;
        sPalSaved = FALSE;
        return;
    }
    if (gGroundMapAction == NULL || gGroundMapAction->groundMapId != sMap) {
        Stop();
        return;
    }
    if (!sub_809D248(&cam))
        return;
    CpuCopy((void *)(OBJ_VRAM0 + CONFETTI_TILE_NUM * 32), sConfettiTiles, sizeof(sConfettiTiles));
    for (i = 0; i < CONFETTI_MAX; i++) {
        struct ConfettiPiece *p = &sPieces[i];
        SpriteOAM sprite;
        s32 sx, sy;

        if (!p->life)
            continue;
        any = TRUE;
        p->life--;
        /* thrown up, then fluttering down: gravity to a slow fall, the
         * sideways speed dying away with a sway */
        p->vy += 14;
        if (p->vy > 160)
            p->vy = 160;
        p->vx = p->vx * 15 / 16 + ((p->life & 16) ? 6 : -6);
        p->x += p->vx;
        p->y += p->vy;
        sx = (p->x >> 8) - cam.x - 4;
        sy = (p->y >> 8) - cam.y - 4;
        if (sx <= -8 || sx >= DISPLAY_WIDTH || sy <= -8 || sy >= DISPLAY_HEIGHT)
            continue;
        if (p->life < 16 && (p->life & 2))
            continue;   /* blinks out at the end */
        sprite.attrib1 = 0;
        sprite.attrib2 = 0;
        sprite.attrib3 = 0;
        sprite.unk6 = 0;
        SpriteSetShape(&sprite, 0);
        SpriteSetSize(&sprite, 0);  /* 8x8 */
        SpriteSetPalNum(&sprite, CONFETTI_OBJ_PAL);
        SpriteSetPriority(&sprite, 1);
        SpriteSetTileNum(&sprite, CONFETTI_TILE_NUM + p->shape);
        SpriteSetX(&sprite, sx & 0x1FF);
        SpriteSetY(&sprite, sy & 0xFF);
        /* in front of the actors by OAM order: EoS's SetEffect effects are
         * drawn over its actors (as the Hot Spring's rings, Skuntank's gas);
         * AddSprite's bucket 0 put the paper behind the whole crew */
        AddSpriteOnTop(&sprite);
    }
    if (!any)
        Stop();
}

#endif /* SKY_STORY */
