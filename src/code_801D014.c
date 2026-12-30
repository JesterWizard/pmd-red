#include "global.h"
#include "globaldata.h"
#include "constants/friend_area.h"
#include "custom_graphics.h"
#include "bg_palette_buffer.h"
#include "code_800D090.h"
#include "code_801D014.h"
#include "code_80227B8.h"
#include "code_80958E8.h"
#include "common_strings.h"
#include "def_filearchives.h"
#include "event_flag.h"
#include "friend_area.h"
#include "friend_area_action_menu.h"
#include "friend_list.h"
#include "friend_list_menu.h"
#include "ground_lives.h"
#include "ground_main.h"
#include "ground_map.h"
#ifdef SKY_STORY
#include "constants/ground_map.h"
#include "ground_map_conversion_table.h"
#endif
#include "input.h"
#include "iq_skill_menu.h"
#include "items.h"
#include "memory.h"
#include "menu_input.h"
#include "options_menu1.h"
#include "party_list_menu.h"
#include "recruited_mon_summary_menu.h"
#include "rescue_team_info.h"
#include "play_time.h"
#include "runtime.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "text_3.h"
#include "wigglytuff_shop2.h"
#include "wonder_mail_802C4C8.h"
#include "wonder_mail_802C860.h"

#define RANK_ICON_W 16
#define RANK_ICON_H 16
#define RANK_ICON_4BPP_LEN (RANK_ICON_W * RANK_ICON_H / 8)
/* Bank 14 — the EoS ground maps use every bank below it (Treasure Town's
 * water is bank 13), so the badge must not borrow a map bank. The field menu
 * panel shows no portrait; its money line no longer uses the Poké coin glyph
 * (which would want this bank too). */
#define RANK_ICON_PAL_BANK 14
#define RANK_ICON_PAL_INDEX (RANK_ICON_PAL_BANK * 16)

// size: 0x8
struct TeamBadgeData
{
    /* 0x0 */ u32 *gfx; // Array of (MAX_TEAM_RANKS * RANK_ICON_4BPP_LEN)
    /* 0x4 */ RGB_Struct *palette; // Array of 16
};

static EWRAM_INIT struct unk_203B250 *sUnknown_203B250 = {NULL};
static EWRAM_INIT u32 sUnknown_203B254 = {0};
#ifdef SKY_STORY
/* Bank 14 before the badge took it (a portrait/coin palette); put back when
 * the menu closes. */
static EWRAM_DATA u16 sSkyMenuBank14[16] = {0};
static EWRAM_DATA bool8 sSkyMenuBank14Saved = {0};
#endif

#include "data/code_801D014.h"

static void LoadTeamRankBadge(u32 winID, u32 x, u32 y);

static void sub_801D208(u32 newState);
static void sub_801D220(void);
static void sub_801D3A8(void);
static void sub_801D4C0(void);
static void sub_801D680(void);
static void sub_801D760(void);
#ifndef SKY_STORY
static void sub_801D77C(void);
#endif
static void sub_801D798(void);
static void sub_801D7CC(void);
static void sub_801D808(void);
static void sub_801D824(void);
#ifndef SKY_STORY
static void sub_801D840(void);
#endif
static void sub_801D85C(void);
static void sub_801D878(void);
static void sub_801D894(void);

bool8 sub_801D014(Pokemon *a0)
{
    s32 index;
    Pokemon *pokemon;
    struct unk_203B250 *preload;

    ResetUnusedInputStruct();
    ShowWindows(NULL, TRUE, TRUE);

    sUnknown_203B250 = MemoryAlloc(sizeof(struct unk_203B250), MEMALLOC_GROUP_8);
    sUnknown_203B250->menuAction = sUnknown_203B254;
    sUnknown_203B250->pokeStruct = a0;

    if (sUnknown_203B250->pokeStruct != NULL) {
        for (index = 0; index < NUM_MONSTERS; index++) {
            preload = sUnknown_203B250;
            pokemon = &gRecruitedPokemonRef->pokemon[(s16)index]; // cast is needed here

            if (preload->pokeStruct == pokemon) {
                preload->index = index;
                break;
            }
        }
    }
    else
        sUnknown_203B250->index = NUM_MONSTERS;

    sUnknown_203B250->currFriendAreaLocation = MapIdToFriendAreaId(GetGroundMapID());
    sUnknown_203B250->unk8 = 0;
    sUnknown_203B250->unk9 = 0;
    sUnknown_203B250->unkC = GetLeaderMon1();
    sUnknown_203B250->unk7 = 0;

    if (sUnknown_203B250->pokeStruct != NULL)
        sub_801D208(5);
    else
        sub_801D208(0);

    return TRUE;
}

u32 sub_801D0DC(void)
{
    switch (sUnknown_203B250->state) {
        case 0:
        case 1:
            sub_801D680();
            break;
        case 3:
            sub_801D760();
            break;
#ifndef SKY_STORY
        case 4:
            sub_801D77C();
            break;
#endif
        case 5:
            sub_801D798();
            break;
        case 6:
        case 7:
            sub_801D7CC();
            break;
        case 8:
            sub_801D808();
            break;
        case 9:
            sub_801D824();
            break;
#ifndef SKY_STORY
        case 10:
            sub_801D840();
            break;
#endif
        case 11:
            sub_801D85C();
            break;
        case 12:
            sub_801D878();
            break;
        default:
            return 3;
    }
    return 0;
}

u32 sub_801D178(void)
{
    if (sUnknown_203B250->unk9 != 0)
        return 2;

    if (sUnknown_203B250->unk7 != 0)
        return 3;

    if (sUnknown_203B250->unk8 != 0)
        return 1;

    if (sUnknown_203B250->unkC != GetLeaderMon1())
        return 4;

    if ((s16) sub_80A7AE8(7) < 0)
        return 0;

    if (PokemonIsOnTeam(GetPartnerMon2()))
        return 0;

    return 4;
}

u8 sub_801D1D4(void)
{
    return sUnknown_203B250->unk7;
}

void sub_801D1E0(void)
{
    if (sUnknown_203B250 != NULL) {
        sUnknown_203B254 = sUnknown_203B250->menuAction;
        MemoryFree(sUnknown_203B250);
        sUnknown_203B250 = NULL;
#ifdef SKY_STORY
        if (sSkyMenuBank14Saved) {
            s32 i;

            for (i = 0; i < 16; i++)
                SetBGPaletteBufferColor(i + RANK_ICON_PAL_INDEX, &sSkyMenuBank14[i]);
            sSkyMenuBank14Saved = FALSE;
            SetPokeCoinTownPortraitBankInUse(FALSE);
        }
#endif
    }
}

static void sub_801D208(u32 newState)
{
    sUnknown_203B250->state = newState;
    sub_801D220();
    sub_801D3A8();
}

static void sub_801D220(void)
{
    s32 i;

    RestoreSavedWindows(&sUnknown_203B250->windows);

    switch (sUnknown_203B250->state) {
        case 0:
            sub_801D4C0();

            if (sUnknown_203B250->pokeStruct != NULL) {
                for (i = 0; i < 4; i++)
                    sUnknown_203B250->windows.id[i] = sUnknown_80DBE7C;

                sUnknown_203B250->windows.id[0] = sUnknown_80DBE98;
                sub_8012CAC(&sUnknown_203B250->windows.id[0], sUnknown_203B250->unk68);
                sUnknown_203B250->windows.id[0].width = 9;
            }
            else {
                for (i = 0; i < MAX_WINDOWS; i++)
                    sUnknown_203B250->windows.id[i] = sUnknown_80DBEB0[i];

                sub_8012CAC(&sUnknown_203B250->windows.id[0], sUnknown_203B250->unk68);
                sUnknown_203B250->windows.id[0].width = FIELD_MENU_WIDTH;
            }
            break;
        case 1:
            sub_801D4C0();

            if (sUnknown_203B250->pokeStruct != NULL) {
                for (i = 0; i < MAX_WINDOWS; i++)
                    sUnknown_203B250->windows.id[i] = sUnknown_80DBE7C;

                sUnknown_203B250->windows.id[0] = sUnknown_80DBE98;
                sub_8012CAC(&sUnknown_203B250->windows.id[0], sUnknown_203B250->unk68);
                sUnknown_203B250->windows.id[0].width = 9;
            }
            else {
                for (i = 0; i < MAX_WINDOWS; i++)
                    sUnknown_203B250->windows.id[i] = sUnknown_80DBEB0[i];

                sub_8012CAC(&sUnknown_203B250->windows.id[0], sUnknown_203B250->unk68);
                sUnknown_203B250->windows.id[0].width = FIELD_MENU_WIDTH;
            }
            break;
        default:
            for (i = 0; i < 4; i++)
                sUnknown_203B250->windows.id[i] = sUnknown_80DBE7C;
            break;
    }

    ResetUnusedInputStruct();
    ShowWindows(&sUnknown_203B250->windows, TRUE, TRUE);
}

static void sub_801D3A8(void)
{
    switch (sUnknown_203B250->state) {
        case 0:
        case 1:
            if (sUnknown_203B250->pokeStruct != NULL) {
                PrintColoredPokeNameToBuffer(gFormatBuffer_Monsters[0], sUnknown_203B250->pokeStruct, 7);
                sUnknown_203B250->unk18.unk0 = gFormatBuffer_Monsters[0];
                sub_8012D60(&sUnknown_203B250->unk18, sUnknown_203B250->unk68, 0, sUnknown_203B250->unkA8, sUnknown_203B250->menuAction, 0);
            }
            else {
                sub_801D894();
                sub_8012D60(&sUnknown_203B250->unk18, sUnknown_203B250->unk68, 0, sUnknown_203B250->unkA8, sUnknown_203B250->menuAction, 0);
            }
            break;
        case 3:
            sub_80227B8(sUnknown_203B250->pokeStruct);
            break;
#ifndef SKY_STORY
        case 4:
            sub_8027074();
            break;
#endif
        case 5:
            CreatePartyListMenu(sUnknown_203B250->pokeStruct);
            break;
        case 6:
            CreateFriendListMenu(0);
            break;
        case 7:
            CreateFriendListMenu(1);
            break;
        case 8:
            RecruitedMonSummaryMenu_Create(sUnknown_203B250->index, 2);
            break;
        case 9:
            CreateIQSkillMenu(sUnknown_203B250->index);
            break;
#ifndef SKY_STORY
        case 10:
            CreateWigglytuffShopFriendAreaMenu(sUnknown_203B250->currFriendAreaLocation, TRUE, 2);
            break;
#endif
        case 11:
            InitializeJobListMenu(0);
            break;
        case 12:
            sub_801DCC4();
            break;
    }
}

static void sub_801D4C0(void)
{
    s32 index;
    s32 loopMax;

    loopMax = 0;
    MemoryFill16(sUnknown_203B250->unkA8, 0, sizeof(sUnknown_203B250->unkA8));

    if (sUnknown_203B250->currFriendAreaLocation == 0) {
#ifdef SKY_STORY
        /* EoS's field menu always has Items and Team (Red gated them on a
         * Pokémon News mailbox scan) */
        if (TRUE) {
#else
        if (sub_8096E2C()) {
#endif
            sUnknown_203B250->unk68[loopMax].menuAction = 2;
            sUnknown_203B250->unk68[loopMax].text = sItems;
            if (GetNumberOfFilledInventorySlots() == 0)
                sUnknown_203B250->unkA8[loopMax] = 1;

            loopMax++;
            sUnknown_203B250->unk68[loopMax].text = sTeam;
            sUnknown_203B250->unk68[loopMax].menuAction = 4;

            loopMax++;
            if (CheckQuest(QUEST_CAN_ACCESS_JOBS)) {
                sUnknown_203B250->unk68[loopMax].text = sJobList;
                sUnknown_203B250->unk68[loopMax].menuAction = 9;
                if (HasNoAcceptedJobs())
                    sUnknown_203B250->unkA8[loopMax] = 1;

                loopMax++;
            }
        }

        sUnknown_203B250->unk68[loopMax].text = sOthers;
        sUnknown_203B250->unk68[loopMax].menuAction = 11;
        loopMax++;
#ifdef SKY_STORY
        /* EoS's field menu ends with Exit (B also closes it) */
        sUnknown_203B250->unk68[loopMax].text = gCommonExit[0];
        sUnknown_203B250->unk68[loopMax].menuAction = 12;
        loopMax++;
#endif
    }
#ifndef SKY_STORY
    /* A Friend Area's menu: the sky build has no Friend Area maps, so
     * currFriendAreaLocation (MapIdToFriendAreaId of the map) is always 0. */
    else {
        strcpy(gFormatBuffer_Monsters[0], sTripleQuestionMark);

        if (sub_8096E2C()) {
            sUnknown_203B250->unk68[loopMax].text = gCommonFriend[0];
            sUnknown_203B250->unk68[loopMax].menuAction = 5;
            if (sub_8024108(4))
                sUnknown_203B250->unkA8[loopMax] = 1;

            loopMax++;
            sUnknown_203B250->unk68[loopMax].menuAction = 2;
            sUnknown_203B250->unk68[loopMax].text = sItems;
            if (GetNumberOfFilledInventorySlots() == 0)
                sUnknown_203B250->unkA8[loopMax] = 1;

            loopMax++;
        }

        sUnknown_203B250->unk68[loopMax].text = gCommonInfo[0];
        sUnknown_203B250->unk68[loopMax].menuAction = 8;

        loopMax++;
        sUnknown_203B250->unk68[loopMax].text = gCommonExit[0];
        sUnknown_203B250->unk68[loopMax].menuAction = 10;

        loopMax++;
    }
#endif

    sUnknown_203B250->unk68[loopMax].text = NULL;
    sUnknown_203B250->unk68[loopMax].menuAction = 1;

    for (index = 0; index < loopMax; index++) {
        if (sUnknown_203B250->unkA8[index] == 0) {
            if (sUnknown_203B250->unk68[index].menuAction == sUnknown_203B250->menuAction)
                return;
        }
    }

    for (index = 0; index < loopMax; index++) {
        if (sUnknown_203B250->unkA8[index] == 0) {
            sUnknown_203B250->menuAction = sUnknown_203B250->unk68[index].menuAction;
            break;
        }
    }
}

static void sub_801D680(void)
{
    s32 menuAction;

    menuAction = 0;

    if (!sub_8012FD8(&sUnknown_203B250->unk18)) {
        sub_8013114(&sUnknown_203B250->unk18, &menuAction);
        if (menuAction != 1)
            sUnknown_203B250->menuAction = menuAction;
    }

    switch (menuAction) {
        case 2:
            sub_801D208(3);
            break;
        case 4:
            sub_801D208(6);
            break;
        case 3:
            sub_801D208(4);
            break;
        case 5:
            sub_801D208(7);
            break;
        case 6:
            sub_801D208(8);
            break;
        case 7:
            sub_801D208(9);
            break;
        case 8:
            sub_801D208(10);
            break;
        case 9:
            sub_801D208(11);
            break;
        case 10:
            sUnknown_203B250->unk9 = 1;
            sub_801D208(2);
            break;
        case 11:
            sub_801D208(12);
            break;
#ifdef SKY_STORY
        case 12:   /* Exit */
#endif
        case 1:
            sub_801D208(2);
            break;
    }
}

static void sub_801D760(void)
{
    switch (sub_8022860()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            sub_8022908();
            sub_801D208(1);
            break;
    }
}

#ifndef SKY_STORY
static void sub_801D77C(void)
{
    switch (sub_80270A4()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            sub_8027168();
            sub_801D208(1);
            break;
    }
}
#endif

static void sub_801D798(void)
{
    switch (sub_8025F68()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            if (sub_802604C())
                sUnknown_203B250->unk7 = sUnknown_203B250->currFriendAreaLocation;

            CleanPartyListMenu();
            sub_801D208(2);
            break;
    }
}

static void sub_801D7CC(void)
{
    switch (sub_8025354()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            sUnknown_203B250->unk7 = sub_802540C();
            CleanFriendListMenu();

            if (sUnknown_203B250->unk7 != 0)
                sub_801D208(2);
            else
                sub_801D208(1);
            break;
    }
}

static void sub_801D808(void)
{
    switch (RecruitedMonSummaryMenu_Input()) {
        case RecruitedMonSummaryMenu_INPUTRET_NONE:
        case RecruitedMonSummaryMenu_INPUTRET_LEFTRIGHT:
        default: {
            break;
        }
        case RecruitedMonSummaryMenu_INPUTRET_BACK:
        case RecruitedMonSummaryMenu_INPUTRET_ACCEPT: {
            RecruitedMonSummaryMenu_Destroy();
            sub_801D208(1);
            break;
        }
    }
}

static void sub_801D824(void)
{
    switch (sub_801BF48()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            CleanIQSkillMenu();
            sub_801D208(1);
            break;
    }
}

#ifndef SKY_STORY
static void sub_801D840(void)
{
    switch (HandleWigglytuffShopFriendAreaMenuInput()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            CleanWigglytuffShopFriendAreaInfoMenu();
            sub_801D208(1);
            break;
    }
}
#endif

static void sub_801D85C(void)
{
    switch (sub_802C898()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            sub_802C8F4();
            sub_801D208(1);
            break;
    }
}

static void sub_801D878(void)
{
    switch (sub_801DCE8()) {
        case 0:
        case 1:
        default:
            break;
        case 2:
        case 3:
            sub_801DD50();
            sub_801D208(1);
            break;
    }
}

static void sub_801D894(void)
{
    const u8 *location;
    s32 location_length;
    s32 x_coord;
    u8 buffer[100]; // sp +4

    if (sUnknown_203B250->currFriendAreaLocation == FRIEND_AREA_NONE)
        location = GetCurrentGroundPlaceName();
    else
        location = GetFriendAreaName(sUnknown_203B250->currFriendAreaLocation);
#ifdef SKY_STORY
    /* the EoS maps share one place id (GROUND_PLACE_SCENE): their own names */
    {
        s16 map = GetGroundMapID();
        if (map >= 0 && map < MAP_COUNT && gGroundMapConversionTable[map].text != NULL)
            location = gGroundMapConversionTable[map].text;
    }
#endif

    FormatString(location, buffer, buffer + sizeof(buffer), 0);
    location_length = GetStringLineWidth(buffer);
    x_coord = (FIELD_PLACE_WIDTH * 8 - location_length) / 2; // Centers the location name
    CallPrepareTextbox_8008C54(1);
    sub_80073B8(1);
    PrintStringOnWindow(x_coord, 4, buffer, 1, 0);
    sub_80073E0(1);
    CallPrepareTextbox_8008C54(2);
    sub_80073B8(2);
#ifdef SKY_STORY
    LoadTeamRankBadge(2, 8, 0);
#else
    LoadTeamRankBadge(2, 8, 6);
#endif

#ifdef SKY_STORY
    /* EoS's field menu panel: the rank with the money at its right, then the
     * points to the next rank */
    {
        s32 toNext = GetPtsToNextRank();

        PrintStringOnWindow(48, 4, GetTeamRankString(GetRescueTeamRank()), 2, 0);
        if (toNext > 0) {
            gFormatArgs[0] = toNext;
            PrintFormattedStringOnWindow(48, 18, sSkyToNextRank, 2, 0);
        }
        else {
            PrintStringOnWindow(48, 18, sSkyBestRank, 2, 0);
        }
        SanitizeTeamMoney();
        gFormatArgs[0] = gTeamInventoryRef->teamMoney;
        PrintFormattedStringOnWindow(136, 4, sSkyRankMoney, 2, 0);
        sub_80073E0(2);
        return;
    }
#endif

    // %s {COLOR CYAN}%d{RESET} Pts.
    sprintfStatic(buffer, sFmtPointsCyan, GetTeamRankString(GetRescueTeamRank()), GetTeamRankPts());
    PrintStringOnWindow(32, 4, buffer, 2, 0);

    /* Sanitize first: a dirty high byte from 24-bit save IO makes money look funded in
     * PrintNumOnWindow shops while spend checks see a negative wallet. */
    SanitizeTeamMoney();
    gFormatArgs[0] = gTeamInventoryRef->teamMoney;
    PrintFormattedStringOnWindow(32, 18,
        gRuntimeConfig.custom_graphics ? sFmtMoneyCyan : sFmtMoney, 2, 0);
    sub_80073E0(2);
}

#ifdef SKY_STORY
/* src: a 2x2-tile icon, one u32 a tile row; dst: the same at 4x4 tiles, its
 * drawn rows centred top to bottom (each rank's art sits at its own height). */
static void DoubleRankBadge(u32 *dst, const u32 *src)
{
    s32 px, py;
    s32 top = RANK_ICON_H, bottom = 0;
    s32 shift;

    for (py = 0; py < RANK_ICON_H; py++) {
        if (src[((py / 8) * 2) * 8 + py % 8] | src[((py / 8) * 2 + 1) * 8 + py % 8]) {
            if (py < top)
                top = py;
            bottom = py + 1;
        }
    }
    shift = RANK_ICON_H - (top + bottom); /* (32 - 2 * height) / 2 - 2 * top */

    for (px = 0; px < RANK_ICON_4BPP_LEN * 4; px++)
        dst[px] = 0;
    for (py = 0; py < RANK_ICON_H * 2; py++) {
        s32 sy = (py - shift) / 2;

        if (py < shift || sy >= RANK_ICON_H)
            continue;
        for (px = 0; px < RANK_ICON_W * 2; px++) {
            s32 sx = px / 2;
            u32 row = src[((sy / 8) * 2 + sx / 8) * 8 + sy % 8];
            u32 colour = (row >> ((sx % 8) * 4)) & 0xF;

            dst[((py / 8) * 4 + px / 8) * 8 + py % 8] |= colour << ((px % 8) * 4);
        }
    }
}
#endif

static void LoadTeamRankBadge(u32 winID, u32 x, u32 y)
{
    OpenedFile *teamBadgeFile;
    u32 *gfx;
    RGB_Struct *pal;
    s32 i;

    teamBadgeFile = OpenFileAndGetFileDataPtr(sTeamRankBadgeFileName, &gTitleMenuFileArchive);
#define TMRKPAT_DATA ((struct TeamBadgeData *)teamBadgeFile->data)

    gfx = TMRKPAT_DATA->gfx;
    pal = TMRKPAT_DATA->palette;

#ifdef SKY_STORY
    /* bank 14, put back when the menu closes (sub_801D1E0) */
    if (!sSkyMenuBank14Saved) {
        for (i = 0; i < 16; i++)
            sSkyMenuBank14[i] = GetBGPaletteBufferColor(i + RANK_ICON_PAL_INDEX);
        sSkyMenuBank14Saved = TRUE;
    }
    /* the panel's {POKE} must not load its golds over the badge's palette:
     * as under a dialogue portrait, the coin takes bank 13 (put back when the
     * menu closes) */
    SetPokeCoinTownPortraitBankInUse(TRUE);
#endif
    for (i = 0; i < 16; i++) {
        SetBGPaletteBufferColorArray(i + RANK_ICON_PAL_INDEX, pal);
        pal++;
    }

    gfx = &gfx[GetRescueTeamRank() * RANK_ICON_4BPP_LEN];
#ifdef SKY_STORY
    {
        /* as large as EoS's badge: the icon's pixels doubled */
        u32 doubled[RANK_ICON_4BPP_LEN * 4];

        DoubleRankBadge(doubled, gfx);
        WriteGFXToBG0Window(winID, x, y, RANK_ICON_W * 2, RANK_ICON_H * 2, doubled, RANK_ICON_PAL_BANK);
    }
#else
    WriteGFXToBG0Window(winID, x, y, RANK_ICON_W, RANK_ICON_H, gfx, RANK_ICON_PAL_BANK);
#endif

#undef TMRKPAT_DATA
    CloseFile(teamBadgeFile);
}
