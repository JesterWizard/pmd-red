/* The sky build's Recycle Shop. Included by recycle_shop.c rather than built on
 * its own: one more object file would reorder the linker's stubs and change the
 * vanilla ROM's bytes. */
#include "globaldata.h"
#include "constants/colors.h"
#include "constants/input.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "structs/menu.h"
#include "achievements.h"
#include "constants/ground_map.h"
#include "event_flag.h"
#include "adventure_info.h"
#include "bg_control.h"
#include "code_801B3C0.h"
#include "code_800D090.h"
#include "common_strings.h"
#include "input.h"
#include "items.h"
#include "memory.h"
#include "menu_input.h"
#include "music.h"
#include "music_util.h"
#include "pokemon.h"
#include "random.h"
#include "rescue_team_info.h"
#include "runtime.h"
#include "spinda_cafe.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"

/*
 * Wynaut and Wobbuffet's Recycle Shop as Explorers of Sky runs it (the menus and
 * trades from the NA ROM's overlay 20, the draw from SCRIPT/P01P04A/s30a0601,
 * the tables in data/sky_recycle_shop.h):
 *   Recycle      - the item list (fixed trades that unlock as trades add up, and
 *                  the four tickets), plus today's Offer once there is one. Fixed
 *                  costs come out of storage first, then the bag; a ticket takes
 *                  any items the player picks from both.
 *   Prize Ticket - draw with a ticket from the bag.
 * A traded ticket can be redeemed on the spot, and any trade can come with a
 * bonus ticket that must be redeemed or thrown away.
 */

#define ITEM_ANY 0xFFFF
#define NUM_COSTS 4
#define NUM_TICKETS RECYCLE_TICKET_TIERS
#define MAX_PICK 10
#define OFFER_DAYS 2
#define TRADE_COUNT_MAX 0xFFFF
#define SE_RECEIVED 0x137
#define LIST_WIN 0
#define COST_WIN 1
#define LIST_ROWS 6

enum SkyTradeType { TRADE_ITEM, TRADE_TICKET, TRADE_OFFER };

struct SkyCost
{
    u16 item; /* ITEM_ANY: any items but throwing items */
    u8 count;
};

struct SkyTrade
{
    u16 reward;
    u8 type;
    u8 minRank;
    u16 minTrades;
    u8 bonusChance; /* percent of a bonus ticket */
    struct SkyCost costs[NUM_COSTS];
};

struct SkyPrize
{
    u16 item;
    u16 weight;
};

#include "data/spinda_cafe.h"
#include "data/sky_recycle_shop.h"
#include "data/sky_recycle_shop_text.h"

struct SkyPrizePool
{
    const struct SkyPrize *prizes;
    u16 count;
};

#define POOL(n) { sLot##n, ARRAY_COUNT(sLot##n) }

/* [ticket][loss, win, big win] */
static const struct SkyPrizePool sPools[NUM_TICKETS][3] = {
    { POOL(04), POOL(05), POOL(06) },
    { POOL(07), POOL(08), POOL(09) },
    { POOL(10), POOL(11), POOL(12) },
    { POOL(13), POOL(14), POOL(15) },
};

enum DrawOutcome { DRAW_LOSS, DRAW_WIN, DRAW_FAKE_BIG, DRAW_BIG };

/* Percent of loss, win, fake big win; the rest is a big win. */
static const u8 sOdds[NUM_TICKETS][3] = {
    { 51, 30, 15 },
    { 51, 40, 5 },
    { 41, 40, 10 },
    { 31, 45, 10 },
};

static const u8 *const sCardNames[3] = { sRed, sBlue, sYellow };
static const u8 *const sCardOk[3] = { sOkRed, sOkBlue, sOkYellow };
static const u8 *const sCardRight[3] = { sRightRed, sRightBlue, sRightYellow };

enum Speaker { WYNAUT, WOBBUFFET, NOTICE }; /* NOTICE: a box with nobody speaking */

struct Line
{
    u8 speaker;
    const u8 *text;
};

enum RecycleStates
{
    ST_SAY,         /* wait out sWork->lines, then ST sWork->next */
    ST_MENU,        /* wait for the menu, then sWork->onChoice */
    ST_TRADE_LIST,
    ST_PICK_LIST,
    ST_LIST_MENU,   /* Recycle / Info / Cancel on the item picked in the list */
    ST_LIST_INFO,
    /* Steps with no window of their own. */
    ST_MAIN,
    ST_ENTRY,
    ST_ENTRY_CHOICE,
    ST_OPEN_LIST,
    ST_SHOW_LIST,
    ST_CONFIRM,
    ST_PICK,
    ST_CONFIRM_PICK,
    ST_TRADE,
    ST_REDEEM,
    ST_GIVE,
    ST_GIVE_STORAGE,
    ST_GIVE_BAG,
    ST_BONUS,
    ST_BONUS_OFFER,
    ST_DRAW_ASK,
    ST_TICKETS,
    ST_SELECT_TICKET,
    ST_CARD,
    ST_RESULT,
    ST_PRIZE,
    ST_AFTER_PRIZE,
    ST_DANCE,        /* hand back to the café script for the big-win dance */
    ST_EXIT,
};

/* How a traded item was handed over (chooses the lines around it). */
enum GiveKind { GIVE_TRADE, GIVE_TICKET, GIVE_PRIZE };

enum MenuIds { CH_CANCEL = 1, CH_RECYCLE, CH_DRAW, CH_INFO, CH_OFFER, CH_ITEM, CH_YES, CH_NO, CH_BASE = 20 };

typedef struct SkyRecycleWork
{
    s32 state;
    s32 next;
    const struct Line *lines;
    s32 lineCount;
    s32 line;
    struct Line oneLine;
    void (*onChoice)(s32 choice);
    /* visit */
    bool8 welcomed;
    bool8 traded;     /* since the main menu */
    bool8 fromMain;
    bool8 dancePending;
    /* trade */
    u8 kind;          /* TRADE_ITEM (items and tickets) or TRADE_OFFER */
    u8 trades[24];
    u8 tradeCount;
    u8 trade;         /* chosen index into sTrades */
    u16 listIndex;
    /* any-item picking */
    u16 pickIds[NUMBER_OF_ITEM_IDS];
    u8 pickChosen[NUMBER_OF_ITEM_IDS];
    u16 pickCount;
    u8 picked;
    /* handing an item over */
    u16 giveItem;
    u8 giveKind;
    /* draw */
    u8 ticket;
    u8 card;
    u8 outcome;
    bool8 cardMenuShown;
    struct Line result[10];
    /* windows */
    MenuInputStruct input;
    WindowTemplates windows;
    MenuItem menuItems[8];
    u16 menuRestrict[8];
    u8 menuLabels[NUM_TICKETS][FORMAT_BUFFER_LEN];
    MenuStruct submenu;
    Item infoItem;
    MonPortraitMsg portraits[2];
} SkyRecycleWork;

static EWRAM_INIT SkyRecycleWork *sWork = {NULL};

static void Goto(s32 state);
static void Say(const u8 *text, s32 next);
static void SayAs(u8 speaker, const u8 *text, s32 next);
static void SayLines(const struct Line *lines, s32 count, s32 next);
static void RunStep(void);

/* --------------------------------------------------------------- inventory */

static bool8 CanRecycle(u16 itemId, bool8 forTicket)
{
    u8 cat;

    if (itemId == ITEM_NOTHING || itemId >= STORAGE_SIZE)
        return FALSE;
    if (forTicket && IsRecycleTicket(itemId))
        return FALSE;
    cat = GetItemCategory(itemId);
    return cat != CATEGORY_THROWN_LINE && cat != CATEGORY_THROWN_ARC && cat != CATEGORY_POKE;
}

/* Copies of itemId in the bag and in storage (EoS counts both). */
static s32 CountHeld(u16 itemId)
{
    s32 i, n = 0;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        Item *slot = &gTeamInventoryRef->teamItems[i];

        if (ItemExists(slot) && slot->id == itemId && !ItemInShop(slot))
            n++;
    }
    if (itemId < STORAGE_SIZE)
        n += gTeamInventoryRef->teamStorage[itemId];
    return n;
}

static s32 CountRecyclableHeld(void)
{
    s32 i, n = 0;

    for (i = 1; i < NUMBER_OF_ITEM_IDS; i++) {
        if (CanRecycle(i, TRUE))
            n += CountHeld(i);
    }
    return n;
}

/* Takes count of itemId: storage first, then the bag. */
static void TakeHeld(u16 itemId, s32 count)
{
    s32 i;

    while (count > 0 && itemId < STORAGE_SIZE && gTeamInventoryRef->teamStorage[itemId] != 0) {
        gTeamInventoryRef->teamStorage[itemId]--;
        count--;
    }
    for (i = INVENTORY_SIZE - 1; i >= 0 && count > 0; i--) {
        Item *slot = &gTeamInventoryRef->teamItems[i];

        if (ItemExists(slot) && slot->id == itemId && !ItemInShop(slot)) {
            ShiftItemsDownFrom(i);
            count--;
        }
    }
    FillInventoryGaps();
}

static s32 FindBagSlot(u16 itemId)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        Item *slot = &gTeamInventoryRef->teamItems[i];

        if (ItemExists(slot) && slot->id == itemId && !ItemInShop(slot))
            return i;
    }
    return -1;
}

static void NameItem(u8 *buffer, u16 itemId)
{
    Item item;

    ItemIdToItem(&item, itemId, FALSE);
    sub_8090E14(buffer, &item, NULL);
}

static void NameHero(void)
{
    s32 i;

    for (i = 0; i < NUM_MONSTERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];

        if (PokemonExists(mon) && mon->isTeamLeader) {
            PrintPokeNameToBuffer(gFormatBuffer_Monsters[0], mon);
            return;
        }
    }
}

/* ------------------------------------------------------------ daily offer */

static bool8 TradeUnlocked(const struct SkyTrade *trade)
{
    return GetRescueTeamRank() >= trade->minRank && gSpindaCafeData.itemsRecycled >= trade->minTrades;
}

static bool8 HasOffer(void)
{
    return gSpindaCafeData.offer != 0;
}

/* EoS draws one unlocked Offer and keeps it two days; a sold out one is
 * replaced the next day. A day here is one dungeon adventure. */
static void RefreshOffer(void)
{
    u16 day = GetNumAdventures();
    u16 age = day - gSpindaCafeData.offerDay;
    s32 i, n = 0;

    if (gSpindaCafeData.offer > ARRAY_COUNT(sTrades)
        || (gSpindaCafeData.offer != 0 && sTrades[gSpindaCafeData.offer - 1].type != TRADE_OFFER))
        gSpindaCafeData.offer = 0;
    else if (age == 0 || (HasOffer() && age < OFFER_DAYS))
        return;

    for (i = 0; i < (s32)ARRAY_COUNT(sTrades); i++) {
        if (sTrades[i].type == TRADE_OFFER && TradeUnlocked(&sTrades[i]))
            n++;
    }
    gSpindaCafeData.offer = 0;
    if (n == 0)
        return;
    n = RandInt(n);
    for (i = 0; i < (s32)ARRAY_COUNT(sTrades); i++) {
        if (sTrades[i].type == TRADE_OFFER && TradeUnlocked(&sTrades[i]) && n-- == 0) {
            gSpindaCafeData.offer = i + 1;
            gSpindaCafeData.offerDay = day;
            return;
        }
    }
}

/* ---------------------------------------------------------- dialogue, menu */

static MonPortraitMsg *Portrait(u8 speaker)
{
    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, speaker == WYNAUT ? MONSTER_WYNAUT : MONSTER_WOBBUFFET);
    return &sWork->portraits[speaker];
}

static void ClearWindows(void)
{
    s32 i;

    RestoreSavedWindows(&sWork->windows);
    for (i = 0; i < 4; i++)
        sWork->windows.id[i] = sSpindaCafeDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(&sWork->windows, TRUE, TRUE);
}

static void ShowLine(void)
{
    const struct Line *line = &sWork->lines[sWork->line];

    ClearWindows();
    if (line->speaker == NOTICE)
        CreateDialogueBoxAndPortrait(line->text, 0, NULL, 0x10D & ~STR_FORMAT_FLAG_SPEAKER_NAME);
    else
        CreateDialogueBoxAndPortrait(line->text, 0, Portrait(line->speaker), 0x10D);
}

static void SayLines(const struct Line *lines, s32 count, s32 next)
{
    sWork->lines = lines;
    sWork->lineCount = count;
    sWork->line = 0;
    sWork->next = next;
    sWork->state = ST_SAY;
    ShowLine();
}

static void SayAs(u8 speaker, const u8 *text, s32 next)
{
    sWork->oneLine.speaker = speaker;
    sWork->oneLine.text = text;
    SayLines(&sWork->oneLine, 1, next);
}

static void Say(const u8 *text, s32 next)
{
    SayAs(WYNAUT, text, next);
}

static void MenuReset(void)
{
    MemoryFill16(sWork->menuRestrict, 0, sizeof(sWork->menuRestrict));
    MemoryFill8(sWork->menuItems, 0, sizeof(sWork->menuItems));
}

static void MenuAdd(s32 *n, const u8 *text, s32 choice)
{
    sWork->menuItems[*n].text = text;
    sWork->menuItems[*n].menuAction = choice;
    (*n)++;
}

/* The menu the text asks; B is cancelChoice. */
static void Ask(const u8 *text, s32 n, s32 cancelChoice, void (*onChoice)(s32 choice))
{
    sWork->menuItems[n].text = NULL;
    sWork->menuItems[n].menuAction = cancelChoice;
    sWork->onChoice = onChoice;
    sWork->state = ST_MENU;
    ClearWindows();
    CreateMenuDialogueBoxAndPortrait(text, 0, sWork->menuItems[0].menuAction, sWork->menuItems,
                                     sWork->menuRestrict, 4, 0, Portrait(WYNAUT), 0xC);
}

static void AskPair(const u8 *text, const u8 *yes, const u8 *no, void (*onChoice)(s32 choice))
{
    s32 n = 0;

    MenuReset();
    MenuAdd(&n, yes, CH_YES);
    MenuAdd(&n, no, CH_NO);
    Ask(text, n, CH_NO, onChoice);
}

static void AskYesNo(const u8 *text, void (*onChoice)(s32 choice))
{
    AskPair(text, gCommonYes[0], gCommonNo[0], onChoice);
}

/* ----------------------------------------------------------------- choices */

static void OnMain(s32 choice)
{
    switch (choice) {
        case CH_RECYCLE:
            sWork->fromMain = TRUE;
            sWork->traded = FALSE;
            Goto(ST_ENTRY);
            break;
        case CH_DRAW:
            Goto(ST_DRAW_ASK);
            break;
        case CH_INFO:
            Say(sInfo, ST_MAIN);
            break;
        default:
            Say(sComeBack, ST_EXIT);
            break;
    }
}

static void OnEntryYesNo(s32 choice)
{
    if (choice == CH_YES) {
        sWork->kind = TRADE_ITEM;
        Goto(ST_OPEN_LIST);
    }
    else {
        Goto(ST_MAIN);
    }
}

static void OnEntry(s32 choice)
{
    sWork->fromMain = FALSE;
    if (choice == CH_OFFER) {
        sWork->kind = TRADE_OFFER;
        if (!HasOffer())
            Say(sSoldOut, ST_ENTRY);
        else if ((u16)(GetNumAdventures() - gSpindaCafeData.offerDay) == OFFER_DAYS - 1)
            Say(sOfferEnds, ST_OPEN_LIST);
        else
            Goto(ST_OPEN_LIST);
    }
    else if (choice == CH_ITEM) {
        sWork->kind = TRADE_ITEM;
        Goto(ST_OPEN_LIST);
    }
    else {
        Goto(ST_MAIN);
    }
}

static void OnConfirm(s32 choice)
{
    if (choice != CH_YES) {
        Say(sAmIWrong, ST_SHOW_LIST);
    }
    else if (sTrades[sWork->trade].costs[0].item == ITEM_ANY) {
        Say(sSelectItems, ST_PICK);
    }
    else {
        Goto(ST_TRADE);
    }
}

static void OnConfirmPick(s32 choice)
{
    if (choice == CH_YES)
        Goto(ST_TRADE);
    else
        Say(sAmIWrong, ST_PICK_LIST);
}

static void OnRedeem(s32 choice)
{
    if (choice == CH_YES) {
        sWork->ticket = sWork->giveItem - ITEM_PRIZE_TICKET;
        Goto(ST_CARD);
    }
    else {
        sWork->giveKind = GIVE_TICKET;
        NameItem(gFormatBuffer_Items[0], sWork->giveItem);
        Say(sNotRedeem, ST_GIVE);
    }
}

static void OnBonusSure(s32 choice)
{
    if (choice == CH_YES)
        Goto(ST_CARD);
    else
        Say(sThrowAway, ST_ENTRY);
}

static void OnBonus(s32 choice)
{
    if (choice == CH_YES)
        Goto(ST_CARD);
    else
        AskPair(sBonusInvalid, sRedeem, sNotNow, OnBonusSure);
}

static void OnDrawAsk(s32 choice)
{
    if (choice == CH_YES)
        Goto(ST_TICKETS);
    else
        Say(sComeBack, ST_MAIN);
}

static void OnDrawTicket(s32 choice)
{
    s32 slot = FindBagSlot(ITEM_PRIZE_TICKET + sWork->ticket);

    if (choice != CH_YES || slot < 0) {
        Say(sSelectToUse, ST_TICKETS);
        return;
    }
    ShiftItemsDownFrom(slot);
    FillInventoryGaps();
    Goto(ST_CARD);
}

static void OnSelectTicket(s32 choice)
{
    if (choice >= CH_BASE && choice < CH_BASE + NUM_TICKETS) {
        sWork->ticket = choice - CH_BASE;
        AskYesNo(sDrawThis[sWork->ticket], OnDrawTicket);
    }
    else {
        Say(sWantCancel, ST_MAIN);
    }
}

static void OnCard(s32 choice)
{
    struct Line *lines = sWork->result;

    if (choice < CH_BASE || choice >= CH_BASE + 3) {
        Goto(ST_CARD); /* EoS's card menu cannot be backed out of */
        return;
    }
    sWork->card = choice - CH_BASE;
    lines[0].speaker = WYNAUT;
    lines[0].text = sCardOk[sWork->card];
    lines[1].speaker = WOBBUFFET;
    lines[1].text = sCardRight[sWork->card];
    SayLines(lines, 2, ST_RESULT);
}

static void OnDrawAgain(s32 choice)
{
    Goto(choice == CH_YES ? ST_TICKETS : ST_MAIN);
}

/* ------------------------------------------------------------- the lists */

static void BuildTradeList(void)
{
    s32 i, j;

    sWork->tradeCount = 0;
    if (sWork->kind == TRADE_OFFER) {
        sWork->trades[sWork->tradeCount++] = gSpindaCafeData.offer - 1;
        return;
    }
    for (i = 0; i < (s32)ARRAY_COUNT(sTrades); i++) {
        if (sTrades[i].type == TRADE_OFFER || !TradeUnlocked(&sTrades[i]))
            continue;
        /* EoS lists the rewards in item order. */
        for (j = sWork->tradeCount; j > 0; j--) {
            if (GetItemOrder(sTrades[sWork->trades[j - 1]].reward) <= GetItemOrder(sTrades[i].reward))
                break;
            sWork->trades[j] = sWork->trades[j - 1];
        }
        sWork->trades[j] = i;
        sWork->tradeCount++;
    }
}

static void BuildPickList(void)
{
    s32 i, j;

    sWork->pickCount = 0;
    sWork->picked = 0;
    MemoryFill8(sWork->pickChosen, 0, sizeof(sWork->pickChosen));
    for (i = 1; i < NUMBER_OF_ITEM_IDS; i++) {
        if (!CanRecycle(i, TRUE) || CountHeld(i) == 0)
            continue;
        for (j = sWork->pickCount; j > 0; j--) {
            if (GetItemOrder(sWork->pickIds[j - 1]) <= GetItemOrder(i))
                break;
            sWork->pickIds[j] = sWork->pickIds[j - 1];
        }
        sWork->pickIds[j] = i;
        sWork->pickCount++;
    }
}

static void SetWindow(s32 id, s32 x, s32 y, s32 width, s32 height)
{
    WindowTemplate *win = &sWork->windows.id[id];

    win->flags = 0;
    win->type = WINDOW_TYPE_NORMAL;
    win->pos.x = x;
    win->pos.y = y;
    win->width = width;
    win->height = height;
    win->totalHeight = height;
    win->unk12 = 0;
    win->header = NULL;
}

static bool8 Affordable(const struct SkyTrade *trade)
{
    s32 i;

    for (i = 0; i < NUM_COSTS && trade->costs[i].count != 0; i++) {
        if (trade->costs[i].item == ITEM_ANY) {
            if (CountRecyclableHeld() < trade->costs[i].count)
                return FALSE;
        }
        else if (CountHeld(trade->costs[i].item) < trade->costs[i].count) {
            return FALSE;
        }
    }
    return TRUE;
}

static void DrawTradeList(void)
{
    u8 name[FORMAT_BUFFER_LEN];
    u8 text[FORMAT_BUFFER_LEN * 2];
    const struct SkyTrade *trade;
    s32 first = sWork->input.currPage * sWork->input.entriesPerPage;
    s32 i;

    CallPrepareTextbox_8008C54(LIST_WIN);
    sub_80073B8(LIST_WIN);
    PrintStringOnWindow(8, 0, sWork->kind == TRADE_OFFER ? sOffer : sItem, LIST_WIN, 0);
    for (i = 0; i < sWork->input.currPageEntries; i++) {
        NameItem(name, sTrades[sWork->trades[first + i]].reward);
        PrintStringOnWindow(8, GetMenuEntryYCoord(&sWork->input, i), name, LIST_WIN, 0);
    }
    sub_80073E0(LIST_WIN);

    trade = &sTrades[sWork->trades[first + sWork->input.menuIndex]];
    CallPrepareTextbox_8008C54(COST_WIN);
    sub_80073B8(COST_WIN);
    PrintStringOnWindow(4, 0, sRequirement, COST_WIN, 0);
    for (i = 0; i < NUM_COSTS && trade->costs[i].count != 0; i++) {
        s32 need = trade->costs[i].count;
        s32 held = trade->costs[i].item == ITEM_ANY ? CountRecyclableHeld() : CountHeld(trade->costs[i].item);
        s32 y = 16 + i * 16;

        if (held > 999)
            held = 999;
        if (trade->costs[i].item == ITEM_ANY)
            strcpy(name, sAnyItem);
        else
            NameItem(name, trade->costs[i].item);
        PrintStringOnWindow(4, y, name, COST_WIN, 0);
        sprintfStatic(text, held < need ? sCountShort : sCount, need, held);
        PrintStringOnWindow(76, y, text, COST_WIN, 0);
    }
    sub_80073E0(COST_WIN);
}

static void DrawPickList(void)
{
    u8 name[FORMAT_BUFFER_LEN];
    u8 text[FORMAT_BUFFER_LEN];
    s32 first = sWork->input.currPage * sWork->input.entriesPerPage;
    s32 need = sTrades[sWork->trade].costs[0].count;
    s32 i;

    CallPrepareTextbox_8008C54(LIST_WIN);
    sub_80073B8(LIST_WIN);
    sprintfStatic(text, sPickTitle, sWork->picked, need);
    PrintStringOnWindow(8, 0, text, LIST_WIN, 0);
    for (i = 0; i < sWork->input.currPageEntries; i++) {
        u16 itemId = sWork->pickIds[first + i];

        NameItem(name, itemId);
        PrintStringOnWindow(8, GetMenuEntryYCoord(&sWork->input, i), name, LIST_WIN, 0);
    }
    sub_80073E0(LIST_WIN);

    CallPrepareTextbox_8008C54(COST_WIN);
    sub_80073B8(COST_WIN);
    PrintStringOnWindow(4, 0, sPickHeader, COST_WIN, 0);
    for (i = 0; i < sWork->input.currPageEntries; i++) {
        s32 held = CountHeld(sWork->pickIds[first + i]);

        if (held > 999)
            held = 999;
        sprintfStatic(text, sCount, sWork->pickChosen[first + i], held);
        PrintStringOnWindow(16, GetMenuEntryYCoord(&sWork->input, i), text, COST_WIN, 0);
    }
    sub_80073E0(COST_WIN);
}

static void ShowList(s32 state, s32 count, s32 index)
{
    RestoreSavedWindows(&sWork->windows);
    MemoryFill8(&sWork->windows, 0, sizeof(sWork->windows));
    sWork->windows.id[2] = sSpindaCafeDummyWin;
    sWork->windows.id[3] = sSpindaCafeDummyWin;
    SetWindow(LIST_WIN, 2, 2, 11, 12);
    SetWindow(COST_WIN, 15, 2, 13, 12);
    ResetUnusedInputStruct();
    ShowWindows(&sWork->windows, TRUE, TRUE);
    CreateMenuOnWindow(&sWork->input, count, LIST_ROWS, LIST_WIN);
    sWork->input.firstEntryY = 16; /* below the title */
    if (index != 0 && index < count)
        MoveMenuToEntryId(&sWork->input, index);
    sWork->state = state;
    if (state == ST_TRADE_LIST)
        DrawTradeList();
    else
        DrawPickList();
}

/* The chosen list item's "Recycle" (the trade itself). */
static void ChooseTrade(void)
{
    NameItem(gFormatBuffer_Items[0], sTrades[sWork->trade].reward);
    if (!Affordable(&sTrades[sWork->trade]))
        Say(sNotEnough, ST_SHOW_LIST);
    else
        Goto(ST_CONFIRM);
}

/* EoS's submenu beside the list (the list and the requirement stay up). */
static void OpenListMenu(void)
{
    s32 n = 0;

    MenuReset();
    MenuAdd(&n, sRecycle, CH_RECYCLE);
    MenuAdd(&n, gCommonInfo[0], CH_INFO);
    MenuAdd(&n, gCommonCancel[0], CH_CANCEL);
    sWork->menuItems[n].text = NULL;
    sWork->menuItems[n].menuAction = CH_CANCEL;

    RestoreSavedWindows(&sWork->windows);
    SetWindow(2, 21, 11, 6, 5);
    ResetUnusedInputStruct();
    ShowWindows(&sWork->windows, TRUE, TRUE);
    DrawTradeList(); /* ShowWindows cleared them */
    sub_8012D60(&sWork->submenu, sWork->menuItems, NULL, sWork->menuRestrict, CH_RECYCLE, 2);
    sWork->state = ST_LIST_MENU;
}

static void UpdateListMenu(void)
{
    s32 choice = 0;

    if (sub_8012FD8(&sWork->submenu) == 0)
        sub_8013114(&sWork->submenu, &choice);
    if (choice == 0)
        return;

    switch (choice) {
        case CH_RECYCLE:
            ClearWindows();
            ChooseTrade();
            break;
        case CH_INFO:
            ClearWindows();
            ItemIdToItem(&sWork->infoItem, sTrades[sWork->trade].reward, FALSE);
            InitItemDescriptionWindow(&sWork->infoItem);
            sWork->state = ST_LIST_INFO;
            break;
        default:
            ShowList(ST_TRADE_LIST, sWork->tradeCount, sWork->listIndex);
            break;
    }
}

static void UpdateTradeList(void)
{
    s32 index;

    switch (GetKeyPress(&sWork->input)) {
        case INPUT_B_BUTTON:
            PlayMenuSoundEffect(MENU_SFX_BACK);
            sWork->fromMain = FALSE;
            Goto(HasOffer() ? ST_ENTRY : ST_MAIN);
            return;
        case INPUT_A_BUTTON:
            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            index = sWork->input.currPage * sWork->input.entriesPerPage + sWork->input.menuIndex;
            sWork->listIndex = index;
            sWork->trade = sWork->trades[index];
            OpenListMenu();
            return;
        default:
            break;
    }
    if (MenuCursorUpdate(&sWork->input, TRUE))
        DrawTradeList();
}

static void UpdatePickList(void)
{
    s32 index = sWork->input.currPage * sWork->input.entriesPerPage + sWork->input.menuIndex;
    s32 need = sTrades[sWork->trade].costs[0].count;

    switch (GetKeyPress(&sWork->input)) {
        case INPUT_B_BUTTON:
            PlayMenuSoundEffect(MENU_SFX_BACK);
            if (sWork->pickChosen[index] != 0) {
                sWork->pickChosen[index]--;
                sWork->picked--;
                DrawPickList();
            }
            else {
                sWork->fromMain = FALSE;
                Say(sDoCancel, ST_ENTRY);
            }
            return;
        case INPUT_A_BUTTON:
            if (sWork->picked < need) {
                if (sWork->pickChosen[index] >= CountHeld(sWork->pickIds[index])) {
                    PlayMenuSoundEffect(MENU_SFX_FAIL);
                    return;
                }
                sWork->pickChosen[index]++;
                sWork->picked++;
            }
            PlayMenuSoundEffect(MENU_SFX_ACCEPT);
            sWork->listIndex = index;
            if (sWork->picked >= need)
                Goto(ST_CONFIRM_PICK);
            else
                DrawPickList();
            return;
        default:
            break;
    }
    if (MenuCursorUpdate(&sWork->input, TRUE))
        DrawPickList();
}

/* ------------------------------------------------------------------ steps */

static void Draw(void)
{
    s32 roll = RandInt(100);
    const struct SkyPrizePool *pool;
    s32 i, total = 0;

    if (roll < sOdds[sWork->ticket][0])
        sWork->outcome = DRAW_LOSS;
    else if (roll < sOdds[sWork->ticket][0] + sOdds[sWork->ticket][1])
        sWork->outcome = DRAW_WIN;
    else if (roll < sOdds[sWork->ticket][0] + sOdds[sWork->ticket][1] + sOdds[sWork->ticket][2])
        sWork->outcome = DRAW_FAKE_BIG;
    else
        sWork->outcome = DRAW_BIG;

    /* A fake big win pays the consolation prize. */
    pool = &sPools[sWork->ticket][sWork->outcome == DRAW_WIN ? 1 : sWork->outcome == DRAW_BIG ? 2 : 0];
    for (i = 0; i < pool->count; i++)
        total += pool->prizes[i].weight;
    roll = RandInt(total);
    for (i = 0; i < pool->count - 1 && roll >= pool->prizes[i].weight; i++)
        roll -= pool->prizes[i].weight;
    sWork->giveItem = pool->prizes[i].item;
}

static bool8 HasTicket(void)
{
    s32 i;

    for (i = 0; i < NUM_TICKETS; i++) {
        if (FindBagSlot(ITEM_PRIZE_TICKET + i) >= 0)
            return TRUE;
    }
    return FALSE;
}

static void RunStep(void)
{
    const struct SkyTrade *trade = &sTrades[sWork->trade];
    s32 i, n = 0;

    switch (sWork->state) {
        case ST_MAIN:
            MenuReset();
            MenuAdd(&n, sRecycle, CH_RECYCLE);
            MenuAdd(&n, sPrizeTicket, CH_DRAW);
            MenuAdd(&n, gCommonInfo[0], CH_INFO);
            MenuAdd(&n, gCommonCancel[0], CH_CANCEL);
            Ask(sWork->welcomed ? sAnythingElse : sWelcome, n, CH_CANCEL, OnMain);
            sWork->welcomed = TRUE;
            break;
        case ST_ENTRY:
            if (!HasOffer()) {
                if (sWork->traded) {
                    AskYesNo(sRecycleMore, OnEntryYesNo);
                }
                else {
                    sWork->kind = TRADE_ITEM;
                    Goto(ST_OPEN_LIST);
                }
                break;
            }
            MenuReset();
            MenuAdd(&n, sOffer, CH_OFFER);
            MenuAdd(&n, sItem, CH_ITEM);
            MenuAdd(&n, gCommonCancel[0], CH_CANCEL);
            Ask(sWork->fromMain ? sNewOffer : sWork->traded ? sRecycleMore : sTradeWhat, n, CH_CANCEL, OnEntry);
            break;
        case ST_OPEN_LIST:
            sWork->listIndex = 0;
            Say(sSelectWanted, ST_SHOW_LIST);
            break;
        case ST_SHOW_LIST:
            BuildTradeList();
            ShowList(ST_TRADE_LIST, sWork->tradeCount, sWork->listIndex);
            break;
        case ST_CONFIRM:
            NameItem(gFormatBuffer_Items[0], trade->reward);
            AskYesNo(sWantThis, OnConfirm);
            break;
        case ST_PICK:
            BuildPickList();
            sWork->listIndex = 0;
            ShowList(ST_PICK_LIST, sWork->pickCount, 0);
            break;
        case ST_PICK_LIST: /* back to the picking, selection kept */
            ShowList(ST_PICK_LIST, sWork->pickCount, sWork->listIndex);
            break;
        case ST_CONFIRM_PICK:
            gFormatArgs[0] = trade->costs[0].count;
            NameItem(gFormatBuffer_Items[0], trade->reward);
            AskYesNo(sRecycleThese, OnConfirmPick);
            break;
        case ST_TRADE:
            if (trade->costs[0].item == ITEM_ANY) {
                for (i = 0; i < sWork->pickCount; i++) {
                    if (sWork->pickChosen[i] != 0)
                        TakeHeld(sWork->pickIds[i], sWork->pickChosen[i]);
                }
            }
            else {
                for (i = 0; i < NUM_COSTS && trade->costs[i].count != 0; i++)
                    TakeHeld(trade->costs[i].item, trade->costs[i].count);
            }
            if (trade->type == TRADE_OFFER)
                gSpindaCafeData.offer = 0;
            if (gSpindaCafeData.itemsRecycled < TRADE_COUNT_MAX)
                gSpindaCafeData.itemsRecycled++;
            sWork->traded = TRUE;
            sWork->fromMain = FALSE;
            sWork->giveItem = trade->reward;
            NameItem(gFormatBuffer_Items[0], trade->reward);
            if (trade->type == TRADE_TICKET) {
                Say(sThanksTicket, ST_REDEEM);
            }
            else {
                sWork->giveKind = GIVE_TRADE;
                Say(IsBagFull() ? sThanksFull : sThanks, ST_GIVE);
            }
            break;
        case ST_REDEEM:
            NameItem(gFormatBuffer_Items[0], sWork->giveItem);
            AskPair(sRedeemNow, sRedeem, sNotNow, OnRedeem);
            break;
        case ST_GIVE:
            NameItem(gFormatBuffer_Items[0], sWork->giveItem);
            if (!IsBagFull())
                Goto(ST_GIVE_BAG);
            else if (sWork->giveKind == GIVE_TICKET)
                Say(sNoSpace, ST_GIVE_STORAGE);
            else if (sWork->giveKind == GIVE_PRIZE)
                Say(sPrizeBagFull, ST_GIVE_STORAGE);
            else
                Goto(ST_GIVE_STORAGE);
            break;
        case ST_GIVE_BAG:
        case ST_GIVE_STORAGE: {
            Item item;
            bool8 toBag = sWork->state == ST_GIVE_BAG;

            ItemIdToItem(&item, sWork->giveItem, FALSE);
            /* AddItemToInventory returns TRUE when the bag is full. */
            if (toBag)
                AddItemToInventory(&item);
            else
                MoveToStorage(&item);
            NoteAchievementItemObtained(sWork->giveItem);
            PlayFanfareSE(SE_RECEIVED, 0x100);
            NameHero();
            NameItem(gFormatBuffer_Items[0], sWork->giveItem);
            SayAs(NOTICE, toBag ? sReceived : sSentToStorage,
                sWork->giveKind == GIVE_PRIZE ? ST_AFTER_PRIZE : ST_BONUS);
            break;
        }
        case ST_BONUS: {
            u8 tickets[NUM_TICKETS];

            for (i = 0; i < (s32)ARRAY_COUNT(sTrades); i++) {
                if (sTrades[i].type == TRADE_TICKET && GetRescueTeamRank() >= sTrades[i].minRank)
                    tickets[n++] = sTrades[i].reward - ITEM_PRIZE_TICKET;
            }
            if (n == 0 || RandInt(100) >= trade->bonusChance) {
                Goto(ST_ENTRY);
                break;
            }
            sWork->ticket = tickets[RandInt(n)];
            NameItem(gFormatBuffer_Items[0], ITEM_PRIZE_TICKET + sWork->ticket);
            Say(sBonus, ST_BONUS_OFFER);
            break;
        }
        case ST_BONUS_OFFER:
            AskPair(sRedeemBonus, sRedeem, sNotNow, OnBonus);
            break;
        case ST_DRAW_ASK:
            AskYesNo(sDrawAsk, OnDrawAsk);
            break;
        case ST_TICKETS:
            if (!HasTicket())
                Say(sNoTickets, ST_MAIN);
            else
                Say(sOncePerTicket, ST_SELECT_TICKET);
            break;
        case ST_SELECT_TICKET:
            MenuReset();
            for (i = 0; i < NUM_TICKETS; i++) {
                if (FindBagSlot(ITEM_PRIZE_TICKET + i) < 0)
                    continue;
                NameItem(sWork->menuLabels[i], ITEM_PRIZE_TICKET + i);
                MenuAdd(&n, sWork->menuLabels[i], CH_BASE + i);
            }
            MenuAdd(&n, gCommonCancel[0], CH_CANCEL);
            Ask(sSelectTicket, n, CH_CANCEL, OnSelectTicket);
            break;
        case ST_CARD:
            MenuReset();
            for (i = 0; i < 3; i++)
                MenuAdd(&n, sCardNames[i], CH_BASE + i);
            Ask(sColorCard, n, CH_CANCEL, OnCard);
            break;
        case ST_RESULT: {
            struct Line *line = sWork->result;

            Draw();
#define ADD(who, str) (line[n].speaker = (who), line[n].text = (str), n++)
            switch (sWork->outcome) {
                case DRAW_LOSS:
                    ADD(WYNAUT, sIsItAWin);
                    ADD(WOBBUFFET, sDots);
                    ADD(WOBBUFFET, sThatsRight);
                    ADD(WYNAUT, sNotTooBad);
                    ADD(WYNAUT, sConsolation);
                    break;
                case DRAW_WIN:
                    ADD(WYNAUT, sSoIsIt);
                    ADD(WOBBUFFET, sThatsRight);
                    ADD(WYNAUT, sWonderful);
                    ADD(WYNAUT, sTakeYourPrize);
                    break;
                case DRAW_FAKE_BIG:
                    ADD(WYNAUT, sDontTellMe);
                    ADD(WOBBUFFET, sDots);
                    ADD(WYNAUT, sItsALoss);
                    ADD(WOBBUFFET, sThatsRight);
                    ADD(WYNAUT, sCalmDown);
                    ADD(WYNAUT, sSorryHopes);
                    break;
                default:
                    ADD(WOBBUFFET, sThatsRight);
                    break;
            }
#undef ADD
            if (sWork->outcome == DRAW_WIN || sWork->outcome == DRAW_BIG)
                PlayFanfareSE(SE_RECEIVED, 0x100);
            /* EoS: Ludicolo and the Bellossom dance before the big prize. The
             * dancers are on EoS's café map only. */
            if (sWork->outcome == DRAW_BIG) {
                if (GetScriptVarValue(NULL, GROUND_MAP) == MAP_SKY_SPINDA_CAFE) {
                    SayLines(line, n, ST_DANCE);
                    break;
                }
                line[n].speaker = WYNAUT;
                line[n++].text = sBigPrize;
            }
            SayLines(line, n, ST_PRIZE);
            break;
        }
        case ST_PRIZE:
            sWork->giveKind = GIVE_PRIZE;
            Goto(ST_GIVE);
            break;
        case ST_AFTER_PRIZE:
            if (HasTicket())
                AskYesNo(sDrawAnother, OnDrawAgain);
            else
                Goto(ST_MAIN);
            break;
    }
}

static void Goto(s32 state)
{
    sWork->state = state;
    if (state != ST_EXIT)
        RunStep();
}

/* ----------------------------------------------------------- entry points */

static void OpenShopScreen(void)
{
    static const u16 sSpecies[2] = { MONSTER_WYNAUT, MONSTER_WOBBUFFET };
    s32 i;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    for (i = 0; i < 2; i++) {
        MonPortraitMsg *portrait = &sWork->portraits[i];

        portrait->faceFile = GetDialogueSpriteDataPtr(sSpecies[i]);
        portrait->faceData = (PortraitGfx *)portrait->faceFile->data;
        portrait->pos.x = 2;
        portrait->pos.y = 8;
    }
}

bool8 CreateRecycleShop(s32 mode)
{
    (void)mode;
    if (!gRuntimeConfig.spinda_cafe)
        return FALSE;

    if (sWork != NULL)
        FREE_AND_SET_NULL(sWork); /* stale (a script that never came back from the dance) */
    sWork = MemoryAlloc(sizeof(SkyRecycleWork), MEMALLOC_GROUP_8);
    MemoryFill8(sWork, 0, sizeof(SkyRecycleWork));
    OpenShopScreen();

    /* Saves from before tickets were items held one abstract ticket. */
    if (gSpindaCafeData.ticketType != CAFE_TICKET_NONE && gSpindaCafeData.ticketType <= CAFE_TICKET_PRISM) {
        Item item;

        ItemIdToItem(&item, ITEM_PRIZE_TICKET + gSpindaCafeData.ticketType - CAFE_TICKET_BRONZE, FALSE);
        if (AddItemToInventory(&item))
            MoveToStorage(&item);
        gSpindaCafeData.ticketType = CAFE_TICKET_NONE;
    }
    RefreshOffer();
    Goto(ST_MAIN);
    return TRUE;
}

/* SPECIAL_TEXT_RECYCLE_SHOP_RESUME: after the dance, the big prize. */
bool8 ResumeRecycleShop(void)
{
    if (sWork == NULL || !sWork->dancePending)
        return FALSE;

    sWork->dancePending = FALSE;
    OpenShopScreen();
    SayAs(WYNAUT, sBigPrize, ST_PRIZE);
    return TRUE;
}

u32 RecycleShopCallback(void)
{
    s32 choice;

    switch (sWork->state) {
        case ST_SAY:
            if (sub_80144A4(&choice) == 0) {
                if (++sWork->line < sWork->lineCount)
                    ShowLine();
                else
                    Goto(sWork->next);
            }
            break;
        case ST_MENU:
            if (sub_80144A4(&choice) == 0)
                sWork->onChoice(choice);
            break;
        case ST_TRADE_LIST:
            UpdateTradeList();
            break;
        case ST_PICK_LIST:
            UpdatePickList();
            break;
        case ST_LIST_MENU:
            UpdateListMenu();
            break;
        case ST_LIST_INFO:
            switch (sub_801B410()) {
                case 2:
                case 3:
                    FreeItemDescriptionWindow();
                    ShowList(ST_TRADE_LIST, sWork->tradeCount, sWork->listIndex);
                    break;
            }
            break;
        case ST_DANCE:
            sWork->dancePending = TRUE;
            return 3; /* script result 0 */
        case ST_EXIT:
            return 2; /* script result -1 */
    }
    return 0;
}

void DestroyRecycleShop(void)
{
    if (sWork != NULL) {
        CloseFile(sWork->portraits[0].faceFile);
        CloseFile(sWork->portraits[1].faceFile);
        if (!sWork->dancePending)
            FREE_AND_SET_NULL(sWork);
    }
}
