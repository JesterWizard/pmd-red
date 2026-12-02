/* Explorers of Sky demake: Chimecho Assembly (guild B1F, EoS's MENU_TEAM_ASSEMBLY).
 *
 * EoS opens it at (6, 1) (Chimecho's um0502 on G01P03A: her chapter-5 line at
 * (5, 5)-(6, 0) announces it, then every later station's Chimecho talk ends in
 * message_Menu(MENU_TEAM_ASSEMBLY)). Red forms the team at its Friend Areas,
 * which the sky build leaves out, so the Assembly is Red's own pieces: Red's
 * friend list of every recruited Pokémon (friend_list.c, the list type that
 * shows the team, then the rest), and Red's party menu for the one chosen
 * (party_list_menu.c: Join Team, Standby, Make Leader, Say Farewell, Summary,
 * Moves, Check IQ). Chimecho's lines are EoS's (text_e.str 1042-1064,
 * src/data/sky_assembly.h). SPECIAL_TEXT_TEAM_ASSEMBLY opens it (textbox.c). */
#include "global.h"
#include "globaldata.h"
#include "constants/emotions.h"
#include "constants/monster.h"
#include "common_strings.h"
#include "friend_list.h"
#include "input.h"
#include "memory.h"
#include "menu_input.h"
#include "pokemon.h"
#include "party_list_menu.h"
#include "sky_assembly.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"

enum AssemblyMenuActions {
    ASSEMBLY_CANCEL = 1,
    ASSEMBLY_MEMBERS,
    ASSEMBLY_INFO,
};

enum AssemblyStates {
    ASSEMBLY_MAIN,       /* the greeting and the menu: Members, Info, Cancel */
    ASSEMBLY_AGAIN,      /* the same menu after an action: "Did you need me for anything else?" */
    ASSEMBLY_LIST,       /* every recruited Pokémon */
    ASSEMBLY_PARTY,      /* Red's party menu for the one chosen */
    ASSEMBLY_INFO_DLG,
    ASSEMBLY_BYE,
    ASSEMBLY_EXIT,
};

typedef struct SkyAssemblyWork
{
    s32 state;
    s32 fallbackState;
    u32 menuAction;
    MenuItem menuItems[4];
    u16 menuRestrict[4];
    MonPortraitMsg monPortrait;
    WindowTemplates windows;
} SkyAssemblyWork;

static EWRAM_INIT SkyAssemblyWork *sAssembly = {NULL};

#include "data/sky_assembly.h"

static void SetAssemblyState(s32 state);

bool8 CreateSkyAssembly(void)
{
    OpenedFile *faceFile;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);
    sAssembly = MemoryAlloc(sizeof(SkyAssemblyWork), MEMALLOC_GROUP_8);
    MemoryFill8(sAssembly, 0, sizeof(SkyAssemblyWork));
    sAssembly->menuAction = ASSEMBLY_MEMBERS;

    CopyYellowMonsterNametoBuffer(gSpeakerNameBuffer, MONSTER_CHIMECHO);
    CopyYellowMonsterNametoBuffer(gFormatBuffer_Monsters[7], MONSTER_CHIMECHO);
    strcpy(gFormatBuffer_Monsters[6], GetMonSpecies(MONSTER_CHIMECHO));
    faceFile = GetDialogueSpriteDataPtr(MONSTER_CHIMECHO);
    sAssembly->monPortrait.faceFile = faceFile;
    sAssembly->monPortrait.faceData = (PortraitGfx *)faceFile->data;
    sAssembly->monPortrait.spriteId = EMOTION_NORMAL;
    sAssembly->monPortrait.flip = FALSE;
    sAssembly->monPortrait.unkE = 0;
    sAssembly->monPortrait.pos.x = 2;
    sAssembly->monPortrait.pos.y = 8;

    SetAssemblyState(ASSEMBLY_MAIN);
    return TRUE;
}

void DestroySkyAssembly(void)
{
    if (sAssembly != NULL) {
        CloseFile(sAssembly->monPortrait.faceFile);
        FREE_AND_SET_NULL(sAssembly);
    }
}

static void BuildAssemblyMenu(void)
{
    s32 n = 0;

    MemoryFill16(sAssembly->menuRestrict, 0, sizeof(sAssembly->menuRestrict));
    sAssembly->menuItems[n].text = sAssemblyMembers;
    sAssembly->menuItems[n].menuAction = ASSEMBLY_MEMBERS;
    n++;
    sAssembly->menuItems[n].text = gCommonInfo[0];
    sAssembly->menuItems[n].menuAction = ASSEMBLY_INFO;
    n++;
    sAssembly->menuItems[n].text = gCommonCancel[0];
    sAssembly->menuItems[n].menuAction = ASSEMBLY_CANCEL;
    n++;
    sAssembly->menuItems[n].text = NULL;
    sAssembly->menuItems[n].menuAction = ASSEMBLY_CANCEL;
}

static void SetAssemblyState(s32 state)
{
    s32 i;

    sAssembly->state = state;
    RestoreSavedWindows(&sAssembly->windows);
    for (i = 0; i < 4; i++)
        sAssembly->windows.id[i] = sAssemblyDummyWin;
    ResetUnusedInputStruct();
    ShowWindows(&sAssembly->windows, TRUE, TRUE);

    switch (state) {
        case ASSEMBLY_MAIN:
        case ASSEMBLY_AGAIN:
            BuildAssemblyMenu();
            CreateMenuDialogueBoxAndPortrait(state == ASSEMBLY_MAIN ? sAssemblyWelcome : sAssemblyAnythingElse,
                0, sAssembly->menuAction, sAssembly->menuItems, sAssembly->menuRestrict, 4, 0,
                &sAssembly->monPortrait, 0xC);
            break;
        case ASSEMBLY_LIST:
            /* list type 0: the leader, the partner, the team, then everyone else */
            if (!FriendList_Init(0, 0, NULL, 10))
                SetAssemblyState(ASSEMBLY_AGAIN);
            break;
        case ASSEMBLY_INFO_DLG:
            sAssembly->fallbackState = ASSEMBLY_AGAIN;
            CreateDialogueBoxAndPortrait(sAssemblyInfo, 0, &sAssembly->monPortrait, 0x10D);
            break;
        case ASSEMBLY_BYE:
            sAssembly->fallbackState = ASSEMBLY_EXIT;
            CreateDialogueBoxAndPortrait(sAssemblyBye, 0, &sAssembly->monPortrait, 0x10D);
            break;
        default:
            break;
    }
}

static void HandleAssemblyMenu(void)
{
    s32 menuAction;

    if (sub_80144A4(&menuAction))
        return;
    sAssembly->menuAction = menuAction;
    switch (menuAction) {
        case ASSEMBLY_MEMBERS:
            SetAssemblyState(ASSEMBLY_LIST);
            break;
        case ASSEMBLY_INFO:
            SetAssemblyState(ASSEMBLY_INFO_DLG);
            break;
        case ASSEMBLY_CANCEL:
        default:
            SetAssemblyState(ASSEMBLY_BYE);
            break;
    }
}

static void HandleAssemblyList(void)
{
    s32 id;

    switch (FriendList_HandleInput(TRUE)) {
        case 3:   /* A: that Pokémon's menu */
        case 4:   /* (Red's list: L/R summary) */
            id = FriendList_GetCurrId();
            FriendList_Free();
            sAssembly->state = ASSEMBLY_PARTY;
            CreatePartyListMenu(&gRecruitedPokemonRef->pokemon[id]);
            break;
        case 2:   /* B */
            FriendList_Free();
            SetAssemblyState(ASSEMBLY_AGAIN);
            break;
    }
}

static void HandleAssemblyParty(void)
{
    switch (sub_8025F68()) {
        case 2:
        case 3:
            CleanPartyListMenu();
            SetAssemblyState(ASSEMBLY_LIST);
            break;
    }
}

/* textbox.c's callback: 0 while open, 2 when Chimecho said goodbye */
u32 SkyAssemblyCallback(void)
{
    s32 tmp;

    switch (sAssembly->state) {
        case ASSEMBLY_MAIN:
        case ASSEMBLY_AGAIN:
            HandleAssemblyMenu();
            break;
        case ASSEMBLY_LIST:
            HandleAssemblyList();
            break;
        case ASSEMBLY_PARTY:
            HandleAssemblyParty();
            break;
        case ASSEMBLY_EXIT:
            return 2;
        default:
            if (sub_80144A4(&tmp) == 0)
                SetAssemblyState(sAssembly->fallbackState);
            break;
    }
    return 0;
}
