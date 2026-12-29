#ifndef GUARD_SKY_DELIVERY_H
#define GUARD_SKY_DELIVERY_H

/* EoS's Shaymin Delivery Service: Sky Gifts sent to friends, their replies
 * brought to Spinda's Café (documentation/Features/EosItems.md). The scripts
 * drive it through SKY_GIFT(op) (ground_script.c). */

#define SKY_GIFT_FRIENDS 11

/* SKY_GIFT ops; k is a friend, 0 .. SKY_GIFT_FRIENDS - 1 */
#define SKY_GIFT_OP_HAVE    0  /* 1 with a Sky Gift in the bag, else 0 */
#define SKY_GIFT_OP_ASK     1  /* + k: 2 while a gift to k is on its way, else 1 */
#define SKY_GIFT_OP_SEND    21 /* + k: takes a Sky Gift from the bag */
#define SKY_GIFT_OP_RECEIVE 40 /* 0 no package, 2 the bag is full, 10 + k from friend k (named item in {MOVE_ITEM_0}) */

s32 SkyDelivery_Script(s32 op);
/* A day passed: each gift on its way may arrive (70%, as EoS). */
void SkyDelivery_NewDay(void);

#endif // GUARD_SKY_DELIVERY_H
