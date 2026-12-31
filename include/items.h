#ifndef GUARD_ITEMS_H
#define GUARD_ITEMS_H

#include "data_serializer.h"
#include "structs/str_items.h"
#include "structs/str_pokemon.h"
#include "structs/str_status_text.h"

extern ItemDataEntry *gItemParametersData;
extern TeamInventory *gTeamInventoryRef;

#define ITEM_SETS_RANDOM_CAP 9999
#define ITEM_SETS_SKIP_NUMBER 30000
enum
{
    RANDOM_ITEMS_SET_1 = 1,
    RANDOM_ITEMS_SET_2,
    RANDOM_ITEMS_SET_3,
    RANDOM_ITEMS_SET_4,
    RANDOM_ITEMS_SET_5,
    RANDOM_ITEMS_SET_6,
    RANDOM_ITEMS_SET_7,
    RANDOM_ITEMS_SET_8,
    RANDOM_ITEMS_SET_9,
    RANDOM_ITEMS_SET_10,
    RANDOM_ITEMS_SET_11,
    RANDOM_ITEMS_SET_12,
    RANDOM_ITEMS_SET_13,
    RANDOM_ITEMS_SET_14,
    RANDOM_ITEMS_SET_15,
    RANDOM_ITEMS_SET_KECLEON_SHOP_1,
    RANDOM_ITEMS_SET_KECLEON_WARES_1,
    RANDOM_ITEMS_SET_KECLEON_SHOP_2,
    RANDOM_ITEMS_SET_KECLEON_WARES_2,
    RANDOM_ITEMS_SET_KECLEON_SHOP_3,
    RANDOM_ITEMS_SET_KECLEON_WARES_3,
    RANDOM_ITEMS_SET_KECLEON_SHOP_4,
    RANDOM_ITEMS_SET_KECLEON_WARES_4,
    RANDOM_ITEMS_SET_24,
    RANDOM_ITEMS_SET_25,
    RANDOM_ITEMS_SET_26,
};

void LoadItemParameters(void);
TeamInventory *GetMoneyItemsInfo(void);
void InitializeMoneyItems(void);
void SanitizeTeamMoney(void);
s32 GetNumberOfFilledInventorySlots(void);
s32 GetBagItemsPerPage(void);
s32 GetBagPageCount(void);
s32 GetBagCapacity(void);
s32 GetBagCapacityForRank(u8 rank);
u8 GetRankRewardItemId(u8 rank);
void GrantRankRewardItem(ItemId itemId);
s32 GetMaxStorageQuantity(void);
#ifdef SKY_STORY
s32 GetMaxStorageQuantityOf(ItemId itemId);
#else
#define GetMaxStorageQuantityOf(itemId) GetMaxStorageQuantity()
#endif
s32 GetStorageUsedCount(void);
s32 GetStorageCapacity(void);
s32 GetStorageCapacityForRank(u8 rank);
s32 GetStorageDepositQuantity(const Item *slot);
s32 GetStorageDepositCapacityCost(ItemId itemId, s32 quantity);
bool8 CanAddQuantityToStorage(ItemId itemId, s32 quantity);
bool8 IsBagFull(void);
bool8 IsThrownItem(ItemId id);
/* Compact storage: only Stick/Gravelerock stack as one capacity slot; else all thrown. */
bool8 IsStorageStackItem(ItemId id);
void ItemIdToItem(Item *item, ItemId id, bool8 makeSticky);
void InitBulkItem(BulkItem *dst, ItemId id);
void BulkItemToItem(Item *dst, BulkItem *src);
void ItemToBulkItem(BulkItem *dst, Item *src);
u8 GetItemCategory(ItemId index);
s32 GetStackBuyValue(Item *param_1);
s32 GetStackSellValue(Item *param_1);
s32 GetActualBuyPrice(Item *param_1);
s32 GetActualSellPrice(Item *param_1);
s32 GetItemBuyPrice(ItemId id);
s32 GetItemSellPrice(ItemId id);
s32 GetItemOrder(ItemId id);
s32 GetItemPalette(ItemId id);
u32 GetItemActionType(ItemId id);
u32 GetThrownItemQuantityLimit(ItemId id, u32 r1);
u8 *GetItemDescription(ItemId id);
bool8 TestItemAIFlag(ItemId id, u32 aiFlag);
void BufferItemName(u8 *, ItemId id, unkStruct_8090F58 *);
void sub_8090E14(u8 *ext_buffer, Item *slot, const unkStruct_8090F58 *);
bool8 AddItemToInventory(const Item* slot);
void ConvertMoneyItemToMoney();
void AddToTeamMoney(s32 amount);
u32 GetMoneyValue(Item* slot);
u16 GetItemMoveID(ItemId index);
bool8 IsShoppableItem(u32 id);
bool8 IsGummiItem(ItemId);
u8 GetBestGummiIndexForTypes(u8 type0, u8 type1);
void ShiftItemsDownFrom(s32 start);
void ClearItemSlotAt(u32 index);
void MoveToStorage(Item *slot);
s32 CountKecleonShopItems(void);
void InitKecleonShopItem(u8 index);
BulkItem *GetKecleonShopItem(u8 index);
void FillKecleonShopGaps(void);
void ChooseKecleonShopInventory(u8 index);
bool8 AddKecleonShopItem(ItemId itemIndex);
u32 CountKecleonWareItems(void);
void InitKecleonWareItem(u8 index);
BulkItem* GetKecleonWareItem(u8 index);
void FillKecleonWareGaps(void);
void SortKecleonWareInventory(void);
void ChooseKecleonWareInventory(u8 index);
void FillInventoryGaps(void);
bool8 AddItemIdToInventory(ItemId id, bool8 makeSticky);
bool8 AddHeldItemToInventory(BulkItem* slot);
bool8 IsNotMoneyOrUsedTMItem(ItemId id);
bool8 IsNotSpecialItem(ItemId id);
s32 FindItemInInventory(ItemId id);
s32 GetItemCountInInventory(ItemId id);
bool8 IsHMItem(ItemId id);
bool8 IsEdibleItem(ItemId id);
u8 xxx_bit_lut_lookup_8091E50(u8 i0, u8 i1);
bool8 HasGummiItem(void);
void EnsurePerpetualGummisInStorage(void);
void GetGummiItemStatBoost(Pokemon* pokemon, ItemId id, bool8 checkBoostFlags, Gummi *gummi);
void ReadHeldItemBits(DataSerializer *, BulkItem *);
void WriteHeldItemBits(DataSerializer *, BulkItem *);
void ReadItemSlotBits(DataSerializer *, Item *);
void WriteItemSlotBits(DataSerializer *, Item *);
s32 RestoreTeamInventory(u8 *, u32 size);
#ifdef SKY_STORY
void SaveSkyStorage(u8 *buffer);
void RestoreSkyStorage(const u8 *buffer);
#endif
s32 SaveTeamInventory(u8 *, u32 size);
s32 GetItemPossessionCount(ItemId id);
s32 WriteHighDecimal(s32, u8 *strbuf, u8);
u32 sub_80913E0(Item* slot, u32 windowId, STATUSTEXTS(statuses));
ItemId GetRandomItemForSet(s32 a0, s32 a1, s32 a2);
void ClearAllItems_8091FB4(void);
bool8 IsInvalidItemReward(ItemId itemID);

static inline void ZeroOutItem(Item *item)
{
    item->id = 0;
    item->quantity = 0;
    item->flags = 0;
}

static inline bool8 ItemSticky(Item *item)
{
    return (item->flags & ITEM_FLAG_STICKY);
}

static inline bool8 ItemExists(Item *item)
{
    return (item->flags & ITEM_FLAG_EXISTS) != 0; // != 0 is necessary for Blue matching
}

static inline bool8 ItemSet(Item *item)
{
    return (item->flags & ITEM_FLAG_SET);
}

static inline bool8 ItemInShop(Item *item)
{
    return (item->flags & ITEM_FLAG_IN_SHOP);
}

static inline bool8 BulkItemExists(BulkItem *item)
{
    return item->id != 0;
}

#endif // GUARD_ITEMS_H
