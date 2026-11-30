/*
 * Explorers of Sky demake: EoS's world map marks (m05a0202, m05a0203,
 * m05a0604: worldmap_SetMark / SetArrow / DeleteArrow) on MAP_SKY_WORLD_MAP.
 *
 * Measured in melonDS (chapter 5's briefing): the mark is a yellow dot
 * centred on the place (Treasure Town (211, 179) on S01P01A's level-1 panel,
 * the waterfall (251, 155)); the arrow, pointing down-left, has its 16x16 box
 * 4 px right of the mark's centre and 18 px up; EoS's camera centres 11 px
 * above the mark (worldmap_SetCamera / MoveCamera, translated as
 * SKY_CAMERA_SET / SKY_CAMERA_MOVE by tools/event_editor/eos_import.py).
 * The pictures are EoS's own, cut from a frame by
 * tools/make_sky_world_map_marks.py (graphics/custom/sky_world_map/marks.png).
 *
 * Scripts: SKY_WORLD_MARK(what, x, y): 1 the mark at map pixel (x, y),
 * 2 the arrow at the place (x, y), 3 the arrow off, 0 everything off. The
 * marks show only on MAP_SKY_WORLD_MAP and go off when another map loads.
 * VRAM: OBJ tiles 0x380-0x387, re-uploaded every frame; palette: OBJ bank 14,
 * kept and put back.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "code_809D148.h"
#include "cpu.h"
#include "palette_fade_util.h"
#include "sky_story.h"
#include "sprite.h"
#include "constants/ground_map.h"
#include "structs/rgb.h"
#include "structs/sprite_oam.h"
#include "structs/str_ground_script.h"

#define MARK_TILE_NUM 0x380
#define MARK_TILE 0
#define ARROW_TILE 4
#define MARK_TILES 8
#define MARK_OBJ_PAL 14
#define MARK_PAL_BASE ((16 + MARK_OBJ_PAL) * 16)

extern GroundMapAction *gGroundMapAction;

static const u8 sMarkTiles[] = INCBIN_U8("graphics/custom/sky_world_map/marks.4bpp");
static const u16 sMarkPal[] = INCBIN_U16("graphics/custom/sky_world_map/marks.gbapal");

static EWRAM_INIT bool8 sMarkOn = FALSE;
static EWRAM_INIT bool8 sArrowOn = FALSE;
static EWRAM_INIT PixelPos sMark = {0};
static EWRAM_INIT PixelPos sArrow = {0};
static EWRAM_INIT bool8 sPalSaved = FALSE;
static EWRAM_DATA RGB_Array sSavedPal[16] = {0};

static void SetPal(void)
{
    s32 i;

    if (sPalSaved)
        return;
    for (i = 0; i < 16; i++)
        sSavedPal[i] = SkyPaletteFade_GetColor(MARK_PAL_BASE + i);
    sPalSaved = TRUE;
    for (i = 0; i < 16; i++) {
        u16 c = sMarkPal[i];
        RGB_Array rgb = { .c = { (c & 0x1F) << 3, ((c >> 5) & 0x1F) << 3, ((c >> 10) & 0x1F) << 3, 0 } };

        sub_8003810(MARK_PAL_BASE + i, rgb);
    }
}

void SkyWorldMap_Stop(void)
{
    s32 i;

    if (sPalSaved) {
        for (i = 0; i < 16; i++)
            sub_8003810(MARK_PAL_BASE + i, sSavedPal[i]);
        sPalSaved = FALSE;
    }
    sMarkOn = FALSE;
    sArrowOn = FALSE;
}

void SkyWorldMap_Mark(s32 what, s32 x, s32 y)
{
    switch (what) {
    case 1:
        sMark.x = x;
        sMark.y = y;
        sMarkOn = TRUE;
        SetPal();
        break;
    case 2:
        sArrow.x = x;
        sArrow.y = y;
        sArrowOn = TRUE;
        SetPal();
        break;
    case 3:
        sArrowOn = FALSE;
        break;
    default:
        SkyWorldMap_Stop();
        break;
    }
}

static void Add(u16 tile, s32 x, s32 y)
{
    SpriteOAM sprite;

    if (x <= -16 || x >= DISPLAY_WIDTH || y <= -16 || y >= DISPLAY_HEIGHT)
        return;
    sprite.attrib1 = 0;
    sprite.attrib2 = 0;
    sprite.attrib3 = 0;
    sprite.unk6 = 0;
    SpriteSetShape(&sprite, 0);
    SpriteSetSize(&sprite, 1);  /* 16x16 */
    SpriteSetPalNum(&sprite, MARK_OBJ_PAL);
    SpriteSetPriority(&sprite, 2);
    SpriteSetTileNum(&sprite, MARK_TILE_NUM + tile);
    SpriteSetX(&sprite, x & 0x1FF);
    SpriteSetY(&sprite, y & 0xFF);
    AddSprite(&sprite, 0, NULL, NULL);
}

/* Every ground frame (src/ground_main.c). */
void SkyWorldMap_Draw(void)
{
    PixelPos cam;

    if (!sMarkOn && !sArrowOn)
        return;
    if (gGroundMapAction == NULL || gGroundMapAction->groundMapId != MAP_SKY_WORLD_MAP) {
        SkyWorldMap_Stop();
        return;
    }
    if (!sub_809D248(&cam))
        return;
    CpuFastCopy(sMarkTiles, (void *)(OBJ_VRAM0 + MARK_TILE_NUM * 32), MARK_TILES * 32);
    if (sArrowOn)
        Add(ARROW_TILE, sArrow.x + 4 - cam.x, sArrow.y - 18 - cam.y);
    if (sMarkOn)
        Add(MARK_TILE, sMark.x - 8 - cam.x, sMark.y - 8 - cam.y);
}

#endif /* SKY_STORY */
