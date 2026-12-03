/* Explorers of Sky demake: Chansey Day Care (Treasure Town, EoS's MENU_DAY_CARE
 * on T01P01A from (12, 1)). A job's Egg reward goes to Chansey
 * (src/sky_treasure.c); after a few days it hatches when the team checks on it,
 * and the baby Pokémon may join the team. Chansey's lines are EoS's
 * (MESSAGE/text_e.str 905-920). SPECIAL_TEXT_SKY_DAY_CARE opens it (textbox.c). */
#include "global.h"
#include "globaldata.h"
#include "constants/dungeon.h"
#include "constants/emotions.h"
#include "constants/monster.h"
#include "adventure_info.h"
#include "common_strings.h"
#include "friend_area.h"
#include "input.h"
#include "memory.h"
#include "menu_input.h"
#include "music_util.h"
#include "pokemon.h"
#include "sky_treasure.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"

enum DayCareMenuActions {
    DC_CANCEL = 1,
    DC_CHECK_EGG,
    DC_INFO,
    DC_YES,
    DC_NO,
};

enum DayCareStates {
    DC_MAIN,        /* the welcome and the menu: Check Egg, Info, Cancel */
    DC_AGAIN,
    DC_NO_EGG,
    DC_EGG_WELL,    /* "It's doing fabulously well!" */
    DC_EGG_ALMOST,  /* "Is it close to hatching? ... Not quite yet..." */
    DC_HATCH,       /* "The Egg...hatched! ... What will you do?" */
    DC_ACCEPT,      /* "Accept X into the team?" */
    DC_JOINED,
    DC_REFUSED,
    DC_TEAM_FULL,
    DC_INFO_DLG,
    DC_EXIT,
};

typedef struct SkyDayCareWork
{
    s32 state;
    s32 fallbackState;
    u32 menuAction;
    MenuItem menuItems[4];
    u16 menuRestrict[4];
    MonPortraitMsg monPortrait;
    MonPortraitMsg *portrait; /* NULL for the team's own lines */
    WindowTemplates windows;
} SkyDayCareWork;

static EWRAM_INIT SkyDayCareWork *sDayCare = {NULL};

static const WindowTemplate sDayCareDummyWin = WIN_TEMPLATE_DUMMY;

ALIGNED(4) static const u8 sDayCareCheckEgg[] = _("Check Egg");

ALIGNED(4) static const u8 sDayCareWelcome[] = _(
    " {POKEMON_6} Day Care welcomes\n"
    "you! ♪{WAIT_PRESS} I love taking care of Eggs! ♪");

ALIGNED(4) static const u8 sDayCareAgain[] = _(
    " Is there anything else I can\n"
    "do for you? ♪");

ALIGNED(4) static const u8 sDayCareNoEgg[] = _(
    " If you ever get an Egg, I'll\n"
    "watch it for you! ♪{WAIT_PRESS} I'll care for it as if it\n"
    "were my very own! ♪{EXTRA_MSG}"
    " I've heard that you can get Eggs\n"
    "as rewards for missions sometimes. ♪{EXTRA_MSG}"
    " So, if you want an Egg, go on\n"
    "lots of missions! ♪");

ALIGNED(4) static const u8 sDayCareEggWell[] = _(
    " I'm looking after your Egg! ♪\n"
    "It's doing fabulously well! ♪{EXTRA_MSG}"
    " Please come back another time\n"
    "to check on it! ♪");

ALIGNED(4) static const u8 sDayCareEggAlmost[] = _(
    " Huh...?{WAIT_PRESS} The Egg...{EXTRA_MSG}"
    " Is it...?{WAIT_PRESS} Could it be...?{WAIT_PRESS}\n"
    "Is it close to hatching?{EXTRA_MSG}"
    " Hmmm...{WAIT_PRESS} Well...{WAIT_PRESS} Not quite yet...{EXTRA_MSG}"
    " Give it a little more time, then\n"
    "come by for another look! ♪");

ALIGNED(4) static const u8 sDayCareHatch[] = _(
    " Huh...?{WAIT_PRESS} The Egg...{EXTRA_MSG}"
    " Is it...?{WAIT_PRESS} Could it be...?{WAIT_PRESS}\n"
    "Is it close to hatching?{EXTRA_MSG}"
    " Could it...?!{EXTRA_MSG}"
    " Will it...?!{EXTRA_MSG}"
    " Huh...?{WAIT_PRESS} What?{EXTRA_MSG}"
    " The Egg...{WAIT_PRESS}hatched!{EXTRA_MSG}"
    " A healthy {POKEMON_1}!{WAIT_PRESS}\n"
    "Look! See it smile? It's adorable! ♪{EXTRA_MSG}"
    " Oh? The {POKEMON_1} wants\n"
    "to join your team! ♪{WAIT_PRESS} What will you do?");

ALIGNED(4) static const u8 sDayCareAccept[] = _(
    "Accept {POKEMON_1} into the team?");

ALIGNED(4) static const u8 sDayCareJoined[] = _(
    "{POKEMON_1} joined the team!{EXTRA_MSG}"
    "{POKEMON_1} is happy to be a member!{EXTRA_MSG}"
    "{POKEMON_1} went off to be a part of your\n"
    "{COLOR YELLOW_N}Chimecho{RESET} Assembly roster.");

ALIGNED(4) static const u8 sDayCareRefused[] = _(
    "You didn't accept the baby Pokémon for your\n"
    "exploration team.{EXTRA_MSG}"
    "So {POKEMON_1} went off, happy and\n"
    "carefree!");

ALIGNED(4) static const u8 sDayCareTeamFull[] = _(
    " Oh, no! There's no room on your\n"
    "team for it right now! ♪{EXTRA_MSG}"
    " I'll keep it here until there is!\n"
    "Come back for it any time! ♪");

ALIGNED(4) static const u8 sDayCareInfo[] = _(
    " {POKEMON_6} Day Care takes\n"
    "Eggs and looks after them for Pokémon! ♪{EXTRA_MSG}"
    " I'm responsible for caring for\n"
    "Eggs, raising them as if they were my own! ♪{EXTRA_MSG}"
    " I hope you're as excited as I am\n"
    "to know what's growing inside your Egg! ♪{EXTRA_MSG}"
    " I've heard that you can get Eggs\n"
    "as rewards for missions sometimes. ♪{EXTRA_MSG}"
    " So, if you want an Egg, go on\n"
    "lots of missions! ♪");

static void SetDayCareState(s32 state);

bool8 CreateSkyDayCare(void)
{
    OpenedFile *faceFile;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    sDayCare = MemoryAlloc(sizeof(SkyDayCareWork), MEMALLOC_GROUP_8);
    MemoryFill8(sDayCare, 0, sizeof(SkyDayCareWork));
    sDayCare->menuAction = DC_CHECK_EGG;

    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, MONSTER_CHANSEY);
    CopyYellowMonsterNametoBuffer(gFormatBuffer_Monsters[7], MONSTER_CHANSEY);
    strcpy(gFormatBuffer_Monsters[6], GetMonSpecies(MONSTER_CHANSEY));
    faceFile = GetDialogueSpriteDataPtr(MONSTER_CHANSEY);
    sDayCare->monPortrait.faceFile = faceFile;
    sDayCare->monPortrait.faceData = faceFile != NULL ? (PortraitGfx *)faceFile->data : NULL;
    sDayCare->monPortrait.spriteId = EMOTION_NORMAL;
    sDayCare->monPortrait.flip = FALSE;
    sDayCare->monPortrait.unkE = 0;
    sDayCare->monPortrait.pos.x = 2;
    sDayCare->monPortrait.pos.y = 8;

    SetDayCareState(DC_MAIN);
    return TRUE;
}

void DestroySkyDayCare(void)
{
    if (sDayCare != NULL) {
        TRY_CLOSE_FILE(sDayCare->monPortrait.faceFile);
        FREE_AND_SET_NULL(sDayCare);
    }
}

static void AddDayCareMenuItem(s32 *n, const u8 *text, u32 action)
{
    sDayCare->menuItems[*n].text = text;
    sDayCare->menuItems[*n].menuAction = action;
    (*n)++;
}

static void EndDayCareMenu(s32 n)
{
    sDayCare->menuItems[n].text = NULL;
    sDayCare->menuItems[n].menuAction = DC_CANCEL;
}

static void ShowDayCareMessage(const u8 *text, s32 next, bool8 chansey)
{
    sDayCare->fallbackState = next;
    if (chansey)
        CreateDialogueBoxAndPortrait(text, 0, &sDayCare->monPortrait, 0x10D);
    else
        CreateDialogueBoxAndPortrait(text, 0, NULL, 0x101);
}

/* The hatched Pokémon joins (TRUE), or there is no room for it (FALSE). */
static bool8 AddHatchedPokemon(s16 species)
{
    static const DungeonLocation sDayCareLoc = {.id = DUNGEON_RESCUE_TEAM_BASE_2, .floor = 0};
    u8 friendArea = GetFriendArea(species);

    if (!GetFriendAreaStatus(friendArea))
        UnlockFriendArea(friendArea);
    if (TryAddLevel1PokemonToRecruited(species, NULL, ITEM_NOTHING, &sDayCareLoc, NULL) == NULL)
        return FALSE;
    IncrementAdventureNumJoined();
    return TRUE;
}

static void SetDayCareState(s32 state)
{
    s32 i, n = 0;
    s16 species = SkyTreasure_HeldEgg();

    sDayCare->state = state;
    RestoreSavedWindows(&sDayCare->windows);
    for (i = 0; i < 4; i++)
        sDayCare->windows.id[i] = sDayCareDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(&sDayCare->windows, TRUE, TRUE);
    MemoryFill16(sDayCare->menuRestrict, 0, sizeof(sDayCare->menuRestrict));
    if (species != MONSTER_NONE)
        CopyCyanMonsterNametoBuffer(gFormatBuffer_Monsters[1], species);

    switch (state) {
        case DC_MAIN:
        case DC_AGAIN:
            AddDayCareMenuItem(&n, sDayCareCheckEgg, DC_CHECK_EGG);
            AddDayCareMenuItem(&n, gCommonInfo[0], DC_INFO);
            AddDayCareMenuItem(&n, gCommonCancel[0], DC_CANCEL);
            EndDayCareMenu(n);
            CreateMenuDialogueBoxAndPortrait(state == DC_MAIN ? sDayCareWelcome : sDayCareAgain, 0,
                sDayCare->menuAction, sDayCare->menuItems, sDayCare->menuRestrict, 4, 0, &sDayCare->monPortrait, 0xC);
            break;
        case DC_NO_EGG:
            ShowDayCareMessage(sDayCareNoEgg, DC_AGAIN, TRUE);
            break;
        case DC_EGG_WELL:
            ShowDayCareMessage(sDayCareEggWell, DC_AGAIN, TRUE);
            break;
        case DC_EGG_ALMOST:
            ShowDayCareMessage(sDayCareEggAlmost, DC_AGAIN, TRUE);
            break;
        case DC_HATCH:
            PlaySound(0x137);
            ShowDayCareMessage(sDayCareHatch, DC_ACCEPT, TRUE);
            break;
        case DC_ACCEPT:
            AddDayCareMenuItem(&n, gCommonYes[0], DC_YES);
            AddDayCareMenuItem(&n, gCommonNo[0], DC_NO);
            EndDayCareMenu(n);
            /* narration, as EoS's: no speaker name (STR_FORMAT_FLAG_SPEAKER_NAME left off) */
            CreateMenuDialogueBoxAndPortrait(sDayCareAccept, 0, DC_YES, sDayCare->menuItems, sDayCare->menuRestrict,
                4, 0, NULL, STR_FORMAT_FLAG_DIALOGUE_SOUND);
            break;
        case DC_JOINED:
            PlaySound(0xce);
            ShowDayCareMessage(sDayCareJoined, DC_AGAIN, FALSE);
            break;
        case DC_REFUSED:
            ShowDayCareMessage(sDayCareRefused, DC_AGAIN, FALSE);
            break;
        case DC_TEAM_FULL:
            ShowDayCareMessage(sDayCareTeamFull, DC_AGAIN, TRUE);
            break;
        case DC_INFO_DLG:
            ShowDayCareMessage(sDayCareInfo, DC_AGAIN, TRUE);
            break;
        default:
            break;
    }
}

static void HandleDayCareMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction != DC_CANCEL)
        sDayCare->menuAction = menuAction;
    switch (menuAction) {
        case DC_CHECK_EGG:
            if (SkyTreasure_HeldEgg() == MONSTER_NONE)
                SetDayCareState(DC_NO_EGG);
            else if (SkyTreasure_EggDaysLeft() == 0)
                SetDayCareState(DC_HATCH);
            else if (SkyTreasure_EggDaysLeft() == 1)
                SetDayCareState(DC_EGG_ALMOST);
            else
                SetDayCareState(DC_EGG_WELL);
            break;
        case DC_INFO:
            SetDayCareState(DC_INFO_DLG);
            break;
        default:
            SetDayCareState(DC_EXIT);
            break;
    }
}

static void HandleDayCareAccept(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    if (menuAction == DC_YES) {
        if (!AddHatchedPokemon(SkyTreasure_HeldEgg())) {
            /* no room: the baby stays with Chansey (hatched, days 0) */
            SetDayCareState(DC_TEAM_FULL);
            return;
        }
        SetDayCareState(DC_JOINED);
    }
    else {
        SetDayCareState(DC_REFUSED);
    }
    SkyTreasure_ClearEgg();
}

/* textbox.c's callback: 0 while open, 2 when Chansey is done */
u32 SkyDayCareCallback(void)
{
    s32 tmp;

    switch (sDayCare->state) {
        case DC_MAIN:
        case DC_AGAIN:
            HandleDayCareMenu();
            break;
        case DC_ACCEPT:
            HandleDayCareAccept();
            break;
        case DC_EXIT:
            return 2;
        default:
            if (sub_80144A4(&tmp) == 0)
                SetDayCareState(sDayCare->fallbackState);
            break;
    }
    return 0;
}
