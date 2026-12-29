#include "global.h"
#include "globaldata.h"
#include "status_strings.h"
#include "constants/colors.h"
#include "constants/type.h"
#include "code_800D090.h"
#include "def_filearchives.h"
#include "items.h"
#include "sky_more_items.h"
#include "moves.h"
#include "pokemon.h"
#include "random.h"
#include "string_format.h"
#include "text_1.h"
#include "text_2.h"
#include "pokemon_types.h"
#include "strings.h"
#include "dungeon_info.h"
#include "dungeon_data.h"
#include "rescue_team_info.h"
#include "runtime.h"
#include "achievements.h"
#ifdef SKY_STORY
#include "event_flag.h"
#include "constants/event_flag.h"
#include "sky_story.h"
#endif

EWRAM_DATA OpenedFile *gItemParametersFile = {NULL};
EWRAM_DATA ItemDataEntry *gItemParametersData = {NULL}; // NDS=0213BEF0
EWRAM_DATA TeamInventory gTeamInventory = {0}; // NDS=0213BEF8
EWRAM_INIT TeamInventory *gTeamInventoryRef = {NULL}; // NDS=020EAF98

static void SortKecleonShopInventory(void);
static bool8 AddKecleonWareItem(ItemId itemIndex);
static void sub_8090F58(u8 *, u8 *, Item *, const unkStruct_8090F58 *);

#define UNK_8108F64_ARR_COUNT 64

/* Sky build: only job generation and Wonder Mail checks read this (not linked). */
static const u8 gUnknown_8108F64[UNK_8108F64_ARR_COUNT][32] = {  // some sort of bit lookup table
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x2c, 0x01, 0x04, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x0c, 0x21, 0x40, 0x10, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x21, 0x00, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x84, 0x0c, 0x21, 0x44, 0xff, 0x03, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x11, 0x00, 0x07, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x00, 0x02, 0x00, 0x80, 0x80, 0x0c, 0x21, 0xc4, 0x55, 0x1d, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x01, 0x00, 0x07, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x02, 0x02, 0x00, 0x80, 0x00, 0x0c, 0x21, 0xc4, 0xfd, 0x25, 0x02, 0x00, 0x00, 0x66, 0x81, 0x83, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x21, 0xc0, 0xfe, 0x44, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x00, 0x02, 0x00, 0x80, 0x80, 0x0c, 0x21, 0xc4, 0xfc, 0x45, 0x02, 0x00, 0x00, 0x66, 0x81, 0x83, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x80, 0x00, 0x18, 0x82, 0x00, 0x00, 0x80, 0x00, 0x0c, 0x21, 0xc4, 0xfd, 0x45, 0x02, 0x00, 0x00, 0x66, 0x81, 0x83, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x70, 0x64, 0x02, 0x00, 0x00, 0x66, 0x81, 0x83, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x18, 0x80, 0x02, 0x00, 0x80, 0x00, 0x0c, 0x21, 0x44, 0xfd, 0x61, 0x02, 0x00, 0x00, 0x66, 0x81, 0x83, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x04, 0x08, 0x20, 0x00, 0x09, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x84, 0x04, 0x38, 0x80, 0x02, 0x00, 0x80, 0x04, 0x0c, 0x21, 0x44, 0xfd, 0x7d, 0x02, 0x00, 0x00, 0x66, 0x83, 0x93, 0x4d, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x04, 0x08, 0x20, 0x40, 0xfd, 0x45, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x8c, 0x14, 0x7e, 0xa2, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x84, 0x00, 0x64, 0x02, 0x00, 0x20, 0x66, 0x81, 0xd7, 0xcd, 0xf4, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x0c, 0x14, 0x7e, 0xa2, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xa8, 0x0c, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xef, 0xf4, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x00, 0x14, 0x7f, 0xa0, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xef, 0xf4, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x3c, 0x7e, 0xc2, 0x08, 0x10, 0xa0, 0x20, 0xbe, 0x21, 0xc0, 0xff, 0x7f, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0x7f, 0xf0, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8c, 0x3c, 0x7e, 0xc2, 0x08, 0x10, 0xa0, 0x80, 0xbc, 0x20, 0x10, 0x01, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0x7f, 0xf0, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x04, 0x08, 0x20, 0x40, 0xfd, 0x45, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x84, 0x3c, 0xe1, 0x03, 0x00, 0x00, 0x02, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0x02, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x21, 0x9a, 0x21, 0x04, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0x02, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x21, 0x9a, 0x21, 0x04, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xbe, 0x7e, 0xe9, 0x4e, 0x3c, 0xa0, 0xa7, 0xbf, 0x39, 0x20, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xfc, 0x27, 0xfc, 0xff, 0xbb, 0x9f, 0x79, 0xec, 0x00, 0x01, 0x00, 0x00},
    {0x8e, 0xfe, 0x7e, 0xe9, 0x4e, 0x34, 0xa0, 0xa7, 0xbf, 0x39, 0x04, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xfc, 0x27, 0xfc, 0xff, 0xbb, 0x9f, 0x59, 0xec, 0x00, 0x01, 0x00, 0x00},
    {0x8c, 0x14, 0x7f, 0xe2, 0x00, 0x00, 0xa0, 0x84, 0x0f, 0x21, 0x00, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00},
    {0x8c, 0x14, 0x7f, 0xe2, 0x00, 0x00, 0xa0, 0x84, 0x0f, 0x21, 0x00, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x04, 0x38, 0x82, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x28, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0xc0, 0x03, 0x69, 0x46, 0x00, 0xa0, 0x00, 0x0c, 0x00, 0x08, 0x00, 0x00, 0x02, 0x08, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xc0, 0x03, 0x69, 0x46, 0x10, 0xa0, 0xae, 0xbf, 0x39, 0x08, 0x00, 0x00, 0x02, 0x20, 0x60, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xc0, 0x03, 0x69, 0x46, 0x00, 0xa0, 0xae, 0xbf, 0xf9, 0x07, 0x00, 0x00, 0x02, 0x02, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xc0, 0x03, 0x69, 0x46, 0x00, 0xa0, 0xae, 0xbf, 0xf9, 0x07, 0x00, 0x00, 0x02, 0x04, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x82, 0x3c, 0x06, 0xc0, 0x0c, 0x30, 0xa0, 0x00, 0x0d, 0x21, 0x00, 0x00, 0x00, 0x82, 0x01, 0x28, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00},
    {0x8e, 0xc0, 0x03, 0x69, 0x46, 0x00, 0xa0, 0xae, 0xbf, 0xf9, 0x07, 0x00, 0x00, 0x12, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xfd, 0x7f, 0xe9, 0xcf, 0x37, 0xa0, 0x84, 0x3c, 0x21, 0x10, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xef, 0xf4, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x35, 0x7b, 0xab, 0xc9, 0x01, 0x20, 0x28, 0x38, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0x7f, 0xf0, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x20, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x0c, 0x01, 0x04, 0x02, 0x02, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x40, 0x06, 0x00, 0xa0, 0x80, 0x0c, 0x21, 0xc4, 0x55, 0x1d, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x08, 0x40, 0x06, 0x00, 0xa0, 0x80, 0x0c, 0x21, 0xc4, 0x55, 0x1d, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x35, 0xfb, 0xab, 0xc9, 0x01, 0x20, 0x28, 0x38, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x35, 0xfb, 0xab, 0xc9, 0x01, 0x20, 0x28, 0x38, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x0d, 0x21, 0x08, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x0d, 0x21, 0x04, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8c, 0x14, 0x7f, 0xe2, 0x00, 0x00, 0xa0, 0x84, 0x0f, 0x21, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0x34, 0xfb, 0xab, 0xc9, 0x01, 0xa0, 0xad, 0xbf, 0x39, 0xfc, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x04, 0x8c, 0x21, 0xc4, 0xff, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xa0, 0xac, 0x1c, 0x19, 0x04, 0x56, 0x02, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x01, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x8c, 0x21, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0xa0, 0x00, 0x8e, 0x20, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xc5, 0x7f, 0x88, 0x8e, 0x1b, 0xa0, 0xad, 0xbf, 0xe5, 0x2b, 0x00, 0x00, 0x02, 0x00, 0x20, 0xef, 0xd3, 0xd7, 0xff, 0xfe, 0x07, 0xf4, 0xff, 0xb9, 0xff, 0xf9, 0xee, 0x00, 0x01, 0x00, 0x00},
    {0x80, 0x35, 0xfb, 0xab, 0xc9, 0x01, 0x20, 0x28, 0x38, 0x00, 0x00, 0x00, 0x00, 0x62, 0x00, 0x28, 0x67, 0x93, 0xd7, 0x7f, 0xf0, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x39, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x77, 0xa0, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
    {0x8e, 0xfd, 0xff, 0xeb, 0xef, 0x3f, 0xa0, 0xfb, 0xbf, 0x3f, 0x1c, 0x00, 0x00, 0x02, 0x00, 0x20, 0xef, 0xd3, 0xd7, 0xff, 0xfe, 0x27, 0xfc, 0xff, 0xfb, 0xff, 0xf9, 0xee, 0x00, 0x01, 0x00, 0x00},
    {0x8e, 0xff, 0xff, 0xeb, 0xef, 0x7f, 0xa0, 0xfb, 0xbf, 0x3f, 0x1c, 0x00, 0x00, 0x02, 0x00, 0x20, 0x67, 0x93, 0xd7, 0xff, 0xf4, 0x07, 0xd0, 0xa1, 0x03, 0x37, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00},
};

// arm9.bin::020610C0
void LoadItemParameters(void)
{
    gTeamInventoryRef = &gTeamInventory;
    gItemParametersFile = OpenFileAndGetFileDataPtr("itempara", &gSystemFileArchive);
    gItemParametersData = (ItemDataEntry *) gItemParametersFile->data;
    // More in NDS including loading to vram and UnusedGetSir0Ptr()
}

// arm9.bin::020610b4
TeamInventory *GetMoneyItemsInfo(void)
{
    return &gTeamInventory;
}

// arm9.bin::02061034
void InitializeMoneyItems(void)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++)
        gTeamInventoryRef->teamItems[i].flags = 0;

    for (i = 0; i < STORAGE_SIZE; i++)
        gTeamInventoryRef->teamStorage[i] = 0;

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++)
        InitKecleonShopItem(i);

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++)
        InitKecleonWareItem(i);

    gTeamInventoryRef->teamMoney = 0;
    gTeamInventoryRef->teamSavings = 0;
    EnsurePerpetualGummisInStorage();
}

/*
 * Team money/savings are stored as 24-bit fields in the save blob. ReadBits only
 * writes those 24 bits and leaves the s32 high byte untouched. A dirty high byte
 * makes teamMoney negative: PrintNumOnWindow still shows the low digits (so shops
 * look funded) while spend checks fail. Mask + clamp after any 24-bit restore.
 */
void SanitizeTeamMoney(void)
{
    s32 money = (s32)((u32)gTeamInventoryRef->teamMoney & 0x00FFFFFF);
    s32 savings = (s32)((u32)gTeamInventoryRef->teamSavings & 0x00FFFFFF);

    if (money > MAX_TEAM_MONEY)
        money = MAX_TEAM_MONEY;
    if (savings > MAX_TEAM_SAVINGS)
        savings = MAX_TEAM_SAVINGS;

    gTeamInventoryRef->teamMoney = money;
    gTeamInventoryRef->teamSavings = savings;
}

s32 GetBagItemsPerPage(void)
{
    if (gRuntimeConfig.pmd2_rank_rewards)
        return BAG_ITEMS_PER_PAGE_RANK;
    return BAG_ITEMS_PER_PAGE_VANILLA;
}

#ifdef SKY_STORY
/* Explorers of Sky's bag grows with the story, not the rank: EoS's
 * BAG_CAPACITY_TABLE (arm9), indexed by $SCENARIO_BALANCE_FLAG
 * (SKY_SCENARIO_BALANCE_FLAG, set by the story's scenes: 1 after Drowzee,
 * 2 at m08a0301, 3 at m10a1213). Every entry is whole 8-item pages and at
 * most INVENTORY_SIZE (the bag's array in EWRAM and the save hold 48). */
static const u8 sSkyBagCapacityByLevel[] = {16, 24, 32, 40, 40, 40, 48, 48};

static s32 GetSkyBagCapacity(void)
{
    s32 level = GetScriptVarValue(NULL, SKY_SCENARIO_BALANCE_FLAG);
    u32 main, sub;
    s32 floorLevel = 0;

    /* A debug scene jump skips the scenes that set the flag: the main
     * scenario past each of them gives the level at least (m03a1314 at (4,7),
     * m08a0301 at (9,1), m10a1213 at (11,5)). */
    GetScriptVarScenario(SCENARIO_MAIN, &main, &sub);
    if (main >= 12)
        floorLevel = 3;
    else if (main >= 10)
        floorLevel = 2;
    else if (main >= 5)
        floorLevel = 1;
    if (level < floorLevel)
        level = floorLevel;

    if (level < 0)
        level = 0;
    if (level >= (s32)ARRAY_COUNT(sSkyBagCapacityByLevel))
        level = ARRAY_COUNT(sSkyBagCapacityByLevel) - 1;
    return sSkyBagCapacityByLevel[level];
}
#endif

s32 GetBagPageCount(void)
{
    s32 pages;

    if (!gRuntimeConfig.pmd2_rank_rewards)
        return BAG_PAGES_MIN;

#ifdef SKY_STORY
    pages = GetSkyBagCapacity() / BAG_ITEMS_PER_PAGE_RANK;
#else
    pages = BAG_PAGES_MIN + GetRescueTeamRank();
#endif
    if (pages > BAG_PAGES_MAX)
        pages = BAG_PAGES_MAX;
    return pages;
}

s32 GetBagCapacityForRank(u8 rank)
{
    s32 pages;

    if (!gRuntimeConfig.pmd2_rank_rewards)
        return INVENTORY_SIZE_VANILLA;

#ifdef SKY_STORY
    /* The rank does not change the bag (no rank-up bag message). */
    return GetBagCapacity();
#endif
    pages = BAG_PAGES_MIN + rank;
    if (pages > BAG_PAGES_MAX)
        pages = BAG_PAGES_MAX;
    return pages * BAG_ITEMS_PER_PAGE_RANK;
}

s32 GetBagCapacity(void)
{
    if (!gRuntimeConfig.pmd2_rank_rewards)
        return INVENTORY_SIZE_VANILLA;
    return GetBagPageCount() * BAG_ITEMS_PER_PAGE_RANK;
}

/* PMD2 explorer-rank item prizes, mapped onto Rescue Team ranks. */
u8 GetRankRewardItemId(u8 rank)
{
    static const u8 sRankRewardItems[MAX_TEAM_RANKS] = {
        [NORMAL_RANK] = ITEM_NOTHING,
        [BRONZE_RANK] = ITEM_SITRUS_BERRY,
        [SILVER_RANK] = ITEM_ZINC,
        [GOLD_RANK] = ITEM_GINSENG,
        [PLATINUM_RANK] = ITEM_PROTEIN,   /* PMD2 Diamond */
        [DIAMOND_RANK] = ITEM_CALCIUM,    /* PMD2 Super */
        [LUCARIO_RANK] = ITEM_JOY_SEED,   /* PMD2 Hyper / Master */
    };

    if (!gRuntimeConfig.pmd2_rank_rewards)
        return ITEM_NOTHING;
    if (rank >= MAX_TEAM_RANKS)
        return ITEM_NOTHING;
    return sRankRewardItems[rank];
}

void GrantRankRewardItem(ItemId itemId)
{
    Item item;

    if (itemId == ITEM_NOTHING)
        return;

    ItemIdToItem(&item, itemId, FALSE);
    if (AddItemToInventory(&item))
        MoveToStorage(&item);
}

s32 GetMaxStorageQuantity(void)
{
    if (gRuntimeConfig.compact_kangaskhan_storage)
        return MAX_STORAGE_QUANTITY_COMPACT;
    return MAX_STORAGE_QUANTITY_U8;
}

#ifdef SKY_STORY
/* The most of one item storage holds. */
s32 GetMaxStorageQuantityOf(ItemId itemId)
{
    if (itemId >= STORAGE_BASE_SIZE)
        return STORAGE_EXTRA_MAX;
    return GetMaxStorageQuantity();
}
#endif

s32 GetStorageUsedCount(void)
{
    s32 i;
    s32 total = 0;

    /* Storage stack items (Stick/Gravelerock when compact; else all thrown)
     * count as 1 toward ranked capacity; other items count by quantity. */
    for (i = 0; i < STORAGE_SIZE; i++) {
        if (gTeamInventoryRef->teamStorage[i] == 0)
            continue;
        if (IsStorageStackItem(i))
            total++;
        else
            total += gTeamInventoryRef->teamStorage[i];
    }
    return total;
}

s32 GetStorageCapacityForRank(u8 rank)
{
    static const s32 sStorageCapacityByRank[MAX_TEAM_RANKS] = {
        [NORMAL_RANK] = STORAGE_CAPACITY_NORMAL,
        [BRONZE_RANK] = STORAGE_CAPACITY_BRONZE,
        [SILVER_RANK] = STORAGE_CAPACITY_SILVER,
        [GOLD_RANK] = STORAGE_CAPACITY_GOLD,
        [PLATINUM_RANK] = STORAGE_CAPACITY_PLATINUM,
        [DIAMOND_RANK] = STORAGE_CAPACITY_PLATINUM,
        [LUCARIO_RANK] = STORAGE_CAPACITY_PLATINUM,
    };

    if (!gRuntimeConfig.pmd2_rank_rewards)
        return STORAGE_CAPACITY_UNLIMITED;
    if (rank >= MAX_TEAM_RANKS)
        rank = LUCARIO_RANK;
    return sStorageCapacityByRank[rank];
}

s32 GetStorageCapacity(void)
{
    return GetStorageCapacityForRank(GetRescueTeamRank());
}

s32 GetStorageDepositQuantity(const Item *slot)
{
    if (IsThrownItem(slot->id))
        return slot->quantity;
    return 1;
}

/* Ranked-capacity cost of depositing `quantity` of itemId.
 * Storage stack items cost 1 only when opening a new stack (id was empty). */
s32 GetStorageDepositCapacityCost(ItemId itemId, s32 quantity)
{
    if (quantity <= 0 || itemId >= STORAGE_SIZE)
        return 0;
    if (IsStorageStackItem(itemId))
        return (gTeamInventoryRef->teamStorage[itemId] == 0) ? 1 : 0;
    return quantity;
}

bool8 CanAddQuantityToStorage(ItemId itemId, s32 quantity)
{
    s32 newQty;
    s32 maxQty;
    s32 used;
    s32 capacity;
    s32 cost;

    if (quantity <= 0 || itemId >= STORAGE_SIZE || !IsNotMoneyOrUsedTMItem(itemId))
        return FALSE;

    maxQty = GetMaxStorageQuantityOf(itemId);
    newQty = gTeamInventoryRef->teamStorage[itemId] + quantity;
    if (newQty > maxQty)
        return FALSE;

    cost = GetStorageDepositCapacityCost(itemId, quantity);
    used = GetStorageUsedCount();
    capacity = GetStorageCapacity();
    if (used + cost > capacity)
        return FALSE;

    return TRUE;
}

bool8 IsBagFull(void)
{
    return GetNumberOfFilledInventorySlots() >= GetBagCapacity();
}

// arm9.bin::02060FE4
s32 GetNumberOfFilledInventorySlots(void)
{
  s32 i;
  s32 count;
  s32 capacity = GetBagCapacity();

  count = 0;
  for(i = 0; i < capacity; i++)
  {
    if ((gTeamInventoryRef->teamItems[i].flags & ITEM_FLAG_EXISTS) != 0) {
      count++;
    }
  }
  return count;
}

// arm9.bin::02060FB0
bool8 IsThrownItem(ItemId id)
{
  if ((GetItemCategory(id) != CATEGORY_THROWN_LINE) && (GetItemCategory(id) != CATEGORY_THROWN_ARC))
    return FALSE;
  else
    return TRUE;
}

/* Items that occupy one ranked-capacity slot regardless of quantity.
 * Compact mode: only Stick and Gravelerock. Otherwise: all thrown items.
 * The sky build keeps every thrown item (Geo Pebble, Iron Thorn, ...) as one
 * stacked row with a count, as Explorers of Sky's storage does (DEC-136). */
bool8 IsStorageStackItem(ItemId id)
{
#ifndef SKY_STORY
    if (gRuntimeConfig.compact_kangaskhan_storage)
        return (id == ITEM_STICK || id == ITEM_GRAVELEROCK);
#endif
    return IsThrownItem(id);
}

// arm9.bin::02060F04
#ifdef SKY_STORY
void ItemIdToItem(Item *item, ItemId id, bool8 makeSticky)
#else
void ItemIdToItem(Item *item, u8 id, bool8 makeSticky)
#endif
{
    if (id != ITEM_NOTHING) {
        item->flags = ITEM_FLAG_EXISTS;
        item->id = id;
        if (IsThrownItem(id)) {
            s32 min = GetThrownItemQuantityLimit(id, MIN_SPAWN_AMOUNT);
            s32 max = GetThrownItemQuantityLimit(id, MAX_SPAWN_AMOUNT);
            item->quantity = RandRange(min, max);
        }
        else if (GetItemCategory(id) == CATEGORY_POKE) {
            item->quantity = 1;
        }
        else {
            item->quantity  = 0;
        }

        if (makeSticky) {
            item->flags |= ITEM_FLAG_STICKY;
        }
    }
    else {
        item->flags = 0;
        item->id = ITEM_NOTHING;
        item->quantity  = 0;
    }
}

// arm9.bin::02060E80
void InitBulkItem(BulkItem *dst, ItemId id)
{
    if (id != ITEM_NOTHING) {
        dst->id = id;
        if (IsThrownItem(id)) {
            s32 min = GetThrownItemQuantityLimit(id, MIN_SPAWN_AMOUNT);
            s32 max = GetThrownItemQuantityLimit(id, MAX_SPAWN_AMOUNT);
            dst->quantity = RandRange(min, max);
        }
        else if (GetItemCategory(id) == CATEGORY_POKE)
            dst->quantity = 1;
        else
            dst->quantity = 0;
    }
    else {
        dst->id = ITEM_NOTHING;
        dst->quantity = 0;
    }
}

// arm9.bin::02060DF0
void BulkItemToItem(Item *dst, BulkItem *src)
{
    u8 is_throwable;

    if (src->id != ITEM_NOTHING) {
        dst->flags = ITEM_FLAG_EXISTS;
        dst->id = src->id;
        is_throwable = IsThrownItem(dst->id);
        if (is_throwable != 0 || GetItemCategory(dst->id) == CATEGORY_POKE)
            dst->quantity = src->quantity;
        else if (dst->id == ITEM_TM_USED_TM)
            dst->quantity = src->quantity;
        else
            dst->quantity = 0;
    }
    else {
        ZeroOutItem(dst);
    }
}

// arm9.bin::02060DC0
void ItemToBulkItem(BulkItem *dst, Item *src)
{
    if (ItemExists(src)) {
        dst->id = src->id;
        dst->quantity = src->quantity;
    }
    else {
        dst->id = ITEM_NOTHING;
    }
}

// arm9.bin::02060DA8
u8 GetItemCategory(ItemId index)
{
    return gItemParametersData[index].category;
}

// arm9.bin::02060D44
s32 GetStackBuyValue(Item *param_1)
{
    if (param_1->id == ITEM_POKE)
        return GetMoneyValue(param_1);
    else if (IsThrownItem(param_1->id))
        return gItemParametersData[param_1->id].buyPrice * param_1->quantity;
    else
        return gItemParametersData[param_1->id].buyPrice;
}

// arm9.bin::02060CE0
s32 GetStackSellValue(Item *param_1)
{
    if (param_1->id == ITEM_POKE)
        return GetMoneyValue(param_1);
    else if (IsThrownItem(param_1->id))
        return gItemParametersData[param_1->id].sellPrice * param_1->quantity;
    else
        return gItemParametersData[param_1->id].sellPrice;
}

// arm9.bin::02060C7C
s32 GetActualBuyPrice(Item *param_1)
{
    if (!IsShoppableItem(param_1->id))
        return 0;
    else if (IsThrownItem(param_1->id))
        return gItemParametersData[param_1->id].buyPrice * param_1->quantity;
    else
        return gItemParametersData[param_1->id].buyPrice;
}

// arm9.bin::02060C18
s32 GetActualSellPrice(Item *param_1)
{
    if (!IsShoppableItem(param_1->id))
        return 0;
    else if (IsThrownItem(param_1->id))
        return gItemParametersData[param_1->id].sellPrice * param_1->quantity;
    else
        return gItemParametersData[param_1->id].sellPrice;
}

// arm9.bin::02060C00
s32 GetItemBuyPrice(ItemId id)
{
    return gItemParametersData[id].buyPrice;
}

// arm9.bin::02060BE8
s32 GetItemSellPrice(ItemId id)
{
    return gItemParametersData[id].sellPrice;
}

// arm9.bin::02060BD0
s32 GetItemOrder(ItemId id)
{
    return gItemParametersData[id].order;
}

// arm9.bin::02060BB8
s32 GetItemPalette(ItemId id)
{
    return gItemParametersData[id].palette;
}

// arm9.bin::02060BA0
u32 GetItemActionType(ItemId id)
{
    return gItemParametersData[id].actionType;
}

// arm9.bin::02060B84
u32 GetThrownItemQuantityLimit(ItemId id, u32 rangeIndex)
{
    return gItemParametersData[id].spawnAmountRange[rangeIndex];
}

// arm9.bin::02060B6C
u8 *GetItemDescription(ItemId id)
{
    return gItemParametersData[id].description;
}

// arm9.bin::02060B50
bool8 TestItemAIFlag(ItemId id, u32 aiFlag)
{
    return gItemParametersData[id].aiFlags[aiFlag];
}

// a2 is always NULL
// This func probably appends the quantity of 1, but I haven't checked
// If it appends quantity, we can rename the func
// arm9.bin::02060AEC
void BufferItemName(u8* dest, ItemId id, struct unkStruct_8090F58* a2)
{
    u8 acStack104[80]; // 85 in NDS
    Item unkItem;

    strncpy(acStack104, gItemParametersData[id].name, 80);
    ItemIdToItem(&unkItem, id, 0);
    unkItem.quantity = 1;
    sub_8090F58(dest, acStack104, &unkItem, a2);
}

// arm9.bin::020608CC
void sub_8090E14(u8* ext_buffer, Item* slot, const struct unkStruct_8090F58* a3)
{
  s32 unk8 = 0;
  u8 buffer[80]; // 84 in NDS

  if (a3)
    unk8 = a3->unk8 != 0;

  if (GetItemCategory(slot->id) == CATEGORY_THROWN_LINE) {
    // I feel like these labels might actually be there...
    if (unk8) {
      sprintfStatic(buffer, "%s %d", gItemParametersData[slot->id].name, slot->quantity);
    }
    else {
      sprintfStatic(buffer, "%s", gItemParametersData[slot->id].name);
    }
  }
  else if (GetItemCategory(slot->id) == CATEGORY_THROWN_ARC) {
    if (unk8) {
      sprintfStatic(buffer, "%s %d", gItemParametersData[slot->id].name, slot->quantity);
    }
    else {
      sprintfStatic(buffer, "%s", gItemParametersData[slot->id].name);
    }
  }
  else if (slot->id == ITEM_POKE) {
    sprintfStatic(buffer, _("%d {POKE}"), GetMoneyValue(slot));
  }
  else {
    strncpy(buffer, gItemParametersData[slot->id].name, 80);
  }

  if (slot->flags & ITEM_FLAG_STICKY) {
    sprintfStatic(ext_buffer, _("{ICON_STICKY}%s"), buffer);
    strncpy(buffer, ext_buffer, 80);
  }

  if (a3) {
    if (a3->unk4 && (slot->flags & ITEM_FLAG_SET)) {
      sprintfStatic(ext_buffer, _("{ICON_SET}%s"), buffer);
      strncpy(buffer, ext_buffer, 80);
    }
    if ((*(u32*)a3 == 1) || (*(u32*)a3 == 3)) {
        if (slot->flags & ITEM_FLAG_IN_SHOP) {
          sub_8090F58(ext_buffer, buffer, slot, a3);
          return;
        }
      strncpy(ext_buffer, buffer, 80);
      return;
    }
  }
  else {
    strncpy(ext_buffer, buffer, 80);
    return;
  }

  sub_8090F58(ext_buffer, buffer, slot, a3);
  return;
}

// arm9.bin::020607E4
static void sub_8090F58(u8* a1, u8 *a2, Item *slot, const struct unkStruct_8090F58* a4)
{
  u32 unk0;
  s32 value;
  u8 buffer[40]; // 44 in NDS

  if (!a4) {
    strncpy(a1, a2, 80);
    return;
  }
  else {
    unk0 = a4->unk0;
    switch (unk0) {
      case 1:
      case 2:
        value = GetStackBuyValue(slot);
        break;
      case 3:
      case 4:
        value = GetStackSellValue(slot);
        break;
      default:
        value = 0;
        break;
    }

    if (!value) {
      strncpy(a1, a2, 80);
      return;
    }
  }

  if (a4->unk6) {
    WriteHighDecimal(value, buffer, 1);
    sprintfStatic(a1, _("%s{MOVE_X_POSITION}%c{COLOR GREEN_RAW}%s{RESET}"), a2, a4->unk6, buffer);
  }
  else {
    WriteHighDecimal(value, buffer, 0);
    sprintfStatic(a1, _("%s{COLOR GREEN_RAW}%s{RESET}"), a2, buffer);
  }
}

static const s32 sPowersOfTen[] = {100000, 10000, 1000, 100, 10};
static const u8 sHighDigits[][2] = {
    {0x83, 0x9F},
    {0x83, 0xA0},
    {0x83, 0xA1},
    {0x83, 0xA2},
    {0x83, 0xA3},
    {0x83, 0xA4},
    {0x83, 0xA5},
    {0x83, 0xA6},
    {0x83, 0xA7},
    {0x83, 0xA8},
    {0, 0},
};

UNUSED static const u8 *const sHighDigitsPtr = sHighDigits[0];

// arm9.bin::020606E0
s32 WriteHighDecimal(s32 a1, u8 *strbuf, u8 a3)
{
    s32 i, count;
    s32 cond = 0;

    count = 0;
    for (i = 0; i < 5; i++) {
        s32 div;

        div = 0;
        while (a1 >= sPowersOfTen[i]) {
            a1 -= sPowersOfTen[i];
            div++;
        }

        if (div > 9) {
            div = 9;
        }

        if (div) {
            cond = 1;
            *strbuf++ = sHighDigits[div][0];
            *strbuf++ = sHighDigits[div][1];
            count++;
        }
        else if (cond) {
            *strbuf++ = sHighDigits[0][0];
            *strbuf++ = sHighDigits[0][1];
            count++;
        }
        else if (a3) {
            *strbuf++ = 96;  // ` character?
        }
    }

    *strbuf++ = sHighDigits[a1][0];
    *strbuf   = sHighDigits[a1][1];
    count += 1;
    strbuf[1] = '\0';  // null termination
    return count;
}

// arm9.bin::02060614
void FillInventoryGaps(void)
{
  // fill inventory gaps
  s32 slot_checking = 0;
  s32 last_filled = 0;
  s32 capacity = GetBagCapacity();

  do {
    while (slot_checking < capacity) {
      if (slot_checking[gTeamInventoryRef->teamItems].flags & ITEM_FLAG_EXISTS) {
        break;
      }
      // find next empty slot
      slot_checking++;
    }

    if (slot_checking == capacity) {
      break;
    }

    if (slot_checking > last_filled) {
      // shift it down
      gTeamInventoryRef->teamItems[last_filled] = gTeamInventoryRef->teamItems[slot_checking];
    }
    slot_checking++;
    last_filled++;
  } while (TRUE);

  // clear out the rest of the slots
  for (; last_filled < INVENTORY_SIZE; last_filled++) {
      ZeroOutItem(&gTeamInventoryRef->teamItems[last_filled]);
  }
}

// arm9.bin::020605A4
s32 FindItemInInventory(ItemId id)
{
    s32 i;
    s32 capacity = GetBagCapacity();

    for (i = 0; i < capacity; i++) {
        if ((gTeamInventoryRef->teamItems[i].flags & ITEM_FLAG_EXISTS)
            && gTeamInventoryRef->teamItems[i].id == id) {
            return i;
        }
    }

    return -1;
}

// arm9.bin::02060540
s32 GetItemCountInInventory(ItemId id)
{
    s32 i;
    s32 count = 0;
    s32 capacity = GetBagCapacity();

    for (i = 0; i < capacity; i++) {
        if (ItemExists(&gTeamInventoryRef->teamItems[i])
            && gTeamInventoryRef->teamItems[i].id == id) {
            count++;
        }
    }

    return count;
}

// arm9.bin::0206049C
s32 GetItemPossessionCount(ItemId id)
{
    s32 count = GetItemCountInInventory(id);
    s32 i = 0;

    for (i = 0; i < NUM_MONSTERS; i++) {
        Pokemon *mon = &gRecruitedPokemonRef->pokemon[i];
        if (PokemonExists(mon)
        && PokemonIsOnTeam(mon)
        && (mon->heldItem.id != ITEM_NOTHING)
        && (mon->heldItem.id == id))
        {
            count++;
        }
    }
    return count;
}

// arm9.bin::0206042C
void ShiftItemsDownFrom(s32 start)
{
    s32 i, j;
    s32 capacity = GetBagCapacity();

    for (i = start, j = start + 1; i < capacity - 1; i++, j++)
        gTeamInventoryRef->teamItems[i] = gTeamInventoryRef->teamItems[j];

    gTeamInventoryRef->teamItems[capacity - 1].id = ITEM_NOTHING;
    gTeamInventoryRef->teamItems[capacity - 1].flags = 0;
}

// arm9.bin::02060400
void ClearItemSlotAt(u32 index)
{
    gTeamInventoryRef->teamItems[index].id = ITEM_NOTHING;
    gTeamInventoryRef->teamItems[index].flags = 0;
}

// arm9.bin::020603D4
#ifdef SKY_STORY
bool8 AddItemIdToInventory(ItemId id, bool8 makeSticky)
#else
bool8 AddItemIdToInventory(u8 id, bool8 makeSticky)
#endif
{
    Item item;

    ItemIdToItem(&item, id, makeSticky);
    return AddItemToInventory(&item);
}

// arm9.bin::020603B0
bool8 AddHeldItemToInventory(BulkItem* slot)
{
    Item temp;

    BulkItemToItem(&temp, slot);
    return AddItemToInventory(&temp);
}

// arm9.bin::02060330
bool8 AddItemToInventory(const Item* slot)
{
    s32 i;
    s32 capacity = GetBagCapacity();

    // try to add item to inventory, return 1 if failed
    for (i = 0; i < capacity; i++) {
        if (!ItemExists(&gTeamInventoryRef->teamItems[i])) {
            gTeamInventoryRef->teamItems[i] = *slot;
            NoteAchievementItemObtained(slot->id);
            return FALSE;
        }
    }
    return TRUE;
}

// arm9.bin::02060178
void ConvertMoneyItemToMoney(void)
{
    s32 i, j;
    s32 capacity = GetBagCapacity();

    for (i = 0; i < capacity; i++) {
        Item *item = &gTeamInventoryRef->teamItems[i];
        if (ItemExists(item) && item->id == ITEM_POKE) {
            AddToTeamMoney(GetMoneyValue(item));
            ZeroOutItem(item);
        }
    }
    FillInventoryGaps();

    for (i = 0; i < capacity; i++) {
        s32 lowestIndex = -1;

        if (ItemExists(&gTeamInventoryRef->teamItems[i])) {
            s32 lowestOrder = GetItemOrder(gTeamInventoryRef->teamItems[i].id);

            for (j = i + 1; j < capacity; j++) {
                if (ItemExists(&gTeamInventoryRef->teamItems[j]) && lowestOrder > GetItemOrder(gTeamInventoryRef->teamItems[j].id)) {
                    lowestIndex = j;
                    lowestOrder = GetItemOrder(gTeamInventoryRef->teamItems[j].id);
                }
            }

            if (lowestIndex >= 0) {
                // swap the slots
                Item temp = gTeamInventoryRef->teamItems[i];
                gTeamInventoryRef->teamItems[i] = gTeamInventoryRef->teamItems[lowestIndex];
                gTeamInventoryRef->teamItems[lowestIndex] = temp;
            }
        }
    }
    FillInventoryGaps();
}

// arm9.bin::02060134
void AddToTeamMoney(s32 amount)
{
    s32 clamped_money;

    gTeamInventoryRef->teamMoney += amount;

    // clamp money
    clamped_money = MAX_TEAM_MONEY;

    if (gTeamInventoryRef->teamMoney <= MAX_TEAM_MONEY) {
        if (gTeamInventoryRef->teamMoney >= 0)
            return;

        clamped_money = 0;
    }

    gTeamInventoryRef->teamMoney = clamped_money;
}

// arm9.bin::0206011C
u16 GetItemMoveID(ItemId index)
{
    return gItemParametersData[index].moveID;
}

// arm9.bin::0205FFA0
u32 sub_80913E0(Item* slot, u32 windowId, STATUSTEXTS(statuses))
{
    u8 buffer88[88]; // some struct

    GetItemDescription(slot->id);
    BufferItemName(buffer88, slot->id, NULL);

    if (slot->id == ITEM_TM_USED_TM) {
        // empty TM
#ifdef SKY_STORY
        BufferItemName(gFormatBuffer_Items[0], SkyMore_UsedTmId(slot->quantity), NULL);
#else
        BufferItemName(gFormatBuffer_Items[0], (u8)(slot->quantity + 125), NULL);
#endif
    }

    sub_80073B8(windowId);
    PrintFormattedStringOnWindow(16, 0, buffer88, windowId, 0);
    PrintFormattedStringOnWindow(8, 24, GetItemDescription(slot->id), windowId, 0);

    if (GetItemCategory(slot->id) == CATEGORY_TMS_HMS) {
        Move *buffer8 = (Move*) (buffer88 + 80); // field in struct
        u16 move = GetItemMoveID(slot->id);
        u8 moves_data;
        const u8* typestring;
        u32 result;

        InitPokemonMove(buffer8, move);
        AddDoubleUnderScoreHighlight(windowId, 4, 82, 200, COLOR_WHITE_2);
        PrintFormattedStringOnWindow(4, 84, gTextType, windowId, 0);
        moves_data = GetMoveType(buffer8);
        typestring = GetUnformattedTypeString(moves_data);
        PrintFormattedStringOnWindow(64, 84, typestring, windowId, 0);
        result = GetMoveBasePP(buffer8);
        gFormatArgs[0] = result;
        PrintFormattedStringOnWindow(128, 84, gText_PP_Value0, windowId, 0);
    }

    sub_80073E0(windowId);
    return PrepareStatusStringArrays(GetItemDescription(slot->id), statuses);
}

// arm9.bin::0205FF28
bool8 IsShoppableItem(u32 id)
{
    ItemId id_;
    id = (ItemId)id;
    id_ = id;

    if (id != ITEM_NOTHING
        && id != ITEM_POKE
        && id != ITEM_ROCK_PART
        && id != ITEM_ICE_PART
        && id != ITEM_STEEL_PART
        && id != ITEM_MUSIC_BOX
        && GetItemSellPrice(id_)
        && GetItemBuyPrice(id_))
        return TRUE;

    return FALSE;
}

// arm9.bin::0205FEFC
bool8 IsNotMoneyOrUsedTMItem(ItemId id)
{
    if (id == ITEM_NOTHING)
        return FALSE;
    if (id == ITEM_POKE)
        return FALSE;
    if (id == ITEM_TM_USED_TM)
        return FALSE;
    return TRUE;
}

// arm9.bin::0205FEAC
bool8 IsNotSpecialItem(ItemId id)
{
    if (id == ITEM_NOTHING)
        return FALSE;
    if (id == ITEM_POKE)
        return FALSE;
    if (id == ITEM_ROCK_PART)
        return FALSE;
    if (id == ITEM_ICE_PART)
        return FALSE;
    if (id == ITEM_STEEL_PART)
        return FALSE;
    if (id == ITEM_MUSIC_BOX)
        return FALSE;
    return TRUE;
}

// arm9.bin::0205FE78
bool8 IsEdibleItem(ItemId id)
{
    if (!(GetItemCategory(id) == CATEGORY_BERRIES_SEEDS_VITAMINS
        || GetItemCategory(id) == CATEGORY_FOOD_GUMMIES)) {
        return FALSE;
    }
    return TRUE;
}

// arm9.bin::0205FE10
bool8 IsHMItem(ItemId id)
{
    if (id == ITEM_HM_CUT)
        return TRUE;
    if (id == ITEM_HM_FLY)
        return TRUE;
    if (id == ITEM_HM_SURF)
        return TRUE;
    if (id == ITEM_HM_STRENGTH)
        return TRUE;
    if (id == ITEM_HM_FLASH)
        return TRUE;
    if (id == ITEM_HM_ROCK_SMASH)
        return TRUE;
    if (id == ITEM_HM_WATERFALL)
        return TRUE;
    if (id == ITEM_HM_DIVE)
        return TRUE;
    return FALSE;
}

// arm9.bin::0205FDFC
u32 GetMoneyValue(Item* slot)
{
    return gUnknown_810A3F0[slot->quantity];
}

// arm9.bin::0205FDE8
u32 GetMoneyValueHeld(BulkItem* slot)
{
    // potentially different slot type (used for held item)
    return gUnknown_810A3F0[slot->quantity];
}

static const u16 sGummiStatBoostsFlags[] = {1, 2, 4, 8};

// arm9.bin::0205FC30
void GetGummiItemStatBoost(Pokemon* pokemon, ItemId id, bool8 checkBoostFlags, Gummi *gummi)
{
  // item stat buff?
  s8 result;

  gummi->boostAmount = (u16)-1;
  gummi->flags = 0;
  result = IsGummiItem(id);
  if (result) {
    u8 pokemon_type_0 = GetPokemonType(pokemon->speciesNum, 0);
    u8 pokemon_type_1 = GetPokemonType(pokemon->speciesNum, 1);
    u32 gummi_index = (id == ITEM_WONDER_GUMMI)
        ? GetBestGummiIndexForTypes(pokemon_type_0, pokemon_type_1)
        : id - ITEM_WHITE_GUMMI + 1;
    s32 value0;
    s32 value1;
    s32 diff;
    u16 boost_amount;

    value0 = gTypeGummiIQBoost[pokemon_type_0][gummi_index];
    value1 = gTypeGummiIQBoost[pokemon_type_1][gummi_index];
    diff  = pokemon->IQ;

    pokemon->IQ += value0 + value1;
    diff = pokemon->IQ - diff;
    if (pokemon->IQ <= 0) {
      pokemon->IQ = 1;
    }
    if (pokemon->IQ > 999) {
      pokemon->IQ = 999;
    }

    boost_amount = 0;
    if (diff <= 8) {
      boost_amount = 1;
      if (diff <= 4) {
        boost_amount = 3;
        if (diff > 2) {
          boost_amount = 2;
        }
      }
    }
    gummi->boostAmount = boost_amount;
    if (!checkBoostFlags) {
      u16 boost_flags;
      if (!boost_amount && RandInt(16) == 10) {
        // supa gummi (all stats boost)
        boost_flags = 0xf;
      }
      else {
        s32 random_index = RandInt(4);
        boost_flags = sGummiStatBoostsFlags[random_index];
      }

      gummi->flags = boost_flags;
      boost_flags = gummi->flags;
      if (gummi->flags & 1) {
        if (pokemon->offense.att[OFFENSE_NRM] < 255) {
          pokemon->offense.att[OFFENSE_NRM]++;
        }
        else {
          // fix operand order
          u16 unk2 = gummi->flags;
          unk2 &= ~1;
          gummi->flags &= unk2;
        }
      }
      if (gummi->flags & 2) {
        if (pokemon->offense.att[OFFENSE_SP] < 255) {
          pokemon->offense.att[OFFENSE_SP]++;
        }
        else {
          gummi->flags &= ~2;
        }
      }
      if (gummi->flags & 4) {
        if (pokemon->offense.def[OFFENSE_NRM] < 255) {
          pokemon->offense.def[OFFENSE_NRM]++;
        }
        else {
          gummi->flags &= ~4;
        }
      }
      if (gummi->flags & 8) {
        if (pokemon->offense.def[OFFENSE_SP] < 255) {
          pokemon->offense.def[OFFENSE_SP] ++;
        }
        else {
          gummi->flags &= ~8;
        }
      }
    }
  }
}

// arm9.bin::0205FC10
/* Wonder Gummi acts as whichever gummi the eater's types like best. */
u8 GetBestGummiIndexForTypes(u8 type0, u8 type1)
{
    s32 i;
    u8 best = 1;
    s32 bestBoost = gTypeGummiIQBoost[type0][1] + gTypeGummiIQBoost[type1][1];

    for (i = 2; i < NUMBER_OF_GUMMIS; i++) {
        s32 boost = gTypeGummiIQBoost[type0][i] + gTypeGummiIQBoost[type1][i];

        if (boost > bestBoost) {
            bestBoost = boost;
            best = i;
        }
    }
    return best;
}

bool8 IsGummiItem(ItemId id)
{
    if (id == ITEM_WONDER_GUMMI)
        return TRUE;
    if (id < ITEM_WHITE_GUMMI)
        return FALSE;
    if (id > ITEM_SILVER_GUMMI)
        return FALSE;
    return TRUE;
}

// arm9.bin::0205FBA4
bool8 HasGummiItem(void)
{
    s32 i;
    s32 capacity = GetBagCapacity();

    for (i = 0; i < capacity; i++) {
        if (ItemExists(&gTeamInventoryRef->teamItems[i])
            && IsGummiItem(gTeamInventoryRef->teamItems[i].id)) {
            return TRUE;
        }
    }

    return FALSE;
}

/* When enabled, Kangaskhan storage never drops below 1 of each gummi type. */
void EnsurePerpetualGummisInStorage(void)
{
    s32 id;

    if (!gRuntimeConfig.perpetual_gummis)
        return;

    for (id = ITEM_WHITE_GUMMI; id <= ITEM_SILVER_GUMMI; id++) {
        if (gTeamInventoryRef->teamStorage[id] < 1)
            gTeamInventoryRef->teamStorage[id] = 1;
    }
}

// arm9.bin::0205FB18
void MoveToStorage(Item* slot)
{
    s32 add;
    s32 max;
    s32 qty;
    s32 cost;
    s32 space;

    if (slot->id >= STORAGE_SIZE)
        return;

    add = GetStorageDepositQuantity(slot);
    max = GetMaxStorageQuantityOf(slot->id);
    qty = gTeamInventoryRef->teamStorage[slot->id];

    if (qty + add > max)
        add = max - qty;
    if (add <= 0)
        return;

    cost = GetStorageDepositCapacityCost(slot->id, add);
    space = GetStorageCapacity() - GetStorageUsedCount();
    if (cost > space) {
        /* Stack items need 1 free slot; others clamp to remaining capacity. */
        if (IsStorageStackItem(slot->id))
            return;
        add = space;
        if (add <= 0)
            return;
    }

    gTeamInventoryRef->teamStorage[slot->id] = qty + add;
    NoteAchievementItemObtained(slot->id);
}

// arm9.bin::0205FAE4
s32 CountKecleonShopItems(void)
{
    s32 i;
    s32 counter = 0;

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++) {
        if (gTeamInventoryRef->kecleonShopItems[i].id)
            counter++;
    }

    return counter;
}

// arm9.bin::0205FAC0
void InitKecleonShopItem(u8 index)
{
    BulkItem* shopItem;

    shopItem = &gTeamInventoryRef->kecleonShopItems[index];
    shopItem->id = ITEM_NOTHING;
    shopItem->quantity = 0;
}

// arm9.bin::0205FAA8
BulkItem* GetKecleonShopItem(u8 i)
{
    return &gTeamInventoryRef->kecleonShopItems[i];
}

// arm9.bin::0205FA20
void FillKecleonShopGaps(void)
{
    s32 slot_checking = 0;
    s32 last_filled = 0;

    do {
        while (slot_checking < MAX_KECLEON_ITEM_SHOP_ITEMS) {
            if (gTeamInventoryRef->kecleonShopItems[slot_checking].id)
                break;

            // find next empty slot
            slot_checking++;
        }

        if (slot_checking == MAX_KECLEON_ITEM_SHOP_ITEMS)
            break;

        if (slot_checking > last_filled) {
            // shift it down
            gTeamInventoryRef->kecleonShopItems[last_filled] = gTeamInventoryRef->kecleonShopItems[slot_checking];
        }
        slot_checking++;
        last_filled++;
    } while (TRUE);

    // clear out the rest of the slots
    for (; last_filled < MAX_KECLEON_ITEM_SHOP_ITEMS; last_filled++)
        InitKecleonShopItem(last_filled);
}

// arm9.bin::0205F94C
static void SortKecleonShopInventory(void)
{
    s32 i;

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS - 1; i++) {
        s32 j;

        for (j = i + 1; j < MAX_KECLEON_ITEM_SHOP_ITEMS; j++) {
            s32 order_i = GetItemOrder(gTeamInventoryRef->kecleonShopItems[i].id);
            s32 order_j = GetItemOrder(gTeamInventoryRef->kecleonShopItems[j].id);

            if (order_i > order_j || (order_i == order_j && gTeamInventoryRef->kecleonShopItems[i].quantity < gTeamInventoryRef->kecleonShopItems[j].quantity)) {
                BulkItem str_i = gTeamInventoryRef->kecleonShopItems[i];
                gTeamInventoryRef->kecleonShopItems[i] = gTeamInventoryRef->kecleonShopItems[j];
                gTeamInventoryRef->kecleonShopItems[j] = str_i;
            }
        }
    }
}

// arm9.bin::0205F8B8
void ChooseKecleonShopInventory(u8 index)
{
    s32 setIds[] = {RANDOM_ITEMS_SET_KECLEON_SHOP_1, RANDOM_ITEMS_SET_KECLEON_SHOP_2, RANDOM_ITEMS_SET_KECLEON_SHOP_3, RANDOM_ITEMS_SET_KECLEON_SHOP_4};
    s32 i;

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++)
        InitKecleonShopItem(i);

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++) {
        s32 rand_1 = RandInt(9999);
        s32 rand_2 = RandInt(9999);

        AddKecleonShopItem(GetRandomItemForSet(setIds[index], rand_1, rand_2));
    }

    SortKecleonShopInventory();
    ChooseKecleonWareInventory(index);
}

// arm9.bin::0205F850
bool8 AddKecleonShopItem(ItemId itemIndex)
{
    BulkItem held;
    s32 i;

    InitBulkItem(&held, itemIndex); // initialize

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++) {
        if (!gTeamInventoryRef->kecleonShopItems[i].id) {
            gTeamInventoryRef->kecleonShopItems[i] = held;
            return FALSE;
        }
    }

    return TRUE;
}

// arm9.bin::0205f81C
u32 CountKecleonWareItems(void)
{
    s32 i;
    u32 count = 0;

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++) {
        if (gTeamInventoryRef->kecleonWareItems[i].id)
            count++;
    }

    return count;
}

// arm9.bin::0205F7F8
void InitKecleonWareItem(u8 index)
{
    BulkItem* wareItem = &gTeamInventoryRef->kecleonWareItems[index];
    wareItem->id = ITEM_NOTHING;
    wareItem->quantity = 0;
}

// arm9.bin::0205F7E0
BulkItem* GetKecleonWareItem(u8 index)
{
    return &gTeamInventoryRef->kecleonWareItems[index];
}

// arm9.bin::0205F758
void FillKecleonWareGaps(void)
{
    s32 slot_checking = 0;
    s32 last_filled = 0;

    do {
        while (slot_checking < MAX_KECLEON_WARE_SHOP_ITEMS) {
            if (gTeamInventoryRef->kecleonWareItems[slot_checking].id != ITEM_NOTHING)
                break;

            slot_checking++;
        }

        if (slot_checking == MAX_KECLEON_WARE_SHOP_ITEMS)
            break;

        if (slot_checking > last_filled) {
            // shift it down
            gTeamInventoryRef->kecleonWareItems[last_filled] = gTeamInventoryRef->kecleonWareItems[slot_checking];
        }
        slot_checking++;
        last_filled++;
    } while (TRUE);

    // clear out the rest of the slots
    for (; last_filled < MAX_KECLEON_WARE_SHOP_ITEMS; last_filled++)
        InitKecleonWareItem(last_filled);
}

// arm9.bin::0205F684
void SortKecleonWareInventory(void)
{
    s32 i;

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS - 1; i++) {
        s32 j;

        for (j = i + 1; j < MAX_KECLEON_WARE_SHOP_ITEMS; j++) {
            s32 order_i = GetItemOrder(gTeamInventoryRef->kecleonWareItems[i].id);
            s32 order_j = GetItemOrder(gTeamInventoryRef->kecleonWareItems[j].id);

            if (order_i > order_j || (order_i == order_j && gTeamInventoryRef->kecleonWareItems[i].quantity < gTeamInventoryRef->kecleonWareItems[j].quantity)) {
                BulkItem str_i = gTeamInventoryRef->kecleonWareItems[i];
                gTeamInventoryRef->kecleonWareItems[i] = gTeamInventoryRef->kecleonWareItems[j];
                gTeamInventoryRef->kecleonWareItems[j] = str_i;
            }
        }
    }
}

// arm9.bin::0205F5F8
void ChooseKecleonWareInventory(u8 index)
{
    s32 setIds[] = {RANDOM_ITEMS_SET_KECLEON_WARES_1, RANDOM_ITEMS_SET_KECLEON_WARES_2, RANDOM_ITEMS_SET_KECLEON_WARES_3, RANDOM_ITEMS_SET_KECLEON_WARES_4};
    s32 i;

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++)
        InitKecleonWareItem(i);

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++) {
        s32 rand_1 = RandInt(ITEM_SETS_RANDOM_CAP);
        s32 rand_2 = RandInt(ITEM_SETS_RANDOM_CAP);

        AddKecleonWareItem(GetRandomItemForSet(setIds[index], rand_1, rand_2));
    }

    SortKecleonWareInventory();
}

// arm9.bin::0205F590
static bool8 AddKecleonWareItem(ItemId itemIndex)
{
    BulkItem held;
    s32 i;

    InitBulkItem(&held, itemIndex); // initialize

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++) {
        if (!gTeamInventoryRef->kecleonWareItems[i].id) {
            gTeamInventoryRef->kecleonWareItems[i] = held;
            return FALSE;
        }
    }

    return TRUE;
}

#ifdef SKY_STORY
/* the chunk's bits: 23 per bag slot, 15 per shop item, the money, the storage */
_Static_assert(INVENTORY_SIZE * 23 + STORAGE_BASE_SIZE * STORAGE_QUANTITY_BITS
               + (MAX_KECLEON_ITEM_SHOP_ITEMS + MAX_KECLEON_WARE_SHOP_ITEMS) * 15 + 48
               + (STORAGE_CHUNK_SIZE - STORAGE_BASE_SIZE) * STORAGE_EXTRA_BITS <= TEAM_INVENTORY_SAVE_SIZE * 8,
               "the team inventory outgrew its save chunk");
_Static_assert(NUMBER_OF_ITEM_IDS <= STORAGE_SIZE, "an item id storage cannot hold");
#endif

#ifdef SKY_STORY
#define SKY_STORAGE_MAGIC_LOOKALIKES 0xA5 /* a save from before the rest: 498-504 only */
#define SKY_STORAGE_MAGIC 0xA6

/* The counts of the ids past the team inventory's chunk (it is full), a chunk
 * of their own after the others: the lookalikes a byte each, the rest of EoS's
 * items (505 on) 4 bits each. An older save has no magic. */
void SaveSkyStorage(u8 *buffer)
{
    s32 i;

    *buffer++ = SKY_STORAGE_MAGIC;
    for (i = STORAGE_CHUNK_SIZE; i < SKY_STORAGE_LOOKALIKE_END; i++)
        *buffer++ = gTeamInventoryRef->teamStorage[i];
    for (; i < STORAGE_SIZE; i += 2) {
        u8 high = i + 1 < STORAGE_SIZE ? gTeamInventoryRef->teamStorage[i + 1] : 0;

        *buffer++ = min(gTeamInventoryRef->teamStorage[i], STORAGE_EXTRA_MAX)
                  | (min(high, STORAGE_EXTRA_MAX) << STORAGE_EXTRA_BITS);
    }
}

void RestoreSkyStorage(const u8 *buffer)
{
    s32 i;
    u8 magic = *buffer++;

    if (magic != SKY_STORAGE_MAGIC && magic != SKY_STORAGE_MAGIC_LOOKALIKES)
        return;
    for (i = STORAGE_CHUNK_SIZE; i < SKY_STORAGE_LOOKALIKE_END; i++, buffer++)
        gTeamInventoryRef->teamStorage[i] = min(*buffer, STORAGE_EXTRA_MAX);
    if (magic == SKY_STORAGE_MAGIC_LOOKALIKES)
        return;
    for (; i < STORAGE_SIZE; i += 2, buffer++) {
        gTeamInventoryRef->teamStorage[i] = *buffer & STORAGE_EXTRA_MAX;
        if (i + 1 < STORAGE_SIZE)
            gTeamInventoryRef->teamStorage[i + 1] = *buffer >> STORAGE_EXTRA_BITS;
    }
}
#endif

// arm9.bin::0205F474
s32 SaveTeamInventory(u8* unk0, u32 size)
{
    DataSerializer seri;
    s32 i;

    EnsurePerpetualGummisInStorage();
    InitBitWriter(&seri, unk0, size);

    for (i = 0; i < INVENTORY_SIZE; i++)
        WriteItemSlotBits(&seri, &gTeamInventoryRef->teamItems[i]);

    for (i = 0; i < STORAGE_BASE_SIZE; i++)
        WriteBits(&seri, &gTeamInventoryRef->teamStorage[i], STORAGE_QUANTITY_BITS);

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++)
        WriteHeldItemBits(&seri, &gTeamInventoryRef->kecleonShopItems[i]);

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++)
        WriteHeldItemBits(&seri, &gTeamInventoryRef->kecleonWareItems[i]);

    WriteBits(&seri, &gTeamInventoryRef->teamMoney, 24);
    WriteBits(&seri, &gTeamInventoryRef->teamSavings, 24);
#ifdef SKY_STORY
    for (i = STORAGE_BASE_SIZE; i < STORAGE_CHUNK_SIZE; i++)
        WriteBits(&seri, &gTeamInventoryRef->teamStorage[i], STORAGE_EXTRA_BITS);
#endif

    FinishBitSerializer(&seri);
    return seri.count;
}

// arm9.bin::0205F358
s32 RestoreTeamInventory(u8 *unk0, u32 size)
{
    DataSerializer seri;
    s32 i;

    InitBitReader(&seri, unk0, size);

    for (i = 0; i < INVENTORY_SIZE; i++)
        ReadItemSlotBits(&seri, &gTeamInventoryRef->teamItems[i]);

    for (i = 0; i < STORAGE_BASE_SIZE; i++) {
        ReadBits(&seri, &gTeamInventoryRef->teamStorage[i], STORAGE_QUANTITY_BITS);
        if (gTeamInventoryRef->teamStorage[i] > GetMaxStorageQuantity())
            gTeamInventoryRef->teamStorage[i] = GetMaxStorageQuantity();
    }

    for (i = 0; i < MAX_KECLEON_ITEM_SHOP_ITEMS; i++)
        ReadHeldItemBits(&seri, &gTeamInventoryRef->kecleonShopItems[i]);

    for (i = 0; i < MAX_KECLEON_WARE_SHOP_ITEMS; i++)
        ReadHeldItemBits(&seri, &gTeamInventoryRef->kecleonWareItems[i]);

    /* Clear before 24-bit read so a stale high byte cannot make money negative. */
    gTeamInventoryRef->teamMoney = 0;
    gTeamInventoryRef->teamSavings = 0;
    ReadBits(&seri, &gTeamInventoryRef->teamMoney, 24);
    ReadBits(&seri, &gTeamInventoryRef->teamSavings, 24);
#ifdef SKY_STORY
    /* zero in a save from before them (the writer clears the chunk) */
    for (i = STORAGE_CHUNK_SIZE; i < STORAGE_SIZE; i++)
        gTeamInventoryRef->teamStorage[i] = 0;   /* RestoreSkyStorage's */
    for (i = STORAGE_BASE_SIZE; i < STORAGE_CHUNK_SIZE; i++) {
        gTeamInventoryRef->teamStorage[i] = 0;
        ReadBits(&seri, &gTeamInventoryRef->teamStorage[i], STORAGE_EXTRA_BITS);
    }
#endif
    SanitizeTeamMoney();
    EnsurePerpetualGummisInStorage();

    FinishBitSerializer(&seri);
    return seri.count;
}

#ifdef SKY_STORY
/* Item ids past 255 (EoS's items) keep the save layout: an id is still
 * written in 8 bits. An item slot's id bits 8 and 9 ride in its flags
 * (ITEM_FLAG_ID_HIGH, ITEM_FLAG_ID_HIGH2, never set before); a held item (no
 * flags) marks them with a quantity no older save has (quantities top at 99):
 * 127, 126 or 125 for ids from 256, 512 or 768, held singly. */
#define HELD_ITEM_ID_HIGH_QTY 127

#endif
// arm9.bin::0205F328
void ReadHeldItemBits(DataSerializer *a1, BulkItem *item)
{
#ifdef SKY_STORY
    u8 id = 0;

    ReadBits(a1, &id, 8);
#else
    ReadBits(a1, &item->id, 8);
#endif
    ReadBits(a1, &item->quantity, 7);
#ifdef SKY_STORY
    item->id = id;
    if (item->quantity > HELD_ITEM_ID_HIGH_QTY - 3) {
        item->id |= (HELD_ITEM_ID_HIGH_QTY + 1 - item->quantity) << 8;
        item->quantity = 1;
    }
#endif
}

// arm9.bin::0205F2F8
void WriteHeldItemBits(DataSerializer *a1, BulkItem *item)
{
#ifdef SKY_STORY
    u8 id = item->id;
    u8 quantity = (item->id > 0xFF) ? HELD_ITEM_ID_HIGH_QTY + 1 - (item->id >> 8) : item->quantity;

    WriteBits(a1, &id, 8);
    WriteBits(a1, &quantity, 7);
#else
    WriteBits(a1, &item->id, 8);
    WriteBits(a1, &item->quantity, 7);
#endif
}

// arm9.bin::0205F2B8
void ReadItemSlotBits(DataSerializer *a1, Item *slot)
{
#ifdef SKY_STORY
    u8 id = 0;

#endif
    ReadBits(a1, &slot->flags, 8);
    ReadBits(a1, &slot->quantity, 7);
#ifdef SKY_STORY
    ReadBits(a1, &id, 8);
    slot->id = id;
    ItemIdHighBits_FromFlags(slot);
#else
    ReadBits(a1, &slot->id, 8);
#endif
}

// arm9.bin::0205F278
void WriteItemSlotBits(DataSerializer *a1, Item *slot)
{
#ifdef SKY_STORY
    u8 flags = ItemIdHighBits_Flags(slot);
    u8 id = slot->id;

    WriteBits(a1, &flags, 8);
#else
    WriteBits(a1, &slot->flags, 8);
#endif
    WriteBits(a1, &slot->quantity, 7);
#ifdef SKY_STORY
    WriteBits(a1, &id, 8);
#else
    WriteBits(a1, &slot->id, 8);
#endif
}

#if (GAME_VERSION == VERSION_RED)
UNUSED static const u8 *sub_8091E50(u8 index)
{
  return gUnknown_810AF50[index];
}
#endif

// arm9.bin::0205F240
u8 xxx_bit_lut_lookup_8091E50(u8 i0, u8 i1)
{
    if (i0 >= UNK_8108F64_ARR_COUNT - 1)
        return 0;
    return (gUnknown_8108F64[i0][i1 >> 3] >> (i1 & 7)) & 1;
}

// arm9.bin::0205F0C8
ItemId GetRandomItemForSet(s32 setId, s32 rndValCategory, s32 rndValItem)
{
    s32 id, i, arrId;
    u8 foundCategory, ret;
    struct ItemSpawns data;
    s16 rawArray[NUM_ITEM_CATEGORIES + NUMBER_OF_SPAWN_ITEM_IDS];
    const u16 *ptr = gRandomItemsSets[setId - 1];

    id = 0;
    arrId = 0;
    while (id < NUM_ITEM_CATEGORIES + NUMBER_OF_SPAWN_ITEM_IDS) {
        if (ptr[arrId] >= ITEM_SETS_SKIP_NUMBER) {
            s32 a = ptr[arrId] - ITEM_SETS_SKIP_NUMBER;

            while (a != 0 && id < NUM_ITEM_CATEGORIES + NUMBER_OF_SPAWN_ITEM_IDS) {
                rawArray[id++] = 0;
                a--;
            }
        }
        else {
            rawArray[id++] = ptr[arrId];
        }
        arrId++;
    }

    arrId = 0;
    for (id = 0; id < NUM_ITEM_CATEGORIES; id++) {
        data.categoryValues[arrId] = rawArray[arrId];
        arrId++;
    }

    for (id = 0; id < NUMBER_OF_SPAWN_ITEM_IDS; id++) {
        data.itemValues[id] = rawArray[arrId];
        arrId++;
    }

    foundCategory = NUM_ITEM_CATEGORIES;
    for (i = 0; i < NUM_ITEM_CATEGORIES; i++) {
        if (data.categoryValues[i] != 0 && data.categoryValues[i] >= rndValCategory) {
            foundCategory = i;
            break;
        }
    }

    ret = ITEM_PLAIN_SEED;
    if (foundCategory != NUM_ITEM_CATEGORIES) {
        for (i = 0; i < NUMBER_OF_SPAWN_ITEM_IDS; i++) {
            if (data.itemValues[i] != 0 && GetItemCategory(i) == foundCategory && data.itemValues[i] >= rndValItem) {
                ret = i;
                break;
            }
        }
    }

    return ret;
}

// arm9.bin::0205EFAC
void ClearAllItems_8091FB4(void)
{
    s32 i;
    s32 capacity = GetBagCapacity();

    for (i = 0; i < capacity; i++) {
        Item* slot = &gTeamInventoryRef->teamItems[i];
        if (ItemExists(slot)) {
            slot->flags &= ~(ITEM_FLAG_STICKY);
            if (slot->id == ITEM_POKE) {
                AddToTeamMoney(GetMoneyValue(slot));
                ZeroOutItem(slot);
            }
        }
    }
    FillInventoryGaps();
    for (i = 0; i < NUM_MONSTERS; i++) {
        if (PokemonExists(&gRecruitedPokemonRef->pokemon[i])) {
            Pokemon *pokemon = &gRecruitedPokemonRef->pokemon[i];
            if (pokemon->heldItem.id) {
                if (pokemon->heldItem.id == ITEM_POKE) {
                    AddToTeamMoney(GetMoneyValueHeld(&pokemon->heldItem));
                    pokemon->heldItem.id = ITEM_NOTHING;
                }
            }
        }
    }
}

// arm9.bin::0205EF6C
bool8 IsInvalidItemReward(ItemId itemID)
{
    if (itemID >= NUMBER_OF_ITEM_IDS)
        return TRUE;
    else {
        s32 index = 0;

        while (gInvalidItemIDs[index] != NUMBER_OF_ITEM_IDS) {
            if (gInvalidItemIDs[index] == itemID)
                return TRUE;
            index++;
        }
        return FALSE;
    }
}
