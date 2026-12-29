#ifndef GUARD_SKY_EOS_ITEMS_H
#define GUARD_SKY_EOS_ITEMS_H

#include "structs/dungeon_entity.h"

/* Explorers of Sky's items Red lacks (sky build only):
 * documentation/Features/EosItems.md. */

// Eaten, drunk or thrown: TRUE if itemId is one of EoS's foods.
bool8 EosItems_ApplyFood(Entity *user, Entity *target, ItemId itemId);
// EoS's lookalike held items (No-Slip Cap, Y-Ray Specs), at a turn's end.
void EosItems_HeldItemTurn(Entity *entity);
// EoS's orbs: TRUE if itemId is one; EosItems_UseOrb_Async returns whether the orb is used up.
bool8 EosItems_IsOrb(ItemId itemId);
bool8 EosItems_UseOrb_Async(Entity *user, ItemId itemId);
// Dropeye on the camera's Pokemon: the floor is dark around it, even in rooms.
bool8 EosItems_CameraDropeye(void);
// The Dough Seed's extra Poke, on the floor after one was eaten.
void EosItems_SpawnDoughSeedPoke(void);

#ifdef DEBUG_EOS_ITEMS
// The regression suite's self-test (the "items" test ROM), at each floor's start.
void EosItems_DebugSelfTest_Async(void);
#endif

#endif // GUARD_SKY_EOS_ITEMS_H
