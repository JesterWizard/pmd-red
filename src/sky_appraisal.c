/* Explorers of Sky demake: Xatu Appraisal (Treasure Town, EoS's MENU_APPRAISAL
 * on T01P02A from (12, 1)). Xatu opens a treasure box from the Treasure Bag
 * for a fee and gives the item inside (src/sky_treasure.c). Xatu's lines are
 * EoS's (MESSAGE/text_e.str 982-996). SPECIAL_TEXT_SKY_APPRAISAL opens it
 * (textbox.c). */
#include "global.h"
#include "globaldata.h"
#include "constants/emotions.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "achievements.h"
#include "common_strings.h"
#include "input.h"
#include "items.h"
#include "kecleon_bros4.h"
#include "memory.h"
#include "menu_input.h"
#include "music_util.h"
#include "pokemon.h"
#include "sky_treasure.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"

enum AppraisalMenuActions {
    APPR_CANCEL = 1,
    APPR_APPRAISE,
    APPR_INFO,
    APPR_YES,
    APPR_NO,
};

enum AppraisalStates {
    APPR_MAIN,      /* the fee and the menu: Appraise, Info, Cancel */
    APPR_AGAIN,     /* the same menu: "What more do you wish?" */
    APPR_NO_BOXES,
    APPR_PICK,      /* the Treasure Bag */
    APPR_NOT_BOX,
    APPR_CONFIRM,   /* "Your Gorgeous Box? And you will pay 150 Poké?" */
    APPR_REFUSED,
    APPR_SHORT,
    APPR_REVEAL,    /* "Kwee...! KWAH! ... Within the box...was this X!" */
    APPR_INFO_DLG,
    APPR_EXIT,
};

typedef struct SkyAppraisalWork
{
    s32 state;
    s32 fallbackState;
    u32 menuAction;
    s32 bagIndex;
    MenuItem menuItems[4];
    u16 menuRestrict[4];
    MonPortraitMsg monPortrait;
    WindowTemplates windows;
} SkyAppraisalWork;

static EWRAM_INIT SkyAppraisalWork *sAppraisal = {NULL};

static const WindowTemplate sAppraisalDummyWin = WIN_TEMPLATE_DUMMY;

ALIGNED(4) static const u8 sAppraise[] = _("Appraise");

ALIGNED(4) static const u8 sAppraisalWelcome[] = _(
    " This is {POKEMON_6} Appraisal.\n"
    "My service costs {COLOR CYAN}{VALUE_0}{RESET} {POKE}. What do you\n"
    "wish?");

ALIGNED(4) static const u8 sAppraisalMore[] = _(
    " What more do you wish?");

ALIGNED(4) static const u8 sAppraisalNoBoxes[] = _(
    " You...{WAIT_PRESS}you have no items in need\n"
    "of appraisal, it seems.");

ALIGNED(4) static const u8 sAppraisalNotBox[] = _(
    " That...{WAIT_PRESS}that is no box for me\n"
    "to appraise.");

ALIGNED(4) static const u8 sAppraisalConfirm[] = _(
    " Your {COLOR GREEN}{MOVE_ITEM_1}{RESET}? And you\n"
    "will pay {COLOR CYAN}{VALUE_0}{RESET} {POKE}?");

ALIGNED(4) static const u8 sAppraisalRefused[] = _(
    " You...{WAIT_PRESS}you won't, eh...?");

ALIGNED(4) static const u8 sAppraisalShort[] = _(
    " You...{WAIT_PRESS}you are short on money.");

ALIGNED(4) static const u8 sAppraisalReveal[] = _(
    " Let the appraisal begin!{WAIT_PRESS}\n"
    "Kwee...!{WAIT_PRESS} Kwee...!{WAIT_PRESS} KWAH!{EXTRA_MSG}"
    " Kwah... HAH!{EXTRA_MSG}"
    " And so...{WAIT_PRESS}it is revealed...{EXTRA_MSG}"
    " Within the box...{WAIT_PRESS}\n"
    "was this {COLOR GREEN}{MOVE_ITEM_0}{RESET}!");

ALIGNED(4) static const u8 sAppraisalInfo[] = _(
    " You may find yourself unable\n"
    "to open a treasure box...{WAIT_PRESS}\n"
    "to know what item is within!{EXTRA_MSG}"
    " What a mystery! And in such a\n"
    "time of need! Kwah... Hah!{EXTRA_MSG}"
    " Bring the impenetrable box\n"
    "for me to appraise...{WAIT_PRESS}\n"
    "for me to pry open!{EXTRA_MSG}"
    " I shall give you the item and\n"
    "reveal what it truly is!{EXTRA_MSG}"
    " But...{WAIT_PRESS}such knowledge comes at\n"
    "a cost...");

static void SetAppraisalState(s32 state);

bool8 CreateSkyAppraisal(void)
{
    OpenedFile *faceFile;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    sAppraisal = MemoryAlloc(sizeof(SkyAppraisalWork), MEMALLOC_GROUP_8);
    MemoryFill8(sAppraisal, 0, sizeof(SkyAppraisalWork));
    sAppraisal->menuAction = APPR_APPRAISE;

    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, MONSTER_XATU);
    CopyYellowMonsterNametoBuffer(gFormatBuffer_Monsters[7], MONSTER_XATU);
    strcpy(gFormatBuffer_Monsters[6], GetMonSpecies(MONSTER_XATU));
    faceFile = GetDialogueSpriteDataPtr(MONSTER_XATU);
    sAppraisal->monPortrait.faceFile = faceFile;
    sAppraisal->monPortrait.faceData = faceFile != NULL ? (PortraitGfx *)faceFile->data : NULL;
    sAppraisal->monPortrait.spriteId = EMOTION_NORMAL;
    sAppraisal->monPortrait.flip = FALSE;
    sAppraisal->monPortrait.unkE = 0;
    sAppraisal->monPortrait.pos.x = 2;
    sAppraisal->monPortrait.pos.y = 8;

    SetAppraisalState(APPR_MAIN);
    return TRUE;
}

void DestroySkyAppraisal(void)
{
    if (sAppraisal != NULL) {
        TRY_CLOSE_FILE(sAppraisal->monPortrait.faceFile);
        FREE_AND_SET_NULL(sAppraisal);
    }
}

static void AddAppraisalMenuItem(s32 *n, const u8 *text, u32 action)
{
    sAppraisal->menuItems[*n].text = text;
    sAppraisal->menuItems[*n].menuAction = action;
    (*n)++;
}

static void EndAppraisalMenu(s32 n)
{
    sAppraisal->menuItems[n].text = NULL;
    sAppraisal->menuItems[n].menuAction = APPR_CANCEL;
}

static void ShowAppraisalMenu(const u8 *text, u32 defaultAction)
{
    CreateMenuDialogueBoxAndPortrait(text, 0, defaultAction, sAppraisal->menuItems, sAppraisal->menuRestrict, 4, 0,
                                     &sAppraisal->monPortrait, 0xC);
}

static void ShowAppraisalMessage(const u8 *text, s32 next)
{
    sAppraisal->fallbackState = next;
    CreateDialogueBoxAndPortrait(text, 0, &sAppraisal->monPortrait, 0x10D);
}

static void BufferBagItemName(u8 *dst, s32 index)
{
    sub_8090E14(dst, &gTeamInventoryRef->teamItems[index], NULL);
}

static void SetAppraisalState(s32 state)
{
    s32 i, n = 0;

    sAppraisal->state = state;
    RestoreSavedWindows(&sAppraisal->windows);
    for (i = 0; i < 4; i++)
        sAppraisal->windows.id[i] = sAppraisalDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(&sAppraisal->windows, TRUE, TRUE);
    MemoryFill16(sAppraisal->menuRestrict, 0, sizeof(sAppraisal->menuRestrict));
    gFormatArgs[0] = SKY_APPRAISAL_FEE;

    switch (state) {
        case APPR_MAIN:
        case APPR_AGAIN:
            AddAppraisalMenuItem(&n, sAppraise, APPR_APPRAISE);
            AddAppraisalMenuItem(&n, gCommonInfo[0], APPR_INFO);
            AddAppraisalMenuItem(&n, gCommonCancel[0], APPR_CANCEL);
            EndAppraisalMenu(n);
            ShowAppraisalMenu(state == APPR_MAIN ? sAppraisalWelcome : sAppraisalMore, sAppraisal->menuAction);
            break;
        case APPR_NO_BOXES:
            ShowAppraisalMessage(sAppraisalNoBoxes, APPR_AGAIN);
            break;
        case APPR_PICK:
            sub_801A5D8(1, 3, NULL, 10);
            sub_801A8D0(TRUE);
            break;
        case APPR_NOT_BOX:
            ShowAppraisalMessage(sAppraisalNotBox, APPR_PICK);
            break;
        case APPR_CONFIRM:
            BufferBagItemName(gFormatBuffer_Items[1], sAppraisal->bagIndex);
            AddAppraisalMenuItem(&n, gCommonYes[0], APPR_YES);
            AddAppraisalMenuItem(&n, gCommonNo[0], APPR_NO);
            EndAppraisalMenu(n);
            ShowAppraisalMenu(sAppraisalConfirm, APPR_YES);
            break;
        case APPR_REFUSED:
            ShowAppraisalMessage(sAppraisalRefused, APPR_AGAIN);
            break;
        case APPR_SHORT:
            ShowAppraisalMessage(sAppraisalShort, APPR_AGAIN);
            break;
        case APPR_REVEAL: {
            /* the item takes the box's place in the bag */
            Item *slot = &gTeamInventoryRef->teamItems[sAppraisal->bagIndex];
            ItemId content = SkyTreasure_OpenBox(slot->id);

            AddToTeamMoney(-SKY_APPRAISAL_FEE);
            ItemIdToItem(slot, content, FALSE);
            NoteAchievementItemObtained(content);
            BufferBagItemName(gFormatBuffer_Items[0], sAppraisal->bagIndex);
            PlaySound(0x137);
            ShowAppraisalMessage(sAppraisalReveal, APPR_AGAIN);
            break;
        }
        case APPR_INFO_DLG:
            ShowAppraisalMessage(sAppraisalInfo, APPR_AGAIN);
            break;
        default:
            break;
    }
}

static void HandleAppraisalMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction != APPR_CANCEL)
        sAppraisal->menuAction = menuAction;
    switch (menuAction) {
        case APPR_APPRAISE:
            SetAppraisalState(SkyTreasure_BoxesInBag() == 0 ? APPR_NO_BOXES : APPR_PICK);
            break;
        case APPR_INFO:
            SetAppraisalState(APPR_INFO_DLG);
            break;
        default:
            SetAppraisalState(APPR_EXIT);
            break;
    }
}

static void HandleAppraisalPick(void)
{
    switch (sub_801A6E8(TRUE)) {
        case 3: {
            s32 idx = sub_801A8AC();

            sub_801A928();
            sAppraisal->bagIndex = idx;
            SetAppraisalState(SkyTreasure_IsBox(gTeamInventoryRef->teamItems[idx].id) ? APPR_CONFIRM : APPR_NOT_BOX);
            break;
        }
        case 2:
            sub_801A928();
            SetAppraisalState(APPR_AGAIN);
            break;
    }
}

static void HandleAppraisalConfirm(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction != APPR_YES)
        SetAppraisalState(APPR_REFUSED);
    else if (gTeamInventoryRef->teamMoney < SKY_APPRAISAL_FEE)
        SetAppraisalState(APPR_SHORT);
    else
        SetAppraisalState(APPR_REVEAL);
}

/* textbox.c's callback: 0 while open, 2 when Xatu is done */
u32 SkyAppraisalCallback(void)
{
    s32 tmp;

    switch (sAppraisal->state) {
        case APPR_MAIN:
        case APPR_AGAIN:
            HandleAppraisalMenu();
            break;
        case APPR_PICK:
            HandleAppraisalPick();
            break;
        case APPR_CONFIRM:
            HandleAppraisalConfirm();
            break;
        case APPR_EXIT:
            return 2;
        default:
            if (sub_80144A4(&tmp) == 0)
                SetAppraisalState(sAppraisal->fallbackState);
            break;
    }
    return 0;
}
