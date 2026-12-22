#include "global.h"
#include "globaldata.h"
#include "constants/friend_area.h"
#include "constants/item.h"
#include "constants/input.h"
#include "code_800D090.h"
#include "custom_debug_menu.h"
#include "dungeon_range.h"
#include "friend_area.h"
#include "input.h"
#include "main_menu1.h"
#include "memory.h"
#include "menu_input.h"
#include "music_util.h"
#include "pokemon.h"
#include "run_dungeon.h"
#include "runtime.h"
#include "sprite.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"
#include "items.h"
#include "ui_style.h"

enum CustomDebugMenuAction
{
    CUSTOM_DEBUG_MENU_GIVE_MONEY,
    CUSTOM_DEBUG_MENU_FILL_BELLY,
    CUSTOM_DEBUG_MENU_UNLOCK_FRIEND_AREAS,
    CUSTOM_DEBUG_MENU_ACTION_COUNT,
#ifdef SKY_STORY
    CUSTOM_DEBUG_MENU_SKY_SCENES = 16,   /* opens the scene list (no state bit) */
#endif
};

#define CUSTOM_DEBUG_MENU_STATE_MASK ((1 << CUSTOM_DEBUG_MENU_ACTION_COUNT) - 1)

enum CustomDebugMenuOptionType
{
    CUSTOM_DEBUG_MENU_OPTION_ACTION,
    CUSTOM_DEBUG_MENU_OPTION_TOGGLE,
    CUSTOM_DEBUG_MENU_OPTION_EXP_MULTIPLIER,
    CUSTOM_DEBUG_MENU_OPTION_BANK_INTEREST,
    CUSTOM_DEBUG_MENU_OPTION_ONE_WAY,
    CUSTOM_DEBUG_MENU_OPTION_UI_STYLE,
};

enum CustomDebugMenuOptionFlags
{
    CUSTOM_DEBUG_MENU_OPTION_RESTART_REQUIRED = 1 << 0,
};

enum CustomDebugMenuOptionEffect
{
    CUSTOM_DEBUG_MENU_EFFECT_NONE,
    CUSTOM_DEBUG_MENU_EFFECT_INITIALIZE_FRIEND_AREAS,
    CUSTOM_DEBUG_MENU_EFFECT_APPLY_MAX_LEVEL_STATS,
};

struct CustomDebugMenuOption
{
    const u8 *label;
    const u8 *title;
    const u8 *description;
    u8 *value;
    u8 type;
    u8 flags;
    u8 effect;
    s32 action;
};

static EWRAM_INIT struct CustomDebugMenu *sCustomDebugMenu = {NULL};
static EWRAM_INIT u8 sCustomDebugMenuState = {0};

#include "sky_story.h"
#include "data/custom_debug_menu.h"

#ifdef SKY_STORY
/* The Scenes list (src/sky_debug_scene.c): the same menu, showing
 * gSkyDebugScenes and a Back entry. */
static EWRAM_INIT bool8 sSkySceneList = FALSE;
static void OpenSkySceneList(s32 restoreEntry);
#endif

static void DisplayCustomDebugMenu(void);
static void DisplayCustomDebugMenuInfo(void);
static void RecreateCustomDebugMenuList(void);
static u32 UpdateCustomDebugMenuInfo(void);
static void ExecuteCustomDebugMenuOption(s32 optionIndex);
static bool8 IsCustomDebugMenuOptionEnabled(const struct CustomDebugMenuOption *option);
static void BuildCustomDebugMenuLabel(u8 *buffer, s32 optionIndex);
static const u8 *GetCustomDebugMenuOptionTitle(const struct CustomDebugMenuOption *option);
static void FillLeaderBelly(void);
static void UnlockAllFriendAreas(void);
static EntityInfo *GetDebugLeaderInfo(void);

void CreateCustomDebugMenu(void)
{
    s32 i;

    if (sCustomDebugMenu == NULL) {
        sCustomDebugMenu = MemoryAlloc(sizeof(struct CustomDebugMenu), MEMALLOC_GROUP_8);
        MemoryFill8(sCustomDebugMenu, 0, sizeof(struct CustomDebugMenu));
    }

#ifdef SKY_STORY
    sSkySceneList = FALSE;
#endif
    sCustomDebugMenu->state = CUSTOM_DEBUG_MENU_UI_LIST;
    sCustomDebugMenu->menu.menuWinId = 0;
    sCustomDebugMenu->menu.menuWindow = &sCustomDebugMenu->menu.windows.id[0];
    for (i = 0; i < MAX_WINDOWS; i++)
        sCustomDebugMenu->menu.windows.id[i] = sCustomDebugMenuDummyWindow;
    sCustomDebugMenu->menu.windows.id[0] = sCustomDebugMenuWindow;

    ResetUnusedInputStruct();
    ShowWindows(&sCustomDebugMenu->menu.windows, TRUE, TRUE);
    CreateMenuOnWindow(&sCustomDebugMenu->menu.input,
                       ARRAY_COUNT(sCustomDebugMenuOptions) + 1,
                       CUSTOM_DEBUG_MENU_ENTRIES_PER_PAGE,
                       sCustomDebugMenu->menu.menuWinId);
    DisplayCustomDebugMenu();
    AddMenuCursorSprite(&sCustomDebugMenu->menu.input);
}

#ifdef SKY_STORY
static void OpenSkySceneList(s32 restoreEntry)
{
    s32 i;

    sSkySceneList = TRUE;
    sCustomDebugMenu->state = CUSTOM_DEBUG_MENU_UI_LIST;
    sCustomDebugMenu->menu.menuWinId = 0;
    sCustomDebugMenu->menu.menuWindow = &sCustomDebugMenu->menu.windows.id[0];
    for (i = 0; i < MAX_WINDOWS; i++)
        sCustomDebugMenu->menu.windows.id[i] = sCustomDebugMenuDummyWindow;
    sCustomDebugMenu->menu.windows.id[0] = sSkySceneListWindow;

    ResetUnusedInputStruct();
    ShowWindows(&sCustomDebugMenu->menu.windows, TRUE, TRUE);
    CreateMenuOnWindow(&sCustomDebugMenu->menu.input,
                       gSkyDebugSceneCount + 1,
                       CUSTOM_DEBUG_MENU_ENTRIES_PER_PAGE,
                       sCustomDebugMenu->menu.menuWinId);
    MoveMenuToEntryId(&sCustomDebugMenu->menu.input, restoreEntry);
    DisplayCustomDebugMenu();
    AddMenuCursorSprite(&sCustomDebugMenu->menu.input);
}

/* the main list again, its cursor on Scenes */
static void CloseSkySceneList(void)
{
    s32 i;

    sSkySceneList = FALSE;
    for (i = 0; i < (s32)ARRAY_COUNT(sCustomDebugMenuOptions); i++) {
        if (sCustomDebugMenuOptions[i].action == CUSTOM_DEBUG_MENU_SKY_SCENES
            && sCustomDebugMenuOptions[i].type == CUSTOM_DEBUG_MENU_OPTION_ACTION)
            break;
    }
    sCustomDebugMenu->infoOptionIndex = i;
    RecreateCustomDebugMenuList();
}

static u32 UpdateSkySceneList(void)
{
    s32 input = GetKeyPress(&sCustomDebugMenu->menu.input);
    s32 index = GET_CURRENT_MENU_ENTRY(sCustomDebugMenu->menu.input);

    switch (input) {
        case INPUT_B_BUTTON:
            PlayMenuSoundEffect(MENU_SFX_BACK);
            CloseSkySceneList();
            return 0;
        case INPUT_A_BUTTON:
            if (index >= gSkyDebugSceneCount) {
                PlayMenuSoundEffect(MENU_SFX_BACK);
                CloseSkySceneList();
                return 0;
            }
            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            SkyDebugScene_Request(index);   /* starts once the menu has closed */
            sSkySceneList = FALSE;
            return 3;
        case INPUT_R_BUTTON:
            if (index >= gSkyDebugSceneCount) {
                PlayMenuSoundEffect(MENU_SFX_FAIL);
                return 0;
            }
            PlayMenuSoundEffect(MENU_SFX_INFO);
            sCustomDebugMenu->infoOptionIndex = index;
            sCustomDebugMenu->state = CUSTOM_DEBUG_MENU_UI_INFO;
            DisplayCustomDebugMenuInfo();
            return 0;
        default:
            if (MenuCursorUpdate(&sCustomDebugMenu->menu.input, TRUE))
                DisplayCustomDebugMenu();
            return 0;
    }
}
#endif

void DeleteCustomDebugMenu(void)
{
    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    if (sCustomDebugMenu != NULL) {
        MemoryFree(sCustomDebugMenu);
        sCustomDebugMenu = NULL;
    }
}

u32 UpdateCustomDebugMenu(void)
{
    s32 input;
    s32 optionIndex;

    if (sCustomDebugMenu->state == CUSTOM_DEBUG_MENU_UI_INFO)
        return UpdateCustomDebugMenuInfo();
#ifdef SKY_STORY
    if (sSkySceneList)
        return UpdateSkySceneList();
#endif

    input = GetKeyPress(&sCustomDebugMenu->menu.input);
    switch (input) {
        case INPUT_B_BUTTON:
            PlayMenuSoundEffect(MENU_SFX_BACK);
            return 3;
        case INPUT_A_BUTTON:
            optionIndex = GET_CURRENT_MENU_ENTRY(sCustomDebugMenu->menu.input);
            if (optionIndex == ARRAY_COUNT(sCustomDebugMenuOptions)) {
                PlayMenuSoundEffect(MENU_SFX_BACK);
                return 3;
            }
            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            ExecuteCustomDebugMenuOption(optionIndex);
            DisplayCustomDebugMenu();
            return 0;
        case INPUT_R_BUTTON:
            optionIndex = GET_CURRENT_MENU_ENTRY(sCustomDebugMenu->menu.input);
            if (optionIndex == ARRAY_COUNT(sCustomDebugMenuOptions)) {
                PlayMenuSoundEffect(MENU_SFX_FAIL);
                return 0;
            }
            PlayMenuSoundEffect(MENU_SFX_INFO);
            sCustomDebugMenu->infoOptionIndex = optionIndex;
            sCustomDebugMenu->state = CUSTOM_DEBUG_MENU_UI_INFO;
            DisplayCustomDebugMenuInfo();
            return 0;
        default:
            if (MenuCursorUpdate(&sCustomDebugMenu->menu.input, TRUE))
                DisplayCustomDebugMenu();
            return 0;
    }
}

static u32 UpdateCustomDebugMenuInfo(void)
{
    switch (sub_8012A64(&sCustomDebugMenu->touchScreen, 0)) {
        case 1:
            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            RecreateCustomDebugMenuList();
            return 0;
        case 2:
            PlayMenuSoundEffect(MENU_SFX_BACK);
            RecreateCustomDebugMenuList();
            return 0;
        default:
            return 0;
    }
}

static void RecreateCustomDebugMenuList(void)
{
    s32 i;
    s32 restoreEntry = sCustomDebugMenu->infoOptionIndex;

#ifdef SKY_STORY
    if (sSkySceneList) {
        OpenSkySceneList(restoreEntry);
        return;
    }
#endif
    sCustomDebugMenu->state = CUSTOM_DEBUG_MENU_UI_LIST;
    sCustomDebugMenu->menu.menuWinId = 0;
    sCustomDebugMenu->menu.menuWindow = &sCustomDebugMenu->menu.windows.id[0];
    for (i = 0; i < MAX_WINDOWS; i++)
        sCustomDebugMenu->menu.windows.id[i] = sCustomDebugMenuDummyWindow;
    sCustomDebugMenu->menu.windows.id[0] = sCustomDebugMenuWindow;

    ResetUnusedInputStruct();
    ShowWindows(&sCustomDebugMenu->menu.windows, TRUE, TRUE);
    CreateMenuOnWindow(&sCustomDebugMenu->menu.input,
                       ARRAY_COUNT(sCustomDebugMenuOptions) + 1,
                       CUSTOM_DEBUG_MENU_ENTRIES_PER_PAGE,
                       sCustomDebugMenu->menu.menuWinId);
    MoveMenuToEntryId(&sCustomDebugMenu->menu.input, restoreEntry);
    DisplayCustomDebugMenu();
    AddMenuCursorSprite(&sCustomDebugMenu->menu.input);
}

static void DisplayCustomDebugMenuInfo(void)
{
    const struct CustomDebugMenuOption *option =
        &sCustomDebugMenuOptions[sCustomDebugMenu->infoOptionIndex];
    const u8 *title = GetCustomDebugMenuOptionTitle(option);
#ifdef SKY_STORY
    const u8 *description = option->description;

    if (sSkySceneList) {
        title = _("Scene");
        description = gSkyDebugScenes[sCustomDebugMenu->infoOptionIndex].info;
    }
#endif
    ResetSprites(TRUE);
    ResetTouchScreenMenuInput(&sCustomDebugMenu->touchScreen);
    sub_80140B4(&sCustomDebugMenu->infoWindows);
    sCustomDebugMenu->infoHeader.count = 1;
    sCustomDebugMenu->infoHeader.currId = 0;
    sCustomDebugMenu->infoHeader.width = 16;
    sCustomDebugMenu->infoHeader.f3 = 0;
    sCustomDebugMenu->infoWindows.id[0].header = &sCustomDebugMenu->infoHeader;

    ResetUnusedInputStruct();
    ShowWindows(&sCustomDebugMenu->infoWindows, TRUE, TRUE);

    CallPrepareTextbox_8008C54(0);
    sub_80073B8(0);
    PrintStringOnWindow(16, 0, title, 0, 0);
#ifdef SKY_STORY
    PrintStringOnWindow(8, 16, description, 0, 0);
#else
    PrintStringOnWindow(8, 16, option->description, 0, 0);
#endif
    sub_80073E0(0);
}

static void DisplayCustomDebugMenu(void)
{
    s32 i;
    s32 optionIndex;
    s32 firstOption = sCustomDebugMenu->menu.input.currPage
        * sCustomDebugMenu->menu.input.entriesPerPage;

    UPDATE_MENU_WINDOW_HEIGHT(sCustomDebugMenu->menu);
    sCustomDebugMenu->menu.input.firstEntryY = DEFAULT_MENU_ENTRY_HEIGHT;
    sCustomDebugMenu->menu.input.leftRightArrowsPos.y =
        (sCustomDebugMenu->menu.windows.id[sCustomDebugMenu->menu.menuWinId].pos.y + 1) * 8 - 2 + 8;
    CallPrepareTextbox_8008C54(sCustomDebugMenu->menu.menuWinId);
    sub_80073B8(sCustomDebugMenu->menu.menuWinId);

    for (i = 0; i < sCustomDebugMenu->menu.input.currPageEntries; i++) {
        optionIndex = firstOption + i;
        BuildCustomDebugMenuLabel(sCustomDebugMenu->labels[i], optionIndex);
        PrintFormattedStringOnWindow(8,
                                     GetMenuEntryYCoord(&sCustomDebugMenu->menu.input, i),
                                     sCustomDebugMenu->labels[i],
                                     sCustomDebugMenu->menu.menuWinId,
                                     0);
    }

    sprintfStatic(sCustomDebugMenu->pageLabel, _("%d/%d"),
                  sCustomDebugMenu->menu.input.currPage + 1,
                  sCustomDebugMenu->menu.input.pagesCount);
    PrintFormattedStringOnWindow(
        sCustomDebugMenu->menu.windows.id[sCustomDebugMenu->menu.menuWinId].width * 8
            - GetStringLineWidth(sCustomDebugMenu->pageLabel) - 4,
        0,
        sCustomDebugMenu->pageLabel,
        sCustomDebugMenu->menu.menuWinId,
        0);
    sub_80073E0(sCustomDebugMenu->menu.menuWinId);
}

static const u8 *GetCustomDebugMenuOptionTitle(const struct CustomDebugMenuOption *option)
{
    if (option->title != NULL)
        return option->title;
    return option->label;
}

static void BuildCustomDebugMenuLabel(u8 *buffer, s32 optionIndex)
{
    const struct CustomDebugMenuOption *option;
    bool8 enabled;

#ifdef SKY_STORY
    if (sSkySceneList) {
        if (optionIndex >= gSkyDebugSceneCount)
            sprintfStatic(buffer, _("Back"));
        else
            sprintfStatic(buffer, _("%d %s"), gSkyDebugScenes[optionIndex].chapter,
                          gSkyDebugScenes[optionIndex].label);
        return;
    }
#endif
    if (optionIndex == ARRAY_COUNT(sCustomDebugMenuOptions)) {
        sprintfStatic(buffer, _("Cancel"));
        return;
    }

    option = &sCustomDebugMenuOptions[optionIndex];
    enabled = IsCustomDebugMenuOptionEnabled(option);

    switch (option->type) {
        case CUSTOM_DEBUG_MENU_OPTION_EXP_MULTIPLIER:
            sprintfStatic(buffer,
                          enabled ? _("{STAR_BULLET}EXP x%d")
                                  : _("EXP x%d"),
                          gRuntimeConfig.exp_multiplier);
            break;
        case CUSTOM_DEBUG_MENU_OPTION_BANK_INTEREST:
            sprintfStatic(buffer,
                          enabled ? _("{STAR_BULLET}Bank %d%%")
                                  : _("Bank %d%%"),
                          gRuntimeConfig.bank_interest_percent);
            break;
        case CUSTOM_DEBUG_MENU_OPTION_UI_STYLE:
            sprintfStatic(buffer,
                          enabled ? _("{STAR_BULLET}UI: %s") : _("UI: %s"),
                          GetUiStyleName(gRuntimeConfig.ui_style));
            break;
        default:
            if (enabled)
                sprintfStatic(buffer, _("{STAR_BULLET}%s"), option->label);
            else
                sprintfStatic(buffer, _("%s"), option->label);
            break;
    }
}

static bool8 IsCustomDebugMenuOptionEnabled(const struct CustomDebugMenuOption *option)
{
    switch (option->type) {
        case CUSTOM_DEBUG_MENU_OPTION_ACTION:
            return (sCustomDebugMenuState & (1 << option->action)) != 0;
        case CUSTOM_DEBUG_MENU_OPTION_EXP_MULTIPLIER:
            return gRuntimeConfig.exp_multiplier > 1;
        case CUSTOM_DEBUG_MENU_OPTION_BANK_INTEREST:
            return gRuntimeConfig.bank_interest_percent != 0;
        case CUSTOM_DEBUG_MENU_OPTION_UI_STYLE:
            return gRuntimeConfig.ui_style != UI_STYLE_RED;
        default:
            return *option->value != 0;
    }
}

static void ExecuteCustomDebugMenuOption(s32 optionIndex)
{
    const struct CustomDebugMenuOption *option = &sCustomDebugMenuOptions[optionIndex];

    switch (option->type) {
        case CUSTOM_DEBUG_MENU_OPTION_ACTION:
            switch (option->action) {
                case CUSTOM_DEBUG_MENU_GIVE_MONEY:
                    sCustomDebugMenuState ^= 1 << CUSTOM_DEBUG_MENU_GIVE_MONEY;
                    AddToTeamMoney(MAX_TEAM_MONEY);
                    break;
                case CUSTOM_DEBUG_MENU_FILL_BELLY:
                    sCustomDebugMenuState ^= 1 << CUSTOM_DEBUG_MENU_FILL_BELLY;
                    FillLeaderBelly();
                    break;
                case CUSTOM_DEBUG_MENU_UNLOCK_FRIEND_AREAS:
                    sCustomDebugMenuState ^= 1 << CUSTOM_DEBUG_MENU_UNLOCK_FRIEND_AREAS;
                    UnlockAllFriendAreas();
                    break;
#ifdef SKY_STORY
                case CUSTOM_DEBUG_MENU_SKY_SCENES:
                    OpenSkySceneList(0);
                    break;
#endif
            }
            break;
        case CUSTOM_DEBUG_MENU_OPTION_EXP_MULTIPLIER:
            if (gRuntimeConfig.exp_multiplier <= 1)
                gRuntimeConfig.exp_multiplier = 2;
            else if (gRuntimeConfig.exp_multiplier == 2)
                gRuntimeConfig.exp_multiplier = 4;
            else
                gRuntimeConfig.exp_multiplier = 1;
            break;
        case CUSTOM_DEBUG_MENU_OPTION_BANK_INTEREST:
            if (gRuntimeConfig.bank_interest_percent == 0)
                gRuntimeConfig.bank_interest_percent = 5;
            else if (gRuntimeConfig.bank_interest_percent == 5)
                gRuntimeConfig.bank_interest_percent = 10;
            else
                gRuntimeConfig.bank_interest_percent = 0;
            break;
        case CUSTOM_DEBUG_MENU_OPTION_UI_STYLE:
            gRuntimeConfig.ui_style = (gRuntimeConfig.ui_style + 1) % UI_STYLE_COUNT;
            ApplyUiStyle();
            break;
        case CUSTOM_DEBUG_MENU_OPTION_ONE_WAY:
            if (*option->value == 0) {
                *option->value = TRUE;
                if (option->effect == CUSTOM_DEBUG_MENU_EFFECT_INITIALIZE_FRIEND_AREAS)
                    InitializeFriendAreas();
                else if (option->effect == CUSTOM_DEBUG_MENU_EFFECT_APPLY_MAX_LEVEL_STATS)
                    ApplyMaxLevelStatsToTeam();
            }
            break;
        default:
            *option->value = !*option->value;
            break;
    }
}

void ResetCustomDebugMenuState(void)
{
    sCustomDebugMenuState = 0;
}

void WriteCustomDebugMenuBits(DataSerializer *serializer)
{
    WriteBits(serializer, &sCustomDebugMenuState, 8);
}

void ReadCustomDebugMenuBits(DataSerializer *serializer)
{
    u8 state;

    ReadBits(serializer, &state, 8);
    sCustomDebugMenuState = state & CUSTOM_DEBUG_MENU_STATE_MASK;
}

static void FillLeaderBelly(void)
{
    EntityInfo *leaderInfo = GetDebugLeaderInfo();

    if (leaderInfo != NULL) {
        leaderInfo->belly = leaderInfo->maxBelly;
        leaderInfo->bellyEmpty = FALSE;
    }
}

static EntityInfo *GetDebugLeaderInfo(void)
{
    if (gDungeon == NULL || gLeaderPointer == NULL)
        return NULL;
    return GetLeaderInfo();
}

static void UnlockAllFriendAreas(void)
{
    s32 i;

    for (i = 1; i < FRIEND_AREA_COUNT; i++)
        UnlockFriendArea(i);
}
