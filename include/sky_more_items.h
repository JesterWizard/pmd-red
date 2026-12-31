#ifndef GUARD_SKY_MORE_ITEMS_H
#define GUARD_SKY_MORE_ITEMS_H

/* The rest of EoS's items (ids ITEM_MORE_FIRST on, sky build only):
 * documentation/Features/EosItems.md. */
#include "constants/item.h"
#include "structs/str_items.h"

struct Entity;

/* A used TM keeps which TM it was in its quantity (Red's: id - 125). */
bool8 SkyMore_IsSellOnly(ItemId id);
u8 SkyMore_UsedTmQuantity(ItemId id);
ItemId SkyMore_UsedTmId(u8 quantity);

/* EoS's TM compatibility with the new TMs' moves. */
bool8 SkyMore_TmCanLearn(u16 moveId, s32 species);

/* Held items: stat and move boosts while attacking or being attacked. */
void SkyMore_AddStats(struct Entity *attacker, struct Entity *target, s32 splitIndex, s32 *atk, s32 *def,
                      bool8 targetBoosts);
/* the Bow held in a dungeon's exit summary */
s32 SkyMore_SummaryBoost(ItemId heldItem);
/* the recruiting treasures the leader holds: added to the recruit rate */
s32 SkyMore_RecruitBonus(struct Entity *holder, struct Entity *target, s32 amount);
/* the Chests */
s32 SkyMore_ExpBonus(struct Entity *receiver, s32 exp);
/* the IQ Booster, as a floor starts */
void SkyMore_NewFloor(void);
/* The Unown Stone a defeated enemy leaves, or ITEM_NOTHING. */
ItemId SkyMore_UnownDrop(s32 species);

#endif // GUARD_SKY_MORE_ITEMS_H
