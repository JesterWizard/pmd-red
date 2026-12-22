/*
 * Explorers of Sky demake: the flood in Waterfall Cave's depths (EoS m05d0616,
 * supervision_SpecialActing(7); SpecialActing(3) ends it).
 *
 * Measured in melonDS (chapter 5's cleared run): a band of water, its top a
 * foam crest 55 px down the screen, rushes in from the right edge over about
 * 110 frames (2.3 px a frame) with a wall of foam as its leading edge, white
 * streaks every 64 px down its face; the team runs left before it. Then the
 * screen fades out (the script's own screen_FadeOut).
 *
 * The pictures are cut from those frames (tools/make_sky_flood_fx.py,
 * graphics/custom/sky_flood/flood.png): the water 64x64, the edge 32x64, the
 * crest 64x16. The band is OBJs: the crest row, then the water to the bottom,
 * the edge in front; OBJ priority 2 (behind the text box, BG0/BG1), in front
 * of the actors by OAM order (AddSpriteOnTop; EoS's foam covers the fleeing
 * team, melonDS m05d0616, where the flood is a BG layer over the OBJs; with
 * AddSprite's bucket 0 every actor was drawn over the water).
 *
 * Scripts: SKY_FLOOD(top) starts it, its crest top `top` px down the screen
 * (EoS's 55 on a 192-px screen, 39 here: the GBA's view is 16 px lower);
 * SKY_FLOOD(0) stops it. The ground mode's end stops it too.
 * VRAM: OBJ tiles 0x380-0x3EF, re-uploaded every frame (ground AX traffic
 * can reach them); palette: OBJ bank 14, kept and put back.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "cpu.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"

#define FLOOD_TILE_NUM 0x380
#define FLOOD_WATER_TILE 0
#define FLOOD_EDGE_TILE 64
#define FLOOD_CREST_TILE 96
#define FLOOD_TILES 112
#define FLOOD_OBJ_PAL 14
#define FLOOD_PAL_BASE ((16 + FLOOD_OBJ_PAL) * 16)
#define FLOOD_SPEED 600       /* 1/256 px a frame: 2.3 px */
#define FLOOD_EDGE_W 32

static const u8 sFloodTiles[] = INCBIN_U8("graphics/custom/sky_flood/flood.4bpp");
static const u16 sFloodPal[] = INCBIN_U16("graphics/custom/sky_flood/flood.gbapal");

static EWRAM_INIT s16 sFloodTop = 0;        /* 0: off */
static EWRAM_INIT s32 sFloodX = 0;          /* the edge's left, 24.8 */
static EWRAM_INIT bool8 sFloodPalSaved = FALSE;
static EWRAM_DATA RGB_Array sSavedPal[16] = {0};

static void SetPal(void)
{
    s32 i;

    if (!sFloodPalSaved) {
        for (i = 0; i < 16; i++)
            sSavedPal[i] = SkyPaletteFade_GetColor(FLOOD_PAL_BASE + i);
        sFloodPalSaved = TRUE;
    }
    for (i = 0; i < 16; i++) {
        u16 c = sFloodPal[i];
        RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

        sub_8003810(FLOOD_PAL_BASE + i, rgb);
    }
}

void SkyFlood_Stop(void)
{
    s32 i;

    if (sFloodPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(FLOOD_PAL_BASE + i, sSavedPal[i]);
        sFloodPalSaved = FALSE;
    }
    sFloodTop = 0;
}

void SkyFlood_Start(s32 top)
{
    SkyFlood_Stop();
    if (top <= 0)
        return;
    sFloodTop = top;
    sFloodX = DISPLAY_WIDTH << 8;
    SetPal();
}

static void Add(u16 tile, s32 shape, s32 size, s32 x, s32 y)
{
    SpriteOAM sprite;

    if (x <= -64 || x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT)
        return;
    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, size);
    SpriteSetPalNum(&sprite, FLOOD_OBJ_PAL);
    SpriteSetPriority(&sprite, 2);
    SpriteSetTileNum(&sprite, FLOOD_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSpriteOnTop(&sprite);
}

/* Every ground frame (src/ground_main.c). */
void SkyFlood_Draw(void)
{
    s32 edge, x, y, water;

    if (sFloodTop == 0)
        return;
    CpuFastCopy(sFloodTiles, (void *)(OBJ_VRAM0 + FLOOD_TILE_NUM * 32), FLOOD_TILES * 32);
    if (sFloodX > -(FLOOD_EDGE_W << 8))
        sFloodX -= FLOOD_SPEED;
    edge = sFloodX >> 8;
    water = edge + FLOOD_EDGE_W / 2;   /* the water starts under the foam */
    /* the crest (64x16: shape 1 wide, size 2) and the water (64x64): EoS's
     * band slides in as one picture, its streaks with it */
    for (x = water; x < DISPLAY_WIDTH; x += 64) {
        Add(FLOOD_CREST_TILE, 1, 2, x, sFloodTop);
        for (y = sFloodTop + 16; y < DISPLAY_HEIGHT; y += 64)
            Add(FLOOD_WATER_TILE, 0, 3, x, y);
    }
    /* the leading edge (32x64: shape 2 tall, size 3), down to the bottom;
     * added last, so in front of the water (AddSpriteOnTop) */
    for (y = sFloodTop; y < DISPLAY_HEIGHT; y += 64)
        Add(FLOOD_EDGE_TILE, 2, 3, edge, y);
}

#endif /* SKY_STORY */
