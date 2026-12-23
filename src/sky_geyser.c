/*
 * Explorers of Sky demake: the geyser that throws the team out of Waterfall
 * Cave (EoS m05a0602, supervision2_SpecialActing(8)).
 *
 * EoS draws the team on a cap of foam on top of a column of water, rising up
 * its two screens above the geyser object. The GBA draws the cap and the
 * column here, as OBJs under the hero: the actors themselves are moved by the
 * scene (events/sky/scenes/sky_d04p01_scenes.scene, group 19) and the cap
 * follows the hero's feet. Pictures cut from EoS's frames
 * (tools/make_sky_geyser_fx.py, graphics/custom/sky_geyser/geyser.png).
 *
 * Scripts: SKY_GEYSER(SKY_GEYSER_RIDE) in the hero's script starts it under
 * that actor; SKY_GEYSER_LET_GO leaves the team in the air while the cap
 * sinks; SKY_GEYSER_OFF removes it. The ground mode's end removes it too.
 * VRAM: OBJ tiles 0x380-0x3BF (the flood's range: never both), re-uploaded
 * every frame; palette: OBJ bank 14, kept and put back. Sorted in the actors'
 * depth bucket 0: behind every actor and the geyser object's splash.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "ground_lives.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_position.h"

#define GEYSER_TILE_NUM 0x380
#define GEYSER_CAP_TILE 0
#define GEYSER_COLUMN_TILE 32
#define GEYSER_TILES 64
#define GEYSER_OBJ_PAL 14
#define GEYSER_PAL_BASE ((16 + GEYSER_OBJ_PAL) * 16)
#define GEYSER_X 156          /* the column's middle, map px (the object's x) */
#define GEYSER_FEET 10        /* the hero's feet below the cap's top */
#define GEYSER_COLUMN_TOP 26  /* the column's top below the cap's top */

static const u8 sGeyserTiles[] = INCBIN_U8("graphics/custom/sky_geyser/geyser.4bpp");
static const u16 sGeyserPal[] = INCBIN_U16("graphics/custom/sky_geyser/geyser.gbapal");

static EWRAM_INIT u8 sGeyserMode = SKY_GEYSER_OFF;
static EWRAM_INIT bool8 sGeyserPalSaved = FALSE;
static EWRAM_INIT s16 sGeyserLiveId = 0;
static EWRAM_INIT s16 sGeyserY = 0;          /* the cap's top, map px */
static EWRAM_DATA RGB_Array sSavedPal[16] = {0};

void SkyGeyser_Stop(void)
{
    s32 i;

    if (sGeyserPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(GEYSER_PAL_BASE + i, sSavedPal[i]);
        sGeyserPalSaved = FALSE;
    }
    sGeyserMode = SKY_GEYSER_OFF;
}

void SkyGeyser_Set(s32 liveId, s32 mode)
{
    s32 i;

    if (mode == SKY_GEYSER_LET_GO) {
        if (sGeyserMode == SKY_GEYSER_RIDE)
            sGeyserMode = SKY_GEYSER_LET_GO;
        return;
    }
    SkyGeyser_Stop();
    if (mode != SKY_GEYSER_RIDE)
        return;
    sGeyserMode = mode;
    sGeyserLiveId = liveId;
    for (i = 0; i < 16; i++) {
        u16 c = sGeyserPal[i];
        RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

        sSavedPal[i] = SkyPaletteFade_GetColor(GEYSER_PAL_BASE + i);
        sub_8003810(GEYSER_PAL_BASE + i, rgb);
    }
    sGeyserPalSaved = TRUE;
}

static void Add(u16 tile, s32 shape, s32 size, s32 x, s32 y, bool32 hflip)
{
    SpriteOAM sprite;

    if (x >= DISPLAY_WIDTH || x <= -64 || y >= DISPLAY_HEIGHT || y <= -64)
        return;
    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, shape);
    SpriteSetSize(&sprite, size);
    if (hflip)
        SpriteSetMatrixNum(&sprite, 1 << SPRITEOAM_SHIFT_H_FLIP_MATRIXNUM);
    SpriteSetPalNum(&sprite, GEYSER_OBJ_PAL);
    SpriteSetPriority(&sprite, 2);  /* the actors': under the text box */
    SpriteSetTileNum(&sprite, GEYSER_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, 0, NULL, NULL);
}

/* Every ground frame, while the actors' depth buckets are still there
 * (src/ground_sprite.c). */
void SkyGeyser_Draw(void)
{
    PixelPos cam, pos;
    s32 x, y, top;

    if (sGeyserMode == SKY_GEYSER_OFF || !sub_809D248(&cam))
        return;
    if (sGeyserMode == SKY_GEYSER_RIDE) {
        if (sub_80A882C(sGeyserLiveId) == NULL) {
            SkyGeyser_Stop();
            return;
        }
        sub_80A8FD8(sGeyserLiveId, &pos);
        sGeyserY = pos.y / 256 - GEYSER_FEET;
    }
    else if (sGeyserY < cam.y + DISPLAY_HEIGHT) {
        sGeyserY += 1;
    }
    CpuFastCopy(sGeyserTiles, (void *)(OBJ_VRAM0 + GEYSER_TILE_NUM * 32), GEYSER_TILES * 32);
    x = GEYSER_X - cam.x;
    top = sGeyserY - cam.y;
    /* the cap first: in a bucket a later sprite is further back */
    Add(GEYSER_CAP_TILE, 1, 3, x, top, FALSE);        /* 64x32 */
    Add(GEYSER_CAP_TILE, 1, 3, x - 64, top, TRUE);
    for (y = top + GEYSER_COLUMN_TOP; y < DISPLAY_HEIGHT; y += 64)
        Add(GEYSER_COLUMN_TILE, 2, 3, x - 16, y, FALSE);   /* 32x64 */
}

#endif /* SKY_STORY */
