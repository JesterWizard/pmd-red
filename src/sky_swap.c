/* Explorers of Sky demake: the Croagunk Swap Shop (Wigglytuff's Guild B1F,
 * EoS's MENU_SWAP_SHOP, with its menu: Swap, View List, Info, Exit). Croagunk's
 * lines are EoS's (MESSAGE/text_e.str 945-967). As in EoS the cauldron takes
 * Exclusive Items from the Treasure Bag for a rarer one (src/sky_exclusive.c:
 * EoS's recipes); he offers the ones for the team's leader and partner. The fee
 * is the demake's own. SPECIAL_TEXT_SKY_SWAP opens it (textbox.c). */
#include "global.h"
#include "globaldata.h"
#include "constants/emotions.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "achievements.h"
#include "common_strings.h"
#include "custom_graphics.h"
#include "input.h"
#include "items.h"
#include "kecleon_bros4.h"
#include "memory.h"
#include "menu_input.h"
#include "music_util.h"
#include "pokemon.h"
#include "sky_exclusive.h"
#include "sky_swap.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"

#define SWAP_MAX_ITEMS 3
#define SWAP_MAX_RECIPES 32   /* the leader's and the partner's */
#define SWAP_PAGE 5           /* rewards a page of the screen shows */

enum SwapMenuActions {
    SWAP_CANCEL = 1,
    SWAP_SWAP,
    SWAP_VIEW_LIST,
    SWAP_INFO,
    SWAP_YES,
    SWAP_NO,
};

enum SwapStates {
    SWAP_MAIN,      /* the greeting and the menu */
    SWAP_AGAIN,     /* the same menu: "Anything else you wanna swap?" */
    SWAP_SCREEN,    /* the rewards, with what the highlighted one takes */
    SWAP_CONFIRM,   /* "So you wanna swap your X and Y for that?" */
    SWAP_REFUSED,
    SWAP_NO_SET,
    SWAP_SHORT,
    SWAP_DONE,
    SWAP_NOTHING,   /* no recipes for this team */
    SWAP_INFO_DLG,
    SWAP_BYE,
    SWAP_EXIT,
};

typedef struct SkySwapWork
{
    s32 state;
    s32 fallbackState;
    u32 menuAction;
    s32 recipe;
    s32 recipeCount;
    ItemId recipes[SWAP_MAX_RECIPES];
    MenuItem menuItems[5];
    u16 menuRestrict[5];
    MonPortraitMsg monPortrait;
    WindowTemplates windows;
} SkySwapWork;

static EWRAM_INIT SkySwapWork *sSwap = {NULL};

static const WindowTemplate sSwapDummyWin = WIN_TEMPLATE_DUMMY;

ALIGNED(4) static const u8 sSwapLabel[] = _("Swap");
ALIGNED(4) static const u8 sSwapViewList[] = _("View List");
ALIGNED(4) static const u8 sSwapMenuName[] = _("{COLOR PERIWINKLE}%s{RESET}");
ALIGNED(4) static const u8 sSwapTitle[] = _("Which item do you want?");
ALIGNED(4) static const u8 sSwapPageText[] = _("%d/%d");
ALIGNED(4) static const u8 sSwapCursor[] = _(">");
ALIGNED(4) static const u8 sSwapHeld[] = _("{COLOR GREEN}In Bag{RESET}");
ALIGNED(4) static const u8 sSwapStored[] = _("In storage");
ALIGNED(4) static const u8 sSwapMissing[] = _("Missing");

ALIGNED(4) static const u8 sSwapWelcome[] = _(
    " Meh-heh-heh. Welcome to the\n"
    "Swap Shop. Want to swap? It'll\n"
    "cost ya {COLOR CYAN}{VALUE_0}{RESET} {POKE}.");
ALIGNED(4) static const u8 sSwapAgain[] = _(
    " Meh-heh-heh. Anything else you\n"
    "wanna swap?");
ALIGNED(4) static const u8 sSwapConfirm2[] = _(
    " So you wanna swap your\n"
    "{COLOR PERIWINKLE}{MOVE_ITEM_1}{RESET} and {COLOR PERIWINKLE}{MOVE_ITEM_2}{RESET}?{EXTRA_MSG}"
    " It'll cost {COLOR CYAN}{VALUE_0}{RESET}{POKE}. OK?");
ALIGNED(4) static const u8 sSwapConfirm3[] = _(
    " So you wanna swap your\n"
    "{COLOR PERIWINKLE}{MOVE_ITEM_1}{RESET}, {COLOR PERIWINKLE}{MOVE_ITEM_2}{RESET},\n"
    "and {COLOR PERIWINKLE}{MOVE_ITEM_3}{RESET}?{EXTRA_MSG}"
    " It'll cost {COLOR CYAN}{VALUE_0}{RESET}{POKE}. OK?");
ALIGNED(4) static const u8 sSwapRefused[] = _(
    " You don't wanna? Meh-heh-heh!");
ALIGNED(4) static const u8 sSwapNoSet[] = _(
    " Let me take a look... Nope, you\n"
    "don't have a set of swappable items.\n"
    "Meh-heh.");
ALIGNED(4) static const u8 sSwapShort[] = _(
    " Meh-heh-heh...{WAIT_PRESS} Hey, hold it!\n"
    "No money, no swap. Got that?");
ALIGNED(4) static const u8 sSwapDone[] = _(
    " Let's do this swap then!\n"
    "Meh-heh-heh!{EXTRA_MSG}"
    "{CENTER_ALIGN}The items went into\n"
    "{CENTER_ALIGN}the Swap Cauldron.{EXTRA_MSG}"
    " Meh-heh-heh!{WAIT_PRESS}\n"
    "Seems to me your swap went off\n"
    "without a hitch!{EXTRA_MSG}"
    " Those items you swapped got you\n"
    "this {COLOR PERIWINKLE}{MOVE_ITEM_0}{RESET}.");
ALIGNED(4) static const u8 sSwapNothing[] = _(
    " Meh-heh... I got nothing to swap\n"
    "for the likes of your team yet.");
ALIGNED(4) static const u8 sSwapInfo[] = _(
    " See the Swap Cauldron behind\n"
    "me? When ya throw in some items...{EXTRA_MSG}"
    " They're swapped for one item\n"
    "offered up by another Pokémon.{EXTRA_MSG}"
    " But you have to put in a set of\n"
    "swappable items!{EXTRA_MSG}"
    " Don't worry. It's worth it. You\n"
    "can get back rare items in swaps.\n"
    "Count on it! Meh-heh-heh!");
ALIGNED(4) static const u8 sSwapBye[] = _(
    " Come again! Meh-heh-heh!");

/* The screen: the page's rewards above, the highlighted one's items below,
 * each with whether the team has it. */
static const WindowTemplates sSwapScreenWindows = {
    .id = {
        [0] = {
            .type = WINDOW_TYPE_NORMAL,
            .pos = { 1, 1 },
            .width = 28,
            .height = 11,
            .totalHeight = 11,
        },
        [1] = {
            .type = WINDOW_TYPE_NORMAL,
            .pos = { 1, 14 },
            .width = 28,
            .height = 5,
            .totalHeight = 5,
        },
        [2] = WIN_TEMPLATE_DUMMY,
        [3] = WIN_TEMPLATE_DUMMY,
    },
};

static void SetSwapState(s32 state);

bool8 CreateSkySwap(void)
{
    OpenedFile *faceFile;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    sSwap = MemoryAlloc(sizeof(SkySwapWork), MEMALLOC_GROUP_8);
    MemoryFill8(sSwap, 0, sizeof(SkySwapWork));
    sSwap->menuAction = SWAP_SWAP;
    sSwap->recipeCount = SkyExcl_TeamRecipes(sSwap->recipes, SWAP_MAX_RECIPES);

    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, MONSTER_CROAGUNK);
    faceFile = GetDialogueSpriteDataPtr(MONSTER_CROAGUNK);
    sSwap->monPortrait.faceFile = faceFile;
    sSwap->monPortrait.faceData = faceFile != NULL ? (PortraitGfx *)faceFile->data : NULL;
    sSwap->monPortrait.spriteId = EMOTION_NORMAL;
    sSwap->monPortrait.flip = FALSE;
    sSwap->monPortrait.unkE = 0;
    sSwap->monPortrait.pos.x = 2;
    sSwap->monPortrait.pos.y = 8;

    SetSkyExclusiveNameColor(TRUE);
    SetSwapState(SWAP_MAIN);
    return TRUE;
}

void DestroySkySwap(void)
{
    if (sSwap != NULL) {
        SetSkyExclusiveNameColor(FALSE);
        TRY_CLOSE_FILE(sSwap->monPortrait.faceFile);
        FREE_AND_SET_NULL(sSwap);
    }
}

static void AddSwapMenuItem(s32 *n, const u8 *text, u32 action)
{
    sSwap->menuItems[*n].text = text;
    sSwap->menuItems[*n].menuAction = action;
    (*n)++;
}

static void ShowSwapMenu(s32 n, const u8 *text, u32 defaultAction)
{
    sSwap->menuItems[n].text = NULL;
    sSwap->menuItems[n].menuAction = SWAP_CANCEL;
    CreateMenuDialogueBoxAndPortrait(text, 0, defaultAction, sSwap->menuItems, sSwap->menuRestrict, 4, 0,
                                     &sSwap->monPortrait, 0xC);
}

static void ShowSwapMessage(const u8 *text, s32 next)
{
    sSwap->fallbackState = next;
    CreateDialogueBoxAndPortrait(text, 0, &sSwap->monPortrait, 0x10D);
}

static void BufferSwapItemName(u8 *dst, ItemId id)
{
    Item item;

    ItemIdToItem(&item, id, FALSE);
    sub_8090E14(dst, &item, NULL);
}

/* A menu entry: the name in EoS's Exclusive Item colour. */
static void BufferSwapMenuName(u8 *dst, ItemId id)
{
    u8 name[0x50];

    BufferSwapItemName(name, id);
    sprintfStatic(dst, sSwapMenuName, name);
}

/* The reward in {MOVE_ITEM_0}, the recipe's items from {MOVE_ITEM_1}; how many. */
static s32 BufferSwap(s32 recipe)
{
    ItemId need[SWAP_MAX_ITEMS];
    s32 i, n = SkyExcl_Recipe(sSwap->recipes[recipe], need);

    BufferSwapItemName(gFormatBuffer_Items[0], sSwap->recipes[recipe]);
    for (i = 0; i < n; i++)
        BufferSwapItemName(gFormatBuffer_Items[i + 1], need[i]);
    return n;
}

/* The bag slots holding the recipe's items; FALSE if one is missing. */
static bool8 FindSwapItems(s32 recipe, s32 *slots, s32 *count)
{
    ItemId need[SWAP_MAX_ITEMS];
    s32 i, j, total = SkyExcl_Recipe(sSwap->recipes[recipe], need);

    /* a recipe's items all differ, so each has its own slot */
    for (i = 0; i < total; i++) {
        for (j = 0; j < INVENTORY_SIZE; j++) {
            Item *item = &gTeamInventoryRef->teamItems[j];

            if (ItemExists(item) && item->id == need[i])
                break;
        }
        if (j == INVENTORY_SIZE)
            return FALSE;
        slots[i] = j;
    }
    *count = total;
    return TRUE;
}

static void DrawSwapScreen(void)
{
    s32 first = sSwap->recipe - sSwap->recipe % SWAP_PAGE;
    ItemId need[SWAP_MAX_ITEMS];
    u8 name[0x50];
    u8 text[0x60];
    s32 i, j, n;

    CallPrepareTextbox_8008C54(0);
    sub_80073B8(0);
    PrintStringOnWindow(8, 2, sSwapTitle, 0, 0);
    sprintfStatic(text, sSwapPageText, first / SWAP_PAGE + 1,
                  (sSwap->recipeCount + SWAP_PAGE - 1) / SWAP_PAGE);
    PrintStringOnWindow(196, 2, text, 0, 0);
    for (i = 0; i < SWAP_PAGE && first + i < sSwap->recipeCount; i++) {
        BufferSwapMenuName(name, sSwap->recipes[first + i]);
        if (first + i == sSwap->recipe)
            PrintStringOnWindow(4, 18 + 13 * i, sSwapCursor, 0, 0);
        PrintFormattedStringOnWindow(14, 18 + 13 * i, name, 0, 0);
    }
    sub_80073E0(0);

    CallPrepareTextbox_8008C54(1);
    sub_80073B8(1);
    n = SkyExcl_Recipe(sSwap->recipes[sSwap->recipe], need);
    for (i = 0; i < n; i++) {
        const u8 *status = sSwapMissing;

        for (j = 0; j < INVENTORY_SIZE; j++) {
            Item *item = &gTeamInventoryRef->teamItems[j];

            if (ItemExists(item) && item->id == need[i]) {
                status = sSwapHeld;
                break;
            }
        }
        if (status == sSwapMissing && gTeamInventoryRef->teamStorage[need[i]] != 0)
            status = sSwapStored;
        BufferSwapMenuName(name, need[i]);
        PrintFormattedStringOnWindow(8, 2 + 12 * i, name, 1, 0);
        PrintFormattedStringOnWindow(168, 2 + 12 * i, status, 1, 0);
    }
    sub_80073E0(1);
}

static void DoSwap(void)
{
    s32 slots[SWAP_MAX_ITEMS];
    s32 i, n = 0;
    Item reward;

    if (!FindSwapItems(sSwap->recipe, slots, &n))
        return;
    for (i = 0; i < n; i++)
        ClearItemSlotAt(slots[i]);
    FillInventoryGaps();
    ItemIdToItem(&reward, sSwap->recipes[sSwap->recipe], FALSE);
    AddItemToInventory(&reward);
    AddToTeamMoney(-SKY_SWAP_FEE);
    NoteAchievementItemObtained(sSwap->recipes[sSwap->recipe]);
}

static void SetSwapState(s32 state)
{
    s32 i, n = 0;

    sSwap->state = state;
    RestoreSavedWindows(&sSwap->windows);
    for (i = 0; i < 4; i++)
        sSwap->windows.id[i] = sSwapDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(state == SWAP_SCREEN ? &sSwapScreenWindows : &sSwap->windows, TRUE, TRUE);
    MemoryFill16(sSwap->menuRestrict, 0, sizeof(sSwap->menuRestrict));
    gFormatArgs[0] = SKY_SWAP_FEE;

    switch (state) {
        case SWAP_MAIN:
        case SWAP_AGAIN:
            AddSwapMenuItem(&n, sSwapLabel, SWAP_SWAP);
            AddSwapMenuItem(&n, sSwapViewList, SWAP_VIEW_LIST);
            AddSwapMenuItem(&n, gCommonInfo[0], SWAP_INFO);
            AddSwapMenuItem(&n, gCommonExit[0], SWAP_CANCEL);
            ShowSwapMenu(n, state == SWAP_MAIN ? sSwapWelcome : sSwapAgain, sSwap->menuAction);
            break;
        case SWAP_SCREEN:
            DrawSwapScreen();
            break;
        case SWAP_NOTHING:
            ShowSwapMessage(sSwapNothing, SWAP_AGAIN);
            break;
        case SWAP_CONFIRM: {
            s32 count = BufferSwap(sSwap->recipe);

            AddSwapMenuItem(&n, gCommonYes[0], SWAP_YES);
            AddSwapMenuItem(&n, gCommonNo[0], SWAP_NO);
            ShowSwapMenu(n, count == 2 ? sSwapConfirm2 : sSwapConfirm3, SWAP_YES);
            break;
        }
        case SWAP_REFUSED:
            ShowSwapMessage(sSwapRefused, SWAP_AGAIN);
            break;
        case SWAP_NO_SET:
            ShowSwapMessage(sSwapNoSet, SWAP_AGAIN);
            break;
        case SWAP_SHORT:
            ShowSwapMessage(sSwapShort, SWAP_AGAIN);
            break;
        case SWAP_DONE:
            BufferSwap(sSwap->recipe);
            DoSwap();
            PlaySound(0x137);
            ShowSwapMessage(sSwapDone, SWAP_AGAIN);
            break;
        case SWAP_INFO_DLG:
            ShowSwapMessage(sSwapInfo, SWAP_AGAIN);
            break;
        case SWAP_BYE:
            ShowSwapMessage(sSwapBye, SWAP_EXIT);
            break;
        default:
            break;
    }
}

static void HandleSwapMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction != SWAP_CANCEL)
        sSwap->menuAction = menuAction;
    switch (menuAction) {
        case SWAP_SWAP:
        case SWAP_VIEW_LIST:
            sSwap->recipe = 0;
            SetSwapState(sSwap->recipeCount != 0 ? SWAP_SCREEN : SWAP_NOTHING);
            break;
        case SWAP_INFO:
            SetSwapState(SWAP_INFO_DLG);
            break;
        default:
            SetSwapState(SWAP_BYE);
            break;
    }
}

/* Up and Down move, Left and Right turn the page, A swaps, B goes back. */
static void HandleSwapScreen(void)
{
    s32 count = sSwap->recipeCount;
    s32 recipe = sSwap->recipe;
    u16 pressed = gRealInputs.pressed;
    s32 slots[SWAP_MAX_ITEMS];
    s32 n;

    if (pressed & A_BUTTON) {
        PlayMenuSoundEffect(MENU_SFX_ACCEPT);
        SetSwapState(FindSwapItems(recipe, slots, &n) ? SWAP_CONFIRM : SWAP_NO_SET);
        return;
    }
    if (pressed & B_BUTTON) {
        PlayMenuSoundEffect(MENU_SFX_BACK);
        SetSwapState(SWAP_AGAIN);
        return;
    }
    if (pressed & DPAD_UP)
        recipe = (recipe + count - 1) % count;
    else if (pressed & DPAD_DOWN)
        recipe = (recipe + 1) % count;
    else if (pressed & DPAD_RIGHT)
        recipe = (recipe / SWAP_PAGE + 1) * SWAP_PAGE < count ? (recipe / SWAP_PAGE + 1) * SWAP_PAGE : 0;
    else if (pressed & DPAD_LEFT)
        recipe = recipe >= SWAP_PAGE ? (recipe / SWAP_PAGE - 1) * SWAP_PAGE : (count - 1) / SWAP_PAGE * SWAP_PAGE;
    if (recipe != sSwap->recipe) {
        PlayMenuSoundEffect(MENU_SFX_NAVIGATE);
        sSwap->recipe = recipe;
        DrawSwapScreen();
    }
}

static void HandleSwapConfirm(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction != SWAP_YES)
        SetSwapState(SWAP_REFUSED);
    else if (gTeamInventoryRef->teamMoney < SKY_SWAP_FEE)
        SetSwapState(SWAP_SHORT);
    else
        SetSwapState(SWAP_DONE);
}

/* textbox.c's callback: 0 while open, 2 when Croagunk is done */
u32 SkySwapCallback(void)
{
    s32 tmp;

    switch (sSwap->state) {
        case SWAP_MAIN:
        case SWAP_AGAIN:
            HandleSwapMenu();
            break;
        case SWAP_SCREEN:
            HandleSwapScreen();
            break;
        case SWAP_CONFIRM:
            HandleSwapConfirm();
            break;
        case SWAP_EXIT:
            return 2;
        default:
            if (sub_80144A4(&tmp) == 0)
                SetSwapState(sSwap->fallbackState);
            break;
    }
    return 0;
}
