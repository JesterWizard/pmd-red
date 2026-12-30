/*
 * Explorers of Sky demake: the CG Gallery (top menu > Other).
 *
 * Lists the story's CGs (events/sky/cutaways.cfg, their `gallery` names, in
 * the file's order) and shows the chosen one where the top menu's background
 * picture is: the CGs and the title backgrounds are the same kind of 8bpp
 * BG3 art (src/fullscreen_art.c). The menu's own background is put back on
 * the way out (MainLoops_SkyReloadTitleBg).
 *
 *   list:    A: view   Left/Right: page   B: exit
 *   viewing: Left/Right or L/R: the previous / next CG   A or B: back to the list
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "bg_control.h"
#include "bg_palette_buffer.h"
#include "constants/input.h"
#include "constants/main_menu.h"
#include "cpu.h"
#include "decompress_at.h"
#include "graphics_memory.h"
#include "input.h"
#include "main_loops.h"
#include "memory.h"
#include "menu_input.h"
#include "music_util.h"
#include "sky_cg_gallery.h"
#include "sky_story.h"
#include "string_format.h"
#include "structs/rgb.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"

#define SKY_CG_GALLERY
#include <sky_cg_config.h>

#define GALLERY_PER_PAGE 6
#define GALLERY_LABEL_LEN 40
#define ART_8BPP_TILE_BASE 128
#define FADE_MAX 32   /* as the title's own fade (main_loops.c) */
#define FADE_STEP 4

enum {
    GALLERY_LIST,
    GALLERY_FADE_OUT,     /* the picture on show fades to black */
    GALLERY_FADE_IN,      /* sNext's picture comes up */
    GALLERY_VIEW,
    GALLERY_EXIT_OUT,     /* B: to black, the menu's background back */
    GALLERY_EXIT_IN,
};

struct SkyCgGallery
{
    u8 state;
    s8 brightness;
    s8 shown;      /* the gallery entry whose CG is on the screen, -1 = the menu's background
                    * (byte 2: the regression's drivers.cg_gallery reads it) */
    s8 next;       /* the entry GALLERY_FADE_IN shows */
    MenuWindow menu;
    u8 labels[GALLERY_PER_PAGE][GALLERY_LABEL_LEN];
    u8 pageLabel[16];
};

static EWRAM_INIT struct SkyCgGallery *sGallery = {NULL};

static const WindowTemplate sGalleryDummyWindow = {
    0, 3, 0, 0, 0, 0, 0, 0, NULL
};

/* As the Sky Jukebox's: small enough to stay under the 8bpp art's tiles. */
static const WindowTemplate sGalleryListWindow = {
    0, 3, 2, 2, 24, 11, 11, 0, NULL
};

static const WindowTemplate sGalleryHelpWindow = {
    0, 3, 2, 15, 24, 3, 3, 0, NULL
};

static const RGB_Struct *ShownPalette(void)
{
    if (sGallery->shown < 0)
        return MainLoops_SkyTitlePalette();
    return (const RGB_Struct *)gSkyCutaways[sSkyCgGallery[sGallery->shown].cg].pal;
}

static void SetBrightness(s32 b)
{
    const RGB_Struct *pal = ShownPalette();
    s32 i;

    sGallery->brightness = b;
    for (i = 0; i < 240; i++)
        SetBGPaletteBufferColorRGB(i, &pal[i], b, NULL);
}

/* The CG's tiles and map where the title background's are (main_loops.c,
 * LoadTitleScreen); the palette is black while they change. */
static void LoadCg(s32 entry)
{
    const u8 *at = gSkyCutaways[sSkyCgGallery[entry].cg].at4px;
    u32 outLen, decompSize, tileBytes;
    u8 *buf;
    u16 *tilemap;
    s32 i, j;

    /* "RAW8": 30x20 tiles straight from ROM (src/fullscreen_art.c) */
    if (at[0] == 'R' && at[1] == 'A' && at[2] == 'W' && at[3] == '8') {
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 32; j++) {
                gBgTilemaps[2][i][j] = 0;
                gBgTilemaps[3][i][j] = (i < 20 && j < 30) ? ART_8BPP_TILE_BASE + i * 30 + j : 0;
            }
        }
        SetTitleBg8bpp(TRUE);
        ScheduleBgTilemapCopy(2);
        ScheduleBgTilemapCopy(3);
        CpuCopy((u32 *)(VRAM + 0x6000), at + 4, 600 * 64);
        sGallery->shown = entry;
        return;
    }
    outLen = (at[4] == 'N') ? (at[5] | (at[6] << 8)) : (at[0x10] | (at[0x11] << 8));
    buf = MemoryAlloc((outLen + 3) & ~3, MEMALLOC_GROUP_0);
    decompSize = DecompressAT(buf, 0, at);
    tilemap = (u16 *)buf;

    if (decompSize < 0x1000)
        decompSize = 0x1000;
    tileBytes = decompSize - 0x1000;
    if (tileBytes > TITLE_BG_8BPP_MAX_TILES * 64)
        tileBytes = TITLE_BG_8BPP_MAX_TILES * 64;
    tileBytes = (tileBytes + 3) & ~3;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            u16 e = tilemap[i * 32 + j + (32 * 32)];

            gBgTilemaps[2][i][j] = 0;
            gBgTilemaps[3][i][j] = (e & ~0x3FF) | ((e & 0x3FF) + ART_8BPP_TILE_BASE);
        }
    }
    SetTitleBg8bpp(TRUE);
    ScheduleBgTilemapCopy(2);
    ScheduleBgTilemapCopy(3);
    CpuCopy((u32 *)(VRAM + 0x6000), buf + 0x1000, tileBytes);
    MemoryFree(buf);
    sGallery->shown = entry;
}

static void DrawList(void)
{
    s32 i;
    s32 first = sGallery->menu.input.currPage * sGallery->menu.input.entriesPerPage;

    UPDATE_MENU_WINDOW_HEIGHT(sGallery->menu);
    sGallery->menu.input.firstEntryY = DEFAULT_MENU_ENTRY_HEIGHT;
    sGallery->menu.input.leftRightArrowsPos.y = (sGallery->menu.windows.id[0].pos.y + 1) * 8 - 2 + 8;
    CallPrepareTextbox_8008C54(0);
    sub_80073B8(0);
    PrintFormattedStringOnWindow(8, 0, _("{COLOR YELLOW}CG Gallery{RESET}"), 0, 0);
    for (i = 0; i < sGallery->menu.input.currPageEntries; i++) {
        s32 entry = first + i;

        sprintfStatic(sGallery->labels[i], _("%02d: %s"), entry + 1, sSkyCgGallery[entry].name);
        PrintFormattedStringOnWindow(8, GetMenuEntryYCoord(&sGallery->menu.input, i), sGallery->labels[i], 0, 0);
    }
    sprintfStatic(sGallery->pageLabel, _("%d/%d"), sGallery->menu.input.currPage + 1, sGallery->menu.input.pagesCount);
    PrintFormattedStringOnWindow(sGallery->menu.windows.id[0].width * 8 - GetStringLineWidth(sGallery->pageLabel) - 4,
                                 0, sGallery->pageLabel, 0, 0);
    sub_80073E0(0);
}

static void DrawHelp(void)
{
    CallPrepareTextbox_8008C54(1);
    sub_80073B8(1);
    PrintFormattedStringOnWindow(4, 0, _("Viewing, Left/Right turns to the next."), 1, 0);
    PrintFormattedStringOnWindow(4, 12, _("{COLOR CYAN}A{RESET}: View  {COLOR CYAN}B{RESET}: Exit"), 1, 0);
    sub_80073E0(1);
}

/* The windows first: the menu's page arrows go by its window's place. */
static void ShowMenuWindows(s32 entry)
{
    ResetUnusedInputStruct();
    ShowWindows(&sGallery->menu.windows, TRUE, TRUE);
    if (entry < 0)
        CreateMenuOnWindow(&sGallery->menu.input, SKY_CG_GALLERY_COUNT, GALLERY_PER_PAGE, 0);
    else
        MoveMenuToEntryId(&sGallery->menu.input, entry);
    DrawList();
    DrawHelp();
    AddMenuCursorSprite(&sGallery->menu.input);
}

void CreateSkyCgGalleryMenu(void)
{
    s32 i;

    if (sGallery == NULL) {
        sGallery = MemoryAlloc(sizeof(struct SkyCgGallery), MEMALLOC_GROUP_8);
        MemoryFill8(sGallery, 0, sizeof(struct SkyCgGallery));
        sGallery->shown = -1;
        sGallery->brightness = FADE_MAX;
    }
    sGallery->state = GALLERY_LIST;
    sGallery->menu.menuWinId = 0;
    sGallery->menu.menuWindow = &sGallery->menu.windows.id[0];
    for (i = 0; i < MAX_WINDOWS; i++)
        sGallery->menu.windows.id[i] = sGalleryDummyWindow;
    sGallery->menu.windows.id[0] = sGalleryListWindow;
    sGallery->menu.windows.id[1] = sGalleryHelpWindow;
    ShowMenuWindows(-1);
}

void CleanSkyCgGalleryMenu(void)
{
    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    if (sGallery != NULL) {
        MemoryFree(sGallery);
        sGallery = NULL;
    }
}

/* One fade step towards `target`; TRUE once there. */
static bool8 FadeStep(s32 target)
{
    s32 b = sGallery->brightness;

    if (b < target)
        b = (b + FADE_STEP > target) ? target : b + FADE_STEP;
    else if (b > target)
        b = (b - FADE_STEP < target) ? target : b - FADE_STEP;
    SetBrightness(b);
    return b == target;
}

static void Turn(s32 delta)
{
    sGallery->next = (sGallery->shown + delta + SKY_CG_GALLERY_COUNT) % SKY_CG_GALLERY_COUNT;
    PlayMenuSoundEffect(MENU_SFX_NAVIGATE);
    sGallery->state = GALLERY_FADE_OUT;
}

u32 UpdateSkyCgGalleryMenu(void)
{
    u16 pressed;

    switch (sGallery->state) {
        case GALLERY_LIST:
            switch (GetKeyPress(&sGallery->menu.input)) {
                case INPUT_B_BUTTON:
                    PlayMenuSoundEffect(MENU_SFX_BACK);
                    if (sGallery->shown < 0)
                        return MENU_MAIN_SCREEN;
                    /* a CG is behind the list: the menu's background back first */
                    sGallery->state = GALLERY_EXIT_OUT;
                    break;
                case INPUT_A_BUTTON:
                    PlayMenuSoundEffect(MENU_SFX_ACCEPT);
                    sGallery->next = GET_CURRENT_MENU_ENTRY(sGallery->menu.input);
                    sGallery->state = GALLERY_FADE_OUT;
                    break;
                default:
                    if (MenuCursorUpdate(&sGallery->menu.input, TRUE))
                        DrawList();
                    break;
            }
            if (sGallery->state == GALLERY_LIST)
                AddMenuCursorSprite(&sGallery->menu.input);
            break;
        case GALLERY_FADE_OUT:
            if (FadeStep(0)) {
                ResetUnusedInputStruct();
                ShowWindows(NULL, TRUE, TRUE);
                LoadCg(sGallery->next);
                sGallery->state = GALLERY_FADE_IN;
            }
            break;
        case GALLERY_FADE_IN:
            if (FadeStep(FADE_MAX))
                sGallery->state = GALLERY_VIEW;
            break;
        case GALLERY_VIEW:
            pressed = gRealInputs.pressed;
            if (pressed & (A_BUTTON | B_BUTTON)) {
                PlayMenuSoundEffect(MENU_SFX_BACK);
                ShowMenuWindows(sGallery->shown);
                sGallery->state = GALLERY_LIST;
            }
            else if (pressed & (DPAD_LEFT | L_BUTTON))
                Turn(-1);
            else if (pressed & (DPAD_RIGHT | R_BUTTON))
                Turn(1);
            break;
        case GALLERY_EXIT_OUT:
            if (FadeStep(0)) {
                MainLoops_SkyReloadTitleBg();
                sGallery->shown = -1;
                sGallery->brightness = 0;
                ShowMenuWindows(GET_CURRENT_MENU_ENTRY(sGallery->menu.input));
                sGallery->state = GALLERY_EXIT_IN;
            }
            break;
        case GALLERY_EXIT_IN:
            if (FadeStep(FADE_MAX))
                return MENU_MAIN_SCREEN;
            break;
    }
    return MENU_NO_SCREEN_CHANGE;
}

#endif /* SKY_STORY */
