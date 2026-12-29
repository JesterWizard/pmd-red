"""Shaymin's Delivery Service: Sky Gifts to friends (documentation/Features/EosItems.md)."""

from harness import check, expect

ITEM_SKY_GIFT = 504


@check("delivery", "Shaymin's Delivery Service takes a Sky Gift for Diglett")
def gift_sent(t):
    yield from t.wait_event("delivery_sent")
    said, sent, bag, free = t.run.data["delivery_sent"]
    texts = " | ".join(s.replace("\n", " ") for s in said)
    expect(sent == 1 << 2, f"SKY_GIFT_SENT {sent:#x}, not Diglett's bit; texts {texts!r}")
    expect(ITEM_SKY_GIFT not in [i for i, _ in bag], f"the Sky Gift is still in the bag: {bag}")
    expect(free, "the talk did not end")
    return f"sent; {len(said)} boxes"


@check("giftreply", "Spinda hands over Diglett's reply with a new item inside")
def gift_reply(t):
    yield from t.wait_event("delivery_reply")
    said, sent, arrived, before, after = t.run.data["delivery_reply"]
    texts = " | ".join(s.replace("\n", " ") for s in said)
    expect("Diglett" in texts and "Inside was the" in texts, f"Spinda said {texts!r}")
    expect(sent == 0 and arrived == 0, f"flags left: sent {sent:#x} arrived {arrived:#x}")
    new = [i for i, _ in after if i not in [b for b, _ in before]]
    expect(len(new) == 1 and new[0] >= 505, f"bag {before} -> {after}")
    return f"item {new[0]}"
