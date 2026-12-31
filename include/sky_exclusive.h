#ifndef GUARD_SKY_EXCLUSIVE_H
#define GUARD_SKY_EXCLUSIVE_H

/* src/sky_exclusive.c: Explorers of Sky's Exclusive Items for the starter
 * Pokemon. An item works on every team member of its family while it is in
 * the Toolbox; Croagunk's Swap Shop makes the rarer ones. */

#include "constants/sky_exclusive_items.h"
#include "global.h"
#include "structs/dungeon_entity.h"
#include "structs/str_items.h"

bool32 SkyExcl_SpeciesHas(s32 species, u32 effect);
bool32 SkyExcl_Has(Entity *pokemon, u32 effect);
bool32 SkyExcl_TeamHas(u32 effect);
void SkyExcl_AddStats(Entity *attacker, Entity *target, s32 splitIndex, s32 *atk, s32 *def, bool32 addDef);
bool32 SkyExcl_Absorbs(Entity *target, u8 moveType);
/* Item ids it takes to swap for `item` (0 past the last one); how many. */
s32 SkyExcl_Recipe(ItemId item, ItemId *need);
/* The items the team's leader or partner can swap for, in id order. */
s32 SkyExcl_TeamRecipes(ItemId *out, s32 max);
/* An item for the leader or partner, as a treasure box holds. */
ItemId SkyExcl_BoxItem(s32 which);

#endif // GUARD_SKY_EXCLUSIVE_H
