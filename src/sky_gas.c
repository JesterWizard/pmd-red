/*
 * Explorers of Sky demake: Skuntank's gas (EoS effect 639 on a performer,
 * m06a0203 and m06a0501: SetEffect<performer 3>(639, 3), then the performer
 * drifts across the crowd). EoS's own picture is a translucent purple cloud
 * in a sprite format tools/make_sky_eos_effects.py does not read; this draws
 * it as purple puffs that billow out of a moving point, linger and thin out.
 *
 * Scripts: SKY_GAS(x, y) starts the cloud at a map pixel (x < 0: no more
 * puffs, EoS's SetEffect(EFFECT_NONE)); SKY_GAS_MOVE(dx, dy)
 * moves its source by (dx, dy) at EoS's speed 0.5 (half a pixel a frame).
 * The source stops making puffs a second after it stops; the last puffs fade
 * out by themselves.
 * VRAM: OBJ tiles 0x390-0x394 (next to the confetti's, the world map's / the
 * flood's range: never on the same map); palette: OBJ bank 14, kept and put
 * back when the cloud is gone or another map loads. The pieces and the saved
 * palette are the confetti's (src/sky_confetti.c), never on the same map.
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

#define GAS_TILE_NUM 0x390
#define GAS_OBJ_PAL 14
#define GAS_PAL_BASE ((16 + GAS_OBJ_PAL) * 16)
#define GAS_MAX SKY_PARTICLE_MAX
#define GAS_LIFE 140
#define GAS_EMIT_EVERY 3
#define GAS_LINGER 60   /* frames the source keeps puffing after it stops */

extern GroundMapAction *gGroundMapAction;

/* a small puff (one 8x8 tile) and a big one (16x16: four tiles, 1D order);
 * colours 1 light, 2 EoS's purple (112, 80, 128), 3 dark */
static const u32 sGasTiles[5][8] = {
    { 0x00000000, 0x00122100, 0x01222210, 0x01223210, 0x01223210, 0x01222210, 0x00122100, 0x00000000 },
    { 0x00000000, 0x00000000, 0x11000000, 0x22110000, 0x22221000, 0x22222100, 0x22222210, 0x22222210 },
    { 0x00000000, 0x00000000, 0x00000011, 0x00001122, 0x00012222, 0x00122222, 0x01222222, 0x01222222 },
    { 0x23222221, 0x33222221, 0x33322210, 0x23322210, 0x22222100, 0x22221000, 0x11110000, 0x00000000 },
    { 0x12222232, 0x12222233, 0x01222333, 0x01222332, 0x00122222, 0x00012222, 0x00001111, 0x00000000 },
};

static const u8 sGasRgb[3][3] = { { 160, 128, 176 }, { 112, 80, 128 }, { 80, 56, 96 } };

/* the confetti's pieces and saved palette (src/sky_confetti.c) */
extern struct ConfettiPiece gSkyParticles[SKY_PARTICLE_MAX];
extern RGB_Array gSkyParticleSavedPal[16];
extern u8 gSkyParticleOwner;
#define sPuffs gSkyParticles
#define sSavedPal gSkyParticleSavedPal

static EWRAM_INIT bool8 sActive = FALSE;
static EWRAM_INIT bool8 sPalSaved = FALSE;
static EWRAM_INIT s16 sMap = -1;
/* the source: where it is (8.8), how far it still goes (8.8), how long it
 * lingers, the frame count (puffs and the random numbers) */
static EWRAM_INIT s32 sSrcX = 0;
static EWRAM_INIT s32 sSrcY = 0;
static EWRAM_INIT s32 sLeftX = 0;
static EWRAM_INIT s32 sLeftY = 0;
static EWRAM_INIT s16 sLinger = 0;
static EWRAM_INIT u8 sTick = 0;
static EWRAM_INIT u32 sSeed = 0x6C078965;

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
            sub_8003810(GAS_PAL_BASE + i, sSavedPal[i]);
        sPalSaved = FALSE;
    }
    for (i = 0; i < GAS_MAX; i++)
        sPuffs[i].life = 0;
    sLinger = 0;
    sActive = FALSE;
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
        /* EoS SetEffect(EFFECT_NONE): no more puffs; the last ones fade out */
        sLeftX = sLeftY = 0;
        sLinger = 0;
        return;
    }
    if (gSkyParticleOwner != 2) {
        SkyConfetti_Reset();
        for (i = 0; i < GAS_MAX; i++)
            sPuffs[i].life = 0;
        gSkyParticleOwner = 2;
    }
    if (!sPalSaved) {
        for (i = 0; i < 16; i++)
            sSavedPal[i] = SkyPaletteFade_GetColor(GAS_PAL_BASE + i);
        for (i = 0; i < 16; i++) {
            RGB_Array rgb = { .c = { 0, 0, 0, 0 } };

            if (i >= 1 && i <= 3) {
                rgb.c[0] = sGasRgb[i - 1][0];
                rgb.c[1] = sGasRgb[i - 1][1];
                rgb.c[2] = sGasRgb[i - 1][2];
            }
            sub_8003810(GAS_PAL_BASE + i, rgb);
        }
        sPalSaved = TRUE;
    }
    sMap = gGroundMapAction->groundMapId;
    sSrcX = x << 8;
    sSrcY = y << 8;
    sLeftX = sLeftY = 0;
    sLinger = GAS_LINGER;
    sActive = TRUE;
}

void SkyGas_Move(s32 dx, s32 dy)
{
    if (!sActive)
        return;
    sLeftX += dx << 8;
    sLeftY += dy << 8;
    sLinger = GAS_LINGER;
}

/* half a pixel a frame along the longer axis, the other in proportion */
static void MoveSource(void)
{
    s32 ax = sLeftX < 0 ? -sLeftX : sLeftX;
    s32 ay = sLeftY < 0 ? -sLeftY : sLeftY;
    s32 n = (ax > ay ? ax : ay) / 128;   /* frames left */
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

static void Emit(void)
{
    s32 i;

    for (i = 0; i < GAS_MAX; i++) {
        struct ConfettiPiece *p = &sPuffs[i];

        if (p->life)
            continue;
        p->x = sSrcX + ((Rand(41) - 20) << 8);
        p->y = sSrcY + ((Rand(25) - 12) << 8);
        p->vx = Rand(129) - 64;
        p->vy = -(Rand(40) + 8);
        p->life = GAS_LIFE - Rand(40);
        p->shape = Rand(3) != 0;
        return;
    }
}

/* Every ground frame (src/ground_main.c). */
void SkyGas_Draw(void)
{
    PixelPos cam;
    s32 i;
    bool8 any = FALSE;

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
    else if (sLinger > 0)
        sLinger--;
    if (sLinger > 0 && (sTick++ % GAS_EMIT_EVERY) == 0)
        Emit();
    if (!sub_809D248(&cam))
        return;
    CpuCopy((void *)(OBJ_VRAM0 + GAS_TILE_NUM * 32), sGasTiles, sizeof(sGasTiles));
    for (i = 0; i < GAS_MAX; i++) {
        struct ConfettiPiece *p = &sPuffs[i];
        SpriteOAM sprite;
        s32 sx, sy, half;

        if (!p->life)
            continue;
        any = TRUE;
        p->life--;
        /* billowing out, slowing, rising a little */
        p->vx = p->vx * 31 / 32;
        p->x += p->vx;
        p->y += p->vy;
        half = p->shape ? 8 : 4;
        sx = (p->x >> 8) - cam.x - half;
        sy = (p->y >> 8) - cam.y - half;
        if (sx <= -16 || sx >= DISPLAY_WIDTH || sy <= -16 || sy >= DISPLAY_HEIGHT)
            continue;
        if (p->life < 24 && (p->life & 2))
            continue;   /* thins out at the end */
        sprite.attrib1 = 0;
        sprite.attrib2 = 0;
        sprite.attrib3 = 0;
        sprite.unk6 = 0;
        SpriteSetShape(&sprite, 0);
        SpriteSetSize(&sprite, p->shape ? 1 : 0);
        SpriteSetPalNum(&sprite, GAS_OBJ_PAL);
        /* EoS draws the effect over Skuntank and the crowd it drifts
         * across: in front of the actors by OAM order (AddSpriteOnTop; with
         * AddSprite's bucket 0 every actor covered it), priority 2 like
         * them, under the text box */
        SpriteSetPriority(&sprite, 2);
        SpriteSetTileNum(&sprite, GAS_TILE_NUM + (p->shape ? 1 : 0));
        SpriteSetX(&sprite, sx & 0x1FF);
        SpriteSetY(&sprite, sy & 0xFF);
        AddSpriteOnTop(&sprite);
    }
    if (!any && sLinger <= 0)
        Stop();
}

#endif /* SKY_STORY */
