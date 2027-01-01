#include "global.h"
#include "globaldata.h"
#include "constants/emotions.h"
#include "constants/colors.h"
#include "constants/iq_skill.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "achievements.h"
#include "common_strings.h"
#include "data_serializer.h"
#ifdef SKY_STORY
#include "ground_lives.h"
#include "constants/ground_script_params.h"
#include "code_801B3C0.h"
#include "party_list_menu.h"
#endif
#include "input.h"
#include "items.h"
#include "dungeon_config.h"
#include "kecleon_bros4.h"
#include "memory.h"
#include "menu_input.h"
#include "moves.h"
#include "music_util.h"
#include "other_random.h"
#include "pokemon.h"
#include "pokemon_3.h"
#include "random.h"
#include "runtime.h"
#include "spinda_cafe.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"

EWRAM_DATA struct SpindaCafeData gSpindaCafeData = {0};

#ifdef SKY_STORY
#define JUICE_TEXT(sky, red) (sky)
#else
#define JUICE_TEXT(sky, red) (red)
#endif

enum { JUICE_YES = 1, JUICE_NO };

enum JuiceMenuActions {
    JUICE_CANCEL = 1,
    JUICE_MIX,
    JUICE_INFO,
};

enum JuiceStates {
    JUICE_INIT,
    JUICE_MAIN_PROMPT,
    JUICE_MAIN_MENU,
    JUICE_INFO_DLG,
    JUICE_NO_FOOD,
    JUICE_PICK_ITEM_DLG,
    JUICE_PICK_ITEM,
    JUICE_NOT_FOOD,
    JUICE_PICK_MON_DLG,
    JUICE_PICK_MON,
    JUICE_MIXING,
    JUICE_ORDERED,   /* hand back to the script: Spinda dances, then JUICE_SERVE */
    JUICE_SERVING,
    JUICE_DRANK_SYS,
    JUICE_SPINDA_REACT,
    JUICE_STAT_SYS,
    JUICE_IQ_SKILL,
    JUICE_BYE,
    JUICE_EXIT,
#ifdef SKY_STORY
    JUICE_ITEM_MENU,   /* Give / Info / Exit on the item picked in the list */
    JUICE_ITEM_INFO,
    JUICE_MON_MENU,    /* Drink / Summary / Moves / Check IQ / Exit */
    JUICE_CONFIRM,     /* "Use X to make a drink for NAME?" */
    JUICE_OTHER_ITEM,  /* said No */
    JUICE_FLAVOR,
    JUICE_FELT_HAPPY,
#endif
};

typedef struct SpindaJuiceBarWork
{
    s32 currState;
    s32 fallbackState;
    u32 menuAction;
    s32 itemIndex;
    Item item;
    s32 monCount;
    Pokemon *teamMons[MAX_TEAM_MEMBERS];
    MenuItem menuItems[8];
    u16 menuRestrict[8];
    MonPortraitMsg monPortrait;
    MonPortraitMsg *monPortraitPtr;
    WindowTemplates windows;
    bool8 goodFeeling;
    bool8 miracleFeeling;
    bool8 wasGummi;
    s32 iqGain;
    u8 reactEmotion;
    Pokemon *drinkMon;
    u8 iqSkillPre[NUM_IQ_SKILLS];
    u8 iqSkillPost[NUM_IQ_SKILLS];
    s32 availIQSkillPre;
    s32 availIQSkillPost;
    s32 nextIqSkillCheck;
    u8 msgKinds[8];
    u8 msgAmounts[8];
    s32 msgCount;
    s32 msgIndex;
    bool8 servePending; /* drink applied; kept alive until JUICE_SERVE shows it */
#ifdef SKY_STORY
    bool8 welcomed;
    u8 drinkName;
    u8 flavor;
    MenuStruct submenu;
#endif
} SpindaJuiceBarWork;

enum JuiceMsgKind {
    JUICE_MSG_ATK,
    JUICE_MSG_SPATK,
    JUICE_MSG_DEF,
    JUICE_MSG_SPDEF,
    JUICE_MSG_ALL,
    JUICE_MSG_HP,
    JUICE_MSG_LEVEL,
    JUICE_MSG_GINSENG,
};

static EWRAM_INIT SpindaJuiceBarWork *sJuiceWork = {NULL};

#include "data/spinda_cafe.h"
#include "data/spinda_juice_effects.h"
#ifdef SKY_STORY
#include "data/sky_spinda_juice.h"
#endif

static void UpdateJuiceState(u32 newState);
static void SetupJuiceWindows(void);
static void UpdateJuiceDialogue(void);
static void BuildJuiceMainMenu(void);
static void BuildJuiceMonMenu(void);
static void HandleJuiceMainMenu(void);
static void HandleJuiceMonMenu(void);
static void HandleJuiceItemPick(void);
static void ApplyJuiceDrink(Pokemon *mon);
static void SetSpindaEmotion(u8 emotion);
#ifdef SKY_STORY
static void SetSpindaJoy(bool8 on);
static void UpdateSpindaHop(void);
#else
#define SetSpindaJoy(on)
#define UpdateSpindaHop()
#endif
static void QueueJuiceMsg(u8 kind, u8 amount);
static void AddJuiceHP(Pokemon *mon, s32 amount);
static void AddJuiceIQ(Pokemon *mon, s32 amount);
static bool8 AddJuiceOffense(Pokemon *mon, s32 which, s32 amount);
static bool8 BoostRandomOffense(Pokemon *mon, s32 amount);
static bool8 ApplyJoySeedLevelUp(Pokemon *mon);
static bool8 ApplyGinsengBoost(Pokemon *mon);
static void ApplyPermanentJuiceEffect(Pokemon *mon, ItemId itemId);
static void ApplyMiracleBonus(Pokemon *mon);
static void ShowNextStatSystemMessage(void);
static void ShowNextIqSkillMessage(void);
static bool8 IsJuiceFoodItem(ItemId itemId);
static bool8 TeamHasJuiceFood(void);
static void CollectTeamMons(void);

void InitSpindaCafe(void)
{
    /* EWRAM BSS / DATA already zeroed; keep API for parity with achievements. */
}

void ResetSpindaCafeData(void)
{
    MemoryFill8(&gSpindaCafeData, 0, sizeof(gSpindaCafeData));
}

u8 GetSpindaCafeCatalogTier(void)
{
    u16 n = gSpindaCafeData.itemsRecycled;
    u8 tier = 1;

    if (n >= 8)
        tier = 2;
    if (n >= 24)
        tier = 3;
    if (n >= 48)
        tier = 4;
    return tier;
}

void NoteSpindaCafeItemsRecycled(u16 count)
{
    u32 sum = gSpindaCafeData.itemsRecycled + count;

    if (sum > 0xFFFF)
        sum = 0xFFFF;
    gSpindaCafeData.itemsRecycled = sum;
    gSpindaCafeData.catalogTier = GetSpindaCafeCatalogTier();
}

u32 SaveSpindaCafeData(u8 *buffer, u32 bufLen)
{
    DataSerializer seri;

    InitBitWriter(&seri, buffer, bufLen);
    WriteBits(&seri, &gSpindaCafeData.itemsRecycled, 16);
    WriteBits(&seri, &gSpindaCafeData.catalogTier, 8);
    WriteBits(&seri, &gSpindaCafeData.ticketType, 8);
#ifdef SKY_STORY
    WriteBits(&seri, &gSpindaCafeData.offer, 8);
    WriteBits(&seri, &gSpindaCafeData.offerDay, 16);
#endif
    FinishBitSerializer(&seri);
    return seri.count;
}

u32 RestoreSpindaCafeData(u8 *buffer, u32 bufLen)
{
    DataSerializer seri;

    ResetSpindaCafeData();
    InitBitReader(&seri, buffer, bufLen);
    ReadBits(&seri, &gSpindaCafeData.itemsRecycled, 16);
    ReadBits(&seri, &gSpindaCafeData.catalogTier, 8);
    ReadBits(&seri, &gSpindaCafeData.ticketType, 8);
#ifdef SKY_STORY
    ReadBits(&seri, &gSpindaCafeData.offer, 8);
    ReadBits(&seri, &gSpindaCafeData.offerDay, 16);
#endif
    FinishBitSerializer(&seri);
    if (gSpindaCafeData.catalogTier == 0)
        gSpindaCafeData.catalogTier = GetSpindaCafeCatalogTier();
    return seri.count;
}

static bool8 IsJuiceFoodItem(ItemId itemId)
{
    u8 cat;

    if (itemId == ITEM_NOTHING)
        return FALSE;
    if (IsGummiItem(itemId))
        return TRUE;
    cat = GetItemCategory(itemId);
    return cat == CATEGORY_BERRIES_SEEDS_VITAMINS || cat == CATEGORY_FOOD_GUMMIES;
}

static bool8 TeamHasJuiceFood(void)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        if (ItemExists(&gTeamInventoryRef->teamItems[i])
            && IsJuiceFoodItem(gTeamInventoryRef->teamItems[i].id))
            return TRUE;
    }
    return FALSE;
}

static void CollectTeamMons(void)
{
    s32 i;

    sJuiceWork->monCount = 0;
    for (i = 0; i < NUM_MONSTERS && sJuiceWork->monCount < MAX_TEAM_MEMBERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];

        if (PokemonExists(mon) && PokemonIsOnTeam(mon))
            sJuiceWork->teamMons[sJuiceWork->monCount++] = mon;
    }
}

static void OpenSpindaPortrait(void)
{
    OpenedFile *faceFile;
    u8 *monName;

    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, MONSTER_SPINDA);
    CopyYellowMonsterNametoBuffer(gFormatBuffer_Monsters[7], MONSTER_SPINDA);
    monName = GetMonSpecies(MONSTER_SPINDA);
    strcpy(gFormatBuffer_Monsters[6], monName);

    sJuiceWork->monPortraitPtr = &sJuiceWork->monPortrait;
    faceFile = GetDialogueSpriteDataPtr(MONSTER_SPINDA);
    sJuiceWork->monPortrait.faceFile = faceFile;
    sJuiceWork->monPortrait.faceData = (PortraitGfx *)faceFile->data;
    sJuiceWork->monPortrait.spriteId = 0;
    sJuiceWork->monPortrait.flip = FALSE;
    sJuiceWork->monPortrait.unkE = 0;
    sJuiceWork->monPortrait.pos.x = 2;
    sJuiceWork->monPortrait.pos.y = 8;
}

/* SPECIAL_TEXT_SPINDA_JUICE_BAR: welcome + menu. Result 0 = a drink was
 * ordered (the café script plays Spinda's dance, then JUICE_SERVE); -1 = left. */
bool8 CreateSpindaJuiceBar(s32 mode)
{
    (void)mode;
    if (!gRuntimeConfig.spinda_cafe)
        return FALSE;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    if (sJuiceWork != NULL)
        FREE_AND_SET_NULL(sJuiceWork); /* stale order (script never served it) */
    sJuiceWork = MemoryAlloc(sizeof(SpindaJuiceBarWork), MEMALLOC_GROUP_8);
    MemoryFill8(sJuiceWork, 0, sizeof(SpindaJuiceBarWork));
    sJuiceWork->menuAction = JUICE_MIX;
    OpenSpindaPortrait();

    CollectTeamMons();
    UpdateJuiceState(JUICE_INIT);
    return TRUE;
}

/* SPECIAL_TEXT_SPINDA_JUICE_SERVE: results of the order, then the menu again
 * (same results as JUICE_BAR). */
bool8 CreateSpindaJuiceServe(void)
{
    if (!gRuntimeConfig.spinda_cafe || sJuiceWork == NULL || !sJuiceWork->servePending)
        return FALSE;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    sJuiceWork->servePending = FALSE;
    OpenSpindaPortrait();
    /* Shared format buffers may have been reused while Spinda danced. */
    PrintColoredPokeNameToBuffer(gFormatBuffer_Names[0], sJuiceWork->drinkMon, COLOR_CYAN);
    UpdateJuiceState(JUICE_SERVING);
    return TRUE;
}

#ifdef SKY_STORY
static void BuildJuiceYesNoMenu(void)
{
    MemoryFill16(sJuiceWork->menuRestrict, 0, sizeof(sJuiceWork->menuRestrict));
    sJuiceWork->menuItems[0].text = gCommonYes[0];
    sJuiceWork->menuItems[0].menuAction = JUICE_YES;
    sJuiceWork->menuItems[1].text = gCommonNo[0];
    sJuiceWork->menuItems[1].menuAction = JUICE_NO;
    sJuiceWork->menuItems[2].text = NULL;
    sJuiceWork->menuItems[2].menuAction = JUICE_NO;
}

enum JuiceItemMenuActions { ITEM_MENU_EXIT = 1, ITEM_MENU_GIVE, ITEM_MENU_INFO };

/* EoS's item submenu beside the list; the list window stays up. */
static void OpenJuiceItemMenu(void)
{
    s32 n;
    static const u8 *const sTexts[] = {sSkyGive, NULL, sSkyExit};

    sJuiceWork->currState = JUICE_ITEM_MENU;
    MemoryFill16(sJuiceWork->menuRestrict, 0, sizeof(sJuiceWork->menuRestrict));
    for (n = 0; n < 3; n++) {
        sJuiceWork->menuItems[n].text = n == 1 ? gCommonInfo[0] : sTexts[n];
        sJuiceWork->menuItems[n].menuAction = n == 0 ? ITEM_MENU_GIVE : n == 1 ? ITEM_MENU_INFO : ITEM_MENU_EXIT;
    }
    sJuiceWork->menuItems[n].text = NULL;
    sJuiceWork->menuItems[n].menuAction = ITEM_MENU_EXIT;

    RestoreSavedWindows(&sJuiceWork->windows);
    sJuiceWork->windows.id[2] = sSkyItemMenuWin;
    ResetUnusedInputStruct();
    ShowWindows(&sJuiceWork->windows, TRUE, TRUE);
    sub_801A9E0(); /* ShowWindows cleared the list */
    sub_8012D60(&sJuiceWork->submenu, sJuiceWork->menuItems, NULL, sJuiceWork->menuRestrict, ITEM_MENU_GIVE, 2);
}

static void HandleJuiceItemMenu(void)
{
    s32 menuAction = 0;

    sub_801A6E8(FALSE);
    if (sub_8012FD8(&sJuiceWork->submenu) == 0)
        sub_8013114(&sJuiceWork->submenu, &menuAction);
    if (menuAction == 0)
        return;

    sub_801A928();
    switch (menuAction) {
        case ITEM_MENU_GIVE:
            if (!IsJuiceFoodItem(sJuiceWork->item.id))
                UpdateJuiceState(JUICE_NOT_FOOD);
            else if (sJuiceWork->monCount <= 0)
                UpdateJuiceState(JUICE_MAIN_PROMPT);
            else
                UpdateJuiceState(JUICE_PICK_MON_DLG);
            break;
        case ITEM_MENU_INFO:
            UpdateJuiceState(JUICE_ITEM_INFO);
            break;
        default:
            UpdateJuiceState(JUICE_PICK_ITEM);
            break;
    }
}

static void HandleJuiceMonActions(void)
{
    bool8 drink;

    switch (sub_8025F68()) {
        case 2:
        case 3:
            drink = SkyPartyListMenuDrinkChosen();
            CleanPartyListMenu();
            UpdateJuiceState(drink ? JUICE_CONFIRM : JUICE_PICK_MON_DLG);
            break;
    }
}

static void HandleJuiceConfirm(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction == JUICE_YES) {
        ApplyJuiceDrink(sJuiceWork->drinkMon);
        UpdateJuiceState(JUICE_MIXING);
    }
    else {
        UpdateJuiceState(JUICE_OTHER_ITEM);
    }
}
#endif

u32 SpindaJuiceBarCallback(void)
{
    UpdateSpindaHop();
    switch (sJuiceWork->currState) {
        case JUICE_MAIN_PROMPT:
            HandleJuiceMainMenu();
            break;
        case JUICE_PICK_MON_DLG:
            HandleJuiceMonMenu();
            break;
        case JUICE_PICK_ITEM:
            HandleJuiceItemPick();
            break;
#ifdef SKY_STORY
        case JUICE_ITEM_MENU:
            HandleJuiceItemMenu();
            break;
        case JUICE_ITEM_INFO:
            switch (sub_801B410()) {
                case 2:
                case 3:
                    FreeItemDescriptionWindow();
                    UpdateJuiceState(JUICE_PICK_ITEM);
                    break;
            }
            break;
        case JUICE_MON_MENU:
            HandleJuiceMonActions();
            break;
        case JUICE_CONFIRM:
            HandleJuiceConfirm();
            break;
#endif
        case JUICE_ORDERED:
            return 3; /* script result 0: dance, then serve */
        case JUICE_EXIT:
            return 2; /* script result -1 */
        default: {
            s32 tmp;

            if (sub_80144A4(&tmp) == 0)
                UpdateJuiceState(sJuiceWork->fallbackState);
            break;
        }
    }
    return 0;
}

void DestroySpindaJuiceBar(void)
{
    if (sJuiceWork != NULL) {
        CloseFile(sJuiceWork->monPortrait.faceFile);
        if (!sJuiceWork->servePending)
            FREE_AND_SET_NULL(sJuiceWork);
    }
}

static void UpdateJuiceState(u32 newState)
{
    sJuiceWork->currState = newState;
    SetupJuiceWindows();
    UpdateJuiceDialogue();
}

static void SetupJuiceWindows(void)
{
    s32 i;

    RestoreSavedWindows(&sJuiceWork->windows);
    for (i = 0; i < 4; i++)
        sJuiceWork->windows.id[i] = sSpindaCafeDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(&sJuiceWork->windows, TRUE, TRUE);
}

static void BuildJuiceMainMenu(void)
{
    s32 n = 0;

    MemoryFill16(sJuiceWork->menuRestrict, 0, sizeof(sJuiceWork->menuRestrict));
    sJuiceWork->menuItems[n].text = JUICE_TEXT(sSkyOrder, sMixDrink);
    sJuiceWork->menuItems[n].menuAction = JUICE_MIX;
    n++;
    sJuiceWork->menuItems[n].text = gCommonInfo[0];
    sJuiceWork->menuItems[n].menuAction = JUICE_INFO;
    n++;
    sJuiceWork->menuItems[n].text = gCommonCancel[0];
    sJuiceWork->menuItems[n].menuAction = JUICE_CANCEL;
    n++;
    sJuiceWork->menuItems[n].text = NULL;
    sJuiceWork->menuItems[n].menuAction = JUICE_CANCEL;
}

static void BuildJuiceMonMenu(void)
{
    s32 i;
    s32 n = 0;

    MemoryFill16(sJuiceWork->menuRestrict, 0, sizeof(sJuiceWork->menuRestrict));
    for (i = 0; i < sJuiceWork->monCount; i++) {
        PrintColoredPokeNameToBuffer(gFormatBuffer_Names[i], sJuiceWork->teamMons[i], COLOR_WHITE_2);
        sJuiceWork->menuItems[n].text = gFormatBuffer_Names[i];
        sJuiceWork->menuItems[n].menuAction = i + 10;
        n++;
    }
    sJuiceWork->menuItems[n].text = gCommonCancel[0];
    sJuiceWork->menuItems[n].menuAction = JUICE_CANCEL;
    n++;
    sJuiceWork->menuItems[n].text = NULL;
    sJuiceWork->menuItems[n].menuAction = JUICE_CANCEL;
}

#ifdef SKY_STORY
/* A good drink (EoS s30a0701 case 60): Spinda jumps twice on the spot and
 * stays joyous (the overhead effect) until the menu returns. */
#define SPINDA_HOP_FRAMES 16
static EWRAM_DATA u8 sSpindaHop = 0;

static void SetSpindaJoy(bool8 on)
{
    if (on) {
        GroundLives_SetSpeciesEmote(MONSTER_SPINDA, EMOTION_EFFECT_SMILE);
        sSpindaHop = SPINDA_HOP_FRAMES * 2;
    }
    else {
        GroundLives_SetSpeciesEmote(MONSTER_SPINDA, EMOTION_EFFECT_NONE);
        GroundLives_SetSpeciesHeight(MONSTER_SPINDA, 0);
        sSpindaHop = 0;
    }
}

static void UpdateSpindaHop(void)
{
    s32 t, half;

    if (sSpindaHop == 0)
        return;
    sSpindaHop--;
    half = SPINDA_HOP_FRAMES / 2;
    t = sSpindaHop % SPINDA_HOP_FRAMES;
    /* up and down 8 px */
    GroundLives_SetSpeciesHeight(MONSTER_SPINDA, (t < half ? t : SPINDA_HOP_FRAMES - t) * 0x100);
}
#endif

static void SetSpindaEmotion(u8 emotion)
{
    if (IsPokemonDialogueSpriteAvail(MONSTER_SPINDA, emotion))
        sJuiceWork->monPortrait.spriteId = emotion;
    else
        sJuiceWork->monPortrait.spriteId = EMOTION_NORMAL;
}

static void QueueJuiceMsg(u8 kind, u8 amount)
{
    if (sJuiceWork->msgCount >= (s32)ARRAY_COUNT(sJuiceWork->msgKinds))
        return;
    sJuiceWork->msgKinds[sJuiceWork->msgCount] = kind;
    sJuiceWork->msgAmounts[sJuiceWork->msgCount] = amount;
    sJuiceWork->msgCount++;
}

static void AddJuiceHP(Pokemon *mon, s32 amount)
{
    s32 before = mon->pokeHP;

    if (amount <= 0)
        return;
    mon->pokeHP += amount;
    if (mon->pokeHP > 999)
        mon->pokeHP = 999;
    if (mon->pokeHP > before)
        QueueJuiceMsg(JUICE_MSG_HP, mon->pokeHP - before);
}

static void AddJuiceIQ(Pokemon *mon, s32 amount)
{
    if (amount <= 0)
        return;
    if (mon->IQ >= 999)
        return;
    mon->IQ += amount;
    if (mon->IQ > 999)
        mon->IQ = 999;
}

static bool8 AddJuiceOffense(Pokemon *mon, s32 which, s32 amount)
{
    s32 before;
    s32 after;
    u8 *stat;
    u8 msgKind;

    if (amount <= 0)
        return FALSE;

    switch (which) {
        case 0:
            stat = &mon->offense.att[OFFENSE_NRM];
            msgKind = JUICE_MSG_ATK;
            break;
        case 1:
            stat = &mon->offense.att[OFFENSE_SP];
            msgKind = JUICE_MSG_SPATK;
            break;
        case 2:
            stat = &mon->offense.def[OFFENSE_NRM];
            msgKind = JUICE_MSG_DEF;
            break;
        default:
            stat = &mon->offense.def[OFFENSE_SP];
            msgKind = JUICE_MSG_SPDEF;
            break;
    }

    before = *stat;
    after = before + amount;
    if (after > 255)
        after = 255;
    *stat = after;
    if (after > before) {
        QueueJuiceMsg(msgKind, after - before);
        return TRUE;
    }
    return FALSE;
}

static bool8 BoostRandomOffense(Pokemon *mon, s32 amount)
{
    s32 order[4];
    s32 i, j, t;

    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 3; i > 0; i--) {
        j = RandInt(i + 1);
        t = order[i];
        order[i] = order[j];
        order[j] = t;
    }

    for (i = 0; i < 4; i++) {
        if (AddJuiceOffense(mon, order[i], amount))
            return TRUE;
    }
    return FALSE;
}

static bool8 ApplyJoySeedLevelUp(Pokemon *mon)
{
    LevelData levelData;
    u16 learnedMoves[16];
    s32 movesCount;
    s32 i;
    s32 atk, spAtk, def, spDef;
    s32 newLevel;

    if (mon->level >= 100)
        return FALSE;

    newLevel = mon->level + 1;
    GetLvlUpEntry(&levelData, mon->speciesNum, newLevel);
    mon->level = newLevel;
    mon->currExp = levelData.expRequired;
    mon->pokeHP += levelData.gainHP;
    if (mon->pokeHP > 999)
        mon->pokeHP = 999;

    atk = mon->offense.att[0] + levelData.gainAtt[0];
    spAtk = mon->offense.att[1] + levelData.gainAtt[1];
    def = mon->offense.def[0] + levelData.gainDef[0];
    spDef = mon->offense.def[1] + levelData.gainDef[1];
    if (atk > 255) atk = 255;
    if (spAtk > 255) spAtk = 255;
    if (def > 255) def = 255;
    if (spDef > 255) spDef = 255;
    mon->offense.att[0] = atk;
    mon->offense.att[1] = spAtk;
    mon->offense.def[0] = def;
    mon->offense.def[1] = spDef;

    movesCount = GetMovesLearnedAtLevel(learnedMoves, mon->speciesNum, mon->level, 999);
    for (i = 0; i < movesCount; i++) {
        s32 moveSlot;

        for (moveSlot = 0; moveSlot < MAX_MON_MOVES; moveSlot++) {
            if (!MoveFlagExists(&mon->moves[moveSlot])) {
                InitZeroedPPPokemonMove(&mon->moves[moveSlot], learnedMoves[i]);
                break;
            }
        }
    }

#ifdef SKY_STORY
    QueueJuiceMsg(JUICE_MSG_LEVEL, mon->level);
#else
    QueueJuiceMsg(JUICE_MSG_LEVEL, 1);
#endif
    return TRUE;
}

static bool8 ApplyGinsengBoost(Pokemon *mon)
{
    s32 i;
    s32 moveBoost = 1;
    bool8 boosted = FALSE;

    if (RandInt(100) < gGinsengPlus3BoostChance)
        moveBoost = 3;

    for (i = 0; i < MAX_MON_MOVES; i++) {
        Move *move = &mon->moves[i];

        if (MoveFlagExists(move) && (move->moveFlags & MOVE_FLAG_SET)) {
            if (GetMoveBasePower(move) != 0) {
                s32 before = move->ginseng;
                s32 maxBoost = GetMoveMaxUpgradeLevel(move);

                move->ginseng += moveBoost;
                if (move->ginseng >= maxBoost)
                    move->ginseng = maxBoost;
                if (move->ginseng != before)
                    boosted = TRUE;
            }
        }
    }

    if (boosted)
        QueueJuiceMsg(JUICE_MSG_GINSENG, moveBoost);
    return boosted;
}

static void ApplyPermanentJuiceEffect(Pokemon *mon, ItemId itemId)
{
    Gummi gummi;

    if (IsGummiItem(itemId)) {
        sJuiceWork->wasGummi = TRUE;
        GetGummiItemStatBoost(mon, itemId, FALSE, &gummi);
        if (gummi.flags == 0) {
            BoostRandomOffense(mon, 1);
        }
        else if (gummi.flags == 0xF) {
            QueueJuiceMsg(JUICE_MSG_ALL, 1);
        }
        else {
            if (gummi.flags & 1)
                QueueJuiceMsg(JUICE_MSG_ATK, 1);
            if (gummi.flags & 2)
                QueueJuiceMsg(JUICE_MSG_SPATK, 1);
            if (gummi.flags & 4)
                QueueJuiceMsg(JUICE_MSG_DEF, 1);
            if (gummi.flags & 8)
                QueueJuiceMsg(JUICE_MSG_SPDEF, 1);
        }
        return;
    }

    switch (itemId) {
        case ITEM_PROTEIN:
            AddJuiceOffense(mon, 0, 3);
            break;
        case ITEM_CALCIUM:
            AddJuiceOffense(mon, 1, 3);
            break;
        case ITEM_IRON:
            AddJuiceOffense(mon, 2, 3);
            break;
        case ITEM_ZINC:
            AddJuiceOffense(mon, 3, 3);
            break;
        case ITEM_LIFE_SEED:
            AddJuiceHP(mon, 3);
            break;
        case ITEM_SITRUS_BERRY:
            AddJuiceHP(mon, 2);
            break;
        case ITEM_JOY_SEED:
            ApplyJoySeedLevelUp(mon);
            break;
        case ITEM_GINSENG:
            ApplyGinsengBoost(mon);
            break;
        default:
            break;
    }
}

static void ApplyMiracleBonus(Pokemon *mon)
{
    s32 amount = 2 + RandInt(4);
    s32 which = RandInt(6);

    switch (which) {
        case 0:
            AddJuiceHP(mon, amount);
            break;
        case 1:
            AddJuiceOffense(mon, 0, amount);
            break;
        case 2:
            AddJuiceOffense(mon, 1, amount);
            break;
        case 3:
            AddJuiceOffense(mon, 2, amount);
            break;
        case 4:
            AddJuiceOffense(mon, 3, amount);
            break;
        default:
            AddJuiceIQ(mon, amount);
            break;
    }
}

static void ApplyJuiceDrink(Pokemon *mon)
{
    s32 iqBefore;
    ItemId itemId;
    const JuiceGoodFeelingEntry *goodEntry = NULL;

    sJuiceWork->goodFeeling = FALSE;
    sJuiceWork->miracleFeeling = FALSE;
    sJuiceWork->wasGummi = FALSE;
    sJuiceWork->iqGain = 0;
    sJuiceWork->msgCount = 0;
    sJuiceWork->msgIndex = 0;
    sJuiceWork->reactEmotion = EMOTION_NORMAL;

    PrintColoredPokeNameToBuffer(gFormatBuffer_Names[0], mon, COLOR_CYAN);
    sJuiceWork->drinkMon = mon;
    iqBefore = mon->IQ;
    sJuiceWork->availIQSkillPre = GetNumAvailableIQSkills(sJuiceWork->iqSkillPre, mon->IQ);
    sJuiceWork->nextIqSkillCheck = 1;

    itemId = sJuiceWork->item.id;
    ApplyPermanentJuiceEffect(mon, itemId);

    /* Quality roll: miracle (~1%) beats good feeling. */
    if (JuiceItemAllowsMiracle(itemId) && RandInt(100) < 1) {
        sJuiceWork->miracleFeeling = TRUE;
        ApplyMiracleBonus(mon);
        sJuiceWork->reactEmotion = EMOTION_JOYOUS;
    }
    else if (!JuiceItemSkipsGoodFeeling(itemId)) {
        s32 goodChance = 0;

        if (IsGummiItem(itemId))
            goodChance = 25;
        else {
            goodEntry = FindJuiceGoodFeeling(itemId);
            if (goodEntry != NULL)
                goodChance = goodEntry->chance;
        }

        if (goodChance > 0 && RandInt(100) < goodChance) {
            sJuiceWork->goodFeeling = TRUE;
            if (IsGummiItem(itemId))
                AddJuiceIQ(mon, 2);
            else if (goodEntry != NULL) {
                AddJuiceIQ(mon, goodEntry->iqBonus);
                AddJuiceHP(mon, goodEntry->hpBonus);
            }
            sJuiceWork->reactEmotion = EMOTION_JOYOUS;
        }
        else if (sJuiceWork->wasGummi) {
            sJuiceWork->reactEmotion = EMOTION_JOYOUS;
        }
        else if (sJuiceWork->msgCount > 0 || mon->IQ != iqBefore) {
            sJuiceWork->reactEmotion = EMOTION_JOYOUS;
        }
        else {
            sJuiceWork->reactEmotion = EMOTION_NORMAL;
        }
    }
    else if (sJuiceWork->msgCount > 0 || mon->IQ != iqBefore) {
        sJuiceWork->reactEmotion = EMOTION_JOYOUS;
    }
    else {
        sJuiceWork->reactEmotion = EMOTION_NORMAL;
    }

    if (mon->IQ < 1)
        mon->IQ = 1;
    if (mon->IQ > 999)
        mon->IQ = 999;
    sJuiceWork->iqGain = mon->IQ - iqBefore;
    if (sJuiceWork->iqGain < 0)
        sJuiceWork->iqGain = 0;
    sJuiceWork->availIQSkillPost = GetNumAvailableIQSkills(sJuiceWork->iqSkillPost, mon->IQ);
#ifdef SKY_STORY
    sJuiceWork->drinkName = RandInt(ARRAY_COUNT(sSkyDrinkNames));
    sJuiceWork->flavor = RandInt(ARRAY_COUNT(sSkyFlavors));
#endif
    ShiftItemsDownFrom(sJuiceWork->itemIndex);
}

static void ShowNextStatSystemMessage(void)
{
    sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;

    while (sJuiceWork->msgIndex < sJuiceWork->msgCount) {
        u8 kind = sJuiceWork->msgKinds[sJuiceWork->msgIndex];
        u8 amount = sJuiceWork->msgAmounts[sJuiceWork->msgIndex];

        sJuiceWork->msgIndex++;
        gFormatArgs[0] = amount;

        if (sJuiceWork->msgIndex < sJuiceWork->msgCount || sJuiceWork->iqGain > 0)
            sJuiceWork->fallbackState = JUICE_STAT_SYS;

        switch (kind) {
            case JUICE_MSG_ALL:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_ALL, SPINDA_PLUS_ALL), 0, NULL, 0x301);
                return;
            case JUICE_MSG_ATK:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_ATK, SPINDA_PLUS_ATK), 0, NULL, 0x301);
                return;
            case JUICE_MSG_SPATK:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_SPATK, SPINDA_PLUS_SPATK), 0, NULL, 0x301);
                return;
            case JUICE_MSG_DEF:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_DEF, SPINDA_PLUS_DEF), 0, NULL, 0x301);
                return;
            case JUICE_MSG_SPDEF:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_SPDEF, SPINDA_PLUS_SPDEF), 0, NULL, 0x301);
                return;
            case JUICE_MSG_HP:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_PLUS_HP, SPINDA_PLUS_HP), 0, NULL, 0x301);
                return;
            case JUICE_MSG_LEVEL:
                CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_LEVEL, SPINDA_LEVEL_UP), 0, NULL, 0x301);
                return;
            case JUICE_MSG_GINSENG:
                #ifdef SKY_STORY
                if (amount >= 3)
                    CreateDialogueBoxAndPortrait(SKY_JUICE_MOVE_LUCKY, 0, NULL, 0x301);
                else
                    CreateDialogueBoxAndPortrait(SKY_JUICE_MOVE, 0, NULL, 0x301);
#else
                CreateDialogueBoxAndPortrait(SPINDA_GINSENG, 0, NULL, 0x301);
#endif
                return;
        }
    }

    if (sJuiceWork->iqGain > 0) {
#ifdef SKY_STORY
        const u8 *iqText = SKY_JUICE_IQ_SLIGHT;

        if (sJuiceWork->iqGain >= 8)
            iqText = SKY_JUICE_IQ_HUGE;
        else if (sJuiceWork->iqGain >= 5)
            iqText = SKY_JUICE_IQ_BIG;
        else if (sJuiceWork->iqGain >= 3)
            iqText = SKY_JUICE_IQ_UP;
#else
        const u8 *iqText = SPINDA_IQ_UP;
#endif
        sJuiceWork->iqGain = 0;
        sJuiceWork->nextIqSkillCheck = 1;
        sJuiceWork->fallbackState = JUICE_IQ_SKILL;
        CreateDialogueBoxAndPortrait(iqText, 0, NULL, 0x101);
        return;
    }

    UpdateJuiceState(JUICE_MAIN_PROMPT);
}

/* Same pattern as town gummi feeding (code_80227B8): announce each newly available skill. */
static void ShowNextIqSkillMessage(void)
{
    s32 i;

    sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;

    while (sJuiceWork->nextIqSkillCheck < NUM_IQ_SKILLS) {
        u8 skill = sJuiceWork->nextIqSkillCheck;
        bool8 hadBefore = FALSE;
        bool8 hasNow = FALSE;

        for (i = 0; i < sJuiceWork->availIQSkillPre; i++) {
            if (sJuiceWork->iqSkillPre[i] == skill) {
                hadBefore = TRUE;
                break;
            }
        }
        for (i = 0; i < sJuiceWork->availIQSkillPost; i++) {
            if (sJuiceWork->iqSkillPost[i] == skill) {
                hasNow = TRUE;
                break;
            }
        }

        sJuiceWork->nextIqSkillCheck++;
        if (hadBefore != hasNow) {
            sJuiceWork->fallbackState = JUICE_IQ_SKILL;
            /* Plain name so only the skill is cyan-highlighted. */
            if (sJuiceWork->drinkMon != NULL)
                PrintPokeNameToBuffer(gFormatBuffer_Names[0], sJuiceWork->drinkMon);
            strcpy(gFormatBuffer_Items[1], GetIQSkillName(skill));
            PlaySound(203);
            CreateDialogueBoxAndPortrait(JUICE_TEXT(SKY_JUICE_IQ_LEARNED, SPINDA_IQ_LEARNED), 0, NULL, 0x101);
            return;
        }
    }

    UpdateJuiceState(JUICE_MAIN_PROMPT);
}

static void UpdateJuiceDialogue(void)
{
    switch (sJuiceWork->currState) {
        case JUICE_INIT:
#ifdef SKY_STORY
            /* EoS greets with the menu already open */
            UpdateJuiceState(JUICE_MAIN_PROMPT);
            break;
#endif
            SetSpindaEmotion(EMOTION_NORMAL);
            sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;
            CreateDialogueBoxAndPortrait(SPINDA_WELCOME, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_MAIN_PROMPT:
            SetSpindaEmotion(EMOTION_NORMAL);
            SetSpindaJoy(FALSE);
            BuildJuiceMainMenu();
#ifdef SKY_STORY
            CreateMenuDialogueBoxAndPortrait(sJuiceWork->welcomed ? SPINDA_HOW_MAY : SPINDA_WELCOME, 0,
                sJuiceWork->menuAction, sJuiceWork->menuItems, sJuiceWork->menuRestrict, 4, 0,
                sJuiceWork->monPortraitPtr, 0xC);
            sJuiceWork->welcomed = TRUE;
#else
            CreateMenuDialogueBoxAndPortrait(SPINDA_HOW_MAY, 0, sJuiceWork->menuAction,
                sJuiceWork->menuItems, sJuiceWork->menuRestrict, 4, 0, sJuiceWork->monPortraitPtr, 0xC);
#endif
            break;
        case JUICE_INFO_DLG:
            SetSpindaEmotion(EMOTION_NORMAL);
            sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;
            CreateDialogueBoxAndPortrait(SPINDA_INFO, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_NO_FOOD:
            SetSpindaEmotion(EMOTION_WORRIED);
            sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;
            CreateDialogueBoxAndPortrait(SPINDA_NO_FOOD, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_PICK_ITEM_DLG:
            SetSpindaEmotion(EMOTION_NORMAL);
            sJuiceWork->fallbackState = JUICE_PICK_ITEM;
            CreateDialogueBoxAndPortrait(SPINDA_PICK_ITEM, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_PICK_ITEM:
            sub_801A5D8(1, 3, NULL, 10);
            sub_801A8D0(TRUE);
            break;
        case JUICE_NOT_FOOD:
            SetSpindaEmotion(EMOTION_NORMAL);
            sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;
            CreateDialogueBoxAndPortrait(SPINDA_NOT_FOOD, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_PICK_MON_DLG:
            SetSpindaEmotion(EMOTION_NORMAL);
            BuildJuiceMonMenu();
            CreateMenuDialogueBoxAndPortrait(SPINDA_PICK_MON, 0, 10,
                sJuiceWork->menuItems, sJuiceWork->menuRestrict, 4, 0, sJuiceWork->monPortraitPtr, 0xC);
            break;
        case JUICE_MIXING:
            /* The café script's Spinda dance shows EoS's Added/shake/stir lines. */
            SetSpindaEmotion(EMOTION_JOYOUS);
            sJuiceWork->servePending = TRUE;
            sJuiceWork->fallbackState = JUICE_ORDERED;
            sub_8090E14(gFormatBuffer_Items[0], &sJuiceWork->item, 0);
            break;
        case JUICE_SERVING:
#ifdef SKY_STORY
            /* EoS has no "Ta-da!": a good feeling (or the miracle) comes first */
            sJuiceWork->fallbackState = JUICE_DRANK_SYS;
            if (sJuiceWork->miracleFeeling) {
                SetSpindaEmotion(EMOTION_JOYOUS);
                CreateDialogueBoxAndPortrait(SPINDA_REACT_MIRACLE, 0, sJuiceWork->monPortraitPtr, 0x10D);
            }
            else if (sJuiceWork->goodFeeling) {
                SetSpindaEmotion(EMOTION_JOYOUS);
                CreateDialogueBoxAndPortrait(SKY_JUICE_GOOD_FEELING, 0, sJuiceWork->monPortraitPtr, 0x10D);
            }
            else {
                UpdateJuiceState(JUICE_DRANK_SYS);
            }
            break;
#endif
            SetSpindaEmotion(EMOTION_JOYOUS);
            sJuiceWork->fallbackState = JUICE_DRANK_SYS;
            CreateDialogueBoxAndPortrait(SPINDA_SERVE, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_DRANK_SYS:
            /* System narration — no Spinda portrait. */
#ifdef SKY_STORY
        {
            u8 item[FORMAT_BUFFER_LEN];

            strcpy(item, gFormatBuffer_Items[0]);
            sprintfStatic(gFormatBuffer_Items[0], sSkyDrinkNames[sJuiceWork->drinkName], item);
            SetSpindaJoy(sJuiceWork->reactEmotion == EMOTION_JOYOUS);
            sJuiceWork->fallbackState = JUICE_FLAVOR;
            if (sJuiceWork->miracleFeeling)
                CreateDialogueBoxAndPortrait(SKY_JUICE_MIRACLE_DRANK, 0, NULL, 0x101);
            else
                CreateDialogueBoxAndPortrait(SKY_JUICE_DRANK, 0, NULL, 0x101);
            break;
        }
#endif
            sJuiceWork->fallbackState = JUICE_SPINDA_REACT;
            CreateDialogueBoxAndPortrait(SPINDA_DRANK_SYS, 0, NULL, 0x101);
            break;
#ifdef SKY_STORY
        case JUICE_FLAVOR:
            if (sJuiceWork->msgCount > 0 || sJuiceWork->iqGain > 0)
                sJuiceWork->fallbackState = JUICE_STAT_SYS;
            else
                sJuiceWork->fallbackState = JUICE_FELT_HAPPY;
            if (sJuiceWork->miracleFeeling)
                CreateDialogueBoxAndPortrait(SKY_JUICE_MIRACLE_AFTER, 0, NULL, 0x101);
            else
                CreateDialogueBoxAndPortrait(sSkyFlavors[sJuiceWork->flavor], 0, NULL, 0x101);
            break;
        case JUICE_FELT_HAPPY:
            sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;
            CreateDialogueBoxAndPortrait(SKY_JUICE_FELT_HAPPY, 0, NULL, 0x101);
            break;
        case JUICE_ITEM_INFO:
            InitItemDescriptionWindow(&sJuiceWork->item);
            break;
        case JUICE_MON_MENU:
            CreatePartyListMenu(sJuiceWork->drinkMon);
            SkyPartyListMenuDrinkMode();
            break;
        case JUICE_CONFIRM:
            SetSpindaEmotion(EMOTION_NORMAL);
            sub_8090E14(gFormatBuffer_Items[0], &sJuiceWork->item, 0);
            PrintColoredPokeNameToBuffer(gFormatBuffer_Names[0], sJuiceWork->drinkMon, COLOR_CYAN);
            BuildJuiceYesNoMenu();
            CreateMenuDialogueBoxAndPortrait(SKY_JUICE_CONFIRM, 0, JUICE_YES,
                sJuiceWork->menuItems, sJuiceWork->menuRestrict, 4, 0, sJuiceWork->monPortraitPtr, 0xC);
            break;
        case JUICE_OTHER_ITEM:
            SetSpindaEmotion(EMOTION_NORMAL);
            sJuiceWork->fallbackState = JUICE_PICK_ITEM;
            CreateDialogueBoxAndPortrait(SPINDA_NOT_FOOD, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
#endif
        case JUICE_SPINDA_REACT:
            SetSpindaEmotion(sJuiceWork->reactEmotion);
            SetSpindaJoy(sJuiceWork->reactEmotion == EMOTION_JOYOUS);
            if (sJuiceWork->msgCount > 0 || sJuiceWork->iqGain > 0)
                sJuiceWork->fallbackState = JUICE_STAT_SYS;
            else
                sJuiceWork->fallbackState = JUICE_MAIN_PROMPT;

            if (sJuiceWork->miracleFeeling)
                CreateDialogueBoxAndPortrait(SPINDA_REACT_MIRACLE, 0, sJuiceWork->monPortraitPtr, 0x10D);
            else if (sJuiceWork->goodFeeling)
                CreateDialogueBoxAndPortrait(SPINDA_REACT_GOOD, 0, sJuiceWork->monPortraitPtr, 0x10D);
            else if (sJuiceWork->wasGummi)
                CreateDialogueBoxAndPortrait(SPINDA_REACT_GUMMI, 0, sJuiceWork->monPortraitPtr, 0x10D);
            else if (sJuiceWork->msgCount > 0 || sJuiceWork->iqGain > 0)
                CreateDialogueBoxAndPortrait(SPINDA_REACT_OK, 0, sJuiceWork->monPortraitPtr, 0x10D);
            else
                CreateDialogueBoxAndPortrait(SPINDA_REACT_NOTHING, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_STAT_SYS:
            ShowNextStatSystemMessage();
            break;
        case JUICE_IQ_SKILL:
            ShowNextIqSkillMessage();
            break;
        case JUICE_BYE:
            SetSpindaEmotion(EMOTION_JOYOUS);
            sJuiceWork->fallbackState = JUICE_EXIT;
            CreateDialogueBoxAndPortrait(SPINDA_BYE, 0, sJuiceWork->monPortraitPtr, 0x10D);
            break;
        case JUICE_MAIN_MENU:
        case JUICE_PICK_MON:
        case JUICE_ORDERED:
        case JUICE_EXIT:
        default:
            break;
    }
}

static void HandleJuiceMainMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;

    sJuiceWork->menuAction = menuAction;
    switch (menuAction) {
        case JUICE_CANCEL:
            UpdateJuiceState(JUICE_BYE);
            break;
        case JUICE_INFO:
            UpdateJuiceState(JUICE_INFO_DLG);
            break;
        case JUICE_MIX:
            if (!TeamHasJuiceFood())
                UpdateJuiceState(JUICE_NO_FOOD);
            else
                UpdateJuiceState(JUICE_PICK_ITEM_DLG);
            break;
    }
}

static void HandleJuiceItemPick(void)
{
    switch (sub_801A6E8(TRUE)) {
        case 3: {
            sJuiceWork->itemIndex = sub_801A8AC();
            sJuiceWork->item = gTeamInventoryRef->teamItems[sJuiceWork->itemIndex];
#ifdef SKY_STORY
            OpenJuiceItemMenu();
            break;
#endif
            sub_801A928();
            if (!IsJuiceFoodItem(sJuiceWork->item.id))
                UpdateJuiceState(JUICE_NOT_FOOD);
            else if (sJuiceWork->monCount <= 0)
                UpdateJuiceState(JUICE_MAIN_PROMPT);
            else
                UpdateJuiceState(JUICE_PICK_MON_DLG);
            break;
        }
        case 2:
            sub_801A928();
            UpdateJuiceState(JUICE_MAIN_PROMPT);
            break;
    }
}

static void HandleJuiceMonMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;

    if (menuAction == JUICE_CANCEL) {
        UpdateJuiceState(JUICE_MAIN_PROMPT);
        return;
    }

#ifdef SKY_STORY
    if (menuAction >= 10 && menuAction < 10 + sJuiceWork->monCount) {
        sJuiceWork->drinkMon = sJuiceWork->teamMons[menuAction - 10];
        UpdateJuiceState(JUICE_MON_MENU);
    }
    return;
#endif
    if (menuAction >= 10 && menuAction < 10 + sJuiceWork->monCount) {
        ApplyJuiceDrink(sJuiceWork->teamMons[menuAction - 10]);
        UpdateJuiceState(JUICE_MIXING);
    }
}
