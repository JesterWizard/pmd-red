#ifndef GUARD_GULPIN_SHOP_H
#define GUARD_GULPIN_SHOP_H

#include "structs/menu.h"
#include "structs/str_mon_portrait.h"
#include "structs/str_moves.h"
#include "structs/str_text.h"

#ifdef SKY_STORY
/* Explorers of Sky demake: Red's Gulpin Link Shop is Treasure Town's Electivire
 * Link Shop (his EoS lines: tools/make_sky_shop_text.py) */
#define LINK_SHOP_SPECIES MONSTER_ELECTIVIRE
#else
#define LINK_SHOP_SPECIES MONSTER_GULPIN
#endif

// size: 0x18C
typedef struct GulpinShopWork
{
    /* 0x0 */ u32 mode; // Corresponds to the enum: GulpinShopMode
    /* 0x4 */ s32 state;
    u32 unk8;
    /* 0xC */ s16 speciesNum; // species of chosen Pokemon
    /* 0xE */ bool8 isNextMoveLinked;
    /* 0x10 */ Move *moves;
    u16 unk14[4];
    u16 unk1C;
    u16 unk1E;
    u32 unk20;
    u32 unk24;
    MenuItem unk28[8];
    u16 unk68[8];
    MenuStruct unk78;
    u8 fillC8[0x118 - 0xC8];
    /* 0x118 */ MonPortraitMsg monPortrait;
    MonPortraitMsg *monPortraitPtr;
    WindowTemplates unk12C;
} GulpinShopWork;

bool8 CreateGulpinShop(u32 mode, s16 pokeSpecies, Move *moves);
void DestroyGulpinShop(void);
bool8 GulpinIsNextMoveLinked(void);

u32 sub_801E8C0(void);

#endif // GUARD_GULPIN_SHOP_H
