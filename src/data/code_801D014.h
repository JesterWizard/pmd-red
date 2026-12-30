static const WindowTemplate sUnknown_80DBE7C = {
    0,
    3,
    0, 0,
    0, 0,
    0, 0,
    NULL
};

static const WindowHeader sUnknown_80DBE94 = {1, 0, 7, 0};
static const WindowTemplate sUnknown_80DBE98 = {
    0,
    6,
    2, 2,
    9, 6,
    6, 0,
    &sUnknown_80DBE94
};

/* The field menu's command box and the place name's box beside it. In the sky
 * build they are EoS's: the commands 72 px with their frame (a 7-tile box, not
 * Red's 8), then a 16 px gap to the place name. */
#ifdef SKY_STORY
#define FIELD_MENU_WIDTH   7
#define FIELD_PLACE_X      13
#define FIELD_PLACE_WIDTH  15
#else
#define FIELD_MENU_WIDTH   8
#define FIELD_PLACE_X      12
#define FIELD_PLACE_WIDTH  16
#endif

static const WindowTemplate sUnknown_80DBEB0[MAX_WINDOWS] =
{
    {
        0,
        3,
        2, 3,
        8, 6,
        6, 0,
        NULL
    },
    {
        0,
        3,
        FIELD_PLACE_X, 4,
        FIELD_PLACE_WIDTH, 2,
        2, 0,
        NULL
    },
    {
        0,
        3,
        2, 14,
        26, 4,
        4, 0,
        NULL
    },
    {
        0,
        3,
        0, 0,
        0, 0,
        0, 0,
        NULL
    }
};

ALIGNED(4) static const u8 sItems[] = _("Items");
ALIGNED(4) static const u8 sTeam[] = _("Team");
ALIGNED(4) static const u8 sJobList[] = _("Job List");
ALIGNED(4) static const u8 sOthers[] = _("Others");
ALIGNED(4) static const u8 sTripleQuestionMark[] = _("？？？");
ALIGNED(4) static const u8 sFmtPointsCyan[] = _("%s {COLOR CYAN}%d{RESET} Pts.");
ALIGNED(4) static const u8 sFmtMoney[] = _("Money: {VALUE_0}");
ALIGNED(4) static const u8 sFmtMoneyCyan[] = _("Money: {color CYAN_RAW}{VALUE_0}{reset}");
ALIGNED(4) static const u8 sTeamRankBadgeFileName[] = _("tmrkpat");
#ifdef SKY_STORY
ALIGNED(4) static const u8 sSkyToNextRank[] = _("To next Rank: {color CYAN_RAW}{VALUE_0}{reset}");
ALIGNED(4) static const u8 sSkyBestRank[] = _("Highest rank reached");
ALIGNED(4) static const u8 sSkyRankMoney[] = _("{color CYAN_RAW}{VALUE_0}{reset}{POKE}");
#endif
