/*
 * Explorers of Sky demake: Shaymin's Delivery Service (Shaymin Village) and
 * the replies at Spinda's Café. EoS's flags (SCENARIO_MAIN_BIT_FLAG 50-73):
 * a gift sent to each friend at most once at a time; a day later it may have
 * arrived, and Spinda hands over the friend's thank-you with an item inside.
 * The talk itself is the scripts' (events/sky/scenes).
 */
#include "global.h"

#ifdef SKY_STORY

#include "globaldata.h"
#include "sky_delivery.h"
#include "constants/item.h"
#include "achievements.h"
#include "event_flag.h"
#include "items.h"
#include "random.h"
#include "string_format.h"

/* What a friend's reply holds: every item of EoS's that the floors and shops
 * do not give (the demake's table; EoS's own is not ported). */
static const ItemId sGiftItems[] = {
    ITEM_GOLD_THORN, ITEM_RARE_FOSSIL, ITEM_SPACE_GLOBE,
    ITEM_GOLDEN_MASK, ITEM_AMBER_TEAR, ITEM_ICY_FLUTE, ITEM_FIERY_DRUM, ITEM_TERRA_CYMBAL,
    ITEM_AQUA_MONICA, ITEM_ROCK_HORN, ITEM_GRASS_CORNET, ITEM_SKY_MELODICA,
    ITEM_MIRACLE_CHEST, ITEM_WONDER_CHEST, ITEM_IQ_BOOSTER,
    ITEM_GABITE_SCALE, ITEM_GOLDEN_SEED, ITEM_VANISH_SEED, ITEM_NECTAR, ITEM_GOLDEN_APPLE,
};

#define TREASURE_ROLL 60 /* % of replies: one of sGiftItems; else any new non-TM */

static ItemId RollGift(void)
{
    if (RandInt(100) < TREASURE_ROLL)
        return sGiftItems[RandInt(ARRAY_COUNT_INT(sGiftItems))];
    return ITEM_MORE_FIRST + RandInt(ITEM_MORE_TM_FIRST - ITEM_MORE_FIRST);
}

static s32 SkyGiftSlot(void)
{
    return FindItemInInventory(ITEM_SKY_GIFT);
}

s32 SkyDelivery_Script(s32 op)
{
    u32 sent = GetScriptVarValue(NULL, SKY_GIFT_SENT);
    u32 arrived = GetScriptVarValue(NULL, SKY_GIFT_ARRIVED);
    s32 k;

    if (op == SKY_GIFT_OP_HAVE)
        return SkyGiftSlot() >= 0;
    if (op >= SKY_GIFT_OP_ASK && op < SKY_GIFT_OP_ASK + SKY_GIFT_FRIENDS)
        return (sent >> (op - SKY_GIFT_OP_ASK)) & 1 ? 2 : 1;
    if (op >= SKY_GIFT_OP_SEND && op < SKY_GIFT_OP_SEND + SKY_GIFT_FRIENDS) {
        s32 slot = SkyGiftSlot();

        if (slot >= 0) {
            ShiftItemsDownFrom(slot);
            FillInventoryGaps();
            SetScriptVarValue(NULL, SKY_GIFT_SENT, sent | (1 << (op - SKY_GIFT_OP_SEND)));
        }
        return 0;
    }
    if (op == SKY_GIFT_OP_RECEIVE) {
        for (k = 0; k < SKY_GIFT_FRIENDS; k++) {
            ItemId item;

            if (!((arrived >> k) & 1))
                continue;
            if (IsBagFull())
                return 2;
            item = RollGift();
            AddItemIdToInventory(item, FALSE);
            FillInventoryGaps();
            NoteAchievementItemObtained(item);
            BufferItemName(gFormatBuffer_Items[0], item, NULL);
            SetScriptVarValue(NULL, SKY_GIFT_SENT, sent & ~(1 << k));
            SetScriptVarValue(NULL, SKY_GIFT_ARRIVED, arrived & ~(1 << k));
            return 10 + k;
        }
    }
    return 0;
}

void SkyDelivery_NewDay(void)
{
    u32 sent = GetScriptVarValue(NULL, SKY_GIFT_SENT);
    u32 arrived = GetScriptVarValue(NULL, SKY_GIFT_ARRIVED);
    s32 k;

    for (k = 0; k < SKY_GIFT_FRIENDS; k++)
        if (((sent & ~arrived) >> k) & 1 && RandInt(100) < 70)
            arrived |= 1 << k;
    SetScriptVarValue(NULL, SKY_GIFT_ARRIVED, arrived);
}

#endif // SKY_STORY
