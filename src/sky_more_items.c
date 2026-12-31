/*
 * Explorers of Sky demake: the rest of EoS's items (ids ITEM_MORE_FIRST on:
 * the TMs, Unown stones, bows, recruiting treasures...). Data and tables:
 * tools/make_sky_more_items.py; documentation/Features/EosItems.md.
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "sky_more_items.h"
#include "constants/monster.h"
#include "constants/move_id.h"
#include "constants/type.h"
#include "constants/dungeon.h"
#include "dungeon_data.h"
#include "dungeon_random.h"
#include "dungeon_config.h"
#include "dungeon_logic.h"
#include "dungeon_util.h"
#include "items.h"
#include "structs/str_dungeon.h"
#include "data/sky_more_items.h"

#define BOW_BOOST (gPowerBandBoost / 2)
#define POWER_BOOST (gPowerBandBoost * 2) /* Space Globe */
#define IQ_BOOSTER_CHANCE 50              /* %, a floor */
#define IQ_BOOSTER_GAIN 2
#define UNOWN_STONE_DROP_PERCENT 33
#define NUM_UNOWN_FORMS 28

static s32 Kind(ItemId id)
{
    if (id < ITEM_MORE_FIRST || id > ITEM_MORE_LAST)
        return -1;
    return sMoreItems[id - ITEM_MORE_FIRST][0];
}

static s32 HeldKind(Entity *entity)
{
    Item *item = &GetEntInfo(entity)->heldItem;

    if (!ItemExists(item) || (item->flags & ITEM_FLAG_STICKY))
        return -1;
    return Kind(item->id);
}

static s32 HeldParam(Entity *entity)
{
    return sMoreItems[GetEntInfo(entity)->heldItem.id - ITEM_MORE_FIRST][1];
}

/* EoS's sell-only things (evolution items, Mystery Part...) have no Use. */
bool8 SkyMore_IsSellOnly(ItemId id)
{
    return Kind(id) == MORE_SELL;
}

u8 SkyMore_UsedTmQuantity(ItemId id)
{
    if (id >= ITEM_MORE_TM_FIRST && id < ITEM_MORE_TM_FIRST + NUM_MORE_TMS)
        return sMoreUsedTmCodes[id - ITEM_MORE_TM_FIRST];
    return id - 125;
}

ItemId SkyMore_UsedTmId(u8 quantity)
{
    s32 i;

    for (i = 0; i < NUM_MORE_TMS; i++)
        if (sMoreUsedTmCodes[i] == quantity)
            return ITEM_MORE_TM_FIRST + i;
    return quantity + 125;
}

bool8 SkyMore_TmCanLearn(u16 moveId, s32 species)
{
    s32 i;

    if (species < 0 || species >= ARRAY_COUNT_INT(sMoreTmLearnsets))
        return FALSE;
    for (i = 0; i < NUM_MORE_TMS; i++)
        if (sMoreTmMoves[i] == moveId)
            return (sMoreTmLearnsets[species][i / 8] >> (i % 8)) & 1;
    return FALSE;
}

/* An Unown holding its letter's stone (EMARK and QMARK follow Z). */
static bool8 IsUnownLetter(s32 species, s32 letter)
{
    if (letter < 26)
        return species == MONSTER_UNOWN_A + letter;
    return species == (letter == 26 ? MONSTER_UNOWN_EMARK : MONSTER_UNOWN_QMARK);
}

/* EoS: a defeated enemy Unown drops its letter's stone 33 times in 100, in
 * every dungeon but the Marowak Dojo (overlay 29 0x2346060; the chance is
 * overlay 10's 0x22C4474). ITEM_NOTHING for no drop. */
ItemId SkyMore_UnownDrop(s32 species)
{
    s32 letter;

    for (letter = 0; letter < NUM_UNOWN_FORMS; letter++) {
        if (IsUnownLetter(species, letter))
            break;
    }
    if (letter == NUM_UNOWN_FORMS
        || DUNGEON_IS_MAZE(gDungeon->unk644.dungeonLocation.id)
        || DungeonRandInt(100) >= UNOWN_STONE_DROP_PERCENT)
        return ITEM_NOTHING;
    return ITEM_A_STONE + letter;
}

void SkyMore_AddStats(Entity *attacker, Entity *target, s32 splitIndex, s32 *atk, s32 *def, bool8 targetBoosts)
{
    switch (HeldKind(attacker)) {
        case MORE_BOW:
            *atk += BOW_BOOST;
            break;
        case MORE_POWER:
            *atk += POWER_BOOST;
            break;
        case MORE_UNOWN:
            if (IsUnownLetter(GetEntInfo(attacker)->apparentID, HeldParam(attacker)))
                *atk += gPowerBandBoost;
            break;
    }
    if (targetBoosts && HeldKind(target) == MORE_BOW)
        *def += BOW_BOOST;
}

s32 SkyMore_SummaryBoost(ItemId heldItem)
{
    return Kind(heldItem) == MORE_BOW ? BOW_BOOST : 0;
}

s32 SkyMore_RecruitBonus(Entity *holder, Entity *target, s32 amount)
{
    s32 type;

    if (HeldKind(holder) != MORE_RECRUIT || !GetEntInfo(holder)->isTeamLeader)
        return 0;
    type = HeldParam(holder);
    if (type != TYPE_NONE && GetEntInfo(target)->types[0] != type && GetEntInfo(target)->types[1] != type)
        return 0;
    return amount;
}

s32 SkyMore_ExpBonus(Entity *receiver, s32 exp)
{
    if (HeldKind(receiver) != MORE_EXP)
        return exp;
    return exp + exp / 4;
}

void SkyMore_NewFloor(void)
{
    s32 i;

    for (i = 0; i < MAX_TEAM_MEMBERS; i++) {
        Entity *entity = gDungeon->teamPokemon[i];

        if (EntityIsValid(entity) && HeldKind(entity) == MORE_IQ && DungeonRandInt(100) < IQ_BOOSTER_CHANCE) {
            EntityInfo *info = GetEntInfo(entity);

            info->IQ = min(info->IQ + IQ_BOOSTER_GAIN, 999);
            LoadIQSkills(entity);
        }
    }
}

#endif // SKY_STORY
