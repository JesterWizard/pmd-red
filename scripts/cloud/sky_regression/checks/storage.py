"""Kangaskhan Storage: EoS's L+R select-all, page indicator and SELECT sort."""

from harness import check, expect


def _event(t, name, what):
    return (yield from t.wait(lambda f: t.events.get(name) == f.n, what))


@check("storage", "Kangaskhan Storage shows the storage page, SELECT sorts it, and L+R selects the whole "
                  "toolbox to deposit at once (EoS)")
def storage_ui(t):
    f = yield from _event(t, "storage_map", "Town's west side")
    expect(t.run.data.get("storage_map") == "MAP_SKY_TREASURE_TOWN_WEST",
           f"the run reached {t.run.data.get('storage_map')}")

    f = yield from _event(t, "storage_store_list", "the Store list")
    t.snap(f, "storelist")
    before = t.run.data.get("storage_bag_before") or []
    expect(t.run.data.get("storage_store_state") in (13, 14), "Store did not open the toolbox list")

    f = yield from _event(t, "storage_selected", "L+R selecting the toolbox")
    t.snap(f, "selected")

    f = yield from _event(t, "storage_after_deposit", "the deposit")
    t.snap(f, "deposited")
    stored = t.run.data.get("storage_after_deposit") or {}
    expect(before and stored, f"nothing to deposit: bag {before}, storage {stored}")
    expect(not (t.run.data.get("storage_bag_after") or []),
           f"L+R left items in the toolbox: {t.run.data.get('storage_bag_after')}")

    f = yield from _event(t, "storage_main_state", "the main menu again")
    t.snap(f, "mainmenu")

    f = yield from _event(t, "storage_take_list", "the Take list")
    t.snap(f, "takelist")
    expect(t.run.data.get("storage_take_state") in (22, 23), "Take did not open the storage list")

    f = yield from _event(t, "storage_page2", "the storage's second page")
    t.snap(f, "page2")

    f = yield from _event(t, "storage_sorted", "SELECT sorting the storage")
    t.snap(f, "sorted")
    return f"{len(before)} bag rows -> storage {sum(stored.values())} items; page and sort screenshots"
