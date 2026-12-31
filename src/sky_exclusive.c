/* Explorers of Sky demake: the Exclusive Items (include/sky_exclusive.h). The
 * table is generated from the DS ROM (tools/make_sky_exclusive_items.py). */
#include "global.h"
#include "globaldata.h"
#include "constants/dungeon.h"
#include "constants/item.h"
#include "constants/monster.h"
#include "constants/type.h"
#include "dungeon_util.h"
#include "items.h"
#include "random.h"
#include "structs/str_dungeon.h"
#include "pokemon.h"
#include "sky_exclusive.h"
#include "structs/str_items.h"

struct SkyExclusiveItem {
    u8 family;
    u8 effect;
    u8 boost;   /* EXCL_STATS: the row of sExclBoosts */
    u8 stars;
    u16 need[3];
};

#include "data/sky_exclusive_items.h"

static bool32 InFamily(u32 family, s32 species)
{
    const u16 *member;

    for (member = sExclFamilies[family]; *member != MONSTER_NONE; member++) {
        if (*member == species)
            return TRUE;
    }
    return FALSE;
}

static const struct SkyExclusiveItem *ExclInSlot(s32 slot)
{
    Item *item = &gTeamInventoryRef->teamItems[slot];

    /* the id first: most slots are not one, and this runs very often */
    if (item->id < ITEM_EXCL_FIRST || item->id > ITEM_EXCL_LAST || !ItemExists(item))
        return NULL;
    return &sExclItems[item->id - ITEM_EXCL_FIRST];
}

bool32 SkyExcl_SpeciesHas(s32 species, u32 effect)
{
    s32 i;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        const struct SkyExclusiveItem *excl = ExclInSlot(i);

        if (excl != NULL && excl->effect == effect && InFamily(excl->family, species))
            return TRUE;
    }
    return FALSE;
}

static EntityInfo *TeamMemberInfo(Entity *pokemon)
{
    EntityInfo *info;

    if (!EntityIsValid(pokemon) || GetEntityType(pokemon) != ENTITY_MONSTER)
        return NULL;
    info = GetEntInfo(pokemon);
    return info->isNotTeamMember ? NULL : info;
}

bool32 SkyExcl_Has(Entity *pokemon, u32 effect)
{
    EntityInfo *info = TeamMemberInfo(pokemon);

    return info != NULL && SkyExcl_SpeciesHas(info->id, effect);
}

static s32 TeamSpecies(s32 i)
{
    Pokemon *mon = (i == 0) ? GetLeaderMon1() : GetPartnerMon();

    return mon != NULL ? mon->speciesNum : MONSTER_NONE;
}

/* Asked for every minimap tile drawn, so the bag is looked at first and only
 * the dungeon's team entities (not the roster) for a matching item. */
bool32 SkyExcl_TeamHas(u32 effect)
{
    s32 i, j;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        const struct SkyExclusiveItem *excl = ExclInSlot(i);

        if (excl == NULL || excl->effect != effect)
            continue;
        for (j = 0; j < MAX_TEAM_MEMBERS; j++) {
            EntityInfo *info = TeamMemberInfo(gDungeon->teamPokemon[j]);

            if (info != NULL && InFamily(excl->family, info->id))
                return TRUE;
        }
    }
    return FALSE;
}

/* Each different item adds its boost once, as in EoS. */
static s32 StatBoost(s32 species, s32 stat)
{
    s32 i, j, total = 0;

    for (i = 0; i < INVENTORY_SIZE; i++) {
        const struct SkyExclusiveItem *excl = ExclInSlot(i);

        if (excl == NULL || excl->effect != EXCL_STATS || !InFamily(excl->family, species))
            continue;
        for (j = 0; j < i; j++) {
            if (ItemExists(&gTeamInventoryRef->teamItems[j])
                && gTeamInventoryRef->teamItems[j].id == gTeamInventoryRef->teamItems[i].id)
                break;
        }
        if (j == i)
            total += sExclBoosts[excl->boost][stat];
    }
    return total;
}

void SkyExcl_AddStats(Entity *attacker, Entity *target, s32 splitIndex, s32 *atk, s32 *def, bool32 addDef)
{
    /* sExclBoosts: attack, defense, sp. attack, sp. defense */
    EntityInfo *info = TeamMemberInfo(attacker);

    if (info != NULL)
        *atk += StatBoost(info->id, splitIndex == 0 ? 0 : 2);
    info = TeamMemberInfo(target);
    if (info != NULL && addDef)
        *def += StatBoost(info->id, splitIndex == 0 ? 1 : 3);
}

bool32 SkyExcl_Absorbs(Entity *target, u8 moveType)
{
    u32 effect;

    switch (moveType) {
        case TYPE_FIRE:     effect = EXCL_ABSORB_FIRE; break;
        case TYPE_WATER:    effect = EXCL_ABSORB_WATER; break;
        case TYPE_GRASS:    effect = EXCL_ABSORB_GRASS; break;
        case TYPE_ELECTRIC: effect = EXCL_ABSORB_ELECTRIC; break;
        case TYPE_FIGHTING: effect = EXCL_ABSORB_FIGHTING; break;
        case TYPE_GROUND:   effect = EXCL_ABSORB_GROUND; break;
        case TYPE_PSYCHIC:  effect = EXCL_ABSORB_PSYCHIC; break;
        default:            return FALSE;
    }
    return SkyExcl_Has(target, effect);
}

s32 SkyExcl_Recipe(ItemId item, ItemId *need)
{
    s32 i, n = 0;

    for (i = 0; i < 3; i++) {
        need[i] = sExclItems[item - ITEM_EXCL_FIRST].need[i];
        if (need[i] != ITEM_NOTHING)
            n++;
    }
    return n;
}

static bool32 ForTeam(const struct SkyExclusiveItem *excl)
{
    return InFamily(excl->family, TeamSpecies(0)) || InFamily(excl->family, TeamSpecies(1));
}

s32 SkyExcl_TeamRecipes(ItemId *out, s32 max)
{
    s32 i, n = 0;

    for (i = 0; i < NUM_EXCL_ITEMS && n < max; i++) {
        if (sExclItems[i].need[0] != ITEM_NOTHING && ForTeam(&sExclItems[i]))
            out[n++] = ITEM_EXCL_FIRST + i;
    }
    return n;
}

/* EoS's box Exclusive Item: the leader's or the partner's (at random) first
 * (which 0) or second 1-star one, in EoS's order (its monster.md record's
 * first two). ITEM_NOTHING for a team without any. */
ItemId SkyExcl_BoxItem(s32 which)
{
    s32 who = RandInt(2);
    s32 tries, i;

    for (tries = 0; tries < 2; tries++, who ^= 1) {
        s32 species = TeamSpecies(who);
        s32 left = which;
        ItemId last = ITEM_NOTHING;

        for (i = 0; i < NUM_EXCL_ITEMS; i++) {
            if (sExclItems[i].stars != 1 || !InFamily(sExclItems[i].family, species))
                continue;
            last = ITEM_EXCL_FIRST + i;
            if (left-- == 0)
                return last;
        }
        if (last != ITEM_NOTHING)
            return last;
    }
    return ITEM_NOTHING;
}
