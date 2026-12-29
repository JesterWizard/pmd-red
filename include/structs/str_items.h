#ifndef GUARD_STR_ITEMS_H
#define GUARD_STR_ITEMS_H

#include "constants/item.h"

// size: R=0x20 | B=?
typedef struct ItemDataEntry
{
    /* 0x0 */ u8 *name;
    /* 0x4 */ u32 buyPrice;
    /* 0x8 */ u32 sellPrice;
    /* 0xC */ u8 category;
    /* 0xD */ u8 icon;
    /* 0x10 */ u8 *description;
    // Determines how the AI can use the item.
    // Index 0: Item can be used on self.
    // Index 1: Item can be thrown at allies.
    // Index 2: Item can be thrown at enemies.
    /* 0x14 */ bool8 aiFlags[3];
    /* 0x18 */ s16 moveID;
    /* 0x1A */ u8 order; // Numbered order they are in storage
    /* 0x1B */ u8 spawnAmountRange[2];
    /* 0x1D */ u8 palette;
    /* 0x1E */ u8 actionType;
} ItemDataEntry;

// size: 0x4
typedef struct Gummi
{
    /* 0x0 */ s16 boostAmount;
    /* 0x2 */ u16 flags;
} Gummi;

// size: R=0xC | B=0x9?
typedef struct unkStruct_8090F58
{
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u8 unk8;
} unkStruct_8090F58;

// size: R=0x4 | B=0x3
// Used in Dungeon, has an additional flag field.
typedef struct Item
{
    /* 0x0 */ u8 flags;
    /* 0x1 */ u8 quantity;
    /* 0x2 */ ItemId id; /* u16 in the sky build (EoS's items past 255); still 4 bytes */
} Item;

// size: R=0x4 | B=0x2
typedef struct BulkItem
{
    /* 0x0 */ ItemId id; /* u16 in the sky build: quantity then at 0x2, still 4 bytes */
    /* 0x1 */ u8 quantity;
} BulkItem;

/* Item/BulkItem are 4 bytes under ARM -mstructure-size-boundary=32 (3/2 payload + pad).
 * With INVENTORY_SIZE 48 + u8 teamStorage[480]: size 0x2D8; money at 0x2D0
 * (sky build, teamStorage[633]: size 0x374; money at 0x36C). */
typedef struct TeamInventory
{
    /* 0x0 */ Item teamItems[INVENTORY_SIZE];
    /* 0xC0 */ u8 teamStorage[STORAGE_SIZE]; /* u8 counts */
    /* 0x2A0 */ BulkItem kecleonShopItems[MAX_KECLEON_ITEM_SHOP_ITEMS]; /* 8 * 4 */
    /* 0x2C0 */ BulkItem kecleonWareItems[MAX_KECLEON_WARE_SHOP_ITEMS]; /* 4 * 4 */
    /* 0x2D0 */ s32 teamMoney;
    /* 0x2D4 */ s32 teamSavings;
} TeamInventory;

// TODO: These should be in constants/
// Not doing it now since we cannot include enums in the constants file due to being used by the data_item and data_monster assemblers

enum ItemFlag
{
    ITEM_FLAG_EXISTS = 1 << 0,
    ITEM_FLAG_IN_SHOP = 1 << 1, // in a Kecleon shop
    ITEM_FLAG_UNPAID = 1 << 2, // Picked up in Kecleon shop but not paid for yet
    ITEM_FLAG_STICKY = 1 << 3,
    ITEM_FLAG_SET = 1 << 4, // This item can be thrown by pressing L+R instead of having to go to the bag menu.
    /* Serialized only (saves, quicksaves, mail): the item id's bit 8. Item ids
     * past 255 keep every save layout: the 8 bits of flags written before
     * never had this bit set. */
    ITEM_FLAG_ID_HIGH = 1 << 7,
    ITEM_FLAG_ID_HIGH2 = 1 << 6 /* bit 9, likewise */
};

#ifdef SKY_STORY
/* the serialized flags of an item (its id's bits 8-9 added), and back */
static inline u8 ItemIdHighBits_Flags(const Item *item)
{
    return item->flags | ((item->id & 0x100) ? ITEM_FLAG_ID_HIGH : 0)
                       | ((item->id & 0x200) ? ITEM_FLAG_ID_HIGH2 : 0);
}

static inline void ItemIdHighBits_FromFlags(Item *item)
{
    if (item->flags & ITEM_FLAG_ID_HIGH)
        item->id |= 0x100;
    if (item->flags & ITEM_FLAG_ID_HIGH2)
        item->id |= 0x200;
    item->flags &= ~(ITEM_FLAG_ID_HIGH | ITEM_FLAG_ID_HIGH2);
}
#endif

enum ItemAIFlag
{
    ITEM_AI_FLAG_TARGET_SELF,
    ITEM_AI_FLAG_TARGET_ALLY,
    ITEM_AI_FLAG_TARGET_ENEMY
};

#endif // GUARD_STR_ITEMS_H
