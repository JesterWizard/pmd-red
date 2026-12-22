"""Spinda's Café's Recycle Shop as Explorers of Sky runs it (src/sky_recycle_shop.h)."""

from harness import check, expect


@check("recycle", "the Recycle Shop trades from storage and bag, sells a ticket and draws with it (EoS's flow)")
def recycle_shop(t):
    yield from t.wait(lambda f: "recycle_end" in t.run.data, "the shop's visit")
    d = t.run.data
    expect("recycle_missed" not in d, f"a box never showed: {d.get('recycle_missed')!r}")
    bag, storage = d["recycle_bag"], d["recycle_storage"]
    apples = sum(1 for item in bag if item[0] == 82)
    expect(apples == 2 and 82 not in dict(storage),
           f"8 Apples minus 2 (Oran Berry) and 4 (ticket), storage first: bag {bag}, storage {storage}")
    expect(d.get("recycle_left") is True and d.get("recycle_end") is True, "B did not lead out of the shop")
    expect(241 not in [item for item, _ in d["recycle_bag2"]], "the draw did not take the Silver Ticket")
    return d["recycle_prize"].replace("\n", " ")[-60:]
