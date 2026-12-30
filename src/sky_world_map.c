/*
 * Explorers of Sky demake: EoS's world map marks (m05a0202, m05a0203,
 * m05a0604: worldmap_SetMark / SetArrow / DeleteArrow) on the world map.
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
 * marks show only on the world map's panels and go off when another map loads.
 * SKY_CLOUDS_PART(level) (EoS worldmap_ChangeLevel): the cloud cells that
 * change on the way to `level` dissolve in an ordered dither. The clouds are
 * BG2 (EoS's upper layer), so OBJ-window blocks over those cells
 * (data/sky_cloud_dissolve.h, tools/make_sky_cloud_dissolve.py) hide them
 * pixel by pixel down to the land; once SKY_CHANGE_GROUND has shown the next
 * panel, the dither runs back and the new cloud edges form.
 *
 * VRAM: the dissolve's OBJ tiles 0x380-0x3BF (the marks are off by then).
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
static EWRAM_INIT u8 sMarkBlink = 0;   /* frames into the blink; 0: steady */
static EWRAM_INIT PixelPos sMark = {0};
static EWRAM_INIT PixelPos sArrow = {0};
static EWRAM_INIT bool8 sPalSaved = FALSE;
static EWRAM_DATA RGB_Array sSavedPal[16] = {0};

/* Every panel of EoS's S01P01A: the levels' clouds differ, the places don't. */
static bool8 IsWorldMap(s32 mapId)
{
    switch (mapId) {
    case MAP_SKY_WORLD_MAP:
    case MAP_SKY_WORLD_MAP_CH7:
    case MAP_SKY_WORLD_MAP_2:
    case MAP_SKY_WORLD_MAP_3:
    case MAP_SKY_WORLD_MAP_4:
    case MAP_SKY_WORLD_MAP_5:
    case MAP_SKY_WORLD_MAP_6:
    case MAP_SKY_WORLD_MAP_7:
    case MAP_SKY_WORLD_MAP_8:
    case MAP_SKY_WORLD_MAP_CH9:
    case MAP_SKY_WORLD_MAP_CH11:
        return TRUE;
    default:
        return FALSE;
    }
}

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

struct SkyCloudBlock {
    u8 x, y, size; /* map tiles; OBJ size 0-3 */
};

#include "data/sky_cloud_dissolve.h"

#define CLOUD_TILES 64
#define CLOUD_FRAMES 40
#define CLOUD_LEVELS 64

enum { CLOUD_OFF, CLOUD_PART, CLOUD_FORM };

EWRAM_INIT bool8 gSkyCloudWindow = FALSE;
static EWRAM_INIT u8 sCloudPhase = CLOUD_OFF;
static EWRAM_INIT u8 sCloudLevel = 0;
static EWRAM_INIT u8 sCloudTimer = 0;
static EWRAM_INIT s16 sCloudFrom = 0;

static void CloudsStop(void)
{
    sCloudPhase = CLOUD_OFF;
    gSkyCloudWindow = FALSE;
}

void SkyWorldMap_PartClouds(s32 level)
{
    if (level < 2 || (level > 4 && level != 7) || gGroundMapAction == NULL)
        return;
    sCloudPhase = CLOUD_PART;
    sCloudLevel = level;
    sCloudTimer = 0;
    sCloudFrom = gGroundMapAction->groundMapId;
}

bool8 SkyWorldMap_IsParting(void)
{
    return sCloudPhase == CLOUD_PART;
}

/* The window's tiles: the pixels whose 8x8 Bayer rank is under `level`
 * (0-64). Every block is aligned to the tiles, so they all share them. */
static void CloudTiles(s32 level)
{
    u32 rows[8];
    vu32 *dst = (vu32 *)(OBJ_VRAM0 + MARK_TILE_NUM * 32);
    s32 x, y, i;

    for (y = 0; y < 8; y++) {
        rows[y] = 0;
        for (x = 0; x < 8; x++) {
            s32 a = x ^ y, rank = 0;

            for (i = 0; i < 3; i++)
                rank = rank * 4 + (((a >> i) & 1) << 1) + ((y >> i) & 1);
            if (rank < level)
                rows[y] |= 1 << (x * 4);
        }
    }
    for (i = 0; i < CLOUD_TILES * 8; i++)
        dst[i] = rows[i & 7];
}

static void CloudsDraw(void)
{
    const struct SkyCloudBlock *blocks;
    PixelPos cam;
    s32 i, count, level;

    if (sCloudPhase == CLOUD_OFF)
        return;
    if (gGroundMapAction == NULL) { /* the map went */
        CloudsStop();
        return;
    }
    if (sCloudPhase == CLOUD_PART && gGroundMapAction->groundMapId != sCloudFrom) {
        sCloudPhase = CLOUD_FORM;
        sCloudTimer = 0;
    }
    level = sCloudTimer * CLOUD_LEVELS / CLOUD_FRAMES;
    if (sCloudPhase == CLOUD_FORM) {
        level = CLOUD_LEVELS - level;
        if (level == 0) {
            CloudsStop();
            return;
        }
    }
    if (sCloudTimer < CLOUD_FRAMES)
        sCloudTimer++;
    if (!sub_809D248(&cam))
        return;

    switch (sCloudLevel) {
    case 2:
        blocks = sCloudBlocks2;
        count = ARRAY_COUNT(sCloudBlocks2);
        break;
    case 3:
        blocks = sCloudBlocks3;
        count = ARRAY_COUNT(sCloudBlocks3);
        break;
    default:
        blocks = sCloudBlocks4;
        count = ARRAY_COUNT(sCloudBlocks4);
        break;
    case 7:
        blocks = sCloudBlocks7;
        count = ARRAY_COUNT(sCloudBlocks7);
        break;
    }
    CloudTiles(level);
    gSkyCloudWindow = TRUE;
    for (i = 0; i < count; i++) {
        s32 x = blocks[i].x * 8 - cam.x;
        s32 y = blocks[i].y * 8 - cam.y;
        s32 px = 8 << blocks[i].size;
        SpriteOAM sprite;

        if (x <= -px || x >= DISPLAY_WIDTH || y <= -px || y >= DISPLAY_HEIGHT)
            continue;
        sprite.attrib1 = 0;
        sprite.attrib2 = 0;
        sprite.attrib3 = 0;
        sprite.unk6 = 0;
        SpriteSetObjMode(&sprite, 2); /* OBJ window */
        SpriteSetShape(&sprite, 0);
        SpriteSetSize(&sprite, blocks[i].size);
        SpriteSetTileNum(&sprite, MARK_TILE_NUM);
        SpriteSetX(&sprite, x & 0x1FF);
        SpriteSetY(&sprite, y & 0xFF);
        AddSprite(&sprite, 0, NULL, NULL);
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
        sMarkBlink = 0;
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
    case 4:     /* EoS worldmap_BlinkMark: the dot, on and off */
        sMark.x = x;
        sMark.y = y;
        sMarkOn = TRUE;
        sMarkBlink = 1;
        SetPal();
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

    CloudsDraw();
    if (!sMarkOn && !sArrowOn)
        return;
    if (gGroundMapAction == NULL || !IsWorldMap(gGroundMapAction->groundMapId)) {
        SkyWorldMap_Stop();
        return;
    }
    if (!sub_809D248(&cam))
        return;
    CpuFastCopy(sMarkTiles, (void *)(OBJ_VRAM0 + MARK_TILE_NUM * 32), MARK_TILES * 32);
    if (sArrowOn)
        Add(ARROW_TILE, sArrow.x + 4 - cam.x, sArrow.y - 18 - cam.y);
    if (sMarkBlink != 0)
        sMarkBlink = sMarkBlink % 32 + 1;
    if (sMarkOn && sMarkBlink <= 16)
        Add(MARK_TILE, sMark.x - 8 - cam.x, sMark.y - 8 - cam.y);
}

#endif /* SKY_STORY */
