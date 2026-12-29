static const WindowTemplate sUnknown_80DB944 = {
    0,
    3,
    0, 0,
    0, 0,
    0, 0,
    NULL
};

static const WindowTemplate sUnknown_80DB95C = {
    0,
    6,
    2, 2,
    16, 17,
    19, 0,
    NULL
};

#ifdef SKY_STORY
ALIGNED(4) static const u8 sTeamToolboxFmt[] = _("Treasure Bag %d/%d");
#else
ALIGNED(4) static const u8 sTeamToolboxFmt[] = _("Team Toolbox %d/%d");
#endif
ALIGNED(4) static const u8 sFmtMoveItem0[] = _("{COLOR RED_RAW}{MOVE_ITEM_0}{RESET}");
ALIGNED(4) static const u8 sFmtRed[] = _("{COLOR RED}%s{RESET}");
ALIGNED(4) static const u8 sItems[] = _("Items");
ALIGNED(4) static const u8 sStorage[] = _("Storage");
ALIGNED(4) static const u8 sSlash[] = _("/");
